// src/f4staging/f4blk_1416e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x1416ee010
namespace f4m_1416ee010 {
struct RefCounted
{
    virtual void DeleteThis(uint32_t freeMemory);
    volatile long refCount;
};

struct RefArray
{
    RefCounted** entries;
    uint32_t unknown08;
    uint32_t unknown0c;
    uint32_t count;

    void FUN_1416ee010(bool freeStorage);
};

void FUN_141b111f0(RefArray* array);

// Releases every reference held by the array, optionally freeing its storage, and empties it.
void RefArray::FUN_1416ee010(bool freeStorage)
{
    RefCounted** entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                RefCounted* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                {
                    object->DeleteThis(1);
                }
                ++entry;
                --remaining;
            } while (remaining);
        }
        if (freeStorage)
        {
            FUN_141b111f0(this);
        }
        count = 0;
    }
}
}   // namespace f4m_1416ee010

// @f4 0x1416ee0c0
namespace f4m_1416ee0c0 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_1416ee0c0(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_1416ee0c0

// @f4 0x1416ee110
namespace f4m_1416ee110 {
struct BSFixedString;
struct AnimationSpeedContourManager;
struct AnimationSpeedContour;

struct AnimationSpeedContourVTable {
    void* destructor;
    AnimationSpeedContour* (__fastcall *Create)(AnimationSpeedContour* contour);  // src: PDB 1.10.155
};

struct AnimationSpeedContour {
    AnimationSpeedContourVTable* vftable;
};

AnimationSpeedContourManager* FUN_1416ee690();  // BSTSingletonImplicit<...>::QInstance  // src: PDB 1.10.155
AnimationSpeedContour* FUN_1416ee4a0(AnimationSpeedContourManager* manager, const BSFixedString* identifier);  // BSTFactoryManager<...>::GetFactory  // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>::Create  // src: PDB 1.10.155
AnimationSpeedContour* FUN_1416ee110(const BSFixedString* arIdentifier)
{
    AnimationSpeedContour* contour = FUN_1416ee4a0(FUN_1416ee690(), arIdentifier);
    AnimationSpeedContour* result = contour;
    if (contour != nullptr)
        result = contour->vftable->Create(contour);
    return result;
}
}   // namespace f4m_1416ee110

// @f4 0x1416ee160
namespace f4m_1416ee160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1416ee160(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1416ee160

// @f4 0x1416ee1c0
namespace f4m_1416ee1c0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void FUN_1416ee1c0(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_1416ee1c0

// @f4 0x1416ee220
namespace f4m_1416ee220 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_1416ee220
{
    NiRefObject** data;  // 00
};

void FUN_1416ee220(RefObjectPtrArray_1416ee220* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_1416ee220

// @f4 0x1416ee280
namespace f4m_1416ee280 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_1416ecbf0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_1416ecbf0(this, entries, hash, key, value);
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
bool FUN_1416ee280(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_1416ee280

// @f4 0x1416ee2e0
namespace f4m_1416ee2e0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1416ee2e0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1416ee2e0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416ee2e0

// @f4 0x1416ee340
namespace f4m_1416ee340 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1416ee340(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1416ee340(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1416ee340

// @f4 0x1416ee3a0
namespace f4m_1416ee3a0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416ee3a0 { uint64_t key; void* value; Entry_1416ee3a0* next; };

struct Table_1416ee3a0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416ee3a0* sentinel;
    uint8_t pad18[0x300];
    Entry_1416ee3a0* entries;

    __forceinline Entry_1416ee3a0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1416ee3a0* result = 0;
        if (entries) {
            Entry_1416ee3a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_1416ee3a0(Table_1416ee3a0* table, const uint64_t& key, void*& value)
{
    Entry_1416ee3a0* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1416ee3a0

// @f4 0x1416ee440
namespace f4m_1416ee440 {
// Real name: BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
// BSTSmartPointer<AnimationSpeedContour>, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct AnimationSpeedContour;

struct SmartPtr {
	void* object;
};

struct ScatterTableBase {
	char pad[0x20];
	void* pTable;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void FUN_141b10830(uint32_t* out, uint64_t data, uint32_t seed);

// BSTScatterTableKernel<...>::GetAt<BSTSmartPointer<AnimationSpeedContour> >  // src: PDB 1.10.155
bool FUN_1416ecbf0(ScatterTableBase* table, void* pTable, uint32_t hash,
	const BSFixedString* key, SmartPtr* value);

bool FUN_1416ee440(ScatterTableBase* self, const BSFixedString* aKey, SmartPtr* aValue) {
	uint32_t hash;
	FUN_141b10830(&hash, (uint64_t)aKey->pData, 0);
	return FUN_1416ecbf0(self, self->pTable, hash, aKey, aValue);
}
}   // namespace f4m_1416ee440

// @f4 0x1416ee4a0
namespace f4m_1416ee4a0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1416ee4a0 { uint64_t key; void* value; Entry_1416ee4a0* next; };

struct Table_1416ee4a0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1416ee4a0* sentinel;
    uint8_t pad18[0x300];
    Entry_1416ee4a0* entries;

    __forceinline Entry_1416ee4a0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1416ee4a0* result = 0;
        if (entries) {
            Entry_1416ee4a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1416ee4a0 {
    uint8_t pad0[0x8];
    Table_1416ee4a0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1416ee4a0(Owner_1416ee4a0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1416ee4a0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1416ee4a0

// @f4 0x1416ee530
namespace f4m_1416ee530 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1416ee530

// @f4 0x1416ee610
namespace f4m_1416ee610 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1416ee610 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1416ee610(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1416ee610::FUN_1416ee610(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1416ee610

// @f4 0x1416ee670
namespace f4m_1416ee670 {
// Does nothing (an empty override or callback).
void FUN_1416ee670()
{
}
}   // namespace f4m_1416ee670

// @f4 0x1416ee680
namespace f4m_1416ee680 {
// Does nothing (an empty override or callback).
void FUN_1416ee680()
{
}
}   // namespace f4m_1416ee680

// @f4 0x1416ee690
namespace f4m_1416ee690 {
// src: PC_PDB_2019 0x1416ee690
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<AnimationSpeedContour>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class AnimationSpeedContour;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14382ccd4;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14382ccd4), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145b03200;
extern uint32_t DAT_145b03538;
extern FactoryInstance DAT_145b03210;
void FUN_142bfc7c0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145b03200;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145b03200, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145b03200;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145b03538 & 1))
    {
        DAT_145b03538 |= 1;
        new (&DAT_145b03210) FactoryInstance;
        atexit(FUN_142bfc7c0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145b03200 = 2;
    }
    return DAT_145b03210;
}
}   // namespace f4m_1416ee690

// @f4 0x1416ee810
namespace f4m_1416ee810 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_1416ee970(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1416ee810(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_1416ee970(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1416ee810

// @f4 0x1416ee920
namespace f4m_1416ee920 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1416ee920(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1416ee920(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1416ee920

// @f4 0x1416ee970
namespace f4m_1416ee970 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1416ee530(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1416ee970(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1416ee530(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416ee970

// @f4 0x1416eeac0
namespace f4m_1416eeac0 {
struct HashMap_1416eeac0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1416ed230(HashMap_1416eeac0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1416ee810(HashMap_1416eeac0* map);

void FUN_1416eeac0(HashMap_1416eeac0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416ed230(map, map->entries, keyHash, key, value, &result))
        FUN_1416ee810(map);
}
}   // namespace f4m_1416eeac0

// @f4 0x1416eef60
namespace f4m_1416eef60 {
void FUN_1416eb510(void* contour) throw();     // AnimationSpeedContour constructor
void FUN_141b41ca0(void* string) throw();      // BSFixedString default constructor

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

// src: RTTI
class BSFixedString {
public:
    BSFixedString() { FUN_141b41ca0(this); }
    const char* data;
};

// src: RTTI (base of IndividualClipAnimationSpeedContour; its constructor is not bound yet)
class __declspec(novtable) AnimationSpeedContour {
public:
    AnimationSpeedContour() { FUN_1416eb510(this); }
    virtual ~AnimationSpeedContour();

    // set up by the out-of-line constructor
    uint32_t refCount;                 // 08
    BSTArrayHeapAllocator firstItems;  // 10
    BSTArrayBase firstCount;           // 20
    BSTArrayHeapAllocator secondItems; // 28
    BSTArrayBase secondCount;          // 38
    const char* name;                  // 40 (BSFixedString)
    const char* typeName;              // 48 (BSFixedString)
    uint32_t index;                    // 50
    uint32_t flags;                    // 54
};

// src: RTTI
class IndividualClipAnimationSpeedContour : public AnimationSpeedContour {
public:
    IndividualClipAnimationSpeedContour();
    virtual ~IndividualClipAnimationSpeedContour();

    float speedMin;
    float speedMax;
    float speedScale;
    BSFixedString clipName;
    uint32_t clipIndex;
};

// src: RTTI (class name and vtable)
IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour()
    : speedMin(DAT_145c08da0), speedMax(DAT_145c08da4), speedScale(DAT_145c08da8), clipIndex(0)
{
}
}   // namespace f4m_1416eef60

// @f4 0x1416eefc0
namespace f4m_1416eefc0 {
uint64_t FUN_141b41e60(uint64_t);
uint64_t FUN_1416eb590(uint64_t);

extern unsigned char DAT_142dc1490[];

uint64_t FUN_1416eefc0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x68) - 0x68) = reinterpret_cast<uintptr_t>(DAT_142dc1490);
    FUN_141b41e60((arg1 + 0x68));
    return FUN_1416eb590(arg1);
}
}   // namespace f4m_1416eefc0
