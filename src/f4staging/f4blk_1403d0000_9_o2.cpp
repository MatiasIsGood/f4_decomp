// src/f4staging/f4blk_1403d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1403d9020
namespace f4m_1403d9020 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct PadBase_1403d9020 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d9020 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d9020 : PadBase_1403d9020, RefBase_1403d9020 {
    uint32_t DecRef() {
        RefBase_1403d9020* b = static_cast<RefBase_1403d9020*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d9020 {
    RefObj_1403d9020* ptr;

    ~Item_1403d9020() {
        RefObj_1403d9020* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d9020 {
    Item_1403d9020 items[64];
    Page_1403d9020* next;
};

struct ChunkQueue_1403d9020 {
    uint64_t unk00;
    Page_1403d9020* head;
    Page_1403d9020** tailNext;
    Page_1403d9020* tail;
    Page_1403d9020* freeList;
    Item_1403d9020* headPtr;
    Item_1403d9020* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d9020* cur, Page_1403d9020* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1403d9020::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d9020();
        Page_1403d9020* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d9020* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d9020

// @f4 0x1403d9190
namespace f4m_1403d9190 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_1403d9190 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1403d9190 {
    RefObj_1403d9190* ptr;
    ~SmartPtr_1403d9190() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1403d9190 { SmartPtr_1403d9190 items[32]; Page_1403d9190* next; };
struct ChunkQueue_1403d9190 {
    uint64_t unk00; Page_1403d9190* head; Page_1403d9190** tailNext; Page_1403d9190* tail;
    Page_1403d9190* freeList; SmartPtr_1403d9190* headPtr; SmartPtr_1403d9190* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_1403d9190* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { FUN_141b138c0(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Releases remaining smart pointers and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_1403d9190::Clear(bool freePages) {
    while (count != 0) { curItem->~SmartPtr_1403d9190(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_1403d9190* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_1403d9190

// @f4 0x1403d92f0
namespace f4m_1403d92f0 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_1403d92f0 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d92f0 {
    RefObj_1403d92f0* ptr;

    ~Item_1403d92f0() {
        RefObj_1403d92f0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d92f0 {
    Item_1403d92f0 items[32];
    Page_1403d92f0* next;
};

struct ChunkQueue_1403d92f0 {
    uint64_t unk00;
    Page_1403d92f0* head;
    Page_1403d92f0** tailNext;
    Page_1403d92f0* tail;
    Page_1403d92f0* freeList;
    Item_1403d92f0* headPtr;
    Item_1403d92f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d92f0* cur, Page_1403d92f0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1403d92f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d92f0();
        Page_1403d92f0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d92f0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d92f0

// @f4 0x1403d9450
namespace f4m_1403d9450 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefBase_1403d9450 {
    virtual ~RefBase_1403d9450();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj_1403d9450 {
    uint8_t pad[0x20];
    RefBase_1403d9450 ref;
};

struct Item_1403d9450 {
    TargetObj_1403d9450* ptr;

    ~Item_1403d9450() {
        TargetObj_1403d9450* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page_1403d9450 {
    Item_1403d9450 items[32];
    Page_1403d9450* next;
};

struct ChunkQueue_1403d9450 {
    uint64_t unk00;
    Page_1403d9450* head;
    Page_1403d9450** tailNext;
    Page_1403d9450* tail;
    Page_1403d9450* freeList;
    Item_1403d9450* headPtr;
    Item_1403d9450* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d9450* cur, Page_1403d9450* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining handle-ref items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1403d9450::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d9450();
        Page_1403d9450* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d9450* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d9450

// @f4 0x1403d95c0
namespace f4m_1403d95c0 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct PadBase_1403d95c0 {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct RefBase_1403d95c0 {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj_1403d95c0 : PadBase_1403d95c0, RefBase_1403d95c0 {
    uint32_t DecRef() {
        RefBase_1403d95c0* b = static_cast<RefBase_1403d95c0*>(this);
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item_1403d95c0 {
    RefObj_1403d95c0* ptr;

    ~Item_1403d95c0() {
        RefObj_1403d95c0* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1403d95c0 {
    Item_1403d95c0 items[64];
    Page_1403d95c0* next;
};

struct ChunkQueue_1403d95c0 {
    uint64_t unk00;
    Page_1403d95c0* head;
    Page_1403d95c0** tailNext;
    Page_1403d95c0* tail;
    Page_1403d95c0* freeList;
    Item_1403d95c0* headPtr;
    Item_1403d95c0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1403d95c0* cur, Page_1403d95c0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_1403d95c0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1403d95c0();
        Page_1403d95c0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[64]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1403d95c0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1403d95c0

// @f4 0x1403d9770
namespace f4m_1403d9770 {
struct Page_1403d9770 {
    uint64_t items[64];
    Page_1403d9770* next;
};

struct ChunkQueue_1403d9770 {
    uint64_t unk00;
    Page_1403d9770* head;
    Page_1403d9770** tailNext;
    Page_1403d9770* tail;
    Page_1403d9770* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

extern "C" void FUN_141b138c0(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem_1403d9770(ChunkQueue_1403d9770* q, bool freePages)
{
    q->curItem += 1;
    Page_1403d9770* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(cur) + 0x200)) {
        Page_1403d9770* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace f4m_1403d9770

// @f4 0x1403d9800
namespace f4m_1403d9800 {
uint64_t FUN_1403d49f0(uint64_t);
uint64_t FUN_1403023b0(uint64_t);
uint64_t FUN_1403d4b20(uint64_t);
uint64_t FUN_1403dcf10(uint64_t, uint32_t);

void FUN_1403d9800(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    FUN_1403d49f0(value1 + 0x80);
    FUN_1403023b0(value1 + 0x40);
    FUN_1403d4b20(value1);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0xc0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value7 < (value5 + 0x3000))) {
        FUN_1403dcf10(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace f4m_1403d9800

// @f4 0x1403d9870
namespace f4m_1403d9870 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x20];
    Object2* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x37];
    void* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};


void* FUN_1403dcf90(Object*, int);
void* FUN_1414b01c0(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1403d9870(Object* apArg1, unsigned char apArg2)
{
    Object2* value2 = apArg1->m30;
    if (apArg1->m30->m58 != 0)
    {
        void* value = apArg1->m30;
        HkRemoveReference(apArg1->m30->m58);
        value2 = (Object2*)value;
    }
    value2->m58 = 0;
    FUN_1414b01c0(&value2->m20);
    Object3* value4 = apArg1->m8;
    (*(__int64*)&apArg1->m30) += 0x60;
    if ((void*)apArg1->m30 >= (void*)&value4->mc00)
    {
        FUN_1403dcf90(apArg1, apArg2);
    }
    --apArg1->m38;
}
}   // namespace f4m_1403d9870

// @f4 0x1403d9910
namespace f4m_1403d9910 {
extern "C" void FUN_1403dd010(void* self, uint8_t flag);

// The reference counted part of an entry.
// src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);  // slot 0
    virtual void Release();                   // slot 1
    volatile long refCount;                   // +0x08
};

// An entry with its counted payload at +0x20.
// src: reasoned name
struct Entry {
    char pad0[0x20];
    RefCounted counted;  // +0x20
};

// A cursor walking an array of entry pointers.
// src: reasoned name
struct Cursor {
    char pad0[8];
    void* base;        // +0x08
    char pad10[0x20];
    Entry** current;   // +0x30
    uint32_t counter;  // +0x38
};

// Releases the current entry, advances the cursor and refills when the block is done.
// src: reasoned name
void AdvanceCursor(Cursor* self, bool flag)
{
    Entry* entry = *self->current;
    if (entry) {
        RefCounted* counted = &entry->counted;
        long count = _InterlockedDecrement(&counted->refCount);
        if ((count & 0x3ff) == 0)
            counted->Release();
    }
    self->current = reinterpret_cast<Entry**>(reinterpret_cast<char*>(self->current) + 8);
    if (reinterpret_cast<char*>(self->current) >= reinterpret_cast<char*>(self->base) + 0x200)
        FUN_1403dd010(self, flag);
    --self->counter;
}
}   // namespace f4m_1403d9910

// @f4 0x1403d9980
namespace f4m_1403d9980 {
// A reference-counted object; the second virtual slot is its release.  src: reasoned name
struct ReferencedObject {
    virtual void Destroy();
    virtual void Release();
    int32_t refCount;  // +0x08
};

// One 0x100-byte block of entry pointers; the next block follows the entries.
// src: reasoned name
struct EntryBlock {
    ReferencedObject* entries[0x20];  // +0x000
    EntryBlock* next;                 // +0x100
};

// A list of entry blocks walked by a cursor.  src: reasoned name
struct EntryList {
    char pad00[8];           // +0x00
    EntryBlock* block;       // +0x08
    char pad10[0x20];        // +0x10
    ReferencedObject** cursor;  // +0x30
    uint32_t count;          // +0x38
};

extern "C" void FUN_1403dd090(EntryList* self, bool trim);

// Releases the entry under the cursor, then advances and trims the block when
// it is exhausted.  src: reasoned name
void PopEntry(EntryList* self, bool trim)
{
    ReferencedObject* object = *self->cursor;
    if (object != NULL) {
        long count = _InterlockedDecrement((long*)&object->refCount);
        if (count == 0)
            object->Release();
    }

    ++self->cursor;
    if (self->cursor >= (ReferencedObject**)((char*)self->block + 0x100))
        FUN_1403dd090(self, trim);

    --self->count;
}
}   // namespace f4m_1403d9980

// @f4 0x1403d99e0
namespace f4m_1403d99e0 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue;
void FUN_1403dd110(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void FUN_1403d99e0(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::FUN_1403d99e0(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 32)
		FUN_1403dd110(this, a_flag);
	--m_count;
}
}   // namespace f4m_1403d99e0

// @f4 0x1403d9a40
namespace f4m_1403d9a40 {
// FUN_1403d9a40: drops the front entry of a block-based queue of handle-counted objects. The
// entry's reference is released, the cursor steps to the next slot, and a_flag is passed on when
// the cursor runs off the end of its 32-slot block.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class QueueObjectBase
{
public:
    virtual ~QueueObjectBase();

    unsigned char pad08[0x18];
};

class QueueObject : public QueueObjectBase, public HandleRefCounted
{
};

struct ObjectQueue
{
    void* unk00;
    QueueObject** block;
    unsigned char pad10[0x20];
    QueueObject** front;
    int count;
};

void FUN_1403dd190(ObjectQueue* a_queue, bool a_flag);

void FUN_1403d9a40(ObjectQueue* a_queue, bool a_flag)
{
    QueueObject* object = *a_queue->front;
    if (object) {
        HandleRefCounted* counted = object;
        if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }
    ++a_queue->front;
    if (a_queue->front >= a_queue->block + 32) {
        FUN_1403dd190(a_queue, a_flag);
    }
    --a_queue->count;
}
}   // namespace f4m_1403d9a40

// @f4 0x1403d9ab0
namespace f4m_1403d9ab0 {
struct ReferenceCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long packedCount;
};

struct QueuedReference
{
    uint8_t referenceState[0x20];
    ReferenceCount counted;
};

struct ReferenceQueue
{
    void* blocks;
    QueuedReference** frontBlock;
    uint8_t blockState[0x20];
    QueuedReference** front;
    uint32_t count;

    void FUN_1403d9ab0(bool releaseBlock);
};

void FUN_1403dd210(ReferenceQueue* queue, bool releaseBlock);

void ReferenceQueue::FUN_1403d9ab0(bool releaseBlock)
{
    QueuedReference* reference = *front;
    if (reference)
    {
        ReferenceCount* counted = &reference->counted;
        const long remaining = _InterlockedExchangeAdd(&counted->packedCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            counted->DeleteThis();
    }

    ++front;
    if (front >= frontBlock + 64)
        FUN_1403dd210(this, releaseBlock);
    --count;
}
}   // namespace f4m_1403d9ab0

// @f4 0x1403d9b20
namespace f4m_1403d9b20 {
extern void FUN_1403cd720(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1403d9b20(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_1403cd720(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0xa0);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1403d9b20

// @f4 0x1403d9c50
namespace f4m_1403d9c50 {
class MemoryManager;
class TESObjectCELL;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCELL* FUN_1403acbd0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCELL* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCELL* ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xf0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1403acbd0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403d9c50

// @f4 0x1403d9ca0
namespace f4m_1403d9ca0 {
extern "C" void FUN_141b0f450(void* self, void* name);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void* FUN_141b13f70(void* heap, uint32_t size, uint32_t align);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct List_1403d9ca0 {
    void* head;
};

extern "C" bool FUN_1403d9ca0(List_1403d9ca0* self)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* heap = FUN_141b0e470(&DAT_1438cc980);
    void* node = FUN_141b13f70(heap, 0x18, 8);
    self->head = node;
    if (node != nullptr) {
        *(void**)node = node;
        void* head = self->head;
        *(void**)((uint8_t*)head + 8) = head;
    }
    return self->head != nullptr;
}
}   // namespace f4m_1403d9ca0

// @f4 0x1403d9d10
namespace f4m_1403d9d10 {
struct MemoryManager;
struct ScrapHeap;
struct ScrapListAllocator;

struct SharedObject
{
    const void* vtable;
    void* owner;
    void* metadata;
    void* context;
    uint64_t identifier;
    long references;
};

struct SharedObjectPtr
{
    SharedObject* object;

    SharedObjectPtr(const SharedObjectPtr& source)
    {
        object = source.object;
        SharedObject* retained = source.object;
        if (retained)
        {
            _InterlockedIncrement(&retained->references);
        }
        object = retained;
    }
};

struct ScrapListNode
{
    ScrapListNode* next;
    ScrapListNode* previous;
    SharedObjectPtr value;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
ScrapHeap* FUN_141b0e470(MemoryManager* manager);
void* FUN_141b13f70(ScrapHeap* heap, size_t size, size_t alignment);

inline ScrapHeap* GetThreadScrapHeap()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0e470(&DAT_1438cc980);
}

ScrapListNode* FUN_1403d9d10(ScrapListAllocator*, const SharedObjectPtr& source)
{
    ScrapListNode* node = static_cast<ScrapListNode*>(
        FUN_141b13f70(GetThreadScrapHeap(), sizeof(ScrapListNode), __alignof(ScrapListNode)));
    if (node)
    {
        new (&node->value) SharedObjectPtr(source);
    }
    return node;
}
}   // namespace f4m_1403d9d10

// @f4 0x1403d9d80
namespace f4m_1403d9d80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403d9d80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9d80

// @f4 0x1403d9dc0
namespace f4m_1403d9dc0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403d9dc0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9dc0

// @f4 0x1403d9e00
namespace f4m_1403d9e00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403d9e00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9e00

// @f4 0x1403d9e40
namespace f4m_1403d9e40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403d9e40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9e40

// @f4 0x1403d9e80
namespace f4m_1403d9e80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403d9e80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9e80

// @f4 0x1403d9ee0
namespace f4m_1403d9ee0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1403d9ee0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1403d9ee0

// @f4 0x1403d9f20
namespace f4m_1403d9f20 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

struct PooledNode1403d9f20 {
    void* unk00;
    void* unk08;
    void* next;
};

struct NodeAllocator1403d9f20 {
    void Free(PooledNode1403d9f20* node);
};

// src: reasoned name (clears the node's link and returns it to the memory pool)
void NodeAllocator1403d9f20::Free(PooledNode1403d9f20* node)
{
    node->next = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, node, 0);
}
}   // namespace f4m_1403d9f20

// @f4 0x1403d9f70
namespace f4m_1403d9f70 {
extern "C" void FUN_141b138c0(void* self);

struct FUN_1403d9f70_Struct {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
};

extern "C" void FUN_1403d9f70(FUN_1403d9f70_Struct* self, uint8_t* obj, uint8_t flag)
{
    if (flag) {
        FUN_141b138c0(self);
        self->unk0c += 0xFFFFFFF6;
        return;
    }
    void* prev = self->unk18;
    *reinterpret_cast<uint32_t*>(obj + 0xF8) = 0;
    *reinterpret_cast<void**>(obj + 0xA0) = prev;
    self->unk18 = obj;
}
}   // namespace f4m_1403d9f70
