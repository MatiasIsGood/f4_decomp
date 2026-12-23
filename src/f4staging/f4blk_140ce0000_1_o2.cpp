// src/f4staging/f4blk_140ce0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x140ce1020
namespace f4m_140ce1020 {
class Actor {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void* GetCombatGroup();
};

struct ActorEntry {
    Actor* actor;
    uint64_t unk08;
};

// A BSTArray of actor entries.  src: modding community (BSTArray)
struct ActorEntryArray {
    ActorEntry* begin() const { return size == 0 ? 0 : data; }
    ActorEntry* end() const { return size == 0 ? 0 : data + size; }

    ActorEntry* data;
    uint64_t capacity;
    uint32_t size;
    uint32_t unk14;
};

struct CombatTarget;
struct CombatManager;
extern CombatManager* DAT_145a73360;
void FUN_1403df920(CombatTarget* target, Actor* actor, void* unused);
void FUN_140cdc6f0(CombatManager* manager, Actor* actor, void* data);

struct NotifyContext {
    CombatTarget* target;
    void* data;
};

struct CombatGroupLists {
    void FUN_140ce1020(NotifyContext* context);

    ActorEntryArray lists[4];
};

// Notifies the target and the combat manager about every member of the three lists.
void CombatGroupLists::FUN_140ce1020(NotifyContext* context) {
    for (uint32_t i = 0; i < 3; ++i) {
        ActorEntryArray& list = lists[i];
        for (ActorEntry* it = list.begin(), *last = list.end(); it != last; ++it) {
            if (context->target && it->actor->GetCombatGroup()) {
                FUN_1403df920(context->target, it->actor, 0);
            }
            FUN_140cdc6f0(DAT_145a73360, it->actor, context->data);
        }
    }
}
}   // namespace f4m_140ce1020

// @f4 0x140ce1200
namespace f4m_140ce1200 {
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
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// What changed on a form since the game began.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BGSFormChanges {
    BGSFormChanges(const BGSFormChanges& other) : changeFlags(other.changeFlags), data(other.data) {}

    uint32_t changeFlags;
    void* data;
};

// A hash table: form ids to their changes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormChangesTable {
public:
    struct Entry {
        uint32_t key;
        BGSFormChanges value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GatherSaveFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140ce1200(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// An array of forms to save.  src: modding community (Buffout 4 PDB, name: BSTArray<SaveForm,BSScrapArrayAllocator>)
class SaveFormArray {
public:
    // BSTArray<`anonymous_namespace'::SaveForm,BSScrapArrayAllocator>::Add<uint,BGSFormChanges>  // src: modding community (Buffout 4 PDB)
    void FUN_140ce0820(uint32_t formID, BGSFormChanges changes);

    uint8_t data[0x18];
};

// Puts each changed form in the array of forms to save.  src: modding community (Buffout 4 PDB, name)
struct GatherSaveFormsFunctor {
    BSContainer::ForEachResult operator()(uint32_t& formID, BGSFormChanges& changes)
    {
        forms.FUN_140ce0820(formID, changes);
        return BSContainer::kContinue;
    }

    SaveFormArray forms;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FormChangesTable::FUN_140ce1200<GatherSaveFormsFunctor>(GatherSaveFormsFunctor& functor)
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
}   // namespace f4m_140ce1200

// @f4 0x140ce12b0
namespace f4m_140ce12b0 {
typedef __int64 Key;
typedef unsigned Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry &operator=(const TreeEntry &rhs) {
    key = rhs.key;
    value = rhs.value;
    return *this;
  }
  TreeEntry() : key(0), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  TreeEntry records[4];
  TreePage *children[5];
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
extern void FUN_140ce2e60(Promotion *, TreePage *, unsigned);
extern void FUN_140ce3780(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_140ce3820(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) TreeEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void FUN_140ce4310(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_140ce12b0(Tree *tree, TreePage *page, unsigned &split,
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
    bool success = FUN_140ce12b0(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 4) {
    FUN_140ce4310(page, last, count);
    putEntry(page, last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_140ce3820(tree);
    if (last < 2) {
      FUN_140ce2e60(&promoted, page, 1);
      unsigned move = 1 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(page->records + last + 1, bytes, page->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                  bytes);
      }
      putEntry(page, last, next);
      memcpy_s(right->records, 2 * sizeof(TreeEntry), page->records + 2,
               2 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 2 * sizeof(TreePage *), page->children + 3,
               2 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 2;
      if (distance) {
        FUN_140ce2e60(&promoted, page, 2);
        FUN_140ce3780(right, 0, page, 3, distance - 1);
        putEntry(right, distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 2)
        FUN_140ce3780(right, index, page, 2 + index, 2 - index);
    }
    page->count = 2;
    right->count = 2;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_140ce12b0

// @f4 0x140ce15e0
namespace f4m_140ce15e0 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
namespace {
struct ExpiredCellMapEntry {
    __int64 key;
    int value;
    ExpiredCellMapEntry() : key(0), value(0) {}
    ExpiredCellMapEntry& operator=(const ExpiredCellMapEntry& rhs) {
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};
}

extern bool FUN_140ce12b0(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, __int64 const &arKey, int const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<__int64, int, ExpiredCellMapEntry,
                       BSTObjectArenaScrapAlloc, 128, false> ExpiredCellTree;
template <>
class BSTBTreePolicy<__int64, int, ExpiredCellMapEntry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef ExpiredCellMapEntry Entry;
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const __int64 &arKey, const int &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x140ce15e0
bool ExpiredCellTree::InsertEntry(Node *&arpNode, const __int64 &arKey, const int &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = FUN_140ce12b0(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b138a0(this, 128));
            uiAllocatedSize += 4;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_140ce15e0

// @f4 0x140ce16d0
namespace f4m_140ce16d0 {
extern "C" void *FUN_141b138a0(void *pool, unsigned int size);
extern "C" void FUN_140ce15e0(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_140ce16d0 {
    char pad_a[0x40];
    PoolNode_140ce16d0 *next;
    char pad_b[0x20];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_140ce16d0 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_140ce16d0 *slot;
    PoolNode_140ce16d0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_140ce16d0(SlotPool_140ce16d0 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_140ce16d0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_140ce16d0 *)FUN_141b138a0(pool, 0x80);
            pool->node_count += 0x4;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    FUN_140ce15e0(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_140ce16d0

// @f4 0x140ce1770
namespace f4m_140ce1770 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void FUN_140ce1770(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::FUN_140ce1770(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140ce1770

// @f4 0x140ce1830
namespace f4m_140ce1830 {
// src: PC_PDB_2019 0x140ce1830
// BSTScatterTableBase<...>::KillTable<BGSSaveLoadGameUtil::InitPackageLocationsFunctor>

extern "C" {
    void FUN_140ce2970(void* functor, unsigned int key, unsigned int* handle);
    void FUN_141b0f2e0(void* manager, void* block, bool release);
    void FUN_141b0f450(char* cbuffer, unsigned int* fence);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

typedef struct
{
    unsigned int key;      // +0
    unsigned int value;    // +4
    void* next;            // +8
} Entry;

typedef struct
{
    unsigned char pad0[4]; // +0
    unsigned int count;    // +4
    unsigned int field8;   // +8
    unsigned int fieldC;   // +c
    unsigned char pad1[0x10]; // +0x10 .. +0x1f
    Entry* pTable;         // +0x20
    unsigned char pad2[8]; // +0x28 .. +0x2f
} Table;

void FUN_140ce1830(Table* self, void* functor, bool freeMemory)
{
    Entry* entries = self->pTable;
    unsigned int z = 0;
    void* f = functor;
    Table* s = self;
    if (entries)
    {
        unsigned int remaining = s->count;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entries->next != (void*)z)
                {
                    unsigned int h = entries->value;
                    FUN_140ce2970(f, entries->key, &h);
                    entries->next = (void*)z;
                }
                ++entries;
            } while (remaining);
        }
        if (freeMemory)
        {
            Entry* tbl = s->pTable;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, tbl, false);
            s->count = z;
            s->pTable = (Entry*)z;
        }
    }
    else
    {
        s->count = z;
    }
    unsigned int c = s->count;
    s->field8 = c;
    s->fieldC = c;
}
}   // namespace f4m_140ce1830

// @f4 0x140ce1900
namespace f4m_140ce1900 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_140ce08e0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_140ce09b0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_140ce1900(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_140ce08e0(list, context, 0, last);
            if (pivot != 0)
                FUN_140ce09b0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_140ce09b0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140ce1900

// @f4 0x140ce1a00
namespace f4m_140ce1a00 {
// addr: 0x140ce1a00
// src: reasoned; PC_PDB_2019 0x140ce1a00 (BSTBTreePolicy Search with ExtractValueFunctor, params apNode arKey arFunctor)

// One stored entry of the expired cell map: the key and its value.
struct ExpiredCellEntry_140ce1a00
{
    __int64 key;
    int value;
};

// Node of the b-tree: up to 4 entries and 5 child pointers, the entry count at the end.
struct ExpiredCellNode_140ce1a00
{
    ExpiredCellEntry_140ce1a00 entries[4];
    ExpiredCellNode_140ce1a00 * children[5];
    unsigned int count;
};

// Functor that copies the value of the found entry out to the caller.
struct ExtractValueFunctor_140ce1a00
{
    int * pValue;
};

// Descends the tree from apNode binary searching each level for arKey; on an
// equal key the entry value is written through the functor and true returned.
bool FUN_140ce1a00(ExpiredCellNode_140ce1a00 * apNode, const __int64 & arKey, ExtractValueFunctor_140ce1a00 & arFunctor)
{
    ExpiredCellNode_140ce1a00 * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->count;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            __int64 key = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (key <= pNode->entries[uiMid].key)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->entries[uiHigh].key == key)
            {
                *arFunctor.pValue = pNode->entries[uiHigh].value;
                bResult = true;
                break;
            }
        }
        pNode = pNode->children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_140ce1a00

// @f4 0x140ce1c10
namespace f4m_140ce1c10 {
struct Arg;
void FUN_140ce16d0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_140ce1c10(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_140ce16d0(a, b, c, d, false);
}
}   // namespace f4m_140ce1c10

// @f4 0x140ce1c30
namespace f4m_140ce1c30 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ce1aa0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140ce3930(Object* object);

// Retries an operation until it succeeds.
void FUN_140ce1c30(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ce1aa0(object, object->field_20, value, id, arg, extra))
        FUN_140ce3930(object);
}
}   // namespace f4m_140ce1c30

// @f4 0x140ce1cd0
namespace f4m_140ce1cd0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<uint,uint>>: a BSTArray<BSTTuple<uint,uint>, BSScrapArrayAllocator>.
class BSTTupleUintUintScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleUintUintScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleUintUintScrapArray* BSTTupleUintUintScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTTuple<uint,uint>) */);
    return this;
}
}   // namespace f4m_140ce1cd0

// @f4 0x140ce1d40
namespace f4m_140ce1d40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::SaveForm>: a BSTArray<`anonymous_namespace'::SaveForm, BSScrapArrayAllocator>.
class Anonymous_namespace_SaveFormScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_SaveFormScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_SaveFormScrapArray* Anonymous_namespace_SaveFormScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(`anonymous_namespace'::SaveForm) */);
    return this;
}
}   // namespace f4m_140ce1d40

// @f4 0x140ce1db0
namespace f4m_140ce1db0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ce1db0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ce1db0

// @f4 0x140ce1dd0
namespace f4m_140ce1dd0 {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class BSScrapArrayAllocator {
public:
    void* field_00;
    void* field_08;
    uint32_t field_10;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* FUN_140ce1dd0(ScrapArray* array, uint32_t capacity)
{
    array->allocator.field_00 = 0;
    array->allocator.field_08 = 0;
    array->allocator.field_10 = 0;
    FUN_141b10d00(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    FUN_141b10d50(&array->base, functor, capacity, 8);
    return array;
}
}   // namespace f4m_140ce1dd0

// @f4 0x140ce1e40
namespace f4m_140ce1e40 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::SaveForm, BSScrapArrayAllocator>
class Anonymous_namespace_SaveFormScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_SaveFormScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_SaveFormScrapBSTArray* Anonymous_namespace_SaveFormScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(`anonymous_namespace'::SaveForm) */);
    return this;
}
}   // namespace f4m_140ce1e40

// @f4 0x140ce1ec0
namespace f4m_140ce1ec0 {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_140ce1ec0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140ce1ec0

// @f4 0x140ce1f10
namespace f4m_140ce1f10 {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_140ce1f10(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140ce1f10

// @f4 0x140ce1fc0
namespace f4m_140ce1fc0 {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_140ce1fc0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_140ce1fc0
