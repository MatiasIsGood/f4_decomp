// src/f4staging/f4blk_140d20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140d2c030
namespace f4m_140d2c030 {
struct LockFreeQueue_140d2c030 {
    void* items[0x80];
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

    void FUN_140d2c030(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c030::FUN_140d2c030(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c030

// @f4 0x140d2c0f0
namespace f4m_140d2c0f0 {
struct LockFreeQueue_140d2c0f0 {
    void* items[0x80];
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

    void FUN_140d2c0f0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c0f0::FUN_140d2c0f0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c0f0

// @f4 0x140d2c1b0
namespace f4m_140d2c1b0 {
struct LockFreeQueue_140d2c1b0 {
    void* items[0x80];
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

    void FUN_140d2c1b0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c1b0::FUN_140d2c1b0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c1b0

// @f4 0x140d2c270
namespace f4m_140d2c270 {
struct LockFreeQueue_140d2c270 {
    void* items[0x1000];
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

    void FUN_140d2c270(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c270::FUN_140d2c270(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace f4m_140d2c270

// @f4 0x140d2c340
namespace f4m_140d2c340 {
struct LockFreeQueue_140d2c340 {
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

    void FUN_140d2c340(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c340::FUN_140d2c340(void* item) {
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
}   // namespace f4m_140d2c340

// @f4 0x140d2c400
namespace f4m_140d2c400 {
struct LockFreeQueue_140d2c400 {
    void* items[0x80];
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

    void FUN_140d2c400(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c400::FUN_140d2c400(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c400

// @f4 0x140d2c4c0
namespace f4m_140d2c4c0 {
struct LockFreeQueue_140d2c4c0 {
    void* items[0x80];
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

    void FUN_140d2c4c0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_140d2c4c0::FUN_140d2c4c0(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace f4m_140d2c4c0

// @f4 0x140d2c580
namespace f4m_140d2c580 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140d2c580(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140d2c580

// @f4 0x140d2c5c0
namespace f4m_140d2c5c0 {
struct SlotPool;
struct SlotList;

void** FUN_140d307e0(SlotPool* pool);
void FUN_140d2bc60(SlotList* list, void** slot);

class PooledQueue
{
public:
    bool FUN_140d2c5c0(void* const* value);
};

// Takes a slot from the pool at +0x800, stores the value in it and links it into the list at +0x200; false when the
// pool is exhausted.
bool PooledQueue::FUN_140d2c5c0(void* const* value)
{
    void** slot = FUN_140d307e0((SlotPool*)((char*)this + 0x800));
    if (!slot)
        return false;
    *slot = *value;
    FUN_140d2bc60((SlotList*)((char*)this + 0x200), slot);
    return true;
}
}   // namespace f4m_140d2c5c0

// @f4 0x140d2c610
namespace f4m_140d2c610 {
struct Object;

struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100[0x400];
    uint8_t unknown500[0x8];
};

void FUN_140d2bd20(uint8_t*, void**);
void** FUN_140d30890(uint8_t*);  // RingQueuePop_140d30890 (src: f4decomp symbol map)

bool FUN_140d2c610(Object* object, void** entry)
{
    void** node;

    node = FUN_140d30890(object->unknown500);
    if (node == NULL)
    {
        return false;
    }
    *node = *entry;
    FUN_140d2bd20(object->unknown100, node);
    return true;
}
}   // namespace f4m_140d2c610

// @f4 0x140d2c660
namespace f4m_140d2c660 {
// src: PC_PDB_2019 0x140d2c660
struct MovieResource {
    void* pTextureSet;
    unsigned int uiQueueFrame;
};

MovieResource* FUN_140d30940(void* apQueue);
void FUN_140d2bde0(void* apQueue, MovieResource* apNode);

struct MovieObjQueue {
    unsigned char pad_0000[0x80];
    unsigned char queued[0x280];
    unsigned char freeList[0x280];

    bool AllocAndProduce(MovieResource const& apObj);
};

bool MovieObjQueue::AllocAndProduce(MovieResource const& apObj) {
    MovieResource* node = FUN_140d30940(freeList);
    if (node == 0) {
        return false;
    }
    *node = apObj;
    FUN_140d2bde0(queued, node);
    return true;
}
}   // namespace f4m_140d2c660

// @f4 0x140d2c6c0
namespace f4m_140d2c6c0 {
extern "C" void* FUN_140d309f0(void* self);
extern "C" void FUN_140d2bea0(void* self, void* param);

extern "C" bool FUN_140d2c6c0(void* self, uint32_t* param)
{
    void* result = FUN_140d309f0((uint8_t*)self + 0xa200);
    if (result == nullptr) {
        return false;
    }
    *(uint32_t*)result = *param;
    FUN_140d2bea0((uint8_t*)self + 0x2000, result);
    return true;
}
}   // namespace f4m_140d2c6c0

// @f4 0x140d2c710
namespace f4m_140d2c710 {
struct ValueQueueOwner {
    uint8_t unknown000[0x100];
    uint8_t queue[0x600];  // 0x100
    uint8_t pool[0x100];   // 0x700
};

uint32_t* FUN_140d30ab0(void* pool);
void FUN_140d2bf70(void* queue, uint32_t* node);

// src: reasoned name (takes a node from the pool, stores the value in it and queues it; false when the pool is empty)
bool QueueValue(ValueQueueOwner* owner, const uint32_t* value)
{
    uint32_t* node = FUN_140d30ab0(owner->pool);
    if (!node)
        return false;
    *node = *value;
    FUN_140d2bf70(owner->queue, node);
    return true;
}
}   // namespace f4m_140d2c710

// @f4 0x140d2c760
namespace f4m_140d2c760 {
struct DshRing_140d30b60;

void* RingQueuePop_140d30b60(DshRing_140d30b60* ring);

struct RefObj_140d2c760 {
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct Slot_140d2c760 {
    RefObj_140d2c760* obj;
};

struct Container_140d2c760 {
    char unk000[0x200];
    char unk200[0x600];
    char ring[8];
};

void FUN_140d2c030(void* queue, Slot_140d2c760* slot);

bool FUN_140d2c760(Container_140d2c760* self, RefObj_140d2c760** source)
{
    Slot_140d2c760* slot = (Slot_140d2c760*)RingQueuePop_140d30b60((DshRing_140d30b60*)self->ring);
    if (slot == 0)
        return false;

    RefObj_140d2c760* incoming = *source;
    RefObj_140d2c760* previous = slot->obj;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        slot->obj = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    FUN_140d2c030(&self->unk200, slot);
    return true;
}
}   // namespace f4m_140d2c760

// @f4 0x140d2c7f0
namespace f4m_140d2c7f0 {
uint64_t FUN_140d30c10(uint64_t);
void FUN_1400acad0(uint64_t, uint64_t);
void FUN_140d2c0f0(uint64_t, uint64_t);

uint8_t FUN_140d2c7f0(int64_t argument1,uint64_t argument2)

{
  int64_t value1;
  
  value1 = FUN_140d30c10((uint64_t)(argument1 + 0x800));
  if (value1 == 0) {
    return 0;
  }
  FUN_1400acad0((uint64_t)(value1),(uint64_t)(argument2));
  FUN_140d2c0f0((uint64_t)(argument1 + 0x200),(uint64_t)(value1));
  return 1;
}
}   // namespace f4m_140d2c7f0

// @f4 0x140d2c860
namespace f4m_140d2c860 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RingQueue_140d2c860;

class Shared_140d2c860
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Slot_140d2c860
{
    Shared_140d2c860* object;
};

struct Owner_140d2c860
{
    bool FUN_140d2c860(Shared_140d2c860** source);

    char pad000[0x200];
    char queue200[0x600];           // 0x200
    char queue800[8];               // 0x800
};

Slot_140d2c860* FUN_140d30cc0(void* queue) throw();
void FUN_140d2c1b0(void* queue, Slot_140d2c860* slot) throw();

bool Owner_140d2c860::FUN_140d2c860(Shared_140d2c860** source)
{
    Slot_140d2c860* slot = FUN_140d30cc0(queue800);
    if (!slot)
        return false;
    Shared_140d2c860* old = slot->object;
    Shared_140d2c860* incoming = *source;
    if (old != incoming) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot->object = incoming;
        if (old) {
            if (AtomicDecrement(&old->refCount) == 0)
                old->Destroy();
        }
    }
    FUN_140d2c1b0(queue200, slot);
    return true;
}
}   // namespace f4m_140d2c860

// @f4 0x140d2c8f0
namespace f4m_140d2c8f0 {
// addr: 0x140d2c8f0
// src: public symbol PC_PDB_2019 0x140d2c8f0
// BSTLocklessQueue::ObjQueueBase<PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::AllocAndProduce

class BSTempEffect_140d2c8f0
{
public:
    virtual ~BSTempEffect_140d2c8f0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long uiRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140d2c8f0
{
public:
    NiPointer_140d2c8f0& operator=(const NiPointer_140d2c8f0& rhs)
    {
        T* old = m_pObject;
        T* p = rhs.m_pObject;
        if (old != p)
        {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

typedef NiPointer_140d2c8f0<BSTempEffect_140d2c8f0> TempEffectPtr_140d2c8f0;

class PtrMultiProdCons_140d2c8f0
{
public:
    TempEffectPtr_140d2c8f0* FUN_140d30d70(); // Next
    void FUN_140d2c270(TempEffectPtr_140d2c8f0* apObj); // Add

    char pad[0x8200];
};

class ObjQueueBase_140d2c8f0
{
public:
    TempEffectPtr_140d2c8f0 Objects[2048];
    PtrMultiProdCons_140d2c8f0 Queued;
    PtrMultiProdCons_140d2c8f0 Free;

    bool FUN_140d2c8f0(const TempEffectPtr_140d2c8f0& apObj);
};

bool ObjQueueBase_140d2c8f0::FUN_140d2c8f0(const TempEffectPtr_140d2c8f0& apObj)
{
    TempEffectPtr_140d2c8f0* pSlot = Free.FUN_140d30d70();
    if (!pSlot)
        return false;
    *pSlot = apObj;
    Queued.FUN_140d2c270(pSlot);
    return true;
}
}   // namespace f4m_140d2c8f0

// @f4 0x140d2c980
namespace f4m_140d2c980 {
struct RefObj_140d2c980 {
    virtual void Dtor();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RingQueue_140d30e30 { char data[0x100]; };
struct List_140d2c340 { char data[0x300]; };
void* RingQueuePop_140d30e30(RingQueue_140d30e30* q);
void FUN_140d2c340(List_140d2c340* list, void* item);

struct Slot_140d2c980 {
    RefObj_140d2c980* ref;
};

struct Owner_140d2c980 {
    char pad0[0x80];
    List_140d2c340 list;
    RingQueue_140d30e30 queue;
};

bool FUN_140d2c980(Owner_140d2c980* self, RefObj_140d2c980** src)
{
    Slot_140d2c980* slot = (Slot_140d2c980*)RingQueuePop_140d30e30(&self->queue);
    if (!slot)
        return false;
    RefObj_140d2c980* old = slot->ref;
    RefObj_140d2c980* nw = *src;
    if (old != nw) {
        if (nw)
            _InterlockedIncrement(&nw->refCount);
        slot->ref = nw;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    FUN_140d2c340(&self->list, slot);
    return true;
}
}   // namespace f4m_140d2c980

// @f4 0x140d2ca10
namespace f4m_140d2ca10 {
extern "C" void* FUN_140d30ee0(void* self);
extern "C" void FUN_140d2c400(void* self, void* item);

struct RefCounted_140d2ca10 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls_140d2ca10 {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool FUN_140d2ca10(Cls_140d2ca10* self, void** value)
{
    void* item = FUN_140d30ee0(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *value;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_140d2ca10*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted_140d2ca10*>(old)->refCount, -1) - 1;
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
    FUN_140d2c400(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace f4m_140d2ca10

// @f4 0x140d2caa0
namespace f4m_140d2caa0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


void* FUN_140d2c4c0(void*, Object2*);
Object2* FUN_140d30f90(void*);

bool FUN_140d2caa0(Object* apArg1, Object3* apArg2)
{
    Object2* result = (Object2*)(FUN_140d30f90(&apArg1->m800));
    if (result == 0)
    {
        return 0;
    }
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value4 = apArg2->m0;
        Object5* value5 = result->m0;
        if (apArg2->m0 != 0)
        {
            void* value2 = apArg2->m0;
            void* value3 = result->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m30);
            value4 = value2;
            value5 = (Object5*)value3;
        }
        result->m0 = (Object5*)value4;
        if (value5 != 0)
        {
            long result2 = _InterlockedDecrement((long*)&value5->m30);
            if ((result2) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    FUN_140d2c4c0(&apArg1->m200, result);
    return true;
}
}   // namespace f4m_140d2caa0

// @f4 0x140d2cc40
namespace f4m_140d2cc40 {
extern "C" long _InterlockedDecrement(volatile long*);

struct GraphManager
{
    volatile long refCount;        // 0x08 (compiler vptr at 0x00)
    virtual void Destroy(int) = 0; // slot 0
};
struct Ptr { GraphManager* p; };
struct Queue { bool FUN_140d319f0(Ptr& out); };
struct CleanupQueue
{
    uint8_t pad[0x80];
    Queue queue;                   // 0x80
    bool CleanNextItem();
};

// src: PC_PDB_2019 0x140d2cc40
bool CleanupQueue::CleanNextItem()
{
    Ptr out = {0};
    bool result = this->queue.FUN_140d319f0(out);
    if (out.p)
    {
        if (_InterlockedDecrement(&out.p->refCount) == 0)
            out.p->Destroy(1);
    }
    return result;
}
}   // namespace f4m_140d2cc40

// @f4 0x140d2cc90
namespace f4m_140d2cc90 {
extern "C" bool FUN_140d31480(void* self, void** out);
extern "C" void FUN_14010ec30(void* self, void* ptr);
extern "C" void* DAT_1458cf080;

extern "C" bool FUN_140d2cc90(void* self)
{
    void* local;
    bool result = FUN_140d31480(reinterpret_cast<uint8_t*>(self) + 0x80, &local);
    if (result) {
        void* p = local;
        FUN_14010ec30(DAT_1458cf080, p);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, int);
            Fn fn = reinterpret_cast<Fn>(vtbl[0]);
            fn(p, 1);
        }
    }
    return result;
}
}   // namespace f4m_140d2cc90

// @f4 0x140d2cdc0
namespace f4m_140d2cdc0 {
extern "C" bool FUN_140d316a0(void* self, void* out);
extern "C" void FUN_1424854f0(void* ptr);
extern "C" void FUN_140d33a00(void* self, void* out);
extern "C" uint32_t DAT_14378e3a8;

struct Cls_140d2cdc0 {
    uint8_t unk00[0x80];
    uint8_t unk80[0x680];
    uint8_t unk700[0x10];
};

struct Buf_140d2cdc0 {
    void* data;
    uint32_t count;
};

extern "C" bool FUN_140d2cdc0(Cls_140d2cdc0* self)
{
    Buf_140d2cdc0 buf;
    buf.data = nullptr;
    buf.count = 0;
    bool ok = FUN_140d316a0(self->unk80, &buf);
    if (ok) {
        uint32_t diff = DAT_14378e3a8 - buf.count;
        if (diff >= 2) {
            FUN_1424854f0(buf.data);
            return ok;
        }
        FUN_140d33a00(self->unk700, &buf);
    }
    return ok;
}
}   // namespace f4m_140d2cdc0

// @f4 0x140d2ceb0
namespace f4m_140d2ceb0 {
struct Object_140d2ceb0;
struct Object2_140d2ceb0;

struct Object_140d2ceb0
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2_140d2ceb0
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Holder_140d2ceb0
{
    Object2_140d2ceb0* ptr;

    void Release()
    {
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
                ptr->unk0(1);
        }
    }
};


unsigned char FUN_140d32380(void*, void*);

int FUN_140d2ceb0(Object_140d2ceb0* apArg1)
{
    Holder_140d2ceb0 tmp;
    tmp.ptr = 0;
    unsigned char result = FUN_140d32380(&apArg1->m80, &tmp);
    tmp.Release();
    return result;
}
}   // namespace f4m_140d2ceb0

// @f4 0x140d2cf00
namespace f4m_140d2cf00 {
struct DshRing_140d30ab0;
void* RingQueuePop_140d30ab0(DshRing_140d30ab0* ring) throw();

struct Table_140d2cf00;
struct Pool_140d2cf00;
struct Source_140d2cf00;
struct Sink_140d2cf00;

bool FUN_140d317d0(Source_140d2cf00* source, uint32_t* value) throw();
bool FUN_140d2d160(Table_140d2cf00* table, uint32_t* value) throw();
void FUN_140d2bf70(Sink_140d2cf00* sink, void* entry) throw();
uint32_t* FUN_140d35050(Pool_140d2cf00* pool) throw();

// Holds the spin lock for its scope.
struct BSAutoLock_140d2cf00
{
    explicit BSAutoLock_140d2cf00(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock_140d2cf00() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Manager_140d2cf00
{
public:
    bool FUN_140d2cf00();

    char pad00[0x80];
    char source[0xe00 - 0x80];              // 0x80
    char table[0x13480 - 0xe00];            // 0xe00
    char sink[0x13a80 - 0x13480];           // 0x13480
    char ring[0x14080 - 0x13a80];           // 0x13a80
    BSSpinLock lock;                        // 0x14080
    char pool[8];                           // 0x14088
};

bool Manager_140d2cf00::FUN_140d2cf00()
{
    uint32_t value = 0;
    bool result = FUN_140d317d0((Source_140d2cf00*)source, &value);
    if (result && !FUN_140d2d160((Table_140d2cf00*)table, &value))
    {
        uint32_t* entry = (uint32_t*)RingQueuePop_140d30ab0((DshRing_140d30ab0*)ring);
        if (entry)
        {
            *entry = value;
            FUN_140d2bf70((Sink_140d2cf00*)sink, entry);
        }
        else
        {
            BSAutoLock_140d2cf00 guard(&lock);
            uint32_t* node = FUN_140d35050((Pool_140d2cf00*)pool);
            if (node)
                *node = value;
        }
    }
    return result;
}
}   // namespace f4m_140d2cf00
