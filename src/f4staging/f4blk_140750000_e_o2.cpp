// src/f4staging/f4blk_140750000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14075e030
namespace f4m_14075e030 {
// Forward declarations
struct TESForm; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155

extern unsigned __int64 DAT_1458cd038;
extern unsigned __int64 DAT_1458d0af8;

// Callee declarations
extern TESForm* __fastcall FUN_14076c940(unsigned __int64, unsigned int);
extern void __fastcall FUN_140757260(unsigned __int64, TESObjectREFR*);
extern void __fastcall FUN_1407571c0(unsigned __int64, TESObjectREFR*);

__int64 __fastcall FUN_14075e030(
    unsigned int auiFormID,
    const void *__formal)
{
    TESForm* pForm = FUN_14076c940(DAT_1458cd038, auiFormID);
    TESObjectREFR* pRef = (TESObjectREFR*)pForm;
    if (pForm != nullptr && ((void*(*)(TESForm*))(((__int64*)*(void**)pForm)[0x460 / 8]))(pForm) == nullptr)
    {
        FUN_140757260(DAT_1458d0af8, pRef);
        FUN_1407571c0(DAT_1458d0af8, pRef);
    }
    return 1;
}
}   // namespace f4m_14075e030

// @f4 0x14075e4e0
namespace f4m_14075e4e0 {
// Same code as 0x142302720 (matched). Original name unknown.
int FUN_14075e4e0(void* self) { return 1; }
}   // namespace f4m_14075e4e0

// @f4 0x14075e500
namespace f4m_14075e500 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14075e500(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14075e500

// @f4 0x14075e580
namespace f4m_14075e580 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14075e580(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14075e580

// @f4 0x14075e600
namespace f4m_14075e600 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14075e600(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14075e600

// @f4 0x14075e6d0
namespace f4m_14075e6d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14075e6d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14075e6d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14075e6d0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry14075e6d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14075e6d0(void* context, Entry14075e6d0** item)
{
    EntryManager14075e6d0* manager = DAT_1438ccfd0;
    Entry14075e6d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14075e6d0

// @f4 0x14075e720
namespace f4m_14075e720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14075e720(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14075e720

// @f4 0x14075e7a0
namespace f4m_14075e7a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14075e7a0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14075e7a0

// @f4 0x14075e7c0
namespace f4m_14075e7c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14075e7c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14075e7c0

// @f4 0x14075e7f0
namespace f4m_14075e7f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14075e7f0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14075e7f0

// @f4 0x14075e840
namespace f4m_14075e840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14075e840(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14075e840

// @f4 0x14075e8c0
namespace f4m_14075e8c0 {
extern "C" {
    void FUN_14075fca0(void* param_rcx, uint8_t param_edx, void* param_r8);
}

int32_t FUN_14075e8c0(void* param_rcx, void* param_rdx)
{
    void* param_rcx_vtable = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    void* param_rcx_r9 = param_rdx;
    uint8_t param_edx = *(uint8_t*)param_rcx_vtable;

    FUN_14075fca0(param_rcx_r9, param_edx, param_r8);

    return 1;
}
}   // namespace f4m_14075e8c0

// @f4 0x14075e910
namespace f4m_14075e910 {
extern "C" {
    void FUN_14075fae0(void* param_rcx, uint8_t param_edx, void* param_r8);
}

int32_t FUN_14075e910(void* param_rcx, void* param_rdx)
{
    void* param_rcx_vtable = *(void**)param_rcx;
    void* param_r8 = *(void**)((uint8_t*)param_rcx + 8);
    void* param_rcx_r9 = param_rdx;
    uint8_t param_edx = *(uint8_t*)param_rcx_vtable;

    FUN_14075fae0(param_rcx_r9, param_edx, param_r8);

    return 1;
}
}   // namespace f4m_14075e910

// @f4 0x14075e9c0
namespace f4m_14075e9c0 {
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

class BSNavmeshObstacleData;

// A BSTArray of NiPointer<BSNavmeshObstacleData>: data, capacity, then the array base holding the size.
class BSNavmeshObstacleDataNiPtrArray
{
public:
	struct Allocator
	{
		NiPointer<BSNavmeshObstacleData>* m_data;    // 00
		unsigned int m_capacity;    // 08
	};

	Allocator m_allocator;          // 00 (the heap allocator: data and capacity, padded to 16 bytes)
	unsigned int m_size;        // 10

	unsigned int Find(const NiPointer<BSNavmeshObstacleData>& a_object) const
	{
		unsigned int result = 0xFFFFFFFF;
		for (unsigned int i = 0; i < m_size && result == 0xFFFFFFFF; ++i) {
			if (m_allocator.m_data[i].m_object == a_object.m_object) {
				result = i;
			}
		}
		return result;
	}

	unsigned int Add(const NiPointer<BSNavmeshObstacleData>& a_object);
	unsigned int FUN_14075e9c0(const NiPointer<BSNavmeshObstacleData>& a_object);
};

// Adds the pointer unless the array already holds it; returns its index either way.
unsigned int BSNavmeshObstacleDataNiPtrArray::FUN_14075e9c0(const NiPointer<BSNavmeshObstacleData>& a_object)
{
	unsigned int index = Find(a_object);
	if (index == 0xFFFFFFFF) {
		index = Add(a_object);
	}
	return index;
}
}   // namespace f4m_14075e9c0

// @f4 0x14075ea20
namespace f4m_14075ea20 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14075ea20: hash a 64-bit value with the supplied seed.
uint32_t FUN_14075ea20(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14075ea20

// @f4 0x14075ea40
namespace f4m_14075ea40 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14075ea40(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14075ea40

// @f4 0x14075ea80
namespace f4m_14075ea80 {
extern "C" int FUN_14075e0a0(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array_14075ea80 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter_14075ea80 {
    uint64_t* ptr;
    UInt64EndIter_14075ea80(const UInt64Array_14075ea80* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter_14075ea80() {}
};

// Iterates array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array_14075ea80::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter_14075ea80(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_14075e0a0(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_14075ea80

// @f4 0x14075ebf0
namespace f4m_14075ebf0 {
extern "C" int FUN_14075de00(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array_14075ebf0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter_14075ebf0 {
    uint64_t* ptr;
    UInt64EndIter_14075ebf0(const UInt64Array_14075ebf0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter_14075ebf0() {}
};

// Iterates 64-bit array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array_14075ebf0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter_14075ebf0(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_14075de00(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_14075ebf0

// @f4 0x14075ed60
namespace f4m_14075ed60 {
struct ScatterTableEntry14075ed60
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry14075ed60* next;
};

struct ScatterTable14075ed60
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14075ed60* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_14075ed60(ScatterTable14075ed60* table, ScatterTableEntry14075ed60* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14075ed60* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14075ed60* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14075ed60* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14075ed60

// @f4 0x14075ee30
namespace f4m_14075ee30 {
struct RefObj_14075ee30 {
    virtual ~RefObj_14075ee30();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_14075ee30 {
    RefObj_14075ee30* ptr;

    __forceinline ~NiPtr_14075ee30() {
        RefObj_14075ee30* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_14075ee30 {
    uint32_t key;
    NiPtr_14075ee30 value;
    ScatterEntry_14075ee30* next;

    __forceinline ~ScatterEntry_14075ee30() {
        next = 0;
    }
};

struct AlwaysMatch_14075ee30 {};

struct ScatterTable_14075ee30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_14075ee30* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_14075ee30* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_14075ee30* pred);
};

// src: PC_PDB_2019 0x14075ee30
bool ScatterTable_14075ee30::ConditionalRemoveAt(ScatterEntry_14075ee30* entries, uint32_t hash, const uint32_t* key, AlwaysMatch_14075ee30* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_14075ee30* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_14075ee30* prev = 0;
            do {
                if (cur->key == *key) {
                    ScatterEntry_14075ee30* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_14075ee30();
                    } else {
                        cur->~ScatterEntry_14075ee30();
                        memcpy_s(cur, sizeof(ScatterEntry_14075ee30), next, sizeof(ScatterEntry_14075ee30));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14075ee30

// @f4 0x14075ef50
namespace f4m_14075ef50 {
struct ScatterTableEntry14075ef50
{
    uint64_t key;
    ScatterTableEntry14075ef50* next;
};

struct ScatterTable14075ef50
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14075ef50* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove_14075ef50(ScatterTable14075ef50* table, ScatterTableEntry14075ef50* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14075ef50* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14075ef50* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14075ef50* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14075ef50
