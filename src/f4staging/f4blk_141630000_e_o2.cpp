// src/f4staging/f4blk_141630000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14163e090
namespace f4m_14163e090 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163e090 {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item_14163e090() {
        FUN_141b41e60(&b);
        FUN_141b41e60(&a);
    }
};

struct Page_14163e090 {
    Item_14163e090 items[32];
    Page_14163e090* next;
};

struct ChunkQueue_14163e090 {
    uint64_t unk00;
    Page_14163e090* head;
    Page_14163e090** tailNext;
    Page_14163e090* tail;
    Page_14163e090* freeList;
    Item_14163e090* headPtr;
    Item_14163e090* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e090* cur, Page_14163e090* next, bool freePages) {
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

// Destroys queued string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163e090::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e090();
        Page_14163e090* cur = head;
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
            Page_14163e090* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e090

// @f4 0x14163e1f0
namespace f4m_14163e1f0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163e1f0 {
    void* str;
    uint8_t unk08[0x88];

    ~Item_14163e1f0() {
        FUN_141b41e60(this);
    }
};

struct Page_14163e1f0 {
    Item_14163e1f0 items[32];
    Page_14163e1f0* next;
};

struct ChunkQueue_14163e1f0 {
    uint64_t unk00;
    Page_14163e1f0* head;
    Page_14163e1f0** tailNext;
    Page_14163e1f0* tail;
    Page_14163e1f0* freeList;
    Item_14163e1f0* headPtr;
    Item_14163e1f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e1f0* cur, Page_14163e1f0* next, bool freePages) {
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

// Destroys remaining 144-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163e1f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e1f0();
        Page_14163e1f0* cur = head;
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
            Page_14163e1f0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e1f0

// @f4 0x14163e340
namespace f4m_14163e340 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163e340 {
    void* str;
    uint64_t unk08;

    ~Item_14163e340() {
        FUN_141b41e60(this);
    }
};

struct Page_14163e340 {
    Item_14163e340 items[32];
    Page_14163e340* next;
};

struct ChunkQueue_14163e340 {
    uint64_t unk00;
    Page_14163e340* head;
    Page_14163e340** tailNext;
    Page_14163e340* tail;
    Page_14163e340* freeList;
    Item_14163e340* headPtr;
    Item_14163e340* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e340* cur, Page_14163e340* next, bool freePages) {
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

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163e340::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e340();
        Page_14163e340* cur = head;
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
            Page_14163e340* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e340

// @f4 0x14163e490
namespace f4m_14163e490 {
// BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedLookAtModifierData>,
//                BSTObjectArenaScrapAlloc, 32>  // src: PDB 1.10.155

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
    void FUN_141b138c0(void* pPage);
};

struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    struct Page
    {
        char cBuffer[0xB00];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void Clear(bool abFreeMemory);
};

void FUN_14163f680(BSTObjectArena* pArena, bool abFreeMemory);

// Drops the live elements, then walks the used pages and the free list,
// returning the pages to the free list or to the scrap allocator.
void BSTObjectArena::Clear(bool abFreeMemory)
{
    while (this->Size != 0)
        FUN_14163f680(this, abFreeMemory);

    while (this->pHead != nullptr)
    {
        Page* next = this->pHead->pNext;
        if (this->pHead == this->pCurr)
        {
            this->pCurrAddPos = nullptr;
            this->pCurrHeadPos = nullptr;
            this->ppTail = &this->pHead;
            this->pCurr = nullptr;
        }
        else
        {
            this->pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory)
        {
            this->FUN_141b138c0(this->pHead);
        }
        else
        {
            this->pHead->pNext = this->pAvail;
            this->pAvail = this->pHead;
        }
        this->pHead = next;
    }

    this->pCurr = nullptr;
    this->pCurrAddPos = nullptr;
    this->pCurrHeadPos = nullptr;
    this->ppTail = &this->pHead;

    if (abFreeMemory && this->pAvail != nullptr)
    {
        do
        {
            Page* pNext = this->pAvail->pNext;
            this->FUN_141b138c0(this->pAvail);
            this->pAvail = pNext;
        } while (this->pAvail != nullptr);
    }
}
}   // namespace f4m_14163e490

// @f4 0x14163e590
namespace f4m_14163e590 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct FixedStr_14163e590 { void* s; ~FixedStr_14163e590() { FUN_141b41e60(this); } };
struct Item_14163e590 { FixedStr_14163e590 a; FixedStr_14163e590 b; uint8_t pad[8]; };
struct Page_14163e590 { Item_14163e590 items[32]; Page_14163e590* next; };
struct ChunkQueue_14163e590 {
    uint64_t unk00; Page_14163e590* head; Page_14163e590** tailNext; Page_14163e590* tail;
    Page_14163e590* freeList; Item_14163e590* headPtr; Item_14163e590* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_14163e590* next = head->next;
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
void ChunkQueue_14163e590::Clear(bool freePages) {
    while (count != 0) { curItem->~Item_14163e590(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_14163e590* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_14163e590

// @f4 0x14163e6f0
namespace f4m_14163e6f0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163e6f0 {
    uint64_t str[2];
    uint64_t pad10[2];
    ~Item_14163e6f0() {
        FUN_141b41e60(this);
    }
};

struct Page_14163e6f0 {
    Item_14163e6f0 items[32];
    Page_14163e6f0* next;
};

struct ChunkQueue_14163e6f0 {
    uint64_t unk00;
    Page_14163e6f0* head;
    Page_14163e6f0** tailNext;
    Page_14163e6f0* tail;
    Page_14163e6f0* freeList;
    Item_14163e6f0* headPtr;
    Item_14163e6f0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e6f0* cur, Page_14163e6f0* next, bool freePages) {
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

// Destroys queued 32-byte string entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163e6f0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e6f0();
        Page_14163e6f0* cur = head;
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
            Page_14163e6f0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e6f0

// @f4 0x14163e840
namespace f4m_14163e840 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163e840 {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item_14163e840() {
        FUN_141b41e60(&b);
        FUN_141b41e60(&a);
    }
};

struct Page_14163e840 {
    Item_14163e840 items[32];
    Page_14163e840* next;
};

struct ChunkQueue_14163e840 {
    uint64_t unk00;
    Page_14163e840* head;
    Page_14163e840** tailNext;
    Page_14163e840* tail;
    Page_14163e840* freeList;
    Item_14163e840* headPtr;
    Item_14163e840* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e840* cur, Page_14163e840* next, bool freePages) {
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

// Destroys queued 40-byte string pairs and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_14163e840::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e840();
        Page_14163e840* cur = head;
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
            Page_14163e840* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e840

// @f4 0x14163e9a0
namespace f4m_14163e9a0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163e9a0 {
    void* str;
    uint8_t unk08[0x98];

    ~Item_14163e9a0() {
        FUN_141b41e60(this);
    }
};

struct Page_14163e9a0 {
    Item_14163e9a0 items[32];
    Page_14163e9a0* next;
};

struct ChunkQueue_14163e9a0 {
    uint64_t unk00;
    Page_14163e9a0* head;
    Page_14163e9a0** tailNext;
    Page_14163e9a0* tail;
    Page_14163e9a0* freeList;
    Item_14163e9a0* headPtr;
    Item_14163e9a0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163e9a0* cur, Page_14163e9a0* next, bool freePages) {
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

// Destroys remaining 160-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163e9a0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163e9a0();
        Page_14163e9a0* cur = head;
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
            Page_14163e9a0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163e9a0

// @f4 0x14163eaf0
namespace f4m_14163eaf0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_14163eaf0 {
    void* str;
    uint8_t unk08[0x68];

    ~Item_14163eaf0() {
        FUN_141b41e60(this);
    }
};

struct Page_14163eaf0 {
    Item_14163eaf0 items[32];
    Page_14163eaf0* next;
};

struct ChunkQueue_14163eaf0 {
    uint64_t unk00;
    Page_14163eaf0* head;
    Page_14163eaf0** tailNext;
    Page_14163eaf0* tail;
    Page_14163eaf0* freeList;
    Item_14163eaf0* headPtr;
    Item_14163eaf0* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163eaf0* cur, Page_14163eaf0* next, bool freePages) {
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

// Destroys remaining 112-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163eaf0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163eaf0();
        Page_14163eaf0* cur = head;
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
            Page_14163eaf0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163eaf0

// @f4 0x14163ec40
namespace f4m_14163ec40 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Str_14163ec40 {
    void* ptr;

    ~Str_14163ec40() {
        FUN_141b41e60(this);
    }
};

struct Item_14163ec40 {
    Str_14163ec40 s00;
    Str_14163ec40 s08;
};

struct Page_14163ec40 {
    Item_14163ec40 items[32];
    Page_14163ec40* next;
};

struct ChunkQueue_14163ec40 {
    uint64_t unk00;
    Page_14163ec40* head;
    Page_14163ec40** tailNext;
    Page_14163ec40* tail;
    Page_14163ec40* freeList;
    Item_14163ec40* headPtr;
    Item_14163ec40* curItem;
    uint32_t count;

    void PopFrontPage(Page_14163ec40* cur, Page_14163ec40* next, bool freePages) {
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

// Destroys remaining string-pair items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_14163ec40::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_14163ec40();
        Page_14163ec40* cur = head;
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
            Page_14163ec40* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_14163ec40

// @f4 0x14163eda0
namespace f4m_14163eda0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct FixedStr_14163eda0 { void* s; ~FixedStr_14163eda0() { FUN_141b41e60(this); } };
struct Item_14163eda0 { FixedStr_14163eda0 str; uint8_t pad[8]; };
struct Page_14163eda0 { Item_14163eda0 items[32]; Page_14163eda0* next; };
struct ChunkQueue_14163eda0 {
    uint64_t unk00; Page_14163eda0* head; Page_14163eda0** tailNext; Page_14163eda0* tail;
    Page_14163eda0* freeList; Item_14163eda0* headPtr; Item_14163eda0* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_14163eda0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { FUN_141b138c0(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Destroys remaining items and recycles or frees active pages.
// src: reasoned name
void ChunkQueue_14163eda0::Clear(bool freePages) {
    while (count != 0) { curItem->~Item_14163eda0(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_14163eda0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_14163eda0

// @f4 0x14163eef0
namespace f4m_14163eef0 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_14163eef0 {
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

struct SmartPtr_14163eef0 {
    RefObj_14163eef0* ptr;
    ~SmartPtr_14163eef0() {
        if (ptr) ptr->DecRef();
    }
};

struct Page_14163eef0 { SmartPtr_14163eef0 items[32]; Page_14163eef0* next; };
struct ChunkQueue_14163eef0 {
    uint64_t unk00; Page_14163eef0* head; Page_14163eef0** tailNext; Page_14163eef0* tail;
    Page_14163eef0* freeList; SmartPtr_14163eef0* headPtr; SmartPtr_14163eef0* curItem; uint32_t count;
    void PopFront(bool freePages) {
        Page_14163eef0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        if (freePages) { FUN_141b138c0(this, head); }
        else { head->next = freeList; freeList = head; }
        head = next;
    }
    void Clear(bool freePages);
};

// Releases queued reference-counted pointers and frees or recycles pages.
// src: reasoned name
void ChunkQueue_14163eef0::Clear(bool freePages) {
    while (count != 0) { curItem->~SmartPtr_14163eef0(); ++curItem; if (curItem >= &head->items[32]) PopFront(freePages); --count; }
    while (head != NULL) { PopFront(freePages); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    if (freePages) {
        while (freeList != NULL) { Page_14163eef0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    }
}
}   // namespace f4m_14163eef0
