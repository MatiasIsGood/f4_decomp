// src/f4staging/f4blk_140ec0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140ece000
namespace f4m_140ece000 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ece000 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ece000* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ece000* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ece000 {
    explicit ReadLockGuard140ece000(ReadWriteLock140ece000* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ece000() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ece000* lock;
};

struct Collection140ece000 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ece000 lock;  // 78

    void FUN_140ece000(void* argument);
};
// Work on the items with `argument`.
void FUN_140ecdf80(void* items, void* argument) throw();

// Run FUN_140ecdf80 on the items under the read lock.
void Collection140ece000::FUN_140ece000(void* argument)
{
    ReadLockGuard140ece000 guard(&lock);
    FUN_140ecdf80(items, argument);
}
}   // namespace f4m_140ece000

// @f4 0x140ece0b0
namespace f4m_140ece0b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

class BGSEquipSlot;

// Object and instance data of one equipped item.
class BGSObjectInstance
{
public:
    void* pObject;
    void* pInstanceData;
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    BGSObjectInstance Item;
    const BGSEquipSlot* pSlot;
    uint8_t pad18[0x10];
};

class TESObjectREFR
{
public:
    bool CanUnequipObject(const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
};

class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arItem, uint32_t auiNumber, const BGSEquipSlot* apSlot,
                       uint32_t auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                       const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* DAT_1459d75c8;

// Unequips every item of the actor that the game allows to be taken off.
struct UnequipAllFunctor
{
    Actor* pActor;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (pActor->CanUnequipObject(arItem.Item, arItem.pSlot))
            DAT_1459d75c8->UnequipObject(pActor, arItem.Item, 1, arItem.pSlot, 0xFFFFFFFF, true, false, true, false, 0);
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const T* GetData() const { return reinterpret_cast<const T*>(this->pBuffer); }
    const_iterator begin() const { return size == 0 ? 0 : GetData(); }
    const_iterator end() const { return size == 0 ? 0 : GetData() + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ece0b0
template <>
template <>
BSContainer::ForEachResult BSTArray<EquippedItem, BSScrapArrayAllocator>::ForEach<UnequipAllFunctor>(const UnequipAllFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const EquippedItem& item : *this)
    {
        eResult = functor(item);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140ece0b0

// @f4 0x140ece190
namespace f4m_140ece190 {
void FUN_141b10930(void*);
void FUN_140ed0340(void*, void*);
void FUN_141b10bf0(void*);

void FUN_140ece190(void* apArg1, void* apArg2)
{
    FUN_141b10930(apArg1);
    FUN_140ed0340((uint8_t*)apArg1 + 0x10, apArg2);
    if (apArg1 != 0)
    {
        FUN_141b10bf0(apArg1);
    }
}
}   // namespace f4m_140ece190

// @f4 0x140ece1e0
namespace f4m_140ece1e0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
struct TypedFormEntry { void* form; void* owner; void* extra; void* metadata; void* state; };
struct TypedFormArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct FormVisitorValue { const float* amount; void* context; };
struct TypedFormVisitor { const unsigned char* type; FormVisitorValue*** value; };
extern void FUN_140fc7320(void* target, float amount, void* context);
// src: reasoned name; applies a supplied value to targets on matching form-type entries.
int ApplyValueToMatchingForms_140ece1e0(TypedFormArray* array, TypedFormVisitor* visitor)
{
    TypedFormEntry* entry = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data);
    TypedFormEntry* end = !array->base.size ? 0 : static_cast<TypedFormEntry*>(array->allocator.data) + array->base.size;
    for (; entry != end; ++entry) {
        if (*(static_cast<unsigned char*>(entry->form) + 0x1a) == *visitor->type) {
            void* target = *reinterpret_cast<void**>(static_cast<char*>(entry->state) + 0x28);
            if (target) {
                FormVisitorValue* value = **visitor->value;
                FUN_140fc7320(target, *value->amount, value->context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ece1e0

// @f4 0x140ece280
namespace f4m_140ece280 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_140ec6690(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_140ece280(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_140ec6690(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ece280

// @f4 0x140ece2f0
namespace f4m_140ece2f0 {
// Each element is tested against two values carried by the caller's context.
int FUN_140eceee0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140ece2f0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140eceee0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ece2f0

// @f4 0x140ece370
namespace f4m_140ece370 {
// A 40-byte array entry; its fields are not known yet.
struct Entry_140dd2080_140ece370 {
    uint64_t data[5];
};

// The owner: an array of entries after an 8-byte header.
struct Owner_140dd2080_140ece370 {
    void* header;
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

int FUN_140ec6ba0(void* context, Entry_140dd2080_140ece370* entry);

int FUN_140ece370(Owner_140dd2080_140ece370* owner, void* context) {
    Entry_140dd2080_140ece370* last = 0;
    Entry_140dd2080_140ece370* it = 0;
    if (owner->entryCount.size) {
        it = static_cast<Entry_140dd2080_140ece370*>(owner->entries.data);
    }
    if (owner->entryCount.size) {
        last = static_cast<Entry_140dd2080_140ece370*>(owner->entries.data) + owner->entryCount.size;
    }
    int result = 1;
    for (; it != last; ++it) {
        result = FUN_140ec6ba0(context, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140ece370

// @f4 0x140ece3f0
namespace f4m_140ece3f0 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void FUN_140011500(void* receiver, Element& element);

int FUN_140ece3f0(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            FUN_140011500(*context->receiver, element);
    }
    return 1;
}
}   // namespace f4m_140ece3f0

// @f4 0x140ece490
namespace f4m_140ece490 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140ec5570(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_140ece490(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140ece490(ItemVisitor* visitor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = visitor->FUN_140ec5570(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ece490

// @f4 0x140ece500
namespace f4m_140ece500 {
// src: PC_PDB_2019 0x140ece500 (BSTObjectArena<BGSQuestObjective*,BSTObjectArenaScrapAlloc,32>::ForEach<lambda>)

// Stand-in declarations for the types this function needs; include/ does not define them yet.

namespace BSContainer
{
enum ForEachResult
{
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

class TESQuest;
class TESQuestTarget;
class ScrapHeap;

// src: PC_PDB_2019 (BGSQuestObjective)
class BGSQuestObjective
{
public:
    const char* pDisplayText;        // 0x00
    TESQuest* pOwnerQuest;           // 0x08
    TESQuestTarget** pTargetsA;      // 0x10
    unsigned int uiNumTargets;       // 0x18
    unsigned short usIndex;          // 0x1c
};

// src: PC_PDB_2019 (BGSInstancedQuestObjective)
class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;   // 0x00
    unsigned int uiInstanceID;       // 0x08
    unsigned int eInstanceState;     // 0x0c
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int uiIndex) const { return static_cast<const T*>(this->data)[uiIndex]; }
};

class PlayerCharacter
{
public:
    unsigned char pad000[0x7d8];
    BSTArray<BGSInstancedQuestObjective> ObjectiveA;   // 0x7d8 (src: PC_PDB_2019 field offset 2008)
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
class BSTObjectArenaScrapAlloc
{
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArena): pages of Count objects, each page followed by the next page's address
template <class T, class Allocator, unsigned int Count>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Buffer[Count];
        Page* pNext;
    };

    Page* pHead;           // 0x08
    Page** ppTail;         // 0x10
    Page* pCurr;           // 0x18
    Page* pAvail;          // 0x20
    T* pCurrAddPos;        // 0x28
    T* pCurrHeadPos;       // 0x30
    unsigned int uiSize;   // 0x38
};

// The objective-insertion test of the player's quest objective list: stops at the instanced
// objective at the current index and says where a new one goes.
struct FindObjectiveInsertion
{
    BSContainer::ForEachResult operator()(BGSQuestObjective* apObjective) const
    {
        if (rPlayer.ObjectiveA[ruiCurrentIndex].pObjective != apObjective || rPlayer.ObjectiveA[ruiCurrentIndex].uiInstanceID != ruiInstanceID)
            return BSContainer::FOR_EACH_CONTINUE;
        if (rpSelectedObjective->usIndex > apObjective->usIndex)
        {
            ruiInsertionIndex = ruiCurrentIndex + 1;
        }
        else
        {
            ruiInsertionIndex = ruiCurrentIndex;
            rbInsertNew = false;
        }
        return BSContainer::FOR_EACH_STOP;
    }

    const PlayerCharacter& rPlayer;
    const unsigned int& ruiCurrentIndex;
    const unsigned int& ruiInstanceID;
    BGSQuestObjective* const& rpSelectedObjective;
    unsigned int& ruiInsertionIndex;
    bool& rbInsertNew;
};

class QuestObjectiveArena : public BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>
{
public:
    BSContainer::ForEachResult FUN_140ece500(const FindObjectiveInsertion& aFunctor) const;
};

// Calls the functor on each object in order until it says stop.
BSContainer::ForEachResult QuestObjectiveArena::FUN_140ece500(const FindObjectiveInsertion& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FOR_EACH_CONTINUE;
    Page* pPage = pHead;
    BGSQuestObjective** ppEnd = pPage->Buffer + 32;
    BGSQuestObjective** ppIter = pCurrHeadPos;
    unsigned int uiRemaining = uiSize;
    while (uiRemaining)
    {
        --uiRemaining;
        if (eResult != BSContainer::FOR_EACH_CONTINUE)
            break;
        eResult = aFunctor(*ppIter);
        ++ppIter;
        if (ppIter >= ppEnd)
        {
            pPage = pPage->pNext;
            if (pPage)
            {
                ppIter = pPage->Buffer;
                ppEnd = pPage->Buffer + 32;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140ece500

// @f4 0x140ece640
namespace f4m_140ece640 {
struct Entry_140ece640 {
    void* key;
    void* value;
};

struct EntryList_140ece640 {
    Entry_140ece640* data;      // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    Entry_140ece640* begin() { return size == 0 ? 0 : data; }
    Entry_140ece640* end() { return size == 0 ? 0 : data + size; }
};

struct Sink_140ece640 {
    void* a;
    void* b;
};

extern void* DAT_145a5fc90;
bool FUN_1412707b0(void* a, void* b);
void** FUN_14024b470(void* sink);

static int Visit_140ece640(Entry_140ece640* e, Sink_140ece640* sink)
{
    int result = 1;
    if (FUN_1412707b0(DAT_145a5fc90, e->key))
    {
        void* v = sink->b;
        void** slot = FUN_14024b470(sink->a);
        if (slot)
            *slot = v;
        result = 0;
    }
    return result;
}

int FUN_140ece640(EntryList_140ece640* list, Sink_140ece640* sink)
{
    Entry_140ece640* it = list->begin();
    Entry_140ece640* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit_140ece640(it, sink);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ece640

// @f4 0x140ece6f0
namespace f4m_140ece6f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ece6f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ece6f0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ece6f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ece6f0 {
    explicit ReadLockGuard140ece6f0(ReadWriteLock140ece6f0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ece6f0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ece6f0* lock;
};

struct Collection140ece6f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ece6f0 lock;  // 78

    void FUN_140ece6f0(void* argument);
};
// Work on the items with `argument`.
void FUN_140ece640(void* items, void* argument) throw();

// Run FUN_140ece640 on the items under the read lock.
void Collection140ece6f0::FUN_140ece6f0(void* argument)
{
    ReadLockGuard140ece6f0 guard(&lock);
    FUN_140ece640(items, argument);
}
}   // namespace f4m_140ece6f0

// @f4 0x140ece900
namespace f4m_140ece900 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint8_t cFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arRhs) const { return uiHandle == arRhs.uiHandle; }
    bool operator!=(const BSUntypedPointerHandle& arRhs) const { return uiHandle != arRhs.uiHandle; }

    uint32_t uiHandle;
};

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: PC_PDB_2019 (class and member names).  Reasoned field.
class TESForm {
public:
    uint8_t unk00[0x14];
    unsigned int uiFormID;
};

extern TESForm* DAT_145aa4388;                 // the player character
extern const ObjectRefHandle DAT_145aa4390;    // the player's handle

namespace InventoryInterface {
    // src: PC_PDB_2019 (class and member names).  Reasoned field.
    class Handle {
    public:
        Handle(ObjectRefHandle ahOwner, TESBoundObject* apObject);

        unsigned int uiID;
    };

    // src: PC_PDB_2019 (class name).  Reasoned fields.
    struct CountChangedEvent {
        CountChangedEvent(unsigned int auiOwnerFormID, unsigned int auiItemID, unsigned int auiNewCount, unsigned int auiOldCount) :
            uiOwnerFormID(auiOwnerFormID), uiItemID(auiItemID), uiNewCount(auiNewCount), uiOldCount(auiOldCount)
        {
        }

        unsigned int uiOwnerFormID;
        unsigned int uiItemID;
        unsigned int uiNewCount;
        unsigned int uiOldCount;
    };
}

// InventoryInterface::Handle::~Handle (bound in the shared symbol map under another name)
void FUN_1401a3530(InventoryInterface::Handle* apHandle);

// src: PC_PDB_2019 (class and member names)
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class BGSInventoryInterface {
public:
    uint8_t unk00[0x08];
    BSTEventSource<InventoryInterface::CountChangedEvent> kCountChangedSource;
};

extern BGSInventoryInterface* DAT_1458d4980;   // BGSInventoryInterface::pinstanceS

// Reports every item the player holds as a count change.  src: PC_PDB_2019 (class name)
class StatInventoryVisitor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        InventoryInterface::Handle kHandle(DAT_145aa4390, arItem.pObject);
        const unsigned int uiOwnerFormID = DAT_145aa4388->uiFormID;
        InventoryInterface::CountChangedEvent kEvent(uiOwnerFormID, kHandle.uiID, arItem.SumStackCounts(), 0);
        DAT_1458d4980->kCountChangedSource.Notify(kEvent);
        FUN_1401a3530(&kHandle);
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x140ece900
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(StatInventoryVisitor&) const;
}   // namespace f4m_140ece900

// @f4 0x140ece9c0
namespace f4m_140ece9c0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ece9c0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140ece9c0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140ece9c0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ece9c0 {
    explicit ReadLockGuard140ece9c0(ReadWriteLock140ece9c0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140ece9c0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140ece9c0* lock;
};

struct Collection140ece9c0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ece9c0 lock;  // 78

    void FUN_140ece9c0(void* argument);
};
// Work on the items with `argument`.
void FUN_140ece900(void* items, void* argument) throw();

// Run FUN_140ece900 on the items under the read lock.
void Collection140ece9c0::FUN_140ece9c0(void* argument)
{
    ReadLockGuard140ece9c0 guard(&lock);
    FUN_140ece900(items, argument);
}
}   // namespace f4m_140ece9c0

// @f4 0x140ecea10
namespace f4m_140ecea10 {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual Node* Get() = 0;  // vtable +0x38
};

void FUN_140ecdba0(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void FUN_140ecea10(Source* source, Arg* arg)
{
    if (Node* node = source->Get()) {
        ++node->busy;
        FUN_140ecdba0(node, arg);
        --node->busy;
    }
}
}   // namespace f4m_140ecea10

// @f4 0x140eced80
namespace f4m_140eced80 {
// FUN_140eced80: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to FUN_140ec9100
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** FUN_1401d2d00(Grid* grid, uint32_t column, uint32_t row);
uint32_t FUN_140ec9100(Visitor* visitor, Occupant* occupant);

uint32_t FUN_140eced80(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *FUN_1401d2d00(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = FUN_140ec9100(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_140eced80

// @f4 0x140ecee30
namespace f4m_140ecee30 {
uint64_t FUN_1401d2d00(uint64_t, uint32_t, uint32_t);
void FUN_1403b5b00(uint64_t, uint64_t);
void FUN_1403c2f70(uint64_t);

uint64_t FUN_140ecee30(int64_t argument1,uint64_t argument2,int64_t argument3)

{
  int64_t value1;
  uint32_t value2;
  int64_t *value3;
  uint32_t value4;
  uint32_t value5;
  
  value2 = *(uint32_t *)(argument1 + 0x10);
  value5 = 0;
  if (value2 != 0) {
    do {
      value4 = 0;
      if (value2 != 0) {
        do {
          value3 = (int64_t *)FUN_1401d2d00((uint64_t)(argument1),(uint32_t)(value5),(uint32_t)(value4));
          value1 = *value3;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (argument3 != 0) {
              if (argument3 != value1) goto finish;
              argument3 = 0;
            }
            FUN_1403b5b00((uint64_t)(value1),(uint64_t)(0));
            FUN_1403c2f70((uint64_t)(value1));
          }
finish:
          value4 = value4 + 1;
        } while (value4 < *(uint32_t *)(argument1 + 0x10));
      }
      value2 = *(uint32_t *)(argument1 + 0x10);
      value5 = value5 + 1;
    } while (value5 < value2);
  }
  return 1;
}
}   // namespace f4m_140ecee30

// @f4 0x140eceee0
namespace f4m_140eceee0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140eceee0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140eceee0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140eceee0
