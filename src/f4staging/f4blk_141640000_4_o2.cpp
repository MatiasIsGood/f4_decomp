// src/f4staging/f4blk_141640000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x141644080
namespace f4m_141644080 {
struct Entry_141644080 {
    uint64_t key;
    uint8_t pad_key[32];
    Entry_141644080* next;
};

extern "C" Entry_141644080* FUN_141b13f70(void* alloc, size_t size, size_t align);
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void FUN_1416464b0(void* table, Entry_141644080* entries, uint32_t hash, Entry_141644080* src);
extern "C" void FUN_141b14580(void* alloc, void* ptr);

struct ScatterTable_141644080 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry_141644080* entries;
    void Rehash();
};

static inline Entry_141644080* AllocEntries_141644080(void* alloc, uint32_t n) {
    return FUN_141b13f70(alloc, sizeof(Entry_141644080) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable_141644080::Rehash()
{
    uint32_t oldCap = capacity;
    Entry_141644080* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry_141644080* newEntries = AllocEntries_141644080(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry_141644080* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry_141644080* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                FUN_1416464b0(this, entries, h, cur);
            }
            ++cur;
        }
        FUN_141b14580(alloc, oldEntries);
    }
}
}   // namespace f4m_141644080

// @f4 0x141644150
namespace f4m_141644150 {
struct ScrapHeap_141644150;
void* FUN_141b13f70(ScrapHeap_141644150* heap, uint64_t size, uint64_t alignment) throw();
void FUN_141b14580(ScrapHeap_141644150* heap, void* ptr) throw();
void FUN_141b10830(uint32_t* result, uint64_t data, uint32_t seed) throw();

struct Entry_141644150
{
    const char* key;            // 0x00
    char value[0x98];           // 0x08
    Entry_141644150* next;      // 0xa0
};

struct Table_141644150
{
    char pad00[4];
    uint32_t capacity;          // 0x04
    uint32_t freeCount;         // 0x08
    uint32_t freeIdx;           // 0x0c
    char pad10[8];
    ScrapHeap_141644150* heap;  // 0x18
    Entry_141644150* entries;   // 0x20
};

bool FUN_141646650(Table_141644150* table, Entry_141644150* entries, uint32_t hash, Entry_141644150* entry) throw();

// src: PC_PDB_2019 0x141644150
void FUN_141644150(Table_141644150* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry_141644150* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry_141644150* newEntries = (Entry_141644150*)FUN_141b13f70(table->heap, (uint64_t)newCapacity * sizeof(Entry_141644150), 16);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->freeIdx = newCapacity;
    table->entries = newEntries;
    if (newEntries)
    {
        Entry_141644150* p = newEntries;
        for (uint32_t n = newCapacity; n != 0; n--, p++)
            p->next = 0;
    }
    if (oldEntries)
    {
        Entry_141644150* it = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0)
        {
            remaining--;
            if (it->next)
            {
                uint32_t hash;
                FUN_141b10830(&hash, (uint64_t)it->key, 0);
                FUN_141646650(table, table->entries, hash, it);
            }
            it++;
        }
        FUN_141b14580(table->heap, oldEntries);
    }
}
}   // namespace f4m_141644150

// @f4 0x141644230
namespace f4m_141644230 {
void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);  // CRC32 of the key

struct TableEntry
{
	void*       key;          // 00
	uint8_t     value[0x68];  // 08
	TableEntry* next;         // 70 (nullptr = empty slot)
};

struct TableAllocator
{
	void* FUN_141b13f70(uint64_t a_size, uint32_t a_alignment);  // allocate
	void FUN_141b14580(void* a_block);                           // free
};

// src: reasoned - doubles the scatter table (8 slots when empty) and re-inserts every entry.
struct GrowableTable
{
	void FUN_141646810(TableEntry* a_entries, uint32_t a_hash, TableEntry* a_entry);  // insert during rehash
	void FUN_141644230();

	uint32_t        unk00;      // 00
	uint32_t        capacity;   // 04
	uint32_t        freeCount;  // 08
	uint32_t        goodSize;   // 0C
	uint64_t        unk10;      // 10
	TableAllocator* allocator;  // 18
	TableEntry*     entries;    // 20
};

void GrowableTable::FUN_141644230()
{
	uint32_t oldCapacity = capacity;
	TableEntry* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	TableEntry* fresh = static_cast<TableEntry*>(allocator->FUN_141b13f70(static_cast<uint64_t>(newCapacity) * sizeof(TableEntry), 0x10));
	capacity = newCapacity;
	freeCount = newCapacity;
	goodSize = newCapacity;
	entries = fresh;
	if (fresh) {
		TableEntry* entry = fresh;
		for (uint32_t n = newCapacity; n; --n, ++entry)
			entry->next = 0;
	}
	if (oldEntries) {
		TableEntry* entry = oldEntries;
		for (uint32_t n = oldCapacity; n; ++entry) {
			--n;
			if (entry->next) {
				uint32_t hash;
				FUN_141b10830(&hash, entry->key, 0);
				FUN_141646810(entries, hash, entry);
			}
		}
		allocator->FUN_141b14580(oldEntries);
	}
}
}   // namespace f4m_141644230

// @f4 0x141644300
namespace f4m_141644300 {
// Element of the hashed array (0x18 bytes).
struct Node141644300 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls141644300 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node141644300* f20;     // +0x20 data

    void FUN_141644300();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_1416469b0(Cls141644300*, Node141644300*, int, Node141644300*);
extern void FUN_141b14580(void*, void*);

void Cls141644300::FUN_141644300()
{
    uint32_t count = f04;
    Node141644300* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node141644300* data = (Node141644300*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node141644300), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node141644300* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node141644300* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_1416469b0(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_141644300

// @f4 0x1416443d0
namespace f4m_1416443d0 {
// src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity : 31;     // 0x00
    uint32_t isLocal : 1;       // bit 31: elements stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct BSTTuple_int_PushediStateInfo
{
    char data[24];
};

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> > : public BSTSmallArrayHeapAllocator<24>
{
public:
    void Remove(uint32_t aiIndex, uint32_t aiHowMany);
    void* Data() { return isLocal ? (void*)local : heap; }

    BSTArrayBase base;          // 0x20
};

// src: PC_PDB_2019 0x1416443d0
void BSTArray<BSTTuple_int_PushediStateInfo, BSTSmallArrayHeapAllocator<24> >::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (Data())
            base.size = 0;
        return;
    }
    uint32_t count = base.size - aiIndex - aiHowMany;
    base.MoveItems(Data(), aiIndex, aiIndex + aiHowMany, count, sizeof(BSTTuple_int_PushediStateInfo));
    base.size -= aiHowMany;
}
}   // namespace f4m_1416443d0

// @f4 0x141644450
namespace f4m_141644450 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct StringPair_141644450 {
    BSFixedString first;
    BSFixedString second;
    ~StringPair_141644450() throw() {}
};

struct PairArray_141644450 {
    BSScrapArrayAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x18

    // src: PC_PDB_2019 0x141644450
    void Remove(uint32_t aiIndex, uint32_t aiHowMany);
};

void PairArray_141644450::Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        StringPair_141644450* item = (StringPair_141644450*)allocator.data;
        if (item)
        {
            uint32_t n = base.size;
            if (n != 0)
            {
                uint64_t i = n;
                do
                {
                    item->~StringPair_141644450();
                    ++item;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
    }
    else
    {
        StringPair_141644450* item = (StringPair_141644450*)allocator.data + aiIndex;
        if (aiHowMany != 0)
        {
            uint64_t i = aiHowMany;
            do
            {
                item->~StringPair_141644450();
                ++item;
                --i;
            } while (i != 0);
        }
        base.MoveItems(allocator.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, sizeof(StringPair_141644450));
        base.size -= aiHowMany;
    }
}
}   // namespace f4m_141644450

// @f4 0x141644530
namespace f4m_141644530 {
// A fixed string is one pointer, with an out-of-line destructor.  src: PC_PDB_2019
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

namespace BShkbAnimationGraph {

// A pushed speed contour entry: the fixed string lies at offset 0x08.  src: PC_PDB_2019
struct PushedSpeedContourInfo {
    uint64_t contourId;
    BSFixedString contourName;
    uint64_t speed;
};

}  // namespace BShkbAnimationGraph

// The small-array allocator keeps one element inline when the high bit of flags is set.  src: RTTI
template <unsigned int ITEM_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t flags;
    uint32_t reserved;
    union {
        void* heapData;
        uint8_t inlineStorage[ITEM_SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644530
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo,
              BSTSmallArrayHeapAllocator<24> >::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo T;
    uint32_t* pSize = &this->BSTArrayBase::size;
    const uint32_t count = *pSize;

    if (aiHowMany == count)
    {
        T* elements = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                    : reinterpret_cast<T*>(heapData);
        if (elements)
        {
            T* cursor = (flags >> 31) ? reinterpret_cast<T*>(inlineStorage)
                                      : reinterpret_cast<T*>(heapData);
            for (uint32_t i = 0; i < count; ++i)
                cursor[i].contourName.~BSFixedString();
            *pSize = 0;
        }
    }
    else
    {
        T* elements = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                            : reinterpret_cast<T*>(heapData);
        T* first = elements + aiIndex;
        for (uint32_t i = 0; i < aiHowMany; ++i)
            first[i].contourName.~BSFixedString();

        const uint32_t remaining = *pSize - aiIndex - aiHowMany;
        T* moved = (flags & 0x80000000u) ? reinterpret_cast<T*>(inlineStorage)
                                         : reinterpret_cast<T*>(heapData);
        reinterpret_cast<BSTArrayBase*>(pSize)->MoveItems(moved, aiIndex, aiIndex + aiHowMany,
                                                          remaining, sizeof(T));
        *pSize -= aiHowMany;
    }
}
}   // namespace f4m_141644530

// @f4 0x141644640
namespace f4m_141644640 {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void FUN_141644530(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** FUN_141644640(SmallArray* self, Element** result, Iterator* position)
{
    Iterator item = *position;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    FUN_141644530(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace f4m_141644640

// @f4 0x1416446e0
namespace f4m_1416446e0 {
// One stored element; 0x18 bytes each.  src: reasoned name
struct Element {
    char data[0x18];
};

// A cursor that points at one element of a SmallArray.  src: reasoned name
struct Iterator {
    Element* item;
};

// A small array that keeps one element inline until it grows.  src: reasoned name
struct SmallArray {
    uint32_t flags;          // +0x00, bit 31 set while the element is inline
    uint32_t pad04;          // +0x04
    union {
        void* heap;          // +0x08
        char inlineData[0x18];
    } storage;
    uint32_t count;          // +0x20
};

// src: reasoned name
inline Element* Begin(SmallArray* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return (Element*)&self->storage;
    return (Element*)self->storage.heap;
}

extern "C" void FUN_141644780(SmallArray* self, uint32_t index, uint32_t count);

// Removes the element at the cursor's position and reports the new element at
// that index, or NULL when the array is now empty.  src: reasoned name
extern "C" Element** FUN_1416446e0(SmallArray* self, Element** result, Iterator* position)
{
    Iterator item = *position;
    uint32_t index = (uint32_t)(item.item - Begin(self));
    FUN_141644780(self, index, 1);
    if (self->count == 0)
        *result = NULL;
    else
        *result = Begin(self) + index;
    return result;
}
}   // namespace f4m_1416446e0

// @f4 0x141644780
namespace f4m_141644780 {
class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};

class BShkbAnimationGraph {
public:
    struct PushedSpeedContourInfo {
        unsigned char prefix[8];
        BSFixedString name;
        unsigned char suffix[8];
    };
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* buffer() { return (capacity & 0x80000000U) ? local : heap; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x141644780
template <>
void BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::RemoveFast(
    unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef BShkbAnimationGraph::PushedSpeedContourInfo Element;
    const unsigned int remaining = size - aiIndex - aiHowMany;
    const unsigned int moved = remaining < aiHowMany ? remaining : aiHowMany;
    Element* item = static_cast<Element*>(buffer()) + aiIndex;
    if (aiHowMany) {
        size_t count = aiHowMany;
        do {
            item->~Element();
            ++item;
        } while (--count);
    }
    const unsigned int source = size - moved;
    MoveItems(buffer(), aiIndex, source, moved, sizeof(Element));
    size -= aiHowMany;
}
}   // namespace f4m_141644780

// @f4 0x141644850
namespace f4m_141644850 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_141644850(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141644850

// @f4 0x1416448d0
namespace f4m_1416448d0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_1416448d0(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_1416448d0

// @f4 0x141644950
namespace f4m_141644950 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_141644950(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644950

// @f4 0x1416449d0
namespace f4m_1416449d0 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_1416449d0 {
    uint8_t items[0x1200];
    Page_1416449d0* next;
};

struct ChunkQueue_1416449d0 {
    uint64_t unk00;
    Page_1416449d0* head;
    Page_1416449d0** tailNext;
    Page_1416449d0* tail;
    Page_1416449d0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_1416449d0(ChunkQueue_1416449d0* queue, bool freePages) {
    Page_1416449d0* cur = queue->head;
    Page_1416449d0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_1416449d0

// @f4 0x141644a50
namespace f4m_141644a50 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_141644a50(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644a50

// @f4 0x141644ad0
namespace f4m_141644ad0 {
// Released when the current link is dropped: src: shared symbol map (callee of the target).
void FUN_141b138c0(void* obj);

// An element of the intrusive list.  Its link pointer sits at offset 0xb00; the
// preceding storage is a stand-in field until the real type joins the headers.
struct ListNode {
    uint64_t unk000[0x160];   // storage ahead of the link
    ListNode* link;           // +0xb00
};

// The list header embedded in the owning object.  Stand-in fields are named at
// their offsets until the real header is added to the shared headers.
struct ListHeader {
    void*       unk00;   // +0x00
    ListNode*   cur;     // +0x08
    ListNode**  unk10;   // +0x10, points back at &cur
    ListNode*   unk18;   // +0x18
    ListNode*   unk20;   // +0x20
    ListNode*   unk28;   // +0x28
    ListNode*   unk30;   // +0x30
};

// Advances the current link, releasing the previous owner when requested.
void FUN_141644ad0(ListHeader* self, bool release)
{
    int flag = release;
    ListNode** slot = &self->cur;
    ListNode* node = *slot;
    ListNode* prev = node->link;
    if (node == self->unk18) {
        self->unk10 = slot;
        self->unk28 = nullptr;
        self->unk30 = nullptr;
        self->unk18 = nullptr;
    } else {
        self->unk30 = prev;
    }
    if ((unsigned char)flag) {
        FUN_141b138c0(self);
        *slot = prev;
    } else {
        ListNode* saved = self->unk20;
        node->link = saved;
        ListNode* old = *slot;
        *slot = prev;
        self->unk20 = old;
    }
}
}   // namespace f4m_141644ad0

// @f4 0x141644b50
namespace f4m_141644b50 {
// Queue node; the link to the next node is at 0x300.
struct QueueNode
{
    uint8_t data[0x300];
    QueueNode* next;  // 0x300
};

// Intrusive queue with a free list of recycled nodes.
struct NodeQueue
{
    uint64_t unk00;
    QueueNode* head;       // 0x08
    QueueNode** tailLink;  // 0x10
    QueueNode* tail;       // 0x18
    QueueNode* freeList;   // 0x20
    QueueNode* unk28;      // 0x28
    QueueNode* cursor;     // 0x30

    void FUN_141644b50(bool release);
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node, either releasing it or putting it on the free list.
void NodeQueue::FUN_141644b50(bool release)
{
    QueueNode* node = head;
    QueueNode* next = node->next;
    if (node == tail)
    {
        tailLink = &head;
        unk28 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (release)
    {
        FUN_141b138c0(this, node);
        head = next;
    }
    else
    {
        node->next = freeList;
        freeList = head;
        head = next;
    }
}
}   // namespace f4m_141644b50

// @f4 0x141644bd0
namespace f4m_141644bd0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_141644bd0(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644bd0

// @f4 0x141644c50
namespace f4m_141644c50 {
struct Node
{
    uint8_t unknown000[0x500];
    Node* unknown500;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_141644c50(Object* object, bool flag)
{
    Node** headLink = &object->unknown008;
    Node* node = *headLink;
    Node* next = node->unknown500;
    if (node == object->unknown018)
    {
        object->unknown010 = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        *headLink = next;
        return;
    }
    node->unknown500 = object->unknown020;
    Node* previousHead = *headLink;
    *headLink = next;
    object->unknown020 = previousHead;
}
}   // namespace f4m_141644c50

// @f4 0x141644cd0
namespace f4m_141644cd0 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_141644cd0 {
    uint8_t items[0x1400];
    Page_141644cd0* next;
};

struct ChunkQueue_141644cd0 {
    uint64_t unk00;
    Page_141644cd0* head;
    Page_141644cd0** tailNext;
    Page_141644cd0* tail;
    Page_141644cd0* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141644cd0(ChunkQueue_141644cd0* queue, bool freePages) {
    Page_141644cd0* cur = queue->head;
    Page_141644cd0* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_141644cd0

// @f4 0x141644d50
namespace f4m_141644d50 {
extern "C" void FUN_141b138c0(void* queue, void* page);

struct Page_141644d50 {
    uint8_t items[0xe00];
    Page_141644d50* next;
};

struct ChunkQueue_141644d50 {
    uint64_t unk00;
    Page_141644d50* head;
    Page_141644d50** tailNext;
    Page_141644d50* tail;
    Page_141644d50* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141644d50(ChunkQueue_141644d50* queue, bool freePages) {
    Page_141644d50* cur = queue->head;
    Page_141644d50* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (freePages) {
        FUN_141b138c0(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace f4m_141644d50

// @f4 0x141644dd0
namespace f4m_141644dd0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_141644dd0(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644dd0

// @f4 0x141644e50
namespace f4m_141644e50 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_141644e50(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644e50

// @f4 0x141644ed0
namespace f4m_141644ed0 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_141644ed0(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141644ed0

// @f4 0x141644f50
namespace f4m_141644f50 {
// A 0x900-byte block of pooled items followed by the link to the next block.
struct PoolBlock
{
    uint8_t items[0x900];
    PoolBlock* next;  // 0x900
};

// Pool of chained blocks with a list of free blocks for reuse.
struct BlockPool
{
    void* owner;              // 0x00
    PoolBlock* head;          // 0x08
    PoolBlock** tailLink;     // 0x10
    PoolBlock* currentBlock;  // 0x18
    PoolBlock* freeBlocks;    // 0x20
    void* cursor;             // 0x28
    PoolBlock* readBlock;     // 0x30

    void FUN_141644f50(bool release);
};

void FUN_141b138c0(BlockPool* pool, PoolBlock* block);

// Removes the first block from the chain, releasing it or keeping it on the free list.
void BlockPool::FUN_141644f50(bool release)
{
    PoolBlock* block = head;
    PoolBlock* next = block->next;
    if (block == currentBlock)
    {
        tailLink = &head;
        cursor = 0;
        readBlock = 0;
        currentBlock = 0;
    }
    else
    {
        readBlock = next;
    }
    if (release)
    {
        FUN_141b138c0(this, block);
        head = next;
    }
    else
    {
        block->next = freeBlocks;
        PoolBlock* removed = head;
        head = next;
        freeBlocks = removed;
    }
}
}   // namespace f4m_141644f50

// @f4 0x141644fd0
namespace f4m_141644fd0 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_141644fd0(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_141644fd0
