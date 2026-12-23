// src/f4staging/f4blk_1406a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1406a6010
namespace f4m_1406a6010 {
extern "C" void FUN_141b41e60(void* self);

struct FUN_140681400_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void FUN_1406a6010(FUN_140681400_Struct* self)
{
    self->unk10 = 0;
    void* p = self->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    FUN_141b41e60(self);
}
}   // namespace f4m_1406a6010

// @f4 0x1406a6140
namespace f4m_1406a6140 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1406a5260(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1406a5260(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool FUN_1406a6140(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1406a6140

// @f4 0x1406a61a0
namespace f4m_1406a61a0 {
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
ScatterEntry24* FUN_1406a61a0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1406a61a0

// @f4 0x1406a6200
namespace f4m_1406a6200 {
// FUN_1406a6200: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_1406a6200
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1406a5260(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_1406a6200(void* const& a_key, void* a_value);
};

void Table_1406a6200::FUN_1406a6200(void* const& a_key, void* a_value)
{
	Table_1406a6200* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_1406a5260(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1406a6200

// @f4 0x1406a62b0
namespace f4m_1406a62b0 {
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
ScatterEntry24* FUN_1406a62b0(ScatterTable24* table, ScatterEntry24* entries)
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
}   // namespace f4m_1406a62b0

// @f4 0x1406a6310
namespace f4m_1406a6310 {
struct RefObject
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    long refCount;
};

struct RefSlot
{
    RefObject* value;
};

struct Entry
{
    uint8_t unknown000[8];
    RefObject* value;
    uint64_t unknown010;
};

struct Iterator
{
    Entry* current;
    Entry* end;
};

void FUN_1406a6310(void* object, Iterator* iterator, RefSlot* slot)
{
    Entry* entry = iterator->current;
    if (entry != NULL)
    {
        RefObject* oldValue = slot->value;
        RefObject* newValue = entry->value;
        if (oldValue != newValue)
        {
            if (newValue != NULL)
                _InterlockedIncrement(&newValue->refCount);
            slot->value = newValue;
            if (oldValue != NULL && _InterlockedDecrement(&oldValue->refCount) == 0)
                oldValue->unknown008();
        }
    }
    Entry* end = iterator->end;
    do
    {
        ++iterator->current;
    } while (iterator->current < end && iterator->current->unknown010 == 0);
}
}   // namespace f4m_1406a6310

// @f4 0x1406a64a0
namespace f4m_1406a64a0 {
// Does nothing (an empty override or callback).
void FUN_1406a64a0()
{
}
}   // namespace f4m_1406a64a0

// @f4 0x1406a64b0
namespace f4m_1406a64b0 {
struct Obj {
    char m_pad_0x0[0x1c];
    int m_a;
    int m_b;
};
int FUN_1406a64b0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_1406a64b0

// @f4 0x1406a64c0
namespace f4m_1406a64c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_1406a64c0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1406a64c0

// @f4 0x1406a64d0
namespace f4m_1406a64d0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1406a64d0 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1406a64d0(Owner_1406a64d0* p) { return p->value; }
}   // namespace f4m_1406a64d0

// @f4 0x1406a64e0
namespace f4m_1406a64e0 {
// The object whose float value this accessor exposes; only the fields before
// the returned one are named here.
struct UnkFloatSource_1406a64e0
{
    void* vtable;      // 00
    uint32_t unk08;    // 08
    float unk0C;       // 0C
};

float FUN_1406a64e0(UnkFloatSource_1406a64e0* self)
{
    return self->unk0C;
}
}   // namespace f4m_1406a64e0

// @f4 0x1406a64f0
namespace f4m_1406a64f0 {
// Object whose float payload sits at offset 0x18.
struct FloatSource1406a64f0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float unk18;
};

// Returns the float stored at offset 0x18 of the object.
float FUN_1406a64f0(FloatSource1406a64f0* self)
{
    return self->unk18;
}
}   // namespace f4m_1406a64f0

// @f4 0x1406a6500
namespace f4m_1406a6500 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* FUN_1406a6500(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1406a6500

// @f4 0x1406a6510
namespace f4m_1406a6510 {
extern void* DAT_1458d50a8;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1458d50a8.
void* FUN_1406a6510()
{
    return &DAT_1458d50a8;
}
}   // namespace f4m_1406a6510

// @f4 0x1406a6520
namespace f4m_1406a6520 {
// Returns the object itself.
void* FUN_1406a6520(void* self) { return self; }
}   // namespace f4m_1406a6520

// @f4 0x1406a6530
namespace f4m_1406a6530 {
// Returns the object itself.
void* FUN_1406a6530(void* self) { return self; }
}   // namespace f4m_1406a6530

// @f4 0x1406a6540
namespace f4m_1406a6540 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
};

unsigned int FUN_1406a6540(UnkObject* self) {
    return self->unk11;
}
}   // namespace f4m_1406a6540

// @f4 0x1406a6550
namespace f4m_1406a6550 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt0ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[0]) & 0xfffffffffffffffe;
}
}   // namespace f4m_1406a6550

// @f4 0x1406a6560
namespace f4m_1406a6560 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_1406a6560(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_1406a6560

// @f4 0x1406a6570
namespace f4m_1406a6570 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1406a6570(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1406a6570

// @f4 0x1406a6580
namespace f4m_1406a6580 {
struct Record_1406a6580
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1406a6580(const Record_1406a6580* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1406a6580

// @f4 0x1406a6590
namespace f4m_1406a6590 {
struct Self1406a6590 {
    void* f000;
    float value;
};

// src: reasoned - field accessor at offset 0x8
float FUN_1406a6590(Self1406a6590* self)
{
    return self->value;
}
}   // namespace f4m_1406a6590

// @f4 0x1406a65a0
namespace f4m_1406a65a0 {
extern void* DAT_143734dc4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143734dc4.
void* FUN_1406a65a0()
{
    return &DAT_143734dc4;
}
}   // namespace f4m_1406a65a0

// @f4 0x1406a65b0
namespace f4m_1406a65b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406a65b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a65b0

// @f4 0x1406a65c0
namespace f4m_1406a65c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406a65c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a65c0

// @f4 0x1406a65d0
namespace f4m_1406a65d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1406a65d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406a65d0

// @f4 0x1406a65e0
namespace f4m_1406a65e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* FUN_1406a65e0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_1406a65e0

// @f4 0x1406a65f0
namespace f4m_1406a65f0 {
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_1406a68d0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1406a65f0();
};

void BSTScatterTable::FUN_1406a65f0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1406a68d0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1406a65f0

// @f4 0x1406a6700
namespace f4m_1406a6700 {
void FUN_1406a6720(void*, void*);

void* FUN_1406a6700(void* apArg1, void* apArg2)
{
    FUN_1406a6720(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace f4m_1406a6700

// @f4 0x1406a6720
namespace f4m_1406a6720 {
// Reference-counted object: vtable, then the count; slot 1 deletes it.
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    long refCount;
};

struct StringKey {
    const char* data;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    RefCountedObject* value;
    ScatterEntry* next;
};

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;
};

struct ScatterIterator {
    ScatterEntry* current;
    ScatterEntry* end;
};

void FUN_141b10830(unsigned int* hash, const char* data, unsigned int seed);
void FUN_1406a5aa0(ScatterEntry* dest, ScatterEntry* source);
void FUN_141b41e60(StringKey* key);

// Removes the entry an iterator points at and returns an iterator to the next used slot.
// src: PC_PDB_2019 0x1406a6720
// src: reasoned name (scatter-table erase by iterator: unlinks the entry, releases its value and key)
ScatterIterator* FUN_1406a6720(ScatterTable* table, ScatterIterator* result, ScatterIterator* where)
{
    ScatterEntry* entry = where->current;
    if (entry) {
        ScatterEntry* next = entry->next;
        if (next) {
            if (next == table->sentinel) {
                unsigned int hash;
                FUN_141b10830(&hash, entry->key.data, 0);
                ScatterEntry* bucket = &table->entries[hash & (table->capacity - 1)];
                if (bucket != entry) {
                    while (bucket->next != entry) {
                        bucket = bucket->next;
                    }
                    bucket->next = table->sentinel;
                }
                next = entry;
                ++entry;
            } else {
                FUN_1406a5aa0(entry, next);
                if (next < entry) {
                    ++entry;
                }
            }
            RefCountedObject* value = next->value;
            next->next = 0;
            if (value && _InterlockedDecrement(&value->refCount) == 0) {
                value->DeleteThis();
            }
            FUN_141b41e60(&next->key);
            ++table->freeCount;
        }
        // Skip over the slots released by the erase above, stopping at the first
        // slot still in use (or at the end of the table).
        bool scanning = true;
        while (scanning) {
            if (entry < where->end && !entry->next) {
                ++entry;
            } else {
                scanning = false;
            }
        }
    }
    result->end = where->end;
    result->current = entry;
    return result;
}
}   // namespace f4m_1406a6720

// @f4 0x1406a6820
namespace f4m_1406a6820 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); FUN_141b41ed0 copies it from another.
struct CopiedBasea6820
{
	void* unk00;  // 00

	void FUN_141b41ed0(const CopiedBasea6820& a_source);
};

// A record over that base with a reference-counted pointer at +8. FUN_1406a6820 copies the base part, then the pointer
// as a counted assignment written out.
struct PointerRecorda6820 : CopiedBasea6820
{
	NiPointer<NiRefObject> m_object;  // 08

	void FUN_1406a6820(const PointerRecorda6820& a_source);
};

void PointerRecorda6820::FUN_1406a6820(const PointerRecorda6820& a_source)
{
	CopiedBasea6820::FUN_141b41ed0(a_source);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_source.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1406a6820

// @f4 0x1406a6870
namespace f4m_1406a6870 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); FUN_141b41ed0 copies it from another.
struct CopiedBasea6870
{
	void* unk00;  // 00

	void FUN_141b41ed0(const CopiedBasea6870& a_source);
};

// A record over that base with a reference-counted pointer at +8. FUN_1406a6870 copies the base part from one source
// and takes the pointer from another (a counted assignment written out).
struct PointerRecorda6870 : CopiedBasea6870
{
	NiPointer<NiRefObject> m_object;  // 08

	void FUN_1406a6870(const CopiedBasea6870& a_base, const NiPointer<NiRefObject>& a_object);
};

void PointerRecorda6870::FUN_1406a6870(const CopiedBasea6870& a_base, const NiPointer<NiRefObject>& a_object)
{
	CopiedBasea6870::FUN_141b41ed0(a_base);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = a_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1406a6870

// @f4 0x1406a68d0
namespace f4m_1406a68d0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_1406a68d0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_1406a62b0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_1406a68d0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_1406a62b0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1406a68d0

// @f4 0x1406a6a20
namespace f4m_1406a6a20 {
struct HashMap_1406a6a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1406a54f0(HashMap_1406a6a20* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1406a65f0(HashMap_1406a6a20* map);

void FUN_1406a6a20(HashMap_1406a6a20* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1406a54f0(map, map->entries, keyHash, key, value, &result))
        FUN_1406a65f0(map);
}
}   // namespace f4m_1406a6a20

// @f4 0x1406a6b70
namespace f4m_1406a6b70 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10And12(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint16_t*>(fields + 16) = 0;
    fields[18] = 0;
    return fields;
}
}   // namespace f4m_1406a6b70

// @f4 0x1406a6b90
namespace f4m_1406a6b90 {
void FUN_1406a7660();

void FUN_1406a6b90(void)
{
    FUN_1406a7660();
    return;
}
}   // namespace f4m_1406a6b90

// @f4 0x1406a6f30
namespace f4m_1406a6f30 {
class DispatchInterface1406a6f30_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

void FUN_1406a6f30(uint64_t arg1, uint64_t arg2)
{
    const uint16_t value231 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
    if (static_cast<uint16_t>(0) >= value231) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg1);
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value321 + (static_cast<uint64_t>(loopValue1) * 8));
            const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value381);
            reinterpret_cast<DispatchInterface1406a6f30_2d*>(value381)->Invoke(arg2);
            const uint16_t value481 = *reinterpret_cast<const uint16_t*>(arg1 + 0x10);
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < static_cast<uint32_t>(value481)) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1406a6f30
