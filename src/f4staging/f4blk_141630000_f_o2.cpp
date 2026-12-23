// src/f4staging/f4blk_141630000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14163f1f0
namespace f4m_14163f1f0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct FixedStr_14163f1f0 { void* s; ~FixedStr_14163f1f0() { FUN_141b41e60(this); } };
struct Item_14163f1f0 { FixedStr_14163f1f0 a; FixedStr_14163f1f0 b; uint8_t pad[8]; };
struct Page_14163f1f0 { Item_14163f1f0 items[32]; Page_14163f1f0* next; };
struct ChunkQueue_14163f1f0 {
    uint64_t unk00; Page_14163f1f0* head; Page_14163f1f0** tailNext; Page_14163f1f0* tail;
    Page_14163f1f0* freeList; Item_14163f1f0* headPtr; Item_14163f1f0* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_14163f1f0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { FUN_141b138c0(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining string-pair items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_14163f1f0::Clear(bool freePages) {
    while (count != 0) { curItem->~Item_14163f1f0(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_14163f1f0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_14163f1f0

// @f4 0x14163f350
namespace f4m_14163f350 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163f350 {
    uint64_t a;
    uint64_t b;
    ~Item_14163f350() {
        FUN_141b41e60(this);
    }
};

struct Page_14163f350 {
    Item_14163f350 items[32];
    Page_14163f350* next;
};

struct ChunkQueue_14163f350 {
    uint64_t unk00;
    Page_14163f350* head;
    Page_14163f350** tailNext;
    Page_14163f350* tail;
    Page_14163f350* freeList;
    Item_14163f350* headPtr;
    Item_14163f350* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163f350* cur, Page_14163f350* next, bool freePages) {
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

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163f350::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163f350();
        Page_14163f350* cur = head;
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
            Page_14163f350* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163f350

// @f4 0x14163f4a0
namespace f4m_14163f4a0 {
struct FreeListPage
{
    void* slots[32];
    FreeListPage* next;
};

struct PagedFreeList
{
    void* allocator;
    FreeListPage* head;
    FreeListPage** tailLink;
    FreeListPage* lastPage;
    FreeListPage* recycledPages;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(PagedFreeList* list, FreeListPage* page);

void FUN_14163f4a0(PagedFreeList* list, bool releasePage)
{
    ++list->readCursor;
    FreeListPage*& head = list->head;
    FreeListPage* page = head;
    FreeListPage** nextLink = &page->next;
    if (reinterpret_cast<uintptr_t>(list->readCursor) >= reinterpret_cast<uintptr_t>(nextLink)) {
        FreeListPage* next = *nextLink;
        if (page == list->lastPage) {
            list->tailLink = &head;
            list->writeCursor = 0;
            list->readCursor = 0;
            list->lastPage = 0;
        } else {
            list->readCursor = next->slots;
        }

        if (releasePage) {
            FUN_141b138c0(list, page);
        } else {
            *nextLink = list->recycledPages;
            list->recycledPages = head;
        }
        head = next;
    }
    --list->count;
}
}   // namespace f4m_14163f4a0

// @f4 0x14163f530
namespace f4m_14163f530 {
struct BlockQueueStorage
{
    void* owner;
    char* block;
    void* blockMap;
    void* allocator;
    void* endBlock;
    void* endEntry;
    char* cursor;
    unsigned int count;
};

extern void FUN_141b41e60(void* entry);
extern void FUN_1416448d0(BlockQueueStorage* queue, unsigned char releaseBlock);

// src: reasoned name; destroys a sixteen-byte queue entry and advances across block boundaries.
void DestroyAndAdvanceQueueEntry(BlockQueueStorage* queue, unsigned char releaseBlock)
{
    FUN_141b41e60(queue->cursor);
    queue->cursor += 16;
    if (queue->cursor >= queue->block + 512)
        FUN_1416448d0(queue, releaseBlock);
    --queue->count;
}
}   // namespace f4m_14163f530

// @f4 0x14163f580
namespace f4m_14163f580 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void FUN_141b41e60(void* object);
void FUN_141644950(Pool* pool, bool flag);

void FUN_14163f580(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    FUN_141b41e60(&slot->field_8);
    FUN_141b41e60(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        FUN_141644950(pool, flag);
    }
    --pool->count;
}
}   // namespace f4m_14163f580

// @f4 0x14163f5e0
namespace f4m_14163f5e0 {
class BSFixedString_FUN_141b41e60
{
public:
    ~BSFixedString_FUN_141b41e60() throw();

    const char* data;
};

struct Element_14163f5e0
{
    BSFixedString_FUN_141b41e60 name;
    char pad[0x88];
};

class Pool_14163f5e0
{
public:
    void FUN_14163f5e0(uint8_t flag);

    char pad00[8];
    char* base;                         // 0x08
    char pad10[0x20];
    Element_14163f5e0* current;         // 0x30
    uint32_t count;                     // 0x38
};

void FUN_1416449d0(Pool_14163f5e0* pool, uint8_t flag);

void Pool_14163f5e0::FUN_14163f5e0(uint8_t flag)
{
    current->name.~BSFixedString_FUN_141b41e60();
    ++current;
    if ((char*)current >= base + 0x1200)
        FUN_1416449d0(this, flag);
    --count;
}
}   // namespace f4m_14163f5e0

// @f4 0x14163f630
namespace f4m_14163f630 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void FUN_141644a50(Object* object, bool flag);

void FUN_14163f630(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        FUN_141644a50(object, flag);
    --object->count;
}
}   // namespace f4m_14163f630

// @f4 0x14163f680
namespace f4m_14163f680 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void FUN_141b10fc0(BSTArrayBase*) throw();

struct ScrapArray_14163f680 : BSScrapArrayAllocator {
    BSTArrayBase base;                 // 0x18

    void Clear() throw()
    {
        if (data) {
            Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }
};

struct Entry_14163f680 {
    BSFixedString name;                // 0x00
    uint8_t pad08[0x10];
    ScrapArray_14163f680 first;        // 0x18
    ScrapArray_14163f680 second;       // 0x38

    void Destroy() throw()
    {
        second.Clear();
        first.Clear();
        name.~BSFixedString();
    }
};

struct Pool_14163f680 {
    uint8_t pad00[8];
    uint8_t* block;                    // 0x08
    uint8_t pad10[0x20];
    Entry_14163f680* head;             // 0x30
    int32_t count;                     // 0x38

    void FUN_14163f680(bool freeMemory);
};

void FUN_141644ad0(Pool_14163f680* pool, bool freeMemory) throw();

void Pool_14163f680::FUN_14163f680(bool freeMemory)
{
    head->Destroy();
    head = (Entry_14163f680*)((uint8_t*)head + sizeof(Entry_14163f680));
    if ((uint8_t*)head >= block + 0xb00)
        FUN_141644ad0(this, freeMemory);
    --count;
}
}   // namespace f4m_14163f680

// @f4 0x14163f720
namespace f4m_14163f720 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void FUN_141b41e60(void* object);
void FUN_141644b50(Pool* pool, bool flag);

void FUN_14163f720(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    FUN_141b41e60(&slot->field_8);
    FUN_141b41e60(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        FUN_141644b50(pool, flag);
    }
    --pool->count;
}
}   // namespace f4m_14163f720

// @f4 0x14163f780
namespace f4m_14163f780 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141644bd0(void* self, uint8_t flag);

struct Cls_14163f780 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    int32_t unk38;
};

extern "C" void FUN_14163f780(Cls_14163f780* self, uint8_t flag)
{
    FUN_141b41e60(self->unk30);
    void* rax = self->unk08;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0x20;
    rax = static_cast<uint8_t*>(rax) + 0x400;
    if (self->unk30 >= rax) {
        FUN_141644bd0(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_14163f780

// @f4 0x14163f7d0
namespace f4m_14163f7d0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141644c50(void* self, uint8_t flag);

struct Cls_14163f7d0 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void FUN_14163f7d0(Cls_14163f7d0* self, uint8_t flag)
{
    uint64_t rbx = self->unk30;
    FUN_141b41e60(reinterpret_cast<uint8_t*>(rbx) + 8);
    FUN_141b41e60(reinterpret_cast<void*>(rbx));
    uint64_t rax = self->unk08 + 0x500;
    self->unk30 += 0x28;
    if (self->unk30 >= rax) {
        FUN_141644c50(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_14163f7d0

// @f4 0x14163f830
namespace f4m_14163f830 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141644cd0(void* self, uint8_t flag);

struct Cls_14163f830 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    uint32_t unk38;
};

extern "C" void FUN_14163f830(Cls_14163f830* self, uint8_t flag)
{
    FUN_141b41e60(reinterpret_cast<void*>(self->unk30));
    uint64_t limit = self->unk08 + 0x1400;
    self->unk30 += 0xa0;
    if (self->unk30 >= limit) {
        FUN_141644cd0(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_14163f830

// @f4 0x14163f880
namespace f4m_14163f880 {
// Destroys one BSFixedString in place.
void FUN_141b41e60(void* a_item);
// Drops the arena's head page, recycling or freeing it.
void FUN_141644d50(void* a_arena, bool a_freeMemory);

// Arena of BSTTuple<BSFixedString, SavedTweenerModifierData>, 32 items per page
//   // src: PDB 1.10.155
namespace saved
{
	// One page: 32 items followed by the link to the next page.
	struct Page
	{
		unsigned char items[0x70 * 32];  // 0x000
		Page* next;                      // 0xE00
	};

	struct Arena
	{
		void* scrapHeap;   // 0x00
		Page* head;        // 0x08
		Page** headLink;   // 0x10
		Page* tail;        // 0x18
		Page* freeList;    // 0x20
		unsigned char* end;  // 0x28
		unsigned char* begin; // 0x30
		uint32_t size;     // 0x38
	};
}

// Arena<...>::ClearFront(bool)  // src: PDB 1.10.155
void FUN_14163f880(saved::Arena* a_arena, bool a_freeMemory)
{
	FUN_141b41e60(a_arena->begin);
	saved::Page* head = a_arena->head;
	a_arena->begin += 0x70;
	if (a_arena->begin >= reinterpret_cast<unsigned char*>(&head->next))
		FUN_141644d50(a_arena, a_freeMemory);
	--a_arena->size;
}
}   // namespace f4m_14163f880

// @f4 0x14163f8d0
namespace f4m_14163f8d0 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141644dd0(uint64_t, uint32_t);

void FUN_14163f8d0(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    FUN_141b41e60(value1 + 0x8);
    FUN_141b41e60(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 16);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value6 < (value4 + 0x200))) {
        FUN_141644dd0(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace f4m_14163f8d0

// @f4 0x14163f930
namespace f4m_14163f930 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void FUN_141644e50(Object* object, bool flag);

void FUN_14163f930(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        FUN_141644e50(object, flag);
    --object->count;
}
}   // namespace f4m_14163f930

// @f4 0x14163f980
namespace f4m_14163f980 {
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
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};


void* FUN_141644ed0(Object*, int);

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

void FUN_14163f980(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m30->m0 != 0)
    {
        HkRemoveReference(apArg1->m30->m0);
    }
    Object3* value = apArg1->m8;
    (*(__int64*)&apArg1->m30) += 8;
    if ((void*)apArg1->m30 >= (void*)&value->m100)
    {
        FUN_141644ed0(apArg1, apArg2);
    }
    --apArg1->m38;
}
}   // namespace f4m_14163f980

// @f4 0x14163fa10
namespace f4m_14163fa10 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_141644f50(uint64_t, uint32_t);

void FUN_14163fa10(uint64_t arg1, uint8_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    FUN_141b41e60(value1 + 0x30);
    FUN_141b41e60(value1 + 0x28);
    FUN_141b41e60(value1 + 0x18);
    FUN_141b41e60(value1 + 0x8);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x30) + 0x48);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value8 < (value6 + 0x900))) {
        FUN_141644f50(arg1, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(arg2))));
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
        return;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) - 1);
    return;
}
}   // namespace f4m_14163fa10

// @f4 0x14163fa90
namespace f4m_14163fa90 {
struct Slot {
    void* field_0;
    void* field_8;
    void* field_10;
};

struct Pool {
    void* field_0;
    Slot* begin;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    Slot* cursor;
    int count;
};

void FUN_141b41e60(void* object);
void FUN_141644fd0(Pool* pool, bool flag);

void FUN_14163fa90(Pool* pool, bool flag) {
    Slot* slot = pool->cursor;
    FUN_141b41e60(&slot->field_8);
    FUN_141b41e60(slot);
    pool->cursor++;
    if (pool->cursor >= pool->begin + 32) {
        FUN_141644fd0(pool, flag);
    }
    --pool->count;
}
}   // namespace f4m_14163fa90

// @f4 0x14163faf0
namespace f4m_14163faf0 {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void FUN_141645050(Object* object, bool flag);

void FUN_14163faf0(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        FUN_141645050(object, flag);
    --object->count;
}
}   // namespace f4m_14163faf0

// @f4 0x14163fb40
namespace f4m_14163fb40 {
extern void FUN_141629a60(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_14163fb40(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_141629a60(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_14163fb40

// @f4 0x14163fba0
namespace f4m_14163fba0 {
void FUN_141884360(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_14163fba0(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_141884360(current);
        ++current;
    }
}
}   // namespace f4m_14163fba0

// @f4 0x14163fc00
namespace f4m_14163fc00 {
struct Record_14163fc00
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    int32_t unk38;                   
    int32_t unk3c;                   
    int16_t unk40;                   
    uint16_t unk42;                  
    int16_t unk44;                   
    int16_t unk46;                   
};

struct Table_14163fc00
{
    void* unk00;                     
    Record_14163fc00* records;       
};

void FUN_1414a5bd0(uint64_t* value);
void FUN_141b41ca0(void*);

void FUN_14163fc00(Table_14163fc00* table, uint32_t index, uint32_t count)
{
    Record_14163fc00* record = table->records + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (record != 0)
        {
            FUN_1414a5bd0(&record->unk00);
            FUN_141b41ca0((void*)&record->unk08);
            FUN_1414a5bd0(&record->unk10);
            FUN_141b41ca0((void*)&record->unk18);
            FUN_1414a5bd0(&record->unk20);
            FUN_141b41ca0((void*)&record->unk28);
            FUN_141b41ca0((void*)&record->unk30);
            record->unk38 = -1;
            record->unk3c = 0;
            record->unk40 = -1;
            record->unk42 = 0xffff;
            record->unk44 = -1;
            record->unk46 = 0;
        }
        ++record;
    }
}
}   // namespace f4m_14163fc00

// @f4 0x14163fcc0
namespace f4m_14163fcc0 {
void FUN_141b41ca0(void* object);

struct Pair_14163fcc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct PairArray_14163fcc0
{
    uint64_t unk00;
    Pair_14163fcc0* data;
};

void FUN_14163fcc0(PairArray_14163fcc0* array, uint32_t start, uint32_t count)
{
    Pair_14163fcc0* pair = &array->data[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (pair != 0)
        {
            FUN_141b41ca0(pair);
            FUN_141b41ca0(&pair->unk08);
        }
        ++pair;
    }
}
}   // namespace f4m_14163fcc0

// @f4 0x14163fd10
namespace f4m_14163fd10 {
extern const hkVector4 DAT_142c4c7e0;

namespace BShkbUtils {

// A Havok vector kept as raw bytes, so a saved struct needs no 16-byte alignment.
struct SavedHavokVectorData {
    void Set(const hkVector4& vector) { memcpy_s(VectorData, sizeof(VectorData), &vector, sizeof(vector)); }

    char VectorData[16];
};

// A Havok quaternion kept as raw bytes.
struct SavedHavokQuaternionData {
    void Set(const hkQuaternion& quaternion) { memcpy_s(QuaternionData, sizeof(QuaternionData), &quaternion, sizeof(quaternion)); }

    char QuaternionData[16];
};

// A Havok transform kept as raw bytes.
struct SavedHavokQsTransformData {
    void Set(const hkQsTransform& transform) { memcpy_s(TransformData, sizeof(TransformData), &transform, sizeof(transform)); }

    char TransformData[48];
};

// One bone of a saved look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedLookAtModifierBoneData()
    {
        hkVector4 fwdAxis = DAT_142c4c7e0;
        fCurrentGain = 0.0f;
        fDefaultOffsetFwd = 0.0f;
        fDefaultOffsetVert = 0.0f;
        fCustomOffsetFwd = 0.0f;
        fCustomOffsetVert = 0.0f;
        fCurrentOffsetFwd = 0.0f;
        fCurrentOffsetVert = 0.0f;
        CurrentFwdAxisLS.Set(fwdAxis);
        hkQuaternion rotation;
        rotation.setIdentity();
        CurrentRotMS.Set(rotation);
        hkQsTransform customMS;
        customMS.setIdentity();
        CustomRefTransformMS.Set(customMS);
        hkQsTransform customLS;
        customLS.setIdentity();
        CustomRefTransformLS.Set(customLS);
        hkQsTransform currentMS;
        currentMS.setIdentity();
        CurrentRefTransformMS.Set(currentMS);
        hkQsTransform currentLS;
        currentLS.setIdentity();
        CurrentRefTransformLS.Set(currentLS);
    }

    SavedHavokVectorData CurrentFwdAxisLS;           // 0x00
    SavedHavokQuaternionData CurrentRotMS;           // 0x10
    float fCurrentGain;                              // 0x20
    float fDefaultOffsetFwd;                         // 0x24
    float fDefaultOffsetVert;                        // 0x28
    SavedHavokQsTransformData CustomRefTransformMS;  // 0x2c
    SavedHavokQsTransformData CustomRefTransformLS;  // 0x5c
    float fCustomOffsetFwd;                          // 0x8c
    float fCustomOffsetVert;                         // 0x90
    SavedHavokQsTransformData CurrentRefTransformMS; // 0x94
    SavedHavokQsTransformData CurrentRefTransformLS; // 0xc4
    float fCurrentOffsetFwd;                         // 0xf4
    float fCurrentOffsetVert;                        // 0xf8
};

}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);
};

// src: PC_PDB_2019 0x14163fd10
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    BShkbUtils::SavedLookAtModifierBoneData* item = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(QBuffer()) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i, ++item)
        new (item) BShkbUtils::SavedLookAtModifierBoneData;
}
}   // namespace f4m_14163fd10

// @f4 0x14163fef0
namespace f4m_14163fef0 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct FUN_14163fef0_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" void FUN_14163fef0(FUN_14163fef0_Struct* self, uint64_t value, const void* src, const uint16_t* flag)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, src);
    uint16_t v = *flag;
    self->unk10 = value;
    self->unk08 = v;
}
}   // namespace f4m_14163fef0

// @f4 0x14163ff40
namespace f4m_14163ff40 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void FUN_14163ff40(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace f4m_14163ff40

// @f4 0x14163ff80
namespace f4m_14163ff80 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_14163ff80(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14163ff80

// @f4 0x14163ffd0
namespace f4m_14163ffd0 {
class BSFixedString { public: BSFixedString(const BSFixedString& o) throw(); void* pData; };
namespace BShkbUtils { struct ClipGeneratorSaveData { BSFixedString Name; int Value; }; }
struct BSTScatterTableEntry
{
    BSFixedString key;
    BShkbUtils::ClipGeneratorSaveData value;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const BSFixedString& k, const BShkbUtils::ClipGeneratorSaveData& v, BSTScatterTableEntry* n) : key(k), value(v), pNext(n) {}
};
struct Kernel
{
    static void FUN_14163ffd0(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue);
};
// src: PC_PDB_2019 0x14163ffd0
void Kernel::FUN_14163ffd0(BSTScatterTableEntry* apEntry, BSTScatterTableEntry* apNext, const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
{
    new (apEntry) BSTScatterTableEntry(aKey, aValue, apNext);
}
}   // namespace f4m_14163ffd0
