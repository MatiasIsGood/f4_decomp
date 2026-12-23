// src/f4staging/f4blk_1421a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1421a81c0
namespace f4m_1421a81c0 {
struct RefCounted_1421a64f0;

struct RefCounted_1421a81c0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t refCount;           
};

struct SourceObject_1421a81c0 {
    uint64_t unk00;              
    uint64_t unk08;              
    void* unk10;                 
};

void* FUN_1421a2310(void* source, RefCounted_1421a81c0** out);
void FUN_1420810c0(void* context, void* value);
void FUN_1421aca00(RefCounted_1421a64f0*);

void FUN_1421a81c0(void* arg1, void* arg2, SourceObject_1421a81c0* source, void* context)
{
    RefCounted_1421a81c0* local;
    void* value = FUN_1421a2310(source->unk10, &local);
    FUN_1420810c0(context, value);
    RefCounted_1421a81c0* object = local;
    if (--object->refCount == 0)
        FUN_1421aca00((RefCounted_1421a64f0*)object);
}
}   // namespace f4m_1421a81c0

// @f4 0x1421a8550
namespace f4m_1421a8550 {
namespace Scaleform { namespace GFx {
class ASString;
namespace AS3 {
class VM;
void unescapeMultiByteInternal(VM&, ASString&, const ASString&);
}}}
struct Runtime_1421a8550 { unsigned char unknown[0x80]; Scaleform::GFx::AS3::VM* vm; };
struct Binding_1421a8550 { unsigned char unknown[0x28]; Runtime_1421a8550* runtime; };

void FUN_1421a8550(const Binding_1421a8550* self, Scaleform::GFx::ASString& result, const Scaleform::GFx::ASString& source)
{
    Scaleform::GFx::AS3::unescapeMultiByteInternal(*self->runtime->vm, result, source);
}
}   // namespace f4m_1421a8550

// @f4 0x1421a8560
namespace f4m_1421a8560 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421a8560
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
struct AllocInfo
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH_POD : AllocatorBaseDH<SID>, ConstructorPOD<T> {};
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
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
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
enum PickType { PickValue };
template <typename T>
class Pickable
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    ObjType*  GetPtr() const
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
    void Assign(const ASString& v);
public:
    Value& operator =(const ASString& v) { Assign(v); return *this; }
public:
    void SetNull()
    {
        Release();
        SetKind(kObject);
        value = (Object*)0;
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
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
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
namespace InstanceTraits { namespace fl
{
    class Object : public CTraits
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
        const ASString& GetUri() const      { return Uri; }
    private:
        SPInt                           Kind:4;
        VM&                             VMRef;
        ASString                        Uri;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class QName : public Instances::fl::Object
    {
    public:
        void uriGet(Value& result);
        ASString        LocalName;
        SPtr<Namespace> Ns;
    };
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
namespace Scaleform {
class FmtResource
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    void QName::uriGet(Value& result)
    {
        if (Ns.GetPtr())
            result = Ns->GetUri();
        else
            result.SetNull();
    }
}}
}}}
}   // namespace f4m_1421a8560

// @f4 0x1421a85d0
namespace f4m_1421a85d0 {
struct Inner_1421a85d0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint32_t refCount;           
    uint8_t unk1c[0x1ec];        
    void* unk208;                
};

struct Mid_1421a85d0 {
    uint64_t unk00;              
    uint64_t unk08;              
    Inner_1421a85d0* unk10;      
};

struct Outer_1421a85d0 {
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
    uint64_t unk60;              
    uint64_t unk68;              
    uint64_t unk70;              
    uint64_t unk78;              
    Mid_1421a85d0* unk80;        
};

struct Holder_1421a85d0 {
    uint64_t unk00;              
    uint64_t unk08;              
    uint64_t unk10;              
    uint64_t unk18;              
    uint64_t unk20;              
    Outer_1421a85d0* unk28;      
};

struct Result_1421a85d0 {
    Inner_1421a85d0* ptr;        
};

void FUN_1421cb470(Holder_1421a85d0* self, Result_1421a85d0* result);

Result_1421a85d0* FUN_1421a85d0(Holder_1421a85d0* self, Result_1421a85d0* result)
{
    Outer_1421a85d0* outer = self->unk28;
    Mid_1421a85d0* mid = outer->unk80;
    Inner_1421a85d0* inner = mid->unk10;
    Inner_1421a85d0* target = (Inner_1421a85d0*)((uint8_t*)inner->unk208 + 0x40);
    result->ptr = target;
    ++target->refCount;
    FUN_1421cb470(self, result);
    return result;
}
}   // namespace f4m_1421a85d0

// @f4 0x1421a8620
namespace f4m_1421a8620 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
template <class T>
int Read16(const T*& cp);

// src: PC_PDB_2019 0x1421a8620
template <>
int Read16<unsigned char>(const unsigned char*& cp)
{
    int hi = cp[1];
    int lo = cp[0];
    cp += 2;
    return (hi << 8) | lo;
}
}
}
}
}
}   // namespace f4m_1421a8620

// @f4 0x1421a8640
namespace f4m_1421a8640 {
uint32_t FUN_1421a8640(uint64_t offset, uint8_t** cursor)
{
    uint8_t* base = *cursor;
    uint32_t high = base[offset + 1];
    uint32_t low = base[offset];
    *cursor = base + 2;
    return (high << 8) | low;
}
}   // namespace f4m_1421a8640

// @f4 0x1421a8660
namespace f4m_1421a8660 {
int FUN_1421a8660(const uint8_t*& data)
{
    return *data++;
}
}   // namespace f4m_1421a8660

// @f4 0x1421a8670
namespace f4m_1421a8670 {
// src: PC_PDB_2019 0x1421a8670
struct Self
{
    unsigned char* m_ptr;
};

struct Pair
{
    unsigned int m_lo;
    unsigned int m_hi;
};

double FUN_1421a8670(Self* self)
{
    unsigned char* p = self->m_ptr;
    Pair v;
    v.m_lo = ((unsigned int)p[3] << 24) | ((unsigned int)p[2] << 16) |
             ((unsigned int)p[1] << 8) | p[0];
    v.m_hi = ((unsigned int)p[7] << 24) | ((unsigned int)p[6] << 16) |
             ((unsigned int)p[5] << 8) | p[4];
    self->m_ptr = p + 8;
    return *(double*)&v;
}
}   // namespace f4m_1421a8670

// @f4 0x1421a86e0
namespace f4m_1421a86e0 {
struct ByteStream_1421a86e0
{
    uint8_t* data;   
};

double FUN_1421a86e0(uint64_t offset, ByteStream_1421a86e0* stream)
{
    uint8_t* base = stream->data;
    uint8_t* p = base + offset;

    uint32_t lo = ((uint32_t)p[3] << 24) | ((uint32_t)p[2] << 16) | ((uint32_t)p[1] << 8) | p[0];
    uint32_t hi = ((uint32_t)p[7] << 24) | ((uint32_t)p[6] << 16) | ((uint32_t)p[5] << 8) | p[4];

    uint32_t parts[2];
    parts[0] = lo;
    parts[1] = hi;

    stream->data = base + 8;

    return *(double*)parts;
}
}   // namespace f4m_1421a86e0

// @f4 0x1421a8750
namespace f4m_1421a8750 {
// Reads a signed 24-bit little-endian value and advances the pointer (Scaleform::GFx::AS3::Abc::ReadS24, pointer form).
int FUN_1421a8750(const unsigned char*& p)
{
    const unsigned char* q = p;
    const unsigned char b0 = *q++;
    const unsigned char b1 = *q++;
    const unsigned char b2 = *q++;
    p = q;
    unsigned int v = (b2 << 16) | (b1 << 8) | b0;
    if ((signed char)b2 < 0)
        return -1 - (int)(v ^ 0xFFFFFF);
    return (int)v;
}
}   // namespace f4m_1421a8750

// @f4 0x1421a8790
namespace f4m_1421a8790 {
// int Scaleform::GFx::AS3::Abc::ReadS24<unsigned char>(unsigned char const* data, unsigned __int64& cp)
// src: PC_PDB_2019 0x1421a8790
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

template <typename T> int ReadS24(const T* data, unsigned __int64& cp)
{
    unsigned __int64 c = cp;
    const unsigned char b0 = data[c++];
    const unsigned char b1 = data[c++];
    const unsigned char b2 = data[c++];
    cp = c;
    unsigned int v = (b2 << 16) | (b1 << 8) | b0;
    if ((signed char)b2 < 0)
        return -1 - (int)(v ^ 0xFFFFFF);
    return (int)v;
}

template int ReadS24<unsigned char>(const unsigned char* data, unsigned __int64& cp);

}}}}
}   // namespace f4m_1421a8790

// @f4 0x1421a87d0
namespace f4m_1421a87d0 {
extern void FUN_142122d60(uint64_t, uint64_t);

uint64_t FUN_1421a87d0(uint64_t argument1,int64_t *argument2,int64_t argument3)
{
  FUN_142122d60((uint64_t)(argument1), (uint64_t)(*argument2));
  *argument2 = *argument2 + argument3;
  return argument1;
}
}   // namespace f4m_1421a87d0

// @f4 0x1421a8810
namespace f4m_1421a8810 {
extern void FUN_142122d60(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1421a8810(uint64_t argument1,int64_t argument2,int64_t *argument3,int64_t argument4)
{
  FUN_142122d60((uint64_t)(argument1), (uint64_t)(argument2 + *argument3), (uint64_t)(argument4));
  *argument3 = *argument3 + argument4;
  return argument1;
}
}   // namespace f4m_1421a8810

// @f4 0x1421a8850
namespace f4m_1421a8850 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {

class StringDataPtr {
public:
    const unsigned char* data;
    uint64_t length;
};

namespace GFx {
namespace AS3 {
namespace Abc {

StringDataPtr FUN_1421a8850(const unsigned char*& cp, uint64_t size)
{
    StringDataPtr result;
    result.data = cp;
    result.length = size;
    cp += size;
    return result;
}

}
}
}
}
}   // namespace f4m_1421a8850

// @f4 0x1421a8870
namespace f4m_1421a8870 {
int64_t * FUN_1421a8870(int64_t *argument1,int64_t argument2,int64_t *argument3,int64_t argument4)
{
  int64_t value1;

  value1 = *argument3;
  argument1[1] = argument4;
  *argument1 = value1 + argument2;
  *argument3 = value1 + argument4;
  return argument1;
}
}   // namespace f4m_1421a8870

// @f4 0x1421a8890
namespace f4m_1421a8890 {
// Scaleform::GFx::AS3::Abc::ReadU30<unsigned char> - 0x1421a8890, 76 bytes.


typedef unsigned char UInt8;
typedef unsigned int  UInt32;

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

// Read a 30-bit unsigned index out of the ABC stream at cp and advance cp past
// the bytes it consumed: seven payload bits per byte, high bit set means
// another byte follows, and at most four continuation bytes are taken.
// src: PC_PDB_2019 0x1421a8890
template <typename T>
int ReadU30(const T*& cp)
{
    UInt32 v = 0;
    UInt32 shift = 0;
    for (;;)
    {
        UInt8 c = *cp++;
        v |= static_cast<UInt32>(c & 0x7f) << shift;
        shift += 7;
        if (!(c & 0x80) || shift >= 32)
            break;
    }
    return static_cast<int>(v);
}

}}}} // namespace Scaleform { GFx { AS3 { Abc

template int Scaleform::GFx::AS3::Abc::ReadU30<unsigned char>(const unsigned char*& cp);
}   // namespace f4m_1421a8890

// @f4 0x1421a88e0
namespace f4m_1421a88e0 {
// Scaleform::GFx::AS3::Abc::ReadU30<unsigned char> - 0x1421a88e0, 82 bytes.


typedef unsigned char    UInt8;
typedef unsigned int     UInt32;
typedef unsigned __int64 TCodeOffset;

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {

// Same 30-bit index encoding as the cursor form, reading at data[cp] and
// leaving cp on the byte after the last one consumed: seven payload bits per
// byte, high bit set means another byte follows, at most four continuations.
// src: PC_PDB_2019 0x1421a88e0
template <typename T>
int ReadU30(const T* data, TCodeOffset& cp)
{
    UInt32 v = 0;
    UInt32 shift = 0;
    for (;;)
    {
        UInt8 c = data[cp++];
        v |= static_cast<UInt32>(c & 0x7f) << shift;
        shift += 7;
        if (!(c & 0x80) || shift >= 32)
            break;
    }
    return static_cast<int>(v);
}

}}}} // namespace Scaleform { GFx { AS3 { Abc

template int Scaleform::GFx::AS3::Abc::ReadU30<unsigned char>(const unsigned char*, TCodeOffset&);
}   // namespace f4m_1421a88e0

// @f4 0x1421a8940
namespace f4m_1421a8940 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421a8940(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421a8940

// @f4 0x1421a8960
namespace f4m_1421a8960 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421a8960(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421a8960

// @f4 0x1421a8980
namespace f4m_1421a8980 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421a8980(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421a8980

// @f4 0x1421a89a0
namespace f4m_1421a89a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421a89a0(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421a89a0

// @f4 0x1421a89c0
namespace f4m_1421a89c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142ec3d20[];
extern unsigned char DAT_142ec3f70[];

Object* FUN_1421a89c0(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3d20;
    apArg1->m8 = DAT_142ec3f70;
    return apArg1;
}
}   // namespace f4m_1421a89c0

// @f4 0x1421a89e0
namespace f4m_1421a89e0 {
// src: PC_PDB_2019 0x1421a89e0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
namespace MethodBodyInfo {
class ExceptionInfo
{
public:
    ExceptionInfo(unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);

    unsigned long from;   // 00
    unsigned long to;   // 04
    unsigned long target;   // 08
    unsigned long exc_type_ind;   // 0C
    unsigned long var_name_ind;   // 10
};
}
}
}
}
}


Scaleform::GFx::AS3::Abc::MethodBodyInfo::ExceptionInfo::ExceptionInfo(unsigned long _from, unsigned long _to, unsigned long _target, unsigned long _exc_type_ind, unsigned long _var_name_ind)
    : from((unsigned long)_from), to((unsigned long)_to), target((unsigned long)_target), exc_type_ind((unsigned long)_exc_type_ind), var_name_ind((unsigned long)_var_name_ind)
{
}
}   // namespace f4m_1421a89e0

// @f4 0x1421a8a00
namespace f4m_1421a8a00 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};


Object* FUN_1421a8a00(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421a8a00

// @f4 0x1421a8a10
namespace f4m_1421a8a10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421a8a10(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421a8a10

// @f4 0x1421a8a30
namespace f4m_1421a8a30 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    __int64 m18;
    __int64 m20;
    unsigned int m28;
    uint8_t pad2c[0x4];
    void* m30;
    void* m38;
    void* m40;
    void* m48;
    void* m50;
};

extern unsigned char DAT_142ec3d20[];
extern unsigned char DAT_142ec3f70[];

Object* FUN_1421a8a30(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    (&apArg1->m18)[0] = -1;
    apArg1->m20 = -1;
    apArg1->m28 = 0xffffffff;
    (&apArg1->m30)[0] = DAT_142ec3d20;
    (&apArg1->m38)[0] = DAT_142ec3f70;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    return apArg1;
}
}   // namespace f4m_1421a8a30

// @f4 0x1421a8a80
namespace f4m_1421a8a80 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};


Object2* FUN_1421a8a80(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace f4m_1421a8a80

// @f4 0x1421a8aa0
namespace f4m_1421a8aa0 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
};


Object* FUN_1421a8aa0(Object* apArg1)
{
    apArg1->m0 = 0xffffffff;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1421a8aa0

// @f4 0x1421a8ac0
namespace f4m_1421a8ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3f70[];

Object* FUN_1421a8ac0(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3f70;
    return apArg1;
}
}   // namespace f4m_1421a8ac0

// @f4 0x1421a8ad0
namespace f4m_1421a8ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142ec3d20[];

void* FUN_1421a8ad0(Object* apArg1)
{
    apArg1->m0 = DAT_142ec3d20;
    return DAT_142ec3d20;
}
}   // namespace f4m_1421a8ad0

// @f4 0x1421a8ae0
namespace f4m_1421a8ae0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0xb7];
    unsigned char me0; // +0xe0
    uint8_t pade1[0x17];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0x17];
    unsigned char m110; // +0x110
    uint8_t pad111[0x17];
    unsigned char m128; // +0x128
    uint8_t pad129[0x17];
    unsigned char m140; // +0x140
    uint8_t pad141[0x17];
    unsigned char m158; // +0x158
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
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
    virtual void vf12(Object2*);
};


extern Object3* DAT_146577eb0;
extern unsigned char DAT_142eaf3e0[];
void FUN_14206bdb0(void*);
void FUN_14206be90(void*);
void FUN_14206c6e0(void*);
void FUN_14206c7f0(void*);
void FUN_14206dc90(void*);
void FUN_14206e340(void*);
void FUN_14210ead0(void*);
void FUN_1421a8bb0(void*);

void FUN_1421a8ae0(Object* apArg1)
{
    apArg1->m0 = DAT_142eaf3e0;
    FUN_1421a8bb0(&apArg1->m158);
    FUN_14206dc90(&apArg1->m140);
    FUN_14206bdb0(&apArg1->m128);
    FUN_14206e340(&apArg1->m110);
    FUN_14206c6e0(&apArg1->mf8);
    FUN_14206c7f0(&apArg1->me0);
    FUN_14206be90(&apArg1->m28);
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1421a8ae0

// @f4 0x1421a8b70
namespace f4m_1421a8b70 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142ec3d20[];
extern int64_t * DAT_146577eb0;

void FUN_1421a8b70(uint64_t *argument1)
{
  ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(argument1[8]));
  argument1[6] = reinterpret_cast<uint64_t>(DAT_142ec3d20);
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_1421a8b70

// @f4 0x1421a8bb0
namespace f4m_1421a8bb0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t DAT_142ec3d20[];
extern int64_t * DAT_146577eb0;

void FUN_1421a8bb0(int64_t *argument1)
{
  uint64_t value1;
  uint64_t *value2;
  uint64_t value3;

  value1 = argument1[1];
  value3 = 0;
  if (value1 != 0) {
    do {
      value2 = *(uint64_t **)(*argument1 + value3 * 8);
      if (value2 != (uint64_t *)0x0) {
        ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2[8]));
        value2[6] = reinterpret_cast<uint64_t>(DAT_142ec3d20);
        ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*value2));
        ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(value2));
      }
      value3 = value3 + 1;
    } while (value3 < value1);
  }
                     ((Callback2V)(*(uint64_t *)(*DAT_146577eb0 + 0x60)))((uint64_t)(DAT_146577eb0), (uint64_t)(*argument1));
  return;
}
}   // namespace f4m_1421a8bb0

// @f4 0x1421a8c70
namespace f4m_1421a8c70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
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
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ec3d20[];

void* FUN_1421a8c70(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142ec3d20;
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421a8c70

// @f4 0x1421a8cb0
namespace f4m_1421a8cb0 {
struct Object;
struct Object2;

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
    virtual void vf12(void*);
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    uint8_t pad38[0x8];
    void* m40; // +0x40
};

extern Object* DAT_146577eb0;
extern unsigned char DAT_142ec3d20[];

void* FUN_1421a8cb0(Object2* apArg1, int apArg2)
{
    DAT_146577eb0->vf12(apArg1->m40);
    void* value = apArg1->m0;
    apArg1->m30 = DAT_142ec3d20;
    DAT_146577eb0->vf12(value);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421a8cb0

// @f4 0x1421a8d40
namespace f4m_1421a8d40 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421a8d40(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421a8d40

// @f4 0x1421a8da0
namespace f4m_1421a8da0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421a8da0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421a8da0

// @f4 0x1421a8e00
namespace f4m_1421a8e00 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421a8e00(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421a8e00

// @f4 0x1421a8e60
namespace f4m_1421a8e60 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421a8e60(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421a8e60

// @f4 0x1421a8ec0
namespace f4m_1421a8ec0 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421a8ec0(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421a8ec0

// @f4 0x1421a8f20
namespace f4m_1421a8f20 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421a8f20(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421a8f20

// @f4 0x1421a8f80
namespace f4m_1421a8f80 {
struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern Manager* DAT_146577eb0;

void FUN_1421a8f80(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        DAT_146577eb0->unknown060(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace f4m_1421a8f80

// @f4 0x1421a8fe0
namespace f4m_1421a8fe0 {
namespace Scaleform {

typedef size_t UPInt;

// A Scaleform memory heap (the interface; only Free is called here).
class MemoryHeap {
public:
    struct HeapDesc;
    struct AllocInfo;
    class LimitHandler;
    class SysAllocPaged;

    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};

}

extern Scaleform::MemoryHeap* DAT_146577eb0;   // Memory::pGlobalHeap

namespace Scaleform {

class Memory {
public:
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

template <class T, int SID>
struct AllocatorLH_POD {
    static void Free(void* p) { Memory::Free(p); }
    static void DestructArray(T*, UPInt) {}
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void*, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;
        if (newCapacity == 0) {
            if (Data) {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(UPInt newSize) { this->ResizeNoConstruct(this, newSize); }
};

template <class ArrayData>
class ArrayBase {
public:
    void Clear() { Data.Resize(0); }

    ArrayData Data;
};

namespace GFx { namespace AS3 { namespace Abc { class TraitInfo; } } }

// src: PC_PDB_2019 0x1421a8fe0
template void ArrayBase<ArrayData<GFx::AS3::Abc::TraitInfo*, AllocatorLH_POD<GFx::AS3::Abc::TraitInfo*, 338>, ArrayDefaultPolicy> >::Clear();

}
}   // namespace f4m_1421a8fe0
