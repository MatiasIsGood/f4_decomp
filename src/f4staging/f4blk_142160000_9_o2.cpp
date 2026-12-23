// src/f4staging/f4blk_142160000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142169010
namespace f4m_142169010 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142169010(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142169010

// @f4 0x142169070
namespace f4m_142169070 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    unsigned char m_pad[8];
};
class ConstStringHashFn;
}
}
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSet
{
public:
    ~HashSet();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ConstStringKey;
typedef const GFx::AS3::ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, GFx::AS3::Instances::fl::ConstStringHashFn> ConstStringNode;
typedef HashsetCachedNodeEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

// src: PC_PDB_2019 0x142169070
template <>
HashSet<ConstStringNode, ConstStringNode::NodeHashF, ConstStringNode::NodeAltHashF,
         AllocatorGH<ConstStringKey, 328>, ConstStringEntry>::~HashSet()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ConstStringKey, 328>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142169070

// @f4 0x1421690e0
namespace f4m_1421690e0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1421690e0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1421690e0

// @f4 0x142169140
namespace f4m_142169140 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* DAT_146577eb0;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            DAT_146577eb0->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    unsigned char m_pad[8];
};
class ConstStringHashFn;
}
}
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ConstStringKey;
typedef const GFx::AS3::ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, GFx::AS3::Instances::fl::ConstStringHashFn> ConstStringNode;
typedef HashsetCachedNodeEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

// src: PC_PDB_2019 0x142169140
template <>
HashSetBase<ConstStringNode, ConstStringNode::NodeHashF, ConstStringNode::NodeAltHashF,
             AllocatorGH<ConstStringKey, 328>, ConstStringEntry>::~HashSetBase()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ConstStringKey, 328>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_142169140

// @f4 0x1421691a0
namespace f4m_1421691a0 {
// src: PC_PDB_2019 0x1421691a0
// Scaleform HashSetBase<HashNode<UInt64, AS3::Value>>::~HashSetBase: releases the values of all used entries, marks
// them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* V1;
    void* V2;
};
}
}

template <class C>
class FixedSizeHash
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 2> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace f4m_1421691a0

// @f4 0x142169240
namespace f4m_142169240 {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* ptr);
};

extern MemoryHeap* DAT_146577eb0;

struct GlobalHeap
{
    static MemoryHeap& get() { return *DAT_146577eb0; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedEntry {};

namespace GFx { namespace AS3 {

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();

    struct HashFunctor {};

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

} }

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    GFx::AS3::Value value;          // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x142169240
template <>
HashSetBase<GFx::AS3::Value, GFx::AS3::Value::HashFunctor, GFx::AS3::Value::HashFunctor,
            AllocatorGH<GFx::AS3::Value, 2>, HashsetCachedEntry<GFx::AS3::Value, GFx::AS3::Value::HashFunctor> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~Value();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace f4m_142169240

// @f4 0x142169300
namespace f4m_142169300 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142169300(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142169300

// @f4 0x142169640
namespace f4m_142169640 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VM
{
    char pad00[0xa8];
    bool HandleException;           // 0xa8
};

union V1U
{
    int32_t VInt;
    uint32_t VUInt;
    double VNumber;
    void* VObj;
};

union V2U
{
    void* VObj;
};

struct VStruct
{
    VStruct() {}
    VStruct(uint32_t v) { _1.VUInt = v; }
    V1U _1;
    V2U _2;
};

struct Value
{
    enum KindType { kUInt = 3 };
    void SetKind(KindType k) { Flags = (Flags & ~0x1cu) | k; }
    void AssignUnsafe(uint32_t v)
    {
        SetKind(kUInt);
        value = VStruct(v);
    }

    uint32_t Flags;                 // 0x00
    uint32_t pad04;
    void* Bonus;                    // 0x08
    VStruct value;                  // 0x10
};

template <class T>
class UnboxArgV0
{
public:
    ~UnboxArgV0() throw();

    VM& Vm;
    Value& Result;
    T r;
};

// src: PC_PDB_2019 0x142169640
template <>
UnboxArgV0<unsigned long>::~UnboxArgV0() throw()
{
    if (!Vm.HandleException)
    {
        Value& result = Result;
        result.AssignUnsafe(r);
    }
}

}}}
}   // namespace f4m_142169640

// @f4 0x142169680
namespace f4m_142169680 {
// src: PC_PDB_2019 0x142169680
// Scaleform AS3 UnboxArgV0<double>'s destructor: unless the VM is handling an exception, stores the returned number
// into the result value (kind set to number, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum KindType
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double VNumber;
        void* VPtr;
    };

    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.VNumber = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <>
UnboxArgV0<double>::~UnboxArgV0()
{
    if (!vm.IsException())
        BoxArgV(result, r);
}
}
}
}
}   // namespace f4m_142169680

// @f4 0x142169b20
namespace f4m_142169b20 {
// src: PC_PDB_2019 0x142169b20
// Scaleform AS3 UnboxArgV0<bool>'s destructor: unless the VM is handling an exception, stores the returned bool into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <>
UnboxArgV0<bool>::~UnboxArgV0()
{
    if (!vm.IsException())
        BoxArgV(result, r);
}
}
}
}
}   // namespace f4m_142169b20

// @f4 0x142169bd0
namespace f4m_142169bd0 {
// src: PC_PDB_2019 0x142169bd0
// Scaleform AS3 UnboxArgV1<long, Scaleform::GFx::AS3::Value const&>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    A0 a0;
};

template <>
UnboxArgV1<long, Scaleform::GFx::AS3::Value const&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_142169bd0

// @f4 0x142169c60
namespace f4m_142169c60 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VMState_142169c60
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ValueData_142169c60
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct Value_142169c60
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ValueData_142169c60 data;

    void SetNumber(double value)
    {
        ValueData_142169c60 temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

template<class T>
class UnboxArgV0_169c60
{
public:
    VMState_142169c60* vm;
    Value_142169c60* result;
};

template<class T0, class T1>
class UnboxArgV1_169c60 : public UnboxArgV0_169c60<T0>
{
public:
    T1 a0;
    ~UnboxArgV1_169c60();
};

// src: PC_PDB_2019 0x142169c60
template<>
UnboxArgV1_169c60<double, double>::~UnboxArgV1_169c60()
{
    if (!this->vm->exceptionRaised)
        this->result->SetNumber(a0);
}

}}}
}   // namespace f4m_142169c60

// @f4 0x142169ca0
namespace f4m_142169ca0 {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VMState_142169ca0
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ValueData_142169ca0
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct Value_142169ca0
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ValueData_142169ca0 data;

    void SetNumber(double value)
    {
        ValueData_142169ca0 temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

template<class T>
class UnboxArgV0_169ca0
{
public:
    VMState_142169ca0* vm;
    Value_142169ca0* result;
};

template<class T0, class T1>
class UnboxArgV1_169ca0 : public UnboxArgV0_169ca0<T0>
{
public:
    T1 a0;
    ~UnboxArgV1_169ca0();
};

// src: PC_PDB_2019 0x142169ca0
template<>
UnboxArgV1_169ca0<double, double>::~UnboxArgV1_169ca0()
{
    if (!this->vm->exceptionRaised)
        this->result->SetNumber(a0);
}

}}}
}   // namespace f4m_142169ca0

// @f4 0x142169ce0
namespace f4m_142169ce0 {
struct Object_169ce0;
struct Object2_169ce0;
struct Object3_169ce0;

struct Object_169ce0
{
    Object2_169ce0* m0;
    void* m8;
    Object3_169ce0* m10;
};

struct Object2_169ce0
{
    uint8_t pad0[0xa8];
    unsigned char ma8;
};

struct Object3_169ce0
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void* FUN_142081560(void*, void*);
extern "C" void* FUN_1420c6790(void*);

// src: PC_PDB_2019 0x142169ce0
void FUN_142169ce0(Object_169ce0* apArg1)
{
    if (apArg1->m0->ma8 == 0)
    {
        void* value4 = apArg1->m8;
        Object3_169ce0* value3 = apArg1->m10;
        if (value3 != 0)
        {
            value3->m20 = (value3->m20 + 1) & 0x8fbfffff;
        }
        FUN_142081560(value4, value3);
        if (value3 != 0)
        {
            if ((((unsigned __int64)value3) & 1) == 0)
            {
                if ((value3->m20 & 0x3fffff) != 0)
                {
                    value3->m20 = value3->m20 - 1;
                    FUN_1420c6790(value3);
                }
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object3_169ce0*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value8 = apArg1->m10;
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            FUN_1420c6790(value8);
            return;
        }
    }
}
}   // namespace f4m_142169ce0

// @f4 0x142169d80
namespace f4m_142169d80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* FUN_142081560(void*, void*);
void* FUN_1420c6790(void*);

void FUN_142169d80(Object* apArg1)
{
    if (apArg1->m0->ma8 == 0)
    {
        void* value4 = apArg1->m8;
        Object3* value3 = apArg1->m10;
        if ((&apArg1->m10)[0] != 0)
        {
            void* value = apArg1->m8;
            void* value2 = apArg1->m10;
            apArg1->m10->m20 = (apArg1->m10->m20 + 1) & 0x8fbfffff;
            value3 = (Object3*)value2;
            value4 = value;
        }
        FUN_142081560(value4, value3);
        if ((value3 != 0 && (((unsigned __int64)value3) & 1) == 0) && (value3->m20 & 0x3fffff) != 0)
        {
            value3->m20 = value3->m20 - 1;
            FUN_1420c6790(value3);
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object3*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value8 = (&apArg1->m10)[0];
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            FUN_1420c6790(value8);
            return;
        }
    }
}
}   // namespace f4m_142169d80

// @f4 0x142169e20
namespace f4m_142169e20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    void* m8; // +0x8
    Object4* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void FUN_142081530(void*, void*);
void FUN_1420c6790(void*);
void FUN_1421aca00(void*);

void FUN_142169e20(Object* apArg1)
{
    void* value = apArg1->m18;
    if (--apArg1->m18->m18 == 0)
    {
        FUN_1421aca00(value);
    }
    if (apArg1->m0->ma8 == 0)
    {
        Object4* value5 = apArg1->m10;
        void* value6 = apArg1->m8;
        if (apArg1->m10 != 0)
        {
            void* value3 = apArg1->m8;
            void* value4 = apArg1->m10;
            apArg1->m10->m20 = (apArg1->m10->m20 + 1) & 0x8fbfffff;
            value5 = (Object4*)value4;
            value6 = value3;
        }
        FUN_142081530(value6, value5);
        if ((value5 != 0 && (((unsigned __int64)value5) & 1) == 0) && (value5->m20 & 0x3fffff) != 0)
        {
            value5->m20 = value5->m20 - 1;
            FUN_1420c6790(value5);
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object4*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value10 = apArg1->m10;
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            FUN_1420c6790(value10);
            return;
        }
    }
}
}   // namespace f4m_142169e20

// @f4 0x142169f80
namespace f4m_142169f80 {
extern "C" void FUN_142081560(void* value, void* object);
extern "C" void FUN_1420c6790(void* object);

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl {
class XML
{
public:
    uint8_t pad0[0x20];
    uint32_t RefCount;
};
}}

class VM
{
public:
    uint8_t pad0[0xa8];
    uint8_t HandleException;
};

template <class T>
class SPtr_169f80
{
public:
    T* pObject;
};

class Value;

class UnboxArgV1_169f80
{
public:
    ~UnboxArgV1_169f80();
    VM* vm;
    Value* result;
    SPtr_169f80<Instances::fl::XML> value;
    const Value* source;
};

// src: PC_PDB_2019 0x142169f80
UnboxArgV1_169f80::~UnboxArgV1_169f80()
{
    if (vm->HandleException == 0)
    {
        Value* resultValue = result;
        Instances::fl::XML* object = value.pObject;
        if (object != 0)
        {
            object->RefCount = (object->RefCount + 1) & 0x8fbfffff;
        }
        FUN_142081560(resultValue, object);
        if (object != 0)
        {
            if ((((uintptr_t)object) & 1) == 0)
            {
                if ((object->RefCount & 0x3fffff) != 0)
                {
                    object->RefCount = object->RefCount - 1;
                    FUN_1420c6790(object);
                }
            }
        }
    }
    Instances::fl::XML* old = value.pObject;
    if (old != 0)
    {
        if ((((uintptr_t)old) & 1) != 0)
        {
            value.pObject = (Instances::fl::XML*)((uint8_t*)old - 1);
            return;
        }
        if ((old->RefCount & 0x3fffff) != 0)
        {
            old->RefCount = old->RefCount - 1;
            FUN_1420c6790(old);
        }
    }
}

}}}
}   // namespace f4m_142169f80
