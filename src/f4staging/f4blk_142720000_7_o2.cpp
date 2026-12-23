// src/f4staging/f4blk_142720000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x142727050
namespace f4m_142727050 {
// Giant lambda functor vtable via the DAT address form (claim 155/180 rule).
extern char DAT_14307d398;

extern void FUN_14270a120(void*, void*);
extern void FUN_141b41ca0(void*);
extern void FUN_14270ab20(void*, void*, void*, uint32_t);
extern void FUN_141b41e60(void*);
extern void FUN_14270a140(void*);

// 0x10-byte stack object A: functor vtable + capture.
struct FunA {
    void* vtbl;             // +0x00
    void* cap;              // +0x08
};

// 0x10-byte stack object B (helper-initialized, helper-cleaned).
struct FunB {
    char bytes[0x10];
};

void FUN_142727050(void* p1, void* p2, void* p3, uint32_t p4)
{
    FunA a;
    FUN_14270a120(&a, p2);
    a.cap = p2;
    a.vtbl = &DAT_14307d398;
    FunB b;
    FUN_141b41ca0(&b);
    FUN_14270ab20(p1, &a, p3, p4);
    FUN_141b41e60(&b);
    FUN_14270a140(&a);
}
}   // namespace f4m_142727050

// @f4 0x1427270e0
namespace f4m_1427270e0 {
extern "C" {
extern uint8_t DAT_14307d308[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_1427270e0(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d308;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_1427270e0

// @f4 0x142727170
namespace f4m_142727170 {
extern "C" {
extern uint8_t DAT_14307d338[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142727170(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d338;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142727170

// @f4 0x142727200
namespace f4m_142727200 {
extern "C" {
extern uint8_t DAT_14307d410[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142727200(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d410;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142727200

// @f4 0x142727290
namespace f4m_142727290 {
extern "C" {
extern uint8_t DAT_14307d320[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142727290(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d320;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142727290

// @f4 0x142727320
namespace f4m_142727320 {
extern "C" {
extern uint8_t DAT_14307d458[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142727320(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d458;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142727320

// @f4 0x1427273b0
namespace f4m_1427273b0 {
extern char DAT_14307d2c0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427273b0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_14307d2c0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427273b0

// @f4 0x142727430
namespace f4m_142727430 {
extern "C" {
extern uint8_t DAT_14307d470[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142727430(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d470;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142727430

// @f4 0x1427274c0
namespace f4m_1427274c0 {
extern "C" {
extern uint8_t DAT_14307d4e8[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_1427274c0(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d4e8;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_1427274c0

// @f4 0x142727550
namespace f4m_142727550 {
extern "C" {
extern uint8_t DAT_14307d350[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142727550(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_14307d350;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142727550

// @f4 0x1427275e0
namespace f4m_1427275e0 {
class Reader_1427275e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint32_t size, void* out);  // slot 4
};

// Reads 8 bytes through slot 4, storing them only on success.
int FUN_1427275e0(Reader_1427275e0* reader, uint64_t* out)
{
    uint64_t value;
    int result = reader->Read(8, &value);
    if (!result) {
        *out = value;
    }
    return result;
}
}   // namespace f4m_1427275e0

// @f4 0x142727610
namespace f4m_142727610 {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t FUN_141b41fe0(const uint64_t& key);

bool FUN_142727610(Node* node, const uint64_t& key)
{
    do
    {
        uint32_t count = node->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = FUN_141b41fe0(key);
            if (keyHash <= FUN_141b41fe0(node->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && node->keys[hi] == key)
            return true;
        node = node->children[hi];
    } while (node);
    return false;
}
}   // namespace f4m_142727610

// @f4 0x1427276d0
namespace f4m_1427276d0 {
struct KeyObj_1427276d0 { void* pData; };
extern "C" void FUN_141b41d70(KeyObj_1427276d0* dst, const KeyObj_1427276d0* src);

struct ScatterEntry_1427276d0;
extern "C" void FUN_14272c350(ScatterEntry_1427276d0* dst, ScatterEntry_1427276d0* next, const KeyObj_1427276d0* key, const uint8_t* value);

struct ScatterEntry_1427276d0 {
    KeyObj_1427276d0 key;
    uint8_t value;
    ScatterEntry_1427276d0* next;
    __forceinline ScatterEntry_1427276d0(ScatterEntry_1427276d0* nextEntry, const KeyObj_1427276d0& newKey, const uint8_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1427276d0;
extern ScatterEntry_1427276d0* FUN_14272d960(ScatterTable_1427276d0* table, ScatterEntry_1427276d0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1427276d0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1427276d0* sentinel;
    bool SetAt(ScatterEntry_1427276d0* entries, uint32_t hash, const KeyObj_1427276d0* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1427276d0
bool ScatterTable_1427276d0::SetAt(ScatterEntry_1427276d0* entries, uint32_t hash, const KeyObj_1427276d0* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1427276d0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1427276d0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1427276d0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1427276d0* freeEntry = FUN_14272d960(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_1427276d0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14272c350(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1427276d0), entry, sizeof(ScatterEntry_1427276d0));
                        home->next = freeEntry;
                        FUN_14272c350(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427276d0

// @f4 0x142727840
namespace f4m_142727840 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_142727840
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_142727840* m_next;     // 10

	ScatterEntry_142727840(const BSFixedString& a_key, void* const& a_value, ScatterEntry_142727840* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_14272c430(ScatterEntry_142727840* a_entry, ScatterEntry_142727840* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_142727840
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_142727840* m_eolPtr;   // 10

	ScatterEntry_142727840* FUN_14272da80(ScatterEntry_142727840* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_142727840* Find(ScatterEntry_142727840* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_142727840* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_142727840(ScatterEntry_142727840* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_142727840::FUN_142727840(ScatterEntry_142727840* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_142727840* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_142727840(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_142727840* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_142727840* freeEntry = FUN_14272da80(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_142727840* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_14272c430(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_142727840* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_142727840), entry, sizeof(ScatterEntry_142727840));
						prev->m_next = freeEntry;
						FUN_14272c430(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_142727840

// @f4 0x1427279b0
namespace f4m_1427279b0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1427279b0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1427279b0* m_next;     // 10

	ScatterEntry_1427279b0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1427279b0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_14272c480(ScatterEntry_1427279b0* a_entry, ScatterEntry_1427279b0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1427279b0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1427279b0* m_eolPtr;   // 10

	ScatterEntry_1427279b0* FUN_14272dae0(ScatterEntry_1427279b0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1427279b0* Find(ScatterEntry_1427279b0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1427279b0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1427279b0(ScatterEntry_1427279b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1427279b0::FUN_1427279b0(ScatterEntry_1427279b0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1427279b0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1427279b0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1427279b0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1427279b0* freeEntry = FUN_14272dae0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1427279b0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_14272c480(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1427279b0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1427279b0), entry, sizeof(ScatterEntry_1427279b0));
						prev->m_next = freeEntry;
						FUN_14272c480(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1427279b0

// @f4 0x142727b20
namespace f4m_142727b20 {
struct FixedStr_142727b20 { const void* pData; };
struct ArgVal_142727b20 { uint64_t unk00[2]; };
extern "C" {
void FUN_141b41d70(FixedStr_142727b20* dst, const FixedStr_142727b20* src);
void FUN_142729eb0(ArgVal_142727b20* dst, const ArgVal_142727b20* src);
void FUN_142788cb0(ArgVal_142727b20* dst, const ArgVal_142727b20* src);
}
struct ScatterEntry_142727b20;
struct ScatterTable_142727b20;

extern "C" {
void FUN_14272c530(ScatterEntry_142727b20* dst, ScatterEntry_142727b20* next, const FixedStr_142727b20* key, const ArgVal_142727b20* value);
}
extern ScatterEntry_142727b20* FUN_14272db90(ScatterTable_142727b20* table, ScatterEntry_142727b20* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_142727b20 {
    FixedStr_142727b20 key;
    ArgVal_142727b20 value;
    ScatterEntry_142727b20* next;

    __forceinline ScatterEntry_142727b20(ScatterEntry_142727b20* nextEntry, const FixedStr_142727b20& newKey, const ArgVal_142727b20& newValue) {
        FUN_141b41d70(&key, &newKey); FUN_142729eb0(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_142727b20 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142727b20* sentinel;

    bool SetAt(ScatterEntry_142727b20* entries, uint32_t hash, const FixedStr_142727b20* key, const ArgVal_142727b20* value);
};

// src: PC_PDB_2019 0x142727b20
bool ScatterTable_142727b20::SetAt(ScatterEntry_142727b20* entries, uint32_t hash, const FixedStr_142727b20* key, const ArgVal_142727b20* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142727b20* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142727b20(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142727b20* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_142788cb0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142727b20* freeEntry = FUN_14272db90(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142727b20* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14272c530(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142727b20), entry, sizeof(ScatterEntry_142727b20));
                        home->next = freeEntry;
                        FUN_14272c530(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727b20

// @f4 0x142727c90
namespace f4m_142727c90 {
struct FixedStr_142727c90 { void* pData; };
extern "C" void FUN_141b41d70(FixedStr_142727c90* dst, const FixedStr_142727c90* src);


struct ScatterEntry_142727c90;
extern "C" void FUN_14272c390(ScatterEntry_142727c90* dst, ScatterEntry_142727c90* next, const FixedStr_142727c90* key, const uint64_t* value);

struct ScatterEntry_142727c90 {
    FixedStr_142727c90 key;
    uint64_t value;
    ScatterEntry_142727c90* next;
    __forceinline ScatterEntry_142727c90(ScatterEntry_142727c90* nextEntry, const FixedStr_142727c90& newKey, const uint64_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142727c90;
extern ScatterEntry_142727c90* FUN_14272d9c0(ScatterTable_142727c90* table, ScatterEntry_142727c90* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142727c90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142727c90* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142727c90* entries, uint32_t hash, const FixedStr_142727c90* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727c90
int ScatterTable_142727c90::SetAtIfNotPresent(ScatterEntry_142727c90* entries, uint32_t hash, const FixedStr_142727c90* key, const uint64_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142727c90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142727c90(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142727c90* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142727c90* freeEntry = FUN_14272d9c0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142727c90* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14272c390(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142727c90), entry, sizeof(ScatterEntry_142727c90));
                        home->next = freeEntry;
                        FUN_14272c390(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727c90

// @f4 0x142727e00
namespace f4m_142727e00 {
struct FixedStr_142727e00 { void* pData; };
extern "C" void FUN_141b41d70(FixedStr_142727e00* dst, const FixedStr_142727e00* src);


struct ScatterEntry_142727e00;
extern "C" void FUN_14272c3e0(ScatterEntry_142727e00* dst, ScatterEntry_142727e00* next, const FixedStr_142727e00* key, const uint64_t* value);

struct ScatterEntry_142727e00 {
    FixedStr_142727e00 key;
    uint64_t value;
    ScatterEntry_142727e00* next;
    __forceinline ScatterEntry_142727e00(ScatterEntry_142727e00* nextEntry, const FixedStr_142727e00& newKey, const uint64_t& newValue) {
        FUN_141b41d70(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142727e00;
extern ScatterEntry_142727e00* FUN_14272da20(ScatterTable_142727e00* table, ScatterEntry_142727e00* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142727e00 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142727e00* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142727e00* entries, uint32_t hash, const FixedStr_142727e00* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727e00
int ScatterTable_142727e00::SetAtIfNotPresent(ScatterEntry_142727e00* entries, uint32_t hash, const FixedStr_142727e00* key, const uint64_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142727e00* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142727e00(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142727e00* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142727e00* freeEntry = FUN_14272da20(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142727e00* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_14272c3e0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142727e00), entry, sizeof(ScatterEntry_142727e00));
                        home->next = freeEntry;
                        FUN_14272c3e0(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727e00

// @f4 0x142727f70
namespace f4m_142727f70 {
extern "C" {
void* __fastcall FUN_141b41d70(void* dst, const void* src);
void* __fastcall FUN_14272db40(void* table, void* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall FUN_14272c4d0(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr {
    const char* data;
    __forceinline FixedStr(const FixedStr& o) { FUN_141b41d70(this, &o); }
};
struct ObjVar {
    FixedStr name;
    uint32_t f08;
    uint8_t f0c;
    uint8_t pad0d[3];
    __forceinline ObjVar(const ObjVar& o) : name(o.name), f08(o.f08), f0c(o.f0c) {}
};
struct ScatterEntry {
    FixedStr key;
    ObjVar val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const FixedStr& k, const ObjVar& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x142727f70
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ObjVar& val, void* functor);
};

int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ObjVar& val, void* functor) {
    (void)functor;
    int result = 0;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = -1;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(FUN_14272db40(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FUN_14272c4d0(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        FUN_14272c4d0(slot, sentinel, &key, &val);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142727f70
