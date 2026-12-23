// src/f4staging/f4blk_1425a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1425a6000
namespace f4m_1425a6000 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a6000(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6000

// @f4 0x1425a6010
namespace f4m_1425a6010 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a6010(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6010

// @f4 0x1425a6020
namespace f4m_1425a6020 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a6020(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6020

// @f4 0x1425a6030
namespace f4m_1425a6030 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a6030(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6030

// @f4 0x1425a6040
namespace f4m_1425a6040 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a6040(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6040

// @f4 0x1425a6050
namespace f4m_1425a6050 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a6050(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6050

// @f4 0x1425a6060
namespace f4m_1425a6060 {
// Private stand-in (Q5 debt): counter cell paired with a link.
struct CountedCell25a4 {
    unsigned int count;             // 0x00
    unsigned int pad04;             // 0x04
    void* link;                     // 0x08
};

// Initializes the cell from a source count and a fresh link.
CountedCell25a4* FUN_1425a6060(CountedCell25a4* self,
                               const CountedCell25a4* source,
                               void* link)
{
    unsigned int incoming = source->count;
    self->link = link;
    self->count = incoming;
    return self;
}
}   // namespace f4m_1425a6060

// @f4 0x1425a6070
namespace f4m_1425a6070 {
extern char DAT_1438b09a4;

void* FUN_1425a6070(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_1438b09a4;
    *(uint64_t*)((uint8_t*)rcx + 0x3020) = 0;
    return rcx;
}
}   // namespace f4m_1425a6070

// @f4 0x1425a6090
namespace f4m_1425a6090 {
// src: the offsets, widths and order are the machine code of the function itself.
extern char DAT_1438b09a8;

#pragma pack(push, 1)
struct Target
{
    char         gap_000[12];
    uint64_t     field_00c;
    uint32_t     field_014;
    const void*  field_018;
    char         gap_020[12288];
    uint64_t     field_3020;
};
#pragma pack(pop)

Target* FUN_1425a6090(Target* self)
{
    self->field_00c = 0;
    self->field_014 = 0;
    self->field_018 = &DAT_1438b09a8;
    self->field_3020 = 0;

    return self;
}
}   // namespace f4m_1425a6090

// @f4 0x1425a60b0
namespace f4m_1425a60b0 {
extern char DAT_1438b09a4;

void* FUN_1425a60b0(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_1438b09a4;
    *(uint64_t*)((uint8_t*)rcx + 0x3020) = 0;
    return rcx;
}
}   // namespace f4m_1425a60b0

// @f4 0x1425a60d0
namespace f4m_1425a60d0 {
extern char DAT_1438b09a8;

#pragma pack(push, 4)
struct FUN_1425a60d0_Buffer {
    char unknown0[0xc];
    uint64_t first;
    uint32_t second;
    void* table;
    char unknown20[0x3000];
    uint64_t last;

    FUN_1425a60d0_Buffer* FUN_1425a60d0();
};
#pragma pack(pop)

// Resets the buffer header: clears the counters and points the table at the shared empty table.
FUN_1425a60d0_Buffer* FUN_1425a60d0_Buffer::FUN_1425a60d0()
{
    first = 0;
    second = 0;
    table = &DAT_1438b09a8;
    last = 0;
    return this;
}
}   // namespace f4m_1425a60d0

// @f4 0x1425a60f0
namespace f4m_1425a60f0 {
extern char DAT_1438b09a4;

void* FUN_1425a60f0(void* obj)
{
    *(uint64_t*)((uint8_t*)obj + 0x04) = 0;
    *(uint32_t*)((uint8_t*)obj + 0x0c) = 0;
    *(void**)((uint8_t*)obj + 0x10) = (void*)&DAT_1438b09a4;
    *(uint64_t*)((uint8_t*)obj + 0x3018) = 0;
    return obj;
}
}   // namespace f4m_1425a60f0

// @f4 0x1425a6110
namespace f4m_1425a6110 {
// src: reasoned name
// Clears the bookkeeping words of a fresh 0x3020-byte data block and tags it with the shared descriptor, then
// hands the block back.

extern char DAT_1438b09a8;

struct LargeBlock
{
    uint32_t    unknown_00;
    uint32_t    unknown_04;
    uint32_t    unknown_08;
    uint32_t    unknown_0c;
    const void* descriptor;
    char        unknown_18[0x3000];
    uint64_t    unknown_3018;
};

LargeBlock* FUN_1425a6110(LargeBlock* block)
{
    block->unknown_04 = 0;
    block->unknown_08 = 0;
    block->unknown_0c = 0;
    block->descriptor = &DAT_1438b09a8;
    block->unknown_3018 = 0;

    return block;
}
}   // namespace f4m_1425a6110

// @f4 0x1425a6130
namespace f4m_1425a6130 {
struct ScatterEntry
{
    uint64_t unk00;
    void* next;
};

extern ScatterEntry DAT_1438b09a4;

struct FixedScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    uint8_t storage[0x3000];
    ScatterEntry* entries;

    FixedScatterTable* FUN_1425a6130();
};

FixedScatterTable* FixedScatterTable::FUN_1425a6130()
{
    capacity = 0;
    freeCount = 0;
    lastFree = 0;
    sentinel = &DAT_1438b09a4;
    entries = 0;
    return this;
}
}   // namespace f4m_1425a6130

// @f4 0x1425a6150
namespace f4m_1425a6150 {
extern char DAT_1438b09a8;

struct LargeBlock
{
    uint32_t    unknown_00;
    uint32_t    unknown_04;
    uint32_t    unknown_08;
    uint32_t    unknown_0c;
    const void* descriptor;
    char        unknown_18[0x3000];
    uint64_t    unknown_3018;
};

LargeBlock* FUN_1425a6150(LargeBlock* block)
{
    block->unknown_04 = 0;
    block->unknown_08 = 0;
    block->unknown_0c = 0;
    block->descriptor = &DAT_1438b09a8;
    block->unknown_3018 = 0;

    return block;
}
}   // namespace f4m_1425a6150

// @f4 0x1425a6170
namespace f4m_1425a6170 {
// Returns its argument unchanged.
void* FUN_1425a6170(void* object)
{
    return object;
}
}   // namespace f4m_1425a6170

// @f4 0x1425a6180
namespace f4m_1425a6180 {
void* FUN_1425a6180(void* value)
{
    return value;
}
}   // namespace f4m_1425a6180

// @f4 0x1425a6190
namespace f4m_1425a6190 {
extern "C" void* FUN_1425a6190(void* dest, void* src, uint32_t* val)
{
    *reinterpret_cast<uint64_t*>(dest) = *reinterpret_cast<uint64_t*>(src);
    *reinterpret_cast<uint32_t*>((uint8_t*)dest + 8) = *val;

    return dest;
}
}   // namespace f4m_1425a6190

// @f4 0x1425a61a0
namespace f4m_1425a61a0 {
// src: REASONED initializes two fields from separate caller-provided inputs.
uint8_t* CopyInputsToDwordAt0AndQwordAt8_1425a61a0(uint8_t* fields, const uint32_t* first, const uint64_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    *reinterpret_cast<uint64_t*>(fields + 8) = second[0];
    return fields;
}
}   // namespace f4m_1425a61a0

// @f4 0x1425a61b0
namespace f4m_1425a61b0 {
struct Arg2;
struct Object;
struct Arg3;

struct Arg2
{
	unsigned __int64 u0;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

struct Arg3
{
	unsigned int u0;
};



Object* FUN_1425a61b0(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3)
{
	apThis->u0 = apArg2->u0;
	unsigned int v0 = apArg3->u0;
	apThis->u10 = auiArg1;
	apThis->u8 = v0;
	return apThis;
}
}   // namespace f4m_1425a61b0

// @f4 0x1425a61d0
namespace f4m_1425a61d0 {
// src: REASONED initializes one value field and the fields supplied through both input pointers.
uint8_t* InitializeThreeInputsAt0And10And8_1425a61d0(uint8_t* fields, uintptr_t value, const uint32_t* first, const uintptr_t* second) {
    *reinterpret_cast<uint32_t*>(fields + 0) = first[0];
    const uintptr_t extra = second[0];
    *reinterpret_cast<uint64_t*>(fields + 16) = value;
    *reinterpret_cast<uint64_t*>(fields + 8) = extra;
    return fields;
}
}   // namespace f4m_1425a61d0

// @f4 0x1425a61f0
namespace f4m_1425a61f0 {
extern char DAT_1438b09a4;

struct Thing_1425a61f0
{
    uint32_t pad0;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char* ptr;
};

Thing_1425a61f0* FUN_1425a61f0(Thing_1425a61f0* self)
{
    self->a = self->b = 0;
    self->c = 0;
    self->ptr = &DAT_1438b09a4;
    return self;
}
}   // namespace f4m_1425a61f0

// @f4 0x1425a6210
namespace f4m_1425a6210 {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x4];
	unsigned __int64 u4;
	unsigned int uc;
	void** pVtable10;
};
#pragma pack(pop)
extern void* DAT_1438b09a8[];

Object* FUN_1425a6210(Object* apThis)
{
	apThis->u4 = 0;
	apThis->uc = 0;
	apThis->pVtable10 = DAT_1438b09a8;
	return apThis;
}
}   // namespace f4m_1425a6210

// @f4 0x1425a6230
namespace f4m_1425a6230 {
extern const char DAT_1438b09a4[];

// Reasoned: constructor; empty buffer with the default name.
struct FUN_1425a6230_Buffer
{
    FUN_1425a6230_Buffer* FUN_1425a6230();

    uint8_t  unk00[0xc];
    uint32_t    a;    // 0x0c
    uint32_t    b;    // 0x10
    uint32_t    c;    // 0x14
    const char* name; // 0x18
    uint8_t unk20[0x3000];
    void*       data; // 0x3020
};

FUN_1425a6230_Buffer* FUN_1425a6230_Buffer::FUN_1425a6230()
{

    a = 0;
    name = DAT_1438b09a4;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace f4m_1425a6230

// @f4 0x1425a6250
namespace f4m_1425a6250 {
extern const char DAT_1438b09a8[];

// Reasoned: constructor; empty buffer with the default name.
struct FUN_1425a6250_Buffer
{
    FUN_1425a6250_Buffer* FUN_1425a6250();

    uint8_t  unk00[0xc];
    uint32_t    a;    // 0x0c
    uint32_t    b;    // 0x10
    uint32_t    c;    // 0x14
    const char* name; // 0x18
    uint8_t unk20[0x3000];
    void*       data; // 0x3020
};

FUN_1425a6250_Buffer* FUN_1425a6250_Buffer::FUN_1425a6250()
{
    a = 0;
    name = DAT_1438b09a8;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace f4m_1425a6250

// @f4 0x1425a6270
namespace f4m_1425a6270 {
extern const char DAT_1438b09a4[];

// Reasoned: constructor; empty buffer with the default name.
struct FUN_1425a6270_Buffer
{
    FUN_1425a6270_Buffer* FUN_1425a6270();

    uint32_t unk00;
    uint32_t    a;    // 0x04
    uint32_t    b;    // 0x08
    uint32_t    c;    // 0x0c
    const char* name; // 0x10
    uint8_t unk18[0x3000];
    void*       data; // 0x3018
};

FUN_1425a6270_Buffer* FUN_1425a6270_Buffer::FUN_1425a6270()
{
    a = 0;
    name = DAT_1438b09a4;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace f4m_1425a6270

// @f4 0x1425a6290
namespace f4m_1425a6290 {
extern const char DAT_1438b09a8[];

// Reasoned: constructor; empty buffer with the default name.
struct FUN_1425a6290_Buffer
{
    FUN_1425a6290_Buffer* FUN_1425a6290();

    uint32_t unk00;
    uint32_t    a;    // 0x04
    uint32_t    b;    // 0x08
    uint32_t    c;    // 0x0c
    const char* name; // 0x10
    uint8_t unk18[0x3000];
    void*       data; // 0x3018
};

FUN_1425a6290_Buffer* FUN_1425a6290_Buffer::FUN_1425a6290()
{
    a = 0;
    name = DAT_1438b09a8;
    b = 0;
    c = 0;
    data = NULL;
    return this;
}
}   // namespace f4m_1425a6290

// @f4 0x1425a62b0
namespace f4m_1425a62b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a6310(void*);

void FUN_1425a62b0(Object* apArg1)
{
    FUN_1425a6310(&apArg1->m8);
}
}   // namespace f4m_1425a62b0

// @f4 0x1425a62c0
namespace f4m_1425a62c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a63a0(void*);

void FUN_1425a62c0(Object* apArg1)
{
    FUN_1425a63a0(&apArg1->m8);
}
}   // namespace f4m_1425a62c0

// @f4 0x1425a62d0
namespace f4m_1425a62d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a6310(void*);

void FUN_1425a62d0(Object* apArg1)
{
    FUN_1425a6310(&apArg1->m8);
}
}   // namespace f4m_1425a62d0

// @f4 0x1425a62e0
namespace f4m_1425a62e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a63a0(void*);

void FUN_1425a62e0(Object* apArg1)
{
    FUN_1425a63a0(&apArg1->m8);
}
}   // namespace f4m_1425a62e0

// @f4 0x1425a62f0
namespace f4m_1425a62f0 {
void FUN_1425a6310();

void FUN_1425a62f0(void)
{
    FUN_1425a6310();
    return;
}
}   // namespace f4m_1425a62f0

// @f4 0x1425a6300
namespace f4m_1425a6300 {
void FUN_1425a63a0();

void FUN_1425a6300(void)
{
    FUN_1425a63a0();
    return;
}
}   // namespace f4m_1425a6300

// @f4 0x1425a6310
namespace f4m_1425a6310 {
struct InlineScatterBucket1425a6310 {
    uintptr_t key;
    uintptr_t value;
    InlineScatterBucket1425a6310* next;
};

struct InlineScatterTable5121425a6310 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    InlineScatterBucket1425a6310* chainEnd;
    InlineScatterBucket1425a6310 localBuckets[512];
    InlineScatterBucket1425a6310* buckets;
};

void FUN_1425a6a30(uintptr_t* key, uintptr_t* value);

// src: reasoned name from destroying occupied buckets and resetting the inline scatter table.
void ClearInlineScatterTable512_1425a6310(InlineScatterTable5121425a6310* table)
{
    InlineScatterBucket1425a6310* bucket = table->buckets;
    if (bucket) {
        uint32_t remaining = table->capacity;
        while (remaining != 0) {
            --remaining;
            if (bucket->next) {
                FUN_1425a6a30(&bucket->key, &bucket->value);
                bucket->next = nullptr;
            }
            ++bucket;
        }
        table->capacity = 0;
        table->freeCount = 0;
        table->buckets = nullptr;
    } else {
        table->capacity = 0;
        table->freeCount = 0;
    }
    table->nextFree = 0;
}
}   // namespace f4m_1425a6310

// @f4 0x1425a63a0
namespace f4m_1425a63a0 {
struct InlineScatterBucket {
    uintptr_t key;
    uintptr_t value;
    InlineScatterBucket* next;
};

struct InlineScatterTable512 {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    InlineScatterBucket* chainEnd;
    InlineScatterBucket localBuckets[512];
    InlineScatterBucket* buckets;
};

void FUN_1425a6a40(uintptr_t* key, uintptr_t* value);

// src: reasoned name from destroying occupied buckets and resetting the inline scatter table.
void ClearInlineScatterTable512(InlineScatterTable512* table)
{
    InlineScatterBucket* bucket = table->buckets;
    if (bucket) {
        uint32_t remaining = table->capacity;
        while (remaining != 0) {
            --remaining;
            if (bucket->next) {
                FUN_1425a6a40(&bucket->key, &bucket->value);
                bucket->next = nullptr;
            }
            ++bucket;
        }
        table->capacity = 0;
        table->freeCount = 0;
        table->buckets = nullptr;
    } else {
        table->capacity = 0;
        table->freeCount = 0;
    }
    table->nextFree = 0;
}
}   // namespace f4m_1425a63a0

// @f4 0x1425a64f0
namespace f4m_1425a64f0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_1425a64f0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1425a64f0

// @f4 0x1425a6540
namespace f4m_1425a6540 {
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

void* FUN_1425a6540(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425a6540

// @f4 0x1425a6630
namespace f4m_1425a6630 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a6710(void*);

void FUN_1425a6630(Object* apArg1)
{
    FUN_1425a6710(&apArg1->m8);
}
}   // namespace f4m_1425a6630

// @f4 0x1425a6640
namespace f4m_1425a6640 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a67b0(void*);

void FUN_1425a6640(Object* apArg1)
{
    FUN_1425a67b0(&apArg1->m8);
}
}   // namespace f4m_1425a6640

// @f4 0x1425a6650
namespace f4m_1425a6650 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1425a6650(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1425a6650(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1425a6650

// @f4 0x1425a66b0
namespace f4m_1425a66b0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1425a66b0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1425a66b0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1425a66b0

// @f4 0x1425a6710
namespace f4m_1425a6710 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1425a6710 { uint64_t key; uint32_t value; Entry_1425a6710* next; };

struct Table_1425a6710 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1425a6710* sentinel;
    uint8_t pad18[0x3000];
    Entry_1425a6710* entries;

    __forceinline Entry_1425a6710* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1425a6710* result = 0;
        if (entries) {
            Entry_1425a6710* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet_1425a6710(Table_1425a6710* table, const uint64_t& key, uint32_t& value)
{
    Entry_1425a6710* entry = table->find(key);
    bool found = entry != 0;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1425a6710

// @f4 0x1425a67b0
namespace f4m_1425a67b0 {
// One 0x18-byte slot of the table: the key, the value, and the chain link
// (a slot is in use only while the link is set).  src: reasoned name
// (the table's clear loop destroys the value of every slot with a set link)
struct ScatterEntry {
    uint32_t m_key;         // 0x00
    uint32_t m_pad04;       // 0x04
    void* m_pValue;         // 0x08
    ScatterEntry* m_pNext;  // 0x10
};

// The scatter table: the slot count and the slot block.  src: reasoned name
// (clear loop: count at 4, block pointer at 0x3018)
struct ScatterTable {
    uint32_t m_size;          // 0x0000
    uint32_t m_count;         // 0x0004
    uint8_t m_pad08[0x08];    // 0x0008
    ScatterEntry* m_pEnd;     // 0x0010
    uint8_t m_pad18[0x3000];  // 0x0018
    ScatterEntry* m_pSlots;   // 0x3018
};

extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Reports whether the slot was found and copies its value out.
// src: reasoned name (the caller's results are read through the out pointer)
static inline bool StoreValue(ScatterEntry* entry, void** out)
{
    bool found = entry != NULL;
    if (found)
        *out = entry->m_pValue;
    return found;
}

// Looks the key up in the scatter table.  src: reasoned name
bool FUN_1425a67b0(ScatterTable* self, uint32_t* key, void** out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    ScatterEntry* found = NULL;
    ScatterEntry* slot = self->m_pSlots;
    if (slot != NULL) {
        size_t index = (size_t)(self->m_count - 1) & (size_t)hash;
        slot = &slot[index];
        if (slot != NULL && slot->m_pNext != NULL) {
            uint32_t wanted = *key;
            do {
                if (slot->m_key == wanted) {
                    found = slot;
                    break;
                }
                slot = slot->m_pNext;
            } while (slot != NULL && slot != self->m_pEnd);
        }
    }
    return StoreValue(found, out);
}
}   // namespace f4m_1425a67b0

// @f4 0x1425a6850
namespace f4m_1425a6850 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_1425a6850(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_1425a6850(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1425a6850

// @f4 0x1425a68b0
namespace f4m_1425a68b0 {
// BSTScatterTableEntry: pNext at 0x10, 24 bytes total // src: PDB 1.10.155
struct ScatterEntry
{
    void* key;             // 0x00
    void* value;           // 0x08
    ScatterEntry* pNext;   // 0x10
};

// BSTScatterTableKernel: gap0@0 (1 byte), uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10 // src: PDB 1.10.155
struct ScatterKernel
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* FUN_1425a68b0(ScatterEntry* apTable);
};

// BSTScatterTableKernel<...>::GetNewEntry  // src: PDB 1.10.155
ScatterEntry* ScatterKernel::FUN_1425a68b0(ScatterEntry* apTable)
{
    unsigned int freeCount = uiFree;
    ScatterEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & mask;
            if (apTable[uiLastFree].pNext == nullptr)
                result = &apTable[uiLastFree];
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1425a68b0

// @f4 0x1425a6910
namespace f4m_1425a6910 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_1425a6910(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1425a6910

// @f4 0x1425a6930
namespace f4m_1425a6930 {
void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

uint32_t FUN_1425a6930(void* self, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    return hash;
}
}   // namespace f4m_1425a6930

// @f4 0x1425a6a30
namespace f4m_1425a6a30 {
// Does nothing (an empty override or callback).
void FUN_1425a6a30()
{
}
}   // namespace f4m_1425a6a30

// @f4 0x1425a6a40
namespace f4m_1425a6a40 {
// Does nothing (an empty override or callback).
void FUN_1425a6a40()
{
}
}   // namespace f4m_1425a6a40

// @f4 0x1425a6a50
namespace f4m_1425a6a50 {
void* FUN_1425a6a50(void* value)
{
    return value;
}
}   // namespace f4m_1425a6a50

// @f4 0x1425a6a60
namespace f4m_1425a6a60 {
void* FUN_1425a6a60(void* value)
{
    return value;
}
}   // namespace f4m_1425a6a60

// @f4 0x1425a6a70
namespace f4m_1425a6a70 {
// Returns its argument unchanged.
void* FUN_1425a6a70(void* object)
{
    return object;
}
}   // namespace f4m_1425a6a70

// @f4 0x1425a6a80
namespace f4m_1425a6a80 {
void* FUN_1425a6a80(void* value)
{
    return value;
}
}   // namespace f4m_1425a6a80

// @f4 0x1425a6a90
namespace f4m_1425a6a90 {
extern char DAT_1438b09a4;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1425a6a90() const;
};

const void* BGSProcedureRangeExecState::FUN_1425a6a90() const
{
    return &DAT_1438b09a4;
}
}   // namespace f4m_1425a6a90

// @f4 0x1425a6aa0
namespace f4m_1425a6aa0 {
extern char DAT_1438b09a8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_1425a6aa0() const;
};

const void* BGSProcedureRangeExecState::FUN_1425a6aa0() const
{
    return &DAT_1438b09a8;
}
}   // namespace f4m_1425a6aa0

// @f4 0x1425a6ab0
namespace f4m_1425a6ab0 {
// A block whose second pointer slot sits at offset 0x08.
struct OwnedBlockC {
    void* unk00;
    void* unk08;
};

// Returns the address of the block's pointer slot at 0x08.
void** FUN_1425a6ab0(OwnedBlockC* self)
{
    return &self->unk08;
}
}   // namespace f4m_1425a6ab0

// @f4 0x1425a6ac0
namespace f4m_1425a6ac0 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct Accessor_1425a6ac0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** FUN_1425a6ac0(Accessor_1425a6ac0* self) {
    return &self->m_value;
}
}   // namespace f4m_1425a6ac0

// @f4 0x1425a6ad0
namespace f4m_1425a6ad0 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct Accessor_1425a6ad0 {
    void* m_vftable;  // 0x00
    void* m_value;    // 0x08
};

void** FUN_1425a6ad0(Accessor_1425a6ad0* self) {
    return &self->m_value;
}
}   // namespace f4m_1425a6ad0

// @f4 0x1425a6ae0
namespace f4m_1425a6ae0 {
// src: reasoned name: accessor returning the address of the member at offset 0x08.

struct Accessor_1425a6ae0 {
    void* m_vftable;  // 0x00
    void* m_value;  // 0x08
};

void** FUN_1425a6ae0(Accessor_1425a6ae0* self) {
    return &self->m_value;
}
}   // namespace f4m_1425a6ae0

// @f4 0x1425a6af0
namespace f4m_1425a6af0 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1425a6c70(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1425a6af0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x3018);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x200;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x3018) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_1425a6c70(self, *reinterpret_cast<void**>(base + 0x3018), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1425a6af0

// @f4 0x1425a6ba0
namespace f4m_1425a6ba0 {
struct Entry_1425a6ba0
{
    uint32_t key;                     // 0x00
    uint32_t pad04;
    void* value;                      // 0x08
    Entry_1425a6ba0* next;            // 0x10
};

struct Table_1425a6ba0
{
    uint32_t pad0000;
    uint32_t capacity;                // 0x0004
    uint32_t free;                    // 0x0008
    uint32_t grow;                    // 0x000C
    char pad0010[0x8];
    Entry_1425a6ba0 storage[0x200];   // 0x0018
    Entry_1425a6ba0* entries;         // 0x3018
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_1425a6dc0(Table_1425a6ba0* table, Entry_1425a6ba0* entries, uint32_t hash, Entry_1425a6ba0* entry);

// Doubles the capacity (0x200 when empty) into the inline storage, clears it, and re-inserts the old entries.
void FUN_1425a6ba0(Table_1425a6ba0* table)
{
    uint32_t oldCapacity = table->capacity;
    Entry_1425a6ba0* old = table->entries;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 0x200;
    Entry_1425a6ba0* entries = table->storage;
    table->capacity = capacity;
    table->free = capacity;
    table->entries = entries;
    table->grow = capacity;
    if (entries && capacity)
    {
        for (uint32_t i = capacity; i; --i)
        {
            entries->next = 0;
            ++entries;
        }
    }
    if (old)
    {
        uint32_t count = oldCapacity;
        while (count--)
        {
            if (old->next)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, old->key, 0);
                FUN_1425a6dc0(table, table->entries, hash, old);
            }
            ++old;
        }
    }
}
}   // namespace f4m_1425a6ba0

// @f4 0x1425a6c50
namespace f4m_1425a6c50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a6f10(void*);

void FUN_1425a6c50(Object* apArg1)
{
    FUN_1425a6f10(&apArg1->m8);
}
}   // namespace f4m_1425a6c50

// @f4 0x1425a6c60
namespace f4m_1425a6c60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1425a6fa0(void*);

void FUN_1425a6c60(Object* apArg1)
{
    FUN_1425a6fa0(&apArg1->m8);
}
}   // namespace f4m_1425a6c60

// @f4 0x1425a6c70
namespace f4m_1425a6c70 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* FUN_1425a6850(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1425a6c70(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1425a6850(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1425a6c70

// @f4 0x1425a6dc0
namespace f4m_1425a6dc0 {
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

extern ScatterEntry* FUN_1425a68b0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1425a6dc0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1425a68b0(table, entries);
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
}   // namespace f4m_1425a6dc0

// @f4 0x1425a6f10
namespace f4m_1425a6f10 {
// CRC-32 of a 64-bit value.
void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t seed);

// Empty hint filled by the insert helper.
struct InsertHint {
};

// Table entry: key, value and the next entry in its chain.
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

// Scatter table keyed by pointer, with 512 inline entries before the entries pointer.
struct PointerScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
    TableEntry storage[512];
    TableEntry* entries;  // +0x3018

    bool FUN_1425a5570(TableEntry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, InsertHint& hint);
    void FUN_1425a6af0();
    void FUN_1425a6f10(const uint64_t& key, const uint64_t& value);
};

// Inserts key/value, growing the table until the insert succeeds.
void PointerScatterTable::FUN_1425a6f10(const uint64_t& key, const uint64_t& value) {
    uint32_t crc;
    FUN_141b10830(crc, key, 0);
    uint32_t hash = crc;
    InsertHint hint;
    while (!FUN_1425a5570(entries, hash, key, value, hint))
        FUN_1425a6af0();
}
}   // namespace f4m_1425a6f10

// @f4 0x1425a6fa0
namespace f4m_1425a6fa0 {
struct Table
{
    uint8_t pad0[0x3018];
    void* pTable;
};

struct NoOpPreviousValueFunctor {};

void FUN_141b107a0(void*, int, int);
bool FUN_1425a56e0(void*, void*, int, void*, void*, void*);
void FUN_1425a6ba0(void*);

bool FUN_1425a6fa0(Table* apThis, int* aKey, void* aValue)
{
    NoOpPreviousValueFunctor functor;
    int hash;
    FUN_141b107a0(&hash, *aKey, 0);
    int value = hash;
    bool bRet = FUN_1425a56e0(apThis, apThis->pTable, value, aKey, aValue, &functor);
    while (!bRet)
    {
        FUN_1425a6ba0(apThis);
        bRet = FUN_1425a56e0(apThis, apThis->pTable, value, aKey, aValue, &functor);
    }
    return bRet;
}
}   // namespace f4m_1425a6fa0
