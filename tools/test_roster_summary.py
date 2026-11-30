import unittest
from roster_summary import balanced_arguments, fields, evaluate

class ParserTests(unittest.TestCase):
    def test_conditional_type(self):
        self.assertEqual(balanced_arguments(".types = MON_TYPES(TYPE_ELECTRIC, (9 >= 2 ? TYPE_STEEL : TYPE_ELECTRIC)),", r"\.types\s*=\s*MON_TYPES\("), ["TYPE_ELECTRIC", "(9 >= 2 ? TYPE_STEEL : TYPE_ELECTRIC)"])
    def test_macro_single_line(self):
        self.assertEqual(balanced_arguments(".types = MON_TYPES(TYPE_GRASS, TYPE_ROCK), .eggGroups = MON_EGG_GROUPS(EGG_GROUP_FIELD),", r"\.types\s*=\s*MON_TYPES\("), ["TYPE_GRASS", "TYPE_ROCK"])
    def test_nested_comma(self):
        self.assertEqual(balanced_arguments("MON_TYPES(TYPE_GRASS, CHOOSE(1, 2))", r"MON_TYPES\("), ["TYPE_GRASS", "CHOOSE(1, 2)"])

if __name__ == "__main__":
    unittest.main()
