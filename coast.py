#!/usr/bin/env python3
"""Build a scene locally, export independent meshes, or render with macOS Metal."""
import argparse
import concurrent.futures
import contextlib
import csv
import hashlib
import json
import lzma
import math
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
SRC = ROOT / "src"
SCENE = ROOT / "scene"
BUILD = ROOT / "build"
BIN = BUILD / "bin"
EXE = BUILD / "tools"
OUT = ROOT / "exports"
FPS = 60
NFRAMES = 10410
HEADER = struct.Struct("<4I6f")
PLACEMENT = struct.Struct("<IIIff")
PROGRAMS = """athletic autumn bankbuildings boulevard coasting eastnine fauna forest gate
gym history huxi labs lakeside landings library lotus mobility neighborhood north
parkcars pavilion pool street students town twelve youth""".split()
ALIASES = dict(autumn="leaves", coasting="rails", mobility="traffic",
               neighborhood="district", parkcars="parking", students="people")
LAYERS = {ALIASES.get(p, p): p for p in PROGRAMS}
LAYERS["watergrove"] = "forest"
METAL = ["render.mm", "common.hpp", "uniform.h", "scene.metal", "envmaps.mm.inc"]
DEFAULT_JOBS = min(os.cpu_count() or 2, 4)


def check(test, why):
    if not test:
        raise ValueError(why)


def digest(path):
    h = hashlib.sha256()
    with Path(path).open("rb") as f:
        for chunk in iter(lambda: f.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def verify():
    index = json.loads((ROOT / "checksums.json").read_text(encoding="utf-8"))
    errors = [name for name, value in index.items()
              if not (ROOT / name).is_file() or digest(ROOT / name) != value]
    check(not errors, "Missing or modified assets: " + ", ".join(errors))
    print("Verified", len(index), "tracked assets (SHA-256).")


def export_paths():
    """Export the route and base camera in metres, in the engine's Z-up coordinate system."""
    def axes(*names):
        return [name + "_" + axis for name in names for axis in "xyz"]

    common = axes("position", "right", "forward", "up")
    for label, inputs, columns in (
        ("track", "track", common + ["speed", "seconds", "bank", "distance"]),
        ("cameras", "cams", common + ["tan_half_fov_x", "seconds", "speed", "distance"] +
         axes("rail", "rail_right", "rail_forward", "rail_up") + ["tilt"]),
    ):
        row = struct.Struct("<16f" if inputs == "track" else "<32f")
        raw = (SCENE / "layout" / (inputs + ".bin")).read_bytes()
        path = OUT / (label + ".csv")
        pending = path.with_suffix(".partial")
        with pending.open("w", encoding="utf-8", newline="") as stream:
            writer = csv.writer(stream)
            writer.writerow(["index", *columns])
            for i, record in enumerate(row.iter_unpack(raw)):
                check(all(math.isfinite(x) for x in record[:len(columns)]), "Invalid " + label)
                writer.writerow([i, *(format(x, ".9g") for x in record[:len(columns)])])
        pending.replace(path)
        print(path, len(raw) // row.size, "samples")


def copy(src, dst):
    if not dst.exists() or digest(dst) != digest(src):
        shutil.copyfile(src, dst)


@contextlib.contextmanager
def lock():
    BUILD.mkdir(exist_ok=True)
    with (BUILD / "build.lock").open("a+b") as f:
        if os.name == "posix":
            import fcntl
            fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        else:
            import msvcrt
            f.seek(0)
            msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
        yield


def prepare():
    check(sys.byteorder == "little", "The packed project data require a little-endian CPU.")
    for d in (BIN, EXE, BUILD / "tex", BUILD / "cache", OUT):
        d.mkdir(exist_ok=True)
    for name in ("geodata", "terrain", "layout"):
        for f in (SCENE / name).iterdir():
            if f.suffix in (".bin", ".txt", ".dat"):
                copy(f, BUILD / f.name)
    check((BUILD / "cams.bin").stat().st_size == (NFRAMES + 1) * 128, "Unexpected camera count.")


def exact(f, count):
    b = f.read(count)
    check(len(b) == count, "Unexpected end of packed data")
    return b


def meshes(f):
    while True:
        b = f.read(HEADER.size)
        if not b:
            return
        h = HEADER.unpack(b)
        nv, ni, n = h[:3]
        check(0 < nv < 50_000_000 and 0 < ni < 100_000_000 and ni % 3 == 0 and
              0 < n < 5_000_000, "Invalid mesh counts")
        yield h, exact(f, nv * 32 + ni * 4), exact(f, n * 80)


def place(prototypes, name):
    """Reuse the shot's fixed per-tree detail level, including for mirrored geometry."""
    dest = BIN / (name + ".geom")
    temp = dest.with_suffix(".partial")
    with lzma.open(SCENE / "layout" / (name + ".instances.xz"), "rb") as positions, temp.open("wb") as w:
        while True:
            b = positions.read(PLACEMENT.size)
            if not b:
                break
            key, n, flags, near, far = PLACEMENT.unpack(b)
            check(key < len(prototypes) and 0 < n < 5_000_000, "Bad instance table: " + name)
            h, body, _ = prototypes[key]
            check(h[3] == flags & 0xFFFF, "Prototype type mismatch: " + name)
            w.write(HEADER.pack(*h[:2], n, flags, near, far, *h[6:]))
            w.write(body)
            w.write(exact(positions, n * 80))
    temp.replace(dest)


def compiler(metal=False):
    cxx = os.environ.get("CXX") or shutil.which("clang++") or shutil.which("g++")
    check(cxx, "Install a C++20 compiler or set CXX.")
    args = [cxx, "-std=c++20", "-O3", "-ffast-math", "-Wno-unused-value"]
    if "clang" in Path(cxx).name:
        args += ["-Wno-c++11-narrowing", "-Wno-unqualified-std-cast-call"]
    else:
        args += ["-Wno-narrowing"]
    if metal:
        args += ["-fobjc-arc", "-Wno-deprecated-declarations", "-fmodules-cache-path=cache",
                 "-framework", "Metal", "-framework", "Foundation", "-framework", "QuartzCore"]
    return args


def compile_one(key, metal=False):
    path = EXE / (key + (".exe" if os.name == "nt" else ""))
    source = SRC / (key + (".mm" if metal else ".cpp"))
    deps = [source, *SRC.glob("*.hpp"), *SRC.glob("*.inc"), SRC / "uniform.h"]
    flags = compiler(metal)
    signature = hashlib.sha256(repr([flags, [digest(t) for t in deps]]).encode()).hexdigest()
    marker = EXE / (key + ".sha256")
    if not path.exists() or not marker.exists() or marker.read_text() != signature:
        subprocess.run([*flags, str(source), "-o", str(path)], cwd=BUILD, check=True)
        marker.write_text(signature)
    return path


def construct(prog, raw):
    exe = compile_one(prog)
    logs = BUILD / (prog + ".log")
    with logs.open("wb") as w:
        r = subprocess.run([str(exe)], stdout=w, stderr=subprocess.STDOUT, cwd=BUILD)
    check(r.returncode == 0, "Generator failed: " + prog + " — see " + str(logs))
    layer = ALIASES.get(prog, prog)
    path = BIN / (layer + ".geom")
    check(path.is_file() and path.stat().st_size > 40, "Empty layer: " + layer)
    if not raw and prog in ("forest", "lotus"):
        with path.open("rb") as f:
            models = list(meshes(f))
        place(models, prog)
        if prog == "forest":
            place(models, "watergrove")
            (BIN / "regrown").unlink(missing_ok=True)
    elif raw and prog == "forest":
        # No separate reflection LOD in unfiltered experimental builds.
        (BIN / "watergrove.geom").unlink(missing_ok=True)
        (BIN / "regrown").touch()
    print(f"  {layer:16} {path.stat().st_size / 1048576:6.1f} MiB", flush=True)


def build(names, jobs=DEFAULT_JOBS, raw=False):
    wanted = {LAYERS[n] for n in names} if names else set(PROGRAMS)
    if "coasting" in wanted:
        wanted.update(PROGRAMS)  # its columns require all surrounding geometry
    check(1 <= jobs <= 32, "Use --jobs 1 to 32.")
    with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
        futures = [pool.submit(construct, key, raw) for key in sorted(wanted - {"coasting"})]
        for task in concurrent.futures.as_completed(futures):
            task.result()
    if "coasting" in wanted:
        construct("coasting", raw)


def materials():
    folder = SCENE / "materials"
    copy(folder / "mat.bin", BUILD / "tex" / "mat.bin")
    for bank, items in json.loads((folder / "banks.json").read_text()).items():
        def target(item):
            name = item["file"]
            check(Path(name).name == name and name.endswith(".bin"), "Bad material file name")
            return (BUILD if name == "sky.bin" else BUILD / "tex") / name
        if all(target(m).exists() and digest(target(m)) == m["sha256"] for m in items):
            continue
        print("  unpack", bank, flush=True)
        with lzma.open(folder / bank, "rb") as f:
            for m in items:
                b = exact(f, m["size"])
                check(hashlib.sha256(b).hexdigest() == m["sha256"], "Corrupt texture bank " + bank)
                target(m).write_bytes(b)
            check(not f.read(1), "Unexpected bank tail: " + bank)


def native():
    check(sys.platform == "darwin", "Rendering needs Metal on macOS. Mesh builds and GLB export do not.")
    for name in ("scene.metal", "uniform.h"):
        copy(SRC / name, BUILD / name)
    exe = compile_one("render", True)
    materials()
    return exe


def draw(args):
    check(sys.platform == "darwin", "Rendering needs Metal on macOS.")
    check(320 <= args.width <= 7680 and args.width % 32 == 0,
          "Width must be a multiple of 32 between 320 and 7680.")
    check(1 <= args.samples <= 32, "Use 1 to 32 samples.")
    start = round(args.time * FPS)
    count = 1 if args.action == "still" else round(args.seconds * FPS)
    check(0 <= start and count >= 1 and start + count <= NFRAMES, "Select a range inside 0–173.5 seconds.")
    ff = os.environ.get("FFMPEG") or shutil.which("ffmpeg")
    check(ff, "Install FFmpeg or set FFMPEG to its path.")
    missing = [l for l in LAYERS if not (BIN / (l + ".geom")).is_file()
               and not (l == "watergrove" and (BIN / "regrown").exists())]
    if missing:
        build(missing)
    width, height = args.width, args.width * 9 // 16
    cmd = [str(native()), "-p", "-w", str(width), "-h", str(height),
           "-q", str(args.quality), "-s", str(args.samples), "-shutter", "0.39",
           "-range", str(start), str(start + count), "1"]
    if args.no_rails:
        cmd += ["-no", "rails"]
    if args.cameras:
        source = args.cameras.resolve()
        check(source.stat().st_size == (NFRAMES + 1) * 128, "Use a full 10411-row camera file.")
        copy(source, BUILD / "alt.bin")
        cmd += ["-alt"]
    video = args.action == "clip"
    ext = "mp4" if video else "png"
    destination = OUT / (f"{start:05d}-{start+count:05d}" if video else f"{start:05d}")
    destination = destination.with_suffix("." + ext)
    enc = [ff, "-y", "-nostdin", "-xerror", "-v", "error", "-f", "rawvideo", "-pixel_format", "bgra",
           "-framerate", "60", "-video_size", f"{width}x{height}", "-i", "pipe:0", "-an"]
    if video:
        enc += ["-vf", "scale=out_color_matrix=bt709:out_range=tv,format=yuv420p",
                "-c:v", "libx264", "-crf", "16", "-colorspace", "bt709", "-color_range", "tv",
                "-color_primaries", "bt709", "-color_trc", "bt709", "-movflags", "+faststart"]
    else:
        enc += ["-frames:v", "1", "-pix_fmt", "rgb24", "-update", "1"]
    with tempfile.TemporaryDirectory(dir=OUT) as tmp:
        pending = Path(tmp) / destination.name
        with subprocess.Popen(cmd, cwd=BUILD, stdout=subprocess.PIPE) as drawproc:
            try:
                status = subprocess.run([*enc, str(pending)], stdin=drawproc.stdout)
            finally:
                drawproc.stdout.close()
            check(drawproc.wait() == 0 and status.returncode == 0, "Rendering failed.")
        pending.replace(destination)
    print(destination)


def cli():
    p = argparse.ArgumentParser(description=__doc__)
    sub = p.add_subparsers(dest="action", required=True)
    sub.add_parser("verify", help="Check the published asset digests")
    sub.add_parser("list", help="List all scene layers")
    sub.add_parser("paths", help="Write the track and base camera samples to CSV")
    make = sub.add_parser("build", help="Generate the packed geometry; omit --layers for the entire scene")
    make.add_argument("-j", "--jobs", type=int, default=DEFAULT_JOBS)
    make.add_argument("--layers", nargs="+", choices=sorted(LAYERS))
    make.add_argument("--regrow", action="store_true", help="Generate experimental placement / distance LOD instead of locked placements")
    for action in ("still", "clip"):
        r = sub.add_parser(action, help="Render on macOS with Metal and FFmpeg")
        r.add_argument("--time", type=float, default=170.0, help="Start in seconds")
        r.add_argument("--width", type=int, default=1280)
        r.add_argument("--samples", type=int, default=2)
        r.add_argument("--quality", type=int, default=2, choices=(1, 2, 3))
        r.add_argument("--no-rails", action="store_true")
        r.add_argument("--cameras", type=Path)
        if action == "clip":
            r.add_argument("--seconds", type=float, default=2.0)
    e = sub.add_parser("glb", help="Export a static layer using NumPy")
    e.add_argument("layer", choices=sorted(LAYERS))
    e.add_argument("--world", action="store_true", help="Keep campus coordinates instead of a local origin")
    args = p.parse_args()
    if args.action == "verify":
        return verify()
    if args.action == "list":
        for key in sorted(LAYERS):
            print(f"{key:16} src/{LAYERS[key]}.cpp")
        return
    with lock():
        prepare()
        if args.action == "paths":
            export_paths()
        elif args.action == "build":
            build(args.layers, args.jobs, args.regrow)
        elif args.action == "glb":
            from tools.geometry import export
            if not (BIN / (args.layer + ".geom")).is_file():
                build([args.layer])
            export(BIN / (args.layer + ".geom"), OUT, args.world)
        else:
            draw(args)


if __name__ == "__main__":
    try:
        cli()
    except (OSError, EOFError, ValueError, ImportError, subprocess.CalledProcessError, lzma.LZMAError) as err:
        sys.exit(f"coast: {err}")
