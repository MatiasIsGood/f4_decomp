// src/f4staging/f4blk_1420f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1420f3020
namespace f4m_1420f3020 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkApplyColorUpdateEventPtrArray& array, BSTEventSinkApplyColorUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkApplyColorUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1420f3020

// @f4 0x1420f3070
namespace f4m_1420f3070 {
extern unsigned char DAT_146577e00[];
extern void* DAT_146577df0;
void* FUN_1420f33c0(void*, void*);

void FUN_1420f3070(void* apArg1)
{
    if (DAT_146577df0 == 0)
    {
        DAT_146577df0 = FUN_1420f33c0(DAT_146577e00, apArg1);
    }
}
}   // namespace f4m_1420f3070

// @f4 0x1420f30a0
namespace f4m_1420f30a0 {
extern unsigned char DAT_146577e00[];
extern void* DAT_146577df0;
void* FUN_1420f33c0(void*, void*);

void FUN_1420f30a0(void* apArg1)
{
    if (DAT_146577df0 == 0)
    {
        DAT_146577df0 = FUN_1420f33c0(DAT_146577e00, apArg1);
    }
}
}   // namespace f4m_1420f30a0

// @f4 0x1420f30d0
namespace f4m_1420f30d0 {
// Private type for FUN_1420f30d0 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_1420f30d0(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_1420f30d0

// @f4 0x1420f3130
namespace f4m_1420f3130 {
// A BSTArray of pointers.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool FUN_1420f3130(void* const& item) const;
};

// Returns whether the array holds the given pointer.
bool PointerArray::FUN_1420f3130(void* const& item) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<void**>(data)[i] == item)
        {
            index = static_cast<int>(i);
        }
    }
    return index != -1;
}
}   // namespace f4m_1420f3130

// @f4 0x1420f3190
namespace f4m_1420f3190 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_146577df0;
extern Owner* DAT_1458cec18;
extern Pool DAT_146577e00;
Owner* FUN_1420f33c0(Pool* pool, Part* part);
void FUN_1420f3e40(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_1420f3190(Item* item)
{
    if (!DAT_146577df0)
        DAT_146577df0 = FUN_1420f33c0(&DAT_146577e00, &DAT_1458cec18->part);
    FUN_1420f3e40(&DAT_146577df0->part, item);
}
}   // namespace f4m_1420f3190

// @f4 0x1420f3250
namespace f4m_1420f3250 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1420f3250: construct the array allocator and base, then return it.
void* FUN_1420f3250(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1420f3250

// @f4 0x1420f32a0
namespace f4m_1420f32a0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1420F32A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1420F32A0();
};

// Starts unlocked with empty lists.
LockedLists1420F32A0::LockedLists1420F32A0() : flag(false)
{
}
}   // namespace f4m_1420f32a0

// @f4 0x1420f3310
namespace f4m_1420f3310 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1420f3310(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1420f3310

// @f4 0x1420f3590
namespace f4m_1420f3590 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1420f3590();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkApplyColorUpdateEventPtrArray::FUN_1420f3590()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1420f3590

// @f4 0x1420f3600
namespace f4m_1420f3600 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_1420f3600(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_1420f3600

// @f4 0x1420f36a0
namespace f4m_1420f36a0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_1420f36a0 {
    uint32_t data[5];
};

struct Page_1420f36a0 {
    Item_1420f36a0 items[32];
    Page_1420f36a0* next;
};

struct ChunkQueue_1420f36a0 {
    uint64_t unk00;
    Page_1420f36a0* head;
    Page_1420f36a0** tailNext;
    Page_1420f36a0* tail;
    Page_1420f36a0* freeList;
    Item_1420f36a0* headPtr;
    Item_1420f36a0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1420f36a0* cur, Page_1420f36a0* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        FUN_141b138c0(this, cur);
        head = next;
    }

    ~ChunkQueue_1420f36a0();
};

// Drains remaining 20-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1420f36a0::~ChunkQueue_1420f36a0() {
    while (count != 0) {
        Page_1420f36a0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page_1420f36a0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1420f36a0

// @f4 0x1420f37f0
namespace f4m_1420f37f0 {
struct RegisteredObject1420f37f0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_1420f3600(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_146577df0;

void FUN_1420f37f0(RegisteredObject1420f37f0* self)
{
    FUN_1420f3600(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_146577df0 = nullptr;
}
}   // namespace f4m_1420f37f0

// @f4 0x1420f38e0
namespace f4m_1420f38e0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct ApplyColorUpdateEvent;

// src: RTTI (BSTEventSink<ApplyColorUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_1420f38e0(unsigned int flags);
};

template <>
void* BSTEventSink<ApplyColorUpdateEvent>::FUN_1420f38e0(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1420f38e0

// @f4 0x1420f3930
namespace f4m_1420f3930 {
// Deleting destructor of the global apply-color-update event source: tears down the source's sink lists, clears the
// singleton pointer and frees the object when asked to.  src: RTTI (vtable names)

struct MemoryManager
{
	void FUN_141b0f450(int32_t* a_state);
	void FUN_141b0f2e0(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

extern void* DAT_146577df0;  // the singleton instance

template <class T>
struct BSTSingletonSDM
{
	BSTSingletonSDM() { DAT_146577df0 = static_cast<T*>(this); }
	~BSTSingletonSDM() { DAT_146577df0 = 0; }

	bool unk00;  // 00
};

template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
};

// The event source's lock and sink lists; FUN_1420f3600 releases them.
struct EventSourceData
{
	EventSourceData() {}
	~EventSourceData() { FUN_1420f3600(); }

	void FUN_1420f3600() throw();

	uint64_t lock;      // 00
	uint64_t unk08;     // 08
};

struct ApplyColorUpdateEvent;

class BSTGlobalEvent
{
public:
	struct KillSDMEvent;

	template <class T>
	class EventSource;
};

template <class T>
class BSTGlobalEvent::EventSource : public BSTSingletonSDM<EventSource<T> >, public BSTEventSink<KillSDMEvent>
{
public:
	EventSource() {}

	static void operator delete(void* a_memory)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		DAT_1438cc980.FUN_141b0f2e0(a_memory, false);
	}

	EventSourceData source;  // 10
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::EventSource();
}   // namespace f4m_1420f3930

// @f4 0x1420f39a0
namespace f4m_1420f39a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1420f16d0(void*, int);

void* FUN_1420f39a0(void* apArg1, int apArg2)
{
    FUN_1420f16d0(apArg1, apArg2);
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
}   // namespace f4m_1420f39a0

// @f4 0x1420f3a00
namespace f4m_1420f3a00 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkApplyColorUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkApplyColorUpdateEventPtrArray::Add(BSTEventSinkApplyColorUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkApplyColorUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkApplyColorUpdateEvent**>(data)[index]) BSTEventSinkApplyColorUpdateEvent*(item);
    }
    return index;
}
}   // namespace f4m_1420f3a00

// @f4 0x1420f3a60
namespace f4m_1420f3a60 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkApplyColorUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkApplyColorUpdateEvent*));
}
}   // namespace f4m_1420f3a60

// @f4 0x1420f3aa0
namespace f4m_1420f3aa0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary280(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x280) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x280);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1420f3aa0

// @f4 0x1420f3b10
namespace f4m_1420f3b10 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct Array
{
    ArrayStorage storage;
    uint32_t count;
};

void FUN_141b111f0(ArrayStorage* storage);

void FUN_1420f3b10(Array* array, bool releaseStorage)
{
    if (array->storage.entries)
    {
        if (releaseStorage)
            FUN_141b111f0(&array->storage);
        array->count = 0;
    }
}
}   // namespace f4m_1420f3b10

// @f4 0x1420f3b40
namespace f4m_1420f3b40 {
extern "C" void FUN_141b138c0(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[20];
    };

    struct Page {
        Elem items[32];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void FUN_1420f3b40(bool freePages);
};

void BSTObjectArena::FUN_1420f3b40(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 32) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                FUN_141b138c0(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            FUN_141b138c0(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace f4m_1420f3b40

// @f4 0x1420f3ca0
namespace f4m_1420f3ca0 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSGFxShaderFXTarget::ShaderFXBounds (20 bytes, read from the page size).  src: reasoned
struct BSGFxShaderFXTarget_ShaderFXBoundsItem {
    uint8_t bytes[0x14];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSGFxShaderFXTarget_ShaderFXBoundsItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSGFxShaderFXTarget_ShaderFXBoundsItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            FUN_141b138c0(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_1420f3ca0

// @f4 0x1420f3db0
namespace f4m_1420f3db0 {
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceApplyColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceApplyColorUpdateEvent* g_146577df0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceApplyColorUpdateEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceApplyColorUpdateEventSDM::KillSDM()
{
    if (g_146577df0) {
        g_146577df0->~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
        g_146577df0 = nullptr;
    }
}
}   // namespace f4m_1420f3db0

// @f4 0x1420f3de0
namespace f4m_1420f3de0 {
// BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceApplyColorUpdateEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
};

extern BSTGlobalEvent_EventSourceApplyColorUpdateEvent* g_146577df0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>
struct BSTGlobalEvent_EventSourceApplyColorUpdateEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceApplyColorUpdateEventSDMBase::KillSDM()
{
    if (g_146577df0) {
        g_146577df0->~BSTGlobalEvent_EventSourceApplyColorUpdateEvent();
        g_146577df0 = nullptr;
    }
}
}   // namespace f4m_1420f3de0

// @f4 0x1420f3e10
namespace f4m_1420f3e10 {
struct BSTEventSinkApplyColorUpdateEvent;  // BSTEventSink<ApplyColorUpdateEvent>

// BSTArray<BSTEventSink<ApplyColorUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkApplyColorUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkApplyColorUpdateEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkApplyColorUpdateEvent*));
}
}   // namespace f4m_1420f3e10

// @f4 0x1420f3e40
namespace f4m_1420f3e40 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1420f3e40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1420f3e40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1420f3e40;
class Unknown1420f3e40;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1420f3e40 {
public:
    virtual ~UnknownSink1420f3e40();
    virtual int ProcessEvent(const UnknownEvent1420f3e40* event, Unknown1420f3e40* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1420f3e40 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1420f3e40*> sinks;
    BSTArray<UnknownSink1420f3e40*> pendingRegisters;
    BSTArray<UnknownSink1420f3e40*> pendingUnregisters;
    int8_t notifying;

    void FUN_1420f3e40(const UnknownEvent1420f3e40* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1420f3e40::FUN_1420f3e40(const UnknownEvent1420f3e40* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1420f3e40
