// src/f4staging/f4blk_142170000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x14217f340
namespace f4m_14217f340 {
extern "C" void FUN_1420c6890(void* self);

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        Kind_Undefined = 0,
        Kind_Boolean = 1,
        Kind_SInt = 2,
        Kind_UInt = 3
    };

    struct Extra {
        void* p;
    };

    struct VU {
        union {
            unsigned int UI32;
            void* p[2];
        };
        VU(unsigned int v) : UI32(v) {}
    };

    unsigned int Flags;
    Extra Bonus;
    VU value;

private:
    void ReleaseWeakRef();

public:
    bool IsWeakRef() const throw() {
        return (Flags >> 9) & 1;
    }

    void Release() throw() {
        if ((int)(Flags & 0x1F) > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    void SetUInt32Unsafe(unsigned int v) throw() {
        Flags = (Flags & ~0x1F) | Kind_UInt;
        value = VU(v);
    }

    void SetUInt32(unsigned int v) throw() {
        Release();
        SetUInt32Unsafe(v);
    }
};

namespace Impl {
class SparseArray {
public:
    unsigned __int64 Size;
    char pad[96];

    unsigned __int64 GetSize() const { return Size; }
    void Insert(unsigned __int64 index, unsigned int count, const Value* values);
};
}

namespace Instances {
namespace fl {

class Object {
public:
    char pad[64];
};

class Array : public Object {
public:
    Impl::SparseArray SA;

    // src: PC_PDB_2019 0x14217f340
    void AS3unshift(Value& result, unsigned int argc, const Value* const argv);
};

// src: PC_PDB_2019 0x14217f340
void Array::AS3unshift(Value& result, unsigned int argc, const Value* const argv) {
    SA.Insert(0, argc, argv);
    result.SetUInt32(static_cast<unsigned int>(SA.GetSize()));
}

} // namespace fl
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14217f340

// @f4 0x14217f410
namespace f4m_14217f410 {
struct Record_14217f410
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void FUN_14217f410(const Record_14217f410* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_14217f410

// @f4 0x14217f480
namespace f4m_14217f480 {
// Same code as 0x141654f60 (matched). Original name unknown.

void FUN_1421a0120(void*, void*);

void FUN_14217f480(void* apArg1, void* apArg2)
{
    FUN_1421a0120(apArg2, apArg1);
}
}   // namespace f4m_14217f480

// @f4 0x14217f490
namespace f4m_14217f490 {
struct RefCounted_1421768b0;

struct ScrapItem_14217f490
{
    uint32_t flags;              
    uint8_t unk04[28];           
};

struct RefCounted_14217f490
{
    uint8_t unk00[0x18];         
    int32_t refCount;            
};

struct Local_14217f490
{
    uint64_t unk00;              
    RefCounted_14217f490* item;  
};

void FUN_1420d8800(void* collection, void* value);
void* FUN_14205fb80(void*,uint32_t,void*);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_142080fd0(void*,void*);

void FUN_14217f490(void* unused, void* collection, ScrapItem_14217f490* item, void* owner)
{
    if ((item->flags & 0x1F) != 0x0A)
    {
        Local_14217f490 local;
        void* value = FUN_14205fb80((void*)&local, 0x422, collection);
        FUN_1420d8800(collection, value);

        RefCounted_14217f490* ref = local.item;
        if (--ref->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)ref);
        return;
    }
    return FUN_142080fd0(owner, (void*)item);
}
}   // namespace f4m_14217f490

// @f4 0x14217f4f0
namespace f4m_14217f4f0 {
// Same code as 0x141654f60 (matched). Original name unknown.

void FUN_1421a02a0(void*, void*);

void FUN_14217f4f0(void* apArg1, void* apArg2)
{
    FUN_1421a02a0(apArg2, apArg1);
}
}   // namespace f4m_14217f4f0

// @f4 0x14217f500
namespace f4m_14217f500 {
// Same code as 0x141654f60 (matched). Original name unknown.

void FUN_1421a0320(void*, void*);

void FUN_14217f500(void* apArg1, void* apArg2)
{
    FUN_1421a0320(apArg2, apArg1);
}
}   // namespace f4m_14217f500

// @f4 0x14217f510
namespace f4m_14217f510 {
struct RefCounted_1421768b0;

struct Counted_14217f510
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint32_t count;                 
};

struct Scratch_14217f510
{
    uint32_t type;                  
    uint32_t unk04;                 
    Counted_14217f510* object;      
};

struct SourceValue_14217f510
{
    int32_t bits;                   
    uint32_t unk04;                 
    uint64_t unk08;                 
    uint32_t data;                  
};

struct Destination_14217f510
{
    int32_t bits;                   
    uint32_t unk04;                 
    uint64_t unk08;                 
    Scratch_14217f510 payload;      
};
void* FUN_14205fb80(void*,uint32_t,void*);
extern void FUN_1420d8800(void* target, void* result);
void FUN_1421aca00(RefCounted_1421768b0*);
void FUN_1420c6b30(uint32_t*);
void FUN_1420c6890(uint32_t*);

void FUN_14217f510(void* owner, void* target, SourceValue_14217f510* source, Destination_14217f510* destination)
{
    Scratch_14217f510 scratch;
    uint32_t kind = (uint32_t)source->bits & 0x1f;

    if (kind == 2 || kind == 3)
    {
        int bits = destination->bits;
        uint32_t data = source->data;
        if ((bits & 0x1f) > 9)
        {
            if ((uint8_t)((uint32_t)bits >> 9) & 1)
                FUN_1420c6b30((uint32_t*)destination);
            else
                FUN_1420c6890((uint32_t*)destination);
        }
        destination->bits &= 0xffffffe2u;
        destination->bits |= 2;
        scratch.type = data;
        destination->payload = scratch;
    }
    else
    {
        void* result = FUN_14205fb80((void*)&scratch, 0x3ec, target);
        FUN_1420d8800(target, result);
        Counted_14217f510* counted = scratch.object;
        if (--counted->count != 0)
            return;
        FUN_1421aca00((RefCounted_1421768b0*)counted);
    }
}
}   // namespace f4m_14217f510

// @f4 0x14217f5c0
namespace f4m_14217f5c0 {
struct RefCounted_1421768b0;

struct RefCounted_14217f5c0
{
    uint64_t unk00;                
    uint64_t unk08;                
    uint64_t unk10;                
    int32_t refCount;              
};

struct Local_14217f5c0
{
    uint32_t value;                
    uint32_t unk04;                
    RefCounted_14217f5c0* object;  
};

struct Source_14217f5c0
{
    int32_t bits;                  
    uint32_t unk04;                
    uint64_t unk08;                
    uint32_t value;                
};

struct Variant_14217f5c0
{
    int32_t bits;                  
    uint32_t unk04;                
    uint64_t unk08;                
    Local_14217f5c0 data;          
};
void* FUN_14205fb80(void*,uint32_t,void*);
void FUN_1420d8800(void* arg, void* result);
void FUN_1420c6b30(uint32_t*);
void FUN_1420c6890(uint32_t*);
void FUN_1421aca00(RefCounted_1421768b0*);

static inline void Release_14217f5c0(Variant_14217f5c0* variant, int32_t bits)
{
    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            FUN_1420c6b30((uint32_t*)variant);
        else
            FUN_1420c6890((uint32_t*)variant);
    }
}

void FUN_14217f5c0(void* context, void* arg, Source_14217f5c0* source, Variant_14217f5c0* variant)
{
    Local_14217f5c0 local;
    uint32_t type = source->bits & 0x1f;
    if (type == 2 || type == 3) {
        int32_t bits = variant->bits;
        uint32_t value = source->value;
        Release_14217f5c0(variant, bits);
        variant->bits = (variant->bits & ~0x1f) | 3;
        local.value = value;
        variant->data = local;
    } else {
        void* result = FUN_14205fb80((void*)&local, 0x3ec, arg);
        FUN_1420d8800(arg, result);
        RefCounted_14217f5c0* object = local.object;
        if (--object->refCount == 0)
            FUN_1421aca00((RefCounted_1421768b0*)object);
    }
}
}   // namespace f4m_14217f5c0

// @f4 0x14217f680
namespace f4m_14217f680 {
namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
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
    const char* pChar;
};

class ConstStringHashFn;
}
}
}
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF;
    struct NodeAltHashF;

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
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

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key, size_t hashValue)
    {
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key, size_t hashValue)
    {
        BaseType::Add(this, key, hashValue);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    void Add(const C& key, const U& value);

    Container mHash;
};

typedef GFx::AS3::Instances::fl::ConstStringKey AddKey;
typedef const GFx::AS3::ClassInfo* AddValue;
typedef GFx::AS3::Instances::fl::ConstStringHashFn AddHashF;
typedef AllocatorGH<AddKey, 328> AddAllocator;
typedef HashNode<AddKey, AddValue, AddHashF> AddNode;
typedef HashsetCachedNodeEntry<AddNode, AddNode::NodeHashF> AddEntry;
typedef HashSet<AddNode, AddNode::NodeHashF, AddNode::NodeAltHashF, AddAllocator, AddEntry> AddSet;

// src: PC_PDB_2019 0x14217f680
template <>
void Hash<AddKey, AddValue, AddHashF, AddAllocator, AddNode, AddEntry, AddSet>::Add(
    const AddKey& key, const AddValue& value)
{
    const char* chars = key.pChar;
    AddNode::NodeRef e;
    e.pFirst = &key;
    e.pSecond = &value;
    const size_t length = strlen(chars);
    mHash.Add(e, String::BernsteinHashFunction(chars, length));
}
}
}   // namespace f4m_14217f680

// @f4 0x14217f6d0
namespace f4m_14217f6d0 {
// src: PC_PDB_2019 0x14217f6d0
namespace Scaleform {

class ASStringNode_14217f6d0;

namespace GFx {

class ASString
{
public:
    bool operator==(const ASString& rhs) const { return pNode == rhs.pNode; }
    ASStringNode_14217f6d0* pNode;
};

namespace AS3 {

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        FUN_1420c6790();
    }
    void FUN_1420c6790() const throw(); // RefCountBaseGC<328>::ReleaseInternal
    char pad00[0x20];
    unsigned int RefCount;       // +0x20
    unsigned int pad24;
};

template <class T> class SPtr
{
public:
    SPtr(T* p) : pObject(p) { if (p) p->AddRef(); }
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr()
    {
        if (pObject && ((unsigned __int64)pObject & 1) == 0)
            pObject->Release();
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
};

namespace Instances { namespace fl {
class Namespace : public GASRefCountBase
{
public:
    __int64 Kind : 4;            // +0x28
    unsigned __int64 IsInterface : 1;
    void* VMRef;                 // +0x30
    ASString Uri;                // +0x38
};
} }

template <class T> class ArrayDH_14217f6d0
{
public:
    void FUN_14219cb80(const void* pheapAddr, unsigned __int64 newSize) throw(); // ArrayDataBase<...>::ResizeNoConstruct
    unsigned __int64 GetSize() const { return Size; }
    T& operator[](unsigned __int64 i) { return Data[i]; }
    void PushBack(const T& val)
    {
        FUN_14219cb80(pHeap, Size + 1);
        T* p = Data + Size - 1;
        if (p)
            new (p) T(val);
    }
    T* Data;                     // +0x00
    unsigned __int64 Size;       // +0x08
    unsigned __int64 Capacity;   // +0x10
    const void* pHeap;           // +0x18
};

class NamespaceArray
{
public:
    void Add(Instances::fl::Namespace& other, bool checkUnique);
    ArrayDH_14217f6d0<SPtr<Instances::fl::Namespace> > Namespaces;
};

void NamespaceArray::Add(Instances::fl::Namespace& other, bool checkUnique)
{
    if (checkUnique)
    {
        for (unsigned __int64 i = 0; i < Namespaces.GetSize(); ++i)
        {
            const Instances::fl::Namespace& ns = *Namespaces[i];
            if (ns.Uri == other.Uri && ns.Kind == other.Kind)
                return;
        }
    }
    Namespaces.PushBack(SPtr<Instances::fl::Namespace>(&other));
}

} } }
}   // namespace f4m_14217f6d0

// @f4 0x14217f790
namespace f4m_14217f790 {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorLH {};

class MemoryHeap
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Alloc(size_t size, const void* pAllocInfo);
};

namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;
};

class ASString
{
public:
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    char pad00[0x30];
    MemoryHeap* pMemHeap;           // 0x30
};

namespace Instances { namespace fl { class Namespace; class XML; class XMLAttr; } }
namespace InstanceTraits {
class Traits
{
public:
    char pad00[0x80];
    VM* pVM;                        // 0x80
};
}

namespace Instances { namespace fl { class XMLAttr; } }

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
private:
    friend class Instances::fl::XMLAttr;
    void ReleaseInternal() const throw();
};

namespace Instances { namespace fl {

class XMLAttr : public RefCountBaseGC<328>
{
public:
    XMLAttr(InstanceTraits::Traits& t, Namespace& ns, const ASString& n, const ASString& v, XML* parent) throw();
    char pad[0x20 - 4];
    uint32_t refCountFlags;         // 0x20

    void AddRef()
    {
        refCountFlags = (refCountFlags + 1) & 0x8fbfffff;
    }
    void Release()
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
};

} }

template <class T>
class SPtr
{
public:
    explicit SPtr(T* p) throw() : pObject(p) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() throw()
    {
        if (pObject && !((uintptr_t)pObject & 1))
            pObject->Release();
    }
    T* pObject;
};

}}

template<class T, class A, class P>
class ArrayDataBase : public A
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) throw();
    T* Data;
    unsigned __int64 Size;
    P Policy;

    void PushBack(const T& val) throw()
    {
        ResizeNoConstruct(this, Size + 1);
        ::new (Data + Size - 1) T(val);
    }
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    char pad00[0x28];
    InstanceTraits::Traits* pTraits;        // 0x28
    char pad30[0x40];
    ArrayDataBase<SPtr<XMLAttr>, AllocatorLH<SPtr<XMLAttr>, 2>, ArrayDefaultPolicy> Attrs;   // 0x70
};

class XMLElement : public XML
{
public:
    void AddAttr(Namespace& ns, const ASString& n, const ASString& v);
};

// src: PC_PDB_2019 0x14217f790
void XMLElement::AddAttr(Namespace& ns, const ASString& n, const ASString& v)
{
    InstanceTraits::Traits& traits = *pTraits;
    void* mem = traits.pVM->pMemHeap->Alloc(0x60, 0);
    XMLAttr* raw = mem ? new (mem) XMLAttr(traits, ns, n, v, this) : 0;
    SPtr<XMLAttr> attr(raw);
    Attrs.PushBack(attr);
}

}}}}}
}   // namespace f4m_14217f790

// @f4 0x14217fb20
namespace f4m_14217fb20 {
// src: PC_PDB_2019 0x14217fb20 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (struct template, the local-heap array allocator; its members are not used here)
    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct template, members Data, Size and Policy)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        typedef T ValueType;

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (struct template, base, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        void PushBack(const T& val);
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, operator[], PushBack)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        unsigned __int64 GetSize() const { return Data.Size; }
        const ValueType& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        void PushBack(const ValueType& val) { Data.PushBack(val); }

    protected:
        Storage Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (class template, member pV, the constructors, the assignment, the accessors)
    template <class T>
    class Pickable
    {
    public:
        Pickable() : pV(0) {}
        explicit Pickable(T* p) : pV(p) {}

        Pickable& operator=(const Pickable& other)
        {
            pV = other.pV;
            return *this;
        }

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }
        T& operator*() const { return *pV; }

    private:
        T* pV;
    };

    namespace GFx
    {
        struct ASStringNode;

        // src: PDB 1.10.155 (class, base, member pNode)
        class ASString
        {
        public:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Class;
            class Value;
            class VMAbcFile;

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            // src: PDB 1.10.155 (class, base, member RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, the application domain; the library's class registration is called out of line)
            class VMAppDomain
            {
            public:
                void AddClassTrait(const ASString& name, const Instances::fl::Namespace& ns, ClassTraits::Traits* val);
            };

            // src: PDB 1.10.155 (class, member CurrentDomain, GetCurrentAppDomain); the rest is gaps
            class VM
            {
            public:
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

            private:
                unsigned char unknown000[0x1a0];
                SPtr<VMAppDomain> CurrentDomain;
                unsigned char unknown1a8[0x128];
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, the enumeration of binding types)
            class SlotInfo
            {
            public:
                enum BindingType
                {
                    BT_Unknown = 0,
                    BT_ValueArray = 1
                };

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo, GetSlotInfoNum)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                unsigned __int64 GetSlotInfoNum() const { return FirstOwnSlotNum + VArray.GetSize(); }

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases, members FirstOwnSlotInd, FixedValueSlotNumber and pVM, GetVM, AddSlotCPP, AddSlotValueCPP); the rest is gaps
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }

                void AddSlotValueCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr)
                {
                    AddSlotCPP(name, ns, tr, SlotInfo::BT_ValueArray, AbsoluteIndex(FixedValueSlotNumber++), false);
                }

            protected:
                void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* tr, SlotInfo::BindingType dt, AbsoluteIndex offset, bool const_);

            private:
                AbsoluteIndex FirstOwnSlotInd;
                unsigned __int64 FixedValueSlotNumber;
                unsigned char unknown068[0x18];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() { return *pTraits; }
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };

                    // src: PDB 1.10.155 (class, base)
                    class GlobalObject : public Object
                    {
                    };

                    // src: PDB 1.10.155 (class, base, member Values, AddFixedSlotValuePair); the rest is gaps
                    class GlobalObjectCPP : public GlobalObject
                    {
                    public:
                        const SlotInfo& AddFixedSlotValuePair(const ASString& prop_name, Pickable<const Namespace> ns, const ClassTraits::Traits* ctr, const Value& v, unsigned __int64& index);

                    private:
                        unsigned char unknown040[0x70];
                        ArrayLH<Value, 2, ArrayDefaultPolicy> Values;
                        unsigned char unknown0c8[0x18];
                    };

                    // The value and the slot of one fixed class slot are added together; the class's traits are registered in the current application domain
                    // src: PC_PDB_2019 0x14217fb20 (function name, parameter names)
                    // written after the Scaleform GFx 4.3 source
                    const SlotInfo& GlobalObjectCPP::AddFixedSlotValuePair(const ASString& prop_name, Pickable<const Namespace> ns, const ClassTraits::Traits* ctr, const Value& v, unsigned __int64& index)
                    {
                        Values.PushBack(v);
                        Traits& traits = GetTraits();

                        traits.AddSlotValueCPP(prop_name, ns, ctr);

                        GetVM().GetCurrentAppDomain().AddClassTrait(prop_name, *ns, const_cast<ClassTraits::Traits*>(ctr));

                        index = traits.GetSlotInfoNum() - 1;
                        return traits.GetSlotInfo(AbsoluteIndex(index));
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14217fb20

// @f4 0x14217fc00
namespace f4m_14217fc00 {
// Empty stub: returns immediately without touching any state.
void FUN_14217fc00() {
}
}   // namespace f4m_14217fc00
