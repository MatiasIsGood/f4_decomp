// src/f4staging/f4blk_140f10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f18070
namespace f4m_140f18070 {
void FUN_140f18090(void* apThis);

void* FUN_140f18070(void* apThis)
{
	FUN_140f18090(apThis);
	return apThis;
}
}   // namespace f4m_140f18070

// @f4 0x140f18260
namespace f4m_140f18260 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x4000];
    uint32_t count4000;
    char unknown4004[0x7c];
    uint32_t count4080;
    char unknown4084[0x7c];
    uint32_t count4100;
    char unknown4104[0x7c];
    uint32_t count4180;

    Buffers* FUN_140f18260();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_140f18260()
{
    memset(data, 0, sizeof(data));
    count4000 = 0;
    count4100 = 0;
    count4080 = 0;
    count4180 = 0;
    return this;
}
}   // namespace f4m_140f18260

// @f4 0x140f182b0
namespace f4m_140f182b0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned char u20;
	unsigned char u21;
	unsigned char u22;
};

void FUN_141b10d00(void*);

Object* FUN_140f182b0(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	FUN_141b10d00(&apThis->k18);
	apThis->u21 = (unsigned char)((unsigned char)auiArg2);
	apThis->u20 = 0;
	apThis->u22 = (unsigned char)((unsigned char)auiArg1);
	return apThis;
}
}   // namespace f4m_140f182b0

// @f4 0x140f18400
namespace f4m_140f18400 {
// BSPrecisionTimer::fFrequencyMS  // src: PDB 1.10.155
extern float DAT_143845850;

// LowListIndex static state  // src: PDB 1.10.155
extern float DAT_145ac8e94;         // Hour
extern float DAT_145ac8e98;         // Delta
extern unsigned char DAT_145ac8e9c; // bSleeping
extern unsigned char DAT_145ac8e9d; // bTimeout
extern long DAT_145ac8ec4;          // Active
extern unsigned __int64 DAT_145ac92f0; // Timer.iStartTime
extern unsigned __int64 DAT_145ac92f8; // Timer.iTargetTime
extern unsigned DAT_145ac9300;      // Timer.uiUpdateCount
extern unsigned char DAT_145ac9304; // Timer.bStopped
extern unsigned DAT_145ac9308;      // Wrapper.Index.Value
extern unsigned DAT_145ac930c;      // Wrapper.Start
extern unsigned DAT_145ac9310;      // Wrapper.Count
extern unsigned __int64 DAT_145ac9318; // StartEvent.hEvent

// BSPrecisionTimer::GetTimer  // src: PDB 1.10.155
unsigned __int64 FUN_141b158f0(void);

extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

// LowListIndex::LowListIndex  // src: PDB 1.10.155
char* FUN_140f18400(char* thisPtr, float aTimeout, float aHour, bool aSleeping, float aDelta, unsigned int aCount)
{
    DAT_145ac9300 = 0;
    DAT_145ac9304 = 0;
    DAT_145ac92f0 = FUN_141b158f0();
    DAT_145ac92f8 = (__int64)(float)(DAT_143845850 * aTimeout);
    _InterlockedIncrement(&DAT_145ac8ec4);

    unsigned int start = DAT_145ac930c;
    DAT_145ac8e94 = aHour;
    DAT_145ac8e98 = aDelta;
    if (DAT_145ac930c >= aCount)
        start = 0;
    DAT_145ac9310 = aCount;
    DAT_145ac9308 = 0;
    DAT_145ac8e9c = aSleeping;
    DAT_145ac8e9d = 0;
    DAT_145ac930c = start;
    SetEvent((void*)DAT_145ac9318);
    return thisPtr;
}
}   // namespace f4m_140f18400

// @f4 0x140f184d0
namespace f4m_140f184d0 {
extern long DAT_145ac8ec4;
extern HANDLE DAT_145ac9318;

void* FUN_140f184d0(void* object)
{
    InterlockedIncrement(&DAT_145ac8ec4);
    WaitForSingleObjectEx(DAT_145ac9318, 0xffffffff, FALSE);
    return object;
}
}   // namespace f4m_140f184d0

// @f4 0x140f18640
namespace f4m_140f18640 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140f18640();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f18640()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f18640

// @f4 0x140f18670
namespace f4m_140f18670 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140f18670();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f18670()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f18670

// @f4 0x140f186a0
namespace f4m_140f186a0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140f186a0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140f186a0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140f186a0

// @f4 0x140f18740
namespace f4m_140f18740 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_140f18740(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_140f18740(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_140f18740

// @f4 0x140f187e0
namespace f4m_140f187e0 {
// Memory manager state used by the block deallocator.
extern unsigned char DAT_1438cc980[];  // MemoryManager singleton storage
extern unsigned int DAT_1438cce00;     // allocator initialization fence

void FUN_141b0f450(void* apManager, unsigned int* apInitFence);
void FUN_141b0f2e0(void* apManager, void* apBlock, bool abFree);

// BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> stored in each node.  // src: PDB 1.10.155
struct BSSimpleListItem  // src: PDB 1.10.155
{
    unsigned int iBits;
};

// Singly linked list node holding one pointer handle.  // src: PDB 1.10.155
struct BSSimpleList  // src: PDB 1.10.155
{
    BSSimpleListItem m_item;
    BSSimpleList* m_pkNext;
};

// Destroys the chain hanging off the head node and clears the head's item.
void FUN_140f187e0(BSSimpleList* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = nullptr;

        BSSimpleList* pNode = apList->m_pkNext;
        if (pNode)
        {
            FUN_140f187e0(pNode);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, pNode, false);
        }

        apList->m_pkNext = pNext;
    }

    apList->m_item.iBits = 0;
}
}   // namespace f4m_140f187e0

// @f4 0x140f18880
namespace f4m_140f18880 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140f18880();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f18880()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f18880

// @f4 0x140f188b0
namespace f4m_140f188b0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140f188b0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f188b0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f188b0

// @f4 0x140f188e0
namespace f4m_140f188e0 {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct Reference_140f188e0
{
    uint8_t           unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
};

struct Item_140f188e0
{
    Reference_140f188e0* reference; // 0x00
    uint64_t             unk08;
};

void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

struct Array_140f188e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_140f188e0();
};

// Destructor: releases every item's reference and frees the storage.
void Array_140f188e0::FUN_140f188e0()
{
    if (data)
    {
        Item_140f188e0* item = static_cast<Item_140f188e0*>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (item->reference)
                {
                    BSHandleRefObject* counted = &item->reference->handleRef;
                    if (((_InterlockedExchangeAdd(&counted->refCount, -1) - 1) & 0x3FF) == 0)
                    {
                        counted->DeleteThis();
                    }
                }
                ++item;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140f188e0

// @f4 0x140f18960
namespace f4m_140f18960 {
struct ProcessListJobs_MFJobData;  // ProcessListJobs::MFJobData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<ProcessListJobs::MFJobData, BSTArrayHeapAllocator>
struct ProcessListJobs_MFJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140f18960();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ProcessListJobs_MFJobDataArray::FUN_140f18960()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140f18960

// @f4 0x140f189a0
namespace f4m_140f189a0 {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void FUN_140f1aa10(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void FUN_141b10fc0(BSTArrayBase* apThis);
void FUN_141b11250(BSTArrayHeapAllocator* apThis);

void FUN_140f189a0(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		FUN_140f1aa10(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	FUN_141b10fc0(&apThis->kBase);
	FUN_141b11250(&apThis->kAlloc);
}
}   // namespace f4m_140f189a0

// @f4 0x140f189e0
namespace f4m_140f189e0 {
struct Counted_140f189e0
{
    virtual ~Counted_140f189e0();

    volatile long refCount; // 0x08
};

void FUN_141b10fc0(BSTArrayBase* base);               // destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // destructor

// An array of counted pointers.
struct Array_140f189e0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void FUN_140f189e0();
};

// Destructor: releases every element and frees the storage.
void Array_140f189e0::FUN_140f189e0()
{
    if (data)
    {
        Counted_140f189e0** element = static_cast<Counted_140f189e0**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
            Counted_140f189e0* object = *element;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
            {
                delete object;
            }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140f189e0

// @f4 0x140f18ae0
namespace f4m_140f18ae0 {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140f18ae0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140f18ae0

// @f4 0x140f18c70
namespace f4m_140f18c70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140f18c70();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140f18c70()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140f18c70

// @f4 0x140f18cf0
namespace f4m_140f18cf0 {
struct StringEntry140f18cf0 {
    volatile long refCount;
};

struct RefCounted140f18cf0 {
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

struct Holder140f18cf0 {
    void* unk00;
    RefCounted140f18cf0* object;
    StringEntry140f18cf0* entry;
};

void FUN_14000da30(StringEntry140f18cf0* entry, uint32_t flags);

// Drops the holder's references to its string entry and its object.
void FUN_140f18cf0(Holder140f18cf0* holder)
{
    StringEntry140f18cf0* entry = holder->entry;
    if (entry && _InterlockedDecrement(&entry->refCount) == 0)
        FUN_14000da30(entry, 1);
    RefCounted140f18cf0* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
}
}   // namespace f4m_140f18cf0

// @f4 0x140f18d80
namespace f4m_140f18d80 {
// Holds a locked BSSpinLock pointer; assigning a different lock locks the new one and releases the old one.
struct LockRef_140f18d80
{
    LockRef_140f18d80* FUN_140f18d80(BSSpinLock* newLock);

    BSSpinLock* lock;
};

LockRef_140f18d80* LockRef_140f18d80::FUN_140f18d80(BSSpinLock* newLock)
{
    if (newLock != lock)
    {
        newLock->Lock();
        if (lock)
            lock->Unlock();
        lock = newLock;
    }
    return this;
}
}   // namespace f4m_140f18d80
