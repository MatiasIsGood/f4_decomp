// src/f4staging/f4blk_140b00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <memory>

// @f4 0x140b0f080
namespace f4m_140b0f080 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140b0d8d0(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140b0d8d0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b0f080(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b0f080

// @f4 0x140b0f110
namespace f4m_140b0f110 {
extern "C" void FUN_140b0ec10(void* self, void* param);
extern "C" void* FUN_1404011f0(void* self);
extern "C" void* FUN_1401a5f80();
extern "C" void FUN_140b0eff0(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140b0f110(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        FUN_140b0ec10(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = FUN_1404011f0(self);
    if (obj != nullptr) {
        void* v = FUN_1401a5f80();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        FUN_140b0eff0(obj, local);
    }
}
}   // namespace f4m_140b0f110

// @f4 0x140b0f330
namespace f4m_140b0f330 {
// src: PC_PDB_2019 0x140b0f330 (declaration types; members are read and written at byte offsets)

struct TESForm140b0f330
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (formType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

struct TESBoundObject140b0f330 : TESForm140b0f330
{
};

// BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>
struct ComponentArray140b0f330 : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct TESObjectMISC140b0f330 : TESBoundObject140b0f330
{
    enum { kFormType = 0x23 };

    uint8_t unk1b[0x158 - 0x1b];
    ComponentArray140b0f330* componentData;  // 158
};

// src: symbol registry (0x1400989a0)
class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

// BGSInventoryItem::Stack
struct InventoryStack140b0f330
{
    uint8_t unk00[0x10];
    InventoryStack140b0f330* nextStack;  // 10
    ExtraDataList* extra;                // 18
};

// Lambda: note whether a stack that is not a quest item belongs to a misc item with components.
struct FindScrappableStack140b0f330
{
    TESBoundObject140b0f330*& object;
    bool& found;

    uint32_t operator()(InventoryStack140b0f330* stack) const
    {
        if (!stack->extra->HasQuestObjectAlias()) {
            TESForm140b0f330* form = object;
            TESObjectMISC140b0f330* misc = (form && form->formType == TESObjectMISC140b0f330::kFormType)
                ? form->As<TESObjectMISC140b0f330>() : 0;
            if (misc && misc->componentData && misc->componentData->size != 0) {
                found = true;
            }
        }
        return !found;  // continue while nothing was found
    }
};

// BGSInventoryItem
struct InventoryItem140b0f330
{
    TESBoundObject140b0f330* object;      // 00
    InventoryStack140b0f330* stackData;   // 08

    // ForEachStack: call the functor on each stack until it asks to stop.
    uint32_t FUN_140b0f330(FindScrappableStack140b0f330& functor) const;
};

uint32_t InventoryItem140b0f330::FUN_140b0f330(FindScrappableStack140b0f330& functor) const
{
    uint32_t result = 1;
    for (InventoryStack140b0f330* stack = stackData; result == 1 && stack; stack = stack->nextStack) {
        result = functor(stack);
    }
    return result;
}
}   // namespace f4m_140b0f330

// @f4 0x140b0f3b0
namespace f4m_140b0f3b0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)
class ExtraDataList {
public:
  bool CompareListForUI(const ExtraDataList &) const;
};
class TESBoundObject;
struct Stack {
  ExtraDataList *GetExtra() const { return extra; }
  char stackState[0x10];
  Stack *pNextStack;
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
struct lambda_24ffc3563a4f51455df628a8d59cdda0 {
  EntryList &entries;
  unsigned short &stackIndex;
  UpdateFilter &update;
  InventoryItem &item;
  VisitControl operator()(Stack &arStack) const;
};
inline VisitControl lambda_24ffc3563a4f51455df628a8d59cdda0::operator()(Stack &arStack) const {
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

class BGSInventoryItem {
public:
  template <class T> VisitControl ForEachStack(const T &arFunctor) const;
  TESBoundObject *pObject;
  Stack *pStackData;
};

// src: PC_PDB_2019 0x140b0f3b0
template <class T> VisitControl BGSInventoryItem::ForEachStack(const T &arFunctor) const {
  VisitControl eResult = Continue;
  for (Stack *pStack = pStackData; eResult == Continue && pStack; pStack = pStack->pNextStack)
    eResult = arFunctor(*pStack);
  return eResult;
}
template VisitControl BGSInventoryItem::ForEachStack<lambda_24ffc3563a4f51455df628a8d59cdda0>(const lambda_24ffc3563a4f51455df628a8d59cdda0 &) const;
}   // namespace f4m_140b0f3b0

// @f4 0x140b0f990
namespace f4m_140b0f990 {
struct TESObjectREFR;

// src: PDB 1.10.155
struct InvInterfaceStateChangeEvent {
    uint32_t type;
    uint32_t value;
};

// src: PDB 1.10.155
struct InventoryUserUIInterfaceEntry {
    uint8_t data[0x20];
};

// src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        return size == 0 ? nullptr : (T*)data;
    }

    T* end() const
    {
        return size == 0 ? nullptr : (T*)data + size;
    }
};

extern "C" unsigned __int64 DAT_1458d4980;

extern "C" {
void* FUN_1401a3740(void* self, const void* handle);
void FUN_140aa25e0(void* self, const InvInterfaceStateChangeEvent* event);
void FUN_140af80e0(void* self, uint32_t index, uint32_t count);
}

// src: PDB 1.10.155
struct RemovalFunctor {
    bool operator()(const void* handle) const
    {
        return FUN_1401a3740((void*)DAT_1458d4980, handle) == nullptr;
    }
};

// src: PDB 1.10.155
struct InventoryUserUIInterface {
    uint8_t pad58[0x58];
    void* hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;
    bool bEntriesInvalid;

    void FUN_140b0f990(const RemovalFunctor& arRemovalFunc);
};

// src: PC_PDB_2019 0x140af6d50
void InventoryUserUIInterface::FUN_140b0f990(const RemovalFunctor& arRemovalFunc)
{
    int flag = 0;
    uint32_t removedCount = 0;
    InvInterfaceStateChangeEvent event;
    event.type = 0;
    bool cond;
    const RemovalFunctor* funcPtr = &arRemovalFunc;

    InventoryUserUIInterfaceEntry* current = this->StackedEntriesA.begin();
    for (;;)
    {
        flag |= 1;
        InventoryUserUIInterfaceEntry* end = this->StackedEntriesA.end();
        cond = current != end;
        if ((flag & 1) != 0) {
            flag &= ~1;
        }
        if (!cond) {
            break;
        }

        bool* pCond = &cond;
        *pCond = (*funcPtr)(current);
        if (cond)
        {
            event.type = 1;
            event.value = removedCount;
            FUN_140aa25e0(this, &event);

            uint32_t index = (uint32_t)(((char*)current - (char*)this->StackedEntriesA.data) >> 5);
            FUN_140af80e0(&this->StackedEntriesA, index, 1);
            if (this->StackedEntriesA.size == 0) {
                current = nullptr;
            } else {
                current = (InventoryUserUIInterfaceEntry*)this->StackedEntriesA.data + index;
            }
        }
        else
        {
            ++removedCount;
            ++current;
        }
    }
}
}   // namespace f4m_140b0f990

// @f4 0x140b0fa70
namespace f4m_140b0fa70 {
void FUN_140aed4c0(char*);
void FUN_140b0e6d0(char*, void*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b0fa70(char* p0, void* p1, void* p2)
{
    FUN_140aed4c0(p0);
    FUN_140b0e6d0(p0, p1, p2);
    *reinterpret_cast<uint8_t*>((p0 + 0x78)) = 0x0;
}
}   // namespace f4m_140b0fa70

// @f4 0x140b0fbe0
namespace f4m_140b0fbe0 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140b0fbe0(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fbe0

// @f4 0x140b0fcb0
namespace f4m_140b0fcb0 {
struct HeapManager;
struct UiMovie;
struct UiValue;

struct UiValueOwner
{
    const void* dispatch;
    unsigned char valueStorage[1];

    const UiValue* GetValue() const
    {
        return reinterpret_cast<const UiValue*>(valueStorage);
    }
};

struct BSGFxShaderFXTarget
{
    virtual ~BSGFxShaderFXTarget();
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int32_t* state);
BSGFxShaderFXTarget* FUN_141b0efd0(HeapManager* heap, size_t bytes, uint32_t alignment, bool aligned);
BSGFxShaderFXTarget* FUN_1420f1890(BSGFxShaderFXTarget* storage, const UiValue* value, UiMovie* movie);

void FUN_140b0fcb0(std::unique_ptr<BSGFxShaderFXTarget>& target, const UiValueOwner* owner, UiMovie* movie)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    BSGFxShaderFXTarget* storage = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target = std::unique_ptr<BSGFxShaderFXTarget>(
        storage ? FUN_1420f1890(storage, owner ? owner->GetValue() : 0, movie) : 0);
}
}   // namespace f4m_140b0fcb0

// @f4 0x140b0fd80
namespace f4m_140b0fd80 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140b0fd80(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fd80

// @f4 0x140b0fe50
namespace f4m_140b0fe50 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140b0fe50(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fe50

// @f4 0x140b0ff20
namespace f4m_140b0ff20 {
struct HeapManager;
struct UiMovie;
struct UiValue;

struct UiValueOwner
{
    const void* dispatch;
    unsigned char valueStorage[1];

    const UiValue* GetValue() const
    {
        return reinterpret_cast<const UiValue*>(valueStorage);
    }
};

struct BSGFxShaderFXTarget
{
    virtual ~BSGFxShaderFXTarget();
};

extern HeapManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int32_t* state);
BSGFxShaderFXTarget* FUN_141b0efd0(HeapManager* heap, size_t bytes, uint32_t alignment, bool aligned);
BSGFxShaderFXTarget* FUN_1420f1890(BSGFxShaderFXTarget* storage, const UiValue* value, UiMovie* movie);

void FUN_140b0ff20(std::unique_ptr<BSGFxShaderFXTarget>& target, const UiValueOwner* owner, UiMovie* movie)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    BSGFxShaderFXTarget* storage = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target = std::unique_ptr<BSGFxShaderFXTarget>(
        storage ? FUN_1420f1890(storage, owner ? owner->GetValue() : 0, movie) : 0);
}
}   // namespace f4m_140b0ff20

// @f4 0x140b0fff0
namespace f4m_140b0fff0 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140b0fff0(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b0fff0
