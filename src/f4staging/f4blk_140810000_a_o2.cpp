// src/f4staging/f4blk_140810000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14081a0a0
namespace f4m_14081a0a0 {
struct Entry_14081a0a0
{
    char value[0x10];
    Entry_14081a0a0* next;          // 0x10: null = slot free
};

// BSTScatterTable bookkeeping.
struct ScatterTable_14081a0a0
{
    Entry_14081a0a0* FUN_14081a0a0(Entry_14081a0a0* entries);

    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t freeCount;             // 0x08
    uint32_t freeIndex;             // 0x0C
};

// Finds a free slot, walking down from the last free index; null when none are free.
Entry_14081a0a0* ScatterTable_14081a0a0::FUN_14081a0a0(Entry_14081a0a0* entries)
{
    Entry_14081a0a0* result = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry_14081a0a0* entry = &entries[freeIndex];
            if (!entry->next)
                result = entry;
        } while (!result);
        --freeCount;
    }
    return result;
}
}   // namespace f4m_14081a0a0

// @f4 0x14081a100
namespace f4m_14081a100 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_14081a100(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_14081a100(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_14081a100

// @f4 0x14081a160
namespace f4m_14081a160 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_14081a160(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_14081a160(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_14081a160

// @f4 0x14081a2c0
namespace f4m_14081a2c0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14081a2c0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14081a2c0

// @f4 0x14081a3d0
namespace f4m_14081a3d0 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void FUN_14081a3d0(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace f4m_14081a3d0

// @f4 0x14081a410
namespace f4m_14081a410 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::reserve, one instance of the template). Makes
// room for count items of 0x150 bytes through a temporary allocator functor.
void FUN_14081a410(AlignedHeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(&array->allocator), count, 0x150);
}
}   // namespace f4m_14081a410

// @f4 0x14081a4c0
namespace f4m_14081a4c0 {
// SynchronizedAnimationSingleton: the singleton object (destroyed through its virtual destructor).
class SynchronizedAnimationSingleton {
public:
    virtual ~SynchronizedAnimationSingleton();
};

extern SynchronizedAnimationSingleton* g_145a588f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer>
struct SynchronizedAnimationSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSingleton::KillSDM()
{
    if (g_145a588f0) {
        g_145a588f0->~SynchronizedAnimationSingleton();
        g_145a588f0 = nullptr;
    }
}
}   // namespace f4m_14081a4c0

// @f4 0x14081a4f0
namespace f4m_14081a4f0 {
// SynchronizedAnimationSingleton: the singleton object (destroyed through its virtual destructor).
class SynchronizedAnimationSingleton {
public:
    virtual ~SynchronizedAnimationSingleton();
};

extern SynchronizedAnimationSingleton* g_145a588f0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer<SynchronizedAnimationSingleton>>>
struct SynchronizedAnimationSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSDMBase::KillSDM()
{
    if (g_145a588f0) {
        g_145a588f0->~SynchronizedAnimationSingleton();
        g_145a588f0 = nullptr;
    }
}
}   // namespace f4m_14081a4f0

// @f4 0x14081a530
namespace f4m_14081a530 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_14081a530(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_14081a530

// @f4 0x14081a560
namespace f4m_14081a560 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_14081a560(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_14081a560

// @f4 0x14081a590
namespace f4m_14081a590 {
// Does nothing (an empty override or callback).
void FUN_14081a590()
{
}
}   // namespace f4m_14081a590

// @f4 0x14081a5a0
namespace f4m_14081a5a0 {
// Does nothing (an empty override or callback).
void FUN_14081a5a0()
{
}
}   // namespace f4m_14081a5a0

// @f4 0x14081a5b0
namespace f4m_14081a5b0 {
// Does nothing (an empty override or callback).
void FUN_14081a5b0()
{
}
}   // namespace f4m_14081a5b0

// @f4 0x14081a5c0
namespace f4m_14081a5c0 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a5c0(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5c0

// @f4 0x14081a5d0
namespace f4m_14081a5d0 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a5d0(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5d0

// @f4 0x14081a5e0
namespace f4m_14081a5e0 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a5e0(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5e0

// @f4 0x14081a5f0
namespace f4m_14081a5f0 {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a5f0(MemberOwner2a00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a5f0

// @f4 0x14081a600
namespace f4m_14081a600 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a600(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a600

// @f4 0x14081a610
namespace f4m_14081a610 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a610(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a610

// @f4 0x14081a620
namespace f4m_14081a620 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a620(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a620

// @f4 0x14081a630
namespace f4m_14081a630 {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a630(MemberOwner2a00* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a630

// @f4 0x14081a640
namespace f4m_14081a640 {
// src: reasoned name. An owner with an embedded member at +0x28.
struct MemberOwner28 {
    char unk00[0x28];
    char member[1];  // 28
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_14081a640(MemberOwner28* owner)
{
    return owner->member;
}
}   // namespace f4m_14081a640

// @f4 0x14081a650
namespace f4m_14081a650 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14081a6d0(void*);

void FUN_14081a650(Object* apArg1)
{
    FUN_14081a6d0(&apArg1->m8);
}
}   // namespace f4m_14081a650

// @f4 0x14081a660
namespace f4m_14081a660 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14081a660
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14081a660(HashTableHeader_14081a660* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14081a660

// @f4 0x14081a6d0
namespace f4m_14081a6d0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_14081a6d0
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_14081a6d0* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_14081a6d0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14081a6d0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14081a6d0* m_entries;     // 20

	bool FUN_14081a6d0(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_14081a6d0::FUN_14081a6d0(const unsigned __int64& a_key) const
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	ScatterEntry_14081a6d0* found = 0;
	if (m_entries)
	{
		ScatterEntry_14081a6d0* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_14081a6d0

// @f4 0x14081a910
namespace f4m_14081a910 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_14081a910(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_14081a910

// @f4 0x14081aac0
namespace f4m_14081aac0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14081aac0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_14081aac0* next;
};

struct Table_FUN_14081aac0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14081aac0* entries;
};

void FUN_14081b620(Table_FUN_14081aac0* table, Entry_FUN_14081aac0* entries, unsigned int hash, Entry_FUN_14081aac0* source);

void FUN_14081aac0(Table_FUN_14081aac0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14081aac0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14081aac0* entries = (Entry_FUN_14081aac0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14081aac0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14081aac0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14081b620(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14081aac0

// @f4 0x14081abd0
namespace f4m_14081abd0 {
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
extern "C" void FUN_14081b770(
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
    void FUN_14081abd0();
};

void BSTScatterTable::FUN_14081abd0() {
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
                FUN_14081b770(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14081abd0

// @f4 0x14081ace0
namespace f4m_14081ace0 {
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
extern "C" void FUN_14081b8c0(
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
    void FUN_14081ace0();
};

void BSTScatterTable::FUN_14081ace0() {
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
                FUN_14081b8c0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14081ace0

// @f4 0x14081ae10
namespace f4m_14081ae10 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void FUN_14081ae10(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_14081ae10

// @f4 0x14081af00
namespace f4m_14081af00 {
class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14081af00
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace f4m_14081af00

// @f4 0x14081af70
namespace f4m_14081af70 {
void FUN_14081af70(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14081af70

// @f4 0x14081afd0
namespace f4m_14081afd0 {
// One entry of the synchronized-animation array: an intrusive smart pointer.  // src: PDB 1.10.155
struct SyncAnimationRef
{
    void* pPtr;
};

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// The array keeps the allocator block then the element count.  // src: PDB 1.10.155
struct SyncAnimArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// Removes a run of elements beginning at the given index.  // src: PDB 1.10.155
void FUN_14081b040(void* self, uint32_t index, uint32_t count);

// Remove the element at aWhere and return an iterator for the next element.  // src: PC_PDB_2019 0x14081afd0
BSTArrayIterator<SyncAnimationRef>* FUN_14081afd0(SyncAnimArray* arr,
                                                  BSTArrayIterator<SyncAnimationRef>* result,
                                                  const BSTArrayIterator<SyncAnimationRef>& where)
{
    SyncAnimationRef* items = (SyncAnimationRef*)arr->data;
    ArrayIndex index = ((__int64)where.pCurrent - (__int64)items) >> 3;

    FUN_14081b040(arr, (uint32_t)index, 1);

    if (arr->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (SyncAnimationRef*)arr->data + (uint32_t)index;
    return result;
}
}   // namespace f4m_14081afd0
