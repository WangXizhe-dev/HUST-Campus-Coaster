"""Convert four standalone close-up meshes, before Metal instancing. No scene edits."""
from pathlib import Path
import subprocess
import sys
import os

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import coast

WORK = coast.BUILD / "studies"
OUT = coast.OUT / "studies"

import numpy as np, struct, json, hashlib
paths={'plume':'黑天鹅','pavdetail':'醉晚亭','egretstudy':'白鹭','blossom':'白花'}
def parts(file):
    with open(file,'rb') as f:
        while header:=f.read(40):
            nv,ni,instances,flags,near,far,*center=struct.unpack('<4I6f',header)
            v=np.frombuffer(f.read(nv*32),'<u4').reshape(nv,8)
            ix=np.frombuffer(f.read(ni*4),'<u4').reshape(-1,3)
            ins=np.frombuffer(f.read(instances*80),'<f4').reshape(instances,20)
            assert ix.max()<nv and np.isfinite(v.view('<f4')[:,[0,1,2,4,5]]).all()
            yield v,ix,ins
def group(asset,b,v):
    a=np.arange(len(v))
    if asset=='plume':
        stops=np.cumsum([52*56,15*22*10*14,26*13*18,49*99+43*19*35+37*24,33*64+15*10])
        return np.array(['身体','背部卷羽','尾部飞羽','头颈','红喙与白环','眼睛与喙缘'])[np.searchsorted(stops,a,side='right')]
    if asset=='egretstudy':
        w=2*57*18+70*16*22+16*4*15
        return np.array(['右翅','左翅','躯干和头部','鸟喙'])[np.searchsorted([w,2*w,len(v)-28*20],a,side='right')]
    if asset=='pavdetail':
        lut={0:'01 台基',20:'02 栏杆与座椅',46:'03 立柱',94:'04 额枋与花格',105:'05 梁架',106:'06 藻井',175:'07 瓦面与檐口',255:'08 宝顶'}
        return np.array([lut[x] for x in (v[:,7]>>8)&255])
    return np.repeat(['花枝','上花','下花'][b],len(v))
def y_up(f):
    return np.column_stack((f[:,0],f[:,2],-f[:,1])).astype('<f4')
def make(asset):
    name=paths[asset]
    src=(WORK / 'bin')/(asset+'.geom')
    path=OUT/(name+'.glb')
    doc={'asset':{'version':'2.0','generator':'HUST Campus Coaster', 'copyright':'WangXizhe-dev · CC BY 4.0 · https://github.com/WangXizhe-dev/HUST-Campus-Coaster'},'scene':0,'scenes':[{'nodes':[0],'name':name}],'nodes':[{'name':name,'children':[]}],'meshes':[],'materials':[],'accessors':[],'bufferViews':[]}
    data=bytearray()
    def acc(arr,elementType,kind,bounds=False):
        data.extend(b'\0'*((-len(data))%4))
        arr=np.ascontiguousarray(arr)
        vi=len(doc['bufferViews'])
        doc['bufferViews'].append({'buffer':0,'byteOffset':len(data),'byteLength':arr.nbytes,'target':34963 if kind=='SCALAR' else 34962})
        data.extend(arr.tobytes())
        e={'componentType':elementType,'type':kind,'count':len(arr),'bufferView':vi}
        if elementType==5123 and kind=='VEC4':e['normalized']=True
        if bounds:e.update(min=arr.min(axis=0).tolist(),max=arr.max(axis=0).tolist())
        doc['accessors'].append(e);return len(doc['accessors'])-1
    mats={}
    def material(m):
        m=int(m)
        if m not in mats:
            label,metal,rough={1:('花瓣',0,.56),3:('砂石',0,.86),8:('釉瓦',.04,.38),20:('树皮',0,.88),27:('金饰' if asset!='blossom' else '花药',.62 if asset!='blossom' else .04,.43),28:('金属',.57,.42),33:('彩漆' if asset=='pavdetail' else '喙与眼',.0,.38),34:('琉璃',.075,.325),39:('羽毛' if asset!='blossom' else '花丝',0,.67),55:('眼睛高光',0,.18),92:('台基石材',0,.79)}[m]
            mat={'name':name+' · '+label,'doubleSided':True,'pbrMetallicRoughness':{'metallicFactor':metal,'roughnessFactor':rough}}
            if m==55:mat['emissiveFactor']=[.64,.64,.64]
            mats[m]=len(doc['materials']);doc['materials'].append(mat)
        return mats[m]
    by={}; tot=0;good=0
    for b,(v,tris,inst) in enumerate(parts(src)):
        tot+=len(tris)
        k=group(asset,b,v)
        assert np.all(k[tris[:,0]]==k[tris[:,1]]) and np.all(k[tris[:,1]]==k[tris[:,2]])
        pos=v.view('<f4')[:,:3].copy()
        if asset=='pavdetail':pos-=np.array([368.76,292.31,.131],dtype='f')
        if asset=='blossom':pos*=.04
        if asset=='egretstudy':pos*=1.0976
        pos=y_up(pos)
        n=y_up(np.stack([((v[:,3]>>sh)&255) for sh in (0,8,16)],axis=1).astype('f')/127.5-1)
        n/=np.maximum(1e-10,np.linalg.norm(n,axis=1,keepdims=True))
        albedo=np.stack([((v[:,6]>>sh)&255) for sh in (16,8,0)],axis=1).astype('f')/255
        linear=np.where(albedo<=.04045,albedo/12.92,((albedo+.055)/1.055)**2.4)
        col=np.rint(np.column_stack((linear,np.ones(len(v))))*65535).astype('<u2')
        uv=v.view('<f4')[:,4:6].copy()
        mat=v[:,6]>>24
        assert np.all(mat[tris[:,0]]==mat[tris[:,1]]) and np.all(mat[tris[:,1]]==mat[tris[:,2]])
        normal=np.cross(pos[tris[:,1]]-pos[tris[:,0]],pos[tris[:,2]]-pos[tris[:,0]])
        # Remove zero-area triangles at polar rings. Preserve the source split normals.
        q=np.linalg.norm(normal,axis=1)>1.e-14
        flip=np.einsum('ij,ij->i',normal,n[tris].sum(axis=1))<0
        tris=tris.copy();tris[flip]=tris[flip][:,[0,2,1]]
        tris=tris[q];good+=len(tris)
        for groupname in np.unique(k):
            tt=tris[k[tris[:,0]]==groupname]
            for m in np.unique(mat[tt[:,0]]):
                ids,inv=np.unique(tt[mat[tt[:,0]]==m].ravel(),return_inverse=True)
                by.setdefault(str(groupname),{}).setdefault(int(m),[]).append((pos[ids],n[ids],col[ids],uv[ids],inv))
    for groupname,prepared in by.items():
        prims=[]
        for m,chunks in prepared.items():
            pos,n,col,uv=[np.concatenate([chunk[i] for chunk in chunks]) for i in range(4)]
            off=0;ix=[]
            for piece in chunks:ix.append(piece[-1].ravel()+off);off+=len(piece[0])
            ix=np.concatenate(ix)
            small=len(pos)<65535
            attrs={'POSITION':acc(pos,5126,'VEC3',True),'NORMAL':acc(n,5126,'VEC3'),'COLOR_0':acc(col,5123,'VEC4'),'TEXCOORD_0':acc(uv,5126,'VEC2')}
            index=acc(ix.astype('<u2' if small else '<u4'),5123 if small else 5125,'SCALAR')
            prims.append({'attributes':attrs,'indices':index,'material':material(m),'mode':4})
        doc['nodes'][0]['children'].append(len(doc['nodes']))
        doc['nodes'].append({'name':groupname,'mesh':len(doc['meshes'])})
        doc['meshes'].append({'name':groupname,'primitives':prims})
    data.extend(b'\0'*((-len(data))%4))
    doc['buffers']=[{'byteLength':len(data)}]
    js=json.dumps(doc,ensure_ascii=False,separators=(',',':'),allow_nan=False).encode()
    js+=b' '*((-len(js))%4)
    path.write_bytes(struct.pack('<4s4I',b'glTF',2,28+len(js)+len(data),len(js),0x4e4f534a)+js+struct.pack('<2I',len(data),0x004e4942)+data)
    print(path,tot,good,path.stat().st_size)
    return dict(name=name,source=src.name,triangles=good,parts=list(by),sourceSha256=hashlib.sha256(src.read_bytes()).hexdigest(),outputSha256=hashlib.sha256(path.read_bytes()).hexdigest())


def main():
    """Rebuild the four studio close-ups independently from the ride."""
    with coast.lock():
        (WORK / "bin").mkdir(parents=True, exist_ok=True)
        OUT.mkdir(parents=True, exist_ok=True)
        for key in ("lettering.txt", "inscriptions.txt", "swans.dat"):
            coast.copy(coast.SCENE / "layout" / key, WORK / key)
        results = []
        for asset in paths:
            src = ROOT / "studies" / (asset + ".cpp")
            exe = WORK / (asset + (".exe" if os.name == "nt" else ""))
            subprocess.run([*coast.compiler(), "-I", str(coast.SRC), str(src),
                            "-o", str(exe)], cwd=WORK, check=True)
            subprocess.run([str(exe)], cwd=WORK, check=True)
            results.append(make(asset))
        (OUT / "parts.json").write_text(
            json.dumps(results, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
