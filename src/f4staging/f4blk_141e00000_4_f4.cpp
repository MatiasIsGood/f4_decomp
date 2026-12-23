// src/f4staging/f4blk_141e00000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141e040e0
namespace f4m_141e040e0 {
// FUN_141e040e0: finishes a loaded hclUpdateAllVertexFramesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e040e0 {
    NameString_141e040e0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e040e0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 12; }
    virtual ~hclUpdateAllVertexFramesOperator();
};

void FUN_141e040e0(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclUpdateAllVertexFramesOperator(a_flag);
}
}   // namespace f4m_141e040e0

// @f4 0x141e04130
namespace f4m_141e04130 {
// FUN_141e04130: returns the vtable of hclUpdateAllVertexFramesOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04130 {
    NameString_141e04130(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e04130 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    hclUpdateAllVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclUpdateAllVertexFramesOperator();
};

const void* FUN_141e04130()
{
    uint64_t buffer[18];
    hclUpdateAllVertexFramesOperator* object = ::new (buffer) hclUpdateAllVertexFramesOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e04130

// @f4 0x141e041a0
namespace f4m_141e041a0 {
// src: PC_PDB_2019 0x141e041a0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;
    uint32_t m_memAndRef;
    uint32_t m_pad0C;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    ~hkStringPtr();
};

class hclOperator : public hkReferencedObject {
public:
    virtual ~hclOperator() {}
    hkStringPtr m_name;                   // +0x10
    uint64_t unk18;                       // +0x18
};

class hclUpdateAllVertexFramesOperator : public hclOperator {
public:
    virtual ~hclUpdateAllVertexFramesOperator();
    hkPodArray<uint16_t> m_unk20;         // +0x20
    hkPodArray<uint8_t> m_unk30;          // +0x30
    hkPodArray<uint16_t> m_unk40;         // +0x40
    hkPodArray<uint32_t> m_unk50;         // +0x50
    hkPodArray<uint32_t> m_unk60;         // +0x60
    hkPodArray<uint32_t> m_unk70;         // +0x70
};

hclUpdateAllVertexFramesOperator::~hclUpdateAllVertexFramesOperator() {
}
}   // namespace f4m_141e041a0

// @f4 0x141e04560
namespace f4m_141e04560 {
// FUN_141e04560: finishes a loaded hclUpdateSomeVertexFramesOperator in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04560 {
    NameString_141e04560(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e04560 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) { type = 13; }
    virtual ~hclUpdateSomeVertexFramesOperator();
};

void FUN_141e04560(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclUpdateSomeVertexFramesOperator(a_flag);
}
}   // namespace f4m_141e04560

// @f4 0x141e045b0
namespace f4m_141e045b0 {
// FUN_141e045b0: returns the vtable of hclUpdateSomeVertexFramesOperator (from a throwaway object built by its finish constructor).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e045b0 {
    NameString_141e045b0(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclOperator();

    uint64_t         unk08;  // 08
    NameString_141e045b0 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclUpdateSomeVertexFramesOperator : public hclOperator {
public:
    hclUpdateSomeVertexFramesOperator(uint32_t a_flag) : hclOperator(a_flag) {}  // (its type store is dropped: this object is thrown away)
    virtual ~hclUpdateSomeVertexFramesOperator();
};

const void* FUN_141e045b0()
{
    uint64_t buffer[24];
    hclUpdateSomeVertexFramesOperator* object = ::new (buffer) hclUpdateSomeVertexFramesOperator(0);
    return *reinterpret_cast<const void* const*>(object);
}
}   // namespace f4m_141e045b0

// @f4 0x141e04b00
namespace f4m_141e04b00 {
// FUN_141e04b00: finishes a loaded hclVolumeConstraint in place (its finish constructor, when there is an object).
// src: RTTI (the vtables it stores); Havok SDK class names and its finish-loaded-object pattern

// The name string of a Havok object. Its out-of-line "finish" constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString_141e04b00 {
    NameString_141e04b00(uint32_t a_flag) { FUN_1414b01b0(a_flag); }

    void FUN_1414b01b0(uint32_t a_flag);  // the string's finish constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet(uint32_t a_flag) : name(a_flag) {}
    virtual ~hclConstraintSet();

    uint64_t         unk08;  // 08
    NameString_141e04b00 name;   // 10
    uint32_t         type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraint : public hclConstraintSet {
public:
    hclVolumeConstraint(uint32_t a_flag) : hclConstraintSet(a_flag) { type = 6; }
    virtual ~hclVolumeConstraint();
};

void FUN_141e04b00(void* a_object, uint32_t a_flag)
{
    ::new (a_object) hclVolumeConstraint(a_flag);
}
}   // namespace f4m_141e04b00
