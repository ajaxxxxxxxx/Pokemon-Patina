import unittest
from import_cap import ENGINE, insert_cap_dex_entry, replace_field, strip_inherited_form_metadata
class NationalDexTests(unittest.TestCase):
    def test_cap_added_before_patina_originals(self):
        dex = (ENGINE / "include/constants/pokedex.h").read_text()
        updated = insert_cap_dex_entry(dex, "TEST_CAP")
        self.assertLess(updated.index("NATIONAL_DEX_SYCLANT,"), updated.index("NATIONAL_DEX_TEST_CAP,"))
        self.assertLess(updated.index("NATIONAL_DEX_TEST_CAP,"), updated.index("NATIONAL_DEX_CAUSTLOOM,"))
        self.assertEqual(updated.replace("    NATIONAL_DEX_TEST_CAP,\n", ""), dex)
        with self.assertRaises(ValueError):
            insert_cap_dex_entry(updated, "TEST_CAP")

class SpeciesFieldTests(unittest.TestCase):
    def test_nested_height(self):
        original = "        .height = 13,\n        .overworldData = {\n            .height = 32,\n        },"
        updated = replace_field(original,"height","7")
        self.assertIn("        .height = 7,", updated)
        self.assertIn("            .height = 32,", updated)
    def test_duplicate_top_level_field_fails(self):
        with self.assertRaises(ValueError):
            replace_field("        .height = 1,\n        .height = 2,","height","3")
    def test_inherited_form_metadata_removed(self):
        source = "        .baseHP = 50,\n        .formSpeciesIdTable = sCapCrucibelleForms,\n        .formChangeTable = sCapCrucibelleChange,\n        .isMegaEvolution = TRUE,\n"
        self.assertEqual(strip_inherited_form_metadata(source), "        .baseHP = 50,\n")
if __name__ == "__main__":
    unittest.main()
