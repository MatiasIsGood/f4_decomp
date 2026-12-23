// src/f4staging/f4blk_141070000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14107f550
namespace f4m_14107f550 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t FUN_14107f550(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107f550

// @f4 0x14107f5b0
namespace f4m_14107f5b0 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t FUN_14107f5b0(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107f5b0

// @f4 0x14107f740
namespace f4m_14107f740 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t FUN_14107f740(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107f740

// @f4 0x14107f7a0
namespace f4m_14107f7a0 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t FUN_14107f7a0(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107f7a0

// @f4 0x14107f930
namespace f4m_14107f930 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t FUN_14107f930(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107f930

// @f4 0x14107f990
namespace f4m_14107f990 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t FUN_14107f990(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107f990

// @f4 0x14107fb20
namespace f4m_14107fb20 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d58;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterScript@@@@'s vtable); the function's name is not known. It returns 0 when the threshold DAT_143721d58 is above the item's +0x40 value, else 4.
uint32_t FUN_14107fb20(CombatMagicItemView* item)
{
    return DAT_143721d58 <= item->value ? 4 : 0;
}
}   // namespace f4m_14107fb20

// @f4 0x14107fb80
namespace f4m_14107fb80 {
extern "C" {
    extern float DAT_143721d58;
}

struct FUN_14107f5b0_Target {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float value;
};

extern "C" int32_t FUN_14107fb80(FUN_14107f5b0_Target* self)
{
    float val = self->value;

    if (val < DAT_143721d58)
    {
        if (val != 0.0f)
        {
            return 5;
        }
    }

    return 4;
}
}   // namespace f4m_14107fb80
