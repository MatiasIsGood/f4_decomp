// src/f4staging/f4blk_140f20000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x140f2c410
namespace f4m_140f2c410 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_140f2c410(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_140f2c410

// @f4 0x140f2c480
namespace f4m_140f2c480 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140f2c480(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140f2c480(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140f2c480

// @f4 0x140f2c4f0
namespace f4m_140f2c4f0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140f2c4f0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140f2c4f0

// @f4 0x140f2c570
namespace f4m_140f2c570 {
extern "C" uint32_t DAT_145ad3038;
extern "C" char DAT_145ad3030;
extern "C" void* DAT_142be5170;
extern "C" void FUN_141b41d40(void* self, const char* name);
extern "C" void FUN_142936bcc(void* self);

extern "C" void FUN_140f2c570(void* self)
{
    if ((DAT_145ad3038 & 1U) == 0) {
        DAT_145ad3038 |= 1U;
        FUN_141b41d40(&DAT_145ad3030, "IMovementSetSprinting");
        FUN_142936bcc(&DAT_142be5170);
    }
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(vtable[3]);
    fn(self, &DAT_145ad3030);
}
}   // namespace f4m_140f2c570

// @f4 0x140f2c630
namespace f4m_140f2c630 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_140f2c630(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140f2c630

// @f4 0x140f2c6c0
namespace f4m_140f2c6c0 {
// FUN_140f2c6c0: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void FUN_140f2c6c0(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x308];
    Entry* entries;
};

void ScatterTable::FUN_140f2c6c0(EntryCallback callback, bool release)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                callback(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (release)
        {
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_140f2c6c0

// @f4 0x140f2c770
namespace f4m_140f2c770 {
// FUN_140f2c770: loads an array from a stream: reads the element count (the stream's virtual at +0x20), sizes the
// array to it (FUN_140f30510) and reads each element in turn (FUN_140f2fae0). Always returns true. The stream, the
// array and its 8-byte elements are private stand-ins in own words.

struct Element
{
    uint8_t unknown000[0x8];
};

struct ElementArray
{
    void FUN_140f30510(uint32_t count);   // sizes the array

    Element* data;
};

class Stream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t* value);   // reads a 32-bit value

    bool FUN_140f2c770(ElementArray& array);
    void FUN_140f2fae0(Element* element);       // reads one element
};

bool Stream::FUN_140f2c770(ElementArray& array)
{
    uint32_t count;
    unknown020(&count);
    array.FUN_140f30510(count);
    for (uint32_t i = 0; i < count; ++i)
        FUN_140f2fae0(&array.data[i]);
    return true;
}
}   // namespace f4m_140f2c770

// @f4 0x140f2c7e0
namespace f4m_140f2c7e0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140f2c7e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_140f2c7e0(Source140f2c7e0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140f2c7e0

// @f4 0x140f2c8f0
namespace f4m_140f2c8f0 {
// src: reasoned
class Effect {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual int GetType();  // src: reasoned
};

// A BSTArray of effects.  src: reasoned
struct EffectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned
struct EffectUse {
    uint64_t unknown00[7];
    uint32_t unknown38;
    uint32_t effectIndex;
};

// A BSTArray of effect uses.  src: reasoned
struct EffectUseArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    // Destroys every element.  src: reasoned
    void Clear()
    {
        EffectUse* data = (EffectUse*)allocator.data;
        if (data) {
            uint32_t size = base.size;
            if (size) {
                for (size_t count = size; count; --count) {
                    FUN_1424891c0(data);
                    ++data;
                }
            }
            base.size = 0;
        }
    }

    static void FUN_1424891c0(EffectUse* use);
};

void FUN_140f2ff50(EffectArray* effects, uint32_t index, uint32_t count);
int FUN_142535840();

bool FUN_140f2c8f0(EffectArray* effects, int type, EffectUseArray* uses)
{
    bool removed = false;
    for (uint32_t i = 0; i < effects->base.size; ++i) {
        Effect* effect = ((Effect**)effects->allocator.data)[i];
        if (effect && effect->GetType() == type) {
            FUN_140f2ff50(effects, i, 1);
            for (uint32_t j = 0; j < uses->base.size; ++j) {
                uint32_t& index = ((EffectUse*)uses->allocator.data)[j].effectIndex;
                if (index > i)
                    --index;
            }
            --i;
            removed = true;
        }
    }
    if (type == FUN_142535840()) {
        uses->Clear();
        return true;
    }
    return removed;
}
}   // namespace f4m_140f2c8f0

// @f4 0x140f2ca30
namespace f4m_140f2ca30 {
struct InitializedOwner140f2ca30 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140f2ca30* FUN_140f2ca30(InitializedOwner140f2ca30* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140f2ca30

// @f4 0x140f2ca60
namespace f4m_140f2ca60 {
struct InitializedOwner140f2ca60 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140f2ca60* FUN_140f2ca60(InitializedOwner140f2ca60* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140f2ca60

// @f4 0x140f2ca90
namespace f4m_140f2ca90 {
struct InitializedOwner140f2ca90 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140f2ca90* FUN_140f2ca90(InitializedOwner140f2ca90* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140f2ca90

// @f4 0x140f2cac0
namespace f4m_140f2cac0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f2cac0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f2cac0

// @f4 0x140f2cae0
namespace f4m_140f2cae0 {
struct InitializedOwner140f2cae0 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner140f2cae0* FUN_140f2cae0(InitializedOwner140f2cae0* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_140f2cae0

// @f4 0x140f2cb10
namespace f4m_140f2cb10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140f2cb10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140f2cb10

// @f4 0x140f2cc30
namespace f4m_140f2cc30 {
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

void* FUN_140f2cc30(void* apArg1)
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
}   // namespace f4m_140f2cc30

// @f4 0x140f2ce80
namespace f4m_140f2ce80 {
uint64_t FUN_140f2ce80(uint64_t arg1, uint64_t arg2)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    _mm_store_ps(reinterpret_cast<float*>(arg1), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value3);
    const __m128 value5 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value5);
    const __m128 value7 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value7);
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x40));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x40), value9);
    const __m128 value11 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x50));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x50), value11);
    const __m128 value13 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x60));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x60), value13);
    const __m128 value15 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x70));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x70), value15);
    const __m128 value17 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x80));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x80), value17);
    const __m128 value19 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x90));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x90), value19);
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa0) = value21;
    const uint32_t value23 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa4) = value23;
    const uint32_t value25 = *reinterpret_cast<const uint32_t*>(arg2 + 0xa8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xa8) = value25;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0xac);
    *reinterpret_cast<uint32_t*>(arg1 + 0xac) = value27;
    const uint32_t value29 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb0) = value29;
    const uint32_t value31 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb4);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb4) = value31;
    const uint32_t value33 = *reinterpret_cast<const uint32_t*>(arg2 + 0xb8);
    *reinterpret_cast<uint32_t*>(arg1 + 0xb8) = value33;
    const uint32_t value35 = *reinterpret_cast<const uint32_t*>(arg2 + 0xbc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xbc) = value35;
    const uint32_t value37 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc0);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc0) = value37;
    const uint8_t value39 = *reinterpret_cast<const uint8_t*>(arg2 + 0xc4);
    *reinterpret_cast<uint8_t*>(arg1 + 0xc4) = static_cast<uint8_t>(static_cast<uint32_t>(value39));
    return arg1;
}
}   // namespace f4m_140f2ce80

// @f4 0x140f2cf60
namespace f4m_140f2cf60 {
extern "C" void FUN_140f2ce80(void* self, void* other);
extern "C" void FUN_141b41d70(void* self, const void* other);

extern "C" void* FUN_140f2cf60(void* self, void* other)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(other);
    FUN_140f2ce80(self, other);
    FUN_141b41d70(dst + 0xD0, src + 0xD0);
    *reinterpret_cast<uint32_t*>(dst + 0xD8) = *reinterpret_cast<uint32_t*>(src + 0xD8);
    return self;
}
}   // namespace f4m_140f2cf60

// @f4 0x140f2cfd0
namespace f4m_140f2cfd0 {
extern "C" void FUN_142488de0(void* self, void* other);

struct FUN_140f2cfd0_Struct {
    uint64_t unk00[6];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" FUN_140f2cfd0_Struct* FUN_140f2cfd0(FUN_140f2cfd0_Struct* self, FUN_140f2cfd0_Struct* other)
{
    FUN_142488de0(self, other);
    self->unk30 = other->unk30;
    self->unk34 = other->unk34;
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    return self;
}
}   // namespace f4m_140f2cfd0
