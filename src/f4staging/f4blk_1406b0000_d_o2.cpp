// src/f4staging/f4blk_1406b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1406bd000
namespace f4m_1406bd000 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140714250(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1406bd000(void* apArg1, int apArg2)
{
    FUN_140714250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1406bd000

// @f4 0x1406bd060
namespace f4m_1406bd060 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cef648;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1406bd060(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cef648;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406bd060

// @f4 0x1406bd0b0
namespace f4m_1406bd0b0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1406bd0b0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1406bd0b0

// @f4 0x1406bd110
namespace f4m_1406bd110 {
// src: RTTI (BGSProcedureTreeBranch, virtual slot 18) and a reasoned name: appends a child item to the branch's
// child array (+0x10).

class IProcedureTreeItem;

struct ChildArray1406bd110 : BSTArrayHeapAllocator, BSTArrayBase
{
    void push_back(IProcedureTreeItem* item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(IProcedureTreeItem*));
        if (index != 0xffffffff)
            ::new ((void*)&((IProcedureTreeItem**)data)[index]) IProcedureTreeItem*(item);
    }
};

// src: RTTI (BGSProcedureTreeBranch)
class BGSProcedureTreeBranch
{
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void AddChild(IProcedureTreeItem* child);

    void* unk08;                    // 08
    ChildArray1406bd110 children;   // 10
};

void BGSProcedureTreeBranch::AddChild(IProcedureTreeItem* child)
{
    children.push_back(child);
}
}   // namespace f4m_1406bd110

// @f4 0x1406bd170
namespace f4m_1406bd170 {
struct IProcedureTreeItem;  // IProcedureTreeItem

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IProcedureTreeItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(IProcedureTreeItem*));
}
}   // namespace f4m_1406bd170

// @f4 0x1406bd1e0
namespace f4m_1406bd1e0 {
class BGSProcedureTreeBranch;

bool FUN_1406bd1e0(const BGSProcedureTreeBranch*)
{
    return false;
}
}   // namespace f4m_1406bd1e0

// @f4 0x1406bd1f0
namespace f4m_1406bd1f0 {
class BGSProcedureTreeSimultaneous;

bool FUN_1406bd1f0(const BGSProcedureTreeSimultaneous*)
{
    return true;
}
}   // namespace f4m_1406bd1f0

// @f4 0x1406bd200
namespace f4m_1406bd200 {
// src: RTTI .?AVBGSProcedureDoneExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDoneExecState {
public:
    virtual void FUN_1406bd200();  // vtable slot 1
    virtual void FUN_1406bf780();  // vtable slot 2
};

// Does nothing in this class.
void BGSProcedureDoneExecState::FUN_1406bd200()
{
}
}   // namespace f4m_1406bd200

// @f4 0x1406bd210
namespace f4m_1406bd210 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
};

struct Holder {
  void *unk00;
  VirtualObject *object;
};

void FUN_1406bd210(Holder *holder) {
  VirtualObject *object = holder->object;
  if (object) {
    object->Unknown08();
  }
}
}   // namespace f4m_1406bd210

// @f4 0x1406bd230
namespace f4m_1406bd230 {
class Object
{
public:
    virtual void unknown000();
    virtual void unknown008(void* handler);
};

struct Item
{
    uint8_t unknown000[8];
    Object* object;
};

struct Collection
{
    uint8_t unknown000[8];
    Item* data;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_1406bd230(Collection* collection, void* handler)
{
    uint32_t count = collection->count;
    Item* end = 0;
    Item* begin = 0;
    if (count != 0)
    {
        begin = collection->data;
        end = begin + count;
    }
    for (Item* item = begin; item != end; ++item)
        item->object->unknown008(handler);
}
}   // namespace f4m_1406bd230

// @f4 0x1406bd290
namespace f4m_1406bd290 {
struct IProcedureTreeItem;  // IProcedureTreeItem

// BSTArray<IProcedureTreeItem*, BSTArrayHeapAllocator>
struct IProcedureTreeItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IProcedureTreeItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406bd290

// @f4 0x1406bd2c0
namespace f4m_1406bd2c0 {
struct BGSProcedureTreeSimultaneousExecState_ChildInfo;  // BGSProcedureTreeSimultaneousExecState::ChildInfo

// BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>
struct BGSProcedureTreeSimultaneousExecState_ChildInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureTreeSimultaneousExecState_ChildInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1406bd2c0

// @f4 0x1406bd2f0
namespace f4m_1406bd2f0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1406bd2f0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1406bd2f0

// @f4 0x1406bd340
namespace f4m_1406bd340 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1406bd340(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_1406bd340

// @f4 0x1406bd390
namespace f4m_1406bd390 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14060ee40 {
    void* data;
};

struct Target_14060ee40 {
    BSFixedString_14060ee40 str;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1406bd390(Target_14060ee40* self, uint64_t a2, const void* a3, const uint64_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(&self->str, a3);
    uint64_t v = *a4;
    self->unk10 = a2;
    self->unk08 = v;
}
}   // namespace f4m_1406bd390

// @f4 0x1406bd3e0
namespace f4m_1406bd3e0 {
class MemoryManager;
class BGSAIWorldLocationInteriorCell;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationInteriorCell* FUN_1400072a0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationInteriorCell* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationInteriorCell* BSTDerivedCreator<BGSAIWorldLocationInteriorCell, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1400072a0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd3e0

// @f4 0x1406bd430
namespace f4m_1406bd430 {
class MemoryManager;
class BGSAIWorldLocationPointRadius;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationPointRadius* FUN_140007d40(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationPointRadius* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationPointRadius* BSTDerivedCreator<BGSAIWorldLocationPointRadius, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x38;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140007d40(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd430

// @f4 0x1406bd480
namespace f4m_1406bd480 {
class MemoryManager;
class BGSAIWorldLocationPrimitive;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationPrimitive* FUN_1400089f0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationPrimitive* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationPrimitive* BSTDerivedCreator<BGSAIWorldLocationPrimitive, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x80;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1400089f0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd480

// @f4 0x1406bd4d0
namespace f4m_1406bd4d0 {
class MemoryManager;
class BGSAIWorldLocationRefRadius;
class IAIWorldLocation;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSAIWorldLocationRefRadius* FUN_14000b280(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSAIWorldLocationRefRadius* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSAIWorldLocationRefRadius* BSTDerivedCreator<BGSAIWorldLocationRefRadius, IAIWorldLocation>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14000b280(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd4d0

// @f4 0x1406bd520
namespace f4m_1406bd520 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_1406c24f0(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1406bd520()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 72, 0, 0);
    if (result != 0) {
        FUN_1406c24f0(result);
    }
}
}   // namespace f4m_1406bd520

// @f4 0x1406bd570
namespace f4m_1406bd570 {
class MemoryManager;
class BGSProcedureActivateExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureActivateExecState* FUN_1406c3cc0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureActivateExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureActivateExecState* BSTDerivedCreator<BGSProcedureActivateExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x68;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406c3cc0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd570

// @f4 0x1406bd5c0
namespace f4m_1406bd5c0 {
class MemoryManager;
class BGSProcedureDialogueActivateExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureDialogueActivateExecState* FUN_1406c9b00(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureDialogueActivateExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureDialogueActivateExecState* BSTDerivedCreator<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x40;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406c9b00(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd5c0

// @f4 0x1406bd690
namespace f4m_1406bd690 {
class MemoryManager {
public:
  void *Allocate(size_t bytes, uint32_t alignment, bool zero);
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *manager, uint32_t *state);
class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};
class BGSProcedureDoneExecState : public IProcedureTreeExecState {
public:
  BGSProcedureDoneExecState() {}
  virtual ~BGSProcedureDoneExecState();
};
// src: RTTI for the derived procedure-state creator, reasoned allocation and
// construction.
IProcedureTreeExecState *CreateProcedureDoneExecState(void *creator) {
  (void)creator;
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  void *memory =
      DAT_1438cc980.Allocate(sizeof(BGSProcedureDoneExecState), 0, false);
  return new (memory) BGSProcedureDoneExecState();
}
}   // namespace f4m_1406bd690

// @f4 0x1406bd6e0
namespace f4m_1406bd6e0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class TESBoundObject;
template<class T, class Base> class BGSTypedItem : public Base {};

class BGSProcedureEatExecState : public BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState> {
public:
    BGSProcedureEatExecState() : pTargetFoodObject(0), uiTargetFoodType(0), bAteRealFood(false), bCreateFakeFood(true) {}
    virtual ~BGSProcedureEatExecState();
private:
    TESBoundObject* pTargetFoodObject;
    unsigned uiTargetFoodType;
    bool bAteRealFood;
    bool bCreateFakeFood;
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x1406bd6e0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureEatExecState, IProcedureTreeExecState>::Create() const;
}   // namespace f4m_1406bd6e0

// @f4 0x1406bd750
namespace f4m_1406bd750 {
class MemoryManager;
class BGSProcedureEscortExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureEscortExecState* FUN_1406d0110(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureEscortExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureEscortExecState* BSTDerivedCreator<BGSProcedureEscortExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x80;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406d0110(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd750

// @f4 0x1406bd7a0
namespace f4m_1406bd7a0 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void  FUN_141b0f450(MemoryManager* manager, uint32_t* state) throw();
void* FUN_141b0efd0(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
void  FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() throw() {}
    virtual ~IProcedureTreeExecState();
};

// src: RTTI
class BGSProcedureFindExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureFindExecState() throw() : unk08(NULL), unk10(0), unk14(true) {}
    virtual ~BGSProcedureFindExecState();

    void*    unk08; // 0x08
    uint32_t unk10; // 0x10
    bool     unk14; // 0x14
};

// src: RTTI (BSTDerivedCreator<BGSProcedureFindExecState, IProcedureTreeExecState>)
struct FindExecStateCreator_1406bd7a0
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create(); // slot 1
};

// Virtual slot 1: creates a new find state.
IProcedureTreeExecState* FindExecStateCreator_1406bd7a0::Create()
{
    void* memory = FUN_141b0efd0(&MemoryManager::GetSingleton(), sizeof(BGSProcedureFindExecState), 0, false);
    return new (memory) BGSProcedureFindExecState();
}
}   // namespace f4m_1406bd7a0

// @f4 0x1406bd810
namespace f4m_1406bd810 {
class MemoryManager;
class BGSProcedureFleeExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFleeExecState* FUN_1406d4580(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFleeExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFleeExecState* BSTDerivedCreator<BGSProcedureFleeExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x68;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406d4580(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd810

// @f4 0x1406bd860
namespace f4m_1406bd860 {
class MemoryManager;
class BGSProcedureFlightGrabExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFlightGrabExecState* FUN_1406d9550(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFlightGrabExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFlightGrabExecState* BSTDerivedCreator<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406d9550(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd860

// @f4 0x1406bd8b0
namespace f4m_1406bd8b0 {
class MemoryManager;
class BGSProcedureFollowExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureFollowExecState* FUN_1406db130(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureFollowExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureFollowExecState* BSTDerivedCreator<BGSProcedureFollowExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x70;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406db130(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd8b0

// @f4 0x1406bd900
namespace f4m_1406bd900 {
class MemoryManager;
class BGSProcedureGuardExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureGuardExecState* FUN_1406e2420(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureGuardExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureGuardExecState* BSTDerivedCreator<BGSProcedureGuardExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406e2420(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd900

// @f4 0x1406bd950
namespace f4m_1406bd950 {
class MemoryManager;
class BGSProcedureHeadtrackExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureHeadtrackExecState* FUN_14000f9a0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHeadtrackExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureHeadtrackExecState* BSTDerivedCreator<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x10;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14000f9a0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bd950

// @f4 0x1406bd9a0
namespace f4m_1406bd9a0 {
// MemoryManager::Instance's scratch allocator state and the new state's vftable.
extern const unsigned char DAT_142cf0338[]; // BGSProcedureHoldPositionExecState vftable  // src: RTTI
extern unsigned char DAT_1438cc980[];       // MemoryManager::Instance cbuffer
extern unsigned DAT_1438cce00;              // MemoryManager::Instance uiinitFence

void FUN_141b0f450(__int64 cbuffer, __int64 fence);
__int64 FUN_141b0efd0(__int64 cbuffer, int size, int alignment, int zeroInit);

struct BGSProcedureHoldPositionExecState // src: PDB 1.10.155
{
    const void* vftable;
    void* field_8;
    void* field_10;
    void* field_18;

    static void* operator new(size_t size);
    BGSProcedureHoldPositionExecState();
};

void* BGSProcedureHoldPositionExecState::operator new(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
    return (void*)FUN_141b0efd0((__int64)DAT_1438cc980, (int)size, 0, 0);
}

BGSProcedureHoldPositionExecState::BGSProcedureHoldPositionExecState()
    : vftable(DAT_142cf0338), field_8(nullptr), field_10(nullptr), field_18(nullptr) {}

// BSTDerivedCreator<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>::Create  // src: PDB 1.10.155
__int64 FUN_1406bd9a0(__int64 creator)
{
    return (__int64) new BGSProcedureHoldPositionExecState();
}
}   // namespace f4m_1406bd9a0

// @f4 0x1406bda10
namespace f4m_1406bda10 {
class MemoryManager;
class BGSProcedureHoverExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureHoverExecState* FUN_1406e5f60(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHoverExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureHoverExecState* BSTDerivedCreator<BGSProcedureHoverExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406e5f60(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bda10

// @f4 0x1406bda60
namespace f4m_1406bda60 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// What the keep-an-eye-on procedure keeps while it runs.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureKeepAnEyeOnExecState : public IProcedureTreeExecState {
public:
    BGSProcedureKeepAnEyeOnExecState() : target(0), location(0)
    {
    }
    ~BGSProcedureKeepAnEyeOnExecState();

    void* target;
    void* location;
};

// Allocates and constructs a new BGSProcedureKeepAnEyeOnExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x18, 0, false);  // sizeof(BGSProcedureKeepAnEyeOnExecState)
    return memory ? new (memory) BGSProcedureKeepAnEyeOnExecState : 0;
}
}   // namespace f4m_1406bda60

// @f4 0x1406bdac0
namespace f4m_1406bdac0 {
struct MemoryManager;

struct LockUnlockExecState
{
    const void* vtable;
    void* currentRequest;
    uint16_t phase;
    bool active;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
LockUnlockExecState* FUN_1406e8960(void* memory);

LockUnlockExecState* FUN_1406bdac0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(LockUnlockExecState), 0, false);
    return memory ? FUN_1406e8960(memory) : nullptr;
}
}   // namespace f4m_1406bdac0

// @f4 0x1406bdb10
namespace f4m_1406bdb10 {
class MemoryManager;
class BGSProcedureOrbitExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureOrbitExecState* FUN_1406eaf80(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureOrbitExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureOrbitExecState* BSTDerivedCreator<BGSProcedureOrbitExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x20;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406eaf80(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdb10

// @f4 0x1406bdb60
namespace f4m_1406bdb60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_1406f0150(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1406bdb60()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 128, 0, 0);
    if (result != 0) {
        FUN_1406f0150(result);
    }
}
}   // namespace f4m_1406bdb60

// @f4 0x1406bdbb0
namespace f4m_1406bdbb0 {
class MemoryManager;
class BGSProcedurePlayIdleExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedurePlayIdleExecState* FUN_140013170(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedurePlayIdleExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedurePlayIdleExecState* BSTDerivedCreator<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x28;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140013170(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdbb0

// @f4 0x1406bdc00
namespace f4m_1406bdc00 {
// Creates a VBGSProcedureRangeExecState through its BSTDerivedCreator virtual slot 1.
// src: RTTI (?$BSTDerivedCreator@VBGSProcedureRangeExecState@@VIProcedureTreeExecState, slot 1 Create)

extern "C" int32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_141b0f450(void* manager, void* state);
extern "C" void* FUN_141b0efd0(void* manager, size_t bytes, uint32_t a3, uint32_t a4);
extern "C" void* FUN_140017bb0(void* object);

void* CreateVBGSProcedureRangeExecState()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* object = FUN_141b0efd0(&DAT_1438cc980, 0x100, 0, 0);
    if (object)
        return FUN_140017bb0(object);
    return nullptr;
}
}   // namespace f4m_1406bdc00

// @f4 0x1406bdc50
namespace f4m_1406bdc50 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

class IProcedureTreeExecState;
class BGSProcedureSandboxExecState;

IProcedureTreeExecState* FUN_1406f41e0(void* memory);

// BSTDerivedCreator<BGSProcedureSandboxExecState, IProcedureTreeExecState>.
class SandboxExecStateCreator
{
public:
    IProcedureTreeExecState* FUN_1406bdc50();
};

// Creates a new sandbox exec state on the game heap.
IProcedureTreeExecState* SandboxExecStateCreator::FUN_1406bdc50()
{
    void* memory = GameHeapAllocate(0xf0);
    return memory ? FUN_1406f41e0(memory) : 0;
}
}   // namespace f4m_1406bdc50

// @f4 0x1406bdca0
namespace f4m_1406bdca0 {
class BGSProcedureSayExecState {
public:
    BGSProcedureSayExecState() : unk08(false) {}
    virtual ~BGSProcedureSayExecState() {}
    bool unk08;
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* mm, int* guard);

void* FUN_1406bdca0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = DAT_1438cc980.Allocate(0x10, 0, false);
    if (mem != nullptr) {
        return new (mem) BGSProcedureSayExecState();
    }
    return nullptr;
}
}   // namespace f4m_1406bdca0

// @f4 0x1406bdd00
namespace f4m_1406bdd00 {
class MemoryManager;
class BGSProcedureSitSleepExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureSitSleepExecState* FUN_1406ffda0(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureSitSleepExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureSitSleepExecState* BSTDerivedCreator<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x28;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406ffda0(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdd00

// @f4 0x1406bdd50
namespace f4m_1406bdd50 {
class MemoryManager;
class BGSProcedureStayAwayExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureStayAwayExecState* FUN_140027a80(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureStayAwayExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureStayAwayExecState* BSTDerivedCreator<BGSProcedureStayAwayExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x40;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140027a80(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdd50

// @f4 0x1406bdda0
namespace f4m_1406bdda0 {
class MemoryManager;
class BGSProcedureTravelExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureTravelExecState* FUN_140702640(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureTravelExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureTravelExecState* BSTDerivedCreator<BGSProcedureTravelExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140702640(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bdda0

// @f4 0x1406bddf0
namespace f4m_1406bddf0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// src: RTTI (class key)
class IProcedureTreeItem;

// src: RTTI (class key)
class BGSProcedureTreeProcedure {
public:
    // BGSProcedureTreeProcedure::BGSProcedureTreeProcedure  // src: reasoned (the constructor: it returns the object)
    IProcedureTreeItem* FUN_140705a10();
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// Allocates and constructs a new BGSProcedureTreeProcedure.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeItem* BSTDerivedCreator<BGSProcedureTreeProcedure, IProcedureTreeItem>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x18, 0, false);  // sizeof(BGSProcedureTreeProcedure)
    if (memory) {
        return static_cast<BGSProcedureTreeProcedure*>(memory)->FUN_140705a10();
    }
    return 0;
}
}   // namespace f4m_1406bddf0

// @f4 0x1406bde40
namespace f4m_1406bde40 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// src: RTTI (class key)
class IProcedureTreeItem;

// src: RTTI (class key)
class BGSProcedureTreeRandom {
public:
    // BGSProcedureTreeRandom::BGSProcedureTreeRandom  // src: reasoned (the constructor: it returns the object)
    IProcedureTreeItem* FUN_1406b86c0();
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// Allocates and constructs a new BGSProcedureTreeRandom.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeItem* BSTDerivedCreator<BGSProcedureTreeRandom, IProcedureTreeItem>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x38, 0, false);  // sizeof(BGSProcedureTreeRandom)
    if (memory) {
        return static_cast<BGSProcedureTreeRandom*>(memory)->FUN_1406b86c0();
    }
    return 0;
}
}   // namespace f4m_1406bde40

// @f4 0x1406bde90
namespace f4m_1406bde90 {
class MemoryManager;
class BGSProcedureTreeRandomExecState;
class IProcedureTreeExecState;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProcedureTreeRandomExecState* FUN_1406b8720(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureTreeRandomExecState* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSProcedureTreeRandomExecState* BSTDerivedCreator<BGSProcedureTreeRandomExecState, IProcedureTreeExecState>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x30;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1406b8720(storage);
    }
    return nullptr;
}
}   // namespace f4m_1406bde90

// @f4 0x1406bdee0
namespace f4m_1406bdee0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_1406b87a0(void*);
void* FUN_141b0efd0(void*, int, int, int);
void FUN_141b0f450(void*, void*);

void FUN_1406bdee0()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0efd0(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        FUN_1406b87a0(result);
    }
}
}   // namespace f4m_1406bdee0

// @f4 0x1406bdf30
namespace f4m_1406bdf30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The interface the creator returns.  src: modding community (Buffout 4 PDB, name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

// Runs the procedures of a sequence one after another.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureTreeSequenceExecState : public IProcedureTreeExecState {
public:
    BGSProcedureTreeSequenceExecState() : current(0), index(0)
    {
    }
    ~BGSProcedureTreeSequenceExecState();

    void* current;
    uint32_t index;
};

// Allocates and constructs a new BGSProcedureTreeSequenceExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureTreeSequenceExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x18, 0, false);  // sizeof(BGSProcedureTreeSequenceExecState)
    return memory ? new (memory) BGSProcedureTreeSequenceExecState : 0;
}
}   // namespace f4m_1406bdf30

// @f4 0x1406bdf90
namespace f4m_1406bdf90 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

extern "C" {
    void* FUN_141b0f450(void* aManager, int* aState);
    void* FUN_141b0efd0(void* aManager, uint32_t aSize, uint32_t aAlign, bool aZero);
    void* FUN_1406b8820(void* aObject);
}

// BSTDerivedCreator<VBGSProcedureTreeSimultaneous, IProcedureTreeItem>::Create (virtual slot 1).
// src: RTTI owner class; sibling ?Create@@... BSTDerivedCreator symbols in the shared symbol map.
void* Create() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* object = FUN_141b0efd0(DAT_1438cc980, 0x40, 0, false);
    if (object) {
        return FUN_1406b8820(object);
    }
    return nullptr;
}
}   // namespace f4m_1406bdf90
