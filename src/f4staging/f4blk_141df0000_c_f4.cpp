// src/f4staging/f4blk_141df0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141dfc320
namespace f4m_141dfc320 {
// FUN_141dfc320: finishes a loaded hclMeshBoneDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc320 {
    NameString_141dfc320(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfc320 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 16; }
    virtual ~hclMeshBoneDeformOperator();
};

void FUN_141dfc320(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclMeshBoneDeformOperator(a_flag);
}
}   // namespace f4m_141dfc320

// @f4 0x141dfc370
namespace f4m_141dfc370 {
// FUN_141dfc370: returns the vtable of hclMeshBoneDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc370 {
    NameString_141dfc370(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfc370 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshBoneDeformOperator : public hclOperator {
public:
    hclMeshBoneDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclMeshBoneDeformOperator();
};

const void* FUN_141dfc370()
{
    uint64_t buffer[10];
    hclMeshBoneDeformOperator* object = ::new (buffer) hclMeshBoneDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfc370

// @f4 0x141dfc6f0
namespace f4m_141dfc6f0 {
// FUN_141dfc6f0: finishes a loaded hclMeshMeshDeformOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc6f0 {
    NameString_141dfc6f0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfc6f0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 5; }
    virtual ~hclMeshMeshDeformOperator();
};

void FUN_141dfc6f0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclMeshMeshDeformOperator(a_flag);
}
}   // namespace f4m_141dfc6f0

// @f4 0x141dfc740
namespace f4m_141dfc740 {
// FUN_141dfc740: returns the vtable of hclMeshMeshDeformOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfc740 {
    NameString_141dfc740(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfc740 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMeshMeshDeformOperator : public hclOperator {
public:
    hclMeshMeshDeformOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclMeshMeshDeformOperator();
};

const void* FUN_141dfc740()
{
    uint64_t buffer[14];
    hclMeshMeshDeformOperator* object = ::new (buffer) hclMeshMeshDeformOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfc740

// @f4 0x141dfcb10
namespace f4m_141dfcb10 {
// FUN_141dfcb10: finishes a loaded hclMoveParticlesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfcb10 {
    NameString_141dfcb10(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfcb10 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclMoveParticlesOperator : public hclOperator {
public:
    hclMoveParticlesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 11; }
    virtual ~hclMoveParticlesOperator();
};

void FUN_141dfcb10(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclMoveParticlesOperator(a_flag);
}
}   // namespace f4m_141dfcb10
