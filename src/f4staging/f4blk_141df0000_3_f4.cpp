// src/f4staging/f4blk_141df0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141df3050
namespace f4m_141df3050 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpConstraintData();

    char pad08[0x20 - 8];
};

// src: PC_PDB_2019 0x141df3050
class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    hkpRagdollLimitsData(hkFinishLoadedObjectFlag f);
    void setConeLimitStabilization(hkBool enable);

    char pad020[0xb6 - 0x20];
    char m_coneLimitStabilization;      // 0xb6 placeholder
    char pad0b7[0xf0 - 0xb7];
};

hkpRagdollLimitsData::hkpRagdollLimitsData(hkFinishLoadedObjectFlag f)
    : hkpConstraintData(f)
{
    if (f.m_finishing && m_coneLimitStabilization)
        setConeLimitStabilization(true);
}
}   // namespace f4m_141df3050

// @f4 0x141df3f00
namespace f4m_141df3f00 {
// FUN_141df3f00: finishes a loaded hclAntiPinchConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df3f00 {
    NameString_141df3f00(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df3f00 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclAntiPinchConstraintSet : public hclConstraintSet {
public:
    hclAntiPinchConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 19; }
    virtual ~hclAntiPinchConstraintSet();
};

void FUN_141df3f00(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclAntiPinchConstraintSet(a_flag);
}
}   // namespace f4m_141df3f00
