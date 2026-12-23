// src/f4staging/f4blk_140560000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x14056d040
namespace f4m_14056d040 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/dtor names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry14056d040
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry14056d040* next;
};

struct ScatterTable14056d040
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14056d040* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by BSFixedString: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14056d040(ScatterTable14056d040* table, ScatterTableEntry14056d040* entries, uint32_t hash, const BSFixedString* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14056d040* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14056d040* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14056d040* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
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
}   // namespace f4m_14056d040

// @f4 0x14056d140
namespace f4m_14056d140 {
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool FUN_14056d140(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}
}   // namespace f4m_14056d140

// @f4 0x14056d1b0
namespace f4m_14056d1b0 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_14056d1b0(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_14056d1b0

// @f4 0x14056d270
namespace f4m_14056d270 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14056d270
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14056d270* m_next;     // 10

	ScatterEntry_14056d270(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14056d270* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_14056da40(ScatterEntry_14056d270* a_entry, ScatterEntry_14056d270* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14056d270
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14056d270* m_eolPtr;   // 10

	ScatterEntry_14056d270* FUN_14056dc60(ScatterEntry_14056d270* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14056d270* Find(ScatterEntry_14056d270* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14056d270* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_14056d270(ScatterEntry_14056d270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14056d270::FUN_14056d270(ScatterEntry_14056d270* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14056d270* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14056d270(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14056d270* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14056d270* freeEntry = FUN_14056dc60(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14056d270* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_14056da40(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14056d270* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14056d270), entry, sizeof(ScatterEntry_14056d270));
						prev->m_next = freeEntry;
						FUN_14056da40(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14056d270

// @f4 0x14056d3e0
namespace f4m_14056d3e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14056de30(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14056d270(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14056d3e0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14056d270(table, table->entries, keyHash, key, value, extra)) {
        FUN_14056de30(table);
    }
}
}   // namespace f4m_14056d3e0

// @f4 0x14056d510
namespace f4m_14056d510 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_14056d510(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14056d510

// @f4 0x14056d540
namespace f4m_14056d540 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct FUN_14056d540
{
	BSFixedString kName;
	void* pB;
	void* pA;
	FUN_14056d540(void* apA, const BSFixedString& aName, void* const& apB);
};

FUN_14056d540::FUN_14056d540(void* apA, const BSFixedString& aName, void* const& apB) :
	kName(aName),
	pB(apB),
	pA(apA)
{
}
}   // namespace f4m_14056d540

// @f4 0x14056d5b0
namespace f4m_14056d5b0 {
class TESForm;
class BGSMovementType;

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
ConcreteFormFactory<BGSMovementType, 131>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(131, this);
}
}   // namespace f4m_14056d5b0

// @f4 0x14056d630
namespace f4m_14056d630 {
uint64_t FUN_141b41ca0();

uint64_t FUN_14056d630(uint64_t arg1)
{
    FUN_141b41ca0();
    __stosd(reinterpret_cast<unsigned long*>(arg1 + 0x8), static_cast<unsigned long>(0), static_cast<uint64_t>(0x1c));
    *reinterpret_cast<uint32_t*>(arg1 + 0x78) = 0;
    *reinterpret_cast<uint32_t*>(arg1 + 0x7c) = 0x3dcccccd;
    return arg1;
}
}   // namespace f4m_14056d630

// @f4 0x14056d6b0
namespace f4m_14056d6b0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_14056ddc0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14056d6b0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_14056ddc0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14056d6b0

// @f4 0x14056d7c0
namespace f4m_14056d7c0 {
class TESForm;
class BGSMovementType;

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
ConcreteFormFactory<BGSMovementType, 131>::~ConcreteFormFactory()
{
    FUN_140151c30(131);
    FUN_140151af0(this);
}
}   // namespace f4m_14056d7c0

// @f4 0x14056d850
namespace f4m_14056d850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14056d850(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14056d850

// @f4 0x14056d8b0
namespace f4m_14056d8b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_140151af0(void* factory);
void FUN_140151c30(uint8_t formType);

class BGSMovementType;

template<class Form, uint32_t FormType>
struct ConcreteFormFactory
{
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }

    virtual Form* Create();
};

struct MovementTypeFactory : ConcreteFormFactory<BGSMovementType, 0x83>
{
    MovementTypeFactory* FUN_14056d8b0(uint32_t flags);
};

MovementTypeFactory* MovementTypeFactory::FUN_14056d8b0(uint32_t flags)
{
    this->ConcreteFormFactory::~ConcreteFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14056d8b0

// @f4 0x14056d920
namespace f4m_14056d920 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// The form factory for BGSMovementType (form type 0x83).
struct BGSMovementTypeFormFactory {
    const void* vtable;
};

extern const void* const DAT_142cb57b8; // ConcreteFormFactory<BGSMovementType, 131> vtable
void FUN_140151c30(uint8_t formType);
void FUN_140151af0(BGSMovementTypeFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSMovementType, 131, 91, 5> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSMovementTypeFormFactory* ConcreteObjectFormFactory_BGSMovementType_ScalarDeletingDestructor(BGSMovementTypeFormFactory* factory, unsigned int flags)
{
    factory->vtable = &DAT_142cb57b8;
    FUN_140151c30(0x83);
    FUN_140151af0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, factory, 0);
    }
    return factory;
}
}   // namespace f4m_14056d920

// @f4 0x14056d990
namespace f4m_14056d990 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14056c830(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_14056d990(void* object, uint32_t flags)
{
    FUN_14056c830(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14056d990

// @f4 0x14056d9f0
namespace f4m_14056d9f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14056d9f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14056d9f0

// @f4 0x14056da40
namespace f4m_14056da40 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_14056da40(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14056da40

// @f4 0x14056da90
namespace f4m_14056da90 {
class MemoryManager;
class BGSMovementType;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMovementType* FUN_14056c7c0(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMovementType, static_cast<ENUM_FORM_ID>(131)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMovementType* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMovementType* ConcreteFormFactory<BGSMovementType, static_cast<ENUM_FORM_ID>(131)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xa0;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_14056c7c0(storage);
    }
    return nullptr;
}
}   // namespace f4m_14056da90

// @f4 0x14056dae0
namespace f4m_14056dae0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14056dae0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14056dae0

// @f4 0x14056db40
namespace f4m_14056db40 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_14056db40(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14056db40

// @f4 0x14056dba0
namespace f4m_14056dba0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14056dba0
{
    uint64_t key;
    uint64_t value;
    HashEntry_14056dba0* next;
};

struct HashMap_14056dba0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14056dba0* sentinel;
    uint64_t unk18;
    HashEntry_14056dba0* entries;
};

bool FUN_14056dba0(HashMap_14056dba0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14056dba0* found = nullptr;
    if (map->entries) {
        HashEntry_14056dba0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14056dba0

// @f4 0x14056dc40
namespace f4m_14056dc40 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSMovementType;

const ENUM_FORM_ID kMOVT = static_cast<ENUM_FORM_ID>(0x83);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSMovementType, kMOVT>*)
{
    return kMOVT;
}
}   // namespace f4m_14056dc40

// @f4 0x14056dc50
namespace f4m_14056dc50 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14056dc50(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056dc50

// @f4 0x14056dc60
namespace f4m_14056dc60 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14056dc60(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14056dc60

// @f4 0x14056dcc0
namespace f4m_14056dcc0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSMovementType;

const OBJECT_CATEGORY_TYPE kBGSMovementTypeObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    BGSMovementType, static_cast<ENUM_FORM_ID>(0x83),
    static_cast<OBJECT_TYPE>(91), kBGSMovementTypeObjectCategory> BGSMovementTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSMovementTypeObjectFactory*)
{
    return kBGSMovementTypeObjectCategory;
}
}   // namespace f4m_14056dcc0

// @f4 0x14056dcd0
namespace f4m_14056dcd0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14056dcd0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056dcd0

// @f4 0x14056dce0
namespace f4m_14056dce0 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSMovementType;

const OBJECT_TYPE kBGSMovementTypeObjectType = static_cast<OBJECT_TYPE>(91);
typedef ConcreteObjectFormFactory<
    BGSMovementType, static_cast<ENUM_FORM_ID>(0x83),
    kBGSMovementTypeObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> BGSMovementTypeObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSMovementTypeObjectFactory*)
{
    return kBGSMovementTypeObjectType;
}
}   // namespace f4m_14056dce0

// @f4 0x14056dcf0
namespace f4m_14056dcf0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14056dcf0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14056dcf0

// @f4 0x14056dd10
namespace f4m_14056dd10 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_14056dd10(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_14056dd10

// @f4 0x14056dd30
namespace f4m_14056dd30 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14056dd30(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14056dd30

// @f4 0x14056dd40
namespace f4m_14056dd40 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_14056dd40(ArrayObject* obj, void** data)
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
}   // namespace f4m_14056dd40

// @f4 0x14056dd60
namespace f4m_14056dd60 {
struct WeightTable {
    float weights[7][4];
};

// src: reasoned name (scales a 7x4 weight table by a non-negative factor)
void ScaleWeightTable(WeightTable* table, float scale)
{
    if (scale >= 0.0f) {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                table->weights[i][j] *= scale;
    }
}
}   // namespace f4m_14056dd60

// @f4 0x14056ddc0
namespace f4m_14056ddc0 {
// Does nothing (an empty override or callback).
void FUN_14056ddc0()
{
}
}   // namespace f4m_14056ddc0

// @f4 0x14056ddd0
namespace f4m_14056ddd0 {
// Returns the object itself.
void* FUN_14056ddd0(void* self) { return self; }
}   // namespace f4m_14056ddd0

// @f4 0x14056dde0
namespace f4m_14056dde0 {
// Returns the object itself.
void* FUN_14056dde0(void* self) { return self; }
}   // namespace f4m_14056dde0

// @f4 0x14056ddf0
namespace f4m_14056ddf0 {
extern void* DAT_143713cf8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143713cf8.
void* FUN_14056ddf0()
{
    return &DAT_143713cf8;
}
}   // namespace f4m_14056ddf0

// @f4 0x14056de00
namespace f4m_14056de00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_14056de00(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14056de00

// @f4 0x14056de10
namespace f4m_14056de10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056de10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056de10

// @f4 0x14056de20
namespace f4m_14056de20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056de20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056de20

// @f4 0x14056de30
namespace f4m_14056de30 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct WorldCellTertiaryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, WorldCellTertiaryMapTag> WorldCellTertiaryScatterTable;

// src: reasoned
extern "C" void FUN_14056e010(
    WorldCellTertiaryScatterTable* table,
    WorldCellTertiaryScatterTable::Entry* entries,
    uint32_t hash,
    WorldCellTertiaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, WorldCellTertiaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, WorldCellTertiaryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_14056e010(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14056de30

// @f4 0x14056df40
namespace f4m_14056df40 {
struct UnkTable_14056df40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14056df40
{
    uint64_t unk00;
    UnkTable_14056df40 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14056d040(UnkTable_14056df40* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14056df40(UnkOwner_14056df40* owner, uint64_t* key)
{
    UnkTable_14056df40* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14056d040(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14056df40

// @f4 0x14056df90
namespace f4m_14056df90 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_14056d040(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_14056df90(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_14056df90(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_14056d040(table, hash, key, removed);
}
}   // namespace f4m_14056df90

// @f4 0x14056dfb0
namespace f4m_14056dfb0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_14056d040(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14056dfb0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_14056d040(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14056dfb0
