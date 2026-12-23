// src/f4staging/f4blk_141d10000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d1e070
namespace f4m_141d1e070 {
void* FUN_141d20ac0(void*, void*);

int FUN_141d1e070(void* apArg1, void* apArg2)
{
    void* result = FUN_141d20ac0(apArg1, apArg2);
    if (result != 0)
    {
        *(void**)result = *(void**)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x30);
    value--;
    return value;
}
}   // namespace f4m_141d1e070

// @f4 0x141d1e0a0
namespace f4m_141d1e0a0 {
struct LockFreeQueue_141d1e0a0 {
    void* items[0x4];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    uint64_t gap0_08;
    uint64_t gap0_09;
    uint64_t gap0_10;
    uint64_t gap0_11;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_141d1e0a0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d1e0a0::FUN_141d1e0a0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3] = item;
    long tail = writeTail;
    if (items[tail & 0x3]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3]);
    }
}
}   // namespace f4m_141d1e0a0

// @f4 0x141d1e160
namespace f4m_141d1e160 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_141d1e160

// @f4 0x141d1e210
namespace f4m_141d1e210 {
struct LockFreeQueue_141d1e210 {
    void* items[0x20];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_141d1e210(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d1e210::FUN_141d1e210(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1f] = item;
    long tail = writeTail;
    if (items[tail & 0x1f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1f]);
    }
}
}   // namespace f4m_141d1e210

// @f4 0x141d1e2d0
namespace f4m_141d1e2d0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer_141d1e2d0(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace f4m_141d1e2d0

// @f4 0x141d1e380
namespace f4m_141d1e380 {
struct LockFreeQueue_141d1e380 {
    void* items[0x200];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void FUN_141d1e380(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_141d1e380::FUN_141d1e380(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1ff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1ff] = item;
    long tail = writeTail;
    if (items[tail & 0x1ff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1ff]);
    }
}
}   // namespace f4m_141d1e380

// @f4 0x141d1e450
namespace f4m_141d1e450 {
struct Object;

struct Object
{
    uint8_t unknown000[0x80];
    uint8_t unknown080[0x280];
    uint8_t unknown300[0x8];
};

void FUN_141d1e0a0(uint8_t*, uint32_t*);
uint32_t* FUN_141d20100(uint8_t*);

bool FUN_141d1e450(Object* object, uint32_t* entry)
{
    uint32_t* node;

    node = FUN_141d20100(object->unknown300);
    if (node == NULL)
    {
        return false;
    }
    *node = *entry;
    FUN_141d1e0a0(object->unknown080, node);
    return true;
}
}   // namespace f4m_141d1e450

// @f4 0x141d1e4a0
namespace f4m_141d1e4a0 {
extern "C" void* FUN_141d201b0(void* self);
extern "C" void FUN_141d1e160(void* ring, void* ptr);

struct Cls_141d1e4a0 {
    uint8_t unk00[0x200];
    uint8_t ring[0xa00];
    uint8_t unkC00[0x400];
};

extern "C" bool FUN_141d1e4a0(Cls_141d1e4a0* self, uint32_t* value)
{
    void* slot = FUN_141d201b0(&self->unkC00[0]);
    if (slot == nullptr) {
        return false;
    }
    *static_cast<uint32_t*>(slot) = *value;
    FUN_141d1e160(&self->ring[0], slot);
    return true;
}
}   // namespace f4m_141d1e4a0

// @f4 0x141d1e4f0
namespace f4m_141d1e4f0 {
extern "C" void* FUN_141d20260(void* self);
extern "C" void FUN_141d1e210(void* self, void* value);

struct Cls_141d1e4f0 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x300];
};

extern "C" bool FUN_141d1e4f0(Cls_141d1e4f0* self, uint32_t* value)
{
    void* base = self;
    void* result = FUN_141d20260(static_cast<uint8_t*>(base) + 0x380);
    if (result == nullptr) {
        return false;
    }
    *static_cast<uint32_t*>(result) = *value;
    FUN_141d1e210(static_cast<uint8_t*>(base) + 0x80, result);
    return true;
}
}   // namespace f4m_141d1e4f0

// @f4 0x141d1e570
namespace f4m_141d1e570 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141d1e570(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141d1e570

// @f4 0x141d1e5c0
namespace f4m_141d1e5c0 {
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

// src: PC_PDB_2019 0x141d1e5c0
template <>
void* TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e5c0

// @f4 0x141d1e670
namespace f4m_141d1e670 {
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

// src: PC_PDB_2019 0x141d1e670
template <>
void* TLockingUserPool<40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e670

// @f4 0x141d1e720
namespace f4m_141d1e720 {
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

// src: PC_PDB_2019 0x141d1e720
template <>
void* TLockingUserPool<48, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e720

// @f4 0x141d1e7d0
namespace f4m_141d1e7d0 {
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

// src: PC_PDB_2019 0x141d1e7d0
template <>
void* TLockingUserPool<56, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e7d0

// @f4 0x141d1e880
namespace f4m_141d1e880 {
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

// src: PC_PDB_2019 0x141d1e880
template <>
void* TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1e880

// @f4 0x141d1e930
namespace f4m_141d1e930 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141d1e930(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return FUN_141b0efd0(&DAT_1438cc980, bytes, 0, false);
}
}   // namespace f4m_141d1e930

// @f4 0x141d1e9c0
namespace f4m_141d1e9c0 {
// Sub-block of the per-thread state: a flags word at its start and a cached value 0xc8 bytes further in.
struct DirtyCachedBlock {
    uint32_t flags;
    char pad[0xc4];
    int cachedValue;
};

// Owner of the sub-block, which sits at offset 0x1b70.
struct StateHolder {
    char pad[0x1b70];
    DirtyCachedBlock block;
};

// Thread-local state pointer and the process-wide fallback used when the thread has none.
extern __declspec(thread) StateHolder* DAT_146a8cb20;
extern StateHolder* DAT_1461ddc68;

// Stores value in the cached slot and sets the dirty bit when the value changes.
void FUN_141d1e9c0(void* unused, int value) {
    DirtyCachedBlock* block;
    if (DAT_146a8cb20 != nullptr) {
        block = &DAT_146a8cb20->block;
    } else {
        block = &DAT_1461ddc68->block;
    }
    if (block->cachedValue != value) {
        block->flags |= 0x10;
        block->cachedValue = value;
    }
}
}   // namespace f4m_141d1e9c0

// @f4 0x141d1ea10
namespace f4m_141d1ea10 {
namespace BSGraphics {
enum ConstantGroupLevel { Technique, Material, Geometry, CachedGroupCount };

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

struct RendererShadowState {
    char precedingState[0x620];
    ID3D11Buffer* vertexConstantBuffers[CachedGroupCount];
};

struct RendererData {
    char precedingData[0x1b70];
    RendererShadowState shadowState;
};

extern __declspec(thread) RendererData* DAT_146a8cb20;
extern __declspec(thread) ID3D11DeviceContext* DAT_146a8cb18;
extern RendererData* DAT_1461ddc68;

class Renderer {
public:
    void ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

// src: PC_PDB_2019 0x141d1ea10
void Renderer::ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    // Q14: Select the shadow-state reference rather than the enclosing data pointer.
    RendererShadowState& state = DAT_146a8cb20 ? DAT_146a8cb20->shadowState : DAT_1461ddc68->shadowState;
    if (aeLevel >= CachedGroupCount || apConstantGroup->pBuffer != state.vertexConstantBuffers[aeLevel]) {
        DAT_146a8cb18->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CachedGroupCount)
            state.vertexConstantBuffers[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace f4m_141d1ea10

// @f4 0x141d1eaa0
namespace f4m_141d1eaa0 {
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(
    uint32_t dwExStyle,
    const char* lpClassName,
    const char* lpWindowName,
    uint32_t dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    void* hWndParent,
    void* hMenu,
    void* hInstance,
    void* lpParam);

extern "C" void* FUN_141d1eaa0(
    const char* lpClassName,
    const char* lpWindowName,
    uint32_t dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    void* hWndParent,
    void* hMenu,
    void* hInstance,
    void* lpParam)
{
    return CreateWindowExA(0, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
                           hWndParent, hMenu, hInstance, lpParam);
}
}   // namespace f4m_141d1eaa0

// @f4 0x141d1eb40
namespace f4m_141d1eb40 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_141d1eb40() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_141d1eb40() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_141d1eb40

// @f4 0x141d1ebb0
namespace f4m_141d1ebb0 {
// Does nothing (an empty override or callback).
void FUN_141d1ebb0()
{
}
}   // namespace f4m_141d1ebb0

// @f4 0x141d1ebc0
namespace f4m_141d1ebc0 {
// src: reasoned; keeps only bit 5 of the flags when the argument is true, else clears them. Name unknown.
void FUN_141d1ebc0(unsigned int* flags, bool keep)
{
    if (keep) {
        *flags &= 0x20;
        return;
    }
    *flags = 0;
}
}   // namespace f4m_141d1ebc0

// @f4 0x141d1ebd0
namespace f4m_141d1ebd0 {
struct QueuePage_141d1ebd0 {
    uint64_t items[128];
    QueuePage_141d1ebd0* next;
};

struct PagedQueue_141d1ebd0 {
    QueuePage_141d1ebd0* headPage;
    QueuePage_141d1ebd0** tailNextPtr;
    QueuePage_141d1ebd0* tailPage;
    QueuePage_141d1ebd0* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_141d1ebd0* queue, QueuePage_141d1ebd0* page);

inline void PagedQueue_141d1ebd0::ReleaseHeadPage(bool freeMem) {
    QueuePage_141d1ebd0* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue_141d1ebd0(PagedQueue_141d1ebd0* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_141d1ebd0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_141d1ebd0

// @f4 0x141d1ed30
namespace f4m_141d1ed30 {
// FUN_141d1ed30: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_141d1ed30 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1ed30 {
    void FUN_141d1ed30();

    uint64_t         table[0x100];  // 000
    Bucket_141d1ed30 buckets[4];    // 800
};

void Object_141d1ed30::FUN_141d1ed30()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1ed30

// @f4 0x141d1ed70
namespace f4m_141d1ed70 {
// FUN_141d1ed70: clears the object's 0x100-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d1ed70 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1ed70 {
    void FUN_141d1ed70();

    uint64_t       table[0x20];  // 0
    Bucket_141d1ed70 buckets[4];    // 100
};

void Object_141d1ed70::FUN_141d1ed70()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1ed70

// @f4 0x141d1edb0
namespace f4m_141d1edb0 {
// FUN_141d1edb0: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Bucket_141d1edb0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1edb0 {
    void FUN_141d1edb0();

    uint64_t         table[0x100];  // 000
    Bucket_141d1edb0 buckets[4];    // 800
};

void Object_141d1edb0::FUN_141d1edb0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1edb0

// @f4 0x141d1edf0
namespace f4m_141d1edf0 {
// FUN_141d1edf0: clears the object's 0x1000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141d1edf0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141d1edf0 {
    void FUN_141d1edf0();

    uint64_t       table[0x200];  // 0
    Bucket_141d1edf0 buckets[4];    // 1000
};

void Object_141d1edf0::FUN_141d1edf0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141d1edf0

// @f4 0x141d1ee30
namespace f4m_141d1ee30 {
extern "C" void FUN_141b137e0(void* q, void* page);

struct Page_141d1ee30 {
    uint64_t items[128];
    Page_141d1ee30* next;
};

struct ChunkQueue_141d1ee30 {
    Page_141d1ee30* head;
    Page_141d1ee30** tailNext;
    Page_141d1ee30* tail;
    Page_141d1ee30* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141d1ee30(ChunkQueue_141d1ee30* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_141d1ee30* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_141d1ee30* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        FUN_141b137e0(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_141d1ee30* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_141d1ee30

// @f4 0x141d1ef20
namespace f4m_141d1ef20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141d1ef20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141d1ef20

// @f4 0x141d1ef60
namespace f4m_141d1ef60 {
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

// src: PC_PDB_2019 0x141d1ef60
template <>
void TLockingUserPool<32, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace f4m_141d1ef60
