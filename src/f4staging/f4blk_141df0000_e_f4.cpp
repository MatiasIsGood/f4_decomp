// src/f4staging/f4blk_141df0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141dfe040
namespace f4m_141dfe040 {
// FUN_141dfe040: finishes a loaded hclObjectSpaceMeshMeshDeformPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe040 {
    NameString_141dfe040(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe040 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 32; }
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

void FUN_141dfe040(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceMeshMeshDeformPNTOperator(a_flag);
}
}   // namespace f4m_141dfe040

// @f4 0x141dfe090
namespace f4m_141dfe090 {
// FUN_141dfe090: returns the vtable of hclObjectSpaceMeshMeshDeformPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe090 {
    NameString_141dfe090(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe090 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPNTOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPNTOperator();
};

const void* FUN_141dfe090()
{
    uint64_t buffer[26];
    hclObjectSpaceMeshMeshDeformPNTOperator* object = ::new (buffer) hclObjectSpaceMeshMeshDeformPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfe090

// @f4 0x141dfe4b0
namespace f4m_141dfe4b0 {
// FUN_141dfe4b0: finishes a loaded hclObjectSpaceMeshMeshDeformPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe4b0 {
    NameString_141dfe4b0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe4b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 30; }
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

void FUN_141dfe4b0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceMeshMeshDeformPOperator(a_flag);
}
}   // namespace f4m_141dfe4b0

// @f4 0x141dfe500
namespace f4m_141dfe500 {
// FUN_141dfe500: returns the vtable of hclObjectSpaceMeshMeshDeformPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe500 {
    NameString_141dfe500(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe500 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceMeshMeshDeformPOperator : public hclOperator {
public:
    hclObjectSpaceMeshMeshDeformPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceMeshMeshDeformPOperator();
};

const void* FUN_141dfe500()
{
    uint64_t buffer[26];
    hclObjectSpaceMeshMeshDeformPOperator* object = ::new (buffer) hclObjectSpaceMeshMeshDeformPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfe500

// @f4 0x141dfe940
namespace f4m_141dfe940 {
// FUN_141dfe940: finishes a loaded hclObjectSpaceSkinPNOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe940 {
    NameString_141dfe940(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe940 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 23; }
    virtual ~hclObjectSpaceSkinPNOperator();
};

void FUN_141dfe940(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNOperator(a_flag);
}
}   // namespace f4m_141dfe940

// @f4 0x141dfe990
namespace f4m_141dfe990 {
// FUN_141dfe990: returns the vtable of hclObjectSpaceSkinPNOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfe990 {
    NameString_141dfe990(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfe990 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNOperator();
};

const void* FUN_141dfe990()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNOperator* object = ::new (buffer) hclObjectSpaceSkinPNOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfe990

// @f4 0x141dfedc0
namespace f4m_141dfedc0 {
// FUN_141dfedc0: finishes a loaded hclObjectSpaceSkinPNTBOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfedc0 {
    NameString_141dfedc0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfedc0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 25; }
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

void FUN_141dfedc0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNTBOperator(a_flag);
}
}   // namespace f4m_141dfedc0

// @f4 0x141dfee10
namespace f4m_141dfee10 {
// FUN_141dfee10: returns the vtable of hclObjectSpaceSkinPNTBOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfee10 {
    NameString_141dfee10(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfee10 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTBOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTBOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNTBOperator();
};

const void* FUN_141dfee10()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNTBOperator* object = ::new (buffer) hclObjectSpaceSkinPNTBOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfee10

// @f4 0x141dfef50
namespace f4m_141dfef50 {
// FUN_141dfef50: finishes a loaded hclObjectSpaceSkinPNTOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfef50 {
    NameString_141dfef50(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfef50 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 24; }
    virtual ~hclObjectSpaceSkinPNTOperator();
};

void FUN_141dfef50(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPNTOperator(a_flag);
}
}   // namespace f4m_141dfef50

// @f4 0x141dfefa0
namespace f4m_141dfefa0 {
// FUN_141dfefa0: returns the vtable of hclObjectSpaceSkinPNTOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfefa0 {
    NameString_141dfefa0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dfefa0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPNTOperator : public hclOperator {
public:
    hclObjectSpaceSkinPNTOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPNTOperator();
};

const void* FUN_141dfefa0()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPNTOperator* object = ::new (buffer) hclObjectSpaceSkinPNTOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfefa0
