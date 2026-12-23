// src/f4staging/f4blk_140d10000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include "TESForm.h"
#include "BSTArray_inst.h"

// @f4 0x140d16020
namespace f4m_140d16020 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d16020(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d16020

// @f4 0x140d160a0
namespace f4m_140d160a0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140d160a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d160a0

// @f4 0x140d16130
namespace f4m_140d16130 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d16130(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d16130

// @f4 0x140d16150
namespace f4m_140d16150 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140d16150(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140d16150

// @f4 0x140d16180
namespace f4m_140d16180 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d16180(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140d16180

// @f4 0x140d161d0
namespace f4m_140d161d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d161d0(ManagedObject* const& object)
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
}   // namespace f4m_140d161d0

// @f4 0x140d16230
namespace f4m_140d16230 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140d16230(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140d16230

// @f4 0x140d162a0
namespace f4m_140d162a0 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140d162a0(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_140d162a0

// @f4 0x140d16310
namespace f4m_140d16310 {
// Adds a created magic item to the created-object list, or bumps the count of a matching item already listed.

// src: RTTI
class MagicItem {
public:
    virtual ~MagicItem();
};

// src: RTTI
class EnchantmentItem : public MagicItem {
};

// src: RTTI
class EffectItem;

// src: PC_PDB_2019 (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2>
    uint32_t Add(A1 arg1, A2 arg2)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(this->data) + index) T(arg1, arg2);
        }
        return index;
    }
};

class BGSCreatedObjectManager {
public:
    // src: PC_PDB_2019
    struct CreatedMagicItemData {
        CreatedMagicItemData(MagicItem* item, uint32_t refCount) : item(item), refCount(refCount) {}

        MagicItem* item;
        uint32_t refCount;
    };
};

uint32_t FUN_140d168d0(const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& items, const BSTArray<EffectItem, BSTArrayHeapAllocator>& effects);

namespace MagicItemCreationHelpers {

template <class T>
T* AddCreatedItem(BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& items, const BSTArray<EffectItem, BSTArrayHeapAllocator>& effects, T* (*create)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool), bool flag)
{
    uint32_t index = FUN_140d168d0(items, effects);
    T* result;
    if (index < items.size && (result = dynamic_cast<T*>(static_cast<BGSCreatedObjectManager::CreatedMagicItemData*>(items.data)[index].item)) != 0) {
        ++static_cast<BGSCreatedObjectManager::CreatedMagicItemData*>(items.data)[index].refCount;
    } else {
        result = create(effects, flag);
        items.Add(result, 1u);
    }
    return result;
}

// src: PC_PDB_2019 0x140d16310
template EnchantmentItem* AddCreatedItem<EnchantmentItem>(BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>&, const BSTArray<EffectItem, BSTArrayHeapAllocator>&, EnchantmentItem* (*)(const BSTArray<EffectItem, BSTArrayHeapAllocator>&, bool), bool);

}
}   // namespace f4m_140d16310

// @f4 0x140d163f0
namespace f4m_140d163f0 {
struct Pair16_140d163f0 { uint64_t a; uint64_t b; };

struct ScatterEntry_140d163f0 {
    uint32_t key;
    Pair16_140d163f0 val;
    ScatterEntry_140d163f0* next;
};

struct OutFunctor_140d163f0 {
    Pair16_140d163f0* outVal;
};

struct ScatterTable_140d163f0 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry_140d163f0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_140d163f0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140d163f0& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140d163f0
bool ScatterTable_140d163f0::ConditionalRemoveAt(ScatterEntry_140d163f0* entries, uint32_t hash, const uint32_t& key, OutFunctor_140d163f0& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry_140d163f0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry_140d163f0* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry_140d163f0* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry_140d163f0), next, sizeof(ScatterEntry_140d163f0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d163f0

// @f4 0x140d164d0
namespace f4m_140d164d0 {
struct ScatterTableEntry140d164d0
{
    uint64_t key;
    ScatterTableEntry140d164d0* next;
};

struct ScatterTable140d164d0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140d164d0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_140d164d0(ScatterTable140d164d0* table, ScatterTableEntry140d164d0* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140d164d0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140d164d0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry140d164d0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d164d0

// @f4 0x140d165f0
namespace f4m_140d165f0 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t FUN_140d165f0(Object* object, void** source, uint32_t start, bool (*predicate)(Entry*, void*))
{
    uint32_t count = object->count;
    uint32_t result = -1;
    for (uint32_t index = start; index < count && result == -1; ++index)
    {
        if (predicate(&object->entries[index], *source))
            result = index;
    }
    return result;
}
}   // namespace f4m_140d165f0

// @f4 0x140d16660
namespace f4m_140d16660 {
struct Obj {
    virtual void* Destroy(int flags);
};

struct Item {
    Obj* obj;
    uint64_t other;
};

class ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Item* begin() const { return empty() ? 0 : static_cast<Item*>(data); }
    Item* end() const { return empty() ? 0 : static_cast<Item*>(data) + size; }
};

extern void* DAT_1458cf080;
void FUN_14010ec30(void* a, void* b);

int FUN_140d16660(ItemArray* arr)
{
    for (Item& it : *arr) {
        Obj* o = it.obj;
        FUN_14010ec30(DAT_1458cf080, o);
        if (o) {
            o->Destroy(1);
        }
        it.obj = nullptr;
    }
    return 1;
}
}   // namespace f4m_140d16660

// @f4 0x140d166f0
namespace f4m_140d166f0 {
void FUN_140d167c0(void* self, void** value);

void FUN_140d166f0(void* self, void* value)
{
    void* saved = value;
    FUN_140d167c0((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140d166f0

// @f4 0x140d16710
namespace f4m_140d16710 {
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

// A spell, enchantment or other magic item.  src: RTTI
class MagicItem : public TESForm {
};

// The data handler.  src: RTTI
class TESDataHandler {
public:
    // TESDataHandler::ReleaseForm  // src: modding community (Buffout 4 PDB)
    void FUN_14010ec30(TESForm* form);
};

// The TESDataHandler singleton.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// The data of a magic item the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSCreatedObjectManager {
public:
    struct CreatedMagicItemData {
        MagicItem* item;
        uint32_t refCount;
    };
};

// A hash table: ids to the magic items the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CreatedItemTable {
public:
    struct Entry {
        uint32_t key;
        BGSCreatedObjectManager::CreatedMagicItemData value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::FreeFunc>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140d16710(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Releases and deletes each magic item the game made.  src: modding community (Buffout 4 PDB, name)
struct FreeFunc {
    void operator()(MagicItem* item)
    {
        DAT_1458cf080->FUN_14010ec30(item);
        delete item;
    }

    BSContainer::ForEachResult operator()(uint32_t& id, BGSCreatedObjectManager::CreatedMagicItemData& data)
    {
        MagicItem* item = data.item;
        DAT_1458cf080->FUN_14010ec30(item);
        delete item;
        return BSContainer::kContinue;
    }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void CreatedItemTable::FUN_140d16710<FreeFunc>(FreeFunc& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140d16710

// @f4 0x140d167c0
namespace f4m_140d167c0 {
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

// A spell, enchantment or other magic item.  src: RTTI
class MagicItem : public TESForm {
};

// The data handler.  src: RTTI
class TESDataHandler {
public:
    // TESDataHandler::ReleaseForm  // src: modding community (Buffout 4 PDB)
    void FUN_14010ec30(TESForm* form);
};

// The TESDataHandler singleton.  src: reasoned
extern TESDataHandler* DAT_1458cf080;

// The data of a magic item the game made.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSCreatedObjectManager {
public:
    struct CreatedMagicItemData {
        MagicItem* item;
        uint32_t refCount;
    };
};

// A hash table: a set of magic items.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class MagicItemSet {
public:
    struct Entry {
        MagicItem* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<MagicItem*,BSTScatterTableDefaultHashPolicy,BSTScatter  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140d167c0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Releases and deletes each magic item the game made.  src: modding community (Buffout 4 PDB, name)
struct FreeFunc {
    void operator()(MagicItem* item)
    {
        DAT_1458cf080->FUN_14010ec30(item);
        delete item;
    }

    BSContainer::ForEachResult operator()(uint32_t& id, BGSCreatedObjectManager::CreatedMagicItemData& data)
    {
        MagicItem* item = data.item;
        DAT_1458cf080->FUN_14010ec30(item);
        delete item;
        return BSContainer::kContinue;
    }
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(MagicItem*& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void MagicItemSet::FUN_140d167c0<SetForEachShimFunctor<FreeFunc>>(SetForEachShimFunctor<FreeFunc>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140d167c0

// @f4 0x140d168d0
namespace f4m_140d168d0 {
struct EffectItemData
{
    float fMagnitude;               // 0x00
    int32_t iArea;                  // 0x04
    int32_t iDuration;              // 0x08
};

struct EffectItem
{
    EffectItemData Data;            // 0x00
    void* pEffectSetting;           // 0x10
    float fRawCost;                 // 0x18
    uint32_t uiPadding1C;           // 0x1C
    void* pConditionsHead;          // 0x20
};

extern "C" bool FUN_14006cfe0(const EffectItem* apLeft, const EffectItem* apRight);

struct MagicItem
{
    uint8_t cBaseData[0x98];        // 0x00
    BSTArray<EffectItem*, BSTArrayHeapAllocator> EffectsA;  // 0x98

    const EffectItem* GetEffect(uint32_t auiIndex) const
    {
        return (auiIndex < EffectsA.size) ? static_cast<EffectItem* const*>(EffectsA.data)[auiIndex] : 0;
    }
};

namespace BGSCreatedObjectManager
{
    struct CreatedMagicItemData
    {
        MagicItem* pItem;           // 0x00
        void* pExtra;               // 0x08
    };
}

// Functor comparing a created magic item's effect list against the target effect array.
struct MatchEffectsLambda
{
    const BSTArray<EffectItem, BSTArrayHeapAllocator>& rEffects;

    bool operator()(const BGSCreatedObjectManager::CreatedMagicItemData& arData) const
    {
        MagicItem* pItem = arData.pItem;
        const BSTArray<EffectItem, BSTArrayHeapAllocator>& arEffects = rEffects;
        if (!pItem || arEffects.size != pItem->EffectsA.size)
            return false;
        bool bMatch = true;
        for (uint32_t i = 0; i < arEffects.size && bMatch; ++i)
        {
            const EffectItem* pOther = pItem->GetEffect(i);
            const EffectItem* pBase = static_cast<const EffectItem*>(arEffects.data);
            bMatch = !FUN_14006cfe0(&pBase[i], pOther);
        }
        return bMatch;
    }
};

// src: PC_PDB_2019 0x140d168d0
unsigned int IndexForMatch(
    const BSTArray<BGSCreatedObjectManager::CreatedMagicItemData, BSTArrayHeapAllocator>& arArray,
    MatchEffectsLambda aFunc)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < arArray.size; ++i)
    {
        if (aFunc(static_cast<const BGSCreatedObjectManager::CreatedMagicItemData*>(arArray.data)[i]))
        {
            uiResult = i;
            break;
        }
    }
    return uiResult;
}
}   // namespace f4m_140d168d0

// @f4 0x140d169a0
namespace f4m_140d169a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_140d169a0(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_140d169a0

// @f4 0x140d16a60
namespace f4m_140d16a60 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_140d16a60(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140d16a60

// @f4 0x140d16b20
namespace f4m_140d16b20 {
struct TemporaryArrayStorage
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern void FUN_140d16660(TemporaryArrayStorage* array, void* owner);

// src: reasoned name; processes a temporary array and releases any remaining allocation.
void ProcessAndReleaseTemporaryArray(void* owner, TemporaryArrayStorage* array)
{
    FUN_140d16660(array, owner);
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_140d16b20

// @f4 0x140d16b50
#pragma push_macro("MemoryManager_140d16b50")
namespace f4m_140d16b50 {
// addr: 0x140d16b50
// src: reasoned from PC_PDB_2019 0x140d16b50

#define MemoryManager_140d16b50 MemoryManager

class MemoryManager_140d16b50;
extern unsigned int DAT_1438cce00;
extern MemoryManager_140d16b50 DAT_1438cc980;

class MemoryManager_140d16b50
{
public:
    static MemoryManager_140d16b50& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        return DAT_1438cc980;
    }
    void Deallocate(void* apMemory, bool abAligned);


protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void Free(void* apMemory)
{
    MemoryManager_140d16b50::GetSingleton().Deallocate(apMemory, false);
}

struct CreatedMagicItemData_140d16b50
{
    uint8_t unk00[0x10];
};

struct Entry_140d16b50
{
    uint32_t uiKey;
    uint32_t pad04;
    CreatedMagicItemData_140d16b50 value;
    Entry_140d16b50* pNext;

    void FUN_140d183f0(CreatedMagicItemData_140d16b50* apValue);
};

struct FreeFunc_140d16b50;

struct ScatterTable_140d16b50
{
    void FUN_140d16710(FreeFunc_140d16b50* apFunc);

    uint32_t pad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x20 - 0x10];
    Entry_140d16b50* pEntries;
};

struct HashMap_140d16b50
{
    uint8_t unk00[8];
    ScatterTable_140d16b50 table;
};

struct FreeFunc_140d16b50
{
    void FUN_140d16b50(HashMap_140d16b50& arContainer);
};

void FreeFunc_140d16b50::FUN_140d16b50(HashMap_140d16b50& arContainer)
{
    ScatterTable_140d16b50& t = arContainer.table;
    t.FUN_140d16710(this);
    if (t.pEntries)
    {
        uint32_t i = t.uiCapacity;
        Entry_140d16b50* p = t.pEntries;
        while (i)
        {
            --i;
            if (p->pNext)
            {
                p->FUN_140d183f0(&p->value);
                p->pNext = 0;
            }
            ++p;
        }
        Free(t.pEntries);
        t.pEntries = 0;
        t.uiCapacity = 0;
    }
    else
    {
        t.uiCapacity = 0;
    }
    t.uiFree = 0;
    t.uiLastFree = 0;
}
}   // namespace f4m_140d16b50
#pragma pop_macro("MemoryManager_140d16b50")

// @f4 0x140d16c00
namespace f4m_140d16c00 {
extern "C" void FUN_140d167c0(void* self, void* value);
extern "C" void FUN_140d18400(void* self, void* value);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140d16c00 {
    uint8_t unk00[4];
    uint32_t unk04;
    uint8_t unk08[4];
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" void FUN_140d16c00(Cls_140d16c00* self, void* value)
{
    uint8_t* rbp = reinterpret_cast<uint8_t*>(value) + 8;
    void* local = self;
    FUN_140d167c0(rbp, &local);
    void* rbx = *reinterpret_cast<void**>(rbp + 0x20);
    if (rbx != nullptr) {
        uint32_t edi = *reinterpret_cast<uint32_t*>(rbp + 4);
        if (edi != 0) {
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    FUN_140d18400(rbx, rbx);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
        rbx = *reinterpret_cast<void**>(rbp + 0x20);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, rbx, false);
        *reinterpret_cast<void**>(rbp + 0x20) = nullptr;
    }
    *reinterpret_cast<uint64_t*>(rbp + 4) = 0;
    *reinterpret_cast<uint32_t*>(rbp + 0xc) = 0;
}
}   // namespace f4m_140d16c00

// @f4 0x140d16cc0
namespace f4m_140d16cc0 {
typedef uint32_t _Key_140d16cc0;
struct _Val_140d16cc0 { uint64_t a; uint64_t b; };
struct _Entry_140d16cc0 { _Key_140d16cc0 key; uint32_t pad04; _Val_140d16cc0 val; _Entry_140d16cc0* next; };

extern "C" {
    _Entry_140d16cc0* FUN_140d181f0(void* table, _Entry_140d16cc0* entries);
    void FUN_141b107a0(uint32_t* outHash, _Key_140d16cc0 key, uint32_t seed);
}

static inline void FillEntry_140d16cc0(_Entry_140d16cc0* dst, _Key_140d16cc0 key, const _Val_140d16cc0& val, _Entry_140d16cc0* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_140d16cc0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_140d16cc0* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert_140d16cc0(_Entry_140d16cc0* entries, uint32_t hash, const _Key_140d16cc0& key, const _Val_140d16cc0& val);
};

bool _Table_140d16cc0::Insert_140d16cc0(_Entry_140d16cc0* entries, uint32_t hash, const _Key_140d16cc0& key, const _Val_140d16cc0& val) {
    bool inserted = false;
    if (entries) {
        _Entry_140d16cc0* slot = &entries[(capacity - 1) & hash];
        _Key_140d16cc0 k = key;
        if (!slot->next) {
            FillEntry_140d16cc0(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_140d16cc0* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_140d16cc0* spare = FUN_140d181f0(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b107a0(&homeHash, slot->key, 0);
                    _Entry_140d16cc0* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry_140d16cc0(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_140d16cc0* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_140d16cc0), slot, sizeof(_Entry_140d16cc0));
                        prev->next = spare;
                        FillEntry_140d16cc0(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140d16cc0

// @f4 0x140d16e60
namespace f4m_140d16e60 {
struct ScatterEntry_140d16e60 {
    uint64_t key;
    ScatterEntry_140d16e60* next;

    ScatterEntry_140d16e60(const uint64_t& newKey, ScatterEntry_140d16e60* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140d16e60;
extern ScatterEntry_140d16e60* FUN_140d18240(ScatterTable_140d16e60* table, ScatterEntry_140d16e60* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140d16e60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d16e60* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140d16e60* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140d16e60::InsertEntry(ScatterEntry_140d16e60* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d16e60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140d16e60(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d16e60* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140d16e60* freeEntry = FUN_140d18240(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140d16e60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140d16e60(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140d16e60), entry, sizeof(ScatterEntry_140d16e60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140d16e60(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d16e60

// @f4 0x140d16f90
namespace f4m_140d16f90 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140d16cc0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140d184d0(Object* object);

// Retries an operation until it succeeds.
void FUN_140d16f90(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140d16cc0(object, object->field_20, value, id, arg, extra))
        FUN_140d184d0(object);
}
}   // namespace f4m_140d16f90
