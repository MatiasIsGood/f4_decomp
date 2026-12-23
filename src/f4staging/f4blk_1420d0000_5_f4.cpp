// src/f4staging/f4blk_1420d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420d5960
namespace f4m_1420d5960 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:287 (Traits::SetupSlotValues(VMAbcFile&, const Abc::HasTraits&, Object&))
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:628 (TraitInfo), :829 (HasTraits), :282 (ValueDetail),
//      AS3_Abc.h:1747 (TraitInfo::GetTypeName), :1965 (TraitInfo::GetName), :1621 (Abc::File)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:376 (ConstPool), :198 (Multiname), :489 (ConstPool::GetMultiname)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:466 (VMAbcFile), :367 (VMFile), :2811 (InitializerGuard), VM::EnterInitializer/LeaveInitializer
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:250 (Value), :98 (CheckResult), :1550 (Value::Release)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Array.h:78 (ArrayDataBase), :418 (ArrayBase)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:67 (RefCountImplCore)
// src: PC_PDB_2019 0x1420d5960

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;
typedef long             SInt32;
typedef unsigned short   UInt16;
typedef unsigned char    UInt8;
typedef double           Double;

enum { StatMV_VM_AbcFile_Mem = 0, StatMV_VM_AbcConstPool_Mem = 0, Mem_Stat = 0,
       StatMV_VM_VMAbcFile_Mem = 0, StatMV_VM_Instance_Mem = 0, Stat_Default_Mem = 0,
       StatMV_VM_SlotInfo_Mem = 0, StatMV_VM_SlotInfoHash_Mem = 0 };

template <int Stat> class NewOverrideBase
{
public:
    enum { StatType = Stat };
};

class RefCountImplCore
{
protected:
    volatile int RefCount;   // src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    // vtable slots 0..12 place Free at byte offset 0x60 (slot 12).
    virtual void V_01() {}
    virtual void V_02() {}
    virtual void V_03() {}
    virtual void V_04() {}
    virtual void V_05() {}
    virtual void V_06() {}
    virtual void V_07() {}
    virtual void V_08() {}
    virtual void V_09() {}
    virtual void V_10() {}
    virtual void V_11() {}
    virtual void Free(void* p) {}
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:103 (Memory), :151 (Memory::Free)
extern MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap
class Memory
{
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template<class T> class Ptr
{
    T* pObject;
public:
    Ptr() : pObject(0) {}
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

template<class T, int SID> struct AllocatorLH { };
template<class T, int SID> struct AllocatorLH_POD { };
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    ValueType* Data;
    UPInt Size;
    SizePolicy Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData
    : ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    UPInt GetSize() const { return Data.Size; }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
protected:
    ArrayData Data;
};
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};

class String
{
protected:
    struct DataDesc { };
    union { DataDesc* pData; UPInt HeapTypeBits; };
};

} // namespace Scaleform

namespace Scaleform { namespace GFx {

struct ASStringNode
{
    const char* pData;
    void* pManager;
    union { ASStringNode* pLower; ASStringNode* pNextAlloc; };
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;
};

namespace AS3 {

class Object;
class Class;
class VM;
class VMAbcFile;
class SlotInfo;
class Traits;
class Value;
class VTable;
class NamespaceSet;

namespace Instances { namespace fl { class Namespace; class GlobalObject; } }
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }

namespace Abc {

typedef SInt32 SInd;

class AbsoluteIndex
{
public:
    typedef AbsoluteIndex SelfType;
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
    bool operator <(UPInt other) { return Index < 0 ? true : (UPInt)Index < other; }
    SelfType& operator++() { ++Index; return *this; }
    UInt32 Get() const { return static_cast<UInt32>(Index); }
protected:
    SPInt Index;
};

enum ValueKind { CONSTANT_Undefined = 0 };

class ValueDetail
{
public:
    ValueDetail() : Kind(CONSTANT_Undefined), ValueIndex(-1) {}
    SInd GetIndex() const { return ValueIndex; }
    ValueKind GetKind() const { return static_cast<ValueKind>(Kind); }
private:
    UInt8 Kind;
    SInd ValueIndex;
};

enum MultinameKind
{
    MN_QName = 0x00,
    MN_QNameA = 0x08
};

class ConstPool;
class File;

class Multiname
{
public:
    MultinameKind GetKind() const { return Kind; }
    SInd GetNameInd() const { return NameIndex; }
    bool IsAnyType() const { return GetKind() == MN_QName && NameIndex == 0 && Ind == 0; }
public:
    SInd Ind;
    SInd NextIndex;
    SInd NameIndex;
    MultinameKind Kind;
};

class StringView { };
class StringDataPtr
{
protected:
    const char* pStr;
    UPInt Size;
};
class NamespaceInfo
{
private:
    int Kind;
    StringDataPtr NameURI;
};
class NamespaceSetInfo { };

class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
    const Multiname& GetMultiname(UPInt ind) const { return const_multiname[ind]; }
private:
    UInt32 DoubleCount;
    const UInt8* Doubles;
    IntType ConstInt;
    UIntType ConstUInt;
    StringsType ConstStr;
    NamespaceType ConstNamespace;
    NamespaceSetType const_ns_set;
    MultinamesType const_multiname;
    const NamespaceInfo any_namespace;
};

class TraitInfo;

class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    UPInt GetSize() const { return TraitInfos.GetSize(); }
    const TraitInfo& Get(UPInt num) const { return *TraitInfos[num]; }
private:
    ArrayLH_POD<TraitInfo*, StatMV_VM_AbcFile_Mem> TraitInfos;
};

class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    enum Type
    {
        tSlot = 0, tMethod = 1, tGetter = 2, tSetter = 3,
        tClass = 4, tFunction = 5, tConst = 6
    };
    class MetaInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    private:
        ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> info;
    };
    Type GetType() const { return static_cast<Type>(kind & 0xF); }
    bool IsSlotOrConst() const { Type type = GetType(); return (type == tSlot || type == tConst); }
    const Multiname& GetTypeName(const File& f) const;
    bool HasDefaultValue() const { return default_value.GetIndex() > 0; }
    const ValueDetail& GetDefaultValue() const { return default_value; }
    const Multiname& GetName(const ConstPool& cp) const;
private:
    UInt8 kind;
    SInd name_ind;
    SInd SlotId;
    SInd Ind;
    ValueDetail default_value;
    MetaInfo meta_info;
};

class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
    UPInt GetTraitsCount() const { return obj_traits.GetSize(); }
    const TraitInfo& GetTraitInfo(const TraitTable& t, AbsoluteIndex ind) const { return t.Get(obj_traits[ind.Get()]); }
private:
    ObjectTraits obj_traits;
};

class MethodInfo;
class MetadataInfo;
class ScriptInfo;
class MethodBodyInfo;
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MetadataTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MetadataInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class ScriptTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<ScriptInfo*, StatMV_VM_AbcFile_Mem> Info;
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<MethodBodyInfo*, StatMV_VM_AbcFile_Mem> Info;
};

class HasCode : public HasTraits
{
private:
    SInd method_info_ind;
};
class Instance : public HasCode
{
public:
    const Multiname& GetName(const ConstPool& cp) const { return cp.GetMultiname(name_ind); }
private:
    UInt8 flags;
    SInd name_ind;
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const Instance& GetInstanceInfo() const { return inst_info; }
private:
    Instance inst_info;
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const ClassInfo& Get(UPInt num) const { return *Info[num]; }
private:
    ArrayLH_POD<ClassInfo*, StatMV_VM_AbcFile_Mem> Info;
};

class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }
    const TraitTable& GetTraits() const { return Traits; }
    const ClassTable& GetClasses() const { return AS3_Classes; }
private:
    UInt32 DataSize;
    String Source;
    UInt16 MinorVersion;
    UInt16 MajorVersion;
    ConstPool Const_Pool;
    MethodTable Methods;
    MetadataTable Metadata;
    TraitTable Traits;
    ClassTable AS3_Classes;
    ScriptTable Scripts;
    MethodBodyTable MethodBodies;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:1965 (TraitInfo::GetName)
inline
const Multiname& TraitInfo::GetName(const ConstPool& cp) const
{
    const Multiname& result = cp.GetMultiname(name_ind);
    return result;
}

inline
const Multiname& TraitInfo::GetTypeName(const File& f) const
{
    if (IsSlotOrConst())
        return f.GetConstPool().GetMultiname(Ind);
    return f.GetClasses().Get(Ind).GetInstanceInfo().GetName(f.GetConstPool());
}

} // namespace Abc

template <typename T> class SPtr
{
public:
    typedef T ObjType;
    SPtr(ObjType* v = 0) : pObject(v) {}
private:
    mutable ObjType* pObject;
};

// ---- RefCountBaseGC (layout only) ----
template <int Stat> class RefCountCollector;

template <int Stat>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
protected:
    virtual ~RefCountBaseGC();
private:
    union { mutable RefCountCollector<Stat>* _pRCC; mutable UPInt pRCCRaw; };
    union { mutable const RefCountBaseGC* pNext; mutable const RefCountBaseGC* pNextRoot; };
    union { mutable const RefCountBaseGC* pPrev; mutable const RefCountBaseGC* pPrevRoot; };
    mutable UInt32 RefCount;
};

typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};

class WeakProxy : public NewOverrideBase<Mem_Stat>
{
public:
    static void operator delete(void* p) { Memory::Free(p); }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int RefCount;
    GASRefCountBase* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:102 (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
    CheckResult(const CheckResult& other)
        : Result(other.Result)
    {
    }
    ~CheckResult()
    {
    }

public:
    operator bool() const
    {
        return Result;
    }
    bool operator ==(bool v) const
    {
        return Result == v;
    }
    bool operator !() const
    {
        return !Result;
    }

    CheckResult& operator =(bool v)
    {
        Result = v;
        return *this;
    }

private:
    CheckResult& operator =(const CheckResult& other);

private:
    bool Result;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0, kBoolean, kInt, kUInt, kNumber, kThunk, kMethodInd, kVTableInd,
        kInstanceTraits, kClassTraits, kString, kNamespace, kObject, kClass, kFunction,
        kThunkFunction, kThunkClosure, kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:299 (Value copy constructor), :1539 (AddRef)
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    Value() : Flags(kUndefined) {}
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                Bonus.pWeakProxy->Release();
            else
                ReleaseInternal();
        }
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        const void* VThunk;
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
        double VNumber;
        VStruct VS;
    };
    void ReleaseInternal();
    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class Traits;
class VM
{
    friend class Traits;
public:
    void EnterInitializer() { ++InitStackNesting; }
    void LeaveInitializer() { --InitStackNesting; }
private:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:2280 (VM::GetDefaultValue)
    Value GetDefaultValue(VMAbcFile& file, const Abc::Multiname& mn);
private:
    char pad0[0x28];
    UInt32 InitStackNesting;
};

class InitializerGuard
{
public:
    InitializerGuard(VM& vm) : Resource(vm) { Resource.EnterInitializer(); }
    ~InitializerGuard() { Resource.LeaveInitializer(); }
private:
    InitializerGuard& operator=(const InitializerGuard&);
    VM& Resource;
};

class SlotInfo
{
public:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Slot.h:222 (SlotInfo::SetSlotValue)
    CheckResult SetSlotValue(VM& vm, const Value& v, Object* const obj) const;
};

class VMFile : public GASRefCountBase
{
public:
    VM& GetVM() const { return VMRef; }
private:
    VM& VMRef;
    char pad[0x68];
};

class VMAbcFile : public VMFile
{
public:
    Value GetDetailValue(const Abc::ValueDetail& d);
    const Abc::File& GetAbcFile() const { return *File.get(); }
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::TraitTable& GetTraits() const { return File->GetTraits(); }
private:
    Ptr<Abc::File> File;
};

class Slots
{
private:
    struct Pair { };
    UPInt FirstOwnSlotNum;
    const Slots* Parent;
    ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArray;
    char Set[8];
};

class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const { return *pVM; }
    const SlotInfo* FindSlotInfo(VMAbcFile& file, const Abc::Multiname& mn) const;
protected:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:645 (Traits::SetupSlotValues)
    CheckResult SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& for_obj) const;
    Abc::AbsoluteIndex FirstOwnSlotInd;
    UPInt FixedValueSlotNumber;
private:
    unsigned MemSize;
    mutable SPInt Flags;
    int TraitsType;
    VM* pVM;
    char pad1[0xa0 - 0x98];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// --- Abc namespace (needs to be before use above; declared here for layout) ---

namespace Scaleform { namespace GFx { namespace AS3 {

CheckResult Traits::SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& for_obj) const
{
    using namespace Abc;

    InitializerGuard __(GetVM());

    for(AbsoluteIndex i(0); i.Get() < t.GetTraitsCount(); ++i)
    {
        const TraitInfo& trait_info = t.GetTraitInfo(file.GetTraits(), i);

        switch(trait_info.GetType())
        {
        case TraitInfo::tSlot:
        case TraitInfo::tConst:
        {
            Abc::Multiname mn = trait_info.GetName(file.GetConstPool());
            SlotInfo* si = const_cast<SlotInfo*>(FindSlotInfo(file, mn));

            if (si)
            {
                // If we have a value ...
                if (trait_info.HasDefaultValue())
                {
                    if (!si->SetSlotValue(GetVM(), file.GetDetailValue(trait_info.GetDefaultValue()), &for_obj))
                        return false;
                }
                else
                {
                    Abc::Multiname mn = trait_info.GetTypeName(file.GetAbcFile());

                    if (!si->SetSlotValue(GetVM(), GetVM().GetDefaultValue(file, mn), &for_obj))
                        return false;
                }
            }
        }
            break;
        default:
            break;
        }
    }

    return true;
}

} } }
}   // namespace f4m_1420d5960

// @f4 0x1420d5d50
namespace f4m_1420d5d50 {
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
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
    virtual void* Alloc(size_t, const void*) = 0;
    virtual void* Alloc(size_t, size_t, const void*) = 0;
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

// src: PDB 1.10.155 (struct template, members pPrev and pNext with their untyped views)
template <class T>
struct ListNode
{
    union
    {
        T* pPrev;
        void* pVoidPrev;
    };

    union
    {
        T* pNext;
        void* pVoidNext;
    };
};

// src: PDB 1.10.155 (class template, member Root, GetLast, GetPrev)
template <class T>
class List
{
public:
    T* GetLast() { return static_cast<T*>(Root.pPrev); }

    static T* GetPrev(T* p) { return static_cast<T*>(p->pPrev); }

private:
    ListNode<T> Root;
};

namespace GFx
{
namespace AS3
{
// src: PDB 1.10.155 (class, member Result, the constructors, the destructor, the negation)
class CheckResult
{
public:
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    bool operator!() const { return !Result; }

private:
    bool Result;
};

namespace Abc
{
// src: PDB 1.10.155 (typedef TCodeOffset)
typedef unsigned __int64 TCodeOffset;

// src: PDB 1.10.155 (function templates Read8, ReadU30 and ReadS24 over the code's element type)
template <typename T>
int Read8(const T* data, TCodeOffset& cp);
template <typename T>
int ReadU30(const T* data, TCodeOffset& cp);
template <typename T>
int ReadS24(const T* data, TCodeOffset& cp);

template <>
inline int Read8<unsigned char>(const unsigned char* data, TCodeOffset& cp)
{
    return data[cp++];
}

template <>
int ReadU30<unsigned char>(const unsigned char* data, TCodeOffset& cp);
template <>
int ReadS24<unsigned char>(const unsigned char* data, TCodeOffset& cp);

// src: PDB 1.10.155 (class, the OpCode enumerators used here, struct OpCodeInfo, GetOpCodeInfo, the table)
class Code
{
public:
    enum OpCode
    {
        op_ifnlt = 0x0c,
        op_ifnle = 0x0d,
        op_ifngt = 0x0e,
        op_ifnge = 0x0f,
        op_jump = 0x10,
        op_iftrue = 0x11,
        op_iffalse = 0x12,
        op_ifeq = 0x13,
        op_ifne = 0x14,
        op_iflt = 0x15,
        op_ifle = 0x16,
        op_ifgt = 0x17,
        op_ifge = 0x18,
        op_ifstricteq = 0x19,
        op_ifstrictne = 0x1a,
        op_lookupswitch = 0x1b,
        op_pushbyte = 0x24,
        op_debug = 0xef
    };

    struct OpCodeInfo
    {
        signed char operandCount : 4;
        unsigned char canThrow : 1;
        unsigned char pop : 2;
        unsigned char push : 2;
        unsigned char pop_args : 1;
        unsigned char pop_mn : 1;
    };

    static const OpCodeInfo& GetOpCodeInfo(const OpCode opcode);
};

// the opcode table, Code::opcode_info in the PDB (src: PDB 1.10.155)
extern const Code::OpCodeInfo DAT_142ec3b20[0x100];

inline const Code::OpCodeInfo& Code::GetOpCodeInfo(const OpCode opcode) { return DAT_142ec3b20[opcode]; }
}

namespace TR
{
class State;

// src: PDB 1.10.155 (class, base ListNode, members IsInitialized, Type, State and From, the type enumerators and the tests)
class Block : public NewOverrideBase<341>, public ListNode<Block>
{
    enum ETypeOffset
    {
        tDeadOffset = 0
    };

public:
    enum EType
    {
        tUnknown = 0,
        tDead = 1 << tDeadOffset
    };

    bool IsInitializedBlock() const { return IsInitialized; }
    bool IsDeadBlock() const { return (Type & tDead) != 0; }
    Abc::TCodeOffset GetFrom() const { return From; }

    unsigned long IsInitialized : 1;
    unsigned long Type;
    TR::State* State;
    Abc::TCodeOffset From;
    unsigned __int64 CurOpStackSize;
};
}

// src: PDB 1.10.155 (class, members pCode, CodeEnd, CurrBlock and Blocks, GetBlock, the block and opcode functions)
class Tracer
{
public:
    void InitializeBlock(TR::Block& to, const TR::Block& from);
    CheckResult MergeBlock(TR::Block& to, const TR::Block& from);

private:
    void SkipDeadCode(Abc::TCodeOffset& bcp);
    CheckResult UpdateBlock(const Abc::TCodeOffset bcp);
    void RegisterOrigOpCode(Abc::TCodeOffset opcode_cp);

    TR::Block* GetBlock(Abc::TCodeOffset offset);

    unsigned char unknown000[0x48];
    const unsigned char* pCode;
    const Abc::TCodeOffset CodeEnd;
    unsigned char unknown058[8];
    TR::Block* CurrBlock;
    unsigned char unknown068[0xa0];
    List<TR::Block> Blocks;
    unsigned char unknown118[0x20];
};

// The last block that starts at or before the offset (the blocks are kept in order of their start)
// src: PDB 1.10.155 (function name)
// written after the Scaleform GFx 4.3 source
TR::Block* Tracer::GetBlock(Abc::TCodeOffset offset)
{
    TR::Block* candidate = Blocks.GetLast();

    while (candidate != 0 && offset < candidate->GetFrom())
    {
        candidate = Blocks.GetPrev(candidate);
    }

    return candidate;
}

//BEGIN 1420dab00
// src: PC_PDB_2019 0x1420dab00 (function name, parameter name)
// @f4-second-body 0x1420dab00
// Moves to the block that starts at the given offset, if one does: the block becomes the current one and takes the
// state of the block before it (merged into its own when it already has one; a failed merge is the answer)
// written after the Scaleform GFx 4.3 source
CheckResult Tracer::UpdateBlock(const Abc::TCodeOffset bcp)
{
    const TR::Block& previous = *CurrBlock;
    TR::Block* found = GetBlock(bcp);

    if (found && found->GetFrom() == bcp)
    {
        TR::Block* entered = found;
        CurrBlock = entered;

        if (entered->IsInitializedBlock())
        {
            if (entered != &previous)
            {
                if (!MergeBlock(*entered, previous))
                    return false;
            }
        }
        else
            InitializeBlock(*entered, previous);
    }

    return true;
}
//END 1420dab00

// Walks the code of a dead block without tracing it: every opcode is registered, its operands are skipped, and the
// walk stops at the first block that is alive (or the end of the code, or a failed merge)
// src: PC_PDB_2019 0x1420d5d50 (function name, parameter name)
// written after the Scaleform GFx 4.3 source
void Tracer::SkipDeadCode(Abc::TCodeOffset& bcp)
{
    using namespace Abc;

    TR::Block*& currentRef = CurrBlock;

    while (currentRef->IsDeadBlock() && bcp < CodeEnd)
    {
        RegisterOrigOpCode(bcp);

        const unsigned char opcodeByte = static_cast<unsigned char>(Read8(pCode, bcp));
        const Code::OpCode skipped = static_cast<Code::OpCode>(opcodeByte);

        switch (skipped)
        {
        case Code::op_ifnlt:
        case Code::op_ifnle:
        case Code::op_ifngt:
        case Code::op_ifnge:
        case Code::op_ifeq:
        case Code::op_ifge:
        case Code::op_ifgt:
        case Code::op_ifle:
        case Code::op_iflt:
        case Code::op_ifne:
        case Code::op_ifstricteq:
        case Code::op_ifstrictne:
        case Code::op_iftrue:
        case Code::op_iffalse:
        case Code::op_jump:
            ReadS24(pCode, bcp);
            break;
        case Code::op_lookupswitch:
            {
                ReadS24(pCode, bcp);
                int lastCase = ReadU30(pCode, bcp);

                for (int entry = 0; entry <= lastCase; ++entry)
                    ReadS24(pCode, bcp);
            }
            break;
        case Code::op_pushbyte:
            Read8(pCode, bcp);
            break;
        case Code::op_debug:
            Read8(pCode, bcp);
            ReadU30(pCode, bcp);
            Read8(pCode, bcp);
            ReadU30(pCode, bcp);
            break;
        default:
            switch (Code::GetOpCodeInfo(skipped).operandCount)
            {
            case 2:
                ReadU30(pCode, bcp);
            case 1:
                ReadU30(pCode, bcp);
                break;
            default:
                break;
            }
        }

        if (!UpdateBlock(bcp))
            return;
    }
}
}
}
}
}   // namespace f4m_1420d5d50
