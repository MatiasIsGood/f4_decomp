// src/f4staging/f4blk_142150000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14215a030
namespace f4m_14215a030 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14215a030
typedef __int64 ptrdiff_t;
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
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    struct ConstIterator
    {
        const C*    operator -> () const
        {
            return &pHash->E(Index).Value;
        }
        bool    IsEnd() const
        {
            return (pHash == 0) ||
                (pHash->pTable == 0) ||
                (Index > (SPInt)pHash->pTable->SizeMask);
        }
    public:
        ConstIterator(const SelfType* h, SPInt index)
            : pHash(h), Index(index)
        { }
    protected:
        const SelfType* pHash;
        SPInt           Index;
    };
    struct Iterator : public ConstIterator
    {
    public:
        Iterator(const SelfType* h, SPInt index)
            : ConstIterator(h, index)
        { }
    };
    template<class K>
    Iterator FindAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return Iterator(this, index);
        return Iterator(0, 0);
    }
    template<class K>
    ConstIterator FindAlt(const K& key) const    { return const_cast<SelfType*>(this)->FindAlt(key); }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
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
    C   First;
    U   Second;
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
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
public:
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    ConstIterator   Find(const C& key) const    { return mHash.FindAlt(key);  }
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
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    UInt32              HashFlags;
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
class ASString;
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
public:
    enum FlagConstants
    {
        Flag_HashMask       = 0x00FFFFFF,
        Flag_FlagMask       = 0xFF000000,
        Flag_Builtin        = 0x80000000,
        Flag_ConstData      = 0x40000000,
        Flag_StandardMember = 0x20000000,
        Flag_CaseInsensitive= 0x10000000,
        Flag_LengthIsSize   = 0x08000000,
        Flag_PathCheck      = 0x04000000,
        Flag_IsNotPath      = 0x02000000
    };
public:
    unsigned    GetHashFlags() const    { return pNode->HashFlags; }
    unsigned    GetHash() const         { return GetHashFlags() & Flag_HashMask; }
    ASStringNode*       GetNode() const    { return pNode; }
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
    bool        operator == (const ASString& str) const
    {
        return pNode == str.pNode;
    }
};
inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}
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
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode;  }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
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
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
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
    Object* GetObjectA() const
    {
        return value.VS._1.VObj;
    }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    bool Convert2Boolean() const;
    CheckResult Convert2String(ASString& result) const;
public:
    bool IsNull() const
    {
        const KindType k = GetKind();
        return (IsObject(k) || IsString(k)) && value.VS._1.VObj == 0;
    }
    static bool IsString(const KindType k) { return k == kString; }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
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
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        enum {
            DoNotEnumMask = 0x1,
        };
        DynAttrsKey(const ASString& name, UInt32 flags = 0)
            : Flags(flags)
            , Name(name)
        {}
        struct HashFunctor
        {
            UPInt operator()(const DynAttrsKey& key) const
            { return key.Name.GetHash(); }
        };
        bool operator == (const DynAttrsKey& other) const
        { return (Name == other.Name); }
        void SetDoNotEnum(bool v = true) const
        {
            Flags = (Flags & ~DoNotEnumMask) | (-static_cast<SInt32>(v) & DoNotEnumMask);
        }
    private:
        mutable UInt32  Flags;
        ASString        Name;
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const DynAttrsType* GetDynamicAttrs() const
    {
        return &DynAttrs;
    }
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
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
    public:
        static void setPropertyIsEnumerableProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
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
    void ThrowReferenceError(const Error& e);
    void FUN_1420d8800(const Error& e);
    void FUN_1420d83e0(const Error& e);
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void Object::setPropertyIsEnumerableProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
    {
        (ti);(result);
        if (argc < 1)
            return vm.FUN_1420d83e0(VM::Error(VM::eWrongArgumentCountError, vm    ));
        if (_this.IsObject() && !_this.IsNull())
        {
            const Value& name = argv[0];
            bool isEnum = true;
            StringManager& sm = vm.GetStringManager();
            ASString str_name = sm.CreateEmptyString();
            if (!name.Convert2String(str_name))
                return;
            if (argc > 1)
                isEnum = argv[1].Convert2Boolean();
            const DynAttrsType* da = _this.GetObjectA()->GetDynamicAttrs();
            if (da)
            {
                DynAttrsType::ConstIterator it = da->Find(str_name);
                if (it.IsEnd())
                {
                    return vm.ThrowReferenceError(VM::Error(VM::eWriteSealedError, vm
                        ));
                }
                else
                    it->First.SetDoNotEnum(!isEnum);
            }
        }
        else
        {
            return vm.FUN_1420d8800(VM::Error(VM::eConvertNullToObjectError, vm));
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
}   // namespace f4m_14215a030

// @f4 0x14215a260
#pragma push_macro("SF_INLINE")
namespace f4m_14215a260 {
// Scaleform GFx AS3: Number.prototype.toPrecision thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kNumber = 4 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Number(Number& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetNumber(Number v)
    {
        Release();
        SetKind(kNumber);
        VU t;
        t.VNumber = v;
        value = t;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

static SF_INLINE bool CoerceNumber(const Value& v, Value& result)
{
    Value::Number r;
    if (!v.Convert2Number(r))
        return false;
    result.SetNumber(r);
    return true;
}

class Number
{
public:
    static void AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

// src: PC_PDB_2019 0x14215a260
void Number::toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceNumber(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toPrecision(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_14215a260
#pragma pop_macro("SF_INLINE")

// @f4 0x14215a390
namespace f4m_14215a390 {
// src: PC_PDB_2019 0x14215a390

namespace Scaleform {
namespace GFx {

class ASString;
class ASStringNode {
    unsigned char pad_[0x18];
public:
    unsigned int RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    ASString(const ASString& other) : pNode(other.pNode) {}
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    void Append(const ASString& other);

private:
    ASString();
};

namespace AS3 {

class Value;
class Traits;
class StringManager;
namespace InstanceTraits { class Function; }

class VM {
public:
    unsigned char pad0_[0x10];
    StringManager* pStringManager;
    unsigned char pad1_[0x1d0];
    InstanceTraits::Function* pTraitsFunction;

    Traits& GetValueTraits(const Value& value) const;
};

struct ThunkInfo {
    unsigned char pad_[48];
};

class Traits {
    unsigned char pad0_[0x68];
public:
    unsigned char CodeFlags;
    unsigned char ReservedFlags : 6;
    unsigned char HighFlags : 2;
private:
    unsigned char pad1_[6];
public:
    unsigned int Kind;
private:
    unsigned char pad2_[4];
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual ASString GetName() const;
};

namespace InstanceTraits {

class Function : public Traits {
    unsigned char pad_[0x50];
public:
    Traits* pThunk;
    Traits* pThunkFunction;
    Traits* pMethodInd;
    ASString GetFunctionName(const Value& value) const;
};

class Thunk : public Traits {
public:
    ASString GetThunkName(const Value& value) const;
};

class ThunkFunction : public Traits {
public:
    ASString GetThunkName(const Value& value) const;
};

class MethodInd : public Traits {
public:
    ASString GetMethodIndName(const Value& value) const;
};

} // namespace InstanceTraits

class StringManager {
    unsigned char pad0_[0x98];
public:
    ASString String98;
    ASString StringA0;
};

class Value {
    unsigned char pad_[32];
public:
    void Assign(const ASString& str);
};

namespace Instances {
namespace fl {

class Object {
public:
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this,
                              Value& result, unsigned int argc, const Value* argv);
};

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl::Object::toStringProto(
    const ThunkInfo& ti, VM& vm, const Value& _this,
    Value& result, unsigned int argc, const Value* argv)
{
    Traits* pTraits = &vm.GetValueTraits(_this);
    ASString name = vm.pStringManager->String98;
    InstanceTraits::Function* pFn = vm.pTraitsFunction;
    ++name.pNode->RefCount;
    if (pTraits->Kind == 9 && (((unsigned char)~(unsigned char)(pTraits->CodeFlags >> 5)) & 1))
    {
        if (pTraits == pFn->pThunk)
            name.Append(static_cast<InstanceTraits::Thunk*>(pTraits)->GetThunkName(_this));
        else if (pTraits == pFn->pThunkFunction)
            name.Append(static_cast<InstanceTraits::ThunkFunction*>(pTraits)->GetThunkName(_this));
        else if (pTraits == pFn->pMethodInd)
            name.Append(static_cast<InstanceTraits::MethodInd*>(pTraits)->GetMethodIndName(_this));
        else
            name.Append(static_cast<InstanceTraits::Function*>(pTraits)->GetFunctionName(_this));
    }
    else
        name.Append(pTraits->GetName());
    name.Append(vm.pStringManager->StringA0);
    result.Assign(name);
}
}   // namespace f4m_14215a390

// @f4 0x14215a4a0
namespace f4m_14215a4a0 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl {
class uint;
} // namespace fl
} // namespace ClassTraits

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebd4f0;
extern void* DAT_142ec03d0[];
extern void* DAT_142ec0350[];
extern void* DAT_142ec0430[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of uint.
class uint : public InstanceTraits::CTraits {
public:
    uint(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ec0350;
        traitsType = 3;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of uint.
class uint : public Class {
public:
    uint(ClassTraits::Traits& traits) : Class(traits), MIN_VALUE(0), MAX_VALUE(0xffffffff)
    {
        vtable = DAT_142ec0430;
    }

    const uint32_t MIN_VALUE;
    const uint32_t MAX_VALUE;
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of uint.
class uint : public ClassTraits::Traits {
public:
    uint(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec03d0;
        traitsType = 3;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of uint.  src: PC_PDB_2019 0x14215a4a0
Pickable<Traits> uint::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) uint(vm, DAT_142ebd4f0));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::uint(vm, DAT_142ebd4f0));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::uint(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215a4a0

// @f4 0x14215a5c0
namespace f4m_14215a5c0 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl {
class Number;
} // namespace fl
} // namespace ClassTraits

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebcdf8;
extern void* DAT_142ec0070[];
extern void* DAT_142ebfff0[];
extern void* DAT_142ec00d0[];

// Special values of the number utilities: not-a-number, negative and positive infinity.
double FUN_1421ae900();
double FUN_1421ae8c0();
double FUN_1421ae920();

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of Number.
class Number : public InstanceTraits::CTraits {
public:
    Number(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ebfff0;
        traitsType = 4;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of Number.
class Number : public Class {
public:
    Number(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ec00d0;
        NaN = FUN_1421ae900();
        NEGATIVE_INFINITY = FUN_1421ae8c0();
        POSITIVE_INFINITY = FUN_1421ae920();
        MIN_VALUE = 2.2250738585072014e-308;
        MAX_VALUE = 1.7976931348623157e+308;
    }

    double NaN;
    double NEGATIVE_INFINITY;
    double POSITIVE_INFINITY;
    double MIN_VALUE;
    double MAX_VALUE;
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of Number.
class Number : public ClassTraits::Traits {
public:
    Number(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec0070;
        traitsType = 4;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Number.  src: PC_PDB_2019 0x14215a5c0
Pickable<Traits> Number::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Number(vm, DAT_142ebcdf8));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Number(vm, DAT_142ebcdf8));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Number(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14215a5c0

// @f4 0x14215a6f0
namespace f4m_14215a6f0 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215a6f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_14215a6f0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215a6f0* heap;
};

struct ClassTraits_14215a6f0;
struct InstanceTraits_14215a6f0;
struct Class_14215a6f0;

extern const char DAT_142ebd7f0;
extern const char DAT_142ec0e80;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215a6f0
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215a6f0(Machine_14215a6f0* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebd7f0);
        vtable = &DAT_142ec0e80;
    }

    static void* operator new(size_t size, Heap_14215a6f0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215a6f0*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215a6f0
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215a6f0(Machine_14215a6f0* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebd7f0);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_14215a6f0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215a6f0*) {}
};

// The class object itself.
struct Class_14215a6f0
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215a6f0(ClassTraits_14215a6f0* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_14215a6f0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215a6f0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215a6f0
{
    ClassTraits_14215a6f0* pointer;

    explicit TraitsPointer_14215a6f0(ClassTraits_14215a6f0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215a6f0 FUN_14215a6f0(Machine_14215a6f0* machine)
{
    Heap_14215a6f0* heap = machine->heap;

    TraitsPointer_14215a6f0 classTraits(new (heap) ClassTraits_14215a6f0(machine));

    InstanceTraits_14215a6f0* instanceTraits = new (heap) InstanceTraits_14215a6f0(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215a6f0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215a6f0

// @f4 0x14215a800
namespace f4m_14215a800 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215a800
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_14215a800
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215a800* heap;
};

struct ClassTraits_14215a800;
struct InstanceTraits_14215a800;
struct Class_14215a800;

extern const char DAT_142ebdb78;
extern const char DAT_142ec0ee0;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215a800
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215a800(Machine_14215a800* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdb78);
        vtable = &DAT_142ec0ee0;
    }

    static void* operator new(size_t size, Heap_14215a800* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215a800*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215a800
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215a800(Machine_14215a800* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdb78);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_14215a800* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215a800*) {}
};

// The class object itself.
struct Class_14215a800
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215a800(ClassTraits_14215a800* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_14215a800* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215a800*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215a800
{
    ClassTraits_14215a800* pointer;

    explicit TraitsPointer_14215a800(ClassTraits_14215a800* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215a800 FUN_14215a800(Machine_14215a800* machine)
{
    Heap_14215a800* heap = machine->heap;

    TraitsPointer_14215a800 classTraits(new (heap) ClassTraits_14215a800(machine));

    InstanceTraits_14215a800* instanceTraits = new (heap) InstanceTraits_14215a800(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215a800(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215a800

// @f4 0x14215a970
namespace f4m_14215a970 {
// src: PC_PDB_2019 0x14215a970
// Scaleform AS3 thunk for XMLList method 0 (a no-argument method returning a XMLList): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
struct XMLListLink14215a970
{
};

class XMLList : public Object, public XMLListLink14215a970
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl::XMLList::*XMLListMethod14215a970)(SPtr<Instances::fl::XMLList>& result);
extern XMLListMethod14215a970 DAT_14657df50;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl::XMLList, 0, SPtr<Instances::fl::XMLList> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl::XMLList* obj = reinterpret_cast<Instances::fl::XMLList*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::XMLList> > args(vm, result);
    (obj->*DAT_14657df50)(args.r);
}
}
}
}
}   // namespace f4m_14215a970

// @f4 0x14215aa20
namespace f4m_14215aa20 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215aa20
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_14215aa20
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215aa20* heap;
};

struct ClassTraits_14215aa20;
struct InstanceTraits_14215aa20;
struct Class_14215aa20;

extern const char DAT_142ebce88;
extern const char DAT_142ebeb80;
extern const char DAT_142ebeb00;
extern const char DAT_142ebebe0;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215aa20
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215aa20(Machine_14215aa20* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebce88);
        vtable = &DAT_142ebeb80;
    }

    static void* operator new(size_t size, Heap_14215aa20* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215aa20*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215aa20
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215aa20(Machine_14215aa20* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebce88);
        vtable = &DAT_142ebeb00;
    }

    static void* operator new(size_t size, Heap_14215aa20* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215aa20*) {}
};

// The class object itself.
struct Class_14215aa20
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215aa20(ClassTraits_14215aa20* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebebe0;
    }

    static void* operator new(size_t size, Heap_14215aa20* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215aa20*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215aa20
{
    ClassTraits_14215aa20* pointer;

    explicit TraitsPointer_14215aa20(ClassTraits_14215aa20* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215aa20 FUN_14215aa20(Machine_14215aa20* machine)
{
    Heap_14215aa20* heap = machine->heap;

    TraitsPointer_14215aa20 classTraits(new (heap) ClassTraits_14215aa20(machine));

    InstanceTraits_14215aa20* instanceTraits = new (heap) InstanceTraits_14215aa20(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215aa20(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215aa20

// @f4 0x14215ab10
namespace f4m_14215ab10 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;
class Value;

extern "C" void FUN_1420c6890(Value* value);

namespace Instances
{
namespace fl
{
class __multiple_inheritance XML;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Value() {}

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
        return *this;
    }

    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    Object* GetObject() const { return value.VS.first.VObj; }

    static const Value& GetUndefined();

private:
    enum Kind { kKindMask = 0x1f, kLastPrimitive = 9 };

    void AddRef() const
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    union V1U
    {
        long VInt;
        Object* VObj;
    };
    struct VStruct
    {
        V1U first;
        uint64_t second;
    };
    union VU
    {
        VStruct VS;
        uint64_t words[2];
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class T, int N, class R, class A>
struct ThunkFunc1
{
    static void FUN_14215ab10(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl::XML::*DAT_14657df60)(Value&, const Value&);

// src: PC_PDB_2019 0x14215b0d0
template<>
void ThunkFunc1<Instances::fl::XML, 1, Value const, Value const&>::FUN_14215ab10(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl::XML* instance = reinterpret_cast<Instances::fl::XML*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*DAT_14657df60)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace f4m_14215ab10

// @f4 0x14215ac50
namespace f4m_14215ac50 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215ac50
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_14215ac50
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215ac50* heap;
};

struct ClassTraits_14215ac50;
struct InstanceTraits_14215ac50;
struct Class_14215ac50;

extern const char DAT_142ebdbd8;
extern const char DAT_142ec0f40;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215ac50
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215ac50(Machine_14215ac50* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdbd8);
        vtable = &DAT_142ec0f40;
    }

    static void* operator new(size_t size, Heap_14215ac50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215ac50*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215ac50
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215ac50(Machine_14215ac50* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdbd8);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_14215ac50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215ac50*) {}
};

// The class object itself.
struct Class_14215ac50
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215ac50(ClassTraits_14215ac50* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_14215ac50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215ac50*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215ac50
{
    ClassTraits_14215ac50* pointer;

    explicit TraitsPointer_14215ac50(ClassTraits_14215ac50* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215ac50 FUN_14215ac50(Machine_14215ac50* machine)
{
    Heap_14215ac50* heap = machine->heap;

    TraitsPointer_14215ac50 classTraits(new (heap) ClassTraits_14215ac50(machine));

    InstanceTraits_14215ac50* instanceTraits = new (heap) InstanceTraits_14215ac50(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215ac50(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215ac50

// @f4 0x14215ad60
namespace f4m_14215ad60 {
// src: PC_PDB_2019 0x14215ad60
// Scaleform AS3 thunk for XMLList method 2 (a no-argument method returning an int): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result (0 until set) and, unless the
// VM is handling an exception, boxes the value into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class __multiple_inheritance XMLList;
}
}

typedef void (Instances::fl::XMLList::*XMLListNumberMethod14215ad60)(long& result);
extern XMLListNumberMethod14215ad60 DAT_14657df70;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class Value
{
public:
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl::XMLList, 2, long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                      unsigned int argc, const Value* argv)
{
    Instances::fl::XMLList* obj = reinterpret_cast<Instances::fl::XMLList*>(_this.GetObject());
    UnboxArgV0<long> args(vm, result);
    (obj->*DAT_14657df70)(args.r);
}
}
}
}
}   // namespace f4m_14215ad60

// @f4 0x14215add0
namespace f4m_14215add0 {
// src: PC_PDB_2019 0x14215add0
// Scaleform AS3 thunk for Domain method 0 (one ByteArray argument, result written straight into the result value):
// coerces the argument to a ByteArray (null when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kKindMask = 0x1f,
        kWeakRef = 0x200
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kUndefined = 0
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl
{
class __multiple_inheritance Domain;
}
namespace fl_utils
{
class ByteArray;
}
}

extern const TypeInfo DAT_142ee1c10;   // the ByteArray class's type info

typedef void (Instances::fl::Domain::*DomainMethod14215add0)(const Value& result,
                                                             Instances::fl_utils::ByteArray* a0);
extern DomainMethod14215add0 DAT_14657e210;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, DAT_142ee1c10, argv[0], a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl::Domain, 0, const Value, Instances::fl_utils::ByteArray*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl::Domain* self = reinterpret_cast<Instances::fl::Domain*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl_utils::ByteArray*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_utils::ByteArray*>(0));
    if (!vm.IsException())
        (self->*DAT_14657e210)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_14215add0

// @f4 0x14215ae80
namespace f4m_14215ae80 {
// src: PC_PDB_2019 0x14215ae80
// Scaleform AS3 thunk for XML method 0 (a no-argument method returning a XMLList): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
struct XMLLink14215ae80
{
};

class XML : public Object, public XMLLink14215ae80
{
};
}
}

namespace Instances
{
namespace fl
{
class XMLList : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl::XML::*XMLMethod14215ae80)(SPtr<Instances::fl::XMLList>& result);
extern XMLMethod14215ae80 DAT_14657dc60;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl::XML, 0, SPtr<Instances::fl::XMLList> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl::XML* obj = reinterpret_cast<Instances::fl::XML*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::XMLList> > args(vm, result);
    (obj->*DAT_14657dc60)(args.r);
}
}
}
}
}   // namespace f4m_14215ae80

// @f4 0x14215af30
namespace f4m_14215af30 {
// src: PC_PDB_2019 0x14215af30
// Scaleform AS3 thunk for Domain method 1 (a no-argument method returning a Domain): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
struct DomainLink14215af30
{
};

class Domain : public Object, public DomainLink14215af30
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl::Domain::*DomainMethod14215af30)(SPtr<Instances::fl::Domain>& result);
extern DomainMethod14215af30 DAT_14657e220;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl::Domain, 1, SPtr<Instances::fl::Domain> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl::Domain* obj = reinterpret_cast<Instances::fl::Domain*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Domain> > args(vm, result);
    (obj->*DAT_14657e220)(args.r);
}
}
}
}
}   // namespace f4m_14215af30

// @f4 0x14215afe0
namespace f4m_14215afe0 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_14215afe0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_14215afe0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_14215afe0* heap;
};

struct ClassTraits_14215afe0;
struct InstanceTraits_14215afe0;
struct Class_14215afe0;

extern const char DAT_142ebddc0;
extern const char DAT_142ec0fa0;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_14215afe0
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_14215afe0(Machine_14215afe0* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebddc0);
        vtable = &DAT_142ec0fa0;
    }

    static void* operator new(size_t size, Heap_14215afe0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215afe0*) {}
};

// Instance traits of this class.
struct InstanceTraits_14215afe0
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_14215afe0(Machine_14215afe0* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebddc0);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_14215afe0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215afe0*) {}
};

// The class object itself.
struct Class_14215afe0
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_14215afe0(ClassTraits_14215afe0* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_14215afe0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_14215afe0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_14215afe0
{
    ClassTraits_14215afe0* pointer;

    explicit TraitsPointer_14215afe0(ClassTraits_14215afe0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_14215afe0 FUN_14215afe0(Machine_14215afe0* machine)
{
    Heap_14215afe0* heap = machine->heap;

    TraitsPointer_14215afe0 classTraits(new (heap) ClassTraits_14215afe0(machine));

    InstanceTraits_14215afe0* instanceTraits = new (heap) InstanceTraits_14215afe0(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_14215afe0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_14215afe0
