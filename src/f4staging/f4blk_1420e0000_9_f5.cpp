// src/f4staging/f4blk_1420e0000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1420e95a0
namespace f4m_1420e95a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_All.cpp:
//      AS3_Object.cpp:116 (Value::AddRefInternal), :154 (Value::AddRefWeakRef), :160 (Value::ReleaseWeakRef),
//      AS3_Object.cpp:471 (Multiname(Instances::fl::Namespace&, const Value&)),
//      AS3_Object.cpp:612 (Multiname::SetFromQName), :635 (Multiname::SetRTNameUnsafe), :653 (Multiname::PostProcessName),
//      AS3_Traits.cpp:1282 (Traits::GetConstructor),
//      AS3_Value.cpp:61 (Value(const ASString&)), :234 (Value::AssignUnsafe), :1572 (IsQNameObject),
//      AS3_VM.cpp:3811 (VM::exec_newclass), :4663 (VM::GetUserDefinedTraits),
//      AS3_VM.cpp:5844 (VM::ThrowReferenceError), :5859 (VM::ThrowTypeError),
//      AS3_Value.h, AS3_ValueStack.h, AS3_GC.h, AS3_Object.h, AS3_Traits.h, AS3_VM.h,
//      Abc/AS3_Abc.h, Abc/AS3_Abc_ConstPool.h, Abc/AS3_Abc_Type.h,
//      GFx_ASString.h, Kernel/SF_Memory.h, Kernel/SF_MemoryHeap.h, Kernel/SF_String.h,
//      Kernel/SF_Std.h, Kernel/SF_SIMD_SSE.h, Obj/AS3_Obj_QName.h, Obj/AS3_Obj_UserDefined.h
// src: PC_PDB_2019 0x1420e95a0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef long             SInt32;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Std.h:231 (SFstrncmp)
inline int SFstrncmp(const char* ws1, const char* ws2, UPInt size)
{
    return strncmp(ws1, ws2, size);
}

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h:301 (MemoryHeap; Free at slot 12)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const void* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h:104 (Memory)
class Memory
{
public:
    static MemoryHeap* pGlobalHeap;
    static void Free(void* p)
    {
        pGlobalHeap->Free(p);
    }
};

enum PickType { PickValue };

template <typename T>
class Pickable
{
public:
    Pickable() : pV(NULL) {}
    explicit Pickable(T* p) : pV(p) {}
    Pickable(T* p, PickType) : pV(p)
    {
        if (pV)
            pV->AddRef();
    }
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
    T* GetPtr() const { return pV; }
private:
    T* pV;
};

template<class C>
class Ptr
{
    C* pObject;
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h:617 (StringDataPtr)
class StringDataPtr
{
public:
    StringDataPtr() : pStr(NULL), Size(0) {}
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr, UPInt sz)
        : pStr(pstr), Size(sz) {}
    StringDataPtr(const char* pstr)
        : pStr(pstr), Size((pstr != NULL) ? SFstrlen(pstr) : 0) {}
    const char* ToCStr() const { return pStr; }
    UPInt GetSize() const { return Size; }
private:
    const char* pStr;
    UPInt       Size;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_SIMD_SSE.h:270 (SIMD::IS::Prefetch/PrefetchObj)
namespace SIMD {
struct IS
{
    static void Prefetch(const void* p, int offset)
    {
        _mm_prefetch((const char*)p + offset, _MM_HINT_T1);
    }
    template<class T>
    static void PrefetchObj(const T* obj)
    {
        static const int cacheLineSize = 32;
        switch ((sizeof(T) - 1) / cacheLineSize)
        {
        default:
        case 7: Prefetch(obj, 7 * cacheLineSize);
        case 6: Prefetch(obj, 6 * cacheLineSize);
        case 5: Prefetch(obj, 5 * cacheLineSize);
        case 4: Prefetch(obj, 4 * cacheLineSize);
        case 3: Prefetch(obj, 3 * cacheLineSize);
        case 2: Prefetch(obj, 2 * cacheLineSize);
        case 1: Prefetch(obj, 1 * cacheLineSize);
        case 0: Prefetch(obj, 0 * cacheLineSize);
        }
    }
};
} // namespace SIMD

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h (NewOverrideBase)
template <int Stat>
class NewOverrideBase
{
public:
    enum { StatType = Stat };
    void operator delete(void* p)
    {
        Memory::Free(p);
    }
};

class RefCountImplCore
{
protected:
    int RefCount; // src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h (String handle layout)
class String
{
protected:
    struct DataDesc { };
    union { DataDesc* pData; UPInt HeapTypeBits; };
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
    ValueType& operator[](UPInt index) { return Data.Data[index]; }
    void Resize(UPInt newSize);
protected:
    ArrayData Data;
};

template<class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};

template<class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};

enum
{
    StatMV_VM_AbcFile_Mem = 0,
    StatMV_VM_AbcConstPool_Mem = 0,
    Mem_Stat = 328,
    StatMV_VM_VMAbcFile_Mem = 0,
    StatMV_VM_Instance_Mem = 0,
    Stat_Default_Mem = 0,
    StatMV_VM_SlotInfo_Mem = 0,
    StatMV_VM_SlotInfoHash_Mem = 0,
    StatMV_VM_VM_Mem = 329
};

} // namespace Scaleform

namespace Scaleform { namespace GFx {

class ASStringManager;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51 (ASStringNode)
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;

    ASStringManager* GetManager() const { return pManager; }
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASString;

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:122 (ASConstString)
class ASConstString : protected ASStringNodeHolder
{
public:
    enum FlagConstants
    {
        Flag_HashMask = 0x00FFFFFF
    };
    explicit ASConstString(ASStringNode* pnode)
        : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    ASConstString(const ASConstString& other)
        : ASStringNodeHolder(other)
    {
    }
    char operator [](unsigned index) const
    {
        return pNode->pData[index];
    }
    const char* ToCStr() const { return pNode->pData; }
    unsigned GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & Flag_HashMask; }
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->GetManager(); }
    ASStringNode* SubstringNode(int start, int end) const;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:279 (ASString)
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode)
        : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ASString(const ASString& src)
        : ASConstString(src)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
    bool operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
};

inline ASConstString::ASConstString(const ASString& other)
    : ASStringNodeHolder(other.GetNode())
{
}

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:841 (ASConstString::IsNull)
inline bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

class ASStringBuiltinManager;

namespace AS3 {

typedef GFx::ASStringBuiltinManager StringManager;

class Object;
class Class;
class WeakProxy;
class Value;
class Multiname;
class VMAbcFile;
class VMFile;
class VM;
class VMAppDomain;
class NamespaceInstanceFactory;

namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl
    {
        class Object;
        class Namespace;
        class QName;
        class GlobalObjectCPP;
        class GlobalObjectScript;
        class XMLList;
    }
}

namespace Classes
{
    class UserDefined;
}

namespace Abc
{
    enum NamespaceKind
    {
        NS_Undefined = -1,
        NS_Public,
        NS_Protected,
        NS_StaticProtected,
        NS_Private,
        NS_Explicit,
        NS_PackageInternal
    };
}

struct TypeInfo
{
    UInt32 Flags;
    UInt16 InstanceSize;
    UInt16 ClassMethodNum;
    UInt16 ClassMemberNum;
    UInt16 InstanceMethodNum;
    UInt16 InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

struct ThunkInfo
{
    void* Method;
    const TypeInfo** ArgType;
    const char* Name;
    const char* NamespaceName;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:406 (BuiltinTraitsType;
//      Traits_QName is 12 in this build as proved by retail listing +0x0197)
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch
};

namespace Abc {

typedef SInt32 SInd;

class AbsoluteIndex
{
public:
    SPInt Index;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:174 (MultinameKind)
enum MultinameKind
{
    MN_QName        = 0,
    MN_NS_Runtime   = 1,
    MN_NS_Multi     = 2,
    MN_NameLate     = 4,
    MN_Attr         = 8
};

class Multiname
{
public:
    SInd GetNameInd() const { return NameIndex; }
    SInd GetNamespaceInd() const { return Ind; }
public:
    SInd            Ind;
    SInd            NextIndex;
    SInd            NameIndex;
    MultinameKind   Kind;
};

class StringView
{
    const UInt8* Data;
};

class NamespaceInfo
{
public:
    NamespaceKind GetKind() const { return Kind; }
    const StringDataPtr& GetNameURI() const { return NameURI; }
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};

class NamespaceSetInfo
{
    const UInt8* Data;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:376 (ConstPool)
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
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
    const NamespaceInfo any_namespace;
};

class TraitInfo;
class MethodInfo;
class MetadataInfo;
class ScriptInfo;
class MethodBodyInfo;

class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
private:
    ObjectTraits obj_traits;
};

class HasCode : public HasTraits
{
private:
    SInd method_info_ind;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:914 (Instance)
class Instance : public HasCode
{
public:
    bool HasSuperClass() const { return super_name_ind != 0; }
    SInd GetNameInd() const { return name_ind; }
    const Multiname& GetName(const ConstPool& cp) const { return cp.GetMultiname(name_ind); }
private:
    class Interfaces : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    private:
        ArrayLH_POD<int, StatMV_VM_AbcFile_Mem> info;
    };
    UInt8       flags;
    SInd        name_ind;
    SInd        super_name_ind;
    SInd        protected_namespace_ind;
    Interfaces  implemented_interfaces;
};

class StaticInfo : public HasCode
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:1013 (ClassInfo)
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    bool HasSuperClass() const { return GetInstanceInfo().HasSuperClass(); }
    SInd GetNameInd() const { return GetInstanceInfo().GetNameInd(); }
    const Multiname& GetName(const ConstPool& cp) const { return GetInstanceInfo().GetName(cp); }
    const Instance& GetInstanceInfo() const { return inst_info; }
private:
    Instance    inst_info;
    StaticInfo  stat_info;
};

class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const ClassInfo& Get(UPInt num) const { return *Info[num]; }
private:
    ArrayLH_POD<ClassInfo*, StatMV_VM_AbcFile_Mem> Info;
};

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
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<TraitInfo*, StatMV_VM_AbcFile_Mem> Info;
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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc.h:1624 (File)
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const { return Const_Pool; }
    const ClassTable& GetClasses() const { return AS3_Classes; }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    UInt16          MajorVersion;
    ConstPool       Const_Pool;
    MethodTable     Methods;
    MetadataTable   Metadata;
    TraitTable      Traits;
    ClassTable      AS3_Classes;
    ScriptTable     Scripts;
    MethodBodyTable MethodBodies;
};

} // namespace Abc

template <int Stat> class RefCountCollector;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:66 (RefCountBaseGC)
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    friend class Value;
    template <typename T> friend class SPtr;

    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };
    enum States
    {
        State_InUse = 0
    };
    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;
private:
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;
    typedef RefCountCollector<Stat>* Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
    union
    {
        mutable RefCountCollector<Stat>* _pRCC;
        mutable UPInt pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    mutable const RefCountBaseGC* pPrev;
    mutable UInt32 RefCount;
};

template <int Stat>
inline void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1432 (GASRefCountBase)
class GASRefCountBase : public RefCountBaseGC<Mem_Stat>
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Type.h:133 (SPtr)
template <typename T>
class SPtr
{
public:
    typedef T ObjType;
    typedef SPtr<T> SelfType;
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    SPtr(const SPtr<ObjType>& other)
        : pObject(other.pObject)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
    SelfType& operator =(const SelfType& other) { return Set(other); }
    SelfType& operator =(ObjType* p) { return SetPtr(p); }
    SelfType& operator =(Pickable<ObjType> v) { return Pick(v); }
    SelfType& SetPtr(ObjType* p);
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator->() const { return pObject; }
    ObjType& operator*() const { return *pObject; }
    ObjType* GetPtr() const { return pObject; }
    operator ObjType*() const { return pObject; }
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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }
private:
    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:102 (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
    bool operator ==(bool v) const { return Result == v; }
    bool operator !() const { return !Result; }
    CheckResult& operator =(bool v) { Result = v; return *this; }
private:
    bool Result;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1378 (WeakProxy)
class WeakProxy : public NewOverrideBase<Mem_Stat>
{
public:
    void AddRef() const
    {
        ++RefCount;
    }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int RefCount;
    GASRefCountBase* pObject;
};

class Traits;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:595 (Object virtual order)
class Object : public GASRefCountBase
{
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(Abc::AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool extCall = false) {}
    Traits& GetTraits() { return *pTraits; }
    const Traits& GetTraits() const { return *pTraits; }
private:
    SPtr<Traits>    pTraits;
    char            padDynAttrs[0x10];
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
};

class Namespace;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_QName.h (QName)
class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }
    ASString            LocalName;
    SPtr<Namespace>     Ns;
};

} }

class Class
{
};

namespace Classes
{
    class UserDefined : public Class
    {
    };
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:370 (Traits)
class Traits : public GASRefCountBase
{
public:
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual bool IsGlobal() const;
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
    virtual unsigned GetFixedMemSize() const;
    virtual VMAbcFile* GetFilePtr() const;
    virtual CheckResult SetupSlotValues(Object& for_obj) const;
    virtual Instances::fl::GlobalObjectScript* GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
    bool HasConstructorSetup() const { return pConstructor.GetPtr() != NULL; }
    inline Class& GetConstructor();
private:
    enum
    {
        IsClassOffset = 5,
        IsClassMask = 1 << IsClassOffset
    };
    char                padSlots[0x58 - 0x28];
    Abc::AbsoluteIndex  FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    char                padTail[0xc8 - 0x90];
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.cpp:1282 (Traits::GetConstructor)
inline Class& Traits::GetConstructor()
{
    if (!pConstructor.GetPtr())
    {
        InitOnDemand();
    }
    return *pConstructor;
}

namespace InstanceTraits
{
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Instance.h:59 (InstanceTraits::Traits)
    class Traits : public AS3::Traits
    {
    };
}

namespace ClassTraits
{
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:787 (ClassTraits::Traits)
    class Traits : public AS3::Traits
    {
    public:
        SPtr<InstanceTraits::Traits> ITraits;
        InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
    };
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_UserDefined.h:98 (ClassTraits::UserDefined)
    class UserDefined : public Traits
    {
    public:
        Pickable<Classes::UserDefined> MakeClass();
    };
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:250 (Value)
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure
    };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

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
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const AS3::Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        VU() {}
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        operator ASStringNode*() const { return VS._1.VStr; }
        double VNumber;
        VStruct VS;
    };

    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    __forceinline Value() : Flags(kUndefined)
    {
    }
    Value(const ASString& v);
    ~Value()
    {
        Release();
    }
    Value& operator =(const Value& other) { Assign(other); return *this; }
    Value& operator =(const ASString& v) { Assign(v); return *this; }
    Value& operator =(Class* v) { Assign(v); return *this; }
    template <typename OT>
    Value& operator =(Pickable<OT> v) { Pick(v); return *this; }

    void AssignUnsafe(const Value& other);
    void Assign(const Value& other);
    void Assign(const ASString& v);
    void Assign(Class* v);
    void Pick(Class* v);
    template <typename OT>
    void Pick(Pickable<OT> v) { Pick(v.GetPtr()); }

    ASString AsString() const { return ASString(value); }
    Object* GetObject() const { return value.VS._1.VObj; }
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsClass(const KindType k) { return k == kClass; }
    bool IsClass() const { return IsClass(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }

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
    static const Value& GetUndefined();
private:
    __forceinline void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    inline void AddRefObject() const;
    inline void AddRefClosure() const;
    void ReleaseInternal();
    void ReleaseWeakRef();
    __forceinline void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }

    UInt32 Flags;
    Extra Bonus;
    VU value;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:980 (AddRefObject, AddRefClosure)
inline void Value::AddRefObject() const
{
    if (value.VS._1.VObj)
        value.VS._1.VObj->AddRef();
}

inline void Value::AddRefClosure() const
{
    if (value.VS._2.VObj)
        value.VS._2.VObj->AddRef();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_ValueStack.h:27 (VSBase)
class VSBase
{
public:
    __forceinline Value& Top0() const
    {
        return *pCurrent;
    }
protected:
    Value*  pCurrent;
    Value*  pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

namespace Instances { namespace fl {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_Namespace.h (Instances::fl::Namespace)
class Namespace : public GASRefCountBase
{
public:
    Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
    const ASString& GetUri() const { return Uri; }
private:
    SPInt Kind:4;
    UPInt IsInterface:1;
    VM& VMRef;
    ASString Uri;
    Ptr<NamespaceInstanceFactory> pFactory;
    Value Prefix;
};

class GlobalObjectCPP : public Object
{
};

} }

bool IsQNameObject(const Value& v);

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:97 (Multiname)
class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
    ~Multiname();
    Abc::MultinameKind GetKind() const { return Kind; }
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }
protected:
    void SetRTNameUnsafe(const Value& nameVal);
private:
    void SetFromQName(const Value& nameVal);
    void PostProcessName(const bool fromQName);
    void setKind(Abc::MultinameKind kind) { Kind = kind; }

    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:367 (VMFile)
class VMFile : public GASRefCountBase
{
public:
    Instances::fl::Namespace& GetInternedNamespace(UPInt nsIndex);
    ASString GetInternedString(UPInt strIndex);
protected:
    virtual ASString MakeInternedString(UPInt strIndex) const = 0;
private:
    VM& VMRef;
    char pad0[0x28];
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    char pad1[0x28];
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:466 (VMAbcFile)
class VMAbcFile : public VMFile
{
public:
    const Abc::File& GetAbcFile() const { return *File; }
    const Abc::ConstPool& GetConstPool() const { return File->GetConstPool(); }
    const Abc::ClassTable& GetClasses() const { return File->GetClasses(); }
private:
    Ptr<Abc::File> File;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4663 (VM::GetUserDefinedTraits, unmapped in symbols)
ClassTraits::UserDefined& FUN_1420ae2b0(VM* vm, VMFile& file, const Abc::ClassInfo& ci);

namespace fl
{
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_TypeError.h:31 (fl::TypeErrorTI),
    //      Src/GFx/AS3/Obj/AS3_Obj_ReferenceError.h:31 (fl::ReferenceErrorTI)
    extern const TypeInfo DAT_142ebdf70;
    extern const TypeInfo DAT_142ebdb48;
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h (VM)
class VM
{
public:
    virtual ~VM();

    enum ErrorID
    {
        eConvertNullToObjectError = 1009,
        ePropertyNotFoundError = 1069
    };

    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:1699 (VM::Error)
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        const ASString& GetMessage() const { return Message; }
        ErrorID GetErrorID() const { return ID; }
    private:
        ErrorID ID;
        ASString Message;
    };

    void ThrowReferenceError(const Error& e);
    void ThrowTypeError(const Error& e);

    Instances::fl::GlobalObjectCPP& GetGlobalObjectCPP() const
    {
        return *GlobalObject;
    }

    void exec_newclass(VMAbcFile& file, UInt32 v);

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    bool                Initialized;
    bool                InDestructor;
    bool                LoadingAbcFile;
    StringManager&      StringManagerRef;
    void*               pASRefCountCollector;
    void*               UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    void*               XMLSupport_;
    ValueStack          OpStack;
    char                pad[0x290 - 0x60];
    SPtr<Instances::fl::GlobalObjectCPP> GlobalObject;
};

// --- AS3_Object.cpp (included before AS3_Value.cpp and AS3_VM.cpp in AS3_All.cpp) ---

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:116
// @f4-second-body 0x14207dae0
void Value::AddRefInternal() const
{
    KindType k = GetKind();
    switch (k)
    {
    case kString:
        AddRefString();
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
    case kNamespace:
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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:154
// @f4-second-body 0x14207db50
void Value::AddRefWeakRef() const
{
    Bonus.pWeakProxy->AddRef();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:160
// @f4-second-body 0x1420c6b30
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();
    Bonus.pWeakProxy = NULL;
    value.VS._1.VObj = NULL;
    value.VS._2.VObj = NULL;
    SetWeakRef(false);
    SetKind(kUndefined);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:174
// @f4-second-body 0x1420c6890
void Value::ReleaseInternal()
{
    const Value::KindType kind = GetKind();
    switch (kind)
    {
    case kString:
        value.VS._1.VStr->Release();
        break;
    case kNamespace:
        {
            Instances::fl::Namespace* ns = value.VS._1.VNs;

            if ((UPInt)ns & 1)
                value.VS._1.VNs = (Instances::fl::Namespace*)((UPInt)ns - 1);
            else if (ns)
                ns->Release();
        }
        break;
    case kClass:
    case kFunction:
    case kThunkFunction:
    case kObject:
        {
            Object* obj = value.VS._1.VObj;

            if ((UPInt)obj & 1)
                value.VS._1.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    case kThunkClosure:
    case kVTableIndClosure:
        {
            Object* obj = value.VS._2.VObj;

            if ((UPInt)obj & 1)
                value.VS._2.VObj = (Object*)((UPInt)obj - 1);
            else if (obj)
                obj->Release();
        }
        break;
    default:
        break;
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:471
// @f4-second-body 0x142061100
Multiname::Multiname(Instances::fl::Namespace& ns, const Value& name)
    : Kind(Abc::MN_QName)
    , Obj(&ns)
{
    SetRTNameUnsafe(name);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:612
// @f4-second-body 0x1420cfcc0
void Multiname::SetFromQName(const Value& nameVal)
{
    Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());

    Name = qn->GetLocalName();
    PostProcessName(true);

    Obj = qn->Ns;

    setKind((Abc::MultinameKind)(GetKind() & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi));
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:635
// @f4-second-body 0x1420d1dc0
void Multiname::SetRTNameUnsafe(const Value& nameVal)
{
    if (IsQNameObject(nameVal))
        SetFromQName(nameVal);
    else
    {
        Name.AssignUnsafe(nameVal);
        PostProcessName(false);
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:653
// @f4-second-body 0x1420bee50
void Multiname::PostProcessName(const bool fromQName)
{
    if (Name.IsString() && !fromQName)
    {
        const ASString name = Name.AsString();

        if (!name.IsEmpty() && name[0] == '@')
        {
            SetAttr();
            Name = name.Substring(1, name.GetSize());
        }
    }
}

// --- AS3_Value.cpp (included before AS3_VM.cpp in AS3_All.cpp) ---

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:61
// @f4-second-body 0x142065bd0
Value::Value(const ASString& v)
    : Flags(kString)
    , value(v.GetNode())
{
    if (v.IsNull())
    {
        value = (ASStringNode*)NULL;
        SetKind(kObject);
    }
    else
        AddRefString();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:234
// @f4-second-body 0x142081400
void Value::AssignUnsafe(const Value& other)
{
    if (&other != this)
    {
        SIMD::IS::PrefetchObj(&other);
        memcpy(this, &other, sizeof(Value));
        AddRef();
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:246
// @f4-second-body 0x1420810c0
void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = (ASStringNode*)NULL;
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:1572
// @f4-second-body 0x1420b5180
bool IsQNameObject(const Value& v)
{
    bool result = false;

    if (v.IsObject() && v.GetObject())
    {
        Traits& tr = v.GetObject()->GetTraits();

        if (tr.GetTraitsType() == Traits_QName && tr.IsInstanceTraits())
            result = true;
    }

    return result;
}

// --- AS3_VM.cpp ---

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:520
// @f4-second-body 0x1420a7ab0
ASString VMFile::GetInternedString(UPInt strIndex)
{
    if (strIndex >= IntStrings.GetSize())
        IntStrings.Resize(strIndex + 1);

    if (IntStrings[strIndex].GetPtr() == NULL)
        IntStrings[strIndex].SetPtr(MakeInternedString(strIndex).GetNode());

    return ASString(IntStrings[strIndex]);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:3811
void VM::exec_newclass(VMAbcFile& file, UInt32 v)
{
    const Abc::ClassInfo& class_info = file.GetClasses().Get(v);

    Value& value = OpStack.Top0();

    if (value.IsNullOrUndefined())
    {
        if (class_info.HasSuperClass())
            return ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
    }
    else
    {
        if (!value.IsClass())
            return ThrowTypeError(VM::Error(VM::eConvertNullToObjectError, *this));
    }

    const Abc::Multiname& name = class_info.GetName(file.GetConstPool());
    Instances::fl::Namespace& t_ns = file.GetInternedNamespace(name.GetNamespaceInd());
    const ASString& t_uri = t_ns.GetUri();
    const StringDataPtr t_str(t_uri.ToCStr(), t_uri.GetSize());
    const StringDataPtr scaleform_gfx("scaleform.gfx");

    if (t_str.GetSize() >= scaleform_gfx.GetSize() && SFstrncmp(t_str.ToCStr(), scaleform_gfx.ToCStr(), scaleform_gfx.GetSize()) == 0)
    {
        const ASString t_name = file.GetInternedString(name.GetNameInd());

        if (!GetGlobalObjectCPP().GetProperty(Multiname(t_ns, t_name), value))
        {
            return ThrowReferenceError(VM::Error(VM::ePropertyNotFoundError, *this));
        }
    }
    else
    {
        ClassTraits::UserDefined& cud = FUN_1420ae2b0(this, file, class_info);

        if (cud.GetInstanceTraits().HasConstructorSetup())
            value = &cud.GetInstanceTraits().GetConstructor();
        else
            value = cud.MakeClass();
    }
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5844
// @f4-second-body 0x1420d87d0
void VM::ThrowReferenceError(const Error& e)
{
    ThrowErrorInternal(e, fl::DAT_142ebdb48);
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:5859
// @f4-second-body 0x1420d87e0
void VM::ThrowTypeError(const Error& e)
{
    ThrowErrorInternal(e, fl::DAT_142ebdf70);
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1420e95a0
