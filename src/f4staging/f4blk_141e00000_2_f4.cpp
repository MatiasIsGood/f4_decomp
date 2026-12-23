// src/f4staging/f4blk_141e00000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141e02180
namespace f4m_141e02180 {
// FUN_141e02180: finishes a loaded hclStandardLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02180 {
    NameString_141e02180(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e02180 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 1; }
    virtual ~hclStandardLinkConstraintSet();
};

void FUN_141e02180(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclStandardLinkConstraintSet(a_flag);
}
}   // namespace f4m_141e02180

// @f4 0x141e021d0
namespace f4m_141e021d0 {
// FUN_141e021d0: returns the vtable of hclStandardLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e021d0 {
    NameString_141e021d0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e021d0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSet : public hclConstraintSet {
public:
    hclStandardLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclStandardLinkConstraintSet();
};

const void* FUN_141e021d0()
{
    uint64_t buffer[5];
    hclStandardLinkConstraintSet* object = ::new (buffer) hclStandardLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e021d0

// @f4 0x141e02580
namespace f4m_141e02580 {
// FUN_141e02580: finishes a loaded hclStandardLinkConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02580 {
    NameString_141e02580(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e02580 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStandardLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStandardLinkConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 13; }
    virtual ~hclStandardLinkConstraintSetMx();
};

void FUN_141e02580(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclStandardLinkConstraintSetMx(a_flag);
}
}   // namespace f4m_141e02580

// @f4 0x141e02ea0
namespace f4m_141e02ea0 {
// FUN_141e02ea0: finishes a loaded hclStretchLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02ea0 {
    NameString_141e02ea0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e02ea0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 2; }
    virtual ~hclStretchLinkConstraintSet();
};

void FUN_141e02ea0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclStretchLinkConstraintSet(a_flag);
}
}   // namespace f4m_141e02ea0

// @f4 0x141e02ef0
namespace f4m_141e02ef0 {
// FUN_141e02ef0: returns the vtable of hclStretchLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e02ef0 {
    NameString_141e02ef0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e02ef0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclStretchLinkConstraintSet();
};

const void* FUN_141e02ef0()
{
    uint64_t buffer[5];
    hclStretchLinkConstraintSet* object = ::new (buffer) hclStretchLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e02ef0
