// src/f4staging/f4blk_141e00000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141e05110
namespace f4m_141e05110 {
// FUN_141e05110: finishes a loaded hclVolumeConstraintMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e05110 {
    NameString_141e05110(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e05110 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 17; }
    virtual ~hclVolumeConstraintMx();
};

void FUN_141e05110(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclVolumeConstraintMx(a_flag);
}
}   // namespace f4m_141e05110

// @f4 0x141e05160
namespace f4m_141e05160 {
// FUN_141e05160: returns the vtable of hclVolumeConstraintMx (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e05160 {
    NameString_141e05160(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e05160 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclVolumeConstraintMx();
};

const void* FUN_141e05160()
{
    uint64_t buffer[12];
    hclVolumeConstraintMx* object = ::new (buffer) hclVolumeConstraintMx(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e05160
