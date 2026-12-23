// src/f4staging/f4blk_1410b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"

// @f4 0x1410bd040
namespace f4m_1410bd040 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t FUN_1410bb250(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1410bd040(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1410bd040(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_1410bb250(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd040

// @f4 0x1410bd150
namespace f4m_1410bd150 {
class Actor;
class TESObjectREFR;
class TESFile;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;

// src: modding community (form header and weapon form identifier)
class TESForm {
public:
    virtual ~TESForm();

    enum FormType : uint8_t {
        Weapon = 0x2B
    };

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: reasoned name (partial layout through the base weapon's animation type)
class TESObjectWEAP : public TESForm {
public:
    // Unmapped weapon form components and default instance data.
    uint32_t : 32;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64, : 64, : 64, : 64, : 64;
    uint64_t : 64, : 64, : 64, : 64;
    uint32_t : 32;
    uint16_t : 16;
    uint8_t : 8;
    // src: reasoned name (weapon types accepted by the gun range calculation)
    enum WeaponType : uint8_t {
        Gun = 7,
        AlternateGun = 9
    };
    WeaponType weaponType;

    bool IsRangedGun() const
    {
        return weaponType == Gun || weaponType == AlternateGun;
    }
};

// src: modding community (object and instance-data pair)
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: PC_PDB_2019 0x1412403e0
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

// src: reasoned name (an object instance stored with its equipment metadata)
class EquippedItem {
public:
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    EquippedItemData* equipData;
};

// src: reasoned name (minimum and maximum distances calculated together)
class CombatRange {
public:
    float minRange;
    float maxRange;

    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

// src: PC_PDB_2019 0x1410b8170
// src: PC_PDB_2019 0x1410b7a30
class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range,
        TESForm* ammunition);
};

// src: PC_PDB_2019 0x1412403e0
class CombatAIFormulas {
public:
    static float CalcRangedGunAccurateRange(Actor& actor, TESObjectREFR* target,
        const BGSObjectInstanceT<TESObjectWEAP>& weapon);
};

extern const float DAT_142c48d68;

namespace BSContainer {
    // src: reasoned name (completion result of a full traversal)
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: reasoned name (captured actor, target and accumulated range)
struct AttackRangeContext {
    Actor& actor;
    TESObjectREFR*& target;
};

// src: reasoned name (tracks the longest accurate range across equipped items)
struct AccurateAttackRangeVisitor {
    const void* visitContext;
    const AttackRangeContext& context;
    float& maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& item = equipped.item;
        if (CombatUtilities::IsOffensiveItem(item)) {
            const AttackRangeContext& attack = context;
            TESObjectREFR* target = attack.target;
            Actor& actor = attack.actor;
            CombatRange range;
            CombatUtilities::CalculateItemRanges(&actor, item, range, nullptr);

            float itemRange = range.maxRange;
            const TESForm* object = item.object;
            float accurateRange = object && object->formType == TESForm::Weapon &&
                    static_cast<const TESObjectWEAP*>(object)->IsRangedGun()
                ? CombatAIFormulas::CalcRangedGunAccurateRange(actor, target,
                      static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(item))
                : DAT_142c48d68;
            if (itemRange >= accurateRange)
                itemRange = accurateRange;
            maxRange = maxRange > itemRange ? maxRange : itemRange;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1410bd150
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

template <>
template <>
BSContainer::ForEachResult
BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach(const AccurateAttackRangeVisitor& functor) const
{
    // Q14: Initialize both iterators before the independent begin and end checks.
    const EquippedItem* last = nullptr;
    const EquippedItem* first = nullptr;
    if (size != 0)
        first = static_cast<const EquippedItem*>(data);
    if (size != 0)
        last = static_cast<const EquippedItem*>(data) + size;
    for (; first != last; ++first) {
        if (functor(*first) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace f4m_1410bd150

// @f4 0x1410bd260
namespace f4m_1410bd260 {
// Each element is tested against two values carried by the caller's context.
int FUN_1410bd710(void* element, void* first, void* second);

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
int FUN_1410bd260(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1410bd710(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd260

// @f4 0x1410bd2e0
namespace f4m_1410bd2e0 {
class Actor;
class TESForm;

class BGSObjectInstance {
public:
    TESForm* object;           // +0x00
    void* instanceData;        // +0x08
};

class CombatRange {
public:
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}

    float minRange;            // +0x00
    float maxRange;            // +0x04
};

class CombatUtilities {
public:
    // Q14: noalias stands in for what the game's compiler saw of this function (it fills the range and keeps no
    // address), so the range's zero store is placed as in the game.
    __declspec(noalias) static void CalculateItemRanges(Actor* a_actor, const BGSObjectInstance& a_item, CombatRange& a_range,
                                    TESForm* a_ammo);
};

struct Form_1410bd2e0 {
    uint8_t unk00[0x1a];
    uint8_t formType;          // +0x1a
    uint8_t unk1b[0x2cf - 0x1b];
    int8_t level;              // +0x2cf

    int32_t GetLevel() const { return level; }
};

struct Entry_1410bd2e0 {
    BGSObjectInstance item;    // +0x00 (item.object is the form)
    uint8_t unk10[0x18];
};

template <class T>
class Iter_1410bd2e0 {
public:
    explicit Iter_1410bd2e0(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_1410bd2e0& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_1410bd2e0& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_1410bd2e0 {
    Iter_1410bd2e0<Entry_1410bd2e0> begin()
    {
        Entry_1410bd2e0* first = 0;
        if (size) {
            first = data;
        }
        return Iter_1410bd2e0<Entry_1410bd2e0>(first);
    }
    Iter_1410bd2e0<Entry_1410bd2e0> end()
    {
        Entry_1410bd2e0* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_1410bd2e0<Entry_1410bd2e0>(last);
    }

    Entry_1410bd2e0* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_1410bd2e0 {
    void* unk00;
    Actor*** actor;            // +0x08
    float* best;               // +0x10
};

// The longest reach among the equipped weapons whose level is not 8.
uint32_t FUN_1410bd2e0(EntryArray_1410bd2e0& a_array, const Functor_1410bd2e0& a_functor)
{
    for (Entry_1410bd2e0& entry : a_array) {
        Form_1410bd2e0* form = reinterpret_cast<Form_1410bd2e0*>(entry.item.object);
        if (form->formType == 0x2b) {
            if (form->level != 8) {
                Actor** const actor = *a_functor.actor;
                CombatRange range;
                CombatUtilities::CalculateItemRanges(*actor, entry.item, range, 0);
                float& best = *a_functor.best;
                best = best > range.maxRange ? best : range.maxRange;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1410bd2e0

// @f4 0x1410bd380
namespace f4m_1410bd380 {
class BGSObjectInstance;

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0.0f), maxRange(0.0f) {}
};

class CombatUtilities {
public:
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};

struct EquippedItem {
    uint64_t item0;
    uint64_t item8;
    uint64_t item10;
    uint64_t item18;
    uint64_t item20;
};

struct ActorHolder {
    Actor* actor;
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern bool FUN_1410ba610(void* ctx, const EquippedItem& item);

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

struct CalcRangeFunctor {
    void* filterCtx;
    ActorHolder** holder;
    float* maxRange;

    BSContainer::ForEachResult operator()(const EquippedItem& equipped) const
    {
        if (FUN_1410ba610(filterCtx, equipped)) {
            const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1410bd380
BSContainer::ForEachResult FUN_1410bd380(const BSTArray<EquippedItem, BSTArrayHeapAllocator>& arr, const CalcRangeFunctor& functor)
{
    const EquippedItem* last = 0;
    const EquippedItem* it = 0;
    if (arr.size != 0) {
        it = static_cast<const EquippedItem*>(arr.data);
    }
    if (arr.size != 0) {
        last = static_cast<const EquippedItem*>(arr.data) + arr.size;
    }
    for (; it != last; ++it) {
        functor(*it);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bd380

// @f4 0x1410bd420
namespace f4m_1410bd420 {
struct Element
{
    uint8_t unknown000[0x14];
};

struct Visitor
{
    uint64_t unknown000;
};

uint32_t FUN_1410b9710(uint64_t context, Element* element);

class ElementArray
{
public:
    uint32_t FUN_1410bd420(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1410bd420(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = FUN_1410b9710(visitor->unknown000, element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd420

// @f4 0x1410bd4a0
namespace f4m_1410bd4a0 {
class Actor;
class TESForm;
class BGSObjectInstance;

class CombatRange {
public:
    float minRange;
    float maxRange;
    CombatRange() : minRange(0), maxRange(0) {}
};

class CombatUtilities {
public:
    static bool IsOffensiveItem(const BGSObjectInstance& item);  // src: PC_PDB_2019 0x1410b8170
    static void CalculateItemRanges(Actor* actor, const BGSObjectInstance& item, CombatRange& range, TESForm* form);  // src: PC_PDB_2019 0x1410b7a30
};

struct EquippedItem {
    char item[0x28];
};

struct ActorHolder {
    Actor* actor;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

inline float GetItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
{
    CombatRange range;
    CombatUtilities::CalculateItemRanges(apActor, arItem, range, 0);
    return range.maxRange;
}

// Captures of the lambda in the combat utilities' range scan.
struct RangeScanLambda {
    void* unusedCapture;
    ActorHolder** holder;
    float* maxRange;

    ForEachResult operator()(const EquippedItem& equipped) const
    {
        const BGSObjectInstance& inst = *reinterpret_cast<const BGSObjectInstance*>(&equipped);
        if (CombatUtilities::IsOffensiveItem(inst)) {
            const float fRange = GetItemMaxRange((*holder)->actor, inst);
            *maxRange = (*maxRange > fRange) ? *maxRange : fRange;
        }
        return kContinue;
    }
};

template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<EquippedItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* first = 0;
        if (size)
            first = static_cast<const EquippedItem*>(data);
        return first;
    }
    const EquippedItem* end() const
    {
        const EquippedItem* last = 0;
        if (size)
            last = static_cast<const EquippedItem*>(data) + size;
        return last;
    }
};

// src: PC_PDB_2019 0x1410bd4a0
ForEachResult FUN_1410bd4a0(const BSTArray<EquippedItem, BSTArrayHeapAllocator>* array, const RangeScanLambda& functor)
{
    const EquippedItem* it = array->begin();
    const EquippedItem* end = array->end();
    for (; it != end; ++it)
        functor(*it);
    return kContinue;
}
}   // namespace f4m_1410bd4a0

// @f4 0x1410bd540
namespace f4m_1410bd540 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class Actor;
class TESForm;

class BGSObjectInstance
{
public:
    void* pObject;
    void* pInstanceData;
};

class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}

    float fMinRange;
    float fMaxRange;
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arItem);
    static void CalculateItemRanges(Actor* apActor, const BGSObjectInstance& arItem, CombatRange& arRange, TESForm* apAmmo);

    static float CalculateItemMaxRange(Actor* apActor, const BGSObjectInstance& arItem)
    {
        CombatRange range;
        CalculateItemRanges(apActor, arItem, range, 0);
        return range.fMaxRange;
    }
};

extern float DAT_142c48d68;

struct EquippedItem
{
    BGSObjectInstance kItem;
    void* pSlot;
    void* pItemData;
    uint32_t uiStackID;
};

struct FindMinimumItemRange
{
    Actor*& pActor;
    float& fMinimumRange;

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        float fRange;
        if (CombatUtilities::IsOffensiveItem(arItem.kItem))
        {
            fRange = CombatUtilities::CalculateItemMaxRange(pActor, arItem.kItem);
        }
        else
        {
            fRange = DAT_142c48d68;
        }
        float fMin = fMinimumRange;
        if (fMin >= fRange)
        {
            fMin = fRange;
        }
        fMinimumRange = fMin;
        return BSContainer::kContinue;
    }
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    const EquippedItem* begin() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data);
        }
        return p;
    }

    const EquippedItem* end() const
    {
        const EquippedItem* p = 0;
        if (this->size)
        {
            p = static_cast<const EquippedItem*>(this->data) + this->size;
        }
        return p;
    }

    BSContainer::ForEachResult ForEach(const FindMinimumItemRange& aFunctor) const;
};

// src: PC_PDB_2019 0x1410bd540
BSContainer::ForEachResult EquippedItemArray::ForEach(const FindMinimumItemRange& aFunctor) const
{
    const EquippedItem* it = begin();
    const EquippedItem* last = end();
    for (; it != last; ++it)
    {
        if (aFunctor(*it) != BSContainer::kContinue)
        {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1410bd540

// @f4 0x1410bd5e0
namespace f4m_1410bd5e0 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t FUN_1410be7e0(Element* element);
};

class ElementArray
{
public:
    uint32_t FUN_1410bd5e0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1410bd5e0(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->FUN_1410be7e0(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1410bd5e0

// @f4 0x1410bd710
namespace f4m_1410bd710 {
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
uint32_t FUN_1410bd710(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1410bd710(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1410bd710

// @f4 0x1410bdb20
namespace f4m_1410bdb20 {
// Acquires the lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct EventHandler {
    int FUN_1410bd380(void* event);
};

struct LockedHandlerOwner {
    BSSpinLock* FUN_140e7ace0();
    EventHandler* FUN_140e7ad00();
    int FUN_1410bdb20(void* event);
};

int LockedHandlerOwner::FUN_1410bdb20(void* event) {
    BSSpinLock* lock = FUN_140e7ace0();
    if (lock)
        FUN_1400244d0(lock, 0);
    int result;
    EventHandler* handler = FUN_140e7ad00();
    if (handler)
        result = handler->FUN_1410bd380(event);
    else
        result = 1;
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1410bdb20

// @f4 0x1410bdd40
namespace f4m_1410bdd40 {
// Lock-protected helper: acquires a guard, runs two callbacks and releases the guard.
// src: reasoned name
void FUN_1400244d0(BSSpinLock* lock, uint32_t reserved);
BSSpinLock* FUN_140e7ace0(void* arg);
void* FUN_140e7ad00(void* arg);
int FUN_1410bd540(void* object, void* value);

int FUN_1410bdd40(void* arg1, void* arg2)
{
    BSSpinLock* lock = FUN_140e7ace0(arg1);
    if (lock)
        FUN_1400244d0(lock, 0);

    void* object = FUN_140e7ad00(arg1);
    int result;
    if (object)
        result = FUN_1410bd540(object, arg2);
    else
        result = 1;

    if (lock) {
        long count = static_cast<long>(lock->lockCount);
        long newCount = count - 1;
        if (newCount == 0) {
            lock->owningThread = static_cast<uint32_t>(newCount);
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1410bdd40

// @f4 0x1410bde60
namespace f4m_1410bde60 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_1410bd990(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_1410bde60(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_1410bd990(process, 0x2b, &slot);
}
}   // namespace f4m_1410bde60

// @f4 0x1410bde80
namespace f4m_1410bde80 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_1410bdbb0(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_1410bde80(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_1410bdbb0(process, 0x2b, &slot);
}
}   // namespace f4m_1410bde80

// @f4 0x1410bdea0
namespace f4m_1410bdea0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

struct StaticAvoidNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* a_cur) : m_cur(a_cur) {}
    const T& operator*() const { return *m_cur; }
    const T* operator->() const { return m_cur; }
    BSTArrayConstIterator& operator++() { ++m_cur; return *this; }
    bool operator!=(const BSTArrayConstIterator& a_rhs) const { return m_cur != a_rhs.m_cur; }
private:
    const T* m_cur;
};

struct StaticAvoidNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    typedef BSTArrayConstIterator<StaticAvoidNode> const_iterator;

    const_iterator begin() const
    {
        // Q14: ternary avoids early return altering inner-loop register priorities
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const StaticAvoidNode*>(data) + size);
    }

    template <class Fn>
    BSContainer::ForEachResult ForEach(const Fn& a_fn) const
    {
        BSContainer::ForEachResult res = BSContainer::Continue;
        for (const_iterator node = begin(), nodeEnd = end(); node != nodeEnd; ++node)
        {
            res = a_fn(*node);
            if (res != BSContainer::Continue)
            {
                break;
            }
        }
        return res;
    }
};

struct AvoidTableEntry
{
    const void* key;
    StaticAvoidNodeArray* value;
    uint64_t next;
};

struct AvoidTable
{
    uint32_t unk00;
    uint32_t m_size;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    AvoidTableEntry* m_entries;

    struct ConstIterator
    {
        const AvoidTableEntry* m_cur;
        const AvoidTableEntry* m_end;

        ConstIterator(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
            : m_cur(a_cur), m_end(a_end)
        {
        }

        const AvoidTableEntry& operator*() const { return *m_cur; }
        const AvoidTableEntry* operator->() const { return m_cur; }

        static bool IsUnoccupied(const AvoidTableEntry* a_cur, const AvoidTableEntry* a_end)
        {
            return a_cur < a_end && !a_cur->next;
        }

        ConstIterator& operator++()
        {
            do
            {
                ++m_cur;
            } while (m_cur < m_end && !m_cur->next);
            return *this;
        }

        bool operator!=(const ConstIterator& a_rhs) const { return m_cur != a_rhs.m_cur; }
    };

    ConstIterator begin() const
    {
        const AvoidTableEntry* cur = 0;
        const AvoidTableEntry* endPtr = 0;
        if (m_entries)
        {
            cur = m_entries;
            endPtr = m_entries + m_size;
            while (ConstIterator::IsUnoccupied(cur, endPtr))
            {
                ++cur;
            }
        }
        return ConstIterator(cur, endPtr);
    }

    ConstIterator end() const
    {
        const AvoidTableEntry* endPtr = m_entries ? m_entries + m_size : 0;
        return ConstIterator(endPtr, endPtr);
    }

    template <class Fn>
    void ForEachImpl(const Fn& a_functor) const;
};

struct AvoidInnerFunctor;
extern "C" BSContainer::ForEachResult FUN_1410b9710(AvoidInnerFunctor* self, const StaticAvoidNode* node);

struct AvoidInnerWrapper
{
    AvoidInnerFunctor* fn;

    BSContainer::ForEachResult operator()(const StaticAvoidNode& node) const
    {
        return FUN_1410b9710(fn, &node);
    }
};

struct AvoidForEachFunctor
{
    BSContainer::ForEachResult* result;
    AvoidInnerFunctor* inner;

    BSContainer::ForEachResult operator()(const AvoidTableEntry& entry) const
    {
        AvoidInnerWrapper w = { inner };
        *result = entry.value->ForEach(w);
        return *result;
    }
};

// src: PC_PDB_2019 0x1410bdea0
template <>
void AvoidTable::ForEachImpl<AvoidForEachFunctor>(const AvoidForEachFunctor& a_functor) const
{
    ConstIterator it = begin();
    ConstIterator endIt = end();
    BSContainer::ForEachResult res = BSContainer::Continue;
    while (it != endIt && res == BSContainer::Continue)
    {
        res = a_functor(*it);
        ++it;
    }
}
}   // namespace f4m_1410bdea0

// @f4 0x1410bdfb0
namespace f4m_1410bdfb0 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* FUN_141b10d00(uint32_t* size);
bool FUN_141b10d50(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* FUN_1410bdfb0(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    FUN_141b10d00(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    FUN_141b10d50(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace f4m_1410bdfb0
