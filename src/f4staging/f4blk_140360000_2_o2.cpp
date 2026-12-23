// src/f4staging/f4blk_140360000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140362150
namespace f4m_140362150 {
// src: reasoned name
struct Owner;

// A 0x1000-byte block whose last dword holds flags.  src: reasoned name
struct Block {
    char unknown000[0xffc];
    uint32_t flags;
};

bool FUN_141b59db0(Owner* owner, Block** block, void** cursor, uint32_t* isNew);

// The walk position.  src: reasoned name
struct WalkState {
    Block* block;
    void* cursor;
    WalkState() : block(0) {}
};

// Walks an owner's blocks.  src: reasoned name
struct BlockWalker {
    Owner* owner;
    WalkState state;
    uint32_t index;
    uint32_t count;

    BlockWalker(Owner* owner);
};

BlockWalker::BlockWalker(Owner* owner)
    : owner(owner), index(0), count(0)
{
    state.cursor = 0;
    Block* first = 0;
    uint32_t isNew = 0;
    bool found = FUN_141b59db0(this->owner, &first, &state.cursor, &isNew);
    state.block = first;
    if (isNew)
        first->flags = 0x80000000;
    count += found;
}
}   // namespace f4m_140362150

// @f4 0x1403621c0
namespace f4m_1403621c0 {
// BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const DAT_142c82398[];
extern const void* const DAT_142c82450[];
// base-class constructor
void FUN_141ca8880(BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* collection);
// BSTArrayBase constructor
void FUN_141b10d00(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>, 2>
BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* ConstructBSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB(BSQueuedResourceCollection_BGSCombinedCellGeometryDB_ModelDB* collection)
{
    FUN_141ca8880(collection);
    collection->vtable = DAT_142c82398;
    collection->postFlushNotifyVtable = DAT_142c82450;
    collection->unk88 = 0x80000000;
    FUN_141b10d00(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace f4m_1403621c0

// @f4 0x140362210
namespace f4m_140362210 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140362210Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140362210;

void FUN_141b10fd0(Unknown140362210* allocator) throw();
void FUN_141b10d00(BSTArrayBase* base) throw();
void FUN_141b10d50(BSTArrayBase* base, Unknown140362210Functor& functor, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140362210Iterator {
public:
    explicit Unknown140362210Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140362210Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140362210Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown140362210 {
public:
    Unknown140362210(const Unknown140362210& other);

    Unknown140362210Iterator<const uint32_t> begin() const
    {
        const uint32_t* first = nullptr;
        if (base.size) {
            first = static_cast<const uint32_t*>(allocator.data);
        }
        return Unknown140362210Iterator<const uint32_t>(first);
    }
    Unknown140362210Iterator<const uint32_t> end() const
    {
        const uint32_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const uint32_t*>(allocator.data) + base.size;
        }
        return Unknown140362210Iterator<const uint32_t>(last);
    }

    void Reserve(uint32_t count)
    {
        Unknown140362210Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        FUN_141b10d50(&base, functor, count, 4);
        functor.vtable = DAT_142c496c8;
    }

    void Push(const uint32_t& item)
    {
        Unknown140362210Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies another array: reserves its count, then adds its items one by one.
Unknown140362210::Unknown140362210(const Unknown140362210& other)
{
    FUN_141b10fd0(this);
    FUN_141b10d00(&base);
    Reserve(other.base.size);
    for (auto& item : other) {
        Push(item);
    }
}
}   // namespace f4m_140362210

// @f4 0x140362300
namespace f4m_140362300 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_140362300(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_140362300

// @f4 0x140362350
namespace f4m_140362350 {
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
BlockTree* FUN_140362350(BlockTree* tree)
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
}   // namespace f4m_140362350

// @f4 0x1403623a0
namespace f4m_1403623a0 {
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
BlockTree* FUN_1403623a0(BlockTree* tree)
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
}   // namespace f4m_1403623a0

// @f4 0x1403623f0
namespace f4m_1403623f0 {
extern "C" void* DAT_142c82768;
extern "C" void FUN_140363050(void* self);

struct BSTCommonStaticMessageQueue_1403623f0 {
    void* vtable;
    uint8_t unk08[0xe478];
    void* fieldE480;
};

extern "C" BSTCommonStaticMessageQueue_1403623f0* FUN_1403623f0(BSTCommonStaticMessageQueue_1403623f0* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* sub = p + 0x80;
    self->vtable = &DAT_142c82768;
    if (sub != nullptr) {
        FUN_140363050(sub);
        self->fieldE480 = sub;
    } else {
        self->fieldE480 = nullptr;
    }
    return self;
}
}   // namespace f4m_1403623f0

// @f4 0x140362450
namespace f4m_140362450 {
uint64_t FUN_140363210(uint64_t);

extern unsigned char DAT_142c827e0[];

uint64_t FUN_140362450(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c827e0);
    if (!(arg1 + 0x80 == 0)) {
        FUN_140363210(arg1 + 0x80);
        *reinterpret_cast<uint64_t*>(arg1 + 0x60480) = arg1 + 0x80;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x60480) = 0;
    return arg1;
}
}   // namespace f4m_140362450

// @f4 0x1403624b0
namespace f4m_1403624b0 {
void FUN_1403626e0(void* apThis);

void* FUN_1403624b0(void* apThis)
{
	FUN_1403626e0(apThis);
	return apThis;
}
}   // namespace f4m_1403624b0

// @f4 0x1403624f0
namespace f4m_1403624f0 {
void FUN_1403626e0(void*);

void* FUN_1403624f0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1403626e0(ptr);
    return apArg1;
}
}   // namespace f4m_1403624f0

// @f4 0x140362530
namespace f4m_140362530 {
void FUN_1403626e0(void*);

void* FUN_140362530(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1403626e0(ptr);
    return apArg1;
}
}   // namespace f4m_140362530

// @f4 0x140362570
namespace f4m_140362570 {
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
BlockTree* FUN_140362570(BlockTree* tree)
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
}   // namespace f4m_140362570

// @f4 0x1403625e0
namespace f4m_1403625e0 {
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

void* FUN_1403625e0(void* apArg1)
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
}   // namespace f4m_1403625e0

// @f4 0x140362620
namespace f4m_140362620 {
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

void* FUN_140362620(void* apArg1)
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
}   // namespace f4m_140362620

// @f4 0x140362660
namespace f4m_140362660 {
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

void* FUN_140362660(void* apArg1)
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
}   // namespace f4m_140362660

// @f4 0x1403626a0
namespace f4m_1403626a0 {
void FUN_1403626e0(void* apThis);

void* FUN_1403626a0(void* apThis)
{
	FUN_1403626e0(apThis);
	return apThis;
}
}   // namespace f4m_1403626a0

// @f4 0x1403626e0
namespace f4m_1403626e0 {
extern char DAT_1436e7ab0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_1403626e0(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436e7ab0;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1403626e0

// @f4 0x140362930
namespace f4m_140362930 {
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
BlockTree* FUN_140362930(BlockTree* tree)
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
}   // namespace f4m_140362930

// @f4 0x140362b10
namespace f4m_140362b10 {
void FUN_141b10d00(uint32_t*);

struct Object {
    uint32_t flags;
};

void* FUN_140362b10(Object* obj)
{
    obj->flags = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace f4m_140362b10

// @f4 0x140362b90
namespace f4m_140362b90 {
void FUN_141b6cfb0(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* FUN_140362b90(void* apArg1)
{
    FUN_141b6cfb0(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_140362b90

// @f4 0x140362bc0
namespace f4m_140362bc0 {
struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
};
void FUN_141b6cfb0(Object* apThis);

Object* FUN_140362bc0(Object* apThis)
{
	FUN_141b6cfb0(apThis);
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_140362bc0

// @f4 0x140362c70
namespace f4m_140362c70 {
extern "C" void FUN_141b6d0f0(void* self);
extern "C" void FUN_140362d50(void* self);
extern "C" void* DAT_1458e3f80;
extern "C" void* DAT_142c82550;

struct EntryDB_BGSCombinedCellGeometryDB {
    void* vtable;
    uint8_t unk08[0xF8];
    uint8_t unk100[0x1500];
    uint8_t unk1600;
};

extern "C" EntryDB_BGSCombinedCellGeometryDB* FUN_140362c70(EntryDB_BGSCombinedCellGeometryDB* self)
{
    FUN_141b6d0f0(self);
    FUN_140362d50(&self->unk100[0]);
    uint8_t* p = &self->unk1600;
    if (p != nullptr) {
        DAT_1458e3f80 = p - 0x1600;
    } else {
        DAT_1458e3f80 = nullptr;
    }
    self->vtable = &DAT_142c82550;
    return self;
}
}   // namespace f4m_140362c70

// @f4 0x140362ce0
namespace f4m_140362ce0 {
extern "C" void __fastcall FUN_141b6d0f0(void* p);
extern "C" void __fastcall FUN_140362e10(void* p);
extern "C" uint8_t DAT_142c82358[];

struct _140362ce0_Derived;
extern "C" _140362ce0_Derived* DAT_1458d08a8;

struct _140362ce0_Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    _140362ce0_Base0() { FUN_141b6d0f0(this); }
};

struct _140362ce0_Base1 {
    uint8_t pad[0x90680];
    _140362ce0_Base1() { FUN_140362e10(this); }
};

struct _140362ce0_Base2 {
    uint64_t val;
};

struct _140362ce0_Derived : public _140362ce0_Base0, public _140362ce0_Base1, public _140362ce0_Base2 {
    // src: reasoned name
    _140362ce0_Derived();
};

_140362ce0_Derived::_140362ce0_Derived() {
    _140362ce0_Base2* b = (_140362ce0_Base2*)((char*)this + 0x90780);
    DAT_1458d08a8 = b ? (_140362ce0_Derived*)((char*)b - 0x90780) : 0;
    vtbl = DAT_142c82358;
}
}   // namespace f4m_140362ce0

// @f4 0x140362d50
namespace f4m_140362d50 {
void* FUN_141b7db90(uint32_t size);

struct Atomic32_140362d50
{
    volatile uint32_t v;
    Atomic32_140362d50& operator=(const Atomic32_140362d50& o) { v = o.v; return *this; }
};

struct Cell_140362d50
{
    Cell_140362d50() throw() : tag(0), next(0), self(&next) {}
    uint32_t tag;
    uint64_t next;
    void* self;
};

struct Sub_FUN_140363a10
{
    Sub_FUN_140363a10() throw();
    char storage[0x780];
};

struct CellArray_140362d50
{
    CellArray_140362d50() throw() {}
    Cell_140362d50 cells[128];
};

#pragma pack(push, 4)
struct Pool_140362d50
{
    Pool_140362d50* FUN_140362d50();

    void* head;                     // 0x00
    uint32_t v8;                    // 0x08
    uint8_t flag;                   // 0x0c
    char pad0d[0x80 - 0xd];
    Atomic32_140362d50 lock;        // 0x80
    char pad84[4];
    void* buffer;                   // 0x88
    uint64_t cap90;                 // 0x90
    uint32_t v98;                   // 0x98
    uint64_t v9c;                   // 0x9c
    char padA4[0x100 - 0xa4];
    Sub_FUN_140363a10 sub;        // 0x100
    CellArray_140362d50 cells;      // 0x880
    uint32_t tail;                  // 0x1480
};
#pragma pack(pop)

Pool_140362d50* Pool_140362d50::FUN_140362d50()
{
    v8 = 8;
    head = 0;
    flag = 0;
    Atomic32_140362d50 zeroLock; zeroLock.v = 0;
    lock = zeroLock;
    void* mem = FUN_141b7db90(0x200);
    cap90 = 0x40;
    v98 = 0;
    buffer = mem;
    v9c = 0x10;
    memset(mem, 0, 0x200);
    sub.Sub_FUN_140363a10::Sub_FUN_140363a10();
    cells.CellArray_140362d50::CellArray_140362d50();
    tail = 0;
    return this;
}
}   // namespace f4m_140362d50

// @f4 0x140362e10
namespace f4m_140362e10 {
// src: PC_PDB_2019 0x140362e10
// BSResource::EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, ...> >::EntryDBBase()
// (Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp): builds the entry cache, the streamer and the release queue.

// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
struct DBTraits {
    struct StorageType {
    };
};
}
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil(bool abStopped) : head(0), maxQueued(8), stopped(abStopped) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool stopped;         // +0x0c
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x90500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        void Clear() { count = 0; tail = &head; *tail = 0; }
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue()
    {
        for (uint32_t i = 0; i < SIZE; ++i)
            buckets[i].Clear();
        current = 0;
    }
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BGSCombinedCellGeometryDB::ModelDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >, 4096> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 4> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase() : EntryDBBaseUtil(true)
{
}

template class EntryDBBase<EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> > >;

}
}   // namespace f4m_140362e10

// @f4 0x140362fd0
namespace f4m_140362fd0 {
void FUN_140363050(void* apThis);

void* FUN_140362fd0(void* apThis)
{
	FUN_140363050(apThis);
	return apThis;
}
}   // namespace f4m_140362fd0

// @f4 0x140362ff0
namespace f4m_140362ff0 {
void FUN_140363210(void* apThis);

void* FUN_140362ff0(void* apThis)
{
	FUN_140363210(apThis);
	return apThis;
}
}   // namespace f4m_140362ff0
