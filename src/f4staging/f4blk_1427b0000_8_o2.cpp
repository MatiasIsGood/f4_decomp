// src/f4staging/f4blk_1427b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <Windows.h>

// @f4 0x1427b80e0
namespace f4m_1427b80e0 {
void FUN_141b41d70(void*);

void* FUN_1427b80e0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b41d70(ptr);
    return apArg1;
}
}   // namespace f4m_1427b80e0

// @f4 0x1427b8100
namespace f4m_1427b8100 {
void FUN_141b41d70(void*, void*);

void* FUN_1427b8100(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    FUN_141b41d70(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1427b8100

// @f4 0x1427b8120
namespace f4m_1427b8120 {
void FUN_141b41ca0(void*);

void* FUN_1427b8120(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_141b41ca0(ptr);
    return apArg1;
}
}   // namespace f4m_1427b8120

// @f4 0x1427b81b0
namespace f4m_1427b81b0 {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void FUN_1427b81b0(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        FUN_141b138c0(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    FUN_141b13890(queue);
}
}   // namespace f4m_1427b81b0

// @f4 0x1427b8310
namespace f4m_1427b8310 {
struct Object;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
    uint8_t pad2509[0xf7];
    unsigned char m2600;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 DAT_145975e20;
extern unsigned char DAT_1430837b8[];
void FUN_141b41e60(void*);
void FUN_141b6d1a0(Object*);
void FUN_141b7dbe0(void*);
void FUN_1427b7380(void*, void*);
void FUN_1427b8e00(void*);
void FUN_1427b9410(void*);

void FUN_1427b8310(Object* apArg1)
{
    apArg1->m0 = DAT_1430837b8;
    Object3* sub2 = (Object3*)&apArg1->m100;
    FUN_1427b9410(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x20;
        do
        {
            FUN_1427b7380(&sub2->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    DAT_145975e20 = cur;
    int cur3 = 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        FUN_141b41e60(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    FUN_1427b8e00(&sub2->m80);
    FUN_141b7dbe0(sub2->m88);
    FUN_141b6d1a0(apArg1);
}
}   // namespace f4m_1427b8310

// @f4 0x1427b83d0
namespace f4m_1427b83d0 {
struct Entry_1427b83d0 {
    char data[0x10];
};
struct Object_1427b83d0 {
    char pad00[0x80];
    char member[8];                 // 80
    void* child;                    // 88
    char pad90[0x2078];
    Entry_1427b83d0 entries[64];    // 2108
};
void FUN_141b41e60(void* member);
void FUN_1427b8e00(void* member);
void FUN_141b7dbe0(void* child);

// Releases the 64 entries at +0x2108 (last first), then the member at +0x80 and the child at +0x88.
void FUN_1427b83d0(Object_1427b83d0* object)
{
    int count = 63;
    Entry_1427b83d0* entry = object->entries + 64;
    do {
        --entry;
        FUN_141b41e60(entry);
    } while (--count >= 0);
    FUN_1427b8e00(object->member);
    FUN_141b7dbe0(object->child);
}
}   // namespace f4m_1427b83d0

// @f4 0x1427b8460
namespace f4m_1427b8460 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void FUN_1427b8e00(NiAVObject* object);
void FUN_141b7dbe0(void* unk8);

void FUN_1427b8460(NiAVObject* object)
{
    FUN_1427b8e00(object);
    FUN_141b7dbe0(object->unk8);
}
}   // namespace f4m_1427b8460

// @f4 0x1427b8480
namespace f4m_1427b8480 {
struct Entry_1427b8480 {
    char data[0x10];
};
struct Object_1427b8480 {
    char pad00[0x2008];
    Entry_1427b8480 entries[64];  // 2008
};
void FUN_141b41e60(void* member);

// Releases the 64 entries at +0x2008, last first.
void FUN_1427b8480(Object_1427b8480* object)
{
    int count = 63;
    Entry_1427b8480* entry = object->entries + 64;
    do {
        --entry;
        FUN_141b41e60(entry);
    } while (--count >= 0);
}
}   // namespace f4m_1427b8480

// @f4 0x1427b84d0
namespace f4m_1427b84d0 {
struct ShaderResource
{
    volatile long references;
};

struct ResourcePointer
{
    ShaderResource* resource;

    ResourcePointer& FUN_1427b84d0(ShaderResource* replacement);
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1427acfe0(ShaderResource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, uint32_t options);

ResourcePointer& ResourcePointer::FUN_1427b84d0(ShaderResource* replacement)
{
    ShaderResource* previous = resource;
    if (replacement != previous)
    {
        if (replacement)
        {
            _InterlockedIncrement(&replacement->references);
        }
        resource = replacement;

        if (previous && !_InterlockedDecrement(&previous->references))
        {
            FUN_1427acfe0(previous);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return *this;
}
}   // namespace f4m_1427b84d0

// @f4 0x1427b8540
namespace f4m_1427b8540 {
void FUN_141b41ed0(void*, void*);

void* FUN_1427b8540(void* apArg1, void* apArg2)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(apArg2) + 8;
    FUN_141b41ed0(ptr1, ptr2);
    return apArg1;
}
}   // namespace f4m_1427b8540

// @f4 0x1427b86c0
namespace f4m_1427b86c0 {
// The engine heap manager (an incomplete type: only its address is taken).
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* block, bool aligned);

struct PooledObject
{
    uint64_t unk00;

    void FUN_1427b8310();
    PooledObject* FUN_1427b86c0(uint32_t flags);
};

// Deleting destructor: runs the destructor, then frees the block to the engine heap when flags has 0x1 set.
PooledObject* PooledObject::FUN_1427b86c0(uint32_t flags)
{
    FUN_1427b8310();
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1427b86c0

// @f4 0x1427b8720
namespace f4m_1427b8720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1427b8720(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1427b8720

// @f4 0x1427b8790
namespace f4m_1427b8790 {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* FUN_141b41ed0(void* destination, void* source, Heap* heap);

void* FUN_1427b8790(uint8_t* begin, uint8_t* node, Heap* heap)
{
    void* target = ((Node*)node)->target;
    FUN_141b41ed0(&heap->unknown008, &((Storage*)begin)->entries[(uint32_t)((node - begin - 0x400) >> 6)], heap);
    ((Node*)node)->target = nullptr;
    return target;
}
}   // namespace f4m_1427b8790

// @f4 0x1427b87e0
namespace f4m_1427b87e0 {
struct _1427b87e0_VolInt {
    volatile long v;
    _1427b87e0_VolInt() {}
    explicit _1427b87e0_VolInt(long x) : v(x) {}
};

static __forceinline long _1427b87e0_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _1427b87e0_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_1427b8890(_1427b87e0_Lock* self, void* arg);
}


struct _1427b87e0_Lock {
    _1427b87e0_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _1427b87e0_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _1427b87e0_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_1427b87e0(void* arg);
};


void _1427b87e0_Lock::WithReadLock_1427b87e0(void* arg) {
    LockRead();
    FUN_1427b8890(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_1427b87e0

// @f4 0x1427b8890
namespace f4m_1427b8890 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436cb108;

Entry** FUN_1427bb3b0(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_1427b8890(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_1427bb3b0(a_map, a_key, &DAT_1436cb108);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436cb108 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_1427b8890

// @f4 0x1427b8910
namespace f4m_1427b8910 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void FUN_1427b8910(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace f4m_1427b8910

// @f4 0x1427b89a0
namespace f4m_1427b89a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void FUN_1427b89a0(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_1427b89a0

// @f4 0x1427b8a20
namespace f4m_1427b8a20 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** FUN_1427bb0a0(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t FUN_1427b8a20(PointerBlockPool* pool, void* const* value)
{
    void** slot = FUN_1427bb0a0(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_1427b8a20

// @f4 0x1427b8a50
namespace f4m_1427b8a50 {
struct LockFreeQueue_1427b8a50 {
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

    void FUN_1427b8a50(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1427b8a50::FUN_1427b8a50(void* item) {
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
}   // namespace f4m_1427b8a50

// @f4 0x1427b8b60
namespace f4m_1427b8b60 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1427b8b60(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1427b8b60

// @f4 0x1427b8bd0
namespace f4m_1427b8bd0 {
// The record whose member at +0x20 is handed on.
struct Recordb8bd0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Contextb8bd0
{
	void* m_value;  // 00

	~Contextb8bd0() {}
};

void FUN_1427b6540(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void FUN_1427b8bd0(Contextb8bd0 a_context, void* a_first, void* a_second, void* a_third, Recordb8bd0* a_record)
{
	FUN_1427b6540(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace f4m_1427b8bd0

// @f4 0x1427b8c10
namespace f4m_1427b8c10 {
struct EntryNode_1427b8c10 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_1427b8c10* apEntry);
extern "C" void FUN_140005320(void* apQueue, EntryNode_1427b8c10* apEntry);

struct QueueSlot_1427b8c10 {
    EntryNode_1427b8c10* pHead;
    EntryNode_1427b8c10** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1427b8c10* apEntry) {
        FUN_140005320(this, apEntry);
    }
};

struct BucketQueue_1427b8c10 {
    QueueSlot_1427b8c10 Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1427b8c10* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1427b8c10 {
    uint64_t aHeader[1216];
    BucketQueue_1427b8c10 CancelQueue;

    void CancelEntry(EntryNode_1427b8c10* apEntry);
};

// src: PC_PDB_2019 0x1427b8c10
void EntryDBBase_1427b8c10::CancelEntry(EntryNode_1427b8c10* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1427b8c10

// @f4 0x1427b8c60
namespace f4m_1427b8c60 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_1427b9410(void*);

void FUN_1427b8c60(Object* apArg1)
{
    FUN_1427b9410(&apArg1->m100);
}
}   // namespace f4m_1427b8c60

// @f4 0x1427b8c70
namespace f4m_1427b8c70 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_1427b8c70(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1427b8c70

// @f4 0x1427b8dc0
namespace f4m_1427b8dc0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_1427b8dc0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1427b8dc0

// @f4 0x1427b8e00
namespace f4m_1427b8e00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_1427b8e00(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1427b8e00

// @f4 0x1427b8ec0
namespace f4m_1427b8ec0 {
// FUN_1427b8ec0: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1427b8ec0(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_1427b8ec0(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1427b8ec0
