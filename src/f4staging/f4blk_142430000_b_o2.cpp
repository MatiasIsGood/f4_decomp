// src/f4staging/f4blk_142430000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14243b050
namespace f4m_14243b050 {
namespace Scaleform { namespace Render {
class MeshBase;
template <class T>
class StrideArray {
public:
    StrideArray(T* p, size_t size, size_t stride) : pData(p), Size(size), Stride(stride) {}
    T* pData;
    size_t Size;
    size_t Stride;
};
struct PrimitiveMeshEntry { void* pFill; MeshBase* pMesh; };
class Primitive {
public:
    void FUN_14232f740();   // update mesh indices (unnamed)
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    PrimitiveMeshEntry* MeshesData;   // 40
    unsigned MeshesSize;              // 48
    unsigned unk4c;
    uint64_t unk50;
    unsigned ModifyIndex;             // 58
};
class PrimitiveBatch {
public:
    enum BatchType { DP_Batch, DP_Virtual, DP_Instanced };
    StrideArray<MeshBase*> GetMeshes_InstanceAdjusted() const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BatchType Type;          // 28
    uint32_t unk2c;
    uint64_t unk30, unk38;
    Primitive* pPrimitive;   // 40
    unsigned MeshCount;      // 48
    unsigned MeshIndex;      // 4c
};
}}

using namespace Scaleform::Render;

// src: PC_PDB_2019 0x14243b050
StrideArray<MeshBase*> PrimitiveBatch::GetMeshes_InstanceAdjusted() const {
    if (pPrimitive->ModifyIndex < pPrimitive->MeshesSize)
        pPrimitive->FUN_14232f740();
    unsigned count = (Type == DP_Instanced) ? 1 : MeshCount;
    return StrideArray<MeshBase*>(&pPrimitive->MeshesData[MeshIndex].pMesh, count, sizeof(PrimitiveMeshEntry));
}
}   // namespace f4m_14243b050

// @f4 0x14243b0d0
namespace f4m_14243b0d0 {
// src: PC_PDB_2019 0x14243b0d0 (Scaleform::Render::MeshCache::MoveToCacheListFront, Render_PrimitiveProcessor.cpp)

namespace Scaleform {

typedef size_t UPInt;

template <class T>
struct ListNode
{
    union {
        T* pPrev;
        void* pVoidPrev;
    };
    union {
        T* pNext;
        void* pVoidNext;
    };

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)(UPInt)-1;
        pNext = (T*)(UPInt)-1;
    }
};

template <class T, class B = T>
class List
{
public:
    T* GetFirst() const { return (T*)Root.pNext; }

    void PushFront(T* p)
    {
        p->pNext = Root.pNext;
        p->pPrev = (T*)&Root;
        Root.pNext->pPrev = p;
        Root.pNext = p;
    }

    ListNode<B> Root;
};

namespace Render {

enum MeshCacheListType
{
    MCL_Uncached = -1,
    MCL_InFlight,
    MCL_PrevFrame,
    MCL_ThisFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCacheItem;

class MeshCacheListSet
{
public:
    struct ListSlot
    {
        List<MeshCacheItem> Items;
        UPInt Size;
    };

    void Remove(MeshCacheItem* p);
    void PushFront(MeshCacheListType list, MeshCacheItem* p);

    void* pCache;                      // 00
    ListSlot Slots[MCL_ItemCount];     // 08
};

class MeshCacheItem : public ListNode<MeshCacheItem>
{
public:
    MeshCacheListSet* pCacheList;  // 10
    MeshCacheListType ListType;    // 18
    int Type;                      // 1c
    char pad20[0x20];
    UPInt AllocSize;               // 40
};

inline void MeshCacheListSet::Remove(MeshCacheItem* p)
{
    p->RemoveNode();
    Slots[p->ListType].Size -= p->AllocSize;
}

inline void MeshCacheListSet::PushFront(MeshCacheListType list, MeshCacheItem* p)
{
    p->ListType = list;
    Slots[list].Items.PushFront(p);
    Slots[list].Size += p->AllocSize;
}

class MeshCache
{
public:
    void MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* p);
};

void MeshCache::MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* p)
{
    if (p) {
        MeshCacheListSet* cacheList = p->pCacheList;
        cacheList->Remove(p);
        p->pCacheList->PushFront(list, p);
    }
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14243b0d0

// @f4 0x14243b150
namespace f4m_14243b150 {
extern uint64_t FUN_14243b1c0(uint64_t, uint64_t);
extern void FUN_14243b430(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14243b150(int64_t argument1,int64_t argument2,uint64_t *argument3,uint8_t argument4)
{
  uint64_t value1;

  if (*(int *)((int64_t)argument3 + 0x2c) != 0) {
    return 0;
  }
  if (argument2 != argument3[9]) {
    FUN_14243b430((uint64_t)(argument3 + 9), (uint64_t)(argument2), (uint64_t)(argument1 + -0x10), (uint64_t)(argument3 + 0x21), (uint64_t)(*argument3), (uint64_t)(argument3[1]));
  }
  value1 = FUN_14243b1c0((uint64_t)(argument3 + 9), (uint64_t)(argument4));
  return value1;
}
}   // namespace f4m_14243b150

// @f4 0x14243b1c0
namespace f4m_14243b1c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveProcessor.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14243b1c0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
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
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
    void PushFront(ValueType* p)
    {
        p->pNext          =  Root.pNext;
        p->pPrev          = (ValueType*)&Root;
        Root.pNext->pPrev =  p;
        Root.pNext        =  p;
    }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
};
}
namespace Scaleform {
class AllocAddr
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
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
}
namespace Scaleform {
template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt       NextInChain;
    UPInt       HashValue;
    C           Value;
    bool    IsEmpty() const          { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class K>
    bool GetAlt(const K& key, C* pval) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
        {
            if (pval)
                *pval = E(index).Value;
            return true;
        }
        return false;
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
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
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
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
template<class C>
class StrideArray
{
    C*      pData;
    UPInt   Size;
    UPInt   StrideSize;
public:
    StrideArray(C* data, UPInt size, UPInt strideSize = sizeof(C))
        : pData(data), Size(size), StrideSize(strideSize)
    { }
    UPInt   GetSize() const { return Size; }
    const C& operator[] (UPInt index) const
    {
        return *(const C*)(((const UByte*)pData) + index * StrideSize);
    }
};
}}
namespace Scaleform { namespace Render {
class HAL;
}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
public:
    enum MeshUseStatus GetUseStatus() const;
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class CacheBase
{
public:
    virtual ~CacheBase() ;
    virtual void UnlockBuffers() = 0;
};
class RQCacheInterface
{
};
class RenderQueueProcessor;
class PrimitiveEmitBuffer;
class MeshCache;
class RenderQueueItem
{
public:
    enum QIPrepareResult
    {
        QIP_Done,
        QIP_NeedCache,
    };
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    List<PrimitiveBatch>    Batches;
    const UByte             MatricesPerMesh;
    struct MeshEntry
    {
        HMatrix   M;
        Ptr<Mesh> pMesh;
    };
    ArrayLH<MeshEntry> Meshes;
    unsigned           ModifyIndex;
    unsigned    GetMeshCount() const { return (unsigned)Meshes.GetSize();}
    void    UpdateMeshIndicies()
    {
        if (ModifyIndex < GetMeshCount())
            FUN_14232f740();
    }
protected:
    void    FUN_14232f740();
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
    MeshCacheItem* pMeshItem;
    void        SetMeshItem(MeshCacheItem* p);
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
    friend class PrimitivePrepareBuffer;
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = DP_Instanced+1,
    };
    MeshCacheItemUseNode MeshNode;
    BatchType            Type;
    const VertexFormat*  pFormat;
    bool                 LargeMesh;
protected:
    Primitive*  pPrimitive;
    unsigned    MeshCount;
    unsigned    MeshIndex;
public:
    StrideArray<MeshBase*> GetMeshes_InstanceAdjusted() const
    {
        pPrimitive->UpdateMeshIndicies();
        return StrideArray<MeshBase*>((MeshBase**)(void*)&pPrimitive->Meshes[MeshIndex].pMesh,
                                      IsInstanced() ? 1 : MeshCount,
                                      sizeof(Primitive::MeshEntry));
    }
    MeshCacheItem* GetCacheItem() const         { return MeshNode.pMeshItem; }
    void        SetCacheItem(MeshCacheItem* p)  { MeshNode.SetMeshItem(p); }
    bool        IsVirtual() const   { return Type == DP_Virtual; }
    bool        IsInstanced() const { return Type == DP_Instanced; }
};
}}
namespace Scaleform { namespace Render {
struct MeshCacheParams
{
    UPInt    MemReserve;
    UPInt    MemLimit;
    UPInt    MemGranularity;
    UPInt    LRUTailSize;
    UPInt    StagingBufferSize;
    UPInt    VBLockEvictSizeLimit;
    unsigned MaxBatchInstances;
    unsigned InstancingThreshold;
    unsigned NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;
};
class MeshCacheConfig
{
public:
    virtual ~MeshCacheConfig() ;
};
}}
namespace Scaleform { namespace Render {
enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InFlight,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};
class MeshCacheItem : public ListNode<MeshCacheItem>
{
    friend class MeshCacheListSet;
    MeshCacheListSet*   pCacheList;
    MeshCacheListType   ListType;
public:
    List<MeshCacheItemUseNode> PrimitiveBatches;
    unsigned   MeshCount;
    MeshBase** pMeshes;
    UPInt       AllocSize;
    inline void     MoveToCacheListFront(MeshCacheListType list);
    static UPInt    CalcHashKey(const StrideArray<MeshBase*>& meshes)
    {
        UPInt i, key = 0;
        for (i = 0; i< meshes.GetSize(); i++)
            key ^= ((UPInt)meshes[i]) >> 5;
        return key;
    }
    struct MeshBaseContent
    {
        StrideArray<MeshBase*> Meshes;
        unsigned   HashKey;
        MeshBaseContent(const StrideArray<MeshBase*>& meshes)
          : Meshes(meshes),
            HashKey((unsigned)MeshCacheItem::CalcHashKey(meshes))
        { }
    };
    struct MeshContent : public MeshBaseContent
    {
        MeshContent(PrimitiveBatch* pbatch)
          : MeshBaseContent(pbatch->GetMeshes_InstanceAdjusted())
        { }
    };
    class HashFunctor
    {
    public:
        UPInt operator()(const MeshBaseContent &c) const { return c.HashKey; }
    };
    typedef MeshBaseContent AltLookupKey;
    inline bool    Equals(const StrideArray<MeshBase*>& meshes)
    {
        if (MeshCount != (unsigned)meshes.GetSize())
            return false;
        for (unsigned i = 0; i < MeshCount; i++)
            if (pMeshes[i] != meshes[i])
                return false;
        return true;
    }
};
inline bool operator == (MeshCacheItem* pmeshData, const MeshCacheItem::AltLookupKey& key)
{
    return pmeshData->Equals(key.Meshes);
}
class  MeshCacheListSet
{
public:
    struct ListSlot : public List<MeshCacheItem>
    {
        UPInt Size;
    };
private:
    MeshCache*   pCache;
    ListSlot     Slots[MCL_ItemCount];
public:
    void    PushFront(MeshCacheListType type, MeshCacheItem* p)
    {
        p->ListType = type;
        Slots[type].PushFront(p);
        Slots[type].Size += p->AllocSize;
    }
    void    RemoveNode(MeshCacheItem* p)
    {
        p->RemoveNode();
        Slots[p->ListType].Size -= p->AllocSize;
    }
};
inline void       MeshCacheItem::MoveToCacheListFront(MeshCacheListType list)
{
    pCacheList->RemoveNode(this);
    pCacheList->PushFront(list, this);
}
class MeshStagingBuffer
{
    UByte*  pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    List<MeshStagingNode>  MeshList;
};
class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    typedef HashSetLH<MeshCacheItem*,
                      MeshCacheItem::HashFunctor> CacheItemHashType;
    MemoryHeap*         pHeap;
    RQCacheInterface*   pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    CacheItemHashType   BatchCacheItemHash;
    enum QueueMode
    {
        QM_WaitForFences,
        QM_ExtendLocks
    };
    virtual QueueMode GetQueueMode() const ;
    virtual void    BeginFrame() ;
    virtual void    EndFrame()      = 0;
    virtual bool      LockBuffers() ;
    virtual bool      AreBuffersLocked() const ;
    virtual MeshUseStatus GetItemUseStatus(const MeshCacheItem* item);
    void            MoveToCacheListFront(MeshCacheListType list, MeshCacheItem* p)
    {
        if (p) { p->MoveToCacheListFront(list); }
    }
    bool            GetHashPrimitive(PrimitiveBatch* pbatch, MeshCacheItem::MeshContent &mc)
    {
        MeshCacheItem* pmesh;
        if (BatchCacheItemHash.GetAlt(mc, &pmesh))
        {
            pbatch->SetCacheItem(pmesh);
            return true;
        }
        return false;
    }
    virtual UPInt   Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0) = 0;
    virtual bool    PreparePrimitive(PrimitiveBatch* pbatch,
                                     MeshCacheItem::MeshContent &mc, bool waitForCache) = 0;
};
}}
namespace Scaleform { namespace Render {
struct RQPrepareBuffer
{
private:
    void* pItem;
};
}}
namespace Scaleform { namespace Render {
class PrimitivePrepareBuffer : public RQPrepareBuffer
{
public:
    typedef RenderQueueItem::QIPrepareResult QIPrepareResult;
    QIPrepareResult ProcessPrimitive(bool waitForCache);
private:
    enum ProcessorState
    {
        PS_Loop,
        PS_NeedCache
    };
    PrimitiveEmitBuffer* pEmitBuffer;
    HAL*                 pHal;
    MeshCache*           pCache;
    Primitive*           pPrimitive;
    unsigned             MaximumBatchCount;
    const VertexFormat *pSourceVFormat;
    const VertexFormat  *pSingleVFormat, *pBatchVFormat, *pInstancedVFormat;
    ProcessorState  State;
    PrimitiveBatch* pPrepare, *pPrepareTail;
    PrimitiveBatch* pConvert;
    bool            Converting;
    Primitive*      getPrimitive() const { return pPrimitive; }
    inline bool     batchConvertBegin();
    void            batchConvertStep();
};
}}
namespace Scaleform { namespace Render {
PrimitivePrepareBuffer::QIPrepareResult
PrimitivePrepareBuffer::ProcessPrimitive(bool waitForCache)
{
    List<PrimitiveBatch>& batches = getPrimitive()->Batches;
    while(!batches.IsNull(pPrepare))
    {
        while (pPrepare != pPrepareTail)
        {
            if (!pPrepare->GetCacheItem())
            {
                MeshCacheItem::MeshContent mc(pPrepare);
                if (pPrepare->Type != PrimitiveBatch::DP_Failed)
                {
                    if ((State == PS_Loop) && pCache->GetHashPrimitive(pPrepare, mc))
                    {
                    }
                    else if (!pCache->PreparePrimitive(pPrepare, mc, waitForCache))
                    {
                        State = PS_NeedCache;
                        return RenderQueueItem::QIP_NeedCache;
                    }
                }
                State = PS_Loop;
                waitForCache = false;
            }
            pCache->MoveToCacheListFront(MCL_InFlight, pPrepare->GetCacheItem());
            pPrepare = pPrepare->pNext;
        }
        if (!Converting)
        {
            while(!batches.IsNull(pConvert) && !pConvert->IsVirtual())
            {
                pPrepareTail = pConvert;
                pConvert     = pConvert->pNext;
            }
            if (batches.IsNull(pConvert))
            {
                 pPrepareTail = pConvert;
                 continue;
            }
            if (!batchConvertBegin())
                continue;
        }
        batchConvertStep();
    }
    return RenderQueueItem::QIP_Done;
}
bool PrimitivePrepareBuffer::batchConvertBegin()
{
    pConvert->pPrimitive->UpdateMeshIndicies();
    if (pConvert->MeshCount == 0)
        return false;
    Converting = true;
    return true;
}
}}
}   // namespace f4m_14243b1c0

// @f4 0x14243b430
namespace f4m_14243b430 {
struct Info_14243b430
{
    char pad00[0x10];
    uint32_t id;                    // 0x10
    char pad14[0x1c];
    void* data;                     // 0x30
};

struct Source_14243b430
{
    char pad00[0x20];
    Info_14243b430* info;           // 0x20
    char pad28[8];
    void* cursor;                   // 0x30
};

class Reader_14243b430
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void Read(uint32_t id, void* data, void** a, void** b, void** c, int flag);     // 0x210
    virtual int Count(Source_14243b430* source);                                  // 0x218
};

struct Scanner_14243b430
{
    void* f00;                      // 0x00
    void* f08;                      // 0x08
    Reader_14243b430* reader;       // 0x10
    void* f18;                      // 0x18
    Source_14243b430* source;       // 0x20
    int count;                      // 0x28
    void* data;                     // 0x30
    void* a;                        // 0x38
    void* b;                        // 0x40
    void* c;                        // 0x48
    int f50;                        // 0x50
    void* cur0;                     // 0x58
    void* cur1;                     // 0x60
    void* cur2;                     // 0x68
    uint8_t f70;                    // 0x70

    void FUN_14243b430(void* p0, Source_14243b430* src, void* p1, Reader_14243b430* rd, void* p3);
};

void Scanner_14243b430::FUN_14243b430(void* p0, Source_14243b430* src, void* p1, Reader_14243b430* rd, void* p3)
{
    f00 = p0;
    f08 = p1;
    reader = rd;
    f18 = p3;
    source = src;
    count = 0;
    data = src->info->data;
    if (data)
    {
        rd->Read(src->info->id, data, &a, &b, &c, 0);
        count = reader->Count(src);
    }
    else
    {
        c = 0;
        b = 0;
        a = 0;
    }
    f50 = 0;
    void* cursor = src->cursor;
    f70 = 0;
    cur2 = cursor;
    cur1 = cursor;
    cur0 = cursor;
}
}   // namespace f4m_14243b430

// @f4 0x14243b500
namespace f4m_14243b500 {
// src: PC_PDB_2019 0x14243b500 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (member, IsEmitting)
        struct RQEmitBuffer
        {
            bool IsEmitting(void* item) const { return item == pItem; }

            void* pItem;
        };

        // src: PDB 1.10.155 (member, GetItem)
        struct RQPrepareBuffer
        {
            void* GetItem() const { return pItem; }

            void* pItem;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
        };

        // src: PDB 1.10.155 (members)
        struct MeshCacheParams
        {
            uint8_t unknown000[0x3c];
            unsigned int MaxVerticesSizeInBatch;
            unsigned int MaxIndicesInBatch;
        };

        // src: PDB 1.10.155 (slots)
        class CacheBase
        {
        public:
            virtual ~CacheBase();
            virtual void UnlockBuffers() = 0;
        };

        // src: PDB 1.10.155 (slots)
        class MeshCacheConfig
        {
        public:
            virtual ~MeshCacheConfig();
            virtual void unknown008();
            virtual const MeshCacheParams& GetParams() const = 0;
        };

        class MeshCache : public CacheBase, public MeshCacheConfig
        {
        };

        // src: PDB 1.10.155 (BatchType, members, CalcMeshSizes, ClearCacheItem, RemoveAndFree)
        class PrimitiveBatch
        {
        public:
            enum BatchType
            {
                DP_Single = 0,
                DP_Batch = 1,
                DP_Instanced = 2
            };

            void CalcMeshSizes(unsigned int* pvertexCount, unsigned int* pindexCount);
            void ClearCacheItem();
            void RemoveAndFree();

            uint8_t unknown000[0x28];
            BatchType Type;
            uint8_t unknown02c[0xc];
            bool LargeMesh;
            uint8_t unknown039[0xf];
            unsigned int MeshCount;
            unsigned int MeshIndex;
        };

        // src: PDB 1.10.155 (base, member)
        class PrimitiveEmitBuffer : public RQEmitBuffer
        {
        public:
            PrimitiveBatch* pDraw;
        };

        // src: PDB 1.10.155 (base, members, attemptMergeBatches, patchEmitDrawStartIfEq)
        class PrimitivePrepareBuffer : public RQPrepareBuffer
        {
        public:
            PrimitiveEmitBuffer* pEmitBuffer;
            uint8_t unknown010[0x8];
            MeshCache* pCache;
            uint8_t unknown020[0x8];
            unsigned int MaximumBatchCount;
            uint8_t unknown02c[0x14];
            const VertexFormat* pBatchVFormat;
            uint8_t unknown048[0x10];
            PrimitiveBatch* pPrepare;
            uint8_t unknown060[0x8];
            PrimitiveBatch* pConvert;
            bool Converting;

        private:
            bool attemptMergeBatches(PrimitiveBatch* pfirst, PrimitiveBatch* psecond, PrimitiveBatch* pother,
                                     PrimitiveBatch* pknown, unsigned int& knownVerticesSize,
                                     unsigned int& knownIndexCount);

            // declared inline by the library
            inline void patchEmitDrawStartIfEq(PrimitiveBatch* oldStart, PrimitiveBatch* newStart);
        };

        void PrimitivePrepareBuffer::patchEmitDrawStartIfEq(PrimitiveBatch* oldStart, PrimitiveBatch* newStart)
        {
            if (pEmitBuffer->IsEmitting(GetItem()))
            {
                if (pEmitBuffer->pDraw == oldStart)
                {
                    pEmitBuffer->pDraw = newStart;
                }
            }
        }

        bool PrimitivePrepareBuffer::attemptMergeBatches(PrimitiveBatch* pfirst, PrimitiveBatch* psecond,
                                                         PrimitiveBatch* pother, PrimitiveBatch* pknown,
                                                         unsigned int& knownVerticesSize, unsigned int& knownIndexCount)
        {
            if (pother->LargeMesh || !pBatchVFormat ||
                ((pother->Type != PrimitiveBatch::DP_Batch) && (pother->Type != PrimitiveBatch::DP_Single)))
            {
                return false;
            }

            const MeshCacheParams& cacheParams = pCache->GetParams();
            unsigned int meshCount = pfirst->MeshCount + psecond->MeshCount;
            if (meshCount > MaximumBatchCount)
            {
                return false;
            }

            // room for the other batch's meshes
            unsigned int otherVertexCount, otherIndexCount;
            pother->CalcMeshSizes(&otherVertexCount, &otherIndexCount);

            if (((knownVerticesSize + otherVertexCount * pBatchVFormat->Size) > cacheParams.MaxVerticesSizeInBatch) ||
                ((knownIndexCount + otherIndexCount) > cacheParams.MaxIndicesInBatch))
            {
                return false;
            }

            // the known batch takes over both; the first batch has the smaller mesh index
            pknown->MeshCount = meshCount;
            pknown->MeshIndex = pfirst->MeshIndex;
            pknown->Type = PrimitiveBatch::DP_Batch;
            pknown->ClearCacheItem();

            pother->RemoveAndFree();

            patchEmitDrawStartIfEq(pfirst, pknown);
            if (pPrepare == pfirst)
            {
                pPrepare = pknown;
            }
            pConvert = pknown;

            knownVerticesSize += otherVertexCount * pBatchVFormat->Size;
            knownIndexCount += otherIndexCount;

            // the conversion has to run again, the first mesh index changed
            Converting = false;
            return false;
        }
    }
}
}   // namespace f4m_14243b500

// @f4 0x14243b640
namespace f4m_14243b640 {
extern "C" void FUN_14232f740(void* self);

struct Inner_14243b640 {
    uint8_t unk00[0x48];
    uint32_t unk48;
    uint8_t unk4c[0x0c];
    uint32_t unk58;
};

struct Mid_14243b640 {
    uint8_t unk00[0x40];
    Inner_14243b640* unk40;
    uint32_t unk48;
};

struct Outer_14243b640 {
    uint8_t unk00[0x68];
    Mid_14243b640* unk68;
    uint8_t unk70;
};

extern "C" bool FUN_14243b640(Outer_14243b640* self)
{
    Inner_14243b640* inner = self->unk68->unk40;
    if (inner->unk58 < inner->unk48) {
        FUN_14232f740(inner);
    }
    if (self->unk68->unk48 == 0) {
        return false;
    }
    self->unk70 = 1;
    return true;
}
}   // namespace f4m_14243b640

// @f4 0x14243b680
namespace f4m_14243b680 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_PrimitiveProcessor.cpp, PrimitivePrepareBuffer::batchConvertStep
// src: PC_PDB_2019 0x14243b680

namespace Scaleform { namespace Render {

class VertexFormat { public: unsigned Size; };
class Mesh
{
public:
    char pad[0x44];
    unsigned VertexCount;
    unsigned IndexCount;
    char pad2[0xe0 - 0x4c];
    bool LargeMesh;
};

struct MeshCacheParams
{
    char pad[0x34];
    unsigned InstancingThreshold;
    unsigned pad38;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;
};

class MCBase1 { public: virtual void b1_0(); };
class MCBase2 { public: virtual void b2_0(); virtual void b2_1(); virtual const MeshCacheParams& GetParams() const; };

class MeshCache : public MCBase1
{
public:
    struct MeshResult
    {
        enum ResultType
        {
            Success_Staging          = 0x0,
            Success_LargeMesh        = 0x1,
            Fail_Staging_NoBuffer    = 0x2,
            Fail_LargeMesh_NeedCache = 0x3,
            Fail_LargeMesh_TooBig    = 0x5,
            Fail_LargeMesh_ThisFrame = 0x7,
            Fail_General             = 0x6
        };
        MeshResult(ResultType val) : Value(val) { }
        MeshResult(const MeshResult& arg) : Value(arg.Value) { }
        bool operator == (const MeshResult& other) { return Value == other.Value; }
        bool operator != (const MeshResult& other) { return Value != other.Value; }
        bool operator == (ResultType val)          { return Value == val; }
        bool operator != (ResultType val)          { return Value != val; }
        bool Succeded() const       { return Value <= Success_LargeMesh; }
        ResultType Value;
    };
    MCBase2 Sub;
    MeshResult FUN_14243d470(Mesh* mesh, const VertexFormat* sourceFormat,
                             const VertexFormat* singleFormat, const VertexFormat* batchFormat,
                             bool waitForCache);
};

class Primitive;

class PrimitiveBatch
{
public:
    enum BatchType { DP_Single, DP_Batch, DP_Instanced, DP_Virtual, DP_Failed, DP_None };
    PrimitiveBatch* pPrev;
    PrimitiveBatch* pNext;
    char MeshNode[0x28 - 0x10];
    BatchType Type;
    unsigned pad2c;
    const VertexFormat* pFormat;
    bool LargeMesh;
    Primitive* pPrimitive;
    unsigned MeshCount;
    unsigned MeshIndex;

    static PrimitiveBatch* FUN_14232c3d0(Primitive* p, BatchType type, unsigned meshIndex, unsigned meshCount);
    void FUN_14232e0e0();
    PrimitiveBatch* GetNext() { return pNext; }
    PrimitiveBatch* GetPrev() { return pPrev; }
    void InsertNodeBefore(PrimitiveBatch* p)
    {
        p->pNext = pNext->pPrev;
        p->pPrev = pPrev;
        pPrev->pNext = p;
        pPrev = p;
    }
};

struct MeshEntry { void* M; Mesh* pMesh; };

class Primitive
{
public:
    char pad[0x28];
    PrimitiveBatch* RootPrev; PrimitiveBatch* RootNext;
    char pad2[0x40 - 0x38];
    MeshEntry* Meshes;
};

class PrimitiveEmitBuffer
{
public:
    void* pItem;
    PrimitiveBatch* pDraw;
};

class PrimitivePrepareBuffer
{
public:
    void batchConvertStep();
    bool FUN_14243b500(PrimitiveBatch* pfirst, PrimitiveBatch* psecond,
                       PrimitiveBatch* pother, PrimitiveBatch* pknown,
                       unsigned& knownVerticesSize, unsigned& knownIndexCount);
    void patchEmitDrawStartIfEq(PrimitiveBatch* check, PrimitiveBatch* drawStart)
    {
        if (pItem == pEmitBuffer->pItem)
        {
            if (pEmitBuffer->pDraw == check)
                pEmitBuffer->pDraw = drawStart;
        }
    }

    void*                pItem;
    PrimitiveEmitBuffer* pEmitBuffer;
    void*                pHal;
    MeshCache*           pCache;
    Primitive*           pPrimitive;
    unsigned             MaximumBatchCount;
    const VertexFormat*  pSourceVFormat;
    const VertexFormat*  pSingleVFormat;
    const VertexFormat*  pBatchVFormat;
    const VertexFormat*  pInstancedVFormat;
    int                  State;
    PrimitiveBatch*      pPrepare;
    PrimitiveBatch*      pPrepareTail;
    PrimitiveBatch*      pConvert;
    bool                 Converting;
};

void PrimitivePrepareBuffer::batchConvertStep()
{
    MeshCache* __restrict cache = pCache;
    unsigned vertSum = 0;
    unsigned totalVerticesSize = 0;
    unsigned indexSum = 0;
    unsigned totalIndexCount = 0;
    Mesh*                     pprevMesh         = 0;
    unsigned                  tailRepeatCount   = 0;
    bool                      largeTailMesh     = false;
    bool                      meshTooBigFail    = false;
    PrimitiveBatch::BatchType tailMeshType      = PrimitiveBatch::DP_Batch;
    const MeshCacheParams&    params = cache->Sub.GetParams();

    unsigned                  instancingThreshold = params.InstancingThreshold;
    unsigned                  batchVertexSize = pBatchVFormat ? pBatchVFormat->Size : 0;
    bool                      instancingSupported = pInstancedVFormat ? true : false;

    Primitive* primitive = pConvert->pPrimitive;
    MeshEntry* convertMeshes = &primitive->Meshes[pConvert->MeshIndex];

    unsigned meshIndex;
    unsigned originalConvertMeshCount = pConvert->MeshCount;

    for (meshIndex = 0; meshIndex < originalConvertMeshCount; meshIndex++)
    {
        Mesh *pmesh = convertMeshes[meshIndex].pMesh;

        if (pmesh != pprevMesh)
        {
            if (instancingSupported && (tailRepeatCount >= instancingThreshold))
                break;
            tailRepeatCount = 1;
        }
        else
        {
            if (instancingSupported)
            {
                if (tailRepeatCount == MaximumBatchCount)
                    break;
                tailRepeatCount++;
                if (tailRepeatCount >= MaximumBatchCount)
                {
                    meshIndex++;
                    break;
                }
            }
            else
            {
                tailRepeatCount++;
            }
        }

        if (!pmesh->IndexCount)
        {
            MeshCache::MeshResult mr =
                pCache->FUN_14243d470(pmesh, pSourceVFormat,
                                      pSingleVFormat, pBatchVFormat, false);
            if (!mr.Succeded() && (mr != MeshCache::MeshResult::Fail_LargeMesh_NeedCache))
            {
                if (mr == MeshCache::MeshResult::Fail_LargeMesh_TooBig)
                    meshTooBigFail = true;
                if (mr != MeshCache::MeshResult::Fail_LargeMesh_ThisFrame)
                {
                    tailMeshType = PrimitiveBatch::DP_Failed;
                }
            }
        }

        if ((pmesh->LargeMesh) || (tailMeshType == PrimitiveBatch::DP_Failed) || !pBatchVFormat)
        {
            instancingThreshold = 1;
            largeTailMesh       = true;
            meshIndex++;
            break;
        }

        if (((indexSum + pmesh->IndexCount) > params.MaxIndicesInBatch) ||
            ((vertSum + pmesh->VertexCount * batchVertexSize) > params.MaxVerticesSizeInBatch) ||
            (meshIndex >= MaximumBatchCount))
        {
            if (pmesh == pprevMesh)
                tailRepeatCount--;
            break;
        }

        indexSum += pmesh->IndexCount;
        vertSum  += pmesh->VertexCount * batchVertexSize;
        totalIndexCount   = indexSum;
        totalVerticesSize = vertSum;
        pprevMesh = pmesh;
    }

    Mesh *   pmesh           = convertMeshes[meshIndex-1].pMesh;
    unsigned repeatMeshIndex = meshIndex;

    if (instancingSupported)
    {
        while((repeatMeshIndex < pConvert->MeshCount) &&
            (convertMeshes[repeatMeshIndex].pMesh == pmesh) &&
            (tailRepeatCount < MaximumBatchCount))
        {
            tailRepeatCount++;
            repeatMeshIndex++;
        }
    }
    else
    {
        if (tailRepeatCount > 1)
            tailRepeatCount = 0;
    }

    if ((tailRepeatCount >= instancingThreshold) ||
        ((repeatMeshIndex == tailRepeatCount) && (tailRepeatCount != 1)) )
    {
        meshIndex = repeatMeshIndex;
    }
    else
    {
        tailRepeatCount = 0;
    }

    unsigned frontMeshCount = meshIndex - tailRepeatCount;

    if (frontMeshCount)
    {
        PrimitiveBatch* presult;

        if ((meshIndex == pConvert->MeshCount) && !tailRepeatCount)
        {
            pConvert->Type = PrimitiveBatch::DP_Batch;

            if (pPrepareTail != pConvert)
            {
                PrimitiveBatch* pprev = pConvert->GetPrev();
                FUN_14243b500(pprev, pConvert,
                              pprev, pConvert, totalVerticesSize, totalIndexCount);
            }

            if (pConvert->GetNext() != reinterpret_cast<PrimitiveBatch*>(&pPrimitive->RootPrev))
                FUN_14243b500(pConvert, pConvert->GetNext(),
                              pConvert->GetNext(), pConvert,
                              totalVerticesSize, totalIndexCount);

            presult = pConvert;
        }
        else
        {
            PrimitiveBatch* pnewChunk =
                PrimitiveBatch::FUN_14232c3d0(pConvert->pPrimitive, PrimitiveBatch::DP_Batch,
                                              pConvert->MeshIndex, frontMeshCount);
            presult = pnewChunk;

            pConvert->InsertNodeBefore(pnewChunk);
            pConvert->MeshIndex += frontMeshCount;
            pConvert->MeshCount -= frontMeshCount;

            patchEmitDrawStartIfEq(pConvert, pnewChunk);
            if (pPrepare == pConvert)
                pPrepare = pnewChunk;
        }

        if (presult->MeshCount == 1)
        {
            presult->Type    = PrimitiveBatch::DP_Single;
            presult->pFormat = pSingleVFormat;
        }
        else
        {
            presult->pFormat = pBatchVFormat;
        }

        pPrepareTail = pConvert;
    }

    if (tailRepeatCount)
    {
        if ((tailRepeatCount > 1) && (tailMeshType != PrimitiveBatch::DP_Failed))
            tailMeshType = PrimitiveBatch::DP_Instanced;
        else if (!meshTooBigFail)
            tailMeshType = PrimitiveBatch::DP_Single;

        PrimitiveBatch* pnewChunk =
            PrimitiveBatch::FUN_14232c3d0(pConvert->pPrimitive, tailMeshType,
                                          pConvert->MeshIndex, tailRepeatCount);
        pnewChunk->LargeMesh = largeTailMesh;

        if (tailMeshType == PrimitiveBatch::DP_Instanced)
            pnewChunk->pFormat = pInstancedVFormat;
        else if ((tailMeshType == PrimitiveBatch::DP_Single) ||
                 (tailMeshType == PrimitiveBatch::DP_Failed))
            pnewChunk->pFormat = pSingleVFormat;

        pConvert->InsertNodeBefore(pnewChunk);
        pConvert->MeshIndex += tailRepeatCount;
        pConvert->MeshCount -= tailRepeatCount;

        patchEmitDrawStartIfEq(pConvert, pnewChunk);
        if (pPrepare == pConvert)
            pPrepare = pnewChunk;

        if (pConvert->MeshCount == 0)
        {
            pConvert->FUN_14232e0e0();
            pConvert = pnewChunk;
        }
        pPrepareTail = pnewChunk;
    }

    if (meshIndex >= originalConvertMeshCount)
        Converting = false;
}

}}
}   // namespace f4m_14243b680

// @f4 0x14243bb10
namespace f4m_14243bb10 {
struct Arg3;
struct Object;
struct Arg2;
struct Type3_28;
class Arg4;

struct Arg3
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	char pad00[0x28];
	Type3_28* p28;
	unsigned __int64 u30;
	char pad38[0x10];
	unsigned int u48;
	char pad4c[0xc];
	unsigned int u58;
};

struct Arg2
{
	unsigned __int64 u0;
	char pad08[0x50];
	unsigned __int64 u58;
};

struct Type3_28
{
	char pad00[0x8];
	unsigned __int64 u8;
};

class Arg4
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34(Object*, unsigned __int64, unsigned __int64);
};

void FUN_14232f740();

void FUN_14243bb10(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3, Arg4* apArg4)
{
	unsigned __int64 v1;
	if (auiArg1 != apArg3->u0)
	{
	unsigned __int64 v0 = apThis->u30;
	apArg3->u0 = auiArg1;
	apArg3->u8 = v0;
	v1 = v0;
	}
	else
	{
	v1 = apArg3->u8;
	}
	unsigned __int64 v3;
	if (auiArg1 != apArg2->u0)
	{
	v3 = apThis->p28->u8;
	}
	else
	{
	unsigned __int64 v2 = apArg2->u58;
	apArg3->u8 = v2;
	v3 = v2;
	}
	if (apThis->u58 < apThis->u48)
	{
	FUN_14232f740();
	}
	apArg4->V34(apThis, v1, v3);
}
}   // namespace f4m_14243bb10

// @f4 0x14243bbc0
namespace f4m_14243bbc0 {
void FUN_14243b430(uint64_t* out, uint64_t a2, void* a1, uint64_t a4, uint64_t a5, uint64_t a6);
int FUN_14243b1c0(uint64_t* node, bool flag);

int FUN_14243bbc0(void* a1, uint64_t a2, uint64_t* a3, uint64_t a4, uint64_t a5, uint64_t a6, bool a7)
{
    if (a2 != *a3) {
        FUN_14243b430(a3, a2, a1, a4, a5, a6);
    }
    return FUN_14243b1c0(a3, a7);
}
}   // namespace f4m_14243bbc0

// @f4 0x14243bc70
namespace f4m_14243bc70 {
struct Object_14243bc70
{
    char pad00[0x30];
    uint32_t hash;      // 0x30
};

struct Entry_14243bc70
{
    Entry_14243bc70(const Entry_14243bc70& e) : nextInChain(e.nextInChain), hashValue(e.hashValue), value(e.value) {}

    bool IsEmpty() const { return nextInChain == -2; }
    bool IsEndOfChain() const { return nextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return hashValue; }
    void Clear() { nextInChain = -2; }

    int64_t nextInChain;            // 0x00: -2 empty, -1 end of chain
    uint64_t hashValue;             // 0x08
    Object_14243bc70* value;        // 0x10
};

struct TableType_14243bc70
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    Entry_14243bc70 entries[1];     // 0x10
};

// Scaleform HashSetBase::RemoveAlt over a pointer set hashed by the object's stored hash.
struct HashSet_14243bc70
{
    Entry_14243bc70& E(uint64_t index) { return pTable->entries[index]; }

    void FUN_14243bc70(Object_14243bc70* const& key);

    TableType_14243bc70* pTable;
};

void HashSet_14243bc70::FUN_14243bc70(Object_14243bc70* const& key)
{
    if (pTable == 0)
        return;

    uint64_t hashValue = key->hash;
    int64_t index = hashValue & pTable->sizeMask;

    Entry_14243bc70* e = &E(index);

    if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != (uint64_t)index)
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while (e->GetCachedHash(pTable->sizeMask) != (uint64_t)naturalIndex || !(e->value == key))
    {
        prevIndex = index;
        index = e->nextInChain;
        if (index == -1)
            return;
        e = &E(index);
    }

    if (naturalIndex == index)
    {
        if (!e->IsEndOfChain())
        {
            Entry_14243bc70* enext = &E(e->nextInChain);
            e->Clear();
            new (e) Entry_14243bc70(*enext);
            e = enext;
        }
    }
    else
    {
        E(prevIndex).nextInChain = e->nextInChain;
    }

    e->Clear();
    pTable->entryCount--;
}
}   // namespace f4m_14243bc70

// @f4 0x14243bd40
namespace f4m_14243bd40 {
// src: PC_PDB_2019 0x14243bd40

extern void FUN_14243e2d0(void* self, void* out, unsigned long long newCap);

struct Bucket_14243bd40 {
    unsigned long long next;
    unsigned long long key;
    unsigned long long val;
};

struct Table_14243bd40 {
    unsigned long long count;
    unsigned long long mask;
    Bucket_14243bd40 buckets[1];
};

struct Hash_14243bd40 {
    Table_14243bd40* tab;
};

void fn_14243bd40(Hash_14243bd40* self, void* out, unsigned long long* val, unsigned long long hash) {
    Table_14243bd40* t = self->tab;
    if (!t) {
        FUN_14243e2d0(self, out, 8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        FUN_14243e2d0(self, out, t->mask * 2 + 2);
    }
    t = self->tab;
    hash &= t->mask;
    self->tab->count++;
    t = self->tab;
    Bucket_14243bd40* b = &t->buckets[hash];
    unsigned long long next = b->next;
    unsigned long long v;
    if (next == (unsigned long long)-2) {
        b->next = (unsigned long long)-1;
        v = *val;
    } else {
        unsigned long long mask = t->mask;
        unsigned long long idx = hash;
        do {
            idx = (idx + 1) & mask;
        } while (t->buckets[idx].next != (unsigned long long)-2);
        Bucket_14243bd40* freeB = &t->buckets[idx];
        if (b->key == hash) {
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            v = *val;
            b->next = idx;
        } else {
            unsigned long long prev = b->key;
            Bucket_14243bd40* p = &t->buckets[prev];
            while (p->next != hash) {
                prev = p->next;
                p = &t->buckets[prev];
            }
            if (freeB) {
                freeB->next = next;
                freeB->key = b->key;
                freeB->val = b->val;
            }
            p->next = idx;
            v = *val;
            b->next = (unsigned long long)-1;
        }
    }
    b->key = hash;
    b->val = v;
}
}   // namespace f4m_14243bd40

// @f4 0x14243bf90
namespace f4m_14243bf90 {
// src: PC_PDB_2019 0x14243bf90
extern void* DAT_142f1b330[]; // MeshCache vtable (CacheBase part)
extern void* DAT_142f1b3a8[]; // MeshCache vtable (MeshCacheConfig part)

namespace Scaleform {
class MemoryHeap;
namespace Render {

class RQCacheInterface;

struct MeshCacheParams
{
    MeshCacheParams(const MeshCacheParams& p)
        : MemReserve(p.MemReserve), MemLimit(p.MemLimit), MemGranularity(p.MemGranularity), LRUTailSize(p.LRUTailSize),
          StagingBufferSize(p.StagingBufferSize), VBLockEvictSizeLimit(p.VBLockEvictSizeLimit), MaxBatchInstances(p.MaxBatchInstances),
          InstancingThreshold(p.InstancingThreshold), NoBatchVerticesSizeThreshold(p.NoBatchVerticesSizeThreshold),
          MaxVerticesSizeInBatch(p.MaxVerticesSizeInBatch), MaxIndicesInBatch(p.MaxIndicesInBatch) {}
    unsigned __int64 MemReserve;
    unsigned __int64 MemLimit;
    unsigned __int64 MemGranularity;
    unsigned __int64 LRUTailSize;
    unsigned __int64 StagingBufferSize;
    unsigned __int64 VBLockEvictSizeLimit;
    unsigned int MaxBatchInstances;
    unsigned int InstancingThreshold;
    unsigned int NoBatchVerticesSizeThreshold;
    unsigned int MaxVerticesSizeInBatch;
    unsigned int MaxIndicesInBatch;
};

struct ListNodeBase
{
    void* pPrev;
    void* pNext;
};

struct NodeOwner
{
    void* pOwner;
};

struct MeshStagingNode : NodeOwner, ListNodeBase {};

struct StagingList
{
    StagingList()
    {
        pFirst = static_cast<MeshStagingNode*>((ListNodeBase*)this);
        pLast = pFirst;
    }
    MeshStagingNode* pFirst;
    MeshStagingNode* pLast;
};

struct MeshStagingBuffer
{
    MeshStagingBuffer() : pBuffer(0), BufferSize(0), AllocSize(0), Position(0) {}
    void* pBuffer;
    unsigned __int64 BufferSize;
    unsigned __int64 AllocSize;
    unsigned __int64 Position;
    StagingList Nodes;          // +0x20
};

struct HashSetLH_14243bf90
{
    HashSetLH_14243bf90() : pTable(0) {}
    void* pTable;
};

struct CacheBaseOverlay
{
    CacheBaseOverlay(MemoryHeap* pheap)
    {
        pHeap = pheap;
        pCacheBaseVTable = DAT_142f1b330;
        pRQCaches = 0;
        pMeshCacheConfigVTable = DAT_142f1b3a8;
    }
    void** pCacheBaseVTable;          // +0x00
    void** pMeshCacheConfigVTable;    // +0x08
    MemoryHeap* pHeap;                // +0x10
    RQCacheInterface* pRQCaches;      // +0x18
};

class MeshCache : public CacheBaseOverlay
{
public:
    MeshCache(MemoryHeap* pheap, const MeshCacheParams& params);
    MeshCacheParams Params;           // +0x20
    MeshStagingBuffer StagingBuffer;  // +0x68
    HashSetLH_14243bf90 CacheItems;   // +0x98
};

MeshCache::MeshCache(MemoryHeap* pheap, const MeshCacheParams& params)
    : CacheBaseOverlay(pheap), Params(params)
{
}

} }
}   // namespace f4m_14243bf90
