// src/f4staging/f4blk_141d70000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141d7c210
namespace f4m_141d7c210 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141d7c210
{
    unsigned __int64 key;
    Entry_FUN_141d7c210* next;
};

struct Table_FUN_141d7c210
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141d7c210* entries;
};

void FUN_141d7c380(Table_FUN_141d7c210* table, Entry_FUN_141d7c210* entries, unsigned int hash, Entry_FUN_141d7c210* source);

void FUN_141d7c210(Table_FUN_141d7c210* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141d7c210* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141d7c210* entries = (Entry_FUN_141d7c210*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141d7c210), 0, false);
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
        Entry_FUN_141d7c210* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_141d7c380(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141d7c210

// @f4 0x141d7c320
namespace f4m_141d7c320 {
void FUN_141d7c320(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_141d7c320

// @f4 0x141d7c380
namespace f4m_141d7c380 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141d7c380(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141d7c380

// @f4 0x141d7c520
namespace f4m_141d7c520 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry_141d7c520
{
	unsigned __int64 m_key;           // 00
	ScatterEntry_141d7c520* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable_141d7c520
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_141d7c520* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_141d7c520* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int FUN_141d75080(ScatterEntry_141d7c520* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void FUN_141d7c210();  // grows the table

	bool FUN_141d7c520(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable_141d7c520::FUN_141d7c520(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = FUN_141d75080(m_entries, hash, a_key, a_value, &inserted)) == 0)
		FUN_141d7c210();
	return result == 1;
}
}   // namespace f4m_141d7c520

// @f4 0x141d7c620
namespace f4m_141d7c620 {
class Owner_141d78900 {
public:
    ~Owner_141d78900();
    uint8_t body[0xa8];
};

struct OwnerArray_FUN_141d7c620 {
    BSTArrayHeapAllocator allocator;    // +0x00 data, +0x08 capacity
    BSTArrayBase count;                 // +0x10
};

bool FUN_141b10ff0(OwnerArray_FUN_141d7c620* array, uint32_t newSize, uint32_t itemSize);
bool FUN_141b11070(OwnerArray_FUN_141d7c620* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize);
void FUN_141d7aff0(OwnerArray_FUN_141d7c620* array, uint32_t first, uint32_t count);
void FUN_141d7b590(OwnerArray_FUN_141d7c620* array, uint32_t first, uint32_t count);

bool FUN_141d7c620(OwnerArray_FUN_141d7c620* array, uint32_t newSize)
{
    bool ok = true;
    if (newSize == 0) {
        Owner_141d78900* e = static_cast<Owner_141d78900*>(array->allocator.data);
        if (e) {
            uint32_t count = array->count.size;
            if (count) {
                size_t n = count;
                do {
                    e->~Owner_141d78900();
                    ++e;
                    --n;
                } while (n);
            }
            array->count.size = 0;
        }
    } else {
        uint32_t size = array->count.size;
        if (newSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->allocator.capacity;
            if (newSize > capacity) {
                if (capacity == 0)
                    ok = FUN_141b10ff0(array, newSize, 0xa8);
                else
                    ok = FUN_141b11070(array, newSize, size, 0, 0, 0xa8);
                if (ok)
                    FUN_141d7aff0(array, array->count.size, newSize - array->count.size);
            } else if (newSize < size) {
                FUN_141d7b590(array, newSize, size - newSize);
            } else {
                FUN_141d7aff0(array, array->count.size, newSize - array->count.size);
            }
        }
    }
    if (ok)
        array->count.size = newSize;
    return ok;
}
}   // namespace f4m_141d7c620

// @f4 0x141d7c710
namespace f4m_141d7c710 {
struct Array {
    void* data; unsigned int capacity; char pad[4]; unsigned int size;
    bool FUN_141b10ff0(unsigned int count, unsigned int itemSize);
    bool FUN_141b11070(unsigned int count, unsigned int oldSize, unsigned int a, unsigned int b, unsigned int itemSize);
    void FUN_141d7b0d0(unsigned int start, unsigned int count);
    void FUN_141d7b5e0(unsigned int start, unsigned int count);
    bool FUN_141d7c710(unsigned int newSize);
};
bool Array::FUN_141d7c710(unsigned int newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (data) {
            FUN_141d7b5e0(newSize, size);
            size = newSize;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) ok = FUN_141b10ff0(newSize, 0x18);
        else ok = FUN_141b11070(newSize, size, 0, 0, 0x18);
        if (!ok) goto done;
        FUN_141d7b0d0(size, newSize - size);
    } else if (newSize < size) {
        FUN_141d7b5e0(newSize, size - newSize);
    } else {
        FUN_141d7b0d0(size, newSize - size);
    }
    size = newSize;
done:
    return ok;
}
}   // namespace f4m_141d7c710

// @f4 0x141d7c7d0
namespace f4m_141d7c7d0 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_141d7b690(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc_141d7c7d0 : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b10ff0(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11070(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkRefObj_141d7c7d0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem_141d7c7d0 {
    hkRefObj_141d7c7d0* ptr;
    Elem_141d7c7d0() : ptr(0) {}
    ~Elem_141d7c7d0() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize_141d7c7d0 : public HeapAlloc_141d7c7d0, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem_141d7c7d0* p = static_cast<Elem_141d7c7d0*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141d7c7d0();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141d7c7d0
bool BSTArraySetSize_141d7c7d0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem_141d7c7d0* p = static_cast<Elem_141d7c7d0*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_141d7c7d0();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_141d7c7d0));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_141d7c7d0));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_141d7b690(this, newSize, size - newSize);
    } else {
        ConstructDefaultItemsInline(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141d7c7d0

// @f4 0x141d7c960
namespace f4m_141d7c960 {
struct SemaphoreData
{
    uint8_t unknown000[0x24];
    uint32_t count;
    uint32_t releaseCount;
};

extern HANDLE DAT_146542cb0;

void FUN_141d7c960(SemaphoreData* object, uint32_t value)
{
    object->count = value;
    if (value == 0)
        return;
    while (WaitForSingleObject(DAT_146542cb0, 0) != 0x102)
        ;
    ReleaseSemaphore(DAT_146542cb0, object->releaseCount, NULL);
}
}   // namespace f4m_141d7c960

// @f4 0x141d7c9c0
namespace f4m_141d7c9c0 {
// src: PC_PDB_2019 0x141d7c9c0
namespace hkBlockStreamBase { struct Block { char data[0x1000]; }; }

namespace BSTLocklessQueue {

template <class T, unsigned int N, unsigned int F> class PtrMultiProdCons
{
public:
    T* m_apData[N];                    // +0x0000
    char pad8000[0x80];
    volatile long m_uiHead;            // +0x8000 + 0x80
    char pad04[0x7c];
    volatile long m_uiCommit;          // +0x8100
    char pad84[0x7c];
    volatile long m_uiTail;            // +0x8180
    char pad184[0x7c];
    bool TryAdd(T* apElement);
};

template <>
bool PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::TryAdd(hkBlockStreamBase::Block* apElement)
{
    unsigned int uiTail = m_uiTail;
    unsigned int uiNext = uiTail + 1;
    while (((m_uiHead ^ uiNext) & 0xfff) != 0)
    {
        if ((unsigned int)_InterlockedCompareExchange(&m_uiTail, uiNext, uiTail) == uiTail)
        {
            m_apData[uiTail & 0xfff] = apElement;
            unsigned int uiCommit = m_uiCommit;
            while (m_apData[uiCommit & 0xfff])
            {
                if (m_uiCommit == m_uiTail)
                    break;
                if ((unsigned int)_InterlockedCompareExchange(&m_uiCommit, uiCommit + 1, uiCommit) != uiCommit)
                    break;
                uiCommit = m_uiCommit;
            }
            return true;
        }
        uiTail = m_uiTail;
        uiNext = uiTail + 1;
    }
    return false;
}

}
}   // namespace f4m_141d7c9c0

// @f4 0x141d7ca70
namespace f4m_141d7ca70 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct Thread_141d7ca70 {
    char unk00[0x38];
    void* handle;  // 38
};

// src: Windows import (WaitForSingleObjectEx); waits forever on the handle, not alertable. Name unknown.
unsigned long FUN_141d7ca70(const Thread_141d7ca70* thread)
{
    return WaitForSingleObjectEx(thread->handle, 0xffffffff, 0);
}
}   // namespace f4m_141d7ca70

// @f4 0x141d7ca90
namespace f4m_141d7ca90 {
struct Element { unsigned int values[12]; };
struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141d7ca90(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::FUN_141d7ca90(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141d7ca90

// @f4 0x141d7cae0
namespace f4m_141d7cae0 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141d7cae0(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141d7cae0(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141d7cae0

// @f4 0x141d7cb40
namespace f4m_141d7cb40 {
struct Arg_141d7cb40 { uint8_t v; };

struct SignalSlot_141d7cb40 {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot_141d7cb40() {}
    virtual void pad1() = 0;
    virtual void Call(Arg_141d7cb40 arg) = 0;
};

struct Signal_141d7cb40 {
    uintptr_t slots;

    void Fire(Arg_141d7cb40 arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x141d7cb40
void Signal_141d7cb40::Fire(Arg_141d7cb40 arg) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot_141d7cb40* cur = reinterpret_cast<SignalSlot_141d7cb40*>(slots & ~3ull);
    while (cur) {
        SignalSlot_141d7cb40* next = reinterpret_cast<SignalSlot_141d7cb40*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(arg);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace f4m_141d7cb40

// @f4 0x141d7cc00
namespace f4m_141d7cc00 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141d7cc00(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141d7cc00
