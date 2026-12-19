# 怎样复用校园工程

[返回首页](../README.md) · [预制模型](../models/) · [许可与署名](../NOTICE.md)

## 运行环境

- 打开预制模型只需能读 glTF 2.0 的三维软件。四个花絮场景在 Blender 4.5.3 LTS 中保存并重新打开验证。
- `verify`、`list` 和 `paths` 使用 Python 3.9+ 标准库。`build` 另需支持 C++20 的 Clang 或 GCC 风格编译器，项目数据按小端存储。`glb` 和 `tools/studies.py` 需要 NumPy。
- `still` 与 `clip` 需要 macOS、Metal、Apple Clang 和支持 PNG、libx264 的 FFmpeg。可设环境变量 `CXX` 和 `FFMPEG` 指定可执行文件路径。默认使用系统 PATH。
- 已在 Apple Silicon Mac 上测试。网格生成和 GLB 转换不调用 Metal，Linux、Windows 及其他显卡环境尚未实测。构建过程中无需连接素材网站或登录账号。
- 首次使用建议留出 3 GB 以上可用空间。全景、森林、交通与完整视频会占用更多内存和磁盘空间。内存紧张时可用 `python3 coast.py build -j 1`，或先只生成一个地标。

## 快速定位要改的地方

`python3 coast.py list` 列出全部 29 个场景层及源文件。其中 `watergrove` 是供倒影使用的植被层，和 `forest` 共用生成器。合并静态模型时只取其中一个。

| 内容 | 图层名 | 修改入口 |
| --- | --- | --- |
| 南大门、林荫道与校史陈列馆 | `gate`、`boulevard`、`history` | [gate.cpp](../src/gate.cpp)、[boulevard.cpp](../src/boulevard.cpp)、[history.cpp](../src/history.cpp) |
| 图书馆、青年园与建校纪念碑 | `library`、`youth` | [library.cpp](../src/library.cpp)、[granite.inc](../src/granite.inc) |
| 眼镜湖与醉晚亭 | `pavilion` | [pavilion.cpp](../src/pavilion.cpp)、[lakeplatform.inc](../src/lakeplatform.inc) |
| 中心操场与体育设施 | `athletic`、`gym`、`pool` | [athletic.cpp](../src/athletic.cpp)、[grandstand.hpp](../src/grandstand.hpp) |
| 喻园路、林荫坡道与东区街景 | `boulevard`、`street` | [yuside.hpp](../src/yuside.hpp)、[eastbound.hpp](../src/eastbound.hpp)、[eastturn.hpp](../src/eastturn.hpp) |
| 湖溪河、桥与两岸建筑 | `huxi`、`landings`、`bankbuildings` | [huxi.cpp](../src/huxi.cpp)、[currentbridges.inc](../src/currentbridges.inc)、[landings.cpp](../src/landings.cpp) |
| 东九教学楼、北入口与前场 | `eastnine` | [eastnine.cpp](../src/eastnine.cpp)、[northentry.hpp](../src/northentry.hpp)、[portico.inc](../src/portico.inc) |
| 草木、落叶、荷塘与水鸟 | `forest`、`leaves`、`lotus`、`fauna` | [forest.cpp](../src/forest.cpp)、[autumn.cpp](../src/autumn.cpp)、[lotus.cpp](../src/lotus.cpp)、[fauna.cpp](../src/fauna.cpp) |
| 轨道、车体与支撑 | `rails` | [coasting.cpp](../src/coasting.cpp)、[carriage.hpp](../src/carriage.hpp) |

### 改一栋建筑

例如编辑 `src/eastnine.cpp` 后，显式重建这一层并导出。

```sh
python3 coast.py build --layers eastnine
python3 coast.py glb eastnine
```

`glb` 和渲染命令会补建缺失的几何，但会复用已有的 `.geom`。改了源代码或布局后请执行 `build`。改了共享头文件、沿线建筑轮廓或轨道附近的地形时，应重新全量构建。`rails` 会读取周边几何来安排立柱，因此单独指定这一层也会触发全量生成。

### 拆出花鸟和亭子

```sh
python3 tools/studies.py
```

四个特写模型和部件清单写入 `exports/studies/`。它们由 [studies](../studies/) 里的独立细节模型生成，与主场景中面向远景的网格精度不同。此命令不改动预制 GLB 或 Blender 文件。花、鸟按建模拓扑划分部件，更改细分数量后需相应更新 [导出脚本](../tools/studies.py) 中的 `group`。

### 在同一坐标系组合场景

`glb` 默认使用适合单体查看的局部原点。多层合并时每次都加 `--world`，保持同一坐标系和相同的单位缩放。导入 Blender 时保留默认的轴向转换，别再手动旋转 90°。

源场景以米为单位，Z 轴朝上。导出器将 `(x, y, z)` 转为 glTF 的 `(x, z, -y)`。模型根节点的 `extras.offsetInCampusGltfAxes` 保存移除的偏移量。森林、荷叶等大量实例会生成许多节点，建议分开导入。通用导出器只导出静态基础姿态，跳过远距离替身、纯阴影几何和车厢内饰等专用批次。大量实例共享材质，独立色调、透明叶片、水面、运动和大气效果需在目标软件重新设置。

## 改路线与镜头

```sh
python3 coast.py paths
```

- `exports/track.csv` 包含 54,589 条轨道采样。`position` 为轨道中心，`right / forward / up` 为局部基轴，`seconds` 为对应时间，`distance` 为累计米数，终点约 5,458.82 米。
- `exports/cameras.csv` 包含 10,411 个基础相机样本，含末尾边界样本。水平视场角为 `2 × atan(tan_half_fov_x)`。原生镜头还会在 [render.mm](../src/render.mm) 的 `cam` 函数中做指向微调、缓动与停车稳定。
- 原生渲染器读取 `scene/layout/track.bin` 和 `scene/layout/cams.bin`。CSV 用于交换和查看，修改 CSV 不会自动改变画面。索引从 0 开始，帧率为 60。轨道在 168.5 秒到达终点，其后保留 5 秒。

要测试自定义机位，可将 10,411 条相机记录另存为新文件，每条 32 个小端 float32，字段和填充见 [Camera 结构](../src/common.hpp)。`--cameras` 直接读取指定姿态，绕过默认的镜头微调。下面的例子使用原始基础姿态。

```sh
python3 coast.py still --time 143 --width 1280 --cameras scene/layout/cams.bin
```

### 值得试渲的时段

| 起始秒 | 场景 |
| ---: | --- |
| 28.8 | 图书馆 |
| 38.8 | 青年园与纪念碑 |
| 64.1 | 眼镜湖、醉晚亭 |
| 74.7 | 中心操场 |
| 95.3 | 喻园路与坡道 |
| 105.1 | 「学在华科大，青春绽芳华」 |
| 119.2 | 湖溪河 |
| 133.1 | 东九湖与银杏坡 |
| 142.7 | 东九教学楼 |
| 153.6 | 荷塘与计算机大楼 |
| 168.5 | 东九湖定格 |

## 文件、缓存和校验

- `scene/geodata/` 是本地坐标的地理数据，`scene/terrain/` 保存处理后的高程。`scene/layout/` 保存场景布置、标牌轮廓、轨道和相机。地图、高程和第三方素材请看 [NOTICE](../NOTICE.md)。
- `scene/materials/banks.json` 记录压缩包内的顺序、字节数和 SHA-256。原生渲染会自动解压所需的数值贴图。
- `.instances.xz` 锁定了植被的细节级别和摆放，以减少镜头移动时的跳变。重新布置植被时可实验 `python3 coast.py build --layers forest lotus --regrow`。重做后请检查闪烁和倒影。执行同一命令并去掉 `--regrow` 可恢复发行版的固定布置。
- `build/` 存放编译产物和临时文件，`exports/` 存放输出。相同图层名或时间码的输出会覆盖上次结果，请先另存需要保留的版本。单一工作目录同一时间只运行一个写入命令。
- `python3 coast.py verify` 检查原始资产与 `checksums.json` 是否一致。自行修改了模型或场景数据后，校验会报告相应变化。

## English quick start

For a standalone model, download a GLB from [models](../models/) and import it as glTF 2.0. Use material preview to display vertex colours. The Blender file contains four close-up scenes with cameras and three-point lighting. The East No. 9 teaching building is a separate GLB.

To rebuild, use Python 3.9+, a C++20 compiler and a little-endian machine. Install NumPy with `python3 -m pip install -r requirements.txt` in a virtual environment. Run `python3 coast.py glb eastnine`, or add `--world` to align multiple layers. `python3 coast.py paths` exports the track and base camera to CSV. Native stills and 60 fps silent clips require macOS, Metal and FFmpeg. The tested host was an Apple Silicon Mac.

Code is provided under the [MIT License](../LICENSE). Original artistic assets are [CC BY 4.0](../LICENSES/ASSETS.md). Credit [WangXizhe-dev](https://github.com/WangXizhe-dev/HUST-Campus-Coaster), link the license and indicate changes. See [NOTICE](../NOTICE.md) for map, elevation and other third-party credits.
