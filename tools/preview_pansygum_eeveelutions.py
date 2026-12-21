from pathlib import Path
from PIL import Image, ImageDraw
root=Path(__file__).resolve().parents[1]
out=root/'assets/previews/eeveelutions'
out.mkdir(parents=True,exist_ok=True)
for name in ('zephyreon','ferreon'):
    folder=root/'engine/graphics/pokemon'/name
    canvas=Image.new('RGB',(840,260),'#e4e7ed')
    d=ImageDraw.Draw(canvas)
    for i,(kind,filename) in enumerate((('Normal front','anim_front.png'),('Normal back','back.png'),('Shiny front','anim_front.png'),('Shiny back','back.png'))):
        im=Image.open(folder/filename).crop((0,0,64,64))
        pal=folder/('shiny.pal' if i>=2 else 'normal.pal')
        im.putpalette([int(v) for line in pal.read_text().splitlines()[3:] for v in line.split()])
        im.info['transparency']=0
        rgba=im.convert('RGBA').resize((192,192),Image.Resampling.NEAREST)
        x=12+i*210
        canvas.paste(rgba,(x,42),rgba)
        d.text((x,15),kind,fill='#20242b')
    canvas.save(out/(name+'.png'))
