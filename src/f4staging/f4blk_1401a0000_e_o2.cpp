// src/f4staging/f4blk_1401a0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPointerHandle.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1401ae0a0
namespace f4m_1401ae0a0 {
// src: PC_PDB_2019 0x1401ae0a0
// <lambda_7e8b8629708157ec5e17dc220990c67f>::operator()
// Lambda closure of BGSInventoryList::ModTorchTimer.

extern const unsigned char DAT_142c5ccd8[];  // BGSInventoryItem::HasExtraDataFunctor vtable
extern const unsigned char DAT_142c5cd28[];  // ModTimeLeftFunctor vtable
extern unsigned DAT_1438cce04;                // BSUntypedPointerHandle<21,5>::hNull

struct TESBoundObject
{
    unsigned char pad[0x1A];
    unsigned char cFormType;  // src: PDB 1.10.155
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;  // src: PDB 1.10.155
    void* spStackData;        // src: PDB 1.10.155
};

namespace InventoryFunctors
{
    struct __declspec(align(8)) StackDataCompareFunctor
    {
        void* __vftable;
    };

    struct __declspec(align(8)) HasExtraDataFunctor : StackDataCompareFunctor
    {
        unsigned char cExtraType;
    };

    struct __declspec(align(8)) StackDataWriteFunctor
    {
        void* __vftable;
        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };

    struct __declspec(align(8)) SetTimeLeftFunctor : StackDataWriteFunctor
    {
        float fTime;
    };

    struct __declspec(align(8)) ModTimeLeftFunctor : SetTimeLeftFunctor
    {
        float fDelta;
    };
}

// src: PDB 1.10.155 (BGSInventoryList::ModTorchTimer::__l6::<lambda_...>)
struct ModTorchTimerClosure
{
    float* afDelta;
    float* fnewTime;
};

bool FUN_1401a6c20(BGSInventoryItem* apItem, bool abIgnoreEquipped);
void FUN_1401a84b0(BGSInventoryItem* apItem, InventoryFunctors::StackDataCompareFunctor* apComparitor,
                   InventoryFunctors::StackDataWriteFunctor* apWriteControl, bool abDefaultStack,
                   unsigned int* apHandleOut);

__int64 FUN_1401ae0a0(ModTorchTimerClosure* aClosure, BGSInventoryItem* apItem)
{
    if (apItem->pObject == nullptr || apItem->pObject->cFormType != 34 || !FUN_1401a6c20(apItem, false))
        return 1;

    InventoryFunctors::HasExtraDataFunctor comparitor;
    comparitor.cExtraType = 39;
    comparitor.__vftable = (void*)DAT_142c5ccd8;

    InventoryFunctors::ModTimeLeftFunctor writeControl;
    float fDeltaTime = *aClosure->afDelta;
    writeControl.fTime = 0.0f;
    writeControl.fDelta = fDeltaTime;
    writeControl.bShouldSplitStacks = true;
    writeControl.bTransferEquippedToSplitStack = false;
    writeControl.__vftable = (void*)DAT_142c5cd28;

    unsigned int hMatchedOwner;
    hMatchedOwner = DAT_1438cce04;
    FUN_1401a84b0(apItem, &comparitor, &writeControl, false, &hMatchedOwner);

    *aClosure->fnewTime = writeControl.fTime;
    return 0;
}
}   // namespace f4m_1401ae0a0

// @f4 0x1401ae190
namespace f4m_1401ae190 {
class AlchemyItem;
class EnchantmentItem;
class TESBoundObject;
class TESObjectREFR;

// src: reasoned name for the result that controls inventory traversal.
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern const ObjectRefHandle DAT_1438cce04;

// src: RTTI and inventory item stack access.
class BGSInventoryItem
{
public:
    class Stack;

    class StackDataCompareFunctor
    {
    public:
        virtual bool operator()(const Stack& stack) = 0;
        virtual bool AreStacksEqual(const Stack& left, const Stack& right) const = 0;
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}
        virtual void WriteData(TESBoundObject& object, Stack& stack) = 0;

        bool shouldSplitStacks;
        bool transferEquippedToSplitStack;
    };

    bool FUN_1401a84b0(StackDataCompareFunctor& compare, StackDataWriteFunctor& write,
                      bool defaultStack, const ObjectRefHandle& owner);

    TESBoundObject* object;
};

// src: RTTI and the enchantment and poison returned by the visitor.
class ProcessWeaponStrikeMagicFunctor : public BGSInventoryItem::StackDataCompareFunctor,
                                         public BGSInventoryItem::StackDataWriteFunctor
{
public:
    bool operator()(const BGSInventoryItem::Stack& stack) override;
    bool AreStacksEqual(const BGSInventoryItem::Stack& left, const BGSInventoryItem::Stack& right) const override;
    void WriteData(TESBoundObject& object, BGSInventoryItem::Stack& stack) override;

    EnchantmentItem* enchantment;
    AlchemyItem* poison;
};

// src: PC_PDB_2019 0x1401ae190
struct lambda_ae86b58aca6893a838deb68841fac7d2
{
    TESBoundObject** weapon;
    EnchantmentItem** enchantment;
    AlchemyItem** poison;

    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const;
};

BSContainer::ForEachResult lambda_ae86b58aca6893a838deb68841fac7d2::operator()(BGSInventoryItem& arItem) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (arItem.object == *weapon)
    {
        ProcessWeaponStrikeMagicFunctor process;
        ObjectRefHandle owner = DAT_1438cce04;
        process.enchantment = nullptr;
        process.poison = nullptr;
        arItem.FUN_1401a84b0(process, process, false, owner);
        *enchantment = process.enchantment;
        *poison = process.poison;
        result = BSContainer::kStop;
    }
    return result;
}
}   // namespace f4m_1401ae190

// @f4 0x1401ae250
namespace f4m_1401ae250 {
extern "C" uint64_t FUN_1401a6510(void* self, uint32_t value);

struct FUN_1401ae250_Struct {
    uint64_t* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
};

extern "C" bool FUN_1401ae250(FUN_1401ae250_Struct* self, uint64_t* param)
{
    if (*param == self->unk10) {
        uint64_t result = FUN_1401a6510(param, self->unk08);
        *self->unk00 = result;
    }
    return *self->unk00 == 0;
}
}   // namespace f4m_1401ae250

// @f4 0x1401ae2b0
namespace f4m_1401ae2b0 {
struct ConditionalPointerUpdate {
  void *const *expected;
  void *const *value;
  const uint32_t *flags;
};
extern void FUN_1401a76f0(void **target, void *value, uint32_t flags);

// src: reasoned conditional update of a pointer and its associated state.
uint32_t UpdateMatchingPointer(const ConditionalPointerUpdate *capture,
                               void **target) {
  if (*target == *capture->expected) {
    FUN_1401a76f0(target, *capture->value, *capture->flags);
    return 0;
  }
  return 1;
}
}   // namespace f4m_1401ae2b0

// @f4 0x1401ae310
namespace f4m_1401ae310 {
extern "C" void FUN_1401a77e0(void* self, void* value);

extern "C" int FUN_1401ae310(void** self, void** other)
{
    void* value = *self;
    void* expected = *reinterpret_cast<void**>(value);
    if (*other == expected) {
        void* arg = *reinterpret_cast<void**>(self[1]);
        FUN_1401a77e0(other, arg);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401ae310

// @f4 0x1401ae380
namespace f4m_1401ae380 {
typedef bool (*ItemFilter)(void* item, void* data);
void FUN_1401a84b0(void** item, void* a, void* b, uint32_t flags, uint32_t* id);

struct ItemVisitor {
    uint32_t FUN_1401ae380(void** item);

    ItemFilter* filter;
    void** data;
    void* a;
    void* b;
    uint32_t* id;
    bool* keepGoing;
};

// Applies FUN_1401a84b0 to items passing the filter.
uint32_t ItemVisitor::FUN_1401ae380(void** item) {
    uint32_t result = 1;
    if (!*filter || (*filter)(*item, *data)) {
        uint32_t current = *id;
        FUN_1401a84b0(item, a, b, 0, &current);
        if (!*keepGoing) {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_1401ae380

// @f4 0x1401ae420
namespace f4m_1401ae420 {
// src: modding community (BSContainer::ForEachResult)
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// A 32-bit handle passed by value with its own copy constructor (so it travels through a copied temporary).
struct VisitKey {
    VisitKey(const VisitKey& other) : value(other.value) {}
    uint32_t value;
};

struct VisitTarget;
struct VisitFilter;
struct VisitVisitor;

bool FUN_1401a84b0(VisitTarget* target, VisitFilter* filter, VisitVisitor* visitor, bool recurse, VisitKey key);

// Per-item functor; captures the filter and visitor pointers and references to the key and a keep-going flag.
struct VisitEachFunctor {
    BSContainer::ForEachResult operator()(VisitTarget* target) const;

    VisitFilter* filter;          // 00
    VisitVisitor* visitor;        // 08
    const VisitKey& key;          // 10
    const bool& keepGoing;        // 18
};

// src: reasoned name. Visits one item; stops the outer walk only when the visit succeeded and keepGoing is false.
BSContainer::ForEachResult VisitEachFunctor::operator()(VisitTarget* target) const
{
    if (FUN_1401a84b0(target, filter, visitor, false, key) && !keepGoing)
        return BSContainer::kStop;
    return BSContainer::kContinue;
}
}   // namespace f4m_1401ae420

// @f4 0x1401ae4a0
namespace f4m_1401ae4a0 {
uint64_t FUN_1401a84b0(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

extern uint32_t DAT_1438cce04;

uint32_t FUN_1401ae4a0(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (!(value3 != value2)) {
        const uint32_t value4 = DAT_1438cce04;
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        outputValue1 = value4;
        FUN_1401a84b0(arg2, value6, value5, 0, reinterpret_cast<uintptr_t>(&outputValue1));
        return 0;
    }
    return 1;
}
}   // namespace f4m_1401ae4a0

// @f4 0x1401ae510
namespace f4m_1401ae510 {
extern uint32_t DAT_1438cce04;
uint64_t FUN_14008acc0(uint64_t, uint64_t);
void FUN_1401a80b0(uint64_t, uint64_t, uint64_t);

uint64_t FUN_1401ae510(uint64_t *argument1,int64_t *argument2)



{

  int64_t value1;

  int64_t value2;

  int *destination3;

  uint8_t auStackX_8 [8];

  

  if ((*(int64_t *)*argument1 == 0) || (*argument2 == *(int64_t *)*argument1)) {

    value2 = *argument2;

    for (value1 = argument2[1]; value1 != 0; value1 = *(int64_t *)(value1 + 0x10)) {

      if ((*(char *)argument1[1] != '\0') ||

         (destination3 = (int *)FUN_14008acc0((uint64_t)(*(uint64_t *)(value1 + 0x18)),(uint64_t)(auStackX_8)),

         *destination3 == DAT_1438cce04)) {

        FUN_1401a80b0((uint64_t)(argument1[2]),(uint64_t)(value2),(uint64_t)(value1));

      }

    }

  }

  return 1;

}
}   // namespace f4m_1401ae510

// @f4 0x1401ae5c0
namespace f4m_1401ae5c0 {
// FUN_1401ae5c0: visitor body. When the node's entry resolves to the queried target and the
// node has the queried flag bit set, records whether flag bit 3 is clear and stops the walk.
// Returns the walk's continue value.

struct FlagQuery
{
    void* unk00;
    void* target;
    unsigned int bit;
    bool result;
};

struct FlagNode
{
    unsigned char pad00[0x18];
    void* entry;
    unsigned int unk20;
    unsigned short flags;
};

void* FUN_14008a430(void* a_entry);

struct FlagQueryVisitor
{
    int FUN_1401ae5c0(FlagNode* a_node);

    FlagQuery* query;
    int* keepGoing;
};

int FlagQueryVisitor::FUN_1401ae5c0(FlagNode* a_node)
{
    void* target = query->target;
    if (FUN_14008a430(a_node->entry) == target) {
        unsigned int flags = a_node->flags;
        if (flags & (1 << query->bit)) {
            query->result = ((static_cast<unsigned char>(flags) >> 3) & 1) == 0;
            *keepGoing = 0;
        }
    }
    return *keepGoing;
}
}   // namespace f4m_1401ae5c0

// @f4 0x1401ae640
namespace f4m_1401ae640 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401ae640(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ae640

// @f4 0x1401ae6c0
namespace f4m_1401ae6c0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401ae6c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ae6c0

// @f4 0x1401ae770
namespace f4m_1401ae770 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401ae770(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401ae770

// @f4 0x1401ae7c0
namespace f4m_1401ae7c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401ae7c0(ManagedObject* const& object)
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
}   // namespace f4m_1401ae7c0

// @f4 0x1401ae840
namespace f4m_1401ae840 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401ae840(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401ae840

// @f4 0x1401ae860
namespace f4m_1401ae860 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401ae860(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401ae860

// @f4 0x1401ae8a0
namespace f4m_1401ae8a0 {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
	unsigned int u4;
};



unsigned int FUN_1401ae8a0(Object* apThis, unsigned int auiArg1, unsigned int auiArg2)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u4 = (unsigned int)auiArg2;
	}
	}
	return r0;
}
}   // namespace f4m_1401ae8a0

// @f4 0x1401ae9b0
namespace f4m_1401ae9b0 {
struct InventoryForm;
struct ExtraDataList;
struct InventoryStack
{
    const void* vtable;
    uint32_t references;
    InventoryStack* next;
    ExtraDataList* extraData;
    uint32_t count;
    uint16_t flags;
};

struct InventoryItem
{
    InventoryForm* form;
    InventoryStack* stack;
};

struct InventoryStorage
{
    InventoryItem* entries;
    uint32_t capacity;
};

struct InventoryArray
{
    InventoryStorage storage;
    uint32_t size;
};

struct InventoryAllocation
{
    const void* vtable;
    InventoryStorage* storage;
};

extern const char DAT_142c4a948;
extern const char DAT_142c496c8;

uint32_t FUN_141b10d80(uint32_t* size, InventoryAllocation* allocation,
                       uint32_t capacity, uint32_t stride);
InventoryStack* FUN_1401a5680(InventoryStack* destination, const InventoryStack* source);
void FUN_1401a56d0(InventoryStack* stack);
InventoryItem* FUN_1401a5e80(InventoryItem* item, InventoryForm* form, InventoryStack* stack);

uint32_t FUN_1401ae9b0(InventoryArray* inventory, InventoryForm* form, InventoryStack* stack)
{
    InventoryAllocation allocation = {&DAT_142c4a948, &inventory->storage};
    uint32_t index = FUN_141b10d80(&inventory->size, &allocation,
                                  inventory->storage.capacity, sizeof(InventoryItem));
    allocation.vtable = &DAT_142c496c8;
    if (index != uint32_t(-1))
    {
        InventoryStack copy;
        InventoryStack* copiedStack = FUN_1401a5680(&copy, stack);
        InventoryItem* item = inventory->storage.entries + index;
        if (item)
            FUN_1401a5e80(item, form, copiedStack);
        FUN_1401a56d0(copiedStack);
    }
    FUN_1401a56d0(stack);
    return index;
}
}   // namespace f4m_1401ae9b0

// @f4 0x1401aeb00
namespace f4m_1401aeb00 {
void FUN_1401a5db0(void* target, void* source, void* context, uint32_t flags);

struct Slot16_1401aeb00
{
    void* unk00;
    void* unk08;
};

struct SlotArrayOwner_1401aeb00
{
    Slot16_1401aeb00* slots;
};

void FUN_1401aeb00(SlotArrayOwner_1401aeb00* owner, uint32_t index, uint32_t count, void* source, void* context, uint32_t flags)
{
    Slot16_1401aeb00* slot = &owner->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            FUN_1401a5db0(slot, source, context, flags);
        ++slot;
    }
}
}   // namespace f4m_1401aeb00

// @f4 0x1401aeb80
namespace f4m_1401aeb80 {
struct InventoryForm;
struct InventoryStack;

struct InventoryItem
{
    InventoryForm* form;
    InventoryStack* stack;
};

struct InventoryArray
{
    InventoryItem* entries;
};

InventoryItem* FUN_1401a5e80(InventoryItem* item, InventoryForm* form, InventoryStack* stack);
void FUN_1401a56d0(InventoryStack* stack);

void FUN_1401aeb80(InventoryArray* inventory, uint32_t first, uint32_t count,
                   InventoryForm* form, InventoryStack* stack)
{
    InventoryItem* item = inventory->entries + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            if (item)
                FUN_1401a5e80(item, form, stack);
            ++item;
        } while (--remaining);
    }
    return FUN_1401a56d0(stack);
}
}   // namespace f4m_1401aeb80

// @f4 0x1401aebf0
namespace f4m_1401aebf0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event>*, BSTEventSink<BGSInventoryListEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryListEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryListEvent_Event* a, const BSTEventSinkBGSInventoryListEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1401aebf0(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key, uint32_t start, BSTEventSinkBGSInventoryListEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401aebf0

// @f4 0x1401aec40
namespace f4m_1401aec40 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1401aec40(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401aec40

// @f4 0x1401aec90
namespace f4m_1401aec90 {
// Element of a keyed array: the lookup key is the first 64-bit field.
struct KeyedEntry {
    uint64_t key;
    uint64_t value;
};

// Layout of the array: the heap block (data pointer and capacity) followed by the element count.
struct KeyedArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Returns the index of the first entry at or after `start` whose key equals `*key`, or -1 when there is none.
int FUN_1401aec90(KeyedArray* self, const uint64_t* key, uint32_t start) {
    int found = -1;
    for (uint32_t i = start; i < self->base.size && found == -1; ++i) {
        if (static_cast<KeyedEntry*>(self->heap.data)[i].key == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace f4m_1401aec90

// @f4 0x1401aece0
namespace f4m_1401aece0 {
extern int32_t DAT_1438cce04;  // default context value

struct ArrayItem
{
	bool FUN_1401a84b0(void* a_arg1, void* a_arg2, void* a_arg3, int32_t* a_context);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

// Keeps going while items report false.
struct ItemTestFunctor
{
	uint32_t operator()(ArrayItem& a_item) const
	{
		int32_t context = DAT_1438cce04;
		return !a_item.FUN_1401a84b0(arg1, arg2, 0, &context);
	}

	void* arg1;  // 00
	void* arg2;  // 08
};

// src: reasoned - BSTArray<ArrayItem>::ForEach with the test functor; 1 when every item passed.
struct ItemArray
{
	ArrayItem* begin() const { return size == 0 ? 0 : data; }
	ArrayItem* end() const { return size == 0 ? 0 : data + size; }

	uint32_t FUN_1401aece0(const ItemTestFunctor& a_functor) const;

	ArrayItem* data;      // 00
	uint32_t   capacity;  // 08
	uint32_t   unk0C;     // 0C
	uint32_t   size;      // 10
};

uint32_t ItemArray::FUN_1401aece0(const ItemTestFunctor& a_functor) const
{
	uint32_t result = 1;
	for (ArrayItem* it = begin(), *last = end(); it != last; ++it) {
		result = a_functor(*it);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_1401aece0

// @f4 0x1401aed90
namespace f4m_1401aed90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401aed90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401aed90* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401aed90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401aed90 {
    explicit ReadLockGuard1401aed90(ReadWriteLock1401aed90* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401aed90() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401aed90* lock;
};

struct Collection1401aed90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401aed90 lock;  // 78

    void FUN_1401aed90(void* argument);
};
// Work on the items with `argument`.
void FUN_1401aece0(void* items, void* argument) throw();

// Run FUN_1401aece0 on the items under the read lock.
void Collection1401aed90::FUN_1401aed90(void* argument)
{
    ReadLockGuard1401aed90 guard(&lock);
    FUN_1401aece0(items, argument);
}
}   // namespace f4m_1401aed90

// @f4 0x1401aede0
namespace f4m_1401aede0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;
    class StackDataCompareFunctor;
    class StackDataWriteFunctor;

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abCreateIfMissing,
                               BSPointerHandle<TESObjectREFR> aRef);

    TESBoundObject* pObject;
    Stack* pStackData;
};

// The lambda in BGSInventoryList.cpp that writes stack data to the matching stacks: what it captures, in order.
class lambda_0b3ad501537218c766893bbc70449885
{
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        if (arItem.FindAndWriteStackData(rCompare, rWrite, false, rRef) && !rbWriteAll)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    BGSInventoryItem::StackDataCompareFunctor& rCompare;
    BGSInventoryItem::StackDataWriteFunctor& rWrite;
    const BSPointerHandle<TESObjectREFR>& rRef;
    const bool& rbWriteAll;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1401aede0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_0b3ad501537218c766893bbc70449885>(
    const lambda_0b3ad501537218c766893bbc70449885& functor);
}   // namespace f4m_1401aede0

// @f4 0x1401aee90
namespace f4m_1401aee90 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401aee90 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401aee90* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401aee90* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401aee90 {
    explicit ReadLockGuard1401aee90(ReadWriteLock1401aee90* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401aee90() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401aee90* lock;
};

struct Collection1401aee90 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401aee90 lock;  // 78

    void FUN_1401aee90(void* argument);
};
// Work on the items with `argument`.
void FUN_1401aede0(void* items, void* argument) throw();

// Run FUN_1401aede0 on the items under the read lock.
void Collection1401aee90::FUN_1401aee90(void* argument)
{
    ReadLockGuard1401aee90 guard(&lock);
    FUN_1401aede0(items, argument);
}
}   // namespace f4m_1401aee90

// @f4 0x1401aeee0
namespace f4m_1401aeee0 {
// Hands each 16-byte element of an array to a visitor in order, until the visitor answers other than 1; returns
// that answer, or 1 when every element was visited.


struct Element
{
    unsigned char unknown000[0x10];
};

class ElementVisitor
{
public:
    uint32_t FUN_1401adfd0(const Element& element);  // visits one element
};

// A BSTArray of elements; a private stand-in until include/ has the BSTArray template.
class ElementArray
{
public:
    bool empty() const { return items.size == 0; }
    Element* begin() const { return empty() ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return empty() ? 0 : static_cast<Element*>(allocator.data) + items.size; }

    uint32_t FUN_1401aeee0(ElementVisitor* visitor) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

uint32_t ElementArray::FUN_1401aeee0(ElementVisitor* visitor) const
{
    uint32_t result = 1;
    for (const Element& element : *this)
    {
        result = visitor->FUN_1401adfd0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401aeee0

// @f4 0x1401aef50
namespace f4m_1401aef50 {
// Engine reader/writer lock.
struct ReadWriteLock
{
    uint32_t owningThread;
    volatile long lockCount;
};

void FUN_141b10930(ReadWriteLock* lock) throw();
void FUN_141b10bf0(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLockGuard
{
    explicit ReadLockGuard(ReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    ReadWriteLock* lock;
};

struct EntryVisitor;

void FUN_1401aeee0(void* entries, EntryVisitor* visitor) throw();

// Table of entries at 0x58 guarded by the lock at 0x78.
struct LockedTable
{
    uint8_t header[0x58];
    uint8_t entries[0x20];  // 0x58
    ReadWriteLock lock;     // 0x78

    void FUN_1401aef50(EntryVisitor* visitor);
};

// Visits the entries under the read lock.
void LockedTable::FUN_1401aef50(EntryVisitor* visitor)
{
    ReadLockGuard guard(&lock);
    FUN_1401aeee0(entries, visitor);
}
}   // namespace f4m_1401aef50

// @f4 0x1401aefa0
namespace f4m_1401aefa0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Callback
{
    void* function;
};

struct Visitor
{
    Callback* callback;
};

void FUN_1401a6990(Element* element, void* function);

class ElementArray
{
public:
    uint32_t FUN_1401aefa0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1401aefa0(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        FUN_1401a6990(element, visitor->callback->function);
    }
    return 1;
}
}   // namespace f4m_1401aefa0
