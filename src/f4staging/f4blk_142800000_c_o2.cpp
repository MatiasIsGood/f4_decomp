// src/f4staging/f4blk_142800000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x14280c2a0
namespace f4m_14280c2a0 {
struct QueueElement
{
    uint64_t unk00;
    uint64_t unk08;
};

struct QueueBlock
{
    QueueElement elements[512];
    QueueBlock* next;
};

struct ScrapAllocator;

struct BlockQueue
{
    ScrapAllocator* allocator;
    QueueBlock* head;
    QueueBlock** tailLink;
    QueueBlock* tail;
    QueueBlock* freeBlocks;
    QueueElement* writePos;
    QueueElement* readPos;
    uint32_t count;

    void FUN_141b138c0(QueueBlock* block);
    void FUN_141b13890();
    void FUN_14280c2a0();

    void ReleaseHeadBlock()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            writePos = 0;
            readPos = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readPos = next->elements;
        }
        FUN_141b138c0(head);
        head = next;
    }

    void PopFront()
    {
        QueueElement* end = head->elements + 512;
        if (++readPos >= end)
            ReleaseHeadBlock();
    }
};

// Drops every queued element, then frees the used and the spare blocks.
void BlockQueue::FUN_14280c2a0()
{
    while (count != 0) {
        PopFront();
        --count;
    }
    while (head)
        ReleaseHeadBlock();
    tail = 0;
    writePos = 0;
    readPos = 0;
    tailLink = &head;
    while (freeBlocks) {
        QueueBlock* next = freeBlocks->next;
        FUN_141b138c0(freeBlocks);
        freeBlocks = next;
    }
    FUN_141b13890();
}
}   // namespace f4m_14280c2a0

// @f4 0x14280c3e0
namespace f4m_14280c3e0 {
extern "C" {
void FUN_14280d020(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_14280c3e0(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_14280d020(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_14280c3e0

// @f4 0x14280c4a0
namespace f4m_14280c4a0 {
extern "C" {
void FUN_14280d030(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_14280c4a0(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 24)) {
                FUN_14280d030(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 24) = nullptr;
            }
            entries += 32;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_14280c4a0

// @f4 0x14280c710
namespace f4m_14280c710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14280c2a0(void*, int);

void* FUN_14280c710(void* apArg1, int apArg2)
{
    FUN_14280c2a0(apArg1, apArg2);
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
}   // namespace f4m_14280c710

// @f4 0x14280c770
namespace f4m_14280c770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_14280c770(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_14280c770

// @f4 0x14280c7c0
namespace f4m_14280c7c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* FUN_14280c7c0(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apObject, 0);
    }
    return apObject;
}
}   // namespace f4m_14280c7c0

// @f4 0x14280c820
namespace f4m_14280c820 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14280c820(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14280c820

// @f4 0x14280c870
namespace f4m_14280c870 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14280c870(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 32;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14280c870

// @f4 0x14280c8c0
namespace f4m_14280c8c0 {
struct Page
{
    unsigned char data[0x2000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x2000 && page->next)
            where = page->next->data;
        return where;
    }

    Position* FUN_14280c8c0(Position* result) const;

    uint8_t unknown000[0x8];
    void* owner;
    uint8_t unknown010[0x8];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position* PagedBuffer::FUN_14280c8c0(Position* result) const
{
    *result = current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
    return result;
}
}   // namespace f4m_14280c8c0

// @f4 0x14280c9b0
namespace f4m_14280c9b0 {
extern "C" void FUN_141b138c0(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[16];
    };

    struct Page {
        Elem items[512];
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

    void FUN_14280c9b0(bool freePages);
};

void BSTObjectArena::FUN_14280c9b0(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 512) {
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
}   // namespace f4m_14280c9b0

// @f4 0x14280cb00
namespace f4m_14280cb00 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSPreCulledObjects::ObjectRecord (16 bytes, read from the page size).  src: reasoned
struct BSPreCulledObjects_ObjectRecordItem {
    uint8_t bytes[0x10];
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
void BSTObjectArena<BSPreCulledObjects_ObjectRecordItem, BSTObjectArenaScrapAlloc, 512>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSPreCulledObjects_ObjectRecordItem*>(link)) {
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
}   // namespace f4m_14280cb00

// @f4 0x14280cbd0
namespace f4m_14280cbd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14280cbd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14280cbd0

// @f4 0x14280cc10
namespace f4m_14280cc10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14280cc10(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14280cc10

// @f4 0x14280cdc0
namespace f4m_14280cdc0 {
namespace BSCRC32 { void GenerateCRC(uint32_t& aCRC, uint32_t aData, uint32_t aSeed); }

struct Tuple_14280cdc0
{
    void (*first)(void*, bool);
    void* second;
    Tuple_14280cdc0& operator=(const Tuple_14280cdc0& o)
    {
        if (&o != this)
        {
            first = o.first;
            second = o.second;
        }
        return *this;
    }
};

struct Entry_14280cdc0
{
    uint32_t key;               // 0x00
    Tuple_14280cdc0 value;      // 0x08
    Entry_14280cdc0* next;      // 0x18
};

struct Table_14280cdc0
{
    uint32_t pad00;
    uint32_t capacity;          // 0x04
    char pad08[8];
    Entry_14280cdc0* sentinel;  // 0x10
    char pad18[8];
    Entry_14280cdc0* entries;   // 0x20

    Entry_14280cdc0* Find(uint32_t key, uint32_t hash) const
    {
        Entry_14280cdc0* result = 0;
        if (entries)
        {
            Entry_14280cdc0* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x14280cdc0
bool FUN_14280cdc0(const Table_14280cdc0* table, const uint32_t& aKey, Tuple_14280cdc0& aValue)
{
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);
    Entry_14280cdc0* entry = table->Find(aKey, hash);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace f4m_14280cdc0

// @f4 0x14280ce60
namespace f4m_14280ce60 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_14280ce60(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_14280ce60

// @f4 0x14280ceb0
namespace f4m_14280ceb0 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_14280ceb0(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_14280ceb0

// @f4 0x14280cf00
namespace f4m_14280cf00 {
// FUN_14280cf00: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14280cf00 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14280cf00(const Entry_14280cf00* a_it, const Entry_14280cf00* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14280cf00* FUN_14280cf00(Entry_14280cf00* a_begin, Entry_14280cf00* a_end)
{
    while (IsEmpty_14280cf00(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14280cf00

// @f4 0x14280cf20
namespace f4m_14280cf20 {
// FUN_14280cf20: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14280cf20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14280cf20(const Entry_14280cf20* a_it, const Entry_14280cf20* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14280cf20* FUN_14280cf20(Entry_14280cf20* a_begin, Entry_14280cf20* a_end)
{
    while (IsEmpty_14280cf20(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14280cf20

// @f4 0x14280cf40
namespace f4m_14280cf40 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_14280cf40(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_14280cf40

// @f4 0x14280cf60
namespace f4m_14280cf60 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_14280cf60(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_14280cf60

// @f4 0x14280cf80
namespace f4m_14280cf80 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_14280cf80(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_14280cf80

// @f4 0x14280cfa0
namespace f4m_14280cfa0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_14280cfa0(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_14280cfa0

// @f4 0x14280cfc0
namespace f4m_14280cfc0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14280cfc0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14280cfc0

// @f4 0x14280cfd0
namespace f4m_14280cfd0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14280cfd0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14280cfd0

// @f4 0x14280cfe0
namespace f4m_14280cfe0 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void FUN_14280cfe0(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace f4m_14280cfe0
