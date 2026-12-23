// src/f4staging/f4blk_140070000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x140076000
namespace f4m_140076000 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140076000(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140076000

// @f4 0x140076010
namespace f4m_140076010 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140076010(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140076010

// @f4 0x140076090
namespace f4m_140076090 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140076090(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140076090

// @f4 0x140076120
namespace f4m_140076120 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140076120(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140076120

// @f4 0x140076140
namespace f4m_140076140 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140076140(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140076140

// @f4 0x140076170
namespace f4m_140076170 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140076170(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140076170

// @f4 0x1400761c0
namespace f4m_1400761c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1400761c0(ManagedObject* const& object)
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
}   // namespace f4m_1400761c0

// @f4 0x140076220
namespace f4m_140076220 {
void FUN_141b10830(void*, void*, uint32_t);

uint32_t FUN_140076220(void** self, uint32_t v)
{
    uint32_t out;
    FUN_141b10830(&out, *self, v);
    return out;
}
}   // namespace f4m_140076220

// @f4 0x140076240
namespace f4m_140076240 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t FUN_140076240(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140076240

// @f4 0x140076260
namespace f4m_140076260 {
void FUN_140076280(uint64_t* next, uint64_t* value);

void FUN_140076260(uint64_t* object, uint64_t value)
{
    uint64_t copy = value;
    FUN_140076280(object + 1, &copy);
}
}   // namespace f4m_140076260

// @f4 0x140076280
namespace f4m_140076280 {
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

// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140d09a20(uint32_t formID, uint32_t flags);
};

// A hash table: a set of pairs of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ItemPairSet {
public:
    struct Entry {
        uint64_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<unsigned___int64,BSTScatterTableDefaultHashPolicy,BSTS  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140076280(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Saves both form ids of each pair.  src: modding community (Buffout 4 PDB, name)
struct ItemPairSaver {
    void operator()(const uint64_t& pair)
    {
        uint64_t ids = pair;
        buffer->FUN_140d09a20(uint32_t(ids >> 32), 0);
        buffer->FUN_140d09a20(uint32_t(ids), 0);
    }

    BGSSaveGameBuffer* buffer;
};
}

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4
// PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(const uint64_t& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ItemPairSet::FUN_140076280<SetForEachShimFunctor<ItemPairSaver>>(SetForEachShimFunctor<ItemPairSaver>& functor)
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
}   // namespace f4m_140076280

// @f4 0x1400763a0
namespace f4m_1400763a0 {
struct HashSlot
{
    uint64_t value;
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashSlot* endOfChain;
    void* allocator;
    HashSlot* slots;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(HashSlot* slots)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, slots, false);
}

typedef void (*ClearSlot)(HashSlot* value, HashSlot* storage);

void FUN_1400763a0(HashTable* table, ClearSlot clear, bool releaseStorage)
{
    HashSlot* slot = table->slots;
    if (slot)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next)
            {
                clear(slot, slot);
                slot->next = 0;
            }
            ++slot;
        }

        if (releaseStorage)
        {
            FreeSlots(table->slots);
            table->capacity = 0;
            table->slots = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_1400763a0

// @f4 0x140076460
namespace f4m_140076460 {
struct ScatterEntry_140076460 {
    uint64_t key;
    ScatterEntry_140076460* next;

    ScatterEntry_140076460(const uint64_t& newKey, ScatterEntry_140076460* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140076460;
extern ScatterEntry_140076460* FUN_140077050(ScatterTable_140076460* table, ScatterEntry_140076460* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140076460 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140076460* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140076460* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140076460::InsertEntry(ScatterEntry_140076460* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140076460* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140076460(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140076460* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140076460* freeEntry = FUN_140077050(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140076460* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140076460(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140076460), entry, sizeof(ScatterEntry_140076460));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140076460(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140076460

// @f4 0x140076590
namespace f4m_140076590 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140077260(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140076460(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140076590(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140076460(table, table->entries, keyHash, key, value, extra)) {
        FUN_140077260(table);
    }
}
}   // namespace f4m_140076590

// @f4 0x140076700
namespace f4m_140076700 {
class IngredientItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; registers the named form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::ConcreteFormFactory(const char* name) : name(name)
{
    FUN_140151bd0(33, this);
}
}   // namespace f4m_140076700

// @f4 0x140076730
namespace f4m_140076730 {
class IngredientItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { FUN_140151bd0(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the IngredientItem object factory specialization.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<IngredientItem, 33>(name)
{}
}   // namespace f4m_140076730

// @f4 0x1400767c0
namespace f4m_1400767c0 {
// Empties a scatter table whose entries hold one item (a set: the item is both key and value): destroys the item of
// every used entry, frees the entry array and resets the counts.

typedef unsigned int uint32_t;

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(void* heap, int* state);                 // heap initialization
void FUN_141b0f2e0(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char item[8];
        Entry* next;
    };

    void FUN_1400767c0();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void FUN_1400771e0(void* key, void* value);  // destroys an entry's key and value

void ScatterTable::FUN_1400767c0()
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                FUN_1400771e0(entry->item, entry->item);
                entry->next = 0;
            }
            ++entry;
        }
        FreeMemory(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace f4m_1400767c0

// @f4 0x1400768f0
namespace f4m_1400768f0 {
class IngredientItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<IngredientItem, 33>; unregisters the form factory.
template <>
ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory()
{
    FUN_140151c30(33);
    FUN_140151af0(this);
}
}   // namespace f4m_1400768f0

// @f4 0x140076920
namespace f4m_140076920 {
class IngredientItem;
extern void FUN_140151bd0(uint8_t type, void* factory);
extern void FUN_140151c30(uint8_t type);
extern void FUN_140151af0(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        FUN_140151c30(static_cast<uint8_t>(Type));
        FUN_140151af0(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the IngredientItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<IngredientItem, 33, 5, 1>::~ConcreteObjectFormFactory()
{}
}   // namespace f4m_140076920

// @f4 0x1400769c0
namespace f4m_1400769c0 {
// Object that receives the id halves.
struct IdHalfCarrier
{
    void* target;   // 0x00
};

// Object holding the carrier the id is sent through.
struct IdHalfSource
{
    IdHalfCarrier* carrier;   // 0x00
};

void FUN_140d09a20(void* target, uint32_t value, uint32_t reserved);

// Splits the id found through the carrier into its two halves and hands each to the target.
int32_t FUN_1400769c0(IdHalfSource* source, uint64_t* id)
{
    IdHalfCarrier* carrier = source->carrier;
    uint64_t value = *id;
    FUN_140d09a20(carrier->target, (uint32_t)(value >> 32), 0);
    FUN_140d09a20(carrier->target, (uint32_t)value, 0);
    return 1;
}
}   // namespace f4m_1400769c0

// @f4 0x140076a00
namespace f4m_140076a00 {
// Holder whose first field points at the object that receives the id halves.
struct IdCarrier
{
    void* target;   // 0x00
};

void FUN_140d09a20(void* target, uint32_t value, uint32_t reserved);

// Splits the id into its two halves and hands each to the target.
int32_t FUN_140076a00(IdCarrier* carrier, uint64_t id)
{
    FUN_140d09a20(carrier->target, (uint32_t)(id >> 32), 0);
    FUN_140d09a20(carrier->target, (uint32_t)id, 0);
    return 1;
}
}   // namespace f4m_140076a00

// @f4 0x140076a54
namespace f4m_140076a54 {
struct IngredientItemPrimaryBase_140076a54 {
    virtual ~IngredientItemPrimaryBase_140076a54();
    char pad[0x128];
};

struct IngredientItemSecondaryBase_140076a54 {
    virtual ~IngredientItemSecondaryBase_140076a54();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a54, public IngredientItemSecondaryBase_140076a54 {
public:
    // src: RTTI 0x140076a54
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a54() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a54<IngredientItem>();
}   // namespace f4m_140076a54

// @f4 0x140076a60
namespace f4m_140076a60 {
struct IngredientItemPrimaryBase_140076a60 {
    virtual ~IngredientItemPrimaryBase_140076a60();
    char pad[0x138];
};

struct IngredientItemSecondaryBase_140076a60 {
    virtual ~IngredientItemSecondaryBase_140076a60();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a60, public IngredientItemSecondaryBase_140076a60 {
public:
    // src: RTTI 0x140076a60
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a60() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a60<IngredientItem>();
}   // namespace f4m_140076a60

// @f4 0x140076a6c
namespace f4m_140076a6c {
// src: RTTI and reasoned layout of the form components preceding the sound component.
// Only the primary and sound interfaces participate in this destructor adjustment.
class IngredientFormLayout : public TESForm
{
public:
    IngredientFormLayout();
    virtual ~IngredientFormLayout();

    struct Bounds
    {
        short min[3];
        short max[3];
    } bounds;

    struct ObjectTemplate
    {
        BSTArrayHeapAllocator items;
        BSTArrayBase count;
        void* defaultInstance;
    } objectTemplate;

    struct Component
    {
        const void* vtable;
        void* data;
    } previewTransform;

    const void* soundTagVtable;
    const void* fullNameVtable;
    BSFixedString fullName;
    const void* keywordFormVtable;
    const void* keywordInterface;
    class BGSKeyword** keywords;
    unsigned int keywordCount;

    struct EffectList : BSTArrayHeapAllocator, BSTArrayBase
    {
    } effects;
    unsigned int hostileCount;
    class EffectItem* actorValueEffect;
    void* preloadedResources;
    BSSpinLock preloadLock;

    struct Model
    {
        const void* vtable;
        BSFixedString path;
        void* textures;
        void* materials;
        void* addons;
        unsigned int textureCount;
        unsigned int materialCount;
        class BGSMaterialSwap* materialSwap;
        float colorRemappingIndex;
    } model;

    const void* iconVtable;
    BSFixedString icon;
    const void* weightVtable;
    float weight;
    Component equipType;
    Component destructibleObject;
};

static_assert(sizeof(IngredientFormLayout) == 0x150, "Ingredient sound component offset");

// src: RTTI
class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    class BGSSoundDescriptorForm* pickupSound;
    class BGSSoundDescriptorForm* putdownSound;
};

// src: RTTI IngredientItem, slot 0
class IngredientItem : public IngredientFormLayout, public BGSPickupPutdownSounds
{
public:
    IngredientItem();
    virtual ~IngredientItem();
};

IngredientItem::IngredientItem()
{
}
}   // namespace f4m_140076a6c

// @f4 0x140076a78
namespace f4m_140076a78 {
struct IngredientItemPrimaryBase_140076a78 {
    virtual ~IngredientItemPrimaryBase_140076a78();
    char pad[0x160];
};

struct IngredientItemSecondaryBase_140076a78 {
    virtual ~IngredientItemSecondaryBase_140076a78();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a78, public IngredientItemSecondaryBase_140076a78 {
public:
    // src: RTTI 0x140076a78
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a78() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a78<IngredientItem>();
}   // namespace f4m_140076a78

// @f4 0x140076a84
namespace f4m_140076a84 {
struct IngredientItemPrimaryBase_140076a84 {
    virtual ~IngredientItemPrimaryBase_140076a84();
    char pad[0x60];
};

struct IngredientItemSecondaryBase_140076a84 {
    virtual ~IngredientItemSecondaryBase_140076a84();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a84, public IngredientItemSecondaryBase_140076a84 {
public:
    // src: RTTI 0x140076a84
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a84() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a84<IngredientItem>();
}   // namespace f4m_140076a84

// @f4 0x140076a90
namespace f4m_140076a90 {
struct IngredientItemPrimaryBase_140076a90 {
    virtual ~IngredientItemPrimaryBase_140076a90();
    char pad[0x70];
};

struct IngredientItemSecondaryBase_140076a90 {
    virtual ~IngredientItemSecondaryBase_140076a90();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a90, public IngredientItemSecondaryBase_140076a90 {
public:
    // src: RTTI 0x140076a90
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a90() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a90<IngredientItem>();
}   // namespace f4m_140076a90

// @f4 0x140076a9c
namespace f4m_140076a9c {
struct IngredientItemPrimaryBase_140076a9c {
    virtual ~IngredientItemPrimaryBase_140076a9c();
    char pad[0x78];
};

struct IngredientItemSecondaryBase_140076a9c {
    virtual ~IngredientItemSecondaryBase_140076a9c();
};

class IngredientItem : public IngredientItemPrimaryBase_140076a9c, public IngredientItemSecondaryBase_140076a9c {
public:
    // src: RTTI 0x140076a9c
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076a9c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076a9c<IngredientItem>();
}   // namespace f4m_140076a9c

// @f4 0x140076aa8
namespace f4m_140076aa8 {
struct IngredientItemPrimaryBase_140076aa8 {
    virtual ~IngredientItemPrimaryBase_140076aa8();
    char pad[0xc8];
};

struct IngredientItemSecondaryBase_140076aa8 {
    virtual ~IngredientItemSecondaryBase_140076aa8();
};

class IngredientItem : public IngredientItemPrimaryBase_140076aa8, public IngredientItemSecondaryBase_140076aa8 {
public:
    // src: RTTI 0x140076aa8
    virtual ~IngredientItem();
};


template <class T>
void InstantiateVtable_140076aa8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140076aa8<IngredientItem>();
}   // namespace f4m_140076aa8

// @f4 0x140076ac0
namespace f4m_140076ac0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<unsigned___int64, (a set: no value)>: one slot of the hash table.
struct Unsigned___int64SetEntry {
    uint64_t key;
    Unsigned___int64SetEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    Unsigned___int64SetEntry* FUN_140076ac0(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
Unsigned___int64SetEntry* Unsigned___int64SetEntry::FUN_140076ac0(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140076ac0

// @f4 0x140076b10
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140076b10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class IngredientItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<IngredientItem, 33>* FUN_140076b10(ConcreteFormFactory<IngredientItem, 33>* object, unsigned int flags)
{
    object->ConcreteFormFactory<IngredientItem, 33>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140076b10
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140076b80
namespace f4m_140076b80 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c4f488[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfIngredientItem; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfIngredientItem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4f488;
    FUN_140151c30(33);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140076b80

// @f4 0x140076bf0
namespace f4m_140076bf0 {
class IngredientItem {
public:
    void* FUN_140076bf0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1400751e0(void* object);

void* IngredientItem::FUN_140076bf0(unsigned int flags)
{
    FUN_1400751e0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140076bf0

// @f4 0x140076c60
namespace f4m_140076c60 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* FUN_140076c60(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    return FUN_141b0efd0(DAT_1438cc980, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace f4m_140076c60

// @f4 0x140076d50
namespace f4m_140076d50 {
class MemoryManager;
class IngredientItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern IngredientItem* FUN_140075080(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)> {
public:
    virtual IngredientItem* FUN_140076d50();
};

// src: RTTI identifies the form factory specialization.
IngredientItem* ConcreteFormFactory<IngredientItem, static_cast<ENUM_FORM_ID>(33)>::FUN_140076d50()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x188;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140075080(storage);
    }
    return nullptr;
}
}   // namespace f4m_140076d50

// @f4 0x140076da0
namespace f4m_140076da0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeAllocatorEntry_140076da0(void*, void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}
}   // namespace f4m_140076da0

// @f4 0x140076e70
namespace f4m_140076e70 {
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140076e70_Entry {
    uint64_t val;
    _140076e70_Entry* next;
};

struct _140076e70_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140076e70_Entry* sentinel;
    uint64_t f18;
    _140076e70_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140076e70(const uint64_t* key, uint64_t* out);
};

bool _140076e70_Table::Find_140076e70(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    FUN_141b10830(&h, *key, 0);
    _140076e70_Entry* found = 0;
    if (entries) {
        _140076e70_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140076e70

// @f4 0x140076f00
namespace f4m_140076f00 {
class IngredientItem;

unsigned int FUN_140076f00(const IngredientItem*)
{
    return 0x1u;
}
}   // namespace f4m_140076f00

// @f4 0x140076f10
namespace f4m_140076f10 {
// Source record holding the counter at 0x18.
struct CountSource
{
    uint8_t unknown000[0x18];
    uint32_t counter;   // 0x18
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* FUN_140076f10(CountSource* source, uint32_t* destination)
{
    *destination = source->counter;
    return destination;
}
}   // namespace f4m_140076f10

// @f4 0x140076f20
namespace f4m_140076f20 {
// Source record whose counter sits at 0x1b (byte aligned).
struct CountSource1b
{
    uint8_t unknown000[0x1b];
    uint8_t counterBytes[4];   // 0x1b
};

// Copies the source's counter out and returns the destination pointer.
uint32_t* FUN_140076f20(CountSource1b* source, uint32_t* destination)
{
    *destination = *(const uint32_t*)source->counterBytes;
    return destination;
}
}   // namespace f4m_140076f20

// @f4 0x140076f30
namespace f4m_140076f30 {
class IngredientItem;

unsigned int FUN_140076f30(const IngredientItem*)
{
    return 0x54494e45u;
}
}   // namespace f4m_140076f30

// @f4 0x140076f40
namespace f4m_140076f40 {
struct Obj { char m_pad[1]; };
Obj* FUN_140076f40(Obj* self) { return (Obj*)((char*)self + 0x178); }
}   // namespace f4m_140076f40

// @f4 0x140076f50
namespace f4m_140076f50 {
void *FUN_140076f50(void *object) {
  return static_cast<char *>(object) + 0x178;
}
}   // namespace f4m_140076f50

// @f4 0x140076f60
namespace f4m_140076f60 {
class IngredientItem;

unsigned int FUN_140076f60(const IngredientItem*)
{
    return 0x8u;
}
}   // namespace f4m_140076f60

// @f4 0x140076f70
namespace f4m_140076f70 {
// Returns zero.
int FUN_140076f70() { return 0; }
}   // namespace f4m_140076f70

// @f4 0x140076f80
namespace f4m_140076f80 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: IngredientItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetIngredientItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x21);
}
}   // namespace f4m_140076f80

// @f4 0x140076f90
namespace f4m_140076f90 {
// src: RTTI ?$ConcreteFormFactory@VIngredientItem@@$0CB@, virtual slot 2 of the
// concrete form factory instantiated for IngredientItem; it hands back the form
// it created, held in the pointer at offset 8.
struct ConcreteFormFactoryIngredientItem
{
    int32_t unk00;
    void *unk08;
};

void *FUN_140076f90(ConcreteFormFactoryIngredientItem *self)
{
    return self->unk08;
}
}   // namespace f4m_140076f90

// @f4 0x140076fa0
namespace f4m_140076fa0 {
// Tests a single bit in a 16-bit flag field. // src: reasoned name

bool TestFlag(void* self, unsigned int bit)
{
    unsigned short flags = *(unsigned short*)((char*)self + 0x180);
    return (flags & (1u << bit)) != 0;
}
}   // namespace f4m_140076fa0

// @f4 0x140076fb0
namespace f4m_140076fb0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140076fb0 { uint64_t key; ScatterEntry_140076fb0* next; };

struct ScatterTable_140076fb0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140076fb0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140076fb0* entries;

    __forceinline ScatterEntry_140076fb0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140076fb0* result = 0;
        if (entries) {
            ScatterEntry_140076fb0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140076fb0 {
    uint8_t pad0[0x8];
    ScatterTable_140076fb0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140076fb0(Owner_140076fb0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140076fb0
