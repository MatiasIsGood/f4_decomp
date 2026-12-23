// src/f4staging/f4blk_1424e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1424e7080
namespace f4m_1424e7080 {
struct FixedStr_1424e7080 { const void* pData; };
extern "C" {
void FUN_141b41d70(FixedStr_1424e7080* dst, const FixedStr_1424e7080* src);
void FUN_141b41ed0(FixedStr_1424e7080* dst, const FixedStr_1424e7080* src);
}
struct ScatterEntry_1424e7080;
struct ScatterTable_1424e7080;

extern "C" {
void FUN_1424e76c0(ScatterEntry_1424e7080* dst, ScatterEntry_1424e7080* next, const uint8_t* key, const FixedStr_1424e7080* value);
}
extern ScatterEntry_1424e7080* FUN_1424e7850(ScatterTable_1424e7080* table, ScatterEntry_1424e7080* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* data, uint32_t len, uint32_t seed);

struct ScatterEntry_1424e7080 {
    uint8_t key;
    FixedStr_1424e7080 value;
    ScatterEntry_1424e7080* next;

    __forceinline ScatterEntry_1424e7080(ScatterEntry_1424e7080* nextEntry, const uint8_t& newKey, const FixedStr_1424e7080& newValue) {
        key = newKey; FUN_141b41d70(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable_1424e7080 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424e7080* sentinel;

    bool SetAt(ScatterEntry_1424e7080* entries, uint32_t hash, const uint8_t* key, const FixedStr_1424e7080* value);
};

// src: PC_PDB_2019 0x1424e7080
bool ScatterTable_1424e7080::SetAt(ScatterEntry_1424e7080* entries, uint32_t hash, const uint8_t* key, const FixedStr_1424e7080* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424e7080* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1424e7080(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424e7080* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141b41ed0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1424e7080* freeEntry = FUN_1424e7850(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10740(&existingHash, &entry->key, 1, 0);
                    ScatterEntry_1424e7080* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1424e76c0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424e7080), entry, sizeof(ScatterEntry_1424e7080));
                        home->next = freeEntry;
                        FUN_1424e76c0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424e7080

// @f4 0x1424e71f0
namespace f4m_1424e71f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

void FUN_141b10740(void*, void*, int, int);
unsigned char FUN_1424e7080(void*, void*, int, void*, void*, void*);
void FUN_1424e7a50(void*);

void FUN_1424e71f0(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    int tmp;
    FUN_141b10740(&tmp, apArg2, 0 + 1, 0);
    int value = tmp;
    if ((FUN_1424e7080(apArg1, apArg1->m618, tmp, apArg2, apArg3, apArg4)) == 0)
    {
        do
        {
            FUN_1424e7a50(apArg1);
        } while ((FUN_1424e7080(apArg1, apArg1->m618, value, apArg2, apArg3, apArg4)) == 0);
    }
}
}   // namespace f4m_1424e71f0

// @f4 0x1424e7320
namespace f4m_1424e7320 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_1424e7320(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2);
    *reinterpret_cast<uint8_t*>((arg1 + 8) - 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
    FUN_141b41d70((arg1 + 8), arg3);
    return arg1;
}
}   // namespace f4m_1424e7320

// @f4 0x1424e7350
namespace f4m_1424e7350 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct Result_1424e7350 {
    uint8_t unk00;
    uint32_t unk_field_1;
    uint16_t unk_field_2;
    uint8_t unk_field_3;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Result_1424e7350* FUN_1424e7350(Result_1424e7350* self, uint64_t value, const uint8_t* flag, const void* str)
{
    self->unk00 = *flag;
    FUN_141b41d70(reinterpret_cast<uint8_t*>(self) + 8, str);
    self->unk08 = value;
    return self;
}
}   // namespace f4m_1424e7350

// @f4 0x1424e7440
namespace f4m_1424e7440 {
class BSFixedString
{
public:
	~BSFixedString();

	const char* pData;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
	Key key;
	Value value;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Storage<Key, Value> Data;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
	template <class Entry>
	struct Allocator
	{
		void Deallocate() { pTable = 0; }

		__declspec(align(8)) unsigned char Storage[N * sizeof(Entry)];
		Entry* pTable;
	};
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class AllocatorT, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key key_type;
	typedef Value mapped_type;
	typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
	typedef AllocatorT allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
	typedef typename Traits::entry_type entry_type;

	static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue);

	unsigned int pad00;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	const entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef BSTScatterTableKernel<Traits> Kernel;
	typedef typename Kernel::entry_type entry_type;

	typename Traits::allocator_type Alloc;

protected:
	~BSTScatterTableBase();
};

// src: PC_PDB_2019 0x1424e7440
template <class Traits>
BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
	if (Alloc.pTable)
	{
		entry_type* pEntry = Alloc.pTable;
		unsigned int n = this->uiSize;
		while (n)
		{
			--n;
			if (pEntry->pNext)
			{
				Kernel::NoOpFunctor(pEntry->Data.key, pEntry->Data.value);
				pEntry->pNext = 0;
				pEntry->Data.value.~BSFixedString();
			}
			++pEntry;
		}
		this->uiSize = 0;
		this->uiFree = 0;
		Alloc.Deallocate();
		this->uiLastFree = 0;
	}
	else
	{
		this->uiSize = 0;
		this->uiFree = 0;
		this->uiLastFree = 0;
	}
}

typedef BSTScatterTableEntry<unsigned char, BSFixedString, BSTScatterTableDefaultKVStorage> ButtonNameEntry;
typedef BSTScatterTableTraits<unsigned char, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned char>,
	BSTStaticHashMapBase<unsigned char, BSFixedString, 64, BSTScatterTableDefaultHashPolicy>::Allocator<ButtonNameEntry>, 64> ButtonNameTraits;

template BSTScatterTableBase<ButtonNameTraits>::~BSTScatterTableBase();
}   // namespace f4m_1424e7440

// @f4 0x1424e7590
namespace f4m_1424e7590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1424e7590(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1424e7590

// @f4 0x1424e7600
namespace f4m_1424e7600 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (MovementAgent, vtable slot 0 is its scalar deleting destructor)
class MovementAgent
{
public:
	virtual ~MovementAgent() {}

	void* FUN_1424e7600(unsigned int flags);
};

void* MovementAgent::FUN_1424e7600(unsigned int flags)
{
	this->MovementAgent::~MovementAgent();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e7600

// @f4 0x1424e7650
namespace f4m_1424e7650 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { FUN_1424ef0d0(this); }

	void* FUN_1424e7650(unsigned int flags);
};

void* IMovementState::FUN_1424e7650(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e7650

// @f4 0x1424e76c0
namespace f4m_1424e76c0 {
// The small per-object state initialized here: a one-byte flag, the lock that
// has been acquired for the object, and the object it belongs to.
struct ScopedLockState {
    bool active;
    BSSpinLock* lock;
    void* owner;
};

// Acquires the spin lock held by *lockHolder and records it in the output slot.
void FUN_141b41d70(BSSpinLock** outSlot, BSSpinLock** lockHolder);

// Initializes a scoped-lock record: copies the flag, acquires the lock and
// stores the owning pointer. // src: reasoned name from the field layout and the lock-acquire call
void InitScopedLockState(ScopedLockState* state, void* owner, const bool* active, BSSpinLock** lockHolder)
{
    if (!state)
        return;

    state->active = *active;
    FUN_141b41d70(&state->lock, lockHolder);
    state->owner = owner;
}
}   // namespace f4m_1424e76c0

// @f4 0x1424e7740
namespace f4m_1424e7740 {
struct Entry_1424e7740 {
    uint8_t key;
    uint8_t unk01[0x0F];
    Entry_1424e7740* next;
};

struct Table_1424e7740 {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Entry_1424e7740* sentinel;
};

Entry_1424e7740* target_1424e7740(Table_1424e7740* self, Entry_1424e7740* items, uint32_t hash, const uint8_t& key) {
    Entry_1424e7740* found = nullptr;
    if (items) {
        Entry_1424e7740* e = &items[(self->capacity - 1) & hash];
        if (e && e->next != nullptr) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1424e7740

// @f4 0x1424e77a0
namespace f4m_1424e77a0 {
struct TableBucket_1424e77a0
{
    uint8_t key;                        
    uint64_t unk08;                     
    TableBucket_1424e77a0* next;        
};

struct HashTable_1424e77a0
{
    uint32_t unk00;                     
    uint32_t mask;                      
    uint64_t unk08;                     
    TableBucket_1424e77a0* end;         
    uint64_t unk18;                     
    uint8_t unk20[0x5f8];               
    TableBucket_1424e77a0* buckets;     
};

void FUN_141b10740(uint32_t* hash, const uint8_t* key, uint32_t seed, uint32_t flags);
void FUN_141b41ed0(void* out, const void* value);

bool FUN_1424e77a0(HashTable_1424e77a0* table, const uint8_t* key, void* out)
{
    uint32_t hash;
    FUN_141b10740(&hash, key, 1, 0);

    TableBucket_1424e77a0* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket_1424e77a0* bucket = &table->buckets[hash & (table->mask - 1)];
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
        FUN_141b41ed0(out, &found->unk08);
    return any;
}
}   // namespace f4m_1424e77a0

// @f4 0x1424e7850
namespace f4m_1424e7850 {
// BSTScatterTableEntry<uchar, BSFixedString>: one slot of the hash table.
struct UcharBSFixedStringEntry {
    uint8_t key;
    void* value;
    UcharBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys uchar and values BSFixedString: the counts of a hash table.
struct UcharBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UcharBSFixedStringEntry* GetNewEntry(UcharBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UcharBSFixedStringEntry* UcharBSFixedStringEntryKernel::GetNewEntry(UcharBSFixedStringEntry* entries)
{
    UcharBSFixedStringEntry* entry = nullptr;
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
}   // namespace f4m_1424e7850

// @f4 0x1424e78b0
namespace f4m_1424e78b0 {
void FUN_141b10740(uint32_t* result, void* source, uint32_t first, uint32_t second);

// Runs FUN_141b10740 on the source with the arguments 1 and 0 and returns the 32-bit result it writes.
uint32_t FUN_1424e78b0(void* object, void* source)
{
    uint32_t result;
    FUN_141b10740(&result, source, 1, 0);
    return result;
}
}   // namespace f4m_1424e78b0

// @f4 0x1424e7940
namespace f4m_1424e7940 {
// Does nothing (an empty override or callback).
void FUN_1424e7940()
{
}
}   // namespace f4m_1424e7940

// @f4 0x1424e7950
namespace f4m_1424e7950 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StaticObject {
    void* vtable;
};

extern int DAT_1465945fc;
extern uint32_t DAT_146594608;
extern StaticObject DAT_146594600;
extern char DAT_14302eaf8;
extern void DAT_142c02270();

void FUN_142936bcc(void (*function)());

static inline int BeginInit(int* flag)
{
    int state = *flag;
    if (state != 2) {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(flag), 1, 0);
        if (state == 1) {
            unsigned int tries = 0;
            do {
                unsigned long delay;
                if (tries < 10000) {
                    ++tries;
                    delay = 0;
                } else {
                    delay = 1;
                }
                Sleep(delay);
                state = *flag;
            } while (state == 1);
        }
    }
    return state;
}

// Returns a lazily constructed static object, guarded by a spin-wait initialisation flag.
StaticObject* FUN_1424e7950()
{
    int state = BeginInit(&DAT_1465945fc);
    if ((DAT_146594608 & 1) == 0) {
        DAT_146594608 |= 1;
        DAT_146594600.vtable = &DAT_14302eaf8;
        FUN_142936bcc(DAT_142c02270);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_1465945fc = 2;
    }
    return &DAT_146594600;
}
}   // namespace f4m_1424e7950

// @f4 0x1424e7a50
namespace f4m_1424e7a50 {
struct BSTScatterTableEntry {
    unsigned char key;
    BSFixedString value;
    BSTScatterTableEntry* next;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, const void* __restrict data, unsigned int size, unsigned int seed);
}

struct BSTScatterTableKernel {
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIdx;
    unsigned long long pad10;
};

struct BSTScatterTableStaticAllocator {
    BSTScatterTableEntry staticTable[64];
};

struct BSTScatterTableBase : BSTScatterTableKernel, BSTScatterTableStaticAllocator {
    BSTScatterTableEntry* pTable;

    void Rehash();
};

bool FUN_1424e7b10(BSTScatterTableBase* table, BSTScatterTableEntry* entries, unsigned int hash,
                   const BSTScatterTableEntry* entry);

// src: PC_PDB_2019 0x1424e7a50
void BSTScatterTableBase::Rehash()
{
    unsigned int oldCapacity = capacity;
    BSTScatterTableEntry* oldTable = pTable;
    unsigned int newCapacity;
    if (oldCapacity != 0)
        newCapacity = oldCapacity * 2;
    else
        newCapacity = 64;
    pTable = BSTScatterTableStaticAllocator::staticTable;
    capacity = newCapacity;
    freeCount = newCapacity;
    freeIdx = newCapacity;
    if (pTable && newCapacity != 0) {
        BSTScatterTableEntry* e = pTable;
        for (unsigned int n = newCapacity; n != 0; --n) {
            e->next = 0;
            ++e;
        }
    }
    if (oldTable && oldCapacity) {
        unsigned int n = oldCapacity;
        do {
            --n;
            if (oldTable->next) {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, oldTable, 1, 0);
                FUN_1424e7b10(this, pTable, hash, oldTable);
            }
            ++oldTable;
        } while (n);
    }
}
}   // namespace f4m_1424e7a50

// @f4 0x1424e7b10
namespace f4m_1424e7b10 {
struct ScatterEntry_1424e7b10 {
    uint8_t payload[0x10];
    ScatterEntry_1424e7b10* next;
};

struct ScatterTable_1424e7b10;
extern ScatterEntry_1424e7b10* FUN_1424e7850(ScatterTable_1424e7b10* table, ScatterEntry_1424e7b10* entries);
extern void FUN_141b10740(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable_1424e7b10 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424e7b10* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_1424e7b10* entries, uint32_t hash, const ScatterEntry_1424e7b10* entry);
};

bool ScatterTable_1424e7b10::InsertEntry(ScatterEntry_1424e7b10* entries, uint32_t hash, const ScatterEntry_1424e7b10* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424e7b10* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_1424e7b10), entry, sizeof(ScatterEntry_1424e7b10));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_1424e7b10* freeSlot = FUN_1424e7850(this, entries);
            uint32_t existingHash;
            FUN_141b10740(&existingHash, bucket, 0x1, 0);
            ScatterEntry_1424e7b10* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_1424e7b10), entry, sizeof(ScatterEntry_1424e7b10));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_1424e7b10), bucket, sizeof(ScatterEntry_1424e7b10));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_1424e7b10), entry, sizeof(ScatterEntry_1424e7b10));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1424e7b10

// @f4 0x1424e7c70
namespace f4m_1424e7c70 {
struct Object;

struct Object
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

void FUN_141b10740(void*, void*, int, int);
unsigned char FUN_1424e7080(void*, void*, int, void*, void*, void*);
void FUN_1424e7a50(void*);

void FUN_1424e7c70(Object* apArg1, void* apArg2, void* apArg3)
{
    int tmp;
    char tmp2;
    FUN_141b10740(&tmp, apArg2, 0 + 1, 0);
    int value = tmp;
    if ((FUN_1424e7080(apArg1, apArg1->m618, tmp, apArg2, apArg3, &tmp2)) == 0)
    {
        do
        {
            FUN_1424e7a50(apArg1);
        } while ((FUN_1424e7080(apArg1, apArg1->m618, value, apArg2, apArg3, &tmp2)) == 0);
    }
}
}   // namespace f4m_1424e7c70

// @f4 0x1424e7d30
namespace f4m_1424e7d30 {
extern const void* DAT_14302ec18;

class MovementArbiter {
public:
    uint8_t data[0x18];
};

class IMovementHandlerAgent;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;

template <class T, class U>
class IMovementAgentDataTracker;

extern void FUN_14253a2b0(void* arbiter);
extern void FUN_141b10fd0(void* allocator);
extern void FUN_141b10d00(void* arrayBase);
extern IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* FUN_1424e9450();
extern IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* FUN_1424e93a0();

class MovementHandlerArbiter : public MovementArbiter {
public:
    uint8_t State[0x2c];
    uint32_t MyID;
    uint8_t pAgentsA[0x18];
    void* pRegisterInterface;
    uint8_t spDebugGeometry[8];
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* pInDataTracker;
    IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* pOutDataTracker;

    MovementHandlerArbiter();
};

// src: PC_PDB_2019 0x1424e7d30
MovementHandlerArbiter::MovementHandlerArbiter()
{
    void* pAgents = pAgentsA;
    FUN_14253a2b0(this);
    const void* vtable = &DAT_14302ec18;
    MyID = 0;
    *reinterpret_cast<const void**>(this) = vtable;
    FUN_141b10fd0(pAgents);
    FUN_141b10d00(static_cast<char*>(pAgents) + 0x10);
    *reinterpret_cast<void**>(static_cast<char*>(pAgents) + 0x18) = nullptr;
    *reinterpret_cast<void**>(static_cast<char*>(pAgents) + 0x20) = nullptr;
    pInDataTracker = FUN_1424e9450();
    pOutDataTracker = FUN_1424e93a0();
}
}   // namespace f4m_1424e7d30

// @f4 0x1424e7da0
namespace f4m_1424e7da0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x8];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_14302ec18[];
void FUN_141b10fc0(void*);
void FUN_141b111f0(void*);
void FUN_141b11250(void*);
void FUN_14253a2f0(Object*);

void FUN_1424e7da0(Object* apArg1)
{
    apArg1->m0 = DAT_14302ec18;
    if (apArg1->m60 != 0)
    {
        apArg1->m60 = 0;
    }
    if (apArg1->m68 != 0)
    {
        Object2* value = apArg1->m68;
        long count0 = _InterlockedDecrement((long*)&apArg1->m68->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m48 != 0)
    {
        FUN_141b111f0(&apArg1->m48);
        apArg1->m58 = 0;
    }
    FUN_141b10fc0(&apArg1->m58);
    FUN_141b11250(&apArg1->m48);
    FUN_14253a2f0(apArg1);
}
}   // namespace f4m_1424e7da0

// @f4 0x1424e7e20
namespace f4m_1424e7e20 {
extern char DAT_146594628;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1424e7e20() const;
};

const void* BGSProcedureRangeExecState::FUN_1424e7e20() const
{
    return &DAT_146594628;
}
}   // namespace f4m_1424e7e20

// @f4 0x1424e7e30
namespace f4m_1424e7e30 {
extern int DAT_146594640;
extern unsigned char DAT_146594638[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c022e0();

void* FUN_1424e7e30()
{
    if ((DAT_146594640 & 1) == 0)
    {
        DAT_146594640 = DAT_146594640 | 1;
        FUN_141b41d40(DAT_146594638, "Handler Arbiter");
        FUN_142936bcc(FUN_142c022e0);
    }
    return DAT_146594638;
}
}   // namespace f4m_1424e7e30

// @f4 0x1424e7e90
namespace f4m_1424e7e90 {
extern int DAT_146594640;
extern unsigned char DAT_146594638[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c022e0();

void* FUN_1424e7e90()
{
    if ((DAT_146594640 & 1) == 0)
    {
        DAT_146594640 = DAT_146594640 | 1;
        FUN_141b41d40(DAT_146594638, "Handler Arbiter");
        FUN_142936bcc(FUN_142c022e0);
    }
    return DAT_146594638;
}
}   // namespace f4m_1424e7e90

// @f4 0x1424e7ef0
namespace f4m_1424e7ef0 {
class MovementHandlerArbiter;

bool FUN_1424e7ef0(const MovementHandlerArbiter*)
{
    return false;
}
}   // namespace f4m_1424e7ef0

// @f4 0x1424e7f00
namespace f4m_1424e7f00 {
// Always false (a trivial override).
bool FUN_1424e7f00()
{
    return false;
}
}   // namespace f4m_1424e7f00

// @f4 0x1424e7f10
namespace f4m_1424e7f10 {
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
    uint64_t unk58;
    void* unk60;
};

void FUN_1424e7f10(UnkObject* self, void* value) {
    self->unk60 = value;
}
}   // namespace f4m_1424e7f10

// @f4 0x1424e7f20
namespace f4m_1424e7f20 {
struct Obj {
    char m_pad_0x0[0x60];
    void* m_value;
};

void FUN_1424e7f20(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace f4m_1424e7f20

// @f4 0x1424e7f40
namespace f4m_1424e7f40 {
class MovementHandlerArbiter;

struct Source_1424e7f40 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementHandlerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x44.
void FUN_1424e7f40(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x44) = (*reinterpret_cast<Source_1424e7f40**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424e7f40

// @f4 0x1424e7f70
namespace f4m_1424e7f70 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct BSScrapArrayAllocator {
    void Deallocate() throw();
    void* heap;
    BSFixedString* data;
    uint32_t capacity;
};

struct NameArray_1424e7f70 : BSScrapArrayAllocator {
    BSTArrayBase base;
};

void FUN_141b10d00(BSTArrayBase*) throw();
void FUN_141b10fc0(BSTArrayBase*) throw();
void FUN_1424e98b0(NameArray_1424e7f70* array, uint32_t count) throw();

struct MovementHandler_1424e7f70;
bool FUN_1424e8540(MovementHandler_1424e7f70* handler, const BSFixedString* name) throw();

class NameSource_1424e7f70 {
public:
    virtual void Read(BSFixedString* name) = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
    virtual void Unk3() = 0;
    virtual void GetCount(uint32_t* count) = 0;
};

template <class T>
inline void Swap_1424e7f70(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T>
struct PtrArray_1424e7f70 : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](uint32_t i) { T* d = (T*)data; return d[i]; }
};

class MovementHandlerArbiter {
public:
    void FUN_1424e7f70(NameSource_1424e7f70* source);

    unsigned char pad00[0x48];
    PtrArray_1424e7f70<MovementHandler_1424e7f70*> handlers;   // 0x48
};


void MovementHandlerArbiter::FUN_1424e7f70(NameSource_1424e7f70* source)
{
    NameArray_1424e7f70 names;
    names.heap = 0;
    names.data = 0;
    names.capacity = 0;
    FUN_141b10d00(&names.base);

    uint32_t count;
    source->GetCount(&count);
    FUN_1424e98b0(&names, count);
    for (uint32_t i = 0; i < count; ++i)
        source->Read(&names.data[i]);

    for (uint32_t i = 0; i < names.base.size; ++i) {
        uint32_t found = 0xffffffff;
        uint32_t n = handlers.size;
        BSFixedString* data = names.data;
        for (uint32_t j = i; j < n && found == 0xffffffff; ++j) {
            if (FUN_1424e8540(handlers[j], &data[i]))
                found = j;
        }
        if (found != 0xffffffff)
            Swap_1424e7f70(handlers[found], handlers[i]);
    }

    if (names.data) {
        uint32_t size = names.base.size;
        if (size) {
            BSFixedString* e = names.data;
            uint64_t n = size;
            do {
                e->~BSFixedString();
                ++e;
            } while (--n);
        }
        names.Deallocate();
        names.base.size = 0;
    }
    FUN_141b10fc0(&names.base);
}
}   // namespace f4m_1424e7f70
