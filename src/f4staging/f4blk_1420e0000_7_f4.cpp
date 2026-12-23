// src/f4staging/f4blk_1420e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1420e7660
namespace f4m_1420e7660 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_CodeExecute.cpp:2072 (VM::exec_in),
//      Src/GFx/AS3/AS3_CodeExecute.h:458 (SH2<1, Value, Value>),
//      Src/GFx/AS3/AS3_Value.h:103 (Value), :1334 (IsNull), :1364 (IsNullOrUndefined),
//      :1376 (IsObject), :1047 (GetObject), :1550 (Release), :1998 (IsXMLObject),
//      Src/GFx/AS3/AS3_ValueStack.h:27 (VSBase), :385 (Value(VSBase&)),
//      Src/GFx/AS3/AS3_Object.h:97 (Multiname), :269 (PropRef), :500 (FindPropAttr), :535 (Object),
//      Src/GFx/AS3/AS3_Object.cpp:116 (Value::AddRefInternal), :160 (Value::ReleaseWeakRef),
//      :174 (Value::ReleaseInternal), :471 (Multiname ctor), :1089 (FindObjProperty),
//      Src/GFx/AS3/AS3_VM.h:1091 (eConvertNullToObjectError), :1699 (VM::Error),
//      :2358 (GetPublicNamespace), :2723 (OpStack), :2756 (PublicNamespace),
//      Src/GFx/AS3/AS3_VM.cpp:4913 (VM::GetValueTraits), :5859 (ThrowTypeError),
//      Src/GFx/AS3/AS3_GC.h:66 (RefCountBaseGC), :578 (Release), :1375 (WeakProxy), :1432 (GASRefCountBase),
//      Src/GFx/AS3/Abc/AS3_Abc_Type.h:133 (SPtr), Abc/AS3_Abc_ConstPool.h:174 (MultinameKind),
//      Src/GFx/GFx_ASString.h:51 (ASStringNode), :279 (ASString),
//      Src/Kernel/SF_MemoryHeap.h (MemoryHeap), Src/Kernel/SF_Memory.h (Memory, NewOverrideBase)
// src: PC_PDB_2019 0x1420e7660

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef unsigned long    UInt32;
typedef unsigned short   UInt16;
typedef long             SInt32;
typedef double           Double;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_MemoryHeap.h (MemoryHeap; Free is slot 12)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void    SetLimitHandler(void* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const void* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const void* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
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

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Array.h (ArrayDH)
struct ArrayDefaultPolicy {};
template<class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH
{
    T*                  Data;
    UPInt               Size;
    SizePolicy          Policy;
    const MemoryHeap*   pHeap;
};

namespace GFx {

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:51 (ASStringNode)
struct ASStringNode
{
    const char*         pData;
    void*               pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;

    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h:279 (ASString)
class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
private:
    ASStringNode* pNode;
};

namespace AS3 {

class Object;
class Class;
class VMAppDomain;
class WeakProxy;
class GASRefCountBase;
class XMLSupport;
struct TypeInfo;
struct ThunkInfo;
class Traits;
class ASStringBuiltinManager;
typedef ASStringBuiltinManager StringManager;
namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl { class Namespace; }
}
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; class Function; }

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:102 (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VSBase;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:64 (RefCountBaseGC<Mem_Stat>)
class RefCountBaseGC : public NewOverrideBase<328>
{
    friend class Value;
    template <typename T> friend class SPtr;

    enum
    {
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_ToBeFinalized  = 0x0400000
    };
    enum States
    {
        State_InUse
    };

    class Collector;
    virtual void ForEachChild_GC(Collector* prcc, int op) const = 0;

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
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:578
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() {}

    UPInt                   pRCCRaw;
    const RefCountBaseGC*   pNext;
    const RefCountBaseGC*   pPrev;
    mutable UInt32          RefCount;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1432 (GASRefCountBase)
class GASRefCountBase : public RefCountBaseGC
{
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Type.h:133 (SPtr)
template <typename T>
class SPtr
{
public:
    typedef T ObjType;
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
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_GC.h:1375 (WeakProxy)
class WeakProxy : public NewOverrideBase<328>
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

    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }
    Value(VSBase& v);
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }

    Value& operator=(const Value& other)
    {
        Assign(other);
        return *this;
    }
    void Assign(const Value& other);
    void SetBool(bool v);

    ASStringNode* GetStringNode() const
    {
        return value.VS._1.VStr;
    }
    Object* GetObject() const
    {
        return value.VS._1.VObj;
    }
    Instances::Function& AsFunction() const
    {
        return *value.VS._1.VFunct;
    }
    InstanceTraits::Traits& GetInstanceTraits() const
    {
        return *value.VS._1.ITr;
    }
    ClassTraits::Traits& GetClassTraits() const
    {
        return *value.VS._1.CTr;
    }
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    static bool IsFunction(const KindType k) { return k == kFunction; }
    bool IsFunction() const { return IsFunction(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
    static bool IsString(const KindType k) { return k == kString; }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void AddRefString() const
    {
        value.VS._1.VStr->AddRef();
    }
    void AddRefObject() const;
    void AddRefClosure() const;
    void AddRefWeakRef() const
    {
        Bonus.pWeakProxy->AddRef();
    }
    void AddRefInternal() const;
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
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
    }
    void SetWeakRef(bool v = true)
    {
        Flags = (Flags & ~weakRefMask) | (-static_cast<SInt32>(v) & weakRefMask);
    }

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
        double  VNumber;
        VStruct VS;
    };
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};

typedef ArrayDH<Value> ScopeStackType;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Value.h:1996
bool IsXMLObject(Object* obj);
inline bool IsXMLObject(const Value& v) { return v.IsObject() && IsXMLObject(v.GetObject()); }

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_ValueStack.h:27 (VSBase)
class VSBase
{
    friend class Value;
public:
    VSBase(Value* pst)
        : pCurrent(pst - 1)
        , pStack(pst)
    {
    }
    Value& Top0() const { return *pCurrent; }
    void Release0() { --pCurrent; }
protected:
    Value*  pCurrent;
    Value*  pStack;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_ValueStack.h:385 (Value(VSBase&))
__forceinline
Value::Value(VSBase& v)
    : Flags(v.pCurrent->Flags)
    , Bonus(v.pCurrent->Bonus)
    , value(v.pCurrent->value)
{
    v.Release0();
}

class ValueStack : public VSBase
{
public:
    struct Page;
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_ConstPool.h:174 (MultinameKind)
namespace Abc {
    enum MultinameKind
    {
        MN_QName        = 0x00,
        MN_RTQName      = 0x01,
        MN_Multiname    = 0x02,
        MN_NameLate     = 0x04,
        MN_Attr         = 0x08,
        MN_Typename     = 0x10,
        MN_Invalid      = 0x20
    };
}

namespace Instances { namespace fl {

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Instance.h (fl::Namespace)
class Namespace : public GASRefCountBase
{
public:
    SPInt Kind;
};

} }

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:97 (Multiname)
class Multiname
{
public:
    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:471
    Multiname(Instances::fl::Namespace& ns, const Value& name)
        : Kind(Abc::MN_QName)
        , Obj(&ns)
    {
        SetRTNameUnsafe(name);
    }
    ~Multiname();
    bool ContainsNamespace(const Instances::fl::Namespace& ns) const;
protected:
    void SetRTNameUnsafe(const Value& nameVal);
private:
    Abc::MultinameKind      Kind;
    SPtr<GASRefCountBase>   Obj;
    Value                   Name;
};

class SlotInfo;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:269 (PropRef)
class PropRef
{
public:
    PropRef()
        : pSI(0)
        , SlotIndex(0)
    {
    }
    PropRef(const Value& _this, const SlotInfo* si, UPInt index)
        : pSI(si)
        , SlotIndex(index)
        , This(_this)
    {
    }

    operator bool() const
    {
        return IsFound();
    }
    bool IsFound() const
    {
        return !(
            This.IsUndefined() ||
            (IsAsValue() && GetAsValue() == 0) ||
            (IsAsObject() && GetAsObject() == 0)
            );
    }
    bool IsAsValue() const
    {
        return ((UPInt)pValue & ValueFlagMask) != 0;
    }
    bool IsAsObject() const
    {
        return ((UPInt)pValue & ObjectFlagMask) != 0;
    }
    Value* GetAsValue() const
    {
        return reinterpret_cast<Value*>((UPInt)pValue & ~ValueFlagMask);
    }
    Object* GetAsObject() const
    {
        return reinterpret_cast<Object*>((UPInt)pValue & ~ObjectFlagMask);
    }

private:
    enum { ValueFlagMask = 1U, ObjectFlagMask = 2U };

    union {
        const SlotInfo* pSI;
        Value*          pValue;
        Object*         pObject;
    };
    UPInt   SlotIndex;
    Value   This;
};

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:500 (FindPropAttr)
enum FindPropAttr
{
    FindGet,
    FindSet,
    FindCall
};

class VM;

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Traits.h (Traits)
class Traits : public GASRefCountBase
{
public:
    bool IsDynamic() const;
    const Class& GetClass() const;
    const Traits* GetParent() const;
};

namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}

namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        AS3::Traits& GetInstanceTraits() const;
    };

    class Function : public Traits
    {
    public:
        AS3::Traits& GetThunkTraits() const;
        AS3::Traits& GetVTableTraits() const;
    };
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:1108
void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr = FindGet);
const SlotInfo* FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& ind, Object* obj);
void FindScopeProperty(PropRef& result, VM& vm, UPInt baseSSInd, const ScopeStackType& ss, const Multiname& mn);

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.h:535 (Object)
class Object : public GASRefCountBase
{
public:
    explicit Object(Traits& t);
    virtual ~Object();

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(unsigned ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual PropRef FindDynamicSlot(const Multiname& mn);

    Traits& GetTraits() const { return *pTraits; }
    void FindProperty(PropRef& result, const Multiname& mn, FindPropAttr attr = FindGet);

private:
    Traits* pTraits;
};

class Class : public Object
{
public:
    Object& GetPrototype();
};

namespace Instances
{
    class Function : public Object
    {
    public:
        const ScopeStackType& GetStoredScopeStack() const;
    };
}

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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_CodeExecute.h:458 (SH2<1, Value, Value>)
template <int N, typename T1 = Value, typename T2 = T1>
struct SH2;

template <>
struct SH2<1, Value, Value>
{
    typedef SH2<1, Value, Value> SelfType;
    __forceinline SH2(VSBase& stack)
        : _2(stack)
        , _1(stack.Top0())
    {
    }
    Value   _2;
    Value&  _1;
private:
    SelfType& operator =(const SelfType&);
};

namespace fl
{
    // src: TypeErrorTI (AS3_VM.cpp:5861)
    extern const TypeInfo DAT_142ebdf70;
}

class VM
{
public:
    virtual ~VM();

    enum ErrorID
    {
        eConvertNullToObjectError = 1009
    };

    // src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.h:1699 (VM::Error)
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString    Message;
    };

    void exec_in();

    // library defines ThrowTypeError out of line (AS3_VM.cpp:5859); declared here, defined below.
    void ThrowTypeError(const Error& e);

    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }

    Traits& GetValueTraits(const Value& v) const;
    ClassTraits::Traits& GetClassTraitsObject() const;
    ClassTraits::Traits& GetClassTraitsBoolean() const;
    ClassTraits::Traits& GetClassTraitsSInt() const;
    ClassTraits::Traits& GetClassTraitsUInt() const;
    ClassTraits::Traits& GetClassTraitsNumber() const;
    ClassTraits::Traits& GetClassTraitsString() const;
    ClassTraits::Traits& GetClassTraitsNamespace() const;
    const ClassTraits::Function& GetClassTraitsFunction() const;
    Traits& GetITraitsVoid() const;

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
    char                pad[0x1a8 - 0x40 - sizeof(ValueStack)];
    SPtr<Instances::fl::Namespace> PublicNamespace;
};

void VM::ThrowTypeError(const Error& e)
{
    ThrowErrorInternal(e, fl::DAT_142ebdf70);
}

void VM::exec_in()
{
    SH2<1> stack(OpStack);

    if (stack._2.IsNullOrUndefined())
        return ThrowTypeError(VM::Error(eConvertNullToObjectError, *this));

    Multiname prop_name(GetPublicNamespace(), stack._1);
    if (stack._2.IsObject())
    {
        Object* obj = stack._2.GetObject();
        stack._1.SetBool(obj->HasProperty(prop_name, true));
        return;
    }
    else
    {
        PropRef prop;

        FindObjProperty(
            prop,
            *this,
            stack._2,
            prop_name
            );

        stack._1.SetBool(prop.IsFound());
    }
}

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

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_VM.cpp:4913
// @f4-second-body 0x1420ae7f0
Traits& VM::GetValueTraits(const Value& v) const
{
    switch (v.GetKind())
    {
    case Value::kUndefined:
        break;
    case Value::kBoolean:
        return GetClassTraitsBoolean().GetInstanceTraits();
    case Value::kInt:
        return GetClassTraitsSInt().GetInstanceTraits();
    case Value::kUInt:
        return GetClassTraitsUInt().GetInstanceTraits();
    case Value::kNumber:
        return GetClassTraitsNumber().GetInstanceTraits();
    case Value::kString:
        if (v.GetStringNode())
            return GetClassTraitsString().GetInstanceTraits();
        else
            return GetClassTraitsObject().GetInstanceTraits();
    case Value::kNamespace:
        return GetClassTraitsNamespace().GetInstanceTraits();
    case Value::kFunction:
    case Value::kObject:
    case Value::kClass:
    case Value::kThunkFunction:
        if (v.IsNull())
            return GetClassTraitsObject().GetInstanceTraits();
        else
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
    case Value::kMethodInd:
        break;
    }

    return GetITraitsVoid();
}

// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Object.cpp:1089
// @f4-second-body 0x14209b410
void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr)
{
    bool is_object = false;
    switch (scope.GetKind())
    {
    case Value::kUndefined:
    case Value::kBoolean:
    case Value::kInt:
    case Value::kUInt:
    case Value::kNumber:
    case Value::kString:
    case Value::kNamespace:
        break;
    case Value::kFunction:
    case Value::kObject:
    case Value::kClass:
        is_object = true;
        break;
    case Value::kThunk:
    case Value::kThunkFunction:
    case Value::kThunkClosure:
    case Value::kVTableInd:
    case Value::kVTableIndClosure:
        break;
    default:
        break;
    }

    const Traits& t = vm.GetValueTraits(scope);
    const SlotInfo* si;
    UPInt slot_index = 0;

    si = FindFixedSlot(vm, t, mn, slot_index, (is_object ? scope.GetObject() : NULL));

    if (si)
    {
        result = PropRef(scope, si, slot_index);
        return;
    }

    if (!mn.ContainsNamespace(vm.GetPublicNamespace()))
        return;

    if (is_object && t.IsDynamic())
    {
        if (attr != FindCall || !IsXMLObject(scope))
            result = scope.GetObject()->FindDynamicSlot(mn);
    }

    if (result)
        return;

    if (attr != FindSet)
    {
        {
            const Traits* cur_tr = &t;
            while (cur_tr)
            {
                Object& proto = const_cast<Class&>(cur_tr->GetClass()).GetPrototype();

                proto.FindProperty(result, mn, attr);
                if (result)
                    break;

                cur_tr = cur_tr->GetParent();
            }
        }

        if (!result && scope.IsFunction())
        {
            const Instances::Function& f = scope.AsFunction();

            FindScopeProperty(result, vm, 0, f.GetStoredScopeStack(), mn);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace f4m_1420e7660

// @f4 0x1420e7890
#pragma push_macro("SF_INLINE")
namespace f4m_1420e7890 {
// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

// Scaleform::String::InitStruct vftable
extern const void* const DAT_142eaf310[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        typedef T ValueType;

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p)
    {
        return ::new (p) T();
    }

    template <class T>
    SF_INLINE void ConstructArray(void* p, UPInt count)
    {
        UPInt i;
        T* pdata = (T*)p;
        for (i = 0; i < count; ++i, ++pdata)
            Construct<T>(pdata);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        SF_INLINE void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            this->ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                ConstructArray<T>(this->Data + oldSize, newSize - oldSize);
        }

        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class ArrayData>
    class ArrayBase
    {
    public:
        typedef typename ArrayData::ValueType ValueType;

        UPInt GetSize() const { return Data.Size; }
        const ValueType& operator[](UPInt index) const { return Data.Data[index]; }
        ValueType& operator[](UPInt index) { return Data.Data[index]; }
        ValueType& Back() { return Data.Data[Data.Size - 1]; }
        SF_INLINE void PopBack() { Data.Resize(Data.Size - 1); }
        void PushBack(const ValueType& val) { Data.PushBack(val); }
        ValueType Pop();

        ArrayData Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
    {
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (DAT_142eaf310) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = DAT_142eaf310; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt FUN_1421b8720() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr FUN_1421b8660() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
    };

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace InstanceTraits
            {
                class Traits;
            }

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                InstanceTraits::Traits& GetITraitsNumber() const;
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

            struct WeakProxy
            {
                int RefCount;
            };

            struct StrNode
            {
                void* unk00[3];
                unsigned RefCount;
            };

            struct RefCounted
            {
                enum
                {
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }

                void* unk00[4];
                unsigned RefCount;
            };

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kInstanceTraits = 8,
                    kString = 10,
                    kNamespace = 11,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15,
                    kThunkClosure = 16,
                    kVTableIndClosure = 17
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (IsRefCounted())
                        AddRef();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            WeakProxy* p = (WeakProxy*)Bonus;
                            if (--p->RefCount == 0)
                                DAT_146577eb0->Free(p);
                        }
                        else
                            ReleaseInternal();
                    }
                }

                Value() : Flags(kUndefined), Bonus(0) {}
                Value(InstanceTraits::Traits& tr) { Bonus = 0; Flags = kInstanceTraits; value.VS.VObj1 = (RefCounted*)&tr; }

                void Assign(const ASString& v);
                __declspec(noalias) void Assign(const Value& other);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void SetWith() { Flags |= 0x100; }

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        ++((WeakProxy*)Bonus)->RefCount;
                        return;
                    }
                    switch (GetKind())
                    {
                    case kString:
                        ++value.VStrS.VStr->RefCount;
                        break;
                    case kNamespace:
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        if (value.VS.VObj1)
                            value.VS.VObj1->AddRef();
                        break;
                    case kThunkClosure:
                    case kVTableIndClosure:
                        if (value.VS.VObj2)
                            value.VS.VObj2->AddRef();
                        break;
                    default:
                        break;
                    }
                }
                void ReleaseWeakRef()
                {
                    WeakProxy* p = (WeakProxy*)Bonus;
                    if (--p->RefCount == 0)
                        DAT_146577eb0->Free(p);
                }
                __declspec(noalias) void ReleaseInternal();

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        RefCounted* VObj1;
                        RefCounted* VObj2;
                    } VS;
                    struct
                    {
                        StrNode* VStr;
                    } VStrS;
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(UPInt ind) : Index(ind) {}
                UPInt Get() const { return Index; }

                UPInt Index;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    char unk00[0xc8];
                    InstanceTraits::Traits* ITraits;
                };
            }

            // stand-in: only the Number class traits are reached here
            struct VMTraitsTable
            {
                char unk00[0x1f8];
                ClassTraits::Traits* TraitsNumber;
            };

            inline InstanceTraits::Traits& VM::GetITraitsNumber() const { return reinterpret_cast<const VMTraitsTable*>(this)->TraitsNumber->GetInstanceTraits(); }

            namespace Abc
            {
                namespace Code
                {
                    enum OpCode
                    {
                        op_inclocal = 0x92
                    };
                }
            }

            class VMAbcFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                char unk00[0x28];
                VM* pVM;
            };

            namespace TR
            {
                class State;

                struct MethodContext
                {
                    char unk00[0x28];
                    VMAbcFile* pFile;
                };
            }

            class Tracer
            {
                friend class TR::State;

            private:
                void PushNewOpCode(Abc::Code::OpCode opcode);

            public:
                void* unk00[4];
                TR::MethodContext* pContext;
            };

            namespace TR
            {
                // stand-in: only the fields reached here
                class State
                {
                public:
                    void exec_inclocal(unsigned long index);

                    Tracer& GetTracer() const { return *pTracer; }
                    VMAbcFile& GetFile() const { return *GetTracer().pContext->pFile; }
                    VM& GetVM() const { return GetFile().GetVM(); }
                    void ConvertOpTo(InstanceTraits::Traits& tr) { OpStack.Back().Assign(Value(tr)); }

                    Tracer* pTracer;
                    UPInt BCP;
                    UPInt OpcodeCP;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> Registers;
                    ArrayDH<Value, 2, ArrayDefaultPolicy> OpStack;
                };

                // src: PC_PDB_2019 0x1420e7890
                void State::exec_inclocal(unsigned long index)
                {
                    GetTracer().PushNewOpCode(Abc::Code::op_inclocal);
                    Registers[index].Assign(Value(GetVM().GetITraitsNumber()));
                }
            }
        }
    }
}
}   // namespace f4m_1420e7890
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e7b90
namespace f4m_1420e7b90 {
// src: PC_PDB_2019 0x1420e7b90 (function name, parameter name)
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

    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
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

        // src: PDB 1.10.155 (class, member pNode, the constructor from a node and from another string, the destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VSBase;
            class VM;
            class VMAbcFile;
            struct TypeInfo;

            namespace Abc
            {
                struct TraitInfo;
            }

            class GASRefCountBase;
            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            namespace ClassTraits
            {
                class Traits;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
                CheckResult SetSlotValue(VM& vm, const Value& v, Object* const obj) const;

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

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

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

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first virtual slots, Release,
            // ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator); the
            // collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Decrement() const { --RefCount; }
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
                    };
                }
            }

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, GetSlotInfo, GetSlotValueUnsafe); the rest are gaps
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const { return Slots::GetSlotInfo(ind); }

                CheckResult GetSlotValueUnsafe(Value& value, AbsoluteIndex ind, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).GetSlotValueUnsafe(value, obj);
                }

                CheckResult SetSlotValue(AbsoluteIndex ind, const Value& v, Object* const obj = 0) const
                {
                    return GetSlotInfo(ind).SetSlotValue(GetVM(), v, obj);
                }

                VM& GetVM() const { return *pVM; }

                unsigned char unknown060[0x28];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra union, the kind enumerators and helpers)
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

                enum PickType
                {
                    PickValue
                };

                // the top value of the stack, taken off it
                Value(VSBase& stack);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType k = GetKind();
                    return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
                }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

                Object* GetObject() const { return value.VS._1.VObj; }

            private:
                // src: PDB 1.10.155 (class, base, members RefCount and pObject): the proxy a weak value holds
                class WeakProxy : public NewOverrideBase<328>
                {
                public:
                    void Release() const
                    {
                        if (--RefCount == 0)
                            delete this;
                    }

                    mutable int RefCount;
                    GASRefCountBase* pObject;
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    Instances::fl::Namespace* VNs;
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

                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

                void ReleaseInternal();

                void ReleaseWeakRef()
                {
                    Bonus.pWeakProxy->Release();

                    Bonus.pWeakProxy = 0;
                    value.VS._1.VObj = 0;
                    value.VS._2.VObj = 0;

                    SetWeakRef(false);
                    SetKind(kUndefined);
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

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };


            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Back)
            class VSBase
            {
                friend class Value;

            public:
                Value& Back() const { return *pCurrent; }
                void Release0() { --pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // the top value of the stack moves into the new value, and the stack drops it (the library defines it in its
            // header after the stack class, forced inline)
            __forceinline Value::Value(VSBase& stack)
                : Flags(stack.pCurrent->Flags)
                , Bonus(stack.pCurrent->Bonus)
                , value(stack.pCurrent->value)
            {
                stack.Release0();
            }

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members OpStack, HandleException, the ErrorID enumeration and its enumerators,
            // the nested class Error with ID, Message and its constructor, IsException, ThrowTypeError,
            // ThrowErrorInternal, exec_initabsslot); the members between are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }

                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

                void exec_initabsslot(unsigned __int64 slot_ind);

                unsigned char unknown000[0x28];
                int InInitializer;
                unsigned char unknown02c[0x14];
                ValueStack OpStack;
                unsigned char unknown060[0x48];
                bool HandleException;
                unsigned char unknown0a9[0x237];

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

            // src: PDB 1.10.155 (class, members VMRef and OpStack, CheckObject; the stack reader of the opcodes)
            class StackReader
            {
            public:
                StackReader(VM& vm)
                    : VMRef(vm)
                    , OpStack(vm.OpStack)
                {
                }

                // a null or undefined object throws a type error
                void CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                        GetVM().ThrowTypeError(VM::Error(
                            v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError,
                            GetVM()));
                }

            VM& GetVM() const { return VMRef; }
            protected:
                VM& VMRef;
                ValueStack& OpStack;
                Value& Back() const { return OpStack.Back(); }
            };

            // src: PDB 1.10.155 (struct, base, member ArgValue; the value is taken off the stack, not checked)
            struct ReadValue : public StackReader
            {
                ReadValue(VM& vm)
                    : StackReader(vm)
                    , ArgValue(OpStack)
                {
                }

                Value ArgValue;
            };

            // src: PDB 1.10.155 (struct, base, member ArgObject; the object under the value is taken off the stack and
            // checked)
            struct ReadValueObject : public ReadValue
            {
                ReadValueObject(VM& vm)
                    : ReadValue(vm)
                    , ArgObject(OpStack)
                {
                    CheckObject(ArgObject);
                }

                ~ReadValueObject();

                const Value ArgObject;
            };

            // src: PC_PDB_2019 0x1420e7b90 (function name, parameter name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_initabsslot(unsigned __int64 slot_ind)
            {
                ReadValueObject args(*this);

                if (IsException())
                    return;

                Object& holder = *args.ArgObject.GetObject();

                ++InInitializer;
                holder.GetTraits().SetSlotValue(AbsoluteIndex(slot_ind - 1), args.ArgValue, &holder).DoNotCheck();
                --InInitializer;
            }
        }
    }
}
}   // namespace f4m_1420e7b90

// @f4 0x1420e7d20
#pragma push_macro("SF_INLINE")
namespace f4m_1420e7d20 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            struct TypeInfo;
        }
    }
}

// AS3 error class TypeInfos the symbol map leaves unnamed (TypeError, ReferenceError)
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdf70;
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebdb48;

// Scaleform's SF_INLINE (Kernel/SF_Types.h) is __forceinline under MSVC
#define SF_INLINE __forceinline

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{

    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pNextAlloc;
            unsigned int RefCount;
            unsigned int HashFlags;
            unsigned int Size;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Value;
            class VMFile;
            class VM;

            namespace Abc
            {
                class Multiname
                {
                public:
                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    unsigned Kind;
                };
            }

            // stand-in: the interpreter's operand stack keeps a pointer to its top value
            class ValueStack
            {
            public:
                Value& Top0() const { return *pCurrent; }

                Value* pCurrent;
            };

            class XMLSupport
            {
            public:
                bool IsEnabled() const { return Enabled; }

                char unk00[0x28];
                bool Enabled;
            };

            class VMFile
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00[5];
                VM* pVM;
            };

            class Traits
            {
            public:
                bool IsDynamic() const { return (((unsigned __int64)Flags >> 1) & 1) != 0; }
                // Traits flag bit 5 clear (the bit is not otherwise named here)
                bool IsFlag5Clear() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_XMLList = 14 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            class Multiname;

            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            // stand-in: only the DeleteProperty slot is reached here
            class Object
            {
            public:
                virtual void vf00();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void vf20();
                virtual void vf28();
                virtual void vf30();
                virtual void vf38();
                virtual CheckResult DeleteProperty(const Multiname& prop_name);

                Traits& GetTraits() const { return *pTraits; }

                void* unk08[4];
                Traits* pTraits;
            };

            struct WeakProxy
            {
                int RefCount;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kNumber = 4,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                // object-kind test written as a switch (the XML path compiles it to add eax,-0xc)
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsPrimitive() const { return GetKind() <= kNumber || IsString(); }
                bool IsNull() const { return (IsObject() || IsString()) && value.VPtr == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                Object* GetObject() const { return (Object*)value.VPtr; }
                void SetBool(bool v);
                enum PopPickType
                {
                    PopPick
                };
                // takes the stack top over without an AddRef and pops it
                Value(ValueStack& s, PopPickType) : Flags(s.Top0().Flags), Bonus(s.Top0().Bonus), value(s.Top0().value)
                {
                    --s.pCurrent;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                ~Value()
                {
                    if (IsRefCounted())
                        Release();
                }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = (WeakProxy*)Bonus;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }

            private:
                void ReleaseInternal();

            public:

                unsigned Flags;
                void* Bonus;
                union
                {
                    void* VPtr;
                    unsigned __int64 VU64[2];
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            class Multiname
            {
            public:
                Multiname(VMFile& file, const Abc::Multiname& mn);
                ~Multiname();

                const Value& GetName() const { return Name; }

                int Kind;
                void* Obj;
                Value Name;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eConvertNullToObjectError = 1009,
                    eConvertUndefinedToObjectError = 1010,
                    eNotImplementedError = 1001
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
                void exec_initproperty(VMFile& file, const Abc::Multiname& mn);
                bool IsException() const { return HandleException; }
                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }
                void ThrowReferenceError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdb48); }

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);

            public:
                void* unk00[5];
                // raised while initproperty may write const slots
                int InInitializer;
                void* unk30;
                XMLSupport* XMLSupport_;
                ValueStack OpStack;
                void* unk48[12];
                bool HandleException;
            };

            struct StackReader
            {
                StackReader(VM& vm) : VMRef(vm), OpStack(vm.OpStack) {}

                VM& GetVM() const { return VMRef; }
                bool CheckObject(const Value& v) const
                {
                    if (v.IsNullOrUndefined())
                    {
                        GetVM().ThrowTypeError(VM::Error(v.IsNull() ? VM::eConvertNullToObjectError : VM::eConvertUndefinedToObjectError, GetVM()));
                        return false;
                    }
                    return true;
                }

            protected:
                void Read(Multiname& obj);

            public:
                VM& VMRef;
                ValueStack& OpStack;
            };

            CheckResult SetProperty(VM& vm, const Value& _this, const Multiname& prop_name, const Value& value);

            struct ReadValueMn : public StackReader
            {
                ReadValueMn(VMFile& file, const Abc::Multiname& mn)
                    : StackReader(file.GetVM()), ArgValue(OpStack, Value::PopPick), ArgMN(file, mn)
                {
                    Read(ArgMN);
                }

                Value ArgValue;
                Multiname ArgMN;
            };

            struct ReadValueMnObject : public ReadValueMn
            {
                ReadValueMnObject(VMFile& file, const Abc::Multiname& mn)
                    : ReadValueMn(file, mn), ArgObject(OpStack, Value::PopPick)
                {
                    CheckObject(ArgObject);
                }

                Value ArgObject;
            };

            // src: PC_PDB_2019 0x1420e7d20
            void VM::exec_initproperty(VMFile& file, const Abc::Multiname& mn)
            {
                ReadValueMnObject args(file, mn);
                if (IsException())
                    return;

                ++InInitializer;
                SetProperty(*this, args.ArgObject, args.ArgMN, args.ArgValue);
                --InInitializer;
            }
        }
    }
}
}   // namespace f4m_1420e7d20
#pragma pop_macro("SF_INLINE")

// @f4 0x1420e7f00
namespace f4m_1420e7f00 {
// src: PC_PDB_2019 0x1420e7f00 (function name)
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

    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 pos) { return Data[pos]; }
        const T& operator[](unsigned __int64 pos) const { return Data[pos]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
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

        // src: PDB 1.10.155 (class, member pNode, the constructor from a node and from another string, the destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

        private:
            ASStringNode* pNode;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VSBase;
            class VM;
            class VMAbcFile;
            struct TypeInfo;

            namespace Abc
            {
                struct TraitInfo;
            }

            class GASRefCountBase;
            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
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
                    class String;
                    class Object;
                    class Namespace;
                }
            }

            namespace InstanceTraits
            {
                class Traits;
                class Thunk;
                class VTableInd;
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetSlotValueUnsafe)
            class SlotInfo
            {
            public:
                CheckResult GetSlotValueUnsafe(Value&, Object*) const;
                CheckResult SetSlotValue(VM&, const Value&, Object* const) const;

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

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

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

            template <int Id>
            class RefCountCollector;

            // src: PDB 1.10.155 (class template, base, member RefCount, the first virtual slots, Release,
            // ReleaseInternal); the reference count is the low 22 bits (a literal, the PDB lacks the enumerator); the
            // collector links before it are one gap
            template <int Id>
            class RefCountBaseGC : public NewOverrideBase<Id>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void Release() const;

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                unsigned int Decrement() const { return (--RefCount) & 0x3fffffu; }
                void ReleaseInternal() const;

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PC_PDB_2019 0x1420c5aa0 (function name; kept copy)
            // the library defines it after the class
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

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Class;

            // src: PDB 1.10.155 (class, bases GASRefCountBase and Slots, the virtual slots, pVM, pConstructor, pParent,
            // GetConstructor, GetClass, GetParent, HasConstructorSetup); the rest are gaps
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(int format) const = 0;
                virtual unsigned int GetFixedMemSize() const;
                virtual void* GetFilePtr() const;
                virtual void SetupSlotValues(Object& obj) const;
                virtual void* GetGlobalObjectScript() const;
                virtual void InitOnDemand() const;

                bool HasConstructorSetup() const { return pConstructor.GetPtr() != 0; }
                const Class& GetConstructor() const;
                Class& GetConstructor();
                const Traits* GetParent() const { return pParent.GetPtr(); }
                const Class& GetClass() const { return GetConstructor(); }
                Class& GetClass() { return GetConstructor(); }

                unsigned char unknown058[0x28];
                VM* pVM;
                SPtr<Class> pConstructor;
                SPtr<const Traits> pParent;
                unsigned char unknown098[0x30];
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (classes, base)
                class Traits : public AS3::Traits
                {
                };

                class CTraits : public Traits
                {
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

                // src: PDB 1.10.155 (class, base, members ThunkTraits, ThunkFunctionTraits, MethodIndTraits and
                // VTableTraits, the accessors)
                class Function : public Traits
                {
                public:
                    InstanceTraits::Thunk& GetThunkTraits() const { return *ThunkTraits.GetPtr(); }
                    InstanceTraits::VTableInd& GetVTableTraits() const { return *VTableTraits.GetPtr(); }

                private:
                    SPtr<InstanceTraits::Thunk> ThunkTraits;
                    SPtr<InstanceTraits::ThunkFunction> ThunkFunctionTraits;
                    SPtr<InstanceTraits::MethodInd> MethodIndTraits;
                    SPtr<InstanceTraits::VTableInd> VTableTraits;
                };

                // src: PDB 1.10.155 (classes, base)
                class ClassClass : public Traits
                {
                };

                namespace fl
                {
                    class Object : public Traits
                    {
                    };

                    class Namespace : public Traits
                    {
                    };

                    class String : public Traits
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
                }
            }

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetClass); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }
                const Class& GetClass() const;
                Class& GetClass();

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PDB 1.10.155 (class, base, GetPrototype, GetClassTraits); the rest are gaps
            class Class : public Object
            {
            public:
                Object& GetPrototype();
                const ClassTraits::Traits& GetClassTraits() const;
                ClassTraits::Traits& GetClassTraits();
            };

            // the constructor class of an object is the one its traits make
            inline const Class& Object::GetClass() const
            {
                return GetTraits().GetConstructor();
            }

            inline Class& Object::GetClass()
            {
                return GetTraits().GetConstructor();
            }

            // the class traits of a class object are its own traits
            inline const ClassTraits::Traits& Class::GetClassTraits() const
            {
                return static_cast<const ClassTraits::Traits&>(GetTraits());
            }

            inline ClassTraits::Traits& Class::GetClassTraits()
            {
                return static_cast<ClassTraits::Traits&>(GetTraits());
            }


            // the constructor class of the traits is made on demand
            const Class& Traits::GetConstructor() const
            {
                if (!pConstructor.GetPtr())
                    InitOnDemand();

                return *pConstructor;
            }

            Class& Traits::GetConstructor()
            {
                if (!pConstructor.GetPtr())
                    InitOnDemand();

                return *pConstructor;
            }

            // src: PDB 1.10.155 (class, member pWeakProxy of the extra union, the kind enumerators and helpers)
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

                enum PickType
                {
                    PickValue
                };

                // the top value of the stack, taken off it
                Value(VSBase& stack);

                ~Value() { Release(); }

                // the kind lives in the low five flag bits (a literal, the PDB lacks the mask enumerator)
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

                static bool IsString(const KindType k) { return k == kString; }
                static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }

                // a null object or string value
                bool IsNull() const
                {
                    const KindType valueKind = GetKind();
                    return (IsObject(valueKind) || IsString(valueKind)) && value.VS._1.VObj == 0;
                }
                static bool IsClass(const KindType k) { return k == kClass; }
                static bool IsFunction(const KindType k) { return k == kFunction; }
                bool IsClass() const { return IsClass(GetKind()); }
                bool IsFunction() const { return IsFunction(GetKind()); }
                void SetBool(bool v);
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                Object* GetObjectA() const { return value.VS._1.VObj; }
                ASStringNode* GetStringNode() const { return value.VS._1.VStr; }
                InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.VITraits; }
                ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.VCTraits; }
                const Class& AsClass() const { return *value.VS._1.VClass; }
                Class& AsClass() { return *value.VS._1.VClass; }

            private:
                // src: PDB 1.10.155 (class, base, members RefCount and pObject): the proxy a weak value holds
                class WeakProxy : public NewOverrideBase<328>
                {
                public:
                    void Release() const
                    {
                        if (--RefCount == 0)
                            delete this;
                    }

                    mutable int RefCount;
                    GASRefCountBase* pObject;
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                    Class* VClass;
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

                    double VNumber;
                    VStruct VS;
                };


                void SetKind(KindType v) { Flags = (Flags & ~0x1f) | static_cast<unsigned long>(v); }
                void SetWeakRef(bool v) { Flags = (Flags & ~0x200) | (-static_cast<long>(v) & 0x200); }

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

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };


            extern const TypeInfo DAT_142ebdf70;   // fl::TypeErrorTI (src: PDB 1.10.155)

            // src: PDB 1.10.155 (class, members pCurrent and pStack, Back)
            class VSBase
            {
                friend class Value;

            public:
                Value& Back() const { return *pCurrent; }
                void Release0() { --pCurrent; }

            protected:
                Value* pCurrent;
                Value* pStack;
            };

            // the top value of the stack moves into the new value, and the stack drops it
            __forceinline Value::Value(VSBase& stack)
                : Flags(stack.pCurrent->Flags)
                , Bonus(stack.pCurrent->Bonus)
                , value(stack.pCurrent->value)
            {
                stack.Release0();
            }

            // src: PDB 1.10.155 (class, base); the members after the base are one gap
            class ValueStack : public VSBase
            {
                unsigned char unknown010[0x10];
            };

            // src: PDB 1.10.155 (class, members OpStack, HandleException and the class traits of the primitive types, the
            // ErrorID enumeration and its enumerators, the nested class Error with ID, Message and its constructor,
            // IsException, ThrowTypeError, ThrowErrorInternal, GetClassTraits, GetValueTraits, the traits getters,
            // exec_instanceof); the members between are gaps
            class VM
            {
            public:
                enum ErrorID
                {
                    eCantUseInstanceofOnNonObjectError = 1040
                };

                class Error
                {
                public:
                    Error(VM::ErrorID id, VM& vm);

                private:
                    VM::ErrorID ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }

                void ThrowTypeError(const Error& e) { ThrowErrorInternal(e, DAT_142ebdf70); }

                const ClassTraits::Traits& GetClassTraits(const Value& v) const;
                Traits& GetValueTraits(const Value& v) const;

                ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject.GetPtr(); }
                const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.GetPtr(); }
                const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean.GetPtr(); }
                const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber.GetPtr(); }
                const ClassTraits::fl::int_& GetClassTraitsSInt() const { return *TraitsInt.GetPtr(); }
                const ClassTraits::fl::uint& GetClassTraitsUInt() const { return *TraitsUint.GetPtr(); }
                const ClassTraits::fl::String& GetClassTraitsString() const { return *TraitsString.GetPtr(); }

                InstanceTraits::Traits& GetITraitsBoolean() const;
                InstanceTraits::Traits& GetITraitsNumber() const;
                InstanceTraits::Traits& GetITraitsSInt() const;
                InstanceTraits::Traits& GetITraitsUInt() const;
                InstanceTraits::Traits& GetITraitsNull() const { return *TraitsNull.GetPtr(); }
                InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid.GetPtr(); }

                void exec_instanceof();

                unsigned char unknown000[0x28];
                int InInitializer;
                unsigned char unknown02c[0x14];
                ValueStack OpStack;
                unsigned char unknown060[0x48];
                bool HandleException;
                unsigned char unknown0a9[0x1d0 - 0xa9];
                SPtr<ClassTraits::ClassClass> TraitsClassClass;
                SPtr<ClassTraits::fl::Object> TraitsObject;
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
                SPtr<ClassTraits::Function> TraitsFunction;
                SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
                SPtr<ClassTraits::fl::Number> TraitsNumber;
                SPtr<ClassTraits::fl::int_> TraitsInt;
                SPtr<ClassTraits::fl::uint> TraitsUint;
                SPtr<ClassTraits::fl::String> TraitsString;
                unsigned char unknown218[0x50];
                SPtr<InstanceTraits::Traits> TraitsNull;
                SPtr<InstanceTraits::Traits> TraitsVoid;

            private:
                void ThrowErrorInternal(const Error& e, const TypeInfo& ti);
            };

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

            // src: PC_PDB_2019 0x1420c6b30 (function name)
            // @f4-second-body 0x1420c6b30
            // The weak reference let go: the proxy's count drops and the value becomes undefined
            // written after the Scaleform GFx 4.3 source
            void Value::ReleaseWeakRef()
            {
                Bonus.pWeakProxy->Release();

                Bonus.pWeakProxy = 0;
                value.VS._1.VObj = 0;
                value.VS._2.VObj = 0;

                SetWeakRef(false);
                SetKind(kUndefined);
            }

            // The instance traits of the Boolean class
            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420a70c0
            // written after the Scaleform GFx 4.3 source
            InstanceTraits::Traits& VM::GetITraitsBoolean() const
            {
                return GetClassTraitsBoolean().GetInstanceTraits();
            }

            // The instance traits of the Number class
            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420a7120
            // written after the Scaleform GFx 4.3 source
            InstanceTraits::Traits& VM::GetITraitsNumber() const
            {
                return GetClassTraitsNumber().GetInstanceTraits();
            }

            // The instance traits of the SInt class
            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420a7140
            // written after the Scaleform GFx 4.3 source
            InstanceTraits::Traits& VM::GetITraitsSInt() const
            {
                return GetClassTraitsSInt().GetInstanceTraits();
            }

            // The instance traits of the UInt class
            // src: PDB 1.10.155 (function name)
            // @f4-second-body 0x1420a7160
            // written after the Scaleform GFx 4.3 source
            InstanceTraits::Traits& VM::GetITraitsUInt() const
            {
                return GetClassTraitsUInt().GetInstanceTraits();
            }

            // The traits that describe a value: the instance traits of its primitive class, those of the object class
            // for a null reference, the object's own traits, or the traits a traits value stands for
            // src: PC_PDB_2019 0x1420ae7f0 (function name, parameter name)
            // @f4-second-body 0x1420ae7f0
            // written after the Scaleform GFx 4.3 source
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
                        return TraitsString->GetInstanceTraits();

                    return TraitsObject->GetInstanceTraits();
                case Value::kNamespace:
                    return TraitsNamespace->GetInstanceTraits();
                case Value::kObject:
                case Value::kClass:
                case Value::kFunction:
                case Value::kThunkFunction:
                    if (v.IsNull())
                        return TraitsObject->GetInstanceTraits();

                    return v.GetObjectA()->GetTraits();
                case Value::kThunk:
                case Value::kThunkClosure:
                    return TraitsFunction->GetThunkTraits();
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return TraitsFunction->GetVTableTraits();
                case Value::kInstanceTraits:
                    return v.GetInstanceTraits();
                case Value::kClassTraits:
                    return v.GetClassTraits();
                default:
                    break;
                }

                return GetITraitsVoid();
            }

            // The traits of the class a value belongs to: the class traits of its primitive type, of the class itself or
            // of the object's class; a null reference counts as the object class
            // src: PC_PDB_2019 0x1420a3550 (function name, parameter name)
            // @f4-second-body 0x1420a3550
            // written after the Scaleform GFx 4.3 source
            const ClassTraits::Traits& VM::GetClassTraits(const Value& v) const
            {
                const Value::KindType kind = v.GetKind();

                switch (kind)
                {
                case Value::kBoolean:
                    return GetClassTraitsBoolean();
                case Value::kInt:
                    return GetClassTraitsSInt();
                case Value::kUInt:
                    return GetClassTraitsUInt();
                case Value::kNumber:
                    return GetClassTraitsNumber();
                case Value::kString:
                    if (v.GetStringNode())
                        return GetClassTraitsString();
                    else
                        return GetClassTraitsObject();
                case Value::kClass:
                    return v.AsClass().GetClassTraits();
                case Value::kNamespace:
                    return GetClassTraitsNamespace();
                case Value::kThunk:
                case Value::kThunkFunction:
                case Value::kFunction:
                case Value::kThunkClosure:
                case Value::kVTableInd:
                case Value::kVTableIndClosure:
                    return *TraitsFunction;
                case Value::kClassTraits:
                    return v.GetClassTraits();
                default:
                    break;
                }

                if (v.GetObjectA())
                    return v.GetObjectA()->GetClass().GetClassTraits();
                else
                    return GetClassTraitsObject();
            }

            // src: PC_PDB_2019 0x1420e7f00 (function name)
            // written after the Scaleform GFx 4.3 source
            void VM::exec_instanceof()
            {
                Value type(OpStack);

                if (type.IsFunction() || type.IsClass())
                {
                    Value& subject = OpStack.Back();

                    if (subject.IsNullOrUndefined())
                        return subject.SetBool(false);

                    const Traits* current = &GetClassTraits(subject);
                    const Traits& target = GetValueTraits(type);

                    if (type.IsClass())
                    {
                        while (current)
                        {
                            if (current == &target)
                                return subject.SetBool(true);

                            current = current->GetParent();
                        }
                    }
                    else
                    {
                        const Class& targetClass = target.GetClass();

                        while (current)
                        {
                            const Object& chainProto = const_cast<Traits*>(current)->GetClass().GetPrototype();

                            if (&chainProto == &targetClass)
                                return subject.SetBool(true);

                            current = current->GetParent();
                        }
                    }

                    subject.SetBool(false);
                }
                else
                    ThrowTypeError(VM::Error(VM::eCantUseInstanceofOnNonObjectError, *this));
            }
        }
    }
}
}   // namespace f4m_1420e7f00
