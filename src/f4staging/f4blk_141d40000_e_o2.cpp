// src/f4staging/f4blk_141d40000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141d4e070
namespace f4m_141d4e070 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4e070
template <>
void TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4e070

// @f4 0x141d4e130
namespace f4m_141d4e130 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4e130
template <>
void TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4e130

// @f4 0x141d4e200
namespace f4m_141d4e200 {
namespace {
struct StoreBlock {
  StoreBlock *left, *right;
  void *tree;
  size_t parentAndColor;
  char sizeIndex[0x30];
  unsigned offset, flagsAndSize;
  unsigned size() const { return flagsAndSize & 0x1fffffff; }
  unsigned allocated() const { return flagsAndSize & 0x80000000; }
  StoreBlock *parent() const {
    return reinterpret_cast<StoreBlock *>(parentAndColor & ~size_t(1));
  }
  template <bool next> static StoreBlock *adjacent(StoreBlock *node) {
    StoreBlock *result = 0;
    if (node) {
      StoreBlock *child = next ? node->right : node->left;
      if (child) {
        result = child;
        while (next ? result->left : result->right)
          result = next ? result->left : result->right;
      } else {
        StoreBlock *parent = node->parent();
        while (parent && !result) {
          if ((next ? parent->left : parent->right) == node)
            result = parent;
          else {
            node = parent;
            parent = parent->parent();
          }
        }
      }
    }
    return result;
  }
};
} // namespace
extern StoreBlock *FUN_141d4bd00(StoreBlock *);
extern void FUN_141d4f790(void *, StoreBlock *);
extern void FUN_141d4f460(StoreBlock *);
extern void FUN_141d4e130(void *, StoreBlock *);
extern StoreBlock *FUN_141d4e930(StoreBlock *);
extern void FUN_141d4ef70(void *, StoreBlock *);
class BSD3DResourceCreator {
  class BufferAllocator {
    class D3DBufferHeap {
      StoreBlock *pSmallBlockA[16];
      unsigned SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
      void *pStoreBlockAllocator;
      StoreBlock *pFreeList, *pActiveList, *pLastBlock;
      void *pBuffer;
      unsigned TotalFree, TotalAllocated;
      StoreBlock *DeallocateBlock(StoreBlock *);
    };
  };
};
// src: PC_PDB_2019 0x141d4e200
StoreBlock *
BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::DeallocateBlock(
    StoreBlock *apStoreBlock) {
  unsigned size = apStoreBlock->size();
  TotalFree += size;
  TotalAllocated -= size;
  unsigned bucket = (size >> 8) - 1;
  if (bucket >= 16 ||
      SmallBlockFreeeCountA[bucket] > SmallBlockMaxFreeCountA[bucket]) {
    StoreBlock *previous = FUN_141d4bd00(apStoreBlock);
    while (previous && !previous->allocated()) {
      FUN_141d4f790(this, previous);
      previous->flagsAndSize += apStoreBlock->size();
      previous->flagsAndSize |= apStoreBlock->flagsAndSize & 0x20000000;
      if (apStoreBlock == pLastBlock)
        pLastBlock = FUN_141d4bd00(apStoreBlock);
      FUN_141d4f460(apStoreBlock);
      FUN_141d4e130(pStoreBlockAllocator, apStoreBlock);
      apStoreBlock = previous;
      previous = StoreBlock::adjacent<false>(apStoreBlock);
    }
    StoreBlock *next = StoreBlock::adjacent<true>(apStoreBlock);
    while (next && !next->allocated()) {
      FUN_141d4f790(this, next);
      apStoreBlock->flagsAndSize += next->size();
      apStoreBlock->flagsAndSize |= next->flagsAndSize & 0x20000000;
      if (next == pLastBlock)
        pLastBlock = StoreBlock::adjacent<false>(next);
      FUN_141d4f460(next);
      FUN_141d4e130(pStoreBlockAllocator, next);
      next = FUN_141d4e930(apStoreBlock);
    }
  }
  apStoreBlock->flagsAndSize &= 0x7fffffff;
  FUN_141d4ef70(this, apStoreBlock);
  return apStoreBlock;
}
}   // namespace f4m_141d4e200

// @f4 0x141d4e470
namespace f4m_141d4e470 {
struct ID3D11Buffer;
namespace BSGraphics {
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        unsigned char resourceFields[0x40];
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}
struct StoreBlock {
    StoreBlock* left;
    StoreBlock* right;
    unsigned char bookkeeping[0x40];
    unsigned int offset;
};
namespace BSD3DResourceCreator {
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            unsigned char storage[0x110];
            StoreBlock* root;
            void* treeState;
            ID3D11Buffer* buffer;
            unsigned char tail[8];
            bool TryFree(BSGraphics::Buffer* __restrict apBuffer);
            StoreBlock* FUN_141d4e200(StoreBlock* block);
            bool TryFreeInHeap(BSGraphics::Buffer* apBuffer) {
                const bool owns = apBuffer->pBuffer == buffer;
                if (owns) {
                    StoreBlock* node = root;
                    const unsigned int offset = apBuffer->DataOffset;
                    StoreBlock* best = 0;
                    unsigned int bestOffset = ~0u;
                    while (node && bestOffset != offset) {
                        unsigned int key = node->offset;
                        if (offset <= key && key < bestOffset) {
                            best = node;
                            bestOffset = key;
                        }
                        if (offset < key) node = node->left;
                        else if (offset > key) node = node->right;
                    }
                    if (best) FUN_141d4e200(best);
                }
                return owns;
            }
        };
        D3DBufferHeap HeapA[8];
        unsigned char StoreBlockAllocator[64];
        unsigned int CurrAllocHeap, HeapsInUse;
        void DeallocateFor(BSGraphics::Buffer* __restrict apBuffer);
    };
}
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator) == 2504, "buffer allocator layout");
static_assert(sizeof(BSGraphics::Buffer) == 80, "buffer layout");
// src: PC_PDB_2019 0x141d4e470
void BSD3DResourceCreator::BufferAllocator::DeallocateFor(BSGraphics::Buffer* __restrict apBuffer)
{
    unsigned int i = 0;
    bool found = HeapA[i].TryFree(apBuffer);
    while (!found && ++i < 8) {
        found = HeapA[i].TryFreeInHeap(apBuffer);
    }
}
}   // namespace f4m_141d4e470

// @f4 0x141d4e520
namespace f4m_141d4e520 {
extern "C" void* FUN_141d4bd00(void* self);
extern "C" void FUN_141d4f460(void* self);
extern "C" void FUN_141d4e130(void* self, void* ptr);

struct Cls_141d4e520 {
    uint8_t unk00[0x100];
    void* ptr100;
    uint8_t unk108[0x10];
    void* ptr118;
};

extern "C" void FUN_141d4e520(Cls_141d4e520* self, void* ptr)
{
    if (ptr == self->ptr118) {
        self->ptr118 = FUN_141d4bd00(ptr);
    }
    FUN_141d4f460(ptr);
    FUN_141d4e130(self->ptr100, ptr);
}
}   // namespace f4m_141d4e520

// @f4 0x141d4e5d0
namespace f4m_141d4e5d0 {
// src: PC_PDB_2019 0x141d4e5d0

struct Node141d4e5d0 {
    char f00[0x20];
    Node141d4e5d0* left;   // 0x20
    Node141d4e5d0* right;  // 0x28
    char f30[0x08];
    unsigned long long parent; // 0x38
    char f40[0x08];
    Node141d4e5d0* next;   // 0x48
    unsigned int addr;     // 0x50
    unsigned int capFlags; // 0x54
};

struct Heap141d4e5d0 {
    Node141d4e5d0* buckets[16]; // 0x00..0x80
    char f80[0x88];
    Node141d4e5d0* root;        // 0x108
};

static __forceinline Node141d4e5d0* findTreeCand141d4e5d0(Node141d4e5d0* tree, unsigned int sizeAndBucket) {
    Node141d4e5d0* cand = 0;
    unsigned int bestCap = 0xffffffffu;
    while (tree != 0 && bestCap != sizeAndBucket) {
        unsigned int cap = tree->capFlags & 0x1fffffff;
        if (sizeAndBucket <= cap && cap < bestCap) {
            cand = tree;
            bestCap = cap;
        }
        if (sizeAndBucket < cap) {
            tree = tree->left;
        } else if (sizeAndBucket > cap) {
            tree = tree->right;
        }
    }
    return cand;
}

Node141d4e5d0* fn_141d4e5d0(Heap141d4e5d0* self, unsigned int alignMask, unsigned int alignAdd, unsigned int sizeAndBucket) {
    unsigned int bucketIdx = (sizeAndBucket >> 8) - 1;
    Node141d4e5d0* best = 0;
    if (bucketIdx < 16) {
        Node141d4e5d0** bucket = &self->buckets[bucketIdx];
        do {
            if (best != 0) {
                break;
            }
            Node141d4e5d0* head = *bucket;
            if (head != 0) {
                Node141d4e5d0* cur = head;
                do {
                    unsigned int addr = cur->addr;
                    unsigned int off = ((addr + alignAdd) & alignMask) - addr;
                    if ((off & 0xff) == 0) {
                        unsigned int cap = cur->capFlags & 0x1fffffff;
                        if (cap >= off + sizeAndBucket) {
                            best = cur;
                        }
                    }
                    cur = cur->next;
                } while (best == 0 && cur != head);
            }
            ++bucketIdx;
            ++bucket;
        } while (bucketIdx < 16);
        if (best != 0) {
            return best;
        }
    }

    Node141d4e5d0* cand = findTreeCand141d4e5d0(self->root, sizeAndBucket);

    while (cand != 0 && best == 0) {
        Node141d4e5d0* cur = cand;
        unsigned int bestScore = 0xffffffffu;
        do {
            unsigned int addr = cur->addr;
            unsigned int off = ((addr + alignAdd) & alignMask) - addr;
            if ((off & 0xff) == 0) {
                unsigned int cap = cur->capFlags & 0x1fffffff;
                if (cap >= off + sizeAndBucket) {
                    unsigned int score;
                    if (cand->capFlags & 0x20000000) {
                        score = 0xfffffffeu;
                    } else {
                        score = off + (cand == cur ? 1 : 0);
                    }
                    if (score < bestScore) {
                        best = cur;
                        bestScore = score;
                    }
                }
            }
            cur = cur->next;
        } while (cur != cand);

        Node141d4e5d0* succ = 0;
        if (cand != 0) {
            Node141d4e5d0* right = cand->right;
            if (right != 0) {
                succ = right;
                while (succ->left != 0) {
                    succ = succ->left;
                }
            } else {
                Node141d4e5d0* p = (Node141d4e5d0*)(cand->parent & ~1ULL);
                while (p != 0 && succ == 0) {
                    if (p->left == cand) {
                        succ = p;
                    } else {
                        cand = p;
                        p = (Node141d4e5d0*)(p->parent & ~1ULL);
                    }
                }
            }
        }
        cand = succ;
    }
    return best;
}
}   // namespace f4m_141d4e5d0

// @f4 0x141d4e830
namespace f4m_141d4e830 {
namespace BSGraphics {
// A constant buffer that does not change.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ImmutableConstantBuffer {
    ImmutableConstantBuffer() : buffer(0), data(0), size(0), slot(0) {}

    void* buffer;
    void* data;
    uint64_t size;
    uint64_t slot;
};

// The pool new cache entries come from.  src: modding community (Buffout 4 PDB)
struct ResourcePool {
    // TLockingUserPool<32,...>::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141d1e5c0();
};

// A cache of graphics resources.  src: modding community (Buffout 4 PDB)
template <class T>
class ResourceCache {
public:
    T* Get();

    uint8_t pad00[0x40];
    ResourcePool* pool;  // src: reasoned
};

// A new, empty entry.  src: modding community (Buffout 4 PDB, name); body src: reasoned
template <>
ImmutableConstantBuffer* ResourceCache<ImmutableConstantBuffer>::Get()
{
    void* memory = pool->FUN_141d1e5c0();
    return memory ? new (memory) ImmutableConstantBuffer : 0;
}
}
}   // namespace f4m_141d4e830

// @f4 0x141d4e870
namespace f4m_141d4e870 {
extern void *FUN_141d4d9d0(void *p);

void *FUN_141d4e870(char *self) {
    char *p = (char *)FUN_141d4d9d0(*(void **)(self + 0x40));
    uint64_t zero = 0;
    char *r = (char *)zero;
    if (p) {
        r = p;
        *(uint64_t *)(p + 0x00) = zero;
        *(uint64_t *)(p + 0x08) = zero;
        *(uint64_t *)(p + 0x10) = zero;
        *(uint64_t *)(p + 0x18) = zero;
        *(uint64_t *)(p + 0x20) = zero;
        *(uint64_t *)(p + 0x28) = zero;
        *(int32_t *)(p + 0x30) = -1;
        *(uint64_t *)(p + 0x34) = zero;
        *(uint64_t *)(p + 0x3c) = zero;
        *(uint64_t *)(p + 0x44) = zero;
        *(uint16_t *)(p + 0x4c) = (uint16_t)zero;
        *(uint8_t *)(p + 0x4e) = (uint8_t)zero;
    }
    return r;
}
}   // namespace f4m_141d4e870

// @f4 0x141d4e8d0
namespace f4m_141d4e8d0 {
// src: PC_PDB_2019 0x141d4e8d0

class BSNonReentrantSpinLock;
class ID3D11Buffer;
class ID3D11ShaderResourceView;
class ID3D11UnorderedAccessView;
class ID3D11Query;
class BSEventFlag;

template <class Item>
class BSTAtomicValue
{
public:
    volatile Item Value;
};

namespace BSSmallBlockAllocatorUtil
{
template <unsigned int Size, class Allocator, class Lock>
class TLockingUserPool
{
public:
    void* Allocate();
};
}

namespace BSGraphics
{
struct ResourceCacheAllocator
{
};

class StructuredBuffer
{
public:
    ID3D11Buffer* pBuffer;                        // +0x00
    ID3D11ShaderResourceView* pShaderResource;    // +0x08
    ID3D11UnorderedAccessView* pUnorderedAccess;  // +0x10
    ID3D11Buffer* pReadBackBuffer;                // +0x18
    ID3D11Query* pQuery;                          // +0x20
    BSEventFlag* pRequestEventToWait;             // +0x28
    struct HeaderType
    {
        unsigned int uiElements;     // +0x30
        unsigned int uiPendingCount; // +0x34
    };

    HeaderType Header;          // +0x30
    unsigned int uiRefCount;    // +0x38
    unsigned int uiUnknown;     // +0x3c
};

template <class Item>
class ResourceCache
{
public:
    Item* Get() const;

    char cAllocInstanceBuffer[64];   // +0x00
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;   // +0x40
};

template <class Item>
Item* ResourceCache<Item>::Get() const
{
    Item* pNew = (Item*)pAlloc->Allocate();
    if (pNew)
    {
        pNew->pBuffer = 0;
    pNew->pShaderResource = 0;
    pNew->pUnorderedAccess = 0;
    pNew->pReadBackBuffer = 0;
    pNew->pQuery = 0;
    pNew->pRequestEventToWait = 0;
    pNew->Header.uiElements = 0;
    pNew->Header.uiPendingCount = 0;
        pNew->uiRefCount = 0;
        return pNew;
    }
    return 0;
}
}

// The renderer reaches this cache; keeping the call emits the body.
BSGraphics::StructuredBuffer* GetCachedStructuredBuffer(const BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>& rCache)
{
    return rCache.Get();
}
}   // namespace f4m_141d4e8d0

// @f4 0x141d4e930
namespace f4m_141d4e930 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt18_141d4e930(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[1]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[0]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[0]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[0] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141d4e930

// @f4 0x141d4e9a0
namespace f4m_141d4e9a0 {
void FUN_141d4bc90();

void FUN_141d4e9a0(void)
{
    FUN_141d4bc90();
    return;
}
}   // namespace f4m_141d4e9a0

// @f4 0x141d4e9b0
namespace f4m_141d4e9b0 {
class BSSmallBlockAllocator;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSSmallBlockAllocator* DAT_1438ccdb0;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438ccdb0;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DeferredTextureCopyInfo {
    char resourceStorage[40];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4e9b0
template <>
void BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace f4m_141d4e9b0

// @f4 0x141d4ea30
namespace f4m_141d4ea30 {
class BSSmallBlockAllocator;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSSmallBlockAllocator* DAT_1438ccdb0;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438ccdb0;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class ImmutableConstantBuffer {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4ea30
template <>
void BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace f4m_141d4ea30

// @f4 0x141d4eab0
namespace f4m_141d4eab0 {
class BSSmallBlockAllocator;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern BSSmallBlockAllocator* DAT_1438ccdb0;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438ccdb0;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class Buffer {
    char resourceStorage[80];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4eab0
template <>
void BSGraphics::ResourceCache<BSGraphics::Buffer>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace f4m_141d4eab0

// @f4 0x141d4eb30
namespace f4m_141d4eb30 {
class BSSmallBlockAllocator;

class MemoryManager {
public:
	static MemoryManager& GetSingleton();
	BSSmallBlockAllocator* GetSmallBlockAllocator() const { return pSmallBlockAllocator; }
protected:
	static void UpdateInitState(char* buffer, uint32_t* fence);

	char pad000[0x430];
	BSSmallBlockAllocator* pSmallBlockAllocator;   // 0x430
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
	if (DAT_1438cce00 != 2)
		UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSNonReentrantSpinLock {
public:
	BSNonReentrantSpinLock() : uiLock(0) {}
	uint32_t uiLock;
};

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase {
public:
	virtual ~UserPoolBase();
protected:
	UserPoolBase(BSSmallBlockAllocator* apAllocator, uint64_t auiBlockSize, uint32_t auiSize);

	char pad008[0x30];
};

template <uint32_t BLOCK_SIZE, class TAG, class LOCK>
class TLockingUserPool : public UserPoolBase {
public:
	__forceinline TLockingUserPool(uint32_t auiSize)
		: UserPoolBase(MemoryManager::GetSingleton().GetSmallBlockAllocator(), BLOCK_SIZE, auiSize)
	{
	}
	virtual ~TLockingUserPool();

	LOCK kLock;   // 0x38
};

}

namespace BSGraphics {

struct ResourceCacheAllocator;
class StructuredBuffer;

template <class T>
class ResourceCache {
public:
	void Init(uint32_t auiSize);

	typedef BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock> Allocator;

	char cAllocInstanceBuffer[64];
	Allocator* pAlloc;
};

// src: PC_PDB_2019 0x141d4eb30
template <class T>
void ResourceCache<T>::Init(uint32_t auiSize)
{
	if (!pAlloc)
		pAlloc = new (cAllocInstanceBuffer) Allocator(auiSize);
}

template void ResourceCache<StructuredBuffer>::Init(uint32_t auiSize);

}
}   // namespace f4m_141d4eb30

// @f4 0x141d4ebb0
namespace f4m_141d4ebb0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438ca048;
extern void* DAT_1438ccdb0;
void FUN_141b0f450(MemoryManager*, uint32_t*);

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) UserPoolBase_FUN_141b1be00
{
public:
    UserPoolBase_FUN_141b1be00(void* manager, uint32_t size, uint32_t count);
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public UserPoolBase_FUN_141b1be00
    {
    public:
        TLockingUserPool(void* manager, uint32_t count)
            : UserPoolBase_FUN_141b1be00(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool40;

inline void* GetManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438ccdb0;
}

namespace BSGraphics {
class Texture;
template <class T> class ResourceCache
{
public:
    void Init(unsigned int auiSize);
    char cAllocInstanceBuffer[64];
    Pool40* pAlloc;
};

// src: PC_PDB_2019 0x141d4ebb0
template <class T>
void ResourceCache<T>::Init(unsigned int auiSize)
{
    if (!pAlloc)
    {
        new (cAllocInstanceBuffer) Pool40(GetManager(), auiSize);
        pAlloc = (Pool40*)cAllocInstanceBuffer;
    }
}
template void ResourceCache<Texture>::Init(unsigned int);
}
}   // namespace f4m_141d4ebb0

// @f4 0x141d4ec30
namespace f4m_141d4ec30 {
// src: PDB 1.10.155 (FUN_141d4ec30)
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::Init

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

class BSNonReentrantSpinLock {};

namespace BSSmallBlockAllocatorUtil {
template <unsigned int N, class Allocator, class Lock>
struct TLockingUserPool {
    void* Allocate();
};
}

struct StoreBlock {
    uint8_t reserved[0x50];
    uint32_t freeSize;
    uint32_t totalSize;
};

typedef BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> BlockPool;

void FUN_141d4ecc0(void* tree, StoreBlock* block, uint32_t* result);
void FUN_141d4ef70(void* heap, StoreBlock* block);

namespace BSD3DResourceCreator {
namespace BufferAllocator {

struct D3DBufferHeap {
    uint8_t reserved[0x100];
    BlockPool* pool;
    uint64_t reserved1;
    void* tree;
    StoreBlock* current;

    void Init(BlockPool* pool);
};

void D3DBufferHeap::Init(BlockPool* pool) {
    this->pool = pool;
    StoreBlock* block = static_cast<StoreBlock*>(pool->Allocate());
    current = block;
    block->totalSize = 0x8000000;
    current->freeSize = 0;
    StoreBlock* previous = current;
    {
        uint32_t result;
        FUN_141d4ecc0(&tree, previous, &result);
        if (previous->freeSize > current->freeSize)
            current = previous;
    }
    FUN_141d4ef70(this, current);
}

}  // namespace BufferAllocator
}  // namespace BSD3DResourceCreator
}   // namespace f4m_141d4ec30

// @f4 0x141d4ecc0
namespace f4m_141d4ecc0 {
extern "C" bool FUN_141d4c350(__int64 a0, __int64 a1, __int64 a2, __int64 a3);
extern "C" bool FUN_141d4c5d0(__int64 a0, __int64 a1, __int64 a2, __int64 a3);

void FUN_141d4ecc0(__int64 arpTreeRoot, __int64 apInsertNode, __int64 arpCurrent)
{
    __int64 pcurrent;
    __int64 pparent;
    unsigned int uKey;
    unsigned int uCurKey;
    unsigned char bFound;
    unsigned char cRed;
    __int64 pcurrentLocal;
    __int64 pInsertLocal;

    pcurrent = *(__int64*)arpTreeRoot;
    if (pcurrent == 0)
    {
        *(__int64*)apInsertNode = 0;
        *(__int64*)(apInsertNode + 8) = 0;
        *(__int64*)(apInsertNode + 0x18) = 1;
        *(__int64*)(apInsertNode + 0x10) = arpTreeRoot;
        *(__int64*)arpTreeRoot = apInsertNode;
        *(__int64*)arpCurrent = apInsertNode;
        return;
    }

    uKey = *(unsigned int*)(apInsertNode + 0x50);
    bFound = 0;

    while (1)
    {
        uCurKey = *(unsigned int*)(pcurrent + 0x50);
        pparent = pcurrent;
        pcurrentLocal = pcurrent;

        if (uKey < uCurKey)
        {
            pcurrent = *(__int64*)pcurrent;
        }
        else if (uKey > uCurKey)
        {
            pcurrent = *(__int64*)(pcurrent + 8);
        }
        else
        {
            *(__int64*)arpCurrent = pcurrent;
            bFound = 1;
        }

        if (pcurrent == 0)
            break;

        if (bFound)
            return;
    }

    if (!bFound)
    {
        pInsertLocal = apInsertNode;
        *(__int64*)apInsertNode = 0;
        *(__int64*)(apInsertNode + 8) = 0;
        *(__int64*)(apInsertNode + 0x18) = pparent & ~1;
        (&(*(unsigned long long**)((char*)apInsertNode + 0x10)))[0] = (unsigned __int64 *)(arpTreeRoot);

        if (uKey < *(unsigned int*)(pparent + 0x50))
            *(__int64*)pparent = apInsertNode;
        else
            *(__int64*)(pparent + 8) = apInsertNode;

        cRed = (unsigned char)(~*(__int64*)(pparent + 0x18));
        if (cRed & 1)
        {
            while (1)
            {
                __int64 pGrand = *(__int64*)(pparent + 0x18) & ~1;

                if (pparent == *(__int64*)pGrand)
                {
                    if (FUN_141d4c350(arpTreeRoot, (__int64)&pInsertLocal, (__int64)&pcurrentLocal, pGrand))
                        break;
                }
                else
                {
                    if (FUN_141d4c5d0(arpTreeRoot, (__int64)&pInsertLocal, (__int64)&pcurrentLocal, pGrand))
                        break;
                }

                pparent = pcurrentLocal;
            }
        }

        *(__int64*)arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_141d4ecc0

// @f4 0x141d4ede0
namespace f4m_141d4ede0 {
// The PDB name is a static member of a red-black tree template over anonymous-namespace types, which this
// file cannot spell; the function keeps its address placeholder.

struct StoreBlock {
    uint64_t uiStart;
    uint64_t uiSize;
    uint64_t pPrevBlock;
    uint64_t pNextBlock;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppTreeRoot;
    uint64_t uiParentAndColor;
    uint64_t uiUser40;
    uint64_t uiUser48;
    uint32_t uiUser50;
    uint32_t uiKeyAndFlags;
};

bool FUN_141d4c490(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandParent);
bool FUN_141d4c710(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandParent);

static inline bool IsRed(const StoreBlock* apNode)
{
    return ((uint8_t)~(uint8_t)apNode->uiParentAndColor & 1) != 0;
}

void FUN_141d4ede0(StoreBlock** arpTreeRoot, StoreBlock* apInsertNode, StoreBlock** arpCurrent)
{
    StoreBlock* pcurrent = *arpTreeRoot;
    if (!pcurrent) {
        apInsertNode->pLeft = nullptr;
        apInsertNode->pRight = nullptr;
        apInsertNode->uiParentAndColor = 1;
        apInsertNode->ppTreeRoot = arpTreeRoot;
        *arpTreeRoot = apInsertNode;
        *arpCurrent = apInsertNode;
        return;
    }
    uint32_t uiKey = apInsertNode->uiKeyAndFlags & 0x1fffffff;
    StoreBlock* pparent;
    StoreBlock* plast;
    bool bFound = false;
    do {
        uint32_t uiCurrentKey = pcurrent->uiKeyAndFlags;
        plast = pcurrent;
        pparent = pcurrent;
        uiCurrentKey &= 0x1fffffff;
        if (uiKey < uiCurrentKey) {
            pcurrent = pcurrent->pLeft;
        } else if (uiKey > uiCurrentKey) {
            pcurrent = pcurrent->pRight;
        } else {
            *arpCurrent = pcurrent;
            bFound = true;
        }
    } while (pcurrent && !bFound);
    if (bFound) {
        return;
    }
    StoreBlock* pnode = apInsertNode;
    apInsertNode->pLeft = nullptr;
    apInsertNode->pRight = nullptr;
    apInsertNode->uiParentAndColor = (uint64_t)plast & ~1ull;
    (&apInsertNode->ppTreeRoot)[0] = arpTreeRoot;
    if (uiKey < (plast->uiKeyAndFlags & 0x1fffffff)) {
        plast->pLeft = apInsertNode;
    } else {
        plast->pRight = apInsertNode;
    }
    if (IsRed(plast)) {
        for (;;) {
            StoreBlock* pgrandparent = (StoreBlock*)(plast->uiParentAndColor & ~1ull);
            bool bDone;
            if (plast == pgrandparent->pLeft) {
                bDone = FUN_141d4c490(arpTreeRoot, &pnode, &pparent, pgrandparent);
            } else {
                bDone = FUN_141d4c710(arpTreeRoot, &pnode, &pparent, pgrandparent);
            }
            if (bDone) {
                break;
            }
            plast = pparent;
        }
    }
    *arpCurrent = apInsertNode;
}
}   // namespace f4m_141d4ede0

// @f4 0x141d4ef20
namespace f4m_141d4ef20 {
extern "C" void FUN_141d4ecc0(void* self, void* param, void* out);

struct Obj_141d4ef20 {
    uint8_t unk00[0x110];
    void* unk110;
    void* unk118;
};

extern "C" void FUN_141d4ef20(Obj_141d4ef20* self, Obj_141d4ef20* other)
{
    uint64_t local;
    FUN_141d4ecc0(reinterpret_cast<uint8_t*>(self) + 0x110, other, &local);
    void* current = self->unk118;
    uint32_t currentVal = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(current) + 0x50);
    uint32_t otherVal = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(other) + 0x50);
    if (otherVal > currentVal) {
        self->unk118 = other;
    }
}
}   // namespace f4m_141d4ef20

// @f4 0x141d4ef70
namespace f4m_141d4ef70 {
// A scatter-table entry: the tree links at 0x20, the bucket-list links at 0x40
// and the key in bits 8..28 of the word at 0x54.  src: reasoned name
struct ScatterNode {
    char pad00[0x20];
    ScatterNode* left;      // +0x20
    ScatterNode* right;     // +0x28
    ScatterNode* parent;    // +0x30
    uint64_t color;         // +0x38
    ScatterNode* prev;      // +0x40
    ScatterNode* next;      // +0x48
    char pad50[4];
    uint32_t keyAndFlags;   // +0x54
};

// The overflow tree.  src: reasoned name
struct ScatterTree {
    ScatterNode* root;      // +0x00
};

// The table: sixteen direct buckets at 0x00, their counts at 0x80, and the
// overflow tree at 0x108.  src: reasoned name
struct ScatterTable {
    ScatterNode* buckets[16];  // +0x000
    uint32_t counts[16];       // +0x080
    char padC0[0x48];
    ScatterTree tree;          // +0x108
};

// Inserts the entry into the overflow tree and reports the entry it found.
// src: reasoned name
extern "C" void FUN_141d4ede0(ScatterTree* tree, ScatterNode* node, ScatterNode** found);

// Adds an entry to its bucket, or to the overflow tree when its key has no
// direct bucket.  src: reasoned name
void FUN_141d4ef70(ScatterTable* self, ScatterNode* node)
{
    uint32_t index = ((node->keyAndFlags >> 8) & 0x1FFFFF) - 1;

    if (index < 16)
    {
        if (self->buckets[index] == 0)
        {
            node->next = node;
            node->prev = node;
            self->buckets[index] = node;
        }
        else
        {
            node->next = self->buckets[index];
            node->prev = self->buckets[index]->prev;
            self->buckets[index]->prev->next = node;
            self->buckets[index]->prev = node;
            self->buckets[index] = node;
        }
        self->counts[index]++;
    }
    else
    {
        ScatterNode* found = 0;
        FUN_141d4ede0(&self->tree, node, &found);

        ScatterNode* link = found;
        if (link == node)
        {
            node->keyAndFlags |= 0x40000000;
            node->next = node;
            node->prev = node;
        }
        else
        {
            node->next = link;
            node->prev = link->prev;
            link->prev->next = node;
            link->prev = node;
        }
    }
}
}   // namespace f4m_141d4ef70
