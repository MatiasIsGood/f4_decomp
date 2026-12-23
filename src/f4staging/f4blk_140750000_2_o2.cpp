// src/f4staging/f4blk_140750000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140752030
namespace f4m_140752030 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140751d50(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1407541e0(Object* object);

// Retries an operation until it succeeds.
void FUN_140752030(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140751d50(object, object->field_20, value, id, arg, extra))
        FUN_1407541e0(object);
}
}   // namespace f4m_140752030

// @f4 0x1407520c0
namespace f4m_1407520c0 {
struct ScatterTableEntry;

struct FUN_1407520c0_Table {
    uint8_t base[0x20];
    ScatterTableEntry* entries;
};

struct FUN_1407520c0_Hash {
    uint32_t value;
};

void FUN_141b10830(FUN_1407520c0_Hash* result, uint64_t key, int seed);
bool FUN_140751ec0(FUN_1407520c0_Table* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* value, const uint64_t* extra);
void FUN_1407542f0(FUN_1407520c0_Table* table);

// Hashes the key and inserts it into the scatter table, growing the table until the insert succeeds.
void FUN_1407520c0(FUN_1407520c0_Table* table, const uint64_t* key, const uint64_t* value, const uint64_t* extra)
{
    FUN_1407520c0_Hash result;
    FUN_141b10830(&result, *key, 0);
    uint32_t hash = result.value;
    while (!FUN_140751ec0(table, table->entries, hash, key, value, extra)) {
        FUN_1407542f0(table);
    }
}
}   // namespace f4m_1407520c0

// @f4 0x140752160
namespace f4m_140752160 {
void FUN_140752210(void*);

void* FUN_140752160(void* apArg1)
{
    FUN_140752210(apArg1);
    return apArg1;
}
}   // namespace f4m_140752160

// @f4 0x140752180
namespace f4m_140752180 {
void FUN_1407522a0(void* apThis);

void* FUN_140752180(void* apThis)
{
	FUN_1407522a0(apThis);
	return apThis;
}
}   // namespace f4m_140752180

// @f4 0x1407521a0
namespace f4m_1407521a0 {
void FUN_140752330(void* apThis);

void* FUN_1407521a0(void* apThis)
{
	FUN_140752330(apThis);
	return apThis;
}
}   // namespace f4m_1407521a0

// @f4 0x1407521c0
namespace f4m_1407521c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407521c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407521c0* FUN_1407521c0();
};

extern void FUN_141b10d00(void*);

Cls1407521c0* Cls1407521c0::FUN_1407521c0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1407521c0

// @f4 0x1407521f0
namespace f4m_1407521f0 {
void FUN_1407523f0(void* apThis);

void* FUN_1407521f0(void* apThis)
{
	FUN_1407523f0(apThis);
	return apThis;
}
}   // namespace f4m_1407521f0

// @f4 0x140752210
namespace f4m_140752210 {
// The scrap-heap block of a BSScrapArray.  src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(NULL), data(NULL), capacity(0) {}

    void* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void FUN_141b10d00(BSTArrayBase* array);
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
class ScrapPointerArray {
public:
    ScrapPointerArray(uint32_t capacity, uint32_t count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// Reserve room for at least `capacity` pointers and start with `count` of them.
ScrapPointerArray::ScrapPointerArray(uint32_t capacity, uint32_t count)
{
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (FUN_141b10d50(&base, functor, capacity > count ? capacity : count, sizeof(void*)) && count != 0)
    {
        base.size = count;
    }
}
}   // namespace f4m_140752210

// @f4 0x1407522a0
namespace f4m_1407522a0 {
struct ArrayCount
{
    uint32_t size;
};

struct BSScrapArrayAllocator
{
    void* heap;
    void* entries;
    uint32_t capacity;

    BSScrapArrayAllocator() : heap(0), entries(0), capacity(0) {}
};

struct ArrayAllocatorFunctor
{
    const void* dispatch;
    BSScrapArrayAllocator* allocator;
};

void FUN_141b10d00(ArrayCount* count);
bool FUN_141b10d50(ArrayCount* count, ArrayAllocatorFunctor* allocator, uint32_t capacity, uint32_t elementSize);

struct ScrapPointerArray : BSScrapArrayAllocator
{
    ArrayCount count;

    ScrapPointerArray* FUN_1407522a0(uint32_t capacity, uint32_t size);
};

extern const char DAT_142c49db8[];

ScrapPointerArray* ScrapPointerArray::FUN_1407522a0(uint32_t capacity, uint32_t size)
{
    this->BSScrapArrayAllocator::BSScrapArrayAllocator();
    FUN_141b10d00(&count);
    ArrayAllocatorFunctor allocator;
    allocator.dispatch = DAT_142c49db8;
    count.size = 0;
    allocator.allocator = this;
    if (FUN_141b10d50(&count, &allocator, capacity > size ? capacity : size, sizeof(void*)) && size)
    {
        count.size = size;
    }
    return this;
}
}   // namespace f4m_1407522a0

// @f4 0x140752330
namespace f4m_140752330 {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* Construct(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::Construct(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (FUN_141b10d50(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_140752330

// @f4 0x1407523c0
namespace f4m_1407523c0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1407523c0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1407523c0* FUN_1407523c0();
};

extern void FUN_141b10d00(void*);

Cls1407523c0* Cls1407523c0::FUN_1407523c0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1407523c0

// @f4 0x1407523f0
namespace f4m_1407523f0 {
void FUN_141b10d00(BSTArrayBase* base);
bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSTArray of 8-byte items on the scrap heap.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapPointerArray* FUN_1407523f0(uint32_t capacity, uint32_t count);
};

ScrapPointerArray* ScrapPointerArray::FUN_1407523f0(uint32_t capacity, uint32_t count)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (FUN_141b10d50(&base, functor, capacity > count ? capacity : count, 8) && count != 0) {
        base.size = count;
    }
    return this;
}
}   // namespace f4m_1407523f0

// @f4 0x140752750
namespace f4m_140752750 {
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocator;  // BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>
struct BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140752750();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTArrayBSNavmeshInfoBSTArrayHeapAllocatorArrayScrap::FUN_140752750()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140752750

// @f4 0x140752780
namespace f4m_140752780 {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140752780();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSNavmeshInfoPtrArrayScrap::FUN_140752780()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140752780

// @f4 0x1407527b0
namespace f4m_1407527b0 {
struct NavMeshInfo;  // NavMeshInfo
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<NavMeshInfo*, BSScrapArrayAllocator>
struct NavMeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1407527b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NavMeshInfoPtrArrayScrap::FUN_1407527b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1407527b0

// @f4 0x1407527e0
namespace f4m_1407527e0 {
struct UInt64;  // unsigned___int64
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<unsigned___int64, BSScrapArrayAllocator>
struct UInt64ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1407527e0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void UInt64ArrayScrap::FUN_1407527e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1407527e0

// @f4 0x140752810
namespace f4m_140752810 {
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

    void FUN_140752810();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140752810()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140752810

// @f4 0x140752840
namespace f4m_140752840 {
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

    void FUN_140752840();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140752840()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140752840

// @f4 0x140752870
namespace f4m_140752870 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_140752870(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_140752870

// @f4 0x1407528a0
namespace f4m_1407528a0 {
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

    void FUN_1407528a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1407528a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1407528a0

// @f4 0x140752970
namespace f4m_140752970 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140754090(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140752970(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140754090(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140752970

// @f4 0x140752a30
namespace f4m_140752a30 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_1407540a0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140752a30(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1407540a0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140752a30

// @f4 0x140752d60
namespace f4m_140752d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14250e300(void*, void*);

int FUN_140752d60(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        FUN_14250e300(apArg2, apArg2);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    }
    return 1;
}
}   // namespace f4m_140752d60

// @f4 0x140752df0
namespace f4m_140752df0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140752df0(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140752df0

// @f4 0x140752e70
namespace f4m_140752e70 {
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

void* FUN_140752e70(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140752e70

// @f4 0x140752ec0
namespace f4m_140752ec0 {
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

void* FUN_140752ec0(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_140752ec0

// @f4 0x140752f10
namespace f4m_140752f10 {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14250e300(ManagedObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* FUN_140752f10(ManagedObject* object, uint32_t deleteFlags)
{
    FUN_14250e300(object);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140752f10

// @f4 0x140752f70
namespace f4m_140752f70 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfeb28;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140752f70(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfeb28;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140752f70

// @f4 0x140752fc0
namespace f4m_140752fc0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfeb28;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140752fc0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfeb28;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140752fc0
