// src/f4staging/f4blk_1406b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x1406b54b0
namespace f4m_1406b54b0 {
extern uint8_t DAT_145a03050;

void FUN_1406b54b0()
{
    DAT_145a03050 = 0;
}
}   // namespace f4m_1406b54b0

// @f4 0x1406b54c0
namespace f4m_1406b54c0 {
void* FUN_1406b54c0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1406b54c0

// @f4 0x1406b54d0
namespace f4m_1406b54d0 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406b54d0(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_1406b54d0

// @f4 0x1406b5500
namespace f4m_1406b5500 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_1406b5500(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_1406b5500

// @f4 0x1406b5530
namespace f4m_1406b5530 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406b5530(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b5530

// @f4 0x1406b55b0
namespace f4m_1406b55b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406b55b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406b55b0

// @f4 0x1406b5660
namespace f4m_1406b5660 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1406b5660(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1406b5660

// @f4 0x1406b5680
namespace f4m_1406b5680 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406b5680(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406b5680

// @f4 0x1406b56d0
namespace f4m_1406b56d0 {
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

bool FUN_1406b56d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406b56d0

// @f4 0x1406b5720
namespace f4m_1406b5720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406b5720(ManagedObject* const& object)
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
}   // namespace f4m_1406b5720

// @f4 0x1406b57a0
namespace f4m_1406b57a0 {
class TESForm;
class FormEntryArray;

struct FormEntry1406b57a0 {
    TESForm* form;
};

struct FormTypeCollector1406b57a0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t FUN_140011500(FormEntryArray* output, const FormEntry1406b57a0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1406b57a0(FormTypeCollector1406b57a0* collector, const FormEntry1406b57a0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        FUN_140011500(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1406b57a0

// @f4 0x1406b57e0
namespace f4m_1406b57e0 {
void FUN_1400115b0(void* apArg1);

int FUN_1406b57e0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_1406b57e0

// @f4 0x1406b5820
namespace f4m_1406b5820 {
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
int FUN_1406b5820(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1406b5820

// @f4 0x1406b5880
namespace f4m_1406b5880 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_1406b5880(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_1406b5880

// @f4 0x1406b58f0
namespace f4m_1406b58f0 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     IBSTCreator<IProcedureTreeExecState> const *, ...>, 256>::KillTable
// src: PDB 1.10.155

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeExecState> const *,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key; // +0
    const void *Value;        // +8
    KillTableEntry *pNext;    // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;
    unsigned int uiSize;     // +4
    unsigned int uiFree;     // +8
    unsigned int uiLastFree; // +0xC
    char pad_10[0x1808];
    KillTableEntry *pTable;  // +0x1818
};

typedef void (__fastcall *KillTableFunctor)(const KillTableFixedString *key, const void *const *value);

void __fastcall FUN_141b41e60(KillTableFixedString *str); // BSFixedString::~BSFixedString // src: PDB 1.10.155

void __fastcall FUN_1406b58f0(KillTableScatterTable *table, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                FUN_141b41e60(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_1406b58f0

// @f4 0x1406b5990
namespace f4m_1406b5990 {
// FUN_1406b5990: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void FUN_1406b5990(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x308];
    Entry* entries;
};

void ScatterTable::FUN_1406b5990(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_1406b5990

// @f4 0x1406b5a30
namespace f4m_1406b5a30 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406b5a30
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406b5a30* m_next;     // 10

	ScatterEntry_1406b5a30(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406b5a30* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1406bd2f0(ScatterEntry_1406b5a30* a_entry, ScatterEntry_1406b5a30* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406b5a30
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406b5a30* m_eolPtr;   // 10

	ScatterEntry_1406b5a30* FUN_1406bec20(ScatterEntry_1406b5a30* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406b5a30* Find(ScatterEntry_1406b5a30* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406b5a30* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1406b5a30(ScatterEntry_1406b5a30* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406b5a30::FUN_1406b5a30(ScatterEntry_1406b5a30* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406b5a30* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406b5a30(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406b5a30* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406b5a30* freeEntry = FUN_1406bec20(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406b5a30* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1406bd2f0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406b5a30* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406b5a30), entry, sizeof(ScatterEntry_1406b5a30));
						prev->m_next = freeEntry;
						FUN_1406bd2f0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406b5a30

// @f4 0x1406b5ba0
namespace f4m_1406b5ba0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406b5ba0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406b5ba0* m_next;     // 10

	ScatterEntry_1406b5ba0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406b5ba0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1406bd340(ScatterEntry_1406b5ba0* a_entry, ScatterEntry_1406b5ba0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406b5ba0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406b5ba0* m_eolPtr;   // 10

	ScatterEntry_1406b5ba0* FUN_1406bec80(ScatterEntry_1406b5ba0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406b5ba0* Find(ScatterEntry_1406b5ba0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406b5ba0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1406b5ba0(ScatterEntry_1406b5ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406b5ba0::FUN_1406b5ba0(ScatterEntry_1406b5ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406b5ba0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406b5ba0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406b5ba0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406b5ba0* freeEntry = FUN_1406bec80(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406b5ba0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1406bd340(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406b5ba0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406b5ba0), entry, sizeof(ScatterEntry_1406b5ba0));
						prev->m_next = freeEntry;
						FUN_1406bd340(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406b5ba0

// @f4 0x1406b5d10
namespace f4m_1406b5d10 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1406b5d10
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1406b5d10* m_next;     // 10

	ScatterEntry_1406b5d10(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1406b5d10* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1406bd390(ScatterEntry_1406b5d10* a_entry, ScatterEntry_1406b5d10* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1406b5d10
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1406b5d10* m_eolPtr;   // 10

	ScatterEntry_1406b5d10* FUN_1406bece0(ScatterEntry_1406b5d10* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1406b5d10* Find(ScatterEntry_1406b5d10* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1406b5d10* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1406b5d10(ScatterEntry_1406b5d10* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1406b5d10::FUN_1406b5d10(ScatterEntry_1406b5d10* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1406b5d10* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1406b5d10(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1406b5d10* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1406b5d10* freeEntry = FUN_1406bece0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1406b5d10* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1406bd390(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1406b5d10* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1406b5d10), entry, sizeof(ScatterEntry_1406b5d10));
						prev->m_next = freeEntry;
						FUN_1406bd390(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1406b5d10

// @f4 0x1406b5e80
namespace f4m_1406b5e80 {
// BSCRC32::GenerateCRC // src: PDB 1.10.155
extern "C" void FUN_141b10830(unsigned int* outCRC, const char* str, unsigned int seed);

// BSTScatterTableKernel<...>::SetAt<NoOpPreviousValueFunctor> // src: PDB 1.10.155
extern "C" bool FUN_1406b5a30(void* self, void* pTable, unsigned int hash,
                              const void* key, const void* value, void* previousValue);

// BSTScatterTableBase<...>::Rehash // src: PDB 1.10.155
extern "C" void FUN_1406bf980(void* self);

struct BSFixedString {
    const char* pData;
};

struct ScatterTableBase {
    char pad[0x198];
    void* pTable;
};

// BSTScatterTableBase<...>::SetAtImpl<NoOpPreviousValueFunctor> // src: PDB 1.10.155
bool FUN_1406b5e80(ScatterTableBase* self, const BSFixedString* aKey,
                   const void* aValue, void* arPreviousValue)
{
    unsigned int crc;
    FUN_141b10830(&crc, aKey->pData, 0);
    unsigned int hash = crc;

    bool result;
    for (result = FUN_1406b5a30(self, self->pTable, hash, aKey, aValue, arPreviousValue);
         !result;
         result = FUN_1406b5a30(self, self->pTable, hash, aKey, aValue, arPreviousValue))
    {
        FUN_1406bf980(self);
    }
    return result;
}
}   // namespace f4m_1406b5e80

// @f4 0x1406b5f20
namespace f4m_1406b5f20 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_1406b5ba0(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_1406bfa30(void* self);
}

struct EntryOwner_1406b5f20
{
    char pad_0[0x1818];
    void* entryList_1818;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1406b5f20(EntryOwner_1406b5f20* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_1406b5ba0(self, self->entryList_1818, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_1406bfa30(self);
        result = FUN_1406b5ba0(self, self->entryList_1818, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1406b5f20

// @f4 0x1406b5fc0
namespace f4m_1406b5fc0 {
extern "C" {
void FUN_141b10830(unsigned int* outSlot, void*, unsigned int);
unsigned char FUN_1406b5d10(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void FUN_1406bfae0(void* self);
}

struct EntryOwner_1406b5fc0
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke_1406b5fc0(EntryOwner_1406b5fc0* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    FUN_141b10830(&slot, *item, 0);
    index = slot;
    result = FUN_1406b5d10(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        FUN_1406bfae0(self);
        result = FUN_1406b5d10(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace f4m_1406b5fc0
