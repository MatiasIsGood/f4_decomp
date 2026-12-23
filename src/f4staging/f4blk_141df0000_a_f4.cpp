// src/f4staging/f4blk_141df0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x141dfa3b0
namespace f4m_141dfa3b0 {
// FUN_141dfa3b0: finishes a loaded hclCompressibleLinkConstraintSet in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa3b0 {
    NameString_141dfa3b0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141dfa3b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 20; }
    virtual ~hclCompressibleLinkConstraintSet();
};

void FUN_141dfa3b0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclCompressibleLinkConstraintSet(a_flag);
}
}   // namespace f4m_141dfa3b0

// @f4 0x141dfa400
namespace f4m_141dfa400 {
// FUN_141dfa400: returns the vtable of hclCompressibleLinkConstraintSet (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa400 {
    NameString_141dfa400(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141dfa400 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSet : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSet(uint32_t a_flag) : hclConstraintSet(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclCompressibleLinkConstraintSet();
};

const void* FUN_141dfa400()
{
    uint64_t buffer[5];
    hclCompressibleLinkConstraintSet* object = ::new (buffer) hclCompressibleLinkConstraintSet(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141dfa400

// @f4 0x141dfa7a0
namespace f4m_141dfa7a0 {
// FUN_141dfa7a0: finishes a loaded hclCompressibleLinkConstraintSetMx in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141dfa7a0 {
    NameString_141dfa7a0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141dfa7a0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclCompressibleLinkConstraintSetMx : public hclConstraintSet {
public:
    hclCompressibleLinkConstraintSetMx(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 21; }
    virtual ~hclCompressibleLinkConstraintSetMx();
};

void FUN_141dfa7a0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclCompressibleLinkConstraintSetMx(a_flag);
}
}   // namespace f4m_141dfa7a0
