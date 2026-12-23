// src/f4staging/f4blk_142170000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x142170230
namespace f4m_142170230 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142170230
typedef __int64 ptrdiff_t;
extern "C" size_t strlen(const char* text);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class SysAllocBase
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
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
inline UPInt __cdecl SFstrlen(const char* str)
{
    return strlen(str);
}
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
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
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
template<class C>
class Ptr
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
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
public:
    bool        IsEmpty() const         { return pNode->Size == 0; }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
    void        operator = (const ASString& src)
    {
        AssignNode(src.pNode);
    }
    inline void    AssignNode(ASStringNode *pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};
template<class C>
class ASStringNodeHashFunc
{
};
typedef HashSetUncachedLH<ASStringNode*,
                           ASStringNodeHashFunc<ASStringNode*>,
                           ASStringNodeHashFunc<ASStringNode*>,
                           StatMV_ASString_Mem> ASStringNodeHash;
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
    ASStringNodeHash StringSet;
    MemoryHeap*      pHeap;
    struct StringNodePage
    {
    };
    struct TextPage
    {
        struct Entry
        {
        };
    };
    ASStringNode*   pFreeStringNodes;
    StringNodePage* pStringNodePages;
    TextPage::Entry* pFreeTextBuffers;
    TextPage*       pTextBufferPages;
    ASStringNode    EmptyStringNode;
public:
    ASString   CreateConstString(const char *pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode*  CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode;  }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
    ASString        CreateConstString(const char *pstr) const       { return pStringManager->CreateConstString(pstr); }
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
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
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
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
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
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
        class GlobalObject;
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
    Value(const ASString& v);
    ~Value()
    {
        Release();
    }
public:
    void Assign(const Value& other);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
public:
    ASString AsString() const
    {
        return ASString(value);
    }
    Object* GetObjectA() const
    {
        return value.VS._1.VObj;
    }
    const Instances::fl::Namespace& AsNamespace() const
    {
        return *static_cast<const Instances::fl::Namespace*>(value);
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
    CheckResult Convert2String(ASString& result) const;
public:
    static bool IsString(const KindType k) { return k == kString; }
    bool IsString() const { return IsString(GetKind()); }
    static bool IsNamespace(const KindType k) { return k == kNamespace; }
    bool IsNamespace() const { return IsNamespace(GetKind()); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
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
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;
bool IsQNameObject(const Value& v);
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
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
    mutable UInt32                    RefCount;
protected:
    virtual void Finalize_GC() ;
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
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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
class NamespaceInstanceFactory;
namespace InstanceTraits { namespace fl
{
    class Namespace;
}}
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        virtual void AS3Constructor(unsigned argc, const Value* argv);
        Namespace& operator =(const Namespace& other);
        void SetPrefix(const Value& value)  { Prefix = value; }
        const ASString& GetUri() const      { return Uri; }
        void SetUri(const ASString& value)  { Uri = value; }
        void SetUri(const Value& value);
        VM& GetVM() const
        {
            return VMRef;
        }
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
        Ptr<NamespaceInstanceFactory>   pFactory;
        Value                           Prefix;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
class ValueStack : public VSBase
{
};
class VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
public:
    void FUN_1420d8800(const Error& e);
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class QName : public Instances::fl::Object
    {
    public:
        Namespace* GetNamespace() const { return Ns; }
    public:
        ASString        LocalName;
        SPtr<Namespace> Ns;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void Namespace::AS3Constructor(unsigned argc, const Value* argv)
    {
        VM& vm = GetVM();
        switch(argc)
        {
        case 0:
            SetPrefix(vm.GetStringManager().CreateEmptyString());
            break;
        case 1:
            {
                const Value& v = argv[0];
                if (v.IsNamespace())
                    *this = v.AsNamespace();
                else if (IsQNameObject(v))
                {
                    const Instances::fl::QName* qname = static_cast<const Instances::fl::QName*>(v.GetObjectA());
                    if (qname->GetNamespace() == 0)
                        SetUri(vm.GetStringManager().CreateConstString("*"));
                    else
                        SetUri(qname->GetNamespace()->GetUri());
                }
                else
                {
                    SetUri(v);
                    if (v.IsString() && v.AsString().IsEmpty())
                        SetPrefix(v);
                    else
                        SetPrefix(Value::GetUndefined());
                }
            }
            break;
        default:
            {
                const Value& vp = argv[0];
                const Value& vu = argv[1];
                StringManager& sm = vm.GetStringManager();
                ASString p = sm.CreateEmptyString();
                ASString u = sm.CreateEmptyString();
                if (!vp.Convert2String(p))
                    return;
                if (!vu.Convert2String(u))
                    return;
                if (!p.IsEmpty() && u.IsEmpty())
                    return vm.FUN_1420d8800(VM::Error(VM::eXMLNamespaceWithPrefixAndNoURI, vm ));
                SetPrefix(vp);
                SetUri(vu);
            }
            break;
        }
    }
}}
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
}   // namespace f4m_142170230

// @f4 0x1421704e0
namespace f4m_1421704e0 {
extern void FUN_1420c6790(void *);
extern void *FUN_1420d1a30(void *, void *);
extern void *FUN_1420715b0(void *, const void *);

namespace Scaleform {
namespace GFx {
class ASStringNode {
public:
  const char *text;
  char hashLinks[16];
  unsigned refCount;
  void ReleaseNode();
  void Release() {
    if (!--refCount)
      ReleaseNode();
  }
};
class ASString {
public:
  ASStringNode *node;
  explicit ASString(ASStringNode *p) : node(p) { ++p->refCount; }
  ~ASString() { node->Release(); }
  __forceinline ASString &operator=(const ASString &other) {
    ASStringNode *p = other.node;
    ++p->refCount;
    node->Release();
    node = p;
    return *this;
  }
};
namespace AS3 {
class CheckResult {
public:
  bool result;
};
class Value {
public:
  unsigned flags;
  char valueHeader[12];
  void *object;
  void *extra;
  CheckResult Convert2String(ASString &) const;
  static const Value &GetUndefined();
  unsigned kind() const { return flags & 31; }
};
bool IsQNameObject(const Value &);
namespace Instances {
namespace fl {
class Namespace;
}
} // namespace Instances
} // namespace AS3
} // namespace GFx
template <class T> class Pickable {
public:
  T *ptr;
};
namespace GFx {
namespace AS3 {
extern void *FUN_14216c690(void *, Pickable<Instances::fl::Namespace>);
namespace Abc {
enum NamespaceKind { Public };
}
class NamespaceInstanceFactory {
public:
  Pickable<Instances::fl::Namespace>
  MakeNamespace(Abc::NamespaceKind, const ASString &, const Value &);
};
struct NamespaceTraits {
  char info[0xf0];
  NamespaceInstanceFactory *factory;
};
struct Builtins {
  char info[0xc8];
  NamespaceTraits *ns;
};
struct StringManager {
  char state[0x40];
  ASStringNode empty;
};
struct StringManagerRef {
  char slots[0x208];
  StringManager *manager;
};
struct VM {
  char state[0x10];
  StringManagerRef *strings;
  char traits[0x1c8];
  Builtins *builtins;
};
struct Traits {
  char state[0x80];
  VM *vm;
};
namespace Instances {
namespace fl {
class Namespace {
public:
  char objectData[0x20];
  unsigned refCount;
  char namespaceFields[0x24];
  Value uri;
};
class QName {
public:
  char objectState[0x20];
  Traits *traits;
  char instanceFields[0x10];
  ASString name;
  Namespace *ns;
  virtual void AS3Constructor(unsigned argc, const Value *argv);
  __forceinline void ClearNamespace() {
    Namespace *p = ns;
    if (p) {
      if (reinterpret_cast<size_t>(p) & 1)
        ns = reinterpret_cast<Namespace *>(reinterpret_cast<size_t>(p) - 1);
      else if (p->refCount & 0x3fffff) {
        --p->refCount;
        FUN_1420c6790(p);
      }
      ns = 0;
    }
  }
};
// src: PC_PDB_2019 0x1421704e0
void QName::AS3Constructor(unsigned argc, const Value *argv) {
  StringManagerRef *strings = traits->vm->strings;
  if (argc == 0)
    name = ASString(&strings->manager->empty);
  else if (argc == 1) {
    if (argv[0].kind() && !argv[0].Convert2String(name).result)
      return;
    if (!strcmp(name.node->text, "*"))
      ClearNamespace();
  } else {
    ClearNamespace();
    unsigned kind = argv[0].kind();
    if (!((kind >= 12 && kind <= 15 || kind == 10) && !argv[0].object)) {
      if (kind == 11)
        FUN_1420d1a30(&ns, argv[0].object);
      else if (IsQNameObject(argv[0]))
        FUN_1420715b0(&ns, &static_cast<QName *>(argv[0].object)->ns);
      else {
        ASString uri(&strings->manager->empty);
        if (argv[0].Convert2String(uri).result) {
          NamespaceTraits *nt = traits->vm->builtins->ns;
          Pickable<Namespace> created = nt->factory->MakeNamespace(
              Abc::Public, uri, Value::GetUndefined());
          FUN_14216c690(&ns, created);
        }
      }
    }
    if (argv[1].kind() == 11) {
      static_cast<const Namespace *>(argv[0].object)->uri.Convert2String(name);
    } else if (IsQNameObject(argv[1]))
      name = static_cast<QName *>(argv[1].object)->name;
    else if (!argv[1].kind())
      name = ASString(&strings->manager->empty);
    else
      argv[1].Convert2String(name);
  }
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421704e0

// @f4 0x142170770
namespace f4m_142170770 {
struct real_pcre;

extern "C" {
real_pcre* pcre_compile(
    const char* pattern,
    int options,
    const char** errptr,
    int* erroffset,
    const unsigned char* tableptr);
}

namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class String {
public:
    struct DataDesc {
        UPInt Size;
        int32_t RefCount;
        char Data[1];
    };

    void operator=(const char* pstr);

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<UPInt>(3));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    UPInt GetSize() const {
        return GetData()->Size & static_cast<UPInt>(0x7FFFFFFFFFFFFFFFULL);
    }

    UPInt HeapTypeBits;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
    uint32_t Size;
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }

    ASString& operator=(const ASString& other) {
        ASStringNode* p = other.pNode;
        p->AddRef();
        pNode->Release();
        pNode = p;
        return *this;
    }

    const char* ToCStr() const {
        return pNode->pData;
    }

    ASStringNode* pNode;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* pstr, UPInt length);

    uint64_t Header[8];
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class VMAppDomain;
class Traits;
class Object;

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kString = 10,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsUndefined() const {
        return GetKind() == kUndefined;
    }

    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kMethodClosure) || k == kString) && value.VObj == NULL;
    }

    bool IsNullOrUndefined() const {
        return IsUndefined() || IsNull();
    }

    bool IsObject() const {
        const KindType k = GetKind();
        return k >= kObject && k <= kMethodClosure;
    }

    Object* GetObject() const {
        return value.VObj;
    }

    CheckResult Convert2String(ASString& result) const;

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

class StringManager {
public:
    ASString CreateEmptyString() const {
        return ASString(&pStringManager->EmptyStringNode);
    }

    ASString CreateString(const String& str) const {
        ASStringManager* mgr = pStringManager;
        const String::DataDesc* d = str.GetData();
        return ASString(mgr->CreateStringNode(
            d->Data, d->Size & static_cast<UPInt>(0x7FFFFFFFFFFFFFFFULL)));
    }

    uint64_t Header[65];
    ASStringManager* pStringManager;
};

class VM {
public:
    enum ErrorID {
        eRegExpFlagsArgumentError = 1100
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    StringManager& GetStringManager() const { return *StringManagerRef; }
    VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

    bool IsOfType(const Value& v, const char* type_name, VMAppDomain& appDomain);
    void ThrowUninitializedError(const Error& e);

    uint64_t Header[2];
    StringManager* StringManagerRef;
    uint64_t Mid[49];
    VMAppDomain* CurrentDomain;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

    uint64_t Header[16];
    VM* pVM;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {
namespace fl {

class Object : public AS3::Object {
};

class RegExp : public fl::Object {
protected:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

    ASString optionFlagsGet();

    void sourceGet(ASString& result) {
        result = GetStringManager().CreateString(Pattern);
    }

    ASString sourceGet() {
        ASString result = GetStringManager().CreateEmptyString();
        sourceGet(result);
        return result;
    }

    real_pcre* CompRegExp;
    long MatchOffset;
    long MatchLength;
    String Pattern;
    bool IsGlobal;
    long LastIndex;
    int OptionFlags;
    bool HasNamedGroups;
};

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142170770
void Scaleform::GFx::AS3::Instances::fl::RegExp::AS3Constructor(
    unsigned int argc,
    const Value* argv) {
    if (argc >= 1 && !argv[0].IsNullOrUndefined()) {
        VM& vm = GetVM();
    StringManager& sm = vm.GetStringManager();
    ASString src = sm.CreateEmptyString();
    ASString opt = sm.CreateEmptyString();

    if (argv[0].IsObject() && vm.IsOfType(argv[0], "RegExp", vm.GetCurrentAppDomain())) {
        RegExp* re = static_cast<RegExp*>(argv[0].GetObject());
        src = re->sourceGet();
        opt = re->optionFlagsGet();

        if (argc >= 2 && !argv[1].IsNullOrUndefined()) {
            vm.ThrowUninitializedError(VM::Error(VM::eRegExpFlagsArgumentError, vm));
            return;
        }
    } else {
        if (!argv[0].Convert2String(src)) {
            return;
        }
        if (argc >= 2 && !argv[1].IsNullOrUndefined()) {
            if (!argv[1].Convert2String(opt)) {
                return;
            }
        }
    }

    const char* s = src.ToCStr();
    const char* flags = opt.ToCStr();
    Pattern = s;

    int slashCount = 0;

    for (; *s != '\0'; ++s) {
        if (s[0] == '(' && s[1] == '?' && s[2] == 'P' && s[3] == '<') {
            HasNamedGroups = true;
        } else if (flags == NULL && *s == '/') {
            if (s == src.ToCStr() || s[-1] != '\\') {
                if (slashCount++ > 0) {
                    flags = s;
                }
            }
        }
    }

    if (flags != NULL) {
        while (char c = *flags) {
            switch (c) {
            case 'g':
                IsGlobal = true;
                break;
            case 'i':
                OptionFlags |= 1;
                break;
            case 'm':
                OptionFlags |= 2;
                break;
            case 's':
                OptionFlags |= 4;
                break;
            case 'x':
                OptionFlags |= 8;
                break;
            }
            ++flags;
        }
    }

    const char* error;
    int errorOffset;
    CompRegExp = pcre_compile(Pattern.ToCStr(), OptionFlags, &error, &errorOffset, NULL);
    }
}
}   // namespace f4m_142170770

// @f4 0x142170af0
namespace f4m_142170af0 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

class MemoryHeap;

template <class T, int SID>
struct AllocatorPagedCC {
};

template <class T, int PageShift, int PtrPoolInc, class Allocator>
class ArrayPagedBase {
public:
    static const UPInt PageSize = static_cast<UPInt>(1) << PageShift;
    static const UPInt PageMask = PageSize - 1;

    UPInt GetSize() const { return Size; }

    void PushBack(const T& val) {
        UPInt nb = Size >> PageShift;
        if (nb >= NumPages) {
            allocatePage(nb);
        }
        T* dst = &Pages[nb][Size & PageMask];
        ::new (dst) T(val);
        ++Size;
    }

private:
    void allocatePage(UPInt nb);

    MemoryHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class VMAbcFile;
class Traits;
class Class;
class Value;
class CallFrame;
class Object;
namespace Instances { class Function; }

namespace Classes {
class UserDefined;
}

namespace Instances {
namespace fl {
class Namespace;
class GlobalObjectScript;
}
}

namespace Abc {

struct MiInd { int32_t Ind; explicit MiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };
struct MbiInd { int32_t Ind; explicit MbiInd(int32_t i) : Ind(i) {} SPInt Get() const { return Ind; } };

class MethodInfo {
public:
    MbiInd GetMethodBodyInfoInd() const { return MbiInd(MethodBodyInfoInd); }

    uint64_t MethodHeader;
    int32_t MethodBodyInfoInd;
};

class MethodBodyInfo {
public:
    uint64_t BodyHeader0;
    uint64_t BodyHeader1;
    uint64_t BodyHeader2;
    int32_t method_info_ind;
    uint16_t max_stack;
    uint16_t init_scope_depth;
    uint16_t local_count;
};

class ClassInfo {
public:
    MiInd GetInstanceInitInd() const { return MiInd(reinterpret_cast<const int32_t*>(ClassInfoData)[6]); }
    int32_t GetStaticInitInd() const { return StaticInitInd; }

    uint64_t ClassInfoData[12];
    int32_t StaticInitInd;
};

class File {
public:
    const MethodInfo& GetMethodInfo(SPInt ind) const { return *Methods[ind]; }
    const MethodBodyInfo& GetMethodBodyInfo(UPInt ind) const { return *MethodBodies[ind]; }

    uint64_t FileHeader[28];
    MethodInfo** Methods;
    uint64_t FileMid[14];
    MethodBodyInfo** MethodBodies;
};

}  // namespace Abc

template <int STAT>
class RefCountBaseGC {
public:
    void Release() const {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint64_t GCData0;
    uint64_t GCData1;
    uint64_t GCData2;
    uint64_t GCData3;
    mutable uint32_t RefCount;
};

namespace Instances {
namespace fl {

class Namespace : public RefCountBaseGC<328> {
};

}  // namespace fl
}  // namespace Instances

template <typename T>
class SPtr {
public:
    SPtr() : pObject(NULL) {}
    explicit SPtr(T* p) : pObject(p) {}

    T* GetPtr() const { return pObject; }

    SPtr& SetPtr(T* p);

    SPtr& operator=(const SPtr& other) {
        if (&other != this) {
            if (pObject != NULL) {
                if ((reinterpret_cast<UPInt>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<UPInt>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = other.pObject;
        }
        return *this;
    }

private:
    T* pObject;
};

extern "C" {
Value* FUN_142065d50(Value* self, Object* v);
void FUN_1420d83f0(VM* vm, const void* e);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kVTableIndClosure = 9,
        kString = 10,
        kObject = 12,
        kFunction = 14,
        kThunkFunction = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        struct {
            uint64_t First;
            uint64_t Second;
        } Raw;
    };

    Value() {}
    static const Value& GetUndefined();
    Value(Object* v) {
        FUN_142065d50(this, v);
    }
    Value(Instances::Function* v);

    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kThunkFunction) || k == kString) && value.Raw.First == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void AddRef() const {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class ValueStack {
public:
    void Reserve(uint16_t n);

    Value* pCurrent;
    Value* pStack;
    uint64_t Reserved0;
    uint64_t Reserved1;
};

class ValueRegisterFile {
public:
    void Reserve(uint16_t n);

    uint64_t RegData[5];
};

struct ScopeStackType {
    UPInt GetSize() const { return Size; }

    Value* Data;
    UPInt Size;
    UPInt PolicyCapacity;
    MemoryHeap* pHeap;
};

class VMAbcFile {
public:
    VM& GetVM() const { return *pVM; }
    const Abc::File& GetAbcFile() const { return *pAbcFile; }
    Abc::MbiInd GetMethodBodyInfoInd(Abc::MiInd ind) const { return GetAbcFile().GetMethodInfo(ind.Get()).GetMethodBodyInfoInd(); }

    uint64_t FileBase[5];
    VM* pVM;
    uint64_t FileMid[13];
    Abc::File* pAbcFile;
};

class CheckResult {
public:
    operator bool() const { return Result; }
    bool Result;
};

namespace Abc { class HasTraits; class ScriptInfo; }

class Traits {
    friend class Instances::fl::GlobalObjectScript;
    friend class Instances::Function;
protected:
    CheckResult SetupSlotValues(VMAbcFile& file, const Abc::HasTraits& t, Object& obj) const;
public:
    VM& GetVM() const { return *pVM; }
    const ScopeStackType& GetSavedScope() const { return SavedScope; }

    virtual void AS3Constructor(const Traits& ot, const Value& _this, unsigned argc, const Value* argv) const;
    uint64_t TraitsData[15];
    VM* pVM;
    Class* pConstructor;
    const Traits* pParent;
    void* pVTable;
    uint64_t TraitsMidA0;
    ScopeStackType SavedScope;
    uint64_t TraitsPost;
};

namespace ClassTraits {

class UserDefined : public Traits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    const Abc::ClassInfo& GetClassInfo() const { return *pClassInfo; }

    VMAbcFile* pFile;
    const Abc::ClassInfo* pClassInfo;
};

}  // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eStackOverflowError = 1023
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
private:
    friend class Instances::fl::GlobalObjectScript;
    int ExecuteCode(unsigned max_stack_depth);
public:
    void AddFrame(const Value& invoker, VMAbcFile& file, Abc::MbiInd mbi_ind, const Value& _this, unsigned argc,
                  const Value* argv, bool discard_result, const ScopeStackType& saved_scope, const Traits& ot);

    void ThrowError(const Error& e) {
        FUN_1420d83f0(this, &e);
    }

    uint64_t VMHeader[6];
    MemoryHeap* MHeap;
    uint64_t VMMid0;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    uint8_t VMStateFlags[7];
    uint64_t VMMid1[7];
    ArrayPagedBase<CallFrame, 6, 64, AllocatorPagedCC<CallFrame, 329> > CallStack;
    uint64_t VMPost[46];
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
};

class CallFrame {
public:
    CallFrame(const CallFrame& other);
    ~CallFrame();

    __forceinline CallFrame(
        const Value& invoker,
        VM& vm,
        VMAbcFile& file,
        Abc::MbiInd mbi_ind,
        bool discard_result,
        const ScopeStackType& saved_scope,
        const Traits* ot)
        : DiscardResult(discard_result)
        , ACopy(false)
        , ScopeStackBaseInd(vm.ScopeStack.GetSize())
        , CP(NULL)
        , pRegisterFile(&vm.RegisterFile)
        , pHeap(vm.MHeap)
        , pFile(&file)
        , MBIInd(mbi_ind.Ind)
        , pSavedScope(&saved_scope)
        , OriginationTraits(ot)
        , pScopeStack(&vm.ScopeStack)
        , DefXMLNamespace()
        , Invoker(invoker) {
    }

    __forceinline void InitStackAndNamespace(VM& vm) {
        ValueStack& opStack = vm.OpStack;
        PrevFirstStackPos = opStack.pCurrent;
        PrevInitialStackPos = opStack.pStack;

        const Abc::MethodBodyInfo& mbi = pFile->GetAbcFile().GetMethodBodyInfo(static_cast<SPInt>(MBIInd));
        opStack.Reserve(static_cast<uint16_t>(mbi.max_stack + 1));
        pRegisterFile->Reserve(mbi.local_count);

        SPtr<Instances::fl::Namespace>& vm_ns = pFile->GetVM().DefXMLNamespace;
        if (vm_ns.GetPtr() != NULL) {
            DefXMLNamespace.SetPtr(vm_ns.GetPtr());
            vm_ns = SPtr<Instances::fl::Namespace>(NULL);
        }
    }

    void SetACopy() { ACopy = true; }

private:
    friend class VM;

    void SetupRegisters(
        const Abc::MethodInfo& mi,
        const Value& _this,
        unsigned int argc,
        const Value* argv);

    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const uint8_t* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    int32_t MBIInd;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevFirstStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevInitialStackPos;
    Value Invoker;
};

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    mutable uint32_t RefCount;
    uint32_t RefCountExtra;

    void AddRef() const { RefCount = (RefCount + 1) & 0x8fbfffffu; }
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

class Class : public Object {
public:
    uint64_t ClassData[2];
};

namespace Abc {
class HasTraits {
public:
    uint64_t HasTraitsData[3];
};
class ScriptInfo : public HasTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    int32_t MethodInfoInd;
};
}  // namespace Abc

namespace InstanceTraits {
class CTraits : public Traits {
public:
    uint64_t CTraitsData[4];
};
class Function : public CTraits {
public:
    int32_t GetMethodInfoInd() const { return MethodInfoInd; }
    VMAbcFile& GetFile() const { return *pFile; }
    const Traits& GetOriginationTraits() const { return pOrigination->GetTraits(); }

    int32_t MethodInfoInd;
    VMAbcFile* pFile;
    Object* pOrigination;
};
}  // namespace InstanceTraits

namespace Instances {
class FunctionBase : public Object {
public:
    uint64_t FunctionBaseData;
    virtual void Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result);
};
class Function : public FunctionBase {
public:
    virtual void Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result);
    InstanceTraits::Function& GetFunctionTraits() const { return static_cast<InstanceTraits::Function&>(GetTraits()); }

    ScopeStackType StoredScopeStack;
};
}  // namespace Instances

namespace InstanceTraits {
namespace fl {
class GlobalObjectScript : public CTraits {
public:
    VMAbcFile& GetFile() const { return *pFile; }
    VMAbcFile* pFile;
};
}  // namespace fl
}  // namespace InstanceTraits

namespace Instances {
namespace fl {
class GlobalObject : public Object {
public:
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05();
    virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10();
    virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
};
class GlobalObjectScript : public GlobalObject {
public:
    virtual void Execute();
    VMAbcFile& GetFile() const { return static_cast<InstanceTraits::fl::GlobalObjectScript&>(GetTraits()).GetFile(); }
    void InitOnDemand() {
        if (!Initialized) {
            Execute();
            if (!GetTraits().GetVM().IsException())
                GetTraits().GetVM().ExecuteCode(1);
        }
    }

    bool Initialized;
};
}  // namespace fl
}  // namespace Instances

namespace InstanceTraits {
class RTraits : public Traits {
public:
    uint64_t RTraitsData;
};
class UserDefined : public RTraits {
public:
    virtual void AS3Constructor(const Traits& ot, const Value& _this, unsigned argc, const Value* argv) const;
    VMAbcFile& GetFile() const { Script.GetPtr()->InitOnDemand(); return Script.GetPtr()->GetFile(); }
    const Abc::ClassInfo& GetClassInfo() const { return class_info; }

    SPtr<Instances::fl::GlobalObjectScript> Script;
    const Abc::ClassInfo& class_info;
};
}  // namespace InstanceTraits

inline Value::Value(Instances::Function* v) : Flags(kFunction) {
    Bonus.pWeakProxy = NULL;
    value.Raw.First = reinterpret_cast<uint64_t>(v);
    v->AddRef();
}

__forceinline void VM::AddFrame(const Value& invoker, VMAbcFile& file, Abc::MbiInd mbi_ind, const Value& _this, unsigned argc,
                                const Value* argv, bool discard_result, const ScopeStackType& saved_scope, const Traits& ot) {
    if (CallStack.GetSize() == 128) {
        ThrowError(VM::Error(VM::eStackOverflowError, *this));
    } else {
        CallFrame cf(invoker, file.GetVM(), file, mbi_ind, discard_result, saved_scope, &ot);
        cf.InitStackAndNamespace(file.GetVM());
        const Abc::File& abc = file.GetAbcFile();
        const Abc::MethodBodyInfo& mbi = abc.GetMethodBodyInfo(mbi_ind.Get());
        cf.SetupRegisters(abc.GetMethodInfo(mbi.method_info_ind), _this, argc, argv);

        if (IsException()) {
            cf.SetACopy();
        } else {
            CallStack.PushBack(cf);
        }
    }
}
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x142170af0
void Scaleform::GFx::AS3::InstanceTraits::UserDefined::AS3Constructor(const Traits& ot, const Value& _this, unsigned argc, const Value* argv) const {
    const Abc::MbiInd mbi_ind = GetFile().GetMethodBodyInfoInd(GetClassInfo().GetInstanceInitInd());
    const Traits& parent = *ot.pParent;
    GetVM().AddFrame(Value::GetUndefined(), GetFile(), mbi_ind, _this, argc, argv, true, parent.GetSavedScope(), parent);
}
}   // namespace f4m_142170af0
