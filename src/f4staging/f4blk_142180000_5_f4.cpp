// src/f4staging/f4blk_142180000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421851e0
namespace f4m_1421851e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421851e0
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    typedef Allocator                                   AllocatorType;
    ValueType*  Data;
    UPInt       Size;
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
    void    RemoveAt(UPInt index);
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
}
namespace Scaleform {
class StringDataPtr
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
class ASString : public ASConstString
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
    typedef T       ObjType;
public:
    ~SPtr()
    {
        Release();
    }
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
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
    Value(const ASString& v);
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
enum Boolean3 { undefined3, true3, false3 };
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
class GlobalSlotIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    enum States
    {
        State_InUse     = 0,
        State_InCycle   = 1,
        State_Garbage   = 2,
        State_Root      = 3,
        State_Removed   = 4,
        State_TempInUse = 5
    };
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
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class NamespaceInfo
{
};
class NamespaceSetInfo
{
};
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
    MN_QName        = MN_NS_Qualified,
    MN_QNameA       = MN_NS_Qualified | MN_Attr,
    MN_RTQName      = MN_NS_Runtime,
    MN_RTQNameA     = MN_NS_Runtime | MN_Attr,
    MN_RTQNameL     = MN_NS_Runtime | MN_NameLate,
    MN_RTQNameLA    = MN_NS_Runtime | MN_NameLate | MN_Attr,
    MN_Multiname    = MN_NS_Multi,
    MN_MultinameA   = MN_NS_Multi | MN_Attr,
    MN_MultinameL   = MN_NS_Multi | MN_NameLate,
    MN_MultinameLA  = MN_NS_Multi | MN_NameLate | MN_Attr,
    MN_Typename     = 0x10,
    MN_Invalid      = 0x20
};
class Multiname
{
};
class StringView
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
class TraitInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
};
class HasCode : public HasTraits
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
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name = Value::GetUndefined());
private:
    Abc::MultinameKind Kind;
    SPtr<GASRefCountBase> Obj;
    Value Name;
};
class PropRef
{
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
class VSBase
{
public:
    typedef Value ValueType;
};
class VRFBase
{
};
class ValueRegisterFile : public VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);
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
        XML* GetParent() const { return Parent; }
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        UPInt GetSize() const { return List.GetSize(); }
    public:
        virtual CheckResult DeleteProperty(const Multiname& prop_name);
    private:
        SPtr<Object>        TargetObject;
        ASStringNode*       TargetProperty;
        SPtr<Namespace>     TargetNamespace;
    public:
        ArrayLH<SPtr<XML> > List;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    CheckResult XMLList::DeleteProperty(const Multiname& prop_name)
    {
        UInt32 ind;
        if (GetVectorInd(prop_name, ind))
        {
            if (ind >= GetSize())
                return true;
            XML* xml = List[ind];
            XML* parent = xml->GetParent();
            if (parent != 0)
            {
                if (xml->GetKind() == XML::kAttr)
                {
                    const Multiname mn(xml->GetCurrNamespace(), Value(xml->GetName()));
                    parent->DeleteProperty(mn);
                }
                else
                {
                    UPInt q;
                    if (xml->GetChildIndex(q))
                        parent->DeleteByIndex(q);
                }
            }
            List.RemoveAt(ind);
        }
        else
        {
            const UPInt size = GetSize();
            for (UPInt i = 0; i < size; ++i)
            {
                XML* q = List[i];
                if (q->GetKind() == XML::kElement)
                {
                    if (!q->DeleteProperty(prop_name))
                        return false;
                }
            }
        }
        return true;
    }
}}
}}}
}   // namespace f4m_1421851e0

// @f4 0x1421857c0
namespace f4m_1421857c0 {
// src: PC_PDB_2019 0x1421857c0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, IsEmpty, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        bool IsEmpty() const { return GetSize() == 0; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (layout)
            class Object
            {
                uint8_t unknown000[0x40];
            };

            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public Instance
                    {
                    };

                    class XML : public Object
                    {
                    };
                }
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, GetPtr)
            template <>
            class SPtr<Instances::fl::XML>
            {
            public:
                Instances::fl::XML* GetPtr() const { return pObject; }

                Instances::fl::XML* pObject;
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator!)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                bool operator!() const { return !Result; }

                bool Result;
            };

            // src: PDB 1.10.155 (members, KindType, constructor, kind tests, AssignUnsafe, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                template <class T>
                explicit Value(const SPtr<T>& v) : Flags(kUndefined), Bonus()
                {
                    AssignUnsafe(v);
                }
                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsObject() const { return GetKind() > kNamespace && GetKind() < kThunkClosure; }

                Object* GetObject() const { return value.VS._1.VObj; }

                void AssignUnsafe(Object* v);

                template <class T>
                void AssignUnsafe(const SPtr<T>& v)
                {
                    AssignUnsafe(v.GetPtr());
                }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void ReleaseWeakRef();
            };

            CheckResult AbstractEqual(bool& result, const Value& left, const Value& right);

            bool IsXMLListObject(Object* obj);

            inline bool IsXMLListObject(const Value& v)
            {
                return v.IsObject() && IsXMLListObject(v.GetObject());
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, member, GetSize)
                    class XMLList : public Object
                    {
                    public:
                        CheckResult Equals(bool& result, const Value& v);

                        unsigned __int64 GetSize() const { return List.GetSize(); }

                        uint8_t unknown040[0x18];
                        ArrayLH<SPtr<XML>, 2, ArrayDefaultPolicy> List;
                    };

                    CheckResult XMLList::Equals(bool& result, const Value& v)
                    {
                        if (v.IsUndefined() && List.IsEmpty())
                        {
                            result = true;
                            return true;
                        }

                        if (IsXMLListObject(v))
                        {
                            XMLList* other = static_cast<XMLList*>(v.GetObject());

                            if (other->GetSize() == GetSize())
                            {
                                const unsigned __int64 count = GetSize();
                                for (unsigned __int64 i = 0; i < count; ++i)
                                {
                                    if (!AbstractEqual(result, Value(List[i]), Value(other->List[i])))
                                    {
                                        return false;
                                    }

                                    if (!result)
                                    {
                                        break;
                                    }
                                }

                                return true;
                            }
                        }
                        else if (List.GetSize() == 1)
                        {
                            return AbstractEqual(result, Value(List[0]), v);
                        }

                        result = false;
                        return true;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421857c0

// @f4 0x142185fe0
namespace f4m_142185fe0 {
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

    uint64_t TraitsData[16];
    VM* pVM;
    uint64_t TraitsMid[4];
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

// src: PC_PDB_2019 0x142185fe0
void Scaleform::GFx::AS3::Instances::Function::Execute(const Value& _this, unsigned argc, const Value* argv, bool discard_result) {
    VM& vm = GetTraits().GetVM();
    const Value* real_this = &_this;
    if (_this.IsNullOrUndefined() && GetTraits().GetSavedScope().GetSize() != 0)
        real_this = &GetTraits().GetSavedScope().Data[0];
    InstanceTraits::Function& tr = GetFunctionTraits();
    VMAbcFile& file = tr.GetFile();
    const Abc::MbiInd mbi_ind = file.GetAbcFile().GetMethodInfo(tr.GetMethodInfoInd()).GetMethodBodyInfoInd();
    const Traits& ot = tr.GetOriginationTraits();
    vm.AddFrame(Value(this), file, mbi_ind, *real_this, argc, argv,
                discard_result, StoredScopeStack, ot);
}
}   // namespace f4m_142185fe0
