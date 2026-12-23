// src/f4staging/f4blk_140670000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <atomic>
#include <string.h>

// @f4 0x14067c000
namespace f4m_14067c000 {
void FUN_1400115b0(void* apArg1);

int FUN_14067c000(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_14067c000

// @f4 0x14067c040
namespace f4m_14067c040 {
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
int FUN_14067c040(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14067c040

// @f4 0x14067c190
namespace f4m_14067c190 {
struct Target;
struct Request {
    void* source;
    uint64_t unk08;
    void* extra;
    float strength;
};
struct TargetArray {
    Target** data;
    uint64_t pad08;
    uint32_t size;
    Target** begin() { Target** p = 0; if (size) p = data; return p; }
    Target** end() { Target** p = 0; if (size) p = data + size; return p; }
};
struct Holder {
    uint64_t pad00;
    TargetArray targets;
};
extern void* DAT_1458d0880;
void FUN_140679160(void* mgr, void* source, Target* t, void* extra, float strength);

int FUN_14067c190(Holder* self, Request* req)
{
    Target** it = self->targets.begin();
    Target** last = self->targets.end();
    for (; it != last; ++it) {
        if (*it) {
            FUN_140679160(DAT_1458d0880, req->source, *it, req->extra, req->strength);
        }
    }
    return 1;
}
}   // namespace f4m_14067c190

// @f4 0x14067c210
namespace f4m_14067c210 {
extern uint64_t DAT_1458d0880;
uint64_t FUN_1405c0110(uint64_t);
uint64_t FUN_1405c0230(uint64_t);
uint64_t FUN_1405c02e0(uint64_t);
void FUN_140679160(uint64_t, uint64_t, uint64_t, uint64_t, float);

void FUN_14067c210(int64_t arg1,uint64_t *arg2)
{
  uint32_t value1;
  uint64_t value2;
  int64_t *value3;
  uint64_t value4;
  
  value3 = *(int64_t **)(arg1 + 0x2d0);
  value4 = (uint64_t)*(uint8_t *)(arg1 + 0x2e8);
  value2 = FUN_1405c0110((uint64_t)(arg1));
  if ((char)value2 != 0) {
    value3 = (int64_t *)FUN_1405c0230((uint64_t)(arg1));
    value1 = (uint32_t)(FUN_1405c02e0((uint64_t)(arg1)));
    value4 = (uint64_t)value1;
  }
  if ((int)value4 != 0) {
    do {
      if (*value3 != 0) {
        FUN_140679160((uint64_t)(DAT_1458d0880), (uint64_t)(*arg2), (uint64_t)(*value3), (uint64_t)(arg2[2]), *(float *)(arg2 + 3));
      }
      value3 = value3 + 1;
      value4 = value4 - 1;
    } while (value4 != 0);
  }
  return;
}
}   // namespace f4m_14067c210

// @f4 0x14067c310
namespace f4m_14067c310 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void FUN_1400f1b80(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void FUN_14067c310(SlotRing* ring, NodeSink* sink)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        FUN_1400f1b80(sink->target, node, index);
    }
}
}   // namespace f4m_14067c310

// @f4 0x14067c4a0
namespace f4m_14067c4a0 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_1400f2d90(void*, void*, uint32_t);
}
extern void* DAT_1458d08a0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_14067c4a0(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_1400f2d90((char*)DAT_1458d08a0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_14067c4a0

// @f4 0x14067c5c0
namespace f4m_14067c5c0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1458d08a0;
void FUN_1400ee940(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int FUN_14067c5c0(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1458d08a0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        FUN_1400ee940(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_14067c5c0

// @f4 0x14067c6e0
namespace f4m_14067c6e0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_14067baa0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_14067c6e0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_14067baa0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_14067c6e0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14067c6e0

// @f4 0x14067c7b0
namespace f4m_14067c7b0 {
struct Node_14067c7b0;
struct Leaf_14067c7b0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14067c7b0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14067c7b0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14067c7b0* AsLeaf();
};

struct Node_14067c7b0 {
    uint8_t unk00[0x128];
    Object_14067c7b0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14067b5a0(void* visitor, Leaf_14067c7b0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14067c7b0(Object_14067c7b0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14067c7b0* leaf = object->AsLeaf()) {
            result = FUN_14067b5a0(visitor, leaf);
        } else if (Node_14067c7b0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14067c7b0* child = node->children[i];
                result = FUN_14067c7b0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14067c7b0

// @f4 0x14067c890
namespace f4m_14067c890 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSFaceGenDB_TRI {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142cea8c8[];
extern const void* const DAT_142cea980[];
// base-class constructor
void FUN_141ca8880(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>
BSQueuedResourceCollection_BSFaceGenDB_TRI* ConstructBSQueuedResourceCollection_BSFaceGenDB_TRI(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection)
{
    FUN_141ca8880(collection);
    collection->vtable = DAT_142cea8c8;
    collection->postFlushNotifyVtable = DAT_142cea980;
    collection->unk88 = 0x80000000;
    FUN_141b10d00(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_14067c890

// @f4 0x14067c8e0
namespace f4m_14067c8e0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_14067c8e0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_14067c8e0

// @f4 0x14067c920
namespace f4m_14067c920 {
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142cea828[];

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::ObjQueueBase  // src: PDB 1.10.155
void FUN_14067caf0(void* queueBuffer);

// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>  // src: PDB 1.10.155
struct FUN_14067c920
{
    const void* vftable;                 // +0x00
    char gap0[0x78];                     // +0x08
    unsigned char QueueBuffer[0x3000];   // +0x80
    void* pLLQueue;                      // +0x3080

    FUN_14067c920();
};

FUN_14067c920::FUN_14067c920()
{
    unsigned char* queueBuffer = QueueBuffer;
    vftable = DAT_142cea828;
    if (queueBuffer != nullptr)
    {
        FUN_14067caf0(queueBuffer);
        pLLQueue = queueBuffer;
    }
    else
    {
        pLLQueue = nullptr;
    }
}
}   // namespace f4m_14067c920

// @f4 0x14067c9e0
namespace f4m_14067c9e0 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_14067c9e0(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_14067c9e0

// @f4 0x14067cad0
namespace f4m_14067cad0 {
void FUN_14067caf0(void* apThis);

void* FUN_14067cad0(void* apThis)
{
	FUN_14067caf0(apThis);
	return apThis;
}
}   // namespace f4m_14067cad0

// @f4 0x14067caf0
namespace f4m_14067caf0 {
struct PendingCustomizationData {
  void *actor, *head, *face, *geometry, *material;
  unsigned short index;
  bool pending;
  void *task;
  PendingCustomizationData()
      : actor(0), head(0), face(0), geometry(0), material(0), index(0),
        pending(false), task(0) {}
};

struct CustomizationQueue {
  PendingCustomizationData *entries[256];
  __declspec(align(128)) volatile unsigned start;
  __declspec(align(128)) volatile unsigned fetched;
  __declspec(align(128)) volatile unsigned end;
  __declspec(align(128)) volatile unsigned allocated;

  CustomizationQueue &initialize() {
    memset(entries, 0, sizeof(entries));
    start = 0;
    end = 0;
    fetched = 0;
    allocated = 0;
    return *this;
  }
};
extern void FUN_14067daf0(CustomizationQueue *, PendingCustomizationData *);

struct PendingCustomizationPool {
  PendingCustomizationData records[128];
  CustomizationQueue queued, free;
  PendingCustomizationPool();
};

// src: reasoned from the FaceGen static message queue and its free-entry ring.
PendingCustomizationPool::PendingCustomizationPool() {
  queued.initialize();
  free.initialize();
  for (unsigned i = 0; i < 128; ++i)
    FUN_14067daf0(&free, &records[i]);
}
}   // namespace f4m_14067caf0

// @f4 0x14067cd00
namespace f4m_14067cd00 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* FUN_14067cd00();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_14067cd00()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_14067cd00

// @f4 0x14067cda0
namespace f4m_14067cda0 {
// BSFaceGenDB::TRI::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSFaceGenDB_TRI_QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSFaceGenDB::TRI::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const DAT_142cea8c8[];
extern const void* const DAT_142cea980[];
extern const void* const DAT_142cea9a8[];
extern const void* const DAT_142ceaa60[];
// base-class constructor
void FUN_141ca8880(BSFaceGenDB_TRI_QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSFaceGenDB::TRI::QueuedHandles (BSQueuedResourceCollection constructor inlined)
BSFaceGenDB_TRI_QueuedHandles* ConstructBSFaceGenDB_TRI_QueuedHandles(BSFaceGenDB_TRI_QueuedHandles* handles, void* arg1, void* arg2)
{
    FUN_141ca8880(handles, arg1, arg2, true);
    handles->vtable = DAT_142cea8c8;
    handles->postFlushNotifyVtable = DAT_142cea980;
    handles->queueState = 0x80000000;
    FUN_141b10d00(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = DAT_142cea9a8;
    handles->postFlushNotifyVtable = DAT_142ceaa60;
    return handles;
}
}   // namespace f4m_14067cda0

// @f4 0x14067ce10
namespace f4m_14067ce10 {
namespace BSFaceGenDB
{
namespace TRI
{
class QueuedHandles
{
public:
    virtual ~QueuedHandles() throw();

    uint64_t queueState08;
    uint64_t queueState10;
    uint64_t queueState18;
    uint64_t queueState20;
    uint64_t queueState28;
    long references;
};
}
}

void FUN_141ca7d50(BSFaceGenDB::TRI::QueuedHandles* handles) throw();

template <class Handles>
struct QueuedResourcePtr
{
    Handles* handles;

    ~QueuedResourcePtr() throw()
    {
        Handles* current = handles;
        if (current && _InterlockedDecrement(&current->references) == 0)
            delete current;
    }
};

template <class Handles>
class BSAutoQueuedResourceCollection
{
public:
    __forceinline virtual ~BSAutoQueuedResourceCollection() throw()
    {
        if (queue.handles)
            FUN_141ca7d50(queue.handles);
    }

    QueuedResourcePtr<Handles> queue;
    void FUN_14067ce10();
};

template <>
void BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::FUN_14067ce10()
{
    this->BSAutoQueuedResourceCollection::~BSAutoQueuedResourceCollection();
}
}   // namespace f4m_14067ce10

// @f4 0x14067ce60
namespace f4m_14067ce60 {
// The QueuedFile base (vtable ??_7QueuedFile@@6B@ installed by its teardown FUN_141ca7c70): a reference-counted
// object at +0x48 and an owned allocation at +0x50 are the fields that teardown names.
class QueuedFile
{
public:
	virtual ~QueuedFile();

	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
	void* m_unk38;
	void* m_unk40;
	void* m_object;   // 48
	void* m_buffer;   // 50
	void* m_unk58;
};

void FUN_141ca7c70(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by FUN_141b6d090.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by FUN_14067dbc0.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown FUN_141b10fc0 does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void FUN_14067dbc0(QueuedFileMember88* a_member, bool a_release);
void FUN_141b10fc0(QueuedFileMemberC0* a_member);
void FUN_141b6d090(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		FUN_14067dbc0(&m_member88, true);
		FUN_141b10fc0(&m_memberC0);
		FUN_141b6d090(&m_member60);
	}
};

class QueuedFile_14067ce60 : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void FUN_14067ce60();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void QueuedFile_14067ce60::FUN_14067ce60()
{
	m_parts.Teardown();
	FUN_141ca7c70(this);
}
}   // namespace f4m_14067ce60

// @f4 0x14067ceb0
namespace f4m_14067ceb0 {
void FUN_14067dbc0(void*, unsigned char);
void FUN_141b10fc0(void*);

void FUN_14067ceb0(void* apArg1)
{
    FUN_14067dbc0(apArg1, 1);
    FUN_141b10fc0(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace f4m_14067ceb0

// @f4 0x14067cf10
namespace f4m_14067cf10 {
struct QueueElem_14067cf10;
extern void FUN_14067a3d0(QueueElem_14067cf10* elem);
struct QueueElem_14067cf10 {
    uint64_t payload[7];
    ~QueueElem_14067cf10() {
        FUN_14067a3d0(this);
    }
};

struct QueuePage_14067cf10 {
    QueueElem_14067cf10 items[128];
    QueuePage_14067cf10* next;
};

struct PagedQueue_14067cf10 {
    QueuePage_14067cf10* headPage;
    QueuePage_14067cf10** tailNextPtr;
    QueuePage_14067cf10* tailPage;
    QueuePage_14067cf10* freePages;
    QueueElem_14067cf10* writePtr;
    QueueElem_14067cf10* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void FUN_141b137e0(PagedQueue_14067cf10* queue, QueuePage_14067cf10* page);

inline void PagedQueue_14067cf10::ReleaseHeadPage(bool freeMem) {
    QueuePage_14067cf10* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        FUN_141b137e0(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue_14067cf10(PagedQueue_14067cf10* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_14067cf10();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage_14067cf10* next = q->freePages->next;
        FUN_141b137e0(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace f4m_14067cf10
