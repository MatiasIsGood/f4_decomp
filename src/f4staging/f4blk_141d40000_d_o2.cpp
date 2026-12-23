// src/f4staging/f4blk_141d40000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d4d150
namespace f4m_141d4d150 {
namespace BSD3DResourceCreator {
namespace BufferAllocator {

class D3DBufferHeap {
public:
    void* pSmallBlockA[16];
    unsigned __int64 SmallBlockFreeeCountA[8];
    unsigned int SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    void* pFreeList;
    void* pActiveList;
    void* pLastBlock;
    void* pBuffer;
    unsigned __int64 TotalFree;

    D3DBufferHeap();
};

// src: PC_PDB_2019 0x141d4d150
D3DBufferHeap::D3DBufferHeap()
{
    pStoreBlockAllocator = 0;
    pFreeList = 0;
    pActiveList = 0;
    pLastBlock = 0;
    pBuffer = 0;
    TotalFree = 0x8000000;
    memset(pSmallBlockA, 0, 0x80);
    memset(SmallBlockFreeeCountA, 0, 0x40);
    for (unsigned int i = 0; i < 16; ++i)
        SmallBlockMaxFreeCountA[i] = 0x2000 / ((i + 1) * 0x100);
}

}}
}   // namespace f4m_141d4d150

// @f4 0x141d4d240
namespace f4m_141d4d240 {
extern const unsigned char DAT_142e3b138[];
extern unsigned char DAT_1438cc980[];
extern unsigned __int64 DAT_1438ccdb0;
extern unsigned DAT_1438cce00;

void FUN_141b0f450(void* cbuffer, unsigned int* initFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void FUN_141b1be00(void* self, void* allocator, unsigned int blockSize, unsigned int totalBlocks); // BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase // src: PDB 1.10.155

struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

struct BSSmallBlockAllocatorUtil_Pool {
    void* pPageList;
    void* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};

struct BSSmallBlockAllocatorUtil_UserPoolBase {
    const void* __vftable;
    BSSmallBlockAllocatorUtil_Pool MyPool;
    void* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

struct StoreBlockAlloc {
    BSSmallBlockAllocatorUtil_UserPoolBase UserPool;
    BSNonReentrantSpinLock MyLock;
};

// `anonymous namespace'::StoreBlockAlloc::StoreBlockAlloc // src: PDB 1.10.155
StoreBlockAlloc* FUN_141d4d240(StoreBlockAlloc* aAlloc)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b1be00(aAlloc, (void*)DAT_1438ccdb0, 0x58, 0x5d);
    aAlloc->UserPool.__vftable = DAT_142e3b138;
    unsigned int* pLock = &aAlloc->MyLock.uiLock;
    *pLock = 0;
    return aAlloc;
}
}   // namespace f4m_141d4d240

// @f4 0x141d4d300
namespace f4m_141d4d300 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase
{
public:
    virtual ~UserPoolBase(void);
};

}

namespace BSD3DResourceCreator {

class BufferAllocator
{
public:
    class D3DBufferHeap
    {
    public:
        ~D3DBufferHeap(void);
        uint8_t unknown000[0x130];
    };

    D3DBufferHeap heaps[8];
    BSSmallBlockAllocatorUtil::UserPoolBase pool;
};

}

void FUN_141d4d300(BSD3DResourceCreator::BufferAllocator* object)
{
    object->~BufferAllocator();
}
}   // namespace f4m_141d4d300

// @f4 0x141d4d360
namespace f4m_141d4d360 {
struct TreeNode_141d4d360 {
    TreeNode_141d4d360* left;    
    TreeNode_141d4d360* right;   
    uint64_t unk10;              
    uint64_t parent;             
};

struct Container_141d4d360 {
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
    uint64_t unk80;              
    uint64_t unk88;              
    uint64_t unk90;              
    uint64_t unk98;              
    uint64_t unkA0;              
    uint64_t unkA8;              
    uint64_t unkB0;              
    uint64_t unkB8;              
    uint64_t unkC0;              
    uint64_t unkC8;              
    uint64_t unkD0;              
    uint64_t unkD8;              
    uint64_t unkE0;              
    uint64_t unkE8;              
    uint64_t unkF0;              
    uint64_t unkF8;              
    uint64_t unk100;             
    uint64_t unk108;             
    uint64_t unk110;             
    TreeNode_141d4d360* root;    
    uint64_t unk120;             
};

void FUN_141d4f790(Container_141d4d360*, TreeNode_141d4d360*);
void FUN_141d4f460(TreeNode_141d4d360*);
void FUN_141d4e130(uint64_t, TreeNode_141d4d360*);

void FUN_141d4d360(Container_141d4d360* self)
{
    TreeNode_141d4d360* node = self->root;
    if (node != nullptr)
    {
        do
        {
            TreeNode_141d4d360* next = nullptr;
            TreeNode_141d4d360* cur = node;
            if (cur != nullptr)
            {
                TreeNode_141d4d360* left = cur->left;
                if (left != nullptr)
                {
                    next = left;
                    TreeNode_141d4d360* r = left->right;
                    while (r != nullptr)
                    {
                        next = r;
                        r = r->right;
                    }
                }
                else
                {
                    uint64_t p = cur->parent & ~(uint64_t)1;
                    while (p != 0 && next == nullptr)
                    {
                        if (*(TreeNode_141d4d360**)(p + 8) == cur)
                        {
                            next = (TreeNode_141d4d360*)p;
                        }
                        else
                        {
                            cur = (TreeNode_141d4d360*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
            }

            if ((*(uint32_t*)((uint8_t*)node + 0x54) & 0x80000000) == 0)
                FUN_141d4f790(self, node);

            if (node == self->root)
            {
                TreeNode_141d4d360* replacement = nullptr;
                TreeNode_141d4d360* cur2 = node;
                TreeNode_141d4d360* left = cur2->left;
                if (left != nullptr)
                {
                    replacement = left;
                    TreeNode_141d4d360* r = left->right;
                    while (r != nullptr)
                    {
                        replacement = r;
                        r = r->right;
                    }
                }
                else
                {
                    uint64_t p = cur2->parent & ~(uint64_t)1;
                    while (p != 0 && replacement == nullptr)
                    {
                        if (*(TreeNode_141d4d360**)(p + 8) == cur2)
                        {
                            replacement = (TreeNode_141d4d360*)p;
                        }
                        else
                        {
                            cur2 = (TreeNode_141d4d360*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
                self->root = replacement;
            }

            FUN_141d4f460(node);
            FUN_141d4e130(self->unk100, node);

            node = next;
        } while (node != nullptr);
    }

    if (self->unk120 != 0)
    {
        void** vtbl = *(void***)self->unk120;
        ((void(*)(void*))vtbl[2])((void*)self->unk120);
    }
}
}   // namespace f4m_141d4d360

// @f4 0x141d4d4c0
namespace f4m_141d4d4c0 {
void FUN_141b1be60();

void FUN_141d4d4c0(void)
{
    FUN_141b1be60();
    return;
}
}   // namespace f4m_141d4d4c0

// @f4 0x141d4d4d0
namespace f4m_141d4d4d0 {
extern volatile unsigned DAT_14609bfa0;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
struct ID3D11Device;

// `anonymous namespace'::DeviceProxy::operator->  // src: PDB 1.10.155
ID3D11Device* FUN_141d4d4d0(void** thisPtr)
{
    if (DAT_14609bfa0 != 0) {
        do {
            Sleep(1u);
        } while (DAT_14609bfa0 != 0);
    }
    return (ID3D11Device*)*thisPtr;
}
}   // namespace f4m_141d4d4d0

// @f4 0x141d4d510
namespace f4m_141d4d510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141d4d510(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d510

// @f4 0x141d4d570
namespace f4m_141d4d570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141d4d570(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d570

// @f4 0x141d4d5d0
namespace f4m_141d4d5d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b1be60(void*, int);

void* FUN_141d4d5d0(void* apArg1, int apArg2)
{
    FUN_141b1be60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d5d0

// @f4 0x141d4d630
namespace f4m_141d4d630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d48dd0(void*, int);

void* FUN_141d4d630(void* apArg1, int apArg2)
{
    FUN_141d48dd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d630

// @f4 0x141d4d690
namespace f4m_141d4d690 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c17508;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141d4d690 {
    void* handle;
};

extern "C" Cls_141d4d690* FUN_141d4d690(Cls_141d4d690* self, uint32_t flags)
{
    CloseHandle(self->handle);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141d4d690

// @f4 0x141d4d6f0
namespace f4m_141d4d6f0 {
// src: PC_PDB_2019 0x141d4d6f0
// BSD3DResourceCreator::BufferAllocator::`scalar deleting destructor'(unsigned int)
//
// Runs the allocator's destructor (its small-block pool first, then the eight buffer heaps) and, when the
// low bit of the flags asks for it, hands the object's memory back to the memory manager.

// The engine's allocator front end. It sits in the executable's data (the memory manager's own block) and
// keeps the fence word that says whether the heap state is initialised.
extern unsigned int DAT_1438cce00;

class MemoryManager;
extern MemoryManager DAT_1438cc980;

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned);

    // Gives memory back: the heap state is brought up to date first when that has not happened yet.
    static void Free(void* p)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }

protected:
    static void UpdateInitState(char* block, unsigned int* fence);
};

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();

        char m_poolData[0x38];
    };
}

class BSD3DResourceCreator
{
public:
    class BufferAllocator
    {
    public:
        // One heap of D3D buffers.
        class D3DBufferHeap
        {
        public:
            ~D3DBufferHeap();

            char m_heapData[0x130];
        };

        D3DBufferHeap HeapA[8];                                        // +0x000
        BSSmallBlockAllocatorUtil::UserPoolBase StoreBlockAllocator;   // +0x980 (a StoreBlockAlloc)
        unsigned int CurrAllocHeap;                                    // +0x9C0
        unsigned int HeapsInUse;                                       // +0x9C4
    };
};

void* FUN_141d4d6f0(BSD3DResourceCreator::BufferAllocator* self, unsigned int flags)
{
    self->~BufferAllocator();
    if (flags & 1)
        MemoryManager::Free(self);
    return self;
}
}   // namespace f4m_141d4d6f0

// @f4 0x141d4d780
namespace f4m_141d4d780 {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 8192, 0> (PC_PDB_2019): a ring of 8192 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 8192,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 8192, 0>::Add (PC_PDB_2019)
    void FUN_141d4d780(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::FUN_141d4d780(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;
    _mm_mfence();   // publish the element before advancing the end cursor

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace f4m_141d4d780

// @f4 0x141d4d850
namespace f4m_141d4d850 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 64 pointers with separate reserve and publish cursors.
struct LockFreePointerRing141d4d850 {
    void* slots[64];
    char pad200[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_141d4d850(LockFreePointerRing141d4d850* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x3f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x3f] = item;
    _mm_mfence();
    long published = ring->publishIndex;
    while (ring->slots[published & 0x3f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_141d4d850

// @f4 0x141d4d910
namespace f4m_141d4d910 {
extern "C" __declspec(dllimport) void Sleep(unsigned long);

struct Ring_141d4d910
{
    void* items[0x8000];            // 0x00000
    volatile uint32_t readIndex;    // 0x40000
    char pad40004[0x7c];
    volatile uint32_t writeIndex;   // 0x40080

    uint32_t Count() const { return ((writeIndex + 1) & 0x7fff) - (readIndex & 0x7fff); }

    void FUN_141d4d910(void* item);
};

void Ring_141d4d910::FUN_141d4d910(void* item)
{
    uint32_t tries = 0;
    while (((writeIndex + 1) & 0x7fff) == (readIndex & 0x7fff))
    {
        if (tries < 10000)
        {
            ++tries;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    items[writeIndex] = item;
    _mm_mfence();
    writeIndex = (writeIndex + 1) & 0x7fff;
}
}   // namespace f4m_141d4d910

// @f4 0x141d4d9d0
namespace f4m_141d4d9d0 {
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

// src: PC_PDB_2019 0x141d4d9d0
template <>
void* TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4d9d0

// @f4 0x141d4da80
namespace f4m_141d4da80 {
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

// src: PC_PDB_2019 0x141d4da80
template <>
void* TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4da80

// @f4 0x141d4db40
namespace f4m_141d4db40 {
struct StoreBlock;
// src: PC_PDB_2019 RBTNode, Mathisto layout drop edec9b8
struct RBTNode
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppRoot;
    unsigned __int64 uiParentAndBlack;
};
// src: PC_PDB_2019 StoreBlock, Mathisto layout drop edec9b8
struct StoreBlock
{
    RBTNode Addr, Free;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    unsigned int Address, Size;
    unsigned int size() const { return Size & 0x1fffffffu; }
    unsigned int kind() const { return Size & 0x20000000u; }
};
namespace BSD3DResourceCreator { namespace BufferAllocator { class D3DBufferHeap; } }
extern StoreBlock* FUN_141d4e5d0(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int, unsigned int);
extern void FUN_141d4f790(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern StoreBlock* FUN_141d4da80(void*);
extern void FUN_141d4ef70(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern void FUN_141d4ecc0(StoreBlock**, StoreBlock*, StoreBlock**);
namespace BSD3DResourceCreator { namespace BufferAllocator {
class D3DBufferHeap
{
    StoreBlock* pSmallBlockA[16];
    unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    StoreBlock* pFreeList;
    StoreBlock* pActiveList;
    StoreBlock* pLastBlock;
    void* pBuffer;
    unsigned int TotalFree, TotalAllocated;
    StoreBlock* AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment);
};
// src: PC_PDB_2019 0x141d4db40
StoreBlock* D3DBufferHeap::AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment)
{
    const unsigned int alignment = (aAlignment + 255) & ~255u;
    const unsigned int size = (static_cast<unsigned int>(aSize) + 255) & ~255u;
    const unsigned int mask = 0u - alignment;
    const unsigned int extra = alignment - 1;
    StoreBlock* block = FUN_141d4e5d0(this, mask, extra, size);
    if (block)
    {
        const unsigned int offset = (block->Address + extra) & mask;
        const unsigned int kind = block->kind();
        unsigned int remaining = block->size();
        const unsigned int leading = offset - block->Address;
        FUN_141d4f790(this, block);
        StoreBlock* hint;
        if (leading)
        {
            StoreBlock* aligned = FUN_141d4da80(pStoreBlockAllocator);
            block->Size = leading;
            FUN_141d4ef70(this, block);
            remaining -= leading;
            aligned->Address = offset;
            aligned->Size = kind | remaining;
            FUN_141d4ecc0(&pActiveList, aligned, &hint);
            if (aligned->Address > pLastBlock->Address) pLastBlock = aligned;
            block = aligned;
        }
        if (remaining > size)
        {
            StoreBlock* tail = FUN_141d4da80(pStoreBlockAllocator);
            tail->Address = offset + size;
            remaining -= size;
            tail->Size = kind | remaining;
            FUN_141d4ecc0(&pActiveList, tail, &hint);
            if (tail->Address > pLastBlock->Address) pLastBlock = tail;
            FUN_141d4ef70(this, tail);
        }
        block->Size = size | 0x80000000u;
        TotalAllocated += size;
        TotalFree -= size;
    }
    return block;
}
} }
}   // namespace f4m_141d4db40

// @f4 0x141d4dcc0
namespace f4m_141d4dcc0 {
extern void (__stdcall *DAT_142c175b8)(unsigned long);

struct Desc_141d4dcc0 {
    uint64_t flags;
    uint64_t id;
    uint64_t size;
};

class Factory_141d4dcc0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void Create(const Desc_141d4dcc0* desc, void* a, void* b);
};

extern volatile int DAT_14609bfa0;
extern Factory_141d4dcc0* DAT_146542b90;

void FUN_141d4dcc0(char* self)
{
    Desc_141d4dcc0 desc;
    desc.flags = 0x8000000;
    desc.id = 0x8b;
    desc.size = 0x20;
    while (DAT_14609bfa0)
        DAT_142c175b8(1);
    DAT_146542b90->Create(&desc, 0, self + 0x120);
}
}   // namespace f4m_141d4dcc0

// @f4 0x141d4dd30
namespace f4m_141d4dd30 {
class BSEventFlag;

namespace BSGraphics {
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}

class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            bool TryAlloc(BSGraphics::Buffer* __restrict apBuffer);
            unsigned char unk000[0x120];
            ID3D11Buffer* backingBuffer;
            unsigned int freeBytes;
        };
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);
        D3DBufferHeap HeapA[8];
        unsigned char StoreBlockAllocator[0x40];
        unsigned int CurrAllocHeap, HeapsInUse;
    };
};

struct BufferBlock {
    unsigned char unk000[0x50];
    unsigned int offset;
    unsigned int size : 29;
    unsigned int flags : 3;
};

extern "C" BufferBlock* FUN_141d4db40(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int);
extern ID3D11Device* DAT_146542b90;
extern volatile unsigned int DAT_14609bfa0;

inline bool BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryAlloc(BSGraphics::Buffer* __restrict apBuffer)
{
    const unsigned int heapSize = 128 * 1024 * 1024;
    bool success = false;
    if (apBuffer->uiMaxDataSize < heapSize && freeBytes >= apBuffer->uiMaxDataSize) {
        if (!backingBuffer) {
            D3D11_BUFFER_DESC desc = {
                heapSize, D3D11_USAGE_DEFAULT,
                D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER |
                D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS,
                0, D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0
            };
            while (DAT_14609bfa0)
                Sleep(1);
            DAT_146542b90->CreateBuffer(&desc, 0, &backingBuffer);
        }
        BufferBlock* block = FUN_141d4db40(this, apBuffer->uiMaxDataSize, 16);
        if (block) {
            apBuffer->pBuffer = backingBuffer;
            apBuffer->HeapAllocated = true;
            apBuffer->uiMaxDataSize = block->size;
            apBuffer->DataOffset = block->offset;
            success = true;
        }
    }
    return success;
}

// src: PC_PDB_2019 0x141d4dd30
bool BSD3DResourceCreator::BufferAllocator::AllocateFor(BSGraphics::Buffer* __restrict apBuffer)
{
    unsigned int visited = 0;
    bool allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    while (!allocated && ++visited < HeapsInUse) {
        if (++CurrAllocHeap == HeapsInUse)
            CurrAllocHeap = 0;
        D3DBufferHeap& heap = HeapA[CurrAllocHeap];
        allocated = heap.TryAlloc(apBuffer);
    }
    if (!allocated && HeapsInUse < 8) {
        CurrAllocHeap = HeapsInUse++;
        allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    }
    return allocated;
}
}   // namespace f4m_141d4dd30

// @f4 0x141d4dee0
namespace f4m_141d4dee0 {
// FUN_141d4dee0: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d4dee0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d4dee0 {
    void FUN_141d4dee0();

    uint64_t       table[0x2000];  // 0
    Bucket_141d4dee0 buckets[4];    // 10000
};

void Object_141d4dee0::FUN_141d4dee0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d4dee0

// @f4 0x141d4df20
namespace f4m_141d4df20 {
// FUN_141d4df20: clears the object's 0x200-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d4df20 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d4df20 {
    void FUN_141d4df20();

    uint64_t       table[0x40];  // 0
    Bucket_141d4df20 buckets[4];    // 200
};

void Object_141d4df20::FUN_141d4df20()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d4df20

// @f4 0x141d4df60
namespace f4m_141d4df60 {
// src: REASONED clears the ring storage and resets its indices.
void ClearRingStorage40000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x40000);
    fields[65536] = 0;
    fields[65568] = 0;
}
}   // namespace f4m_141d4df60

// @f4 0x141d4dfb0
namespace f4m_141d4dfb0 {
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

// src: PC_PDB_2019 0x141d4dfb0
template <>
void TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d4dfb0
