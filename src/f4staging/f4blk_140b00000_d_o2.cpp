// src/f4staging/f4blk_140b00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140b0d000
namespace f4m_140b0d000 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b0d000(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0d000

// @f4 0x140b0d080
namespace f4m_140b0d080 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b0d080(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0d080

// @f4 0x140b0d100
namespace f4m_140b0d100 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b0d100(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b0d100

// @f4 0x140b0d190
namespace f4m_140b0d190 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b0d190(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b0d190

// @f4 0x140b0d1b0
namespace f4m_140b0d1b0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b0d1b0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b0d1b0

// @f4 0x140b0d200
namespace f4m_140b0d200 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b0d200(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b0d200

// @f4 0x140b0d250
namespace f4m_140b0d250 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b0d250(ManagedObject* const& object)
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
}   // namespace f4m_140b0d250

// @f4 0x140b0d2b0
namespace f4m_140b0d2b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b0d2b0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b0d2b0

// @f4 0x140b0d300
namespace f4m_140b0d300 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b0d300(ManagedObject* const& object)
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
}   // namespace f4m_140b0d300

// @f4 0x140b0d360
namespace f4m_140b0d360 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_140b0d360(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140b0d360

// @f4 0x140b0d380
namespace f4m_140b0d380 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void FUN_1400ee6d0(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b0d380(EventSink* sink)
{
    FUN_1400ee6d0(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140b0d380

// @f4 0x140b0d3b0
namespace f4m_140b0d3b0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_140b0d3b0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140b0d3b0

// @f4 0x140b0d3d0
namespace f4m_140b0d3d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void FUN_140109b50(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b0d3d0(EventSink* sink)
{
    FUN_140109b50(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140b0d3d0

// @f4 0x140b0d440
namespace f4m_140b0d440 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140b0d440(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b0d440

// @f4 0x140b0d480
namespace f4m_140b0d480 {
void FUN_1400115b0(void* apArg1);

int FUN_140b0d480(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140b0d480

// @f4 0x140b0d4a0
namespace f4m_140b0d4a0 {
char* FUN_1401a3740(char*);
extern char* DAT_1458d4980;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140b0d4a0()
{
    char* value1 = DAT_1458d4980;
    char* result2 = FUN_1401a3740(value1);
    bool value3 = result2 == 0;
    return value3;
}
}   // namespace f4m_140b0d4a0

// @f4 0x140b0d4d0
namespace f4m_140b0d4d0 {
extern void* DAT_1458d4980;

void* FUN_1401a3740(void* singleton, void* object);

bool FUN_140b0d4d0(void* object)
{
    return FUN_1401a3740(DAT_1458d4980, object) == nullptr;
}
}   // namespace f4m_140b0d4d0

// @f4 0x140b0d530
namespace f4m_140b0d530 {
extern "C" void* DAT_1458d4980;
extern "C" void* FUN_1401a3740(void* self);
extern "C" void FUN_140af01b0(void* self, void* a, uint32_t b, uint32_t c);

extern "C" void FUN_140b0d530(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* rbx = *reinterpret_cast<uint8_t**>(p + 0x10);
    uint8_t* rdi = *reinterpret_cast<uint8_t**>(p + 0x8);
    void* obj = FUN_1401a3740(DAT_1458d4980);
    uint32_t r9 = *rbx;
    uint32_t r8 = *rdi;
    void* rdx = *reinterpret_cast<void**>(p);
    FUN_140af01b0(obj, rdx, r8, r9);
}
}   // namespace f4m_140b0d530

// @f4 0x140b0d5a0
namespace f4m_140b0d5a0 {
// Lambda comparing an inventory item with its successor (src: PDB 1.10.155).

// src: PDB 1.10.155 - BGSInventoryItem::Stack
struct InventoryStack
{
    virtual bool dtr_Stack(const void** auiStackID, unsigned int a3) = 0; // src: PDB 1.10.155
};

// Two consecutive BGSInventoryItem records: item[0] then item[1].
struct InventoryItemPair
{
    const void* pObject;        // +0x00 item[0].pObject
    InventoryStack* pStack;     // +0x08 item[0].spStackData.pPtr
    const void* pNextObject;    // +0x10 item[1].pObject
    InventoryStack* pNextStack; // +0x18 item[1].spStackData.pPtr
};

extern "C" bool FUN_140af01b0(const void* aStackID, const void* aItems, bool aStackHasVtable,
                              bool aNextHasVtable);

bool FUN_140b0d5a0(InventoryItemPair* arItem, const void** auiStackID, unsigned int a3)
{
    if (FUN_140af01b0(*auiStackID, arItem->pObject, *(const bool*)arItem->pStack,
                      *(const bool*)arItem->pNextObject))
    {
        if (arItem->pNextStack->dtr_Stack(auiStackID, a3))
            return true;
    }
    return false;
}
}   // namespace f4m_140b0d5a0

// @f4 0x140b0d730
namespace f4m_140b0d730 {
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
int FUN_140b0d730(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b0d730

// @f4 0x140b0d790
namespace f4m_140b0d790 {
struct Registry_140b0d790;
struct Target_140b0d790;

// A pair handed to the target: a kind (1) and a running count.
struct CountEntry_140b0d790
{
	int m_kind;   // 00
	int m_count;  // 04

	CountEntry_140b0d790(int a_kind, int a_count) : m_kind(a_kind), m_count(a_count) {}
};

extern Registry_140b0d790* DAT_1458d4980;
void* FUN_1401a3740(Registry_140b0d790* a_registry, void* a_item);
void FUN_140aa25e0(Target_140b0d790* a_target, const CountEntry_140b0d790& a_entry);

// A visitor over items: a running count and the target that receives an entry for each item not yet registered.
struct CountingVisitor_140b0d790
{
	void* m_unk00;                // 00
	int* m_count;                 // 08
	Target_140b0d790* m_target;   // 10

	int FUN_140b0d790(void* a_item, bool* a_notRegistered);
};

// Looks a_item up in the registry DAT_1458d4980 and reports whether it is missing; a missing item hands the target an
// entry of kind 1 with the current count, a registered one bumps the count. Always returns 1 (go on).
int CountingVisitor_140b0d790::FUN_140b0d790(void* a_item, bool* a_notRegistered)
{
	*a_notRegistered = FUN_1401a3740(DAT_1458d4980, a_item) == 0;
	int*& count = m_count;
	if (*a_notRegistered) {
		FUN_140aa25e0(m_target, CountEntry_140b0d790(1, *count));
	} else {
		++*count;
	}
	return 1;
}
}   // namespace f4m_140b0d790

// @f4 0x140b0d820
namespace f4m_140b0d820 {
// src: PC_PDB_2019 0x140b0d820

struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t count;
};

struct SubContext {
    void* array;
    bool* flag1;
    bool* flag2;
};

struct CaptureContext {
    SubContext* sub;
    uint32_t* counter;
    void* eventSource;

    uint32_t operator()(const uint32_t& iter, bool& abRemove) const;
};

extern void* DAT_1458d4980;

void* FUN_1401a3740(void* inventory, const uint32_t& iter);
bool FUN_140af01b0(void* boundObject, void* array, bool flag1, bool flag2);
void FUN_140aa25e0(void* eventSource, const InvInterfaceStateChangeEvent& event);

uint32_t CaptureContext::operator()(const uint32_t& iter, bool& abRemove) const
{
    if (abRemove = FUN_140af01b0(FUN_1401a3740(DAT_1458d4980, iter), sub->array, *sub->flag1, *sub->flag2)) {
        InvInterfaceStateChangeEvent newRemoveEvent;
        newRemoveEvent.count = *counter;
        newRemoveEvent.type = 1;
        FUN_140aa25e0(eventSource, newRemoveEvent);
    } else {
        ++(*counter);
    }
    return 1;
}
}   // namespace f4m_140b0d820

// @f4 0x140b0dff0
namespace f4m_140b0dff0 {
class ExtraDataList {
public:
  bool CompareListForUI(const ExtraDataList &) const;
};
class TESBoundObject;
struct Stack {
  ExtraDataList *GetExtra() const { return extra; }
  char stackState[0x18];
  ExtraDataList *extra;
};
struct InventoryItem {
  TESBoundObject *object;
};
struct StackFilter {
  virtual bool Accept(InventoryItem &, unsigned);
};
extern bool FUN_140af01b0(const TESBoundObject *, void *, bool, bool);
struct UpdateFilter {
  void *items;
  bool *updateWeapons, *updateArmor;
  StackFilter *filter;
  bool accept(InventoryItem &item, unsigned index) const {
    const TESBoundObject *object = item.object;
    return FUN_140af01b0(object, items, *updateWeapons, *updateArmor) &&
           filter->Accept(item, index);
  }
};
extern char DAT_142c4b9d0[], DAT_142c496c8[], DAT_142c49db8[];
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11be0(void *);
struct AllocFunctor {
  const void *vtable;
  void *allocator;
};
struct StackIndices {
  unsigned capacity : 31, local : 1;
  union {
    unsigned short buffer[4];
    unsigned short *heap;
  };
  BSTArrayBase base;
  StackIndices() : capacity(0), local(1) { FUN_141b10d00(&base); }
  void push(const unsigned short &value) {
    AllocFunctor grow = {DAT_142c4b9d0, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity, 2);
    grow.vtable = DAT_142c496c8;
    if (index != ~0u)
      new ((local ? buffer : heap) + index) unsigned short(value);
  }
};
extern void FUN_140a9a000(StackIndices *, const StackIndices *);
struct EntryInfo {
  Stack *stack;
  StackIndices indices;
};
struct EntryList {
  void *scrapHeap;
  EntryInfo *data;
  unsigned capacity;
  unsigned allocatorState;
  BSTArrayBase base;
  void append(const EntryInfo &newEntryInfo) {
    AllocFunctor grow = {DAT_142c49db8, this};
    unsigned index = base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(grow), capacity,
        sizeof(EntryInfo));
    grow.vtable = DAT_142c496c8;
    if (index != ~0u) {
      EntryInfo *dest = data + index;
      if (dest) {
        dest->stack = newEntryInfo.stack;
        FUN_140a9a000(&dest->indices, &newEntryInfo.indices);
      }
    }
  }
};
enum VisitControl { Continue = 1 };
struct CollectInventoryStacks {
  EntryList &entries;
  unsigned short &stackIndex;
  UpdateFilter &update;
  InventoryItem &item;
  VisitControl operator()(Stack &arStack) const;
};
// src: PC_PDB_2019 0x140b0dff0
VisitControl CollectInventoryStacks::operator()(Stack &arStack) const {
  bool found = false;
  EntryInfo *entry = !entries.base.size ? 0 : entries.data;
  EntryInfo *end = !entries.base.size ? 0 : entries.data + entries.base.size;
  for (; entry != end; ++entry) {
    if (!arStack.GetExtra()->CompareListForUI(*entry->stack->GetExtra())) {
      entry->indices.push(stackIndex);
      found = true;
    }
  }
  if (!found && update.accept(item, stackIndex)) {
    EntryInfo newEntryInfo;

    newEntryInfo.stack = &arStack;
    newEntryInfo.indices.push(stackIndex);
    entries.append(newEntryInfo);
    if (newEntryInfo.indices.local || newEntryInfo.indices.heap) {
      FUN_141b11be0(&newEntryInfo.indices);
      newEntryInfo.indices.base.size = 0;
    }
    FUN_141b10fc0(&newEntryInfo.indices.base);
  }
  ++stackIndex;
  return Continue;
}
}   // namespace f4m_140b0dff0
