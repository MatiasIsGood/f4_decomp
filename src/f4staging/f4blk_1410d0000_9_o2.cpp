// src/f4staging/f4blk_1410d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1410d9010
namespace f4m_1410d9010 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_1410d8d10(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_1410d9010(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_1410d8d10(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_1410d9010

// @f4 0x1410d90d0
namespace f4m_1410d90d0 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member8_Object
{
	char data[0x10];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void FUN_1402f7c20(void*, void*);

void FUN_1410d90d0(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	FUN_1402f7c20(&apThis->k8, &apArg1->k8);
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u24 = apArg1->u24;
	unsigned int v0 = apArg1->u28;
	apThis->u28 = v0;
}
}   // namespace f4m_1410d90d0

// @f4 0x1410d9130
namespace f4m_1410d9130 {
struct Arg1;
struct Object;

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

struct Member38_Object
{
	char data[0x10];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	unsigned int u48;
	unsigned int u4c;
	unsigned int u50;
	unsigned int u54;
	unsigned int u58;
};

void FUN_1402f7c20(void*, void*);

void FUN_1410d9130(Object* apThis, Arg1* apArg1)
{
	apThis->u30 = apArg1->u0;
	FUN_1402f7c20(&apThis->k38, &apArg1->k8);
	apThis->u48 = apArg1->u18;
	apThis->u4c = apArg1->u1c;
	apThis->u50 = apArg1->u20;
	apThis->u54 = apArg1->u24;
	unsigned int v0 = apArg1->u28;
	apThis->u58 = v0;
}
}   // namespace f4m_1410d9130

// @f4 0x1410d93f0
namespace f4m_1410d93f0 {
struct Entry_1410d93f0 {
    uint8_t unk00[0x68];
};

struct EntryArray_1410d93f0 {
    Entry_1410d93f0* data;
};

void FUN_141b11260(void* dest, void* src, void* temp, uint32_t itemSize);

void FUN_1410d93f0(EntryArray_1410d93f0* array, uint32_t index, uint32_t otherIndex)
{
    Entry_1410d93f0 temp;
    Entry_1410d93f0* data = array->data;
    FUN_141b11260(&data[index], &data[otherIndex], &temp, sizeof(Entry_1410d93f0));
}
}   // namespace f4m_1410d93f0

// @f4 0x1410d9430
namespace f4m_1410d9430 {
void FUN_141b11260(void* a, void* b, void* buffer, uint32_t size);

void FUN_1410d9430(void* a, void* b)
{
    uint8_t buffer[0x68];
    FUN_141b11260(a, b, buffer, sizeof(buffer));
}
}   // namespace f4m_1410d9430

// @f4 0x1410d9450
namespace f4m_1410d9450 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9450 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410cff60(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9450 {
    void FUN_1410d9450(BehaviorThread1410d9450* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9450::FUN_1410d9450(BehaviorThread1410d9450* thread)
{
    FUN_1410cff60(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9450

// @f4 0x1410d9460
namespace f4m_1410d9460 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9460 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410cf900(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9460 {
    void FUN_1410d9460(BehaviorThread1410d9460* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9460::FUN_1410d9460(BehaviorThread1410d9460* thread)
{
    FUN_1410cf900(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9460

// @f4 0x1410d9470
namespace f4m_1410d9470 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9470 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410cd780(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9470 {
    void FUN_1410d9470(BehaviorThread1410d9470* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9470::FUN_1410d9470(BehaviorThread1410d9470* thread)
{
    FUN_1410cd780(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9470

// @f4 0x1410d9480
namespace f4m_1410d9480 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9480 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14116e710(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9480 {
    void FUN_1410d9480(BehaviorThread1410d9480* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9480::FUN_1410d9480(BehaviorThread1410d9480* thread)
{
    FUN_14116e710(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9480

// @f4 0x1410d9490
namespace f4m_1410d9490 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410d9490 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410d0710(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410d9490 {
    void FUN_1410d9490(BehaviorThread1410d9490* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410d9490::FUN_1410d9490(BehaviorThread1410d9490* thread)
{
    FUN_1410d0710(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410d9490

// @f4 0x1410d94a0
namespace f4m_1410d94a0 {
struct Object_1410d94a0;

struct Object_1410d94a0
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

extern __declspec(thread) void* DAT_146a8c8f0;
unsigned char FUN_1410cd0b0(void*, void*);
void FUN_1410d7f70(void*);

void FUN_1410d94a0(void* apArg1, void* apArg2, Object_1410d94a0* apArg3)
{
    void* value = DAT_146a8c8f0;
    DAT_146a8c8f0 = apArg2;
    if ((FUN_1410cd0b0(apArg3, apArg3)) == 0 || (FUN_1410cd0b0(apArg3, &apArg3->m30)) == 0)
    {
        FUN_1410d7f70(apArg3);
    }
    DAT_146a8c8f0 = value;
}
}   // namespace f4m_1410d94a0

// @f4 0x1410d9510
namespace f4m_1410d9510 {
// FUN_1410d9510: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410d9510(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410d9510

// @f4 0x1410d9520
namespace f4m_1410d9520 {
// FUN_1410d9520: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410d9520(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410d9520

// @f4 0x1410d9530
namespace f4m_1410d9530 {
// FUN_1410d9530: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool FUN_1410d9530(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace f4m_1410d9530

// @f4 0x1410d9540
namespace f4m_1410d9540 {
class CombatBehaviorAcquireFurniture;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410d9540(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireFurniture>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410d9540

// @f4 0x1410d9550
namespace f4m_1410d9550 {
class CombatBehaviorAcquireItem;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410d9550(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410d9550

// @f4 0x1410d9560
namespace f4m_1410d9560 {
class CombatBehaviorFindObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410d9560(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindObject>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410d9560

// @f4 0x1410d9570
namespace f4m_1410d9570 {
class CombatBehaviorFollowPath;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410d9570(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFollowPath>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410d9570

// @f4 0x1410d9580
namespace f4m_1410d9580 {
class CombatBehaviorUseTurret;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1410d9580(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUseTurret>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1410d9580

// @f4 0x1410d9590
namespace f4m_1410d9590 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1410d9590(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1410d9590

// @f4 0x1410d95b0
namespace f4m_1410d95b0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1410d95b0(void **item);
};

bool HolderStub::FUN_1410d95b0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1410d95b0

// @f4 0x1410d95f0
namespace f4m_1410d95f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1410d95f0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1410d95f0

// @f4 0x1410d9600
namespace f4m_1410d9600 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410d9600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410d9600

// @f4 0x1410d9650
namespace f4m_1410d9650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410d9650(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1410d9650

// @f4 0x1410d96a0
namespace f4m_1410d96a0 {
struct BehaviorHeap {
  void FUN_141b0f450(unsigned *);
  void *FUN_141b0efd0(size_t, unsigned, bool);
  void *allocate(size_t bytes);
};
extern unsigned DAT_1438cce00;
extern BehaviorHeap DAT_1438cc980;
inline void *BehaviorHeap::allocate(size_t bytes) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cce00);
  return FUN_141b0efd0(bytes, 0, false);
}
struct BehaviorNodeMethods;
extern BehaviorNodeMethods DAT_142d676e8, DAT_142d67628, DAT_142d0cae8,
    DAT_142d0ac18;
struct BehaviorThread;
struct CombatInventory;
unsigned DAT_1410def70(const BehaviorThread *);
unsigned DAT_1410df330(const CombatInventory *);
struct ResourceName {
  const char *name;
  void FUN_141b41d70(const ResourceName *);
};
extern ResourceName DAT_145ad8c30;
struct BehaviorNode {
  static void *operator new(size_t n) throw() {
    return DAT_1438cc980.allocate(n);
  }
  BehaviorNodeMethods *methods;
  char nodeState[0x20];
  void FUN_1410cb900();
};
struct EquipContextNode : BehaviorNode {
  EquipContextNode() throw();
  unsigned (*slot)(const BehaviorThread *);
};
struct SpawnParallelNode : BehaviorNode {
  SpawnParallelNode() throw();
  unsigned (*equipment)(const CombatInventory *);
  unsigned flags;
};
struct ResourceNode : BehaviorNode {
  ResourceNode() throw();
  ResourceName resource;
  unsigned priority;
};
struct RepeatNode : BehaviorNode {
  RepeatNode() throw();
};
inline EquipContextNode::EquipContextNode() throw() {
  FUN_1410cb900();
  methods = &DAT_142d676e8;
  slot = DAT_1410def70;
}
inline SpawnParallelNode::SpawnParallelNode() throw() {
  FUN_1410cb900();
  methods = &DAT_142d67628;
  equipment = DAT_1410df330;
  flags = 1;
}
inline ResourceNode::ResourceNode() throw() {
  FUN_1410cb900();
  methods = &DAT_142d0cae8;
  resource.FUN_141b41d70(&DAT_145ad8c30);
  priority = 2;
}
inline RepeatNode::RepeatNode() throw() {
  FUN_1410cb900();
  methods = &DAT_142d0ac18;
}
struct NodeBuilder {
  BehaviorNode **children;
  unsigned capacity, allocatorState, count, iteration;
  NodeBuilder *FUN_1410c95a0(const char *, BehaviorNode *);
  NodeBuilder *FUN_1410c94c0(NodeBuilder *);
  BehaviorNode *FUN_1410c94f0();
  void FUN_141b111f0();
  void FUN_141b11250();
  void clear();
};
void FUN_141b10fc0(unsigned *);
inline void NodeBuilder::clear() {
  if (children) {
    FUN_141b111f0();
    count = 0;
  }
  FUN_141b10fc0(&count);
  FUN_141b11250();
}
BehaviorNode *FUN_1410c95f0(const char *);
struct CombatBehaviorTreeAction {
  void FUN_1410c96b0(BehaviorNode *);
};
void FUN_1410d96a0(CombatBehaviorTreeAction *tree) {
  EquipContextNode *context = new EquipContextNode;
  SpawnParallelNode *parallel = new SpawnParallelNode;
  ResourceNode *resource = new ResourceNode;
  RepeatNode *repeat = new RepeatNode;
  NodeBuilder linkBuilder, contextBuilder, parallelBuilder, resourceBuilder,
      repeatBuilder;
  NodeBuilder *link = linkBuilder.FUN_1410c95a0(
      "Equipment Slot Action Link", FUN_1410c95f0("ActionEquipmentSelector"));
  NodeBuilder *slot =
      contextBuilder.FUN_1410c95a0("Equipment Slot Context", context)
          ->FUN_1410c94c0(link);
  NodeBuilder *spawn =
      parallelBuilder.FUN_1410c95a0("Use Equipment Parallel", parallel)
          ->FUN_1410c94c0(slot);
  NodeBuilder *acquire =
      resourceBuilder.FUN_1410c95a0("Acquire Action Resource", resource)
          ->FUN_1410c94c0(spawn);
  tree->FUN_1410c96b0(repeatBuilder.FUN_1410c95a0("Action Repeat", repeat)
                          ->FUN_1410c94c0(acquire)
                          ->FUN_1410c94f0());
  repeatBuilder.clear();
  resourceBuilder.clear();
  parallelBuilder.clear();
  contextBuilder.clear();
  linkBuilder.clear();
}
}   // namespace f4m_1410d96a0

// @f4 0x1410d99e0
namespace f4m_1410d99e0 {
struct RefObject {
    virtual void Destroy(int flags);
    volatile long refCount;
};

struct Node {
    char pad[0x1a];
    unsigned char kind;
};

struct Handle {
    Node* node;
    RefObject* ref;
};

struct CleanupFlags {
    volatile int value;
};

void FUN_1402f7b50(Handle* out, int node, int ref);
void FUN_1402f7bf0(Handle* out, const Handle* source);
int FUN_14034ce10(Node* node, RefObject* ref);

static inline void Release(RefObject* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->Destroy(1);
}

int FUN_1410d99e0(char* owner)
{
    Handle result;
    Handle empty;
    Handle copy;
    Handle found;
    Handle current;
    CleanupFlags cleanup;
    const Handle* source = (const Handle*)(owner + 0x10);
    cleanup.value = 0;
    FUN_1402f7bf0(&current, source);
    const Handle* chosen;
    unsigned int live;
    if (current.node->kind == 43) {
        live = 3;
        FUN_1402f7bf0(&found, source);
        FUN_1402f7bf0(&copy, &found);
        chosen = &copy;
    } else {
        live = 4;
        FUN_1402f7b50(&empty, 0, 0);
        chosen = &empty;
    }
    FUN_1402f7bf0(&result, chosen);
    if (live & 4) {
        live &= ~4u;
        Release(empty.ref);
    }
    if (live & 2) {
        live &= ~2u;
        Release(copy.ref);
    }
    if (live & 1)
        Release(found.ref);
    Release(current.ref);
    int status = result.node ? FUN_14034ce10(result.node, result.ref) : 7;
    Release(result.ref);
    return status;
}
}   // namespace f4m_1410d99e0
