// src/f4staging/f4blk_141ad0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141adb080
namespace f4m_141adb080 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141ad9ed0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6ba0(Object* object);

// Retries an operation until it succeeds.
void FUN_141adb080(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141ad9ed0(object, object->field_20, value, id, arg, extra))
        FUN_141ae6ba0(object);
}
}   // namespace f4m_141adb080

// @f4 0x141adb110
namespace f4m_141adb110 {
struct SharedObject;

struct SharedObjectRef
{
    SharedObject* object;
};

struct FormEntry
{
    uint32_t id;
    SharedObjectRef value;
    FormEntry* next;
};

struct FormTable;

void FUN_141b107a0(uint32_t* hash, uint32_t id, uint32_t seed);
bool FUN_141ada0b0(FormTable* table, FormEntry* storage, uint32_t hash,
                   const uint32_t& id, const SharedObjectRef& value, bool* inserted);
void FUN_141ae6cb0(FormTable* table);

struct FormTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    FormEntry* chainEnd;
    void* allocator;
    FormEntry* entries;

    void FUN_141adb110(const uint32_t& id, const SharedObjectRef& value, bool* inserted);
};

void FormTable::FUN_141adb110(const uint32_t& id, const SharedObjectRef& value, bool* inserted)
{
    uint32_t hashOutput;
    FUN_141b107a0(&hashOutput, id, 0);
    const uint32_t hash = hashOutput;
    while (!FUN_141ada0b0(this, entries, hash, id, value, inserted))
        FUN_141ae6cb0(this);
}
}   // namespace f4m_141adb110

// @f4 0x141adb1a0
namespace f4m_141adb1a0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141ada270(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6dc0(Object* object);

// Retries an operation until it succeeds.
void FUN_141adb1a0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141ada270(object, object->field_20, value, id, arg, extra))
        FUN_141ae6dc0(object);
}
}   // namespace f4m_141adb1a0

// @f4 0x141adb230
namespace f4m_141adb230 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141ada450(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6ed0(Object* object);

// Retries an operation until it succeeds.
void FUN_141adb230(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141ada450(object, object->field_20, value, id, arg, extra))
        FUN_141ae6ed0(object);
}
}   // namespace f4m_141adb230

// @f4 0x141adb2c0
namespace f4m_141adb2c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141ae6fe0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141ada620(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141adb2c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141ada620(table, table->entries, keyHash, key, value, extra)) {
        FUN_141ae6fe0(table);
    }
}
}   // namespace f4m_141adb2c0

// @f4 0x141adb350
namespace f4m_141adb350 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141ae70f0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141ada7c0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141adb350(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141ada7c0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141ae70f0(table);
    }
}
}   // namespace f4m_141adb350

// @f4 0x141adb3e0
namespace f4m_141adb3e0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141ae7200(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141ada930(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141adb3e0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141ada930(table, table->entries, keyHash, key, value, extra)) {
        FUN_141ae7200(table);
    }
}
}   // namespace f4m_141adb3e0

// @f4 0x141adb470
namespace f4m_141adb470 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141ae7310(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141adaaa0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141adb470(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141adaaa0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141ae7310(table);
    }
}
}   // namespace f4m_141adb470

// @f4 0x141adb500
namespace f4m_141adb500 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141adac40(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae7420(Object* object);

// Retries an operation until it succeeds.
void FUN_141adb500(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141adac40(object, object->field_20, value, id, arg, extra))
        FUN_141ae7420(object);
}
}   // namespace f4m_141adb500

// @f4 0x141adb5b0
namespace f4m_141adb5b0 {
class BSGameSound;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSGameSound*>: a BSTArray<BSGameSound*, BSScrapArrayAllocator>.
class BSGameSoundPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSGameSoundPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSGameSoundPtrScrapArray* BSGameSoundPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(BSGameSound*));
    return this;
}
}   // namespace f4m_141adb5b0

// @f4 0x141adb620
namespace f4m_141adb620 {
struct InitializedOwner141adb620 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141adb620* FUN_141adb620(InitializedOwner141adb620* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141adb620

// @f4 0x141adb650
namespace f4m_141adb650 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c4b9d0[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor4ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c4b9d0, fields};
    FUN_141b10d50(entries, callback, count, 0x4);
    return fields;
}
}   // namespace f4m_141adb650

// @f4 0x141adb6b0
namespace f4m_141adb6b0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141adb6b0: construct the array allocator and base, then return it.
void* FUN_141adb6b0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141adb6b0

// @f4 0x141adb6d0
namespace f4m_141adb6d0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_141adb6d0: construct the array allocator and base, then return it.
void* FUN_141adb6d0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141adb6d0

// @f4 0x141adb6f0
namespace f4m_141adb6f0 {
extern uint8_t DAT_142c496c8;
extern uint8_t DAT_142c62ea8[];

void FUN_141b10d00(void*);
bool FUN_141b10d50(void*, const BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
uint32_t FUN_141b10d80(void*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t);

struct Object
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[24];
    BSTArrayBase m28;
};

struct Object2
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x18];
    uint32_t m28;
};

struct FunctorStorage
{
    void* vtable;
    Object* allocator;
};

Object* FUN_141adb6f0(Object* apArg1, Object2* apArg2)
{
    FunctorStorage functor;
    apArg1->m0 = 0x80000000;
    FUN_141b10d00(&apArg1->m28);
    functor.vtable = DAT_142c62ea8;
    functor.allocator = apArg1;
    FUN_141b10d50(&apArg1->m28, *(BSTArrayBase::IAllocatorFunctor*)&functor, apArg2->m28, 8);
    uint32_t count;
    count = apArg2->m28;
    void* __restrict first;
    if (count == 0)
    {
        first = 0;
    }
    else
    {
        if (0 != (apArg2->m0 & 0x80000000))
        {
            first = (uint8_t*)apArg2 + 8;
        }
        else
        {
            first = *(void**)((uint8_t*)apArg2 + 8);
        }
    }
    void* last;
    last = 0;
    if (0 != count)
    {
        void* src = apArg2;
        if (!((apArg2->m0 & 0x80000000) == 0)) {
            src = (uint8_t*)apArg2 + 8;
        } else {
            src = *(void**)((uint8_t*)apArg2 + 8);
        }
        last = (uint8_t*)src + (uint64_t)count * 8;
    }
    if (first != last)
    {
        void* cur = first;
        do
        {
            uint32_t newCount = apArg1->m0 & 0x7fffffff;
            functor.vtable = DAT_142c62ea8;
            functor.allocator = apArg1;
            uint32_t index = FUN_141b10d80(&apArg1->m28, *(BSTArrayBase::IAllocatorFunctor*)&functor, newCount, 8);
            functor.vtable = &DAT_142c496c8;
            if (index != 0xffffffff)
            {
                void* destBase = &apArg1->m8;
                if ((0x80000000 & apArg1->m0) != 0)
                {
                    destBase = &apArg1->m8;
                }
                else
                {
                    destBase = *(void**)((uint8_t*)apArg1 + 8);
                }
                void* dest;
                dest = (uint8_t*)destBase + (uint64_t)index * 8;
                if (dest != 0)
                {
                    *(void**)dest = *(void**)cur;
                }
            }
            cur = (uint8_t*)cur + 8;
        } while (last != cur);
    }
    return apArg1;
}
}   // namespace f4m_141adb6f0

// @f4 0x141adb810
namespace f4m_141adb810 {
extern void FUN_141b10d00(BSTArrayBase*);
extern const void* const DAT_142c62ea8[];
extern bool FUN_141b10d50(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeInlineArrayFor8ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint32_t*>(fields) = 0x80000000u;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    FUN_141b10d00(entries);
    const void* callback[] = {DAT_142c62ea8, fields};
    FUN_141b10d50(entries, callback, count, 0x8);
    return fields;
}
}   // namespace f4m_141adb810

// @f4 0x141adb870
namespace f4m_141adb870 {
class BSScrapArrayAllocator {
public:
    const void* vtable;
    void* owner;
    uint32_t scratch;
};

struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    uint32_t size;
    uint32_t capacity;
};

void FUN_141b10d00(void* arrayBase);

void FUN_141b10d50(void* arrayBase, BSTArrayBase::IAllocatorFunctor* functor, uint32_t capacity, uint32_t itemSize);

void* FUN_141adb870(BSScrapArray* array, uint32_t capacity)
{
    array->allocator.vtable = 0;
    array->allocator.owner = 0;
    array->allocator.scratch = 0;

    FUN_141b10d00(&array->size);

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase::IAllocatorFunctor* baseFunctor = &functor;
    FUN_141b10d50(&array->size, baseFunctor, capacity, 8);
    return array;
}
}   // namespace f4m_141adb870

// @f4 0x141adb8e0
namespace f4m_141adb8e0 {
extern void FUN_141b10d00(BSTArrayBase*);
extern void FUN_141b10fd0(BSTArrayHeapAllocator*);
extern bool FUN_141b10d50(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor40ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    FUN_141b10fd0(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    FUN_141b10d00(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    FUN_141b10d50(entries, &callback, count, 0x40);
    return fields;
}
}   // namespace f4m_141adb8e0

// @f4 0x141adb940
namespace f4m_141adb940 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_141adb940(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_141adb940

// @f4 0x141adba30
namespace f4m_141adba30 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_141adba30(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adba30

// @f4 0x141adba80
namespace f4m_141adba80 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_141adba80(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adba80

// @f4 0x141adbc70
namespace f4m_141adbc70 {
// FUN_141adbc70: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void FUN_141b10d00(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array_141adbc70 {
    Array_141adbc70()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~Array_141adbc70();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct Lock_141adbc70 {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object_141adbc70 {
    Object_141adbc70* FUN_141adbc70();

    Lock_141adbc70  lock;    // 00
    Array_141adbc70 first;   // 08
    Array_141adbc70 second;  // 20
    Array_141adbc70 third;   // 38
    bool            flag;    // 50
};

Object_141adbc70* Object_141adbc70::FUN_141adbc70()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array_141adbc70::Array_141adbc70();
    second.Array_141adbc70::Array_141adbc70();
    third.Array_141adbc70::Array_141adbc70();
    flag = false;
    return this;
}
}   // namespace f4m_141adbc70

// @f4 0x141adbfc0
namespace f4m_141adbfc0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_141adbfc0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_141adbfc0
