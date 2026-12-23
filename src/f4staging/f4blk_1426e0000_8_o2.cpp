// src/f4staging/f4blk_1426e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x1426e80a0
namespace f4m_1426e80a0 {
struct RefObj_1426e80a0 {
    volatile long refCount;
};

struct SmallSharedArr_1426e80a0 {
    uint32_t size;
    RefObj_1426e80a0* data;

    __forceinline SmallSharedArr_1426e80a0(const SmallSharedArr_1426e80a0& o) {
        size = o.size;
        if (size == 1) {
            RefObj_1426e80a0** slot = &data;
            if (slot) {
                *slot = o.data;
                RefObj_1426e80a0* p = o.data;
                if (p) {
                    _InterlockedIncrement(&p->refCount);
                }
            }
        } else {
            data = o.data;
        }
    }
};

struct ScatterEntry_1426e80a0;
struct ScatterTable_1426e80a0;

extern "C" {
void FUN_1426ea320(ScatterEntry_1426e80a0* dst, ScatterEntry_1426e80a0* next, const uint64_t* key, const SmallSharedArr_1426e80a0* value);
void FUN_1426e9520(SmallSharedArr_1426e80a0* dst, const SmallSharedArr_1426e80a0* src);
}
extern ScatterEntry_1426e80a0* FUN_1426ea750(ScatterTable_1426e80a0* table, ScatterEntry_1426e80a0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterEntry_1426e80a0 {
    uint64_t key;
    SmallSharedArr_1426e80a0 value;
    ScatterEntry_1426e80a0* next;

    __forceinline ScatterEntry_1426e80a0(ScatterEntry_1426e80a0* nextEntry, const uint64_t& newKey, const SmallSharedArr_1426e80a0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1426e80a0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1426e80a0* sentinel;

    bool SetAt(ScatterEntry_1426e80a0* entries, uint32_t hash, const uint64_t* key, const SmallSharedArr_1426e80a0* value);
};

// src: PC_PDB_2019 0x1426e80a0
bool ScatterTable_1426e80a0::SetAt(ScatterEntry_1426e80a0* entries, uint32_t hash, const uint64_t* key, const SmallSharedArr_1426e80a0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1426e80a0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1426e80a0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1426e80a0* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1426e9520(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1426e80a0* freeEntry = FUN_1426ea750(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1426e80a0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1426ea320(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1426e80a0), entry, sizeof(ScatterEntry_1426e80a0));
                        home->next = freeEntry;
                        FUN_1426ea320(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1426e80a0

// @f4 0x1426e8260
namespace f4m_1426e8260 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1426eac30(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1426e7c30(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1426e8260(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1426e7c30(table, table->entries, keyHash, key, value, extra)) {
        FUN_1426eac30(table);
    }
}
}   // namespace f4m_1426e8260

// @f4 0x1426e82f0
namespace f4m_1426e82f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1426ead00(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1426e7db0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1426e82f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1426e7db0(table, table->entries, keyHash, key, value, extra)) {
        FUN_1426ead00(table);
    }
}
}   // namespace f4m_1426e82f0

// @f4 0x1426e8380
namespace f4m_1426e8380 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Key_1426e8380
{
    uint64_t value;
};

struct Table_1426e8380
{
    bool FUN_1426e7f30(void* entries, uint32_t hash, const Key_1426e8380* key, void* value, void* slot);
    void FUN_1426eadd0(); // grows the table
    void FUN_1426e8380(const Key_1426e8380* key, void* value, void* slot);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void*    entries; // 0x20
};

// Inserts the pair, growing the table until there is room for it.
void Table_1426e8380::FUN_1426e8380(const Key_1426e8380* key, void* value, void* slot)
{
    uint32_t crc;
    FUN_141b10830(&crc, key->value, 0);
    uint32_t hash = crc;
    while (!FUN_1426e7f30(entries, hash, key, value, slot))
    {
        FUN_1426eadd0();
    }
}
}   // namespace f4m_1426e8380

// @f4 0x1426e8410
namespace f4m_1426e8410 {
// FUN_1426e8410: inserts a_value under the pointer key *a_key, growing the table until the
// insert succeeds; a_inserted reports whether a new entry was made.

struct HashCode
{
    uint32_t value;
};

void FUN_141b10830(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    void FUN_1426e8410(void** a_key, void* a_value, bool* a_inserted);
    bool FUN_1426e80a0(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, bool* a_inserted);
    void FUN_1426eaea0();

    unsigned char pad00[0x20];
    void* entries;
};

void PointerKeyMap::FUN_1426e8410(void** a_key, void* a_value, bool* a_inserted)
{
    HashCode hash;
    FUN_141b10830(&hash, *a_key, 0);
    uint32_t hashValue = hash.value;
    while (!FUN_1426e80a0(entries, hashValue, a_key, a_value, a_inserted)) {
        FUN_1426eaea0();
    }
}
}   // namespace f4m_1426e8410

// @f4 0x1426e84a0
namespace f4m_1426e84a0 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void FUN_141b10d00(void* arrayBase);

void FUN_141b10d50(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* FUN_1426e84a0(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    FUN_141b10d50(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_1426e84a0

// @f4 0x1426e8510
namespace f4m_1426e8510 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_1426ea930(Object* object, uint32_t count, uint32_t flags);

Object* FUN_1426e8510(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_1426ea930(object, count, flags);
    return object;
}
}   // namespace f4m_1426e8510

// @f4 0x1426e8560
namespace f4m_1426e8560 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
class BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray* BSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>) */);
    return this;
}
}   // namespace f4m_1426e8560

// @f4 0x1426e85d0
namespace f4m_1426e85d0 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void FUN_141b10d00(void* field);
void FUN_1426ea930(Object* object, uint32_t count, uint32_t flags);

Object* FUN_1426e85d0(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    FUN_141b10d00(field);
    FUN_1426ea930(object, count, flags);
    return object;
}
}   // namespace f4m_1426e85d0

// @f4 0x1426e8640
namespace f4m_1426e8640 {
void FUN_1426e8800(void* apThis);

void* FUN_1426e8640(void* apThis)
{
	FUN_1426e8800(apThis);
	return apThis;
}
}   // namespace f4m_1426e8640

// @f4 0x1426e8660
namespace f4m_1426e8660 {
extern const char DAT_1438bced0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1426e8660(Entry* entry)
{
    entry->field_10 = DAT_1438bced0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1426e8660

// @f4 0x1426e86c0
namespace f4m_1426e86c0 {
void FUN_1426e8950(void* apThis);

void* FUN_1426e86c0(void* apThis)
{
	FUN_1426e8950(apThis);
	return apThis;
}
}   // namespace f4m_1426e86c0

// @f4 0x1426e86e0
namespace f4m_1426e86e0 {
void FUN_1426e8a40(void* apThis);

void* FUN_1426e86e0(void* apThis)
{
	FUN_1426e8a40(apThis);
	return apThis;
}
}   // namespace f4m_1426e86e0

// @f4 0x1426e8700
namespace f4m_1426e8700 {
void FUN_1426e8800(void*);

void* FUN_1426e8700(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1426e8800(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8700

// @f4 0x1426e8720
namespace f4m_1426e8720 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bced0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_1426e8720(InitObject* self)
{
    self->vtable = &DAT_1438bced0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1426e8720

// @f4 0x1426e8780
namespace f4m_1426e8780 {
void FUN_1426e8950(void*);

void* FUN_1426e8780(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1426e8950(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8780

// @f4 0x1426e87a0
namespace f4m_1426e87a0 {
void FUN_1426e8a40(void*);

void* FUN_1426e87a0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1426e8a40(ptr);
    return apArg1;
}
}   // namespace f4m_1426e87a0

// @f4 0x1426e87c0
namespace f4m_1426e87c0 {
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

void* FUN_1426e87c0(void* apArg1)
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
}   // namespace f4m_1426e87c0

// @f4 0x1426e8800
namespace f4m_1426e8800 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438bced0;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1426e8800 {
    uint64_t payload[2];
    ScrapEntry_1426e8800* next;
};

struct ScrapStorage_1426e8800 {
    ScrapHeap* heap;
    ScrapEntry_1426e8800* entries;

    ScrapStorage_1426e8800() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1426e8800 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1426e8800 storage;

    void ClearEntries() {
        ScrapEntry_1426e8800* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable_1426e8800(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1426e8800(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1426e8800::ScrapTable_1426e8800(uint32_t initialSize)
    : capacity(CalcPow2Cap_1426e8800(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438bced0),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1426e8800*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1426e8800), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1426e8800

// @f4 0x1426e88f0
namespace f4m_1426e88f0 {
extern const char DAT_1438bced0[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_1426e88f0(Entry* entry)
{
    entry->field_10 = DAT_1438bced0;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_1426e88f0

// @f4 0x1426e8950
namespace f4m_1426e8950 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_1438bced4;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1426e8950 {
    uint64_t payload[3];
    ScrapEntry_1426e8950* next;
};

struct ScrapStorage_1426e8950 {
    ScrapHeap* heap;
    ScrapEntry_1426e8950* entries;

    ScrapStorage_1426e8950() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1426e8950 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1426e8950 storage;

    void ClearEntries() {
        ScrapEntry_1426e8950* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable_1426e8950(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1426e8950(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1426e8950::ScrapTable_1426e8950(uint32_t initialSize)
    : capacity(CalcPow2Cap_1426e8950(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_1438bced4),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1426e8950*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1426e8950), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1426e8950

// @f4 0x1426e8a40
namespace f4m_1426e8a40 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern uint32_t DAT_14380e1f8;
extern void FUN_141b0f450(MemoryManager* mgr, int32_t* initFlag);
extern void* FUN_141b13f70(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry_1426e8a40 {
    uint64_t payload[4];
    ScrapEntry_1426e8a40* next;
};

struct ScrapStorage_1426e8a40 {
    ScrapHeap* heap;
    ScrapEntry_1426e8a40* entries;

    ScrapStorage_1426e8a40() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        heap = DAT_1438cc980.GetThreadScrapHeap();
    }
};

struct ScrapTable_1426e8a40 {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage_1426e8a40 storage;

    void ClearEntries() {
        ScrapEntry_1426e8a40* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x28)
    ScrapTable_1426e8a40(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap_1426e8a40(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable_1426e8a40::ScrapTable_1426e8a40(uint32_t initialSize)
    : capacity(CalcPow2Cap_1426e8a40(initialSize)),
      freeCount(capacity),
      sentinel(&DAT_14380e1f8),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry_1426e8a40*>(FUN_141b13f70(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry_1426e8a40), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace f4m_1426e8a40

// @f4 0x1426e8b30
namespace f4m_1426e8b30 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_1426e8b30(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_1426e8b30

// @f4 0x1426e8b70
namespace f4m_1426e8b70 {
// A pooled string: the entry starts with its reference count.
struct StringEntry_1426e8b70
{
    volatile long refCount; // 0x00
};

// src: modding community (BSFixedString)
struct BSFixedString_1426e8b70
{
    // Copy construction in place: shares the entry and takes a reference.
    void Construct(const BSFixedString_1426e8b70& other)
    {
        entry = other.entry;
        if (other.entry)
        {
            _InterlockedIncrement(&other.entry->refCount);
        }
    }

    void FUN_141b41d70(const char* text); // constructor from text

    StringEntry_1426e8b70* entry;
};

struct Pair_1426e8b70
{
    BSFixedString_1426e8b70 first;  // 0x00
    BSFixedString_1426e8b70 second; // 0x08
};

struct Entry_1426e8b70
{
    Entry_1426e8b70* FUN_1426e8b70(const char* name, const Pair_1426e8b70& pair);

    BSFixedString_1426e8b70 name;   // 0x00
    BSFixedString_1426e8b70 first;  // 0x08
    BSFixedString_1426e8b70 second; // 0x10
};

// Constructor: the name from text, and copies of the two strings.
Entry_1426e8b70* Entry_1426e8b70::FUN_1426e8b70(const char* name, const Pair_1426e8b70& pair)
{
    this->name.FUN_141b41d70(name);
    first.Construct(pair.first);
    second.Construct(pair.second);
    return this;
}
}   // namespace f4m_1426e8b70

// @f4 0x1426e8bc0
namespace f4m_1426e8bc0 {
uint64_t FUN_141b41d70();
uint64_t FUN_1426fd360(uint64_t, uint64_t);

uint64_t FUN_1426e8bc0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_141b41d70();
    FUN_1426fd360(arg1 + 0x8, arg3);
    return arg1;
}
}   // namespace f4m_1426e8bc0

// @f4 0x1426e8c30
namespace f4m_1426e8c30 {
extern "C" void FUN_141b41d70(void* self, const void* other);

struct BSFixedString_14016f0e0 {
    void* data;
};

struct RefCounted_14016f0e0 {
    volatile long refCount;
};

struct Result_14016f0e0 {
    BSFixedString_14016f0e0 str;
    RefCounted_14016f0e0* ref;
    void* unk10;
};

extern "C" Result_14016f0e0* FUN_1426e8c30(Result_14016f0e0* self, void* param_rdx, const void* param_r8, RefCounted_14016f0e0** param_r9)
{
    FUN_141b41d70(&self->str, param_r8);
    self->ref = *param_r9;
    RefCounted_14016f0e0* ref = *param_r9;
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    self->unk10 = param_rdx;
    return self;
}
}   // namespace f4m_1426e8c30

// @f4 0x1426e8c80
namespace f4m_1426e8c80 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

uint64_t FUN_1426e8c80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141b41d70(arg1, arg3);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value321;
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg4);
    if (!(value391 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value391)->value);
    }
    const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value501;
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
    if (!(value581 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value581)->value);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    return arg1;
}
}   // namespace f4m_1426e8c80

// @f4 0x1426e8ce0
namespace f4m_1426e8ce0 {
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_1426fd360(void* self, void* value);

struct Cls_1426e8ce0 {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" Cls_1426e8ce0* FUN_1426e8ce0(Cls_1426e8ce0* self, void* a2, const void* a3, void* a4)
{
    FUN_141b41d70(self, a3);
    FUN_1426fd360(reinterpret_cast<uint8_t*>(self) + 8, a4);
    self->unk20 = a2;
    return self;
}
}   // namespace f4m_1426e8ce0

// @f4 0x1426e8e90
namespace f4m_1426e8e90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1426e8e90(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1426e8e90

// @f4 0x1426e8ed0
namespace f4m_1426e8ed0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_1426e8ed0(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_1426e8ed0

// @f4 0x1426e8f10
namespace f4m_1426e8f10 {
void FUN_1426e8800(void*);

void* FUN_1426e8f10(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1426e8800(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8f10

// @f4 0x1426e8f30
namespace f4m_1426e8f30 {
// The two handles the object takes from the database.
struct DatabaseHandles_1426e8f30
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_1426e8f30
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_1426e8f30 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_1438bced0;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_1426e8f30* FUN_1426e8f30(InitObject_1426e8f30* self)
{
    self->vtable = &DAT_1438bced0;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_1426e8f30 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_1426e8f30

// @f4 0x1426e8f90
namespace f4m_1426e8f90 {
void FUN_1426e8950(void*);

void* FUN_1426e8f90(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1426e8950(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8f90

// @f4 0x1426e8fb0
namespace f4m_1426e8fb0 {
void FUN_1426e8a40(void*);

void* FUN_1426e8fb0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1426e8a40(ptr);
    return apArg1;
}
}   // namespace f4m_1426e8fb0
