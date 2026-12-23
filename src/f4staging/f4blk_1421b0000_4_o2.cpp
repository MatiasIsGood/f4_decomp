// src/f4staging/f4blk_1421b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x1421b4060
namespace f4m_1421b4060 {
// src: PC_PDB_2019 0x1421b4060 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
    };

    extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (struct: a heap address given by an address inside it)
    struct MemAddressPtr
    {
        MemAddressPtr(const void* p) : Ptr(p) {}

        const void* Ptr;
    };

    // src: PDB 1.10.155 (Free, AllocAutoHeap)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }

        static void* AllocAutoHeap(const void* addr, UPInt size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(addr, size, &info);
        }
    };

    // src: PDB 1.10.155 (class template; the new operators that take a heap address, and the delete operators)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(UPInt sz, MemAddressPtr adr)
        {
            return Memory::AllocAutoHeap(adr.Ptr, sz, AllocInfo(Id, 0, 0));
        }

        static void operator delete(void* p) { Memory::Free(p); }
        static void operator delete(void* p, MemAddressPtr) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template; the allocator of the global heap for plain data)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }

        // a plain value is stored by assignment
        static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
    };

    // src: PDB 1.10.155 (class template, members, Reserve, ResizeNoConstruct)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }

            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(this, Size + 1);
            AllocT::Construct(Data + Size - 1, val);
        }

        T* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (class template, the array of plain data in the global heap: the constructor, the destructor, GetSize,
    // Reserve, PushBack, PopBack, Back, operator[])
    template <class T, int Id, class PolicyT>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD()
        {
            Data.Data = 0;
            Data.Size = 0;
            Data.Policy.Capacity = 0;
        }

        ~ArrayLH_POD() { AllocatorLH_POD<T, Id>::Free(Data.Data); }

        UPInt GetSize() const { return Data.Size; }

        void Reserve(UPInt newCapacity)
        {
            if (newCapacity > Data.Policy.GetCapacity())
                Data.Reserve(this, newCapacity);
        }

        void PushBack(const T& val) { Data.PushBack(val); }

        void PopBack(UPInt count = 1) { Data.ResizeNoConstruct(this, Data.Size - count); }

        T& Back() { return Data.Data[Data.Size - 1]; }

        ArrayDataBase<T, AllocatorLH_POD<T, Id>, PolicyT> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                // src: PDB 1.10.155 (the 30-bit variable-length read of the byte stream)
                template <class T>
                int ReadU30(const T*& cp);

                // src: PDB 1.10.155 (the read of a signed value out of the byte stream)
                inline bool Read(const unsigned char*& ptr, long& v)
                {
                    v = ReadU30(ptr);
                    return true;
                }

                // src: PDB 1.10.155 (class, members Kind and ValueIndex, the constructor)
                class ValueDetail
                {
                public:
                    ValueDetail() : Kind(0), ValueIndex(-1) {}

                private:
                    unsigned char Kind;
                    long ValueIndex;
                };

                // src: PDB 1.10.155 (class, members kind, name_ind, SlotId, Ind, default_value and meta_info, the constructor,
                // the nested MetaInfo with its list of indices)
                class TraitInfo : public NewOverrideBase<338>
                {
                public:
                    TraitInfo() : name_ind(-1), SlotId(-1), Ind(-1) {}

                    class MetaInfo : public NewOverrideBase<338>
                    {
                    private:
                        ArrayLH_POD<long, 338, ArrayDefaultPolicy> info;
                    };

                private:
                    friend class Reader;

                    unsigned char kind;
                    long name_ind;
                    long SlotId;
                    long Ind;
                    ValueDetail default_value;
                    MetaInfo meta_info;
                };

                // src: PDB 1.10.155 (class, member TraitInfos)
                class TraitTable : public NewOverrideBase<338>
                {
                private:
                    friend class Reader;

                    ArrayLH_POD<TraitInfo*, 338, ArrayDefaultPolicy> TraitInfos;
                };

                // src: PDB 1.10.155 (class, member CP, the reads, the out-of-line read of a trait)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> ObjectTraits;

                    bool ReadTraits(TraitTable& t, ObjectTraits& obj_traits);

                    bool Read(TraitInfo& obj);

                private:
                    unsigned char unknown008[0x8];
                    const unsigned char* CP;

                    bool Read(long& v) { return Abc::Read(CP, v); }
                };

                // src: PC_PDB_2019 0x1421b4060 (function name, parameter names)
                // written after the Scaleform GFx 4.3 source
                bool Reader::ReadTraits(TraitTable& t, ObjectTraits& obj_traits)
                {
                    bool result = true;

                    long count = 0;
                    result = result && Read(count);

                    obj_traits.Reserve(count);
                    t.TraitInfos.Reserve(t.TraitInfos.GetSize() + count);
                    for (int i = 0; i < count; ++i)
                    {
                        obj_traits.PushBack(static_cast<long>(t.TraitInfos.GetSize()));
                        t.TraitInfos.PushBack(new (MemAddressPtr(static_cast<void*>(this))) TraitInfo());

                        result = result && Read(*t.TraitInfos.Back());
                        if (!result)
                        {
                            obj_traits.PopBack();
                            delete t.TraitInfos.Back();
                            t.TraitInfos.PopBack();
                            break;
                        }
                    }

                    return result;
                }
            }
        }
    }
}
}   // namespace f4m_1421b4060

// @f4 0x1421b47f0
namespace f4m_1421b47f0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MetadataInfo
{
public:
    class Item
    {
    public:
        long KeyInd;
        long ValueInd;
    };
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b47f0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Abc::MetadataInfo::Item*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::MetadataInfo::Item) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::MetadataInfo::Item*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::MetadataInfo::Item) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421b47f0

// @f4 0x1421b4890
namespace f4m_1421b4890 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b4890
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::GFx::AS3::Abc::ValueDetail*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::ValueDetail) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::ValueDetail*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::ValueDetail) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421b4890

// @f4 0x1421b4ad0
namespace f4m_1421b4ad0 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { namespace AS3 { namespace Abc { namespace MetadataInfo { class Item; } } } }

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1421b4ad0
template<>
void ArrayDataBase<GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_1421b4ad0

// @f4 0x1421b4b30
namespace f4m_1421b4b30 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b4b30
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1421b4b30

// @f4 0x1421b4d60
namespace f4m_1421b4d60 {
struct Container_1421b4d60 {
    uint8_t* data; 
};

int64_t FUN_1421b50c0(Container_1421b4d60* self);

void* FUN_1421b4d60(Container_1421b4d60* self)
{
    int64_t index = FUN_1421b50c0(self);
    if (index >= 0)
        return self->data + (index * 5) * 8 + 0x20;
    return 0;
}
}   // namespace f4m_1421b4d60

// @f4 0x1421b4d90
namespace f4m_1421b4d90 {
// src: PC_PDB_2019 0x1421b4d90

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class StringDataPtr
{
public:
    const char* pData;
    UPInt       Size;
};

template<class C>
class FixedSizeHash
{
public:
    UPInt operator()(const C& data) const;
};

template<class C, int SID>
struct AllocatorGH
{
    enum { StatId = SID };

    static void* Alloc(UPInt size);
    static void  Free(void* ptr);
};

// Node for Hash - necessary so that Hash can delegate its implementation
// to HashSet.
template<class C, class U, class HashF>
struct HashNode
{
    typedef HashNode<C, U, HashF>   SelfType;
    typedef C                       FirstType;
    typedef U                       SecondType;

    C   First;
    U   Second;

    // NodeRef is used to allow passing of elements into HashSet
    // without using a temporary object.
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        NodeRef(const NodeRef& src)     : pFirst(src.pFirst), pSecond(src.pSecond) { }

        // Enable computation of ghash_node_hashf.
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
        // Necessary conversion to allow HashNode::operator == to work.
        operator const C& () const              { return *pFirst; }
    };

     HashNode(const HashNode& src) : First(src.First), Second(src.Second)    { }
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    void operator = (const NodeRef& src)  { First  = *src.pFirst; Second = *src.pSecond; }

    template<class K>
    bool operator == (const K& src) const   { return (First == src); }

    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    inline UPInt GetHash() const           { return HashF()(First); }

    // Hash functors used with this node. A separate functor is used for
    // alternative key lookup so that it does not need to access the
    // '.First' element.
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};

// Hash table Entry type that caches the Entry hash value for nodes, so that it
// does not need to be re-computed during access.
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    // Internal chaining for collisions.
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;

    HashsetCachedNodeEntry()
        : NextInChain(-2) { }
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e)
        : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) { }
    HashsetCachedNodeEntry(const C& key, SPInt next)
        : NextInChain(next), Value(key) { }
    HashsetCachedNodeEntry(const typename C::NodeRef& keyRef, SPInt next)
        : NextInChain(next), Value(keyRef) { }

    bool    IsEmpty() const            { return NextInChain == -2;  }
    bool    IsEndOfChain() const       { return NextInChain == -1;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { return HashValue; }
    void    SetCachedHash(UPInt hashValue)        { HashValue = hashValue; }

    void    Clear()
    {
        Value.~C();
        NextInChain = -2;
    }
    // Free is only used from dtor of hash; Clear is used during regular operations.
    void    Free() { Clear(); }
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    enum { HashMinSize = 8 };

    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;

    HashSetBase() : pTable(0)                       {   }

    // Resize the HashSet table to fit one more Entry.  Often this
    // doesn't involve any action.
    void CheckExpand(void* pmemAddr);

private:
    // Add a new value to the HashSet table, under the specified key.
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

public:

    // Index access helpers.
    Entry& E(UPInt index)
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
        // Entry array follows this structure
        // in memory.
    };
    TableType*  pTable;
};

// Add a new value to the HashSet table, under the specified key.
template<class C, class HashF, class AltHashF, class Allocator, class Entry>
template<class CRef>
void HashSetBase<C, HashF, AltHashF, Allocator, Entry>::add(void* pmemAddr, const CRef& key, UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    UPInt   index        = hashValue;
    Entry*  naturalEntry = &E(index);

    if (naturalEntry->IsEmpty())
    {
        // Put the new Entry in.
        new (naturalEntry) Entry(key, -1);
    }
    else
    {
        // Find a blank spot.
        UPInt blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while(!E(blankIndex).IsEmpty());

        Entry*  blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == index)
        {
            // Collision.  Link into this chain.

            // Move existing list head.
            new (blankEntry) Entry(*naturalEntry);    // placement new, copy ctor

            // Put the new info in the natural Entry.
            naturalEntry->Value       = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            // Existing Entry does not naturally
            // belong in this slot.  Existing
            // Entry must be moved.

            // Find natural location of collided element (i.e. root of chain)
            SPInt collidedIndex = (SPInt)naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                Entry*  e = &E(collidedIndex);
                if (e->NextInChain == (SPInt)index)
                {
                    // Here's where we need to splice.
                    new (blankEntry) Entry(*naturalEntry);
                    e->NextInChain = (SPInt)blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }

            // Put the new data in the natural Entry.
            naturalEntry->Value       = key;
            naturalEntry->NextInChain = -1;
        }
    }

    // Record hash value: has effect only if cached node is used.
    naturalEntry->SetCachedHash(hashValue);
}

typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > NodeType;
typedef Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF>                    NodeEntryType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF,
                               Scaleform::AllocatorGH<int, 2>, NodeEntryType>               NodeSetBaseType;

template void NodeSetBaseType::add<NodeType>(void* pmemAddr, const NodeType& key, Scaleform::UPInt hashValue);

} // namespace Scaleform
}   // namespace f4m_1421b4d90

// @f4 0x1421b4f00
namespace f4m_1421b4f00 {
// src: PC_PDB_2019 0x1421b4f00
// Scaleform/Kernel/SF_MsgFormat.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    void Clear();
    void CheckExpand(void* pheapAddr);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    class StringDataPtr
    {
    public:
        const char* pStr;
        UPInt Size;
    };
}

typedef Scaleform::HashNode<int, Scaleform::StringDataPtr, Scaleform::FixedSizeHash<int> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorGH<int, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;
typedef NodeType::NodeRef KeyType;

template <>
inline void HashSetType::CheckExpand(void* pmemAddr)
{
    if (pTable == 0)
    {
        setRawCapacity(pmemAddr, 8);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

template <>
template <>
void HashSetType::add<KeyType>(void* pmemAddr, const KeyType& key, Scaleform::UPInt hashValue)
{
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;

    pTable->EntryCount++;

    Scaleform::SPInt index = hashValue;
    EntryType* naturalEntry = &(E(index));

    if (naturalEntry->IsEmpty())
    {
        ::new (naturalEntry) EntryType(key, -1);
    }
    else
    {
        Scaleform::SPInt blankIndex = index;
        do
        {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryType* blankEntry = &E(blankIndex);

        if (naturalEntry->GetCachedHash(pTable->SizeMask) == (Scaleform::UPInt)index)
        {
            ::new (blankEntry) EntryType(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        }
        else
        {
            Scaleform::SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
            for (;;)
            {
                EntryType* e = &E(collidedIndex);
                if (e->NextInChain == index)
                {
                    ::new (blankEntry) EntryType(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}   // namespace f4m_1421b4f00
