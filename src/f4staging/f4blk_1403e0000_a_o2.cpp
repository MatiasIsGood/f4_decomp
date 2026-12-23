// src/f4staging/f4blk_1403e0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1403ea0c0
namespace f4m_1403ea0c0 {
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
bool FUN_1403ea0c0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_1403ea0c0

// @f4 0x1403ea260
namespace f4m_1403ea260 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1403e8cf0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1403ea260(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1403e8cf0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1403ea260

// @f4 0x1403ea3b0
namespace f4m_1403ea3b0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1403e8d50(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1403ea3b0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1403e8d50(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea3b0

// @f4 0x1403ea500
namespace f4m_1403ea500 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1403e8db0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1403ea500(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1403e8db0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea500

// @f4 0x1403ea650
namespace f4m_1403ea650 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1403e8e10(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1403ea650(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1403e8e10(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1403ea650

// @f4 0x1403ea7a0
namespace f4m_1403ea7a0 {
struct TableKey;

struct TableEntry
{
    TableKey* key;
    uint32_t value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    void FUN_1403ea7a0(TableKey* const& key, const uint32_t& value);
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);
bool FUN_1403e60b0(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const& key, const uint32_t& value, bool* inserted);
void FUN_1403e9620(PointerTable* table);

void PointerTable::FUN_1403ea7a0(TableKey* const& key, const uint32_t& value)
{
    uint32_t computedHash;
    FUN_141b10830(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!FUN_1403e60b0(this, entries, hash, key, value, &inserted))
        FUN_1403e9620(this);
}
}   // namespace f4m_1403ea7a0

// @f4 0x1403ea830
namespace f4m_1403ea830 {
// Scatter hash table mapping a reference pointer to a reference pointer, as used by
// the cell's reference table.  // src: PDB 1.10.155

struct ScatterTableEntry;

bool FUN_141b10830(uint32_t* crc, uint64_t key, uint32_t seed);
bool FUN_1403e6220(void* table, ScatterTableEntry* entries, uint32_t hash,
                   void* const* key, void* const* value, bool* previousValue);
void FUN_1403e9730(void* table);

struct ScatterTable
{
    uint8_t capacity[0x20];     // table bookkeeping; only the entry array is touched here
    ScatterTableEntry* entries; // 0x20  // src: PDB 1.10.155 (pTable)
};

// Inserts the key/value pair, growing the table until an entry could be taken.
bool FUN_1403ea830(ScatterTable* table, void* const* aKey, void* const* aValue)
{
    uint32_t crc;
    FUN_141b10830(&crc, (uint64_t)*aKey, 0);
    uint32_t hash = crc;

    bool previousValue;
    bool taken = FUN_1403e6220(table, table->entries, hash, aKey, aValue, &previousValue);
    while (!taken)
    {
        FUN_1403e9730(table);
        taken = FUN_1403e6220(table, table->entries, hash, aKey, aValue, &previousValue);
    }
    return taken;
}
}   // namespace f4m_1403ea830

// @f4 0x1403ea8c0
namespace f4m_1403ea8c0 {
struct HashMap_1403ea8c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1403e6350(HashMap_1403ea8c0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1403e9840(HashMap_1403ea8c0* map);

void FUN_1403ea8c0(HashMap_1403ea8c0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1403e6350(map, map->entries, keyHash, key, value, &result))
        FUN_1403e9840(map);
}
}   // namespace f4m_1403ea8c0

// @f4 0x1403ea950
namespace f4m_1403ea950 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403ea950
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1403e64e0(HashMap_1403ea950* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1403e9950(HashMap_1403ea950* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1403ea950(HashMap_1403ea950* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1403e64e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1403e9950(map);
    }
}
}   // namespace f4m_1403ea950

// @f4 0x1403ea9e0
namespace f4m_1403ea9e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403ea9e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1403e6650(HashMap_1403ea9e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1403e9a60(HashMap_1403ea9e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1403ea9e0(HashMap_1403ea9e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1403e6650(map, map->entries, hash, key, value, &existed))
    {
        FUN_1403e9a60(map);
    }
}
}   // namespace f4m_1403ea9e0

// @f4 0x1403eaa70
namespace f4m_1403eaa70 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403eaa70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1403e67c0(HashMap_1403eaa70* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1403e9b70(HashMap_1403eaa70* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1403eaa70(HashMap_1403eaa70* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1403e67c0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1403e9b70(map);
    }
}
}   // namespace f4m_1403eaa70

// @f4 0x1403eabe0
namespace f4m_1403eabe0 {
struct Row_1403eabe0
{
    float v[4];

    Row_1403eabe0& operator=(const Row_1403eabe0& o) throw()
    {
        Set(o.v[0], o.v[1], o.v[2], o.v[3]);
        return *this;
    }

    void Set(float a, float b, float c, float d) throw()
    {
        v[0] = a;
        v[1] = b;
        v[2] = c;
        v[3] = d;
    }
};

struct Transform34_1403eabe0
{
    Row_1403eabe0 rows[3];
};

struct Holder_1403eabe0
{
    char pad00[0x20];
    Transform34_1403eabe0 transform;    // 0x20
    char pad50[4];
    bool dirty;                         // 0x54

    void FUN_1403eabe0(const Transform34_1403eabe0& value);
};

void Holder_1403eabe0::FUN_1403eabe0(const Transform34_1403eabe0& value)
{
    for (int i = 0; i < 3; ++i)
        transform.rows[i] = value.rows[i];
    dirty = true;
}
}   // namespace f4m_1403eabe0

// @f4 0x1403eac50
namespace f4m_1403eac50 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x140.  src: reasoned name
struct Holder {
    char unknown000[0x140];
    RefObject* object;

    void FUN_1403eac50(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::FUN_1403eac50(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1403eac50

// @f4 0x1403eac90
namespace f4m_1403eac90 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1403eac90(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eac90

// @f4 0x1403eaca0
namespace f4m_1403eaca0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1403eaca0(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eaca0

// @f4 0x1403eacb0
namespace f4m_1403eacb0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1403eacb0(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eacb0

// @f4 0x1403eacc0
namespace f4m_1403eacc0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1403eacc0(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eacc0

// @f4 0x1403eacd0
namespace f4m_1403eacd0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1403eacd0(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eacd0

// @f4 0x1403eace0
namespace f4m_1403eace0 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_1403eace0(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_1403eace0

// @f4 0x1403eacf0
namespace f4m_1403eacf0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1403eacf0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403eacf0

// @f4 0x1403ead00
namespace f4m_1403ead00 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1403ead00(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403ead00

// @f4 0x1403ead10
namespace f4m_1403ead10 {
class RefObject_1403ead10
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct RefHolder_1403ead10
{
    void* unk00;
    RefObject_1403ead10* ptr;   // 0x08
};

void FUN_1403ead10(RefHolder_1403ead10* self, RefObject_1403ead10** other)
{
    RefObject_1403ead10* newObj = *other;
    RefObject_1403ead10* oldObj = self->ptr;
    if (oldObj != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        self->ptr = newObj;
        if (oldObj && _InterlockedDecrement(&oldObj->refCount) == 0)
            oldObj->DeleteThis();
    }
}
}   // namespace f4m_1403ead10

// @f4 0x1403ead40
namespace f4m_1403ead40 {
// Stores *apValue into the 32-bit field at offset 8. Name unknown.
struct FUN_1403ead40_Object
{
    void* pField00;          // 00
    unsigned int uiField08;  // 08
};

void FUN_1403ead40(FUN_1403ead40_Object* apObject, const unsigned int* apValue)
{
    apObject->uiField08 = *apValue;
}
}   // namespace f4m_1403ead40

// @f4 0x1403ead50
namespace f4m_1403ead50 {
struct Self1403ead50 {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void FUN_1403ead50(Self1403ead50* self, const int* src)
{
    self->value = *src;
}
}   // namespace f4m_1403ead50

// @f4 0x1403ead60
namespace f4m_1403ead60 {
struct Self1403ead60 {
    void* f000;
    int value;
};

// src: reasoned - field accessor at offset 0x8
void FUN_1403ead60(Self1403ead60* self, const int* src)
{
    self->value = *src;
}
}   // namespace f4m_1403ead60

// @f4 0x1403ead70
namespace f4m_1403ead70 {
// Does nothing (an empty override or callback).
void FUN_1403ead70()
{
}
}   // namespace f4m_1403ead70

// @f4 0x1403ead80
namespace f4m_1403ead80 {
// Object whose second field receives a 32-bit value from an external source.
class Unk1403EAD80 {
public:
    void FUN_1403ead80(const int* value);

    void* unk00;
    int unk08;
};

// Copies the pointed-to value into the object's second field.
void Unk1403EAD80::FUN_1403ead80(const int* value)
{
    unk08 = *value;
}
}   // namespace f4m_1403ead80

// @f4 0x1403ead90
namespace f4m_1403ead90 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1403ead90(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403ead90

// @f4 0x1403eada0
namespace f4m_1403eada0 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_1403eada0(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_1403eada0

// @f4 0x1403eadb0
namespace f4m_1403eadb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject_1403eadb0
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;         // 0x08
};

struct Holder_1403eadb0
{
    void* pad00;
    NiRefObject_1403eadb0* ptr;     // 0x08

    void FUN_1403eadb0(NiRefObject_1403eadb0* const* other);
};

void Holder_1403eadb0::FUN_1403eadb0(NiRefObject_1403eadb0* const* other)
{
    NiRefObject_1403eadb0* object = *other;
    NiRefObject_1403eadb0* old = ptr;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_1403eadb0

// @f4 0x1403eade0
namespace f4m_1403eade0 {
// Empty function: no observable work. Name unknown.
void FUN_1403eade0()
{
}
}   // namespace f4m_1403eade0

// @f4 0x1403eadf0
namespace f4m_1403eadf0 {
struct Swap18 { void* p; uint32_t a; uint32_t pad; uint32_t b; };
template <class T> inline void SwapValues_1403eadf0(T& x, T& y) { T t = x; x = y; y = t; }
void SwapEntryFields_1403eadf0(Swap18* x, Swap18* y) { SwapValues_1403eadf0(y->b, x->b); SwapValues_1403eadf0(y->a, x->a); SwapValues_1403eadf0(y->p, x->p); }
}   // namespace f4m_1403eadf0

// @f4 0x1403eae20
namespace f4m_1403eae20 {
// Reasoned: a spin lock word; tries to take it (with a fence on success).
struct FUN_1403eae20_Lock
{
    bool FUN_1403eae20();
    volatile long state;
};

bool FUN_1403eae20_Lock::FUN_1403eae20()
{
    bool taken = _InterlockedCompareExchange(&state, 1, 0) == 0;
    if (taken)
        _mm_mfence();
    return taken;
}
}   // namespace f4m_1403eae20

// @f4 0x1403eaed0
namespace f4m_1403eaed0 {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position FUN_1403eaed0() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::FUN_1403eaed0() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace f4m_1403eaed0
