import unittest
from import_cap import replace_field
class SpeciesFieldTests(unittest.TestCase):
    def test_nested_height(self):
        original = "        .height = 13,\n        .overworldData = {\n            .height = 32,\n        },"
        updated = replace_field(original,"height","7")
        self.assertIn("        .height = 7,", updated)
        self.assertIn("            .height = 32,", updated)
    def test_duplicate_top_level_field_fails(self):
        with self.assertRaises(ValueError):
            replace_field("        .height = 1,\n        .height = 2,","height","3")
if __name__ == "__main__":
    unittest.main()
