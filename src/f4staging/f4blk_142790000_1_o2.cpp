// src/f4staging/f4blk_142790000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x142791030
namespace f4m_142791030 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_142790ec0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_142793810(Object* object);

// Retries an operation until it succeeds.
void FUN_142791030(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_142790ec0(object, object->field_20, value, id, arg, extra))
        FUN_142793810(object);
}
}   // namespace f4m_142791030

// @f4 0x142791140
namespace f4m_142791140 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_142791140(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_142791140

// @f4 0x1427911c0
namespace f4m_1427911c0 {
extern const char DAT_1438c29c4[];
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

Entry* FUN_1427911c0(Entry* entry)
{
    entry->field_10 = DAT_1438c29c4;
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
}   // namespace f4m_1427911c0

// @f4 0x142791220
namespace f4m_142791220 {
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
extern uint8_t DAT_1438c29c4;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_142791220(InitObject* self)
{
    self->vtable = &DAT_1438c29c4;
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
}   // namespace f4m_142791220

// @f4 0x142791280
namespace f4m_142791280 {
extern const char DAT_1438c29c4[];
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

Entry* FUN_142791280(Entry* entry)
{
    entry->field_10 = DAT_1438c29c4;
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
}   // namespace f4m_142791280

// @f4 0x142791300
namespace f4m_142791300 {
// Constructor: makes sure the pooled heap is initialised and keeps the pointer its accessor returns.

struct HeapPool142791300
{
	void FUN_141b0f450(int32_t* a_initState);
	void* FUN_141b0e470();
};

extern HeapPool142791300 DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct HeapHandle142791300
{
	HeapHandle142791300();

	void* heap;  // 00
};

// src: reasoned name (constructor storing the heap pointer)
HeapHandle142791300::HeapHandle142791300()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	heap = DAT_1438cc980.FUN_141b0e470();
}
}   // namespace f4m_142791300

// @f4 0x142791340
namespace f4m_142791340 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern char DAT_1438c29c4;  // shared end-of-chain sentinel

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);

struct ScatterTableScrapHeap {
    ScatterTableScrapHeap()
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        heap = FUN_141b0e470(DAT_1438cc980);
    }
    void* heap;
};

struct ScrapScatterTable {
    ScrapScatterTable();

    char pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    ScatterTableScrapHeap scrapHeap;
    void* entries;
};

// src: reasoned name (scatter table on the thread scrap heap: empty table, heap fetched from the pool)
ScrapScatterTable::ScrapScatterTable()
    : capacity(0), freeCount(0), freeIndex(0), sentinel(&DAT_1438c29c4), entries(0)
{
}
}   // namespace f4m_142791340

// @f4 0x1427913a0
namespace f4m_1427913a0 {
extern void* DAT_143082720[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427913a0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082720;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427913a0

// @f4 0x1427913e0
namespace f4m_1427913e0 {
extern void* DAT_143082738[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427913e0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082738;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427913e0

// @f4 0x142791420
namespace f4m_142791420 {
extern void* DAT_1430827b0[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142791420(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430827b0;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791420

// @f4 0x142791460
namespace f4m_142791460 {
extern void* DAT_143082780[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142791460(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082780;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791460

// @f4 0x1427914a0
namespace f4m_1427914a0 {
extern void* DAT_143082768[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427914a0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082768;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427914a0

// @f4 0x1427914e0
namespace f4m_1427914e0 {
extern void* DAT_143082708[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427914e0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082708;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427914e0

// @f4 0x142791520
namespace f4m_142791520 {
extern void* DAT_143082750[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142791520(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082750;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791520

// @f4 0x142791560
namespace f4m_142791560 {
extern void* DAT_1430827c8[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142791560(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_1430827c8;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142791560

// @f4 0x1427915a0
namespace f4m_1427915a0 {
extern void* DAT_143082798[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_1427915a0(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082798;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_1427915a0

// @f4 0x1427915e0
namespace f4m_1427915e0 {
// src: PC_PDB_2019 0x1427915e0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_143082148[];
extern uint8_t DAT_1438c29c4[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0e470(uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

uint64_t FUN_1427915e0(uint8_t* a0)
{
    uint8_t* r0;
    *(uint64_t*)(a0) = (uint64_t)DAT_143082148;
    ((uint32_t*)(a0 + 0x8))[0] = 0;
    *(uint64_t*)(a0 + 0x1c) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x24) = 0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)DAT_1438c29c4;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = FUN_141b0e470(DAT_1438cc980);
    *(uint64_t*)(a0 + 0x30) = (uint64_t)r0;
    ((uint64_t*)(a0 + 0x38))[0] = (uint64_t)0;
    return (uint64_t)a0;
}
}   // namespace f4m_1427915e0

// @f4 0x142791670
namespace f4m_142791670 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    unsigned char m38; // +0x38
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41ca0(void*);
void* FUN_141b41d40(void*, void*);
void* FUN_141b41d70(void*, void*);
void* FUN_142793f90(void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void* FUN_142791670(Object* apArg1)
{
    FUN_141b41ca0(apArg1);
    FUN_141b41ca0(&apArg1->m8);
    FUN_141b41ca0(&apArg1->m10);
    apArg1->m18 = 0;
    (*(int*)&apArg1->m18) = 0;
    FUN_142793f90(&apArg1->m20);
    apArg1->m30 = 0;
    apArg1->m34 = 0;
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41d70(&apArg1->m38, DAT_1458d4170);
    return apArg1;
}
}   // namespace f4m_142791670

// @f4 0x142791720
namespace f4m_142791720 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    void* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0xf];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
    uint8_t pad42[0x2];
    int m44; // +0x44
    unsigned char m48; // +0x48
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x3];
    int m34; // +0x34
    unsigned char m38; // +0x38
};

extern unsigned char DAT_143082038[];
void FUN_141b41d70(void*, void*);
void FUN_142793f90(void*);
void FUN_1427940b0(void*, void*);

Object* FUN_142791720(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0;
    (&apArg1->m0)[0] = DAT_143082038;
    FUN_141b41d70(&apArg1->m10, apArg2);
    FUN_141b41d70(&apArg1->m18, &apArg2->m8);
    FUN_141b41d70(&apArg1->m20, &apArg2->m10);
    apArg1->m28 = apArg2->m18;
    FUN_142793f90(&apArg1->m30);
    apArg1->m40 = apArg2->m30;
    apArg1->m41 = 0;
    apArg1->m44 = apArg2->m34;
    FUN_141b41d70(&apArg1->m48, &apArg2->m38);
    FUN_1427940b0(&apArg1->m30, &apArg2->m20);
    return apArg1;
}
}   // namespace f4m_142791720

// @f4 0x1427917c0
namespace f4m_1427917c0 {
extern uint8_t DAT_143082168[];
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
uint64_t FUN_141b0e470(uint64_t);

uint64_t *
FUN_1427917c0(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)

{
  uint64_t value1;
  
  argument1[1] = argument2;
  argument1[2] = argument3;
  *(uint32_t *)(argument1 + 3) = argument4;
  *argument1 = (uint64_t)DAT_143082168;
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value1 = FUN_141b0e470((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)));
  argument1[4] = value1;
  argument1[5] = 0;
  argument1[6] = 0;
  argument1[7] = 0;
  return argument1;
}
}   // namespace f4m_1427917c0

// @f4 0x142791860
namespace f4m_142791860 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142791860();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142791860()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142791860

// @f4 0x142791890
namespace f4m_142791890 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142791890();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142791890()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142791890

// @f4 0x1427918c0
namespace f4m_1427918c0 {
// Scrap-heap block of a BSScrapArray.
class BSScrapArrayAllocator
{
public:
    void* allocator;
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

void FUN_141b114b0(BSScrapArrayAllocator* allocator);
void FUN_141b10fc0(BSTArrayBase* base);

// BSScrapArray of any element type.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    void FUN_1427918c0();
};

// Destroys the array: frees the block, empties the count, then destroys the base.
void ScrapArray::FUN_1427918c0()
{
    if (data)
    {
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1427918c0

// @f4 0x1427918f0
namespace f4m_1427918f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1427918f0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1427918f0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1427918f0

// @f4 0x142791920
namespace f4m_142791920 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142791920();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142791920()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142791920

// @f4 0x142791950
namespace f4m_142791950 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_142791950();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142791950()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142791950

// @f4 0x142791980
namespace f4m_142791980 {
// FUN_142791980: destructor body of an array of 12-byte variant values. Releases the string held
// by string-typed values (types 1, 2 and 8), frees the storage and tears down the array parts.

void FUN_141b41e60(void* a_string);
void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

#pragma pack(push, 4)
struct Variant12
{
    ~Variant12()
    {
        if (type - 1 <= 1 || type == 8) {
            FUN_141b41e60(&string);
        }
    }

    uint32_t type;
    void* string;
};
#pragma pack(pop)

struct VariantArray
{
    void FUN_142791980();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void VariantArray::FUN_142791980()
{
    Variant12* items = static_cast<Variant12*>(allocator.data);
    if (items) {
        uint32_t count = base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                items->~Variant12();
                ++items;
            }
        }
        allocator.Deallocate();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
    FUN_141b11250(&allocator);
}
}   // namespace f4m_142791980

// @f4 0x142791aa0
namespace f4m_142791aa0 {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void FUN_142793680(HashEntry* entry, uint32_t* value);
void FUN_141b14580(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void FUN_142791aa0(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				FUN_142793680(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		FUN_141b14580(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace f4m_142791aa0

// @f4 0x142791b40
namespace f4m_142791b40 {
struct ScrapHeap;

struct FixedString
{
    const char* text;
};

struct TableEntry
{
    FixedString key;
    void* value;
    TableEntry* next;
};

struct TableSize
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct StringTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    TableEntry* chainEnd;
    ScrapHeap* heap;
    TableEntry* entries;
};

void FUN_142793690(FixedString* key, void** value);
void FUN_141b41e60(FixedString* string);
void FUN_141b14580(ScrapHeap* heap, void* entries);

void FUN_142791b40(StringTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->size.capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                FUN_142793690(&entry->key, &entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
            ++entry;
        }
        FUN_141b14580(table->heap, table->entries);
        table->size.capacity = 0;
        table->size.freeCount = 0;
        table->entries = 0;
    }
    else
    {
        table->size.capacity = 0;
        table->size.freeCount = 0;
    }
    table->nextFree = 0;
}
}   // namespace f4m_142791b40

// @f4 0x142791c50
namespace f4m_142791c50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791c50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791c50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791c50

// @f4 0x142791c70
namespace f4m_142791c70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791c70();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791c70()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791c70

// @f4 0x142791c90
namespace f4m_142791c90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791c90();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791c90()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791c90

// @f4 0x142791cb0
namespace f4m_142791cb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791cb0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791cb0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791cb0

// @f4 0x142791cd0
namespace f4m_142791cd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791cd0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791cd0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791cd0

// @f4 0x142791cf0
namespace f4m_142791cf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791cf0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791cf0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791cf0

// @f4 0x142791d10
namespace f4m_142791d10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791d10();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791d10()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791d10

// @f4 0x142791d30
namespace f4m_142791d30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791d30();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791d30()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791d30

// @f4 0x142791d50
namespace f4m_142791d50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142791d50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142791d50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142791d50

// @f4 0x142791d70
namespace f4m_142791d70 {
// FUN_142791d70: runs FUN_142791aa0 on its part at +0x18, then FUN_14278a250 on itself.
// src: reasoned (name unknown)
struct Inner_142791d70 {
    uint64_t unk00;  // 00

    void FUN_142791aa0();
};

struct Object_142791d70 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    Inner_142791d70 part;  // 18

    void FUN_14278a250();
    void FUN_142791d70();
};

void Object_142791d70::FUN_142791d70()
{
    part.FUN_142791aa0();
    FUN_14278a250();
}
}   // namespace f4m_142791d70

// @f4 0x142791d90
namespace f4m_142791d90 {
struct Object_142791d90 {
    char a[8];     // 00
    char b[8];     // 08
    char c[0x10];  // 10
    char d[0x18];  // 20
    char e[8];     // 38
};
void FUN_141b41e60(void* member);
void FUN_1427940a0(void* member);

// Tears down the members at +0x38, +0x20, +0x10, +8 and +0.
void FUN_142791d90(Object_142791d90* object)
{
    FUN_141b41e60(object->e);
    FUN_1427940a0(object->d);
    FUN_141b41e60(object->c);
    FUN_141b41e60(object->b);
    FUN_141b41e60(object->a);
}
}   // namespace f4m_142791d90

// @f4 0x142791dd0
namespace f4m_142791dd0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void FUN_141b10fc0(BSTArrayBase*) throw();

class Member_FUN_14278a060
{
public:
    ~Member_FUN_14278a060() throw();
    char pad[0x10];
};

class Member_FUN_1427940a0
{
public:
    ~Member_FUN_1427940a0() throw();
    char pad[0x20];
};

struct ScrapArray_142791dd0
{
    ~ScrapArray_142791dd0() throw()
    {
        if (alloc.data)
        {
            alloc.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSScrapArrayAllocator alloc;    // 0x60
    BSTArrayBase base;              // 0x78
};

class Holder_FUN_142791dd0
{
public:
    ~Holder_FUN_142791dd0() throw();

    BSFixedString name0;            // 0x00
    BSFixedString name8;            // 0x08
    BSFixedString name10;           // 0x10
    char pad18[8];
    Member_FUN_1427940a0 m20;       // 0x20
    BSFixedString name40;           // 0x40
    Member_FUN_14278a060 m48;       // 0x48
    BSFixedString name58;           // 0x58
    ScrapArray_142791dd0 array;     // 0x60
};

Holder_FUN_142791dd0::~Holder_FUN_142791dd0() throw()
{
}
}   // namespace f4m_142791dd0

// @f4 0x142791f10
namespace f4m_142791f10 {
// Interned engine string.
struct BSFixedString
{
    const char* data;

    ~BSFixedString() { FUN_141b41e60(this); }
    static void FUN_141b41e60(BSFixedString* string) throw();
};

// Parameter list of a script function.
struct FunctionParams
{
    uint8_t bytes[0x18];

    ~FunctionParams() { FUN_1427940a0(this); }
    static void FUN_1427940a0(FunctionParams* params) throw();
};

namespace BSScript
{
// Script-callable function interface.
class IFunction
{
public:
    virtual ~IFunction() {}
};

// Common part of native script functions: names and parameters.
class __declspec(novtable) NativeFunctionBase : public IFunction
{
public:
    void FUN_142791f10();

    uint64_t unk08;
    BSFixedString name;        // 0x10
    BSFixedString className;   // 0x18
    BSFixedString stateName;   // 0x20
    uint64_t unk28;
    FunctionParams params;     // 0x30
    BSFixedString docString;   // 0x48
};

// Destroys the function's names and parameters.
void NativeFunctionBase::FUN_142791f10()
{
    this->NativeFunctionBase::~NativeFunctionBase();
}
}  // namespace BSScript
}   // namespace f4m_142791f10

// @f4 0x142791f60
namespace f4m_142791f60 {
struct Object_142791f60 {
    char pad00[8];
    char a[0x30];   // 08
    char b[0x30];   // 38
    char c[1];      // 68
};
void FUN_14170c100(void* member);
void FUN_14272a660(void* member);
void FUN_14272a5a0(void* member);

// Tears down the members at +0x68, +0x38 and +8.
void FUN_142791f60(Object_142791f60* object)
{
    FUN_14170c100(object->c);
    FUN_14272a660(object->b);
    FUN_14272a5a0(object->a);
}
}   // namespace f4m_142791f60
