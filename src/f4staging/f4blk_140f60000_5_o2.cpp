// src/f4staging/f4blk_140f60000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x140f65af0
namespace f4m_140f65af0 {
struct FixedStr_140f65af0 {
    const void* pData;
};

extern "C" void FUN_141b41d70(FixedStr_140f65af0* dst, const FixedStr_140f65af0* src);

struct RefObj_140f65af0 {
    virtual ~RefObj_140f65af0();
    volatile long refCount;
};

struct SmartPtr_140f65af0 {
    RefObj_140f65af0* ptr;

    __forceinline void InitFrom(const SmartPtr_140f65af0& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr_140f65af0& o) {
        RefObj_140f65af0* old = ptr;
        RefObj_140f65af0* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry_140f65af0;
struct ScatterTable_140f65af0;

extern "C" void FUN_140f66900(ScatterEntry_140f65af0* dst, ScatterEntry_140f65af0* next, const FixedStr_140f65af0* key, const SmartPtr_140f65af0* value);
extern ScatterEntry_140f65af0* FUN_140f66c00(ScatterTable_140f65af0* table, ScatterEntry_140f65af0* entries);
extern void FUN_141b10830(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry_140f65af0 {
    FixedStr_140f65af0 key;
    SmartPtr_140f65af0 value;
    ScatterEntry_140f65af0* next;

    __forceinline ScatterEntry_140f65af0(ScatterEntry_140f65af0* nextEntry, const FixedStr_140f65af0& newKey, const SmartPtr_140f65af0& newValue) {
        FUN_141b41d70(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable_140f65af0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140f65af0* sentinel;

    bool SetAt(ScatterEntry_140f65af0* entries, uint32_t hash, const FixedStr_140f65af0* key, const SmartPtr_140f65af0* value);
};

// src: PC_PDB_2019 0x140f65af0
bool ScatterTable_140f65af0::SetAt(ScatterEntry_140f65af0* entries, uint32_t hash, const FixedStr_140f65af0* key, const SmartPtr_140f65af0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140f65af0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140f65af0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140f65af0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value.Assign(*value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140f65af0* freeEntry = FUN_140f66c00(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140f65af0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_140f66900(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140f65af0), entry, sizeof(ScatterEntry_140f65af0));
                        home->next = freeEntry;
                        FUN_140f66900(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f65af0

// @f4 0x140f65ca0
namespace f4m_140f65ca0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140f66ea0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140f65af0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140f65ca0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140f65af0(table, table->entries, keyHash, key, value, extra)) {
        FUN_140f66ea0(table);
    }
}
}   // namespace f4m_140f65ca0

// @f4 0x140f65d30
namespace f4m_140f65d30 {
extern char DAT_142d4bc60;

struct RefCounted_140f65d30 {
    void* vtable;
    long refCount;
};

struct Object_140f65d30 {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10[8];
    uint8_t unk18[0x28];
    RefCounted_140f65d30* unk40;
};

void FUN_140f65fa0(void* dest, uint32_t count);
void FUN_140f64960(void* source, void** out);

Object_140f65d30* FUN_140f65d30(Object_140f65d30* self, uint8_t* source, RefCounted_140f65d30** ref)
{
    uint8_t* src = source + 8;
    self->unk08 = 0;
    self->vtable = &DAT_142d4bc60;
    uint32_t count = *(uint32_t*)(src + 4) - *(uint32_t*)(src + 8);
    uint8_t* dest = (uint8_t*)self + 0x10;
    FUN_140f65fa0(dest + 8, count);
    void* local = dest;
    FUN_140f64960(src, &local);
    RefCounted_140f65d30* r = *ref;
    self->unk40 = r;
    r = *ref;
    if (r)
        _InterlockedIncrement(&r->refCount);
    return self;
}
}   // namespace f4m_140f65d30

// @f4 0x140f65dc0
namespace f4m_140f65dc0 {
void FUN_140f65fa0(void* apThis);

void* FUN_140f65dc0(void* apThis)
{
	FUN_140f65fa0(apThis);
	return apThis;
}
}   // namespace f4m_140f65dc0

// @f4 0x140f65e40
namespace f4m_140f65e40 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void FUN_140f65fa0(void* detail, int32_t amount);
void FUN_140f64960(void* detail, Context* context);

Object* FUN_140f65e40(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    FUN_140f65fa0(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    FUN_140f64960(detail, &context);
    return object;
}
}   // namespace f4m_140f65e40

// @f4 0x140f65ec0
namespace f4m_140f65ec0 {
// A slot of the scatter table (key + value + chain link); only its addresses
// are handled here.
struct BSTScatterTableEntry;

// Scatter table that backs a BSTHashMap, subobject at offset 8 of the map.
struct BSTScatterTableBase
{
    uint32_t m_lock;                  // +0x00
    uint32_t uiSize;                  // +0x04  slots in the table
    uint32_t uiFree;                  // +0x08  slots still unused
    uint32_t m_good;                  // +0x0C
    uint64_t m_sentinel;              // +0x10
    uint64_t m_reserved;              // +0x18
    BSTScatterTableEntry* m_entries;  // +0x20
};

// BSTHashMapBase<BSFixedString, BSTSmartPointer<IHandlerFunctor<...>>>  // src: PDB 1.10.155
struct BSTHashMapBase
{
    uint64_t m_reserved;          // +0x00
    BSTScatterTableBase m_table;  // +0x08
};

// Copy functor: the source table applies it to every stored entry, copying the
// entry into the map it points at.
struct CopyKV
{
    BSTHashMapBase* pMap;
};

// Builds the empty table for aCopy->uiSize - aCopy->uiFree slots.
void FUN_140f65fa0(BSTScatterTableBase* aTable, uint32_t aCount);
// Copies every entry of aSource into aCopy->pMap.
void FUN_140f64960(BSTScatterTableBase* aSource, const CopyKV* aCopy);

// BSTHashMapBase copy constructor  // src: PDB 1.10.155
BSTHashMapBase* FUN_140f65ec0(BSTHashMapBase* aThis, const BSTHashMapBase* aRhs)
{
    BSTScatterTableBase* src = const_cast<BSTScatterTableBase*>(&aRhs->m_table);
    FUN_140f65fa0(&aThis->m_table, src->uiSize - src->uiFree);

    CopyKV copy;
    copy.pMap = aThis;
    FUN_140f64960(src, &copy);
    return aThis;
}
}   // namespace f4m_140f65ec0

// @f4 0x140f65f40
namespace f4m_140f65f40 {
void FUN_140f65fa0(void* apThis);

void* FUN_140f65f40(void* apThis)
{
	FUN_140f65fa0(apThis);
	return apThis;
}
}   // namespace f4m_140f65f40

// @f4 0x140f65fa0
namespace f4m_140f65fa0 {
extern char DAT_14379b72c;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_140f65fa0(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_14379b72c;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140f65fa0
