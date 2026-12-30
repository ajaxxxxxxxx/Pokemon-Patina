"""Build two-layer Emerald secondary banks from the reviewed Team Aqua subset."""
from pathlib import Path
from PIL import Image
from struct import iter_unpack, pack
from functools import cache
import re
src=Path('src')
root=Path('out/engine/data/tilesets/secondary')
blank=(None,)*64
@cache
def sheet(name):
    return Image.open(src/name/'tiles.png')
@cache
def palette(name,n):
    return [tuple(map(int,l.split())) for l in (src/name/'palettes'/f'{n:02}.pal').read_text().splitlines()[3:]]
@cache
def tile(name,w):
    i=w&1023
    if not i:return blank
    owner=('Desert' if i<512 else 'Village') if name in ('Desert','Village') else name
    i%=512
    im=sheet(owner)
    x,y=i%16*8,i//16*8
    assert y<im.height
    pix=list(im.crop((x,y,x+8,y+8)).getdata())
    if not any(pix):return blank
    pal=palette(owner,w>>12)
    flip=(7 if w&1024 else 0)+(56 if w&2048 else 0)
    return tuple(pal[v] if (v:=pix[j^flip]) else None for j in range(64))
def combine(a,b):
    return tuple(y or x for x,y in zip(a,b))
def original(p):
    data=(p/'metatiles.bin').read_bytes()
    attrs=(p/'metatile_attributes.bin').read_bytes()
    assert len(data)==12*len(attrs)
    for n,(words,(attr,)) in enumerate(zip(iter_unpack('<12H',data),iter_unpack('<H',attrs))):
        layers=[tile(p.name,w) for w in words]
        if layers[8:]==[blank]*4:
            yield layers[:8],(attr&4095)|4096,str(n)
            continue
        low=[combine(a,b) for a,b in zip(layers[:4],layers[4:8])]
        yield low+layers[8:],attr&4095,str(n)
def loose(files):
    for f in files:
        im=Image.open(f)
        if im.mode=='P': im.info['transparency']=0
        im=im.convert('RGBA')
        if f.parent.name=='Oomer':
            from PIL import ImageDraw
            ImageDraw.floodfill(im,(0,0),(0,0,0,0))
        if f.stem=='Seasons':
            spans=[16,288,560,864,1216,1456,1696,1936,2176]
            coords=((x,y) for a,b in zip(spans,spans[1:]) for t in [16,352,688] for y in range(t,t+320,16) for x in range(a,b,16))
        else:
            coords=((x,y) for y in range(0,im.height,16) for x in range(0,im.width,16))
        for x,y in coords:

                pieces=[]
                for dx,dy in [(0,0),(8,0),(0,8),(8,8)]:
                    part=im.crop((x+dx,y+dy,x+dx+8,y+dy+8))
                    pieces.append(tuple(c[:3] if c[3]>=128 else None for c in part.getdata()))
                if any(t!=blank for t in pieces):yield pieces+[blank]*4,0,f'{f.name}@{x},{y}'
def bank(name,rows):
    part=1
    while rows:
        # Group quadrants with similar colors, then quantize each group separately.
        batch=rows[:240]
        if name=='Seasons':
            def group(r):
                x,y=map(int,r[2].split('@')[1].split(','))
                return sum(x>=a for a in [288,560,864,1216,1456,1696,1936]),(y-16)//336
            batch=[r for r in rows if group(r)==group(rows[0])]
        from collections import Counter
        groups=[Counter() for _ in range(7)]
        assignments={}
        counts=Counter(t for row,_,_ in batch for t in row if t!=blank)
        for t in sorted(counts,key=lambda t:-len(set(t))):
            cols=Counter(v for v in t if v)
            def score(i):
                g=groups[i]
                return (len(cols.keys()-g.keys())+max(0,len(cols.keys()|g.keys())-15)*0.22, len(g))
            i=min(range(7),key=score)
            assignments[t]=i
            groups[i].update({c:n*counts[t] for c,n in cols.items()})
        pals=[]
        for g in groups:
            if len(g)<=15:
                pals.append(list(g))
                continue
            img=Image.new('RGB',(sum(g.values()),1))
            img.putdata(list(g.elements()))
            pal=img.quantize(15).getpalette()
            pals.append([tuple(pal[j:j+3]) for j in range(0,45,3)])
        tiles={bytes(64):0}
        meta,attrs,labels=[],[],[]
        for pieces,attr,label in batch:
            old=[p[:] for p in pals]
            count=len(tiles)
            words=[]
            for pixels in pieces:
                colors=set(pixels)-{None}
                if not colors:
                    words.append(0)
                    continue
                i=assignments[pixels]
                p=pals[i]
                def index(c):
                    if not c:return 0
                    if c in p:return p.index(c)+1
                    return 1+min(range(len(p)),key=lambda j:sum((a-b)**2 for a,b in zip(c,p[j])))
                data=bytes(map(index,pixels))
                words.append((i+6)<<12 | (512+tiles.setdefault(data,len(tiles))))
            if len(words)<8 or len(tiles)>512:
                pals=old
                tiles=dict(list(tiles.items())[:count])
                break
            meta.extend(words)
            attrs.append(attr)
            labels.append(label)
        assert labels
        dest=root/('aqua_'+name.lower()+'_'+str(part))
        (dest/'palettes').mkdir(parents=True,exist_ok=True)
        im=Image.new('P',(128,8*((len(tiles)+15)//16)))
        im.putpalette([0,0,0]+[v for c in pals[0] for v in c]+[0]*(45-3*len(pals[0])))
        for data,i in tiles.items():im.paste(Image.frombytes('P',(8,8),data),(8*(i%16),8*(i//16)))
        im.save(dest/'tiles.png',bits=4)
        for j in range(16):
            p=pals[j-6] if 6<=j<=12 else []
            lines=['JASC-PAL','0100','16','0 0 0']+['%d %d %d'%c for c in p]+['0 0 0']*(15-len(p))
            (dest/'palettes'/f'{j:02}.pal').write_bytes(('\r\n'.join(lines)+'\r\n').encode())
        for key,data in [('metatiles',meta),('metatile_attributes',attrs)]:
            (dest/(key+'.bin')).write_bytes(pack('<%dH'%len(data),*data))
        print(dest.name,len(labels),len(tiles))
        with open('index.tsv','a') as out:
            for i,l in enumerate(labels):print(dest.name,i+512,l,sep='\t',file=out)
        rows=rows[len(labels):]
        part+=1
Path('index.tsv').write_text('bank\tmetatile\tsource\n')
for p in sorted(src.iterdir()):
    if p.name=='Loose':
        for folder in sorted(p.iterdir()):
            if folder.name in ('Oomer','yoshord'):
                bank(folder.name,list(loose(sorted(folder.rglob('*.png')))))
                continue
            for f in sorted(folder.rglob('*.png')):
                bank(f.stem.replace('_',''),list(loose([f])))
    elif p.name!='Pyramid':
        bank(p.name,list(original(p)))
# Read back the actual files and compare visible pixels against the source.
from collections import defaultdict
reference={}
for p in sorted(src.iterdir()):
    if p.name=='Loose':
        for f in p.rglob('*.png'):
            for parts,attr,label in loose([f]):reference[label]=parts
    elif p.name!='Pyramid':
        for parts,attr,label in original(p): reference[p.name.lower()+label]=parts
errors=total=0
for dest in sorted(root.iterdir()):
    im=Image.open(dest/'tiles.png')
    pals=[[tuple(map(int,l.split())) for l in f.read_text().splitlines()[3:]] for f in sorted((dest/'palettes').glob('*.pal'))]
    assert len(pals)==16 and all(len(p)==16 for p in pals)
    assert im.width==128 and im.height<=256 and im.mode=='P'
    rows=list(iter_unpack('<8H',(dest/'metatiles.bin').read_bytes()))
    assert 0<len(rows)<=512 and len(rows)*2==(dest/'metatile_attributes.bin').stat().st_size
    lines=[l.split('\t')[-1] for l in Path('index.tsv').read_text().splitlines() if l.startswith(dest.name+'\t')]
    assert len(lines)==len(rows)
    for words,label in zip(rows,lines):
        ref=reference[label if '@' in label else dest.name.split('_')[1]+label]
        for word,expected in zip(words,ref):
            if not word:
                assert expected==blank
                continue
            t=(word&1023)-512
            assert 0<=t<im.height*2 and 6<=word>>12<=12
            x,y=t%16*8,t//16*8
            actual=[pals[word>>12][v] if v else None for v in im.crop((x,y,x+8,y+8)).getdata()]
            assert all((a is None)==(b is None) for a,b in zip(expected,actual))
            errors+=sum(a!=b for a,b in zip(expected,actual))
            total+=64
print('Pixels changed during palette reduction:',errors,'of',total)
