// src/f4staging/f4blk_142080000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>

// @f4 0x14208e310
namespace f4m_14208e310 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_XMLSupport.cpp:774, XMLSupportImpl::DescribeType

namespace Scaleform {

typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UPInt;
typedef __int64             SPInt;

// src: Kernel/SF_RefCount.h:304
enum PickType { PickValue };

template <typename T>
class Pickable
{
public:
    Pickable() : pV(NULL) { }
    explicit Pickable(T* p) : pV(p) { }
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) { }
    Pickable& operator = (const Pickable& other)
    {
        pV = other.pV;
        return *this;
    }
    T* GetPtr() const { return pV; }
    T* operator -> () const { return pV; }
    T& operator * () const { return *pV; }
private:
    T* pV;
};

} // namespace Scaleform

namespace Scaleform { namespace GFx {

class ASStringManager;

// src: GFx/GFx_ASString.h:368 (ASStringNode fields and refcount)
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union
    {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
    unsigned            Size;
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

// src: Kernel/SF_Std.h:137
inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

// src: GFx/GFx_ASString.h:330 (copy constructor :116)
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) { }
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) { }
    ASStringNode* pNode;
};

class ASString;

// src: GFx/GFx_ASString.h:350
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode)
        : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    // src: GFx/GFx_ASString.h:140 (release SF_ASSERT is ((void)0), SF_Types.h:604)
    ASConstString(const ASConstString& other)
        : ASStringNodeHolder(other)
    {
    }
    ASStringNode* GetNode() const { return pNode; }
};

// src: GFx/GFx_ASString.h:380
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode)
        : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    explicit ASString(const ASConstString& src)
        : ASConstString(src)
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

inline
ASConstString::ASConstString(const ASString& other)
    : ASStringNodeHolder(other.GetNode())
{
}

// src: GFx/GFx_ASString.h:668
class ASStringManager
{
public:
    // src: GFx/GFx_ASString.h:797
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
};

// src: GFx/GFx_ASString.h:884
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
    const char**        pStaticStrings;
public:
    const ASStringNodeHolder& GetBuiltinNodeHolder(Builtin_Type btype) const { return Builtins[btype]; }
    const ASString& GetBuiltin(Builtin_Type btype) const { return (const ASString&)GetBuiltinNodeHolder(btype); }
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
};

}} // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

// src: GFx/AS3/AS3_StringManager.h:53 (game build includes gamePadAnalogChange)
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
    AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
    AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};

// src: GFx/AS3/AS3_StringManager.h:157
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};

class VM;
class Value;
class Object;
class Traits;
class Class;

// src: GFx/GFx_PlayerStats.h:63, GFx/GFx_Stats.h:42 (StatMV_VM = 5 << 6 + 8)
enum { Mem_Stat = 328 };

template <int Stat> class RefCountCollector;

// src: GFx/AS3/AS3_GC.h:72
template <int Stat>
class RefCountBaseGC
{
    friend class RefCountCollector<Stat>;
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
    enum
    {
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_ToBeFinalized  = 0x400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_NewBorn   = 0x00
    };
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    union
    {
        mutable Collector* _pRCC;
        mutable UPInt      pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32 RefCount;
    void Increment() const { ++RefCount; }
    unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC();
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    void Release() const;
    void ReleaseInternal() const;
};

// src: GFx/AS3/AS3_GC.h:578
template <int Stat>
inline void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}

typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;

// src: GFx/AS3/AS3_GC.h:590
class GASRefCountBase : public GASRefCountBaseType
{
};

// src: GFx/AS3/Abc/AS3_Abc_Type.h:134
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    SPtr(ObjType* v = NULL)
        : pObject(v)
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
    SelfType& operator = (Pickable<ObjType> v)
    {
        return Pick(v);
    }
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    ObjType* operator -> () const { return pObject; }
    ObjType& operator * () const { return *pObject; }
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
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};

class Object : public GASRefCountBase
{
public:
    Traits& GetTraits() const { return *pTraits; }
private:
    SPtr<Traits> pTraits;
};

namespace Instances { namespace fl {

// src: GFx/AS3/AS3_VM.h:1413 (Instances::fl::Namespace)
class Namespace : public GASRefCountBase
{
};

// src: GFx/AS3/Obj/AS3_Obj_XML.h:132
class XML : public Object
{
};

// src: GFx/AS3/Obj/AS3_Obj_XML.h:757
class XMLElement : public XML
{
public:
    void AddAttr(Namespace& ns, const ASString& n, const ASString& v);
};

class QName;
class XMLList;

}} // namespace Instances::fl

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
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch
};

// src: GFx/AS3/AS3_Traits.h:333 (offsets Flags +0x70, pParent +0x90 per disassembly)
class Traits : public GASRefCountBase
{
public:
    virtual ~Traits();
    virtual bool IsGlobal() const;
    enum QNameFormat { qnfWithColons, qnfWithDot };
    virtual ASString GetName() const = 0;
    virtual ASString GetQualifiedName(QNameFormat f = qnfWithColons) const = 0;
public:
    const Traits* GetParent() const { return pParent; }
    bool IsDynamic() const { return (Flags & 0x2) != 0; }
    bool IsFinal() const { return (Flags & 0x40) != 0; }
    bool IsClassTraits() const { return (Flags & 0x20) != 0; }
private:
    UPInt FixedValueSlotNumber;
    char pad[0x6c - (sizeof(GASRefCountBase) + sizeof(UPInt))];
    unsigned MemSize;
    mutable SPInt Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
};

namespace InstanceTraits {
// src: GFx/AS3/AS3_Traits.h:820
class Traits : public AS3::Traits
{
public:
    virtual void MakeObject(Value& result, Traits& t);
};
namespace fl {
// src: GFx/AS3/Obj/AS3_Obj_XML.h:540
class XML : public InstanceTraits::Traits
{
public:
    Pickable<Instances::fl::XMLElement> MakeInstanceElement(Traits& t, Instances::fl::Namespace& ns, const ASString& n, Instances::fl::XML* p = NULL);
};
} // namespace fl
} // namespace InstanceTraits

namespace ClassTraits {
// src: GFx/AS3/AS3_Traits.h:700
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }
private:
    char padCT[0xc8 - sizeof(AS3::Traits)];
    SPtr<InstanceTraits::Traits> ITraits;
};
class ClassClass : public Traits
{
};
class Function : public Traits
{
public:
    InstanceTraits::Traits& GetThunkTraits() const { return *ThunkTraits; }
    InstanceTraits::Traits& GetVTableTraits() const { return *VTableTraits; }
private:
    SPtr<InstanceTraits::Traits> ThunkTraits;
    char padFn[0x10];
    SPtr<InstanceTraits::Traits> VTableTraits;
};
namespace fl {
class Object : public Traits {};
class Namespace : public Traits {};
class Boolean : public Traits {};
class Number : public Traits {};
class SInt : public Traits {};
class UInt : public Traits {};
class String : public Traits {};
class XML;
class XMLList;
} // namespace fl
} // namespace ClassTraits

// src: GFx/AS3/AS3_Value.h:256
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
        kVTableIndClosure,
    };
    enum { kindMask = 0x1F };
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    static bool IsClass(const KindType k) { return k == kClass; }
    bool IsClass() const { return IsClass(GetKind()); }
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    // src: GFx/AS3/AS3_Value.h:1334
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == NULL;
    }
    // src: GFx/AS3/AS3_Value.h:1370
    bool IsNullOrUndefined() const { return IsUndefined(GetKind()) || IsNull(); }
    ASStringNode* GetStringNode() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
    InstanceTraits::Traits& GetInstanceTraits() const { return *value.VS._1.ITr; }
    ClassTraits::Traits& GetClassTraits() const { return *value.VS._1.CTr; }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) { }
        void* pWeakProxy;
    };
    union V1U
    {
        Object* VObj;
        ASStringNode* VStr;
        const Traits* pTraits;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        void* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
        double VNumber;
        VStruct VS;
    };
    UInt32 Flags;
    Extra Bonus;
    VU value;
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) { }
private:
    bool Result;
};

// src: GFx/AS3/AS3_VM.h:1035 (offsets StringManagerRef +0x10, PublicNamespace +0x1a8, TraitsClassClass +0x1d0)
class VM
{
public:
    virtual ~VM();
    Traits& GetValueTraits(const Value& v) const;
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
    const ClassTraits::ClassClass& GetClassTraitsClassClass() const
    {
        return *TraitsClassClass;
    }
    ClassTraits::fl::Object& GetClassTraitsObject() const { return *TraitsObject; }
    const ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace; }
    const ClassTraits::Function& GetClassTraitsFunction() const { return *TraitsFunction; }
    const ClassTraits::fl::Boolean& GetClassTraitsBoolean() const { return *TraitsBoolean; }
    const ClassTraits::fl::Number& GetClassTraitsNumber() const { return *TraitsNumber; }
    const ClassTraits::fl::SInt& GetClassTraitsSInt() const { return *TraitsInt; }
    const ClassTraits::fl::UInt& GetClassTraitsUInt() const { return *TraitsUint; }
    const ClassTraits::fl::String& GetClassTraitsString() const { return *TraitsString; }
    InstanceTraits::Traits& GetITraitsVoid() const { return *TraitsVoid; }
private:
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    char pad[0x1a8 - 0x18];
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::SInt> TraitsInt;
    SPtr<ClassTraits::fl::UInt> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    char pad2[0x270 - 0x218];
    SPtr<InstanceTraits::Traits> TraitsVoid;
};

// src: GFx/AS3/AS3_VM.h:887
class XMLSupport : public GASRefCountBase
{
public:
    virtual ~XMLSupport();
    virtual void ForEachChild_GC(RefCountCollector<Mem_Stat>* prcc, RefCountBaseGC<Mem_Stat>::GcOp op) const;
    virtual CheckResult EqualsXML(bool& result, Instances::fl::XML& l, Instances::fl::XML& r) const;
    virtual CheckResult EqualsXML(bool& stop, bool& result, Instances::fl::XML& l, const Value& r) const;
    virtual CheckResult EqualsXMLList(bool& result, Instances::fl::XMLList& l, const Value& v) const;
    virtual CheckResult EqualsQName(bool& result, Instances::fl::QName& l, Instances::fl::QName& r) const;
    virtual bool Add(Value& result, Object& l, Object& r) const;
    virtual CheckResult ToXMLString(VM& vm, Value& v) const;
    virtual void DescribeType(VM& vm, SPtr<Instances::fl::XML>& result, const Value& value) const;
    virtual const ClassTraits::Traits* GetClassTraitsXML() const;
    virtual InstanceTraits::Traits* GetITraitsXML() const;
    virtual const ClassTraits::Traits* GetClassTraitsXMLList() const;
    virtual InstanceTraits::Traits* GetITraitsXMLList() const;
private:
    bool Enabled;
};

// src: GFx/AS3/AS3_XMLSupport.cpp:30
class XMLSupportImpl : public XMLSupport
{
    friend class VM;
    typedef XMLSupport Parent;

protected:
    XMLSupportImpl(VM& vm);

public:
    virtual ~XMLSupportImpl();
    virtual void ForEachChild_GC(RefCountCollector<Mem_Stat>* prcc, RefCountBaseGC<Mem_Stat>::GcOp op) const;
    virtual CheckResult EqualsXML(bool& result, Instances::fl::XML& l, Instances::fl::XML& r) const;
    virtual CheckResult EqualsXML(bool& stop, bool& result, Instances::fl::XML& l, const Value& r) const;
    virtual CheckResult EqualsXMLList(bool& result, Instances::fl::XMLList& l, const Value& v) const;
    virtual CheckResult EqualsQName(bool& result, Instances::fl::QName& l, Instances::fl::QName& r) const;
    virtual bool Add(Value& result, Object& l, Object& r) const;
    virtual CheckResult ToXMLString(VM& vm, Value& v) const;
    virtual void DescribeType(VM& vm, SPtr<Instances::fl::XML>& result, const Value& value) const;
    virtual const ClassTraits::Traits* GetClassTraitsXML() const;
    virtual InstanceTraits::Traits* GetITraitsXML() const;
    virtual const ClassTraits::Traits* GetClassTraitsXMLList() const;
    virtual InstanceTraits::Traits* GetITraitsXMLList() const;

private:
    XMLSupportImpl& operator =(const XMLSupportImpl&);
    void DescribeTraits(VM& vm, Instances::fl::XMLElement& xml, const Traits& tr) const;
    VM& GetVM() { return VMRef; }

private:
    VM& VMRef;
    SPtr<ClassTraits::fl::XML> TraitsXML;
    SPtr<ClassTraits::fl::XMLList> TraitsXMLList;
};

// src: GFx/AS3/AS3_VM.cpp:4913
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

// src: GFx/AS3/AS3_XMLSupport.cpp:774
void XMLSupportImpl::DescribeType(VM& vm, SPtr<Instances::fl::XML>& result, const Value& value) const
{
    StringManager& sm = vm.GetStringManager();
    Instances::fl::Namespace& pns = vm.GetPublicNamespace();
    const Traits& tr = vm.GetValueTraits(value);
    const ASString _true = sm.GetBuiltin(AS3Builtin_true);
    const ASString _false = sm.GetBuiltin(AS3Builtin_false);
    const ASString _type = sm.CreateConstString("type");
    const Traits* parent = value.IsClass() ? &vm.GetClassTraitsClassClass() : tr.GetParent();

    // Create XMLElement.
    InstanceTraits::fl::XML& xml_itr = static_cast<InstanceTraits::fl::XML&>(*GetITraitsXML());
    Pickable<Instances::fl::XMLElement> xml = xml_itr.MakeInstanceElement(
        xml_itr,
        pns,
        _type
        );
    result = xml;

    // Populate attributes of "type".
    if (value.IsNullOrUndefined())
    {
        xml->AddAttr(pns, sm.CreateConstString("name"), value.IsNull() ? sm.CreateConstString("null") : tr.GetQualifiedName());
        xml->AddAttr(pns, sm.CreateConstString("isDynamic"), _false);
        xml->AddAttr(pns, sm.CreateConstString("isFinal"), _true);
        xml->AddAttr(pns, sm.CreateConstString("isStatic"), _false);
    }
    else
    {
        xml->AddAttr(pns, sm.CreateConstString("name"), tr.GetQualifiedName());
        if (parent != NULL)
            xml->AddAttr(pns, sm.CreateConstString("base"), parent->GetQualifiedName());

        xml->AddAttr(pns, sm.CreateConstString("isDynamic"), tr.IsDynamic() ? _true : _false);
        xml->AddAttr(pns, sm.CreateConstString("isFinal"), tr.IsFinal() ? _true : _false);
        xml->AddAttr(pns, sm.CreateConstString("isStatic"), tr.IsClassTraits() ? _true : _false);

        DescribeTraits(vm, *xml, tr);
    }
}

}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_14208e310

// @f4 0x14208ef70
namespace f4m_14208ef70 {
// src: PC_PDB_2019 0x14208ef70
// Scaleform ConstructorMov<AS3::SlotContainerType::Pair>::DestructArray: destroys count slot pairs (slot info, then the
// name string when present), last first.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
};

namespace AS3
{
class SlotInfo
{
public:
    ~SlotInfo();

    uint8_t data[0x28];
};

template <class C>
class StrPtr
{
public:
    ~StrPtr()
    {
        if (pNode)
            pNode->Release();
    }

    C* pNode;
};

class SlotContainerType
{
public:
    struct Pair
    {
        StrPtr<ASStringNode> Key;
        void* pNext;
        SlotInfo Value;
    };
};
}
}

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
    static void Destruct(T* p);
};

template <>
void ConstructorMov<GFx::AS3::SlotContainerType::Pair>::DestructArray(GFx::AS3::SlotContainerType::Pair* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~Pair();
}
}
}   // namespace f4m_14208ef70

// @f4 0x14208efc0
namespace f4m_14208efc0 {
// Scaleform::ConstructorMov<Scaleform::GFx::AS3::Slots::Pair>::DestructArray  // src: PC_PDB_2019 0x14208efc0

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString {
public:
    ~ASString() {
        if (pNode)
            pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class SlotInfo {
public:
    ~SlotInfo();

    unsigned int Flags;
    int Padding01;
    void* pNs;
    void* CTraits;
    void* File;
    const void* TI;
};

namespace Slots {

struct Pair {
    ASString Key;
    SPInt Prev;
    SlotInfo Value;
};

}
}
}

template <class T>
struct ConstructorMov {
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

template struct ConstructorMov<GFx::AS3::Slots::Pair>;

}
}   // namespace f4m_14208efc0
