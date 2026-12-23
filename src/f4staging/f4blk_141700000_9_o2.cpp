// src/f4staging/f4blk_141700000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x141709000
namespace f4m_141709000 {
typedef volatile long hkAtomicCount;

struct hkReferencedObject {
    __forceinline void addReference() {
        if (memSize != 0) {
            long old, next;
            do {
                old = memSizeAndRefCount;
                next = ((old + 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, old) != old);
        }
    }

    uint64_t vtable;
    union {
        hkAtomicCount memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

template<class T> struct hkRefPtr {
    __forceinline hkRefPtr(T* object) {
        if (object) {
            object->addReference();
        }
        this->object = object;
    }

    T* object;
};

struct RefPtrScrapArray {
    uint32_t FUN_141709000(hkReferencedObject* object);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference to object and returns its index (or -1).
uint32_t RefPtrScrapArray::FUN_141709000(hkReferencedObject* object) {
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<hkRefPtr<hkReferencedObject>*>(allocator.data)[index]) hkRefPtr<hkReferencedObject>(object);
    }
    return index;
}
}   // namespace f4m_141709000

// @f4 0x141709090
namespace f4m_141709090 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	char pad16[0x2];
};



unsigned int FUN_141709090(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned short auiArg4)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = auiArg2;
	v1->u14 = (unsigned short)((unsigned short)auiArg4);
	v1->u10 = (unsigned int)auiArg3;
	}
	}
	return r0;
}
}   // namespace f4m_141709090

// @f4 0x141709120
namespace f4m_141709120 {
// One arena element: an intrusive smart pointer to a behaviour graph.
// src: PC_PDB_2019 type (LoadedBehavior)
struct LoadedBehavior {
    void* m_pObject;   // +0x00 (BSTSmartPointer)
};

// The scrap-allocator base.  src: PC_PDB_2019 type
struct BSTObjectArenaScrapAlloc {
    uint8_t m_pad000[8];
};

// src: PC_PDB_2019 (BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    struct Page;

    Page* pHead;               // +0x08
    Page** ppTail;             // +0x10
    Page* pCurr;               // +0x18
    Page* pAvail;              // +0x20
    char* pCurrAddPos;         // +0x28
    char* pCurrHeadPos;        // +0x30
    unsigned int Size;         // +0x38
};

// The segmented-array search; the third argument is a stack out-slot.
// src: traced callee 0x1417094a0
extern "C" int FUN_1417094a0(const void* apArray, const void* const* apValue, void* apExtra);

// The arena's reserve.  src: traced callee 0x14170ec50
extern "C" void* FUN_14170ec50(const void* apArena);

// The element copy constructor.  src: traced callee 0x1418843d0
extern "C" void FUN_1418843d0(void* apDst, const void* apSrc);

// Returns the existing index of arValue, or appends a copy and returns its index.
template <class T, class Alloc, unsigned int N>
unsigned int AddUnique(BSTObjectArena<T, Alloc, N>& arObjectArena, const T& arValue)
{
    uintptr_t extra;
    unsigned int index = (unsigned int)FUN_1417094a0(&arObjectArena,
                                                    (const void* const*)&arValue, &extra);
    if (index == 0xFFFFFFFF)
    {
        index = arObjectArena.Size;
        void* p = FUN_14170ec50(&arObjectArena);
        if (p)
            FUN_1418843d0(p, &arValue);
    }
    return index;
}

template unsigned int AddUnique<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>&, const LoadedBehavior&);
}   // namespace f4m_141709120

// @f4 0x141709180
namespace f4m_141709180 {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool FUN_141b10f40(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void FUN_141709180(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        FUN_141b10f40(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace f4m_141709180

// @f4 0x1417091c0
namespace f4m_1417091c0 {
// src: PC_PDB_2019 0x1417091c0

struct BSBoneLODSetting {
	float fDistanceSquared;
	unsigned short usBoneCount;
	bool bFootIKEnabled;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor;

template <>
struct ArrayQuickSortFunctor<BSBoneLODSetting> {
	int operator()(const BSBoneLODSetting& arLeft, const BSBoneLODSetting& arRight) const
	{
		if (arLeft.fDistanceSquared <= arRight.fDistanceSquared)
			return 0;
		return 1;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pLeft = reinterpret_cast<unsigned __int64*>(&arArray[uiLow]);
			unsigned __int64* pRight = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
			unsigned __int64 kTemp = *pLeft;
			*pLeft = *pRight;
			*pRight = kTemp;
		}
	}
	unsigned __int64* pFirst = reinterpret_cast<unsigned __int64*>(&arArray[aiLowIndex]);
	unsigned __int64* pLast = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pLast;
	*pLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSBoneLODSetting, ArrayQuickSortFunctor<BSBoneLODSetting>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>&, const ArrayQuickSortFunctor<BSBoneLODSetting>&, unsigned int, unsigned int);
}   // namespace f4m_1417091c0

// @f4 0x1417092d0
namespace f4m_1417092d0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1417091c0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1417092d0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1417091c0(range, items, low, high);
        if (split != 0) {
            FUN_1417092d0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1417092d0

// @f4 0x141709370
namespace f4m_141709370 {
// Computes a table-driven check value from a 64-bit key and a 32-bit seed.
// FUN_141b10830 writes the result through its out pointer.

int FUN_141b10830(int* out, uint64_t key, int seed);

int FUN_141709370(const uint64_t* owner, int seed)
{
    int result;
    FUN_141b10830(&result, *owner, seed);
    return result;
}
}   // namespace f4m_141709370

// @f4 0x141709390
namespace f4m_141709390 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_141709390(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_141709390

// @f4 0x1417094a0
namespace f4m_1417094a0 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock1417094a0 {
    void* items[32];
    PointerBlock1417094a0* next;
};

struct SegmentIterator1417094a0 {
    void** current;
    PointerBlock1417094a0* block;

    SegmentIterator1417094a0(void** position, PointerBlock1417094a0* owner) : current(position), block(owner) {}
    SegmentIterator1417094a0(const SegmentIterator1417094a0& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray1417094a0 {
    void* unk00;
    PointerBlock1417094a0* readBlock;
    void* unk10;
    PointerBlock1417094a0* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock1417094a0* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator1417094a0 Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator1417094a0(Normalize(writeCursor), 0)
                                         : SegmentIterator1417094a0(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf_1417094a0(SegmentedPointerArray1417094a0* array, void* const* value)
{
    int index = 0;
    SegmentIterator1417094a0 it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock1417094a0* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace f4m_1417094a0

// @f4 0x1417095e0
namespace f4m_1417095e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: state names to ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StateTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BShkbUtils::CreateStateArrayFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1417095e0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BShkbUtils {
// Puts each state in an array.  src: modding community (Buffout 4 PDB, name)
struct CreateStateArrayFunctor {
    // CreateStateArrayFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_14170cdb0(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return FUN_14170cdb0(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void StateTable::FUN_1417095e0<BShkbUtils::CreateStateArrayFunctor>(BShkbUtils::CreateStateArrayFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1417095e0

// @f4 0x141709680
namespace f4m_141709680 {
struct ScatterEntry
{
    uint64_t key;        // 00
    uint16_t value;      // 08
    ScatterEntry* next;  // 10
};

struct ScatterTable
{
    uint32_t pad00;          // 00
    uint32_t capacity;       // 04
    uint32_t free;           // 08
    uint32_t lastFree;       // 0C
    ScatterEntry* sentinel;  // 10

    bool FUN_141709680(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint16_t& value) const;
};

// Looks the key up in its hash bucket chain and copies the stored value out when found.
bool ScatterTable::FUN_141709680(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint16_t& value) const
{
    ScatterEntry* found = 0;
    if (entries)
    {
        size_t index = hash;
        ScatterEntry* entry = &entries[index & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        value = found->value;
    return ok;
}
}   // namespace f4m_141709680

// @f4 0x1417096f0
namespace f4m_1417096f0 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void FUN_141b41ed0(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool FUN_1417096f0(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b41ed0(context, &found->value);
    }
    return ok;
}
}   // namespace f4m_1417096f0

// @f4 0x141709760
namespace f4m_141709760 {
class hkbNode;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    hkbNodeScrapTree;

template <>
class BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef hkbNode *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_14170f980(unsigned, unsigned);
    void FUN_14170e2a0(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_14170d3f0(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_14170e320();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the hkbNode * scrap set.
template <>
bool hkbNodeScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->FUN_14170f980(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_14170e320();
  if (hi < Half) {
    result.FUN_14170d3f0(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.FUN_14170d3f0(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_14170e2a0(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_14170e2a0(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_141709760

// @f4 0x141709a40
namespace f4m_141709a40 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node141709a40 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node141709a40* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls141709a40 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node141709a40* f18;   // +0x18
};

struct A141709a40 {
    void* f0;
    void* f8;
};

struct S141709a40 {
    uint64_t f0;
    int f8;
};

extern bool FUN_141709760(Cls141709a40*, Node141709a40*, int*, A141709a40*, void*, void*, S141709a40*, bool);
extern void* FUN_141b138a0(Cls141709a40*, int);

bool FUN_141709a40(Cls141709a40* self, Node141709a40** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node141709a40* cur = *pp;
    A141709a40 a;
    a.f8 = 0;
    int status = 0;
    S141709a40 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_141709760(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node141709a40* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node141709a40*)FUN_141b138a0(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_141709a40

// @f4 0x141709b20
namespace f4m_141709b20 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_141709a40(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_141709b20(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_141709a40(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_141709b20

// @f4 0x141709bc0
namespace f4m_141709bc0 {
struct Array
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct Value
{
    void* value;
};

bool FUN_141709bc0(Array* array, Value* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            void* entry = array->entries[index];
            if (target->value == entry)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_141709bc0

// @f4 0x141709c10
namespace f4m_141709c10 {
// src: reasoned (an array of pointers at 0x08, its size at 0x18)
struct PointerList_141709c10
{
    bool FUN_141709c10(void* const* item) const;

    uint64_t unk00;
    void**   items; // 0x08
    uint64_t unk10;
    uint32_t size;  // 0x18
};

// Whether the item is in the list.
bool PointerList_141709c10::FUN_141709c10(void* const* item) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (*item == items[i])
            index = i;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_141709c10

// @f4 0x141709c60
namespace f4m_141709c60 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry_141709c60
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    MapEntry_141709c60* next;       // 0x10
};

// src: reasoned name
struct HashMap_141709c60
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_141709c60* buckets;    // 0x20
};

typedef void (*EntryCallback_141709c60)(MapEntry_141709c60* entry, BSFixedString* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_141709c60(HashMap_141709c60* map, EntryCallback_141709c60 callback, bool freeBuckets)
{
    MapEntry_141709c60* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_141709c60

// @f4 0x141709f40
namespace f4m_141709f40 {
struct State_1417039f0;

struct LoadedBehaviors_141709f40 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint32_t count;      
};

struct ScrapAllocator_141709f40 {
    uint64_t unk00;      
    void* data;          
    uint32_t capacity;   
};

struct LinkedBehaviorA_141709f40 {
    ScrapAllocator_141709f40 allocator;     
    BSTArrayBase base;                      
};

struct AllocatorFunctor_141709f40 {
    void** vtable;                          
    ScrapAllocator_141709f40* allocator;    
};

struct RefObject_141709f40 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    union {
        uint32_t countWord;     
        struct {
            uint16_t refCount;  
            uint16_t unk0a;     
        };
    };
};

extern void* DAT_142c49db8[4];

void FUN_141b10d00(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, AllocatorFunctor_141709f40* functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b114b0(ScrapAllocator_141709f40* allocator);
void FUN_14170a090(State_1417039f0* root, LoadedBehaviors_141709f40* loaded, uint8_t setIDs, uint8_t prefix, ScrapAllocator_141709f40* allocator, uint16_t* local, uint8_t assignClips);

static inline bool DecRefCount_141709f40(RefObject_141709f40* object)
{
    uint32_t oldCount;
    uint32_t delta;
    uint32_t newCount;
    do {
        oldCount = object->countWord;
        delta = (oldCount - 1) ^ oldCount;
        newCount = oldCount ^ (delta & 0xffffu);
    } while (_InterlockedCompareExchange((long*)&object->countWord, (long)newCount, (long)oldCount) != (long)oldCount);
    return (uint16_t)newCount == 0;
}

// src: PC_PDB_2019 0x141709f40
void FUN_141709f40(State_1417039f0* arRoot, void* arLoadedSubBehaviorA, uint8_t abSetIDs, uint8_t ucNodeIDPrefix, uint8_t abAssignClipGeneratorsAsQuerySingletonC)
{
    uint32_t uscount = ((LoadedBehaviors_141709f40*)arLoadedSubBehaviorA)->count;

    LinkedBehaviorA_141709f40 linked;
    linked.allocator.unk00 = 0;
    linked.allocator.data = 0;
    linked.allocator.capacity = 0;

    FUN_141b10d00(&linked.base);

    AllocatorFunctor_141709f40 functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = &linked.allocator;
    FUN_141b10d50(&linked.base, &functor, uscount, 8);

    uint16_t nodeId = 0;
    FUN_14170a090(arRoot, (LoadedBehaviors_141709f40*)arLoadedSubBehaviorA,abSetIDs, ucNodeIDPrefix, &linked.allocator, &nodeId, abAssignClipGeneratorsAsQuerySingletonC);

    RefObject_141709f40** elements = (RefObject_141709f40**)linked.allocator.data;
    if (elements != 0)
    {
        uint32_t count = linked.base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefObject_141709f40* object = elements[i];
            if (object != 0)
            {
                if (object->unk0a != 0 && DecRefCount_141709f40(object))
                    object->unk18();
            }
            elements[i] = 0;
        }
        FUN_141b114b0(&linked.allocator);
        linked.base.size = 0;
    }
    FUN_141b10fc0(&linked.base);
}
}   // namespace f4m_141709f40
