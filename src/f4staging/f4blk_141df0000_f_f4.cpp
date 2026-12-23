// src/f4staging/f4blk_141df0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141dff0e0
namespace f4m_141dff0e0 {
// FUN_141dff0e0: finishes a loaded hclObjectSpaceSkinPOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff0e0 {
    NameString_141dff0e0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff0e0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 22; }
    virtual ~hclObjectSpaceSkinPOperator();
};

void FUN_141dff0e0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclObjectSpaceSkinPOperator(a_flag);
}
}   // namespace f4m_141dff0e0

// @f4 0x141dff130
namespace f4m_141dff130 {
// FUN_141dff130: returns the vtable of hclObjectSpaceSkinPOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff130 {
    NameString_141dff130(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff130 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclObjectSpaceSkinPOperator : public hclOperator {
public:
    hclObjectSpaceSkinPOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclObjectSpaceSkinPOperator();
};

const void* FUN_141dff130()
{
    uint64_t buffer[24];
    hclObjectSpaceSkinPOperator* object = ::new (buffer) hclObjectSpaceSkinPOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dff130

// @f4 0x141dff270
namespace f4m_141dff270 {
// FUN_141dff270: finishes a loaded hclOutputConvertOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff270 {
    NameString_141dff270(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff270 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 15; }
    virtual ~hclOutputConvertOperator();
};

void FUN_141dff270(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclOutputConvertOperator(a_flag);
}
}   // namespace f4m_141dff270

// @f4 0x141dff2c0
namespace f4m_141dff2c0 {
// FUN_141dff2c0: returns the vtable of hclOutputConvertOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dff2c0 {
    NameString_141dff2c0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141dff2c0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclOutputConvertOperator : public hclOperator {
public:
    hclOutputConvertOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclOutputConvertOperator();
};

const void* FUN_141dff2c0()
{
    uint64_t buffer[12];
    hclOutputConvertOperator* object = ::new (buffer) hclOutputConvertOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dff2c0
