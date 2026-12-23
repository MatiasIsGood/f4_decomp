// src/f4staging/f4blk_1400a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400a8150
namespace f4m_1400a8150 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1400a8150(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1400a8150

// @f4 0x1400a81a0
namespace f4m_1400a81a0 {
struct ScrapBlock
{
    char pad00[0x20];
    ScrapBlock* next;
    char pad28[0x40];
    uint32_t used;
};

struct ScrapBlockPool
{
    void* base;
    uint32_t count;
    uint32_t alignment;
    ScrapBlock* head;
    ScrapBlock* tail;
};

void FUN_141b13830(ScrapBlockPool* pool);
ScrapBlock* FUN_141b138a0(ScrapBlockPool* pool, uint32_t size);

// src: reasoned name (initialises the pool and allocates its first block)
ScrapBlockPool* InitScrapBlockPool(ScrapBlockPool* pool)
{
    FUN_141b13830(pool);
    pool->alignment = 8;
    pool->count = 0;
    pool->head = 0;
    pool->tail = 0;
    ScrapBlock* block = FUN_141b138a0(pool, 0x80);
    block->used = 0;
    block->next = 0;
    pool->head = block;
    return pool;
}
}   // namespace f4m_1400a81a0

// @f4 0x1400a81f0
namespace f4m_1400a81f0 {
void FUN_1400a8400(void* apThis);

void* FUN_1400a81f0(void* apThis)
{
	FUN_1400a8400(apThis);
	return apThis;
}
}   // namespace f4m_1400a81f0

// @f4 0x1400a8250
namespace f4m_1400a8250 {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void FUN_1400a8400(uint8_t* data);

Object* FUN_1400a8250(Object* object)
{
    FUN_1400a8400(&object->unknown008);
    return object;
}
}   // namespace f4m_1400a8250

// @f4 0x1400a82b0
namespace f4m_1400a82b0 {
extern "C" void FUN_1400a8400(void* p);
void* FUN_1400a82b0(void* self) { FUN_1400a8400((char*)self + 8); return self; }
}   // namespace f4m_1400a82b0

// @f4 0x1400a82f0
namespace f4m_1400a82f0 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1400a82f0(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1400a82f0

// @f4 0x1400a8360
namespace f4m_1400a8360 {
void FUN_1400a8400(void* apThis);

void* FUN_1400a8360(void* apThis)
{
	FUN_1400a8400(apThis);
	return apThis;
}
}   // namespace f4m_1400a8360

// @f4 0x1400a8380
namespace f4m_1400a8380 {
void FUN_1400a84e0(void* apThis);

void* FUN_1400a8380(void* apThis)
{
	FUN_1400a84e0(apThis);
	return apThis;
}
}   // namespace f4m_1400a8380

// @f4 0x1400a8400
namespace f4m_1400a8400 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1436cdad4;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void* heap, int* state);
extern void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* FUN_1400a8400(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436cdad4);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(FUN_141b0efd0(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_1400a8400

// @f4 0x1400a84e0
namespace f4m_1400a84e0 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1436d13e4;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void* heap, int* state);
extern void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* FUN_1400a84e0(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436d13e4);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(FUN_141b0efd0(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_1400a84e0

// @f4 0x1400a8790
namespace f4m_1400a8790 {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_1400a8790(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_1400a8790

// @f4 0x1400a87e0
namespace f4m_1400a87e0 {
extern "C" void FUN_1400a84e0(void* p);
void* FUN_1400a87e0(void* self) { FUN_1400a84e0((char*)self + 8); return self; }
}   // namespace f4m_1400a87e0

// @f4 0x1400a8820
namespace f4m_1400a8820 {
extern "C" void FUN_1400a84e0(void* p);
void* FUN_1400a8820(void* self) { FUN_1400a84e0((char*)self + 8); return self; }
}   // namespace f4m_1400a8820

// @f4 0x1400a8870
namespace f4m_1400a8870 {
extern "C" void FUN_141b10d00(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x10]; };
S* FUN_1400a8870(S* self) { self->f0 = 0x80000000u; FUN_141b10d00((char*)self + 0x10); return self; }
}   // namespace f4m_1400a8870

// @f4 0x1400a88a0
namespace f4m_1400a88a0 {
extern "C" void FUN_141b10d00(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x78]; };
S* FUN_1400a88a0(S* self) { self->f0 = 0x80000000u; FUN_141b10d00((char*)self + 0x78); return self; }
}   // namespace f4m_1400a88a0

// @f4 0x1400a88d0
namespace f4m_1400a88d0 {
extern "C" void FUN_141b10d00(void* p);
struct S { uint32_t f0; char pad[4]; char field[0x10]; };
S* FUN_1400a88d0(S* self) { self->f0 = 0x80000000u; FUN_141b10d00((char*)self + 0x10); return self; }
}   // namespace f4m_1400a88d0

// @f4 0x1400a8bb0
namespace f4m_1400a8bb0 {
struct Member10
{
	char data[0x8];
};

struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	Member18 k18;
	unsigned __int64 u20;
	unsigned char u28;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);
void FUN_141b41ca0(void* apThis);

Object* FUN_1400a8bb0(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	FUN_141b41ca0(&apThis->k18);
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1400a8bb0

// @f4 0x1400a8c70
namespace f4m_1400a8c70 {
// src: RTTI (class key ??_R0?AVExtraActorValueStorage@@@8 and vtable ??_7ExtraActorValueStorage@@6B@)

extern "C" void FUN_140e25a20(void* object);

struct ExtraActorValueStorageData {
    uint8_t storage[0x80];
};

struct StorageBase {
    virtual void interfaceMethod() = 0;
    void* m_owner;
    uint16_t m_count;
    uint8_t m_flags;

    StorageBase() : m_owner(nullptr), m_count(0), m_flags(0xc2) {}
};

class ExtraActorValueStorage : public StorageBase {
public:
    ExtraActorValueStorage();

    void interfaceMethod() override {}

private:
    ExtraActorValueStorageData m_values;
};

ExtraActorValueStorage::ExtraActorValueStorage() {
    FUN_140e25a20(&m_values);
}
}   // namespace f4m_1400a8c70

// @f4 0x1400a8e10
namespace f4m_1400a8e10 {
struct Object;

struct Member18_Object
{
	char data[0x10];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Member18_Object k18;
	Member28_Object k28;
	unsigned int u30;
};

extern void* DAT_142c527a8[];
void FUN_141b10fd0(void*);
void FUN_141b10d00(void*);
void FUN_1400b6710(void*, unsigned int);

Object* FUN_1400a8e10(Object* apThis, unsigned int auiArg1)
{
	apThis->u12 = 0x98;
	apThis->pVtable = DAT_142c527a8;
	apThis->u8 = 0;
	apThis->u10 = 0;
	FUN_141b10fd0(&apThis->k18);
	FUN_141b10d00(&apThis->k28);
	apThis->u30 = 0;
	FUN_1400b6710(&apThis->k18, (unsigned int)auiArg1);
	return apThis;
}
}   // namespace f4m_1400a8e10

// @f4 0x1400a8f20
namespace f4m_1400a8f20 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned short u10;
	unsigned char u12;
	char pad13[0x5];
	Member18 k18;
};
extern void* DAT_142c52888[];
void FUN_140169080(void* apThis);

Object* FUN_1400a8f20(Object* apThis)
{
	apThis->u12 = 0xa6;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->pVtable = DAT_142c52888;
	FUN_140169080(&apThis->k18);
	return apThis;
}
}   // namespace f4m_1400a8f20
