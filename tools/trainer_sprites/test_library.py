import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from PIL import Image
import library

class LibraryTests(unittest.TestCase):
    def test_import_variant(self):
        with tempfile.TemporaryDirectory() as tmp:
            root=Path(tmp)
            credits=root/"credits.txt"
            credits.write_text("Existing credits\n")
            im=Image.new("P",(64,64),1)
            im.putpalette([0,0,0,80,80,80,100,100,100]+[0]*759)
            im.save(root/"front.png",transparency=0)
            spec=dict(file="front.png",frame=[64,64],grid=[1,1],sha256=library.digest(root/"front.png"),
                      source_url="https://example.org/art",terms_url="https://example.org/terms",
                      artists=["Artist"],curators=["Curator"],artist_note="Artist evidence",curator_note="Thread evidence",
                      permission="reuse_and_redistribute",reviewed=True,owner_approved=True,allow_derivatives=True)
            cfg=dict(id="test",assets={"front":spec})
            with patch.object(library,"LIB",root/"lib"),patch.object(library,"CREDITS",credits):
                library.run_import(cfg,root,root/"import",True)
                orig=root/"lib/originals/test/front.png"
                self.assertEqual(library.digest(orig),spec["sha256"])
                v=dict(id="variant",base="test",edits={"front":{"palette":{"1":[160,96,48]},"pixels":[[0,0,1,2]]}})
                library.run_variant(v,root/"preview",False)
                with Image.open(root/"preview/front.png") as changed:
                    self.assertEqual(changed.getpixel((0,0)),2)
                    self.assertEqual(changed.getpixel((1,0)),1)
                    self.assertEqual(changed.getpalette()[3:6],[160,96,48])
                v.update(approved=True,approved_hashes={"front":library.digest(root/"preview/front.png")})
                library.run_variant(v,root/"apply",True)
                self.assertEqual(library.digest(orig),spec["sha256"])
                self.assertIn("Resource curators: Curator",credits.read_text())
                self.assertTrue(credits.read_text().startswith("Existing credits"))
                self.assertIn("Derived from: test",credits.read_text())
                spec["reviewed"]=False
                with self.assertRaises(ValueError):
                    library.run_import(cfg,root,root/"reject",False)
                self.assertFalse((root/"reject").exists())

    def test_frames(self):
        for kind,frame,grid in [("front",[64,64],[1,1]),("back",[64,64],[4,1]),("overworld",[16,32],[9,1])]:
            im=Image.new("P",(frame[0]*grid[0],frame[1]*grid[1]),1)
            im.putpalette([0,0,0,80,80,80]+[0]*762)
            im.info["transparency"]=0
            library.validate(im,dict(frame=frame,grid=grid),kind)
            im.putpixel((0,0),16)
            with self.assertRaises(ValueError):
                library.validate(im,dict(frame=frame,grid=grid),kind)
