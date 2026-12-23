// src/f4staging/f4blk_142490000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x142499020
namespace f4m_142499020 {
void FUN_141b10d00(void* array);
void FUN_141b10d50(void* array, void* functor, uint32_t count, uint32_t itemSize);

class BSScrapArrayAllocator;

struct ScrapArray {
    void* field0;
    void* field8;
    uint32_t field10;
    uint32_t reserved;
    BSTArrayBase array;
};

// src: modding community - BSTArray of 0x48-byte records with a BSScrapArrayAllocator,
// initialised with room for `count` elements.
ScrapArray* InitRecordScrapArray(ScrapArray* self, uint32_t count)
{
    self->field0 = nullptr;
    self->field8 = nullptr;
    self->field10 = 0;
    FUN_141b10d00(&self->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    FUN_141b10d50(&self->array, &functor, count, 0x48);
    return self;
}
}   // namespace f4m_142499020

// @f4 0x142499130
namespace f4m_142499130 {
void FUN_141b117a0(void* apThis);

void* FUN_142499130(void* apThis)
{
	FUN_141b117a0(apThis);
	return apThis;
}
}   // namespace f4m_142499130

// @f4 0x142499180
namespace f4m_142499180 {
struct Vector2 {
    Vector2* FUN_142499180(float angle);

    float x;
    float y;
};

// Sets the vector to the unit vector at the given angle (in radians) and returns it.
Vector2* Vector2::FUN_142499180(float angle)
{
    x = cosf(angle);
    y = sinf(angle);
    return this;
}
}   // namespace f4m_142499180

// @f4 0x1424993d0
namespace f4m_1424993d0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1];
    unsigned char m9; // +0x9
    uint8_t pada[0x6];
    unsigned char m10; // +0x10
    uint8_t pad11[0x4f];
    void* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_14302e0c0[];
void FUN_142557c50(void*, void*, void*, void*, void*, float, float, unsigned char);

Object* FUN_1424993d0(Object* apArg1, Object2* apArg2, void* apArg3, void* apArg4, void* apArg5, void* apArg6, void* apArg7, float apArg8, float apArg9, unsigned char apArg10)
{
    apArg1->m0 = DAT_14302e0c0;
    apArg1->m9 = apArg2->m10;
    FUN_142557c50(&apArg1->m10, apArg4, apArg5, apArg6, apArg7, apArg8, apArg9, apArg10);
    apArg1->m60 = apArg3;
    return apArg1;
}
}   // namespace f4m_1424993d0

// @f4 0x142499470
namespace f4m_142499470 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    unsigned char m8;
    uint8_t pad9[0x1f];
    Object4* m28;
    void* m30;
    float m38;
    float m3c;
    float m40;
    Object* FUN_142499470(void* apArg2, float apArg3, float apArg4, float apArg5, Object3* apArg6);
};

struct Object2
{
    void* __restrict m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned int m10;
    uint8_t pad14[0x4];
    int m18;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_14302e090[];
void FUN_141b10d00(void*);
void FUN_141b10d50(void*, void*, int, int);
void FUN_141b10f40(void*, void*, int, int, int);

Object* Object::FUN_142499470(void* apArg2, float apArg3, float apArg4, float apArg5, Object3* apArg6)
{
    StackObj30 tmp;
    void* allocatorVtable;
    allocatorVtable = DAT_142c49db8;
    auto t1 = (uint8_t*)this;
    Object2* sub = (Object2*)(t1 + 8);
    this->m0 = (DAT_14302e090);
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    auto t2 = (uint8_t*)sub;
    FUN_141b10d00(t2 + 0x18);
    tmp.m0 = allocatorVtable;
    tmp.m8 = sub;
    FUN_141b10d50((uint8_t*)sub + 0x18, &tmp, 0xa, 4);
    this->m38 = apArg3 * apArg3;
    this->m3c = apArg4;
    this->m40 = apArg5;
    this->m28 = (Object4*)apArg6;
    this->m30 = apArg2;
    if (0 != apArg6->m8)
    {
        apArg6->m18 = 0;
    }
    Object4* edges = this->m28;
    unsigned int hoist0 = edges->m18;
    unsigned int hoist1 = edges->m10;
    if ((hoist0 + 0xa) > hoist1)
    {
        tmp.m0 = allocatorVtable;
        tmp.m8 = edges;
        FUN_141b10f40((uint8_t*)edges + 0x18, &tmp, hoist1, hoist0 + 0xa, 0x28);
    }
    return this;
}
}   // namespace f4m_142499470

// @f4 0x142499590
namespace f4m_142499590 {
// The shared BSTArray header does not declare this constructor; call it by its
// placeholder as a free function taking the object pointer.
extern "C" void* FUN_141b10d00(void* array);

// Stand-in for the owning object, laid out from the fields this routine touches.
// src: reasoned name from the field layout (two array headers at +0x68 and +0x88)
class Owner {
public:
    uint64_t unk00, unk08, unk10, unk18;
    uint64_t field20;
    uint64_t unk28, unk30, unk38, unk40;
    uint64_t field48, field50, field58;
    uint32_t field60;
    uint32_t unk64;
    uint32_t array68;
    uint32_t unk6c;
    uint64_t field70, field78;
    uint32_t field80;
    uint32_t unk84;
    uint32_t array88;
    uint32_t unk8c;

    Owner* FUN_142499590();
};

Owner* Owner::FUN_142499590()
{
    field20 = 0;
    field48 = 0;
    field50 = 0;
    field58 = 0;
    field60 = 0;
    FUN_141b10d00(&array68);
    field70 = 0;
    field78 = 0;
    field80 = 0;
    FUN_141b10d00(&array88);
    return this;
}
}   // namespace f4m_142499590

// @f4 0x142499620
namespace f4m_142499620 {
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

    void FUN_142499620();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142499620()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142499620

// @f4 0x142499650
namespace f4m_142499650 {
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

    void FUN_142499650();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142499650()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142499650

// @f4 0x142499680
namespace f4m_142499680 {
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

    void FUN_142499680();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142499680()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142499680

// @f4 0x1424996b0
namespace f4m_1424996b0 {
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

    void FUN_1424996b0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424996b0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424996b0

// @f4 0x1424996e0
namespace f4m_1424996e0 {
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

    void FUN_1424996e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424996e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424996e0

// @f4 0x142499710
namespace f4m_142499710 {
extern void FUN_142499aa0(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_142499710(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_142499aa0(data);
                data += 0x90;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_142499710

// @f4 0x142499770
namespace f4m_142499770 {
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

    void FUN_142499770();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142499770()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142499770

// @f4 0x1424997a0
namespace f4m_1424997a0 {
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

    void FUN_1424997a0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424997a0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424997a0

// @f4 0x1424997d0
namespace f4m_1424997d0 {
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

    void FUN_1424997d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424997d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424997d0

// @f4 0x142499800
namespace f4m_142499800 {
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

    void FUN_142499800();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_142499800()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_142499800

// @f4 0x142499830
namespace f4m_142499830 {
// BSScrapArrayAllocator  // src: PDB 1.10.155
struct ScrapArrayAllocator
{
    void* pScrapHeap;      // +0x00
    void* pBuffer;         // +0x08
    uint32_t uiAllocSize;  // +0x10
};

// BSScrapArrayAllocator::Deallocate  // src: PDB 1.10.155
void FUN_141b114b0(ScrapArrayAllocator* apAllocator);
// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void FUN_141b10fc0(BSTArrayBase* apBase);

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct __declspec(align(8)) FastNavMeshEdgeLocationArray
{
    ScrapArrayAllocator allocator;  // +0x00
    BSTArrayBase base;              // +0x18
};

// BSTArray<FastNavMeshEdgeLocationProxy, BSScrapArrayAllocator>::~BSTArray  // src: PDB 1.10.155
void FUN_142499830(FastNavMeshEdgeLocationArray* this_)
{
    if (this_->allocator.pBuffer != nullptr)
    {
        FUN_141b114b0(&this_->allocator);
        this_->base.size = 0;
    }
    FUN_141b10fc0(&this_->base);
}
}   // namespace f4m_142499830

// @f4 0x142499860
namespace f4m_142499860 {
extern "C" void FUN_141b11960(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11990(void* self);

extern "C" void FUN_142499860(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint64_t*>(p + 8) != 0) {
        FUN_141b11960(self);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    FUN_141b10fc0(p + 0x18);
    FUN_141b11990(self);
}
}   // namespace f4m_142499860

// @f4 0x1424998a0
namespace f4m_1424998a0 {
extern "C" void FUN_141b11960(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11990(void* self);

extern "C" void FUN_1424998a0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (*reinterpret_cast<uint64_t*>(p + 8) != 0) {
        FUN_141b11960(self);
        *reinterpret_cast<uint32_t*>(p + 0x18) = 0;
    }
    FUN_141b10fc0(p + 0x18);
    FUN_141b11990(self);
}
}   // namespace f4m_1424998a0

// @f4 0x1424998e0
namespace f4m_1424998e0 {
struct Entry_1424998e0
{
    char data[0x90];
};

void FUN_142499aa0(Entry_1424998e0* entry) throw();

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

struct Owner_1424998e0
{
    void* unknown00;                // 0x00
    Entry_1424998e0* data;          // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_FUN_141b10fc0 base;    // 0x18
};

void FUN_141b114b0(Owner_1424998e0* owner) throw();
void FUN_141b10fc0(BSTArrayBase* base) throw();

void FUN_1424998e0(Owner_1424998e0* owner)
{
    Entry_1424998e0* entry = owner->data;
    if (entry)
    {
        uint32_t count = owner->base.size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                FUN_142499aa0(entry);
                ++entry;
            } while (--n);
        }
        FUN_141b114b0(owner);
        owner->base.size = 0;
    }
    FUN_141b10fc0(&owner->base);
}
}   // namespace f4m_1424998e0

// @f4 0x1424999d0
namespace f4m_1424999d0 {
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

    void FUN_1424999d0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424999d0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424999d0

// @f4 0x142499a00
namespace f4m_142499a00 {
extern "C" void FUN_141b10fc0(BSTArrayBase* base) throw();
extern "C" void FUN_141b114b0(void* allocator) throw();
extern "C" void FUN_14252a0e0(void* obj) throw();

extern const void* const DAT_14302e0c0[];

struct BSScrapArrayAllocatorData {
    void* allocator;
    void* data;
    uint64_t pad10;
};

struct PathSmootherRayCastBuildNodesForLargeZDeltaData {
    BSScrapArrayAllocatorData allocator;
    BSTArrayBase base;
};

class IPathSmootherRayCast {
public:
    virtual ~IPathSmootherRayCast() throw();
};

namespace {

class PathSmootherRayCastBuildNodesForLargeZDelta : public IPathSmootherRayCast {
public:
    virtual ~PathSmootherRayCastBuildNodesForLargeZDelta() throw();

    uint64_t pad08;
    PathSmootherRayCastBuildNodesForLargeZDeltaData nodes;
};

// src: PC_PDB_2019 0x142499a00
PathSmootherRayCastBuildNodesForLargeZDelta::~PathSmootherRayCastBuildNodesForLargeZDelta() throw()
{
    PathSmootherRayCastBuildNodesForLargeZDeltaData* nodesPtr = &nodes;
    *reinterpret_cast<const void* const**>(this) = DAT_14302e0c0;
    if (nodesPtr->allocator.data) {
        FUN_141b114b0(&nodesPtr->allocator);
        nodesPtr->base.size = 0;
    }
    FUN_141b10fc0(&nodesPtr->base);
}

}
}   // namespace f4m_142499a00

// @f4 0x142499aa0
namespace f4m_142499aa0 {
void FUN_141b114b0(void*);
void FUN_141b10fc0(void*);

struct RefObject {
    void** vtbl;
    uint32_t refCount;
};

struct Arr {
    uint64_t header;
    void* data;
    uint64_t capacity;
    uint32_t size;
};

struct Target {
    uint8_t pad0[0x20];
    RefObject* ref20;
    uint8_t pad28[0x20];
    RefObject* ref48;
    Arr arrA;
    Arr arrB;
};

static inline void Release(RefObject* obj)
{
    if (obj)
    {
        if (_InterlockedDecrement((long*)((uint8_t*)obj + 8)) == 0)
        {
            ((void(*)(RefObject*, int))obj->vtbl[0])(obj, 1);
        }
    }
}

static inline void ClearArr(Arr* a)
{
    if (a->data != 0)
    {
        FUN_141b114b0(a);
        a->size = 0;
    }
    FUN_141b10fc0(&a->size);
}

void FUN_142499aa0(Target* t)
{
    ClearArr(&t->arrB);
    ClearArr(&t->arrA);
    Release(t->ref48);
    Release(t->ref20);
}
}   // namespace f4m_142499aa0

// @f4 0x142499b30
namespace f4m_142499b30 {
// Reference-counted object released here.  src: reasoned name
struct RefObject;

struct RefVtbl {
    void (*release)(RefObject* self, int mode);    // +0
};

struct RefObject {
    RefVtbl* vtable;            // +0
    volatile long refCount;     // +8
};

// Owner of the two references.  src: reasoned name
struct RefOwner {
    char pad000[0x20];
    RefObject* second;          // +0x20
    char pad028[0x20];
    RefObject* first;           // +0x48
};

// Releases both references held by the object.  src: reasoned name
void FUN_142499b30(RefOwner* self)
{
    RefObject* first = self->first;
    if (first && _InterlockedDecrement(&first->refCount) == 0)
        first->vtable->release(first, 1);

    RefObject* second = self->second;
    if (second && _InterlockedDecrement(&second->refCount) == 0)
        second->vtable->release(second, 1);
}
}   // namespace f4m_142499b30

// @f4 0x142499bd0
namespace f4m_142499bd0 {
class SharedResource {
public:
    virtual ~SharedResource();

    volatile long refCount;
};

struct ResourcePointer {
    ResourcePointer& operator=(const ResourcePointer& other) {
        SharedResource* incoming = other.object;
        SharedResource* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    SharedResource* object;
};

struct ShaderBinding {
    ShaderBinding& FUN_142499bd0(const ShaderBinding& other);

    uint64_t key;
    uint16_t slot;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t unk1c;
    ResourcePointer resource;
};

// Copy-assigns the binding.
ShaderBinding& ShaderBinding::FUN_142499bd0(const ShaderBinding& other) {
    key = other.key;
    slot = other.slot;
    a = other.a;
    b = other.b;
    c = other.c;
    resource = other.resource;
    return *this;
}
}   // namespace f4m_142499bd0

// @f4 0x142499e40
namespace f4m_142499e40 {
// src: PC_PDB_2019 0x142499e40
struct BSFastNavmeshEdgeLocation;
// src: PC_PDB_2019 0x142499e40
struct BSFastNavmeshEdgeHandle;
// src: PC_PDB_2019 0x142499e40
enum EDGE_EXTRA_INFO_TYPE : int;

// src: symbol map 0x142557d20
class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    // src: symbol map 0x142557d20
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);
};

struct EdgeFilter_142499e40;

bool FUN_142499f80(EdgeFilter_142499e40*, const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeHandle&, EDGE_EXTRA_INFO_TYPE);

struct LineOfSightCheck_142499e40 {
    virtual void unk00();
    virtual bool unk08(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest);
};

struct LineOfSightAdapter_142499e40 {
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType) {
        bool bResult = false;
        if (!pCheck || pCheck->unk08(arSource, arDest)) {
            bResult = aEdgeType != 1;
        }
        return bResult;
    }

    LineOfSightCheck_142499e40* pCheck;
};

struct Wrapper_142499e40 {
    EdgeFilter_142499e40* pFilter;
    PathSmootherAddNodeForLargeZDeltaFunctor* pAddNode;
    LineOfSightAdapter_142499e40* pLineOfSight;
};

// src: PC_PDB_2019 0x142499e40
bool FUN_142499e40(Wrapper_142499e40* apThis, const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType) {
    if (FUN_142499f80(apThis->pFilter, arSource, arDest, aEdgeType)
        && (*apThis->pAddNode)(arSource, arDest, aEdgeType)
        && (*apThis->pLineOfSight)(arSource, arDest, aEdgeType)) {
        return true;
    }
    return false;
}
}   // namespace f4m_142499e40

// @f4 0x142499ed0
namespace f4m_142499ed0 {
class Inner {
public:
    virtual void Slot0();
    virtual bool Check();
};

class Holder {
public:
    bool Test(void* a, void* b, int mode);

    Inner* obj;
};

bool Holder::Test(void* a, void* b, int mode)
{
    Inner* o = obj;
    bool result = true;
    if (o) {
        result = o->Check();
    }
    if (result) {
        result = (mode != 1);
    }
    return result;
}
}   // namespace f4m_142499ed0

// @f4 0x142499f00
namespace f4m_142499f00 {
struct Vector16 {
    float x;
    float y;
    float z;
    float w;
};

bool FUN_1424aedf0(void* source, uint16_t index, uint32_t flags, Vector16* first, Vector16* second);
bool FUN_1424c86b0(void* shape, float radius, Vector16* first, Vector16* second);

struct ClearanceVisitor {
    uint32_t FUN_142499f00(void* source, uint16_t index, uint32_t flags);

    uint64_t unk00;
    uint8_t shape[0xc];
    float radius;
    bool blocked;
};

// Records whether the segment is clear of the shape.
uint32_t ClearanceVisitor::FUN_142499f00(void* source, uint16_t index, uint32_t flags) {
    Vector16 second;
    Vector16 first;
    blocked = FUN_1424aedf0(source, index, flags, &first, &second) && !FUN_1424c86b0(shape, radius, &first, &second);
    return blocked != false;
}
}   // namespace f4m_142499f00

// @f4 0x142499f80
namespace f4m_142499f80 {
// One navmesh triangle (24 bytes); only what this function needs.
struct BSNavmeshTriangle {
    unsigned short ausVertices[3];        // 0x00
    unsigned short ausEdges[3];           // 0x06
    float fCoverValue;                    // 0x0c
    unsigned int uiCoverFlags;            // 0x10
    unsigned char ucFlag0 : 1;            // 0x14 bit 0
    unsigned char ucFlag1 : 1;            //      bit 1
    unsigned char bLedge : 1;             //      bit 2
    unsigned char ucFlag3 : 1;            //      bit 3
    unsigned char bWater : 1;             //      bit 4
};

// src: PC_PDB_2019 (class key); only what this function needs
class BSNavmesh {
public:
    char acUnknown[0x28];                 // 0x00
    BSNavmeshTriangle* pTriangles;        // 0x28 (BSTArray data)
};

// src: PC_PDB_2019 (layout)
struct BSFastNavmeshTriHandle {
    const BSNavmeshTriangle* GetTriangle() const { return pNavmesh ? &pNavmesh->pTriangles[usTriangle] : 0; }

    BSNavmesh* pNavmesh;                  // 0x00
    unsigned short usTriangle;            // 0x08
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle {
    int iEdgeIndex;                       // 0x10
};

struct BSFastNavmeshEdgeLocation : public BSFastNavmeshEdgeHandle {
    NiPoint3 Location;                    // 0x18
};

enum EDGE_EXTRA_INFO_TYPE {
    EDGE_EXTRA_INFO_NONE = -1,            // reasoned names
    EDGE_EXTRA_INFO_PORTAL = 0,
    EDGE_EXTRA_INFO_LEDGE_UP = 1
};

namespace {

// Lets a path cross only flat, dry edges.  src: PC_PDB_2019 (name); flag names reasoned
class EdgeFilterFunctor_NoLedgesNoWater {
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    unsigned char ucOption0 : 1;          // bit 0
    unsigned char ucOption1 : 1;          // bit 1
    unsigned char ucOption2 : 1;          // bit 2
    unsigned char bAllowWater : 1;        // bit 3
    unsigned char bAvoidFlag0 : 1;        // bit 4
};

// src: PC_PDB_2019 0x142499f80
bool EdgeFilterFunctor_NoLedgesNoWater::operator()(const BSFastNavmeshEdgeLocation& arSource, const BSFastNavmeshEdgeHandle& arDest,
                                                     EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    const BSNavmeshTriangle* pSourceTri = arSource.GetTriangle();
    const BSNavmeshTriangle* pDestTri = arDest.GetTriangle();
    if (!pSourceTri || !pDestTri)
        return false;

    // Q14: the order of these flag reads is the one that reproduces the game's instruction order
    const bool bSourceLedge = pSourceTri->bLedge;
    const bool bDestFlag0 = pDestTri->ucFlag0;
    const bool bDestLedge = pDestTri->bLedge;
    const bool bIgnoreFlag0 = !bAvoidFlag0;
    const bool bDestWater = pDestTri->bWater;
    const bool bAllowsWater = bAllowWater;

    if (aEdgeType != EDGE_EXTRA_INFO_NONE && aEdgeType != EDGE_EXTRA_INFO_PORTAL)
        return false;
    if (bSourceLedge || bDestLedge)
        return false;
    if (!bIgnoreFlag0 && bDestFlag0)
        return false;
    if (!bAllowsWater && bDestWater)
        return false;
    return true;
}

} // namespace
}   // namespace f4m_142499f80
