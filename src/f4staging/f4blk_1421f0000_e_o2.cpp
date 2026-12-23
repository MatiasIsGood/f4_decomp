// src/f4staging/f4blk_1421f0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421fe0a0
namespace f4m_1421fe0a0 {
namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        unsigned __int64 Size;
        unsigned int       Reserved;
        char               Text[1];
    };

    struct NoCaseHashFunctor
    {
    };

    DataDesc* pData;

    static unsigned __int64 BernsteinHashFunctionCIS(const void* text, unsigned __int64 length, unsigned __int64 seed);
};

namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceHandle
{
    enum HandleType
    {
        RH_Pointer = 0
    };

    HandleType    HType;
    unsigned int  pad4;
    Resource*     pResource;
};

} // namespace GFx

} // namespace Scaleform

struct StringLHHashNodeRef
{
    const Scaleform::String*              pFirst;
    const Scaleform::GFx::ResourceHandle* pSecond;

    StringLHHashNodeRef(const Scaleform::String* first, const Scaleform::GFx::ResourceHandle* second)
        : pFirst(first), pSecond(second)
    {
    }
};

struct StringLHHashTable
{
    void*           p0;
    __int64         SizeMask;
    unsigned char   pad10[0x18];

    struct Node
    {
        unsigned int              HType;
        unsigned int              pad4;
        Scaleform::GFx::Resource* pResource;
        unsigned char             rest[0x18];
    } Nodes[1];
};

struct StringLHHashSet
{
    StringLHHashTable* pTable;
};

__int64 FUN_1421efe40(void*, const void*, unsigned __int64);
void    FUN_1421ef4a0(void*, void*, const StringLHHashNodeRef&, unsigned __int64);

// src: PC_PDB_2019 0x1421fe0a0
void FUN_1421fe0a0(StringLHHashSet* hashSet, const Scaleform::String& key, const Scaleform::GFx::ResourceHandle& value)
{
    const Scaleform::String* hashKey = &key;

    if (hashSet->pTable != nullptr)
    {
        const Scaleform::String::DataDesc* desc =
            (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
        unsigned __int64 hash =
            Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505);
        __int64 index = FUN_1421efe40(hashSet, &hashKey, hash & hashSet->pTable->SizeMask);

        if (index >= 0 && hashSet->pTable != nullptr && index <= hashSet->pTable->SizeMask)
        {
            StringLHHashTable* table = hashSet->pTable;
            StringLHHashTable::Node* node = &table->Nodes[index];

            if (value.HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* resource = value.pResource;
                if (resource != nullptr)
                    resource->AddRef();
            }
            if (node->HType == Scaleform::GFx::ResourceHandle::RH_Pointer)
            {
                Scaleform::GFx::Resource* oldResource = node->pResource;
                if (oldResource != nullptr)
                    oldResource->Release();
            }
            node->HType = value.HType;
            node->pResource = value.pResource;
            return;
        }
    }

    const Scaleform::String::DataDesc* desc =
        (const Scaleform::String::DataDesc*)((unsigned __int64)key.pData & ~(unsigned __int64)3);
    FUN_1421ef4a0(hashSet, hashSet, StringLHHashNodeRef(&key, &value),
                  Scaleform::String::BernsteinHashFunctionCIS(desc->Text, desc->Size & 0x7fffffffffffffff, 0x1505));
}
}   // namespace f4m_1421fe0a0

// @f4 0x1421fe360
namespace f4m_1421fe360 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

void FUN_1421fe360(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t value1;

  value1 = ((Callback3R)(*(uint64_t *)(**(int64_t **)(argument1 + 0x38) + 0x50)))((uint64_t)(*(int64_t **)(argument1 + 0x38)), (uint64_t)(argument3), (uint64_t)(0));
  *(int64_t *)(argument1 + 0xd8) = value1;
  if (value1 != 0) {
    *(uint32_t *)(argument1 + 0xe0) = argument3;
    memcpy((void *)(value1), (const void *)(argument2), (size_t)(argument3));
  }
  return;
}
}   // namespace f4m_1421fe360

// @f4 0x1421fe3e0
namespace f4m_1421fe3e0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void FUN_1421fe3e0(int64_t argument1,uint64_t argument2)
{
  EnterCriticalSection((void *)(argument1 + 0x18));
  *(uint64_t *)(argument1 + 0x48) = argument2;
                     LeaveCriticalSection((void *)(argument1 + 0x18));
  return;
}
}   // namespace f4m_1421fe3e0

// @f4 0x1421fe420
namespace f4m_1421fe420 {
namespace Scaleform {
namespace GFx {

class Resource
{
public:
    void AddRef();
    void Release();
};

struct ResourceDataNode
{
    char pad0[16];
    unsigned int BindIndex;
    char pad1[8];
};

struct ResourceBinding;

struct ResourceBindData
{
    Resource* pResource;
    ResourceBinding* pBinding;
};

struct ResourceBinding
{
    void SetBindData(unsigned int index, const ResourceBindData& bd);
};

class MovieDefImpl
{
public:
    class BindTaskData
    {
        char pad0[48];
        ResourceBinding mBinding;

    public:
        bool SetResourceBindData(ResourceDataNode* presnode, Resource* pres);
    };
};

// src: PC_PDB_2019 0x1421fe420
bool MovieDefImpl::BindTaskData::SetResourceBindData(ResourceDataNode* presnode, Resource* pres)
{
    ResourceBindData bd;
    bd.pResource = 0;
    bd.pBinding = &mBinding;
    if (pres)
        pres->AddRef();
    Resource* old = bd.pResource;
    if (old)
        old->Release();
    bd.pResource = pres;
    mBinding.SetBindData(presnode->BindIndex, bd);
    if (bd.pResource)
        bd.pResource->Release();
    return true;
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421fe420

// @f4 0x1421fe670
namespace f4m_1421fe670 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421fe670
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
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
class Lock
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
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
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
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
namespace Scaleform { namespace GFx {
enum StatMovieData
{
    StatMD_Default = StatGroup_GFxMovieData,
    StatMD_Mem,
      StatMD_CharDefs_Mem,
      StatMD_ShapeData_Mem,
      StatMD_Tags_Mem,
      StatMD_Fonts_Mem,
      StatMD_Images_Mem,
      StatMD_ASBinaryData_Mem,
      StatMD_Other_Mem,
    StatMD_Time,
      StatMD_Load_Tks,
      StatMD_Bind_Tks
};
}}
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
public:
    struct NoCaseHashFunctor
    {
    };
};
class StringLH : public String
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
        void    operator ++ ()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask &&
                    pHash->E(Index).IsEmpty())
                {
                    Index++;
                }
            }
        }
        bool    operator == (const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
            {
                return true;
            }
            else
            {
                return (pHash == it.pHash) && (Index == it.Index);
            }
        }
        bool    operator != (const ConstIterator& it) const
        {
            return ! (*this == it);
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
    Iterator    Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);
        UPInt  i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
        {
            i0++;
        }
        return Iterator(this, i0);
    }
    Iterator        End()           { return Iterator(0, 0); }
    ConstIterator   Begin() const   { return const_cast<SelfType*>(this)->Begin();     }
    ConstIterator   End() const     { return const_cast<SelfType*>(this)->End();   }
private:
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
template<class C, class U, class HashF>
struct HashNode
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
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
class ResourceReport
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
class TimelineDef : public CharacterDef
{
};
}}
namespace Scaleform {
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH   First;
    U          Second;
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class U, int SID = Stat_Default_Mem,
         class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class StringHashLH
{
public:
    typedef AllocatorLH<U, SID>                               Allocator;
    typedef typename HashNode::NodeHashF                      HashNodeF;
    typedef HashSet<HashNode, HashNodeF,
                     typename HashNode::NodeAltHashF,
                     Allocator, Entry >                       Container;
    Container   mHash;
public:
    typedef typename Container::ConstIterator   ConstIterator;
    inline ConstIterator   Begin() const        { return mHash.Begin(); }
    inline ConstIterator   End() const          { return mHash.End();   }
};
}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
}}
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
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
}}}
namespace Scaleform {
namespace GFx {
class MovieDataDef : public GFx::TimelineDef, public ResourceReport
{
public:
    static const String* TranslateNumberToFrameString(const  StringHashLH<unsigned> &namedFrames,
        unsigned frameNumber, unsigned* exactFrameNumberForLabel = 0);
};
}}
namespace Scaleform { namespace GFx {
const String* MovieDataDef::TranslateNumberToFrameString(
    const  StringHashLH<unsigned> &namedFrames,
    unsigned frameNumber, unsigned* exactFrameNumberForLabel)
{
    StringHashLH<unsigned>::ConstIterator it = namedFrames.Begin();
    unsigned exctFrame = 0;
    const String* frameName = 0;
    for (; it != namedFrames.End(); ++it)
    {
        if (frameNumber >= it->Second && it->Second >= exctFrame)
        {
            exctFrame = it->Second;
            frameName = &it->First;
        }
    }
    if (exactFrameNumberForLabel)
        *exactFrameNumberForLabel = exctFrame;
    return frameName;
}
}}
}   // namespace f4m_1421fe670

// @f4 0x1421fe760
namespace f4m_1421fe760 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void FUN_1421f4980(void*, void*);

void FUN_1421fe760(Object2* apArg1, Object* apArg2)
{
    apArg2->m78 = 0;
    apArg2->m70 = 0;
    apArg2->m80 = 0;
    FUN_1421f4980(apArg2, &apArg1->m10);
}
}   // namespace f4m_1421fe760

// @f4 0x1421fe780
namespace f4m_1421fe780 {
struct Object;

struct Object
{
    uint8_t pad0[0xf0];
    int mf0; // +0xf0
    int mf4; // +0xf4
};


void FUN_1421fe780(Object* apArg1, int apArg2, int apArg3)
{
    apArg1->mf4 = apArg3;
    apArg1->mf0 = apArg2;
}
}   // namespace f4m_1421fe780

// @f4 0x1421fe790
namespace f4m_1421fe790 {
// src: PC_PDB_2019 0x1421fe790 (declaration types; members are read and written at byte offsets)

void FUN_14203f5b0(uint8_t*);
void FUN_14203fc30(uint8_t*);
void FUN_142040300(uint8_t*);

void FUN_1421fe790(uint8_t* self, uint32_t a1, int32_t a2)
{
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    t0 = *(uint64_t*)(self + 0xf8);
    if ((t0 != (uint64_t)0)) {
        FUN_14203f5b0((uint8_t*)(t0 + (uint64_t)0x10));
        t1 = *(uint64_t*)(self + 0xf8);
        *(uint32_t*)(self + 0xe8) = a1;
        *(uint32_t*)(self + 0xe4) = (uint32_t)a2;
        FUN_14203fc30((uint8_t*)(t1 + (uint64_t)0x38));
        FUN_142040300((uint8_t*)(t0 + (uint64_t)0x10));
        v0 = t0;
    } else {
        *(uint32_t*)(self + 0xe8) = a1;
        *(uint32_t*)(self + 0xe4) = (uint32_t)a2;
        v0 = (uint64_t)0;
    }
}
}   // namespace f4m_1421fe790

// @f4 0x1421fe820
namespace f4m_1421fe820 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual __int64 Unk_04(__int64);
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02(__int64, __int64);
};

extern unsigned char DAT_142eca830[];
extern unsigned char DAT_142eca840[];
__int64 FUN_1421ef900(__int64, __int64);
__int64 FUN_142936d32(__int64, __int64);

void FUN_1421fe820(__int64 obj, __int64 unused, __int64 value, __int64 unused2, __int64 value2)
{
    __int64 value3;
    __int64 ptr;
    __int64 value4;
    __int64 value5;
    __int64 value6;
    unsigned char flag;
    unsigned char flag2;
    value3 = ((VObject*)*(__int64*)((char*)obj + 8))->Unk_04(value);
    ptr = *(__int64*)((char*)obj + 0x10);
    value4 = FUN_1421ef900(ptr, value3 + 16);
    if (value4 >= 0) {
        value5 = value4 + (value4 << 1);
        value4 = *(__int64*)ptr;
        value6 = value4 + ((value5 + 4) << 3);
    } else {
        value6 = 0;
    }
    flag = value6 == 0;
    if (value2 != 0) {
        value4 = FUN_142936d32(value2, (__int64)DAT_142eca830);
        if (value4 == 0) {
            value4 = FUN_142936d32(value2, (__int64)DAT_142eca840);
            if (value4 == 0) goto done;
        }
        flag2 = 1;
        goto done2;
    }
    done:
    flag2 = 0;
    done2:
    if (flag == 0) {
        if (flag2 == 0) goto done3;
    }
    ((VObject2*)*(__int64*)((char*)obj + 8))->Unk_02(value, value2);
    done3:
    return;
}
}   // namespace f4m_1421fe820
