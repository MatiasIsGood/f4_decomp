// src/f4staging/f4blk_142170000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <new>

// @f4 0x1421712a0
namespace f4m_1421712a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421712a0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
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
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    enum MemReportType
    {
        MemReportBrief,
        MemReportFull,
        MemReportFileSummary,
        MemReportHeapDetailed
    };
public:
    void  MemReport(class StringBuffer& buffer, MemReportType detailed, bool xmlFormat = false);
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
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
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
class String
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
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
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
class RefCountImpl : public RefCountImplCore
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
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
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
    CheckResult(bool r)
        : Result(r)
    {
    }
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
    Value() : Flags(kUndefined)
    {
    }
    ~Value()
    {
        Release();
    }
public:
    template <typename OT>
    Value(Pickable<OT> v) : Flags(0) { FUN_1420be410(v); }
public:
    void Assign(const Value& other);
    void Assign(const ASString& v);
public:
    Value& operator =(const Value& other) { Assign(other); return *this; }
    Value& operator =(const ASString& v) { Assign(v); return *this; }
public:
    template <typename OT>
    void FUN_1420be410(Pickable<OT> v) { FUN_1420be410(v.GetPtr()); }
    void FUN_1420be410(Object* v);
public:
    void SetUndefined()
    {
        Release();
        SetKind(kUndefined);
    }
    void SetSInt32(SInt32 v)
    {
        Release();
        SetKind(kInt);
        value = v;
    }
public:
    SInt32 AsInt() const
    {
        return value;
    }
    Object* GetObjectA() const
    {
        return value.VS._1.VObj;
    }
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
    static bool IsUndefined(const KindType k) { return k == kUndefined; }
    bool IsUndefined() const { return IsUndefined(GetKind()); }
    static bool IsObject(const KindType k) { return k > kNamespace && k < kThunkClosure; }
    bool IsObject() const { return IsObject(GetKind()); }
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
    inline
    void SetKind(KindType v)
    {
        Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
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
bool IsXMLObject(Object* obj);
inline
bool IsXMLObject(const Value& v) { return v.IsObject() && IsXMLObject(v.GetObjectA()); }
bool IsXMLListObject(Object* obj);
inline
bool IsXMLListObject(const Value& v) { return v.IsObject() && IsXMLListObject(v.GetObjectA()); }
enum Boolean3 { undefined3, true3, false3 };
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(class GlobalSlotIndex ind);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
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
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class TraitTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasCode : public HasTraits
{
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyInfo : public HasTraits
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
public:
    enum
    {
        aReadOnlyOffset     = 0,
        aDontEnumOffset     = 1,
        aDontDeleteOffset   = 2,
        aInternalOffset     = 3,
        aCppBindingOffset   = 4,
        aBindingTypeOffset  = 5,
        aValueIndOffset     = 9
    };
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << aReadOnlyOffset,
        aDontEnum   = 1 << aDontEnumOffset,
        aDontDelete = 1 << aDontDeleteOffset,
        aInternal   = 1 << aInternalOffset,
        aCppBinding = 1 << aCppBindingOffset
    };
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class Multiname
{
};
class PropRef
{
};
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
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End, Traits_ByteArray, Traits_Vector_int, Traits_Vector_uint, Traits_Vector_double, Traits_Vector_String
};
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
public:
    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
    virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    virtual void GetDescendants(Instances::fl::XMLList& list, const Multiname& prop_name);
    virtual CheckResult DeleteProperty(const Multiname& prop_name);
    virtual void Call(const Value& _this, Value& result, unsigned argc, const Value* const argv);
    virtual CheckResult ExecutePropertyUnsafe(const Multiname& prop_name, Value& result, unsigned argc, const Value* argv);
    virtual void AS3Constructor(unsigned argc, const Value* argv);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false) = 0;
    virtual void InitInstance(bool  = false) ;
public:
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v,
        SlotInfo::Attribute a = SlotInfo::aNone);
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
public:
    virtual PropRef FindDynamicSlot(const Multiname& mn);
public:
    virtual const SlotInfo* InitializeOnDemand(
        const SlotInfo* si,
        const ASString& name,
        const Instances::fl::Namespace& ns,
        UPInt& index);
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
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class XMLSupport : public GASRefCountBase
{
};
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
};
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
namespace Instances
{
    namespace fl
    {
        class XMLAttr;
    }
}
class NamespaceArray
{
};
namespace Instances { namespace fl
{
    class XML : public Instances::fl::Object
    {
    public:
        typedef ArrayLH<SPtr<Namespace> > NamespaceH;
        enum Kind {kNone, kElement, kText, kComment, kInstruction, kAttr};
    public:
        bool Matches(const Multiname& prop_name) const;
    public:
        virtual const NamespaceH* GetInScopeNamespaces() const;
        virtual void AddInScopeNamespace(const Namespace& ns);
        virtual void AppendChild(const SPtr<XML>& child);
        virtual CheckResult AppendChild(const Value& child);
        virtual void ToString(StringBuffer& buf, SInt32 ident);
        virtual void ToXMLString(StringBuffer& buf, SInt32 ident, const NamespaceArray* ancestorNamespaces, const NamespaceArray* usedNotDeclared);
        virtual Kind GetKind() const;
        virtual Boolean3 EqualsInternal(const XML& other);
        virtual bool HasSimpleContent() const;
        virtual bool HasOwnProperty(const ASString& p);
        virtual const ASString& GetName() const;
        virtual const Namespace& GetNamespace() const;
        virtual void SetNamespace(Namespace& ns);
        virtual void SetNamespace2(Namespace& ns);
        virtual Namespace& GetCurrNamespace() const;
        virtual Pickable<XML> DeepCopy(XML* parent);
        virtual void GetChildren(Instances::fl::XMLList& list, const Multiname& prop_name);
        virtual CheckResult GetChildIndex(UPInt& ind) const;
        virtual CheckResult InsertChildAt(UPInt pos, const Value& child);
        virtual CheckResult InsertChildAfter(const Value& child1, const Value& child2);
        virtual CheckResult InsertChildBefore(const Value& child1, const Value& child2);
        virtual void DeleteChildren(XML* child);
        virtual void DeleteByIndex(UPInt ind);
        virtual void GetChildren(Instances::fl::XMLList& list, Kind k, const ASString* name = 0);
    protected:
        ASString    Text;
        SPtr<XML>   Parent;
    };
}}
namespace Instances { namespace fl
{
    class XMLElement : public XML
    {
    public:
        CheckResult Replace(UPInt ind, const Value& value);
        virtual CheckResult AS3Replace(const Multiname& prop_name, const Value& value);
    private:
        SPtr<Namespace>         Ns;
        NamespaceH              Namespaces;
        ArrayLH<SPtr<XMLAttr> > Attrs;
        ArrayLH<SPtr<XML> >     Children;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        Pickable<XMLList> DeepCopy(XML* parent);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    CheckResult XMLElement::AS3Replace(const Multiname& prop_name, const Value& value)
    {
        VM& vm = GetVM();
        Value c;
        if (IsXMLObject(value))
            c = Value(static_cast<XML*>(value.GetObjectA())->DeepCopy(0));
        else if (IsXMLListObject(value))
            c = Value(static_cast<XMLList*>(value.GetObjectA())->DeepCopy(0));
        else
        {
            ASString s = vm.GetStringManager().CreateEmptyString();
            if (!value.Convert2String(s))
                return false;
            c = s;
        }
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
            return Replace(ind, c);
        Value i;
        i.SetUndefined();
        for (UPInt j = Children.GetSize(); j > 0; --j)
        {
            const UPInt k = j - 1;
            XML* child = Children[k];
            if (child->Matches(prop_name))
            {
                if (!i.IsUndefined())
                    DeleteByIndex(i.AsInt());
                i.SetSInt32(static_cast<SInt32>(k));;
            }
        }
        bool result = true;
        if (!i.IsUndefined())
            result = Replace(i.AsInt(), c);
        return result;
    }
}}
}}}
}   // namespace f4m_1421712a0

// @f4 0x142171890
namespace f4m_142171890 {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned long UInt32;

    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }
        SPInt FindLastChar(char c, UPInt initialPos = ~UPInt(0)) const;
        StringDataPtr GetTrimLeft(UPInt size) const
        {
            const UPInt lsize = Alg::Min(Size, size);
            return StringDataPtr(pStr + lsize, Size - lsize);
        }

        const char* pStr;
        UPInt Size;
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
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        enum AddRefType { AddRef };
        Pickable(T* p, AddRefType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }
        T* GetPtr() const { return pV; }

        T* pV;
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

        class ASConstString
        {
        public:
            ASConstString(ASStringNode* pnode) : pNode(pnode) {}

            UPInt GetSize() const { return pNode->Size; }
            bool IsEmpty() const { return GetSize() == 0; }
            const char* ToCStr() const { return pNode->pData; }
            ASStringNode* SubstringNode(int start, int end) const;

            ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode) { pNode->AddRef(); }
            ASString(const ASString& src) : ASConstString(src.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASString Substring(int start, int end) const { return ASString(SubstringNode(start, end)); }
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, UInt32 stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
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
                void* unk00[4];
                unsigned RefCount;
            };

            // AS3 smart pointer: a set low bit marks a pointer that holds no reference
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& operator=(Pickable<T> v);
                // SPtr<T>::SetPtr: the symbol map only names the identical-code-folded SPtr<GASRefCountBase> copy
                SPtr& FUN_1420d1930(T* p);
                SPtr& operator=(T* p) { return FUN_1420d1930(p); }
                SPtr& SetPtr(T* p);
                SPtr& Pick(T* p)
                {
                    if (p != pObject)
                    {
                        Release();
                        pObject = p;
                    }
                    return *this;
                }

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class NamespaceSet : public GASRefCountBase
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public GASRefCountBase
                    {
                    };
                }
            }

            class Traits
            {
            public:
                // Traits flag bit 5 clear: an instance (not a class) traits
                bool IsInstanceTraits() const { return ((unsigned char)~(unsigned char)((unsigned __int64)Flags >> 5) & 1) != 0; }
                enum { Traits_QName = 12 };
                int GetTraitsType() const { return TraitsType; }

                void* unk00[14];
                __int64 Flags;
                int TraitsType;
            };

            // stand-in: only the traits pointer is reached here
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }

                void* unk00[5];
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
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                Value() : Flags(kUndefined), Bonus() {}

                static const Value& GetUndefined();

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsObject() const { return GetKind() >= kObject && GetKind() <= kThunkFunction; }
                bool IsNull() const { return (IsObject() || IsString()) && value.VS.p1 == 0; }
                bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
                // object-kind test written as a switch (compiles to add eax,-0xc)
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
                Object* GetObject() const { return (Object*)value.VS.p1; }
                void AssignUnsafe(const Value& other);
                // copies other without an AddRef; other is left as is
                void PickUnsafe(const Value& other)
                {
                    Flags = other.Flags;
                    Bonus = other.Bonus;
                    value = other.value;
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                void Release()
                {
                    if (IsWeakRef())
                    {
                        WeakProxy* p = Bonus.pWeakProxy;
                        if (--p->RefCount == 0)
                            DAT_146577eb0->Free(p);
                        Flags &= ~(0x1Fu | 0x200u);
                        Bonus.pWeakProxy = 0;
                        value.VS.p1 = 0;
                        value.VS.p2 = 0;
                    }
                    else
                        ReleaseInternal();
                }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                void ReleaseIfRefCounted()
                {
                    if (IsRefCounted())
                        Release();
                }

            private:
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(value.VS.p1); }
                __declspec(noalias) void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                unsigned Flags;
                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };
        }
    }
}

// Value::GetUndefined()::v, its init guard and its atexit destructor thunk (unnamed in the symbol map)
extern Scaleform::GFx::AS3::Value DAT_146577d08;
extern unsigned int DAT_146577d28;
void __cdecl FUN_142c01110();

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            inline const Value& Value::GetUndefined()
            {
                if (!(DAT_146577d28 & 1))
                {
                    DAT_146577d28 |= 1;
                    ::new (&DAT_146577d08) Value();
                    atexit(FUN_142c01110);
                }
                return DAT_146577d08;
            }

            namespace Abc
            {
                enum NamespaceKind
                {
                    NS_Public = 0
                };

                enum MultinameKind
                {
                    MN_QName = 0,
                    MN_RTNS = 2,
                    MN_RTName = 4,
                    // set when the name was written with a leading '@'
                    MN_Attr = 8
                };
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Namespace
                    {
                    public:
                        Pickable<Instances::fl::Namespace> MakeInternedInstance(Abc::NamespaceKind kind, const ASString& uri, const Value& prefix);
                    };
                }
            }

            namespace ClassTraits
            {
                namespace fl
                {
                    // stand-in: only the instance traits pointer is reached here
                    class Namespace
                    {
                    public:
                        InstanceTraits::fl::Namespace& GetInstanceTraits() const { return *ITraits; }

                        void* unk00[25];
                        InstanceTraits::fl::Namespace* ITraits;
                    };
                }
            }

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct TypeInfo
            {
                void* unk00[2];
                const char* Name;
                const char* PkgName;
            };

            class VMAppDomain;
            class Multiname;

            namespace ClassTraits
            {
                class Traits;
            }

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                ClassTraits::fl::Namespace& GetClassTraitsNamespace() const { return *TraitsNamespace.pObject; }
                Pickable<Instances::fl::Namespace> MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const;
                const ClassTraits::Traits* Resolve2ClassTraits(const Multiname& mn, VMAppDomain& appDomain);
                VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

                enum ErrorID
                {
                    eInvalidArgumentError = 1508
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                bool IsException() const { return HandleException; }
                // ThrowRangeError and friends are folded into this name in the symbol map
                void ThrowUninitializedError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[18];
                bool HandleException;
                void* unkb0[30];
                VMAppDomain* CurrentDomain;
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[6];
                SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
            };

            inline Pickable<Instances::fl::Namespace> MakePickable(Instances::fl::Namespace* p)
            {
                if (p)
                    p->AddRef();
                return Pickable<Instances::fl::Namespace>(p);
            }

            inline Pickable<Instances::fl::Namespace> VM::MakeInternedNamespace(Abc::NamespaceKind kind, const ASString& uri) const
            {
                if (uri.IsEmpty())
                    return Pickable<Instances::fl::Namespace>(&GetPublicNamespace(), Pickable<Instances::fl::Namespace>::AddRef);
                InstanceTraits::fl::Namespace& itr = GetClassTraitsNamespace().GetInstanceTraits();
                return itr.MakeInternedInstance(kind, uri, Value::GetUndefined());
            }

            namespace Abc
            {
                class Multiname
                {
                public:
                    int GetKind() const { return Kind; }
                    int GetNameInd() const { return NameIndex; }
                    int GetNamespaceInd() const { return NamespaceIndex; }
                    bool IsAnyType() const { return Kind == MN_QName && NameIndex == 0 && NamespaceIndex == 0; }

                    int NamespaceIndex;
                    int NamespaceSetIndex;
                    int NameIndex;
                    int Kind;
                };
            }

            // stand-in: the value stack keeps a pointer to its top value
            class VSBase
            {
            public:
                Value& Top() const { return *pCurrent; }
                __forceinline void PopBack()
                {
                    Top().ReleaseIfRefCounted();
                    --pCurrent;
                }
                // drops the top without releasing it (its reference was picked)
                __forceinline void Drop() { --pCurrent; }

                Value* pCurrent;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the local name and the namespace are reached here
                    class QName : public AS3::Object
                    {
                    public:
                        const ASString& GetLocalName() const { return LocalName; }
                        Namespace* GetNamespace() const { return pNamespace; }

                        void* unk30[2];
                        ASString LocalName;
                        Namespace* pNamespace;
                    };
                }
            }

            class VMFile
            {
            public:
                ASString GetInternedString(UPInt ind);
                Instances::fl::Namespace& GetInternedNamespace(UPInt ind);
                NamespaceSet& GetInternedNamespaceSet(UPInt ind);
            };

            class Multiname
            {
            public:
                Multiname(VM& vm, const Value& v);
                void PickRTNameUnsafe(VSBase& vs);

                __forceinline void PostProcessName()
                {
                    if (Name.IsString())
                    {
                        const ASString str = Name.AsString();
                        if (!str.IsEmpty() && str.ToCStr()[0] == '@')
                        {
                            Kind |= Abc::MN_Attr;
                            ASStringNode* node = str.SubstringNode(1, (int)str.GetSize());
                            node->AddRef();
                            {
                                ASStringNode* view = node;
                                Name.Assign(reinterpret_cast<const ASString&>(view));
                            }
                            node->Release();
                        }
                    }
                }

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            inline bool IsQNameObject(const Value& v)
            {
                return v.IsObjectKind() && v.GetObject() && v.GetObject()->GetTraits().GetTraitsType() == Traits::Traits_QName &&
                       v.GetObject()->GetTraits().IsInstanceTraits();
            }


            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class TraitsVM
            {
            public:
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    class XMLList;

                    // stand-in: vtable slot 54 collects the matching attributes into a list
                    class XML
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
                        virtual void vfb8();
                        virtual void vfc0();
                        virtual void vfc8();
                        virtual void vfd0();
                        virtual void vfd8();
                        virtual void vfe0();
                        virtual void vfe8();
                        virtual void vff0();
                        virtual void vff8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void vf120();
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void vf160();
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual void vf180();
                        virtual void vf188();
                        virtual void vf190();
                        virtual void vf198();
                        virtual void vf1a0();
                        virtual void vf1a8();
                        virtual CheckResult GetAttributes(const Multiname& prop_name, XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }
                        Pickable<XMLList> MakeXMLListInstance(const Multiname& prop_name);
                        void AS3attribute(SPtr<XMLList>& result, const Value& arg);

                        void* unk08[4];
                        TraitsVM* pTraits;
                    };
                }
            }

            // src: PC_PDB_2019 0x142171890
            void Instances::fl::XML::AS3attribute(SPtr<XMLList>& result, const Value& arg)
            {
                VM& vm = GetVM();
                if (arg.IsNullOrUndefined())
                    return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));

                Multiname mn(vm, arg);
                mn.Kind |= Abc::MN_Attr;
                if (vm.IsException())
                    return;

                result = MakeXMLListInstance(mn);
                GetAttributes(mn, result.pObject);
            }
        }
    }
}
}   // namespace f4m_142171890

// @f4 0x142171a00
namespace f4m_142171a00 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap;
struct ArrayDefaultPolicy { UPInt Capacity; };

template<class T> class Pickable
{
public:
    Pickable(T* p) : pV(p) {}
private:
    T* pV;
};

template<class T, int SID, class SizePolicy> class ArrayLH
{
public:
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
private:
    struct ArrayData
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    } Data;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

template<int Stat> class RefCountCollector;

template<int Stat> class RefCountBaseGC
{
public:
    enum { Mask_RefCount = 0x3FFFFF };

    void Release()
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    void* pVtbl;                        // virtual table, slots declared in the derived classes
    RefCountCollector<Stat>* pCollector;
    RefCountBaseGC* pNext;
    RefCountBaseGC* pPrev;
    unsigned RefCount;
};

typedef RefCountBaseGC<328> GASRefCountBase;

template<class T> class SPtr
{
public:
    ~SPtr()
    {
        if (pObject && (reinterpret_cast<UPInt>(pObject) & 1) == 0)
            pObject->Release();
    }

    SPtr& operator=(Pickable<T> other);

    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kNamespace = 9,
        kFunction = 10,
        kObject = 12,
        kClass = 13,
        kThunkFunction = 14,
        kVTableIndFunction = 15
    };
    enum { kKindMask = 0x1f };

    ~Value()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    KindType GetKind() const { return (KindType)(Flags & kKindMask); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsNullable() const
    {
        KindType k = GetKind();
        return (k >= kObject && k <= kVTableIndFunction) || k == kFunction;
    }
    bool IsNull() const { return IsNullable() && value.VObj == 0; }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    union Extra { void* pWeakProxy; } Bonus;
    struct VU
    {
        void* VObj;
        void* pExtra;  // second word, meaning unknown here
    } value;
};

class VM;

namespace Instances { namespace fl {
class Namespace : public GASRefCountBase {};
}}

class Multiname
{
public:
    Multiname(VM& vm, const Value& v);

    void SetAttr() { Kind |= 8; }  // attribute bit of the name kind

private:
    int Kind;
    SPtr<Instances::fl::Namespace> Obj;
    Value Name;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

private:
    void* pVtbl;                    // virtual table, not used here
    unsigned __int64 uiUnknown08;   // meaning unknown
    unsigned __int64 uiUnknown10;   // meaning unknown
    unsigned __int64 uiUnknown18;   // meaning unknown
    unsigned __int64 uiUnknown20;   // meaning unknown
    unsigned __int64 uiUnknown28;   // meaning unknown
    unsigned __int64 uiUnknown30;   // meaning unknown
    unsigned __int64 uiUnknown38;   // meaning unknown
    unsigned __int64 uiUnknown40;   // meaning unknown
    unsigned __int64 uiUnknown48;   // meaning unknown
    unsigned __int64 uiUnknown50;   // meaning unknown
    unsigned __int64 FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    int TraitsType;
    VM* pVM;
};

class VM
{
public:
    enum ErrorID
    {
        eInvalidArgumentError = 1508   // reasoned name from the AS3 error list: invalid argument value
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }
    void ThrowUninitializedError(const Error& e);

    virtual ~VM();

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    class StringManager* pStringManagerRef;  // a reference in the real class
    void* GC;                                // GCGuard, meaning unknown here
    class FlashUI* pUI;                      // a reference in the real class
    int InInitializer;
    MemoryHeap* MHeap;
    void* XMLSupport_;
    struct ValueStack
    {
        Value* pCurrent;
        unsigned __int64 uiUnknown08;  // meaning unknown
        unsigned __int64 uiUnknown10;  // meaning unknown
        unsigned __int64 uiUnknown18;  // meaning unknown
    } OpStack;
    struct ValueRegisterFile
    {
        unsigned __int64 uiUnknown00;  // meaning unknown
        unsigned __int64 uiUnknown08;  // meaning unknown
        unsigned __int64 uiUnknown10;  // meaning unknown
        unsigned __int64 uiUnknown18;  // meaning unknown
        unsigned __int64 uiUnknown20;  // meaning unknown
    } RegisterFile;
    struct ValueArrayDH
    {
        Value* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
        MemoryHeap* pHeap;
    } ScopeStack;
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class Object : public GASRefCountBase
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

private:
    Traits* pTraits;
    void* pDynamicAttributeTable;
    void* pUserData;
};

namespace Instances { namespace fl {

class XMLList;

class XML : public Object
{
public:
    // Slots 0 to 53 are placeholders, not used here.
    virtual void UnknownVirtual000();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual CheckResult GetProperty(const Multiname& prop_name, XMLList& list);
};

class XMLList : public Object
{
public:
    void AS3attribute(SPtr<XMLList>& result, const Value& arg);
    Pickable<XMLList> MakeInstance(const Multiname& prop_name);

private:
    SPtr<Object> TargetObject;
    ASStringNode* TargetProperty;
    SPtr<Namespace> TargetNamespace;
    ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
};

// src: PC_PDB_2019 0x142171a00
void XMLList::AS3attribute(SPtr<XMLList>& result, const Value& arg)
{
    VM& vm = GetVM();

    if (arg.IsNullOrUndefined())
        return vm.ThrowUninitializedError(VM::Error(VM::eInvalidArgumentError, vm));

    Multiname prop_name(vm, arg);
    prop_name.SetAttr();
    if (vm.IsException())
        return;

    result = MakeInstance(prop_name);

    const UPInt size = List.GetSize();
    for (UPInt i = 0; i < size; ++i)
    {
        if (!List[i]->GetProperty(prop_name, *result))
            return;
    }
}

}} // namespace Instances::fl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142171a00

// @f4 0x142171c50
namespace f4m_142171c50 {
// Scaleform::GFx::AS3::Instances::fl::XMLList vftable (unnamed in the symbol map)
extern const void* const DAT_142ec25a0[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }

        T* pV;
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

            ASStringNode* GetNode() const { return pNode; }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
            ASString GetNullString() { return ASString(&NullStringNode); }

            void* unk00[8];
            ASStringNode EmptyStringNode;
            ASStringNode NullStringNode;
        };
    }

    template <class T, int SID>
    struct AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        ArrayDefaultPolicy() : Capacity(0) {}

        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) {}

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        ArrayData() : ArrayDataBase<T, Allocator, SizePolicy>() {}

        void Append(const T* const other, UPInt count);
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        const T* GetDataPtr() const { return Data.Data; }
        void Append(const T* other, UPInt count) { Data.Append(other, count); }

        ArrayLH() : Data() {}

        ArrayData<T, AllocatorLH<T, SID>, SizePolicy> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            // GC ref-counted base: the count shares its dword with GC flag bits
            template <int Stat>
            class RefCountBaseGC
            {
            public:
                enum
                {
                    Mask_RefCount = 0x3FFFFF
                };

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
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                SPtr& SetPtr(T* p);
                SPtr& operator=(const Pickable<T>& v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }
                T* operator->() const { return pObject; }
                T* GetPtr() const { return pObject; }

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
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace : public RefCountBaseGC<328>
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            class XMLSupport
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
                virtual InstanceTraits::Traits& GetITraitsXMLList() const;
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            // stand-in: traits keep the VM pointer at 0x80
            class Traits
            {
            public:
                void* Alloc() const;
                VM& GetVM() const { return *pVM; }

                void* unk00[16];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // stand-in: the instance base; its constructor is out of line and the
            // derived constructor stores its own vftable by hand
            class Instance : public RefCountBaseGC<328>
            {
            public:
                Instance(InstanceTraits::Traits& t);

                InstanceTraits::Traits& GetInstanceTraits() const { return *pTraits; }
                VM& GetVM() const { return pTraits->GetVM(); }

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
                        Object(InstanceTraits::Traits& t) : Instance(t) {}
                        // the derived class passes its vftable (unnamed in the symbol map)
                        Object(InstanceTraits::Traits& t, const void* const* vt) : Instance(t) { vfptr = vt; }
                    };

                    class XMLList;

                    // stand-in: vtable slot 26 returns the node kind
                    class XML
                    {
                    public:
                        enum Kind
                        {
                            kElement = 1
                        };

                        virtual void vf000();
                        virtual void vf008();
                        virtual void vf010();
                        virtual void vf018();
                        virtual void vf020();
                        virtual void vf028();
                        virtual void vf030();
                        virtual void vf038();
                        virtual void vf040();
                        virtual void vf048();
                        virtual void vf050();
                        virtual void vf058();
                        virtual void vf060();
                        virtual void vf068();
                        virtual void vf070();
                        virtual void vf078();
                        virtual void vf080();
                        virtual void vf088();
                        virtual void vf090();
                        virtual void vf098();
                        virtual void vf0a0();
                        virtual void vf0a8();
                        virtual void vf0b0();
                        virtual void vf0b8();
                        virtual void vf0c0();
                        virtual void vf0c8();
                        virtual Kind GetKind() const;
                        virtual void vf0d8();
                        virtual void vf0e0();
                        virtual void vf0e8();
                        virtual void vf0f0();
                        virtual void vf0f8();
                        virtual void vf100();
                        virtual void vf108();
                        virtual void vf110();
                        virtual void vf118();
                        virtual void CollectChildren(XMLList* list, int kind, const ASString* name);
                        virtual void vf128();
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);

                        VM& GetVM() const { return pTraits->GetVM(); }

                        void* unk08[4];
                        Traits* pTraits;

                    };

                    class XMLList : public Object
                    {
                    public:
                        XMLList(InstanceTraits::Traits& t) : Object(t, DAT_142ec25a0), TargetProperty(0)
                        {
                        }

                        void SetTargetProperty(const ASString& tprop)
                        {
                            if (TargetProperty)
                                TargetProperty->Release();
                            TargetProperty = tprop.GetNode();
                            TargetProperty->AddRef();
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t, Object& tobj, const ASString& tprop, Namespace& tns)
                        {
                            XMLList* p = new (t.Alloc()) XMLList(t);
                            p->TargetObject.SetPtr(&tobj);
                            p->SetTargetProperty(tprop);
                            p->TargetNamespace.SetPtr(&tns);
                            return Pickable<XMLList>(p);
                        }

                        static Pickable<XMLList> MakeInstance(InstanceTraits::Traits& t)
                        {
                            return Pickable<XMLList>(new (t.Alloc()) XMLList(t));
                        }

                        void AS3attributes(SPtr<XMLList>& result);

                        Pickable<XMLList> MakeList(InstanceTraits::Traits& itr)
                        {
                            if (TargetNamespace.GetPtr() && TargetObject.GetPtr() && TargetProperty)
                                return MakeInstance(itr, *TargetObject.GetPtr(), ASString(TargetProperty), *TargetNamespace.GetPtr());
                            return MakeInstance(itr);
                        }

                        SPtr<Object> TargetObject;
                        ASStringNode* TargetProperty;
                        SPtr<Namespace> TargetNamespace;
                        ArrayLH<SPtr<XML> > List;
                    };

                    // src: PC_PDB_2019 0x142171c50
                    void XMLList::AS3attributes(SPtr<XMLList>& result)
                    {
                        InstanceTraits::Traits& itr = GetInstanceTraits();
                        Pickable<XMLList> list = MakeList(itr);
                        result = list;

                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->CollectAttributes(list.GetPtr());
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142171c50

// @f4 0x142171df0
namespace f4m_142171df0 {
// src: PC_PDB_2019 0x142171df0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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

            uint8_t unknown000[0x18];
            unsigned long RefCount;
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetLength, GetCharAt, AppendCharNode)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            unsigned int GetLength() const;
            unsigned long GetCharAt(unsigned int index) const;
            ASStringNode* AppendCharNode(unsigned long ch) const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor, AppendChar, operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }

            ASString AppendChar(unsigned long ch) const { return ASString(AppendCharNode(ch)); }
            void operator=(const ASString& other) { AssignNode(other.pNode); }

        private:
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            struct ThunkInfo;

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (Number, conversions, Assign, operator=, layout)
            class Value
            {
            public:
                typedef double Number;

                CheckResult Convert2String(ASString& result) const;
                CheckResult Convert2Number(Number& result) const;

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            // src: PDB 1.10.155 (member, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class Object
                    {
                    };

                    // src: PDB 1.10.155 (base, AS3charAt)
                    class String : public Object
                    {
                    public:
                        static void AS3charAt(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                              const Value* argv);
                    };

                    void String::AS3charAt(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                           const Value* argv)
                    {
                        // the method is generic: any value converted to a string will do
                        StringManager& strings = vm.GetStringManager();
                        ASString thisStr = strings.CreateEmptyString();
                        if (!_this.Convert2String(thisStr))
                        {
                            return;
                        }

                        // the index is taken as a Number and truncated
                        Value::Number index = 0.0;
                        if (argc > 0)
                        {
                            if (!argv[0].Convert2Number(index))
                            {
                                return;
                            }
                        }

                        const int position = static_cast<int>(index);
                        ASString retVal = strings.CreateEmptyString();
                        if (position >= 0 && static_cast<unsigned int>(position) < thisStr.GetLength())
                        {
                            retVal = retVal.AppendChar(thisStr.GetCharAt(static_cast<unsigned int>(position)));
                        }

                        result = retVal;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142171df0

// @f4 0x142171f20
namespace f4m_142171f20 {
namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

class ASConstString
{
public:
    unsigned GetLength() const;
    unsigned long GetCharAt(unsigned index) const;

protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) { pNode = node; pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

class ASStringManager
{
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

private:
    unsigned char AllocatorState[0x40];
    ASStringNode EmptyStringNode;
};

namespace NumberUtil { double POSITIVE_INFINITY(); }

namespace AS3 {
struct ThunkInfo;
class WeakProxy;
class Value;
extern "C" void FUN_1420c6890(Value*);

class CheckResult
{
public:
    operator bool() const { return Result; }

private:
    bool Result;
};

class StringManager
{
public:
    ASStringManager& GetManager() const { return *pManager; }

private:
    ASString Builtins[65];
    ASStringManager* pManager;
};

class VM
{
public:
    StringManager& GetStringManager() const { return StringManagerRef; }

private:
    unsigned char RuntimeState[0x10];
    StringManager& StringManagerRef;
};

class Value
{
public:
    CheckResult Convert2String(ASString& string) const;
    CheckResult Convert2Number(double& number) const;
    void SetNumber(double number);

    void Assign(double number)
    {
        Release();
        Flags = (Flags & ~KindMask) | kNumber;
        value = VU(number);
    }

private:
    enum { kNumber = 4, kLastPrimitive = 9, KindMask = 0x1f };
    union Extra { WeakProxy* pWeakProxy; };
    union VU
    {
        explicit VU(double number) : VNumber(number) {}
        double VNumber;
        struct { uintptr_t first, second; } VS;
    };

    void ReleaseWeakRef();
    void Release()
    {
        if (GetKind() > kLastPrimitive)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }
    int GetKind() const { return Flags & KindMask; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace InstanceTraits { namespace fl {
class String
{
public:
    static void AS3charCodeAt(const ThunkInfo&, VM&, const Value&, Value&, unsigned, const Value*);
};

// src: PC_PDB_2019 0x142171f20
void String::AS3charCodeAt(const ThunkInfo&, VM& vm, const Value& self,
                           Value& result, unsigned argc, const Value* argv)
{
    ASString text(vm.GetStringManager().GetManager().GetEmptyStringNode());
    if (!self.Convert2String(text))
        return;

    double number = 0;
    if (argc > 0 && !argv[0].Convert2Number(number))
        return;

    const int index = static_cast<int>(number);
    if (index >= 0 && static_cast<unsigned>(index) < text.GetLength())
        result.SetNumber(text.GetCharAt(index));
    else
        result.Assign(NumberUtil::POSITIVE_INFINITY());
}
}} // namespace InstanceTraits::fl
} // namespace AS3
}} // namespace Scaleform::GFx
}   // namespace f4m_142171f20
