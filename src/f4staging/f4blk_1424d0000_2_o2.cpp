// src/f4staging/f4blk_1424d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <stdint.h>
#include <atomic>

// @f4 0x1424d21e0
namespace f4m_1424d21e0 {
class ScrapHeap;

struct AngleSinCos {
    float fCos, fSin;
    AngleSinCos(const AngleSinCos& rhs) : fCos(rhs.fCos), fSin(rhs.fSin) {}
};
enum ANGLE_DIRECTION : int;
struct AngleSinCosArc {
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION dir)
        : Start(start), End(end), Dir(dir) {}
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q, class R> void ConstructItems(unsigned, unsigned, P, Q, R);
};

typedef BSTArray<AngleSinCosArc, BSScrapArrayAllocator> ArcArray;

template<> template<>
// src: PC_PDB_2019 0x1424d21e0
void ArcArray::ConstructItems(unsigned aiStartIndex, unsigned aiCount,
                              AngleSinCos aP0, AngleSinCos aP1, ANGLE_DIRECTION aP2) {
    AngleSinCosArc* next = static_cast<AngleSinCosArc*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AngleSinCosArc(aP0, aP1, aP2);
}
}   // namespace f4m_1424d21e0

// @f4 0x1424d2370
namespace f4m_1424d2370 {
// An array of pointer-sized items held after an 8-byte header:
// data +8, capacity +0x10, size +0x18.
struct PtrArray {
    void* unk00;
    void** data;       // +0x08
    uint32_t capacity; // +0x10
    uint32_t pad14;
    uint32_t size;     // +0x18
    int FUN_1424d2370(void* const& item, uint32_t start) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::FUN_1424d2370(void* const& item, uint32_t start) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (data[i] == item)
            result = i;
    }
    return result;
}
}   // namespace f4m_1424d2370

// @f4 0x1424d23c0
namespace f4m_1424d23c0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1424d23c0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1424d23c0

// @f4 0x1424d2410
namespace f4m_1424d2410 {
struct Entry_1424d2410
{
    uint64_t unk00;   
    uint16_t unk08;   
    uint16_t unk0a;   
    uint32_t unk0c;   
    uint32_t unk10;   
    uint32_t unk14;   
};

struct EntryArray_1424d2410
{
    uint64_t unk00;              
    Entry_1424d2410* items;      
    uint32_t unk10;              
    uint32_t unk14;              
    uint32_t size;               
};

uint32_t FUN_1424d2410(EntryArray_1424d2410* array, const Entry_1424d2410* key, uint32_t start)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t index = start;
    while (index < array->size && found == 0xFFFFFFFF)
    {
        const Entry_1424d2410* item = &array->items[index];
        if (item->unk00 == key->unk00 &&
            item->unk08 == key->unk08 &&
            item->unk10 == key->unk10)
        {
            found = index;
        }
        ++index;
    }
    return found;
}
}   // namespace f4m_1424d2410

// @f4 0x1424d2470
namespace f4m_1424d2470 {
// 24-byte record addressed by the array; only the first three fields take part
// in the equality test performed here.
struct SearchRecord {
    uint64_t mField00;
    uint16_t mField08;
    uint32_t mField0c;
    uint32_t mField10;
    uint32_t mField14;
};

struct SearchKey {
    uint64_t mField00;
    uint16_t mField08;
    uint32_t mField0c;
    uint32_t mField10;
};

class RecordArray {
public:
    int FUN_1424d2470(const SearchKey* key) const;

private:
    void* mUnk00;
    SearchRecord* mData;
    uint32_t mUnk10;
    uint32_t mUnk14;
    uint32_t mCount;
};

int RecordArray::FUN_1424d2470(const SearchKey* key) const
{
    int index = -1;
    for (uint32_t i = 0; i < mCount; ++i) {
        if (index != -1)
            break;
        const SearchRecord* rec = &mData[i];
        if (rec->mField00 == key->mField00 &&
            rec->mField08 == key->mField08 &&
            rec->mField10 == key->mField10)
            index = static_cast<int>(i);
    }
    return index;
}
}   // namespace f4m_1424d2470

// @f4 0x1424d24d0
namespace f4m_1424d24d0 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class ScrapHeap {
public:
    void Deallocate(void* pBlock);
};

// The scrap-heap block of a BSTArray: its heap, then the data and capacity.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

// A point of view along a smoothed path, kept on the thread's scrap heap.  src: PC_PDB_2019 (class name)
struct BSPathSmootherPOV {
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pvMem); }
};

// src: PC_PDB_2019 0x1424d24d0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSPathSmootherPOV>&);
}   // namespace f4m_1424d24d0

// @f4 0x1424d2560
namespace f4m_1424d2560 {
// src: PC_PDB_2019 0x1424d2560

enum CREATE_ASTARNODE_RESULT {
    CREATE_ASTARNODE_RESULT_CREATED = 0,
    CREATE_ASTARNODE_RESULT_UPDATED = 1,
    CREATE_ASTARNODE_RESULT_OLD_BETTER = 2
};

struct Ndv1424d2560 {
    void* ptr;
    unsigned int value;
};

struct Node1424d2560 {
    float fCost;
    float fHeuristic;
    Ndv1424d2560 nodeData;
    char pad[0x60];
    unsigned __int64 iKey;
    Node1424d2560* pParent;
    Node1424d2560** ppPrev;
    Node1424d2560* pNext;
};

struct Helper1424d2560 {
    void* arena;
    Ndv1424d2560* rNodeData;
};

struct Search1424d2560 {
    char pad[0x50];
    void* map;
};

bool FUN_1424d53f0(void* map, unsigned __int64 const& key, Node1424d2560*& out);
Node1424d2560* FUN_1424d5cd0(void* arena);
void FUN_1424d5e50(void* map, unsigned __int64 const& key, Node1424d2560* const& out);

CREATE_ASTARNODE_RESULT FUN_1424d2560(
    Search1424d2560* self,
    unsigned __int64 aiKey,
    float afCost,
    Helper1424d2560 const& arHelper,
    Node1424d2560*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT result;
    if (FUN_1424d53f0(&self->map, aiKey, arpRetNode)) {
        Node1424d2560* node = arpRetNode;
        if (afCost >= node->fCost) {
            result = CREATE_ASTARNODE_RESULT_OLD_BETTER;
            goto done;
        }
        if (node->ppPrev)
            *node->ppPrev = node->pNext;
        if (node->pNext)
            node->pNext->ppPrev = node->ppPrev;
        node->ppPrev = 0;
        node->pNext = 0;
        arpRetNode->fCost = afCost;
        result = CREATE_ASTARNODE_RESULT_UPDATED;
        goto done;
    }

    Ndv1424d2560 const* pData = arHelper.rNodeData;
    Node1424d2560* zeroNode = 0;
    Node1424d2560* node = FUN_1424d5cd0(arHelper.arena);
    if (node) {
        node->fCost = 0.0f;
        node->fHeuristic = 0.0f;
        node->nodeData.ptr = pData->ptr;
        unsigned int* pValue = &node->nodeData.value;
        *pValue = pData->value;
        node->iKey = 0;
        node->pParent = 0;
        node->ppPrev = 0;
        node->pNext = 0;
    } else {
        node = zeroNode;
    }
    arpRetNode = node;
    node->iKey = aiKey;
    arpRetNode->fCost = afCost;
    FUN_1424d5e50(&self->map, aiKey, arpRetNode);
    result = CREATE_ASTARNODE_RESULT_CREATED;
done:
    return result;
}
}   // namespace f4m_1424d2560

// @f4 0x1424d2680
namespace f4m_1424d2680 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1424d2680Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void FUN_141b10f40(BSTArrayBase* base, Unknown1424d2680Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

const uint32_t kUnknown1424d2680Reserve = 0x20;

// A BSScrapArray of items of the given size.
template <class T>
struct Unknown1424d2680Array {
    T* Data() const { return static_cast<T*>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t needed = base.size + count;
        if (needed > allocator.capacity) {
            Unknown1424d2680Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &allocator;
            FUN_141b10f40(&base, functor, allocator.capacity, needed, sizeof(T));
            functor.vtable = DAT_142c496c8;
        }
    }

    uint32_t AddUninitialized()
    {
        Unknown1424d2680Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        return index;
    }

    void Push(const T& item)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xffffffff) {
            new (&Data()[index]) T(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The key of a node.
struct Unknown1424d2680Key {
    Unknown1424d2680Key(const Unknown1424d2680Key& other) : unk00(other.unk00), unk08(other.unk08) {}

    void* unk00;
    uint32_t unk08;
};

// The value of a node (0x60 bytes).
struct Unknown1424d2680Value {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// A node of a singly linked list.
struct Unknown1424d2680Node {
    uint64_t unk00;
    Unknown1424d2680Key key;
    Unknown1424d2680Value value;
    uint64_t unk78;
    Unknown1424d2680Node* next;
};

typedef Unknown1424d2680Array<Unknown1424d2680Key> Unknown1424d2680Keys;
typedef Unknown1424d2680Array<Unknown1424d2680Value> Unknown1424d2680Values;

void FUN_1424d1e70(Unknown1424d2680Values* values, uint32_t index, uint32_t count, const Unknown1424d2680Value* source);
void FUN_1424d2df0(Unknown1424d2680Keys* keys);
void FUN_1424d1ae0(Unknown1424d2680Values* values, uint32_t first, uint32_t last);

class Unknown1424d2680 {
public:
    void FUN_1424d2680(Unknown1424d2680Node* node, Unknown1424d2680Keys* keys, Unknown1424d2680Values* values);
};

// Copies the keys and values of the list starting at node into the two arrays, then sorts them.
void Unknown1424d2680::FUN_1424d2680(Unknown1424d2680Node* node, Unknown1424d2680Keys* keys, Unknown1424d2680Values* values)
{
    if (node) {
        keys->Clear();
        values->Clear();
        keys->Reserve(kUnknown1424d2680Reserve);
        values->Reserve(kUnknown1424d2680Reserve);
        while (node->next) {
            keys->Push(node->key);
            uint32_t index = values->AddUninitialized();
            if (index != 0xffffffff) {
                FUN_1424d1e70(values, index, 1, &node->value);
            }
            node = node->next;
        }
        keys->Push(node->key);
        FUN_1424d2df0(keys);
        uint32_t count = values->base.size;
        if (count > 1) {
            FUN_1424d1ae0(values, 0, count - 1);
        }
    }
}
}   // namespace f4m_1424d2680

// @f4 0x1424d2880
namespace f4m_1424d2880 {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry() {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[84];
  TreePage *children[85];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void FUN_1424d4ad0(Promotion *, TreePage *, unsigned);
extern void FUN_1424d5890(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_1424d5930(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void FUN_1424d6010(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_1424d2880(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = FUN_1424d2880(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 84) {
    FUN_1424d6010(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_1424d5930(tree);
    if (last < 42) {
      FUN_1424d4ad0(&promoted, page, 41);
      FUN_1424d6010(page, last, 41);
      putEntry(page, last, next);
      memcpy_s(right->records, 42 * sizeof(TreeEntry), page->records + 42,
               42 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 42 * sizeof(TreePage *),
               page->children + 43, 42 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        FUN_1424d4ad0(&promoted, page, 42);
        FUN_1424d5890(right, 0, page, 43, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 42)
        FUN_1424d5890(right, index, page, 42 + index, 42 - index);
    }
    page->count = 42;
    right->count = 42;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1424d2880

// @f4 0x1424d2bb0
namespace f4m_1424d2bb0 {
struct Block {
    void* word0;
    void* word8;
    char pad10[0x530];
    Block* next;
    void* word548;
    char pad550[0x298];
    int state;
};

struct Pool {
    int total;
    int used;
    void* field_8;
    Block* freeList;
};

struct Result {
    void* first;
    void* second;
    void* third;
};

struct Item {
    void* value;
    int count;
};

bool FUN_1424d2880(Pool* pool, Block* base, int* count, Result* result, void* first, void* second, Item* item, bool flag);
Block* FUN_141b13790(Pool* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool FUN_1424d2bb0(Pool* pool, Block** slot, void* first, void* second, void* value, bool flag)
{
    Block* base = *slot;
    Result result;
    result.third = 0;
    int count = 0;
    Item item;
    item.value = value;
    item.count = 1;
    bool found = FUN_1424d2880(pool, base, &count, &result, first, second, &item, flag);
    if (count != 0) {
        Block* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = FUN_141b13790(pool, 0x800);
            pool->used += 0x54;
        }
        block->state = 1;
        block->next = base;
        block->word0 = result.first;
        block->word8 = result.second;
        block->word548 = result.third;
        *slot = block;
    }
    pool->total += item.count;
    return found;
}
}   // namespace f4m_1424d2bb0

// @f4 0x1424d2ca0
namespace f4m_1424d2ca0 {
// FUN_1424d2ca0: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through FUN_1424d2bb0. The pool and its pages
// are private stand-ins in own words (the page layout as FUN_14077f800 copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct Pool
{
    void FUN_1424d2ca0(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    Page* current;
    Page* freePages;
};

Page* FUN_141b13790(Pool* pool, uint32_t size);   // allocates a page
void FUN_1424d2bb0(Pool* pool, Page** current, void* first, void* second, void* third, bool flag);

void Pool::FUN_1424d2ca0(void* first, void* second, void* third, bool flag)
{
    if (!current)
    {
        Page* page = freePages;
        if (page)
        {
            freePages = page->next;
        }
        else
        {
            page = FUN_141b13790(this, sizeof(Page));
            capacity += 84;
        }
        page->count = 0;
        current = page;
        page->next = 0;
    }
    FUN_1424d2bb0(this, &current, first, second, third, flag);
}
}   // namespace f4m_1424d2ca0

// @f4 0x1424d2d50
namespace f4m_1424d2d50 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1424d1960(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1424d1a50(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1424d2d50(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1424d1960(list, context, 0, last);
            if (pivot != 0)
                FUN_1424d1a50(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1424d1a50(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1424d2d50

// @f4 0x1424d2df0
namespace f4m_1424d2df0 {
void FUN_141b11260(void* a, void* b, void* tmp, unsigned long long size);

struct Elem { char b[16]; };
struct Arr_1424d2df0 {
    char pad0[8];
    Elem* data;
    char pad10[8];
    unsigned int count;

    void FUN_1424d2df0();
};

void Arr_1424d2df0::FUN_1424d2df0()
{
    unsigned int n = count;
    if (n > 1) {
        unsigned int lo = 0;
        unsigned int hi = n - 1;
        while (lo < hi) {
            char tmp[16];
            FUN_141b11260(&data[lo], &data[hi], tmp, 16);
            ++lo;
            --hi;
        }
    }
}
}   // namespace f4m_1424d2df0

// @f4 0x1424d2e50
namespace f4m_1424d2e50 {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode
{
    BTreeEntry Entries[84];
    BTreeNode* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x1424d2e50
bool BTreeNode::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **out = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace f4m_1424d2e50

// @f4 0x1424d2ef0
namespace f4m_1424d2ef0 {
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;
class BSScrapArrayAllocator;

namespace BSPathManagerUtils
{
	bool QIsTaskletThread();
}

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class Node, class Link> class AStarNode;

template <class Node, class Link, int N> class AStarSearch
{
public:
	virtual ~AStarSearch();

	template <class Alloc> bool Search(BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray,
		bool abReturnBestPathIfFailed);

	AStarNode<Node, Link>* BuildNodePath();
	template <class Alloc> void GetPathToNode(const AStarNode<Node, Link>* apNode, BSTArray<Node, Alloc>& aReturnArray,
		BSTArray<Link, Alloc>& aReturnLinkArray);

	char pad008[0x110 - 0x8];
	AStarNode<Node, Link>* pBestNodeSoFar;
	AStarNode<Node, Link>* pLastSearchedNode;
	char pad120[0x1a8 - 0x120];
	bool bIsRunningInTasklet;
};

// src: PC_PDB_2019 0x1424d2ef0 (BSPathfinding/BSPathSmootherPOV.cpp)
template <class Node, class Link, int N> template <class Alloc> bool AStarSearch<Node, Link, N>::Search(
	BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray, bool abReturnBestPathIfFailed)
{
	bIsRunningInTasklet = BSPathManagerUtils::QIsTaskletThread();
	AStarNode<Node, Link>* pNode = BuildNodePath();
	abReturnBestPathIfFailed = pNode ? true : (abReturnBestPathIfFailed ? (pNode = pBestNodeSoFar, false) : false);
	if (pNode && !pLastSearchedNode)
		GetPathToNode(pNode, aReturnArray, aReturnLinkArray);
	return abReturnBestPathIfFailed;
}

template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::Search<BSScrapArrayAllocator>(
	BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>& aReturnArray,
	BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>& aReturnLinkArray, bool abReturnBestPathIfFailed);
}   // namespace f4m_1424d2ef0

// @f4 0x1424d2f90
namespace f4m_1424d2f90 {
void* FUN_1424d2ca0(void* object, void* first, void* second, void* third, bool flag);

// Calls FUN_1424d2ca0 with every argument passed through and the flag cleared.
void* FUN_1424d2f90(void* object, void* first, void* second, void* third)
{
    return FUN_1424d2ca0(object, first, second, third, false);
}
}   // namespace f4m_1424d2f90
