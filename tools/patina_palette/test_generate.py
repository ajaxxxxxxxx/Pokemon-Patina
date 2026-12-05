import tempfile
import unittest
from pathlib import Path
from PIL import Image
from generate import choose, read_pal, write_pal, recolor, usage, preview
from collections import Counter

class PaletteTests(unittest.TestCase):
    def test_select_red_preserve_blue_and_transparency(self):
        colors=[(152,208,160),(246,65,82),(180,41,32),(131,205,230)]+[(16,16,16)]*12
        indices=choose(colors,Counter({1:5,2:2,3:100}),{"mode":"ACCENT","source_hues":["RED"]})
        self.assertEqual(indices,[1,2])
        normal=recolor(colors,indices)
        shiny=recolor(colors,indices,True)
        self.assertEqual(normal[0],colors[0])
        self.assertEqual(normal[3:],colors[3:])
        self.assertNotEqual(normal[1],colors[1])
        self.assertNotEqual(normal[1],shiny[1])
    def test_shared_indices_and_pixels(self):
        colors=[(0,0,0)]*16
        colors[1]=(200,30,30)
        with tempfile.TemporaryDirectory() as d:
            root=Path(d)
            paths=[root/"front.png",root/"back.png"]
            for path,data in zip(paths,([0,1,1,2],[0,2,2,1])):
                im=Image.new("P",(2,2))
                im.putpalette([v for c in colors for v in c]+[0]*720)
                im.putdata(data)
                im.save(path)
            self.assertEqual(usage(paths),Counter({1:3,2:3}))
            write_pal(root/"normal.pal",colors)
            self.assertEqual(read_pal(root/"normal.pal"),colors)
            preview(paths[0],recolor(colors,[1]),root/"preview.png")
            with Image.open(root/"preview.png") as im:
                self.assertEqual(list(im.getdata()),[0,1,1,2])
    def test_inherit_and_explicit_indices(self):
        self.assertEqual(choose([],{},{"mode":"INHERIT"}),[])
        self.assertEqual(choose([],{},{"indices":[3,2,3]}),[2,3])
        with self.assertRaises(ValueError):
            choose([],{},{"indices":[0]})

if __name__=="__main__":
    unittest.main()
