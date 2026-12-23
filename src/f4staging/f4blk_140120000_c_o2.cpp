// src/f4staging/f4blk_140120000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14012c0b0
namespace f4m_14012c0b0 {
extern "C" {
    void FUN_141b41ed0(void* param);
    void FUN_140125260(void* param1, void* param2);
}

void FUN_14012c0b0(void* param, void* param2) {
    FUN_141b41ed0(param);
    FUN_140125260((uint8_t*)param + 8, (uint8_t*)param2 + 8);
}
}   // namespace f4m_14012c0b0

// @f4 0x14012c0e0
namespace f4m_14012c0e0 {
extern "C" {
    void FUN_141b41ed0(void* param);
    void FUN_140125260(void* param1, void* param2);
}

void FUN_14012c0e0(void* param_rcx, void* param_rdx, void* param_r8) {
    void* rbx = param_rcx;
    void* rdi = param_r8;

    FUN_141b41ed0(rbx);

    void* arg_rcx = (uint8_t*)rbx + 0x8;
    void* arg_rdx = rdi;

    FUN_140125260(arg_rcx, arg_rdx);
}
}   // namespace f4m_14012c0e0

// @f4 0x14012c160
namespace f4m_14012c160 {
struct SetEntry
{
    uint32_t key;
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

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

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
bool FUN_14012c160(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14012c160

// @f4 0x14012c2f0
namespace f4m_14012c2f0 {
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

extern ScatterEntry* FUN_140128e60(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14012c2f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140128e60(table, entries);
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
}   // namespace f4m_14012c2f0

// @f4 0x14012c440
namespace f4m_14012c440 {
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

extern HashEntry* FUN_140128ec0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14012c440(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140128ec0(table, entries);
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
}   // namespace f4m_14012c440

// @f4 0x14012c590
namespace f4m_14012c590 {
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

extern HashEntry* FUN_140128f20(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14012c590(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140128f20(table, entries);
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
}   // namespace f4m_14012c590

// @f4 0x14012c6e0
namespace f4m_14012c6e0 {
struct SlotTable
{
    uint8_t unknown000[8];
    void** slots;
    uint8_t unknown010[2];
    uint16_t usedCount;
    uint16_t occupied;
};

void FUN_14012c6e0(SlotTable* table, uint32_t index, void** value)
{
    if (index >= table->usedCount)
    {
        table->usedCount = (uint16_t)(index + 1);
        if (*value != NULL)
            ++table->occupied;
    }
    else
    {
        if (*value != NULL)
        {
            if (table->slots[index] == NULL)
                ++table->occupied;
        }
        else
        {
            if (table->slots[index] != NULL)
                --table->occupied;
        }
    }
    table->slots[index] = *value;
}
}   // namespace f4m_14012c6e0

// @f4 0x14012c750
namespace f4m_14012c750 {
// src: New Vegas Pointer-array SetAt with occupied-entry count reference.
struct PointerArray {
    virtual ~PointerArray();
    char** m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    void SetAt(unsigned int uiIndex, char* const& element);
};
void PointerArray::SetAt(unsigned int uiIndex, char* const& element)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (element != 0)
                m_usESize++;
        }
        else
        {
            if (element != 0)
            {
                if (m_pBase[uiIndex] == 0)
                    m_usESize++;
            }
            else
            {
                if (m_pBase[uiIndex] != 0)
                    m_usESize--;
            }
        }
        m_pBase[uiIndex] = element;
    }
}   // namespace f4m_14012c750

// @f4 0x14012c7c0
namespace f4m_14012c7c0 {
struct Object;
struct AllFormsByEditorID;
struct Object3;

struct Object
{
    void* m0;
};

struct AllFormsByEditorID
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

struct StackObj60
{
};

unsigned char FUN_140122a90(Object3*, void*, int, Object*, void*, void*);
void FUN_14012b4e0(Object3*);
void FUN_141b10830(void*, void*, int);
Object* FUN_141b41d40(void*, const char*);
void FUN_141b41e60(void*);

uint8_t FUN_14012c7c0(AllFormsByEditorID* apThis, const char* apStr, void* apValue)
{
    unsigned char tmp[16];
    int tmp2;
    StackObj60 tmp3;
    Object* result = FUN_141b41d40(tmp, apStr);
    Object3* sub = (Object3*)&apThis->m8;
    FUN_141b10830(&tmp2, result->m0, 0);
    int value4 = tmp2;
    unsigned char result3 = FUN_140122a90(sub, sub->m20, tmp2, result, &apValue, &tmp3);
    unsigned char value8 = result3;
    if (result3 == 0)
    {
        unsigned char result5;
        do
        {
            FUN_14012b4e0(sub);
            result5 = FUN_140122a90(sub, sub->m20, value4, result, &apValue, &tmp3);
        } while (result5 == 0);
        value8 = result5;
    }
    FUN_141b41e60(tmp);
    return value8;
}
}   // namespace f4m_14012c7c0

// @f4 0x14012c880
namespace f4m_14012c880 {
struct SceneObject;

struct SceneObjectArray
{
    const void* dispatch;
    SceneObject** elements;
    uint16_t capacity;
    uint16_t usedSlots;
    uint16_t liveCount;
    uint16_t growth;

    void FUN_14012cd50(uint32_t newCapacity);
    void FUN_14012c6e0(uint32_t index, SceneObject* const& object);
    uint32_t FUN_14012c880(uint32_t index, SceneObject* const& object);
};

uint32_t SceneObjectArray::FUN_14012c880(uint32_t index, SceneObject* const& object)
{
    if (index >= capacity)
        FUN_14012cd50(index + growth);
    FUN_14012c6e0(index, object);
    return index;
}
}   // namespace f4m_14012c880

// @f4 0x14012c8d0
namespace f4m_14012c8d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint16_t count;
    uint8_t unknown012[0x4];
    uint16_t offset;
};

void FUN_14012ce40(Object* object, uint32_t index);
void FUN_14012c750(Object* object, uint32_t index, void* context);

uint32_t FUN_14012c8d0(Object* object, uint32_t index, void* context)
{
    if (index >= object->count)
    {
        FUN_14012ce40(object, object->offset + index);
    }
    FUN_14012c750(object, index, context);
    return index;
}
}   // namespace f4m_14012c8d0

// @f4 0x14012c920
namespace f4m_14012c920 {
// FUN_14012c920: inserts a_value under a 32-bit key, growing the table until the insert
// succeeds.

struct HashCode
{
    unsigned int value;
};

void FUN_141b107a0(HashCode* a_out, unsigned int a_key, int a_unk);

struct UIntKeyMap
{
    unsigned char pad00[0x20];
    void* entries;
};

bool FUN_1401227b0(UIntKeyMap* a_map, void* a_entries, unsigned int a_hash, unsigned int* a_key,
                   void* a_value, bool* a_inserted);
void FUN_14012b300(UIntKeyMap* a_map);

void FUN_14012c920(UIntKeyMap* a_map, unsigned int* a_key, void* a_value)
{
    HashCode hash;
    FUN_141b107a0(&hash, *a_key, 0);
    unsigned int hashValue = hash.value;
    bool inserted;
    while (!FUN_1401227b0(a_map, a_map->entries, hashValue, a_key, a_value, &inserted)) {
        FUN_14012b300(a_map);
    }
}
}   // namespace f4m_14012c920

// @f4 0x14012c9b0
namespace f4m_14012c9b0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_14012c9b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140122920(HashMap_14012c9b0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_14012b410(HashMap_14012c9b0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_14012c9b0(HashMap_14012c9b0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140122920(map, map->entries, hash, key, value, &existed))
    {
        FUN_14012b410(map);
    }
}
}   // namespace f4m_14012c9b0

// @f4 0x14012ca40
namespace f4m_14012ca40 {
struct HashMap_14012ca40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140122a90(HashMap_14012ca40* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14012b4e0(HashMap_14012ca40* map);

void FUN_14012ca40(HashMap_14012ca40* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140122a90(map, map->entries, keyHash, key, value, &result))
        FUN_14012b4e0(map);
}
}   // namespace f4m_14012ca40

// @f4 0x14012cad0
namespace f4m_14012cad0 {
struct HashMap_14012cad0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140122c00(HashMap_14012cad0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14012b5f0(HashMap_14012cad0* map);

void FUN_14012cad0(HashMap_14012cad0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140122c00(map, map->entries, keyHash, key, value, &result))
        FUN_14012b5f0(map);
}
}   // namespace f4m_14012cad0

// @f4 0x14012cbd0
namespace f4m_14012cbd0 {
extern "C" void FUN_140125130(void* self);
extern "C" void FUN_140080790(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14012cbd0 {
    uint8_t unk00[0x100];
};

struct RefCounted_14012cbd0 {
    volatile long refCount;
};

extern "C" void FUN_14012cbd0(Cls_14012cbd0* self, void** ptr)
{
    FUN_140125130(reinterpret_cast<uint8_t*>(self) + 0x100);
    RefCounted_14012cbd0* obj = static_cast<RefCounted_14012cbd0*>(*ptr);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_140080790(obj);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14012cbd0

// @f4 0x14012cd50
namespace f4m_14012cd50 {
struct PointerArray
{
    void* virtualFunctions;
    void** entries;
    uint16_t capacity;
    uint16_t firstFree;
    uint16_t occupied;
    uint16_t growth;

    void RemoveAt(uint16_t index)
    {
        if (entries[index])
        {
            entries[index] = 0;
            --occupied;
        }
    }

    void FUN_14012cd50(uint16_t newCapacity);
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void PointerArray::FUN_14012cd50(uint16_t newCapacity)
{
    if (newCapacity != capacity)
    {
        if (newCapacity < firstFree)
        {
            for (uint16_t index = newCapacity; index < firstFree; ++index)
            {
                RemoveAt(index);
            }
            firstFree = newCapacity;
        }

        void** oldEntries = entries;
        capacity = newCapacity;
        if (newCapacity)
        {
            entries = static_cast<void**>(FUN_141b3d6c0(newCapacity * sizeof(*entries)));
            for (uint16_t index = 0; index < firstFree; ++index)
            {
                entries[index] = oldEntries[index];
            }
            for (uint16_t index = firstFree; index < capacity; ++index)
            {
                entries[index] = 0;
            }
        }
        else
        {
            entries = 0;
        }
        FUN_141b3d920(oldEntries);
    }
}
}   // namespace f4m_14012cd50

// @f4 0x14012ce40
namespace f4m_14012ce40 {
// Resizes a pointer array. Entries above the new size are cleared before the
// block is reallocated, and the vacated slots of the new block are nulled.
// count tracks the number of non-null entries in the array.

struct PointerArray
{
    void* vtable;
    void** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
};

void* FUN_141b3d6c0(size_t size);
void FUN_141b3d920(void* memory);

void FUN_14012ce40(PointerArray* array, uint16_t newSize)
{
    if (newSize == array->capacity)
        return;

    if (newSize < array->size)
    {
        for (uint16_t i = newSize; i < array->size; ++i)
        {
            if (array->data[i])
            {
                array->data[i] = 0;
                --array->count;
            }
        }
        array->size = newSize;
    }

    void** oldData = array->data;
    array->capacity = newSize;

    if (newSize != 0)
    {
        array->data = static_cast<void**>(FUN_141b3d6c0(static_cast<size_t>(newSize) * 8));
        for (uint16_t i = 0; i < array->size; ++i)
            array->data[i] = oldData[i];
        for (uint16_t j = array->size; j < array->capacity; ++j)
            array->data[j] = 0;
    }
    else
    {
        array->data = 0;
    }

    FUN_141b3d920(oldData);
}
}   // namespace f4m_14012ce40

// @f4 0x14012cf40
namespace f4m_14012cf40 {
extern void* DAT_146722bd0;

void FUN_140127a00(void*);
void FUN_140129a20(void*);

void FUN_14012cf40(void* object)
{
    if (object != DAT_146722bd0) {
        if (DAT_146722bd0 != 0) {
            FUN_140127a00(DAT_146722bd0);
        }
        DAT_146722bd0 = object;
        if (object != 0) {
            FUN_140129a20(object);
        }
    }
}
}   // namespace f4m_14012cf40
