// src/f4staging/f4blk_1420d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>

// @f4 0x1420d9140
namespace f4m_1420d9140 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4694 (VM::OutputError),
//      Src/GFx/AS3/AS3_All.cpp (unity build TU),
//      Src/GFx/AS3/AS3_Object.cpp:116 (Value::AddRefInternal), :154 (Value::AddRefWeakRef),
//      :160 (Value::ReleaseWeakRef), :174 (Value::ReleaseInternal), :471 (Multiname ctor),
//      :612 (SetFromQName), :635 (SetRTNameUnsafe), :653 (PostProcessName),
//      Src/GFx/AS3/AS3_Value.cpp:61 (Value(const ASString&)), :234 (Value::AssignUnsafe),
//      :1572 (IsQNameObject), Src/GFx/AS3/AS3_Value.h:102 (CheckResult), :250 (Value),
//      :1039 (AsString), :1511 (AddRefString), :1539 (AddRef), :1550 (Release),
//      Src/GFx/AS3/AS3_Object.h:97 (Multiname), :406 (BuiltinTraitsType), :827 (Object),
//      :981 (AddRefObject/AddRefClosure), :1113 (ExecutePropertyUnsafe),
//      Src/GFx/AS3/AS3_Traits.h:333 (Traits), Src/GFx/AS3/Obj/AS3_Obj_QName.h:58 (QName),
//      Src/GFx/AS3/AS3_FlashUI.h:27 (FlashUI), Src/GFx/AS3/Abc/AS3_Abc_Type.h:133 (SPtr),
//      Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:163 (MultinameKindBits/MultinameKind),
//      Src/GFx/AS3/AS3_GC.h:65 (RefCountBaseGC), :578 (Release), :1375 (WeakProxy), :1432 (GASRefCountBase),
//      Src/GFx/GFx_ASString.h:51 (ASStringNode), :130 (ASConstString), :279 (ASString), :668 (ASStringManager),
//      Src/Kernel/SF_MemoryHeap.h:301 (MemoryHeap), Src/Kernel/SF_Memory.h:104 (Memory, NewOverrideBase),
//      Src/Kernel/SF_SIMD_SSE.h:279 (PrefetchObj)
// src: PC_PDB_2019 0x1420bce60

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef long             SInt32;
typedef unsigned char    UInt8;
typedef unsigned char    UByte;
typedef double           Double;

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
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

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h (NewOverrideBase<Stat>)
template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void* p)
    {
        Memory::Free(p);
    }
};

enum { Mem_Stat = 328 };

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

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:130 (ASConstString)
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
    const char* ToCStr() const { return pNode->pData; }
    unsigned GetSize() const { return pNode->Size; }
    bool IsEmpty() const { return pNode->Size == 0; }
    bool IsNull() const;
    unsigned GetHashFlags() const { return pNode->HashFlags; }
    unsigned GetHash() const { return GetHashFlags() & Flag_HashMask; }
    ASStringNode* GetNode() const { return pNode; }
    ASStringManager* GetManager() const { return pNode->GetManager(); }
    char operator [](unsigned index) const { return pNode->pData[index]; }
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

inline
ASConstString::ASConstString(const ASString& other)
    : ASStringNodeHolder(other.GetNode())
{
}

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:668 (ASStringManager)
class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    ASString CreateString(const char* pstr)
    {
        return ASString(CreateStringNode(pstr));
    }
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASStringNode* CreateStringNode(const char* pstr);
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:841 (ASConstString::IsNull)
inline
bool ASConstString::IsNull() const { return pNode == GetManager()->GetNullStringNode(); }

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:884 (ASStringBuiltinManager)
class ASStringBuiltinManager
{
    ASStringNodeHolder Builtins[65];
    ASStringManager* pStringManager;
public:
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
    ASString CreateString(const char* pstr) const { return pStringManager->CreateString(pstr); }
    ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
};

namespace AS3 {

typedef GFx::ASStringBuiltinManager StringManager;

class Object;
class Class;
class WeakProxy;
class Value;
class Multiname;
class VM;
namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl
    {
        class Namespace;
        class QName;
    }
}
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:163 (MultinameKindBits/MultinameKind)
namespace Abc
{
    enum MultinameKindBits
    {
        MN_NS_Mask      = 0x03,
        MN_NS_Qualified = 0x00,
        MN_NS_Runtime   = 0x01,
        MN_NS_Multi     = 0x02,
        MN_NameLate     = 0x04,
        MN_Attr         = 0x08
    };
    enum MultinameKind
    {
        MN_QName = MN_NS_Qualified
    };
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:406 (BuiltinTraitsType; QName == 12)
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
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_object,
    Traits_QName
};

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

template <int Stat> class RefCountCollector;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:65 (RefCountBaseGC)
template <int Stat = 2>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    enum
    {
        Mask_State         = 0x7,
        Shift_State        = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount      = 0x03FFFFF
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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578 (RefCountBaseGC::Release)
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1375 (WeakProxy)
class WeakProxy : public NewOverrideBase<Mem_Stat>
{
public:
    void AddRef() const { ++RefCount; }
    void Release() const
    {
        if (--RefCount == 0)
            delete this;
    }
private:
    mutable int RefCount;
    GASRefCountBase* pObject;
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
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& SetPtr(ObjType* p);
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType& operator*() const
    {
        return *pObject;
    }
    ObjType* GetPtr() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h:333 (Traits; Flags at 0x70, TraitsType at 0x78)
class Traits : public GASRefCountBase
{
public:
    enum
    {
        IsClassMask = 1 << 5
    };
    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
private:
    char pad0[0x70 - 0x28];
    mutable SPInt Flags;
    BuiltinTraitsType TraitsType;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:827 (Object)
class Object : public GASRefCountBase
{
public:
    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }
    BuiltinTraitsType GetTraitsType() const { return GetTraits().GetTraitsType(); }
private:
    SPtr<Traits> pTraits;
    char DynAttrs[8];
    void* pUserDataHolder;
};

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_QName.h:58 (QName; LocalName at 0x40, Ns at 0x48)
class QName : public Object
{
public:
    const ASString& GetLocalName() const { return LocalName; }
    ASString LocalName;
    SPtr<Namespace> Ns;
};

} } // namespace Instances::fl

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:250 (Value)
class Value
{
public:
    typedef Double Number;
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
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool                        VBool;
        SInt32                      VInt;
        UInt32                      VUInt;
        ASStringNode*               VStr;
        Object*                     VObj;
        Class*                      VClass;
        Instances::Function*        VFunct;
        const ThunkInfo*            VThunk;
        Instances::ThunkFunction*   VThunkFunct;
        Instances::fl::Namespace*   VNs;
        InstanceTraits::Traits*     ITr;
        ClassTraits::Traits*        CTr;
    };
    union V2U
    {
        Object*         VObj;
        const Traits*   pTraits;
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
        double  VNumber;
        VStruct VS;
    };

    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:299 (Value copy ctor; SF_INLINE = __forceinline, SF_Types.h:388)
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    Value() : Flags(kUndefined)
    {
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:61 (Value(const ASString&))
    Value(const ASString& v)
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
    ~Value()
    {
        Release();
    }
    Value& operator =(const Value& other) { Assign(other); return *this; }
    Value& operator =(const ASString& v) { Assign(v); return *this; }
    void Assign(const Value& other);
    void Assign(const ASString& v);
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:234 (AssignUnsafe), Src/Kernel/SF_SIMD_SSE.h:279 (PrefetchObj)
    void AssignUnsafe(const Value& other)
    {
        if (&other != this)
        {
            _mm_prefetch((const char*)&other, _MM_HINT_T1);
            memcpy(this, &other, sizeof(Value));
            AddRef();
        }
    }
    Object* GetObject() const { return value.VS._1.VObj; }
    ASString AsString() const { return ASString(value.VS._1.VStr); }
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    CheckResult Convert2String(ASString& result) const;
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
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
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
    void AddRefWeakRef() const
    {
        Bonus.pWeakProxy->AddRef();
    }
    void ReleaseInternal();
    void ReleaseWeakRef()
    {
        Bonus.pWeakProxy->Release();
        Bonus.pWeakProxy = NULL;
        value.VS._1.VObj = NULL;
        value.VS._2.VObj = NULL;
        SetWeakRef(false);
        SetKind(kUndefined);
    }
    void SetKind(KindType v)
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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.cpp:1572 (IsQNameObject)
inline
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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:97 (Multiname)
class Multiname
{
public:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:471 (Multiname ctor)
    Multiname(Instances::fl::Namespace& ns, const Value& name)
        : Kind(Abc::MN_QName)
        , Obj(&ns)
    {
        SetRTNameUnsafe(name);
    }
    ~Multiname();
    void SetAttr(bool flag = true)
    {
        Kind = static_cast<Abc::MultinameKind>((Kind & ~Abc::MN_Attr) | (-static_cast<int>(flag) & Abc::MN_Attr));
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:635 (SetRTNameUnsafe)
    void SetRTNameUnsafe(const Value& nameVal)
    {
        if (IsQNameObject(nameVal))
            SetFromQName(nameVal);
        else
        {
            Name.AssignUnsafe(nameVal);
            PostProcessName(false);
        }
    }
private:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:612 (SetFromQName)
    void SetFromQName(const Value& nameVal)
    {
        Instances::fl::QName* qn = static_cast<Instances::fl::QName*>(nameVal.GetObject());

        Name = qn->GetLocalName();
        PostProcessName(true);
        Obj = (GASRefCountBase*)qn->Ns.GetPtr();
        Kind = static_cast<Abc::MultinameKind>(Kind & ~Abc::MN_NameLate & ~Abc::MN_NS_Multi);
    }
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:653 (PostProcessName)
    void PostProcessName(const bool fromQName)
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
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_FlashUI.h:27 (FlashUI; Output at slot 1)
class FlashUI
{
public:
    enum OutputMessageType
    {
        Output_Message,
        Output_Error,
        Output_Warning,
        Output_Action
    };
    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* msg) = 0;
    virtual bool OnOpCode(int offset) = 0;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h (VM; StringManagerRef at 0x10, UI at 0x20, PublicNamespace at 0x1a8)
class VM
{
public:
    virtual ~VM();
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    void OutputError(const Value& e);
private:
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* pASRefCountCollector;
    FlashUI& UI;
    char pad[0x1a8 - 0x28];
    SPtr<Instances::fl::Namespace> PublicNamespace;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:1113 (ExecutePropertyUnsafe)
CheckResult ExecutePropertyUnsafe(VM& vm, const Multiname& prop_name, const Value& _this, Value& result, unsigned argc, const Value* argv);

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:1751 (ToString)
CheckResult ToString(VM& vm, const Value& _this, ASString& result)
{
    if (_this.IsNullOrUndefined())
    {
        if (!_this.Convert2String(result))
            return false;
    }
    else
    {
        Value r;
        Multiname name(vm.GetPublicNamespace(), vm.GetStringManager().CreateConstString("toString"));

        if (!ExecutePropertyUnsafe(vm, name, _this, r, 0, NULL))
            return false;

        if (!r.IsString() && !r.Convert2String(result))
            // exception
            return false;
    }

    return true;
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

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1420d9140

// @f4 0x1420d94c0
namespace f4m_1420d94c0 {
namespace Scaleform {

class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

class String {
public:
    void AssignString(const char* pstr, unsigned __int64 length);
};

namespace GFx {

struct ASStringNode {
    const char* pData;
    char pad08[0x10];
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASStringManager {
public:
    char pad00[0x40];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
};

class Value;

namespace AS3 {

struct WeakProxy {
    unsigned int UseCount;
    void Release() {
        if (--UseCount == 0)
            DAT_146577eb0->Free(this);
    }
};

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    enum KindType {
        kUndefined = 0
    };

    unsigned int Flags;
    unsigned int pad04;
    WeakProxy* VWeak;
    void* VObj1;
    void* VObj2;

    Value() : Flags(0), VWeak(0) {}

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }
    bool IsRefCounted() const {
        return GetKind() > 9;
    }
    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

private:
    void ReleaseInternal();

public:
    ~Value() {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                VWeak->Release();
            } else {
                ReleaseInternal();
            }
        }
    }

    CheckResult Convert2String(ASString& result) const;
};

class MovieRoot {
public:
    char pad00[0x368];
    ASStringManager* pStringManager;

    void GFxValue2ASValue(const GFx::Value& gfxValue, Value* value);
};

struct MovieImpl {
    char pad00[0x18];
    MovieRoot* pRoot;
};

struct ObjInterface {
    char pad00[0x08];
    MovieImpl* pMovieImpl;

    void ToString(String* pstr, const GFx::Value& val);
};

void ObjInterface::ToString(String* pstr, const GFx::Value& val) {
    MovieRoot* root = pMovieImpl->pRoot;
    Value v;
    root->GFxValue2ASValue(val, &v);
    ASString s(&root->pStringManager->EmptyStringNode);
    v.Convert2String(s);
    pstr->AssignString(s.pNode->pData, s.pNode->Size);
}

}
}
}
}   // namespace f4m_1420d94c0

// @f4 0x1420d9590
namespace f4m_1420d9590 {
// src: PC_PDB_2019 0x1420d9590
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount; // 0x18
    unsigned int HashFlags;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class StringManager
{
public:
    ASString GetBuiltin(int i) const { return ASString(&Builtins[i]); }
    char pad[0x208];
    ASStringNode* Builtins; // 0x208
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& v);
    CheckResult ToStringValue(StringManager& sm);
    char data[0x20];
};

CheckResult Value::ToStringValue(StringManager& sm)
{
    CheckResult result(true);
    ASString r = sm.GetBuiltin(2);
    if (Convert2String(r))
        Assign(r);
    else
        result = false;
    return result;
}

} } }
}   // namespace f4m_1420d9590

// @f4 0x1420d9670
namespace f4m_1420d9670 {
// Scaleform::GFx::AS3::XMLSupportImpl::ToXMLString
// src: PC_PDB_2019 0x1420d9670
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_XMLSupport.cpp:204 (function body)

namespace Scaleform {

typedef unsigned int UInt32;
typedef int SInt32;
typedef unsigned __int64 UPInt;

class SysAllocPaged;
struct AllocInfo;

// src: Scaleform GFx 4.3.28 Kernel/SF_MemoryHeap.h (MemoryHeap; virtuals up to Free)
class MemoryHeap
{
public:
    struct HeapDesc;
    struct LimitHandler;

protected:
    virtual ~MemoryHeap() {}

public:
    virtual void        CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void        SetLimitHandler(LimitHandler* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (Memory; pGlobalHeap is DAT_146577eb0)
class Memory
{
public:
    static MemoryHeap* DAT_146577eb0;
    static MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (NewOverrideBase, SF_MEMORY_REDEFINE_NEW delete)
template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void* p) { Memory::Free(p); }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_String.h (StringBuffer)
class StringBuffer
{
    char*        pData;
    UPInt        Size;
    UPInt        BufferSize;
    UPInt        GrowSize;
    mutable bool LengthIsSize;
    MemoryHeap*  pHeap;

public:
    StringBuffer(MemoryHeap* pheap = Memory::GetGlobalHeap());
    ~StringBuffer();

    const char* ToCStr() const { return (pData) ? pData : ""; }
    UPInt GetSize() const { return Size; }
};

namespace GFx {

class ASStringManager;

// src: Scaleform GFx 4.3.28 GFx/GFx_ASString.h (ASStringNode)
struct ASStringNode
{
    const char*      pData;
    ASStringManager* pManager;
    ASStringNode*    pNextAlloc;
    UInt32           RefCount;
    UInt32           HashFlags;
    unsigned         Size;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

// src: Scaleform GFx 4.3.28 GFx/GFx_ASString.h (ASStringNodeHolder, ASConstString, ASString)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = NULL): pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other): pNode(other.pNode) {}

    ASStringNode*  pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }

    ASStringManager* GetManager() const { return pNode->pManager; }
    ASStringNode*    GetNode() const { return pNode; }
    bool             IsNull() const;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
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
};

// src: Scaleform GFx 4.3.28 GFx/GFx_ASString.h (ASStringManager)
class ASStringManager
{
    char         pad_00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
    ASStringNode* GetNullStringNode() { return &NullStringNode; }
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);
    ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
};

// src: Scaleform GFx 4.3.28 GFx/GFx_ASString.h (ASConstString::IsNull)
inline bool ASConstString::IsNull() const
{
    return pNode == GetManager()->GetNullStringNode();
}

namespace AS3 {

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_Type.h:78 (Mem_Stat = GFx::StatMV_VM; the stat id does not reach this code)
enum { Mem_Stat = 0 };

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_GC.h (WeakProxy)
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
};

class VM;
class Object;
class Traits;
class NamespaceArray;
struct TypeInfo;

namespace Instances { namespace fl {
class XML;
class XMLList;
} }

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Value.h (CheckResult)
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
    void DoNotCheck() const
    {
    }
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

private:
    bool Result;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_StringManager.h (StringManager)
class StringManager
{
    char             pad_00[0x208];
    ASStringManager* pStringManager;

public:
    ASStringManager* GetStringManager() const { return pStringManager; }
    ASString CreateString(const char* pstr, UPInt length) const { return pStringManager->CreateString(pstr, length); }
    ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Traits.h (Traits; the game's XML and XMLList traits types are 13 and 14)
enum BuiltinTraitsType
{
    Traits_XML = 13,
    Traits_XMLList = 14
};

class Traits
{
    char              pad_00[0x70];
    UPInt             Flags;
    BuiltinTraitsType TraitsType;
    char              pad_7c[0x80 - 0x7c];
    VM*               pVM;

public:
    enum { IsClassMask = 0x20 };

    BuiltinTraitsType GetTraitsType() const { return TraitsType; }
    bool IsInstanceTraits() const { return (Flags & IsClassMask) == 0; }
    VM& GetVM() const { return *pVM; }
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Object.h (Object)
class Object
{
    char    pad_08[0x28 - 0x08];
    Traits* pTraits;

public:
    virtual ~Object();

    Traits& GetTraits() const { return *pTraits; }
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Value.h (Value)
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
    enum { kindMask = 0x1F };

    void Assign(const ASString& v);
    Value& operator =(const ASString& v) { Assign(v); return *this; }

    ASString AsString() const { return ASString(value.VS._1.VStr); }
    Object* GetObject() const { return value.VS._1.VObj; }

    CheckResult ToPrimitiveValue(ASStringManager& sm);
    CheckResult Convert2String(ASString& result) const;
    CheckResult ToStringValue(StringManager& sm);

    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }

    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsPrimitive(const KindType k) { return (k < kThunk || k == kString); }
    bool IsPrimitive() const { return IsPrimitive(GetKind()); }

    enum { weakRefMask = 0x200 };
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void AddRefString() const { value.VS._1.VStr->AddRef(); }
    void ReleaseInternal();
    void ReleaseWeakRef();
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    void SetKind(KindType v) { Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v)); }
    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }

    // src: Scaleform GFx 4.3.28 GFx/AS3/AS3_Value.h (Value::Extra, V1U, V2U, VStruct, VU)
    union Extra
    {
        Extra() : pWeakProxy(NULL) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}

        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        ASStringNode* VStr;
        Object*       VObj;
    };
    union V2U
    {
        Object*       VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(ASStringNode* v) { VS._1.VStr = v; }

        VStruct VS;
    };

    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_VM.h (VM)
class VM
{
public:
    enum ErrorID
    {
        eConvertNullToObjectError = 1009,
        eConvertUndefinedToObjectError = 1010
    };

    // src: Scaleform GFx 4.3.28 GFx/AS3/AS3_VM.h (VM::Error)
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);

    private:
        VM::ErrorID ID;
        ASString    Message;
    };

    StringManager& GetStringManager() const { return StringManagerRef; }
    void ThrowTypeError(const Error& e);

private:
    void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

    char           pad_00[0x10];
    StringManager& StringManagerRef;
};

// fl::TypeErrorTI
extern const TypeInfo DAT_142ebdf70;

namespace Instances { namespace fl {

// src: Scaleform GFx 4.3.28 GFx/AS3/Obj/AS3_Obj_XML.h (XML)
class XML : public Object
{
public:
    // Q14: virtuals between ~Object and ToXMLString stand in as VirtualSlotNN placeholders; only slot 25 (+0xc8) is used here.
    virtual void VirtualSlot01(); virtual void VirtualSlot02(); virtual void VirtualSlot03();
    virtual void VirtualSlot04(); virtual void VirtualSlot05(); virtual void VirtualSlot06(); virtual void VirtualSlot07();
    virtual void VirtualSlot08(); virtual void VirtualSlot09(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14(); virtual void VirtualSlot15();
    virtual void VirtualSlot16(); virtual void VirtualSlot17(); virtual void VirtualSlot18(); virtual void VirtualSlot19();
    virtual void VirtualSlot20(); virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);

    static void EscapeElementValue(StringBuffer& buf, const ASString& v);
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Obj/AS3_Obj_XMLList.h (XMLList)
class XMLList : public Object
{
public:
    void AS3toXMLString(ASString& result);
    ASString AS3toXMLString()
    {
        ASString result(GetTraits().GetVM().GetStringManager().CreateEmptyString());
        AS3toXMLString(result);
        return result;
    }
};

} }

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_XMLSupport.cpp:32 (XMLSupportImpl)
class XMLSupportImpl
{
public:
    virtual CheckResult ToXMLString(VM& vm, Value& v) const;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.cpp (Value::ReleaseWeakRef; same unit AS3_All.obj, inline in Assign)
void Value::ReleaseWeakRef()
{
    Bonus.pWeakProxy->Release();
    Bonus.pWeakProxy = NULL;
    value.VS._1.VObj = NULL;
    value.VS._2.VObj = NULL;
    SetWeakRef(false);
    SetKind(kUndefined);
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.cpp:246 (same unit AS3_All.obj; called, not inlined)
void Value::Assign(const ASString& v)
{
    Release();
    if (v.IsNull())
    {
        value = (ASStringNode*)NULL;
        // null has type Object.
        SetKind(kObject);
    }
    else
    {
        SetKind(kString);
        value = v.GetNode();
        AddRefString();
    }
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.cpp:5859 (same unit AS3_All.obj; inline in the game)
void VM::ThrowTypeError(const Error& e)
{
    ThrowErrorInternal(e, DAT_142ebdf70);
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_XMLSupport.cpp:204
CheckResult XMLSupportImpl::ToXMLString(VM& vm, Value& v) const
{
    if (v.IsNullOrUndefined())
    {
        vm.ThrowTypeError(VM::Error(
            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
            vm
            ));
        return false;
    }

    StringManager& sm = vm.GetStringManager();
    const Value::KindType k = v.GetKind();

    switch (k)
    {
    case Value::kBoolean:
    case Value::kInt:
    case Value::kUInt:
    case Value::kNumber:
        return v.ToStringValue(sm);
    case Value::kString:
        {
            StringBuffer buf;
            Instances::fl::XML::EscapeElementValue(buf, v.AsString());
            v = sm.CreateString(buf.ToCStr(), buf.GetSize());
        }
    default:
        // IsXMLObject(v), inline in the game
        if (v.IsObject() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits_XML &&
            v.GetObject()->GetTraits().IsInstanceTraits())
        {
            Instances::fl::XML* xml = static_cast<Instances::fl::XML*>(v.GetObject());
            StringBuffer buf;
            xml->ToXMLString(buf, 0, NULL, NULL);
            v = sm.CreateString(buf.ToCStr(), buf.GetSize());
        }
        // IsXMLListObject(v), inline in the game
        else if (v.IsObject() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits_XMLList &&
                 v.GetObject()->GetTraits().IsInstanceTraits())
        {
            Instances::fl::XMLList* xml_list = static_cast<Instances::fl::XMLList*>(v.GetObject());

            v = xml_list->AS3toXMLString();
        }
        else
        {
            if (!v.ToPrimitiveValue(*sm.GetStringManager()) || !v.IsPrimitive())
                return false;

            // Value::ToStringValue, inline in the game
            {
                ASString str = sm.CreateEmptyString();
                if (v.Convert2String(str))
                    v = str;
            }

            StringBuffer buf;
            Instances::fl::XML::EscapeElementValue(buf, v.AsString());
            v = sm.CreateString(buf.ToCStr(), buf.GetSize());
        }
        break;
    }

    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1420d9670

// @f4 0x1420d9e00
namespace f4m_1420d9e00 {
// src: PC_PDB_2019 0x1420d9e00 (function name)
// src: PDB 1.10.155 (class, struct, member, method and template-argument names, layouts and base chains of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template and its delete operator)
    template <int Tag>
    class NewOverrideBase
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
    private:
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class template, the base of the allocators of the local heap)
    template <int Tag>
    class AllocatorBaseLH
    {
    };

    // src: PDB 1.10.155 (class template, Construct, ConstructArray)
    template <class ElemT>
    class ConstructorMov
    {
    public:
        static void Construct(void* p)
        {
            ::new (p) ElemT;
        }

        static void ConstructArray(void* p, unsigned __int64 count)
        {
            ElemT* place = static_cast<ElemT*>(p);
            for (unsigned __int64 built = 0; built < count; ++built, ++place)
                Construct(place);
        }
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator over those bases)
    template <class ElemT, int Tag>
    struct AllocatorLH : AllocatorBaseLH<Tag>, ConstructorMov<ElemT>
    {
    };

    // src: PDB 1.10.155 (struct template, the dynamic-heap allocator)
    template <class ElemT, int Tag>
    struct AllocatorDH
    {
    };

    // src: PDB 1.10.155 (struct template, the local-heap allocator of plain data)
    template <class ElemT, int Tag>
    struct AllocatorLH_POD : AllocatorBaseLH<Tag>
    {
    };

    // src: PDB 1.10.155 (struct template, the array data base: Data, Size and Policy, ResizeNoConstruct)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);

        ElemT* Data;
        unsigned __int64 Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (struct template, the general array data, Resize)
    template <class ElemT, class AllocT, class PolicyT>
    struct ArrayData : ArrayDataBase<ElemT, AllocT, PolicyT>
    {
        void Resize(unsigned __int64 newSize)
        {
            unsigned __int64 had = this->Size;
            this->ResizeNoConstruct(this, newSize);
            if (newSize > had)
                AllocT::ConstructArray(this->Data + had, newSize - had);
        }
    };

    // src: PDB 1.10.155 (class template, the array over its data, IsEmpty, Clear, GetSize)
    template <class ArrayDataT>
    class ArrayBase
    {
    public:
        bool IsEmpty() const { return Data.Size == 0; }
        void Clear() { Data.Resize(0); }
        unsigned __int64 GetSize() const { return Data.Size; }

    protected:
        ArrayDataT Data;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayLH : public ArrayBase<ArrayData<ElemT, AllocatorLH<ElemT, Tag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ElemT, int Tag, class PolicyT>
    class ArrayLH_POD : public ArrayBase<ArrayData<ElemT, AllocatorLH_POD<ElemT, Tag>, PolicyT> >
    {
    };

    // src: PDB 1.10.155 (class template, member pV)
    template <class Held>
    class Pickable
    {
    public:
        Held* pV;
    };

    // src: PDB 1.10.155 (class template, the default hash of a key)
    template <class KeyT>
    class FixedSizeHash
    {
    };

    // src: PDB 1.10.155 (struct template, the key and value pair and its two nested functors)
    template <class KeyT, class ValT, class HashT>
    struct HashNode
    {
        struct NodeHashF
        {
        };

        struct NodeAltHashF
        {
        };

        KeyT First;
        ValT Second;
    };

    // src: PDB 1.10.155 (class template, the entry that holds its chain link and value)
    template <class ValT, class HashT>
    class HashsetEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, the entry that also holds the cached hash)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        ValT Value;
    };

    // src: PDB 1.10.155 (class template, the node entry that also holds the cached hash)
    template <class NodeT, class HashT>
    class HashsetCachedNodeEntry
    {
    public:
        bool IsEmpty() const { return NextInChain == -2; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        NodeT Value;
    };

    // src: PDB 1.10.155 (class template, member pTable, Clear, IsEmpty, the iterators, Begin, E)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        typedef HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT> SelfType;

        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        void Clear();

        bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }

        const EntryT& E(unsigned __int64 index) const
        {
            return *(reinterpret_cast<const EntryT*>(pTable + 1) + index);
        }

        EntryT& E(unsigned __int64 index)
        {
            return *(reinterpret_cast<EntryT*>(pTable + 1) + index);
        }

        struct ConstIterator
        {
            void operator++()
            {
                if (Index <= static_cast<__int64>(pHash->pTable->SizeMask))
                {
                    Index++;
                    while (static_cast<unsigned __int64>(Index) <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                        Index++;
                }
            }

            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > static_cast<__int64>(pHash->pTable->SizeMask));
            }

            ConstIterator(const SelfType* h, __int64 index) : pHash(h), Index(index) {}

        protected:
            const SelfType* pHash;
            __int64 Index;
        };

        struct Iterator : public ConstIterator
        {
            ValT& operator*() const { return const_cast<SelfType*>(this->pHash)->E(this->Index).Value; }

            Iterator(const SelfType* h, __int64 index) : ConstIterator(h, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(0, 0);

            unsigned __int64 first = 0;
            while (first <= pTable->SizeMask && E(first).IsEmpty())
                first++;
            return Iterator(this, first);
        }

        TableType* pTable;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSet : public HashSetBase<ValT, HashT, AltHashT, AllocT, EntryT>
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ValT, class HashT = FixedSizeHash<ValT>, class AltHashT = HashT, int Tag = 2,
        class EntryT = HashsetCachedEntry<ValT, HashT> >
    class HashSetLH : public HashSet<ValT, HashT, AltHashT, AllocatorLH<ValT, Tag>, EntryT>
    {
    };

    // src: PDB 1.10.155 (class template, base)
    template <class ValT, class HashT, class AltHashT, int Tag>
    class HashSetUncachedLH : public HashSet<ValT, HashT, AltHashT, AllocatorLH<ValT, Tag>, HashsetEntry<ValT, HashT> >
    {
    };

    // src: PDB 1.10.155 (class template, member mHash, Clear)
    template <class KeyT, class ValT, class HashT, class AllocT, class NodeT, class EntryT,
        class ContainerT = HashSet<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, AllocT, EntryT> >
    class Hash
    {
    public:
        void Clear() { mHash.Clear(); }
        bool IsEmpty() const { return mHash.IsEmpty(); }

        ContainerT mHash;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class ValT, class HashT, int Tag,
        class NodeT = HashNode<KeyT, ValT, HashT>,
        class EntryT = HashsetCachedNodeEntry<NodeT, typename NodeT::NodeHashF> >
    class HashLH : public Hash<KeyT, ValT, HashT, AllocatorLH<KeyT, Tag>, NodeT, EntryT>
    {
    };

    // src: PDB 1.10.155 (class template, base, member pHeap)
    template <class ValT, class HashT, class AltHashT, int Tag, class EntryT>
    class HashSetDH : public HashSetBase<ValT, HashT, AltHashT, AllocatorDH<ValT, Tag>, EntryT>
    {
    public:
        void* pHeap;
    };

    // src: PDB 1.10.155 (class template, base)
    template <class KeyT, class ValT, class HashT, int Tag,
        class NodeT = HashNode<KeyT, ValT, HashT>,
        class EntryT = HashsetCachedNodeEntry<NodeT, typename NodeT::NodeHashF> >
    class HashDH : public Hash<KeyT, ValT, HashT, AllocatorDH<KeyT, Tag>, NodeT, EntryT,
        HashSetDH<NodeT, typename NodeT::NodeHashF, typename NodeT::NodeAltHashF, Tag, EntryT> >
    {
    };

    // src: PDB 1.10.155 (class template, member pObject)
    template <class T>
    class Ptr
    {
    protected:
        T* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members)
        struct ASStringNode
        {
            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;

            void AddRef() { ++RefCount; }
            void Release();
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

        // src: PDB 1.10.155 (class, base)
        class ASString : public ASConstString
        {
        };

        namespace AS3
        {
            class VM;
            class VMAppDomain;
            class VMAbcFile;
            class ASRefCountCollector;
            class STPtr;
            class Value;

            template <int Id>
            class RefCountCollector;

            template <class Pointee>
            class SPtr;

            template <class Pointee>
            class APtr;

            namespace Abc
            {
                class Multiname;
                class File;
                struct ExceptionInfo;

                // src: PDB 1.10.155 (class, member Ind)
                class MbiInd
                {
                public:
                    long Ind;
                };
            }

            namespace InstanceTraits
            {
                class Traits;
                class Function;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, the base of the reference-counted types of the collector)
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
                friend class RefCountCollector<Id>;
                friend class ASRefCountCollector;
                friend class Value;
                friend class STPtr;
                template <class Pointee>
                friend class SPtr;
                template <class Pointee>
                friend class APtr;
                template <class Picked>
                friend class Scaleform::Pickable;

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;

            protected:
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                void AddRef() const;
                void Release() const;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, the constructors, operator->, the conversion)
            template <class Pointee>
            class SPtr
            {
            public:
                SPtr(Pointee* object = 0) : pObject(object)
                {
                    if (pObject)
                        pObject->AddRef();
                }

                Pointee* operator->() const { return pObject; }
                Pointee& operator*() const { return *pObject; }
                operator Pointee*() const { return pObject; }

            private:
                mutable Pointee* pObject;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base); its members are one gap
                    class Namespace : public GASRefCountBase
                    {
                        unsigned char unknown028[0x40];
                    };

                    // src: PDB 1.10.155 (class, base); the bases between and the members are one gap
                    class GlobalObject : public GASRefCountBase
                    {
                        unsigned char unknown028[0x18];
                    };

                    // src: PDB 1.10.155 (class, base, member Initialized)
                    class GlobalObjectScript : public GlobalObject
                    {
                    public:
                        bool Initialized;
                    };
                }
            }

            // src: PDB 1.10.155 (class, base, member Namespaces)
            class NamespaceSet : public GASRefCountBase
            {
            public:
                ArrayLH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;
            };

            // src: PDB 1.10.155 (class, the functor's call operator)
            class ASStringNodePtrHashFunc
            {
            public:
                unsigned __int64 operator()(const Ptr<ASStringNode>& node) const;
            };

            // src: PDB 1.10.155 (struct, members MaxOpStackSize, OpCode and Exception, the constructor)
            struct MethodInfo
            {
                struct ExceptionHolder : public NewOverrideBase<338>
                {
                    ArrayLH_POD<Abc::ExceptionInfo, 338, ArrayDefaultPolicy> info;
                };

                MethodInfo() : MaxOpStackSize(0) {}

                unsigned __int64 MaxOpStackSize;
                ArrayLH_POD<unsigned __int64, 338, ArrayDefaultPolicy> OpCode;
                ExceptionHolder Exception;
            };

        }
    }

    // the resize of the method array is kept out of line, as the original unit keeps it
    template <>
    void ArrayData<GFx::AS3::MethodInfo, AllocatorLH<GFx::AS3::MethodInfo, 340>, ArrayDefaultPolicy>::Resize(unsigned __int64 newSize);

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (class template, the key, the table and Clear)
            template <class ValT, int Tag>
            class AbcMultinameHash
            {
            public:
                struct Key
                {
                    unsigned __int64 NsInd;
                    __int64 NextMnInd;
                };

                void Clear() { Entries.Clear(); }

            private:
                typedef HashLH<Key, ValT, FixedSizeHash<Key>, Tag> ContainerType;
                ContainerType Entries;
            };

            // src: PDB 1.10.155 (class template, the key, the table and IsEmpty)
            template <class ValT, int Tag>
            class MultinameHash
            {
            public:
                struct Key
                {
                    struct HashFunctor
                    {
                    };

                    ASString Name;
                    SPtr<const Instances::fl::Namespace> pNs;
                };

                bool IsEmpty() const { return Entries.IsEmpty(); }

            private:
                typedef HashDH<Key, ValT, typename Key::HashFunctor, Tag> ContainerType;
                ContainerType Entries;
            };

            // src: PDB 1.10.155 (class, base, members ParentDomain, ClassTraitsSet and ChildDomains)
            class VMAppDomain : public GASRefCountBase
            {
            public:
                bool RemoveChild(VMAppDomain& childDomain);
                bool IsEmpty() const;

            private:
                VMAppDomain* ParentDomain;
                MultinameHash<ClassTraits::Traits*, 329> ClassTraitsSet;
                ArrayLH<SPtr<VMAppDomain>, 329, ArrayDefaultPolicy> ChildDomains;
            };

            // src: PDB 1.10.155 (class, members LoadingAbcFile and SystemDomain, RemoveVMAbcFileWeak,
            // UnregisterGlobalObject, RemoveAppDomain, with their parameter names); the members between are gaps
            class VM
            {
            public:
                bool RemoveVMAbcFileWeak(VMAbcFile* f);
                void UnregisterGlobalObject(Instances::fl::GlobalObject& go);
                bool RemoveAppDomain(VMAppDomain& appDomain);

            private:
                unsigned char unknown000[0xa];
                bool LoadingAbcFile;
                unsigned char unknown00b[0x18d];
                SPtr<VMAppDomain> SystemDomain;
                unsigned char unknown1a0[0x130];
            };

            // src: PDB 1.10.155 (class, base, members VMRef, AppDomain, IntNamespaces, IntNamespaceSets, IntStrings,
            // ActivationTraitsCache, LoadedClasses and ASStringNodeSet, GetAppDomain, GetVM, Clear,
            // UnregisterUserDefinedClassTraits); the access lines are the library's
            class VMFile : public GASRefCountBase
            {
            public:
                virtual ~VMFile();
                virtual void ForEachChild_GC(RefCountCollector<328>*, void (*)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;

                virtual const Abc::Multiname& GetMultiname(unsigned __int64 ind) const = 0;

                VMAppDomain& GetAppDomain() const { return *AppDomain; }
                VM& GetVM() const { return VMRef; }

            protected:
                virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(unsigned __int64 nsIndex) const = 0;
                virtual Pickable<Instances::fl::Namespace> MakeInternedNamespace(const Abc::Multiname& mn) const = 0;

                void Clear();
                void UnregisterUserDefinedClassTraits();

            private:
                typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, 340> TActivationTraitsCache;
                typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, 340> TASStringNodeSet;

                VM& VMRef;
                SPtr<VMAppDomain> AppDomain;
                AbcMultinameHash<SPtr<Instances::fl::Namespace>, 340> IntNamespaces;
                ArrayLH<SPtr<NamespaceSet>, 340, ArrayDefaultPolicy> IntNamespaceSets;
                ArrayLH<SPtr<ASStringNode>, 340, ArrayDefaultPolicy> IntStrings;
                TActivationTraitsCache ActivationTraitsCache;
                ArrayLH<SPtr<ClassTraits::Traits>, 340, ArrayDefaultPolicy> LoadedClasses;
                TASStringNodeSet ASStringNodeSet;
            };

            // src: PDB 1.10.155 (class, base, members File, AbsObjects, GlobalObjects, Children, FunctionTraitsCache and
            // MethodInfoArray, UnRegister)
            class VMAbcFile : public VMFile
            {
            public:
                typedef HashSetLH<SPtr<Instances::fl::GlobalObjectScript> > TGlobalObjectScriptSet;

                void UnRegister();

            private:
                typedef HashLH<unsigned long, SPtr<InstanceTraits::Function>, FixedSizeHash<unsigned long>, 340> TFunctionTraitsCache;

                Ptr<Abc::File> File;
                HashSetLH<SPtr<GASRefCountBase> > AbsObjects;
                TGlobalObjectScriptSet GlobalObjects;
                ArrayLH<SPtr<VMAbcFile>, 340, ArrayDefaultPolicy> Children;
                TFunctionTraitsCache FunctionTraitsCache;
                ArrayLH<MethodInfo, 340, ArrayDefaultPolicy> MethodInfoArray;
            };

            // src: PC_PDB_2019 0x142084c70 (function name)
            // @f4-second-body 0x142084c70
            void VMFile::Clear()
            {
                IntNamespaces.Clear();
                IntNamespaceSets.Clear();
                IntStrings.Clear();
                ActivationTraitsCache.Clear();
                ASStringNodeSet.Clear();
            }

            // src: PC_PDB_2019 0x1420d9e00 (function name)
            // written after the Scaleform GFx 4.3 source
            void VMAbcFile::UnRegister()
            {
                if (!GetVM().RemoveVMAbcFileWeak(this))
                    return;

                UnregisterUserDefinedClassTraits();

                MethodInfoArray.Clear();
                AbsObjects.Clear();

                TGlobalObjectScriptSet::Iterator scan = GlobalObjects.Begin();
                for (; !scan.IsEnd(); ++scan)
                {
                    Instances::fl::GlobalObjectScript* script = *scan;
                    GetVM().UnregisterGlobalObject(*script);
                }
                GlobalObjects.Clear();

                Children.Clear();
                FunctionTraitsCache.Clear();
                VMFile::Clear();

                if (GetAppDomain().IsEmpty())
                    GetVM().RemoveAppDomain(GetAppDomain());
            }

            // src: PC_PDB_2019 0x1420b37c0 (function name)
            // @f4-second-body 0x1420b37c0
            bool VMAppDomain::IsEmpty() const
            {
                if (!ClassTraitsSet.IsEmpty())
                    return false;

                if (!ChildDomains.IsEmpty())
                    return false;

                return true;
            }

            // src: PC_PDB_2019 0x1420c6cc0 (function name, parameter name)
            // @f4-second-body 0x1420c6cc0
            bool VM::RemoveAppDomain(VMAppDomain& appDomain)
            {
                if (!LoadingAbcFile)
                    return SystemDomain->RemoveChild(appDomain);
                return false;
            }
        }
    }
}
}   // namespace f4m_1420d9e00
