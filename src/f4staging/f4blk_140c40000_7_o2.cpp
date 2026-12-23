// src/f4staging/f4blk_140c40000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c470b0
namespace f4m_140c470b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140c46f40(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140c476a0(Object* object);

// Retries an operation until it succeeds.
void FUN_140c470b0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140c46f40(object, object->field_20, value, id, arg, extra))
        FUN_140c476a0(object);
}
}   // namespace f4m_140c470b0

// @f4 0x140c472a0
namespace f4m_140c472a0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140c47640(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140c472a0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140c47640(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c472a0

// @f4 0x140c473f0
namespace f4m_140c473f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_140c473f0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140c473f0

// @f4 0x140c47440
namespace f4m_140c47440 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140c47440(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140c47440

// @f4 0x140c474f0
namespace f4m_140c474f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140c474f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140c474f0

// @f4 0x140c47570
namespace f4m_140c47570 {
// BSTScatterTableEntry<uint, IPipboyThrottledValue*>: one slot of the hash table.
struct UintIPipboyThrottledValueEntry {
    uint32_t key;
    void* value;
    UintIPipboyThrottledValueEntry* next;
};

// BSTScatterTableKernel for keys uint and values IPipboyThrottledValue*: the counts of a hash table.
struct UintIPipboyThrottledValueEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIPipboyThrottledValueEntry* GetNewEntry(UintIPipboyThrottledValueEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIPipboyThrottledValueEntry* UintIPipboyThrottledValueEntryKernel::GetNewEntry(UintIPipboyThrottledValueEntry* entries)
{
    UintIPipboyThrottledValueEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140c47570

// @f4 0x140c47640
namespace f4m_140c47640 {
// Does nothing (an empty override or callback).
void FUN_140c47640()
{
}
}   // namespace f4m_140c47640

// @f4 0x140c47650
namespace f4m_140c47650 {
// Returns the object itself so callers can use the instance as the result.
void *FUN_140c47650(void *object)
{
    return object;
}
}   // namespace f4m_140c47650

// @f4 0x140c47660
namespace f4m_140c47660 {
// Returns its argument unchanged.
void *FUN_140c47660(void *value)
{
    return value;
}
}   // namespace f4m_140c47660

// @f4 0x140c47670
namespace f4m_140c47670 {
extern char DAT_143786158;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140c47670() const;
};

const void* BGSProcedureRangeExecState::FUN_140c47670() const
{
    return &DAT_143786158;
}
}   // namespace f4m_140c47670

// @f4 0x140c47680
namespace f4m_140c47680 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c47680(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c47680

// @f4 0x140c47690
namespace f4m_140c47690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140c47690(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140c47690

// @f4 0x140c476a0
namespace f4m_140c476a0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140c476a0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_140c476a0* next;
};

struct Table_FUN_140c476a0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140c476a0* entries;
};

void FUN_140c478b0(Table_FUN_140c476a0* table, Entry_FUN_140c476a0* entries, unsigned int hash, Entry_FUN_140c476a0* source);

void FUN_140c476a0(Table_FUN_140c476a0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140c476a0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140c476a0* entries = (Entry_FUN_140c476a0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140c476a0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140c476a0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140c478b0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140c476a0

// @f4 0x140c477b0
namespace f4m_140c477b0 {
// FUN_140c477b0: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table_140c477b0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c46d10(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner_140c477b0
{
	void*           vtbl;   // 00
	Table_140c477b0 table;  // 08

	void FUN_140c477b0(const uint32_t& a_key, void* a_value);
};
void Owner_140c477b0::FUN_140c477b0(const uint32_t& a_key, void* a_value)
{
	Table_140c477b0* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c46d10(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c477b0

// @f4 0x140c47810
namespace f4m_140c47810 {
struct Registry;
struct RegistryEntry;
struct RegistryValue;

struct RemovedValue
{
    RegistryValue** output;
};

bool FUN_140c46d10(Registry* registry, RegistryEntry* entries, uint32_t hash,
                   const uint32_t& key, const RemovedValue& callback);

bool FUN_140c47810(Registry* registry, RegistryEntry* entries, uint32_t hash,
                   const uint32_t& key, RegistryValue** output)
{
    RemovedValue callback = {output};
    return FUN_140c46d10(registry, entries, hash, key, callback);
}
}   // namespace f4m_140c47810

// @f4 0x140c47840
namespace f4m_140c47840 {
// FUN_140c47840: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140c47840
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140c46d10(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void FUN_140c47840(const uint32_t& a_key, void* a_value);
};

void Table_140c47840::FUN_140c47840(const uint32_t& a_key, void* a_value)
{
	Table_140c47840* t = this;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140c46d10(t->entries, hash, a_key, value);
}
}   // namespace f4m_140c47840

// @f4 0x140c478b0
namespace f4m_140c478b0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140c47570(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140c478b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140c47570(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140c478b0

// @f4 0x140c47a00
namespace f4m_140c47a00 {
uint32_t FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t seed);
bool FUN_140c46f40(void* table, void* nodes, uint32_t hash, uint32_t* key, void** value, void* slot);
void FUN_140c476a0(void* table);

// Open-addressed class map owned by the pathing factory manager.  src: RTTI
struct ClassMapTable
{
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t unk0C;
    void* unk10;
    void* unk18;
    void* nodes;
};

__forceinline void InsertWithGrow(ClassMapTable* table, uint32_t hash, uint32_t* key, void** value)
{
    bool slot;
    while (!FUN_140c46f40(table, table->nodes, hash, key, value, &slot))
    {
        FUN_140c476a0(table);
    }
}

void FUN_140c47a00(ClassMapTable* table, uint32_t* key, void** value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    InsertWithGrow(table, hash, key, value);
}
}   // namespace f4m_140c47a00

// @f4 0x140c47ac0
namespace f4m_140c47ac0 {
extern int32_t DAT_145a69d70;

class PipboyValue {
public:
    PipboyValue(uint64_t value);
    virtual ~PipboyValue();
    uint32_t id;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t pade[0x2];
    uint64_t value;
};

PipboyValue::PipboyValue(uint64_t value)
    : id((uint32_t)DAT_145a69d70), flagA(1), flagB(1), value(value)
{
    ++DAT_145a69d70;
}
}   // namespace f4m_140c47ac0

// @f4 0x140c47af0
namespace f4m_140c47af0 {
// The destructor of PipboyValue: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class PipboyValue {
public:
    virtual ~PipboyValue();
};

PipboyValue::~PipboyValue()
{
}
}   // namespace f4m_140c47af0

// @f4 0x140c47b10
namespace f4m_140c47b10 {
// Stand-in for the object this accessor reads a counter from.
struct CounterObject
{
    void *unk00;
    int unk08;
};

int FUN_140c47b10(CounterObject *self)
{
    return self->unk08;
}
}   // namespace f4m_140c47b10

// @f4 0x140c47b20
namespace f4m_140c47b20 {
class Stream_140c47b20;

void FUN_141b0a730(Stream_140c47b20* stream, const void* data, uint32_t size) throw();

class PipboyValue_140c47b20
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual uint8_t GetType();

    uint32_t id;        // 0x08
    uint8_t pad[1];
    uint8_t dirty;      // 0x0d

    void FUN_140c47b20(Stream_140c47b20** stream);
};

void PipboyValue_140c47b20::FUN_140c47b20(Stream_140c47b20** stream)
{
    union { uint8_t byte; uint32_t word; } tmp;
    tmp.byte = GetType();
    FUN_141b0a730(*stream, &tmp, 1);
    tmp.word = id;
    FUN_141b0a730(*stream, &tmp, 4);
    dirty = 0;
}
}   // namespace f4m_140c47b20

// @f4 0x140c47b80
namespace f4m_140c47b80 {
// name: tail-called by 16 functions

// src: reasoned name (walks a linked list of nodes, initializing each node's two flags to 1 and

struct FlagNode {
    uint32_t pad[3];
    uint8_t initialized;
    uint8_t done;
    uint8_t pad2[2];
    FlagNode* next;
};

void MarkNodeChainDone_140c47b80(FlagNode* node)
{
    for (;;) {
        if (node->initialized && node->done)
            return;
        node->initialized = 1;
        node->done = 1;
        node = node->next;
        if (!node)
            return;
    }
}
}   // namespace f4m_140c47b80

// @f4 0x140c47bb0
namespace f4m_140c47bb0 {
// Reasoned: marks this node and its unmarked parents (flag 0xc, parent 0x10).
struct FUN_140c47bb0_Node
{
    void FUN_140c47bb0();

    uint8_t          unk00[0xc];
    bool             marked; // 0xc
    uint8_t          unkPad[3];
    FUN_140c47bb0_Node*     parent; // 0x10
};

void FUN_140c47bb0_Node::FUN_140c47bb0()
{
    FUN_140c47bb0_Node* node = this;
    if (node->marked)
        return;
    do
    {
        node->marked = true;
        node = node->parent;
    } while (node && !node->marked);
}
}   // namespace f4m_140c47bb0

// @f4 0x140c47be0
namespace f4m_140c47be0 {
// Reasoned: marks this node and its unmarked parents (flag 0xd, parent 0x10).
struct FUN_140c47be0_Node
{
    void FUN_140c47be0();

    uint8_t          unk00[0xd];
    bool             marked; // 0xd
    uint8_t          unkPad[2];
    FUN_140c47be0_Node*     parent; // 0x10
};

void FUN_140c47be0_Node::FUN_140c47be0()
{
    FUN_140c47be0_Node* node = this;
    if (node->marked)
        return;
    do
    {
        node->marked = true;
        node = node->parent;
    } while (node && !node->marked);
}
}   // namespace f4m_140c47be0

// @f4 0x140c47c10
namespace f4m_140c47c10 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 1, then answers 1).
uint32_t FUN_140c47c10(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c47c10

// @f4 0x140c47c30
namespace f4m_140c47c30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVPipboyValue@@)
class PipboyValue {
public:
    virtual ~PipboyValue() {}
};

// src: RTTI (slot 0 of PipboyValue's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyValue* object, unsigned int flags)
{
    object->PipboyValue::~PipboyValue();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c47c30

// @f4 0x140c47cf0
namespace f4m_140c47cf0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c47cf0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c47cf0

// @f4 0x140c47d40
namespace f4m_140c47d40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c47d40(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c47d40

// @f4 0x140c47d90
namespace f4m_140c47d90 {
// addr: 0x140c47d90
// src: RTTI, PC_PDB_2019 0x140c47d90 (PipboyWorkshopData constructor; member names from the class layout
// of the same build, the three tables are named by address)

class PipboyThrottleManager;
class PipboyValue;

extern void* DAT_142d2cba8[];   // table for the PipboyDataGroup part
extern void* DAT_142d2cbd0[];   // table for the actor value event sink part
extern void* DAT_142d2cbe8[];   // table for the workshop mode event sink part
extern char DAT_143786198[];
extern char DAT_14378619c[];
extern char DAT_1437861a0[];

struct HashMap_140c47d90
{
    uint8_t pad00[0xc];
    uint32_t uiSize;        // 0C
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    void* pEntrySentinel;   // 18
    uint8_t pad20[0x8];
    void* pEntries;         // 28

    void SetEmpty(void* apSentinel) throw()
    {
        uiSize = 0;
        uiFree = 0;
        uiGood = 0;
        pEntrySentinel = apSentinel;
        pEntries = 0;
    }
};

struct PipboyWorkshopData_140c47d90;

void FUN_140c05010(PipboyWorkshopData_140c47d90* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct PipboyWorkshopData_140c47d90
{
    void** vtblDataGroup;                      // 00
    uint8_t pad08[0x90];
    void** vtblActorValueSink;                 // 98
    void** vtblWorkshopModeSink;               // A0
    PipboyValue* rWorkshopArray;               // A8
    HashMap_140c47d90 WorkshopMap;             // B0
    HashMap_140c47d90 RatingUpdateFunctions;   // E0
    HashMap_140c47d90 GetValueFunctions;       // 110

    PipboyWorkshopData_140c47d90* FUN_140c47d90(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray);
};

PipboyWorkshopData_140c47d90* PipboyWorkshopData_140c47d90::FUN_140c47d90(PipboyThrottleManager& arThrottleManager, PipboyValue& arWorkshopArray)
{
    FUN_140c05010(this, arThrottleManager, arWorkshopArray);
    rWorkshopArray = &arWorkshopArray;
    vtblDataGroup = DAT_142d2cba8;
    vtblActorValueSink = DAT_142d2cbd0;
    vtblWorkshopModeSink = DAT_142d2cbe8;
    WorkshopMap.SetEmpty(DAT_143786198);
    RatingUpdateFunctions.SetEmpty(DAT_14378619c);
    GetValueFunctions.SetEmpty(DAT_1437861a0);
    return this;
}
}   // namespace f4m_140c47d90
