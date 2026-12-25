"""Static glTF 2.0 export. Only this command depends on NumPy."""
import json
import struct
import numpy as np

AXES = np.array([[1, 0, 0], [0, 0, 1], [0, -1, 0]], dtype='<f4')
HEAD = struct.Struct('<4I6f')
TAGS = {1:'Plaster', 7:'Panel', 8:'Glaze', 10:'Grass', 12:'Asphalt', 17:'Marble',
        20:'Bark', 23:'Wood', 24:'Concrete', 26:'Metal', 27:'Gold', 28:'Steel',
        29:'Chrome', 30:'Blue glass', 31:'Green glass', 32:'Dark glass', 33:'Paint',
        34:'Enamel', 35:'Track', 36:'Iron', 39:'Fabric', 55:'Light', 70:'Water', 80:'LED', 92:'Stone'}
EAST = ['南翼 · 细部','南翼 · 表面','南翼 · 主体','内院 · 细部','内院 · 表面','内院 · 主体',
        '连廊 · 细部','前场 · 金属件','前场 · 细部','连廊 · 表面','前场与连廊 · 主体',
        '北翼 · 细部','北翼 · 门厅与立面','北翼 · 主体','湖岸 · 细部','湖岸 · 表面','湖岸 · 主体']


class GLB:
    def __init__(self, layer):
        self.binary = bytearray()
        self.slots = {}
        self.doc = {
            'asset': {'version':'2.0', 'generator':'HUST Campus Coaster',
                      'copyright':'WangXizhe-dev · CC BY 4.0 for original art · https://github.com/WangXizhe-dev/HUST-Campus-Coaster · Map data © OpenStreetMap contributors · https://www.openstreetmap.org/copyright'},
            'scene':0, 'scenes':[{'nodes':[0]}], 'nodes':[{'name':layer, 'children':[]}],
            'meshes':[], 'materials':[], 'bufferViews':[], 'accessors':[]
        }

    def attribute(self, array, storage, kind, bounds=False):
        a = np.ascontiguousarray(array, dtype={5126:'<f4',5125:'<u4',5123:'<u2'}[storage])
        if not np.isfinite(a).all():
            raise ValueError('Non-finite export data')
        self.binary.extend(b'\x00' * (-len(self.binary) % 4))
        attr = {'componentType':storage, 'type':kind, 'count':len(a),
                'bufferView':len(self.doc['bufferViews'])}
        self.doc['bufferViews'].append({'buffer':0, 'byteOffset':len(self.binary),
                                        'byteLength':a.nbytes, 'target':34963 if kind=='SCALAR' else 34962})
        self.binary.extend(a.tobytes())
        if bounds:
            attr.update(min=a.min(axis=0).tolist(), max=a.max(axis=0).tolist())
        if storage==5123 and kind=='VEC4':
            attr['normalized'] = True
        self.doc['accessors'].append(attr)
        return len(self.doc['accessors'])-1

    def material(self, tag):
        if tag in self.slots:
            return self.slots[tag]
        metal, rough = (.02, .76)
        if tag in (26,27,28,29,36):
            metal, rough = (.69,.29)
        if tag in (30,31,32,76,87):
            metal, rough = (.39,.18)
        if tag in (8,33,34,35):
            metal, rough = (.07,.385)
        if tag == 70:  # WATERPL, static fallback for the native water shader
            metal, rough = (0., .12)
        mat = {'name':TAGS.get(tag, 'Material '+str(tag)), 'doubleSided':True,
               'pbrMetallicRoughness':{'metallicFactor':metal, 'roughnessFactor':rough}}
        self.slots[tag] = len(self.doc['materials'])
        self.doc['materials'].append(mat)
        return self.slots[tag]

    def geometry(self, name, verts, tris, tint):
        floats = verts.view('<f4')
        pos = np.einsum('ij,kj->ik',floats[:,:3],AXES)
        n = ((verts[:,3:4] >> np.array([0,8,16])) & 255).astype('f') / 127.5 - 1
        n = np.einsum('ij,kj->ik',n,AXES)
        n[np.linalg.norm(n,axis=1)<.05] = [0,1,0]
        n /= np.linalg.norm(n,axis=1,keepdims=True)
        rgb = ((verts[:,6:7] >> np.array([16,8,0])) & 255).astype('f') / 255.
        rgb = np.clip(rgb*tint,0.,1.)
        lin = np.where(rgb<=.04045, rgb/12.92, ((rgb+.055)/1.055)**2.4)
        col = np.rint(np.column_stack([lin, np.ones(len(lin))])*65535).astype('<u2')
        uv = floats[:,4:6].copy()
        tag = verts[:,6] >> 24
        if tris.max() >= len(verts):
            raise ValueError('Bad triangle index')
        face = np.cross(pos[tris[:,1]]-pos[tris[:,0]],pos[tris[:,2]]-pos[tris[:,0]])
        good = np.linalg.norm(face,axis=1) > 1e-12
        rev = np.einsum('ij,ij->i',face,n[tris].sum(axis=1)) < 0
        tris = tris.copy()
        tris[rev] = tris[rev][:,[0,2,1]]
        tris = tris[good]
        alltags = tag[tris[:,0]]
        primitives = []
        for t in np.unique(alltags):
            ids, ix = np.unique(tris[alltags==t].ravel(),return_inverse=True)
            attrs = {'POSITION':self.attribute(pos[ids],5126,'VEC3',True),
                     'NORMAL':self.attribute(n[ids],5126,'VEC3'),
                     'COLOR_0':self.attribute(col[ids],5123,'VEC4'),
                     'TEXCOORD_0':self.attribute(uv[ids],5126,'VEC2')}
            index = self.attribute(ix.ravel(),5123 if len(ids)<65535 else 5125,'SCALAR')
            primitives.append({'attributes':attrs,'indices':index,'material':self.material(int(t))})
        if not primitives:
            return None
        self.doc['meshes'].append({'name':name,'primitives':primitives})
        return len(self.doc['meshes'])-1

    def draw(self, group, name, matrix):
        self.doc['nodes'][0]['children'].append(len(self.doc['nodes']))
        self.doc['nodes'].append({'name':name,'mesh':group, 'matrix':matrix.T.ravel().tolist()})

    def save(self, path):
        if not self.doc['meshes']:
            raise ValueError("The chosen layer has no static geometry.")
        self.binary.extend(b'\0' * (-len(self.binary) % 4))
        self.doc['buffers'] = [{'byteLength':len(self.binary)}]
        payload = json.dumps(self.doc, ensure_ascii=False, separators=(',',':'),allow_nan=False).encode()
        payload += b' ' * (-len(payload) % 4)
        tmp = path.with_suffix('.partial')
        with tmp.open('wb') as f:
            f.write(struct.pack('<4s4I',b'glTF',2,28+len(payload)+len(self.binary),len(payload),0x4e4f534a))
            f.write(payload)
            f.write(struct.pack('<2I',len(self.binary),0x004e4942))
            f.write(self.binary)
        tmp.replace(path)


def export(source, output, world=False):
    """Preserve instances as nodes. Do not duplicate distance variants and shadow geometry."""
    glb = GLB(source.stem)
    lo, hi = np.full(3,np.inf), np.full(3,-np.inf)
    with source.open('rb') as f:
        batch = -1
        while raw := f.read(HEAD.size):
            batch += 1
            nv,ni,instances,flags,near,far,*bounds = HEAD.unpack(raw)
            # Skip shadow-only, interior and train batches. Keep building glass.
            if near>0 or flags & (8|64|256|8192):
                f.seek(32*nv + ni*4 + instances*80,1)
                continue
            v = np.fromfile(f,'<u4',nv*8).reshape(nv,8)
            faces = np.fromfile(f,'<u4',ni).reshape(-1,3)
            transforms = np.fromfile(f,'<f4',instances*20).reshape(instances,5,4)
            base = f'{source.stem} {batch:03}'
            if source.stem=='eastnine' and batch<len(EAST):
                base = EAST[batch]
            tint = transforms[0,:3,3] if instances==1 else 1.
            mesh = glb.geometry(base,v,faces,tint)
            if mesh is None:
                continue
            for j,xf in enumerate(transforms):
                m = np.eye(4)
                m[:3,:3] = AXES @ xf[:3,:3].T @ AXES.T
                m[:3,3] = AXES @ xf[3,:3]
                center = m[:3,:3] @ (AXES @ bounds[:3]) + m[:3,3]
                r = bounds[-1] * np.linalg.norm(m[:3,:3],axis=0).max()
                lo,hi = np.minimum(lo,center-r), np.maximum(hi,center+r)
                glb.draw(mesh,base if instances==1 else base+'.'+str(j),m)
    origin = np.zeros(3)
    if not world:
        origin = .5*(lo+hi)
        origin[1] = 0
        if source.stem=='eastnine':
            origin = AXES @ [1230.5,727.6,0.]
    root = glb.doc['nodes'][0]
    root['extras'] = {'offsetInCampusGltfAxes':origin.tolist(), 'units':'metres'}
    for node in glb.doc['nodes'][1:]:
        node['matrix'][12:15] = (np.array(node['matrix'][12:15])-origin).tolist()
    path = output/(source.stem+('-world' if world else '')+'.glb')
    glb.save(path)
    print(path, len(glb.doc['meshes']), 'mesh groups,', len(glb.doc['nodes'])-1, 'instances')
