// src/f4staging/f4blk_1420d0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420d2340
namespace f4m_1420d2340 {
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;
    typedef ptrdiff_t SPInt;

    // src: PDB 1.10.155 (class template, the base of the reference-counted classes of a heap)
    template <int StatTag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    // src: PDB 1.10.155 (struct template, the allocator of movable objects in the local heap)
    template <class ElemT, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: member Data; the size and the policy after it are a gap)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        typedef ElemT ItemType;

        ElemT* Data;
        unsigned char unknown008[0x10];
    };

    // src: PDB 1.10.155 (struct template, base)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
    };

    // src: PDB 1.10.155 (class template, member Data, operator[])
    template <class DataT>
    class ArrayBase
    {
    public:
        typename DataT::ItemType& operator[](UPInt pos) { return Data.Data[pos]; }

        DataT Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ElemT, int StatTag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, member pV, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        T* GetPtr() const { return pV; }

    private:
        T* pV;
    };

    namespace GFx
    {
        class ASString;

        namespace AS3
        {
            namespace Abc
            {
                class TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            template <int StatTag>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, the states, member RefCount, the first slots, AddRef and Release); the
            // reference count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000
            // (literals, the PDB lacks those enumerators); the collector links before the count are one gap
            template <int StatTag>
            class RefCountBaseGC : public NewOverrideBase<StatTag>
            {
                template <class T>
                friend class SPtr;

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

                virtual void ForEachChild_GC(RefCountCollector<StatTag>*, void (*)(RefCountCollector<StatTag>*, const RefCountBaseGC<StatTag>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned int>(state) & 7u) << 28); }
                bool IsRefCntZero() const { return (RefCount & 0x3FFFFF) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return (--RefCount) & 0x3FFFFF; }

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }
                void Release() const;
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines it after the class
            template <int StatTag>
            inline void RefCountBaseGC<StatTag>::Release() const
            {
                if (IsRefCntZero())
                    return;

                Decrement();
                ReleaseInternal();
            }

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class, base and size; the members are a gap)
            class VMFile : public GASRefCountBase
            {
            private:
                unsigned char unknown028[0x70];
            };

            // src: PDB 1.10.155 (class, base and size; the members are a gap)
            class VMAbcFile : public VMFile
            {
            private:
                unsigned char unknown098[0x50];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base and size; the members are a gap)
                    class Namespace : public GASRefCountBase
                    {
                    private:
                        unsigned char unknown028[0x40];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject; the constructors, the destructor, the assignment, Set, AddRef
            // and Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* obj = 0)
                    : pObject(obj)
                {
                    AddRef();
                }
                SPtr(Pickable<T> picked)
                    : pObject(picked.GetPtr())
                {
                }
                ~SPtr()
                {
                    Release();
                }

                SPtr<T>& operator=(const SPtr<T>& from)
                {
                    return Set(from);
                }

                SPtr<T>& Set(const SPtr<T>& from)
                {
                    if (&from != this)
                    {
                        from.AddRef();
                        Release();

                        pObject = from.pObject;
                    }

                    return *this;
                }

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
                        // A pointer with its low bit set holds no reference: the bit is cleared, nothing is released
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

                mutable T* pObject;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, the assignment, Get)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(SPInt value) : Index(value) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& from)
                {
                    Index = from.Index;
                    return *this;
                }

                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            private:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the attributes, the bit fields and members, the constructor from a script trait, the
            // destructor, the assignment, SetFlagsFromInt)
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0,
                    aReadOnly = 1,
                    aDontEnum = 2,
                    aDontDelete = 4,
                    aInternal = 8,
                    aCppBinding = 0x10
                };

                enum BindingType
                {
                    BT_Unknown = 0
                };

                SlotInfo(Pickable<const Instances::fl::Namespace> space, VMAbcFile& abcFile, const Abc::TraitInfo& trait, int attrs);
                ~SlotInfo();

                SlotInfo& operator=(const SlotInfo& other);

            private:
                void SetFlagsFromInt(int a);

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                mutable SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum and VArray, the nested Pair with its member Value, SetSlotInfo,
            // SetKey); the parent pointer, the pair's key and previous index and the name set are gaps
            class Slots
            {
            public:
                struct Pair
                {
                    unsigned char unknown000[0x10];
                    SlotInfo Value;
                };

            protected:
                void SetSlotInfo(AbsoluteIndex ind, const ASString& name, const SlotInfo& v);
                void SetKey(AbsoluteIndex ind, const ASString& k);

            private:
                UPInt FirstOwnSlotNum;
                unsigned char unknown008[8];
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                unsigned char unknown028[8];
            };

            // src: PDB 1.10.155 (class, bases, SetSlot, size; the members after the bases are a gap)
            class Traits : public GASRefCountBase, public Slots
            {
            protected:
                void SetSlot(AbsoluteIndex index, const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool _const = false);

            private:
                unsigned char unknown058[0x70];
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, base and size; the member after the base is a gap)
                class Traits : public AS3::Traits
                {
                private:
                    unsigned char unknown0c8[8];
                };
            }

            // The slot record of a script trait: its namespace, file and trait, the attribute flags set one by one
            // src: PDB 1.10.155 (class and method name)
            // written after the Scaleform GFx 4.3 source
            SlotInfo::SlotInfo(Pickable<const Instances::fl::Namespace> space, VMAbcFile& abcFile, const Abc::TraitInfo& trait, int attrs)
                : ReadOnly(false), DontEnum(false), DontDelete(false), Internal(false), CppBinding(false), BindType(BT_Unknown), ValueInd(-1),
                  Padding01(0), pNs(space), File(&abcFile), TI(&trait)
            {
                SetFlagsFromInt(attrs);
            }

            // src: PC_PDB_2019 0x14206dde0 (function name)
            // @f4-second-body 0x14206dde0
            // written after the Scaleform GFx 4.3 source
            SlotInfo::~SlotInfo()
            {
            }

            // src: PC_PDB_2019 0x1420cfc70 (function name, parameter name)
            // @f4-second-body 0x1420cfc70
            // written after the Scaleform GFx 4.3 source
            void SlotInfo::SetFlagsFromInt(int a)
            {
                ReadOnly = (a & aReadOnly) != 0;
                DontEnum = (a & aDontEnum) != 0;
                DontDelete = (a & aDontDelete) != 0;
                Internal = (a & aInternal) != 0;
                CppBinding = (a & aCppBinding) != 0;
            }

            // src: PC_PDB_2019 0x1420720d0 (function name, parameter name)
            // @f4-second-body 0x1420720d0
            // written after the Scaleform GFx 4.3 source
            SlotInfo& SlotInfo::operator=(const SlotInfo& other)
            {
                if (this != &other)
                {
                    ReadOnly = other.ReadOnly;
                    DontEnum = other.DontEnum;
                    DontDelete = other.DontDelete;
                    Internal = other.Internal;
                    CppBinding = other.CppBinding;
                    BindType = other.BindType;
                    pNs = other.pNs;
                    CTraits = other.CTraits;
                    File = other.File;
                    TI = other.TI;
                    ValueInd = other.ValueInd;
                }

                return *this;
            }

            // src: PC_PDB_2019 0x1420d2490 (function name, parameter names)
            // @f4-second-body 0x1420d2490
            // written after the Scaleform GFx 4.3 source
            void Slots::SetSlotInfo(AbsoluteIndex ind, const ASString& name, const SlotInfo& v)
            {
                VArray[ind.Get() - FirstOwnSlotNum].Value = v;
                SetKey(ind, name);
            }

            // The slot at index gets a new record for a script trait and its name
            // src: PC_PDB_2019 0x1420d2340 (function name, parameter names)
            // written after the Scaleform GFx 4.3 source
            void Traits::SetSlot(AbsoluteIndex index, const ASString& name, Pickable<const Instances::fl::Namespace> ns, VMAbcFile& file, const Abc::TraitInfo& ti, bool _const)
            {
                SetSlotInfo(index, name, SlotInfo(ns, file, ti, (_const ? (SlotInfo::aDontEnum | SlotInfo::aReadOnly) : SlotInfo::aDontEnum)));
            }
        }
    }
}
}   // namespace f4m_1420d2340

// @f4 0x1420d2630
namespace f4m_1420d2630 {
// src: PC_PDB_2019 0x1420d2630 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots)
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
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (struct template, the allocator of movable objects in the local heap)
template <class ElemT, int StatTag>
struct AllocatorLH
{
};

// src: PDB 1.10.155 (struct template, the array data base: members Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ItemType;

    ElemT* Data;
    unsigned __int64 Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
};

// src: PDB 1.10.155 (class template, member Data, operator[])
template <class DataT>
class ArrayBase
{
public:
    typename DataT::ItemType& operator[](unsigned __int64 at) { return Data.Data[at]; }

    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int StatTag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
{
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

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
};

// src: PDB 1.10.155 (class, base, the destructor)
class ASString : public ASConstString
{
public:
    ~ASString() { pNode->Release(); }
};

namespace AS3
{
class Object;
class Traits;
class VM;
class VTable;
class VMAbcFile;
class STPtr;
struct TypeInfo;

namespace ClassTraits
{
    class Traits;
}

namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}

template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(bool success) : Result(success) {}
    CheckResult(const CheckResult& source) : Result(source.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class Value;
    friend class STPtr;
    template <class T>
    friend class SPtr;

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

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void Release() const;
    void ReleaseInternal() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name)
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, member Index, the constructor, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(__int64 value) : Index(value) {}

    unsigned long Get() const { return static_cast<unsigned long>(Index); }

private:
    __int64 Index;
};

// src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, SetPtr)
template <class T>
class SPtr
{
public:
    SPtr<T>& operator=(T* object)
    {
        return SetPtr(object);
    }

    SPtr<T>& SetPtr(T* p);

private:
    T* pObject;
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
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

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind and object
// tag enumerators, GetKind, the kind tests, GetObjectA, GetGASRefCountBase, GetStringNode, GetObjectTag, the
// conversions, operator=, Assign, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal, AddRefWeakRef,
// Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef, GetUndefined)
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

    enum ObjectTag
    {
        otInvalid = -1,
        otObject = 0,
        otClass = 2,
        otFunction = 4,
        otNamespace = 6,
        ObjectTagMask = 6
    };

    // a copy, with a reference taken on what it holds
    __forceinline Value(const Value& source)
        : Flags(source.Flags)
        , Bonus(source.Bonus)
        , value(source.value)
    {
        source.AddRef();
    }

    __forceinline Value() : Flags(kUndefined) {}

    ~Value() { Release(); }

    static const Value& GetUndefined();

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    operator bool&() { return value; }
    operator long&() { return value; }
    operator unsigned long&() { return value; }
    operator double&() { return value; }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    GASRefCountBase* GetGASRefCountBase() const { return reinterpret_cast<GASRefCountBase*>(value.VS._1.VObj); }
    ObjectTag GetObjectTag() const;
    ASStringNode* GetStringNode() const { return value; }

    static bool IsClass(const KindType kind) { return kind == kClass; }
    bool IsClass() const { return IsClass(GetKind()); }
    static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsNamespace(const KindType kind) { return kind == kNamespace; }
    bool IsNamespace() const { return IsNamespace(GetKind()); }
    static bool IsString(const KindType kind) { return kind == kString; }
    static bool IsFunction(const KindType kind) { return kind == kFunction; }
    static bool IsThunk(const KindType kind) { return kind == kThunk; }
    static bool IsThunkFunction(const KindType kind) { return kind == kThunkFunction; }
    static bool IsMethodInd(const KindType kind) { return kind == kMethodInd; }
    static bool IsVTableInd(const KindType kind) { return kind == kVTableInd; }
    static bool IsClosure(const KindType kind) { return kind > kThunkFunction; }
    static bool IsCallable(const KindType kind) { return IsClosure(kind) || IsFunction(kind) || IsThunk(kind) || IsThunkFunction(kind) || IsMethodInd(kind) || IsVTableInd(kind) || kind == kObject || kind == kClass; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsPrimitive(const KindType kind) { return (kind < kThunk || kind == kString); }
    bool IsPrimitive() const { return IsPrimitive(GetKind()); }
    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    Value& operator=(const Value& source)
    {
        Assign(source);
        return *this;
    }

    void Assign(const Value& other);

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversions)
    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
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

        operator bool&() { return VS._1.VBool; }
        operator long&() { return VS._1.VInt; }
        operator unsigned long&() { return VS._1.VUInt; }
        operator double&() { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }

        double VNumber;
        VStruct VS;
    };

    __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
    __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

    __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();

    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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

// The tag bits of a tagged object word
inline Value::ObjectTag GetObjectTag(unsigned __int64 word)
{
    return static_cast<Value::ObjectTag>(word & Value::ObjectTagMask);
}

// src: PDB 1.10.155 (class, member pObject, SetValue, GetAddrNoTag, GetRawAddr, MakeAddr, AddRef, Release): a
// slot pointer whose bits 1 and 2 keep the kind of object it holds
class STPtr
{
public:
    STPtr& SetValue(const Value& v);

private:
    GASRefCountBase* GetAddrNoTag() const
    {
        return reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(pObject) & ~static_cast<unsigned __int64>(Value::ObjectTagMask));
    }
    GASRefCountBase* GetRawAddr() const
    {
        return reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(GetAddrNoTag()) & ~1);
    }

    static GASRefCountBase* MakeAddr(const Value& v);

    void AddRef() const;
    void Release() const;

    mutable GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class; its members are one gap)
class Slots
{
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, the QNameFormat enumeration and its enumerators, the
// virtual slots 3 to 10, GetVT); the members after the bases are a gap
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
    virtual ASString GetQualifiedName(QNameFormat) const = 0;
    virtual unsigned int GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object&) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;

    VTable& GetVT() const;

private:
    unsigned char unknown058[0x70];
};

namespace ClassTraits
{
    // src: PDB 1.10.155 (class, base, the virtual slot Coerce)
    class Traits : public AS3::Traits
    {
    public:
        virtual bool Coerce(const Value&, Value&) const;
    };
}

// src: PDB 1.10.155 (class, GetValue)
class VTable
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};

// src: PDB 1.10.155 (class, base, member pTraits, Set); the members after it are a gap
class Object : public GASRefCountBase
{
public:
    // The object slot takes the value's object
    void Set(SPtr<Object>& held, const Value& from)
    {
        held = from.GetObjectA();
    }

private:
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

        // src: PDB 1.10.155 (class, base, member Values, SetValueArray); the members before it are a gap
        class GlobalObjectCPP : public GlobalObject
        {
        public:
            void SetValueArray(AbsoluteIndex ind, const Value& v)
            {
                Values[ind.Get()] = v;
            }

        private:
            unsigned char unknown040[0x70];
            ArrayLH<Value, 2, ArrayDefaultPolicy> Values;
        };
    }
}

extern const TypeInfo DAT_142ebdb48;   // fl::ReferenceErrorTI (src: PDB 1.10.155)
extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)
extern const TypeInfo DAT_142ebe2d0;   // fl::VerifyErrorTI (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, members InInitializer and HandleException, the ErrorID enumeration and its enumerators,
// the nested class Error with ID, Message and its constructor, IsException, IsInInitializer, GetValueTraits,
// ExecuteUnsafe, ExecuteInternalUnsafe, ThrowReferenceError, ThrowTypeError, ThrowVerifyError, ThrowErrorInternal);
// the members between are gaps
class VM
{
    friend class SlotInfo;

public:
    enum ErrorID
    {
        eCallOfNonFunctionError = 1006,
        eClassNotFoundError = 1014,
        eCheckTypeFailedError = 1034,
        eCannotAssignToMethodError = 1037,
        eWriteSealedError = 1056,
        eConstWriteError = 1074
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    Traits& GetValueTraits(const Value&) const;

    void ThrowReferenceError(const Error& e);
    void ThrowTypeError(const Error& e);
    void ThrowVerifyError(const Error& failure);

    bool IsException() const { return HandleException; }

    __forceinline void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }

private:
    bool IsInInitializer() const { return InInitializer > 0; }

    void ThrowErrorInternal(const Error&, const TypeInfo&);
    void ExecuteInternalUnsafe(const Value&, const Value&, Value&, unsigned int, const Value*, bool = false);

    unsigned char unknown000[0x28];
    int InInitializer;
    unsigned char unknown02c[0x7c];
    bool HandleException;
};

// src: PDB 1.10.155 (class, the attributes, the binding types, the bit fields and members, IsReadonly, IsCode,
// GetBindingType, GetDataType, SetSlotValue)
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

    bool IsReadonly() const { return ReadOnly != 0; }
    bool IsCode() const { return GetBindingType() > BT_ConstChar; }

    CheckResult SetSlotValue(VM& vm, const Value& v, const Value& _this, const VTable* vt) const;

    const ClassTraits::Traits* GetDataType(VM& vm) const;

    BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x20];
};

// A plain value written into the object's slot at the offset
__forceinline void SetSlotValue(Object* const target, unsigned long at, const Value& stored)
{
    (*reinterpret_cast<Value*>(reinterpret_cast<char*>(target) + at)) = stored;
}

// The tagged object slot at the offset takes the value's object
__forceinline void SetSlotObjectAS(Object* const target, unsigned long at, const Value& stored)
{
    (*reinterpret_cast<STPtr*>(reinterpret_cast<char*>(target) + at)).SetValue(stored);
}

// The object pointer slot at the offset takes the value's object
__forceinline void SetSlotObjectCpp(Object* const target, unsigned long at, const Value& stored)
{
    target->Set(*reinterpret_cast<SPtr<Object>*>(reinterpret_cast<char*>(target) + at), stored);
}

// A bool written into the object's slot at the offset
__forceinline void SetSlotBoolean(Object* const target, unsigned long at, bool flag)
{
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(target) + at) = flag;
}

// A signed integer written into the object's slot at the offset
__forceinline void SetSlotSInt(Object* const target, unsigned long at, long number)
{
    *reinterpret_cast<long*>(reinterpret_cast<char*>(target) + at) = number;
}

// An unsigned integer written into the object's slot at the offset
__forceinline void SetSlotUInt(Object* const target, unsigned long at, unsigned long number)
{
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(target) + at) = number;
}

// A double written into the object's slot at the offset
__forceinline void SetSlotNumber(Object* const target, unsigned long at, double number)
{
    *reinterpret_cast<double*>(reinterpret_cast<char*>(target) + at) = number;
}

// src: PC_PDB_2019 0x1420d2520 (function name, parameter names)
// The string slot at the offset takes the node, the old node let go first
__forceinline void SetSlotStringNode(Object* const obj, unsigned long offset, ASStringNode* v)
{
    char* at = reinterpret_cast<char*>(obj) + offset;
    ASStringNode** held = reinterpret_cast<ASStringNode**>(at);

    if (*held)
        (*held)->Release();

    *reinterpret_cast<ASStringNode**>(at) = v;
    if (*held)
        (*held)->AddRef();
}

// The object of a value, with a reference taken
// src: PC_PDB_2019 0x14207db20 (function name)
inline void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

// The object of a closure value, with a reference taken
// src: PC_PDB_2019 0x14207dac0 (function name)
inline void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

// src: PC_PDB_2019 0x14207dae0 (function name)
// @f4-second-body 0x14207dae0
// A reference taken on whatever the value's kind holds
void Value::AddRefInternal() const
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

// src: PC_PDB_2019 0x14207db50 (function name)
// @f4-second-body 0x14207db50
// One more reference on the weak proxy
void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak proxy let go and the value cleared to undefined
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

// The tag of the kind of object the value holds (the library defines it in its .cpp)
Value::ObjectTag Value::GetObjectTag() const
{
    switch (GetKind())
    {
    case kFunction:
        return otFunction;
    case kObject:
        return otObject;
    case kClass:
        return otClass;
    case kNamespace:
        return otNamespace;
    default:
        break;
    }

    return otInvalid;
}

// src: PC_PDB_2019 0x14207da20 (function name)
// @f4-second-body 0x14207da20
// A reference taken on the object, the tag bits and the no-reference bit stripped
void STPtr::AddRef() const
{
    if (pObject)
        GetRawAddr()->AddRef();
}

// src: PC_PDB_2019 0x1420c65f0 (function name)
// @f4-second-body 0x1420c65f0
// The object let go; a word with its low bit set holds no reference: only that bit is cleared, the tag kept
void STPtr::Release() const
{
    if (pObject)
    {
        GASRefCountBase* plain = GetAddrNoTag();

        if (reinterpret_cast<unsigned __int64>(plain) & 1)
        {
            Value::ObjectTag kindTag = GetObjectTag(reinterpret_cast<unsigned __int64>(pObject));
            pObject = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(plain) - 1 + kindTag);
        }
        else
            plain->Release();
    }
}

// src: PC_PDB_2019 0x1420d3ce0 (function name, parameter name)
// @f4-second-body 0x1420d3ce0
// The slot takes the value's object with its tag, the old one let go first
STPtr& STPtr::SetValue(const Value& v)
{
    GASRefCountBase* tagged = MakeAddr(v);

    if (tagged != pObject)
    {
        Release();
        pObject = tagged;
        AddRef();
    }

    return *this;
}

// src: PC_PDB_2019 0x1420b6e50 (function name, parameter name)
// @f4-second-body 0x1420b6e50
// The tagged word of an object or namespace value; none for any other kind or a null object
GASRefCountBase* STPtr::MakeAddr(const Value& v)
{
    GASRefCountBase* tagged = 0;

    if (v.IsObject() || v.IsNamespace())
    {
        GASRefCountBase* base = v.GetGASRefCountBase();

        if (base)
            tagged = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(base) | v.GetObjectTag());
    }

    return tagged;
}

// src: PC_PDB_2019 0x1420d87d0 (function name, parameter name)
// @f4-second-body 0x1420d87d0
// A reference error thrown
void VM::ThrowReferenceError(const Error& e)
{
    ThrowErrorInternal(e, DAT_142ebdb48);
}

// src: PDB 1.10.155 (function name, parameter name)
// @f4-second-body 0x1420d8800
// A type error thrown
void VM::ThrowTypeError(const Error& e)
{
    ThrowErrorInternal(e, DAT_142ebdf70);
}

// src: PDB 1.10.155 (function name)
// A verify error thrown
void VM::ThrowVerifyError(const Error& failure)
{
    ThrowErrorInternal(failure, DAT_142ebe2d0);
}

// The value stored into this slot of the object behind _this: coerced to the slot's data type (classes and code
// slots taken as they are), then written by the slot's binding, or passed to the setter of an accessor slot; a
// read-only slot outside an initializer, a getter-only or constant slot and a method slot throw
// written after the Scaleform GFx 4.3 source
CheckResult SlotInfo::SetSlotValue(VM& vm, const Value& v, const Value& _this, const VTable* vt) const
{
    if (IsReadonly() && !vm.IsInInitializer())
    {
        vm.ThrowReferenceError(VM::Error(VM::eConstWriteError, vm));
        return false;
    }

    Value r;
    if (v.IsClass() || IsCode())
    {
        r = v;
    }
    else
    {
        const ClassTraits::Traits* dataType = GetDataType(vm);

        if (dataType == 0)
        {
            vm.ThrowVerifyError(VM::Error(VM::eClassNotFoundError, vm));
            return false;
        }

        if (!dataType->Coerce(v, r))
        {
            vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
            return false;
        }
    }

    const unsigned long slotIndex = ValueInd;
    const BindingType binding = GetBindingType();
    switch (binding)
    {
    case BT_ValueArray:
        {
            Instances::fl::GlobalObjectCPP* globals = static_cast<Instances::fl::GlobalObjectCPP*>(_this.GetObjectA());
            globals->SetValueArray(AbsoluteIndex(ValueInd), r);
        }
        break;
    case BT_Value:
        AS3::SetSlotValue(_this.GetObjectA(), slotIndex, r);
        break;
    case BT_ObjectAS:
        SetSlotObjectAS(_this.GetObjectA(), slotIndex, r);
        break;
    case BT_ObjectCpp:
        SetSlotObjectCpp(_this.GetObjectA(), slotIndex, r);
        break;
    case BT_Boolean:
        SetSlotBoolean(_this.GetObjectA(), slotIndex, r);
        break;
    case BT_Int:
        SetSlotSInt(_this.GetObjectA(), slotIndex, r);
        break;
    case BT_UInt:
        SetSlotUInt(_this.GetObjectA(), slotIndex, r);
        break;
    case BT_Number:
        SetSlotNumber(_this.GetObjectA(), slotIndex, static_cast<double>(r));
        break;
    case BT_String:
        SetSlotStringNode(_this.GetObjectA(), slotIndex, r.GetStringNode());
        break;
    case BT_ConstChar:
    case BT_Get:
        vm.ThrowReferenceError(VM::Error(VM::eConstWriteError, vm));
        return false;
    case BT_Set:
    case BT_GetSet:
        {
            if (vt == 0)
                vt = &const_cast<const Traits&>(vm.GetValueTraits(_this)).GetVT();

            const Value setter = vt->GetValue(AbsoluteIndex(slotIndex + 1));

            if (setter.IsCallable())
            {
                Value result = Value::GetUndefined();

                vm.ExecuteUnsafe(setter, _this, result, 1, &r);
                if (vm.IsException())
                    return false;
            }
            else
            {
                vm.ThrowTypeError(VM::Error(VM::eCallOfNonFunctionError, vm));
                return false;
            }
        }
        break;
    case BT_Code:
        if (_this.IsPrimitive())
        {
            vm.ThrowReferenceError(VM::Error(VM::eWriteSealedError, vm));
        }
        else
        {
            vm.ThrowReferenceError(VM::Error(VM::eCannotAssignToMethodError, vm));
        }
        return false;
    default:
        return false;
    }

    return true;
}
}
}
}
}   // namespace f4m_1420d2630

// @f4 0x1420d2c70
namespace f4m_1420d2c70 {
// src: PC_PDB_2019 0x1420d2c70 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
struct AllocInfo;

// src: PDB 1.10.155 (class and its first slots)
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
};

extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap (src: PDB 1.10.155)

// src: PDB 1.10.155 (Free)
class Memory
{
public:
    static void Free(void* memory) { DAT_146577eb0->Free(memory); }
};

// src: PDB 1.10.155 (class template and its delete operator)
template <int Tag>
class NewOverrideBase
{
public:
    static void operator delete(void* ptr) { Memory::Free(ptr); }
};

// src: PDB 1.10.155 (struct, member Capacity)
struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

// src: PDB 1.10.155 (struct template, the allocator of movable objects in the local heap)
template <class ElemT, int StatTag>
struct AllocatorLH
{
};

// src: PDB 1.10.155 (struct template, the array data base: members Data, Size and Policy)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayDataBase
{
    typedef ElemT ItemType;

    ElemT* Data;
    unsigned __int64 Size;
    PolicyT Policy;
};

// src: PDB 1.10.155 (struct template, base)
template <class ElemT, class AllocT, class PolicyT>
struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
{
};

// src: PDB 1.10.155 (class template, member Data, operator[])
template <class DataT>
class ArrayBase
{
public:
    typename DataT::ItemType& operator[](unsigned __int64 at) { return Data.Data[at]; }

    DataT Data;
};

// src: PDB 1.10.155 (class template, base)
template <class ElemT, int StatTag, class PolicyT>
class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, StatTag>, PolicyT> >
{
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

// src: PDB 1.10.155 (struct, member pNode)
struct ASStringNodeHolder
{
    ASStringNode* pNode;
};

// src: PDB 1.10.155 (class, base)
class ASConstString : protected ASStringNodeHolder
{
};

// src: PDB 1.10.155 (class, base, the destructor)
class ASString : public ASConstString
{
public:
    ~ASString() { pNode->Release(); }
};

namespace AS3
{
class Object;
class Traits;
class VM;
class VTable;
class VMAbcFile;
class STPtr;
struct TypeInfo;

namespace ClassTraits
{
    class Traits;
}

namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}

template <int Id>
class RefCountCollector;

// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the conversion to bool)
class CheckResult
{
public:
    CheckResult(bool success) : Result(success) {}
    CheckResult(const CheckResult& source) : Result(source.Result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

// src: PDB 1.10.155 (class template, base, member RefCount, the first three virtual slots, Increment,
// Decrement, SetState, IsRefCntZero, AddRef, Release, ReleaseInternal, the States enumerators); the reference
// count is the low 22 bits, the state bits are 28 to 30 and the to-be-finalized flag is 0x400000 (literals,
// the PDB lacks the enumerators); the collector links before it are one gap
template <int Id>
class RefCountBaseGC : public NewOverrideBase<Id>
{
    friend class RefCountCollector<Id>;
    friend class Value;
    friend class STPtr;
    template <class T>
    friend class SPtr;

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

private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~0x400000u;
    }

    bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
    void Increment() const { ++RefCount; }
    unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
    void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }
    void Release() const;
    void ReleaseInternal() const;

    unsigned char unknown008[0x18];
    mutable unsigned long RefCount;
};

// src: PC_PDB_2019 0x1420c5aa0 (function name)
template <int Id>
inline void RefCountBaseGC<Id>::Release() const
{
    if (IsRefCntZero())
        return;

    Decrement();
    ReleaseInternal();
}

// src: PDB 1.10.155 (class, base)
class GASRefCountBase : public RefCountBaseGC<328>
{
};

// src: PDB 1.10.155 (class, member Index, the constructor, Get)
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(__int64 value) : Index(value) {}

    unsigned long Get() const { return static_cast<unsigned long>(Index); }

private:
    __int64 Index;
};

// src: PDB 1.10.155 (class template, member pObject, the assignment from a pointer, SetPtr, operator*)
template <class T>
class SPtr
{
public:
    SPtr<T>& operator=(T* object)
    {
        return SetPtr(object);
    }

    SPtr<T>& SetPtr(T* p);

    T& operator*() const { return *pObject; }

private:
    T* pObject;
};

// src: PDB 1.10.155 (class, base, members RefCount and pObject, AddRef, Release): the proxy a weak value holds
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

// src: PDB 1.10.155 (class, members Flags, Bonus and value, the constructors, the destructor, the kind and object
// tag enumerators, GetKind, the kind tests, GetObjectA, GetGASRefCountBase, GetStringNode, GetObjectTag, the
// conversions, operator=, Assign, AddRef, AddRefString, AddRefObject, AddRefClosure, AddRefInternal, AddRefWeakRef,
// Release, ReleaseInternal, ReleaseWeakRef, SetKind, SetWeakRef, GetUndefined)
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

    enum ObjectTag
    {
        otInvalid = -1,
        otObject = 0,
        otClass = 2,
        otFunction = 4,
        otNamespace = 6,
        ObjectTagMask = 6
    };

    // a copy, with a reference taken on what it holds
    __forceinline Value(const Value& source)
        : Flags(source.Flags)
        , Bonus(source.Bonus)
        , value(source.value)
    {
        source.AddRef();
    }

    __forceinline Value() : Flags(kUndefined) {}

    explicit Value(Object* v);

    ~Value() { Release(); }

    static const Value& GetUndefined();

    // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
    __forceinline KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

    operator bool&() { return value; }
    operator long&() { return value; }
    operator unsigned long&() { return value; }
    operator double&() { return value; }

    Object* GetObjectA() const { return value.VS._1.VObj; }
    GASRefCountBase* GetGASRefCountBase() const { return reinterpret_cast<GASRefCountBase*>(value.VS._1.VObj); }
    ObjectTag GetObjectTag() const;
    ASStringNode* GetStringNode() const { return value; }

    static bool IsClass(const KindType kind) { return kind == kClass; }
    bool IsClass() const { return IsClass(GetKind()); }
    static bool IsObject(const KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsNamespace(const KindType kind) { return kind == kNamespace; }
    bool IsNamespace() const { return IsNamespace(GetKind()); }
    static bool IsString(const KindType kind) { return kind == kString; }
    static bool IsFunction(const KindType kind) { return kind == kFunction; }
    static bool IsThunk(const KindType kind) { return kind == kThunk; }
    static bool IsThunkFunction(const KindType kind) { return kind == kThunkFunction; }
    static bool IsMethodInd(const KindType kind) { return kind == kMethodInd; }
    static bool IsVTableInd(const KindType kind) { return kind == kVTableInd; }
    static bool IsClosure(const KindType kind) { return kind > kThunkFunction; }
    static bool IsCallable(const KindType kind) { return IsClosure(kind) || IsFunction(kind) || IsThunk(kind) || IsThunkFunction(kind) || IsMethodInd(kind) || IsVTableInd(kind) || kind == kObject || kind == kClass; }
    bool IsCallable() const { return IsCallable(GetKind()); }
    static bool IsPrimitive(const KindType kind) { return (kind < kThunk || kind == kString); }
    bool IsPrimitive() const { return IsPrimitive(GetKind()); }
    static bool IsRefCounted(const KindType kind) { return kind > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    // the weak-reference bit is 0x200 (a literal, the PDB lacks the enumerator)
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }

    Value& operator=(const Value& source)
    {
        Assign(source);
        return *this;
    }

    void Assign(const Value& other);

private:
    // src: PDB 1.10.155 (union Extra, member pWeakProxy)
    union Extra
    {
        Extra() : pWeakProxy(0) {}

        WeakProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (unions V1U and V2U, struct VStruct, union VU with its conversions)
    union V1U
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        ASStringNode* VStr;
        Object* VObj;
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
        VU(Object* object) { VS._1.VObj = object; }

        operator bool&() { return VS._1.VBool; }
        operator long&() { return VS._1.VInt; }
        operator unsigned long&() { return VS._1.VUInt; }
        operator double&() { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }

        double VNumber;
        VStruct VS;
    };

    __forceinline void SetKind(KindType kind) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(kind); }
    __forceinline void SetWeakRef(bool on) { Flags = (Flags & ~0x200) | (-static_cast<long>(on) & 0x200); }

    __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefInternal() const;
    void ReleaseInternal();

    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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

// The tag bits of a tagged object word
inline Value::ObjectTag GetObjectTag(unsigned __int64 word)
{
    return static_cast<Value::ObjectTag>(word & Value::ObjectTagMask);
}

// src: PDB 1.10.155 (class, member pObject, SetValue, GetAddrNoTag, GetRawAddr, MakeAddr, AddRef, Release): a
// slot pointer whose bits 1 and 2 keep the kind of object it holds
class STPtr
{
public:
    STPtr& SetValue(const Value& v);

private:
    GASRefCountBase* GetAddrNoTag() const
    {
        return reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(pObject) & ~static_cast<unsigned __int64>(Value::ObjectTagMask));
    }
    GASRefCountBase* GetRawAddr() const
    {
        return reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(GetAddrNoTag()) & ~1);
    }

    static GASRefCountBase* MakeAddr(const Value& v);

    void AddRef() const;
    void Release() const;

    mutable GASRefCountBase* pObject;
};

// src: PDB 1.10.155 (class; its members are one gap)
class Slots
{
    unsigned char unknown000[0x30];
};

// src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, the QNameFormat enumeration and its enumerators, the
// virtual slots 3 to 10, GetVT); the members after the bases are a gap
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
    virtual ASString GetQualifiedName(QNameFormat) const = 0;
    virtual unsigned int GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object&) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;

    VTable& GetVT() const;

private:
    unsigned char unknown058[0x70];
};

namespace ClassTraits
{
    // src: PDB 1.10.155 (class, base, the virtual slot Coerce)
    class Traits : public AS3::Traits
    {
    public:
        virtual bool Coerce(const Value&, Value&) const;
    };
}

// src: PDB 1.10.155 (class, GetValue)
class VTable
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};

// src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVT, Set); the members after it are a gap
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }

    const VTable& GetVT() const;

    // The object slot takes the value's object
    void Set(SPtr<Object>& held, const Value& from)
    {
        held = from.GetObjectA();
    }

private:
    SPtr<Traits> pTraits;
    unsigned char unknown030[0x10];
};

// The virtual table of the object's traits
inline const VTable& Object::GetVT() const
{
    return GetTraits().GetVT();
}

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

        // src: PDB 1.10.155 (class, base, member Values, SetValueArray); the members before it are a gap
        class GlobalObjectCPP : public GlobalObject
        {
        public:
            void SetValueArray(AbsoluteIndex ind, const Value& v)
            {
                Values[ind.Get()] = v;
            }

        private:
            unsigned char unknown040[0x70];
            ArrayLH<Value, 2, ArrayDefaultPolicy> Values;
        };
    }
}

extern const TypeInfo DAT_142ebdb48;   // fl::ReferenceErrorTI (src: PDB 1.10.155)
extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)
extern const TypeInfo DAT_142ebe2d0;   // fl::VerifyErrorTI (src: PDB 1.10.155)

// src: PDB 1.10.155 (class, members InInitializer and HandleException, the ErrorID enumeration and its enumerators,
// the nested class Error with ID, Message and its constructor, IsException, IsInInitializer, GetValueTraits,
// ExecuteUnsafe, ExecuteInternalUnsafe, ThrowReferenceError, ThrowTypeError, ThrowVerifyError, ThrowErrorInternal);
// the members between are gaps
class VM
{
    friend class SlotInfo;

public:
    enum ErrorID
    {
        eCallOfNonFunctionError = 1006,
        eClassNotFoundError = 1014,
        eCheckTypeFailedError = 1034,
        eCannotAssignToMethodError = 1037,
        eWriteSealedError = 1056,
        eConstWriteError = 1074
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    Traits& GetValueTraits(const Value&) const;

    void ThrowReferenceError(const Error& e);
    void ThrowTypeError(const Error& e);
    void ThrowVerifyError(const Error& failure);

    bool IsException() const { return HandleException; }

    __forceinline void ExecuteUnsafe(const Value& func, const Value& _this, Value& result, unsigned int argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }

private:
    bool IsInInitializer() const { return InInitializer > 0; }

    void ThrowErrorInternal(const Error&, const TypeInfo&);
    void ExecuteInternalUnsafe(const Value&, const Value&, Value&, unsigned int, const Value*, bool = false);

    unsigned char unknown000[0x28];
    int InInitializer;
    unsigned char unknown02c[0x7c];
    bool HandleException;
};

// src: PDB 1.10.155 (class, the attributes, the binding types, the bit fields and members, IsReadonly, IsCode,
// GetBindingType, GetDataType, SetSlotValue)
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

    bool IsReadonly() const { return ReadOnly != 0; }
    bool IsCode() const { return GetBindingType() > BT_ConstChar; }

    CheckResult SetSlotValue(VM& vm, const Value& v, Object* const obj) const;

    const ClassTraits::Traits* GetDataType(VM& vm) const;

    BindingType GetBindingType() const { return static_cast<BindingType>(BindType); }

private:
    long ReadOnly : 2;
    long DontEnum : 2;
    long DontDelete : 2;
    long Internal : 2;
    long CppBinding : 2;
    long BindType : 5;
    long ValueInd : 17;
    long Padding01;
    unsigned char unknown008[0x20];
};

// A plain value written into the object's slot at the offset
__forceinline void SetSlotValue(Object* const target, unsigned long at, const Value& stored)
{
    (*reinterpret_cast<Value*>(reinterpret_cast<char*>(target) + at)) = stored;
}

// The tagged object slot at the offset takes the value's object
__forceinline void SetSlotObjectAS(Object* const target, unsigned long at, const Value& stored)
{
    (*reinterpret_cast<STPtr*>(reinterpret_cast<char*>(target) + at)).SetValue(stored);
}

// The object pointer slot at the offset takes the value's object
__forceinline void SetSlotObjectCpp(Object* const target, unsigned long at, const Value& stored)
{
    target->Set(*reinterpret_cast<SPtr<Object>*>(reinterpret_cast<char*>(target) + at), stored);
}

// A bool written into the object's slot at the offset
__forceinline void SetSlotBoolean(Object* const target, unsigned long at, bool flag)
{
    *reinterpret_cast<bool*>(reinterpret_cast<char*>(target) + at) = flag;
}

// A signed integer written into the object's slot at the offset
__forceinline void SetSlotSInt(Object* const target, unsigned long at, long number)
{
    *reinterpret_cast<long*>(reinterpret_cast<char*>(target) + at) = number;
}

// An unsigned integer written into the object's slot at the offset
__forceinline void SetSlotUInt(Object* const target, unsigned long at, unsigned long number)
{
    *reinterpret_cast<unsigned long*>(reinterpret_cast<char*>(target) + at) = number;
}

// A double written into the object's slot at the offset
__forceinline void SetSlotNumber(Object* const target, unsigned long at, double number)
{
    *reinterpret_cast<double*>(reinterpret_cast<char*>(target) + at) = number;
}

// src: PC_PDB_2019 0x1420d2520 (function name, parameter names)
// The string slot at the offset takes the node, the old node let go first
__forceinline void SetSlotStringNode(Object* const obj, unsigned long offset, ASStringNode* v)
{
    char* at = reinterpret_cast<char*>(obj) + offset;
    ASStringNode** held = reinterpret_cast<ASStringNode**>(at);

    if (*held)
        (*held)->Release();

    *reinterpret_cast<ASStringNode**>(at) = v;
    if (*held)
        (*held)->AddRef();
}

// The object of a value, with a reference taken
// src: PC_PDB_2019 0x14207db20 (function name)
inline void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

// The object of a closure value, with a reference taken
// src: PC_PDB_2019 0x14207dac0 (function name)
inline void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

// src: PC_PDB_2019 0x14207dae0 (function name)
// @f4-second-body 0x14207dae0
// A reference taken on whatever the value's kind holds
void Value::AddRefInternal() const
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

// src: PC_PDB_2019 0x14207db50 (function name)
// @f4-second-body 0x14207db50
// One more reference on the weak proxy
void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

// src: PC_PDB_2019 0x1420c6b30 (function name)
// @f4-second-body 0x1420c6b30
// The weak proxy let go and the value cleared to undefined
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();

    Bonus.pWeakProxy = 0;
    value.VS._1.VObj = 0;
    value.VS._2.VObj = 0;

    SetWeakRef(false);
    SetKind(kUndefined);
}

// An object value, with a reference taken on the object (the library defines it in its .cpp)
Value::Value(Object* v)
    : Flags(kObject)
    , value(v)
{
    if (v)
        v->AddRef();
}

// The tag of the kind of object the value holds (the library defines it in its .cpp)
Value::ObjectTag Value::GetObjectTag() const
{
    switch (GetKind())
    {
    case kFunction:
        return otFunction;
    case kObject:
        return otObject;
    case kClass:
        return otClass;
    case kNamespace:
        return otNamespace;
    default:
        break;
    }

    return otInvalid;
}

// src: PC_PDB_2019 0x14207da20 (function name)
// @f4-second-body 0x14207da20
// A reference taken on the object, the tag bits and the no-reference bit stripped
void STPtr::AddRef() const
{
    if (pObject)
        GetRawAddr()->AddRef();
}

// src: PC_PDB_2019 0x1420c65f0 (function name)
// @f4-second-body 0x1420c65f0
// The object let go; a word with its low bit set holds no reference: only that bit is cleared, the tag kept
void STPtr::Release() const
{
    if (pObject)
    {
        GASRefCountBase* plain = GetAddrNoTag();

        if (reinterpret_cast<unsigned __int64>(plain) & 1)
        {
            Value::ObjectTag kindTag = GetObjectTag(reinterpret_cast<unsigned __int64>(pObject));
            pObject = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(plain) - 1 + kindTag);
        }
        else
            plain->Release();
    }
}

// src: PC_PDB_2019 0x1420d3ce0 (function name, parameter name)
// @f4-second-body 0x1420d3ce0
// The slot takes the value's object with its tag, the old one let go first
STPtr& STPtr::SetValue(const Value& v)
{
    GASRefCountBase* tagged = MakeAddr(v);

    if (tagged != pObject)
    {
        Release();
        pObject = tagged;
        AddRef();
    }

    return *this;
}

// src: PC_PDB_2019 0x1420b6e50 (function name, parameter name)
// @f4-second-body 0x1420b6e50
// The tagged word of an object or namespace value; none for any other kind or a null object
GASRefCountBase* STPtr::MakeAddr(const Value& v)
{
    GASRefCountBase* tagged = 0;

    if (v.IsObject() || v.IsNamespace())
    {
        GASRefCountBase* base = v.GetGASRefCountBase();

        if (base)
            tagged = reinterpret_cast<GASRefCountBase*>(reinterpret_cast<unsigned __int64>(base) | v.GetObjectTag());
    }

    return tagged;
}

// src: PC_PDB_2019 0x1420d87d0 (function name, parameter name)
// @f4-second-body 0x1420d87d0
// A reference error thrown
void VM::ThrowReferenceError(const Error& e)
{
    ThrowErrorInternal(e, DAT_142ebdb48);
}

// src: PDB 1.10.155 (function name, parameter name)
// @f4-second-body 0x1420d8800
// A type error thrown
void VM::ThrowTypeError(const Error& e)
{
    ThrowErrorInternal(e, DAT_142ebdf70);
}

// src: PDB 1.10.155 (function name)
// A verify error thrown
void VM::ThrowVerifyError(const Error& failure)
{
    ThrowErrorInternal(failure, DAT_142ebe2d0);
}

// The value stored into this slot of the object: coerced to the slot's data type (classes and code slots taken as
// they are), then written by the slot's binding, or passed to the setter of an accessor slot; a read-only slot
// outside an initializer and a method slot throw and fail, a getter-only or constant slot throws
// written after the Scaleform GFx 4.3 source
CheckResult SlotInfo::SetSlotValue(VM& vm, const Value& v, Object* const obj) const
{
    if (IsReadonly() && !vm.IsInInitializer())
    {
        vm.ThrowReferenceError(VM::Error(VM::eConstWriteError, vm));
        return false;
    }

    Value r;
    if (v.IsClass() || IsCode())
    {
        r = v;
    }
    else
    {
        const ClassTraits::Traits* dataType = GetDataType(vm);

        if (dataType == 0)
        {
            vm.ThrowVerifyError(VM::Error(VM::eClassNotFoundError, vm));
            return false;
        }

        if (!dataType->Coerce(v, r))
        {
            vm.ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, vm));
            return false;
        }
    }

    const unsigned long slotIndex = ValueInd;
    const BindingType binding = GetBindingType();
    switch (binding)
    {
    case BT_ValueArray:
        {
            Instances::fl::GlobalObjectCPP* globals = static_cast<Instances::fl::GlobalObjectCPP*>(obj);
            globals->SetValueArray(AbsoluteIndex(ValueInd), r);
        }
        break;
    case BT_Value:
        AS3::SetSlotValue(obj, slotIndex, r);
        break;
    case BT_ObjectAS:
        SetSlotObjectAS(obj, slotIndex, r);
        break;
    case BT_ObjectCpp:
        SetSlotObjectCpp(obj, slotIndex, r);
        break;
    case BT_Boolean:
        SetSlotBoolean(obj, slotIndex, r);
        break;
    case BT_Int:
        SetSlotSInt(obj, slotIndex, r);
        break;
    case BT_UInt:
        SetSlotUInt(obj, slotIndex, r);
        break;
    case BT_Number:
        SetSlotNumber(obj, slotIndex, static_cast<double>(r));
        break;
    case BT_String:
        SetSlotStringNode(obj, slotIndex, r.GetStringNode());
        break;
    case BT_ConstChar:
    case BT_Get:
        vm.ThrowReferenceError(VM::Error(VM::eConstWriteError, vm));
        break;
    case BT_Set:
    case BT_GetSet:
        {
            const Value setter = obj->GetVT().GetValue(AbsoluteIndex(slotIndex + 1));

            if (setter.IsCallable())
            {
                Value result = Value::GetUndefined();

                vm.ExecuteUnsafe(setter, Value(obj), result, 1, &r);
                if (vm.IsException())
                    return false;
            }
            else
            {
                vm.ThrowTypeError(VM::Error(VM::eCallOfNonFunctionError, vm));
                return false;
            }
        }
        break;
    case BT_Code:
        vm.ThrowReferenceError(VM::Error(VM::eCannotAssignToMethodError, vm));
        return false;
    default:
        return false;
    }

    return true;
}
}
}
}
}   // namespace f4m_1420d2c70
