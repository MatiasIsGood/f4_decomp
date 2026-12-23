// src/f4staging/f4blk_1420d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1420d68a0
namespace f4m_1420d68a0 {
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

    void Resize(size_t newSize)
    {
        size_t oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            AllocT::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PopBack(size_t count = 1) { Resize(this->Size - count); }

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

    ValueType& Back() { return Data.Data[Data.Size - 1]; }
    const ValueType& Back() const { return Data.Data[Data.Size - 1]; }

    ValueType Pop()
    {
        ValueType t = Back();
        PopBack();
        return t;
    }

    void PopBack(size_t count = 1) { Data.PopBack(count); }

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

template <class ElemT, int Tag, class PolicyT>
class ArrayDH_POD : public ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >
{
public:
    ArrayDH_POD(MemoryHeap* heap) : ArrayBase<ArrayDataDH<ElemT, AllocatorDH_POD<ElemT, Tag>, PolicyT> >(heap) {}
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

template <class ElemT, int Tag>
struct AllocatorLH_POD : AllocatorBaseLH<Tag>, ConstructorPOD<ElemT>
{
};

// src: PDB 1.10.155 (class template, the array of movable objects in the global heap)
template <class ElemT, int Tag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
{
};

template <class ElemT, int Tag, class PolicyT>
class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
{
};

// src: PDB 1.10.155 (class template, members pData and BitsCount, Set, Clear and IsSet)
template <class AllocT>
class FixedBitSetBase
{
public:
    void Set(unsigned bitIndex) { pData[bitIndex >> 3] |= (1 << (bitIndex & 7)); }

    void Set(unsigned bitIndex, bool st) { (st) ? Set(bitIndex) : Clear(bitIndex); }

    void Clear(unsigned bitIndex) { pData[bitIndex >> 3] &= ~(1 << (bitIndex & 7)); }

    bool IsSet(unsigned bitIndex) const { return (pData[bitIndex >> 3] & (1 << (bitIndex & 7))) != 0; }

protected:
    unsigned char* pData;
    unsigned BitsCount;
};

// src: PDB 1.10.155 (class template, base)
template <int Tag>
class FixedBitSetDH : public FixedBitSetBase<AllocatorDH<unsigned char, Tag> >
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
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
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

namespace AS3
{
template <int Id>
class RefCountCollector;

struct TypeInfo;
extern const TypeInfo DAT_142ebe2d0;   // the verify error's type info (src: PDB 1.10.155)

class Class;
class Object;
class Traits;
class SlotInfo;
class VM;
class VMAppDomain;
class VMFile;
struct ThunkInfo;
class CheckResult;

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
    Traits& GetTraits() const { return *pTraits.GetPtr(); }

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

    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsString() const { return GetKind() == kString; }
    bool IsArtificialClass() const { return (Flags & 0x400) != 0; }
    const Class& AsClass() const;

    static const Value& GetUndefined();
    CheckResult Convert2NumberInline(double& result) const;
    void SetNumber(double v);

    const Traits& GetTraits() const { return *value.VS._2.pTraits; }

    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }

    static bool IsString(const KindType k) { return k == kString; }
    static bool IsTraits(const KindType k) { return k == kInstanceTraits || k == kClassTraits; }
    bool IsTraits() const { return IsTraits(GetKind()); }
    static bool IsInt(const KindType k) { return k > kBoolean && k < kNumber; }
    bool IsInt() const { return IsInt(GetKind()); }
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
    const Traits* GetParent() const { return pParent.GetPtr(); }

private:
    unsigned char unknown058[0x18];
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    unsigned char unknown07c[0x14];
    SPtr<const Traits> pParent;
    unsigned char unknown098[0x30];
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

// src: PDB 1.10.155 (class, base)
class ClassClass : public Traits
{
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

inline const Class& Value::AsClass() const { return *static_cast<const Class*>(value.VS._1.VObj); }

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

class Multiname;

// src: PDB 1.10.155 (class, the OpCode enumeration and the enumerators the tracer's property reads use)
class Code
{
public:
    enum OpCode
    {
        op_nop = 2,
        op_getsuper = 4,
        op_setsuper = 5,
        op_kill = 8,
        op_pushnull = 0x20,
        op_pushundefined = 0x21,
        op_pop = 0x29,
        op_swap = 0x2b,
        op_construct = 0x42,
        op_callmethod = 0x43,
        op_callsuper = 0x45,
        op_callproperty = 0x46,
        op_constructprop = 0x4a,
        op_callproplex = 0x4c,
        op_callsupervoid = 0x4e,
        op_callpropvoid = 0x4f,
        op_findpropstrict = 0x5d,
        op_findproperty = 0x5e,
        op_getlex = 0x60,
        op_setproperty = 0x61,
        op_getlocal = 0x62,
        op_getglobalscope = 0x64,
        op_getproperty = 0x66,
        op_initproperty = 0x68,
        op_getslot = 0x6c,
        op_setslot = 0x6d,
        op_getglobalslot = 0x6e,
        op_setglobalslot = 0x6f,
        op_convert_s = 0x70,
        op_convert_i = 0x73,
        op_convert_u = 0x74,
        op_convert_d = 0x75,
        op_convert_b = 0x76,
        op_add_ti = 0x79,
        op_add_td = 0x7c,
        op_coerce = 0x80,
        op_coerce_a = 0x82,
        op_coerce_s = 0x85,
        op_astypelate = 0x87,
        op_add_d = 0x9b,
        op_add = 0xa0,
        op_getabsslot = 0xb6,
        op_callsupermethod = 0xb9,
        op_callgetter = 0xba,
        op_callsupergetter = 0xbb,
        op_callobject = 0xce,
        op_getlocal0 = 0xd0,
        op_getlocal1 = 0xd1,
        op_getlocal2 = 0xd2,
        op_getlocal3 = 0xd3
    };
};
}

// src: PDB 1.10.155 (class, members Kind, Obj and Name, the copy constructor, the kind tests)
class Multiname
{
public:
    Multiname(const Multiname& other);
    Multiname(VMFile& file, const Abc::Multiname& mn);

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
// src: PDB 1.10.155 (typedef TCodeOffset)
typedef unsigned __int64 TCodeOffset;

// src: PDB 1.10.155 (function templates Read8 and ReadU30 over the code's element type)
template <typename T>
int Read8(const T* data, TCodeOffset& cp);
template <typename T>
int ReadU30(const T* data, TCodeOffset& cp);

template <>
inline int Read8<unsigned char>(const unsigned char* data, TCodeOffset& cp)
{
    return data[cp++];
}

template <>
int ReadU30<unsigned char>(const unsigned char* data, TCodeOffset& cp);

// src: PDB 1.10.155 (class, members Ind, NextIndex, NameIndex and Kind)
class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    MultinameKind Kind;
};

// src: PDB 1.10.155 (class, member const_multiname at 0x88, GetMultiname)
class ConstPool
{
public:
    const Multiname& GetMultiname(unsigned __int64 ind) const { return const_multiname[ind]; }

private:
    unsigned char unknown000[0x88];
    ArrayLH<Multiname, 339, ArrayDefaultPolicy> const_multiname;
    unsigned char unknown0a0[0x18];
};

// src: PDB 1.10.155 (class, member Const_Pool at 0x28, GetConstPool)
class File
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }

private:
    unsigned char unknown000[0x28];
    ConstPool Const_Pool;
    unsigned char unknown0e0[0x90];
};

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
    const Traits& GetOriginationTraits() const { return *OriginationTraits; }

private:
    unsigned char unknown000[0x28];
    VMAbcFile* pFile;
    unsigned char unknown030[0x10];
    const Traits* OriginationTraits;
    unsigned char unknown048[0x40];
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
    unsigned char unknown038[0x60];
};

class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File.GetPtr(); }
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }

private:
    Ptr<Abc::File> File;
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

    const ClassTraits::ClassClass& GetClassTraitsClassClass() const { return *TraitsClassClass.GetPtr(); }
    const ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.GetPtr(); }

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);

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

    unsigned char unknown000[0x1d0];
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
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
    StackReader(VM& vm, State& s) : VMRef(vm), StateRef(s), Num(0) {}

    VM& GetVM() const { return VMRef; }
    State& GetState() const { return StateRef; }

protected:
    void HaveRead(int n) { Num += n; }
    int GetRead() const { return Num; }
    Value PopOpValue();
    void CheckObject(const Value&) const {}
    int Read(Multiname& obj) const;

private:
    VM& VMRef;
    State& StateRef;
    int Num;
};

class MnReader
{
public:
    MnReader(VMAbcFile& file) : File(file) {}

    VMAbcFile& GetFile() const { return File; }
    const Abc::Multiname& GetMultiname(unsigned __int64 ind) const { return GetFile().GetConstPool().GetMultiname(ind); }

private:
    VMAbcFile& File;
};

struct ReadValue : public StackReader
{
    ReadValue(VM& vm, State& s);
    const Value ArgValue;
};

struct ReadValueObject : public ReadValue
{
    ReadValueObject(VM& vm, State& s);
    Value ArgObject;
};

struct ReadMn : public StackReader, public MnReader
{
    ReadMn(VMAbcFile& file, State& s, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadMnObject : public ReadMn
{
    ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
    ~ReadMnObject();
    const Value ArgObject;
};

struct ReadValueMn : public ReadValue, public MnReader
{
    ReadValueMn(VMAbcFile& file, State& s, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadValueMnObject : public ReadValueMn
{
    ReadValueMnObject(VMAbcFile& file, State& s, unsigned long mn_index);
    ~ReadValueMnObject();
    const Value ArgObject;
};

struct ReadArgs : public StackReader
{
    ReadArgs(VM& vm, State& s, unsigned long arg_count);
    unsigned int GetCallArgsNum() const { return ArgNum; }

    const unsigned int ArgNum;
    ArrayDH<Value, 2, ArrayDefaultPolicy> CallArgs;
    Value FixedArr[8];
};

struct ReadArgsMn : public ReadArgs, public MnReader
{
    ReadArgsMn(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index);
    Multiname ArgMN;
};

struct ReadArgsMnObject : public ReadArgsMn
{
    ReadArgsMnObject(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index);
    ~ReadArgsMnObject();
    const Value ArgObject;
};

// src: PDB 1.10.155 (class, the operand stack, PushOp, and the two readers of types that only the tracer calls)
class State : public NewOverrideBase<2>
{
    friend class AS3::Tracer;

public:
    const Value& BackOpValue() const { return OpStack.Back(); }
    Value& BackOpValue() { return OpStack.Back(); }
    __forceinline Value PopOpValue() { return OpStack.Pop(); }
    void PushOp(const Value& v) { OpStack.PushBack(v); }
    __forceinline void PushOp(InstanceTraits::Traits& tr, Value::TraceNullType isNull) { OpStack.PushBack(Value(tr, isNull)); }
    __forceinline void PushOp(ClassTraits::Traits& tr, Value::TraceNullType isNull) { OpStack.PushBack(Value(tr, isNull)); }

    void SetRegister(AbsoluteIndex index, const Value& v);
    void ConvertOpTo(InstanceTraits::Traits& tr, Value::TraceNullType isNull);
    void SwapOp();
    void exec_getglobalscope(bool simulate);
    void exec_getslot(unsigned long slot_index, bool simulate);
    void exec_swap(bool simulate);
    void exec_setslot(unsigned long slot_index, bool simulate);

private:
    InstanceTraits::Traits& GetFunctType(const Value& v) const;
    CheckResult GetPropertyType(const Traits& tr, const SlotInfo& si, Value& type) const;

    Tracer& GetTracer() const { return *pTracer; }
    VMAbcFile& GetFile() const;
    VM& GetVM() const;
    Value::TraceNullType CanBeNull(const InstanceTraits::Traits& tr) const;

    Tracer* pTracer;
    unsigned char unknown008[0x10];
    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    FixedBitSetDH<341> RegistersAlive;
};
}

// src: PDB 1.10.155 (struct, members MaxOpStackSize and OpCode)
struct MethodInfo
{
    unsigned __int64 MaxOpStackSize;
    ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
    unsigned char unknown020[0x28];
};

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

    const Traits* GetValueTraits(const Value& v, const bool super_tr = false) const;

    bool IsSIntType(const Value& v) const;
    bool IsUIntType(const Value& v) const;
    bool IsNumberType(const Value& v) const;
    bool IsBooleanType(const Value& v) const;
    bool IsStringType(const Value& v) const;
    bool IsNotObjectType(const Traits* tr) const;
    bool IsNotRefCountedType(const Traits* tr) const;
    bool IsPrimitiveType(const Traits* tr) const;
    bool ValueIsOfType(const Value& value, const ClassTraits::Traits& type) const;
    bool ValueIsOfType(const Value& value, const InstanceTraits::Traits& type) const;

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

    bool IsNotNullableType(const InstanceTraits::Traits* tr) const { return IsNumericType(tr) || tr == &GetBooleanType(); }
    InstanceTraits::Traits& GetClassType() const { return GetVM().GetClassTraitsClassClass().GetInstanceTraits(); }
    const Traits& GetOriginationTraits() const { return CF.GetOriginationTraits(); }

    Abc::Code::OpCode GetNewTopOpCode(unsigned __int64 num = 0) const
    {
        if (NewOpcodePos.GetSize() > num)
            return static_cast<Abc::Code::OpCode>(MI.OpCode[NewOpcodePos[NewOpcodePos.GetSize() - 1 - num]]);

        return Abc::Code::op_nop;
    }
    Abc::Code::OpCode GetNextOrigOpCode(unsigned __int64 bcp) const { return static_cast<Abc::Code::OpCode>(pCode[bcp]); }

    void SkipOrigOpCode(unsigned __int64& opcode_cp, unsigned __int64 new_cp);
    bool SubstituteGetlocal(unsigned __int64& bcp, unsigned __int64 ccp, TR::State& st, int src_reg_num);
    bool EmitSetProperty(const Abc::Code::OpCode opcode, const TR::ReadValueMnObject& args, const int mn_index);
    bool EmitGetProperty(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadMnObject& args, const int mn_index);
    bool EmitFindProperty(TR::State& st, const int mn_index, bool get_prop, const Abc::Code::OpCode consumer);
    void EmitPopPrevResult(TR::State& st);
    Abc::Code::OpCode GetOrigValueConsumer(unsigned __int64) const;

    bool SubstituteOpCode(const Abc::Code::OpCode opcode, unsigned __int64& bcp, TR::State& st);

    void EmitGetAbsSlot(TR::State& st, const unsigned __int64 index)
    {
        PushNewOpCode(Abc::Code::op_getabsslot, GlobalSlotIndex(AbsoluteIndex(index)).Get());
    }

    void PushNewOpCode(Abc::Code::OpCode opcode);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1);
    void PushNewOpCode(Abc::Code::OpCode opcode, unsigned __int64 arg1, unsigned __int64 arg2);

    bool EmitCall(const Abc::Code::OpCode opcode, TR::State& st, const TR::ReadArgsMnObject& args, const unsigned long mn_index);

    unsigned char unknown010[0x10];
    const CallFrame& CF;
    MethodInfo& MI;
    unsigned __int64 CurrOffset;
    unsigned char unknown038[0x10];
    const unsigned char* pCode;
    unsigned char unknown050[0x18];
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> OrigOpcodePos;
    ArrayDH_POD<unsigned __int64, 328, ArrayDefaultPolicy> NewOpcodePos;
    unsigned char unknown0a8[0x90];
};

inline VMAbcFile& TR::State::GetFile() const { return GetTracer().GetFile(); }
inline VM& TR::State::GetVM() const { return GetTracer().GetVM(); }

namespace TR
{
__forceinline Value StackReader::PopOpValue() { return StateRef.PopOpValue(); }

// The readers' construction, written inline where the unit defines them: each takes its values
// off the operand stack (a value first, then the object a name read needs), and a run-time
// multiname takes what it needs from the stack as well, counted in the reader.
// written after the Scaleform GFx 4.3 source
__forceinline ReadValue::ReadValue(VM& vm, State& s) : StackReader(vm, s), ArgValue(s.PopOpValue()) { HaveRead(1); }

__forceinline ReadValueObject::ReadValueObject(VM& vm, State& s) : ReadValue(vm, s), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadMn::ReadMn(VMAbcFile& file, State& s, unsigned long mn_index)
    : StackReader(file.GetVM(), s), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadMnObject::ReadMnObject(VMAbcFile& file, State& s, unsigned long mn_index) : ReadMn(file, s, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadValueMn::ReadValueMn(VMAbcFile& file, State& s, unsigned long mn_index)
    : ReadValue(file.GetVM(), s), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadValueMnObject::ReadValueMnObject(VMAbcFile& file, State& s, unsigned long mn_index)
    : ReadValueMn(file, s, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

__forceinline ReadArgsMn::ReadArgsMn(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index)
    : ReadArgs(file.GetVM(), s, arg_count), MnReader(file), ArgMN(file, GetMultiname(mn_index))
{
    HaveRead(Read(ArgMN));
}

__forceinline ReadArgsMnObject::ReadArgsMnObject(VMAbcFile& file, State& s, unsigned long arg_count, unsigned long mn_index)
    : ReadArgsMn(file, s, arg_count, mn_index), ArgObject(s.PopOpValue())
{
    HaveRead(1);
    CheckObject(ArgObject);
}

// Simulating the two stack operations the global-scope rewrite stands for
__forceinline void State::exec_swap(bool simulate)
{
    if (!simulate)
        GetTracer().PushNewOpCode(Abc::Code::op_swap);

    SwapOp();
}

// Setting a slot, simulated: the value and its object leave the stack
__forceinline void State::exec_setslot(unsigned long slot_index, bool simulate)
{
    if (!simulate)
        GetTracer().PushNewOpCode(Abc::Code::op_setslot, slot_index);

    ReadValueObject args(GetVM(), *this);
}

}
//END readers

//BEGIN 1420ae730
// The traits a traced value stands for (or its parent's when the super traits are asked for); the class
// of classes counts as the plain object class
// src: PC_PDB_2019 0x1420ae730 (function name, parameter names)
// @f4-second-body 0x1420ae730
// written after the Scaleform GFx 4.3 source
const Traits* Tracer::GetValueTraits(const Value& v, const bool super_tr) const
{
    const Traits* traits = 0;

    if (super_tr)
        traits = &GetOriginationTraits();

    if (traits == 0)
    {
        switch (v.GetKind())
        {
        case Value::kUndefined:
            traits = &GetVoidType();
            break;
        case Value::kInstanceTraits:
            traits = &v.GetInstanceTraits();
            break;
        case Value::kClassTraits:
            traits = &v.GetClassTraits();
            break;
        default:
            traits = &GetVM().GetValueTraits(v);
        }

        if (traits && traits == &GetVM().GetClassTraitsClassClass())
            traits = &GetVM().GetClassTraitsObject();
    }

    if (super_tr && traits)
        traits = traits->GetParent();

    return traits;
}
//END 1420ae730

//BEGIN 1420d68a0
// Replacing one original opcode with typed ones the tracer knows the result type of: a coercion the
// stack top already satisfies is dropped and the top is retagged, a property read or call becomes an
// absolute slot operation when the slot is known, the global-scope pairs become global slot
// operations, a construct of a known class becomes a plain construct, and an addition is typed by
// its operands. Anything else keeps the original opcode and this returns false.
// src: PC_PDB_2019 0x1420d68a0 (function name, parameter names)
// written after the Scaleform GFx 4.3 source
bool Tracer::SubstituteOpCode(const Abc::Code::OpCode opcode, unsigned __int64& bcp, TR::State& st)
{
    switch (opcode)
    {
    case Abc::Code::op_kill:
        {
            const int index = Abc::ReadU30(pCode, bcp);

            st.SetRegister(AbsoluteIndex(index), Value::GetUndefined());
            st.RegistersAlive.Clear(index);
            SkipOrigOpCode(bcp, bcp);
        }
        return true;
    case Abc::Code::op_coerce_a:
        {
            Value& v = st.BackOpValue();

            if (IsSIntType(v) || IsUIntType(v))
            {
                PushNewOpCode(Abc::Code::op_convert_d);

                if (v.IsInt())
                {
                    double num;
                    const CheckResult rc = v.Convert2NumberInline(num);

                    if (rc)
                        v.SetNumber(num);
                }
                else
                    st.ConvertOpTo(GetNumberType(), Value::NotNull);
            }
            else
                SkipOrigOpCode(bcp, bcp);
        }
        return true;
    case Abc::Code::op_coerce_s:
        {
            const Value& v = st.BackOpValue();

            if (v.GetKind() == Value::kString)
                return true;

            if (v.IsNull() || IsStringType(v))
            {
                const Value::TraceNullType null = v.IsNull() ? Value::Null : Value::NullOrNot;

                st.ConvertOpTo(GetStringType(), null);
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_coerce:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);
            const Abc::Multiname& mn = GetFile().GetConstPool().GetMultiname(mn_index);
            const Value& value = st.BackOpValue();

            const ClassTraits::Traits* ctr = GetVM().Resolve2ClassTraits(GetFile(), mn);

            if (ctr == 0)
            {
                GetVM().ThrowVerifyError(VM::Error(VM::eClassNotFoundError, GetVM()));

                return true;
            }

            InstanceTraits::Traits& itr = ctr->GetInstanceTraits();

            if (value.IsUndefined() && &itr != &GetClassType() && !IsNotObjectType(&itr) &&
                GetNewTopOpCode() == Abc::Code::op_pushundefined)
            {
                PushNewOpCode(Abc::Code::op_pushnull);
                st.ConvertOpTo(itr, Value::Null);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }

            if (value.IsNull() || ValueIsOfType(value, *ctr))
            {
                Value::TraceNullType null = CanBeNull(itr);

                if (value.IsNull())
                    null = Value::Null;

                st.ConvertOpTo(itr, null);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }

            SkipOrigOpCode(bcp, ccp);
            PushNewOpCode(Abc::Code::op_coerce, mn_index);
            st.ConvertOpTo(itr, Value::NullOrNot);
        }
        return true;
    case Abc::Code::op_getglobalscope:
        {
            unsigned __int64 ccp = bcp;
            const Abc::Code::OpCode next_opcode = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));

            if (next_opcode == Abc::Code::op_getslot)
            {
                st.exec_getglobalscope(true);

                const unsigned long slot_index = Abc::ReadU30(pCode, ccp);

                PushNewOpCode(Abc::Code::op_getglobalslot, slot_index);
                st.exec_getslot(slot_index, true);
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
            else if (next_opcode == Abc::Code::op_swap)
            {
                OrigOpcodePos.PushBack(ccp);

                const Abc::Code::OpCode next_opcode2 = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));

                if (next_opcode2 == Abc::Code::op_setslot)
                {
                    const unsigned long slot_index = Abc::ReadU30(pCode, ccp);

                    PushNewOpCode(Abc::Code::op_setglobalslot, slot_index);
                    st.exec_getglobalscope(true);
                    st.exec_swap(true);
                    st.exec_setslot(slot_index, true);
                    SkipOrigOpCode(bcp, ccp);

                    return true;
                }

                OrigOpcodePos.PopBack();
            }
        }
        break;
    case Abc::Code::op_getlocal:
        {
            unsigned __int64 ccp = bcp;
            const int reg_num = Abc::ReadU30(pCode, ccp);

            return SubstituteGetlocal(bcp, ccp, st, reg_num);
        }
    case Abc::Code::op_getlocal0:
        return SubstituteGetlocal(bcp, bcp, st, 0);
    case Abc::Code::op_getlocal1:
        return SubstituteGetlocal(bcp, bcp, st, 1);
    case Abc::Code::op_getlocal2:
        return SubstituteGetlocal(bcp, bcp, st, 2);
    case Abc::Code::op_getlocal3:
        return SubstituteGetlocal(bcp, bcp, st, 3);
    case Abc::Code::op_initproperty:
    case Abc::Code::op_setproperty:
    case Abc::Code::op_setsuper:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            TR::ReadValueMnObject args(GetFile(), st, mn_index);

            if (EmitSetProperty(opcode, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_getproperty:
    case Abc::Code::op_getsuper:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            TR::ReadMnObject args(GetFile(), st, mn_index);

            if (EmitGetProperty(opcode, st, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_findpropstrict:
        {
            unsigned __int64 ccp0 = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp0);
            unsigned __int64 ccp = ccp0;
            const Abc::Code::OpCode next_opcode = static_cast<Abc::Code::OpCode>(Abc::Read8(pCode, ccp));
            const Abc::Code::OpCode consumer = GetOrigValueConsumer(ccp0);

            if (next_opcode == Abc::Code::op_getproperty)
            {
                Abc::ReadU30(pCode, ccp);

                if (EmitFindProperty(st, mn_index, true, consumer))
                {
                    SkipOrigOpCode(bcp, ccp);

                    return true;
                }
            }
            else if (EmitFindProperty(st, mn_index, false, consumer))
            {
                SkipOrigOpCode(bcp, ccp0);

                return true;
            }
        }
        break;
    case Abc::Code::op_findproperty:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            if (EmitFindProperty(st, mn_index, false, Abc::Code::op_nop))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_getlex:
        {
            unsigned __int64 ccp = bcp;
            const int mn_index = Abc::ReadU30(pCode, ccp);

            if (EmitFindProperty(st, mn_index, true, Abc::Code::op_nop))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_callproplex:
    case Abc::Code::op_callpropvoid:
    case Abc::Code::op_callproperty:
    case Abc::Code::op_callsuper:
    case Abc::Code::op_callsupervoid:
        {
            unsigned __int64 ccp = bcp;
            const unsigned long mn_index = Abc::ReadU30(pCode, ccp);
            const unsigned long arg_count = Abc::ReadU30(pCode, ccp);

            TR::ReadArgsMnObject args(GetFile(), st, arg_count, mn_index);

            if (EmitCall(opcode, st, args, mn_index))
            {
                SkipOrigOpCode(bcp, ccp);

                return true;
            }
        }
        break;
    case Abc::Code::op_constructprop:
        {
            unsigned __int64 ccp = bcp;
            const unsigned long mn_index = Abc::ReadU30(pCode, ccp);
            const unsigned long arg_count = Abc::ReadU30(pCode, ccp);

            TR::ReadArgsMnObject args(GetFile(), st, arg_count, mn_index);

            if (!args.ArgMN.IsRunTime())
            {
                if (args.ArgObject.IsArtificialClass())
                {
                    switch (args.ArgObject.GetKind())
                    {
                    case Value::kClassTraits:
                        PushNewOpCode(Abc::Code::op_construct, arg_count);
                        st.PushOp(args.ArgObject.GetClassTraits().GetInstanceTraits(), Value::NotNull);
                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    case Value::kClass:
                        PushNewOpCode(Abc::Code::op_construct, arg_count);
                        st.PushOp(args.ArgObject.AsClass().GetClassTraits().GetInstanceTraits(), Value::NotNull);
                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    default:
                        break;
                    }
                }
                else if (arg_count == 0)
                {
                    VM& vm = GetVM();
                    const Traits* tr = GetValueTraits(args.ArgObject);
                    unsigned __int64 slot_ind;
                    const SlotInfo* si = FindFixedSlot(vm, *tr, args.ArgMN, slot_ind, 0);

                    if (si)
                    {
                        EmitGetAbsSlot(st, slot_ind);
                        PushNewOpCode(Abc::Code::op_construct, arg_count);

                        {
                            Value type;

                            if (!st.GetPropertyType(*tr, *si, type))
                                return false;

                            st.PushOp(type);
                        }

                        SkipOrigOpCode(bcp, ccp);

                        return true;
                    }
                }
            }

            PushNewOpCode(Abc::Code::op_constructprop, mn_index, arg_count);
            st.PushOp(GetObjectType(), Value::NotNull);
            SkipOrigOpCode(bcp, ccp);

            return true;
        }
    case Abc::Code::op_astypelate:
        {
            const Value class_ = st.PopOpValue();
            InstanceTraits::Traits* itr = 0;

            switch (class_.GetKind())
            {
            case Value::kInstanceTraits:
                itr = &class_.GetInstanceTraits();
                break;
            case Value::kClassTraits:
                itr = &class_.GetClassTraits().GetInstanceTraits();
                break;
            case Value::kClass:
                itr = &class_.AsClass().GetClassTraits().GetInstanceTraits();
                break;
            default:
                break;
            }

            if (itr != 0)
            {
                const Value& value = st.BackOpValue();

                if (value.IsNull() || ValueIsOfType(value, *itr))
                {
                    EmitPopPrevResult(st);
                    SkipOrigOpCode(bcp, bcp);
                    st.ConvertOpTo(*itr, Value::NullOrNot);

                    return true;
                }
                else if (IsNotRefCountedType(itr))
                    itr = &GetObjectType();

                st.ConvertOpTo(*itr, Value::NullOrNot);
            }

            PushNewOpCode(Abc::Code::op_astypelate);

            return true;
        }
    case Abc::Code::op_convert_i:
        {
            const Value& value = st.BackOpValue();

            if (IsSIntType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_u:
        {
            const Value& value = st.BackOpValue();

            if (IsUIntType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_d:
        {
            const Value& value = st.BackOpValue();

            if (IsNumberType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_b:
        {
            const Value& value = st.BackOpValue();

            if (IsBooleanType(value))
            {
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_convert_s:
        {
            const Value& value = st.BackOpValue();

            if (value.IsNull() || IsStringType(value))
            {
                st.ConvertOpTo(GetStringType(), Value::NullOrNot);
                SkipOrigOpCode(bcp, bcp);

                return true;
            }
        }
        break;
    case Abc::Code::op_add:
        {
            const Value _2 = st.PopOpValue();
            const Value _1 = st.PopOpValue();

            const Traits* _1tr = GetValueTraits(_1);
            const Traits* _2tr = GetValueTraits(_2);

            if (_1tr == &GetStringType() || _2tr == &GetStringType())
            {
                PushNewOpCode(Abc::Code::op_add);
                st.PushOp(Value(GetStringType(), Value::NullOrNot));
            }
            else if (IsNumberType(_1) && IsNumberType(_2))
            {
                PushNewOpCode(Abc::Code::op_add_td);
                st.PushOp(Value(GetNumberType(), Value::NotNull));
            }
            else if (GetNextOrigOpCode(bcp) == Abc::Code::op_convert_d)
            {
                PushNewOpCode(Abc::Code::op_add_d);
                SkipOrigOpCode(bcp, bcp + 1);
                st.PushOp(Value(GetNumberType(), Value::NotNull));
            }
            else if (IsSIntType(_1) && IsSIntType(_2))
            {
                PushNewOpCode(Abc::Code::op_add_ti);
                st.PushOp(Value(GetSIntType(), Value::NotNull));
            }
            else
            {
                PushNewOpCode(Abc::Code::op_add);

                if (IsPrimitiveType(_1tr) && IsPrimitiveType(_2tr))
                    st.PushOp(Value(GetNumberType(), Value::NotNull));
                else
                    st.PushOp(Value(GetObjectType(), Value::NullOrNot));
            }

            return true;
        }
    default:
        break;
    }

    return false;
}
//END 1420d68a0

// src: PC_PDB_2019 0x1420b55a0 (function name)
// @f4-second-body 0x1420b55a0
bool Tracer::IsStringType(const Value& v) const
{
    return GetValueTraits(v) == &GetStringType();
}

// src: PC_PDB_2019 0x1420b4430 (function name)
// @f4-second-body 0x1420b4430
bool Tracer::IsNotObjectType(const Traits* tr) const
{
    return IsNumericType(tr) || tr == &GetBooleanType() || tr == &GetVoidType() || tr == &GetStringType();
}

// src: PC_PDB_2019 0x1420c6890 (function name)
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    switch (GetKind())
    {
    case kUndefined:
    case kBoolean:
    case kInt:
    case kUInt:
    case kNumber:
    case kThunk:
    case kMethodInd:
    case kVTableInd:
    case kInstanceTraits:
    case kClassTraits:
        break;
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VNs) & 1)
            value.VS._1.VNs = reinterpret_cast<Instances::fl::Namespace*>(reinterpret_cast<unsigned __int64>(value.VS._1.VNs) - 1);
        else if (value.VS._1.VNs)
            value.VS._1.VNs->Release();
        break;
    case kObject:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kClass:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kFunction:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kThunkFunction:
        if (reinterpret_cast<unsigned __int64>(value.VS._1.VObj) & 1)
            value.VS._1.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._1.VObj) - 1);
        else if (value.VS._1.VObj)
            value.VS._1.VObj->Release();
        break;
    case kThunkClosure:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VObj) & 1)
            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._2.VObj) - 1);
        else if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    case kVTableIndClosure:
        if (reinterpret_cast<unsigned __int64>(value.VS._2.VObj) & 1)
            value.VS._2.VObj = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(value.VS._2.VObj) - 1);
        else if (value.VS._2.VObj)
            value.VS._2.VObj->Release();
        break;
    }
}

// src: PC_PDB_2019 0x1420ae7f0 (function name)
// @f4-second-body 0x1420ae7f0
Traits& VM::GetValueTraits(const Value& v) const
{
    switch (v.GetKind())
    {
    case Value::kBoolean:
        return GetITraitsBoolean();
    case Value::kInt:
        return GetITraitsSInt();
    case Value::kUInt:
        return GetITraitsUInt();
    case Value::kNumber:
        return GetITraitsNumber();
    case Value::kString:
        if (v.GetStringNode())
            return GetITraitsString();
        return GetITraitsObject();
    case Value::kNamespace:
        return GetITraitsNamespace();
    case Value::kObject:
    case Value::kClass:
    case Value::kFunction:
    case Value::kThunkFunction:
        if (v.IsNull())
            return GetITraitsObject();
        return v.GetObject()->GetTraits();
    case Value::kThunk:
    case Value::kThunkClosure:
        return GetClassTraitsFunction().GetThunkTraits();
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        return GetClassTraitsFunction().GetVTableTraits();
    case Value::kInstanceTraits:
        return v.GetInstanceTraits();
    case Value::kClassTraits:
        return v.GetClassTraits();
    default:
        return GetITraitsVoid();
    }
}

// src: PC_PDB_2019 0x1420aa6c0 (function name)
// @f4-second-body 0x1420aa6c0
CheckResult TR::State::GetPropertyType(const Traits& obj_traits, const SlotInfo& si, Value& type) const
{
    if (si.IsCode() && si.GetAValueInd().IsValid())
    {
        if (si.IsMethod())
        {
            InstanceTraits::Traits& tr = GetFunctType(obj_traits.GetVT().GetValue(si.GetAValueInd()));
            type = Value(tr, CanBeNull(tr));
            return true;
        }
        else
        {
            InstanceTraits::Traits& tr = GetVM().GetFunctReturnType(obj_traits.GetVT().GetRaw(si.GetAValueInd()), GetFile().GetAppDomain());
            type = Value(tr, CanBeNull(tr));
            return true;
        }
    }

    const ClassTraits::Traits* ctr = si.GetDataType(GetVM());
    if (ctr == 0)
    {
        GetVM().ThrowVerifyError(VM::Error(VM::eClassNotFoundError, GetVM()));
        return false;
    }

    if (si.IsClass() || si.IsClassType())
        type = Value(*const_cast<ClassTraits::Traits*>(ctr), Value::NotNull);
    else
    {
        InstanceTraits::Traits& tr = ctr->GetInstanceTraits();
        type = Value(tr, CanBeNull(tr));
    }

    return true;
}

// src: PC_PDB_2019 0x142080fd0 (function name)
// @f4-second-body 0x142080fd0
void Value::Assign(const Value& other)
{
    if (&other != this)
    {
        Release();
        _mm_prefetch(reinterpret_cast<const char*>(&other), _MM_HINT_T1);
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        AddRef();
    }
}

}
}

}
}   // namespace f4m_1420d68a0
