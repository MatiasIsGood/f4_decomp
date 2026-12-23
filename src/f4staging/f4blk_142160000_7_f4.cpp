// src/f4staging/f4blk_142160000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142167c90
namespace f4m_142167c90 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142167c90
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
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
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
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
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
enum PickType { PickValue };
template <typename T>
class Pickable
{
public:
    Pickable(T* p, PickType) : pV(p)
    {
        if (pV)
            pV->AddRef();
    }
private:
    T* pV;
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
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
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
    typedef SInt32 SInd;
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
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
class Value
{
};
template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
template <typename T>
struct BoxArgV1
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
    template <typename T> friend class Scaleform::Pickable;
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
    void Increment() const
    {
        ++RefCount;
    }
private:
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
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
    SInd GetNameInd() const
    {
        return NameIndex;
    }
    SInd GetNamespaceInd() const
    {
        return Ind;
    }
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
namespace Scaleform { namespace GFx { namespace AS3
{
    class VMAbcFile;
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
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
    enum Flag
    {
        fSealed = 0x01,
        fFinal = 0x02,
        fInterface = 0x04,
        fProtectedNs = 0x08
    };
public:
    const Multiname& GetName(const ConstPool& cp) const;
public:
    bool IsSealed() const
    {
        return flags & fSealed;
    }
    bool IsFinal() const
    {
        return (flags & fFinal) != 0;
    }
    bool IsInterface() const
    {
        return (flags & fInterface) != 0;
    }
private:
    UInt8       flags;
    SInd        name_ind;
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
const Multiname& Instance::GetName(const ConstPool& cp) const
{
    const Multiname& result = cp.GetMultiname(name_ind);
    return result;
}
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
}}}
namespace Scaleform {
template<class T> class AutoPtr
{
private:
    T*   pObject;
    bool Owner;
};
}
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
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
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
    virtual ASString GetName() const = 0;
public:
    unsigned GetMemSize() const { return MemSize; }
public:
    CheckResult AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned parent_size);
protected:
    void SetIsInterface(bool flag = true)
    {
        Flags = (Flags & ~IsInterfaceMask) | (-static_cast<SPInt>(flag) & IsInterfaceMask);
    }
    void SetIsAbcObject(bool flag = true)
    {
        Flags = (Flags & ~IsAbcObjectMask) | (-static_cast<SPInt>(flag) & IsAbcObjectMask);
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    enum {
        ArrayLikeOffset = 0,
        ObjectTypeOffset = 1,
        IsInterfaceOffset = 2,
        HasTailOffset = 3,
        IsAbcObjectOffset = 4,
        IsClassOffset = 5,
        IsFinalOffset = 6,
        TmpBitOffset = 7,
    };
    enum {
        ArrayLikeMask = 1 << ArrayLikeOffset,
        ObjectTypeMask = 1 << ObjectTypeOffset,
        IsInterfaceMask = 1 << IsInterfaceOffset,
        HasTailMask = 1 << HasTailOffset,
        IsAbcObjectMask = 1 << IsAbcObjectOffset,
        IsClassMask = 1 << IsClassOffset,
        IsFinalMask = 1 << IsFinalOffset,
        TmpBitMask = 1 << TmpBitOffset,
    };
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
    SPtr<Class>         pConstructor;
    SPtr<const Traits>  pParent;
    mutable AutoPtr<VTable> pVTable;
    ScopeStackType      InitScope;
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
    private:
        SPtr<Instances::fl::Namespace> Ns;
    };
    class RTraits : public Traits
    {
    public:
        RTraits(VM& vm, const ASString& n, Pickable<Instances::fl::Namespace> ns, const Traits* pt, bool isDynamic, bool isFinal);
    public:
        virtual unsigned GetFixedMemSize() const;
    private:
        ASString Name;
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
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    public:
        virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
    };
}}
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
    Instances::fl::Namespace&   GetInternedNamespace(UPInt nsIndex);
    ASString                GetInternedString(UPInt strIndex);
    virtual const Abc::Multiname& GetMultiname(UPInt ind) const = 0;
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
namespace Instances { namespace fl
{
    class GlobalObject : public Instances::fl::Object
    {
    };
    class GlobalObjectScript : public GlobalObject
    {
    };
}}
}}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class UserDefined : public RTraits
    {
    public:
        UserDefined(VMAbcFile& file, const Traits* pt, const Abc::ClassInfo& info);
    private:
        virtual void AddInterfaceSlots2This(VMAbcFile* file_ptr, InstanceTraits::Traits& This);
    private:
        SPtr<Instances::fl::GlobalObjectScript> Script;
        const Abc::ClassInfo& class_info;
    };
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    UserDefined::UserDefined(VMAbcFile& file, const Traits* pt, const Abc::ClassInfo& info)
        : RTraits(
            file.GetVM(),
            file.GetInternedString(info.GetInstanceInfo().GetName(file.GetConstPool()).GetNameInd()),
            Pickable<Instances::fl::Namespace>(&file.GetInternedNamespace(
                info.GetInstanceInfo().GetName(file.GetConstPool()).GetNamespaceInd()
                ), PickValue),
            pt,
            !info.GetInstanceInfo().IsSealed(),
            info.GetInstanceInfo().IsFinal()
            )
        , class_info(info)
    {
        SetIsAbcObject(true);
        const Abc::Instance& ii = info.GetInstanceInfo();
        SetIsInterface(ii.IsInterface());
        if (!AddSlots(ii, file, pt ? pt->GetMemSize() : GetFixedMemSize()))
            return;
        AddInterfaceSlots2This(&file, *this);
    }
}
}}}
}   // namespace f4m_142167c90
