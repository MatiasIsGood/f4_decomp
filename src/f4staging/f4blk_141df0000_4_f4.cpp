// src/f4staging/f4blk_141df0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141df43d0
namespace f4m_141df43d0 {
// FUN_141df43d0: finishes a loaded hclBendLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df43d0 {
    NameString_141df43d0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df43d0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 3; }
    virtual ~hclBendLinkConstraintSet();
};

void FUN_141df43d0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendLinkConstraintSet(a_flag);
}
}   // namespace f4m_141df43d0

// @f4 0x141df4420
namespace f4m_141df4420 {
// FUN_141df4420: returns the vtable of hclBendLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4420 {
    NameString_141df4420(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df4420 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSet : public hclConstraintSet {
public:
    hclBendLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBendLinkConstraintSet();
};

const void* FUN_141df4420()
{
    uint64_t buffer[5];
    hclBendLinkConstraintSet* object = ::new (buffer) hclBendLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df4420

// @f4 0x141df47b0
namespace f4m_141df47b0 {
// FUN_141df47b0: finishes a loaded hclBendLinkConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df47b0 {
    NameString_141df47b0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df47b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    hclBendLinkConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 14; }
    virtual ~hclBendLinkConstraintSetMx();
};

void FUN_141df47b0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendLinkConstraintSetMx(a_flag);
}
}   // namespace f4m_141df47b0

// @f4 0x141df4d20
namespace f4m_141df4d20 {
// FUN_141df4d20: finishes a loaded hclBendStiffnessConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df4d20 {
    NameString_141df4d20(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df4d20 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSet : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 4; }
    virtual ~hclBendStiffnessConstraintSet();
};

void FUN_141df4d20(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendStiffnessConstraintSet(a_flag);
}
}   // namespace f4m_141df4d20
