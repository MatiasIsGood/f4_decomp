// src/f4staging/f4blk_142090000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x142090240
namespace f4m_142090240 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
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

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    static void* Realloc(void* memory, size_t newSize) { return DAT_146577eb0->Realloc(memory, newSize); }

    static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(addr, size, &info);
    }

    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }

    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) ElemT; }

    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

    static void ConstructArray(void* p, size_t count)
    {
        for (size_t i = 0; i < count; ++i)
            Construct(static_cast<ElemT*>(p) + i);
    }

    static void Destruct(ElemT* p) { p->~ElemT(); }

    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }

    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;

    ArrayDataBase() : Data(0), Size(0), Policy() {}

    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }

    size_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        AllocT::Construct(&newData[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;

        if (newSize < oldSize)
        {
            AllocT::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }

    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;

    ArrayBase() : Data() {}
    ArrayBase(MemoryHeap* heap) : Data(heap) {}

    size_t GetSize() const { return Data.Size; }

    void Clear() { Data.Resize(0); }

    void Resize(size_t newSize) { Data.Resize(newSize); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }

    ArrayDataT Data;
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
};

template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };

    static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }

    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }

    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

namespace SIMD
{
namespace SSE
{
// src: PDB 1.10.155 (class, Prefetch, PrefetchObj)
class InstructionSet
{
public:
    // One cache line at the address plus the offset, brought into the second-level cache
    static void Prefetch(const void* p, int offset)
    {
        _mm_prefetch(static_cast<const char*>(p) + offset, _MM_HINT_T1);
    }

    // Every 32-byte line of the object, the last one first (objects up to eight lines)
    template <class T>
    static void PrefetchObj(const T* obj)
    {
        switch ((sizeof(T) - 1) / 32)
        {
        default:
        case 7:
            Prefetch(obj, 7 * 32);
        case 6:
            Prefetch(obj, 6 * 32);
        case 5:
            Prefetch(obj, 5 * 32);
        case 4:
            Prefetch(obj, 4 * 32);
        case 3:
            Prefetch(obj, 3 * 32);
        case 2:
            Prefetch(obj, 2 * 32);
        case 1:
            Prefetch(obj, 1 * 32);
        case 0:
            Prefetch(obj, 0);
        }
    }
};
}

// src: PDB 1.10.155 (the default instruction set)
typedef SSE::InstructionSet IS;
}

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, the string creators;
// CreateConstStringNode stays out of line)
class ASString;

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }

    ASString CreateEmptyString();
    ASString CreateConstString(const char* str);
    ASStringNode* CreateConstStringNode(const char* str, size_t length, unsigned long flags);

private:
    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (the string manager's creators over the built-in string manager's string manager)
inline ASString ASStringManager::CreateEmptyString() { return ASString(&EmptyStringNode); }

inline ASString ASStringManager::CreateConstString(const char* str)
{
    return ASString(CreateConstStringNode(str, strlen(str), 0));
}

namespace AS3
{
template <int Id>
class RefCountCollector;

struct TypeInfo;
extern const TypeInfo DAT_142ebe2d0;   // the verify error's type info (src: PDB 1.10.155)

class Object;
class Traits;
class SlotInfo;
class VM;
class VMAppDomain;
struct ThunkInfo;

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits;
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };

    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();

    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    void Release() const
    {
        if (IsRefCntZero())
            return;

        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }

    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }

    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// GetPtr, AddRef, Release): a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* p = 0) : pObject(p) { AddRef(); }
    ~SPtr() { Release(); }

    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }

    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const;

    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };

    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };

    Value() : Flags(0), Bonus() {}

    // the library declares the copy constructor, the tracer constructors, AddRef and Release
    // force-inlined (SF_INLINE)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }

    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }

    // a number of the machine's integer kind
    __forceinline explicit Value(long v)
        : Flags(kInt)
        , value(v)
    {
    }


    ~Value() { Release(); }

    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }

    // a copy of another value over this one
    void Assign(const Value& other);

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    const Traits& GetTraits() const { return *value.VS._2.pTraits; }

    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }

    static bool IsString(const KindType k) { return k == kString; }
    static bool IsTraits(const KindType k) { return k == kInstanceTraits || k == kClassTraits; }
    bool IsTraits() const { return IsTraits(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

    // a null object or string value
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }

    Object* GetObject() const { return value.VS._1.VObj; }
    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        const ThunkInfo* VThunk;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };

    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    union VU
    {
        VU() {}
        VU(long v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }

        double VNumber;
        VStruct VS;
    };

    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }

    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }

    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }

    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }

    void ReleaseInternal();

    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();

        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;

        SetWeakRef(false);
        SetKind(kUndefined);
    }

    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

//BEGIN 1420c6890
// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an
// object pointer with its low bit set holds no reference: only the bit is cleared)
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* held = value.VS._1.VNs;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        {
            Object* held = value.VS._1.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* held = value.VS._2.VObj;

            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    default:
        break;
    }
}
//END 1420c6890

//BEGIN 142080fd0
// src: PC_PDB_2019 0x142080fd0 (function name, parameter name)
// @f4-second-body 0x142080fd0
// A copy of another value over this one: what it held is let go, the copy's reference is taken
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}
//END 142080fd0
}
}

namespace GFx
{
namespace AS3
{

class Tracer;
class Class;
class VMAbcFile;

// src: PDB 1.10.155 (class, the index of a slot over the whole traits chain; Get is the stored index)
class AbsoluteIndex
{
public:
    AbsoluteIndex(__int64 ind) : Index(ind) {}

    unsigned long Get() const { return static_cast<unsigned long>(Index); }
    bool IsValid() const { return Index >= 0; }

private:
    __int64 Index;
};

// src: PDB 1.10.155 (class, member Index, the constructor from an absolute index, Get)
class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(AbsoluteIndex ind) : Index(ind.Get() + 1) {}

    unsigned long Get() const { return Index; }

private:
    unsigned long Index;
};

// src: PDB 1.10.155 (class, the traits slot table, a gap)
class Slots
{
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class, base, the parent class and the prototype)
class Class : public Object
{
public:
    const ClassTraits::Traits& GetClassTraits() const;

private:
    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

// src: PDB 1.10.155 (class, the virtual table of a traits: GetValue)
class VTable : public NewOverrideBase<331>
{
public:
    const Value& GetRaw(AbsoluteIndex ind) const { return VTMethods[ind.Get()]; }
    Value GetValue(AbsoluteIndex ind) const;

private:
    Traits* pTraits;
    ArrayLH<Value, 331, ArrayDefaultPolicy> VTMethods;
};

// src: PDB 1.10.155 (enumeration, the builtin kinds of traits; the enumerators the tracer tests)
enum BuiltinTraitsType
{
    Traits_Unknown = 0,
    Traits_Vector_object = 11
};

// src: PDB 1.10.155 (class, bases, the members through TraitsType and the accessors the tracer uses)
class Traits : public GASRefCountBase, public Slots
{
public:
    virtual bool IsGlobal() const;

    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }
    bool IsInstanceTraits() const { return (Flags & 0x20) == 0; }
    bool IsInterface() const { return (Flags & 4) != 0; }

    VTable& GetVT() const;
    VMAppDomain& GetAppDomain() const;

private:
    unsigned char unknown058[0x18];
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[0x4c];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base)
class Traits : public AS3::Traits
{
private:
    SPtr<Instances::fl::Namespace> Ns;
};

// src: PDB 1.10.155 (classes, base; the class info and the implemented interfaces are a gap)
class CTraits : public Traits
{
private:
    unsigned char unknown0d0[0x20];
};

class Thunk : public CTraits
{
};

class ThunkFunction : public CTraits
{
};

class MethodInd : public CTraits
{
};

class VTableInd : public CTraits
{
};
}

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits and VTableTraits, the getters)
class Function : public Traits
{
public:
    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
    InstanceTraits::ThunkFunction& GetThunkFunctionTraits() const { return *ThunkFunctionTraits.GetPtr(); }
    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Thunk> ThunkTraits;
    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
    SPtr<InstanceTraits::VTableInd> VTableTraits;
};

// src: PDB 1.10.155 (the traits classes the machine holds)
namespace fl
{
class Object : public Traits
{
};

class Namespace : public Object
{
};

class Boolean : public Object
{
};

class Number : public Object
{
};

class int_ : public Object
{
};

class uint : public Object
{
};

class String : public Object
{
};
}

namespace fl_vec
{
class Vector_int : public fl::Object
{
};

class Vector_uint : public fl::Object
{
};

class Vector_double : public fl::Object
{
};

class Vector_String : public fl::Object
{
};

// src: PDB 1.10.155 (class, base, member EnclosedClassTraits, GetEnclosedClassTraits)
class Vector_object : public fl::Object
{
public:
    const Traits& GetEnclosedClassTraits() const { return *EnclosedClassTraits.GetPtr(); }

private:
    SPtr<const Traits> EnclosedClassTraits;
};
}
}

inline const ClassTraits::Traits& Class::GetClassTraits() const
{
    return *static_cast<const ClassTraits::Traits*>(pTraits.GetPtr());
}

namespace Abc
{
// src: PDB 1.10.155 (enumeration, the multiname kind and its bits)
enum MultinameKind
{
    MN_QName = 0,
    MN_RTQName = 1,
    MN_Invalid = 0x20
};

enum MultinameKindBits
{
    MN_NS_Mask = 3,
    MN_NS_Qualified = 0,
    MN_NS_Runtime = 1,
    MN_NS_Multi = 2,
    MN_NameLate = 4,
    MN_Attr = 8
};

// src: PDB 1.10.155 (class, the OpCode enumeration and the enumerators the tracer's property reads use)
class Code
{
public:
    enum OpCode
    {
        op_pop = 0x29,
        op_callmethod = 0x43,
        op_callsuper = 0x45,
        op_callproperty = 0x46,
        op_callsupervoid = 0x4e,
        op_callpropvoid = 0x4f,
        op_callsupermethod = 0xb9,
        op_callgetter = 0xba,
        op_callsupergetter = 0xbb,
        op_callobject = 0xce
    };
};
}

// src: PDB 1.10.155 (class, members Kind, Obj and Name, the copy constructor, the kind tests)
class Multiname
{
public:
    Multiname(const Multiname& other);

    Abc::MultinameKind GetKind() const { return Kind; }
    Abc::MultinameKindBits getNamespaceBits() const { return static_cast<Abc::MultinameKindBits>(Kind & Abc::MN_NS_Mask); }
    bool IsNameLate() const { return (GetKind() & Abc::MN_NameLate) != 0; }
    bool IsAttr() const { return (GetKind() & Abc::MN_Attr) != 0; }

    bool IsQName() const
    {
        const Abc::MultinameKindBits bits = getNamespaceBits();

        return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
    }

    bool IsRunTime() const { return getNamespaceBits() == Abc::MN_NS_Runtime || IsNameLate(); }
    bool IsAnyNamespace() const { return IsQName() && Obj.GetPtr() == 0; }
    const Value& GetName() const { return Name; }

private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

namespace Abc
{
// src: PDB 1.10.155 (struct, member kind, GetType, the Type enumerators)
struct TraitInfo
{
    enum Type
    {
        tSlot = 0,
        tMethod = 1,
        tGetter = 2,
        tSetter = 3,
        tClass = 4,
        tFunction = 5,
        tConst = 6
    };

    Type GetType() const { return static_cast<Type>(kind & 0xf); }

    unsigned char kind;
    unsigned char unknown001[0x2f];
};
}

// src: PDB 1.10.155 (class, the bind types of a slot, the bit field of the first word, IsCode, IsMethod, the
// indexes of the value)
class SlotInfo
{
public:
    enum BindingType
    {
        BT_Unknown = 0,
        BT_ValueArray = 1,
        BT_Value = 2,
        BT_ObjectAS = 3,
        BT_ObjectCpp = 4,
        BT_Boolean = 5,
        BT_Int = 6,
        BT_UInt = 7,
        BT_Number = 8,
        BT_String = 9,
        BT_ConstChar = 10,
        BT_Code = 11,
        BT_Get = 12,
        BT_Set = 13,
        BT_GetSet = 14
    };

    BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
    bool IsCode() const { return GetBindingType() > BT_ConstChar; }
    bool IsMethod() const { return GetBindingType() == BT_Code; }

    bool IsGetter() const
    {
        const BindingType bt = GetBindingType();
        return bt == BT_Get || bt == BT_GetSet;
    }
    long GetValueInd() const { return ValueInd; }
    AbsoluteIndex GetAValueInd() const { return AbsoluteIndex(ValueInd); }

    // classes live in a global object as value arrays, or are declared as class traits
    bool IsClass() const { return BindType == BT_ValueArray || (TI && TI->GetType() == Abc::TraitInfo::tClass); }
    bool IsClassType() const;
    const ClassTraits::Traits* GetDataType(VM& vm) const;

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x18];
    const Abc::TraitInfo* TI;
};

// src: PDB 1.10.155 (class, members pFile and the gaps)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }

private:
    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    unsigned char unknown030[0x58];
};

namespace TR
{
class State;
}

// src: PDB 1.10.155 (class, member VMRef, GetVM)
class VMFile : public GASRefCountBase
{
public:
    VMAppDomain& GetAppDomain() const { return *AppDomain.GetPtr(); }
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    unsigned char unknown038[0x110];
};

class VMAbcFile : public VMFile
{
};

// src: PDB 1.10.155 (class, the nested Error and the machine's traits: the SPtr members the tracer reads
// through, the accessors of the instance traits of each)
class VM
{
    friend class TR::State;
    friend class Tracer;

public:
    enum ErrorID
    {
        eClassNotFoundError = 1014
    };

    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);

    private:
        VM::ErrorID ID;
        ASString Message;
    };

    // the verify error record is a global type info
    void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

    const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction.GetPtr(); }

    InstanceTraits::Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsBoolean() const { return TraitsBoolean->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNamespace() const { return TraitsNamespace->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull.GetPtr(); }
    InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid.GetPtr(); }
    InstanceTraits::Traits& GetITraitsNumber() const { return TraitsNumber->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsSInt() const { return TraitsInt->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsUInt() const { return TraitsUint->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsString() const { return TraitsString->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorSInt() const { return TraitsVector_int->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorUInt() const { return TraitsVector_uint->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorNumber() const { return TraitsVector_Number->GetInstanceTraits(); }
    InstanceTraits::Traits& GetITraitsVectorString() const { return TraitsVector_String->GetInstanceTraits(); }

private:
    InstanceTraits::Traits& GetFunctReturnType(const Value& func, VMAppDomain& domain);
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    unsigned char unknown000[0x1d8];
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    unsigned char unknown218[0x20];
    SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
    SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
    SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
    SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
    unsigned char unknown258[0x10];
    SPtr<InstanceTraits::Traits> TraitsNull;
    SPtr<InstanceTraits::Traits> TraitsVoid;
    unsigned char unknown278[0x58];
};

// src: PDB 1.10.155 (class, the result of a call whose failure the caller must see: the constructors, the
// destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (the function that finds a fixed slot of a traits by its multiname)
const SlotInfo* FindFixedSlot(VM& vm, const Traits& tr, const Multiname& mn, unsigned __int64& ind, Object* obj);
const ClassTraits::Traits* FindClassTraits(VM& vm, const Multiname& mn, VMAppDomain& appDomain);

// src: PC_PDB_2019 FUN_1420a2eb0 (no map name; PDB 1.10.155: Traits::GetClass() const)
const Class& FUN_1420a2eb0(const Traits* self);

namespace TR
{
// src: PDB 1.10.155 (struct, bases and members the reads use; StackReader, MnReader, ReadMn and ReadMnObject)
class State;

class StackReader
{
public:
    VM& VMRef;
    State& StateRef;
    int Num;
};

class MnReader
{
public:
    VMAbcFile& File;
};

struct ReadArgs : public StackReader
{
    unsigned int GetCallArgsNum() const { return ArgNum; }

    const unsigned int ArgNum;
    ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
    Value FixedArr[8];
};

struct ReadArgsMn : public ReadArgs, public MnReader
{
    Multiname ArgMN;
};

struct ReadArgsMnObject : public ReadArgsMn
{
    const Value ArgObject;
};

// src: PDB 1.10.155 (class, the operand stack, PushOp, and the two readers of types that only the tracer calls)
class State : public NewOverrideBase<2>
{
    friend class AS3::Tracer;

public:
    void PushOp(const Value& v) { OpStack.PushBack(v); }

private:
    InstanceTraits::Traits& GetFunctType(const Value& v) const;
    CheckResult GetPropertyType(const Traits& tr, const SlotInfo& si, Value& type) const;

    Tracer& GetTracer() const { return *pTracer; }
    VMAbcFile& GetFile() const;
    VM& GetVM() const;
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

    Tracer* pTracer;
    unsigned char unknown008[0x30];
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    unsigned char unknown058[0x30];
};
}

// src: PDB 1.10.155 (class, base, members Done, CF and the gaps)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message = 0,
        Output_Error = 1,
        Output_Warning = 2,
        Output_Action = 3
    };

    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType, const char*) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;

private:
    StateType State;
    bool NeedToCheck;
};

class Tracer : private FlashUI
{
    friend class TR::State;

public:
    virtual ~Tracer();
    virtual void Output(OutputMessageType, const char*);
    virtual bool OnOpCode(unsigned __int64);

    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

    const Traits* GetValueTraits(const Value& v, const bool super_tr) const;

private:
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }
    InstanceTraits::Traits& GetObjectType() const { return GetVM().GetITraitsObject(); }
    InstanceTraits::Traits& GetNamespaceType() const { return GetVM().GetITraitsNamespace(); }
    bool IsNamespaceType(const Traits* tr) const { return tr == &GetNamespaceType(); }
    InstanceTraits::Traits& GetBooleanType() const { return GetVM().GetITraitsBoolean(); }
    InstanceTraits::Traits& GetNumberType() const { return GetVM().GetITraitsNumber(); }
    InstanceTraits::Traits& GetSIntType() const { return GetVM().GetITraitsSInt(); }
    InstanceTraits::Traits& GetUIntType() const { return GetVM().GetITraitsUInt(); }
    bool IsNumberType(const Traits* tr) const { return tr == &GetNumberType(); }
    bool IsSIntType(const Traits* tr) const { return tr == &GetSIntType(); }
    bool IsUIntType(const Traits* tr) const { return tr == &GetUIntType(); }
    bool IsNumericType(const Traits* tr) const { return IsSIntType(tr) || IsUIntType(tr) || IsNumberType(tr); }
    InstanceTraits::Traits& GetStringType() const { return GetVM().GetITraitsString(); }
    InstanceTraits::Traits& GetNullType() const { return GetVM().GetITraitsNull(); }
    InstanceTraits::Traits& GetVoidType() const { return GetVM().GetITraitsVoid(); }

    bool IsNotRefCountedType(const Traits* tr) const
    {
        return tr == &GetBooleanType() || tr == &GetVoidType() || tr == &GetNullType() || IsNumericType(tr);
    }
    bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }

    void PushNewOpCode(Abc::Code::OpCode opcode);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2);


    bool EmitCall(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadArgsMnObject& args, const unsigned long mn_index);

    unsigned char unknown010[0x10];
    const CallFrame& CF;
    unsigned char unknown028[0x110];
};


inline VMAbcFile& TR::State::GetFile() const { return GetTracer().GetFile(); }
inline VM& TR::State::GetVM() const { return GetTracer().GetVM(); }




//BEGIN 142082bd0
// Whether a traced value of the given type can be null: the numeric and boolean types hold no null
// src: PC_PDB_2019 0x142082bd0 (function name, parameter name)
// @f4-second-body 0x142082bd0
// written after the Scaleform GFx 4.3 source
Value::TraceNullType Tracer::CanBeNull(const InstanceTraits::Traits& tr) const
{
    return IsNotNullableType(&tr) ? Value::NotNull : Value::NullOrNot;
}
//END 142082bd0

//BEGIN 1420ae590
// The value a vtable slot gives out: a method index becomes a vtable-index value of the table's traits,
// anything else is copied
// src: PC_PDB_2019 0x1420ae590 (function name, parameter name)
// @f4-second-body 0x1420ae590
// written after the Scaleform GFx 4.3 source
Value VTable::GetValue(AbsoluteIndex ind) const
{
    const Value& m = VTMethods[ind.Get()];

    if (m.GetKind() == Value::kMethodInd)
        return Value(static_cast<long>(ind.Get()), *pTraits, Value::kVTableInd);

    return m;
}
//END 1420ae590

//BEGIN 142090240
// The tracer's rewrite of a call through a property name: a method or a getter found on the object's traits is
// called by its slot, a type name is called as a class, anything else is left for the run time
// src: PC_PDB_2019 0x142090240 (function name, parameter name)
// written after the Scaleform GFx 4.3 source
bool Tracer::EmitCall(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadArgsMnObject& args, const unsigned long mn_index)
{
    const bool super_tr = (opcode == Abc::Code::op_callsuper || opcode == Abc::Code::op_callsupervoid);
    const Traits* tr = GetValueTraits(args.ArgObject, super_tr);
    const Multiname& mn = args.ArgMN;
    const unsigned argc = args.GetCallArgsNum();

    // a run-time name, an attribute name and a name in any namespace are left for the run time
    if (!mn.IsRunTime() && !mn.IsAttr() && !(mn.IsQName() && mn.IsAnyNamespace()))
    {
        unsigned __int64 slot_index = 0;
        VM& vm = GetVM();

        if (tr && !tr->IsInterface())
        {
            const SlotInfo* si = FindFixedSlot(vm, *tr, mn, slot_index, 0);

            if (si && si->GetAValueInd().IsValid() && (si->IsMethod() || si->IsGetter()))
            {
                InstanceTraits::Traits& itr = vm.GetFunctReturnType(tr->GetVT().GetValue(si->GetAValueInd()), GetFile().GetAppDomain());

                if (si->IsMethod())
                {
                    Abc::Code::OpCode new_opcode;

                    switch (opcode)
                    {
                    case Abc::Code::op_callsuper:
                    case Abc::Code::op_callsupervoid:
                        new_opcode = Abc::Code::op_callsupermethod;
                        break;
                    default:
                        new_opcode = Abc::Code::op_callmethod;
                        break;
                    }

                    PushNewOpCode(new_opcode, si->GetValueInd(), argc);

                    if (opcode == Abc::Code::op_callpropvoid || opcode == Abc::Code::op_callsupervoid)
                        PushNewOpCode(Abc::Code::op_pop);
                    else
                        st.PushOp(Value(itr, CanBeNull(itr)));

                    return true;
                }
                else if (si->IsGetter())
                {
                    Abc::Code::OpCode new_opcode = opcode;

                    switch (opcode)
                    {
                    case Abc::Code::op_callsuper:
                    case Abc::Code::op_callsupervoid:
                        new_opcode = Abc::Code::op_callsupergetter;
                        break;
                    default:
                        new_opcode = Abc::Code::op_callgetter;
                        break;
                    }

                    // a getter may be called with arguments: they are kept as they are
                    PushNewOpCode(new_opcode, si->GetValueInd(), argc);

                    if (opcode == Abc::Code::op_callpropvoid || opcode == Abc::Code::op_callsupervoid)
                        PushNewOpCode(Abc::Code::op_pop);
                    else
                        st.PushOp(Value(itr, CanBeNull(itr)));

                    return true;
                }
            }
        }

        {
            // a type name may be called
            const ClassTraits::Traits* ctr = FindClassTraits(vm, mn, GetFile().GetAppDomain());

            if (ctr)
            {
                if (tr->IsClassTraits())
                {
                    // the class itself is on the stack: its own call method takes the arguments
                    PushNewOpCode(Abc::Code::op_callobject, argc);

                    if (opcode == Abc::Code::op_callpropvoid || opcode == Abc::Code::op_callsupervoid)
                        PushNewOpCode(Abc::Code::op_pop);
                    else
                    {
                        InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
                        st.PushOp(Value(itr, Value::NotNull));
                    }

                    return true;
                }

                // the type name may be something else: the original call stays, with the precise type
                PushNewOpCode(opcode, mn_index, argc);

                if (opcode != Abc::Code::op_callpropvoid && opcode != Abc::Code::op_callsupervoid)
                {
                    InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
                    st.PushOp(Value(itr, Value::NotNull));
                }

                return true;
            }
        }
    }

    // nothing more can be done: the original call stays and its result is an object that may be null
    PushNewOpCode(opcode, mn_index, argc);

    if (opcode != Abc::Code::op_callpropvoid && opcode != Abc::Code::op_callsupervoid)
        st.PushOp(Value(GetObjectType(), Value::NullOrNot));

    return true;
}
//END 142090240



}
}

}
}   // namespace f4m_142090240

// @f4 0x142090720
namespace f4m_142090720 {
// src: PC_PDB_2019 0x142090720 (function name)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (classes RefCountImplCore and RefCountImpl: the virtual destructor and the volatile count)
    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class RefCountImpl : public RefCountImplCore
    {
    };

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

    // src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
    class Memory
    {
    public:
        static void Free(void* memory) { DAT_146577eb0->Free(memory); }
        static void* Realloc(void* memory, size_t newSize) { return DAT_146577eb0->Realloc(memory, newSize); }

        static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info)
        {
            return DAT_146577eb0->AllocAutoHeap(addr, size, &info);
        }
    };

    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    public:
        static void operator delete(void* ptr) { Memory::Free(ptr); }
    };

    // src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}
        ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}

        size_t GetMinCapacity() const { return 0; }
        size_t GetGranularity() const { return 4; }
        bool NeverShrinking() const { return 0; }

        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

    private:
        size_t Capacity;
    };

    // src: PDB 1.10.155 (class template, the global-heap allocator base: Alloc gives the heap of the array's own address,
    // Free and Realloc go to the global heap)
    template <int Tag>
    class AllocatorBaseLH
    {
    public:
        enum { StatId = Tag };

        static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
        {
            return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
        }

        static void* Realloc(void* p, size_t newSize, const char*, unsigned)
        {
            return Memory::Realloc(p, newSize);
        }

        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Free goes to the global heap)
    template <int Tag>
    class AllocatorBaseDH
    {
    public:
        enum { StatId = Tag };

        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (class template, construction and destruction of movable objects)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* p) { ::new (p) ElemT; }

        static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }

        static void ConstructArray(void* p, size_t count)
        {
            for (size_t i = 0; i < count; ++i)
                Construct(static_cast<ElemT*>(p) + i);
        }

        static void Destruct(ElemT* p) { p->~ElemT(); }

        static void DestructArray(ElemT* p, size_t count)
        {
            p += count - 1;
            for (size_t i = 0; i < count; ++i, --p)
                p->~ElemT();
        }

        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (class template, construction of plain data: a value is stored by assignment)
    template <class ElemT>
    class ConstructorPOD
    {
    public:
        static void Construct(void*) {}

        static void Construct(void* p, const ElemT& source) { *static_cast<ElemT*>(p) = source; }

        static void ConstructArray(void*, size_t) {}

        static void Destruct(ElemT*) {}
        static void DestructArray(ElemT*, size_t) {}

        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct templates, the allocators over those bases)
    template <class ElemT, int Tag>
    struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
    {
    };

    template <class ElemT, int Tag>
    struct AllocatorLH_POD : AllocatorBaseLH<Tag>, ConstructorPOD<ElemT>
    {
    };

    template <class ElemT, int Tag>
    struct AllocatorDH_POD : AllocatorBaseDH<Tag>, ConstructorPOD<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ValueType;
        typedef AllocT AllocatorType;
        typedef PolicyT SizePolicyType;

        ArrayDataBase() : Data(0), Size(0), Policy() {}

        ~ArrayDataBase()
        {
            AllocT::DestructArray(Data, Size);
            AllocT::Free(Data);
        }

        size_t GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* pheapAddr, size_t newCapacity)
        {
            if (Policy.NeverShrinking() && newCapacity < GetCapacity())
                return;

            if (newCapacity < Policy.GetMinCapacity())
                newCapacity = Policy.GetMinCapacity();

            if (newCapacity == 0)
            {
                if (Data)
                {
                    AllocT::Free(Data);
                    Data = 0;
                }
                Policy.SetCapacity(0);
            }
            else
            {
                size_t gran = Policy.GetGranularity();
                newCapacity = (newCapacity + gran - 1) / gran * gran;
                if (Data)
                {
                    if (AllocT::IsMovable())
                    {
                        Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                    }
                    else
                    {
                        ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                        size_t i, s;
                        s = (Size < newCapacity) ? Size : newCapacity;
                        for (i = 0; i < s; ++i)
                        {
                            AllocT::Construct(&newData[i], Data[i]);
                            AllocT::Destruct(&Data[i]);
                        }
                        for (i = s; i < Size; ++i)
                        {
                            AllocT::Destruct(&Data[i]);
                        }
                        AllocT::Free(Data);
                        Data = newData;
                    }
                }
                else
                {
                    Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                }
                Policy.SetCapacity(newCapacity);
            }
        }

        void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
        {
            size_t oldSize = Size;

            if (newSize < oldSize)
            {
                AllocT::DestructArray(Data + newSize, oldSize - newSize);
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        ElemT* Data;
        size_t Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

        void Resize(size_t newSize)
        {
            size_t oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const ElemT& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }
    };

    // src: PDB 1.10.155 (struct template, the array data with a heap pointer)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;

        ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}

        void PushBack(const ElemT& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            AllocT::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, the resizable array over its data)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        typedef typename ArrayDataT::ValueType ValueType;

        ArrayBase() : Data() {}
        ArrayBase(MemoryHeap* heap) : Data(heap) {}

        size_t GetSize() const { return Data.Size; }

        void Clear() { Data.Resize(0); }

        void PushBack(const ValueType& val) { Data.PushBack(val); }

        ValueType& operator[](size_t index) { return Data.Data[index]; }
        const ValueType& operator[](size_t index) const { return Data.Data[index]; }

        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class templates, the arrays of plain data and of movable objects)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
    {
    };

    template <class ElemT, int Tag, class PolicyT>
    class ArrayDH_POD : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >
    {
    public:
        ArrayDH_POD(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >(heap) {}
    };

    template <class ElemT, int Tag, class PolicyT>
    class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
    {
    public:
        ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
    };

    // src: PDB 1.10.155 (class template, member pObject, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

    private:
        T* pObject;
    };

    // src: PDB 1.10.155 (class template and struct, the intrusive list: the links of a node and the sentinel of the list)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class NodeT, class OwnerT>
    class List
    {
    public:
        const NodeT* GetFirst() const { return Root.pNext; }

        ListNode<NodeT> Root;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (class, member pNode, the destructor)
        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            template <int Id>
            class RefCountCollector;

            class Object;
            class Traits;
            class SlotInfo;
            class VM;
            class VMAppDomain;
            struct TypeInfo;

            namespace InstanceTraits
            {
                class Traits;
                class Thunk;
                class ThunkFunction;
                class MethodInd;
                class VTableInd;
            }

            namespace ClassTraits
            {
                class Traits;
                class Function;
                class ClassClass;

                namespace fl
                {
                    class Boolean;
                    class Number;
                    class int_;
                    class uint;
                }
            }

            extern const TypeInfo DAT_142ebe2d0;   // the verify error's type info (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
            // Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
            // count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
            // the PDB lacks the enumerators); the collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                enum States
                {
                    State_InUse = 0,
                    State_InCycle = 1,
                    State_Garbage = 2,
                    State_Root = 3,
                    State_Removed = 4,
                    State_TempInUse = 5
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
            class WeakProxy : public NewOverrideBase<328>
            {
            public:
                void AddRef() const { ++RefCount; }

                void Release() const
                {
                    if (--RefCount == 0)
                        delete this;
                }

                mutable int RefCount;
                GASRefCountBase* pObject;
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                T* pObject;
            };

            // src: PDB 1.10.155 (class, base)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const;

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
            // enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
            // AddRefInternal, Release, ReleaseInternal)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };

                enum TraceNullType
                {
                    NotNull = 0,
                    Null = 1,
                    NullOrNot = 2
                };

                Value() : Flags(0), Bonus() {}

                // the library declares the copy constructor, the tracer constructors, AddRef and Release
                // force-inlined (SF_INLINE)
                __forceinline Value(const Value& other)
                    : Flags(other.Flags)
                    , Bonus(other.Bonus)
                    , value(other.value)
                {
                    other.AddRef();
                }

                __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
                    : Flags(kInstanceTraits)
                    , value(tr)
                {
                    SetTraceNullType(isNull);
                    SetWith(false);
                }

                __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
                    : Flags(kClassTraits)
                    , value(tr)
                {
                    SetTraceNullType(isNull);
                    SetWith(false);
                }

                // a vtable index closure's kind carries the index and the traits it belongs to
                Value(long v, const Traits& tr, KindType k)
                    : Flags(k)
                    , value(v, tr)
                {
                }

                ~Value() { Release(); }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                // a copy of another value over this one
                void Assign(const Value& other);

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.VITraits; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.VCTraits; }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }

                Object* GetObject() const { return value.VS._1.VObj; }
                ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

            private:
                // src: PDB 1.10.155 (union Extra, member pWeakProxy)
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
                union V1U
                {
                    long VInt;
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
                    InstanceTraits::Traits* VITraits;
                    ClassTraits::Traits* VCTraits;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(InstanceTraits::Traits& tr) { VS._1.VITraits = &tr; }
                    VU(ClassTraits::Traits& tr) { VS._1.VCTraits = &tr; }
                    VU(long v, const Traits& tr)
                    {
                        VS._1.VInt = v;
                        VS._2.pTraits = &tr;
                    }

                    double VNumber;
                    VStruct VS;
                };

                // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
                // (literals, the PDB lacks the enumerators)
                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
                void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
                void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }

                void AddRefString() const { value.VS._1.VStr->AddRef(); }
                void AddRefObject() const
                {
                    if (value.VS._1.VObj)
                        value.VS._1.VObj->AddRef();
                }

                void AddRefClosure() const
                {
                    if (value.VS._2.VObj)
                        value.VS._2.VObj->AddRef();
                }

                void AddRefInternal() const
                {
                    switch (GetKind())
                    {
                    case kString:
                        AddRefString();
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        AddRefObject();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        AddRefClosure();
                        break;
                    default:
                        break;
                    }
                }

                void ReleaseInternal();

                void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
                }

                __forceinline void AddRef() const
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            AddRefWeakRef();
                        else
                            AddRefInternal();
                    }
                }

                __forceinline void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            //BEGIN 1420c6890
            // src: PC_PDB_2019 0x1420c6890 (function name)
            // @f4-second-body 0x1420c6890
            // The reference the value holds let go: a string's node, or the object of an object or a closure value (an
            // object pointer with its low bit set holds no reference: only the bit is cleared)
            void Value::ReleaseInternal()
            {
                switch (GetKind())
                {
                case kString:
                    value.VS._1.VStr->Release();
                    break;
                case kNamespace:
                    {
                        Instances::fl::Namespace* held = value.VS._1.VNs;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kObject:
                case kClass:
                case kFunction:
                case kThunkFunction:
                    {
                        Object* held = value.VS._1.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                case kThunkClosure:
                case kVTableIndClosure:
                    {
                        Object* held = value.VS._2.VObj;

                        if (reinterpret_cast<unsigned __int64>(held) & 1)
                            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
                        else if (held)
                            held->Release();
                    }
                    break;
                default:
                    break;
                }
            }
            //END 1420c6890
        }
    }

    // the operand stack's value array keeps its resize out of line, as the game has it
    template <>
    void ArrayDataBase<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    namespace GFx
    {
        namespace AS3
        {

            class Tracer;

            // src: PDB 1.10.155 (classes, the traits: the slot table and the base data are gaps up to the members used)
            class Slots
            {
                unsigned char unknown000[0x30];
            };

            class Traits : public GASRefCountBase, public Slots
            {
                unsigned char unknown058[0x70];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (class, base)
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                // src: PDB 1.10.155 (class, base)
                class ClassClass : public Traits
                {
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Traits
                    {
                    };
                }
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (class, the multiname of a type: index, next index, name index; the kind is a gap)
                class Multiname
                {
                public:
                    long Ind;
                    long NextIndex;
                    long NameIndex;
                    unsigned char unknown00c[4];
                };

                // src: PDB 1.10.155 (class, member Ind, the constructor, Get)
                class MbiInd
                {
                public:
                    explicit MbiInd(long ind) : Ind(ind) {}

                    long Get() const { return Ind; }

                private:
                    long Ind;
                };

                // src: PDB 1.10.155 (class, the exception table of a method body: the info array, GetSize, Get)
                class HasTraits
                {
                    unsigned char unknown000[0x18];
                };

                class MethodBodyInfo : public HasTraits
                {
                public:
                    // src: PDB 1.10.155 (class, members from .. var_name_ind, the constructor and the getters)
                    class ExceptionInfo
                    {
                    public:
                        ExceptionInfo(unsigned long from_, unsigned long to_, unsigned long target_, unsigned long exc_type_ind_,
                                      unsigned long var_name_ind_);

                        unsigned long GetFrom() const { return from; }
                        unsigned long GetTo() const { return to; }
                        unsigned long GetTargetPos() const { return target; }
                        unsigned long GetExceptionTypeInd() const { return exc_type_ind; }
                        unsigned long GetVariableNameInd() const { return var_name_ind; }

                    private:
                        unsigned long from;
                        unsigned long to;
                        unsigned long target;
                        unsigned long exc_type_ind;
                        unsigned long var_name_ind;
                    };

                    class Exception : public NewOverrideBase<338>
                    {
                    public:
                        unsigned __int64 GetSize() const { return info.GetSize(); }
                        const ExceptionInfo& Get(unsigned __int64 i) const { return info[i]; }

                        ArrayLH_POD<ExceptionInfo, 338, ArrayDefaultPolicy> info;
                    };

                    long method_info_ind;
                    long max_stack;
                    long local_reg_count;
                    long init_scope_depth;
                    long max_scope_depth;
                    unsigned char unknown02c[4];
                    unsigned char unknown030[0x10];
                    Exception exception;

                    const Exception& GetException() const { return exception; }
                };

                // src: PDB 1.10.155 (class, the table of method bodies: Info, GetSize, Get)
                class MethodBodyTable : public NewOverrideBase<338>
                {
                public:
                    const MethodBodyInfo& Get(MbiInd ind) const { return *Info[ind.Get()]; }

                    ArrayLH_POD<MethodBodyInfo*, 338, ArrayDefaultPolicy> Info;
                };

                // src: PDB 1.10.155 (class, the constant pool: the multiname array)
                class ConstPool : public NewOverrideBase<339>
                {
                public:
                    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

                private:
                    unsigned char unknown000[0x88];
                    ArrayLH_POD<Multiname, 339, ArrayDefaultPolicy> const_multiname;
                    unsigned char unknown0a0[0x18];
                };

                // src: PDB 1.10.155 (class, bases RefCountImpl and NewOverrideBase<338>, the pool at 0x28 and the table of method bodies at 0x158)
                class File : public Scaleform::RefCountImpl, public NewOverrideBase<338>
                {
                public:
                    const ConstPool& GetConstPool() const { return Const_Pool; }
                    const MethodBodyTable& GetMethodBodyTable() const { return MethodBodies; }

                private:
                    unsigned char unknown010[0x18];
                    ConstPool Const_Pool;
                    unsigned char unknown0e0[0x78];
                    MethodBodyTable MethodBodies;
                };
            }

            // src: PDB 1.10.155 (class, members VMRef and AppDomain, GetVM)
            class VMFile : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return VMRef; }

            private:
                VM& VMRef;
                unsigned char unknown030[0x68];
            };

            // src: PDB 1.10.155 (class, base, member File, GetConstPool, GetMethodBody)
            class VMAbcFile : public VMFile
            {
            public:
                const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
                const Abc::MethodBodyTable& GetMethodBody() const { return File->GetMethodBodyTable(); }

            private:
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (class, members pFile and MBIIndex, GetFile, GetMethodBodyInfo)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }
                const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return GetFile().GetMethodBody().Get(MBIIndex); }

            private:
                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                Abc::MbiInd MBIIndex;
                unsigned char unknown034[0x54];
            };

            // src: PDB 1.10.155 (struct, members MaxOpStackSize, OpCode and Exception)
            struct MethodInfo
            {
                unsigned __int64 MaxOpStackSize;
                ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
                Abc::MethodBodyInfo::Exception Exception;
            };

            // src: PDB 1.10.155 (class, the nested Error with its constructor; HandleException and IsException;
            // Resolve2ClassTraits, ThrowVerifyError, ThrowErrorInternal, the object class of the machine)
            class VM
            {
            public:
                enum ErrorID
                {
                    eClassNotFoundError = 1014
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);

                // the verify error record is a global type info
                void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }

                bool IsException() const { return HandleException; }

                InstanceTraits::Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

                unsigned char unknown000[0xa8];
                bool HandleException;
                unsigned char unknown0a9[0x1d0 - 0xa9];
                SPtr<ClassTraits::ClassClass> TraitsClassClass;
                SPtr<ClassTraits::fl::Object> TraitsObject;
            };

            namespace TR
            {
                // src: PDB 1.10.155 (class, members up to OpStack, PushOp)
                class State
                {
                public:
                    void PushOp(const Value& v) { OpStack.PushBack(v); }

                private:
                    unsigned char unknown000[0x38];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                    unsigned char unknown058[0x30];
                };

                // src: PDB 1.10.155 (class, the node of the list of blocks: the type flags, the state, the origin and the
                // stack size, SetCatchBlock, SetTryBlock, GetState, SetInitialized)
                class Block : public NewOverrideBase<341>, public ListNode<Block>
                {
                    friend class AS3::Tracer;

                public:
                    enum EType
                    {
                        tUnknown = 0,
                        tDead = 1,
                        tExcTry = 2,
                        tExcCatch = 4,
                        tExcFinally = 8,
                        tLoopBody = 0x10,
                        tLoopCondition = 0x20,
                        tSwitchCase = 0x40
                    };

                    void SetType(EType t) { Type |= t; }

                    void SetCatchBlock()
                    {
                        CurOpStackSize = 1;
                        SetType(tExcCatch);
                    }

                    void SetTryBlock() { SetType(tExcTry); }

                    TR::State& GetState() const { return *State; }

                private:
                    void SetInitialized(bool flag = true) { IsInitialized = flag; }

                    unsigned long IsInitialized : 1;
                    unsigned long Type;
                    TR::State* State;
                    unsigned __int64 From;
                    unsigned __int64 CurOpStackSize;
                };
            }

            // src: PDB 1.10.155 (class, base, members Done, CF, MI, PosToRecalculate, Orig2newPosMap and Blocks)
            class FlashUI
            {
            public:
                enum OutputMessageType
                {
                    Output_Message = 0,
                    Output_Error = 1,
                    Output_Warning = 2,
                    Output_Action = 3
                };

                enum StateType
                {
                    sError = 0,
                    sBreakpoint = 1,
                    sPreStep = 2,
                    sStep = 3
                };

                virtual ~FlashUI();
                virtual void Output(OutputMessageType, const char*) = 0;
                virtual bool OnOpCode(unsigned __int64) = 0;

            private:
                StateType State;
                bool NeedToCheck;
            };

            class Tracer : private FlashUI
            {
            public:
                virtual ~Tracer();
                virtual void Output(OutputMessageType, const char*);
                virtual bool OnOpCode(unsigned __int64);

                void EmitCode();

                Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

            private:
                // src: PDB 1.10.155 (struct, members pos and base, the constructor)
                struct Recalculate
                {
                    Recalculate(unsigned __int64 p, int b) : pos(p), base(b) {}

                    unsigned __int64 pos;
                    int base;
                };

                const TR::Block& GetFirstBlock() const { return *Blocks.GetFirst(); }
                VMAbcFile& GetFile() const { return CF.GetFile(); }
                VM& GetVM() const { return GetFile().GetVM(); }
                const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return CF.GetMethodBodyInfo(); }
                TR::State& GetState(const TR::Block& b) { return b.GetState(); }
                InstanceTraits::Traits& GetObjectType() const { return GetVM().GetITraitsObject(); }

                TR::Block* AddBlock(const TR::State& st, unsigned __int64 from, TR::Block::EType type, bool b);
                void TraceBlock(unsigned __int64 start, const TR::Block& b);

                bool Done;
                unsigned char unknown018[8];
                const CallFrame& CF;
                MethodInfo& MI;
                unsigned char unknown030[0x78];
                ArrayDH_POD<Recalculate, 328, ArrayDefaultPolicy> PosToRecalculate;
                ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> Orig2newPosMap;
                unsigned char unknown0e8[0x20];
                List<TR::Block, TR::Block> Blocks;
                unsigned char unknown118[0x20];
            };

            //BEGIN 142090720
            // The tracer's last step over a method: every exception handler gets its try and catch blocks, the first block
            // is traced, the recorded jump positions are made relative again over the new code, and the method's exception
            // table is rebuilt over the new positions
            // src: PC_PDB_2019 0x142090720 (function name)
            // written after the Scaleform GFx 4.3 source
            void Tracer::EmitCode()
            {
                if (Done)
                    return;

                VM& vm = GetVM();
                const Abc::MethodBodyInfo::Exception& e = GetMethodBodyInfo().exception;

                for (unsigned __int64 i = 0; i < e.GetSize(); ++i)
                {
                    const Abc::MethodBodyInfo::ExceptionInfo& ei = e.Get(i);

                    // the block the handler's range begins at is not yet initialized
                    const unsigned long from = ei.GetFrom();
                    TR::Block* try_block = AddBlock(GetFirstBlock().GetState(), from, TR::Block::tUnknown, false);

                    if (try_block)
                    {
                        try_block->SetInitialized(false);
                        try_block->SetTryBlock();
                    }

                    // the handler's own block gets the thrown object on its stack
                    TR::Block* catch_block = AddBlock(GetFirstBlock().GetState(), ei.GetTargetPos(), TR::Block::tUnknown, false);

                    if (catch_block)
                    {
                        const long et_ind = ei.GetExceptionTypeInd();
                        catch_block->SetCatchBlock();

                        TR::State& state = GetState(*catch_block);

                        if (et_ind == 0)
                        {
                            state.PushOp(Value(GetObjectType(), Value::NullOrNot));
                        }
                        else
                        {
                            VMAbcFile& file = GetFile();
                            const Abc::Multiname& amn = file.GetConstPool().GetMultiname(et_ind);
                            const ClassTraits::Traits* etr = vm.Resolve2ClassTraits(GetFile(), amn);

                            if (etr)
                            {
                                InstanceTraits::Traits& itr = etr->GetInstanceTraits();

                                state.PushOp(Value(itr, CanBeNull(itr)));
                            }
                            else
                            {
                                // the class was not found
                                return vm.ThrowVerifyError(VM::Error(VM::eClassNotFoundError, vm));
                            }
                        }
                    }
                }

                TraceBlock(0, GetFirstBlock());

                if (vm.IsException())
                {
                    // the code that was not completely generated must not run
                    MI.OpCode.Clear();
                    return;
                }

                for (unsigned __int64 i = 0; i < PosToRecalculate.GetSize(); ++i)
                {
                    const Recalculate& r = PosToRecalculate[i];
                    const unsigned __int64 pos = r.pos;
                    const unsigned __int64 absolute_address = MI.OpCode[pos];
                    unsigned __int64 new_address = 0;

                    // dummy code may address past the code: such an address is set to zero
                    if (absolute_address < Orig2newPosMap.GetSize())
                    {
                        new_address = Orig2newPosMap[absolute_address];
                        new_address -= pos;
                        new_address += r.base;
                    }

                    MI.OpCode[pos] = new_address;
                }

                {
                    const Abc::MethodBodyInfo::Exception& ex = GetMethodBodyInfo().exception;

                    for (unsigned __int64 i = 0; i < ex.GetSize(); ++i)
                    {
                        const Abc::MethodBodyInfo::ExceptionInfo& ei = ex.Get(i);

                        MI.Exception.info.PushBack(Abc::MethodBodyInfo::ExceptionInfo(
                            static_cast<unsigned long>(Orig2newPosMap[ei.GetFrom()]),
                            static_cast<unsigned long>(Orig2newPosMap[ei.GetTo()]),
                            static_cast<unsigned long>(Orig2newPosMap[ei.GetTargetPos()]),
                            ei.GetExceptionTypeInd(),
                            ei.GetVariableNameInd()));
                    }
                }

                Done = true;
            }
            //END 142090720
        }
    }

    //BEGIN 1420c9010
    // src: PC_PDB_2019 0x1420c9010 (function name)
    // @f4-second-body 0x1420c9010
    // The array of exception records' Reserve (the library's own body), out of line as the game has it
    template void ArrayDataBase<GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, AllocatorLH_POD<GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo, 338>, ArrayDefaultPolicy>::Reserve(const void*, size_t);
    //END 1420c9010
}
}   // namespace f4m_142090720

// @f4 0x142090bd0
namespace f4m_142090bd0 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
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

// src: PDB 1.10.155 (Free, Realloc, AllocAutoHeap)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
    static void* Realloc(void* memory, size_t newSize) { return DAT_146577eb0->Realloc(memory, newSize); }
    static void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo& info)
    {
        return DAT_146577eb0->AllocAutoHeap(addr, size, &info);
    }
    static void* AllocInHeap(MemoryHeap* pheap, size_t size, const AllocInfo& info) { return pheap->Alloc(size, &info); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity, the size policy functions)
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
    size_t GetMinCapacity() const { return 0; }
    size_t GetGranularity() const { return 4; }
    bool NeverShrinking() const { return 0; }
    size_t GetCapacity() const { return Capacity; }
    void SetCapacity(size_t capacity) { Capacity = capacity; }

private:
    size_t Capacity;
};

// src: PDB 1.10.155 (class template, the global-heap allocator base: Alloc gives the heap of the array's own address,
// Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseLH
{
public:
    enum { StatId = Tag };
    static void* Alloc(const void* pheapAddr, size_t size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, the dynamic-heap allocator base: Alloc takes the heap itself, Free and Realloc go to the global heap)
template <int Tag>
class AllocatorBaseDH
{
public:
    enum { StatId = Tag };
    static void* Alloc(const void* pheap, size_t size, const char*, unsigned)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheap, size, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* p, size_t newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void* p) { Memory::Free(p); }
};

// src: PDB 1.10.155 (class template, construction and destruction of movable objects)
template <class ElemT>
class ConstructorMov
{
public:
    static void Construct(void* p) { ::new (p) ElemT; }
    static void Construct(void* p, const ElemT& source) { ::new (p) ElemT(source); }
    static void ConstructArray(void* p, size_t count)
    {
        for (size_t i = 0; i < count; ++i)
            Construct(static_cast<ElemT*>(p) + i);
    }
    static void Destruct(ElemT* p) { p->~ElemT(); }
    static void DestructArray(ElemT* p, size_t count)
    {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~ElemT();
    }
    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (class template, construction of plain data: a value is stored by assignment)
template <class ElemT>
class ConstructorPOD
{
public:
    static void Construct(void*) {}
    static void Construct(void* p, const ElemT& source) { *static_cast<ElemT*>(p) = source; }
    static void ConstructArray(void*, size_t) {}
    static void Destruct(ElemT*) {}
    static void DestructArray(ElemT*, size_t) {}
    static bool IsMovable() { return true; }
};

// src: PDB 1.10.155 (struct templates, the allocators over those bases)
template <class ElemT, int Tag>
struct AllocatorDH : AllocatorBaseDH<Tag>, ConstructorMov<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorLH_POD : AllocatorBaseLH<Tag>, ConstructorPOD<ElemT>
{
};

template <class ElemT, int Tag>
struct AllocatorDH_POD : AllocatorBaseDH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy; Reserve and ResizeNoConstruct)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ValueType;
    typedef AllocT AllocatorType;
    typedef PolicyT SizePolicyType;
    ArrayDataBase() : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        AllocT::DestructArray(Data, Size);
        AllocT::Free(Data);
    }
    size_t GetCapacity() const { return Policy.GetCapacity(); }
    void Reserve(const void* pheapAddr, size_t newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();
        if (newCapacity == 0)
        {
            if (Data)
            {
                AllocT::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (AllocT::IsMovable())
                {
                    Data = (ElemT*)AllocT::Realloc(Data, sizeof(ElemT) * newCapacity, "", 0);
                }
                else
                {
                    ElemT* newData = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
                    size_t i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        AllocT::Construct(&newData[i], Data[i]);
                        AllocT::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        AllocT::Destruct(&Data[i]);
                    }
                    AllocT::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (ElemT*)AllocT::Alloc(pheapAddr, sizeof(ElemT) * newCapacity, "", 0);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize)
    {
        size_t oldSize = Size;
        if (newSize < oldSize)
        {
            AllocT::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ElemT* Data;
    size_t Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, the general array data: the heap is the array's own address)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;
    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }
};

// src: PDB 1.10.155 (struct template, the array data with a heap pointer)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataDH : ArrayDataBase<ElemT, AllocT, PolicyT>
{
    typedef ArrayDataBase<ElemT, AllocT, PolicyT> BaseType;
    ArrayDataDH(MemoryHeap* heap) : BaseType(), pHeap(heap) {}
    void PushBack(const ElemT& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        AllocT::Construct(this->Data + this->Size - 1, val);
    }
    const MemoryHeap* pHeap;
};

// src: PDB 1.10.155 (class template, the resizable array over its data)
template <class ArrayDataT>
class ArrayBase
{
public:
    typedef typename ArrayDataT::ValueType ValueType;
    ArrayBase() : Data() {}
    ArrayBase(MemoryHeap* heap) : Data(heap) {}
    size_t GetSize() const { return Data.Size; }
    void Clear() { Data.Resize(0); }
    void Resize(size_t newSize) { Data.Resize(newSize); }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    ValueType& operator[](size_t index) { return Data.Data[index]; }
    const ValueType& operator[](size_t index) const { return Data.Data[index]; }
    ArrayDataT Data;
};

// src: PDB 1.10.155 (class templates, the arrays of plain data and of movable objects)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
{
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH_POD(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >(heap) {}
};

template <class ElemT, int Tag, class PolicyT>
class ArrayDH : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH<ElemT, Tag>, PolicyT> >(heap) {}
};

// src: PDB 1.10.155 (class, the reference count core: the volatile count at 0x8)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
    volatile int RefCount;
};

// src: PDB 1.10.155 (class, the reference count base)
class RefCountImpl : public RefCountImplCore
{
public:
    virtual ~RefCountImpl();
};

// src: PDB 1.10.155 (struct template, the allocator of movable objects in the global heap)
template <class ElemT, int Tag>
struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, member pObject, the constructors, the destructor, the assignments, GetPtr)
template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(T* p)
    {
        if (p)
            p->AddRef();
        pObject = p;
    }
    Ptr(const Ptr<T>& other)
    {
        if (other.pObject)
            other.pObject->AddRef();
        pObject = other.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    const Ptr<T>& operator=(T* p)
    {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
    bool operator==(const T* p) const { return pObject == p; }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

// src: PDB 1.10.155 (class template, the picked reference that the file's virtual functions name)
template <class T>
class Pickable;

// src: PDB 1.10.155 (class templates, the hash set's entry and base: Set, findIndexCore and add, the table pointer;
// the uncached hash set over the global-heap allocator, whose Set hands its own address as the heap address)
template <class ValT, class HashT>
class HashsetEntry
{
public:
    HashsetEntry() : NextInChain(-2) {}
    HashsetEntry(const HashsetEntry& other) : NextInChain(other.NextInChain), Value(other.Value) {}
    HashsetEntry(const ValT& key, __int64 next) : NextInChain(next), Value(key) {}
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashT()(Value) & maskValue; }
    __int64 NextInChain;
    ValT Value;
};

template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };
    TableType* pTable;

private:
    EntryT& E(unsigned __int64 index) const
    {
        return *(((EntryT*)(pTable + 1)) + index);
    }
    template <class QueryT>
    __int64 findIndexCore(const QueryT& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const EntryT* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    template <class QueryT>
    void add(void* pmemAddr, const QueryT& key, unsigned __int64 hashValue)
    {
        checkExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        __int64 index = hashValue;
        EntryT* naturalEntry = &E(index);
        if (naturalEntry->IsEmpty())
        {
            ::new (naturalEntry) EntryT(key, -1);
        }
        else
        {
            __int64 blankIndex = index;
            do
            {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while (!E(blankIndex).IsEmpty());
            EntryT* blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
            {
                ::new (blankEntry) EntryT(*naturalEntry);
                naturalEntry->Value = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                __int64 collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    EntryT* e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        ::new (blankEntry) EntryT(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value = key;
                naturalEntry->NextInChain = -1;
            }
        }
    }

public:
    template <class QueryT>
    void Set(void* pmemAddr, const QueryT& key)
    {
        unsigned __int64 hashValue = AltHashT()(key);
        __int64 index = -1;
        if (pTable != 0)
            index = findIndexCore(key, hashValue & pTable->SizeMask);
        if (index >= 0)
        {
            E(index).Value = key;
        }
        else
        {
            add(pmemAddr, key, hashValue);
        }
    }

private:
    void checkExpand(void* pmemAddr)
    {
        if (pTable == 0)
            setRawCapacity(pmemAddr, 8);
        else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    void setRawCapacity(void* pmemAddr, unsigned __int64 newSize);
};

// src: PDB 1.10.155 (class template, base, Set)
template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
{
public:
    typedef HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT> BaseType;
    template <class QueryT>
    void Set(const QueryT& key)
    {
        BaseType::Set(this, key);
    }
};

// src: PDB 1.10.155 (class template, base)
template <class ValT, class HashT, class AltHashT, int Tag>
class HashSetUncachedLH : public HashSet<ValT, HashT, AltHashT, AllocatorLH<ValT, Tag>, HashsetEntry<ValT, HashT> >
{
};

// src: PDB 1.10.155 (class template and struct, the intrusive list: the links of a node and the sentinel of the list)
template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;
};

template <class NodeT, class OwnerT>
class List
{
public:
    const NodeT* GetFirst() const { return Root.pNext; }
    ListNode<NodeT> Root;
};

namespace GFx
{
class ASStringManager;

// src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
struct ASStringNode
{
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
        {
            ReleaseNode();
        }
    }
    void ReleaseNode();
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 (class, members EmptyStringNode and NullStringNode, GetNullStringNode, the string creators;
// CreateConstStringNode stays out of line)
class ASString;

class ASStringManager
{
public:
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    ASString CreateEmptyString();
    ASString CreateConstString(const char* str);
    ASStringNode* CreateConstStringNode(const char* str, size_t length, unsigned long flags);

private:
    unsigned char unknown000[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    unsigned char unknown090[0x10];
};

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base, GetNode, GetManager, IsNull)
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->pManager; }
    bool IsNull() const { return pNode == GetManager()->GetNullStringNode(); }
};

// src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
    ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

// src: PDB 1.10.155 (the string manager's creators over the built-in string manager's string manager)
inline ASString ASStringManager::CreateEmptyString() { return ASString(&EmptyStringNode); }

inline ASString ASStringManager::CreateConstString(const char* str)
{
    return ASString(CreateConstStringNode(str, strlen(str), 0));
}

// src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateConstString,
// CreateEmptyString)
template <class Builtin, unsigned int Count>
class ASStringBuiltinManagerT
{
public:
    ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }
    ASString CreateEmptyString() const { return pStringManager->CreateEmptyString(); }

private:
    ASStringNodeHolder Builtins[Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;
};

namespace AS3
{
template <int Id>
class RefCountCollector;

class Object;
class Traits;
class SlotInfo;
class VM;
class VMAppDomain;
struct TypeInfo;

namespace InstanceTraits
{
class Traits;
class Thunk;
class ThunkFunction;
class MethodInd;
class VTableInd;
}

namespace ClassTraits
{
class Traits;
class Function;
class ClassClass;

namespace fl
{
class Boolean;
class Number;
class int_;
class uint;
}
}

extern const TypeInfo DAT_142ebe2d0;   // the verify error's type info (src: PDB 1.10.155)

struct ThunkInfo;

namespace Abc
{
// src: PDB 1.10.155 (class, member Ind, the constructor, Get)
class MiInd
{
public:
    MiInd(long ind) : Ind(ind) {}
    long Get() const { return Ind; }

private:
    long Ind;
};
}

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
public:
    enum States
    {
        State_InUse = 0,
        State_InCycle = 1,
        State_Garbage = 2,
        State_Root = 3,
        State_Removed = 4,
        State_TempInUse = 5
    };
    virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }
    void Release() const
    {
        if (IsRefCntZero())
            return;
        Decrement();
        ReleaseInternal();
    }

private:
    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    void Decrement() const { --RefCount; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void ReleaseInternal() const;
    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
// src: PDB 1.10.155 (class, base)
class Namespace : public GASRefCountBase
{
public:
    unsigned char unknown028[0x40];
};
}
}

// src: PDB 1.10.155 (class, base, members RefCount and pObject, Release): the proxy a weak value holds
class WeakProxy : public NewOverrideBase<328>
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class template, member pObject, the constructor from a pointer, the destructor, SetPtr,
// GetPtr, AddRef, Release): a pointer with its low bit set holds no reference
template <class T>
class SPtr
{
public:
    SPtr(T* p = 0) : pObject(p) { AddRef(); }
    ~SPtr() { Release(); }
    SPtr& SetPtr(T* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};

// src: PDB 1.10.155 (class, base)
class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const;
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind
// enumerators, TraceNullType, GetKind, SetTraceNullType, SetWith, the reference helpers, AddRef,
// AddRefInternal, Release, ReleaseInternal)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kNamespace = 11,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kThunkFunction = 15,
        kThunkClosure = 16,
        kVTableIndClosure = 17
    };
    enum TraceNullType
    {
        NotNull = 0,
        Null = 1,
        NullOrNot = 2
    };
    Value() : Flags(0), Bonus() {}
    // the library declares the copy constructor, the tracer constructors, AddRef and Release
    // force-inlined (SF_INLINE)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    __forceinline Value(InstanceTraits::Traits& tr, TraceNullType isNull)
        : Flags(kInstanceTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }
    __forceinline Value(ClassTraits::Traits& tr, TraceNullType isNull)
        : Flags(kClassTraits)
        , value(tr)
    {
        SetTraceNullType(isNull);
        SetWith(false);
    }
    // a vtable index closure's kind carries the index and the traits it belongs to
    Value(long v, const Traits& tr, KindType k)
        : Flags(k)
        , value(v, tr)
    {
    }
    // a number of the machine's integer kind
    __forceinline explicit Value(long v)
        : Flags(kInt)
        , value(v)
    {
    }
    // a string value; the null string is the null object
    Value(const ASString& v)
        : Flags(kString)
        , value(v.GetNode())
    {
        if (v.IsNull())
        {
            value = static_cast<ASStringNode*>(0);
            SetKind(kObject);
        }
        else
        {
            AddRefString();
        }
    }
    ~Value() { Release(); }
    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }
    // a copy of another value over this one
    void Assign(const Value& other);
    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    const ThunkInfo& AsThunk() const { return *value.VS._1.VThunk; }
    const Traits& GetTraits() const { return *value.VS._2.pTraits; }
    Abc::MiInd GetMethodInfoInd() const { return Abc::MiInd(value.VS._1.VInt); }
    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    // a null object or string value
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    Object* GetObject() const { return value.VS._1.VObj; }
    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU)
    union V1U
    {
        long VInt;
        ASStringNode* VStr;
        Object* VObj;
        const ThunkInfo* VThunk;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        VU() {}
        VU(long v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(long v, const Traits& tr)
        {
            VS._1.VInt = v;
            VS._2.pTraits = &tr;
        }
        double VNumber;
        VStruct VS;
    };
    // the weak-reference bit is 0x200, the with bit 0x100, the null-type field the two bits from bit 5
    // (literals, the PDB lacks the enumerators)
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
    void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }
    void SetTraceNullType(TraceNullType v) { Flags = (Flags & ~0x60u) | (static_cast<unsigned long>(v) << 5); }
    void SetWith(bool v) { Flags = (Flags & ~0x100u) | (-static_cast<long>(v) & 0x100); }
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const
    {
        if (value.VS._1.VObj)
            value.VS._1.VObj->AddRef();
    }
    void AddRefClosure() const
    {
        if (value.VS._2.VObj)
            value.VS._2.VObj->AddRef();
    }
    void AddRefInternal() const
    {
        switch (GetKind())
        {
        case kString:
            AddRefString();
            break;
        case kNamespace:
        case kObject:
        case kClass:
        case kFunction:
        case kThunkFunction:
            AddRefObject();
            break;
        case kThunkClosure:
        case kVTableIndClosure:
            AddRefClosure();
            break;
        default:
            break;
        }
    }
    void ReleaseInternal();
    void AddRefWeakRef() const { Bonus.pWeakProxy->AddRef(); }
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = 0;
        value.VS._1.VObj = 0;
        value.VS._2.VObj = 0;
        SetWeakRef(false);
        SetKind(kUndefined);
    }
    __forceinline void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    __forceinline void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

//BEGIN 1420c6890
// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
// The reference the value holds let go: a string's node, or the object of an object or a closure value (an
// object pointer with its low bit set holds no reference: only the bit is cleared)
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* held = value.VS._1.VNs;
            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kObject:
    case kClass:
    case kFunction:
    case kThunkFunction:
        {
            Object* held = value.VS._1.VObj;
            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* held = value.VS._2.VObj;
            if (reinterpret_cast<unsigned __int64>(held) & 1)
                value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(held) - 1);
            else if (held)
                held->Release();
        }
        break;
    default:
        break;
    }
}
//END 1420c6890
}
}

namespace GFx
{
namespace AS3
{
class Tracer;

// src: PDB 1.10.155 (classes, the traits: the slot table and the base data are gaps up to the members used)
class Slots
{
    unsigned char unknown000[0x30];
};

class VMAbcFile;

class Traits : public GASRefCountBase, public Slots
{
public:
    enum QNameFormat
    {
        qnfWithColons = 0,
        qnfWithDot = 1
    };
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat format) const = 0;
    virtual unsigned int GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;

private:
    unsigned char unknown058[0x70];
};

namespace InstanceTraits
{
// src: PDB 1.10.155 (class, base)
class Traits : public AS3::Traits
{
};
}

namespace ClassTraits
{
// src: PDB 1.10.155 (class, base, member ITraits, GetInstanceTraits)
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits.GetPtr(); }

private:
    SPtr<InstanceTraits::Traits> ITraits;
};

// src: PDB 1.10.155 (class, base)
class ClassClass : public Traits
{
};

namespace fl
{
// src: PDB 1.10.155 (class, base)
class Object : public Traits
{
};
}
}

namespace Abc
{
// src: PDB 1.10.155 (enumeration, the multiname kind)
enum MultinameKind
{
    MN_QName = 0,
    MN_QNameA = 8,
    MN_RTQName = 1,
    MN_RTQNameA = 9,
    MN_RTQNameL = 5,
    MN_RTQNameLA = 13,
    MN_Multiname = 2,
    MN_MultinameA = 10,
    MN_MultinameL = 6,
    MN_MultinameLA = 14,
    MN_Typename = 0x10,
    MN_Invalid = 0x20
};

// src: PDB 1.10.155 (enumeration, the kinds of a constant value)
enum ValueKind
{
    CONSTANT_Undefined = 0,
    CONSTANT_Utf8 = 1,
    CONSTANT_Int = 3,
    CONSTANT_UInt = 4,
    CONSTANT_Double = 6,
    CONSTANT_Namespace = 8,
    CONSTANT_True = 11,
    CONSTANT_False = 10,
    CONSTANT_Null = 12,
    CONSTANT_PackageNamespace = 0x16,
    CONSTANT_PackageInternalNs = 0x17,
    CONSTANT_ProtectedNamespace = 0x18,
    CONSTANT_ExplicitNamespace = 0x19,
    CONSTANT_StaticProtectedNs = 0x1a,
    CONSTANT_PrivateNs = 5
};

// src: PDB 1.10.155 (class, the OpCode enumeration and the enumerators the tracer's pushes use)
class Code
{
public:
    enum OpCode
    {
        op_throw = 3,
        op_pushnull = 0x20,
        op_pushundefined = 0x21,
        op_pushtrue = 0x26,
        op_pushfalse = 0x27,
        op_pushnan = 0x28,
        op_pushstring = 0x2c,
        op_pushint = 0x2d,
        op_pushuint = 0x2e,
        op_pushdouble = 0x2f
    };
};

class ConstPool;

// src: PDB 1.10.155 (class, the multiname of a type: index, next index, name index and kind, IsAnyType, the
// type tests, which stay out of line)
class Multiname
{
public:
    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && Ind == 0; }
    bool IsBoolean(const ConstPool& cp) const;
    bool IsInt(const ConstPool& cp) const;
    bool IsUInt(const ConstPool& cp) const;
    bool IsNumber(const ConstPool& cp) const;
    bool IsString(const ConstPool& cp) const;
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};

// src: PDB 1.10.155 (class, member Ind, the constructor, Get)
class MbiInd
{
public:
    explicit MbiInd(long ind) : Ind(ind) {}
    long Get() const { return Ind; }

private:
    long Ind;
};

// src: PDB 1.10.155 (struct, members Kind and ValueIndex, GetKind, GetIndex)
struct ValueDetail
{
    ValueKind GetKind() const { return static_cast<ValueKind>(Kind); }
    long GetIndex() const { return ValueIndex; }
    unsigned char Kind;
    long ValueIndex;
};

// src: PDB 1.10.155 (struct, members Kind and ValueIndex, GetKind, GetIndex)
struct ConstValue
{
    ValueKind GetKind() const { return static_cast<ValueKind>(Kind); }
    unsigned short GetIndex() const { return ValueIndex; }
    unsigned short Kind;
    unsigned short ValueIndex;
};

// src: PDB 1.10.155 (class, members ParamTypes and OptionalParams, GetOptionalParamCount, GetOptionalParam,
// GetParamType, GetParamCount)
class MethodInfo : public NewOverrideBase<338>
{
public:
    unsigned __int64 GetOptionalParamCount() const { return OptionalParams.GetSize(); }
    const ValueDetail& GetOptionalParam(unsigned __int64 ind) const { return OptionalParams[ind]; }
    const Multiname& GetParamType(const ConstPool& cp, unsigned __int64 ind) const;
    unsigned __int64 GetParamCount() const { return ParamTypes.GetSize(); }

private:
    unsigned char Flags;
    long RetTypeInd;
    long MethodBodyInfoInd;
    ArrayLH_POD<unsigned int, 338, ArrayDefaultPolicy> ParamTypes;
    ArrayLH<ValueDetail, 338, ArrayDefaultPolicy> OptionalParams;
    unsigned char unknown040[0x18];
};

// src: PDB 1.10.155 (class, member Info, Get)
class MethodTable : public NewOverrideBase<338>
{
public:
    const MethodInfo& Get(MiInd ind) const { return *Info[ind.Get()]; }

private:
    ArrayLH_POD<MethodInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, the exception table of a method body: the info array, GetSize, Get)
class HasTraits
{
    unsigned char unknown000[0x18];
};

class MethodBodyInfo : public HasTraits
{
public:
    // src: PDB 1.10.155 (class, members from .. var_name_ind, the constructor and the getters)
    class ExceptionInfo
    {
    public:
        ExceptionInfo(unsigned long from_, unsigned long to_, unsigned long target_, unsigned long exc_type_ind_,
                      unsigned long var_name_ind_);
        unsigned long GetFrom() const { return from; }
        unsigned long GetTo() const { return to; }
        unsigned long GetTargetPos() const { return target; }
        unsigned long GetExceptionTypeInd() const { return exc_type_ind; }
        unsigned long GetVariableNameInd() const { return var_name_ind; }
    private:
        unsigned long from;
        unsigned long to;
        unsigned long target;
        unsigned long exc_type_ind;
        unsigned long var_name_ind;
    };
    class Exception : public NewOverrideBase<338>
    {
    public:
        unsigned __int64 GetSize() const { return info.GetSize(); }
        const ExceptionInfo& Get(unsigned __int64 i) const { return info[i]; }
        ArrayLH_POD<ExceptionInfo, 338, ArrayDefaultPolicy> info;
    };
    long method_info_ind;
    long max_stack;
    long local_reg_count;
    long init_scope_depth;
    long max_scope_depth;
    unsigned char unknown02c[4];
    unsigned char unknown030[0x10];
    Exception exception;
    const Exception& GetException() const { return exception; }
};

// src: PDB 1.10.155 (class, the table of method bodies: Info, GetSize, Get)
class MethodBodyTable : public NewOverrideBase<338>
{
public:
    const MethodBodyInfo& Get(MbiInd ind) const { return *Info[ind.Get()]; }
    ArrayLH_POD<MethodBodyInfo*, 338, ArrayDefaultPolicy> Info;
};

// src: PDB 1.10.155 (class, the constant pool: the multiname array)
class ConstPool : public NewOverrideBase<339>
{
public:
    long GetInt(unsigned __int64 ind) const { return ConstInt[ind]; }
    unsigned long GetUInt(unsigned __int64 ind) const { return ConstUInt[ind]; }
    double GetDouble(unsigned __int64 ind) const;
    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

private:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long, 339, ArrayDefaultPolicy> ConstInt;
    ArrayLH_POD<unsigned long, 339, ArrayDefaultPolicy> ConstUInt;
    unsigned char unknown040[0x48];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

inline const Multiname& MethodInfo::GetParamType(const ConstPool& cp, unsigned __int64 ind) const
{
    return cp.GetMultiname(ParamTypes[ind]);
}

// src: PDB 1.10.155 (class, bases, the pool at 0x28 and the table of method bodies at 0x158)
class File : public NewOverrideBase<338>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }
    const MethodTable& GetMethods() const { return Methods; }
    const MethodBodyTable& GetMethodBodyTable() const { return MethodBodies; }

private:
    unsigned char unknown010[0x18];
    ConstPool Const_Pool;
    MethodTable Methods;
    unsigned char unknown0f8[0x60];
    MethodBodyTable MethodBodies;
};
}

// src: PDB 1.10.155 (class, the namespace set that the file's virtual functions name)
class NamespaceSet;

// src: PDB 1.10.155 (class, the hash function of the string node pointers)
class ASStringNodePtrHashFunc
{
public:
    size_t operator()(const Ptr<ASStringNode>& node) const { return node->HashFlags; }
};

// src: PDB 1.10.155 (struct, members Flags, Name and PkgName, IsBoolean; the other type tests stay out of line)
struct TypeInfo
{
    bool IsBoolean() const { return (PkgName == 0 || PkgName[0] == 0) && strcmp(Name, "Boolean") == 0; }
    bool IsInt() const;
    bool IsUInt() const;
    bool IsNumber() const;
    bool IsString() const;
    unsigned long Flags;
    unsigned short InstanceSize;
    unsigned short ClassMethodNum;
    unsigned short ClassMemberNum;
    unsigned short InstanceMethodNum;
    unsigned short InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

// src: PDB 1.10.155 (struct, members ArgType, Name and the packed counts, DefArgValue, the count accessors)
struct ThunkInfo
{
    unsigned __int64 GetMinArgNum() const { return MinArgNum_; }
    unsigned __int64 GetMaxArgNum() const { return MaxArgNum_; }
    unsigned __int64 GetDefArgNum() const { return DefArgNum_; }
    bool HasEllipsis() const { return Ellipsis_ != 0; }
    void (*Method)(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
    const TypeInfo** ArgType;
    const char* Name;
    const char* NamespaceName;
    unsigned __int64 NsKind : 4;
    unsigned __int64 CodeType_ : 2;
    unsigned __int64 MinArgNum_ : 3;
    unsigned __int64 MaxArgNum_ : 12;
    unsigned __int64 Ellipsis_ : 1;
    unsigned __int64 DefArgNum_ : 10;
    const Abc::ConstValue* DefArgValue;
};

extern const char* DAT_1438691a0[];   // GlobalObjectCPP::Strings (src: PDB 1.10.155; no map name)
extern long DAT_143868d08[];   // GlobalObjectCPP::Ints (src: PDB 1.10.155; no map name)
extern unsigned long DAT_143869178[];   // GlobalObjectCPP::UInts (src: PDB 1.10.155; no map name)
extern double DAT_14386c510[];   // GlobalObjectCPP::Numbers (src: PDB 1.10.155; no map name)
extern const TypeInfo DAT_142ebc770;   // the argument error's type info, fl::ArgumentErrorTI (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (class, members VMRef and AppDomain, GetVM)
class VMFile : public GASRefCountBase
{
public:
    virtual const Abc::Multiname& GetMultiname(unsigned __int64 ind) const = 0;
    virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(unsigned __int64 ind) const = 0;
    virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(const Abc::Multiname& mn) const = 0;
    virtual Pickable<NamespaceSet> MakeInternedNamespaceSet(unsigned __int64 ind) = 0;
    virtual Pickable<InstanceTraits::Traits> MakeActivationInstanceTraits(const Abc::MbiInd mbi_ind) = 0;
    virtual ASString MakeInternedString(unsigned __int64 ind) const = 0;
    ASString GetInternedString(unsigned __int64 ind);
    VM& GetVM() const { return VMRef; }

private:
    VM& VMRef;
    unsigned char unknown030[0x28];
    ArrayLH<SPtr<ASStringNode>, 340, ArrayDefaultPolicy> IntStrings;
    unsigned char unknown070[0x20];

public:
    HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, 340> ASStringNodeSet;
};

// src: PDB 1.10.155 (class, base, member File, GetConstPool, GetMethodBody)
class VMAbcFile : public VMFile
{
public:
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::MethodTable& GetMethods() const { return File->GetMethods(); }
    const Abc::MethodBodyTable& GetMethodBody() const { return File->GetMethodBodyTable(); }
    const Abc::MethodInfo& GetMethodInfo(Abc::MiInd ind) const { return GetMethods().Get(ind); }

private:
    Ptr<Abc::File> File;
};

//BEGIN 1420a7ab0
// src: PC_PDB_2019 0x1420a7ab0 (function name)
// @f4-second-body 0x1420a7ab0
// written after the Scaleform GFx 4.3 source
// The interned string of an index: the table grows to hold the index, and a string not made yet is made through the
// file's own virtual maker and kept in the table; the caller gets a reference of its own
ASString VMFile::GetInternedString(unsigned __int64 strIndex)
{
    if (strIndex >= IntStrings.GetSize())
        IntStrings.Resize(strIndex + 1);
    if (IntStrings[strIndex].GetPtr() == 0)
        IntStrings[strIndex].SetPtr(MakeInternedString(strIndex).GetNode());
    return ASString(IntStrings[strIndex].GetPtr());
}
//END 1420a7ab0

// src: PDB 1.10.155 (class, members pFile and MBIIndex, GetFile, GetMethodBodyInfo)
class CallFrame
{
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return GetFile().GetMethodBody().Get(MBIIndex); }

private:
    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    unsigned char unknown034[0x54];
};

// src: PDB 1.10.155 (struct, members MaxOpStackSize, OpCode and Exception)
struct MethodInfo
{
    unsigned __int64 MaxOpStackSize;
    ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
    Abc::MethodBodyInfo::Exception Exception;
};

// src: PDB 1.10.155 (enumeration, the built-in string kinds; the enumerators are not used here)
enum BuiltinType
{
};

// src: PDB 1.10.155 (class, base: the string manager of the machine)
class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
{
};

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
class CheckResult
{
public:
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    void DoNotCheck() const {}

private:
    bool Result;
};

// src: PDB 1.10.155 (class, the nested Error with its constructor; HandleException and IsException;
// Resolve2ClassTraits, ThrowVerifyError, ThrowErrorInternal, the object class of the machine)
class VM
{
public:
    enum ErrorID
    {
        eWrongArgumentCountError = 1063,
        eClassNotFoundError = 1014
    };
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
    // the verify error record is a global type info
    void ThrowVerifyError(const Error& e) { ThrowErrorInternal(e, DAT_142ebe2d0); }
    bool IsException() const { return HandleException; }
    InstanceTraits::Traits& GetITraitsObject() const { return TraitsObject->GetInstanceTraits(); }
    StringManager& GetStringManager() const { return StringManagerRef; }
    CheckResult ConstructBuiltinValue(Value& v, const TypeInfo& ti, unsigned int argc, const Value* argv);

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
    unsigned char unknown000[0x10];
    StringManager& StringManagerRef;
    unsigned char unknown018[0xa8 - 0x18];
    bool HandleException;
    unsigned char unknown0a9[0x1d0 - 0xa9];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
};

namespace TR
{
// src: PDB 1.10.155 (class, members up to OpStack, PushOp)
class State
{
public:
    void PushOp(const Value& v) { OpStack.PushBack(v); }

private:
    unsigned char unknown000[0x38];
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    unsigned char unknown058[0x30];
};

// src: PDB 1.10.155 (class, the node of the list of blocks: the type flags, the state, the origin and the
// stack size, SetCatchBlock, SetTryBlock, GetState, SetInitialized)
class Block : public NewOverrideBase<341>, public ListNode<Block>
{
    friend class AS3::Tracer;

public:
    enum EType
    {
        tUnknown = 0,
        tDead = 1,
        tExcTry = 2,
        tExcCatch = 4,
        tExcFinally = 8,
        tLoopBody = 0x10,
        tLoopCondition = 0x20,
        tSwitchCase = 0x40
    };
    void SetType(EType t) { Type |= t; }
    void SetCatchBlock()
    {
        CurOpStackSize = 1;
        SetType(tExcCatch);
    }
    void SetTryBlock() { SetType(tExcTry); }
    TR::State& GetState() const { return *State; }

private:
    void SetInitialized(bool flag = true) { IsInitialized = flag; }
    unsigned long IsInitialized : 1;
    unsigned long Type;
    TR::State* State;
    unsigned __int64 From;
    unsigned __int64 CurOpStackSize;
};
}

// src: PDB 1.10.155 (class, base, members Done, CF, MI, PosToRecalculate, Orig2newPosMap and Blocks)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message = 0,
        Output_Error = 1,
        Output_Warning = 2,
        Output_Action = 3
    };
    enum StateType
    {
        sError = 0,
        sBreakpoint = 1,
        sPreStep = 2,
        sStep = 3
    };
    virtual ~FlashUI();
    virtual void Output(OutputMessageType, const char*) = 0;
    virtual bool OnOpCode(unsigned __int64) = 0;

private:
    StateType State;
    bool NeedToCheck;
};

class Tracer : private FlashUI
{
public:
    virtual ~Tracer();
    virtual void Output(OutputMessageType, const char*);
    virtual bool OnOpCode(unsigned __int64);
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

private:
    // src: PDB 1.10.155 (struct, members pos and base, the constructor)
    struct Recalculate
    {
        Recalculate(unsigned __int64 p, int b) : pos(p), base(b) {}
        unsigned __int64 pos;
        int base;
    };
    const TR::Block& GetFirstBlock() const { return *Blocks.GetFirst(); }
    VMAbcFile& GetFile() const { return CF.GetFile(); }
    VM& GetVM() const { return GetFile().GetVM(); }
    const Abc::MethodBodyInfo& GetMethodBodyInfo() const { return CF.GetMethodBodyInfo(); }
    TR::State& GetState(const TR::Block& b) { return b.GetState(); }
    InstanceTraits::Traits& GetObjectType() const { return GetVM().GetITraitsObject(); }
    unsigned __int64 EmitDefaultArgs(const Value& func, const unsigned int argc, TR::State& st);
    void EmitGetAbsObject2(TR::State& st, const Value& value);
    void PushNewOpCode(Abc::Code::OpCode opcode);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1);
    void PushNewOpCodeNumber(Abc::Code::OpCode opcode, double arg1);
    TR::Block* AddBlock(const TR::State& st, unsigned __int64 from, TR::Block::EType type, bool b);
    void TraceBlock(unsigned __int64 start, const TR::Block& b);
    bool Done;
    unsigned char unknown018[8];
    const CallFrame& CF;
    MethodInfo& MI;
    unsigned char unknown030[0x78];
    ArrayDH_POD<Recalculate, 328, ArrayDefaultPolicy> PosToRecalculate;
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> Orig2newPosMap;
    unsigned char unknown0e8[0x20];
    List<TR::Block, TR::Block> Blocks;
    unsigned char unknown118[0x20];
};

//BEGIN 142090bd0
// The default values of the arguments a call leaves out are pushed as code. A method that comes from the byte code
// gets, for an argument without a stored default, the empty value of the argument's declared type (an empty string
// is kept alive in the file's string set), and for an optional one its stored constant. A native method does the
// same from its own type table and constants; when it gets fewer arguments than its minimum, the code that is
// emitted throws an argument count error instead. The result is the number of arguments the call now has.
// src: PC_PDB_2019 0x142090bd0 (function name)
// written after the Scaleform GFx 4.3 source
unsigned __int64 Tracer::EmitDefaultArgs(const Value& func, const unsigned int argc, TR::State& st)
{
    unsigned __int64 param_count = 0;
    VM& vm = GetVM();
    // the table of a class stores a method index or a native method
    if (func.GetKind() == Value::kMethodInd)
    {
        const Traits& real_tr = func.GetTraits();
        VMAbcFile& file = *real_tr.GetFilePtr();
        const Abc::ConstPool& cp = file.GetConstPool();
        const Abc::MiInd method_ind(func.GetMethodInfoInd());
        const Abc::MethodInfo& mi = file.GetMethodInfo(method_ind);
        param_count = mi.GetParamCount();
        const unsigned __int64 first_opt_param_num = param_count - mi.GetOptionalParamCount();
        for (unsigned __int64 i = argc; i < param_count; ++i)
        {
            const Abc::Multiname& arg_type = mi.GetParamType(cp, i);
            if (i < first_opt_param_num)
            {
                // no stored default: the empty value of the declared type
                if (arg_type.IsAnyType())
                {
                    PushNewOpCode(Abc::Code::op_pushundefined);
                }
                else if (arg_type.IsBoolean(cp))
                {
                    PushNewOpCode(Abc::Code::op_pushfalse);
                }
                else if (arg_type.IsInt(cp))
                {
                    PushNewOpCode(Abc::Code::op_pushint, 0);
                }
                else if (arg_type.IsUInt(cp))
                {
                    PushNewOpCode(Abc::Code::op_pushuint, 0);
                }
                else if (arg_type.IsString(cp))
                {
                    const ASString str = vm.GetStringManager().CreateEmptyString();
                    // the file keeps the string alive, the code holds only the pointer
                    file.ASStringNodeSet.Set(str.GetNode());
                    PushNewOpCode(Abc::Code::op_pushstring, reinterpret_cast<unsigned __int64>(str.GetNode()));
                }
                else if (arg_type.IsNumber(cp))
                {
                    PushNewOpCode(Abc::Code::op_pushnan);
                }
                else
                {
                    PushNewOpCode(Abc::Code::op_pushnull);
                }
            }
            else
            {
                // the stored default
                const Abc::ValueDetail& d = mi.GetOptionalParam(i - first_opt_param_num);
                const Abc::ValueKind k = d.GetKind();
                const int value_ind = d.GetIndex();
                switch (k)
                {
                case Abc::CONSTANT_Int:
                    PushNewOpCode(Abc::Code::op_pushint, cp.GetInt(value_ind));
                    break;
                case Abc::CONSTANT_UInt:
                    PushNewOpCode(Abc::Code::op_pushuint, cp.GetUInt(value_ind));
                    break;
                case Abc::CONSTANT_Double:
                    PushNewOpCodeNumber(Abc::Code::op_pushdouble, cp.GetDouble(value_ind));
                    break;
                case Abc::CONSTANT_Utf8:
                    {
                        // an interned string is already kept by the file
                        const ASString str = file.GetInternedString(value_ind);
                        PushNewOpCode(Abc::Code::op_pushstring, reinterpret_cast<unsigned __int64>(str.GetNode()));
                    }
                    break;
                case Abc::CONSTANT_True:
                    PushNewOpCode(Abc::Code::op_pushtrue);
                    break;
                case Abc::CONSTANT_False:
                    PushNewOpCode(Abc::Code::op_pushfalse);
                    break;
                case Abc::CONSTANT_Null:
                    PushNewOpCode(Abc::Code::op_pushnull);
                    break;
                case Abc::CONSTANT_Namespace:
                case Abc::CONSTANT_PackageNamespace:
                case Abc::CONSTANT_PackageInternalNs:
                case Abc::CONSTANT_ProtectedNamespace:
                case Abc::CONSTANT_ExplicitNamespace:
                case Abc::CONSTANT_StaticProtectedNs:
                case Abc::CONSTANT_PrivateNs:
                    // a namespace is no default value: it counts as an undefined one
                case Abc::CONSTANT_Undefined:
                    PushNewOpCode(Abc::Code::op_pushundefined);
                    break;
                default:
                    PushNewOpCode(Abc::Code::op_pushundefined);
                    break;
                }
            }
        }
    }
    else
    {
        const ThunkInfo& thunk = func.AsThunk();
        if (!thunk.HasEllipsis())
        {
            param_count = thunk.GetMaxArgNum() == 0xfff ? thunk.GetMinArgNum() : thunk.GetMaxArgNum();
            const unsigned __int64 first_opt_param_num = param_count - thunk.GetDefArgNum();
            if (argc < thunk.GetMinArgNum())
            {
                const TypeInfo& ti = DAT_142ebc770;
                Value obj;
                const Value argv[2] = { Value(vm.GetStringManager().CreateConstString("Error #1063: Argument count mismatch.")),
                                        Value(static_cast<long>(VM::eWrongArgumentCountError)) };
                vm.ConstructBuiltinValue(obj, ti, 2, argv).DoNotCheck();
                EmitGetAbsObject2(st, obj);
                PushNewOpCode(Abc::Code::op_throw);
                return argc;
            }
            else
            {
                for (unsigned __int64 i = argc; i < param_count; ++i)
                {
                    if (i < first_opt_param_num)
                    {
                        // the first entry of the type table is the result type
                        const TypeInfo* arg_type = thunk.ArgType[i + 1];
                        if (arg_type == 0)
                        {
                            PushNewOpCode(Abc::Code::op_pushundefined);
                        }
                        else if (arg_type->IsBoolean())
                        {
                            PushNewOpCode(Abc::Code::op_pushfalse);
                        }
                        else if (arg_type->IsInt())
                        {
                            PushNewOpCode(Abc::Code::op_pushint, 0);
                        }
                        else if (arg_type->IsUInt())
                        {
                            PushNewOpCode(Abc::Code::op_pushuint, 0);
                        }
                        else if (arg_type->IsString())
                        {
                            const ASString str = vm.GetStringManager().CreateEmptyString();
                            GetFile().ASStringNodeSet.Set(str.GetNode());
                            PushNewOpCode(Abc::Code::op_pushstring, reinterpret_cast<unsigned __int64>(str.GetNode()));
                        }
                        else if (arg_type->IsNumber())
                        {
                            PushNewOpCode(Abc::Code::op_pushnan);
                        }
                        else
                        {
                            PushNewOpCode(Abc::Code::op_pushnull);
                        }
                    }
                    else
                    {
                        // the stored default of a native method
                        const Abc::ConstValue& cv = thunk.DefArgValue[i - first_opt_param_num];
                        const Abc::ValueKind k = cv.GetKind();
                        switch (k)
                        {
                        case Abc::CONSTANT_Undefined:
                            PushNewOpCode(Abc::Code::op_pushundefined);
                            break;
                        case Abc::CONSTANT_Utf8:
                            {
                                const ASString str = vm.GetStringManager().CreateConstString(DAT_1438691a0[cv.GetIndex()]);
                                GetFile().ASStringNodeSet.Set(str.GetNode());
                                PushNewOpCode(Abc::Code::op_pushstring, reinterpret_cast<unsigned __int64>(str.GetNode()));
                            }
                            break;
                        case Abc::CONSTANT_Int:
                            PushNewOpCode(Abc::Code::op_pushint, DAT_143868d08[cv.GetIndex()]);
                            break;
                        case Abc::CONSTANT_UInt:
                            PushNewOpCode(Abc::Code::op_pushuint, DAT_143869178[cv.GetIndex()]);
                            break;
                        case Abc::CONSTANT_Double:
                            PushNewOpCodeNumber(Abc::Code::op_pushdouble, DAT_14386c510[cv.GetIndex()]);
                            break;
                        case Abc::CONSTANT_True:
                            PushNewOpCode(Abc::Code::op_pushtrue);
                            break;
                        case Abc::CONSTANT_False:
                            PushNewOpCode(Abc::Code::op_pushfalse);
                            break;
                        case Abc::CONSTANT_Null:
                            PushNewOpCode(Abc::Code::op_pushnull);
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
        }
    }
    return argc < param_count ? param_count : argc;
}
//END 142090bd0
}
}

//BEGIN 1420cb580
// src: PC_PDB_2019 0x1420cb580 (function name)
// The file's string table's resize, instantiated for the array of this unit (the array base's resize).
template void ArrayDataBase<GFx::AS3::SPtr<GFx::ASStringNode>, AllocatorLH<GFx::AS3::SPtr<GFx::ASStringNode>, 340>, ArrayDefaultPolicy>::ResizeNoConstruct(const void*, size_t);
//END 1420cb580
}
}   // namespace f4m_142090bd0
