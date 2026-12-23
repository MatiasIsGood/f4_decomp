// src/f4staging/f4blk_141e00000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141e012b0
namespace f4m_141e012b0 {
// FUN_141e012b0: finishes a loaded hclSimulateOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e012b0 {
    NameString_141e012b0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e012b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 1; }
    virtual ~hclSimulateOperator();
};

void FUN_141e012b0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclSimulateOperator(a_flag);
}
}   // namespace f4m_141e012b0

// @f4 0x141e01300
namespace f4m_141e01300 {
// FUN_141e01300: returns the vtable of hclSimulateOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01300 {
    NameString_141e01300(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e01300 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSimulateOperator : public hclOperator {
public:
    hclSimulateOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSimulateOperator();
};

const void* FUN_141e01300()
{
    uint64_t buffer[10];
    hclSimulateOperator* object = ::new (buffer) hclSimulateOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e01300

// @f4 0x141e01510
namespace f4m_141e01510 {
// FUN_141e01510: finishes a loaded hclSkinOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01510 {
    NameString_141e01510(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e01510 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 8; }
    virtual ~hclSkinOperator();
};

void FUN_141e01510(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclSkinOperator(a_flag);
}
}   // namespace f4m_141e01510

// @f4 0x141e01560
namespace f4m_141e01560 {
// FUN_141e01560: returns the vtable of hclSkinOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e01560 {
    NameString_141e01560(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e01560 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclSkinOperator : public hclOperator {
public:
    hclSkinOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclSkinOperator();
};

const void* FUN_141e01560()
{
    uint64_t buffer[16];
    hclSkinOperator* object = ::new (buffer) hclSkinOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e01560
