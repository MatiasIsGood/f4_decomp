// src/f4staging/f4blk_141630000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>

// @f4 0x1416360b0
namespace f4m_1416360b0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_1416360b0 {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item_1416360b0() {
        FUN_141b41e60(&b);
        FUN_141b41e60(&a);
    }
};

struct Page_1416360b0 {
    Item_1416360b0 items[32];
    Page_1416360b0* next;
};

struct ChunkQueue_1416360b0 {
    uint64_t unk00;
    Page_1416360b0* head;
    Page_1416360b0** tailNext;
    Page_1416360b0* tail;
    Page_1416360b0* freeList;
    Item_1416360b0* headPtr;
    Item_1416360b0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1416360b0* cur, Page_1416360b0* next) {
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

    ~ChunkQueue_1416360b0();
};

// Releases queued string pair entries and frees all active and free-list pages.
// src: reasoned name
ChunkQueue_1416360b0::~ChunkQueue_1416360b0() {
    while (count != 0) {
        curItem->~Item_1416360b0();
        Page_1416360b0* cur = head;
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
        Page_1416360b0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1416360b0

// @f4 0x1416361e0
namespace f4m_1416361e0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_1416361e0 {
    void* str;
    uint8_t data[0x98];
    ~Item_1416361e0() {
        FUN_141b41e60(this);
    }
};

struct Page_1416361e0 {
    Item_1416361e0 items[32];
    Page_1416361e0* next;
};

struct ChunkQueue_1416361e0 {
    uint64_t unk00;
    Page_1416361e0* head;
    Page_1416361e0** tailNext;
    Page_1416361e0* tail;
    Page_1416361e0* freeList;
    Item_1416361e0* headPtr;
    Item_1416361e0* curItem;
    uint32_t count;

    void PopFrontPage(Page_1416361e0* cur, Page_1416361e0* next) {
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

    ~ChunkQueue_1416361e0();
};

// Destroys remaining 160-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_1416361e0::~ChunkQueue_1416361e0() {
    while (count != 0) {
        curItem->~Item_1416361e0();
        Page_1416361e0* cur = head;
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
        Page_1416361e0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_1416361e0

// @f4 0x141636300
namespace f4m_141636300 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141636300 {
    void* str;
    uint8_t data[0x68];
    ~Item_141636300() {
        FUN_141b41e60(this);
    }
};

struct Page_141636300 {
    Item_141636300 items[32];
    Page_141636300* next;
};

struct ChunkQueue_141636300 {
    uint64_t unk00;
    Page_141636300* head;
    Page_141636300** tailNext;
    Page_141636300* tail;
    Page_141636300* freeList;
    Item_141636300* headPtr;
    Item_141636300* curItem;
    uint32_t count;

    void PopFrontPage(Page_141636300* cur, Page_141636300* next) {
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

    ~ChunkQueue_141636300();
};

// Destroys remaining 112-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141636300::~ChunkQueue_141636300() {
    while (count != 0) {
        curItem->~Item_141636300();
        Page_141636300* cur = head;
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
        Page_141636300* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141636300

// @f4 0x141636420
namespace f4m_141636420 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct FixedStr_141636420 {
    void* data;
    ~FixedStr_141636420() {
        FUN_141b41e60(this);
    }
};

struct Item_141636420 {
    FixedStr_141636420 str1;
    FixedStr_141636420 str2;
};

struct Page_141636420 {
    Item_141636420 items[32];
    Page_141636420* next;
};

struct ChunkQueue_141636420 {
    uint64_t unk00;
    Page_141636420* head;
    Page_141636420** tailNext;
    Page_141636420* tail;
    Page_141636420* freeList;
    Item_141636420* headPtr;
    Item_141636420* curItem;
    uint32_t count;

    void PopFrontPage(Page_141636420* cur, Page_141636420* next) {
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

    ~ChunkQueue_141636420();
};

// Destroys remaining dual-string items and frees active and free-list pages.
// src: reasoned name
ChunkQueue_141636420::~ChunkQueue_141636420() {
    while (count != 0) {
        curItem->~Item_141636420();
        Page_141636420* cur = head;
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
        Page_141636420* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141636420

// @f4 0x141636550
namespace f4m_141636550 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141636550 { void* str; uint64_t val; ~Item_141636550() { FUN_141b41e60(this); } };
struct Page_141636550 { Item_141636550 items[32]; Page_141636550* next; };
struct ChunkQueue_141636550 {
    uint64_t unk00; Page_141636550* head; Page_141636550** tailNext; Page_141636550* tail;
    Page_141636550* freeList; Item_141636550* headPtr; Item_141636550* curItem; uint32_t count;
    void PopFrontPage(Page_141636550* cur, Page_141636550* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_141636550();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141636550::~ChunkQueue_141636550() {
    while (count != 0) { curItem->~Item_141636550(); Page_141636550* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141636550* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_141636550

// @f4 0x141636670
namespace f4m_141636670 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_141636670 {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void ReleaseThis() = 0;
    union {
        long refPair;
        struct {
            uint16_t lowRef;
            uint16_t highRef;
        };
    };
    void DecRef() {
        if (highRef == 0) return;
        long oldVal;
        long newVal;
        do {
            oldVal = refPair;
            newVal = (oldVal & ~0xffffL) | ((oldVal - 1) & 0xffffL);
        } while (_InterlockedCompareExchange(&refPair, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ReleaseThis();
        }
    }
};

struct SmartPtr_141636670 {
    RefObj_141636670* ptr;
    ~SmartPtr_141636670() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_141636670 { SmartPtr_141636670 items[32]; Page_141636670* next; };
struct ChunkQueue_141636670 {
    uint64_t unk00; Page_141636670* head; Page_141636670** tailNext; Page_141636670* tail;
    Page_141636670* freeList; SmartPtr_141636670* headPtr; SmartPtr_141636670* curItem; uint32_t count;
    void PopFrontPage(Page_141636670* cur, Page_141636670* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_141636670();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_141636670::~ChunkQueue_141636670() {
    while (count != 0) { curItem->~SmartPtr_141636670(); Page_141636670* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141636670* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_141636670

// @f4 0x141636920
namespace f4m_141636920 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141636920 {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item_141636920() {
        FUN_141b41e60(&b);
        FUN_141b41e60(&a);
    }
};

struct Page_141636920 {
    Item_141636920 items[32];
    Page_141636920* next;
};

struct ChunkQueue_141636920 {
    uint64_t unk00;
    Page_141636920* head;
    Page_141636920** tailNext;
    Page_141636920* tail;
    Page_141636920* freeList;
    Item_141636920* headPtr;
    Item_141636920* curItem;
    uint32_t count;

    void PopFrontPage(Page_141636920* cur, Page_141636920* next) {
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

    ~ChunkQueue_141636920();
};

// Destroys queued string pairs and releases all active and free-list pages.
// src: reasoned name
ChunkQueue_141636920::~ChunkQueue_141636920() {
    while (count != 0) {
        curItem->~Item_141636920();
        Page_141636920* cur = head;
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
        Page_141636920* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141636920

// @f4 0x141636a50
namespace f4m_141636a50 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141636a50 {
    void* str;
    uint64_t val;
    ~Item_141636a50() {
        FUN_141b41e60(this);
    }
};

struct Page_141636a50 {
    Item_141636a50 items[32];
    Page_141636a50* next;
};

struct ChunkQueue_141636a50 {
    uint64_t unk00;
    Page_141636a50* head;
    Page_141636a50** tailNext;
    Page_141636a50* tail;
    Page_141636a50* freeList;
    Item_141636a50* headPtr;
    Item_141636a50* curItem;
    uint32_t count;

    void PopFrontPage(Page_141636a50* cur, Page_141636a50* next) {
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

    ~ChunkQueue_141636a50();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141636a50::~ChunkQueue_141636a50() {
    while (count != 0) {
        curItem->~Item_141636a50();
        Page_141636a50* cur = head;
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
        Page_141636a50* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141636a50

// @f4 0x141636b70
namespace f4m_141636b70 {
// src: reasoned name unknown; kept as the placeholder.
// Clears a scrap-heap table: releases every used entry, frees the block and resets the counts.

class ScrapHeap
{
public:
    void FUN_141b14580(void* p);
};

struct Entry141636b70
{
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    void* data;
};

void FUN_141642860(Entry141636b70* entry, uint16_t* key);

struct Table141636b70
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    ScrapHeap* heap;
    Entry141636b70* entries;

    void FUN_141636b70();
};

void Table141636b70::FUN_141636b70()
{
    Entry141636b70* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining--)
        {
            if (entry->data)
            {
                FUN_141642860(entry, &entry->unk02);
                entry->data = 0;
            }
            ++entry;
        }
        heap->FUN_141b14580(entries);
        count = 0;
        unk08 = 0;
        entries = 0;
    }
    else
    {
        count = 0;
        unk08 = 0;
    }
    unk0c = 0;
}
}   // namespace f4m_141636b70

// @f4 0x141636c10
namespace f4m_141636c10 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_141642870(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_141636c10(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_141642870(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_141636c10

// @f4 0x141636cb0
namespace f4m_141636cb0 {
struct ScatterValue
{
    void* object;
};

struct ScatterEntry
{
    BSFixedString key;
    ScatterValue value;
    ScatterEntry* next;
};

struct MemoryHeap
{
    void FUN_141b14580(void* memory);
};

void FUN_141642880(ScatterEntry* entry, ScatterValue* value);
void FUN_141b41e60(BSFixedString* string);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    MemoryHeap* heap;
    ScatterEntry* entries;

    void FUN_141636cb0();
};

// Clears the table: destroys every used entry, frees the entry block and resets the counts.
void ScatterTable::FUN_141636cb0()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_141642880(entry, &entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
            ++entry;
        }
        heap->FUN_141b14580(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    lastFree = 0;
}
}   // namespace f4m_141636cb0

// @f4 0x141636d50
namespace f4m_141636d50 {
struct ValueHandle_1426e77e0;

// One chained hash-map slot.  src: reasoned name
struct MapEntry_141636d50
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_141636d50* next;       // 0x18
};

// src: reasoned name
struct HashMap_141636d50
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141636d50* buckets;    // 0x20
};

void FUN_141b41e60(ValueHandle_1426e77e0* value);
void FUN_141b14580(void* allocator, void* memory);
void FUN_141b41e60(MapEntry_141636d50* entry);
void FUN_141642890(MapEntry_141636d50* entry, uint64_t* value);

void FUN_141636d50(HashMap_141636d50* map)
{
    MapEntry_141636d50* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_141642890(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60((ValueHandle_1426e77e0*)&entry->value);
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141636d50

// @f4 0x141636e10
namespace f4m_141636e10 {
struct ValueHandle_1426e77e0;

struct MapEntry_141636e10
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10[16];              
    MapEntry_141636e10* next;        
};

struct HashMap_141636e10
{
    uint32_t unk00;                  
    uint32_t count;                  
    uint32_t unk08;                  
    uint32_t unk0c;                  
    uint32_t unk10;                  
    uint32_t unk14;                  
    void* allocator;                 
    MapEntry_141636e10* buckets;     
};

void FUN_141b14580(void* allocator, void* memory);
void FUN_1416428a0(MapEntry_141636e10* entry, uint64_t* value);
void FUN_141b41e60(ValueHandle_1426e77e0*);

void FUN_141636e10(HashMap_141636e10* map)
{
    MapEntry_141636e10* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1416428a0(entry, &entry->unk08);
                    entry->next = 0;
                    FUN_141b41e60((ValueHandle_1426e77e0*)entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141636e10

// @f4 0x141636ec0
namespace f4m_141636ec0 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void FUN_1416428b0(Entry* entry, uint64_t* value);
void FUN_141b14580(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void FUN_141636ec0(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_1416428b0(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace f4m_141636ec0

// @f4 0x141636f70
namespace f4m_141636f70 {
struct ValueHandle_1426e77e0;

// One chained hash-map slot.  src: reasoned name
struct MapEntry_141636f70
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry_141636f70* next;       // 0x18
};

// src: reasoned name
struct HashMap_141636f70
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141636f70* buckets;    // 0x20
};

void FUN_141b41e60(ValueHandle_1426e77e0* value);
void FUN_141b14580(void* allocator, void* memory);
void FUN_141b41e60(MapEntry_141636f70* entry);
void FUN_1416428d0(MapEntry_141636f70* entry, uint64_t* value);

void FUN_141636f70(HashMap_141636f70* map)
{
    MapEntry_141636f70* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1416428d0(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60((ValueHandle_1426e77e0*)&entry->value);
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace f4m_141636f70
