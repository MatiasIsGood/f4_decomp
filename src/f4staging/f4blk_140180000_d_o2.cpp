// src/f4staging/f4blk_140180000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSScrapArray.h"

// @f4 0x14018d000
namespace f4m_14018d000 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14018d000(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14018d000

// @f4 0x14018d080
namespace f4m_14018d080 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14018d080(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14018d080

// @f4 0x14018d0a0
namespace f4m_14018d0a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14018d0a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14018d0a0

// @f4 0x14018d150
namespace f4m_14018d150 {
class TESForm;
class FormEntryArray;

struct FormEntry14018d150 {
    TESForm* form;
};

struct FormTypeCollector14018d150 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry14018d150* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14018d150(FormTypeCollector14018d150* collector, const FormEntry14018d150& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14018d150

// @f4 0x14018d190
namespace f4m_14018d190 {
void FUN_1400115b0(void* apArg1);

int FUN_14018d190(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14018d190

// @f4 0x14018d1d0
namespace f4m_14018d1d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_14018d1d0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14018d1d0

// @f4 0x14018d200
namespace f4m_14018d200 {
void FUN_14018d220(void* apThis);

void* FUN_14018d200(void* apThis)
{
	FUN_14018d220(apThis);
	return apThis;
}
}   // namespace f4m_14018d200

// @f4 0x14018d220
namespace f4m_14018d220 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14018d220Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void FUN_141b10d00(BSTArrayBase* base) throw();
bool FUN_141b10d50(BSTArrayBase* base, Unknown14018d220Functor& functor, uint32_t count, uint32_t itemSize);

// A queued task that promotes references; reference-counted, its count at 0x30.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask {
public:
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t refCount;
};

// A NiPointer<QueuedPromoteReferencesTask>.  src: PC_PDB_2019 (class name)
class Unknown14018d220Ptr {
public:
    Unknown14018d220Ptr(const Unknown14018d220Ptr& other) : object(other.object)
    {
        QueuedPromoteReferencesTask* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }

    QueuedPromoteReferencesTask* object;
};

// A BSTArray of task pointers on the heap allocator.
class Unknown14018d220Source : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const Unknown14018d220Ptr* begin() const
    {
        const Unknown14018d220Ptr* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown14018d220Ptr*>(data);
        }
        return first;
    }
    const Unknown14018d220Ptr* end() const
    {
        const Unknown14018d220Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown14018d220Ptr*>(data) + size;
        }
        return last;
    }
};

// A BSTArray of task pointers on the scrap heap.
class Unknown14018d220 : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Builds the array as a copy of a heap array.  src: PC_PDB_2019 0x14018d220 (copy constructor)
    Unknown14018d220* FUN_14018d220(const Unknown14018d220Source& aCopy);

    void Add(const Unknown14018d220Ptr& item)
    {
        Unknown14018d220Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Unknown14018d220Ptr));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<Unknown14018d220Ptr*>(pBuffer) + index) Unknown14018d220Ptr(item);
        }
    }
};

Unknown14018d220* Unknown14018d220::FUN_14018d220(const Unknown14018d220Source& aCopy)
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    FUN_141b10d00(this);
    Unknown14018d220Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    FUN_141b10d50(this, functor, aCopy.size, sizeof(Unknown14018d220Ptr));
    const Unknown14018d220Ptr* item = aCopy.begin();
    const Unknown14018d220Ptr* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace f4m_14018d220

// @f4 0x14018d320
namespace f4m_14018d320 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject_14018d320 {
    void* dispatch;
    uint64_t unk08[5];
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer_14018d320 {
    ReferencedObject_14018d320* object;

    explicit ObjectPointer_14018d320(ReferencedObject_14018d320* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray_14018d320 : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t FUN_14018d320(ObjectPointerArray_14018d320* array, ReferencedObject_14018d320* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(ObjectPointer_14018d320));
    if (index != uint32_t(-1))
        new (static_cast<ObjectPointer_14018d320*>(array->data) + index) ObjectPointer_14018d320(object);
    return index;
}
}   // namespace f4m_14018d320

// @f4 0x14018d390
namespace f4m_14018d390 {
struct QueuedDemote
{
    uint32_t handle;
    uint8_t pad4[0x4];
    void* form;
};

struct TESForm
{
    volatile uint32_t value;
};

class DemoteArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

uint32_t FUN_14018d390(DemoteArray* array, TESForm* aP0, void* aP1)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t result = array->AddUninitialized(functor, array->capacity, 0x10);
    if (result != 0xFFFFFFFF)
    {
        void* dst = (uint8_t*)array->data + (((uint64_t)result) << 4);
        uint32_t field = aP0->value;
        if (dst != 0)
        {
            QueuedDemote* item = (QueuedDemote*)dst;
            (&item->handle)[0] = field;
            (&item->form)[0] = aP1;
        }
    }
    return result;
}
}   // namespace f4m_14018d390

// @f4 0x14018d400
namespace f4m_14018d400 {
struct TreeNode;

struct ListNode
{
	uint8_t unk00[0x20];
	ListNode* next;
};

struct NodeContainer
{
	void* vtable;
	int32_t count;
	TreeNode* root;
	ListNode* pending;
};

void FUN_14018d460(NodeContainer* container, TreeNode** root, void* context, bool releaseNodes);
void FUN_141b138c0(NodeContainer* container, ListNode* node);

// Clears the tree, optionally releases the pending node list, then resets the count.
void FUN_14018d400(NodeContainer* container, void* context, bool releaseNodes)
{
	FUN_14018d460(container, &container->root, context, releaseNodes);
	if (releaseNodes)
	{
		ListNode* node = container->pending;
		while (node)
		{
			ListNode* current = node;
			node = node->next;
			FUN_141b138c0(container, current);
		}
	}
	container->count = 0;
}
}   // namespace f4m_14018d400

// @f4 0x14018d460
namespace f4m_14018d460 {
struct Node;

struct Pool {
  unsigned int field_0x00;
  unsigned int field_0x04;
  unsigned int field_0x08;
  unsigned int used_bytes_0x0c;
  unsigned __int64 field_0x10;
  Node* free_head_0x18;
};

struct Node {
  unsigned __int64 field_0x00;
  unsigned __int64 field_0x08;
  unsigned __int64 field_0x10;
  unsigned __int64 field_0x18;
  Node* children_0x20[9];
  unsigned int count_0x68;
};

void FUN_141b138c0(Pool* pool, Node* node);

// Releases the node held in *slot together with its children.
int FUN_14018d460(Pool* pool, Node** slot, void* context, bool release) {
  Node* node = *slot;
  if (node != nullptr) {
    unsigned int count = node->count_0x68;
    if (count != 0) {
      Node** cursor = node->children_0x20;
      do {
        FUN_14018d460(pool, cursor, context, release);
        ++cursor;
      } while (--count != 0);
      FUN_14018d460(pool, cursor, context, release);
    }
    if (release) {
      FUN_141b138c0(pool, node);
      pool->used_bytes_0x0c -= 8;
      *slot = nullptr;
      return 0;
    }
    node->children_0x20[0] = pool->free_head_0x18;
    node->count_0x68 = 0;
    pool->free_head_0x18 = node;
    *slot = nullptr;
    return 0;
  }
  *slot = nullptr;
  return 0;
}
}   // namespace f4m_14018d460

// @f4 0x14018d6b0
namespace f4m_14018d6b0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_14018d6b0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14018d6b0

// @f4 0x14018d700
namespace f4m_14018d700 {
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

typedef BSTBTreePolicy<unsigned int, unsigned int,
                       BSTScrapSet<unsigned int>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    UInt32ScrapTree;

template <>
class BSTBTreePolicy<unsigned int, unsigned int,
                     BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc,
                     128, false> {
  typedef unsigned int Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 4, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_14018f550(unsigned, unsigned);
    void FUN_14018efd0(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_14018e930(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_14018f060();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the unsigned int scrap set.
template <>
bool UInt32ScrapTree::InsertEntry(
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
    node->FUN_14018f550(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_14018f060();
  if (hi < Half) {
    result.FUN_14018e930(node, Half - 1);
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
      result.FUN_14018e930(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_14018efd0(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_14018efd0(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_14018d700

// @f4 0x14018d9e0
namespace f4m_14018d9e0 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool FUN_14018d700(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, unsigned const &arKey, unsigned const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned, unsigned, BSTScrapSet<unsigned>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> UIntTree;
template <>
class BSTBTreePolicy<unsigned, unsigned, BSTScrapSet<unsigned>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<unsigned>::Entry Entry;
    struct Node {
        Entry keys[8];
        Node *children[9];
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
    bool InsertEntry(Node *&arpNode, const unsigned &arKey, const unsigned &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14018d9e0
bool UIntTree::InsertEntry(Node *&arpNode, const unsigned &arKey, const unsigned &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = FUN_14018d700(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b138a0(this, 128));
            uiAllocatedSize += 8;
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
}   // namespace f4m_14018d9e0

// @f4 0x14018dac0
namespace f4m_14018dac0 {
extern "C" void *FUN_141b138a0(void *pool, unsigned int size);
extern "C" void FUN_14018d9e0(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_14018dac0 {
    char pad_a[0x20];
    PoolNode_14018dac0 *next;
    char pad_b[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_14018dac0 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_14018dac0 *slot;
    PoolNode_14018dac0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_14018dac0(SlotPool_14018dac0 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_14018dac0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_14018dac0 *)FUN_141b138a0(pool, 0x80);
            pool->node_count += 0x8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    FUN_14018d9e0(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_14018dac0

// @f4 0x14018db60
namespace f4m_14018db60 {
void FUN_14018dac0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_14018db60(void* first, void* second, void* third, void* fourth)
{
    FUN_14018dac0(first, second, third, fourth, 1);
}
}   // namespace f4m_14018db60

// @f4 0x14018db90
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_14018db90 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_14018db90(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace f4m_14018db90
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14018dc00
namespace f4m_14018dc00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14018dc00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14018dc00

// @f4 0x14018dc20
namespace f4m_14018dc20 {
class BSScrapArrayAllocator;

template <typename T>
struct BSTArrayAllocatorFunctor {
    virtual void unk00();

    void* owner;               // 0x08
};

void FUN_141b10d00(void* array);
void FUN_141b10d50(void* array, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* functor,
                   unsigned int count, unsigned int elementSize);

struct ScrapArrayOwner {
    void* field00;             // 0x00
    void* field08;             // 0x08
    unsigned int field10;      // 0x10
    char unk14[4];
    char array[0x08];          // 0x18

    ScrapArrayOwner* FUN_14018dc20(unsigned int count);
};

ScrapArrayOwner* ScrapArrayOwner::FUN_14018dc20(unsigned int count)
{
    this->field00 = 0;
    this->field08 = 0;
    this->field10 = 0;
    FUN_141b10d00(&this->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor;
    functor.owner = this;
    FUN_141b10d50(&this->array, &functor, count, 8);
    return this;
}
}   // namespace f4m_14018dc20

// @f4 0x14018dc90
namespace f4m_14018dc90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14018dc90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14018dc90

// @f4 0x14018dce0
namespace f4m_14018dce0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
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

Object* FUN_14018dce0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018dce0

// @f4 0x14018dd30
namespace f4m_14018dd30 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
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

Object* FUN_14018dd30(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018dd30

// @f4 0x14018dd80
namespace f4m_14018dd80 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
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

Object* FUN_14018dd80(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018dd80

// @f4 0x14018ddd0
namespace f4m_14018ddd0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_14018ddd0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14018ddd0

// @f4 0x14018de10
namespace f4m_14018de10 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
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

Object* FUN_14018de10(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14018de10

// @f4 0x14018df60
namespace f4m_14018df60 {
struct Anonymous_namespace_QueuedDemote;  // `anonymous_namespace'::QueuedDemote
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::QueuedDemote, BSTArrayHeapAllocator>
struct Anonymous_namespace_QueuedDemoteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14018df60();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_QueuedDemoteArray::FUN_14018df60()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14018df60

// @f4 0x14018dfa0
namespace f4m_14018dfa0 {
struct UnloadedRefData;  // UnloadedRefData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<UnloadedRefData, BSTArrayHeapAllocator>
struct UnloadedRefDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14018dfa0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UnloadedRefDataArray::FUN_14018dfa0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14018dfa0

// @f4 0x14018dfe0
namespace f4m_14018dfe0 {
// A reference-counted object that deletes itself on the last release.  src: PC_PDB_2019 (class name)
class QueuedPromoteReferencesTask
{
public:
    virtual ~QueuedPromoteReferencesTask();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* held = object;
        if (held) {
            uint32_t newRefCount = _InterlockedDecrement(&held->refCount);
            if (newRefCount == 0) {
                delete held;
            }
        }
    }

    T* object;
};

// The block of a BSTArray taken from a thread's scrap heap.  src: PC_PDB_2019 (class name)
class BSScrapArrayAllocator
{
public:
    void Deallocate();

    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

void FUN_141b10fc0(BSTArrayBase* base);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x14018dfe0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
}

template BSTArray<NiPointer<QueuedPromoteReferencesTask>, BSScrapArrayAllocator>::~BSTArray();
}   // namespace f4m_14018dfe0
