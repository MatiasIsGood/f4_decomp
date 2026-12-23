// src/f4staging/f4blk_1401b0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x1401b5060
namespace f4m_1401b5060 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b5060
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b5060* m_next;     // 10

	ScatterEntry_1401b5060(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b5060* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1401b6be0(ScatterEntry_1401b5060* a_entry, ScatterEntry_1401b5060* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b5060
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b5060* m_eolPtr;   // 10

	ScatterEntry_1401b5060* FUN_1401b7200(ScatterEntry_1401b5060* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b5060* Find(ScatterEntry_1401b5060* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b5060* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1401b5060(ScatterEntry_1401b5060* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b5060::FUN_1401b5060(ScatterEntry_1401b5060* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b5060* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b5060(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b5060* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1401b5060* freeEntry = FUN_1401b7200(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b5060* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1401b6be0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b5060* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b5060), entry, sizeof(ScatterEntry_1401b5060));
						prev->m_next = freeEntry;
						FUN_1401b6be0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1401b5060

// @f4 0x1401b51d0
namespace f4m_1401b51d0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1401b4d80(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1401b7540(Object* object);

// Retries an operation until it succeeds.
void FUN_1401b51d0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1401b4d80(object, object->field_20, value, id, arg, extra))
        FUN_1401b7540(object);
}
}   // namespace f4m_1401b51d0

// @f4 0x1401b5260
namespace f4m_1401b5260 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1401b7650(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1401b4ef0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1401b5260(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401b4ef0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1401b7650(table);
    }
}
}   // namespace f4m_1401b5260

// @f4 0x1401b52f0
namespace f4m_1401b52f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1401b7760(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1401b5060(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1401b52f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401b5060(table, table->entries, keyHash, key, value, extra)) {
        FUN_1401b7760(table);
    }
}
}   // namespace f4m_1401b52f0

// @f4 0x1401b5570
namespace f4m_1401b5570 {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void FUN_141b42770(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* FUN_1401b5570(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    FUN_141b42770((unsigned char*)self + 8, other);
    return self;
}
}   // namespace f4m_1401b5570

// @f4 0x1401b55a0
namespace f4m_1401b55a0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1401b55a0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1401b55a0

// @f4 0x1401b55d0
namespace f4m_1401b55d0 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_1401b55d0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_1401b55d0

// @f4 0x1401b5600
namespace f4m_1401b5600 {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
};

void FUN_141b42770(void*, unsigned __int64);

Object* FUN_1401b5600(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = apArg2->u0;
	FUN_141b42770(&apThis->k8, auiArg3);
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_1401b5600

// @f4 0x1401b5640
namespace f4m_1401b5640 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1401b5640(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1401b5640(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1401b5640

// @f4 0x1401b5680
namespace f4m_1401b5680 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_1401b5680(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_1401b5680(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_1401b5680

// @f4 0x1401b5cf0
namespace f4m_1401b5cf0 {
void FUN_141b0ec90(void*);

void* FUN_1401b5cf0(void* apArg1)
{
    FUN_141b0ec90(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_1401b5cf0

// @f4 0x1401b5d10
namespace f4m_1401b5d10 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

void FUN_141b0ecc0(Object*, unsigned __int64, unsigned int);

Object* FUN_1401b5d10(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b0ecc0(apThis, auiArg1, 8);
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1401b5d10

// @f4 0x1401b5d40
namespace f4m_1401b5d40 {
// The object holds a heap string buffer and a second word used as a length cache.
struct StringBuffer {
    char* data;
    uint64_t cachedLength;
};

// Reserves storage for a copy of the source text and installs it in the buffer.
// src: reasoned name (string assignment helper with a sentinel empty representation)
void FUN_141b0ecc0(StringBuffer* self, size_t size, size_t elementSize);

StringBuffer* AssignStringBuffer(StringBuffer* self, size_t size, const char* source)
{
    FUN_141b0ecc0(self, size, 8);
    self->cachedLength = 0;
    strcpy_s(self->data, size, source);
    return self;
}
}   // namespace f4m_1401b5d40
