// src/f4staging/f4blk_1405c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405cf000
namespace f4m_1405cf000 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void FUN_1405cf000(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    FUN_141b41d70(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace f4m_1405cf000

// @f4 0x1405cf0d0
namespace f4m_1405cf0d0 {
class MemoryManager;
class TESNPC;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESNPC* FUN_1405ae800(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESNPC, static_cast<ENUM_FORM_ID>(45)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESNPC* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESNPC* ConcreteFormFactory<TESNPC, static_cast<ENUM_FORM_ID>(45)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x308;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1405ae800(storage);
    }
    return nullptr;
}
}   // namespace f4m_1405cf0d0

// @f4 0x1405cf120
namespace f4m_1405cf120 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405cf120(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf120

// @f4 0x1405cf160
namespace f4m_1405cf160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405cf160(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf160

// @f4 0x1405cf1a0
namespace f4m_1405cf1a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405cf1a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf1a0

// @f4 0x1405cf1e0
namespace f4m_1405cf1e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405cf1e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf1e0

// @f4 0x1405cf220
namespace f4m_1405cf220 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405cf220(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf220

// @f4 0x1405cf260
namespace f4m_1405cf260 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1405cf260(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1405cf260

// @f4 0x1405cf2a0
namespace f4m_1405cf2a0 {
void FUN_141b138c0(void);

void FUN_1405cf2a0(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_1405cf2a0

// @f4 0x1405cf4e0
namespace f4m_1405cf4e0 {
class TESActorBase;

TESActorBase* FUN_1405cf4e0(TESActorBase* self)
{
    return self;
}
}   // namespace f4m_1405cf4e0

// @f4 0x1405cf4f0
namespace f4m_1405cf4f0 {
// Returns the address of the element at an index in an array of 32-bit values.

struct UInt32Array
{
	uint32_t* FUN_1405cf4f0(uint32_t a_index);

	uint32_t* data;  // 00
};

uint32_t* UInt32Array::FUN_1405cf4f0(uint32_t a_index)
{
	return &data[a_index];
}
}   // namespace f4m_1405cf4f0

// @f4 0x1405cf500
namespace f4m_1405cf500 {
// FUN_1405cf500: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1405cf500 {
    uint64_t* data;  // 00

    uint64_t* FUN_1405cf500(uint32_t a_index);
};

uint64_t* Object_1405cf500::FUN_1405cf500(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1405cf500

// @f4 0x1405cf510
namespace f4m_1405cf510 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cf880(void*);

void FUN_1405cf510(Object* apArg1)
{
    FUN_1405cf880(&apArg1->m8);
}
}   // namespace f4m_1405cf510

// @f4 0x1405cf520
namespace f4m_1405cf520 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cf910(void*);

void FUN_1405cf520(Object* apArg1)
{
    FUN_1405cf910(&apArg1->m8);
}
}   // namespace f4m_1405cf520

// @f4 0x1405cf530
namespace f4m_1405cf530 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cf9b0(void*);

void FUN_1405cf530(Object* apArg1)
{
    FUN_1405cf9b0(&apArg1->m8);
}
}   // namespace f4m_1405cf530

// @f4 0x1405cf540
namespace f4m_1405cf540 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cfa50(void*);

void FUN_1405cf540(Object* apArg1)
{
    FUN_1405cfa50(&apArg1->m8);
}
}   // namespace f4m_1405cf540

// @f4 0x1405cf550
namespace f4m_1405cf550 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cfaf0(void*);

void FUN_1405cf550(Object* apArg1)
{
    FUN_1405cfaf0(&apArg1->m8);
}
}   // namespace f4m_1405cf550

// @f4 0x1405cf560
namespace f4m_1405cf560 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cfb90(void*);

void FUN_1405cf560(Object* apArg1)
{
    FUN_1405cfb90(&apArg1->m8);
}
}   // namespace f4m_1405cf560

// @f4 0x1405cf570
namespace f4m_1405cf570 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cfc30(void*);

void FUN_1405cf570(Object* apArg1)
{
    FUN_1405cfc30(&apArg1->m8);
}
}   // namespace f4m_1405cf570

// @f4 0x1405cf580
namespace f4m_1405cf580 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1405cfcd0(void*);

void FUN_1405cf580(Object* apArg1)
{
    FUN_1405cfcd0(&apArg1->m8);
}
}   // namespace f4m_1405cf580

// @f4 0x1405cf590
namespace f4m_1405cf590 {
// A slot of the table: the key and the chain link (null while the slot is free).
struct TableEntry {
    uint32_t key;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* FUN_1405cf590(TableEntry* entries, uint32_t hash, const uint32_t& key) const;

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
};

// Looks the key up: starts at the slot the hash selects and follows the chain to its end. Returns the entry, or
// null when the key is not in the table.
TableEntry* ScatterTableState::FUN_1405cf590(TableEntry* entries, uint32_t hash, const uint32_t& key) const
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1405cf590

// @f4 0x1405cf5e0
namespace f4m_1405cf5e0 {
struct HashEntryLarge_1405cf5e0 {
    uint32_t key;          
    uint32_t unk04;        
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    HashEntryLarge_1405cf5e0* next;  
};

struct HashTableLarge_1405cf5e0 {
    uint32_t unk00;          
    uint32_t bucketCount;    
    uint64_t unk08;          
    HashEntryLarge_1405cf5e0* end;     
};

HashEntryLarge_1405cf5e0* FUN_1405cf5e0(HashTableLarge_1405cf5e0* table, HashEntryLarge_1405cf5e0* buckets, uint32_t hash, const uint32_t* key)
{
    HashEntryLarge_1405cf5e0* found = 0;
    if (buckets != 0) {
        HashEntryLarge_1405cf5e0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_1405cf5e0

// @f4 0x1405cf640
namespace f4m_1405cf640 {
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
ScatterEntry24* FUN_1405cf640(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405cf640

// @f4 0x1405cf6a0
namespace f4m_1405cf6a0 {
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
ScatterEntry24* FUN_1405cf6a0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405cf6a0

// @f4 0x1405cf700
namespace f4m_1405cf700 {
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
ScatterEntry24* FUN_1405cf700(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405cf700

// @f4 0x1405cf760
namespace f4m_1405cf760 {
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
ScatterEntry24* FUN_1405cf760(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405cf760

// @f4 0x1405cf810
namespace f4m_1405cf810 {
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
ScatterEntry24* FUN_1405cf810(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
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
}   // namespace f4m_1405cf810

// @f4 0x1405cf880
namespace f4m_1405cf880 {
// src: PC_PDB_2019 0x1405cf880

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    unsigned int key;           // +0x00
    float value;                // +0x04
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(unsigned int const& aKey, float& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, unsigned int const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(unsigned int const& aKey, float& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->value;
    return result;
}
}   // namespace f4m_1405cf880

// @f4 0x1405cf910
namespace f4m_1405cf910 {
void FUN_141b107a0(uint32_t *hash, uint32_t key, uint32_t unk);
void FUN_1402a2c30(void*,void*);

struct HashEntry_1405cf910 {
    uint32_t key;       
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    HashEntry_1405cf910 *next;    
};

struct HashTable_1405cf910 {
    uint32_t unk000;      
    uint32_t mask;        
    uint32_t unk008;      
    uint32_t unk00c;      
    HashEntry_1405cf910 *end;       
    uint64_t unk018;      
    HashEntry_1405cf910 *buckets;   
};

bool FUN_1405cf910(HashTable_1405cf910 *table, const uint32_t *key, void *out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    HashEntry_1405cf910 *found = 0;
    HashEntry_1405cf910 *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry_1405cf910 *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_1402a2c30(out, (void*)((const uint8_t *)found + 4));

    return result;
}
}   // namespace f4m_1405cf910

// @f4 0x1405cf9b0
namespace f4m_1405cf9b0 {
void FUN_141b10830(uint32_t* result, uint64_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct Entry_1405cf9b0
{
    uint64_t key;                     // 0x00
    float value;                      // 0x08
    Entry_1405cf9b0* next;            // 0x10: null when the slot is empty
};

struct Table_1405cf9b0
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_1405cf9b0* sentinel;        // 0x10
    char pad18[0x8];
    Entry_1405cf9b0* entries;         // 0x20

    bool FUN_1405cf9b0(const uint64_t& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x1405cf9b0 (BSTScatterTableBase<...TESNPC const*,float...>::GetAtImpl)
bool Table_1405cf9b0::FUN_1405cf9b0(const uint64_t& aKey, float& aValue) const
{
    uint32_t hash;
    FUN_141b10830(&hash, aKey, 0);
    Entry_1405cf9b0* result = 0;
    if (entries)
    {
        Entry_1405cf9b0* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_1405cf9b0

// @f4 0x1405cfa50
namespace f4m_1405cfa50 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_1405cfa50(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_1405cfa50

// @f4 0x1405cfaf0
namespace f4m_1405cfaf0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1405cfaf0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1405cfaf0* next;
};

struct HashMap_1405cfaf0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1405cfaf0* sentinel;
    uint64_t unk18;
    HashEntry_1405cfaf0* entries;
};

bool FUN_1405cfaf0(HashMap_1405cfaf0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1405cfaf0* found = nullptr;
    if (map->entries) {
        HashEntry_1405cfaf0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1405cfaf0

// @f4 0x1405cfb90
namespace f4m_1405cfb90 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1405cfb90
{
    uint64_t key;
    uint64_t value;
    HashEntry_1405cfb90* next;
};

struct HashMap_1405cfb90
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1405cfb90* sentinel;
    uint64_t unk18;
    HashEntry_1405cfb90* entries;
};

bool FUN_1405cfb90(HashMap_1405cfb90* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1405cfb90* found = nullptr;
    if (map->entries) {
        HashEntry_1405cfb90* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1405cfb90

// @f4 0x1405cfc30
namespace f4m_1405cfc30 {
struct Key1405cfc30 { void* pData; };
struct Point1405cfc30
{
    float x;
    float y;
    float z;
    Point1405cfc30& operator=(Point1405cfc30 const& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct Entry1405cfc30
{
    Key1405cfc30 key;
    Point1405cfc30 value;
    uint8_t pad14[4];
    Entry1405cfc30* pNext;
};
struct Table1405cfc30
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint8_t pad08[8];
    Entry1405cfc30* pTerminator;
    uint8_t pad18[8];
    Entry1405cfc30* pTable;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1405cfc30
bool FUN_1405cfc30(Table1405cfc30 const* table, Key1405cfc30 const& aKey, Point1405cfc30& aValue)
{
    uint32_t hash;
    FUN_141b10830(&hash, (uint64_t)aKey.pData, 0);

    Entry1405cfc30* found = nullptr;
    Entry1405cfc30* entries = table->pTable;
    if (entries)
    {
        Entry1405cfc30* entry = &entries[hash & (table->uiSize - 1)];
        if (entry && entry->pNext)
        {
            void* const keyData = aKey.pData;
            do
            {
                if (entry->key.pData == keyData)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        aValue = found->value;
    }
    return result;
}
}   // namespace f4m_1405cfc30

// @f4 0x1405cfcd0
namespace f4m_1405cfcd0 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_1405cfcd0(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_1405cfcd0

// @f4 0x1405cfd70
namespace f4m_1405cfd70 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};


void FUN_1405cfd70(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s1();
    return;
}
}   // namespace f4m_1405cfd70

// @f4 0x1405cfd80
namespace f4m_1405cfd80 {
struct FUN_1405cfd80_Data
{
    uint8_t unk00[0x30];
    uint8_t part[8]; // 0x30
};

struct FUN_1405cfd80_Entry
{
    uint8_t             unk00[0x88];
    FUN_1405cfd80_Data* data; // 0x88
    uint8_t             unk90[0x10];
};

// Reasoned: the part (0x30) of an entry's data, or the entry itself without data.
struct FUN_1405cfd80_Object
{
    void* FUN_1405cfd80(int32_t index) const;

    uint8_t              unk00[0x148];
    FUN_1405cfd80_Entry* entries; // 0x148
};

void* FUN_1405cfd80_Object::FUN_1405cfd80(int32_t index) const
{
    FUN_1405cfd80_Entry* entry = &entries[index];
    void* result = entry;
    if (entry->data)
        result = entry->data->part;
    return result;
}
}   // namespace f4m_1405cfd80

// @f4 0x1405cfdb0
namespace f4m_1405cfdb0 {
class TESActorBase;

int FUN_1405cfdb0(const TESActorBase*)
{
    return 0;
}
}   // namespace f4m_1405cfdb0

// @f4 0x1405cfdc0
namespace f4m_1405cfdc0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1405cfdc0(Obj* self) { return (Obj*)((char*)self + 0x238); }
}   // namespace f4m_1405cfdc0

// @f4 0x1405cfdd0
namespace f4m_1405cfdd0 {
struct Object_1405cfdd0
{
    void* FUN_1405cfdd0(int32_t index) const;

    uint8_t unk00[0x368];
    void* items[1]; // 0x368
};

// Returns the item at the index.
void* Object_1405cfdd0::FUN_1405cfdd0(int32_t index) const
{
    return items[index];
}
}   // namespace f4m_1405cfdd0

// @f4 0x1405cfde0
namespace f4m_1405cfde0 {
// The part at 0x18 (it is in use while its pointer at +0x08 is set).
struct FUN_1405cfde0_Part
{
    uint64_t unk00;
    void*    object; // 0x08
};

// Reasoned: the part when it is in use, else NULL.
struct FUN_1405cfde0_Owner
{
    FUN_1405cfde0_Part* FUN_1405cfde0();

    uint8_t            unk00[0x18];
    FUN_1405cfde0_Part part; // 0x18
};

FUN_1405cfde0_Part* FUN_1405cfde0_Owner::FUN_1405cfde0()
{
    return part.object ? &part : NULL;
}
}   // namespace f4m_1405cfde0

// @f4 0x1405cfdf0
namespace f4m_1405cfdf0 {
struct Obj {
    char m_pad_0x0[0x2a0];
    void* m_value;
};

void* FUN_1405cfdf0(Obj* self) { return self->m_value; }
}   // namespace f4m_1405cfdf0

// @f4 0x1405cfe00
namespace f4m_1405cfe00 {
struct Record_1405cfe00
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned int flags;
};
unsigned char FUN_1405cfe00(const Record_1405cfe00* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 21);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405cfe00

// @f4 0x1405cfe10
namespace f4m_1405cfe10 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESNPC;

const ENUM_FORM_ID kNPC_ = static_cast<ENUM_FORM_ID>(0x2D);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESNPC, kNPC_>*)
{
    return kNPC_;
}
}   // namespace f4m_1405cfe10

// @f4 0x1405cfe20
namespace f4m_1405cfe20 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1405cfe20(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1405cfe20

// @f4 0x1405cfe30
namespace f4m_1405cfe30 {
class TESActorBase;

bool FUN_1405cfe30(const TESActorBase*)
{
    return false;
}
}   // namespace f4m_1405cfe30

// @f4 0x1405cfe40
namespace f4m_1405cfe40 {
class Owner_1405cfe40
{
public:
    float FUN_1405cfe40(int index) const;

    char pad00[0x180];
    float values[2];    // 0x180
};

float Owner_1405cfe40::FUN_1405cfe40(int index) const
{
    if ((uint32_t)index <= 1)
        return values[index];
    return 0.0f;
}
}   // namespace f4m_1405cfe40

// @f4 0x1405cfe60
namespace f4m_1405cfe60 {
typedef uint8_t Entry[8];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count8ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* finish) {
    return finish[0] - start[1];
}
}   // namespace f4m_1405cfe60

// @f4 0x1405cfe70
namespace f4m_1405cfe70 {
struct Record_1405cfe70
{
    unsigned __int64 unk00;
    unsigned int flags;
};
unsigned char FUN_1405cfe70(const Record_1405cfe70* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 18);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1405cfe70

// @f4 0x1405cfe80
namespace f4m_1405cfe80 {
void FUN_1405d0b70();

void FUN_1405cfe80(void)
{
    FUN_1405d0b70();
    return;
}
}   // namespace f4m_1405cfe80

// @f4 0x1405cfef0
namespace f4m_1405cfef0 {
// Reasoned: whether bit 1 or bit 2 of the signed flag byte at 0x70 is clear, chosen by the argument.
struct FUN_1405cfef0_Object
{
    bool FUN_1405cfef0(int32_t which) const;
    bool IsBit(int n) const { return (((uint32_t)flags >> n) & 1) ? true : false; }

    uint8_t unk00[0x70];
    char    flags; // 0x70
};

bool FUN_1405cfef0_Object::FUN_1405cfef0(int32_t which) const
{
    if (which == 0)
        return IsBit(2) ? false : true;
    return IsBit(1) ? false : true;
}
}   // namespace f4m_1405cfef0

// @f4 0x1405cff10
namespace f4m_1405cff10 {
struct FUN_1405cff10_Struct {
    uint8_t unk00[0x698];
    void* unk698[0x1]; 
};



struct FUN_1405cff10_Data {
    uint8_t unk00[0x48];
    void* unk48;
};

extern "C" void* FUN_1405cff10(FUN_1405cff10_Struct* self, int32_t index)
{
    void** array = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x698);
    void* ptr = array[index];

    if (ptr != nullptr)
    {
        FUN_1405cff10_Data* data = reinterpret_cast<FUN_1405cff10_Data*>(ptr);
        return data->unk48;
    }

    return nullptr;
}
}   // namespace f4m_1405cff10

// @f4 0x1405cff30
namespace f4m_1405cff30 {
struct HashEntry_1405cff30
{
    uint64_t value;     // 00
    HashEntry_1405cff30* next;    // 08
};

struct HashTable_1405cff30
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1405cff30* FUN_1405cff30(HashTable_1405cff30* table, HashEntry_1405cff30* entries)
{
    HashEntry_1405cff30* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1405cff30* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1405cff30

// @f4 0x1405cff80
namespace f4m_1405cff80 {
namespace BGSCharacterMorph {
struct Transform {
    float components[9];
};
}

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;

public:
    Entry* GetNewEntry(Entry* apTable);

private:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<unsigned, BGSCharacterMorph::Transform, BSTScatterTableDefaultKVStorage> MorphEntry;
typedef BSTScatterTableTraits<unsigned, BGSCharacterMorph::Transform,
                              BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned>,
                              BSTScatterTableHeapAllocator<MorphEntry>, 8> MorphTraits;

// src: PC_PDB_2019 0x1405cff80
template <> MorphEntry* BSTScatterTableKernel<MorphTraits>::GetNewEntry(MorphEntry* apTable)
{
    Entry* result = nullptr;
    if (uiFree) {
        const unsigned mask = uiSize - 1;
        do {
            Entry* entry = apTable + (uiLastFree = (uiLastFree - 1) & mask);
            if (!entry->pNext)
                result = entry;
        } while (!result);
        --uiFree;
    }
    return result;
}
}   // namespace f4m_1405cff80

// @f4 0x1405cffe0
namespace f4m_1405cffe0 {
// One slot of a scatter table whose key and value are 8 bytes each.
struct ScatterTableEntry
{
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next; // NULL when the slot is free
};

// Layout src: modding community (BSTScatterTable).
struct ScatterTableBase
{
    ScatterTableEntry* FUN_1405cffe0(ScatterTableEntry* entries);

    uint32_t pad00;
    uint32_t capacity; // a power of two
    uint32_t free;
    uint32_t lastFree;
};

// Takes a free slot, searching downwards from the last one handed out; null when the table is full.
ScatterTableEntry* ScatterTableBase::FUN_1405cffe0(ScatterTableEntry* entries)
{
    ScatterTableEntry* entry = NULL;
    if (free != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            lastFree = (lastFree - 1) & mask;
            ScatterTableEntry* candidate = &entries[lastFree];
            if (candidate->next == NULL)
            {
                entry = candidate;
            }
        } while (!entry);
        --free;
    }
    return entry;
}
}   // namespace f4m_1405cffe0
