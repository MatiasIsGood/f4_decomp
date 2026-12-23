// src/f4staging/f4blk_1401a0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1401a9060
namespace f4m_1401a9060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401a9060(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401a9060

// @f4 0x1401a90b0
namespace f4m_1401a90b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401a90b0(ManagedObject* const& object)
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
}   // namespace f4m_1401a90b0

// @f4 0x1401a9110
namespace f4m_1401a9110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401a9110(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401a9110

// @f4 0x1401a9160
namespace f4m_1401a9160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401a9160(ManagedObject* const& object)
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
}   // namespace f4m_1401a9160

// @f4 0x1401a9280
namespace f4m_1401a9280 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTEventSink<BGSInventoryItemEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryItemEvent_Event* a, const BSTEventSinkBGSInventoryItemEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t FUN_1401a9280(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key, uint32_t start, BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a9280

// @f4 0x1401a92d0
namespace f4m_1401a92d0 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t FUN_1401a92d0(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1401a92d0

// @f4 0x1401a9320
namespace f4m_1401a9320 {
class ScrapHeap;
class BGSEquipSlot;
class BGSObjectInstance;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1401a9320Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The equip type of a form.  src: f4decomp_symbols.json (BGSEquipType::GetEquipSlot)
class BGSEquipType {
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arInstance, uint32_t auiIndex);
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// A BSScrapArray<const BGSEquipSlot*>.
class Unknown1401a9320SlotArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSEquipSlot* const& apItem)
    {
        Unknown1401a9320Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const BGSEquipSlot*));
        functor.vtable = DAT_142c496c8;
        const BGSEquipSlot** ppItem = static_cast<const BGSEquipSlot**>(pBuffer) + index;
        if (ppItem) {
            *ppItem = apItem;
        }
    }
};

// The captures of the lambda that collects the equip slot of each index.
struct Unknown1401a9320Lambda {
    Unknown1401a9320SlotArray* pSlots;
    const BGSObjectInstance* pInstance;
};

// The equip slots an item uses, one bit each.  src: PC_PDB_2019 BGSInventoryEquipSlots
class BGSInventoryEquipSlots {
public:
    // ForEachEquipSlotIndex with the slot-collecting lambda.  src: PC_PDB_2019 0x1401a9320
    BSContainer::ForEachResult FUN_1401a9320(const Unknown1401a9320Lambda& arFunctor) const;

    uint32_t uiSlots;
};

BSContainer::ForEachResult BGSInventoryEquipSlots::FUN_1401a9320(const Unknown1401a9320Lambda& arFunctor) const
{
    for (uint32_t i = 0; i < 3; ++i) {
        if (uiSlots & (1 << i)) {
            arFunctor.pSlots->Add(BGSEquipType::GetEquipSlot(*arFunctor.pInstance, i));
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401a9320

// @f4 0x1401a93d0
namespace f4m_1401a93d0 {
struct ListItem;

uint8_t FUN_14008a700(ListItem* item);

// Records each item's state; keeps going while the state is 0xfe (undecided).
struct StateVisitor
{
    uint8_t* state;

    int Visit(ListItem* item)
    {
        *state = FUN_14008a700(item);
        return *state == 0xfe;
    }
};

struct ListNode
{
    uint8_t pad00[0x10];
    ListNode* next;  // 0x10
    ListItem* item;  // 0x18
};

struct ItemList
{
    void* owner;     // 0x00
    ListNode* head;  // 0x08

    int FUN_1401a93d0(StateVisitor& visitor);
};

// Visits the items in order until the visitor asks to stop; returns 1 when every item was visited.
int ItemList::FUN_1401a93d0(StateVisitor& visitor)
{
    int result = 1;
    for (ListNode* node = head; result == 1 && node; node = node->next)
        result = visitor.Visit(node->item);
    return result;
}
}   // namespace f4m_1401a93d0

// @f4 0x1401a9420
namespace f4m_1401a9420 {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

struct TESBoundObject;
struct ExtraDataList;

// Intrusive smart pointer: only the raw pointer is read here.  // src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BaseExtraList
{
    char pad0[1];
};

struct ExtraRWLock
{
    char pad0[8];
};

// The extra data list of one stack, with its own read/write lock.  // src: PDB 1.10.155
struct ExtraDataList
{
    char pad0[8];
    BaseExtraList extraData;                              // offset 0x08
    char pad1[0x20 - 8 - sizeof(BaseExtraList)];
    ExtraRWLock extraRWLock;                              // offset 0x20
};

extern "C" void FUN_141b10930(ExtraRWLock* lock);   // BSReadWriteLock::LockForRead
extern "C" void FUN_141b10bf0(ExtraRWLock* lock);   // BSReadWriteLock::UnlockRead
extern "C" bool FUN_140080710(BaseExtraList* extraData, unsigned char type);  // BaseExtraList::HasExtra

// Holds the list lock for as long as it lives.
struct ReadGuard
{
    ExtraRWLock* pLock;
    explicit ReadGuard(ExtraRWLock* lock) : pLock(lock) { FUN_141b10930(pLock); }
    ~ReadGuard() { if (pLock != nullptr) FUN_141b10bf0(pLock); }
};

// Finds one kind of extra data among a stack's extras.  // src: PDB 1.10.155
struct FindExtraFunctor
{
    unsigned char cExtra;                                 // offset 0x00
    bool bFound;                                          // offset 0x01
};

// src: PDB 1.10.155
struct BGSInventoryItem
{
    struct Stack
    {
        char pad0[0x10];
        BSTSmartPointer<Stack> spNextStack;               // offset 0x10
        BSTSmartPointer<ExtraDataList> spExtra;           // offset 0x18
    };

    TESBoundObject* pObject;                              // offset 0x00
    BSTSmartPointer<Stack> spStackData;                   // offset 0x08

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(Functor& arFunctor) const;
};

// Visits the extras of every stack under a read lock and stops as soon as the functor's extra kind is present.
// src: PC_PDB_2019 0x1401a9420
template <class Functor>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList(Functor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* pStack = spStackData.pPtr;
    do
    {
        if (pStack == nullptr)
            break;

        ExtraDataList* pExtra = pStack->spExtra.pPtr;
        result = BSContainer::kContinue;

        unsigned char cExtra = arFunctor.cExtra;
        bool bHasExtra;
        {
            ReadGuard guard(&pExtra->extraRWLock);
            bHasExtra = FUN_140080710(&pExtra->extraData, cExtra);
        }

        if (bHasExtra)
        {
            arFunctor.bFound = true;
            result = BSContainer::kStop;
        }

        pStack = pStack->spNextStack.pPtr;
    } while (result == BSContainer::kContinue);

    return result;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindExtraFunctor>(FindExtraFunctor&) const;
}   // namespace f4m_1401a9420

// @f4 0x1401a94c0
namespace f4m_1401a94c0 {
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetOwner  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_14008afa0();
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Finds the owner of the first owned stack of an item.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct GetItemOwnershipFunctor {
    BSContainer::ForEachResult operator()(ExtraDataList* extra)
    {
        owner = extra->FUN_14008afa0();
        return owner == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESForm* owner;
};

// Calls the functor on the extra data of each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GetItemOwnershipFunctor>(GetItemOwnershipFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(stack->extra);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1401a94c0

// @f4 0x1401a9670
namespace f4m_1401a9670 {
class TESBoundObject;
class ExtraDataList;

namespace BGSInventoryItemUtils
{
    int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& arExtra);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        volatile long refCount;     // 0x00
        uint32_t pad04;
        uint64_t pad08;
        Stack* spNext;              // 0x10
        ExtraDataList* spExtra;     // 0x18
        uint32_t uiCount;           // 0x20
    };
    struct Functor_1401a9670
    {
        const BGSInventoryItem& item;
        const bool& bScale;
        int& total;
    };

    int FUN_1401a9670(const Functor_1401a9670& arFunctor) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: PC_PDB_2019 0x1401a9670
int BGSInventoryItem::FUN_1401a9670(const Functor_1401a9670& arFunctor) const
{
    Stack* stack = spStackData;
    bool done = false;
    while (!done)
    {
        if (!stack) done = true;
        else
        {
            TESBoundObject* obj = arFunctor.item.pObject;
            int value = BGSInventoryItemUtils::GetInventoryValue(obj, *stack->spExtra);
            if (arFunctor.bScale)
                value *= stack->uiCount;
            arFunctor.total += value;
            stack = stack->spNext;
        }
    }
    return 1;
}
}   // namespace f4m_1401a9670

// @f4 0x1401a97b0
namespace f4m_1401a97b0 {
// addr: 0x1401a97b0
// src: reasoned

void* FUN_14008afa0(void* handle);

struct Node_1401a97b0
{
    char pad00[0x10];
    Node_1401a97b0* next;       // 0x10
    void* handle;               // 0x18
    uint32_t amount;            // 0x20
};

struct Totals_1401a97b0
{
    uint8_t any;                // 0x00
    char pad01[7];
    void* target;               // 0x08
    uint32_t multiplier;        // 0x10
    int32_t remaining;          // 0x14
    uint32_t total;             // 0x18
};

struct List_1401a97b0
{
    char pad00[8];
    Node_1401a97b0* head;       // 0x08

    int FUN_1401a97b0(Totals_1401a97b0* totals);
};

int List_1401a97b0::FUN_1401a97b0(Totals_1401a97b0* totals)
{
    int result = 1;
    Node_1401a97b0* node = head;
    while (result == 1 && node)
    {
        void* owner = FUN_14008afa0(node->handle);
        uint8_t allowAny = (owner == 0 && totals->any != 0);
        int matchTarget = (owner != 0 && owner == totals->target);
        if (allowAny | static_cast<uint8_t>(matchTarget))
            totals->total += node->amount * totals->multiplier;

        totals->remaining -= node->amount;
        node = node->next;
        result = totals->remaining > 0;
    }
    return result;
}
}   // namespace f4m_1401a97b0

// @f4 0x1401a9830
namespace f4m_1401a9830 {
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* FUN_14008a430();
};

// src: RTTI
class TESValueForm {
public:
    // TESValueForm::GetFormValue  // src: modding community (Buffout 4 PDB)
    static int32_t FUN_140169b10(TESForm* form, TBO_InstanceData* instance);
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

namespace {
// Adds up the value of all stacks of an item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetValueFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        int32_t count = stack.count;
        value += TESValueForm::FUN_140169b10(object, stack.extra->FUN_14008a430()) * count;
        return BSContainer::kContinue;
    }

    TESForm* object;
    int32_t value;  // src: reasoned (+0x8)
};
}

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<GetValueFunctor>(GetValueFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1401a9830

// @f4 0x1401a9890
namespace f4m_1401a9890 {
struct TESForm;

// Item data of one list entry; resolves the form it stands for.
struct EntryItem {
    TESForm* FUN_14008a430();
};

// Per-form value lookup used by the accumulator.
struct FormValueSource {
    float FUN_14016a290(TESForm* form);
};

// One entry of the singly linked list.
struct ListEntry {
    uint64_t unk00;
    uint64_t unk08;
    ListEntry* next;
    EntryItem* item;
    uint32_t count;
};

// Running total: the value source and the sum of value * count.
struct ValueTotal {
    FormValueSource* source;
    float total;
};

struct EntryList {
    uint64_t unk00;
    ListEntry* head;

    int FUN_1401a9890(ValueTotal* sum);
};

// Adds value(form) * count of every entry to the running total; always asks to continue (1).
int EntryList::FUN_1401a9890(ValueTotal* sum)
{
    ListEntry* entry = head;
    bool done = false;
    while (!done) {
        if (!entry) {
            done = true;
        } else {
            uint32_t count = entry->count;
            TESForm* form = entry->item->FUN_14008a430();
            sum->total += sum->source->FUN_14016a290(form) * static_cast<float>(count);
            entry = entry->next;
        }
    }
    return 1;
}
}   // namespace f4m_1401a9890

// @f4 0x1401a9940
namespace f4m_1401a9940 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTEventSink<BGSInventoryItemEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryItemEvent_Event* a, const BSTEventSinkBGSInventoryItemEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1401a9940(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key, BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a9940

// @f4 0x1401a99a0
namespace f4m_1401a99a0 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1401a99a0(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401a99a0

// @f4 0x1401a9a00
namespace f4m_1401a9a00 {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a TESBoundObject; returns whether the read worked.
bool FUN_1401a9a00(Reader* reader, TESBoundObject** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<TESBoundObject*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_1401a9a00

// @f4 0x1401a9a90
namespace f4m_1401a9a90 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1401a9a90(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1401a9a90

// @f4 0x1401a9ad0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace f4m_1401a9ad0 {
extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* FUN_1401a9ad0(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace f4m_1401a9ad0
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401a9da0
namespace f4m_1401a9da0 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401a9da0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::FUN_1401a9da0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1401a9da0

// @f4 0x1401a9e00
namespace f4m_1401a9e00 {
struct BGSInventoryItemEvent_EventSink;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void FUN_141b111f0();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b11250();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void FUN_141b10fc0();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BGSInventoryItemEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            FUN_141b111f0();
            size = 0;
        }
        FUN_141b10fc0();
        FUN_141b11250();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSInventoryItemEvent::Event>
struct BGSInventoryItemEvent_EventSource {
    BSSpinLock lock;
    BGSInventoryItemEvent_EventSinkPtrArray sinks;
    BGSInventoryItemEvent_EventSinkPtrArray pendingRegisters;
    BGSInventoryItemEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void FUN_1401a9e00();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSInventoryItemEvent_EventSource::FUN_1401a9e00()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace f4m_1401a9e00

// @f4 0x1401a9f30
namespace f4m_1401a9f30 {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted1401a9f30 {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer1401a9f30 {
    RefCounted1401a9f30* object;

    SmartPointer1401a9f30* FUN_1401a9f30(const SmartPointer1401a9f30& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer1401a9f30* SmartPointer1401a9f30::FUN_1401a9f30(const SmartPointer1401a9f30& other)
{
    RefCounted1401a9f30* newObject = other.object;
    RefCounted1401a9f30* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace f4m_1401a9f30

// @f4 0x1401a9f70
namespace f4m_1401a9f70 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_1401a9f70(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_1401a9f70(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1401a9f70
