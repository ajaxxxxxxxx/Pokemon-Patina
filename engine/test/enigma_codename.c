#include "global.h"
#include "test/test.h"
#include "field_specials.h"
#include "string_util.h"
#include "text.h"
#include "constants/characters.h"

static void CheckCodename(const u8 *name)
{
    u32 len = StringLength(name);
    u32 spaces = 0;
    u32 i;
    EXPECT(len > 3);
    EXPECT_LT(len, ENIGMA_NAME_BUFFER_SIZE);
    EXPECT_EQ(name[len - 1], CHAR_EXCL_MARK);
    for (i = 0; i < len; i++)
        if (name[i] == CHAR_SPACE)
            spaces++;
    EXPECT_EQ(spaces, 1);
    EXPECT_GT(GetStringWidth(FONT_NARROW, name, 0), 0);
    EXPECT_LE(GetStringWidth(FONT_NARROW, name, 0), 208);
}

TEST("Patina Enigma codename banks and random generator fit dialogue")
{
    u32 i, j, valid = 0;
    u8 name[ENIGMA_NAME_BUFFER_SIZE];
    EXPECT_GT(GetEnigmaFirstNameCount(), 0);
    EXPECT_GT(GetEnigmaSecondNameCount(), 0);
    for (i = 0; i < GetEnigmaFirstNameCount(); i++)
    {
        for (j = 0; j < GetEnigmaSecondNameCount(); j++)
        {
            if (FormatEnigmaCodename(i, j, name))
            {
                CheckCodename(name);
                valid++;
            }
        }
    }
    EXPECT_GT(valid, 0);
    EXPECT(!FormatEnigmaCodename(GetEnigmaFirstNameCount(), 0, name));
    EXPECT(!FormatEnigmaCodename(0, GetEnigmaSecondNameCount(), name));
    for (i = 0; i < 128; i++)
    {
        GenerateEnigmaCodename();
        CheckCodename(gStringVar1);
    }
    CheckCodename(COMPOUND_STRING("Silent Pikachu!"));
    Test_MgbaPrintf("PATINA_CODENAME=%S", gStringVar1);
}
