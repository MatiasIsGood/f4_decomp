// src/f4staging/f4blk_141da0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141da5120
namespace f4m_141da5120 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool FUN_141da0a40(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void FUN_141da4e30();  // grows the table
    void FUN_141da5120(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_141da5120(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!FUN_141da0a40(entries, hash, key, value, flag))
        FUN_141da4e30();
}
}   // namespace f4m_141da5120

// @f4 0x141da5290
namespace f4m_141da5290 {
extern void* DAT_142e425a8;

void FUN_1414d7200(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5290 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5290 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5290 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void FUN_141da5290(hknpBSMaterialTable_141da5290* table, void* lock, hknpBSMaterialSource_141da5290* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        FUN_1414d7200(lock, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5290* entry =
        (hknpBSMaterialEntry_141da5290*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5290

// @f4 0x141da5300
namespace f4m_141da5300 {
struct HashSlot_141da5300
{
    uint32_t value;
};

struct HashTable_141da5300
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141da5300* slot, void* key, HashTable_141da5300* table, int capacity, int mode);

HashSlot_141da5300* FUN_141da5300(HashTable_141da5300* table, HashSlot_141da5300* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141da5300

// @f4 0x141da5510
namespace f4m_141da5510 {
// Empty stub: returns immediately without touching any state.
void FUN_141da5510() {
}
}   // namespace f4m_141da5510

// @f4 0x141da5520
namespace f4m_141da5520 {
// src: PC_PDB_2019 0x141da5520  bhkNPCollisionObject* NiPointer<bhkNPCollisionObject>::getPtr() const
struct FUN_141da5520
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* FUN_141da5520::getPtr() const
{
    return ptr;
}
}   // namespace f4m_141da5520

// @f4 0x141da5530
namespace f4m_141da5530 {
// Empty stub: returns immediately without touching any state.
void FUN_141da5530() {
}
}   // namespace f4m_141da5530

// @f4 0x141da5540
namespace f4m_141da5540 {
extern void* DAT_14382a4d0;
extern void* DAT_142e425a8;

void FUN_1414d7200(void* lock, void* owner, uint32_t size);

struct hknpBSMaterialEntry_141da5540 {
    void* vtable;                      
    uint32_t flags;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
    uint32_t unk18;                    
};

struct hknpBSMaterialTable_141da5540 {
    void* entries;                     
    int32_t count;                     
    uint32_t capacityBits;             
};

struct hknpBSMaterialSource_141da5540 {
    uint32_t unk00;                    
    uint32_t unk04;                    
    uint32_t unk08;                    
    uint32_t unk0c;                    
    uint32_t unk10;                    
    uint32_t unk14;                    
};

void FUN_141da5540(hknpBSMaterialTable_141da5540* table, hknpBSMaterialSource_141da5540* source)
{
    if (table->count == (int32_t)(table->capacityBits & 0x3fffffff)) {
        FUN_1414d7200(&DAT_14382a4d0, table, 0x18);
    }

    int64_t index = (int64_t)table->count;
    hknpBSMaterialEntry_141da5540* entry =
        (hknpBSMaterialEntry_141da5540*)((char*)table->entries + index * 24);
    if (entry != 0) {
        entry->flags = 0xffff0001;
        entry->vtable = &DAT_142e425a8;
        entry->unk10 = source->unk10;
        entry->unk14 = source->unk14;
    }
    table->count++;
}
}   // namespace f4m_141da5540

// @f4 0x141da55c0
namespace f4m_141da55c0 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void FUN_141da55c0(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141da55c0

// @f4 0x141da5630
namespace f4m_141da5630 {
// A four-float SIMD vector whose last lane can also hold a packed integer.
union Vector4 {
    __m128 quad;
    uint32_t lanes[4];
};

// A reference-counted object: the low half of the count word is the reference count, the high half is the
// allocation size (0 for objects that are not reference counted).
struct ReferencedObject {
    virtual ~ReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void DeleteThis();  // 18

    union {
        long countWord;
        uint16_t countHalves[2];
    } refCount;  // 08
};

// A rotation in three columns and a translation in the fourth.
struct Transform {
    Vector4 columns[4];
};

// One 128-byte instance: a transform, a scale, the shared shape and two tags.
struct ShapeInstance {
    Transform transform;        // 00
    Vector4 scale;              // 40
    ReferencedObject* shape;    // 50
    uint16_t shapeTag;          // 58
    uint16_t destructionTag;    // 5A
    uint8_t padding[30];        // 5C
};

struct MemoryAllocator;

// Success or failure of a storage request.
struct ArrayResult {
    int value;
};

// The allocator arrays of this kind take their storage from.
extern MemoryAllocator DAT_14382a4d0;
// The unit-axis vectors (1,0,0,0), (0,1,0,0), (0,0,1,0), (0,0,0,1) and the all-ones vector.
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_143828650;
extern __m128 DAT_143828480;

// Grows an array's storage to hold at least count items of itemSize bytes.
void FUN_1414d7140(ArrayResult* result, MemoryAllocator* allocator, void* array, int count, int itemSize);
// Fills count bytes at dest with value.
void FUN_1416550c0(void* dest, int value, int count);

struct ShapeInstanceArray {
    ShapeInstance* data;   // 00
    int size;              // 08
    int capacityAndFlags;  // 0C

    void FUN_141da5630(int count);
};

// Resizes the array to count items: releases the shapes of the items past the new end and default-constructs the
// new items.
void ShapeInstanceArray::FUN_141da5630(int count)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < count) {
        int doubled = 2 * capacity;
        ArrayResult result;
        FUN_1414d7140(&result, &DAT_14382a4d0, this, count < doubled ? doubled : count, sizeof(ShapeInstance));
    }

    // Items past the new end drop their reference to the shape.
    ShapeInstance* removed = data + count;
    for (int i = size - count - 1; i >= 0; --i) {
        ReferencedObject* shape = removed[i].shape;
        if (shape && shape->refCount.countHalves[1] != 0) {
            // Atomically decrements the low 16 bits only; the last reference deletes the shape.
            long oldWord;
            long newWord;
            do {
                oldWord = shape->refCount.countWord;
                newWord = oldWord ^ ((oldWord ^ (oldWord - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&shape->refCount.countWord, newWord, oldWord) != oldWord);
            if ((uint16_t)newWord == 0) {
                shape->DeleteThis();
            }
        }
        removed[i].shape = NULL;
    }

    // New items start with an identity transform, unit scale, no shape, invalid tags and the default flags.
    int addCount = count - size;
    ShapeInstance* added = data + size;
    for (int i = 0; i < addCount; ++i) {
        ShapeInstance* instance = added + i;
        if (instance) {
            __m128 column0 = DAT_143828620;
            __m128 column1 = DAT_143828630;
            __m128 column2 = DAT_143828640;
            __m128 column3 = DAT_143828650;
            instance->transform.columns[0].quad = column0;
            instance->transform.columns[1].quad = column1;
            instance->transform.columns[2].quad = column2;
            instance->transform.columns[3].quad = column3;
            instance->scale.quad = DAT_143828480;
            ReferencedObject** shapeSlot = &instance->shape;
            *shapeSlot = NULL;
            instance->shapeTag = 0xffff;
            instance->destructionTag = 0xffff;
            // The flags live in the low 24 bits of the first column's last lane.
            instance->transform.columns[0].lanes[3] = 0x3f000040;
            FUN_1416550c0(instance->padding, 0, sizeof(instance->padding));
        }
    }
    size = count;
}
}   // namespace f4m_141da5630

// @f4 0x141da5810
namespace f4m_141da5810 {
extern float DAT_142c4b1d0;

float FUN_141da5810()
{
    return DAT_142c4b1d0;
}
}   // namespace f4m_141da5810

// @f4 0x141da5820
namespace f4m_141da5820 {
extern float DAT_142c66a64;

float FUN_141da5820()
{
    return DAT_142c66a64;
}
}   // namespace f4m_141da5820

// @f4 0x141da5830
namespace f4m_141da5830 {
// FUN_141da5830: choose a bit mask for the given variant and, when requested,
// clear the reserved bit groups from it.
uint64_t FUN_141da5830(int index, bool filter)
{
    uint64_t mask = 0;
    switch (index)
    {
    case 0:
        mask = 0x20026636ULL;
        break;
    case 1:
        mask = 0x340000100ULL;
        break;
    }

    if (filter)
        return mask & 0xfffffffcfffffeffULL;
    return mask;
}
}   // namespace f4m_141da5830
