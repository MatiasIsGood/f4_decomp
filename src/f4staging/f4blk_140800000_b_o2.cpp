// src/f4staging/f4blk_140800000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x14080b000
namespace f4m_14080b000 {
// The fade entity the alpha is applied to.  src: reasoned name
struct Entity {
    char pad00[0x30];
    float field30;    // +0x30
    char pad34[0x10];
    float field44;    // +0x44
    float field48;    // +0x48
    float field4c;    // +0x4c
};

// The fade state passed in.  src: RTTI (FadeState14171e100)
struct FadeState14171e100 {
    char pad00[0x30];
    Entity* field30;  // +0x30
    char pad38[0x78];
    float fieldb0;    // +0xb0
};

extern "C" void FUN_141c14c80(Entity* entity, float value, bool flag);

// The fade alpha accessor, bound in the shared symbol map.  src: RTTI
float GetFadeAlpha(const FadeState14171e100* state);

// Applies the fade alpha and reports the fade progress.  src: reasoned name
bool FUN_14080b000(void* self, const FadeState14171e100* state, float* progress)
{
    Entity* entity = state->field30;
    if (entity != NULL) {
        float alpha = GetFadeAlpha(state);
        entity->field30 = alpha;
        if (!(alpha >= 0.0f))
            entity->field30 = 0.0f;

        FUN_141c14c80(entity, state->fieldb0, true);

        *progress = (entity->field4c - entity->field48) / entity->field44;
        return true;
    }

    return false;
}
}   // namespace f4m_14080b000

// @f4 0x14080b5c0
namespace f4m_14080b5c0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14080b5c0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14080b5c0

// @f4 0x14080b650
namespace f4m_14080b650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14080b650(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14080b650

// @f4 0x14080b6a0
namespace f4m_14080b6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14080b6a0(ManagedObject* const& object)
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
}   // namespace f4m_14080b6a0

// @f4 0x14080b700
namespace f4m_14080b700 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_14080b700(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_14080b700

// @f4 0x14080b770
namespace f4m_14080b770 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_14080b430(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_14080b770(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_14080b430(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_14080b770(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14080b770

// @f4 0x14080b840
namespace f4m_14080b840 {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void FUN_14171d840(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { FUN_14171d840(this, source); }

    char unk[0x18];
};

// src: reasoned name (one instance of an uninitialized-fill template). Constructs count items in place from the source.
void FUN_14080b840(BuiltItem18* items, int32_t count, const ItemSource18* source)
{
    if (count > 0) {
        BuiltItem18* item = items;
        uint64_t left = static_cast<uint32_t>(count);
        do {
            new (item) BuiltItem18(source);
            ++item;
        } while (--left);
    }
}
}   // namespace f4m_14080b840

// @f4 0x14080b950
namespace f4m_14080b950 {
// src: reasoned name. An object with a 16-bit use count in the low half of the word at +8 (the high half at +0xA
// says whether counting is live); virtual slot 3 deletes it.
class HalfCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 03 (reasoned name)

    union {
        volatile long countWord;  // 08
        struct {
            uint16_t count;       // 08
            uint16_t live;        // 0A
        };
    };
};

// src: reasoned name. An owner holding a counted object at +0x10.
struct HalfCountedHolder10 {
    char unk00[0x10];
    HalfCountedObject* object;  // 10
};

// src: reasoned name (one instance of a template). Drops the holder's use of the object (deleting it with the last
// use) and forgets it.
void FUN_14080b950(HalfCountedHolder10* holder)
{
    HalfCountedObject* object = holder->object;
    if (object && object->live) {
        long old;
        long updated;
        do {
            old = object->countWord;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->countWord, updated, old) != old);
        if ((updated & 0xffff) == 0) {
            object->DeleteThis();
        }
    }
    holder->object = 0;
}
}   // namespace f4m_14080b950

// @f4 0x14080b9d0
namespace f4m_14080b9d0 {
// src: reasoned name. An object with a 16-bit use count in the low half of the word at +8 (the high half at +0xA
// says whether counting is live); virtual slot 3 deletes it.
class HalfCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // 03 (reasoned name)

    union {
        volatile long countWord;  // 08
        struct {
            uint16_t count;       // 08
            uint16_t live;        // 0A
        };
    };
};

// src: reasoned name. An owner holding a counted object at +0x8.
struct HalfCountedHolder8 {
    char unk00[0x8];
    HalfCountedObject* object;  // 8
};

// src: reasoned name (one instance of a template). Drops the holder's use of the object (deleting it with the last
// use) and forgets it.
void FUN_14080b9d0(HalfCountedHolder8* holder)
{
    HalfCountedObject* object = holder->object;
    if (object && object->live) {
        long old;
        long updated;
        do {
            old = object->countWord;
            updated = (old & 0xffff0000) | ((old - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&object->countWord, updated, old) != old);
        if ((updated & 0xffff) == 0) {
            object->DeleteThis();
        }
    }
    holder->object = 0;
}
}   // namespace f4m_14080b9d0

// @f4 0x14080ba40
namespace f4m_14080ba40 {
extern "C" void* DAT_142d05838;
extern "C" void* DAT_145a58618;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

struct IGamebryoSequenceGeneratorHolderSingleton_14080ba40 {
    void* vtable;
};

extern "C" IGamebryoSequenceGeneratorHolderSingleton_14080ba40* FUN_14080ba40(IGamebryoSequenceGeneratorHolderSingleton_14080ba40* self, uint32_t flags)
{
    self->vtable = &DAT_142d05838;
    DAT_145a58618 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14080ba40

// @f4 0x14080baa0
namespace f4m_14080baa0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d05838;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_14080baa0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d05838;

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
}   // namespace f4m_14080baa0

// @f4 0x14080bb00
namespace f4m_14080bb00 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14080bb00(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14080bb00(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14080bb00

// @f4 0x14080bb60
namespace f4m_14080bb60 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the CRC32 of an eight-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU64V32 {
    uint64_t key;            // 00
    uint32_t value;          // 08
    uint32_t pad0C;          // 0C
    ScatterEntryU64V32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with eight-byte keys and four-byte values).
struct ScatterTableU64V32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU64V32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU64V32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool FUN_14080bb60(ScatterTableU64V32* table, const uint64_t* key, uint32_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    ScatterEntryU64V32* found = 0;
    if (table->entries) {
        ScatterEntryU64V32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace f4m_14080bb60

// @f4 0x14080bd20
namespace f4m_14080bd20 {
// src: reasoned name. What each item is built from.
struct ItemSource18;

void FUN_14171d840(void* item, const ItemSource18* source) throw();  // the item's constructor

// src: reasoned name. One 0x18-byte item built from a source.
struct BuiltItem18 {
    explicit BuiltItem18(const ItemSource18* source) { FUN_14171d840(this, source); }

    char unk[0x18];
};

// src: reasoned name. A growable array of built items: the block, the count and the capacity (top two bits are
// flags).
struct BuiltItemArray {
    BuiltItem18* items;         // 00
    int32_t count;              // 08
    uint32_t capacityAndFlags;  // 0C
};

struct ArrayHeapGlobal;
extern ArrayHeapGlobal DAT_14382a4d0;  // the heap the array grows on

void FUN_1414d7200(ArrayHeapGlobal* heap, BuiltItemArray* array, uint32_t itemSize);  // grows the array

// src: reasoned name (push_back, one instance of the template). Grows the array when full, builds the new item from
// the source and counts it.
void FUN_14080bd20(BuiltItemArray* array, const ItemSource18* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(&DAT_14382a4d0, array, sizeof(BuiltItem18));
    }
    new (&array->items[array->count]) BuiltItem18(source);
    ++array->count;
}
}   // namespace f4m_14080bd20

// @f4 0x14080bd80
namespace f4m_14080bd80 {
// Havok object model types, layouts from the PDB. // src: PDB 1.10.155

struct hkbEventPayload;

struct hkbEventPayloadVTable
{
    void* reserved[3];
    void (__fastcall* deleteThisReferencedObject)(hkbEventPayload* self);
};

struct RefCountBits
{
    uint16_t m_refCount;
    uint16_t m_memSize;
};

union hkRefCount
{
    volatile long m_memSizeAndRefCount;
    RefCountBits m_bits;
};

// hkbEventPayload : hkReferencedObject // src: PDB 1.10.155
struct hkbEventPayload
{
    hkbEventPayloadVTable* vtable; // 0x00
    hkRefCount m_count;            // 0x08
};

// hkbEventBase // src: PDB 1.10.155
struct hkbEventBase
{
    int m_id;                    // 0x00
    hkbEventPayload* m_payload;  // 0x08
};

// hkbEventProperty : hkbEventBase // src: PDB 1.10.155
struct hkbEventProperty : hkbEventBase
{
};

// hkbEventProperty::setPayload // src: PDB 1.10.155
void FUN_14080bd80(hkbEventProperty* self, hkbEventPayload* payload)
{
    if (payload != nullptr && payload->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = payload->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous + 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&payload->m_count.m_memSizeAndRefCount, updated, previous) !=
                 previous);
    }

    hkbEventPayload* oldPayload = self->m_payload;
    if (oldPayload != nullptr && oldPayload->m_count.m_bits.m_memSize != 0)
    {
        long previous;
        long updated;
        do
        {
            previous = oldPayload->m_count.m_memSizeAndRefCount;
            updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
        } while (_InterlockedCompareExchange(&oldPayload->m_count.m_memSizeAndRefCount, updated, previous) !=
                 previous);
        if ((uint16_t)updated == 0)
            oldPayload->vtable->deleteThisReferencedObject(oldPayload);
    }

    self->m_payload = payload;
}
}   // namespace f4m_14080bd80

// @f4 0x14080bea0
namespace f4m_14080bea0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_14080bea0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_14080bea0

// @f4 0x14080bef0
namespace f4m_14080bef0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14080bef0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14080bef0
