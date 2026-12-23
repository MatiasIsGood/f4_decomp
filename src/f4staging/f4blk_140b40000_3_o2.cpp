// src/f4staging/f4blk_140b40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>

// @f4 0x140b43030
namespace f4m_140b43030 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b43030(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b43030

// @f4 0x140b430e0
namespace f4m_140b430e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140b430e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140b430e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140b430e0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140b430e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140b430e0(void* context, Entry140b430e0** item)
{
    EntryManager140b430e0* manager = DAT_1438ccfd0;
    Entry140b430e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140b430e0

// @f4 0x140b43130
namespace f4m_140b43130 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b43130(ManagedObject* const& object)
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
}   // namespace f4m_140b43130

// @f4 0x140b431b0
namespace f4m_140b431b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b431b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b431b0

// @f4 0x140b431d0
namespace f4m_140b431d0 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b431d0(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b431d0

// @f4 0x140b43260
namespace f4m_140b43260 {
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
int FUN_140b43260(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b43260

// @f4 0x140b432a0
namespace f4m_140b432a0 {
void FUN_1400115b0(void* apArg1);

int FUN_140b432a0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140b432a0

// @f4 0x140b432e0
namespace f4m_140b432e0 {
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
int FUN_140b432e0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140b432e0

// @f4 0x140b43310
namespace f4m_140b43310 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_140b43310(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140b43310

// @f4 0x140b43330
namespace f4m_140b43330 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140b43330(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140b43330

// @f4 0x140b433b0
namespace f4m_140b433b0 {
// The 16-byte element walked by the clear loop.
struct Entry {
    uint32_t field00;
    uint32_t field04;
    void*    field08;
};

// The array that the loop clears: size at +4, two range fields after it and
// the element block at +0x20.
struct Inner {
    uint32_t unk00;
    uint32_t count;      // +0x04
    uint32_t count10;    // +0x08
    uint32_t count14;    // +0x0c
    uint8_t  unk18[0x10];
    Entry*   data;       // +0x20
};

struct Container {
    uint8_t vtablePad[8];
    Inner   inner;       // +0x08
};

extern void FUN_140b44eb0(void* object, void* field);
extern void FUN_140b435b0(Inner* inner, Container** source);

void FUN_140b433b0(Container* self, Container* source)
{
    if (self == source)
        return;

    Entry* entry = source->inner.data;
    if (entry != 0) {
        uint32_t count = source->inner.count;
        while (count != 0) {
            --count;
            if (entry->field08 != 0) {
                FUN_140b44eb0(entry, &entry->field04);
                entry->field08 = 0;
            }
            ++entry;
        }
    } else {
        source->inner.count = 0;
    }

    uint32_t count = source->inner.count;
    source->inner.count10 = count;
    source->inner.count14 = count;
    Container* temp = source;
    FUN_140b435b0(&self->inner, &temp);
}
}   // namespace f4m_140b433b0

// @f4 0x140b43450
namespace f4m_140b43450 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b43450(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b43450

// @f4 0x140b434a0
namespace f4m_140b434a0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b434a0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b434a0

// @f4 0x140b434f0
namespace f4m_140b434f0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b434f0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b434f0

// @f4 0x140b43540
namespace f4m_140b43540 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b43540(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b43540

// @f4 0x140b435b0
namespace f4m_140b435b0 {
// One pending record: a key, a value and the link that marks it as live.  src: reasoned name
struct PendingEntry {
    uint32_t key;    // 0x00
    uint32_t value;  // 0x04
    void* link;      // 0x08
};

// The list of pending records.  src: reasoned name
struct PendingList {
    uint32_t unknown00;              // 0x00
    uint32_t count;                  // 0x04
    unsigned char unknown08[0x18];   // 0x08
    PendingEntry* entries;           // 0x20
};

// The bucket array of the table the records are inserted into.  src: reasoned name
struct EntryTable {
    unsigned char unknown00[0x20];  // 0x00
    void* buckets;                  // 0x20
};

// The result slot of the hash routine and the padding that follows it.  src: reasoned name
struct HashSlot {
    volatile uint32_t value;  // 0x00, written by the hash routine
    uint32_t padding;         // 0x04
};

extern "C" void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern "C" char FUN_140b439e0(EntryTable* table, void* buckets, uint32_t hash, const PendingEntry* entry,
                             const uint32_t* value, const uint32_t* extra);
extern "C" void FUN_140b45880(EntryTable* table);

// True while p is inside the range and its record has no link yet.  src: reasoned name
inline bool Skip(PendingEntry* p, const PendingEntry* end)
{
    return p < end && p->link == 0;
}

// Inserts every live record of the pending list into the entry table, growing the
// table and retrying when the insert cannot complete.
// src: reasoned name
void InsertPendingEntries(PendingList* list, void** holder)
{
    PendingEntry* it = 0;
    PendingEntry* end1 = 0;
    if (list->entries) {
        it = list->entries;
        end1 = it + list->count;
        while (Skip(it, end1))
            ++it;
    }

    PendingEntry* end2 = 0;
    if (list->entries)
        end2 = list->entries + list->count;

    for (; it != end2; ) {
        EntryTable* table = (EntryTable*)((char*)*holder + 8);
        uint32_t* value = &it->value;
        HashSlot hash;
        uint32_t extra;
        FUN_141b107a0((uint32_t*)&hash.value, it->key, 0);
        uint32_t h = hash.value;
        while (!FUN_140b439e0(table, table->buckets, h, it, value, &extra))
            FUN_140b45880(table);
        do {
            ++it;
        } while (it < end1 && it->link == 0);
    }
}
}   // namespace f4m_140b435b0

// @f4 0x140b436d0
namespace f4m_140b436d0 {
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

// A head part.  src: RTTI
class BGSHeadPart {
public:
    // The kind of a head part.  src: modding community (Buffout 4 PDB, name)
    enum HeadPartType {
        kMisc = 0
    };
};

// The character creation menu.  src: RTTI
class LooksMenu {
public:
    // LooksMenu::ChangeHeadPart  // src: modding community (Buffout 4 PDB)
    void FUN_140b420b0(BGSHeadPart::HeadPartType type, uint32_t index);
};

// A hash table: head part types to head parts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class HeadPartTable {
public:
    struct Entry {
        BGSHeadPart::HeadPartType key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a1c8c96848843568cbf775cadd3cfdf7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_140b436d0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a1c8c96848843568cbf775cadd3cfdf7_: puts each head part on (its type has no name in C++).
struct ChangeHeadPartsa1c8c968 {
    BSContainer::ForEachResult operator()(BGSHeadPart::HeadPartType& type, uint32_t& index)
    {
        menu->FUN_140b420b0(type, index);
        return BSContainer::kContinue;
    }

    LooksMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void HeadPartTable::FUN_140b436d0<ChangeHeadPartsa1c8c968>(ChangeHeadPartsa1c8c968& functor)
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
}   // namespace f4m_140b436d0

// @f4 0x140b43770
namespace f4m_140b43770 {
// Private type for FUN_140b43770 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool FUN_140b43770(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace f4m_140b43770

// @f4 0x140b437d0
namespace f4m_140b437d0 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkChargenCharacterUpdateEventPtrArray& array, BSTEventSinkChargenCharacterUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkChargenCharacterUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b437d0

// @f4 0x140b43830
namespace f4m_140b43830 {
struct BSTEventSinkLooksMenuEvent;  // BSTEventSink<LooksMenuEvent>

// BSTArray<BSTEventSink<LooksMenuEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkLooksMenuEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LooksMenuEvent>*, BSTEventSink<LooksMenuEvent>*>: tells whether two items are the same.
struct BSTEventSinkLooksMenuEventEqualFunctor {
    bool operator()(const BSTEventSinkLooksMenuEvent* a, const BSTEventSinkLooksMenuEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLooksMenuEventPtrArray& array, BSTEventSinkLooksMenuEvent*& key, BSTEventSinkLooksMenuEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkLooksMenuEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b43830

// @f4 0x140b43890
namespace f4m_140b43890 {
// A container whose element storage is a flat array of pointers.  The layout is stand-in:
// data at offset 0, count at offset 0x10.
struct PointerArray {
    void** data;      // 0x00
    uint64_t unk08;   // 0x08
    uint32_t count;   // 0x10
};

// Returns whether the array contains the pointer value pointed to by key.
bool FUN_140b43890(PointerArray* self, void** key) {
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < self->count && found == (uint32_t)-1; ++i) {
        if (self->data[i] == *key) {
            found = i;
        }
    }
    return found != (uint32_t)-1;
}
}   // namespace f4m_140b43890

// @f4 0x140b438f0
namespace f4m_140b438f0 {
extern "C" void FUN_141b0f450(void *pool, int *state);
extern "C" void FUN_141b0f2e0(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void FUN_140b438f0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::FUN_140b438f0(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140b438f0

// @f4 0x140b439e0
namespace f4m_140b439e0 {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140b44d50(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140b439e0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140b44d50(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140b439e0

// @f4 0x140b43b50
namespace f4m_140b43b50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140b439e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140b45880(Object* object);

// Retries an operation until it succeeds.
void FUN_140b43b50(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140b439e0(object, object->field_20, value, id, arg, extra))
        FUN_140b45880(object);
}
}   // namespace f4m_140b43b50

// @f4 0x140b43be0
namespace f4m_140b43be0 {
class NiAVObject;
class NiNode;
class CollisionObject;
class CollisionTraversalState;

struct CollisionNodeChildren {
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t extent;
};

void FUN_141d80640(CollisionObject* object, uint32_t* filterInfo);

// src: reasoned name from setting collision filter bit 19 on the scene object and its descendants.
uint32_t SetSceneCollisionFilterBit19(NiAVObject* object, CollisionTraversalState* traversal)
{
    uint32_t index = 0;
    uint32_t result = 0;
    if (object) {
        CollisionObject* collision = *reinterpret_cast<CollisionObject**>(
            reinterpret_cast<unsigned char*>(object) + 0x100);
        if (collision) {
            typedef void* (*GetBody)(CollisionObject*);
            GetBody* getBody = *reinterpret_cast<GetBody**>(collision);
            if (getBody[25](collision)) {
                uint32_t filterInfo;
                FUN_141d80640(collision, &filterInfo);
                filterInfo = (filterInfo & 0xffff) | (1u << 19);
                typedef void (*SetFilterInfo)(CollisionObject*, uint32_t);
                SetFilterInfo* setFilter = *reinterpret_cast<SetFilterInfo**>(collision);
                setFilter[48](collision, filterInfo);
            }
        }

        typedef NiNode* (*AsNode)(NiAVObject*);
        AsNode* asNode = *reinterpret_cast<AsNode**>(object);
        NiNode* node = asNode[4](object);
        if (node) {
            const CollisionNodeChildren* children = reinterpret_cast<const CollisionNodeChildren*>(
                reinterpret_cast<unsigned char*>(node) + 0x128);
            const uint32_t count = children->extent;
            if (count != 0) {
                do {
                    if (result == 1) {
                        break;
                    }
                    NiAVObject* child = children->entries[index];
                    result = SetSceneCollisionFilterBit19(child, traversal);
                    ++index;
                } while (index < count);
            }
        }
    }
    return result;
}
}   // namespace f4m_140b43be0

// @f4 0x140b43cc0
namespace f4m_140b43cc0 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140b43cc0(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140b43cc0

// @f4 0x140b43d80
namespace f4m_140b43d80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b43d80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b43d80

// @f4 0x140b43ef0
namespace f4m_140b43ef0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b44bd0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LooksMenu creator with the UI, creating the UI on first use.  src: STRING "LooksMenu"
Registration* FUN_140b43ef0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "LooksMenu", FUN_140b44bd0, argument);
    return registration;
}
}   // namespace f4m_140b43ef0

// @f4 0x140b43f50
namespace f4m_140b43f50 {
void FUN_140b43fd0(char*);
extern char DAT_142d1e238[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140b43f50(char* p0)
{
    FUN_140b43fd0(p0);
    *reinterpret_cast<char**>(p0) = DAT_142d1e238;
    *reinterpret_cast<char**>((p0 + 0x38)) = 0;
    *reinterpret_cast<uint32_t*>((p0 + 0x10)) = 0;
    return p0;
}
}   // namespace f4m_140b43f50

// @f4 0x140b43fd0
namespace f4m_140b43fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    unsigned int m20; // +0x20
    int m24; // +0x24
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    unsigned int m30; // +0x30
    unsigned char m34; // +0x34
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_142d1e218[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_141b41d70(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

Object* FUN_140b43fd0(Object* apArg1)
{
    apArg1->m8 = 0xffffffff;
    apArg1->m10 = 7;
    apArg1->mc = 0;
    apArg1->m18 = 0;
    apArg1->m24 = 0;
    apArg1->m20 = 0xffffffff;
    apArg1->m0 = DAT_142d1e218;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41d70(&apArg1->m28, DAT_1458d4170);
    apArg1->m30 = 0xffffffff;
    apArg1->m34 = 0;
    return apArg1;
}
}   // namespace f4m_140b43fd0
