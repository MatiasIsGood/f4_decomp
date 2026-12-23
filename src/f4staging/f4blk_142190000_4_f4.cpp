// src/f4staging/f4blk_142190000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142194400
namespace f4m_142194400 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142194400
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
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
template<class T>
class AtomicValueBase
{
};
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
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
class StringDataPtr
{
};
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF>
class HashsetCachedEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    struct ConstIterator
    {
    };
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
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
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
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
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class C>
class ASStringNodeHashFunc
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
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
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
    typedef SInt32 SInd;
    class MiInd
    {
    };
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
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
class Value
{
public:
    typedef Double Number;
private:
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
protected:
    virtual void Finalize_GC() ;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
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
public:
    SInd            Ind;
    SInd            NextIndex;
    SInd            NameIndex;
    MultinameKind   Kind;
};
class StringView
{
};
class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
public:
    const Multiname& GetMultiname(UPInt ind) const
    {
        return const_multiname[ind];
    }
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef ArrayLH_POD<UPInt, StatMV_VM_AbcFile_Mem>  TOpCode;
class MethodBodyInfo;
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
public:
    typedef ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> ObjectTraits;
private:
    ObjectTraits obj_traits;
};
class HasCode : public HasTraits
{
private:
    SInd    method_info_ind;
};
class Instance : public HasCode
{
public:
    class Interfaces : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    };
public:
    bool HasSuperClass() const
    {
        return super_name_ind != 0;
    }
    const Multiname& GetSuperClassName(const ConstPool& cp) const;
private:
    UInt8       flags;
    SInd        name_ind;
    SInd        super_name_ind;
};
class StaticInfo : public HasCode
{
};
class ClassInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    const Instance& GetInstanceInfo() const
    {
        return inst_info;
    }
private:
    Instance    inst_info;
};
class ClassTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
};
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const ConstPool& GetConstPool() const
    {
        return Const_Pool;
    }
private:
    UInt32          DataSize;
    String          Source;
    UInt16          MinorVersion;
    ConstPool       Const_Pool;
};
inline
const Multiname& Instance::GetSuperClassName(const ConstPool& cp) const
{
    return cp.GetMultiname(super_name_ind);
}
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class NamespaceSet : public GASRefCountBase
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
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
};
namespace Instances
{
    namespace fl
    {
        class GlobalObjectScript;
    }
}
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
    class RTraits : public Traits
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
};
class ValueStack : public VSBase
{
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
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
public:
    VM& GetVM() const
    {
        return VMRef;
    }
private:
    typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
    typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
    ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    TActivationTraitsCache ActivationTraitsCache;
    ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
    TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile
{
public:
    const Abc::ConstPool&       GetConstPool() const  { return File->GetConstPool(); }
private:
    Ptr<Abc::File>  File;
};
class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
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
    const ClassTraits::Traits* Resolve2ClassTraits(VMFile& file, const Abc::Multiname& mn);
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
    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;
public:
    void FUN_1420d8830(const Error& e);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template <typename A0>
struct DefArgs1
{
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
namespace Classes
{
    class UDBase : public Class
    {
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits
{
    class UserDefined : public Traits
    {
    private:
        static const Traits* GetSuperClassTraits(VMAbcFile& file, const Abc::ClassInfo& info);
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace ClassTraits
{
    const Traits* UserDefined::GetSuperClassTraits(VMAbcFile& file, const Abc::ClassInfo& info)
    {
        const Traits* result = 0;
        const Abc::Instance& inst = info.GetInstanceInfo();
        if (inst.HasSuperClass())
        {
            const Abc::Multiname& mn = inst.GetSuperClassName(file.GetConstPool());
            result = file.GetVM().Resolve2ClassTraits(file, mn);
            if (!result)
            {;
                file.GetVM().FUN_1420d8830(VM::Error(VM::eNotImplementedError, file.GetVM() ));
            }
        }
        return result;
    }
}
}}}
}   // namespace f4m_142194400

// @f4 0x142194850
namespace f4m_142194850 {
// src: PC_PDB_2019 0x142194850 (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp)
// XMLElement::HasOwnProperty: true when a child (or, for an attribute name, an attribute) matches the public name p.

extern const void* const DAT_142ec27e8[];   // vtable of the HasOwnProperty match counter (no symbol)

namespace Scaleform
{
    typedef size_t UPInt;
    typedef unsigned long UInt32;

    // src: Scaleform SDK (ArrayLH<T>: data, size, policy)
    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        const T& operator[](UPInt i) const { return Data[i]; }

        T* Data;        // 00
        UPInt Size;     // 08
        UPInt Policy;   // 10
    };

namespace GFx
{
    // src: Scaleform SDK (ASStringNode)
    class ASStringNode
    {
    public:
        const char* pData;          // 00
        void* pManager;             // 08
        ASStringNode* pNextAlloc;   // 10
        UInt32 RefCount;            // 18
        UInt32 HashFlags;           // 1c
        UInt32 Size;                // 20
    };

    // src: Scaleform SDK (ASString)
    class ASString
    {
    public:
        bool IsEmpty() const { return pNode->Size == 0; }

        ASStringNode* pNode;   // 00
    };

namespace AS3
{
    // src: Scaleform SDK (RefCountBaseGC<Stat>)
    template <int Stat>
    class RefCountBaseGC
    {
    public:
        virtual ~RefCountBaseGC();

        void Release()
        {
            if ((RefCount & 0x3FFFFF) == 0)
                return;
            --RefCount;
            ReleaseInternal();
        }

    private:
        void ReleaseInternal() const;

    public:
        UPInt pRCC;                 // 08
        RefCountBaseGC* pNext;      // 10
        RefCountBaseGC* pPrev;      // 18
        UInt32 RefCount;            // 20
    };

    // src: Scaleform SDK (AS3::SPtr<T>: low bit set = not owned)
    template <class T>
    class SPtr
    {
    public:
        ~SPtr()
        {
            if (pObject && ((UPInt)pObject & 1) == 0)
                pObject->Release();
        }

        T& operator*() const { return *pObject; }
        T* operator->() const { return pObject; }

        T* pObject;   // 00
    };

    // src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference flag in bit 9)
    class Value
    {
    public:
        enum KindType { kString = 10 };

        Value(const ASString& v);
        ~Value()
        {
            if ((int)Kind > 9)
            {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    FUN_1420c6890();
            }
        }

        KindType GetKind() const { return (KindType)Kind; }
        bool IsString() const { return GetKind() == kString; }
        bool IsWeakRef() const { return WeakRef != 0; }

    private:
        void ReleaseWeakRef();
        void FUN_1420c6890();   // ReleaseInternal

        union
        {
            UInt32 Flags;   // 00
            struct
            {
                UInt32 Kind : 5;
                UInt32 Reserved : 4;
                UInt32 WeakRef : 1;
            };
        };

    public:
        void* pWeakProxy;   // 08
        void* pValue;       // 10
        void* pValue2;      // 18
    };

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::Namespace)
    class Namespace : public RefCountBaseGC<328>
    {
    };
}
}

    // src: Scaleform SDK (AS3::Multiname: kind flags, namespace, name)
    class Multiname
    {
    public:
        enum { MN_Attr = 8 };

        Multiname(Instances::fl::Namespace& ns, const Value& name);

        bool IsAttr() const { return (Kind & MN_Attr) != 0; }
        const Value& GetName() const { return Name; }

        UInt32 Kind;                          // 00
        SPtr<Instances::fl::Namespace> Obj;   // 08
        Value Name;                           // 10
    };

    // src: Scaleform SDK (AS3::VM, reduced)
    class VM
    {
    public:
        // PublicNamespace at 0x1a8
        Instances::fl::Namespace& GetPublicNamespace() const
        {
            return **(Instances::fl::Namespace* const*)((const char*)this + 0x1A8);
        }
    };

    // src: Scaleform SDK (AS3::Traits, reduced)
    class Traits
    {
    public:
        // pVM at 0x80
        VM& GetVM() const { return **(VM* const*)((const char*)this + 0x80); }
    };

    // src: Scaleform SDK (AS3::Object)
    class Object : public RefCountBaseGC<328>
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        Traits* pTraits;    // 28
        void* pDynAttrs;    // 30
    };

namespace Instances
{
namespace fl
{
    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XML)
    class XML : public Object
    {
    public:
        bool Matches(const Multiname& prop_name) const;

        XML* Parent;                 // 38
        void* pText;                 // 40
        ASString Name;               // 48
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLAttr)
    class XMLAttr : public XML
    {
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl::XMLElement)
    class XMLElement : public XML
    {
    public:
        // src: Scaleform SDK (XMLElement::CallBack: called with the index of each match; false stops)
        class __declspec(novtable) CallBack
        {
        public:
            virtual ~CallBack() {}
            virtual bool Call(UPInt ind) = 0;
        };

        virtual bool HasOwnProperty(const ASString& p);

        UInt32 ForEachChild(const Multiname& prop_name, CallBack& cb);

        // src: Scaleform SDK (XMLElement::ForEachAttr: calls cb for each attribute matching the name)
        UInt32 ForEachAttr(const Multiname& prop_name, CallBack& cb)
        {
            UInt32 count = 0;
            if (prop_name.GetName().IsString())
            {
                const UPInt size = Attrs.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    if (Attrs[i]->Matches(prop_name))
                    {
                        ++count;
                        if (!cb.Call(i))
                            break;
                    }
                }
            }
            return count;
        }

        SPtr<Namespace> Ns;                       // 50
        ArrayLH<SPtr<Namespace> > Namespaces;     // 58
        ArrayLH<SPtr<XMLAttr> > Attrs;            // 70
        ArrayLH<SPtr<XML> > Children;             // 88
    };

    // src: Scaleform SDK (the HasOwnProperty match counter; its vtable is DAT_142ec27e8)
    class __declspec(novtable) HasOwnPropertyCallBack : public XMLElement::CallBack
    {
    public:
        HasOwnPropertyCallBack(XMLElement& e) : Elem(e)
        {
            *reinterpret_cast<const void* const**>(this) = DAT_142ec27e8;
        }

        virtual bool Call(UPInt ind);

        XMLElement& Elem;   // 08
    };

    // src: PC_PDB_2019 0x142194850
    bool XMLElement::HasOwnProperty(const ASString& p)
    {
        if (p.IsEmpty())
            return false;

        HasOwnPropertyCallBack cb(*this);
        Multiname prop_name(GetVM().GetPublicNamespace(), p);
        if (prop_name.IsAttr())
            return ForEachAttr(prop_name, cb) != 0;
        return ForEachChild(prop_name, cb) != 0;
    }
}
}
}
}
}
}   // namespace f4m_142194850

// @f4 0x142194dd0
namespace f4m_142194dd0 {
namespace Scaleform {
class MemoryHeap {
public:
    struct Methods {
        void (*heapOperations[10])();
        void* (*Alloc)(MemoryHeap*, size_t, const void*);
    } *methods;
};
namespace GFx {
struct ASStringNode {
    const char* pData;
    void* pManager;
    ASStringNode* pNext;
    unsigned RefCount;
    void ReleaseNode();
};
class ASStringManager {
public:
    ASStringNode* CreateConstStringNode(const char*, size_t, unsigned long);
};
class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++node->RefCount; }
    ~ASString() {
        ASStringNode* node = pNode;
        if (!--node->RefCount)
            node->ReleaseNode();
    }
};
namespace AS3 {
class Class;
class Value;
class Object;
struct SlotInfo { enum Attribute { DontEnum = 2 }; };
class StringManager {
public:
    ASStringNode* Builtins[65];
    ASStringManager* pStringManager;
};
namespace ClassTraits { class Function; }
template<class T> class SPtr {
    T* pObject;
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};
class VM {
public:
    char initialization[16];
    StringManager& StringManagerRef;
    char executionState[24];
    MemoryHeap* MHeap;
    char stackAndTraits[432];
    SPtr<ClassTraits::Function> TraitsFunction;
};
class Traits {
public:
    char slotsAndFlags[128];
    VM* pVM;
    char constructorAndScope[64];
};
namespace InstanceTraits { class Traits : public AS3::Traits {}; }
namespace ClassTraits {
class Function : public AS3::Traits {
public:
    SPtr<InstanceTraits::Traits> ITraits;
    InstanceTraits::Traits* ThunkTraits;
    InstanceTraits::Traits* ThunkFunctionTraits;
};
}
// The instance traits supply the implicit object for GetConstructor.
extern const Class& FUN_1420a3b70(const Traits*);
class Object {
public:
    virtual ~Object();
    char gcState[32];
    Traits* pTraits;
    void* DynAttrs;
    void* pUserDataHolder;
    void AddDynamicSlotValuePair(const ASString&, const Value&, SlotInfo::Attribute);
};
class Class : public Object {
public:
    struct PrototypeMethods {
        void (*objectOperations[23])();
        void (*InitPrototype)(const Class*, Object&);
    };
    // The parent dispatches InitPrototype through slot 23.
    void InitParentPrototype(Object& obj) const {
        const PrototypeMethods* table = *reinterpret_cast<const PrototypeMethods* const*>(this);
        table->InitPrototype(this, obj);
    }
    Class* ParentClass;
    Object* pPrototype;
    void InitPrototypeFromVTableCheckType(Object&) const;
protected:
    void AddConstructor(Object&) const;
};

struct ThunkInfo {
    void (*Method)();
    const void* ArgType;
    const char* Name;
    const char* NamespaceName;
    size_t callFlags;
    const void* DefArgValue;
};
extern const ThunkInfo DAT_142ebcba0[];

namespace Instances {
class FunctionBase {
public:
    virtual void Execute(const Value&, unsigned, const Value*, bool);
    char instanceState[56];
    Object* Prototype;
protected:
    FunctionBase(InstanceTraits::Traits&);
};
class ThunkFunction : public FunctionBase {
    const ThunkInfo& Thunk;
protected:
    ThunkFunction(InstanceTraits::Traits& traits, const ThunkInfo& thunk)
        : FunctionBase(traits), Thunk(thunk) {}
};
class CheckTypeTF : public ThunkFunction {
    const Class& DataTypeClass;
public:
    virtual void Execute(const Value&, unsigned, const Value*, bool);
    CheckTypeTF(InstanceTraits::Traits& traits, const ThunkInfo& thunk, const Class& type)
        : ThunkFunction(traits, thunk), DataTypeClass(type) {}
};
}

template<class T> class Pickable {
    T* pV;
public:
    Pickable(T* object) : pV(object) {}
    T* GetPtr() const { return pV; }
};

namespace Classes {
class Function : public Class {
public:
    Pickable<Instances::CheckTypeTF> MakeCheckTypeInstance(const Class& type, const ThunkInfo& info) const {
        const ClassTraits::Function* traits = static_cast<const ClassTraits::Function*>(pTraits);
        InstanceTraits::Traits* thunkTraits = traits->ThunkFunctionTraits;
        MemoryHeap* heap = traits->pVM->MHeap;
        void* storage = heap->methods->Alloc(heap, sizeof(Instances::CheckTypeTF), 0);
        return storage ? new (storage) Instances::CheckTypeTF(*thunkTraits, info, type) : 0;
    }
};
}
class Value {
    unsigned long Flags;
    void* Bonus;
    union VU {
        double VNumber;
        struct { Instances::CheckTypeTF* VObj; void* secondary; } VS;
        explicit VU(Instances::CheckTypeTF* p) { VS.VObj = p; }
        VU() {}
    } value;
    void ReleaseWeakRef();
    void ReleaseInternal();
public:
    explicit Value(Pickable<Instances::CheckTypeTF> picked) : Bonus(0) {
        Flags = 15;
        VU payload(picked.GetPtr());
        memcpy(&value, &payload, sizeof(value));
    }
    ~Value() {
        if (static_cast<int>(Flags & 31) > 9) {
            if (static_cast<unsigned char>(Flags >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
};

namespace Classes { namespace fl {
class Array : public Class {
    virtual void InitPrototype(Object&) const;
};

// src: PC_PDB_2019 0x142194dd0
void Array::InitPrototype(Object& obj) const {
    if (ParentClass)
        ParentClass->InitParentPrototype(obj);
    InitPrototypeFromVTableCheckType(obj);
    const Function& functionClass = static_cast<const Function&>(FUN_1420a3b70(pTraits->pVM->TraitsFunction->ITraits));
    for (unsigned i = 0; i < 2; ++i) {
        Value value(functionClass.MakeCheckTypeInstance(*this, DAT_142ebcba0[i]));
        const char* name = DAT_142ebcba0[i].Name;
        ASStringManager* manager = pTraits->pVM->StringManagerRef.pStringManager;
        ASString key(manager->CreateConstStringNode(name, strlen(name), 0));
        obj.AddDynamicSlotValuePair(key, value, SlotInfo::DontEnum);
    }
    AddConstructor(obj);
}
}}
}
}
}
}   // namespace f4m_142194dd0
