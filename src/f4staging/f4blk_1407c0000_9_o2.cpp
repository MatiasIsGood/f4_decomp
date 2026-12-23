// src/f4staging/f4blk_1407c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>

// @f4 0x1407c9000
namespace f4m_1407c9000 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x14];
	unsigned char u14;
	char pad15[0x3];
	Member18_Object k18;
};

unsigned __int64 FUN_1407ab230(void*, unsigned int);

void FUN_1407c9000(Object* apThis)
{
	unsigned __int64 r0 = FUN_1407ab230(&apThis->k18, 0);
	unsigned __int64 v0 = r0;
	apThis->u14 = 1;
}
}   // namespace f4m_1407c9000

// @f4 0x1407c9080
namespace f4m_1407c9080 {
// The object whose state is tested.  src: reasoned name
struct QueuedObject {
    uint8_t m_pad00[0x0c];
    uint32_t m_uFlags0c;   // +0x0c
};

// The initial-load task holding the object.  src: RTTI (BGSQueuedObjectInitialLoad)
struct QueuedObjectInitialLoad {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedObjectInitialLoad, virtual function slot 1)
char FUN_1407c9080(QueuedObjectInitialLoad* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}
}   // namespace f4m_1407c9080

// @f4 0x1407c90b0
namespace f4m_1407c90b0 {
uint64_t FUN_1407ca290(uint64_t, uint64_t);
uint64_t FUN_1407a7ae0(uint64_t);
uint64_t FUN_1407c5ad0(uint64_t, uint32_t);

void FUN_1407c90b0(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_1407ca290((value131 + 16), arg1 + 0x18);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint32_t*>(value261 + 0x40) = (*reinterpret_cast<const uint32_t*>(value261 + 0x40) & 0xfffffe9fu);
    *reinterpret_cast<uint32_t*>(value261 + 0x40) = (*reinterpret_cast<const uint32_t*>(value261 + 0x40) | 0x80);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value441 + 0x10);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value481 + 0x20);
    FUN_1407a7ae0(value521);
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    FUN_1407c5ad0(value611, 0x8000);
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value751 + 0x38);
    if (value791 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value791;
        for (;;) {
            const uint32_t value961 = *reinterpret_cast<const uint32_t*>(loopValue1 + 0x40);
            if ((static_cast<uint8_t>((value961 >> 5)) & 1) == 0) {
                return;
            } else {
                *reinterpret_cast<uint32_t*>(loopValue1 + 0x40) = ((value961 & 0xfffffe5fu) | 0x40);
                const uint64_t value1201 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x38);
                loopValue1 = value1201;
                if (loopValue1 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_1407c90b0

// @f4 0x1407c91a0
namespace f4m_1407c91a0 {
bool FUN_1407c9330(void* a, void* b, int* c);
bool FUN_1407c96b0(void* a, void* b, int* c);

bool FUN_1407c91a0(void* a, void* b, int* c)
{
    int kind = *c;
    if (kind == 1)
    {
        return FUN_1407c9330(a, b, c);
    }
    if (kind == 2)
    {
        return FUN_1407c96b0(a, b, c);
    }
    return false;
}
}   // namespace f4m_1407c91a0

// @f4 0x1407c91c0
namespace f4m_1407c91c0 {
struct Item_1407c91c0
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20() = 0;
};

struct Container_1407c91c0
{
    Item_1407c91c0** items;
    uint8_t unk08[8];
    BSTArrayBase base;
};

extern void* DAT_145aa4288;

void FUN_1400feb60(void* target);

void FUN_1407c91c0(Container_1407c91c0* container)
{
    bool changed = false;
    uint32_t i = 0;
    while (i < container->base.size)
    {
        Item_1407c91c0* item = container->items[i];
        if (!item->unk18())
        {
            item->unk20();
        }
        else if (item->unk08())
        {
            item->unk10();
            changed = true;
        }
        else
        {
            ++i;
            continue;
        }

        Item_1407c91c0* current = container->items[i];
        if (current != 0)
            current->unk00(1);

        uint32_t size = container->base.size;
        if (size == 1)
        {
            if (container->items != 0)
                container->base.size = 0;
        }
        else
        {
            container->base.MoveItems(container->items, i, i + 1, size - i - 1, 8);
            --container->base.size;
        }
    }

    if (changed)
        FUN_1400feb60(DAT_145aa4288);
}
}   // namespace f4m_1407c91c0

// @f4 0x1407c92d0
namespace f4m_1407c92d0 {
// An array element with a virtual release entry point.  src: reasoned name
struct Element {
    virtual void DeleteThis(int32_t freeMemory);
};

// The heap-backed array of element pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Releases every element and frees the array's block.  src: reasoned name
void ReleaseAll(ElementArray* self)
{
    for (uint32_t i = 0; i < self->base.size; ++i) {
        Element* element = ((Element**)self->allocator.data)[i];
        if (element != NULL)
            element->DeleteThis(1);
    }

    if (self->allocator.data != NULL) {
        self->allocator.Deallocate();
        self->base.size = 0;
    }
}
}   // namespace f4m_1407c92d0

// @f4 0x1407c9330
namespace f4m_1407c9330 {
class BGSTerrainChunk;
class BGSTerrainNode;
namespace BGSBtrDB {
struct DBTraits;
}
namespace BSResource {
struct EntryBase {
  unsigned long long key;
  unsigned flags, state;
};
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs;
};
template <class T, class Args> class Entry : public EntryBase {};
template <class T> class EntryQueue {
  unsigned lock;
  T *head;
  T **tail;

public:
  void Push(T *apEntry) throw();
};
template <class T, unsigned Count> struct EntryBucketQueue {
  EntryQueue<T> Buckets[Count];
  volatile unsigned uiStep;
  void PushAbsolute(T *apEntry, unsigned step) {
    Buckets[step % Count].Push(apEntry);
  }
  void Push(T *apEntry, unsigned auiStepDelay) {
    PushAbsolute(apEntry, uiStep + auiStepDelay);
  }
};
typedef EntryDB<BGSBtrDB::DBTraits> BtrDB;
typedef Entry<BGSTerrainChunk *,
              EntryDBTraits<BGSBtrDB::DBTraits, BtrDB>::CArgs>
    BtrEntry;
template <> class EntryDB<BGSBtrDB::DBTraits> {
public:
  char dbHeader[0x100];
  struct Cache {
    char table[0x13600];
    EntryBucketQueue<BtrEntry, 128> ReleaseQueue;
    void Flush();
  } cache;
  static EntryDB *Instance();
};
} // namespace BSResource
extern BSResource::BtrDB *DAT_145a40070;
inline BSResource::BtrDB *BSResource::BtrDB::Instance() {
  return DAT_145a40070;
}
namespace BSResource {
template <class T, class DB> class RHandleType {
public:
  T *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType() throw() { Release(pEntry); }
  void Take(RHandleType &other) {
    T *old = pEntry;
    if (other.pEntry != old) {
      T *incoming = other.pEntry;
      other.pEntry = 0;
      pEntry = incoming;
      Release(old);
    }
  }
  static void Release(T *entry) {
    if (entry) {
      DB *db = DB::Instance();
      if (EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->cache.ReleaseQueue.Push(entry, 127);
    }
  }
};
} // namespace BSResource

typedef BSResource::RHandleType<BSResource::BtrEntry, BSResource::BtrDB>
    TerrainHandle;
class BGSTerrainManager {
public:
  bool bMapMode;
  class TESWorldSpace *pWorld;
  BGSTerrainNode *pRootNode;
  short sMinCellX, sMinCellY;
  unsigned iMaxLevel;
};
class BGSTerrainNode {
public:
  enum CONTENT_TYPE { Terrain = 1 };
  BGSTerrainManager *pManager;
  TerrainHandle ChunkHandle;
  void *BlockHandle, *TreeHandle, *MapChunkHandle, *MapBlockHandle;
  BGSTerrainNode *pChildren, *pParent;
  unsigned uiNodeState, uiNodeNumber;
  short sBaseCellX, sBaseCellY;
  float fFade;
  bool stateBit(unsigned bit) const { return ((uiNodeState >> bit) & 1) != 0; }
  unsigned level() const { return (uiNodeState >> 21) & 0x3fc; }
  void UnloadDataRecurse(CONTENT_TYPE);
  void UnloadData(CONTENT_TYPE);
};
class BGSQueuedTerrainUpdate {
public:
  virtual ~BGSQueuedTerrainUpdate();
  virtual bool QReady();
  virtual void Perform();
  virtual bool CheckValid();
  virtual void Cancel();
  virtual unsigned QUpdateType();
  BGSTerrainNode *pNode;
  unsigned contentType;
  bool canceled;
  BGSQueuedTerrainUpdate() : canceled(false) {}
};
class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate {
  TerrainHandle NewChunks[4];

public:
  BGSQueuedTerrainUpgrade(BGSTerrainNode *);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BGSQueuedTerrainDowngrade : public BGSQueuedTerrainUpdate {
  TerrainHandle NewChunk;

public:
  BGSQueuedTerrainDowngrade(BGSTerrainNode *);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BGSQueuedTerrainInitialLoad : public BGSQueuedTerrainUpdate {
public:
  TerrainHandle NewChunk;
  BGSQueuedTerrainInitialLoad(BGSTerrainNode *node) {
    contentType = 1;
    pNode = node;
  }
  virtual ~BGSQueuedTerrainInitialLoad();
  virtual bool QReady();
  virtual void Perform();
  virtual bool CheckValid();
  virtual void Cancel();
  virtual unsigned QUpdateType();
};
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
  T operator[](unsigned i) const {
    return static_cast<const T *>(this->data)[i];
  }
  template <class U> unsigned Add(U item);
};
extern bool DAT_145a54482;
extern void
FUN_1407c9e30(BSResource::EntryBucketQueue<BSResource::BtrEntry, 128> *,
              BSResource::BtrDB::Cache **);
inline void BSResource::BtrDB::Cache::Flush() {
  Cache *context = this;
  for (unsigned i = 0; i < 128; ++i)
    FUN_1407c9e30(&ReleaseQueue, &context);
}
extern int FUN_1407b8e10(TerrainHandle &, BGSTerrainNode *, int, short, short);
class BGSTerrainUpdateManager {
  BSTArray<BGSQueuedTerrainUpdate *> PendingUpdates;
  bool RequestTerrainExistence(BGSTerrainNode *) throw();
};
// src: PC_PDB_2019 0x1407c9330
bool BGSTerrainUpdateManager::RequestTerrainExistence(
    BGSTerrainNode *apNode) throw() {
  bool result = true;
  for (unsigned i = 0; i < PendingUpdates.size; ++i) {
    BGSQueuedTerrainUpdate *update = PendingUpdates[i];
    if (update->contentType == 1) {
      if (update->QUpdateType() == 0 || update->QUpdateType() == 3) {
        if (update->pNode == apNode->pParent || update->pNode == apNode)
          return true;
      } else if (update->pNode == apNode)
        return true;
    }
  }
  if (DAT_145a54482) {
    apNode->UnloadDataRecurse(BGSTerrainNode::Terrain);
    for (BGSTerrainNode *node = apNode->pParent;
         node && node->level() <= apNode->pManager->iMaxLevel;
         node = node->pParent)
      node->UnloadData(BGSTerrainNode::Terrain);
    DAT_145a40070->cache.Flush();
  }
  BGSTerrainNode *parent = apNode->pParent;
  if (parent && !parent->stateBit(2)) {
    while (parent) {
      if (parent->ChunkHandle.pEntry) {
        unsigned state = parent->ChunkHandle.pEntry->state & 0x70000000;
        if (state == 0x30000000 || state == 0x40000000)
          break;
      }
      parent = parent->pParent;
    }
  }
  if (apNode->stateBit(1)) {
    if (parent) {
      PendingUpdates.Add(new BGSQueuedTerrainUpgrade(parent));
    } else {
      TerrainHandle newChunk;
      if (FUN_1407b8e10(newChunk, apNode, apNode->level(), apNode->sBaseCellX,
                        apNode->sBaseCellY) != 1) {
        BGSQueuedTerrainInitialLoad *update =
            new BGSQueuedTerrainInitialLoad(apNode);
        if (update->CheckValid()) {
          update->NewChunk.Take(newChunk);
          PendingUpdates.Add(update);
        } else {
          delete update;
          result = false;
        }
      } else
        result = false;
    }
  }
  if (apNode->stateBit(3))
    PendingUpdates.Add(new BGSQueuedTerrainDowngrade(apNode));
  return result;
}
}   // namespace f4m_1407c9330

// @f4 0x1407c99d0
namespace f4m_1407c99d0 {
struct Entry_1407c99d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int unk28();
    uint64_t field08;
    uint32_t field10;
};

struct List_1407c99d0 {
    Entry_1407c99d0** items;
    uint64_t field08;
    uint32_t count;
};

struct Target_1407c99d0 {
    uint8_t field00[0x38];
    void* unk38;
};

bool FUN_1407c99d0(List_1407c99d0* list, Target_1407c99d0* target, uint32_t* type)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        Entry_1407c99d0* entry = list->items[i];
        if (entry->field10 != *type)
            continue;
        if (entry->unk28() != 0 && entry->unk28() != 3) {
            if (entry->field08 == (uint64_t)target)
                return true;
        } else {
            uint64_t v = entry->field08;
            if (v == (uint64_t)target->unk38 || v == (uint64_t)target)
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1407c99d0

// @f4 0x1407c9ad0
namespace f4m_1407c9ad0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1407c9ad0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9ad0

// @f4 0x1407c9b30
namespace f4m_1407c9b30 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9b30 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1407c9b30(PointerArray_1407c9b30* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9b30

// @f4 0x1407c9b90
namespace f4m_1407c9b90 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9b90 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1407c9b90(PointerArray_1407c9b90* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9b90

// @f4 0x1407c9bf0
namespace f4m_1407c9bf0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9bf0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1407c9bf0(PointerArray_1407c9bf0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9bf0

// @f4 0x1407c9c50
namespace f4m_1407c9c50 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9c50 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1407c9c50(PointerArray_1407c9c50* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9c50

// @f4 0x1407c9cb0
namespace f4m_1407c9cb0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1407c9cb0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1407c9cb0(PointerArray_1407c9cb0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1407c9cb0

// @f4 0x1407c9e30
namespace f4m_1407c9e30 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void FUN_14010c390(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void FUN_1407c9e30(SlotRing* ring, Owner* owner)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        FUN_14010c390(owner->context, node, index);
    }
}
}   // namespace f4m_1407c9e30

// @f4 0x1407c9f40
namespace f4m_1407c9f40 {
// src: PC_PDB_2019 0x1407c9f40
//
// Destructor for the geometry entry database: if a live entry is attached and the release
// action accepts it, push it onto the tail of the release queue. The queue buckets are 24
// bytes each and the live count follows the 128-bucket array; the bucket is chosen from the
// count, so releases cycle through the ring.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14010b3d0(void *apBucket, Entry *apEntry);

extern "C" void *DAT_145a077c8;
extern "C" char  DAT_142d01de8;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14700];
    EntryBucketQueue ReleaseQueue;      // +0x14700
};

struct EntryDB
{
    void  *m_pVTable;                   // +0x00
    char   m_pad08[0x10];
    Entry *m_pEntry;                    // +0x18

    ~EntryDB();
};

EntryDB::~EntryDB()
{
    Entry *entry = m_pEntry;

    if (entry)
    {
        EntryDBBase *db = (EntryDBBase *)DAT_145a077c8;

        if (FUN_141b6e100(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 127;

            Bucket *bucket = &queue.m_Buckets[a[0] & 127];
            FUN_14010b3d0(bucket, entry);
        }
    }

    m_pVTable = &DAT_142d01de8;
}
}   // namespace f4m_1407c9f40

// @f4 0x1407c9fc0
namespace f4m_1407c9fc0 {
// src: PC_PDB_2019 0x1407c9fc0
//
// Destructor for a geometry entry database instance: if a live entry is attached and the
// release action accepts it, push it onto the tail of the release queue. Buckets are 24
// bytes each and the live count follows the 128-bucket array, so the bucket is chosen from
// the count and releases cycle through the ring.

struct Entry;

extern "C" bool FUN_141b6e100(Entry *apEntry);
extern "C" void FUN_14010b3d0(void *apBucket, Entry *apEntry);

extern "C" void *DAT_145a077c8;
extern "C" char  DAT_142d01de8;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14700];
    EntryBucketQueue ReleaseQueue;      // +0x14700
};

struct EntryDB_A
{
    void  *m_pVTable;                   // +0x00
    char   m_pad08[0x10];
    Entry *m_pEntry;                    // +0x18

    ~EntryDB_A();
};

EntryDB_A::~EntryDB_A()
{
    Entry *entry = m_pEntry;

    if (entry)
    {
        EntryDBBase *db = (EntryDBBase *)DAT_145a077c8;

        if (FUN_141b6e100(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 127;

            Bucket *bucket = &queue.m_Buckets[a[0] & 127];
            FUN_14010b3d0(bucket, entry);
        }
    }

    m_pVTable = &DAT_142d01de8;
}
}   // namespace f4m_1407c9fc0
