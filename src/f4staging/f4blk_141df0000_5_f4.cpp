// src/f4staging/f4blk_141df0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141df5110
namespace f4m_141df5110 {
// FUN_141df5110: finishes a loaded hclBendStiffnessConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5110 {
    NameString_141df5110(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df5110 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 16; }
    virtual ~hclBendStiffnessConstraintSetMx();
};

void FUN_141df5110(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBendStiffnessConstraintSetMx(a_flag);
}
}   // namespace f4m_141df5110

// @f4 0x141df5160
namespace f4m_141df5160 {
// FUN_141df5160: returns the vtable of hclBendStiffnessConstraintSetMx (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5160 {
    NameString_141df5160(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df5160 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBendStiffnessConstraintSetMx : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBendStiffnessConstraintSetMx();
};

const void* FUN_141df5160()
{
    uint64_t buffer[10];
    hclBendStiffnessConstraintSetMx* object = ::new (buffer) hclBendStiffnessConstraintSetMx(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df5160

// @f4 0x141df5630
namespace f4m_141df5630 {
// FUN_141df5630: finishes a loaded hclBlendSomeVerticesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5630 {
    NameString_141df5630(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df5630 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBlendSomeVerticesOperator : public hclOperator {
public:
    hclBlendSomeVerticesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 10; }
    virtual ~hclBlendSomeVerticesOperator();
};

void FUN_141df5630(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBlendSomeVerticesOperator(a_flag);
}
}   // namespace f4m_141df5630

// @f4 0x141df5b30
namespace f4m_141df5b30 {
// FUN_141df5b30: finishes a loaded hclBonePlanesConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5b30 {
    NameString_141df5b30(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141df5b30 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBonePlanesConstraintSet : public hclConstraintSet {
public:
    hclBonePlanesConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 10; }
    virtual ~hclBonePlanesConstraintSet();
};

void FUN_141df5b30(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBonePlanesConstraintSet(a_flag);
}
}   // namespace f4m_141df5b30

// @f4 0x141df5e40
namespace f4m_141df5e40 {
// FUN_141df5e40: finishes a loaded hclBoneSpaceMeshMeshDeformPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5e40 {
    NameString_141df5e40(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df5e40 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 27; }
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

void FUN_141df5e40(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclBoneSpaceMeshMeshDeformPNOperator(a_flag);
}
}   // namespace f4m_141df5e40

// @f4 0x141df5e90
namespace f4m_141df5e90 {
// FUN_141df5e90: returns the vtable of hclBoneSpaceMeshMeshDeformPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141df5e90 {
    NameString_141df5e90(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141df5e90 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclBoneSpaceMeshMeshDeformPNOperator : public hclOperator {
public:
    hclBoneSpaceMeshMeshDeformPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclBoneSpaceMeshMeshDeformPNOperator();
};

const void* FUN_141df5e90()
{
    uint64_t buffer[24];
    hclBoneSpaceMeshMeshDeformPNOperator* object = ::new (buffer) hclBoneSpaceMeshMeshDeformPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141df5e90
