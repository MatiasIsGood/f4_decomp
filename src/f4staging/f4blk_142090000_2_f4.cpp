// src/f4staging/f4blk_142090000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x142092350
namespace f4m_142092350 {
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
        op_getsuper = 4,
        op_pop = 0x29,
        op_callmethod = 0x43,
        op_getproperty = 0x66,
        op_getabsslot = 0xb6,
        op_callsupermethod = 0xb9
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
        BT_ValueArray = 1,
        BT_ConstChar = 10,
        BT_Code = 11
    };

    BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }
    bool IsCode() const { return GetBindingType() > BT_ConstChar; }
    bool IsMethod() const { return GetBindingType() == BT_Code; }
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

struct ReadMn : StackReader, MnReader
{
    Multiname ArgMN;
};

struct ReadMnObject : ReadMn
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
    bool IsPrimitiveType(const Traits* tr) const;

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
    bool EmitGetClassTraits(TR::State& st, Multiname mn, bool objOnStack = false, bool altered = false);

    void EmitGetAbsSlot(TR::State& st, const unsigned __int64 index)
    {
        PushNewOpCode(Abc::Code::op_getabsslot, GlobalSlotIndex(AbsoluteIndex(index)).Get());
    }

    bool EmitGetProperty(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadMnObject& args, const int mn_index);

    unsigned char unknown010[0x10];
    const CallFrame& CF;
    unsigned char unknown028[0x110];
};


inline VMAbcFile& TR::State::GetFile() const { return GetTracer().GetFile(); }
inline VM& TR::State::GetVM() const { return GetTracer().GetVM(); }



//BEGIN 1420aa6c0
// The type a property of an object gives: a function's type, a function return type, a class, or the
// slot's declared type (a missing class is a verify error)
// src: PC_PDB_2019 0x1420aa6c0 (function name, parameter names)
// @f4-second-body 0x1420aa6c0
// written after the Scaleform GFx 4.3 source
CheckResult TR::State::GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type) const
{
    if (si.IsCode() && si.GetAValueInd().IsValid())
    {
        if (si.GetBindingType() == SlotInfo::BT_Code)
        {
            InstanceTraits::Traits& tr = GetFunctType(obj_traits.GetVT().GetValue(si.GetAValueInd()));
            type = Value(tr, CanBeNull(tr));
        }
        else
        {
            InstanceTraits::Traits& tr = GetVM().GetFunctReturnType(obj_traits.GetVT().GetRaw(si.GetAValueInd()), GetFile().GetAppDomain());
            type = Value(tr, CanBeNull(tr));
        }

        return true;
    }

    VM& vm = GetVM();
    const ClassTraits::Traits* ctr = si.GetDataType(vm);

    if (ctr == 0)
    {
        vm.ThrowVerifyError(VM::Error(VM::eClassNotFoundError, vm));
        return false;
    }

    if (si.IsClass() || si.IsClassType())
        type = Value(const_cast<ClassTraits::Traits&>(*ctr), Value::NotNull);
    else
    {
        InstanceTraits::Traits& itr = ctr->GetInstanceTraits();
        type = Value(itr, CanBeNull(itr));
    }

    return true;
}
//END 1420aa6c0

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

//BEGIN 1420b4f90
// Whether values of the type are primitive: the types that hold no reference, and strings
// src: PC_PDB_2019 0x1420b4f90 (function name, parameter name)
// @f4-second-body 0x1420b4f90
// written after the Scaleform GFx 4.3 source
bool Tracer::IsPrimitiveType(const Traits* tr) const
{
    return IsNotRefCountedType(tr) || tr == &GetStringType();
}
//END 1420b4f90

//BEGIN 142092350
// A property read of an object whose traits are known: the slot the multiname names is looked up, and the code
// emitted and the type pushed depend on the slot. A method slot (read, not called) becomes an absolute slot read
// typed by the function's type, a getter becomes a call of its method typed by the return type, and a data slot
// becomes an absolute slot read typed by the property. A name the tracer cannot resolve leaves the original
// opcode in place and pushes the type the property is known to have, the element type of the predefined
// vector classes, or the object type. The result is always true unless the property's type fails to resolve.
// src: PC_PDB_2019 0x142092350 (function name)
// written after the Scaleform GFx 4.3 source
bool Tracer::EmitGetProperty(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadMnObject& args, const int mn_index)
{
    const Multiname& mn = args.ArgMN;
    const bool super_tr = (opcode == Abc::Code::op_getsuper);
    const Traits* tr = GetValueTraits(args.ArgObject, super_tr);

    // run-time names, attributes and names of any namespace are not followed
    if (!mn.IsRunTime() && !mn.IsAttr() && !(mn.IsQName() && mn.IsAnyNamespace()))
    {
        if (tr)
        {
            VM& vm = GetVM();
            unsigned __int64 slot_ind = 0;

            if (mn.GetName().IsTraits())
                goto fall_back;

            if (!tr->IsInterface() && !IsPrimitiveType(tr) && !IsNamespaceType(tr))
            {
                // the object is on the stack
                if (tr->IsGlobal() && EmitGetClassTraits(st, mn, true))
                    return true;

                const SlotInfo* si = FindFixedSlot(vm, *tr, mn, slot_ind, 0);

                if (si)
                {
                    if (si->IsCode())
                    {
                        if (si->GetAValueInd().IsValid())
                        {
                            if (si->IsMethod())
                            {
                                // the super's method cannot be read through an absolute slot
                                if (opcode == Abc::Code::op_getproperty)
                                {
                                    if (mn.IsNameLate())
                                        PushNewOpCode(Abc::Code::op_pop);

                                    EmitGetAbsSlot(st, slot_ind);

                                    // the method is not called here, only held: its own function type
                                    InstanceTraits::Traits& itr = st.GetFunctType(tr->GetVT().GetValue(si->GetAValueInd()));
                                    st.PushOp(Value(itr, CanBeNull(itr)));

                                    return true;
                                }
                            }
                            else
                            {
                                if (mn.IsNameLate())
                                    PushNewOpCode(Abc::Code::op_pop);

                                // a getter: a call with no arguments
                                PushNewOpCode(opcode == Abc::Code::op_getsuper ? Abc::Code::op_callsupermethod
                                                                                : Abc::Code::op_callmethod,
                                              si->GetValueInd(), 0);

                                InstanceTraits::Traits& itr =
                                    GetVM().GetFunctReturnType(tr->GetVT().GetValue(si->GetAValueInd()), tr->GetAppDomain());

                                st.PushOp(Value(itr, CanBeNull(itr)));

                                return true;
                            }
                        }
                    }
                    else
                    {
                        {
                            Value type;

                            if (!st.GetPropertyType(*tr, *si, type))
                                return false;

                            st.PushOp(type);
                        }

                        if (mn.IsNameLate())
                            PushNewOpCode(Abc::Code::op_pop);

                        EmitGetAbsSlot(st, slot_ind);

                        return true;
                    }
                }
            }

            // the property is resolved at run time
            {
                unsigned __int64 slot_ind = 0;
                const SlotInfo* si = FindFixedSlot(GetVM(), *tr, mn, slot_ind, 0);

                if (si)
                {
                    {
                        Value type;

                        if (!st.GetPropertyType(*tr, *si, type))
                            return false;

                        st.PushOp(type);
                    }

                    // the original opcode stays
                    PushNewOpCode(opcode, mn_index);

                    return true;
                }

                // the predefined vector classes: the element type
                {
                    InstanceTraits::Traits* vitr = 0;

                    if (tr == &vm.GetITraitsVectorSInt())
                        vitr = &vm.GetITraitsSInt();
                    else if (tr == &vm.GetITraitsVectorUInt())
                        vitr = &vm.GetITraitsUInt();
                    else if (tr == &vm.GetITraitsVectorNumber())
                        vitr = &vm.GetITraitsNumber();
                    else if (tr == &vm.GetITraitsVectorString())
                        vitr = &vm.GetITraitsString();
                    else if (tr->GetTraitsType() == Traits_Vector_object && tr->IsInstanceTraits())
                    {
                        const ClassTraits::fl_vec::Vector_object& ctr =
                            static_cast<const ClassTraits::fl_vec::Vector_object&>(FUN_1420a2eb0(tr).GetClassTraits());
                        const ClassTraits::Traits& elem_ctr = ctr.GetEnclosedClassTraits();

                        vitr = &elem_ctr.GetInstanceTraits();
                    }

                    if (vitr)
                    {
                        st.PushOp(Value(*vitr, CanBeNull(*vitr)));

                        PushNewOpCode(opcode, mn_index);

                        return true;
                    }
                }
            }
        }
    }

fall_back:
    {
        st.PushOp(Value(GetObjectType(), Value::NullOrNot));

        PushNewOpCode(opcode, mn_index);
    }

    return true;
}
//END 142092350

}
}

}
}   // namespace f4m_142092350
