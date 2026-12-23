// src/f4staging/f4blk_141710000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <Windows.h>
#include "BSTArray.h"

// @f4 0x141715020
namespace f4m_141715020 {
struct RefObject {
    char pad[0x30];
    volatile long refCount;
};

struct RefArray {
    char pad[0x30];
    uint32_t count;
};

RefObject** FUN_1417171b0(RefArray* array);

uint32_t FUN_141715020(RefArray* array, RefObject** source)
{
    RefObject** slot = FUN_1417171b0(array);
    if (slot) {
        *slot = *source;
        RefObject* object = *source;
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        *slot = object;
    }
    return array->count - 1;
}
}   // namespace f4m_141715020

// @f4 0x141715060
namespace f4m_141715060 {
// FUN_141715060: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void FUN_1417169c0(void* object, void* argument);
extern __declspec(thread) int DAT_146a8c9c0;

void FUN_141715060(char* object, void* argument)
{
    int previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x73;
    FUN_1417169c0(object + 0x80, argument);
    DAT_146a8c9c0 = previous;
}
}   // namespace f4m_141715060

// @f4 0x1417150b0
namespace f4m_1417150b0 {
struct LockFreeQueue_1417150b0 {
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

    void FUN_1417150b0(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue_1417150b0::FUN_1417150b0(void* item) {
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
}   // namespace f4m_1417150b0

// @f4 0x141715170
namespace f4m_141715170 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_141715170();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141715170()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 1);
}
}   // namespace f4m_141715170

// @f4 0x1417151b0
namespace f4m_1417151b0 {
extern "C" void* FUN_141716010(void* self);
extern "C" void FUN_1417150b0(void* self, void* item);

struct RefCounted_1417151b0 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Cls_1417151b0 {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool FUN_1417151b0(Cls_1417151b0* self, void** value)
{
    void* item = FUN_141716010(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *value;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1417151b0*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted_1417151b0*>(old)->refCount, -1) - 1;
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(old, 1);
            }
        }
    }
    FUN_1417150b0(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace f4m_1417151b0

// @f4 0x141715250
namespace f4m_141715250 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141715250(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141715250

// @f4 0x1417152a0
namespace f4m_1417152a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1417152a0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1417152a0

// @f4 0x141715370
namespace f4m_141715370 {
extern void* DAT_145fff088;

void FUN_141ca3420(void* manager, void* item, void* extra);

struct Object_141715370 {
    char unk000[0x158];
    void* item;      // 158
    char unk160[0x43];
    bool disabled;   // 1a3
};

// src: reasoned; FUN_141ca3420 on the global manager with the +0x158 item unless disabled. Name unknown.
void FUN_141715370(const Object_141715370* object)
{
    if (!object->disabled) {
        FUN_141ca3420(DAT_145fff088, object->item, 0);
    }
}
}   // namespace f4m_141715370

// @f4 0x1417153a0
namespace f4m_1417153a0 {
extern void* DAT_145fff088;
void FUN_141ca3420(void*, void*, int);

void FUN_1417153a0(void* apArg1)
{
    FUN_141ca3420(DAT_145fff088, apArg1, 0);
}
}   // namespace f4m_1417153a0

// @f4 0x1417153c0
namespace f4m_1417153c0 {
struct Object_1417153c0;
struct Object2_1417153c0;

struct Object_1417153c0
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2_1417153c0
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Holder_1417153c0
{
    Object2_1417153c0* ptr;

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


unsigned char FUN_1417166e0(void*, void*);

int FUN_1417153c0(Object_1417153c0* apArg1)
{
    Holder_1417153c0 tmp;
    tmp.ptr = 0;
    unsigned char result = FUN_1417166e0(&apArg1->m80, &tmp);
    tmp.Release();
    return result;
}
}   // namespace f4m_1417153c0

// @f4 0x1417154a0
namespace f4m_1417154a0 {
struct RefObj_1417154a0 {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem_1417154a0 {
    RefObj_1417154a0* ptr;
    ~QueueElem_1417154a0() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_1417154a0 {
    QueueElem_1417154a0 items[256];
    QueuePage_1417154a0* next;
};

struct PagedQueue_1417154a0 {
    QueuePage_1417154a0* headPage;
    QueuePage_1417154a0** tailNextPtr;
    QueuePage_1417154a0* tailPage;
    QueuePage_1417154a0* freePages;
    QueueElem_1417154a0* writePtr;
    QueueElem_1417154a0* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_1417154a0* queue, QueuePage_1417154a0* page);

inline void PagedQueue_1417154a0::ReleaseHeadPage(bool freeMem) {
    QueuePage_1417154a0* next = headPage->next;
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_1417154a0(PagedQueue_1417154a0* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_1417154a0();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
            QueuePage_1417154a0* next = q->freePages->next;
            FUN_141b137e0(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace f4m_1417154a0

// @f4 0x1417155f0
namespace f4m_1417155f0 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_1417155f0(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1417155f0

// @f4 0x141715630
namespace f4m_141715630 {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class RefObjectCountAt30
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         unk08;       // 08
	void*         unk10;       // 10
	void*         unk18;       // 18
	void*         unk20;       // 20
	void*         unk28;       // 28
	volatile long m_refCount;  // 30
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<RefObjectCountAt30> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30_141715630;

void FUN_141716ec0(PointerQueueEB30_141715630* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; FUN_141715630 drops the front entry.
struct PointerQueueEB30_141715630
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<RefObjectCountAt30>* m_front;      // 28
	int                     m_count;      // 30

	void FUN_141715630(bool a_arg);
};

void PointerQueueEB30_141715630::FUN_141715630(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		FUN_141716ec0(this, a_arg);
	}
	--m_count;
}
}   // namespace f4m_141715630

// @f4 0x141715710
namespace f4m_141715710 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141715710(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141715710

// @f4 0x141715750
namespace f4m_141715750 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141715750(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141715750

// @f4 0x1417157a0
namespace f4m_1417157a0 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_1417157a0 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_1417157a0() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Member_FUN_141713670
{
public:
    ~Member_FUN_141713670() throw();
    char pad[0x28];
};

class Holder_1417157a0
{
public:
    void FUN_1417157a0();

    char pad00[0x10];
    Member_FUN_141713670 member;            // 0x10
    BSTArray_1417157a0<void*> entries;      // 0x38
};

extern Holder_1417157a0* DAT_145b03590;

void Holder_1417157a0::FUN_1417157a0()
{
    this->Holder_1417157a0::~Holder_1417157a0();
    DAT_145b03590 = 0;
}
}   // namespace f4m_1417157a0

// @f4 0x141715830
namespace f4m_141715830 {
class BSFixedString;
void FUN_141b41e60(BSFixedString* str) throw();

class BSFixedString
{
public:
    ~BSFixedString() throw() { FUN_141b41e60(this); }

    const char* data;  // 00
};

// Reference counts share one word: the low half counts references, the high half must be non-zero to count.
class SharedBlock141715830
{
public:
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void DeleteThis() throw() = 0;

    union {
        long counts;  // 08
        struct {
            uint16_t references;  // 08
            uint16_t holders;     // 0A
        };
    };
};

class SharedRef141715830
{
public:
    ~SharedRef141715830() throw()
    {
        SharedBlock141715830* shared = block;
        if (shared && shared->holders != 0) {
            long old;
            long now;
            do {
                old = shared->counts;
                now = ((old - 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&shared->counts, now, old) != old);
            if (static_cast<uint16_t>(now) == 0)
                shared->DeleteThis();
        }
    }

    SharedBlock141715830* block;  // 00
};

class NamedSharedEntry141715830
{
public:
    ~NamedSharedEntry141715830() throw();

    BSFixedString name;          // 00
    SharedRef141715830 shared;   // 08
    void* cached;                // 10
};

// src: reasoned name (destructor: clears the cached pointer, releases the shared block, then the name)
NamedSharedEntry141715830::~NamedSharedEntry141715830() throw()
{
    cached = 0;
}
}   // namespace f4m_141715830

// @f4 0x141715890
namespace f4m_141715890 {
// Does nothing (an empty override or callback).
void FUN_141715890()
{
}
}   // namespace f4m_141715890

// @f4 0x1417158a0
namespace f4m_1417158a0 {
// FUN_1417158a0: QueuedSubBehaviorHandles, virtual function slot 13: drops the held behaviour
// graph reference.

struct BehaviorGraphRef
{
    virtual void DeleteThis(unsigned int a_flags);

    unsigned char pad08[0x28];
    long refCount;
};

struct QueuedSubBehaviorHandles
{
    void FUN_1417158a0();

    unsigned char pad00[0xe0];
    BehaviorGraphRef* graph;
};

void QueuedSubBehaviorHandles::FUN_1417158a0()
{
    BehaviorGraphRef* held = graph;
    if (held) {
        graph = 0;
        if (_InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }
}
}   // namespace f4m_1417158a0

// @f4 0x1417158d0
namespace f4m_1417158d0 {
void** FUN_1417158d0(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_1417158d0

// @f4 0x141715900
namespace f4m_141715900 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_141715900(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_141715900

// @f4 0x141715930
namespace f4m_141715930 {
class BSSubBehaviorGraphSingletonData;

void FUN_141715930(BSSubBehaviorGraphSingletonData*)
{
}
}   // namespace f4m_141715930

// @f4 0x141715940
namespace f4m_141715940 {
class BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask;

void FUN_141715940(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask*)
{
}
}   // namespace f4m_141715940

// @f4 0x141715950
namespace f4m_141715950 {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};

void FUN_1417150b0(void*);

void FUN_141715950(Object* apArg1)
{
    FUN_1417150b0(&apArg1->m800);
}
}   // namespace f4m_141715950

// @f4 0x141715960
namespace f4m_141715960 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_141711ef0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_141711ef0(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_141715960(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_141715960

// @f4 0x1417159c0
namespace f4m_1417159c0 {
extern "C" void FUN_141b41ed0(void* self, void* ptr);
extern "C" void FUN_1416f9220(void* self, void* ptr);

extern "C" void FUN_1417159c0(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        FUN_141b41ed0(r8, ptr);
        FUN_1416f9220(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_1417159c0

// @f4 0x141715a00
namespace f4m_141715a00 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141715a00(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141715a00(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_141715a00

// @f4 0x141715a60
namespace f4m_141715a60 {
// FUN_141715a60: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141715a60
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141711ef0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_141715a60(void* const& a_key, void* a_value);
};

void Table_141715a60::FUN_141715a60(void* const& a_key, void* a_value)
{
	Table_141715a60* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_141711ef0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141715a60

// @f4 0x141715ac0
namespace f4m_141715ac0 {
extern "C" void FUN_141b41ed0(void* self, void* ptr);
extern "C" void FUN_1416f9220(void* self, void* ptr);

extern "C" void FUN_141715ac0(void* self, void** ptrPtr, void* r8, void* r9)
{
    void* ptr = *ptrPtr;
    if (ptr != nullptr) {
        FUN_141b41ed0(r8, ptr);
        FUN_1416f9220(r9, reinterpret_cast<uint8_t*>(*ptrPtr) + 8);
    }
}
}   // namespace f4m_141715ac0

// @f4 0x141715b10
namespace f4m_141715b10 {
// Returns the string "DeferredDeleter:BSSubBehaviorGraphSingletonData".  src: STRING "DeferredDeleter:BSSubBehaviorGraphSingletonData"
const char* GetDeferredDeleterBSSubBehaviorGraphSingletonDataName()
{
    return "DeferredDeleter:BSSubBehaviorGraphSingletonData";
}
}   // namespace f4m_141715b10

// @f4 0x141715b20
namespace f4m_141715b20 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_141715b20(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_141715b20(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141715b20

// @f4 0x141715b80
namespace f4m_141715b80 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<hkbAnimationBindingWithTriggers,BSTSmartPointerHavokRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerHkbAnimationBindingWithTriggersBSTSmartPointerHavokRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141715b80

// @f4 0x141715c20
namespace f4m_141715c20 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool FUN_141715c20() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::FUN_141715c20() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace f4m_141715c20

// @f4 0x141715c60
namespace f4m_141715c60 {
// Always false (a trivial override).
bool FUN_141715c60()
{
    return false;
}
}   // namespace f4m_141715c60

// @f4 0x141715c70
namespace f4m_141715c70 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_141715c70(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_141715c70

// @f4 0x141715cb0
namespace f4m_141715cb0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141715cb0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141715cb0

// @f4 0x141715d40
namespace f4m_141715d40 {
extern unsigned char DAT_145b047f0[];
extern void* DAT_145b04780;
void* FUN_141712e20(void*);

void FUN_141715d40()
{
    if (DAT_145b04780 == 0)
    {
        DAT_145b04780 = FUN_141712e20(DAT_145b047f0);
    }
}
}   // namespace f4m_141715d40

// @f4 0x141715d70
namespace f4m_141715d70 {
extern unsigned char DAT_145b04790[];
extern void* DAT_145b03590;
void* FUN_1417108b0(void*);

void FUN_141715d70()
{
    if (DAT_145b03590 == 0)
    {
        DAT_145b03590 = FUN_1417108b0(DAT_145b04790);
    }
}
}   // namespace f4m_141715d70

// @f4 0x141715da0
namespace f4m_141715da0 {
extern unsigned char DAT_145b047f0[];
extern void* DAT_145b04780;
void* FUN_141712e20(void*);

void FUN_141715da0()
{
    if (DAT_145b04780 == 0)
    {
        DAT_145b04780 = FUN_141712e20(DAT_145b047f0);
    }
}
}   // namespace f4m_141715da0

// @f4 0x141715dd0
namespace f4m_141715dd0 {
extern unsigned char DAT_145b04790[];
extern void* DAT_145b03590;
void* FUN_1417108b0(void*);

void FUN_141715dd0()
{
    if (DAT_145b03590 == 0)
    {
        DAT_145b03590 = FUN_1417108b0(DAT_145b04790);
    }
}
}   // namespace f4m_141715dd0

// @f4 0x141715e00
namespace f4m_141715e00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141715e00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141715e00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 1);
}
}   // namespace f4m_141715e00

// @f4 0x141715e80
namespace f4m_141715e80 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_141715e80() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_141715e80() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_141715e80

// @f4 0x141715eb0
namespace f4m_141715eb0 {
// src: reasoned; a stub that reports no value.
int FUN_141715eb0()
{
    return 0;
}
}   // namespace f4m_141715eb0

// @f4 0x141715ec0
namespace f4m_141715ec0 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_141715ec0() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_141715ec0() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_141715ec0

// @f4 0x141715ef0
namespace f4m_141715ef0 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b04780;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141715ef0() {
    if (DAT_145b04780) {
        DAT_145b04780->Destroy(false);
        DAT_145b04780 = nullptr;
    }
}
}   // namespace f4m_141715ef0

// @f4 0x141715f80
namespace f4m_141715f80 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b04780;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_141715f80() {
    if (DAT_145b04780) {
        DAT_145b04780->Destroy(false);
        DAT_145b04780 = nullptr;
    }
}
}   // namespace f4m_141715f80
