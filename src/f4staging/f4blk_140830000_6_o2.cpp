// src/f4staging/f4blk_140830000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140836030
namespace f4m_140836030 {
struct NiRefObj_140836030 {
    virtual ~NiRefObj_140836030();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140836030 {
    NiRefObj_140836030* ptr;

    __forceinline NiPtr_140836030& operator=(const NiPtr_140836030& other) {
        NiRefObj_140836030* old = ptr;
        NiRefObj_140836030* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_140836030(const NiPtr_140836030& other) : ptr(other.ptr) {
        NiRefObj_140836030* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140836030 {
    uint64_t key;
    NiPtr_140836030 value;
    ScatterEntry_140836030* next;

    ScatterEntry_140836030(const uint64_t& newKey, const NiPtr_140836030& newValue, ScatterEntry_140836030* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140836030;
extern ScatterEntry_140836030* FUN_140836d00(ScatterTable_140836030* table, ScatterEntry_140836030* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140836030 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140836030* sentinel;

    bool SetAt(ScatterEntry_140836030* entries, uint32_t hash, const uint64_t* key, const NiPtr_140836030* value);
};

// src: PC_PDB_2019 0x140836030
bool ScatterTable_140836030::SetAt(ScatterEntry_140836030* entries, uint32_t hash, const uint64_t* key, const NiPtr_140836030* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140836030* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140836030(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140836030* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140836030* freeEntry = FUN_140836d00(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140836030* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140836030(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140836030), entry, sizeof(ScatterEntry_140836030));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140836030(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140836030

// @f4 0x140836200
namespace f4m_140836200 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140836f00(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140836030(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140836200(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140836030(table, table->entries, keyHash, key, value, extra)) {
        FUN_140836f00(table);
    }
}
}   // namespace f4m_140836200

// @f4 0x140836290
namespace f4m_140836290 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140836290(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140836290

// @f4 0x140836580
namespace f4m_140836580 {
struct RefBase_140836580 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_140836580 { RefBase_140836580* obj; };

struct ScrapArr_140836580 {
    Elem_140836580* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141b11250();
    void FUN_140836580();
};

void FUN_141b10fc0(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_140836580::FUN_140836580() {
    Elem_140836580* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        FUN_141b111f0();
        size = 0;
    }
    FUN_141b10fc0(&size);
    FUN_141b11250();
}
}   // namespace f4m_140836580

// @f4 0x140836630
namespace f4m_140836630 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class RefCounted_140836630
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

struct Entry_140836630
{
    void* unk00;
    RefCounted_140836630* ref;   // 0x08
    void* handle;                // 0x10

    void FUN_140836e90(RefCounted_140836630** ref) throw();
};

struct Table_140836630
{
    uint32_t unk00;
    uint32_t count;              // 0x04
    uint32_t unk08;              // 0x08
    uint32_t unk0c;              // 0x0c
    char pad10[0x10];
    Entry_140836630* entries;    // 0x20

    void FUN_140836630() throw();
};

void Table_140836630::FUN_140836630() throw()
{
    Entry_140836630* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = count; remaining; )
        {
            --remaining;
            if (entry->handle)
            {
                entry->FUN_140836e90(&entry->ref);
                RefCounted_140836630* ref = entry->ref;
                entry->handle = 0;
                if (ref && AtomicDecrement(&ref->refCount) == 0)
                    ref->DeleteThis();
            }
            ++entry;
        }
        void* block = entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
        count = 0;
        unk08 = 0;
        entries = 0;
        unk0c = 0;
    }
    else
    {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace f4m_140836630

// @f4 0x1408367d0
namespace f4m_1408367d0 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_1408367d0(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_1408367d0

// @f4 0x140836810
namespace f4m_140836810 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* FUN_140836810(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace f4m_140836810

// @f4 0x1408368a0
namespace f4m_1408368a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1408368a0(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1408368a0

// @f4 0x140836910
namespace f4m_140836910 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* FUN_140836910(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140836910

// @f4 0x140836980
namespace f4m_140836980 {
extern char DAT_142c4cc38;
extern long DAT_145c08e70;
extern int DAT_1438cce00;
extern BSSpinLock DAT_1438cc980;
extern void FUN_141b0f450(BSSpinLock*, int*);
extern void FUN_141b0f2e0(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls140836980 {
public:
    void* vtbl;         // +0x00

    Cls140836980* FUN_140836980(int flags);
};

Cls140836980* Cls140836980::FUN_140836980(int flags)
{
    vtbl = &DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_140836980

// @f4 0x1408369f0
namespace f4m_1408369f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1408369f0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1408369f0

// @f4 0x140836a40
namespace f4m_140836a40 {
struct RefBase_140836a40 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_140836a40 {
    RefBase_140836a40* obj;
};
struct Elem16_140836a40 {
    RefBase_140836a40* obj;
    uint64_t unk08;
};

struct ScrapArr_140836a40 {
    Elem8_140836a40* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_140836a40(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_140836a40::FUN_140836a40(bool freeMem) {
    Elem8_140836a40* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_140836a40

// @f4 0x140836b20
namespace f4m_140836b20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140836b20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140836b20

// @f4 0x140836b80
namespace f4m_140836b80 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void FUN_140836b80(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_140836b80

// @f4 0x140836bd0
namespace f4m_140836bd0 {
struct HashTable;

void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool FUN_140835ec0(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        FUN_141b10830(hash, key, 0);
        return FUN_140835ec0(this, entries, hash, key, value);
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
bool FUN_140836bd0(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace f4m_140836bd0

// @f4 0x140836c30
namespace f4m_140836c30 {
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

    TableEntry* FUN_140836c30(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140836c30(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140836c30

// @f4 0x140836c90
namespace f4m_140836c90 {
// FUN_140836c90: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140836c90
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140835ec0(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_140836c90(void* const& a_key, void* a_value);
};

void Table_140836c90::FUN_140836c90(void* const& a_key, void* a_value)
{
	Table_140836c90* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_140835ec0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140836c90

// @f4 0x140836d00
namespace f4m_140836d00 {
// BSTScatterTableEntry<unsigned___int64, NiPointer<AttractionObjectLOSUtils::CacheEntry>>: one slot of the hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry {
    uint64_t key;
    void* value;
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<AttractionObjectLOSUtils::CacheEntry>: the counts of a hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel::GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries)
{
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entry = nullptr;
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
}   // namespace f4m_140836d00

// @f4 0x140836dd0
namespace f4m_140836dd0 {
// addr: 0x140836dd0
// src: PC_PDB_2019 0x140836dd0
// src: reasoned layouts from the disassembly

struct CacheEntry_140836dd0
{
	virtual ~CacheEntry_140836dd0();
	long refCount;
};
struct CachePtr_140836dd0
{
	CacheEntry_140836dd0* ptr;
	CachePtr_140836dd0(const CachePtr_140836dd0& a_rhs) : ptr(a_rhs.ptr)  // copies, then takes a reference
	{
		CacheEntry_140836dd0* p = a_rhs.ptr;
		if (p)
			_InterlockedIncrement(&p->refCount);
		ptr = p;
	}
};
class CacheArray_140836dd0 : public BSTArrayHeapAllocator
{
public:
	BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool FUN_140836dd0(CacheArray_140836dd0* array, uint32_t aiIndex, const CachePtr_140836dd0& aValue)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
	bool inserted = FUN_141b10e10(&array->base, allocator, array->data, array->capacity, aiIndex, 8);
	if (inserted)
	{
		new (static_cast<CachePtr_140836dd0*>(array->data) + aiIndex) CachePtr_140836dd0(aValue);
	}
	return inserted;
}
}   // namespace f4m_140836dd0

// @f4 0x140836e50
namespace f4m_140836e50 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140836e50(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140836e50(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140836e50

// @f4 0x140836e90
namespace f4m_140836e90 {
// Does nothing (an empty override or callback).
void FUN_140836e90()
{
}
}   // namespace f4m_140836e90

// @f4 0x140836ea0
namespace f4m_140836ea0 {
struct StaticObject;

extern StaticObject DAT_145a59110;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FUN_140836ea0()
{
    return &DAT_145a59110;
}
}   // namespace f4m_140836ea0

// @f4 0x140836eb0
namespace f4m_140836eb0 {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject_140836eb0;

UnkObject_140836eb0* FUN_140836eb0(UnkObject_140836eb0* self)
{
    return self;
}
}   // namespace f4m_140836eb0

// @f4 0x140836ec0
namespace f4m_140836ec0 {
// Returns the object it is given, unchanged.
void* FUN_140836ec0(void* object)
{
    return object;
}
}   // namespace f4m_140836ec0

// @f4 0x140836ed0
namespace f4m_140836ed0 {
struct StaticObject;

extern StaticObject DAT_14374d014;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FUN_140836ed0()
{
    return &DAT_14374d014;
}
}   // namespace f4m_140836ed0

// @f4 0x140836ee0
namespace f4m_140836ee0 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_140836ee0(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_140836ee0

// @f4 0x140836ef0
namespace f4m_140836ef0 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_140836ef0(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_140836ef0

// @f4 0x140836f00
namespace f4m_140836f00 {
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
extern "C" void FUN_140837130(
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
    void FUN_140836f00();
};

void BSTScatterTable::FUN_140836f00() {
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
                FUN_140837130(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140836f00
