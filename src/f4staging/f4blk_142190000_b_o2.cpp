// src/f4staging/f4blk_142190000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <new>

// @f4 0x14219b080
namespace f4m_14219b080 {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class VMAbcFile;

template <class T>
class SPtr
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* GetPtr() const { return pObject; }
    T* pObject;
};

namespace Abc {
class HasTraits
{
public:
    char pad[0x10];
};
class StaticInfo : public HasTraits
{
};
class ClassInfo
{
public:
    const StaticInfo& GetStaticInfo() const { return static_info; }
    char inst_info[0x48];
    StaticInfo static_info;   // 0x48
};
}

class Traits
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned int GetFirstOwnSlotNumber() const;   // slot 6

    CheckResult AddSlots(const Abc::HasTraits& traits, VMAbcFile& file, unsigned int firstSlot);

    char pad08[0xd0 - 0x08];
};

namespace ClassTraits {

class UserDefined : public Traits
{
public:
    CheckResult RegisterSlots();

    VMAbcFile& GetFile() const { return *File; }
    const Abc::ClassInfo& GetClassInfo() const { return class_info; }

    SPtr<VMAbcFile> File;              // 0xd0
    const Abc::ClassInfo& class_info;  // 0xd8
};

// src: PC_PDB_2019 0x14219b080
CheckResult UserDefined::RegisterSlots()
{
    if (!AddSlots(class_info.GetStaticInfo(), *File, GetFirstOwnSlotNumber()).Result)
        return CheckResult(false);
    return CheckResult(true);
}

} } } }
}   // namespace f4m_14219b080

// @f4 0x14219b340
namespace f4m_14219b340 {
// src: PC_PDB_2019 0x14219b340 (declaration types; members are read and written at byte offsets)

void FUN_1420c6790(uint8_t*);
void FUN_1420cb640(uint8_t*, uint8_t*, uint64_t);
void FUN_142936d6e(uint64_t, uint64_t, uint64_t);

void FUN_14219b340(uint8_t* self, uint64_t a1)
{
    uint64_t t0;
    uint64_t t1;
    if ((*(uint64_t*)(self + 0x8) == (uint64_t)1)) {
        FUN_1420cb640(self, self, (uint64_t)0);
        return;
    } else {
        t0 = *(uint64_t*)(self);
        t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)t0 + a1 * 8));
        if ((t1 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t1 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (a1 * (uint64_t)8))) = (t1 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) - 1);
                    FUN_1420c6790((uint8_t*)t1);
                }
            }
        }
        FUN_142936d6e((*(uint64_t*)(self) + (a1 * (uint64_t)8)), ((*(uint64_t*)(self) + (a1 * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(self + 0x8) - a1) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(self + 0x8) = (*(uint64_t*)(self + 0x8) - (uint64_t)1);
        return;
    }
}
}   // namespace f4m_14219b340

// @f4 0x14219b3d0
namespace f4m_14219b3d0 {
// src: PC_PDB_2019 0x14219b3d0 (declaration types; members are read and written at byte offsets)

void FUN_1420c6790(uint8_t*);
void FUN_1420cbbf0(uint8_t*, uint8_t*, uint64_t);
void FUN_142936d6e(uint64_t, uint64_t, uint64_t);

void FUN_14219b3d0(uint8_t* a0, uint64_t a1)
{
    uint64_t t0;
    uint64_t t1;
    if ((*(uint64_t*)(a0 + 0x8) == (uint64_t)1)) {
        FUN_1420cbbf0(a0, a0, (uint64_t)0);
        return;
    } else {
        t0 = *(uint64_t*)(a0);
        t1 = *(uint64_t*)(((uint8_t*)(uint8_t*)t0 + a1 * 8));
        if ((t1 != (uint64_t)0)) {
            if (((uint8_t)((uint8_t)t1 & (uint8_t)0x1) != (uint8_t)0x0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(t0 + (a1 * (uint64_t)8))) = (t1 + 0xffffffffffffffffull);
            } else {
                if (((*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) & 0x3fffff) != 0)) {
                    *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) = (*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x20) - 1);
                    FUN_1420c6790((uint8_t*)t1);
                }
            }
        }
        FUN_142936d6e((*(uint64_t*)(a0) + (a1 * (uint64_t)8)), ((*(uint64_t*)(a0) + (a1 * (uint64_t)8)) + (uint64_t)8), (((*(uint64_t*)(a0 + 0x8) - a1) * (uint64_t)8) + 0xfffffffffffffff8ull));
        *(uint64_t*)(a0 + 0x8) = (*(uint64_t*)(a0 + 0x8) - (uint64_t)1);
        return;
    }
}
}   // namespace f4m_14219b3d0

// @f4 0x14219b460
namespace f4m_14219b460 {
namespace Scaleform
{
template<class T>
struct ArrayData;

template<class T>
struct ArrayBase;

namespace GFx
{
namespace AS3
{
template<class T>
struct SPtr;

namespace Instances
{
namespace fl
{
struct XMLAttr;
}
}
}
}

template<class T, class A, int N>
struct AllocatorLH;

struct ArrayDefaultPolicy;

template<>
struct ArrayData<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>>
{
    void** data;
    uint64_t count;
};

template<>
struct ArrayBase<ArrayData<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>>>
{
    ArrayData<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>> Data;
};
}

extern "C" void FUN_1420c6790(void* obj);
extern "C" void FUN_14219cdf0(void* self, const void* data, uint64_t count);
extern "C" void FUN_142936d6e(void* destination, const void* source, uint64_t count);

typedef Scaleform::ArrayBase<
    Scaleform::ArrayData<
        Scaleform::GFx::AS3::SPtr<
            Scaleform::GFx::AS3::Instances::fl::XMLAttr>
    >
> XMLArray;

// src: PC_PDB_2019 0x14219b460
void XMLArrayRemoveAt(XMLArray* self, uint64_t index)
{
    if (self->Data.count == 1)
    {
        FUN_14219cdf0(self, self, 0);
        return;
    }

    void** data = self->Data.data;
    void* value = data[index];
    void** slot = data + index;

    if (value)
    {
        if ((reinterpret_cast<uint64_t>(value) & 1) != 0)
        {
            *slot = reinterpret_cast<void*>(reinterpret_cast<uint64_t>(value) - 1);
        }
        else
        {
            uint32_t refCount = *reinterpret_cast<uint32_t*>(
                reinterpret_cast<uint8_t*>(value) + 0x20);
            if ((refCount & 0x3fffff) != 0)
            {
                *reinterpret_cast<uint32_t*>(
                    reinterpret_cast<uint8_t*>(value) + 0x20) = refCount - 1;
                FUN_1420c6790(value);
            }
        }
    }

    void** destination = self->Data.data + index;
    FUN_142936d6e(destination, destination + 1, (self->Data.count - index) * 8 - 8);
    --self->Data.count;
}
}   // namespace f4m_14219b460

// @f4 0x14219b4f0
namespace f4m_14219b4f0 {
extern "C" void* FUN_142936d6e(void* dst, const void* src, size_t n);   // memmove (local CRT thunk)

namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    ~Value() { Release(); }
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                FUN_1420c6890();
        }
    }
private:
    void ReleaseWeakRef();
    void FUN_1420c6890();   // ReleaseInternal
public:
    uint32_t Flags;
    void* Bonus;
    void* value[2];
};
}}
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, int SID>
struct AllocatorDH {
    static void Destruct(T* p) { p->~T(); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator = AllocatorDH<T, 2>, class SizePolicy = ArrayDefaultPolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize) { this->ResizeNoConstruct(pHeap, newSize); }
    const void* pHeap;   // 18
};
template <class ArrayData>
class ArrayBase {
public:
    void Clear() { Data.Resize(0); }
    void RemoveAt(size_t index);
    ArrayData Data;
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x14219b4f0
template <>
void ArrayBase<ArrayDataDH<GFx::AS3::Value, AllocatorDH<GFx::AS3::Value, 2>, ArrayDefaultPolicy> >::RemoveAt(size_t index) {
    if (Data.Size == 1) {
        Clear();
    } else {
        AllocatorDH<GFx::AS3::Value, 2>::Destruct(Data.Data + index);
        FUN_142936d6e(Data.Data + index, Data.Data + index + 1, sizeof(GFx::AS3::Value) * (Data.Size - 1 - index));
        --Data.Size;
    }
}
}   // namespace f4m_14219b4f0

// @f4 0x14219b5b0
namespace f4m_14219b5b0 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/AS3_Obj_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14219b5b0
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
    typedef LONG T;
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
public:
    static inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const UByte* data = (const UByte*) data_in;
        UPInt        h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }
    UPInt operator()(const C& data) const
    {
        unsigned char*  p = (unsigned char*) &data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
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
    template<class K>
    void RemoveAlt(const K& key);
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
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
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
    inline void     Remove(const C& key)
    {
        mHash.RemoveAlt(key);
    }
    bool    Get(const C& key, U* pvalue) const
    {
        const HashNode* p = mHash.GetAlt(key);
        if (p)
        {
            if (pvalue)
                *pvalue = p->Second;
            return true;
        }
        return false;
    }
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
struct TypeInfo
{
};
struct ThunkInfo;
namespace Abc
{
    typedef SInt32 SInd;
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
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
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
private:
    void RemoveHash(UPInt first_ind, UPInt num);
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
void SparseArray::RemoveHash(UPInt first_ind, UPInt num)
{
    for (UInt32 i = 0; i < num; ++i)
    {
        const UPInt ind = i + first_ind;
        if (ValueH.Get(ind, 0))
            ValueH.Remove(ind);
    }
}
}
}}}
}   // namespace f4m_14219b5b0

// @f4 0x14219b6b0
namespace f4m_14219b6b0 {
struct AS3Value
{
    unsigned int Flags;
    unsigned char pad[0x1c];
};

struct AS3ArrayData
{
    AS3Value* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pHeap;
};

struct AS3ArrayBase
{
    AS3ArrayData Data;
};

extern void FUN_1420c6890(AS3Value* value);
extern void FUN_1420c6b30(AS3Value* value);
extern void FUN_1420cbf50(AS3ArrayBase* self, const void* heap, unsigned __int64 count);
extern void FUN_142936d6e(void* dest, const void* src, unsigned __int64 count);

void FUN_14219b6b0(AS3ArrayBase* self, unsigned __int64 index, unsigned __int64 num)
{
    if (self->Data.Size == num)
    {
        FUN_1420cbf50(self, self->Data.pHeap, 0);
        return;
    }

    unsigned __int64 end = index + num;
    AS3Value* removed = &self->Data.Data[end - 1];
    if (num != 0)
    {
        for (unsigned __int64 i = num; i != 0; --i)
        {
            int flags = (int)removed->Flags;
            if ((flags & 0x1f) > 9)
            {
                if (((unsigned char)((unsigned int)flags >> 9) & 1) != 0)
                    FUN_1420c6b30(removed);
                else
                    FUN_1420c6890(removed);
            }
            --removed;
        }
    }

    FUN_142936d6e(&self->Data.Data[index], &self->Data.Data[end],
                  (self->Data.Size - index - num) * sizeof(AS3Value));
    self->Data.Size -= num;
}
}   // namespace f4m_14219b6b0

// @f4 0x14219b770
namespace f4m_14219b770 {
// src: PC_PDB_2019 0x14219b770 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments, enum values)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (Max)
        template <class T>
        inline T Max(T a, T b)
        {
            return (b < a) ? a : b;
        }
    }

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorDH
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

    // src: PDB 1.10.155 (base, member)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataDH : public ArrayDataBase<T, Allocation, Sizing>
    {
        void* pHeap;
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[], RemoveMultipleAt)
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayDataDH<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }
        void RemoveMultipleAt(unsigned __int64 index, unsigned __int64 num);

        ArrayDataDH<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (SDBM_Hash, operator())
    template <class T>
    class FixedSizeHash
    {
    public:
        static unsigned __int64 SDBM_Hash(const void* data_in, unsigned __int64 size, unsigned __int64 seed = 5381)
        {
            // the bytes from last to first, each step hash * 65599 + byte
            const unsigned char* bytes = static_cast<const unsigned char*>(data_in);
            unsigned __int64 hash = seed;
            while (size > 0)
            {
                size--;
                hash = hash * 65599 + bytes[size];
            }
            return hash;
        }

        unsigned __int64 operator()(const T& data) const { return SDBM_Hash(&data, sizeof(T)); }
    };

    // src: PDB 1.10.155 (members, NodeRef with its members, constructors, GetHash and conversion, NodeHashF, NodeAltHashF,
    // constructors, the assignment from a NodeRef)
    template <class Key, class Item, class Hashing>
    struct HashNode
    {
        struct NodeRef
        {
            NodeRef(const Key& f, const Item& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& other) : pFirst(other.pFirst), pSecond(other.pSecond) {}

            unsigned __int64 GetHash() const { return Hashing()(*pFirst); }
            operator const Key&() const { return *pFirst; }

            const Key* pFirst;
            const Item* pSecond;
        };

        struct NodeHashF
        {
            template <class Arg>
            unsigned __int64 operator()(const Arg& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
        };

        HashNode(const NodeRef& other) : First(*other.pFirst), Second(*other.pSecond) {}
        HashNode(const HashNode& other) : First(other.First), Second(other.Second) {}

        void operator=(const NodeRef& other)
        {
            First = *other.pFirst;
            Second = *other.pSecond;
        }

        template <class Arg>
        bool operator==(const Arg& other) const { return First == other; }

        Key First;
        Item Second;
    };

    // src: PDB 1.10.155 (members, constructors, IsEmpty, GetCachedHash, SetCachedHash)
    template <class Node, class Hashing>
    class HashsetCachedNodeEntry
    {
    public:
        HashsetCachedNodeEntry(const typename Node::NodeRef& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedNodeEntry(const HashsetCachedNodeEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        Node Value;
    };

    // src: PDB 1.10.155 (member, TableType, IsEmpty, Set and its parameters, E, findIndexCore, add, CheckExpand)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
        void Clear();

        template <class Ref>
        void Set(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            __int64 index = -1;

            if (pTable != 0)
            {
                index = findIndexCore(key, hashValue & pTable->SizeMask);
            }

            if (index >= 0)
            {
                // the key is there already: it takes the new value
                E(index).Value = key;
            }
            else
            {
                add(pmemAddr, key, hashValue);
            }
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Arg>
        __int64 findIndexCore(const Arg& key, unsigned __int64 hashValue) const
        {
            unsigned __int64 index = hashValue;
            const EntryType* entry = &E(index);

            // an empty slot, or one taken by another chain, means the key is not there
            if (entry->IsEmpty() || entry->GetCachedHash(pTable->SizeMask) != index)
            {
                return -1;
            }

            for (;;)
            {
                if (entry->GetCachedHash(pTable->SizeMask) == hashValue && entry->Value == key)
                {
                    return index;
                }

                index = entry->NextInChain;
                if (index == (unsigned __int64)-1)
                {
                    break;
                }

                entry = &E(index);
            }
            return -1;
        }

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, member, Set)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetDH : public HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>
    {
    public:
        template <class Ref>
        void Set(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, AllocatorDH<T, Id>, EntryType>::Set(pHeap, key);
        }

        void* pHeap;
    };

    // src: PDB 1.10.155 (member, Set, IsEmpty, Clear)
    template <class Key, class Item, class Hashing, class Allocation, class Node, class EntryType, class Container>
    class Hash
    {
    public:
        void Set(const Key& key, const Item& value)
        {
            typename Node::NodeRef entry(key, value);
            mHash.Set(entry);
        }
        bool IsEmpty() const { return mHash.IsEmpty(); }
        void Clear() { mHash.Clear(); }

        Container mHash;
    };

    // src: PDB 1.10.155 (base)
    template <class Key, class Item, class Hashing, int Id>
    class HashDH
        : public Hash<Key, Item, Hashing, AllocatorDH<Key, Id>, HashNode<Key, Item, Hashing>,
                      HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF>,
                      HashSetDH<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF,
                                typename HashNode<Key, Item, Hashing>::NodeAltHashF, Id,
                                HashsetCachedNodeEntry<HashNode<Key, Item, Hashing>, typename HashNode<Key, Item, Hashing>::NodeHashF> > >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            // src: PDB 1.10.155 (layout, copy constructor, Assign, assignment)
            class Value
            {
            public:
                Value(const Value& other);

                void Assign(const Value& other);
                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (members, OP values, GetValueHLowInd, GetValueHHighInd, RemoveHash, GetLeftEqualInd,
                // GetRightEqualInd, RemoveMultipleAt)
                class SparseArray
                {
                public:
                    enum OP
                    {
                        opCut = 0,
                        opRemove = 1
                    };

                    unsigned __int64 GetValueHLowInd() const { return ValueHLowInd; }
                    unsigned __int64 GetValueHHighInd() const { return ValueHHighInd; }

                    void RemoveMultipleAt(unsigned __int64 pos, unsigned __int64 count, OP op);

                    unsigned __int64 Length;
                    unsigned __int64 ValueHLowInd;
                    unsigned __int64 ValueHHighInd;
                    uint8_t unknown018[0x20];
                    ArrayDH<Value, 2, ArrayDefaultPolicy> ValueA;
                    HashDH<unsigned __int64, Value, FixedSizeHash<unsigned __int64>, 2> ValueH;

                private:
                    void RemoveHash(unsigned __int64 pos, unsigned __int64 count);
                    unsigned __int64 GetLeftEqualInd(unsigned __int64 ind) const;
                    unsigned __int64 GetRightEqualInd(unsigned __int64 ind, unsigned __int64 maxInd) const;
                };

                void SparseArray::RemoveMultipleAt(unsigned __int64 pos, unsigned __int64 count, OP op)
                {
                    if (count == 0)
                    {
                        return;
                    }

                    if (pos < ValueA.GetSize())
                    {
                        // the dense part ends at pos; what followed the removed range moves into the hash
                        const unsigned __int64 removed = ValueA.GetSize() - pos;

                        if (pos + count < ValueA.GetSize())
                        {
                            const unsigned __int64 size = ValueA.GetSize();
                            for (unsigned __int64 i = pos + count; i < size; ++i)
                            {
                                if (ValueHLowInd == 0)
                                {
                                    ValueHLowInd = i;
                                }

                                ValueH.Set(i, ValueA[i]);

                                if (ValueHHighInd < i)
                                {
                                    ValueHHighInd = i;
                                }
                            }
                        }

                        ValueA.RemoveMultipleAt(pos, removed);
                    }

                    // the hash's index range overlaps the removed range
                    if (!ValueH.IsEmpty() && (GetValueHLowInd() < pos + count && GetValueHHighInd() >= pos))
                    {
                        if (GetValueHLowInd() >= pos && GetValueHHighInd() < pos + count)
                        {
                            // all of the hash lies inside the range
                            ValueH.Clear();
                            ValueHLowInd = 0;
                            ValueHHighInd = 0;
                        }
                        else
                        {
                            RemoveHash(Alg::Max(pos, GetValueHLowInd()), count);

                            if (GetValueHHighInd() < pos + count)
                            {
                                ValueHHighInd = GetLeftEqualInd(pos);
                            }

                            if (GetValueHLowInd() >= pos)
                            {
                                ValueHLowInd = GetRightEqualInd(pos + count, GetValueHHighInd());
                            }
                        }
                    }

                    if (op == opCut)
                    {
                        if (Length <= pos + count)
                        {
                            Length = pos;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14219b770

// @f4 0x14219b8d0
namespace f4m_14219b8d0 {
extern void FUN_1421610c0(uint64_t, uint64_t);

void FUN_14219b8d0(int64_t argument1,uint64_t argument2)
{

  FUN_1421610c0((uint64_t)(argument1 + 0x10), (uint64_t)(&argument2));
  return;
}
}   // namespace f4m_14219b8d0

// @f4 0x14219b8f0
namespace f4m_14219b8f0 {
// src: PC_PDB_2019 0x14219b8f0
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class XML {
public:
    virtual class Scaleform::GFx::AS3::Instances::fl::XML * RemoveNamespace(class Scaleform::GFx::AS3::Value const &);
};
}
}
}
}
}

class Scaleform::GFx::AS3::Instances::fl::XML * Scaleform::GFx::AS3::Instances::fl::XML::RemoveNamespace(class Scaleform::GFx::AS3::Value const &)
{
    return this;
}
}   // namespace f4m_14219b8f0

// @f4 0x14219bb20
namespace f4m_14219bb20 {
struct ScaleformMultiname
{
    int m_kind;        // 0x00
    void* m_object;    // 0x08
    void* m_name[3];   // 0x10
};

struct ScaleformValue
{
    unsigned long m_flags;  // 0x00
    void* m_bonus;          // 0x08
    void* m_value;          // 0x10
};

struct ScaleformCheckResult
{
    ScaleformCheckResult() : m_bResult(false) {}
    ScaleformCheckResult(bool bResult) : m_bResult(bResult) {}
    ScaleformCheckResult(const ScaleformCheckResult& other) : m_bResult(other.m_bResult) {}

    bool m_bResult; // 0x00
};

class ScaleformXML
{
public:
    // src: PC_PDB_2019 0x14219bb20
    ScaleformCheckResult Replace(const ScaleformMultiname& arName, const ScaleformValue& arValue);
};

ScaleformCheckResult ScaleformXML::Replace(const ScaleformMultiname& arName, const ScaleformValue& arValue)
{
    return ScaleformCheckResult(true);
}
}   // namespace f4m_14219bb20

// @f4 0x14219be40
namespace f4m_14219be40 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    bool m0;
};

struct Object2
{
    bool pad0[0x28];
    Object3* m28;
    void* FUN_14219be40(Object5* __restrict apArg2, void* __restrict apArg3, void* __restrict apArg4) throw();
};

struct Object3
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    unsigned int m18;
};

struct Object5
{
    bool m0;
};

struct StackObj28
{
    uint8_t pad0[0x8];
    Object4* __restrict m8;
};

void* FUN_14205fb80(void*, int, void*) throw();
Object* FUN_1420af0d0(void*, void*, void*, void*) throw();
void FUN_1420d8800(void*, void*) throw();
void FUN_14219bb30(void*, void*, unsigned int, void*) throw();
void FUN_1421aca00(void*) throw();
void* Object2::FUN_14219be40(Object5* __restrict apArg2, void* apArg3, void* __restrict apArg4)
{
    unsigned int tmp;
    char tmp2[2];
    StackObj28 tmp3;
    if (0 != ((Object*)(FUN_1420af0d0(tmp2, apArg3, &tmp, apArg4)))->m0)
    {
        FUN_14219bb30(this, apArg2, tmp, apArg4);
        return apArg2;
    }
    void* __restrict value3 = (&this->m28->m80)[0];
    FUN_1420d8800(value3, (FUN_14205fb80(&tmp3, 0x43f, value3)));
    Object4* node = tmp3.m8;
    if (--node->m18 == 0)
    {
        FUN_1421aca00(node);
    }
    (&apArg2->m0)[0] = 0;
    return apArg2;
}
}   // namespace f4m_14219be40

// @f4 0x14219bf90
namespace f4m_14219bf90 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x14219bf90
template <>
void ArrayDataBase<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<unsigned long, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (unsigned long*)Allocator::Realloc(Data, sizeof(unsigned long) * newCapacity);
        } else {
            Data = (unsigned long*)Allocator::Alloc(pheapAddr, sizeof(unsigned long) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14219bf90
