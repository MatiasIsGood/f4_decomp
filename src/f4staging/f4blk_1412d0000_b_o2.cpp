// src/f4staging/f4blk_1412d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1412db020
namespace f4m_1412db020 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412da370(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412df9b0(Object* object);

// Retries an operation until it succeeds.
void FUN_1412db020(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412da370(object, object->field_20, value, id, arg, extra))
        FUN_1412df9b0(object);
}
}   // namespace f4m_1412db020

// @f4 0x1412db0b0
namespace f4m_1412db0b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412da500(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412dfac0(Object* object);

// Retries an operation until it succeeds.
void FUN_1412db0b0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412da500(object, object->field_20, value, id, arg, extra))
        FUN_1412dfac0(object);
}
}   // namespace f4m_1412db0b0

// @f4 0x1412db140
namespace f4m_1412db140 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412da6e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412dfbd0(Object* object);

// Retries an operation until it succeeds.
void FUN_1412db140(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412da6e0(object, object->field_20, value, id, arg, extra))
        FUN_1412dfbd0(object);
}
}   // namespace f4m_1412db140

// @f4 0x1412db1d0
namespace f4m_1412db1d0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412da870(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412dfce0(Object* object);

// Retries an operation until it succeeds.
void FUN_1412db1d0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412da870(object, object->field_20, value, id, arg, extra))
        FUN_1412dfce0(object);
}
}   // namespace f4m_1412db1d0

// @f4 0x1412db260
namespace f4m_1412db260 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412daa00(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412dfdf0(Object* object);

// Retries an operation until it succeeds.
void FUN_1412db260(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412daa00(object, object->field_20, value, id, arg, extra))
        FUN_1412dfdf0(object);
}
}   // namespace f4m_1412db260

// @f4 0x1412db2f0
namespace f4m_1412db2f0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1412dab90(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1412dff00(Object* object);

// Retries an operation until it succeeds.
void FUN_1412db2f0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1412dab90(object, object->field_20, value, id, arg, extra))
        FUN_1412dff00(object);
}
}   // namespace f4m_1412db2f0

// @f4 0x1412db380
namespace f4m_1412db380 {
struct Table_1412db380
{
    char pad00[0x20];
    void* entries;              // 0x20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412dad70(Table_1412db380* table, void* entries, uint32_t hash, const uint32_t* key, void* value, void* extra);
void FUN_1412e0010(Table_1412db380* table);

static inline uint32_t Hash_1412db380(uint32_t key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

// Inserts the key, growing the table with FUN_1412e0010 until the insert succeeds.
void FUN_1412db380(Table_1412db380* table, const uint32_t* key, void* value, void* extra)
{
    uint32_t hash = Hash_1412db380(*key);
    while (!FUN_1412dad70(table, table->entries, hash, key, value, extra))
        FUN_1412e0010(table);
}
}   // namespace f4m_1412db380

// @f4 0x1412dbb00
namespace f4m_1412dbb00 {
extern "C" void FUN_141b41d70(void* self, void* src);

struct Cls_1412dbb00 {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" Cls_1412dbb00* FUN_1412dbb00(Cls_1412dbb00* self, void* src, void* src2)
{
    self->unk00 = 0;
    FUN_141b41d70(&self->unk08, src);
    FUN_141b41d70(&self->unk10, src2);
    return self;
}
}   // namespace f4m_1412dbb00

// @f4 0x1412dbd70
namespace f4m_1412dbd70 {
struct MemoryManager;

// Reference-counted shared block; the count is its first field.
struct SharedBlock
{
    long refCount;
};

// Holder of one shared block reference.
struct SharedBlockHolder
{
    void* vtable;
    SharedBlock* block;  // 0x08
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1412dc7f0(SharedBlock* block);
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Drops the holder's reference; the last one destroys the block and returns its memory to the heap.
void FUN_1412dbd70(SharedBlockHolder* holder)
{
    SharedBlock* block = holder->block;
    if (block && _InterlockedDecrement(&block->refCount) == 0)
    {
        FUN_1412dc7f0(block);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }
}
}   // namespace f4m_1412dbd70

// @f4 0x1412dbdd0
namespace f4m_1412dbdd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1426ff320(char*);
void FUN_141b41e60(void* member);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412dbdd0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1426ff320(value1);
            FUN_141b41e60((value1 + 0x8));
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412dbdd0

// @f4 0x1412dbe30
namespace f4m_1412dbe30 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_14023ab60 {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder_14023ab60 {
    uint64_t unk00;
    RefCounted_14023ab60* ptr;
};

extern "C" void FUN_1412dbe30(Holder_14023ab60* self)
{
    RefCounted_14023ab60* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x10);
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 0x8);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1412dbe30

// @f4 0x1412dbe90
namespace f4m_1412dbe90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_1412dc8d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412dbe90(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_1412dc8d0(value1);
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_1412dbe90

// @f4 0x1412dbef0
namespace f4m_1412dbef0 {
// Stand-in for the reference-counted control block held by the smart pointer.
// src: reasoned from the release path and the neighbouring scatter-table helpers.
struct RefCountedObject {
    long refCount;      // +0x00 interlocked decrement target
    uint32_t unk04;     // +0x04
    uint32_t unk08;     // +0x08
    uint32_t unk0C;     // +0x0c
    char table;         // +0x10 managed scatter table passed to FUN_1412d9dc0
};

// Stand-in for the holder: the object pointer lives at offset 8.
// src: reasoned from the release path.
struct SmartPtr {
    void* unk00;              // +0x00
    RefCountedObject* object; // +0x08
};

extern "C" char DAT_1412df4e0;
extern "C" char DAT_1438cc980;
extern "C" long DAT_1438cce00;

extern "C" void FUN_1412d9dc0(void* table, const void* dispose, bool freeEntries);
extern "C" void FUN_141b0f450(void* allocator, long* initFlag);
extern "C" void FUN_141b0f2e0(void* allocator, void* block, bool aligned);

extern "C" void FUN_1412dbef0(SmartPtr* self)
{
    RefCountedObject* object = self->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
    {
        FUN_1412d9dc0(&object->table, &DAT_1412df4e0, true);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
}
}   // namespace f4m_1412dbef0

// @f4 0x1412dbf50
namespace f4m_1412dbf50 {
// Releases a reference to a shared, ref-counted hash map block and frees it on the last release.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct SharedMap {
    uint32_t data;
};

struct SharedMapEntry;
void FUN_1412df4f0(SharedMapEntry* entry, void* value);
typedef void (*SharedMapVisitor)(SharedMapEntry* entry, void* value);
void FUN_1412d9ee0(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
};

void FUN_1412dbf50(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        FUN_1412d9ee0(&block->map, FUN_1412df4f0, true);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
    }
}
}   // namespace f4m_1412dbf50

// @f4 0x1412dbfb0
namespace f4m_1412dbfb0 {
struct MemoryManager;
struct FixedString;
struct NameIndexEntry;
struct NameRecord;
struct Registry;

struct NameIndex
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const NameIndexEntry* chainEnd;
    Registry* owner;
    NameIndexEntry* entries;
};

struct SharedNameIndex
{
    long referenceCount;
    Registry* owner;
    NameIndex index;
};

struct NameIndexReference
{
    Registry* registry;
    SharedNameIndex* sharedIndex;

    void FUN_1412dbfb0();
};

typedef void (*UnlinkNameRecord)(FixedString* key, NameRecord** record);
void DAT_1412df4e0(FixedString* key, NameRecord** record);
void FUN_1412d9dc0(NameIndex* index, UnlinkNameRecord unlink, bool releaseEntries);

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

void NameIndexReference::FUN_1412dbfb0()
{
    SharedNameIndex* held = sharedIndex;
    if (held && !_InterlockedDecrement(&held->referenceCount))
    {
        FUN_1412d9dc0(&held->index, DAT_1412df4e0, true);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, held, false);
    }
}
}   // namespace f4m_1412dbfb0
