// src/f4staging/f4blk_141bc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <cstdint>

// @f4 0x141bc85e0
namespace f4m_141bc85e0 {
// src: PC_PDB_2019 0x141bc85e0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
void FUN_141b0f450(uint8_t*, uint8_t*);
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_141b92600(uint8_t*, uint16_t, uint8_t*, uint8_t*);

struct Point3Slot {
    float x, y, z;
    static void* operator new[](size_t sz)
    {
        if (*(uint32_t*)DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
        return FUN_141b0efd0(DAT_1438cc980, sz, 0, false);
    }
};

uint8_t* FUN_141bc85e0(uint8_t* self)
{
    uint16_t n = *(uint16_t*)(*(uint8_t**)(self + 0x130) + 0x10);
    if (n == 0)
        return 0;
    Point3Slot* p = new Point3Slot[n];
    uint8_t* d = *(uint8_t**)(self + 0x130);
    FUN_141b92600(self + 0x70, *(uint16_t*)(d + 0x10), *(uint8_t**)(d + 0x38), (uint8_t*)p);
    return (uint8_t*)p;
}
}   // namespace f4m_141bc85e0

// @f4 0x141bc8690
namespace f4m_141bc8690 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject) _InterlockedIncrement((long*)&pObject->m_uiRefCount);
            m_pObject = pObject;
            if (pOld && AtomicDecrement(&pOld->m_uiRefCount) == 0) pOld->DeleteThis();
        }
        return *this;
    }
    T* m_pObject;
};

class NiProperty : public NiRefObject {};
class NiGeometryData : public NiRefObject {};
class NiSkinInstance : public NiRefObject {};

class NiAVObject_FUN_141ba4850
{
public:
    virtual ~NiAVObject_FUN_141ba4850();
    char pad[0x118];
    NiAVObject_FUN_141ba4850() throw();
};

// src: PC_PDB_2019 0x141bc8690
class NiGeometry : public NiAVObject_FUN_141ba4850
{
public:
    NiGeometry() throw();
    NiPointer<NiProperty> spProperties[2];   // 0x120
    NiPointer<NiGeometryData> m_spModelData; // 0x130
    NiPointer<NiSkinInstance> m_spSkinInstance; // 0x138
    void* pRendererData;                     // 0x140
};

NiGeometry::NiGeometry() throw() : pRendererData(0)
{
    spProperties[1] = 0;
    spProperties[0] = 0;
}
}   // namespace f4m_141bc8690

// @f4 0x141bc8930
namespace f4m_141bc8930 {
// The value stored under a table key.  src: reasoned name
struct LookupValue {
    uint32_t m_value0;
    uint32_t m_value1;
    uint32_t m_value2;
};

// One 0x18-byte entry of the table's bucket chains: the key, the value it maps
// to and the next entry of the same chain.  src: reasoned name
struct HashEntry {
    uint32_t m_key;        // 0x00
    LookupValue m_value;   // 0x04
    HashEntry* m_next;     // 0x10
};

// The table walked by the lookup: the bucket count and the end of every chain.
// src: reasoned name
struct HashTable {
    uint32_t m_unknown00;    // 0x00
    uint32_t m_bucketCount;  // 0x04
    uint8_t m_unknown08[8];  // 0x08
    HashEntry* m_chainEnd;   // 0x10
};

// Finds the entry with the key inside the bucket the hash selects and copies
// its value to the caller's output when one exists.  src: reasoned name
bool FindEntry(HashTable* table, HashEntry* data, uint32_t hash,
               const uint32_t* key, LookupValue* value)
{
    HashEntry* result = 0;
    if (data != 0) {
        HashEntry* entry = &data[(table->m_bucketCount - 1) & hash];
        if (entry != 0 && entry->m_next != 0) {
            uint32_t lookupKey = *key;
            do {
                if (entry->m_key == lookupKey) {
                    result = entry;
                    break;
                }
                entry = entry->m_next;
            } while (entry != 0 && entry != table->m_chainEnd);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->m_value;
    }
    return found;
}
}   // namespace f4m_141bc8930

// @f4 0x141bc89a0
namespace f4m_141bc89a0 {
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

void FUN_141bc89a0(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 16) != nullptr) {
                fn(table, table + 4);
                *reinterpret_cast<void**>(table + 16) = nullptr;
            }
            table += 24;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_141bc89a0

// @f4 0x141bc8a60
namespace f4m_141bc8a60 {
struct Value {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Entry {
    uint32_t key;
    Value value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    Entry* sentinel;
};

Entry* FUN_141bc94c0(Table* table, Entry* entries);
void FUN_141b107a0(uint32_t* result, uint32_t key, int flags);

inline void Fill(Entry* entry, Entry* next, const uint32_t* key, const Value* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline Entry* Find(Table* table, Entry* start, const uint32_t* key)
{
    Entry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->sentinel);
    return 0;
}

// Inserts or updates an entry in a chained scatter table.
bool FUN_141bc8a60(Table* table, Entry* entries, uint32_t hash, const uint32_t* key, const Value* value)
{
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[size_t(hash) & (table->capacity - 1)];
        if (!slot->next) {
            Fill(slot, table->sentinel, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            Entry* found = Find(table, slot, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                Entry* fresh = FUN_141bc94c0(table, entries);
                if (fresh) {
                    uint32_t occupantHash;
                    FUN_141b107a0(&occupantHash, slot->key, 0);
                    Entry* home = &entries[size_t(occupantHash) & (table->capacity - 1)];
                    if (slot == home) {
                        Fill(fresh, slot->next, key, value);
                        slot->next = fresh;
                    } else {
                        while (home->next != slot) {
                            home = home->next;
                        }
                        memcpy_s(fresh, sizeof(*fresh), slot, sizeof(*slot));
                        home->next = fresh;
                        Fill(slot, table->sentinel, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_141bc8a60

// @f4 0x141bc8c00
namespace f4m_141bc8c00 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141bc8a60(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141bc96a0(Object* object);

// Retries an operation until it succeeds.
void FUN_141bc8c00(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141bc8a60(object, object->field_20, value, id, arg, extra))
        FUN_141bc96a0(object);
}
}   // namespace f4m_141bc8c00

// @f4 0x141bc8e60
namespace f4m_141bc8e60 {
extern "C" {
void FUN_141bc9620(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_141bc8e60(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 16)) {
                FUN_141bc9620(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 16) = nullptr;
            }
            entries += 24;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_141bc8e60

// @f4 0x141bc8f90
namespace f4m_141bc8f90 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bc8f90(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bc8f90

// @f4 0x141bc8fd0
namespace f4m_141bc8fd0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bc8fd0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bc8fd0
