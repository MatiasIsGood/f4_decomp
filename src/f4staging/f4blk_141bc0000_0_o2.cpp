// src/f4staging/f4blk_141bc0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <string.h>

// @f4 0x141bc02c0
namespace f4m_141bc02c0 {
void FUN_141bc9aa0();

void FUN_141bc02c0(void)
{
    FUN_141bc9aa0();
    return;
}
}   // namespace f4m_141bc02c0

// @f4 0x141bc0520
namespace f4m_141bc0520 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern char DAT_14384965c[];

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kDefaultAVObjectPalette = 0x3b
};

extern __declspec(thread) char DAT_tls_pad_0[0x400];
extern __declspec(thread) char DAT_tls_pad_1[0x400];
extern __declspec(thread) char DAT_tls_pad_2[0x1c0];
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    __forceinline explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    __forceinline ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

protected:
    NiObject();
};

class NiAVObject;
class NiDefaultAVObjectPalette;

extern "C" void FUN_141bc08a0(NiDefaultAVObjectPalette* self);

struct ScatterEntry
{
    void* m_next;
    unsigned char m_pad[0x10];
};

struct ScatterKernel
{
    unsigned char m_traits;
    unsigned char m_hashPolicy;
    unsigned char m_pad02[2];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
};

struct ScatterBase
{
    ScatterKernel m_kernel;
    unsigned char m_heap[7];
    unsigned char m_pad1f;
    void* pTable;
};

class NiDefaultAVObjectPalette : public NiObject
{
public:
    static NiObject* CreateObject();
    virtual ~NiDefaultAVObjectPalette();

private:
    __declspec(nothrow) __forceinline NiDefaultAVObjectPalette()
    {
        void* table;
        unsigned int size = 1;
        int countdown = 0x1f;
        do
        {
            if (countdown-- == 0)
                break;
            size += size;
        } while (size < 0x25);

        m_table.m_kernel.uiSize = size;
        m_table.m_kernel.uiFree = size;
        m_table.m_kernel.pTerminator = DAT_14384965c;
        m_table.m_kernel.uiLastFree = size;

        table = MemoryManager::Instance().Allocate((size_t)size * 24, 0, false);
        m_table.pTable = table;
        if (table != nullptr && m_table.m_kernel.uiSize != 0)
        {
            ScatterEntry* entry = reinterpret_cast<ScatterEntry*>(
                reinterpret_cast<char*>(table) + 0x10);
            unsigned int i = m_table.m_kernel.uiSize;
            while (i-- != 0)
            {
                entry->m_next = nullptr;
                ++entry;
            }
        }

        m_pkScene = nullptr;
        FUN_141bc08a0(this);
    }

    unsigned char m_hashTraits[8];
    ScatterBase m_table;
    NiAVObject* m_pkScene;
};

// src: PC_PDB_2019 0x141bc0520
NiObject* NiDefaultAVObjectPalette::CreateObject()
{
    AutoMemContext context(kDefaultAVObjectPalette);
    return new NiDefaultAVObjectPalette;
}
}   // namespace f4m_141bc0520

// @f4 0x141bc08a0
namespace f4m_141bc08a0 {
struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct EntryPool;
struct EntryTable
{
    void* owner;
    void* allocator;
    Entry* chainEnd;
    uint32_t allocationPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* keyPolicy;
    void* valuePolicy;
    Entry* entries;
    EntryPool* pool;
};

void FUN_141bc21d0(Entry* entry, void** value);
void FUN_141b41e60(Entry* entry);
void FUN_141bbf9d0(EntryPool* pool, EntryTable* table);

void FUN_141bc08a0(EntryTable* table)
{
    if (table->pool)
    {
        Entry* entry = table->entries;
        if (entry)
        {
            uint32_t remaining = table->capacity;
            while (remaining)
            {
                --remaining;
                if (entry->next)
                {
                    FUN_141bc21d0(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            }
        }
        else
        {
            table->capacity = 0;
        }
        const uint32_t capacity = table->capacity;
        uint32_t& freeCount = table->freeCount;
        uint32_t& freeHint = table->freeHint;
        freeCount = capacity;
        freeHint = capacity;
        FUN_141bbf9d0(table->pool, table);
    }
}
}   // namespace f4m_141bc08a0

// @f4 0x141bc0930
namespace f4m_141bc0930 {
struct Obj {
    char m_pad_0x0[0x1c];
    int m_a;
    int m_b;
};
int FUN_141bc0930(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_141bc0930

// @f4 0x141bc0940
namespace f4m_141bc0940 {
void FUN_141bc0520();

void FUN_141bc0940(void)
{
    FUN_141bc0520();
    return;
}
}   // namespace f4m_141bc0940

// @f4 0x141bc0950
namespace f4m_141bc0950 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry141bc0950
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry141bc0950* next;
};

struct ScatterTable141bc0950
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141bc0950* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_141bc0950(ScatterTable141bc0950* table, ScatterTableEntry141bc0950* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141bc0950* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141bc0950* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141bc0950* next = entry->next;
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
}   // namespace f4m_141bc0950

// @f4 0x141bc0a60
namespace f4m_141bc0a60 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_141bc0a60(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_141bc0a60(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141bc0a60

// @f4 0x141bc0ad0
namespace f4m_141bc0ad0 {
struct MemoryManager;
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct ScatterTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b41e60(TableEntry* entry);

inline void FreeEntries(TableEntry* entries)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void FUN_141bc0ad0(ScatterTable* table, void (*destroy)(void** key, void** value), bool releaseStorage)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entry->next)
                {
                    destroy(&entry->key, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining);
        }
        if (releaseStorage)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_141bc0ad0

// @f4 0x141bc0b90
namespace f4m_141bc0b90 {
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
void FUN_141bc0b90(Container* container, void (*callback)(Slot*, void**), bool release)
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
}   // namespace f4m_141bc0b90

// @f4 0x141bc0c50
namespace f4m_141bc0c50 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141bc0c50
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141bc0c50* m_next;     // 10

	ScatterEntry_141bc0c50(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141bc0c50* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141bc1b30(ScatterEntry_141bc0c50* a_entry, ScatterEntry_141bc0c50* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141bc0c50
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141bc0c50* m_eolPtr;   // 10

	ScatterEntry_141bc0c50* FUN_141bc1fe0(ScatterEntry_141bc0c50* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141bc0c50* Find(ScatterEntry_141bc0c50* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141bc0c50* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_141bc0c50(ScatterEntry_141bc0c50* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141bc0c50::FUN_141bc0c50(ScatterEntry_141bc0c50* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141bc0c50* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141bc0c50(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141bc0c50* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141bc0c50* freeEntry = FUN_141bc1fe0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141bc0c50* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141bc1b30(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141bc0c50* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141bc0c50), entry, sizeof(ScatterEntry_141bc0c50));
						prev->m_next = freeEntry;
						FUN_141bc1b30(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141bc0c50

// @f4 0x141bc0dc0
namespace f4m_141bc0dc0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_141bc0dc0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_141bc0dc0* m_next;     // 10

	ScatterEntry_141bc0dc0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_141bc0dc0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141bc1b80(ScatterEntry_141bc0dc0* a_entry, ScatterEntry_141bc0dc0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_141bc0dc0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_141bc0dc0* m_eolPtr;   // 10

	ScatterEntry_141bc0dc0* FUN_141bc2040(ScatterEntry_141bc0dc0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_141bc0dc0* Find(ScatterEntry_141bc0dc0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_141bc0dc0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_141bc0dc0(ScatterEntry_141bc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_141bc0dc0::FUN_141bc0dc0(ScatterEntry_141bc0dc0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_141bc0dc0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_141bc0dc0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_141bc0dc0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_141bc0dc0* freeEntry = FUN_141bc2040(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_141bc0dc0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141bc1b80(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_141bc0dc0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_141bc0dc0), entry, sizeof(ScatterEntry_141bc0dc0));
						prev->m_next = freeEntry;
						FUN_141bc1b80(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_141bc0dc0

// @f4 0x141bc0f30
namespace f4m_141bc0f30 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141bc2270(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141bc0c50(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141bc0f30(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141bc0c50(table, table->entries, keyHash, key, value, extra)) {
        FUN_141bc2270(table);
    }
}
}   // namespace f4m_141bc0f30

// @f4 0x141bc0fc0
namespace f4m_141bc0fc0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141bc2380(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141bc0dc0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141bc0fc0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141bc0dc0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141bc2380(table);
    }
}
}   // namespace f4m_141bc0fc0
