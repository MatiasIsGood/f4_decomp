// src/f4staging/f4blk_142170000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142173210
namespace f4m_142173210 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_XML.cpp:3717 (XML::AS3descendants), AS3_Obj_XML.h:336,
//      AS3_Obj_XML.cpp:4362 (MakeXMLListInstance), AS3_Obj_XMLList.h:78 (XMLList), AS3_Obj_XMLList.cpp:118 (XMLList constructor),
//      AS3_Object.h:111 (Multiname constructor), AS3_Object.h:535 (Object), AS3_Instance.h:294 (Instance),
//      AS3_Traits.h:333 (Traits), AS3_Traits.h:787 (ClassTraits::Traits), AS3_VM.h:887 (XMLSupport), AS3_VM.h:1033 (VM),
//      AS3_Value.h:250 (Value), AS3_GC.h:66 (RefCountBaseGC), GFx_ASString.h:51 (ASStringNode), Kernel/SF_Array.h:39 (ArrayDefaultPolicy),
//      Kernel/SF_RefCount.h:301 (Pickable), Kernel/SF_Types.h:388 (SF_INLINE placement new)
// src: PC_PDB_2019 0x142173210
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
inline void* operator new(Scaleform::UPInt n, void* ptr) { return ptr; (n); }
inline void operator delete(void* ptr, void* ptr2);
namespace Scaleform {
inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}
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
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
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
enum PickType { PickValue };
template <typename T>
class Pickable
{
public:
    Pickable() : pV(0) {}
    explicit Pickable(T* p) : pV(p) {}
    Pickable(T* p, PickType) : pV(p)
    {
        if (pV)
            pV->AddRef();
    }
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
    T* GetPtr() const { return pV; }
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }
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
    __forceinline ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
    ASString        CreateEmptyString() const                       { return ASString(pStringManager->GetEmptyStringNode()); }
    __forceinline ASString        CreateConstString(const char* pstr) const       { return pStringManager->CreateConstString(pstr); }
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
    typedef SPtr<T> SelfType;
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
    ~SPtr()
    {
        Release();
    }
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
    SelfType& operator =(const SelfType& other)
    {
        return Set(other);
    }
    SelfType& operator =(ObjType* p)
    {
        return SetPtr(p);
    }
    SelfType& operator =(Pickable<ObjType> v)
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
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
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
    operator ObjType*() const
    {
        return pObject;
    }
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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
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
    enum MultinameKind
    {
        MN_QName = 0,
        MN_Invalid = 0x20
    };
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
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    Value(const ASString& v);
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
    void Pick(Pickable<OT> v) { Pick(v.GetPtr()); }
    void Pick(Object* v);
    template <typename OT>
    Value& operator =(Pickable<OT> v) { Pick(v); return *this; }
    static const Value& GetUndefined();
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
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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
    enum
    {
        Mask_State = 0x7,
        Shift_State = 28,
        Flag_ToBeFinalized = 0x0400000,
        Mask_RefCount = 0x03FFFFF
    };
    enum States
    {
        State_InUse = 0
    };
    void Increment() const
    {
        ++RefCount;
    }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
    void ReleaseInternal() const;
public:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
    inline void Release() const;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
    virtual ~RefCountBaseGC();
    virtual void Finalize_GC() ;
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
namespace Instances { namespace fl
{
    class Namespace : public GASRefCountBase
    {
    };
    class QName;
}}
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
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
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
    void* Alloc() const;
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
    public:
        InstanceTraits::Traits& GetInstanceTraits() const
        {
            return *ITraits;
        }
    private:
        char padITraits[0xc8 - sizeof(AS3::Traits)];
        SPtr<InstanceTraits::Traits> ITraits;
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
public:
    Instance(InstanceTraits::Traits& t);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    public:
        Object(InstanceTraits::Traits& t) : Instance(t) {}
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
namespace Instances { namespace fl
{
    class XML;
}}
class XMLSupport : public GASRefCountBase
{
public:
    virtual ~XMLSupport();
    virtual void ForEachChild_GC(RefCountBaseGC<Mem_Stat>::Collector* prcc, RefCountBaseGC<Mem_Stat>::GcOp op) const;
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
    const XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
private:
    bool                InDestructor;
    AS3::StringManager& StringManagerRef;
    char                padXMLSupport[0x38 - 0x18];
    SPtr<XMLSupport>    XMLSupport_;
    char                padPublicNamespace[0x1a8 - 0x40];
    SPtr<Instances::fl::Namespace> PublicNamespace;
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
        Pickable<XMLList> MakeXMLListInstance();
        void AS3descendants(Value& result, unsigned argc, const Value* const argv);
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
        virtual void GetDescendants(XMLList& list, const Multiname& prop_name);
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
        __forceinline XMLList(InstanceTraits::Traits& t)
        : Instances::fl::Object(t)
        , TargetProperty(0)
        {
        }
        ~XMLList();
        Pickable<XMLList> DeepCopy(XML* parent);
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
namespace InstanceTraits { namespace fl
{
    class XMLList : public fl::Object
    {
    public:
        static __forceinline Pickable<Instances::fl::XMLList> MakeInstance(XMLList& t)
        {
            return Pickable<Instances::fl::XMLList>(new(t.Alloc()) Instances::fl::XMLList(t));
        }
    };
}}
namespace Instances { namespace fl
{
    inline __forceinline Pickable<XMLList> XML::MakeXMLListInstance()
    {
        InstanceTraits::fl::XMLList& itr = static_cast<InstanceTraits::fl::XMLList&>(GetVM().GetXMLSupport().GetClassTraitsXMLList()->GetInstanceTraits());
        return itr.MakeInstance(itr);
    }
    void XML::AS3descendants(Value& result, unsigned argc, const Value* const argv)
    {
        Pickable<XMLList> list = MakeXMLListInstance();
        result = list;
        Multiname mn(GetVM().GetPublicNamespace(), argc == 0 ? Value(GetVM().GetStringManager().CreateConstString("*")) : argv[0]);
        GetDescendants(*list, mn);
    }
}}
}}}
}   // namespace f4m_142173210

// @f4 0x142173450
namespace f4m_142173450 {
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
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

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

            class Object;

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
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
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

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& FUN_1420a8e60() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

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
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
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
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

                        VM& GetVM() const { return pTraits->GetVM(); }


                        void* unk08[4];
                        Traits* pTraits;

                    };

                    // stand-in: vtable slot 7 of an object collects its descendants matching a name
                    class DescendantsView
                    {
                    public:
                        virtual void vf00();
                        virtual void vf08();
                        virtual void vf10();
                        virtual void vf18();
                        virtual void vf20();
                        virtual void vf28();
                        virtual void vf30();
                        virtual void GetDescendants(XMLList* list, const Multiname& mn);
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


                        void AS3descendants(Value& result, unsigned argc, const Value* const argv);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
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

                    // src: PC_PDB_2019 0x142173450
                    void XMLList::AS3descendants(Value& result, unsigned argc, const Value* const argv)
                    {
                        Multiname mn(GetVM().GetPublicNamespace(), argc == 0 ? Value(GetVM().GetStringManager().CreateConstString("*")) : argv[0]);
                        XMLList* list = MakeListX(GetInstanceTraits()).GetPtr();
                        result.Pick(reinterpret_cast<AS3::Object*>(list));
                        reinterpret_cast<DescendantsView*>(this)->GetDescendants(list, mn);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142173450

// @f4 0x142173770
namespace f4m_142173770 {
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_XML.cpp:3732 (XML::AS3elements), AS3_Obj_XML.cpp:4362 (MakeXMLListInstance),
//      AS3_Obj_XMLList.h:475 (InstanceTraits::fl::XMLList::MakeInstance), AS3_Obj_XMLList.h:78 (XMLList), AS3_Obj_XML.h:132 (XML),
//      AS3_Object.h:535 (Object), AS3_Object.h:97 (Multiname), AS3_Instance.h:294 (Instance), AS3_GC.h:65 (RefCountBaseGC),
//      AS3_GC.h:1373 (GASRefCountBase), AS3_VM.h:887 (XMLSupport), AS3_VM.h:2687 (VM::GetXMLSupport), AS3_Value.h:250 (Value),
//      AS3_Abc_Type.h:134 (SPtr), GFx_ASString.h:51 (ASStringNode), Kernel/SF_RefCount.h:304 (Pickable), Kernel/SF_Array.h:33 (ArrayDefaultPolicy)
// src: PC_PDB_2019 0x142173770

namespace Scaleform {
typedef size_t     UPInt;
typedef __int64    SPInt;
typedef long       SInt32;
typedef unsigned long UInt32;
typedef unsigned short UInt16;
typedef double     Double;

inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}
}

inline void* operator new(Scaleform::UPInt n, void* ptr) { return ptr; (n); }
inline void  operator delete(void* ptr, void* ptr2);

namespace Scaleform {

enum PickType { PickValue };

template <typename T>
class Pickable
{
public:
    Pickable() : pV(NULL) {}
    explicit Pickable(T* p) : pV(p) {}
    Pickable(T* p, PickType) : pV(p)
    {
        if (pV)
            pV->AddRef();
    }
    template <typename OT>
    Pickable(const Pickable<OT>& other) : pV(other.GetPtr()) {}
    T* GetPtr() const { return pV; }
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }
private:
    T* pV;
};

enum { Stat_Default_Mem = 2 };

template<int Stat>
class NewOverrideBase
{
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Array.h (ArrayLH and its data)
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH : AllocatorBaseLH<SID>, ConstructorMov<T> {};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    ArrayDefaultPolicy(const ArrayDefaultPolicy&) : Capacity(0) {}
private:
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    T*       Data;
    UPInt    Size;
    SizePolicy Policy;
    ArrayDataBase() : Data(0), Size(0), Policy() {}
};

template<class ArrayData> class ArrayBase
{
public:
    ArrayBase() {}
protected:
    ArrayData Data;
};

template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy> >
{
public:
    ArrayLH() : ArrayBase<ArrayDataBase<T, AllocatorLH<T, SID>, SizePolicy> >() {}
};

class StringBuffer;

} // namespace Scaleform

namespace Scaleform { namespace GFx {

class ASStringManager;

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ASString.h:51 (ASStringNode)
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
    ASStringManager* GetManager() const { return pManager; }
    void AddRef() { RefCount++; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();
};

struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0) : pNode(pnode) {}
    ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
    ASStringNode* pNode;
};

class ASString;

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* pnode)
    : ASStringNodeHolder(pnode)
    {
    }
    explicit ASConstString(const ASString& other);
    ASConstString(const ASConstString& other)
    : ASStringNodeHolder(other)
    {
    }
    ASStringNode* GetNode() const { return pNode; }
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode)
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

inline
ASConstString::ASConstString(const ASString& other)
: ASStringNodeHolder(other.GetNode())
{
}

class ASStringManager
{
public:
    ASString CreateConstString(const char* pstr)
    {
        return ASString(CreateConstStringNode(pstr, SFstrlen(pstr), 0));
    }
    ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, UInt32 stringFlags);
};

class ASStringBuiltinManager
{
    ASStringNodeHolder Builtins[65];
    ASStringManager* pStringManager;
public:
    ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }
};

}} // namespace Scaleform::GFx

namespace Scaleform { namespace GFx { namespace AS3 {

typedef GFx::ASStringBuiltinManager StringManager;

class Object;
class Traits;
class VM;
class WeakProxy;
class Class;
class NamespaceArray;
class GlobalSlotIndex;

namespace Instances
{
    class Function;
    class ThunkFunction;
    namespace fl
    {
        class Namespace;
        class QName;
        class XML;
        class XMLList;
    }
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_GC.h (RefCountBaseGC, GASRefCountBaseType)
enum { Mem_Stat = 328 };

template <int Stat = Stat_Default_Mem> class RefCountCollector;

template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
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
        mutable Collector*  _pRCC;
        mutable UPInt       pRCCRaw;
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
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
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

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Abc/AS3_Abc_Type.h:134 (SPtr)
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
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
    ~SPtr()
    {
        Release();
    }
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
    SelfType& operator =(const SelfType& other) { return Set(other); }
    SelfType& operator =(ObjType* p) { return SetPtr(p); }
    SelfType& operator =(Pickable<ObjType> v) { return Pick(v); }
    SelfType& Pick(Pickable<ObjType> v)
    {
        if (v.GetPtr() != pObject)
        {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SelfType& SetPtr(ObjType* p)
    {
        if (p != pObject)
        {
            if (p)
                p->AddRef();
            Release();
            pObject = p;
        }
        return *this;
    }
    SelfType& Set(const SelfType& other)
    {
        if (&other != this)
        {
            other.AddRef();
            Release();
            pObject = other.pObject;
        }
        return *this;
    }
    ObjType* operator->() const { return pObject; }
    ObjType& operator*() const { return *pObject; }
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
            if ((UPInt)pObject & 1)
                pObject = (ObjType*)((UPInt)pObject - 1);
            else
                pObject->Release();
        }
    }
private:
    mutable ObjType* pObject;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Value.h:250 (Value)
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
    enum { kindMask = 0x1F, weakRefMask = 0x200 };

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
    Value(const ASString& v);
    ~Value()
    {
        Release();
    }
    void Pick(Object* v);
    template <typename OT>
    Value& operator =(Pickable<OT> v)
    {
        Pick(v.GetPtr());
        return *this;
    }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }

private:
    void AddRefInternal() const;
    void ReleaseInternal();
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
                ReleaseInternal();
        }
    }
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool    VBool;
        SInt32  VInt;
        UInt32  VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class*  VClass;
        Instances::Function* VFunct;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
    };
    union V2U
    {
        Object* VObj;
        const AS3::Traits* pTraits;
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
    UInt32 Flags;
    Extra  Bonus;
    VU     value;
};

class CheckResult
{
public:
    operator bool() const { return Result; }
private:
    bool Result;
};

enum Boolean3 { undefined3, true3, false3 };

class SlotInfo
{
public:
    enum Attribute
    {
        aNone       = 0,
        aReadOnly   = 1 << 0,
        aDontEnum   = 1 << 1,
        aDontDelete = 1 << 2,
        aInternal   = 1 << 3,
        aCppBinding = 1 << 4
    };
};

class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(GlobalSlotIndex ind);
};

class PropRef
{
};

namespace Abc
{
    enum MultinameKind
    {
        MN_QName        = 0x00,
        MN_QNameA       = 0x08,
        MN_RTQName      = 0x01,
        MN_RTQNameA     = 0x09,
        MN_RTQNameL     = 0x05,
        MN_RTQNameLA    = 0x0D,
        MN_Multiname    = 0x02,
        MN_MultinameA   = 0x0A,
        MN_MultinameL   = 0x06,
        MN_MultinameLA  = 0x0E,
        MN_Typename     = 0x10,
        MN_Invalid      = 0x20
    };
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h:97 (Multiname)
class Multiname
{
public:
    Multiname(Instances::fl::Namespace& ns, const Value& name);
private:
    Abc::MultinameKind      Kind;
    SPtr<GASRefCountBase>   Obj;
    Value                   Name;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h:333 (Traits; the VM pointer and the end of the class)
class Traits : public GASRefCountBase
{
public:
    void* Alloc() const;
    VM& GetVM() const { return *pVM; }
private:
    char  pad0[0x80 - sizeof(GASRefCountBase)];
    VM*   pVM;
    char  pad1[0xc8 - 0x88];
};

namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
    namespace fl
    {
        class Object : public CTraits
        {
        };
        class XMLList;
    }
}

namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    public:
        SPtr<InstanceTraits::Traits> ITraits;
        InstanceTraits::Traits& GetInstanceTraits() const
        {
            return *ITraits;
        }
    };
}

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h:535 (Object)
class Object : public GASRefCountBase
{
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
    virtual void InitInstance(bool = false);
    virtual void AddDynamicSlotValuePair(const Value& prop_name, const Value& v, SlotInfo::Attribute a = SlotInfo::aNone);
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const;
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
    virtual PropRef FindDynamicSlot(const Multiname& mn);
    virtual const SlotInfo* InitializeOnDemand(const SlotInfo* si, const ASString& name, const Instances::fl::Namespace& ns, UPInt& index);
    VM& GetVM() const
    {
        return GetTraits().GetVM();
    }
    Traits& GetTraits()
    {
        return *pTraits;
    }
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
private:
    SPtr<Traits> pTraits;
    void*        DynAttrs;
    void*        pUserDataHolder;
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Instance.h:294 (Instance)
class Instance : public Object
{
public:
    Instance(InstanceTraits::Traits& t);
    virtual void Construct(Value& result, unsigned argc, const Value* argv, bool extCall = false);
};

namespace Instances { namespace fl {

class Object : public Instance
{
public:
    Object(InstanceTraits::Traits& t) : Instance(t) {}
};

class Namespace : public GASRefCountBase
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_XMLList.h:78 (XMLList)
class XMLList : public Object
{
public:
    XMLList(InstanceTraits::Traits& t)
    : Object(t)
    , TargetProperty(0)
    {
    }
private:
    SPtr<Object>    TargetObject;
    ASStringNode*   TargetProperty;
    SPtr<Namespace> TargetNamespace;
public:
    ArrayLH<SPtr<XML> > List;
};

}} // namespace Instances::fl

namespace InstanceTraits { namespace fl {

class XMLList : public Object
{
public:
    static Pickable<Instances::fl::XMLList> MakeInstance(XMLList& t)
    {
        return Pickable<Instances::fl::XMLList>(new(t.Alloc()) Instances::fl::XMLList(t));
    }
};

}} // namespace InstanceTraits::fl

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h:887 (XMLSupport)
class XMLSupport : public GASRefCountBase
{
public:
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

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h:2711 (VM members StringManagerRef, XMLSupport_, PublicNamespace)
class VM
{
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
    const XMLSupport& GetXMLSupport() const
    {
        return *XMLSupport_;
    }
    Instances::fl::Namespace& GetPublicNamespace() const
    {
        return *PublicNamespace;
    }
private:
    char                pad0[0x10];
    AS3::StringManager& StringManagerRef;
    char                pad1[0x38 - 0x18];
    SPtr<XMLSupport>    XMLSupport_;
    char                pad2[0x1a8 - 0x40];
    SPtr<Instances::fl::Namespace> PublicNamespace;
};

namespace Instances { namespace fl {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/AS3_Obj_XML.h:132 (XML)
class XML : public Object
{
public:
    typedef ArrayLH<SPtr<Namespace> > NamespaceH;
    enum Kind { kNone, kElement, kText, kComment, kInstruction, kAttr };

    Pickable<XMLList> MakeXMLListInstance()
    {
        InstanceTraits::fl::XMLList& itr = static_cast<InstanceTraits::fl::XMLList&>(GetVM().GetXMLSupport().GetClassTraitsXMLList()->GetInstanceTraits());
        return itr.MakeInstance(itr);
    }

    void AS3elements(Value& result, unsigned argc, const Value* const argv);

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
    virtual void GetChildren(Instances::fl::XMLList& list, Kind k, const ASString* name = 0);
protected:
    ASString    Text;
    SPtr<XML>   Parent;
};

void XML::AS3elements(Value& result, unsigned argc, const Value* const argv)
{
    Pickable<XMLList> list = MakeXMLListInstance();
    result = list;

    Multiname mn(GetVM().GetPublicNamespace(), argc == 0 ? Value(GetVM().GetStringManager().CreateConstString("*")) : argv[0]);
    GetChildren(*list, mn);
}

}} // namespace Instances::fl

}}} // namespace Scaleform::GFx::AS3
}   // namespace f4m_142173770

// @f4 0x1421739b0
namespace f4m_1421739b0 {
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
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0) { return ASString(CreateConstStringNode(pstr, length, stringFlags)); }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }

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

            class Object;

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
                    kString = 10
                };

                Value(const ASString& v);
                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), p1(other.p1), p2(other.p2)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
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

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                const ASString& AsString() const { return reinterpret_cast<const ASString&>(p1); }
                void Pick(Object* v);
                CheckResult Convert2String(ASString& result) const;

            private:
                void AddRefInternal() const;
                void AddRefWeakRef() const;
                void ReleaseInternal();
                void ReleaseWeakRef();

            public:
                unsigned Flags;
                void* Bonus;
                void* p1;
                void* p2;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                }
            }

            class Multiname
            {
            public:
                const Value& GetName() const { return Name; }
                int GetNsKind() const { return Kind & 3; }
                enum NsType { NS_Qualified = 0, NS_Runtime = 1, NS_Multi = 2, NS_Mask = 3 };
                NsType GetNsType() const { return static_cast<NsType>(Kind & NS_Mask); }
                bool IsQName() const
                {
                    switch (GetNsType())
                    {
                    case NS_Qualified:
                    case NS_Runtime:
                        return true;
                    default:
                        return false;
                    }
                }
                // GetNamespace: out of line and unnamed in the symbol map
                Instances::fl::Namespace& FUN_1420a8e60() const;
                Multiname(Instances::fl::Namespace& ns, const Value& name);

                int Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateEmptyString() { return pStringManager->CreateEmptyString(); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            namespace Instances
            {
                namespace fl
                {
                    // stand-in: only the URI and the prefix are reached here
                    class Namespace : public RefCountBaseGC<328>
                    {
                    public:
                        const ASString& GetUri() const { return Uri; }
                        const Value& GetPrefix() const { return Prefix; }

                        void* unk28[2];
                        ASString Uri;
                        void* unk40;
                        Value Prefix;
                    };
                }
            }

            namespace InstanceTraits
            {
                class Traits;
            }

            // stand-in: class traits keep the instance traits at 0xc8
            class ClassTraitsXMLList
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                void* unk00[25];
                InstanceTraits::Traits* ITraits;
            };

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
                virtual ClassTraitsXMLList& GetClassTraitsXMLList() const;
                InstanceTraits::Traits& GetITraitsXMLList() const { return GetClassTraitsXMLList().GetInstanceTraits(); }
            };

            // stand-in: only the fields reached here
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace.pObject; }
                XMLSupport& GetXMLSupport() const { return *pXMLSupport; }
                Instances::fl::Namespace* GetDefXMLNamespace() const { return DefXMLNamespace.pObject; }

                void* unk00[2];
                StringManager& StringManagerRef;
                void* unk18[4];
                XMLSupport* pXMLSupport;
                void* unk40[45];
                SPtr<Instances::fl::Namespace> PublicNamespace;
                void* unk1b0[26];
                SPtr<Instances::fl::Namespace> DefXMLNamespace;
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
                        virtual void GetElements(XMLList* list, const Multiname& mn);
                        virtual void vf130();
                        virtual void vf138();
                        virtual void vf140();
                        virtual void vf148();
                        virtual void vf150();
                        virtual void vf158();
                        virtual void CollectAttributes(XMLList* list);
                        virtual void vf168();
                        virtual void vf170();
                        virtual void vf178();
                        virtual Namespace* FindNamespaceByURI(const ASString& uri, XML* stop);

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


                        void AS3elements(Value& result, unsigned argc, const Value* const argv);
                        Pickable<XMLList> MakeListX(InstanceTraits::Traits& itr)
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

                    // src: PC_PDB_2019 0x1421739b0
                    void XMLList::AS3elements(Value& result, unsigned argc, const Value* const argv)
                    {
                        XMLList* list = MakeListX(GetInstanceTraits()).GetPtr();
                        result.Pick(reinterpret_cast<AS3::Object*>(list));

                        Multiname mn(GetVM().GetPublicNamespace(), argc == 0 ? Value(GetVM().GetStringManager().CreateConstString("*")) : argv[0]);
                        const UPInt size = List.GetSize();
                        for (UPInt i = 0; i < size; ++i)
                            List[i]->GetElements(list, mn);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1421739b0
