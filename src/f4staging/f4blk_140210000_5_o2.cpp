// src/f4staging/f4blk_140210000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140215210
namespace f4m_140215210 {
// The engine string used as the lookup key.  src: reasoned name (BSFixedString)
struct BSFixedString
{
    void* data;   // 0x00

    BSFixedString(const char* text);
    ~BSFixedString();
};

// The cached lookup result and the manager that resolves the key.
extern "C" int DAT_1458e0ac0;
extern "C" void* DAT_1458e0ad8;

// Looks the key up and stores the resolved value in the cache.
extern "C" bool FUN_141d89040(void* manager, BSFixedString* key, int* result);

// Returns the cached "L_NAVCUT" value, resolving it on first use.
extern "C" bool FUN_140215210(int* result)
{
    if (DAT_1458e0ac0 == 0)
    {
        void* manager = DAT_1458e0ad8;
        bool found = FUN_141d89040(manager, &BSFixedString("L_NAVCUT"), &DAT_1458e0ac0);
        if (found)
            *result = DAT_1458e0ac0;
    }
    else
    {
        *result = DAT_1458e0ac0;
    }
    return DAT_1458e0ac0 != 0;
}
}   // namespace f4m_140215210
