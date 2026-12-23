// src/f4staging/f4blk_142330000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142339150
namespace f4m_142339150 {
struct Buffer_142339150
{
    void* pad00;
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void FUN_142338f10(void* arg, uint64_t newCapacity);
    void FUN_142339150(void* arg, uint64_t newSize);
};

void Buffer_142339150::FUN_142339150(void* arg, uint64_t newSize)
{
    if (newSize < size)
    {
        if (newSize >= (capacity >> 1))
        {
            size = newSize;
            return;
        }
        FUN_142338f10(arg, newSize);
    }
    else
    {
        if (newSize <= capacity)
        {
            size = newSize;
            return;
        }
        FUN_142338f10(arg, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142339150

// @f4 0x1423391f0
namespace f4m_1423391f0 {
// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_MeshCache.cpp:122 (MeshCache::SetParams), :34 (calcVBGranularity),
//      :38 (calcIBGranularity), :178 (adjustMeshCacheParams); Src/Render/Render_MeshCacheConfig.h:31 (MeshCacheParams),
//      Src/Render/Render_MeshCache.h:327,421; Src/Render/D3D1x/D3D1x_MeshCache.h:152,367; Src/Kernel/SF_Alg.h:37-44
// src: PC_PDB_2019 0x1423391f0

namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef unsigned short   UInt16;

class MemoryHeap;

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}

namespace Render {

enum { SF_RENDER_MAX_BATCHES = 24 };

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

    MeshCacheParams(const MeshCacheParams& src)
      : MemReserve(src.MemReserve),
        MemLimit(src.MemLimit),
        MemGranularity(src.MemGranularity),
        LRUTailSize(src.LRUTailSize),
        StagingBufferSize(src.StagingBufferSize),
        VBLockEvictSizeLimit(src.VBLockEvictSizeLimit),
        MaxBatchInstances(src.MaxBatchInstances),
        InstancingThreshold(src.InstancingThreshold),
        NoBatchVerticesSizeThreshold(src.NoBatchVerticesSizeThreshold),
        MaxVerticesSizeInBatch(src.MaxVerticesSizeInBatch),
        MaxIndicesInBatch(src.MaxIndicesInBatch)
    { }
};

class MeshCacheConfig
{
public:
    virtual ~MeshCacheConfig() {}
    virtual bool    SetParams(const MeshCacheParams& params) = 0;
};

class CacheBase
{
public:
    virtual ~CacheBase();
};

class MeshStagingBuffer
{
    unsigned char* pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    void*   MeshListRoot[2];    // List<MeshStagingNode> MeshList
public:
    bool    Initialize(MemoryHeap* pheap, UPInt size);
};

class MeshBuffer
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk,
        AT_Direct
    };
};

class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    MemoryHeap*         pHeap;
    void*               pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    void*               BatchCacheItemHash;     // HashSetLH<MeshCacheItem*,...>: one pointer
};

namespace D3D1x {

class ShaderManager
{
public:
    bool HasInstancingSupport() const;
};

inline UPInt calcVBGranularity(UPInt granularity)
{
    return (((granularity >> 4) * 5) / 9) << 4;
}
inline UPInt calcIBGranularity(UPInt granularity, UPInt vbGranularity)
{
    return (((granularity >> 4) - (vbGranularity >> 4)) << 4);
}

class MeshBufferSet
{
public:
    char    BuffersAndAllocator[0x30];  // ArrayLH<MeshBuffer*> Buffers; AllocAddr Allocator
    UPInt   Granularity;
    UPInt   TotalSize;

    virtual ~MeshBufferSet();

    inline void         SetGranularity(UPInt granularity)
    { Granularity = granularity; }
    inline UPInt        GetGranularity() const  { return Granularity; }
};

class MeshCache : public Render::MeshCache
{
    void*               pDevice;            // Ptr<ID3D11Device>
    void*               pDeviceContext;     // Ptr<ID3D11DeviceContext>
    ShaderManager*      pShaderManager;
    char                CacheList[0x98];    // MeshCacheListSet
    MeshBufferSet       VertexBuffers;
    MeshBufferSet       IndexBuffers;

    bool            allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena = 0);
    void            destroyBuffers(MeshBuffer::AllocType at = MeshBuffer::AT_None);
    void            adjustMeshCacheParams(MeshCacheParams* p);

public:
    virtual bool    SetParams(const MeshCacheParams& params);
};

// Inlined into SetParams in the game (no call in the listing).
inline void MeshCache::adjustMeshCacheParams(MeshCacheParams* p)
{
    p->MaxBatchInstances    = Alg::Clamp<unsigned>(p->MaxBatchInstances, 1, SF_RENDER_MAX_BATCHES);
    p->VBLockEvictSizeLimit = Alg::Clamp<UPInt>(p->VBLockEvictSizeLimit, 0, p->VBLockEvictSizeLimit = 1024 * 256);

    UPInt maxStagingItemSize = p->MaxVerticesSizeInBatch +
                               sizeof(UInt16) * p->MaxIndicesInBatch;
    if (maxStagingItemSize * 2 > p->StagingBufferSize)
        p->StagingBufferSize = maxStagingItemSize * 2;

    if (!pShaderManager->HasInstancingSupport())
        p->InstancingThreshold = 0;
}

bool MeshCache::SetParams(const MeshCacheParams& argParams)
{
    MeshCacheParams params(argParams);
    adjustMeshCacheParams(&params);

    if (pDevice)
    {
        // Q14: the game's build has no CacheList.EvictAll() call here (the listing goes straight to the
        // StagingBufferSize test); 4.3.28 has one.

        if (Params.StagingBufferSize != params.StagingBufferSize)
        {
            if (!StagingBuffer.Initialize(pHeap, params.StagingBufferSize))
            {
                if (!StagingBuffer.Initialize(pHeap, Params.StagingBufferSize))
                {
                    // SF_DEBUG_ERROR: empty in the shipping build
                }
                return false;
            }
        }

        if ((Params.MemReserve != params.MemReserve) ||
            (Params.MemGranularity != params.MemGranularity))
        {
            destroyBuffers();

            if (params.MemReserve &&
                !allocCacheBuffers(params.MemReserve, MeshBuffer::AT_Reserve))
            {
                if (Params.MemReserve &&
                    !allocCacheBuffers(Params.MemReserve, MeshBuffer::AT_Reserve))
                {
                    // SF_DEBUG_ERROR: empty in the shipping build
                }
                return false;
            }

            VertexBuffers.SetGranularity(calcVBGranularity(params.MemGranularity));
            IndexBuffers.SetGranularity(calcIBGranularity(params.MemGranularity,
                                        VertexBuffers.GetGranularity()));
        }
    }
    Params = params;
    return true;
}

}}}
}   // namespace f4m_1423391f0

// @f4 0x1423393d0
namespace f4m_1423393d0 {
struct Object
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
    uint8_t unknown030[0x10];
    uint64_t unknown040;
};

struct Target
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078(uint64_t value, int mode);
};

void FUN_1423393d0(Object* object, Target* target)
{
    target->unknown078(object->unknown040, 0);
    object->unknown028 = 0;
}
}   // namespace f4m_1423393d0

// @f4 0x142339400
namespace f4m_142339400 {
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual void U20();
  virtual void U28();
  virtual void U30();
  virtual void U38();
  virtual void U40();
  virtual void U48();
  virtual void U50();
  virtual void U58();
  virtual void U60();
  virtual void U68();
  virtual void U70();
  virtual void Slot78(void *value, int zero);
};

void FUN_142339400(void *holder, VirtualObject *object) {
  void *value = *reinterpret_cast<void **>(static_cast<char *>(holder) + 0x40);
  object->Slot78(value, 0);
  *reinterpret_cast<void **>(static_cast<char *>(holder) + 0x28) = nullptr;
}
}   // namespace f4m_142339400

// @f4 0x142339430
namespace f4m_142339430 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);

void FUN_142339430(int64_t *argument1,uint64_t argument2)



{

  int64_t *value1;

  

  value1 = (int64_t *)*argument1;

  if (value1 != (int64_t *)0x0) {

    do {

      (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x18)))((uint64_t)(value1), (uint64_t)(argument2));

      value1 = (int64_t *)value1[7];

    } while (value1 != (int64_t *)0x0);

    *argument1 = 0;

    return;

  }

  *argument1 = 0;

  return;

}
}   // namespace f4m_142339430

// @f4 0x142339490
namespace f4m_142339490 {
struct ID3D11DeviceContext;

namespace Scaleform { namespace Render {

struct RenderQueueCaches_142339490
{
    char pad00[0x10];
    unsigned CacheLocked;           // 0x10

    void ClearCacheLocked() { CacheLocked &= ~1u; }
};

struct MeshBuffer_142339490
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Unlock(ID3D11DeviceContext* context);
    char pad08[0x30];
    MeshBuffer_142339490* pNextLock; // 0x38
};

struct LockList_142339490
{
    MeshBuffer_142339490* pFirst;

    void UnlockAll(ID3D11DeviceContext* context)
    {
        MeshBuffer_142339490* p = pFirst;
        while (p)
        {
            p->Unlock(context);
            p = p->pNextLock;
        }
        pFirst = 0;
    }
};

namespace D3D1x {

class MeshCache
{
public:
    char pad08[0x10];
    RenderQueueCaches_142339490* pRQCaches;     // 0x18
    char pad20[0x88];
    ID3D11DeviceContext* pDeviceContext;        // 0xa8
    char padb0[0x130];
    bool Locked;                                // 0x1e0
    char pad1e1[0x0f];
    LockList_142339490 LockedBuffers;           // 0x1f0

    virtual void UnlockBuffers();
};

// src: PC_PDB_2019 0x142339490
void MeshCache::UnlockBuffers()
{
    LockedBuffers.UnlockAll(pDeviceContext);
    Locked = false;
    if (pRQCaches)
        pRQCaches->ClearCacheLocked();
}

} } }
}   // namespace f4m_142339490

// @f4 0x142339510
namespace f4m_142339510 {
// Normalises a parameter block before use: fixed block size 0x40000 (+0x28), count clamped to 1..24 (+0x30), the
// buffer size (+0x20) raised to at least 2 * (first + 2 * second) (+0x3c, +0x40), and the option at +0x34 cleared
// when the device (+0xb0) doesn't support it (FUN_14233b970). Real names unknown.

struct Device142339510;
bool FUN_14233b970(Device142339510* device);

struct Params142339510
{
    char unk00[0x20];
    uint64_t bufferSize;   // 20
    uint64_t blockSize;    // 28
    uint32_t count;        // 30
    uint32_t option;       // 34
    char unk38[0x3c - 0x38];
    uint32_t first;        // 3c
    uint32_t second;       // 40
};

struct Owner142339510
{
    void Normalise(Params142339510* params);

    char unk00[0xb0];
    Device142339510* device;   // b0
};

void Owner142339510::Normalise(Params142339510* params)
{
    params->blockSize = 0x40000;
    uint32_t count = params->count < 24 ? params->count : 24;
    params->count = count < 1 ? 1 : count;
    uint64_t needed = ((uint64_t)params->first + (uint64_t)params->second * 2) * 2;
    if (needed > params->bufferSize)
        params->bufferSize = needed;
    if (!FUN_14233b970(device))
        params->option = 0;
}
}   // namespace f4m_142339510

// @f4 0x1423395f0
namespace f4m_1423395f0 {
// Allocating mesh buffer space: when the buffer set is full, the cache frees pending items, evicts least recently
// used ones, grows by a new chunk while under its memory limit, evicts finished items of the previous frame and,
// if allowed, waits for the GPU to release items of this frame.

struct ID3D11Device;

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class MemoryHeap;

class AllocAddr
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
};

template <class T, class B = T>
class List
{
public:
    T* GetRoot() const { return (T*)((UByte*)&Root - ((UByte*)&((B*)8)->pPrev - (UByte*)8)); }
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return p == GetRoot(); }
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = GetRoot();
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    struct Node
    {
        T* pPrev;
        T* pNext;
    } Root;
};

namespace Render {

enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};

class FenceImpl
{
public:
    bool IsPending(FenceType waitType) const;
    void WaitFence(FenceType waitType) const;
};

class Fence
{
public:
    bool IsPending(FenceType waitType) const
    {
        if (HasData && Data)
            return Data->IsPending(waitType);
        return false;
    }
    void WaitFence(FenceType waitType) const
    {
        if (HasData && Data)
            Data->WaitFence(waitType);
    }

    FenceImpl* Data;
    short RefCount;
    bool HasData;
};

template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class MeshBase;

class MeshCacheItem
{
public:
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    Ptr<Fence> GPUFence;
};

enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InCreation,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCache;

class MeshCacheListSet
{
public:
    struct ListSlot
    {
        List<MeshCacheItem> Items;
        UPInt Size;
    };

    ListSlot& GetSlot(MeshCacheListType type) { return Slots[type]; }

    bool EvictPendingFree(AllocAddr& a, bool waitForGPU = false);
    bool EvictLRUTillLimit(ListSlot& slot, AllocAddr& a, UPInt size, UPInt limit);

    MeshCache* pCache;
    ListSlot Slots[MCL_ItemCount];
};

bool FUN_14243d220(MeshCacheListSet* listSet, MeshCacheListSet::ListSlot& slot, AllocAddr& a, UPInt size);

class MeshBuffer
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk
    };

    virtual ~MeshBuffer();

    MeshBuffer* pPrev;
    MeshBuffer* pNext;
};

struct MeshCacheParams
{
    UPInt MemReserve;
    UPInt MemLimit;
    UPInt MemGranularity;
    UPInt LRUTailSize;
    UPInt StagingBufferSize;
    UPInt VBLockEvictSizeLimit;
};

class MeshCache
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual UPInt Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0);

    enum
    {
        MinSupportedGranularity = 16 * 1024
    };

    void* unk08;
    MemoryHeap* pHeap;
    void* unk18;
    MeshCacheParams Params;
    unsigned char unk050[0x50];
};

namespace D3D1x {

class MeshBuffer : public Render::MeshBuffer
{
public:
    void* unk18;
    void* unk20;
    void* unk28;
    UPInt Index;
    MeshBuffer* pNextLock;
};

class MeshBufferSet
{
public:
    virtual ~MeshBufferSet();
    virtual MeshBuffer* CreateBuffer(UPInt size, Render::MeshBuffer::AllocType type, unsigned arena, MemoryHeap* pheap,
                                     ID3D11Device* pdevice);

    bool Alloc(UPInt size, MeshBuffer** pbuffer, UPInt* poffset);
    AllocAddr& GetAllocator() { return Allocator; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetTotalSize() const { return TotalSize; }

    void* Buffers[3];
    AllocAddr Allocator;
    UPInt Granularity;
    UPInt TotalSize;
};

class MeshCache : public Render::MeshCache
{
public:
    bool allocBuffer(UPInt* poffset, MeshBuffer** pbuffer, MeshBufferSet& mbs, UPInt size, bool waitForCache);

    ID3D11Device* pDevice;
    void* pDeviceContext;
    void* pShaderManager;
    MeshCacheListSet CacheList;
    MeshBufferSet VertexBuffers;
    MeshBufferSet IndexBuffers;
    bool Locked;
    UPInt VBSizeEvictedInLock;
    void* LockedBuffers;
    List<Render::MeshBuffer> ChunkBuffers;
    List<Render::MeshBuffer> PendingDestructionBuffers;
    void* pMaskEraseBatchVertexBuffer;
};

// src: PC_PDB_2019 0x1423395f0
bool MeshCache::allocBuffer(UPInt* poffset, MeshBuffer** pbuffer, MeshBufferSet& mbs, UPInt size, bool waitForCache)
{
    if (mbs.Alloc(size, pbuffer, poffset))
        return true;

    if (CacheList.EvictPendingFree(mbs.GetAllocator()))
        goto alloc_size_available;

    if ((VertexBuffers.GetTotalSize() + MinSupportedGranularity + IndexBuffers.GetTotalSize()) <= Params.MemLimit)
    {
        if (CacheList.EvictLRUTillLimit(CacheList.GetSlot(MCL_LRUTail), mbs.GetAllocator(), size, Params.LRUTailSize))
            goto alloc_size_available;

        if (size > mbs.GetGranularity())
            return false;
        UPInt allocSize = mbs.GetGranularity();
        UPInt available = Params.MemLimit - VertexBuffers.GetTotalSize() - IndexBuffers.GetTotalSize();
        if (available < allocSize)
            allocSize = available;
        if (size <= allocSize)
        {
            MeshBuffer* pbuff = mbs.CreateBuffer(allocSize, Render::MeshBuffer::AT_Chunk, 0, pHeap, pDevice);
            if (pbuff)
            {
                ChunkBuffers.PushBack(pbuff);
                goto alloc_size_available;
            }
        }
    }

    if (FUN_14243d220(&CacheList, CacheList.GetSlot(MCL_LRUTail), mbs.GetAllocator(), size))
        goto alloc_size_available;

    if (VBSizeEvictedInLock > Params.VBLockEvictSizeLimit)
        return false;

    {
        MeshCacheListSet::ListSlot& prevFrame = CacheList.GetSlot(MCL_PrevFrame);
        MeshCacheItem* pitem = prevFrame.Items.GetFirst();
        while (!prevFrame.Items.IsNull(pitem))
        {
            if (pitem->GPUFence && pitem->GPUFence->IsPending(FenceType_Vertex))
            {
                pitem = pitem->pNext;
                continue;
            }
            if (Evict(pitem, &mbs.GetAllocator()) >= size)
                goto alloc_size_available;
            pitem = prevFrame.Items.GetFirst();
        }
    }

    {
        MeshCacheListSet::ListSlot& thisFrame = CacheList.GetSlot(MCL_ThisFrame);
        MeshCacheItem* pitem = thisFrame.Items.GetFirst();
        while (waitForCache && !thisFrame.Items.IsNull(pitem))
        {
            if (pitem->GPUFence)
                pitem->GPUFence->WaitFence(FenceType_Vertex);
            if (Evict(pitem, &mbs.GetAllocator()) >= size)
                goto alloc_size_available;
            pitem = thisFrame.Items.GetFirst();
        }
    }
    return false;

alloc_size_available:
    return mbs.Alloc(size, pbuffer, poffset) != 0;
}

}
}
}
}   // namespace f4m_1423395f0

// @f4 0x1423398c0
namespace f4m_1423398c0 {
struct ID3D11Device;

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    template <class C>
    class Ptr
    {
    public:
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    namespace Render
    {
        class MeshBuffer
        {
        public:
            enum AllocType
            {
                AT_None,
                AT_Reserve,
                AT_Chunk
            };

            virtual ~MeshBuffer();

            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            void* pPrev;
            void* pNext;
            void* unk18;
            UPInt Size;
            void* unk28;
            UPInt Index;
        };

        namespace D3D1x
        {
            template <class Buffer>
            class MeshBufferSetImpl
            {
            public:
                virtual ~MeshBufferSetImpl();
                virtual Buffer* CreateBuffer(UPInt size, MeshBuffer::AllocType type, unsigned arena, MemoryHeap* pheap, ID3D11Device* pdevice);

                __forceinline void DestroyBuffer(MeshBuffer* pbuffer)
                {
                    Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                    TotalSize -= pbuffer->GetSize();
                    Buffers[pbuffer->GetIndex()] = 0;
                    delete pbuffer;
                }

                ArrayLH<MeshBuffer*> Buffers;
                AllocAddr Allocator;
                UPInt TotalSize;
            };

            class VertexBuffer : public MeshBuffer
            {
            };

            class IndexBuffer : public MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();

                bool allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena);

                void* unk08;
                MemoryHeap* pHeap;
                char pad18[0xa0 - 0x18];
                Ptr<ID3D11Device> pDevice;
                char padA8[0x150 - 0xa8];
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
            };

            // src: PC_PDB_2019 0x1423398c0
            bool MeshCache::allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena)
            {
                UPInt vbSize = ((size >> 4) * 5 / 9) << 4;
                UPInt ibSize = ((size >> 4) - (vbSize >> 4)) << 4;
                VertexBuffer* pvb = VertexBuffers.CreateBuffer(vbSize, type, arena, pHeap, pDevice);
                if (!pvb)
                    return false;
                IndexBuffer* pib = IndexBuffers.CreateBuffer(ibSize, type, arena, pHeap, pDevice);
                if (!pib)
                {
                    VertexBuffers.DestroyBuffer(pvb);
                    return false;
                }
                return true;
            }
        }
    }
}
}   // namespace f4m_1423398c0

// @f4 0x142339b70
namespace f4m_142339b70 {
namespace Scaleform {

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
class List {
public:
    ListNode<T> Root;

    void Clear() {
        Root.pNext = Root.pPrev = static_cast<T*>(&Root);
    }
};

namespace Render {

class MeshBuffer {
public:
    enum AllocType {
        AT_None = 0
    };
};

class MeshCacheListSet {
public:
    void EvictAll();
    uint8_t pad[0x98];
};

namespace D3D1x {

class MeshBuffer : public Scaleform::Render::MeshBuffer, public Scaleform::ListNode<MeshBuffer> {
public:
    virtual ~MeshBuffer();
};

class MeshBufferSet {
public:
    void DestroyBuffers(Scaleform::Render::MeshBuffer::AllocType at);
    uint8_t pad[0x48];
};

class MeshCache {
public:
    uint8_t pad00[0xb8];
    MeshCacheListSet CacheList;          // 0xb8
    MeshBufferSet VertexBuffers;         // 0x150
    MeshBufferSet IndexBuffers;          // 0x198
    uint8_t pad1e0[0x18];
    Scaleform::List<MeshBuffer> ChunkBuffers; // 0x1f8

private:
    void destroyBuffers(Scaleform::Render::MeshBuffer::AllocType at);
};

// src: PC_PDB_2019 0x142339b70
void MeshCache::destroyBuffers(Scaleform::Render::MeshBuffer::AllocType at)
{
    CacheList.EvictAll();
    VertexBuffers.DestroyBuffers(at);
    IndexBuffers.DestroyBuffers(at);
    ChunkBuffers.Clear();
}

}
}
}
}   // namespace f4m_142339b70

// @f4 0x142339be0
namespace f4m_142339be0 {
// src: PC_PDB_2019 0x142339be0 (function name, class names)
// src: PDB 1.10.155 (members, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, RemoveNode)
    template <class Elem>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            // mark the node as unlinked
            pPrev = reinterpret_cast<Elem*>(~unsigned __int64(0));
            pNext = reinterpret_cast<Elem*>(~unsigned __int64(0));
        }

        union { Elem* pPrev; uint8_t unknown000[0x8]; };
        union { Elem* pNext; uint8_t unknown008[0x8]; };
    };

    // src: PDB 1.10.155 (member, constructor, Clear, GetFirst, GetLast, IsEmpty, IsNull, PushFront, PushListToFront)
    template <class Elem, class Link = Elem>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = static_cast<Elem*>(&Root); }

        void Clear() { Root.pNext = Root.pPrev = static_cast<Elem*>(&Root); }

        Elem* GetFirst() { return Root.pNext; }
        Elem* GetLast() { return Root.pPrev; }

        bool IsEmpty() const { return Root.pNext == static_cast<const Elem*>(&Root); }
        bool IsNull(const Elem* item) const { return item == static_cast<const Elem*>(&Root); }

        void PushFront(Elem* item)
        {
            item->pNext = Root.pNext;
            item->pPrev = static_cast<Elem*>(&Root);
            Root.pNext->pPrev = item;
            Root.pNext = item;
        }

        // moves the other list's items, in order, to the front of this one
        void PushListToFront(List<Elem>& other)
        {
            if (!other.IsEmpty())
            {
                Elem* head = other.GetFirst();
                Elem* tail = other.GetLast();
                other.Clear();
                tail->pNext = Root.pNext;
                head->pPrev = static_cast<Elem*>(&Root);
                Root.pNext->pPrev = tail;
                Root.pNext = head;
            }
        }

        ListNode<Elem> Root;
    };

    // src: PDB 1.10.155 (member, conversion, arrow access)
    template <class Elem>
    class Ptr
    {
    public:
        operator Elem*() const { return pObject; }
        Elem* operator->() const { return pObject; }

        Elem* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum values)
        enum FenceType
        {
            FenceType_Vertex = 0,
            FenceType_Fragment = 1
        };

        // src: PDB 1.10.155 (enum values)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (IsPending)
        class FenceImpl
        {
        public:
            bool IsPending(FenceType kind) const;
        };

        // src: PDB 1.10.155 (members, IsPending)
        class Fence
        {
        public:
            bool IsPending(FenceType kind) const { return (HasData && Data) ? Data->IsPending(kind) : false; }

            union { FenceImpl* Data; uint8_t unknown000[0x8]; };
            unsigned short RefCount;
            unsigned char HasData;
        };

        // src: PDB 1.10.155 (base class, virtual destructor, size)
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            virtual ~MeshBuffer();

            uint8_t unknown018[0x18];
        };

        // src: PDB 1.10.155 (base class, members)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            uint8_t unknown010[0x40];
            Ptr<Fence> GPUFence;
        };

        // src: PDB 1.10.155 (members, ListSlot, GetSlot)
        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            ListSlot& GetSlot(MeshCacheListType slot) { return Slots[slot]; }

            void* pCache;
            ListSlot Slots[MCL_ItemCount];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (base class, member)
            class MeshBuffer : public Render::MeshBuffer
            {
            public:
                unsigned __int64 Index;
            };

            // src: PDB 1.10.155 (base class)
            class VertexBuffer : public MeshBuffer
            {
            };

            // src: PDB 1.10.155 (base class)
            class IndexBuffer : public MeshBuffer
            {
            };

            // src: PDB 1.10.155 (base class, members)
            class MeshCacheItem : public Render::MeshCacheItem
            {
            public:
                VertexBuffer* pVertexBuffer;
                IndexBuffer* pIndexBuffer;
            };

            // src: PDB 1.10.155 (members, destroyPendingBuffers)
            class MeshCache
            {
            private:
                void destroyPendingBuffers();

                uint8_t unknown000[0xb8];
                MeshCacheListSet CacheList;
                uint8_t unknown150[0xb8];
                List<Render::MeshBuffer, Render::MeshBuffer> PendingDestructionBuffers;
            };

            void MeshCache::destroyPendingBuffers()
            {
                // Buffers still used by an item whose fence has not passed go back on the list.
                List<Render::MeshBuffer, Render::MeshBuffer> remainingBuffers;
                MeshBuffer* buffer = static_cast<MeshBuffer*>(PendingDestructionBuffers.GetFirst());
                while (!PendingDestructionBuffers.IsNull(buffer))
                {
                    MeshCacheListSet::ListSlot& freeList = CacheList.GetSlot(MCL_PendingFree);
                    MeshCacheItem* item = static_cast<MeshCacheItem*>(freeList.GetFirst());
                    bool stillUsed = false;
                    MeshBuffer* following = static_cast<MeshBuffer*>(buffer->pNext);
                    buffer->RemoveNode();
                    while (!freeList.IsNull(item))
                    {
                        if (item->pVertexBuffer == buffer || item->pIndexBuffer == buffer)
                        {
                            if (item->GPUFence && item->GPUFence->IsPending(FenceType_Vertex))
                            {
                                stillUsed = true;
                                remainingBuffers.PushFront(buffer);
                                break;
                            }
                        }
                        item = static_cast<MeshCacheItem*>(item->pNext);
                    }
                    if (!stillUsed)
                    {
                        delete buffer;
                    }
                    buffer = following;
                }
                PendingDestructionBuffers.PushListToFront(remainingBuffers);
            }
        }
    }
}
}   // namespace f4m_142339be0

// @f4 0x142339d40
namespace f4m_142339d40 {
struct Target_142339d40
{
    char pad00[0x30];
    uint64_t id;                 // 0x30
};

// A node of an intrusive circular list; the list head is the sentinel.
struct Node_142339d40
{
    Node_142339d40* prev;        // 0x00
    Node_142339d40* next;        // 0x08
    char pad10[0x48];
    Target_142339d40* first;     // 0x58
    Target_142339d40* second;    // 0x60
    uint64_t firstOffset;        // 0x68
    uint64_t firstSize;          // 0x70
    uint64_t secondOffset;       // 0x78
    uint64_t secondSize;         // 0x80
};

// 0x18-byte list head.
struct List_142339d40
{
    Node_142339d40* prev;        // 0x00
    Node_142339d40* next;        // 0x08
    void* unk10;                 // 0x10
};

struct Pool_142339d40;
void FUN_14243e950(Pool_142339d40* pool, uint64_t key, uint64_t blocks);

class Owner_142339d40
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void* Unk08(Node_142339d40* node, void* arg2, void* arg3);

    bool FUN_142339d40(List_142339d40* lists, uint64_t listCount, Target_142339d40* target);

    char pad08[0x168];
    char firstPool[0x48];        // 0x170
    char secondPool[0x48];       // 0x1b8
};

// Releases every block of every node that refers to target; returns true when no node had to be released.
bool Owner_142339d40::FUN_142339d40(List_142339d40* lists, uint64_t listCount, Target_142339d40* target)
{
    bool released = false;
    for (uint32_t i = 0; i < listCount; ++i)
    {
        Node_142339d40* head = (Node_142339d40*)&lists[i];
        Node_142339d40* node = head->next;
        while (node != head)
        {
            if (node->first != target && node->second != target)
            {
                node = node->next;
                continue;
            }
            if (!Unk08(node, 0, 0))
            {
                released = true;
                if (node->first == target)
                {
                    FUN_14243e950((Pool_142339d40*)firstPool, (node->first->id << 24) | (node->firstOffset >> 4), (node->firstSize + 15) >> 4);
                    node->first = 0;
                }
                if (node->second == target)
                {
                    FUN_14243e950((Pool_142339d40*)secondPool, (node->second->id << 24) | (node->secondOffset >> 4), (node->secondSize + 15) >> 4);
                    node->second = 0;
                }
            }
            node = head->next;
        }
    }
    return !released;
}
}   // namespace f4m_142339d40
