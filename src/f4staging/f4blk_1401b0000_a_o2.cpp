// src/f4staging/f4blk_1401b0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "MemoryManager.h"
#include <emmintrin.h>

// @f4 0x1401ba6c0
namespace f4m_1401ba6c0 {
extern "C" {
void FUN_1401bb220(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1401ba6c0(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                FUN_1401bb220(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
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
}   // namespace f4m_1401ba6c0

// @f4 0x1401ba780
namespace f4m_1401ba780 {
extern "C" void FUN_1401bb230(void* a, void* b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Elem_1401ba780 {
    uint32_t unk00;
    uint8_t unk04[0xc];
    uint8_t unk10[0x70];
    void* unk80;
};

struct Cls_1401ba780 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    Elem_1401ba780* unk20;
};

extern "C" void FUN_1401ba780(Cls_1401ba780* self)
{
    Elem_1401ba780* elem = self->unk20;
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk80 != nullptr) {
                    uint32_t v = elem->unk00;
                    uint32_t tmp = v;
                    FUN_1401bb230(&tmp, elem->unk10);
                    elem->unk80 = nullptr;
                }
                elem = reinterpret_cast<Elem_1401ba780*>(reinterpret_cast<uint8_t*>(elem) + 0x90);
            } while (count != 0);
        }
        Elem_1401ba780* block = self->unk20;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk20 = nullptr;
        self->unk0c = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
    self->unk0c = 0;
}
}   // namespace f4m_1401ba780

// @f4 0x1401ba8f0
namespace f4m_1401ba8f0 {
uint64_t FUN_1401ba8f0(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == arg1) {
        return arg1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    const float value4 = *reinterpret_cast<const float*>(arg2 + 0x1c);
    const float value5 = *reinterpret_cast<const float*>(arg2 + 0x18);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    *reinterpret_cast<float*>(arg1 + 0x14) = value6;
    *reinterpret_cast<float*>(arg1 + 0x18) = value5;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value4;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    const float value12 = *reinterpret_cast<const float*>(arg2 + 0x24);
    const float value13 = *reinterpret_cast<const float*>(arg2 + 0x28);
    const float value14 = *reinterpret_cast<const float*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value11;
    *reinterpret_cast<float*>(arg1 + 0x24) = value12;
    *reinterpret_cast<float*>(arg1 + 0x28) = value13;
    *reinterpret_cast<float*>(arg1 + 0x2c) = value14;
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    const float value20 = *reinterpret_cast<const float*>(arg2 + 0x34);
    const float value21 = *reinterpret_cast<const float*>(arg2 + 0x38);
    const float value22 = *reinterpret_cast<const float*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value19;
    *reinterpret_cast<float*>(arg1 + 0x34) = value20;
    *reinterpret_cast<float*>(arg1 + 0x38) = value21;
    *reinterpret_cast<float*>(arg1 + 0x3c) = value22;
    const uint32_t value27 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value27;
    const uint32_t value29 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value29;
    const uint32_t value31 = *reinterpret_cast<const uint32_t*>(arg2 + 0x48);
    *reinterpret_cast<uint32_t*>(arg1 + 0x48) = value31;
    const uint32_t value33 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4c) = value33;
    const uint32_t value35 = *reinterpret_cast<const uint32_t*>(arg2 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value35;
    const uint32_t value37 = *reinterpret_cast<const uint32_t*>(arg2 + 0x54);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value37;
    const uint32_t value39 = *reinterpret_cast<const uint32_t*>(arg2 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = value39;
    return arg1;
}
}   // namespace f4m_1401ba8f0

// @f4 0x1401ba9a0
namespace f4m_1401ba9a0 {
struct Object;
struct Entry;

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

struct Entry
{
    uint32_t unknown000;
    uint8_t unknown004[0xc];
    uint32_t unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
    float unknown034;
    float unknown038;
    float unknown03c;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
};

Object* FUN_1401ba9a0(Object* object, Entry* entry)
{
    float amount;
    float scale;
    float factor;

    object->unknown000 = entry->unknown000;
    amount = entry->unknown01c;
    scale = entry->unknown018;
    factor = entry->unknown014;
    object->unknown010 = entry->unknown010;
    object->unknown014 = factor;
    object->unknown018 = scale;
    object->unknown01c = amount;
    amount = entry->unknown024;
    scale = entry->unknown028;
    factor = entry->unknown02c;
    object->unknown020 = entry->unknown020;
    object->unknown024 = amount;
    object->unknown028 = scale;
    object->unknown02c = factor;
    amount = entry->unknown034;
    scale = entry->unknown038;
    factor = entry->unknown03c;
    object->unknown030 = entry->unknown030;
    object->unknown034 = amount;
    object->unknown038 = scale;
    object->unknown03c = factor;
    object->unknown040 = entry->unknown040;
    object->unknown044 = entry->unknown044;
    object->unknown048 = entry->unknown048;
    object->unknown04c = entry->unknown04c;
    object->unknown050 = entry->unknown050;
    object->unknown054 = entry->unknown054;
    return object;
}
}   // namespace f4m_1401ba9a0

// @f4 0x1401baa40
namespace f4m_1401baa40 {
// Does nothing (an empty override or callback).
void FUN_1401baa40()
{
}
}   // namespace f4m_1401baa40

// @f4 0x1401baa50
namespace f4m_1401baa50 {
// Does nothing (an empty override or callback).
void FUN_1401baa50()
{
}
}   // namespace f4m_1401baa50

// @f4 0x1401baa60
namespace f4m_1401baa60 {
struct DataBlock
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
};

extern "C" DataBlock* FUN_1401baa60(DataBlock* dest, DataBlock* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;

    return dest;
}
}   // namespace f4m_1401baa60

// @f4 0x1401baa90
namespace f4m_1401baa90 {
class NiObject {
public:
    bool FUN_1401baa90(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1401baa90(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1401baa90

// @f4 0x1401baaa0
namespace f4m_1401baaa0 {
class NiObject {
public:
    bool FUN_1401baaa0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1401baaa0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1401baaa0

// @f4 0x1401baab0
namespace f4m_1401baab0 {
struct Entry {
    char payload[0x20];
    void* marker;
};

struct Iterator {
    Entry* current;
    Entry* end;
};

Iterator* FUN_1401baab0(Iterator* iterator)
{
    do {
        ++iterator->current;
    } while (iterator->current < iterator->end && !iterator->current->marker);
    return iterator;
}
}   // namespace f4m_1401baab0

// @f4 0x1401baad0
namespace f4m_1401baad0 {
struct Element
{
    uint8_t unknown000[0x80];
    uint64_t unknown080;
    uint8_t unknown088[8];
};

struct Container
{
    Element* current;
    Element* end;
};

Container* FUN_1401baad0(Container* object)
{
    Element* end = object->end;
    do
    {
        object->current += 1;
    } while (object->current < end && object->current->unknown080 == 0);
    return object;
}
}   // namespace f4m_1401baad0

// @f4 0x1401bab00
namespace f4m_1401bab00 {
// Always true (a trivial override).
bool FUN_1401bab00()
{
    return true;
}
}   // namespace f4m_1401bab00

// @f4 0x1401bab10
namespace f4m_1401bab10 {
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

void* FUN_1401bab10(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1401bab10

// @f4 0x1401bab60
namespace f4m_1401bab60 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1401bab60 {
    uint8_t unk00[0x80];
    void* ptr80;
};

extern "C" Cls_1401bab60* FUN_1401bab60(Cls_1401bab60* self, uint32_t flags)
{
    self->ptr80 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1401bab60

// @f4 0x1401babb0
namespace f4m_1401babb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x30];
};

struct Member58
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
	Member58 k58;
};
extern void* DAT_142c5d028[];
void FUN_1401b8b50(Object* apThis);
void FUN_1401ba780(void* apThis);
void FUN_1401ba6c0(void* apThis);
void FUN_140152030(Object* apThis);

Object* FUN_1401babb0(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c5d028;
	FUN_1401b8b50(apThis);
	FUN_1401ba780(&apThis->k58);
	FUN_1401ba6c0(&apThis->k28);
	FUN_140152030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1401babb0

// @f4 0x1401bac30
namespace f4m_1401bac30 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 40-byte element stride.
void* Allocate40ByteEntries(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 40, 0, false);
}
}   // namespace f4m_1401bac30

// @f4 0x1401bac80
namespace f4m_1401bac80 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: memory manager allocation with a 144-byte element stride.
void* Allocate144ByteEntries(void*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, static_cast<size_t>(count) * 144, 0, false);
}
}   // namespace f4m_1401bac80

// @f4 0x1401bad90
namespace f4m_1401bad90 {
void FUN_1401bad90(uint32_t *argument1,uint64_t argument2,uint32_t *argument3,uint32_t *argument4)



{

  if (argument1 != (uint32_t *)0x0) {

    *argument1 = *argument3;

    argument1[1] = *argument4;

    argument1[2] = argument4[1];

    argument1[3] = argument4[2];

    argument1[4] = argument4[3];

    argument1[5] = argument4[4];

    argument1[6] = argument4[5];

    *(uint64_t *)(argument1 + 8) = argument2;

  }

  return;

}
}   // namespace f4m_1401bad90

// @f4 0x1401badd0
namespace f4m_1401badd0 {
void FUN_1401badd0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (arg1 == 0) {
        return;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value3;
    const __m128 value5 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value5);
    const __m128 value7 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value7);
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg4 + 0x30));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x40), value9);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg4 + 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x80) = arg2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = value11;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg4 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x54) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg4 + 0x48);
    *reinterpret_cast<uint32_t*>(arg1 + 0x58) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg4 + 0x4c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x5c) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg4 + 0x50);
    *reinterpret_cast<uint32_t*>(arg1 + 0x60) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg4 + 0x54);
    *reinterpret_cast<uint32_t*>(arg1 + 0x64) = value22;
    const uint32_t value24 = *reinterpret_cast<const uint32_t*>(arg4 + 0x60);
    *reinterpret_cast<uint32_t*>(arg1 + 0x70) = value24;
    return;
}
}   // namespace f4m_1401badd0

// @f4 0x1401bae40
namespace f4m_1401bae40 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401bae40(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401bae40

// @f4 0x1401bae80
namespace f4m_1401bae80 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401bae80(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401bae80

// @f4 0x1401baf40
namespace f4m_1401baf40 {
// FUN_1401baf40: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b107a0(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_1401baf40
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_1401b98e0(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_1401baf40
{
	void*           vtbl;   // 00
	Table_1401baf40 table;  // 08

	void FUN_1401baf40(const uint32_t& a_key, void* a_value);
};
void Owner_1401baf40::FUN_1401baf40(const uint32_t& a_key, void* a_value)
{
	Table_1401baf40* t = &table;
	uint32_t hash;
	FUN_141b107a0(&hash, a_key, 0);
	t->FUN_1401b98e0(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_1401baf40

// @f4 0x1401bafa0
namespace f4m_1401bafa0 {
// One entry of the bucket chain.  src: reasoned name
struct HashEntry {
    uint32_t key;       // +0
    char pad004[0x1c];
    HashEntry* next;    // +0x20
};

// Table that keeps the bucket chains.  src: reasoned name
struct HashTable {
    char pad000[4];
    uint32_t mask;      // +4
    char pad008[8];
    HashEntry* sentinel;    // +0x10
};

// Finds the entry with the given key, walking the bucket chain.  src: reasoned name
HashEntry* FUN_1401bafa0(HashTable* self, char* buckets, uint32_t hash, uint32_t* key)
{
    HashEntry* result = 0;
    if (buckets) {
        uint32_t mask = self->mask - 1;
        HashEntry* entry = (HashEntry*)(buckets + (uint64_t)(mask & hash) * 0x28);
        if (entry && entry->next) {
            uint32_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != self->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1401bafa0
