// src/f4staging/f4blk_141610000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <new>

// @f4 0x141614000
namespace f4m_141614000 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_141614000(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_141614000

// @f4 0x1416140a0
namespace f4m_1416140a0 {
// One 0x18-byte element of the container's entry array.
struct Entry {
    void* unk00;
    void* object;
    void* valid;
};

// The container object whose entries are released.
struct Container {
    uint32_t unk00;
    uint32_t count;
    uint32_t field08;
    uint32_t field0C;
    uint8_t pad[0x10];
    Entry* entries;
};

extern "C" {
    void FUN_141617350(void* arg, Entry* entry, void* object);
    void FUN_141b0f450(void* manager, void* state);
    void FUN_141b0f2e0(void* manager, void* block, void* flags);
}

extern uint32_t DAT_1438cce00;
extern void* DAT_1438cc980;

void FUN_1416140a0(Container* self, void* arg, bool releaseStorage)
{
    Entry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->valid != nullptr)
                {
                    FUN_141617350(arg, entry, entry->object);
                    entry->valid = nullptr;
                }
                ++entry;
            } while (remaining != 0);
        }

        if (releaseStorage)
        {
            entry = self->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, entry, nullptr);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }

    uint32_t n = self->count;
    self->field08 = n;
    self->field0C = n;
}
}   // namespace f4m_1416140a0

// @f4 0x141614160
namespace f4m_141614160 {
// The engine's fixed string (only its destructor is needed here).  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void FUN_141b0f450(void* pObject, uint32_t* puiState);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager*)DAT_1438cc980;
}

// Cleans the nested table held by an entry.  src: reasoned name
extern "C" void FUN_141616dd0(void* pObject);

// One table entry.  src: reasoned name
struct Element
{
    BSFixedString m_kName;   // 0x00
    void* m_pObject;         // 0x08
    void* m_pValid;          // 0x10
};

// The table.  src: reasoned name
struct Container
{
    uint8_t m_auUnk000[0x04];
    uint32_t m_uiCount;      // 0x04
    uint32_t m_uiCount8;     // 0x08
    uint32_t m_uiCountC;     // 0x0c
    uint8_t m_auUnk010[0x10];
    Element* m_pData;        // 0x20

    void Clear(void* pUnused, bool bFree);
};

// Clears the table, optionally freeing its block.  src: reasoned name
void Container::Clear(void* pUnused, bool bFree)
{
    Element* pElement = this->m_pData;
    if (pElement != NULL)
    {
        uint32_t i = this->m_uiCount;
        while (i--)
        {
            if (pElement->m_pValid != NULL)
            {
                void* pObject = pElement->m_pObject;
                if (pObject != NULL)
                {
                    FUN_141616dd0(pObject);
                    GetMemoryManager()->Deallocate(pObject, false);
                }
                pElement->m_pValid = NULL;
                pElement->m_kName.~BSFixedString();
            }
            ++pElement;
        }
        if (bFree)
        {
            Element* pData = this->m_pData;
            GetMemoryManager()->Deallocate(pData, false);
            this->m_uiCount = 0;
            this->m_pData = NULL;
        }
    }
    else
    {
        this->m_uiCount = 0;
    }
    this->m_uiCount8 = this->m_uiCount;
    this->m_uiCountC = this->m_uiCount;
}
}   // namespace f4m_141614160

// @f4 0x141614260
namespace f4m_141614260 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, ClipGeneratorData const *, ...>, 8>
//     ::KillTable<BSContainer::HashMapDeleter<BSFixedString, ClipGeneratorData const *> >
// src: PDB 1.10.155

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// ClipGeneratorData begins with its BoundAnimationName. // src: PDB 1.10.155
struct KillTableFixedStringValue
{
    KillTableFixedString BoundAnimationName;
};

// BSTScatterTableEntry<BSFixedString, ClipGeneratorData const *, BSTScatterTableDefaultKVStorage>
// src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key;              // +0
    const KillTableFixedStringValue *Value; // +8
    KillTableEntry *pNext;                 // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;                       // +0
    unsigned int uiSize;              // +4
    unsigned int uiFree;              // +8
    unsigned int uiLastFree;          // +0xC
    void *pTerminator;                // +0x10
    char pad_18[8];                   // +0x18
    KillTableEntry *pTable;           // +0x20
};

extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance storage // src: PDB 1.10.155
extern unsigned DAT_1438cce00;        // MemoryManager init fence // src: PDB 1.10.155

void __fastcall FUN_141b41e60(const KillTableFixedString *str); // BSFixedString::~BSFixedString // src: PDB 1.10.155
void __fastcall FUN_141b0f450(unsigned char *buffer, unsigned *fence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall FUN_141b0f2e0(unsigned char *buffer, const void *ptr, bool b); // MemoryManager::Deallocate // src: PDB 1.10.155

void __fastcall FUN_141614260(KillTableScatterTable *table, void *functor, bool abFreeMemory)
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
                const KillTableFixedStringValue *Value = pTable->Value;
                if (Value != nullptr)
                {
                    FUN_141b41e60(&Value->BoundAnimationName);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, Value, false);
                }
                pTable->pNext = nullptr;
                FUN_141b41e60(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            KillTableEntry *block = table->pTable;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, block, false);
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
}   // namespace f4m_141614260

// @f4 0x141614360
namespace f4m_141614360 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t value, uint64_t count);
    uint64_t total;
};

void FUN_141614360(Object* object, uint64_t value, uint32_t count)
{
    object->total += object->unknown028(value, (uint64_t)count << 2);
}
}   // namespace f4m_141614360

// @f4 0x141614380
namespace f4m_141614380 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 iPos;
};

void FUN_141614380(Stream* apThis, void* apValue, unsigned int auiCount)
{
	apThis->iPos += apThis->Op(apValue, auiCount);
}
}   // namespace f4m_141614380

// @f4 0x1416143a0
namespace f4m_1416143a0 {
struct Stream
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual __int64 Read(void* apBuffer, unsigned int auiSize);
	virtual __int64 Write(const void* apBuffer, unsigned int auiSize);
	__int64 iPos;
};

void FUN_1416143a0(Stream* apThis, void* apValue)
{
	apThis->iPos += apThis->Read(apValue, 4);
}
}   // namespace f4m_1416143a0

// @f4 0x1416143c0
namespace f4m_1416143c0 {
struct Stream_1416143c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int64_t Seek(void* buf, uint32_t mode);
    int64_t pos;
    void FUN_1416143c0(void* buf);
};

void Stream_1416143c0::FUN_1416143c0(void* buf) {
    pos += Seek(buf, 1);
}
}   // namespace f4m_1416143c0

// @f4 0x1416143e0
namespace f4m_1416143e0 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_141612d80(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_141612ed0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1416143e0(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_141612d80(list, context, 0, last);
            if (pivot != 0)
                FUN_141612ed0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_141612ed0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1416143e0

// @f4 0x141614460
namespace f4m_141614460 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_141618e50(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141614460(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141614460(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_141618e50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141614460

// @f4 0x1416145d0
namespace f4m_1416145d0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry145d0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry145d0* m_next;     // 10

	ScatterEntry145d0(const BSFixedString& a_key, void* const& a_value, ScatterEntry145d0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141618290(ScatterEntry145d0* a_entry, ScatterEntry145d0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable145d0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry145d0* m_eolPtr;   // 10

	ScatterEntry145d0* FUN_141618eb0(ScatterEntry145d0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry145d0* Find(ScatterEntry145d0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry145d0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1416145d0(ScatterEntry145d0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable145d0::FUN_1416145d0(ScatterEntry145d0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry145d0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry145d0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry145d0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry145d0* freeEntry = FUN_141618eb0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry145d0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141618290(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry145d0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry145d0), entry, sizeof(ScatterEntry145d0));
						prev->m_next = freeEntry;
						FUN_141618290(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416145d0

// @f4 0x141614740
namespace f4m_141614740 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry14740
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry14740* m_next;     // 10

	ScatterEntry14740(const BSFixedString& a_key, void* const& a_value, ScatterEntry14740* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1416182e0(ScatterEntry14740* a_entry, ScatterEntry14740* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable14740
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry14740* m_eolPtr;   // 10

	ScatterEntry14740* FUN_141618f10(ScatterEntry14740* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry14740* Find(ScatterEntry14740* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry14740* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_141614740(ScatterEntry14740* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable14740::FUN_141614740(ScatterEntry14740* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry14740* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry14740(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry14740* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry14740* freeEntry = FUN_141618f10(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry14740* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1416182e0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry14740* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry14740), entry, sizeof(ScatterEntry14740));
						prev->m_next = freeEntry;
						FUN_1416182e0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141614740

// @f4 0x1416148b0
namespace f4m_1416148b0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry148b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry148b0* m_next;     // 10

	ScatterEntry148b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry148b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141618330(ScatterEntry148b0* a_entry, ScatterEntry148b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable148b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry148b0* m_eolPtr;   // 10

	ScatterEntry148b0* FUN_141618f70(ScatterEntry148b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry148b0* Find(ScatterEntry148b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry148b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1416148b0(ScatterEntry148b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable148b0::FUN_1416148b0(ScatterEntry148b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry148b0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry148b0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry148b0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry148b0* freeEntry = FUN_141618f70(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry148b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141618330(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry148b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry148b0), entry, sizeof(ScatterEntry148b0));
						prev->m_next = freeEntry;
						FUN_141618330(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1416148b0

// @f4 0x141614a20
namespace f4m_141614a20 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>: first, second)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const BSTTuple& arTuple) : first(arTuple.first), second(arTuple.second) {}
    BSTTuple& operator=(const BSTTuple& arTuple)
    {
        if (&arTuple != this)
        {
            first = arTuple.first;
            second = arTuple.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>
    StringTupleMapTraits_t;
typedef BSTScatterTableKernel<StringTupleMapTraits_t> StringTupleMapKernel_t;

// src: PC_PDB_2019 0x141614a20
template bool StringTupleMapKernel_t::SetAt<StringTupleMapKernel_t::NoOpPreviousValueFunctor>(
    StringTupleMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringTupleMapKernel_t::Key& aKey, const StringTupleMapKernel_t::Value& aValue,
    StringTupleMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace f4m_141614a20

// @f4 0x141614bb0
namespace f4m_141614bb0 {
struct FixedStr_141614bb0 { void* pData; };

extern "C" {
void FUN_141b41d70(FixedStr_141614bb0* dst, const FixedStr_141614bb0* src);
void FUN_141b41ed0(FixedStr_141614bb0* dst, const FixedStr_141614bb0* src);
}

struct ScatterEntry_141614bb0;
extern "C" void FUN_1416183d0(ScatterEntry_141614bb0* dst, ScatterEntry_141614bb0* next, const FixedStr_141614bb0* key, const FixedStr_141614bb0* value);

struct ScatterEntry_141614bb0 {
    FixedStr_141614bb0 key;
    FixedStr_141614bb0 value;
    ScatterEntry_141614bb0* next;
    __forceinline ScatterEntry_141614bb0(ScatterEntry_141614bb0* nextEntry, const FixedStr_141614bb0& newKey, const FixedStr_141614bb0& newValue) {
        FUN_141b41d70(&key, &newKey);
        FUN_141b41d70(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_141614bb0;
extern ScatterEntry_141614bb0* FUN_141619030(ScatterTable_141614bb0* table, ScatterEntry_141614bb0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141614bb0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141614bb0* sentinel;
    bool FUN_141614bb0(ScatterEntry_141614bb0* entries, uint32_t hash, const FixedStr_141614bb0* key, const FixedStr_141614bb0* value);
};

// src: PC_PDB_2019 0x141614bb0
bool ScatterTable_141614bb0::FUN_141614bb0(ScatterEntry_141614bb0* entries, uint32_t hash, const FixedStr_141614bb0* key, const FixedStr_141614bb0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141614bb0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141614bb0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141614bb0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_141b41ed0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141614bb0* freeEntry = FUN_141619030(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141614bb0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1416183d0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141614bb0), entry, sizeof(ScatterEntry_141614bb0));
                        home->next = freeEntry;
                        FUN_1416183d0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141614bb0

// @f4 0x141614d20
namespace f4m_141614d20 {
struct EntryTable;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// The table hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// Hash map keyed by 64-bit values.
struct HashMap64
{
    uint8_t pad00[0x20];
    EntryTable* entries;  // 0x20

    void FUN_141614d20(const uint64_t& key, void* value, void* extra);
};

bool FUN_141614460(HashMap64* map, EntryTable* entries, uint32_t hash, const uint64_t& key, void* value, void* extra);
void FUN_141619a90(HashMap64* map);

// Inserts the entry, growing the table until the insert succeeds.
void HashMap64::FUN_141614d20(const uint64_t& key, void* value, void* extra)
{
    uint32_t hash = HashKey(key);
    while (!FUN_141614460(this, entries, hash, key, value, extra))
        FUN_141619a90(this);
}
}   // namespace f4m_141614d20

// @f4 0x141614db0
namespace f4m_141614db0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141619ba0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1416145d0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141614db0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416145d0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141619ba0(table);
    }
}
}   // namespace f4m_141614db0

// @f4 0x141614e40
namespace f4m_141614e40 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141619cb0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141614740(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141614e40(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141614740(table, table->entries, keyHash, key, value, extra)) {
        FUN_141619cb0(table);
    }
}
}   // namespace f4m_141614e40

// @f4 0x141614ed0
namespace f4m_141614ed0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141619dc0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1416148b0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141614ed0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416148b0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141619dc0(table);
    }
}
}   // namespace f4m_141614ed0

// @f4 0x141614f60
namespace f4m_141614f60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141619ed0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141614a20(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141614f60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141614a20(table, table->entries, keyHash, key, value, extra)) {
        FUN_141619ed0(table);
    }
}
}   // namespace f4m_141614f60

// @f4 0x141614ff0
namespace f4m_141614ff0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141619fa0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141614bb0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141614ff0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141614bb0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141619fa0(table);
    }
}
}   // namespace f4m_141614ff0
