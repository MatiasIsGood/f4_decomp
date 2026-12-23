// src/f4staging/f4blk_142180000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142182250
namespace f4m_142182250 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount;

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

namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kString = 10,
        kObject = 12
    };

    unsigned int Flags;
    unsigned int pad04;
    void* VWeak;
    void* VObj1;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1F);
    }

    bool IsNullOrUndefined() const {
        KindType k = GetKind();
        if (k == kUndefined)
            return true;
        if ((static_cast<unsigned int>(k - kObject) <= 3 || k == kString) && VObj1 == 0)
            return true;
        return false;
    }

    CheckResult Convert2String(ASString& result) const;
    void Assign(const ASString& s);
    void Assign(ASStringNode* n);
};

struct VMSub {
    char pad00[0x208];
    ASStringManager* pStringManager;
};

struct VM {
    char pad00[0x10];
    VMSub* pSub;
};

struct StringTraits {
    char pad00[0x80];
    VM* pVM;

    bool CoerceValue(const Value& value, Value& result) const;
};

bool StringTraits::CoerceValue(const Value& value, Value& result) const {
    if (!value.IsNullOrUndefined()) {
        ASString s(&pVM->pSub->pStringManager->EmptyStringNode);
        if (!value.Convert2String(s))
            return false;
        result.Assign(s);
    } else {
        result.Assign(static_cast<ASStringNode*>(0));
    }
    return true;
}

}
}
}
}   // namespace f4m_142182250

// @f4 0x142182590
namespace f4m_142182590 {
// Scaleform::GFx::AS3::Instances::fl::XML and XMLComment vftables (unnamed in the symbol map)
extern const void* const DAT_142ec1950[];
extern const void* const DAT_142ec23d0[];

struct XML_ParserStruct;

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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
        virtual void* Alloc(UPInt size, unsigned flags);
    };

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T>
    class ArrayDH
    {
    public:
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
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
            ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr);
            ASString CreateString(const char* pstr) { return ASString(CreateStringNode(pstr)); }
        };

        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF,
                    Mask_Flags = 0x70400000
                };

                void AddRef()
                {
                    ++RefCount;
                    RefCount &= ~Mask_Flags;
                }
                void Release()
                {
                    if ((RefCount & Mask_RefCount) != 0)
                    {
                        --RefCount;
                        ReleaseInternal();
                    }
                }

            private:
                void ReleaseInternal() const;

            public:
                const void* const* vfptr;
                void* unk08[3];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr(T* p) : pObject(p)
                {
                    if (p)
                        p->AddRef();
                }
                SPtr(const Pickable<T>& p) : pObject(p.GetPtr()) {}
                SPtr(const SPtr& other) : pObject(other.pObject)
                {
                    if (other.pObject)
                        other.pObject->AddRef();
                }
                ~SPtr() { Release(); }

                SPtr& operator=(const SPtr& other)
                {
                    if (&other != this)
                    {
                        if (other.pObject)
                            other.pObject->AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }
                operator bool() const { return pObject != 0; }

            private:
                void Release()
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class StringManager
            {
            public:
                ASString CreateString(const char* pstr) { return pStringManager->CreateString(pstr); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MemoryHeap* GetMemoryHeap() const { return pHeap; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[3];
                MemoryHeap* pHeap;
            };

            namespace InstanceTraits
            {
                // stand-in: traits keep the VM pointer at 0x80
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };

                namespace fl
                {
                    class XML : public Traits
                    {
                    };
                }
            }

            // stand-in: the instance base; its constructor is out of line
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits* pTraits;
                void* unk30[2];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    public:
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XML;

                    // stand-in: virtual calls through the real vftable (slots 23 and 26)
                    class XMLView
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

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
                        virtual void vf60();
                        virtual void vf68();
                        virtual void vf70();
                        virtual void vf78();
                        virtual void vf80();
                        virtual void vf88();
                        virtual void vf90();
                        virtual void vf98();
                        virtual void vfa0();
                        virtual void vfa8();
                        virtual void vfb0();
                        virtual void AppendChild(const SPtr<XML>& child);
                        virtual void vfc0();
                        virtual void vfc8();
                        virtual Kind GetKind() const;
                    };

                    class XML : public Object
                    {
                    public:
                        XML(InstanceTraits::Traits& t, const void* const* vt, const ASString& text, XML* parent) : Object(t, vt), Text(text), Parent(parent) {}

                        XMLView::Kind GetKind() const { return reinterpret_cast<const XMLView*>(this)->GetKind(); }
                        void AppendChild(const SPtr<XML>& child) { reinterpret_cast<XMLView*>(this)->AppendChild(child); }

                        ASString Text;
                        SPtr<XML> Parent;
                    };

                    class XMLComment : public XML
                    {
                    public:
                        XMLComment(InstanceTraits::fl::XML& t, const ASString& text, XML* parent) : XML(t, DAT_142ec1950, text, parent)
                        {
                            vfptr = DAT_142ec23d0;
                        }

                        static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, 0); }
                        static void operator delete(void*, MemoryHeap*) {}

                        static Pickable<XML> MakeInstance(InstanceTraits::fl::XML& t, const ASString& text, XML* parent)
                        {
                            return Pickable<XML>(new (t.GetVM().GetMemoryHeap()) XMLComment(t, text, parent));
                        }
                    };
                }
            }

            class XMLParser
            {
            public:
                enum Kind
                {
                    kNone = 0,
                    kComment = 3
                };

                static void CommentExpatCallback(void* userData, const char* data);

            private:
                void SetNodeKind(Kind k);

            public:
                char NsSep;
                Kind NodeKind;
                InstanceTraits::fl::XML& ITr;
                XML_ParserStruct* Parser;
                SPtr<Instances::fl::XML> pCurrElem;
                ArrayDH<SPtr<Instances::fl::XML> > RootElements;
                ASString Text;
            };

            // src: PC_PDB_2019 0x142182590
            void XMLParser::CommentExpatCallback(void* userData, const char* data)
            {
                XMLParser& parser = *static_cast<XMLParser*>(userData);
                InstanceTraits::fl::XML& itr = parser.ITr;
                StringManager& sm = itr.GetVM().GetStringManager();
                parser.SetNodeKind(kComment);

                Pickable<Instances::fl::XML> p = Instances::fl::XMLComment::MakeInstance(itr, sm.CreateString(data), parser.pCurrElem.GetPtr());
                SPtr<Instances::fl::XML> ptr_el = p;
                if (parser.pCurrElem && parser.pCurrElem->GetKind() == Instances::fl::XMLView::kElement)
                    parser.pCurrElem->AppendChild(ptr_el);
                else
                {
                    parser.pCurrElem = ptr_el;
                    parser.RootElements.PushBack(ptr_el);
                }
            }
        }
    }
}
}   // namespace f4m_142182590

// @f4 0x142182850
namespace f4m_142182850 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_Array.cpp, CompareOn::Compare (line 94)
// src: Scaleform GFx 4.3.28, AS3_Value.h (Value, CheckResult), AS3_Object.h (Multiname, PropRef),
//      GFx_ASString.h (ASString, ASStringNode), SF_Array.h (ArrayDH)
// src: PC_PDB_2019 0x142182850

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned long UInt32;
typedef long SInt32;
typedef double Double;
class MemoryHeap;

class String
{
public:
    static int CompareNoCase(const char* a, const char* b);
};

namespace GFx {

class ASStringManager;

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

    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other): pNode(other.pNode) {}

    ASStringNode*  pNode;
};

class ASString;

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

public:
    const char* ToCStr() const          { return pNode->pData; }
    unsigned        GetLength() const;
    int LocaleCompare_CaseCheck(const char* pstr, UPInt len, bool caseSensitive) const;
    int LocaleCompare_CaseCheck(const ASConstString& str, bool caseSensitive) const
    {
        return LocaleCompare_CaseCheck(str.ToCStr(), str.GetLength(), caseSensitive);
    }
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

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
};

class ASStringBuiltinManager
{
    ASStringNodeHolder  Builtins[65];
    ASStringManager*    pStringManager;
public:
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
};

namespace AS3 {

typedef ASStringBuiltinManager StringManager;

class WeakProxy;
class Object;
class Class;
class ThunkInfo;
class Traits;
class VM;
namespace Instances { class Function; class ThunkFunction; namespace fl { class Namespace; } }
namespace InstanceTraits { class Traits; }
namespace ClassTraits { class Traits; }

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

    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }

    Value() : Flags(kUndefined)
    {
    }

    ~Value()
    {
        Release();
    }

    void Assign(const Value& other);
    Value& operator =(const Value& other) { Assign(other); return *this; }

    void Swap(Value& other);

    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }

    typedef double Number;
    CheckResult Convert2Number(Number& result) const;
    CheckResult Convert2String(ASString& result) const;

private:
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

    void AddRefInternal() const;
    void FUN_1420c6890();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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
                FUN_1420c6890();
        }
    }

    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}

        WeakProxy* pWeakProxy;
    };

    // Size: one word.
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

    // Size: one word.
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };

    // Size: two words.
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };

    // Size: two words.
    union VU
    {
    public:
        VU() {}

    public:
        double  VNumber;
        VStruct VS;
    };

    unsigned int Flags;
    Extra   Bonus;
    VU      value;
};


template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3FFFFF) != 0)
        {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

protected:
    virtual ~RefCountBaseGC();

    void*    pHeap;
    void*    pAllocator;
    UInt32   StatId;
    UInt32   Flags;

    mutable UInt32 RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}

    ~SPtr()
    {
        if (pObject && (reinterpret_cast<UPInt>(pObject) & 1) == 0)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T& operator *() const { return *pObject; }

private:
    T* pObject;
};

namespace Instances { namespace fl { class Namespace; } }

class SlotInfo
{
public:
    enum ValTarget
    {
        valGet,
        valExecute
    };
};

enum FindPropAttr
{
    FindGet,
    FindSet,
    FindCall
};

class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);

private:
    int Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};

class PropRef
{
public:
    PropRef()
    : pSI(0)
    , SlotIndex(0)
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
        return reinterpret_cast<Value*>((UPInt)pValue & ~(UPInt)ValueFlagMask);
    }
    Object* GetAsObject() const
    {
        return reinterpret_cast<Object*>((UPInt)pValue & ~(UPInt)ObjectFlagMask);
    }

    CheckResult GetSlotValueUnsafe(VM& vm, Value& value, SlotInfo::ValTarget vtt = SlotInfo::valGet) const;

private:
    enum {SlotInfoFlagMask = 0, ValueFlagMask = 1U, ObjectFlagMask = 2U};

    union {
        const SlotInfo* pSI;
        Value*          pValue;
        Object*         pObject;
    };
    UPInt   SlotIndex;
    Value   This;
};

void FindObjProperty(PropRef& result, VM& vm, const Value& scope, const Multiname& mn, FindPropAttr attr = FindGet);

class VM
{
public:
    char pad0[0x10];
    StringManager& StringManagerRef;
    char pad1[0x1a8 - 0x18];
    SPtr<Instances::fl::Namespace> PublicNamespace;

    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
};

namespace Instances { namespace fl { namespace Array {
enum SortFlags
{
    SortFlags_CaseInsensitive    = 1,
    SortFlags_Descending         = 2,
    SortFlags_UniqueSort         = 4,
    SortFlags_ReturnIndexedArray = 8,
    SortFlags_Numeric            = 16,
    SortFlags_Locale             = 1024
};
}}}

}}

template<class T>
class ArrayDH
{
public:
    T*          Data;
    UPInt       Size;
    UPInt       Capacity;
    MemoryHeap* pHeap;

    UPInt GetSize() const { return Size; }
    T& operator [] (UPInt index) { return Data[index]; }
    const T& operator [] (UPInt index) const { return Data[index]; }
};

namespace GFx { namespace AS3 { namespace Impl {

class CompareOn
{
public:
    VM&                           Vm;
    const ArrayDH<Value>&         Fields;
    const ArrayDH<UInt32>&        Flags;

    VM& GetVM() const { return Vm; }

private:
    Value::Number Compare(const Value& a, const Value& b) const;
};

// src: PC_PDB_2019 0x142182850
Value::Number CompareOn::Compare(const Value& a, const Value& b) const
{
    Value::Number result = 0.0;

    const UPInt size = Fields.GetSize();
    for (UPInt i = 0; i < size && result == 0.0; ++i)
    {
        const Multiname name(GetVM().GetPublicNamespace(), Fields[i]);
        PropRef prop_a;
        PropRef prop_b;

        FindObjProperty(prop_a, GetVM(), a, name);
        FindObjProperty(prop_b, GetVM(), b, name);

        if (prop_a && prop_b)
        {
            Value value_a;
            Value value_b;

            if (!prop_a.GetSlotValueUnsafe(GetVM(), value_a) || !prop_b.GetSlotValueUnsafe(GetVM(), value_b))
                break;

            const UInt32 flags = Flags[i];
            const bool descending = (flags & Instances::fl::Array::SortFlags_Descending) != 0;

            if ((flags & Instances::fl::Array::SortFlags_Numeric) != 0)
            {
                Value::Number num_a = 0;
                Value::Number num_b = 0;

                if (!value_a.Convert2Number(num_a) || !value_b.Convert2Number(num_b))
                    break;

                result = num_a - num_b;
            }
            else
            {
                StringManager& sm = GetVM().GetStringManager();
                ASString str_a = sm.CreateEmptyString();
                ASString str_b = str_a;

                if (!value_a.Convert2String(str_a) || !value_b.Convert2String(str_b))
                    break;

                const bool case_sensitive = (flags & Instances::fl::Array::SortFlags_CaseInsensitive) == 0;

                if ((flags & Instances::fl::Array::SortFlags_Locale) != 0)
                    result = str_a.LocaleCompare_CaseCheck(str_b, case_sensitive);
                else
                {
                    if (case_sensitive)
                        result = strcmp(str_a.ToCStr(), str_b.ToCStr());
                    else
                        result = String::CompareNoCase(str_a.ToCStr(), str_b.ToCStr());
                }
            }

            if (descending)
                result = -result;
        }
    }

    return result;
}

}}}

}
}   // namespace f4m_142182850

// @f4 0x142182e10
namespace f4m_142182e10 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142182e10
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
template <typename T1, typename T2>
struct Pair
{
};
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
struct AtomicOpsRaw_4ByteImpl : public AtomicOpsRawBase
{
};
template<class O>
struct AtomicOpsRaw_DefImpl : public O
{
};
template<int size>
struct AtomicOpsRaw : public AtomicOpsRawBase { };
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template <typename T>
class Pickable
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
};
struct ASStringNodeHolder
{
};
class ASConstString : protected ASStringNodeHolder
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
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
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    friend class Value;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    inline bool __stdcall IsPOSITIVE_INFINITY(Double v)
    {
        typedef char assertion_failed___FILE___91[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0x7FF0000000000000);
    }
    inline bool __stdcall IsNEGATIVE_INFINITY(Double v)
    {
        typedef char assertion_failed___FILE___102[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0xFFF0000000000000);
    }
    bool __stdcall IsPOSITIVE_ZERO(Double v);
    bool __stdcall IsNEGATIVE_ZERO(Double v);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
struct ThunkInfo
{
};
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
        kVTableIndClosure,
    };
public:
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    inline
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }
public:
    static const Value& GetUndefined();
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2Number(Number& result) const;
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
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
    inline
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
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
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
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
class ASRefCountCollector : public RefCountCollector<Mem_Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class MethodBodyInfo : public HasTraits
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Slots
{
};
class Traits : public GASRefCountBase, public Slots
{
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void ExecuteUnsafe(const Value& func, const Value& _this,
                       Value& result, unsigned argc, const Value* argv)
    {
        ExecuteInternalUnsafe(func, _this, result, argc, argv);
    }
private:
    class GCGuard
    {
    };
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
typedef Pair<const Value*, UInt32> ValuePtrPair;
class CompareValuePtr
{
public:
    VM& GetVM() const { return Vm; }
private:
    int Compare(const Value& a, const Value& b) const;
private:
    const bool Desc;
    VM& Vm;
    const Value& Func;
};
}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
int CompareValuePtr::Compare(const Value& a, const Value& b) const
{
    Value result;
    Value argv[2] = {a, b};
    GetVM().ExecuteUnsafe(Func, Value::GetUndefined(), result, 2, argv);
    if (GetVM().IsException())
        return 0;
    Value::Number n;
    if (!result.Convert2Number(n))
        return 0;
    if (NumberUtil::IsNEGATIVE_INFINITY(n))
        return -1;
    if (NumberUtil::IsPOSITIVE_INFINITY(n))
        return 1;
    if (NumberUtil::IsNEGATIVE_ZERO(n))
        return -1;
    if (NumberUtil::IsPOSITIVE_ZERO(n))
        return 1;
    return (n == 0.0 ? 0 : (n < 0.0 ? -1 : 1));
}
}
}}}
}   // namespace f4m_142182e10
