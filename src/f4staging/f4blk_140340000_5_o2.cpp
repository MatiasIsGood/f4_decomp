// src/f4staging/f4blk_140340000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSFixedString.h"

// @f4 0x140345020
namespace f4m_140345020 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140345020(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140345020

// @f4 0x140345030
namespace f4m_140345030 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140345030(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140345030

// @f4 0x1403450b0
namespace f4m_1403450b0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1403450b0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403450b0

// @f4 0x140345140
namespace f4m_140345140 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140345140(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140345140

// @f4 0x140345190
namespace f4m_140345190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140345190(ManagedObject* const& object)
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
}   // namespace f4m_140345190

// @f4 0x140345210
namespace f4m_140345210 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140345210(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140345210

// @f4 0x140345230
namespace f4m_140345230 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140345230(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140345230

// @f4 0x1403452c0
namespace f4m_1403452c0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1403452c0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1403452c0

// @f4 0x140345330
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140345330 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_140345330(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_140345330
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403453f0
namespace f4m_1403453f0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_140345d40(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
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
bool FUN_1403453f0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_140345d40(table, entries);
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
}   // namespace f4m_1403453f0

// @f4 0x140345560
namespace f4m_140345560 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1403453f0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140345ea0(Object* object);

// Retries an operation until it succeeds.
void FUN_140345560(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1403453f0(object, object->field_20, value, id, arg, extra))
        FUN_140345ea0(object);
}
}   // namespace f4m_140345560

// @f4 0x1403456f0
namespace f4m_1403456f0 {
class TESForm;
class TESObjectMISC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectMISC, 35>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(35, this);
}
}   // namespace f4m_1403456f0

// @f4 0x1403457a0
namespace f4m_1403457a0 {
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

void FUN_140345e40(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_1403457a0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140345e40(entry, &entry->owner);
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
}   // namespace f4m_1403457a0

// @f4 0x140345890
namespace f4m_140345890 {
class TESForm;
class TESObjectMISC;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory()
{
    FUN_140151c30(35);
    FUN_140151af0(this);
}
}   // namespace f4m_140345890

// @f4 0x140345924
namespace f4m_140345924 {
struct TESObjectMISCPrimaryBase_140345924 {
    virtual ~TESObjectMISCPrimaryBase_140345924();
    char pad[0x60];
};

struct TESObjectMISCSecondaryBase_140345924 {
    virtual ~TESObjectMISCSecondaryBase_140345924();
};

class TESObjectMISC : public TESObjectMISCPrimaryBase_140345924, public TESObjectMISCSecondaryBase_140345924 {
public:
    // src: RTTI 0x140345924
    virtual ~TESObjectMISC();
};


template <class T>
void InstantiateVtable_140345924() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140345924<TESObjectMISC>();
}   // namespace f4m_140345924

// @f4 0x140345930
namespace f4m_140345930 {
// src: modding community, bound object components and their layout
namespace BGSMod {
namespace Template {
    class Item;
    class Items : public BaseFormComponent
    {
    public:
        Item* items;
        unsigned int size;
        unsigned int defaultIndex;
    };
}
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    TESForm* transform;
};

class BGSSoundTagSet;
class BGSSoundTagComponent : public BaseFormComponent
{
public:
    BGSSoundTagSet* tagSet;
};

class TESBoundObject : public TESForm
{
public:
    struct Bound
    {
        int16_t x, y, z;
    };

    Bound minimum;
    Bound maximum;
    BGSMod::Template::Items objectTemplate;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};

// src: RTTI, base classes preceding and including the model component
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class BGSModelMaterialSwap : public BaseFormComponent
{};

// src: reasoned layout of the portion preceding the model base.
// Only the model component needs a secondary vtable here.
struct MiscObjectPrefix : TESBoundObject
{
    TESFullName name;
};

// src: RTTI TESObjectMISC
class TESObjectMISC : public MiscObjectPrefix, public BGSModelMaterialSwap
{
public:
    virtual ~TESObjectMISC();
};

// src: PC_PDB_2019 0x1403444d0
// The virtual destructor provides the model base's deleting destructor thunk.
TESObjectMISC::~TESObjectMISC()
{}
}   // namespace f4m_140345930

// @f4 0x140345980
namespace f4m_140345980 {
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

// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSMod_Attachment_ModEntry* FUN_140345980(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSMod_Attachment_ModEntry* UintBGSMod_Attachment_ModEntry::FUN_140345980(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_140345980

// @f4 0x1403459d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1403459d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectMISC;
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

ConcreteFormFactory<TESObjectMISC, 35>* FUN_1403459d0(ConcreteFormFactory<TESObjectMISC, 35>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403459d0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140345a40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140345a40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class TESObjectMISC;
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

ConcreteFormFactory<TESObjectMISC, 35>* FUN_140345a40(ConcreteFormFactory<TESObjectMISC, 35>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectMISC, 35>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140345a40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140345ab0
namespace f4m_140345ab0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_1403444d0(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_140345ab0(Obj* self, int flag)
{
    FUN_1403444d0(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140345ab0

// @f4 0x140345b10
namespace f4m_140345b10 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>>
struct UintBGSMod_Attachment_ModEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_140345b10(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSMod_Attachment_ModEntryAllocator::FUN_140345b10(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBGSMod_Attachment_ModEntry), 0, false);
}
}   // namespace f4m_140345b10

// @f4 0x140345b80
namespace f4m_140345b80 {
class MemoryManager;
class TESObjectMISC;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectMISC* FUN_140344340(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectMISC, static_cast<ENUM_FORM_ID>(35)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectMISC* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectMISC* ConcreteFormFactory<TESObjectMISC, static_cast<ENUM_FORM_ID>(35)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x168;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_140344340(storage);
    }
    return nullptr;
}
}   // namespace f4m_140345b80

// @f4 0x140345bd0
namespace f4m_140345bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140345bd0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140345bd0

// @f4 0x140345c30
namespace f4m_140345c30 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140345c30(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140345c30(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140345c30

// @f4 0x140345c90
namespace f4m_140345c90 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_140345c90(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140345c90

// @f4 0x140345d20
namespace f4m_140345d20 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectMISC factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectMISCFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x23);
}
}   // namespace f4m_140345d20

// @f4 0x140345d30
namespace f4m_140345d30 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140345d30(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140345d30

// @f4 0x140345d40
namespace f4m_140345d40 {
// BSTScatterTableEntry<uint, BGSMod::Attachment::Mod*>: one slot of the hash table.
struct UintBGSMod_Attachment_ModEntry {
    uint32_t key;
    void* value;
    UintBGSMod_Attachment_ModEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSMod::Attachment::Mod*: the counts of a hash table.
struct UintBGSMod_Attachment_ModEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSMod_Attachment_ModEntry* FUN_140345d40(UintBGSMod_Attachment_ModEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSMod_Attachment_ModEntry* UintBGSMod_Attachment_ModEntryKernel::FUN_140345d40(UintBGSMod_Attachment_ModEntry* entries)
{
    UintBGSMod_Attachment_ModEntry* entry = nullptr;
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
}   // namespace f4m_140345d40

// @f4 0x140345da0
namespace f4m_140345da0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectMISC factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectMISCFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_140345da0

// @f4 0x140345db0
namespace f4m_140345db0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140345db0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140345db0

// @f4 0x140345dc0
namespace f4m_140345dc0 {
class TESObjectMISC;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1> {
public:
    virtual unsigned FUN_140345dc0() const;
};

unsigned ConcreteObjectFormFactory<TESObjectMISC, 35, 7, 1>::FUN_140345dc0() const
{
    return 7;
}
}   // namespace f4m_140345dc0

// @f4 0x140345dd0
namespace f4m_140345dd0 {
extern "C" uint64_t FUN_140345dd0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140345dd0

// @f4 0x140345df0
namespace f4m_140345df0 {
extern "C" uint64_t FUN_140345df0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_140345df0

// @f4 0x140345e10
namespace f4m_140345e10 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140345e10(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140345e10

// @f4 0x140345e20
namespace f4m_140345e20 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_140345e20(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_140345e20

// @f4 0x140345e40
namespace f4m_140345e40 {
void FUN_140345e40()
{
}
}   // namespace f4m_140345e40

// @f4 0x140345e50
namespace f4m_140345e50 {
// Returns the object itself.
void* FUN_140345e50(void* self) { return self; }
}   // namespace f4m_140345e50

// @f4 0x140345e60
namespace f4m_140345e60 {
// Returns the object itself.
void* FUN_140345e60(void* self) { return self; }
}   // namespace f4m_140345e60

// @f4 0x140345e70
namespace f4m_140345e70 {
// src: reasoned name

extern unsigned char DAT_1436e52b8[];

void* FUN_140345e70()
{
    return DAT_1436e52b8;
}
}   // namespace f4m_140345e70

// @f4 0x140345e80
namespace f4m_140345e80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140345e80(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140345e80

// @f4 0x140345e90
namespace f4m_140345e90 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140345e90(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140345e90

// @f4 0x140345ea0
namespace f4m_140345ea0 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_140345fc0(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140345ea0();
};

void BSTScatterTable::FUN_140345ea0() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_140345fc0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140345ea0

// @f4 0x140345fc0
namespace f4m_140345fc0 {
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

extern ScatterEntry* FUN_140345d40(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140345fc0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140345d40(table, entries);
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
}   // namespace f4m_140345fc0
