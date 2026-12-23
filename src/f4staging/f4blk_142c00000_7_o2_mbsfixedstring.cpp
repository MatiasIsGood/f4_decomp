// src/f4staging/f4blk_142c00000_7_o2_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x142c07b60
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_142c07b60 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// A value with its kind; three of the kinds keep a string.
#pragma pack(push, 4)
struct TypedValue
{
    enum { Kind_String1 = 1, Kind_String2 = 2, Kind_String8 = 8 };

    ~TypedValue()
    {
        switch (kind)
        {
        case Kind_String1:
        case Kind_String2:
        case Kind_String8:
            AsString().~BSFixedString();
            break;
        }
    }

    uint32_t kind;
    uint64_t data;

    BSFixedString& AsString() { return *reinterpret_cast<BSFixedString*>(&data); }
};
#pragma pack(pop)
extern TypedValue DAT_14671eae0;

// Exit-time destructor of the global value.
void FUN_142c07b60()
{
    DAT_14671eae0.~TypedValue();
}
}   // namespace f4m_142c07b60
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
