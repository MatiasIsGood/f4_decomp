// src/f4staging/f4blk_141370000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14137c000
namespace f4m_14137c000 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14137c000
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14137c000* m_next;     // 10

	ScatterEntry_14137c000(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14137c000* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_141381510(ScatterEntry_14137c000* a_entry, ScatterEntry_14137c000* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14137c000
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14137c000* m_eolPtr;   // 10

	ScatterEntry_14137c000* FUN_1413821d0(ScatterEntry_14137c000* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14137c000* Find(ScatterEntry_14137c000* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14137c000* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_14137c000(ScatterEntry_14137c000* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14137c000::FUN_14137c000(ScatterEntry_14137c000* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14137c000* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14137c000(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14137c000* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14137c000* freeEntry = FUN_1413821d0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14137c000* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_141381510(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14137c000* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14137c000), entry, sizeof(ScatterEntry_14137c000));
						prev->m_next = freeEntry;
						FUN_141381510(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14137c000

// @f4 0x14137c170
namespace f4m_14137c170 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1413836c0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14137c000(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14137c170(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14137c000(table, table->entries, keyHash, key, value, extra)) {
        FUN_1413836c0(table);
    }
}
}   // namespace f4m_14137c170

// @f4 0x14137c200
namespace f4m_14137c200 {
char* FUN_141383a10(char*);
void FUN_1426ed160(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14137c200(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    char* result3 = FUN_141383a10(value1);
    if (result3 != 0) {
        *reinterpret_cast<char**>(result3) = value2;
        if (value2 != 0) {
            FUN_1426ed160(value2);
        }
    }
    return 1;
}
}   // namespace f4m_14137c200

// @f4 0x14137c3f0
namespace f4m_14137c3f0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct BSIntrusiveRefCounted
{
    uint32_t refCount;  // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    BSStorage() : unk10(0), unk18(false) {}

    virtual void* DeleteThis(uint32_t flags);

    void* unk10;  // 10
    bool unk18;   // 18
};

class BSMemStorage : public BSStorage
{
public:
    BSMemStorage() : position(0), data(0) {}

    uint64_t size;      // 20
    uint64_t position;  // 28
    void* data;         // 30
};

class BSMemStorageHeapAllocator;

template <class Allocator>
class BSMemStorageAllocated : public BSMemStorage
{
public:
    BSMemStorageAllocated(uint64_t bufferSize);

    virtual void* DeleteThis(uint32_t flags);
};

// Allocates the storage's buffer from the heap.
template <>
BSMemStorageAllocated<BSMemStorageHeapAllocator>::BSMemStorageAllocated(uint64_t bufferSize)  // src: RTTI
{
    size = bufferSize;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    data = DAT_1438cc980.Allocate(bufferSize, 0, false);
}
}   // namespace f4m_14137c3f0

// @f4 0x14137c470
namespace f4m_14137c470 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_14137c470(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_14137c470

// @f4 0x14137c490
namespace f4m_14137c490 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14137c490: construct the array allocator and base, then return it.
void* FUN_14137c490(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14137c490

// @f4 0x14137c4b0
namespace f4m_14137c4b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14137c4b0: construct the array allocator and base, then return it.
void* FUN_14137c4b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14137c4b0

// @f4 0x14137c750
namespace f4m_14137c750 {
// One sink list of an event source: the array heap allocator and the element count.
// BSTArray<BSTEventSink<GameScript::StatsEvent>*, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct StatsSinkArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The lock fields are aliased so the pair can be read back whole after the two
// count stores, as the real BSSpinLock's volatile count requires.  src: PDB 1.10.155
struct StatsEventSource {
    union {
        BSSpinLock mLock;                    // 0x00
        struct {
            unsigned mOwningThread;
            volatile unsigned mLockCount;
        };
        volatile unsigned __int64 mLockPair;
    };
    StatsSinkArray pSinksA;                  // 0x08
    StatsSinkArray pPendingRegistersA;       // 0x20
    StatsSinkArray pPendingUnregistersA;     // 0x38
    unsigned __int8 cNotifying;              // 0x50
};

BSTArrayBase* FUN_141b10d00(BSTArrayBase* a);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* a);

// BSTEventSource<GameScript::StatsEvent>::BSTEventSource<GameScript::StatsEvent>.  src: PDB 1.10.155
StatsEventSource* FUN_14137c750(StatsEventSource* self)
{
    StatsSinkArray* pSinks = &self->pSinksA;
    self->mLock.owningThread = 0;
    self->mLockCount = 0;
    (void)self->mLockPair;
    FUN_141b10fd0(&pSinks->allocator);
    FUN_141b10d00(&pSinks->base);
    FUN_141b10fd0(&self->pPendingRegistersA.allocator);
    FUN_141b10d00(&self->pPendingRegistersA.base);
    FUN_141b10fd0(&self->pPendingUnregistersA.allocator);
    FUN_141b10d00(&self->pPendingUnregistersA.base);
    self->cNotifying = 0;
    return self;
}
}   // namespace f4m_14137c750

// @f4 0x14137cb40
namespace f4m_14137cb40 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_14137cb40(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_14137cb40

// @f4 0x14137cec0
namespace f4m_14137cec0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_14137cec0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14137cec0

// @f4 0x14137cef0
namespace f4m_14137cef0 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_14137cef0(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_14137cef0(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14137cef0
