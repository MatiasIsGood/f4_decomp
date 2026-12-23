// src/f4staging/f4blk_1422a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x1422a3200
namespace f4m_1422a3200 {
// src: PC_PDB_2019 0x1422a3200
// src: f4decomp 0x1422a2f30 (Scaleform declarations and inline definitions)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_Proxy.cpp:183,381
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Index.h, AS3_Slot.h, AS3_Traits.h, AS3_VM.h, AS3_Value.h
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_ArrayPaged.h

namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class MemoryHeap;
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
    UPInt Capacity;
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
    MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    const typename ArrayData::ValueType& operator[](UPInt index) const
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
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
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
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
    T DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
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
};
class RefCountNTSImplCore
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
template<class C>
class Ptr
{
    C* pObject;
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
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();
};

struct ASStringNodeHolder
{
    explicit ASStringNodeHolder(ASStringNode* node) : pNode(node) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node)
    {
        pNode->AddRef();
    }

    ASString(const ASString& other) : ASConstString(other)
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
    ASStringNode* CreateConstStringNode(const char* str, UPInt length, UInt32 flags);

    ASString CreateConstString(const char* str)
    {
        return ASString(CreateConstStringNode(str, strlen(str), 0));
    }
};

template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

public:
    ASString CreateConstString(const char* str) const
    {
        return pStringManager->CreateConstString(str);
    }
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

class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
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
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }

    ObjType& operator*() const { return *pObject; }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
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
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UInt32 v) : Flags(kUInt), value(v) {}
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
        VU(UInt32 v) { VS._1.VUInt = v; }

        double VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: The constructor's kit symbol is missing. The hidden result pointer and Object* argument match Value::Value(Object*).
Value FUN_142065d50(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
    bool operator<(UPInt other) const
    {
        return Index < 0 ? true : static_cast<UPInt>(Index) < other;
    }

    UInt32 Get() const { return static_cast<UInt32>(Index); }
    bool IsValid() const { return Index >= 0; }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}

    GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }

protected:
    UInt32 Index;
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
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class VMAbcFile;
namespace Abc { class TraitInfo; }

class SlotInfo
{
public:
    SInt32 GetValueInd() const { return static_cast<SInt32>(ValueInd); }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
    SInt32 Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    mutable SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
    VTable& GetVT() const;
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

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? &GetSlotInfo(ind) : 0;
    }

protected:
    AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

private:
    struct Pair
    {
        Ptr<ASStringNode> Key;
        SPInt Prev;
        SlotInfo Value;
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
    VTable& GetVT() const;

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        return Slots::FindSlotInfo(name, ns);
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
inline
VTable& Object::GetVT() const
{
    return GetTraits().GetVT();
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
class FlashUI;
class XMLSupport;
class ASRefCountCollector;
class VMAppDomain;
namespace Instances { namespace fl { class GlobalObject; } }

class VSBase
{
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

class VRFBase
{
protected:
    UInt16 ReservedNum;
    Value* pRF;
};

class ValueRegisterFile : public VRFBase
{
    struct Page;
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

typedef ValueStack OpStackType;
typedef ValueRegisterFile RegistersType;
typedef ArrayDH<Value> ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;

namespace Abc
{
    class MbiInd
    {
        UPInt Index;
    };
}

class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const UPInt* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }

    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result,
                               unsigned argc, const Value* argv, bool result_on_stack = false);

    class GCGuard
    {
        ASRefCountCollector& GC;
    };

    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    OpStackType OpStack;
    RegistersType RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    TGlobalObjects GlobalObjects;
    CallStackType CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
        mutable SInt32  isAttributeInd;
        mutable SInt32  nextNameInd;
        mutable SInt32  nextNameIndexInd;
        mutable SInt32  nextValueInd;
        mutable SInt32  setPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    void Proxy::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
    {
        VM& vm = GetVM();

        // Q14: The original unity build inlines Proxy::GetMethodInd for this literal.
        if (nextNameInd < 0)
        {
            StringManager& sm = vm.GetStringManager();
            Instances::fl::Namespace& ns = vm.GetProxyNamespace();
            const Traits& tr = GetTraits();
            const SlotInfo* si = tr.FindSlotInfo(sm.CreateConstString("nextName"), ns);
            nextNameInd = si->GetValueInd();
        }

        const Value funct = GetVT().GetValue(AbsoluteIndex(nextNameInd));
        const Value args[1] = {Value(ind.Get())};

        vm.Execute(funct, FUN_142065d50(const_cast<Proxy*>(this)), name, 1, args);
    }
}}
}}}
}   // namespace f4m_1422a3200

// @f4 0x1422a3400
namespace f4m_1422a3400 {
// src: PC_PDB_2019 0x1422a3400
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_Proxy.cpp:183,459
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Index.h, AS3_Slot.h, AS3_Traits.h, AS3_VM.h, AS3_Value.h
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_ArrayPaged.h

namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class MemoryHeap;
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
    UPInt Capacity;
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
    MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    const typename ArrayData::ValueType& operator[](UPInt index) const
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
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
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
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
    T DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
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
};
class RefCountNTSImplCore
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
template<class C>
class Ptr
{
    C* pObject;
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
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();
};

struct ASStringNodeHolder
{
    explicit ASStringNodeHolder(ASStringNode* node) : pNode(node) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node)
    {
        pNode->AddRef();
    }

    ASString(const ASString& other) : ASConstString(other)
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
    ASStringNode* CreateConstStringNode(const char* str, UPInt length, UInt32 flags);

    ASString CreateConstString(const char* str)
    {
        return ASString(CreateConstStringNode(str, strlen(str), 0));
    }
};

template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

public:
    ASString CreateConstString(const char* str) const
    {
        return pStringManager->CreateConstString(str);
    }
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

class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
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
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }

    ObjType& operator*() const { return *pObject; }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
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
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UInt32 v) : Flags(kUInt), value(v) {}
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
        VU(UInt32 v) { VS._1.VUInt = v; }

        double VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: The constructor's kit symbol is missing. The hidden result pointer and Object* argument match Value::Value(Object*).
Value FUN_142065d50(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
    bool operator<(UPInt other) const
    {
        return Index < 0 ? true : static_cast<UPInt>(Index) < other;
    }

    UInt32 Get() const { return static_cast<UInt32>(Index); }
    bool IsValid() const { return Index >= 0; }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}

    UInt32 Get() const { return Index; }

protected:
    UInt32 Index;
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
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class VMAbcFile;
namespace Abc { class TraitInfo; }

class SlotInfo
{
public:
    SInt32 GetValueInd() const { return static_cast<SInt32>(ValueInd); }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
    SInt32 Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    mutable SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
    VTable& GetVT() const;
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

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? &GetSlotInfo(ind) : 0;
    }

protected:
    AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

private:
    struct Pair
    {
        Ptr<ASStringNode> Key;
        SPInt Prev;
        SlotInfo Value;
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
    VTable& GetVT() const;

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        return Slots::FindSlotInfo(name, ns);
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
inline
VTable& Object::GetVT() const
{
    return GetTraits().GetVT();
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
class FlashUI;
class XMLSupport;
class ASRefCountCollector;
class VMAppDomain;
namespace Instances { namespace fl { class GlobalObject; } }

class VSBase
{
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

class VRFBase
{
protected:
    UInt16 ReservedNum;
    Value* pRF;
};

class ValueRegisterFile : public VRFBase
{
    struct Page;
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

typedef ValueStack OpStackType;
typedef ValueRegisterFile RegistersType;
typedef ArrayDH<Value> ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;

namespace Abc
{
    class MbiInd
    {
        UPInt Index;
    };
}

class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const UPInt* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }

    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result,
                               unsigned argc, const Value* argv, bool result_on_stack = false);

    class GCGuard
    {
        ASRefCountCollector& GC;
    };

    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    OpStackType OpStack;
    RegistersType RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    TGlobalObjects GlobalObjects;
    CallStackType CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
        mutable SInt32  isAttributeInd;
        mutable SInt32  nextNameInd;
        mutable SInt32  nextNameIndexInd;
        mutable SInt32  nextValueInd;
        mutable SInt32  setPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    void Proxy::GetNextPropertyValue(Value& value, GlobalSlotIndex ind)
    {
        VM& vm = GetVM();

        // Q14: The original unity build inlines Proxy::GetMethodInd for this literal.
        if (nextValueInd < 0)
        {
            StringManager& sm = vm.GetStringManager();
            Instances::fl::Namespace& ns = vm.GetProxyNamespace();
            const Traits& tr = GetTraits();
            const SlotInfo* si = tr.FindSlotInfo(sm.CreateConstString("nextValue"), ns);
            nextValueInd = si->GetValueInd();
        }

        const Value funct = GetVT().GetValue(AbsoluteIndex(nextValueInd));
        const Value args[1] = {Value(ind.Get())};

        vm.Execute(funct, FUN_142065d50(this), value, 1, args);
    }
}}
}}}
}   // namespace f4m_1422a3400

// @f4 0x1422a3600
namespace f4m_1422a3600 {
// src: PC_PDB_2019 0x1422a3600 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetProperty(const Multiname& prop_name, Value& value) (symbols file)

struct Multiname1422a3600;

// Scaleform::GFx::AS3::CheckResult
class CheckResult1422a3600
{
public:
    CheckResult1422a3600(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

// Scaleform::GFx::AS3::Value
struct Value1422a3600
{
    uint8_t pad00[0x20];

    // Value::SetUInt32
    void FUN_1420d3a80(uint32_t v);
};

// Scaleform::GFx::AS3::GetArrayInd
CheckResult1422a3600 FUN_1420a1d40(const Multiname1422a3600& prop_name, uint32_t& ind);

class VM1422a3600;

// Scaleform::GFx::AS3::VM::Error
class Error1422a3600
{
public:
    Error1422a3600(int id, VM1422a3600& vm);
    ~Error1422a3600();

    int ID;
    void* Message;
};

// Scaleform::GFx::AS3::VM
class VM1422a3600
{
public:
    enum { eParamRangeError = 1508 };

    // VM::ThrowRangeError
    void FUN_1420d83e0(const Error1422a3600& e);
};

struct Traits1422a3600
{
    uint8_t pad00[0x80];
    VM1422a3600* pVM;
    VM1422a3600& GetVM() const { return *pVM; }
};

// Scaleform::GFx::AS3::Instances::fl::Object
class Object1422a3600
{
public:
    Traits1422a3600& GetTraits() const { return *pTraits; }
    VM1422a3600& GetVM() const { return GetTraits().GetVM(); }

    // Object::GetProperty
    CheckResult1422a3600 FUN_1420aa3f0(const Multiname1422a3600& prop_name, Value1422a3600& value);

    uint8_t pad00[0x28];
    Traits1422a3600* pTraits;
    uint8_t pad30[0x18];
};

// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray
class ByteArray1422a3600 : public Object1422a3600
{
public:
    CheckResult1422a3600 FUN_1422a3600(const Multiname1422a3600& prop_name, Value1422a3600& value);

    uint32_t GetLength() const { return Length; }

    uint8_t Get(uint32_t ind) const
    {
        if (ind < GetLength())
            return Data[ind];
        VM1422a3600& vm = GetVM();
        vm.FUN_1420d83e0(Error1422a3600(VM1422a3600::eParamRangeError, vm));
        return 0;
    }

    uint32_t Length;        // 0x48
    uint8_t* Data;          // 0x50
};

CheckResult1422a3600 ByteArray1422a3600::FUN_1422a3600(const Multiname1422a3600& prop_name, Value1422a3600& value)
{
    uint32_t ind;
    if (FUN_1420a1d40(prop_name, ind))
    {
        if (ind < GetLength())
        {
            value.FUN_1420d3a80(Get(ind));
            return true;
        }
        return false;
    }
    return Object1422a3600::FUN_1420aa3f0(prop_name, value);
}
}   // namespace f4m_1422a3600

// @f4 0x1422a3780
namespace f4m_1422a3780 {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

namespace GFx {

struct ASStringNode;

namespace AS3 {

class VM;
class Traits;
class VTable;
class Object;
class Multiname;
class SlotInfo;
class Value;

namespace Instances {
namespace fl_utils {
class Proxy;
}
}

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class AbsoluteIndex {
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

    SPInt Index;
};

extern "C" {
Value* FUN_142065d50(Value* self, Object* v);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kFunction = 11,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        void* VPtr;
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    enum NoInitTag { kNoInit };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    explicit Value(NoInitTag) {}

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

    void Swap(Value& other);

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

class SlotInfo {
public:
    CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
};

class VTable {
public:
    Value GetValue(AbsoluteIndex ind) const;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VTable& GetVT() const;

    uint64_t BaseField0;
    uint64_t BaseField1;
    uint64_t BaseField2;
    uint64_t BaseField3;
    uint64_t BaseField4;
    uint64_t BaseField5;
    uint64_t BaseField6;
    uint64_t BaseField7;
    uint64_t BaseField8;
    uint64_t BaseField9;
    uint64_t BaseField10;
    uint64_t BaseField11;
    uint64_t BaseField12;
    uint64_t BaseField13;
    uint64_t BaseField14;
    uint64_t BaseField15;
    VM* pVM;
};

class VM {
public:
    bool IsException() const { return HandleException; }

private:
    friend class Instances::fl_utils::Proxy;

    void ExecuteInternalUnsafe(
        const Value& funct,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv,
        bool discard_result);

    uint64_t VMField0;
    uint64_t VMField1;
    uint64_t VMField2;
    uint64_t VMField3;
    uint64_t VMField4;
    uint64_t VMField5;
    uint64_t VMField6;
    uint64_t VMField7;
    uint64_t VMField8;
    uint64_t VMField9;
    uint64_t VMField10;
    uint64_t VMField11;
    uint64_t VMField12;
    uint64_t VMField13;
    uint64_t VMField14;
    uint64_t VMField15;
    uint64_t VMField16;
    uint64_t VMField17;
    uint64_t VMField18;
    uint64_t VMField19;
    uint64_t VMField20;
    bool HandleException;
};

const SlotInfo* FindFixedSlot(
    VM& vm,
    const Traits& t,
    const Multiname& mn,
    UPInt& index,
    Object* obj);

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

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {
public:
};

}  // namespace fl

namespace fl_utils {

class Proxy : public Instances::fl::Object {
protected:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    long GetMethodInd(const char* name) const;
    CheckResult MakeName(const Multiname& prop_name, Value& value) const;

    long callPropertyInd;
    long deletePropertyInd;
    long getDescendantsInd;
    long getPropertyInd;
    long hasPropertyInd;
    long isAttributeInd;
    long nextNameInd;
    long nextNameIndexInd;
    long nextValueInd;
    long setPropertyInd;
};

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x1422a3780
Scaleform::GFx::AS3::CheckResult
Scaleform::GFx::AS3::Instances::fl_utils::Proxy::GetProperty(
    const Multiname& prop_name,
    Value& value) {
    VM& vm = GetVM();
    UPInt index;
    const SlotInfo* si = FindFixedSlot(vm, GetTraits(), prop_name, index, this);
    if (si != NULL) {
        Value v;
        if (si->GetSlotValueUnsafe(v, this)) {
            v.Swap(value);
            return true;
        }
    }

    if (getPropertyInd < 0) {
        getPropertyInd = GetMethodInd("getProperty");
    }

    Value funct = GetTraits().GetVT().GetValue(AbsoluteIndex(getPropertyInd));
    Value name;
    if (!MakeName(prop_name, name)) {
        return false;
    }

    {
        Value _this(Value::kNoInit);
        Value* pThis = FUN_142065d50(&_this, this);
        Value result;
        vm.ExecuteInternalUnsafe(funct, *pThis, result, 1, &name, false);
        result.Swap(value);
    }

    return !vm.IsException();
}
}   // namespace f4m_1422a3780

// @f4 0x1422a3a90
namespace f4m_1422a3a90 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422a3a90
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
class MemoryHeap;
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
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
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
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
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
};
class RefCountNTSImplCore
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
struct ASStringNode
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
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
    bool Convert2Boolean() const;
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
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value FUN_142065d50(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
protected:
    SPInt Index;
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
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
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
const SlotInfo*
FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);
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
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
    VTable& GetVT();
public:
    inline const SlotInfo* FindFixedSlot(
        const Multiname& name,
        UPInt& index
        )
    {
        return AS3::FindFixedSlot(GetVM(), GetTraits(), name, index, this);
    }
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
    VTable& GetVT() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VTable& Object::GetVT()
{
    return GetTraits().GetVT();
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
class VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }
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
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        CheckResult MakeName(const Multiname& prop_name, Value& name) const;
        SInt32 GetMethodInd(const char* name) const;
        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    bool Proxy::HasProperty(const Multiname& prop_name, bool check_prototype)
    {
        (check_prototype);
        UPInt index;
        const SlotInfo* si = FindFixedSlot(prop_name, index);
        if (si)
            return true;
        bool result = false;
        VM& vm = GetVM();
        if (hasPropertyInd < 0)
            hasPropertyInd = GetMethodInd("hasProperty");
        const Value funct = GetVT().GetValue(AbsoluteIndex(hasPropertyInd));
        Value r;
        Value name;
        if (!MakeName(prop_name, name))
            return false;
        vm.Execute(
            funct,
            FUN_142065d50(const_cast<Proxy*>(this)),
            r,
            1,
            &name
            );
        result = r.Convert2Boolean();
        return result;
    }
}}
}}}
}   // namespace f4m_1422a3a90

// @f4 0x1422a3d40
namespace f4m_1422a3d40 {
// src: PC_PDB_2019 0x1422a3d40
// Allocates and constructs an AS3 ByteArray instance from its InstanceTraits.

extern void* DAT_142ee1ef0;

struct ByteArrayClassObj
{
    uint8_t pad00[0x50];
    uint32_t DefaultEncoding;
};

extern ByteArrayClassObj* FUN_1420a3b70(const void* pTraits);

namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* pV;
        explicit Pickable(T* p) : pV(p) {}
    };

    namespace GFx
    {
        namespace AS3
        {
            class Traits
            {
            public:
                void* Alloc() const;
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };

                namespace fl_utils
                {
                    class ByteArray;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                        friend class Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray;
                    protected:
                        void* vtable;
                        uint8_t pad08[0x38];
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_utils
                {
                    struct ByteArrayData
                    {
                        uint8_t* Data;
                        size_t Size;
                        size_t Capacity;
                        void Init() { Data = 0; Size = 0; Capacity = 0; }
                    };

                    class ByteArray : public fl::Object
                    {
                    public:
                        uint32_t Encoding : 3;
                        uint32_t Cached : 1;
                        uint32_t Flag4 : 1;
                        uint32_t Position;
                        uint32_t Length;
                        uint32_t pad4c;
                        ByteArrayData Arr;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_utils
                {
                    class ByteArray : public Traits
                    {
                    public:
                        static Pickable<Instances::fl_utils::ByteArray> MakeInstance(ByteArray& t);
                    };
                }
            }
        }
    }
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>
Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeInstance(ByteArray& t)
{
    Instances::fl_utils::ByteArray* ba = static_cast<Instances::fl_utils::ByteArray*>(t.Alloc());
    if (ba)
    {
        new (ba) Instances::fl::Object(t);
        ba->vtable = &DAT_142ee1ef0;
        ba->Encoding = FUN_1420a3b70(&t)->DefaultEncoding;
        ba->Cached = 0;
        ba->Flag4 = 0;
        ba->Position = 0;
        ba->Length = 0;
        ba->Arr.Init();
        return Pickable<Instances::fl_utils::ByteArray>(ba);
    }
    return Pickable<Instances::fl_utils::ByteArray>(0);
}
}   // namespace f4m_1422a3d40

// @f4 0x1422a3f00
namespace f4m_1422a3f00 {
// src: PC_PDB_2019 0x1422a3f00

extern const void* DAT_142ee2840;   // Instances::fl_utils::Timer vtable

namespace Scaleform {

template<class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}

    T* pV;
};

namespace GFx { namespace AS3 {

class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits
{
};

namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits
{
};
}

namespace fl_utils {
class Timer;
}

}

namespace Instances {

namespace fl_events {

class EventDispatcher
{
public:
    const void* vtable;
    uint64_t unk08[0x0a];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};

}

namespace fl_utils {

class Timer : public fl_events::EventDispatcher
{
public:
    Timer(InstanceTraits::Traits& t)
        : fl_events::EventDispatcher(t)
    {
        vtable = &DAT_142ee2840;
        pIntervalTimer = 0;
        DelayTime = 0;
        RepeatCount = 0;
    }

    void* pIntervalTimer;   // +0x58
    uint64_t DelayTime;     // +0x60
    uint64_t RepeatCount;   // +0x68
};

}

}

namespace InstanceTraits { namespace fl_utils {

class Timer : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_utils::Timer> MakeInstance(Timer& t);
};

Pickable<Instances::fl_utils::Timer> Timer::MakeInstance(Timer& t)
{
    return Pickable<Instances::fl_utils::Timer>(new (t.Alloc()) Instances::fl_utils::Timer(t));
}

} }

} } }
}   // namespace f4m_1422a3f00

// @f4 0x1422a3f80
namespace f4m_1422a3f80 {
// src: PC_PDB_2019 0x1422a3f80 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* object) : pV(object) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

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

        // src: PDB 1.10.155 (base)
        class ASConstString : protected ASStringNodeHolder
        {
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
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

            namespace Abc
            {
                // src: PDB 1.10.155 (enum values)
                enum MultinameKind
                {
                    MN_QName = 0
                };

                // src: PDB 1.10.155 (enum values)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // src: PDB 1.10.155 (Convert2String, Assign, Pick, operator=, layout)
            class Value
            {
            public:
                CheckResult Convert2String(ASString& result) const;

                void Assign(const Value& other);
                void Pick(Object* object);

                template <class T>
                void Pick(Pickable<T> object)
                {
                    Pick(object.GetPtr());
                }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                template <class T>
                Value& operator=(Pickable<T> object)
                {
                    Pick(object);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM, Alloc)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    uint8_t unknown088[0x40];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class QName : public ClassTraits::Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (members, GetStringManager, GetClassTraitsQName, IsException)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::fl::QName& GetClassTraitsQName() const { return *TraitsQName; }
                bool IsException() const { return HandleException; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x90];
                bool HandleException;
                uint8_t unknown0a9[0x177];
                SPtr<ClassTraits::fl::QName> TraitsQName;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class QName;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    class Namespace;

                    // src: PDB 1.10.155 (base, constructor)
                    class QName : public Instances::fl::Object
                    {
                        friend class InstanceTraits::fl::QName;

                    protected:
                        QName(InstanceTraits::Traits& traits, const ASString& localName, Namespace* space);
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, MakeInstance)
                    class QName : public InstanceTraits::Traits
                    {
                    public:
                        Pickable<Instances::fl::QName> MakeInstance(InstanceTraits::Traits& traits, const ASString& localName,
                                                                    Instances::fl::Namespace* space)
                        {
                            return Pickable<Instances::fl::QName>(new (traits.Alloc()) Instances::fl::QName(traits, localName, space));
                        }
                    };
                }
            }

            // src: PDB 1.10.155 (members, kind tests, GetName, GetNamespace)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                Abc::MultinameKindBits getNamespaceBits() const
                {
                    return static_cast<Abc::MultinameKindBits>(static_cast<unsigned int>(Kind) &
                                                               static_cast<unsigned int>(Abc::MN_NS_Mask));
                }
                bool IsQName() const
                {
                    const Abc::MultinameKindBits bits = getNamespaceBits();
                    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
                }

                const Value& GetName() const { return Name; }
                Instances::fl::Namespace& FUN_1420a8e60() const;   // Multiname::GetNamespace (src: PDB 1.10.155)

                Abc::MultinameKind Kind;
                uint8_t unknown004[0xc];
                Value Name;
            };

            namespace Instances
            {
                namespace fl_utils
                {
                    // src: PDB 1.10.155 (base, members, MakeName)
                    class Proxy : public Instances::fl::Object
                    {
                    protected:
                        CheckResult MakeName(const Multiname& prop_name, Value& name) const;

                    public:
                        long callPropertyInd;
                        long deletePropertyInd;
                        long getDescendantsInd;
                        long getPropertyInd;
                        long hasPropertyInd;
                        long isAttributeInd;
                        long nextNameInd;
                        long nextNameIndexInd;
                        long nextValueInd;
                        long setPropertyInd;
                    };

                    CheckResult Proxy::MakeName(const Multiname& prop_name, Value& name) const
                    {
                        VM& machine = GetVM();

                        if (prop_name.IsQName())
                        {
                            // a qualified name becomes a new QName object built from its string form
                            StringManager& strings = GetStringManager();
                            const Value& nameValue = prop_name.GetName();
                            ASString str_name = strings.CreateEmptyString();

                            if (!nameValue.Convert2String(str_name))
                            {
                                return false;
                            }

                            InstanceTraits::fl::QName& qnameTraits =
                                static_cast<InstanceTraits::fl::QName&>(machine.GetClassTraitsQName().GetInstanceTraits());
                            name = qnameTraits.MakeInstance(qnameTraits, str_name, &prop_name.FUN_1420a8e60());
                        }
                        else
                        {
                            // any other kind of name is handed over as it is
                            name = prop_name.GetName();
                        }

                        return !machine.IsException();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a3f80
