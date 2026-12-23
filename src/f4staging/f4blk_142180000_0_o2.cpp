// src/f4staging/f4blk_142180000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142180020
namespace f4m_142180020 {
extern void FUN_1421615d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_142180020(int64_t argument1,int64_t argument2)
{

  FUN_1421615d0((uint64_t)(argument1 + 0x10), (uint64_t)(argument1 + 0x10), (uint64_t)(&argument2), (uint64_t)(((*(uint32_t *)(*(int64_t *)(argument2 + 0x38) + 0x1c) & 0xffffff) << 2) ^
                (uint32_t)((*(int64_t *)(argument2 + 0x28) << 0x3c) >> 0x3c)));
  return;
}
}   // namespace f4m_142180020

// @f4 0x1421801f0
namespace f4m_1421801f0 {
namespace Scaleform {
template <class T> class Pickable { public: T* pV; };
namespace GFx {
class ASString { public: void* pNode; };
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }
namespace ClassTraits { class Traits; }
class SlotInfo { public: enum BindingType { BT_Unknown, BT_Value }; };
class AbsoluteIndex {
public:
    explicit AbsoluteIndex(size_t ind) : Index(ind) {}
    size_t Index;
};
class Traits {
public:
    void AddSlotValueCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr);
protected:
    void AddSlotCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr, SlotInfo::BindingType bt, AbsoluteIndex ind, bool isConst);
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    size_t FixedValueSlotNumber;   // 60
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1421801f0
void Traits::AddSlotValueCPP(const ASString& name, Pickable<const Instances::fl::Namespace> ns, const ClassTraits::Traits* ctr) {
    AddSlotCPP(name, ns, ctr, SlotInfo::BT_Value, AbsoluteIndex(FixedValueSlotNumber++), false);
}
}   // namespace f4m_1421801f0

// @f4 0x142180220
namespace f4m_142180220 {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorDH {
    void* Heap;
};

template <class T, class Allocator, class Policy>
class ArrayDataBase {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void ResizeNoConstruct(const void* heap, unsigned __int64 newCount);
};

template <class T, int N, class Policy>
class ArrayDH {
public:
    ArrayDataBase<T, AllocatorDH<T, N>, Policy> Data;
    AllocatorDH<T, N> Alloc;
};

namespace GFx { namespace AS3 {

class NamespaceArray;

template <unsigned HeapId>
class RefCountBaseGC {
    char Reserved[0x20];
    unsigned int RefCount;

    void ReleaseInternal() const;

public:
    void AddRef()
    {
        RefCount = (RefCount + 1) & 0x8fbfffffu;
    }
    void Release()
    {
        if (!((unsigned __int64)this & 1) && (RefCount & 0x3fffffu)) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <class T>
class SPtr {
public:
    T* Ptr;
};

namespace Instances { namespace fl {

class Namespace : public RefCountBaseGC<328> {
public:
    char Pad0[4];
    unsigned char Flags;
    char Pad1[0xf];
    void* URI;
};

}}

class NamespaceArray {
public:
    ArrayDH<SPtr<Instances::fl::Namespace>, 2, ArrayDefaultPolicy> Namespaces;

    // src: PC_PDB_2019 0x142180220
    void AddUnique(const NamespaceArray& other);
};

void NamespaceArray::AddUnique(const NamespaceArray& other)
{
    typedef Instances::fl::Namespace Namespace;
    unsigned __int64 count = other.Namespaces.Data.Size;
    for (unsigned __int64 i = 0; i < count; ++i) {
        Namespace* ns = other.Namespaces.Data.Data[i].Ptr;
        bool duplicate = false;
        for (unsigned __int64 j = 0; j < Namespaces.Data.Size; ++j) {
            Namespace* existing = Namespaces.Data.Data[j].Ptr;
            if (existing->URI == ns->URI && ((existing->Flags ^ ns->Flags) & 0xf) == 0) {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
            continue;

        if (ns)
            ns->AddRef();
        Namespaces.Data.ResizeNoConstruct(Namespaces.Alloc.Heap, Namespaces.Data.Size + 1);
        SPtr<Namespace>* slot = &Namespaces.Data.Data[Namespaces.Data.Size - 1];
        if (slot) {
            slot->Ptr = ns;
            if (ns)
                ns->AddRef();
        }
        if (ns)
            ns->Release();
    }
}

}} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142180220

// @f4 0x142180330
namespace f4m_142180330 {
struct Variant_142180330 {
    int32_t bits;                
    uint64_t value;              
    uint64_t extra;              
};

void FUN_1420c6b30(uint32_t* flags, uint32_t value);
void FUN_1420c6890(uint32_t* flags, uint32_t value);

struct Element_142180330 {
    uint64_t unk00;              
    Variant_142180330 variant;   
    uint64_t unk18;              
    uint64_t unk20;              
    uint64_t unk28;
};

struct Object_142180330 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    Element_142180330 elements[1]; 
};

struct Owner_142180330 {
    uint64_t unk00;                   
    uint64_t index;                   
    uint64_t limit;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint64_t unk38;                   
    uint64_t unk40;                   
    uint64_t unk48;                   
    uint64_t unk50;                   
    Object_142180330* collection; 
};

int64_t FUN_142161fd0(Object_142180330** collection, uint64_t* index);
void FUN_142161210(Object_142180330** collection, uint64_t* index);
void FUN_142080fd0(Variant_142180330* out, Variant_142180330* in);

void FUN_142180330(Owner_142180330* owner)
{
    int bits = 0;
    Variant_142180330 variant;
    variant.bits = bits;
    variant.value = 0;

    while (owner->index <= owner->limit) {
        int64_t pos = FUN_142161fd0(&owner->collection, &owner->index);
        if (pos >= 0) {
            Element_142180330* element = &owner->collection->elements[pos];
            if (element) {
                FUN_142080fd0(&variant, &element->variant);
                bits = variant.bits;
                if (((uint8_t)bits & 0x1f) != 0)
                    break;
                FUN_142161210(&owner->collection, &owner->index);
                bits = variant.bits;
            }
        }
        ++owner->index;
    }

    if ((bits & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bits >> 9) & 1)
            reinterpret_cast<void (*)(Variant_142180330*)>(FUN_1420c6b30)(&variant);
        else
            reinterpret_cast<void (*)(Variant_142180330*)>(FUN_1420c6890)(&variant);
    }
}
}   // namespace f4m_142180330

// @f4 0x142180470
namespace f4m_142180470 {
extern void FUN_1420868a0(uint64_t, uint64_t, uint64_t);
extern void FUN_1420cbf50(uint64_t, uint64_t, uint64_t);

void FUN_142180470(int64_t *argument1,uint64_t *argument2)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value1 = argument2[1];
  value2 = *argument2;
  if (value1 != 0) {
    value3 = argument1[1];
    FUN_1420cbf50((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(value3 + value1));
    FUN_1420868a0((uint64_t)(value3 * 0x20 + *argument1), (uint64_t)(value1), (uint64_t)(value2));
  }
  return;
}
}   // namespace f4m_142180470

// @f4 0x1421804d0
namespace f4m_1421804d0 {
extern void FUN_1420868a0(uint64_t, uint64_t, uint64_t);
extern void FUN_1420cbf50(uint64_t, uint64_t, uint64_t);

void FUN_1421804d0(int64_t *argument1,uint64_t argument2,int64_t argument3)
{
  int64_t value1;

  if (argument3 != 0) {
    value1 = argument1[1];
    FUN_1420cbf50((uint64_t)(argument1), (uint64_t)(argument1[3]), (uint64_t)(argument3 + value1));
    FUN_1420868a0((uint64_t)(value1 * 0x20 + *argument1), (uint64_t)(argument3), (uint64_t)(argument2));
  }
  return;
}
}   // namespace f4m_1421804d0

// @f4 0x142180530
namespace f4m_142180530 {
struct RefObject_142180530
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint32_t refCount;  
};

struct Container_142180530
{
    RefObject_142180530** data;  
    size_t count;                
};
void FUN_1420cbbf0(void*,void*,uint64_t);

void FUN_142180530(Container_142180530* container, RefObject_142180530** sources, size_t count)
{
    if (count == 0)
        return;

    size_t oldCount = container->count;
    FUN_1420cbbf0((void*)container, (void*)container, count + oldCount);

    RefObject_142180530** dest = container->data + oldCount;
    for (size_t i = 0; i < count; ++i)
    {
        if (dest != 0)
        {
            RefObject_142180530* obj = *sources;
            *dest = obj;
            if (obj != 0)
                obj->refCount = (obj->refCount + 1) & 0x8fbfffff;
        }
        ++sources;
        ++dest;
    }
}
}   // namespace f4m_142180530

// @f4 0x1421805e0
namespace f4m_1421805e0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421805e0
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
    void PushBack(const ValueType& val);
    const MemoryHeap* pHeap;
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
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const;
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
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>     BaseType;
    template<class CRef>
    void Set(const CRef& key)
    {
        BaseType::Set(pHeap, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
    };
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
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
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
    inline void    Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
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
enum PickType { PickValue };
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
};
namespace ClassTraits
{
    class Traits;
}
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
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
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
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void Append(const SparseArray& other, UPInt ind, UPInt num);
    const Value& At(UPInt ind) const;
    UPInt GetSize() const { return Length; }
private:
    UPInt GetValueHLowInd() const
    {
        return ValueHLowInd;
    }
    UPInt GetValueHHighInd() const
    {
        return ValueHHighInd;
    }
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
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
void SparseArray::Append(const SparseArray& other, UPInt ind, UPInt num)
{
    const UPInt sizeO = other.GetSize();
    if (Length == ValueA.GetSize())
    {
        for (UPInt i = 0; i < num && (ind + i) < sizeO; ++i)
            ValueA.PushBack(other.At(ind + i));
        Length = ValueA.GetSize();
    } else
    {
        for (UPInt i = 0; i < num && (ind + i) < sizeO; ++i)
        {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, other.At(ind + i));
            ++Length;
        }
    }
}
// @f4-second-body 0x142181040
const Value& SparseArray::At(UPInt ind) const
{
    if (ind < ValueA.GetSize())
        return ValueA[ind];
    else if (ind < GetValueHLowInd() || ind > GetValueHHighInd())
        return DefaultValue;
    else
    {
        const Value* vp;
        if ((vp = ValueH.Get(ind)) != 0)
            return *vp;
        else
            return DefaultValue;
    }
}
}
}}}
}   // namespace f4m_1421805e0

// @f4 0x142180770
namespace f4m_142180770 {
typedef unsigned __int64 UPInt;

struct Value {
    UPInt m[4];
};

void FUN_1420cbf50(void* pData, void* heap, UPInt newSize);
void FUN_1420868a0(Value* dst, UPInt count, const Value* src);

struct NodeRef {
    const UPInt* pFirst;
    const Value* pSecond;
    NodeRef() {}
    NodeRef(const UPInt& f, const Value& s) : pFirst(&f), pSecond(&s) {}
};

void FUN_1421613a0(void* pHash, void* heap, const NodeRef& key);

struct ArrayDH {
    Value* Data;
    UPInt Size;
    UPInt Policy;
    void* pHeap;

    UPInt GetSize() const { return Size; }
    const Value* GetDataPtr() const { return Data; }
    const Value& operator[](UPInt i) const { return Data[i]; }
    void Append(const Value other[], UPInt size)
    {
        if (size)
        {
            UPInt oldSize = Size;
            FUN_1420cbf50(this, pHeap, Size + size);
            FUN_1420868a0(Data + oldSize, size, other);
        }
    }
};

struct HashDH {
    void* pTable;
    void* pHeap;
    void SetRef(const NodeRef& e) { FUN_1421613a0(this, pHeap, e); }
    void Set(const UPInt& key, const Value& v)
    {
        NodeRef e(key, v);
        FUN_1421613a0(this, pHeap, e);
    }
};

struct SparseArray {
    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    Value DefaultValue;
    ArrayDH ValueA;
    HashDH ValueH;

    bool IsContiguous() const { return Length == ValueA.GetSize(); }
    void PushBackSparse(const Value& v)
    {
        ValueHHighInd = Length;
        ValueH.Set(ValueHHighInd, v);
        ++Length;
    }
    void Append(const ArrayDH& x);
};

// src: PC_PDB_2019 0x142180770
void SparseArray::Append(const ArrayDH& x)
{
    const UPInt size = x.GetSize();
    if (IsContiguous())
    {
        ValueA.Append(x.GetDataPtr(), size);
        Length = ValueA.GetSize();
    }
    else if (size)
    {
        NodeRef e;
        e.pFirst = &ValueHHighInd;
        for (UPInt i = 0; i < size; ++i)
        {
            ValueHHighInd = Length;
            e.pSecond = &x[i];
            ValueH.SetRef(e);
            ++Length;
        }
    }
}
}   // namespace f4m_142180770

// @f4 0x142180840
namespace f4m_142180840 {
// src: PC_PDB_2019 0x142180840 (Scaleform::GFx::AS3::Impl::SparseArray::Append, Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp)
// Appends num values of x starting at ind: pushed onto the dense array while the array is dense, otherwise stored in
// the sparse hash at the next index.

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, int SID>
struct AllocatorLH {
};

// src: Scaleform SDK (ArrayData)
template <class T, class Allocator, class SizePolicy>
struct ArrayData {
    typedef T ValueType;

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void PushBack(const T& val);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    const ValueType& operator[](UPInt index) const { return Data.Data[index]; }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

// src: Scaleform SDK (ArrayLH)
template <class T, int SID, class SizePolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> > {
};

// src: Scaleform SDK (FixedSizeHash)
template <class C>
class FixedSizeHash {
};

// src: Scaleform SDK (HashNode)
template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}

        const C* pFirst;
        const U* pSecond;
    };

    struct NodeHashF {
    };

    struct NodeAltHashF {
    };
};

// src: Scaleform SDK (HashsetCachedNodeEntry)
template <class C, class HashF>
class HashsetCachedNodeEntry {
};

// src: Scaleform SDK (HashSetBase)
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    template <class CRef>
    void Set(void* pmemAddr, const CRef& key);

    void* pTable;
};

// src: Scaleform SDK (HashSetDH)
template <class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> {
public:
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry> BaseType;

    template <class CRef>
    void Set(const CRef& key) { BaseType::Set(pHeap, key); }

    void* pHeap;
};

// src: Scaleform SDK (HashDH)
template <class C, class U, class HashF, int SID, class HashNode, class HashEntry>
class HashDH {
public:
    void Set(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Set(e);
    }

    HashSetDH<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, SID, HashEntry> mHash;
};

namespace GFx {
namespace AS3 {

// src: Scaleform SDK (AS3 Value, 32 bytes)
class Value {
public:
    unsigned Flags;
    void* Bonus;
    void* value[2];
};

namespace Impl {

class SparseArray {
public:
    typedef HashNode<UPInt, Value, FixedSizeHash<UPInt> > ValueHashNode;

    bool IsDense() const { return Length == ValueA.GetSize(); }
    void Append(const ArrayLH<Value, 2, ArrayDefaultPolicy>& x, UPInt ind, UPInt num);

    UPInt Length;
    UPInt ValueHLowInd;
    UPInt ValueHHighInd;
    const Value DefaultValue;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
    HashDH<UPInt, Value, FixedSizeHash<UPInt>, 2, ValueHashNode,
           HashsetCachedNodeEntry<ValueHashNode, ValueHashNode::NodeHashF> > ValueH;
};

void SparseArray::Append(const ArrayLH<Value, 2, ArrayDefaultPolicy>& x, UPInt ind, UPInt num)
{
    const UPInt size = x.GetSize();

    if (IsDense())
    {
        for (UPInt i = 0; i < num && ind + i < size; ++i)
            ValueA.PushBack(x[ind + i]);

        Length = ValueA.GetSize();
    }
    else
    {
        for (UPInt i = 0; i < num && ind + i < size; ++i)
        {
            ValueHHighInd = Length;
            ValueH.Set(ValueHHighInd, x[ind + i]);
            ++Length;
        }
    }
}

}
}
}
}
}   // namespace f4m_142180840

// @f4 0x142180a40
namespace f4m_142180a40 {
extern uint64_t FUN_1421abc40(uint64_t, uint64_t);

int64_t * FUN_142180a40(uint64_t argument1,int64_t *argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = FUN_1421abc40((uint64_t)(argument1), (uint64_t)(argument3));
  *argument2 = value1;
  *(int *)(value1 + 0x18) = *(int *)(value1 + 0x18) + 1;
  return argument2;
}
}   // namespace f4m_142180a40

// @f4 0x142180a60
namespace f4m_142180a60 {
// Scaleform AS3 XML object: the base node the append entry points work on.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};

// Result of a checked operation, returned to the caller through its own buffer.
class CheckResult
{
public:
    CheckResult(bool result = false) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    void DoNotCheck() const {}

    bool Result;
};

namespace Instances
{
namespace fl
{
class XML
{
public:
    virtual CheckResult AppendChild(const Value& child);
};
}
}
}
}
}

// src: PC_PDB_2019 0x142180a60
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl::XML::AppendChild(
    const Scaleform::GFx::AS3::Value& child)
{
    (void)child;
    return true;
}
}   // namespace f4m_142180a60

// @f4 0x142180a70
namespace f4m_142180a70 {
// Empty stub: returns immediately without touching any state.
void FUN_142180a70() {
}
}   // namespace f4m_142180a70

// @f4 0x142180a80
namespace f4m_142180a80 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39(void*, void*, void*);
    uint8_t pad8[0x88];
    void* m90; // +0x90
};


void* FUN_142180a80(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->vf39(apArg2, apArg1->m90, apArg3);
    return apArg2;
}
}   // namespace f4m_142180a80

// @f4 0x142180ab0
namespace f4m_142180ab0 {
void FUN_1420cbbf0(void* array, void* arrayBase, uint64_t count);

struct RefCounted_142180ab0
{
    char pad00[0x20];
    uint32_t flags;     
};

struct ArrayHolder_142180ab0
{
    RefCounted_142180ab0** data;    
    uint64_t size;                  
    uint64_t capacity;              
};

struct Owner_142180ab0
{
    char pad00[0x88];
    ArrayHolder_142180ab0 array;    
};

void FUN_142180ab0(Owner_142180ab0* self, RefCounted_142180ab0** source)
{
    ArrayHolder_142180ab0* array = &self->array;

    uint64_t count = array->size;
    FUN_1420cbbf0(array, array, count + 1);

    uint64_t index = array->size;
    RefCounted_142180ab0** slot = &array->data[index - 1];
    if (slot != 0)
    {
        RefCounted_142180ab0* value = *source;
        *slot = value;
        if (value != 0)
        {
            uint32_t flags = value->flags;
            flags = (flags + 1) & 0x8fbfffff;
            value->flags = flags;
        }
    }
}
}   // namespace f4m_142180ab0

// @f4 0x142180b10
namespace f4m_142180b10 {
namespace Scaleform {

class StringBuffer
{
public:
    void AppendString(const char* putf8str, long long lenInBytes = -1);
};

namespace GFx { namespace AS3 { namespace Instances { namespace fl {

class XML
{
public:
    static void AppendIdent(StringBuffer& buf, long ident);
};

}}}}}

extern const char* DAT_143869120[];     // offsets

// src: PC_PDB_2019 0x142180b10
void Scaleform::GFx::AS3::Instances::fl::XML::AppendIdent(Scaleform::StringBuffer& buf, long ident)
{
    while (ident)
    {
        long n = ident < 10 ? ident : 10;
        buf.AppendString(DAT_143869120[n], n);
        ident -= n;
    }
}
}   // namespace f4m_142180b10

// @f4 0x142180b90
namespace f4m_142180b90 {
struct Object_142180b90
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint32_t flags;    
};

struct RefArray_142180b90
{
    Object_142180b90** data;    
    uint64_t count;                        
};

struct Target_142180b90
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    RefArray_142180b90 array;       
};

struct Source_142180b90
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint64_t unk38;                       
    uint64_t unk40;                       
    uint64_t unk48;                       
    uint64_t unk50;                       
    Object_142180b90** data;    
    uint64_t count;                       
};
void FUN_1420cbbf0(void*,void*,uint64_t);

void FUN_142180b90(Target_142180b90* target, Source_142180b90* source)
{
    uint64_t count = source->count;
    for (uint64_t i = 0; i < count; ++i)
    {
        RefArray_142180b90* array = &target->array;
        Object_142180b90** slot = &source->data[i];
        FUN_1420cbbf0((void*)array, (void*)array, array->count + 1);
        Object_142180b90** dest = &array->data[array->count - 1];
        if (dest != 0)
        {
            Object_142180b90* value = *slot;
            *dest = value;
            if (value != 0)
                value->flags = (value->flags + 1) & 0x8fbfffffU;
        }
    }
}
}   // namespace f4m_142180b90

// @f4 0x142180c40
namespace f4m_142180c40 {
// src: PC_PDB_2019 0x142180c40
// Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp (template from Scaleform/Kernel/SF_Hash.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }

    UPInt GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            DAT_146577eb0->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear();
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void FUN_1420c6890(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            FUN_1420c6890(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

typedef Scaleform::HashNode<unsigned __int64, Scaleform::GFx::AS3::Value, Scaleform::FixedSizeHash<unsigned __int64> > NodeType;
typedef Scaleform::HashSetBase<NodeType, NodeType::NodeHashF, NodeType::NodeAltHashF, Scaleform::AllocatorDH<NodeType, 2>,
                               Scaleform::HashsetCachedNodeEntry<NodeType, NodeType::NodeHashF> > HashSetType;

template <>
void HashSetType::Assign(void* pmemAddr, const SelfType& src)
{
    Clear();
    if (src.IsEmpty() == false)
    {
        SetCapacity(pmemAddr, src.GetSize());

        ConstIterator it;
        for (it = src.Begin(); it != src.End(); ++it)
        {
            Add(pmemAddr, *it);
        }
    }
}
}   // namespace f4m_142180c40

// @f4 0x142180dd0
namespace f4m_142180dd0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142180dd0
namespace Scaleform {
typedef size_t              UPInt;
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
    typedef ArrayBase<ArrayData>                SelfType;
    const SelfType& operator = (const SelfType& a);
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
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry>    SelfType;
    void Assign(void* pmemAddr, const SelfType& src);
private:
    struct TableType
    {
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
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
    void* pHeap;
public:
    typedef HashSetDH<C, HashF, AltHashF, SID, Entry>                       SelfType;
    typedef HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>     BaseType;
    void operator = (const SelfType& src)
    {
        BaseType::Assign(src.pHeap, src);
        pHeap = src.pHeap;
    }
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
public:
    Container   mHash;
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashDH
    : public Hash<C, U, HashF, AllocatorDH<C, SID>, HashNode, Entry,
                HashSetDH<HashNode, typename HashNode::NodeHashF,
                    typename HashNode::NodeAltHashF, SID, Entry> >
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
}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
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
    typedef Double Number;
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
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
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
class Class : public Object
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void Assign(const SparseArray& other);
private:
    typedef HashDH<UPInt, Value> ValueHashDH;
    UPInt           Length;
    UPInt           ValueHLowInd;
    UPInt           ValueHHighInd;
    const Value     DefaultValue;
    ValueArrayDH    ValueA;
    ValueHashDH     ValueH;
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
void SparseArray::Assign(const SparseArray& other)
{
    if (this != &other)
    {
        Length = other.Length;
        ValueHLowInd = other.ValueHLowInd;
        ValueHHighInd = other.ValueHHighInd;
        ValueH = other.ValueH;
        ValueA = other.ValueA;
    }
}
}
}}}
}   // namespace f4m_142180dd0

// @f4 0x142180e50
namespace f4m_142180e50 {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { class Function { public: char pad[0x20]; unsigned long RefCount; void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffffu; } }; }

class Value
{
public:
    enum KindType { kNamespace = 9, kFunction = 14 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    KindType GetKind() const { return KindType(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();
    void Assign(Instances::Function* v);

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x142180e50
void Value::Assign(Instances::Function* v)
{
    if (IsRefCounted())
        Release();
    Flags = (Flags & ~kKindMask) | kFunction;
    VU t;
    t.VObj[0] = v;
    value = t;
    if (v)
        v->AddRef();
}

}}}
}   // namespace f4m_142180e50

// @f4 0x142180ec0
namespace f4m_142180ec0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    char padding[32];
    unsigned int RefCount;
};

namespace Instances
{
namespace fl
{
class Namespace : public Scaleform::GFx::AS3::GASRefCountBase
{
    char padding[68];
};
}
}

class Value
{
public:
    void Assign(Instances::fl::Namespace* v);

private:
    enum Kind
    {
        kObject = 0xb,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(void* p) : pValue(p) {}
        void* pValue;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142180ec0
void Value::Assign(Instances::fl::Namespace* v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            FUN_1420c6890(this);
    }
    Flags = (Flags & ~kKindMask) | kObject;
    const VU number(v);
    value = number;
    if (v)
        v->AddRef();
}
}
}
}
}   // namespace f4m_142180ec0

// @f4 0x142180f30
namespace f4m_142180f30 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void FUN_1420c6890(Value* value);

class GASRefCountBase
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }

private:
    char padding[32];
    unsigned int RefCount;
};

namespace Instances
{
class FunctionBase : public Scaleform::GFx::AS3::GASRefCountBase
{
    char padding[44];
};

class ThunkFunction : public FunctionBase
{
};
}

class Value
{
public:
    void Assign(Instances::ThunkFunction* v);

private:
    enum Kind
    {
        kThunkFunction = 0xf,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(void* p) : pValue(p) {}
        void* pValue;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x142180f30
void Value::Assign(Instances::ThunkFunction* v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            FUN_1420c6890(this);
    }
    Flags = (Flags & ~kKindMask) | kThunkFunction;
    const VU number(v);
    value = number;
    if (v)
        v->AddRef();
}
}
}
}
}   // namespace f4m_142180f30

// @f4 0x142180fa0
namespace f4m_142180fa0 {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    uint64_t unk00, unk08, unk10, unk18;
    uint32_t RefCount;   // 20
};
namespace Instances { namespace fl { class Namespace : public RefCountBaseGC<328> {}; } }
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject, kClass, kThunk, kThunkFunction, kNamespace };
    union VU {
        VU() {}
        VU(Instances::fl::Namespace* v) : VNs(v) {}
        Instances::fl::Namespace* VNs;
        struct { void* _1; void* _2; } VS;
    };
    void AssignUnsafe(Instances::fl::Namespace* v);
    void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | k; }
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142180fa0
void Value::AssignUnsafe(Instances::fl::Namespace* v) {
    SetKind(kNamespace);
    value = VU(v);
    if (v)
        v->AddRef();
}
}   // namespace f4m_142180fa0

// @f4 0x142180fd0
namespace f4m_142180fd0 {
// src: PC_PDB_2019 0x142180fd0
namespace Scaleform { namespace GFx { namespace AS3 {

class GASRefCountBase
{
public:
    // Adds one reference, dropping the collector's mark bits.
    void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
protected:
    void*    unk00;
    void*    unk08;
    void*    unk10;
    void*    unk18;
    unsigned RefCount;
    unsigned unk24;
};

namespace Instances { namespace fl {

class Namespace : public GASRefCountBase
{
public:
    __int64          Kind : 4;
    unsigned __int64 IsInterface : 1;
    void*    unk30;
    void*    unk38;
    void*    unk40;
    void*    unk48;
    void*    unk50;
    void*    unk58;
    void*    unk60;
};

}}

class Value
{
public:
    struct Extra
    {
        void* unk00;
    };

    struct VU
    {
        explicit VU(Instances::fl::Namespace* p) : VPtr(p) {}
        void*   VPtr;
        void*   unk08;
    };

    void FUN_142180fd0(Instances::fl::Namespace* v);

    unsigned Flags;
    Extra    Bonus;
    VU       value;
};

// Stores a namespace instance into this value without any bookkeeping.
void Value::FUN_142180fd0(Instances::fl::Namespace* v)
{
    Flags = (Flags & 0xFFFFFFEB) | 0x0B;
    value = VU(v);
    if (v)
        v->AddRef();
}

}}}
}   // namespace f4m_142180fd0
