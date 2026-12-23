// src/f4staging/f4blk_140cc0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x140ccd000
namespace f4m_140ccd000 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ccc440(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cd3d50(Object* object);

// Retries an operation until it succeeds.
void FUN_140ccd000(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ccc440(object, object->field_20, value, id, arg, extra))
        FUN_140cd3d50(object);
}
}   // namespace f4m_140ccd000

// @f4 0x140ccd090
namespace f4m_140ccd090 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ccc570(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cd3e60(Object* object);

// Retries an operation until it succeeds.
void FUN_140ccd090(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ccc570(object, object->field_20, value, id, arg, extra))
        FUN_140cd3e60(object);
}
}   // namespace f4m_140ccd090

// @f4 0x140ccd120
namespace f4m_140ccd120 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ccc6e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cd3f70(Object* object);

// Retries an operation until it succeeds.
void FUN_140ccd120(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ccc6e0(object, object->field_20, value, id, arg, extra))
        FUN_140cd3f70(object);
}
}   // namespace f4m_140ccd120

// @f4 0x140ccd1b0
namespace f4m_140ccd1b0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ccc850(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cd4080(Object* object);

// Retries an operation until it succeeds.
void FUN_140ccd1b0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ccc850(object, object->field_20, value, id, arg, extra))
        FUN_140cd4080(object);
}
}   // namespace f4m_140ccd1b0

// @f4 0x140ccd240
namespace f4m_140ccd240 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140ccc9c0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cd4190(Object* object);

// Retries an operation until it succeeds.
void FUN_140ccd240(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140ccc9c0(object, object->field_20, value, id, arg, extra))
        FUN_140cd4190(object);
}
}   // namespace f4m_140ccd240

// @f4 0x140ccd2d0
namespace f4m_140ccd2d0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_140cccb30(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140cd42a0(Object* object);

// Retries an operation until it succeeds.
void FUN_140ccd2d0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_140cccb30(object, object->field_20, value, id, arg, extra))
        FUN_140cd42a0(object);
}
}   // namespace f4m_140ccd2d0

// @f4 0x140ccd3d0
namespace f4m_140ccd3d0 {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::RangeInfo*>: a BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>.
class Anonymous_namespace_RangeInfoPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapArray* Anonymous_namespace_RangeInfoPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace f4m_140ccd3d0

// @f4 0x140ccd440
namespace f4m_140ccd440 {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::ReceiverData*>: a BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>.
class Anonymous_namespace_ReceiverDataPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapArray* Anonymous_namespace_ReceiverDataPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace f4m_140ccd440

// @f4 0x140ccd4b0
namespace f4m_140ccd4b0 {
class Anonymous_namespace_RangeInfo;  // `anonymous_namespace'::RangeInfo
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::RangeInfo*, BSScrapArrayAllocator>
class Anonymous_namespace_RangeInfoPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_RangeInfoPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_RangeInfoPtrScrapBSTArray* Anonymous_namespace_RangeInfoPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(Anonymous_namespace_RangeInfo*));
    return this;
}
}   // namespace f4m_140ccd4b0

// @f4 0x140ccd520
namespace f4m_140ccd520 {
class Anonymous_namespace_ReceiverData;  // `anonymous_namespace'::ReceiverData
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::ReceiverData*, BSScrapArrayAllocator>
class Anonymous_namespace_ReceiverDataPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_ReceiverDataPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_ReceiverDataPtrScrapBSTArray* Anonymous_namespace_ReceiverDataPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(Anonymous_namespace_ReceiverData*));
    return this;
}
}   // namespace f4m_140ccd520

// @f4 0x140ccd590
namespace f4m_140ccd590 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ccd590(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ccd590

// @f4 0x140ccd5b0
namespace f4m_140ccd5b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ccd5b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ccd5b0

// @f4 0x140ccd5d0
namespace f4m_140ccd5d0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140ccd5d0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140ccd5d0

// @f4 0x140ccd780
namespace f4m_140ccd780 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140CCD780 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD780();
};

// Starts unlocked with empty lists.
LockedLists140CCD780::LockedLists140CCD780() : flag(false)
{
}
}   // namespace f4m_140ccd780

// @f4 0x140ccd7f0
namespace f4m_140ccd7f0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140CCD7F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD7F0();
};

// Starts unlocked with empty lists.
LockedLists140CCD7F0::LockedLists140CCD7F0() : flag(false)
{
}
}   // namespace f4m_140ccd7f0

// @f4 0x140ccd860
namespace f4m_140ccd860 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140CCD860 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CCD860();
};

// Starts unlocked with empty lists.
LockedLists140CCD860::LockedLists140CCD860() : flag(false)
{
}
}   // namespace f4m_140ccd860
