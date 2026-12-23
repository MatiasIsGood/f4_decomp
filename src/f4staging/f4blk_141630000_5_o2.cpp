// src/f4staging/f4blk_141630000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include "BSTArray.h"

// @f4 0x141635070
namespace f4m_141635070 {
// src: reasoned layout: a member at +0x10 torn down after FUN_14163dca0
struct Object_141635070 {
    void* unk00;    // 00
    void* unk08;    // 08
    char member[8]; // 10
};

void FUN_14163dca0(Object_141635070* object, bool flag);
void FUN_141b10fc0(void* member);

// src: reasoned; FUN_14163dca0(object, true), then FUN_141b10fc0 on the +0x10 member (a destructor-like teardown). Name unknown.
void FUN_141635070(Object_141635070* object)
{
    FUN_14163dca0(object, true);
    FUN_141b10fc0(object->member);
}
}   // namespace f4m_141635070

// @f4 0x141635090
namespace f4m_141635090 {
struct RefBase_141635090 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_141635090 { RefBase_141635090* obj; uint64_t unk08; };

struct ScrapArr_141635090 {
    Elem_141635090* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_141635090();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_141635090::FUN_141635090() {
    Elem_141635090* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_141635090

// @f4 0x1416351a0
namespace f4m_1416351a0 {
struct Node_1416351a0 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_1416351a0* next;
    };
    uint32_t count;
};

struct Tree_1416351a0;
extern "C" void FUN_141629a60(Tree_1416351a0* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_1416351a0* self, void* node);
extern "C" void FUN_141b13890(Tree_1416351a0* self);

struct Tree_1416351a0 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_1416351a0* root;
    Node_1416351a0* freeList;

    void FUN_1416351a0();
};

void Tree_1416351a0::FUN_1416351a0() {
    Node_1416351a0* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_141629a60(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_141629a60(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_1416351a0* cur = freeList; cur != nullptr; ) {
        Node_1416351a0* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_1416351a0

// @f4 0x141635330
namespace f4m_141635330 {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
};

void FUN_141b111f0(ArrayStorage* storage);
void FUN_141b10fc0(uint32_t* count);
void FUN_141b11250(ArrayStorage* storage);

struct Array
{
    ArrayStorage storage;
    uint32_t count;

    void Destroy()
    {
        if (storage.entries)
        {
            FUN_141b111f0(&storage);
            count = 0;
        }
        FUN_141b10fc0(&count);
        return FUN_141b11250(&storage);
    }
};

struct ArrayCollection
{
    const void* dispatch;
    Array primary;
    Array secondary;
    Array scratch;

    void FUN_141635330();
};

void ArrayCollection::FUN_141635330()
{
    scratch.Destroy();
    secondary.Destroy();
    return primary.Destroy();
}
}   // namespace f4m_141635330

// @f4 0x1416353d0
namespace f4m_1416353d0 {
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
void FUN_1416353d0(Object* object) {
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
}   // namespace f4m_1416353d0

// @f4 0x141635470
namespace f4m_141635470 {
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
void FUN_141635470(Object* object) {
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
}   // namespace f4m_141635470

// @f4 0x141635510
namespace f4m_141635510 {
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
void FUN_141635510(Object* object) {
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
}   // namespace f4m_141635510

// @f4 0x1416355b0
namespace f4m_1416355b0 {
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
void FUN_1416355b0(Object* object) {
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
}   // namespace f4m_1416355b0

// @f4 0x141635740
namespace f4m_141635740 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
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
void FUN_141635740(ObjectArena* arena)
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
}   // namespace f4m_141635740

// @f4 0x141635860
namespace f4m_141635860 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141635860 { void* str; uint64_t val; ~Item_141635860() { FUN_141b41e60(this); } };
struct Page_141635860 { Item_141635860 items[32]; Page_141635860* next; };
struct ChunkQueue_141635860 {
    uint64_t unk00; Page_141635860* head; Page_141635860** tailNext; Page_141635860* tail;
    Page_141635860* freeList; Item_141635860* headPtr; Item_141635860* curItem; uint32_t count;
    void PopFrontPage(Page_141635860* cur, Page_141635860* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_141635860();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635860::~ChunkQueue_141635860() {
    while (count != 0) { curItem->~Item_141635860(); Page_141635860* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141635860* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_141635860

// @f4 0x141635980
namespace f4m_141635980 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct FixedStr_141635980 { void* s; ~FixedStr_141635980() { FUN_141b41e60(this); } };
struct Item_141635980 { FixedStr_141635980 a; FixedStr_141635980 b; uint8_t pad1[8]; };
struct Page_141635980 { Item_141635980 items[32]; Page_141635980* next; };
struct ChunkQueue_141635980 {
    uint64_t unk00; Page_141635980* head; Page_141635980** tailNext; Page_141635980* tail;
    Page_141635980* freeList; Item_141635980* headPtr; Item_141635980* curItem; uint32_t count;
    void PopFrontPage(Page_141635980* cur, Page_141635980* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_141635980();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635980::~ChunkQueue_141635980() {
    while (count != 0) { curItem->~Item_141635980(); Page_141635980* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141635980* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_141635980

// @f4 0x141635ab0
namespace f4m_141635ab0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141635ab0 {
    uint64_t unk00[18];
    ~Item_141635ab0() {
        FUN_141b41e60(this);
    }
};

struct Page_141635ab0 {
    Item_141635ab0 items[32];
    Page_141635ab0* next;
};

struct ChunkQueue_141635ab0 {
    uint64_t unk00;
    Page_141635ab0* head;
    Page_141635ab0** tailNext;
    Page_141635ab0* tail;
    Page_141635ab0* freeList;
    Item_141635ab0* headPtr;
    Item_141635ab0* curItem;
    uint32_t count;

    void PopFrontPage(Page_141635ab0* cur, Page_141635ab0* next) {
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

    ~ChunkQueue_141635ab0();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635ab0::~ChunkQueue_141635ab0() {
    while (count != 0) {
        curItem->~Item_141635ab0();
        Page_141635ab0* cur = head;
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
        Page_141635ab0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141635ab0

// @f4 0x141635bd0
namespace f4m_141635bd0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Item_141635bd0 {
    BSFixedString name;
    uint64_t unk08;
};

struct Page_141635bd0 {
    Item_141635bd0 items[32];
    Page_141635bd0* next;
};

struct ChunkQueue_141635bd0 {
    uint64_t unk00;
    Page_141635bd0* head;
    Page_141635bd0** tailNext;
    Page_141635bd0* tail;
    Page_141635bd0* freeList;
    Item_141635bd0* headPtr;
    Item_141635bd0* curItem;
    uint32_t count;

    void PopFrontPage(Page_141635bd0* cur, Page_141635bd0* next) {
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

    ~ChunkQueue_141635bd0();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635bd0::~ChunkQueue_141635bd0() {
    while (count != 0) {
        curItem->name.~BSFixedString();
        Page_141635bd0* cur = head;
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
        Page_141635bd0* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141635bd0

// @f4 0x141635e60
namespace f4m_141635e60 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct FixedStr_141635e60 { void* s; ~FixedStr_141635e60() { FUN_141b41e60(this); } };
struct Item_141635e60 { FixedStr_141635e60 a; FixedStr_141635e60 b; uint8_t pad1[8]; };
struct Page_141635e60 { Item_141635e60 items[32]; Page_141635e60* next; };
struct ChunkQueue_141635e60 {
    uint64_t unk00; Page_141635e60* head; Page_141635e60** tailNext; Page_141635e60* tail;
    Page_141635e60* freeList; Item_141635e60* headPtr; Item_141635e60* curItem; uint32_t count;
    void PopFrontPage(Page_141635e60* cur, Page_141635e60* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, cur); head = next;
    }
    ~ChunkQueue_141635e60();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635e60::~ChunkQueue_141635e60() {
    while (count != 0) { curItem->~Item_141635e60(); Page_141635e60* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_141635e60* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_141635e60

// @f4 0x141635f90
namespace f4m_141635f90 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct Item_141635f90 {
    uint64_t unk00[4];
    ~Item_141635f90() {
        FUN_141b41e60(this);
    }
};

struct Page_141635f90 {
    Item_141635f90 items[32];
    Page_141635f90* next;
};

struct ChunkQueue_141635f90 {
    uint64_t unk00;
    Page_141635f90* head;
    Page_141635f90** tailNext;
    Page_141635f90* tail;
    Page_141635f90* freeList;
    Item_141635f90* headPtr;
    Item_141635f90* curItem;
    uint32_t count;

    void PopFrontPage(Page_141635f90* cur, Page_141635f90* next) {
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

    ~ChunkQueue_141635f90();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue_141635f90::~ChunkQueue_141635f90() {
    while (count != 0) {
        curItem->~Item_141635f90();
        Page_141635f90* cur = head;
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
        Page_141635f90* next = freeList->next;
        FUN_141b138c0(this, freeList);
        freeList = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_141635f90
