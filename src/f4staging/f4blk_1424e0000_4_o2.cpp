// src/f4staging/f4blk_1424e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1424e4000
namespace f4m_1424e4000 {
// A reference-counted engine object; the shared count is its first word.
// src: reasoned name
struct RefCountedObject
{
    volatile long refCount;  // 0x00
};

// A strong pointer that owns one reference to a RefCountedObject.  src: reasoned name
struct RefPtr
{
    RefCountedObject* ptr;  // 0x00

    RefPtr& operator=(RefCountedObject* object);
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* heap, int32_t* state);
extern "C" void FUN_141b0f2e0(void* heap, void* block, int32_t mode);
extern "C" void FUN_1424e3cb0(RefCountedObject* object);

// Takes a reference to the new object, drops the old one and frees the old object
// through the engine heap when its last reference goes away.
// src: reasoned name
RefPtr& RefPtr::operator=(RefCountedObject* object)
{
    RefCountedObject* old = this->ptr;
    if (object != old)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        this->ptr = object;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
            {
                FUN_1424e3cb0(old);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(DAT_1438cc980, old, 0);
            }
        }
    }
    return *this;
}
}   // namespace f4m_1424e4000

// @f4 0x1424e40b0
namespace f4m_1424e40b0 {
struct NiPoint4 {
    float x, y, z, w;
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) { Set(pt.x, pt.y, pt.z, pt.w); return *this; }
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

namespace BSNavmeshMath {
class OrientedBoundingBox {
public:
    OrientedBoundingBox& operator=(const OrientedBoundingBox& __that);
    NiTransform Transform;
    NiPoint3 MinLocalPos;
    NiPoint3 MaxLocalPos;
    float pad;
};

// src: PC_PDB_2019 0x1424e40b0
OrientedBoundingBox& OrientedBoundingBox::operator=(const OrientedBoundingBox& __that)
{
    Transform = __that.Transform;
    MinLocalPos = __that.MinLocalPos;
    MaxLocalPos = __that.MaxLocalPos;
    return *this;
}
}
}   // namespace f4m_1424e40b0

// @f4 0x1424e4160
namespace f4m_1424e4160 {
struct Object_1424e4160
{
    bool FUN_1424e4160() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object_1424e4160::FUN_1424e4160() const
{
    return value == NULL;
}
}   // namespace f4m_1424e4160

// @f4 0x1424e4170
namespace f4m_1424e4170 {
class NiObject {
public:
    bool FUN_1424e4170(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e4170(const NiObject* other)
{
    return vtable == other->vtable;
}
}   // namespace f4m_1424e4170

// @f4 0x1424e4180
namespace f4m_1424e4180 {
class NiObject {
public:
    bool FUN_1424e4180(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e4180(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e4180

// @f4 0x1424e4190
namespace f4m_1424e4190 {
class NiObject {
public:
    bool FUN_1424e4190(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e4190(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e4190

// @f4 0x1424e41a0
namespace f4m_1424e41a0 {
class NiObject {
public:
    bool FUN_1424e41a0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e41a0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41a0

// @f4 0x1424e41b0
namespace f4m_1424e41b0 {
class NiObject {
public:
    bool FUN_1424e41b0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e41b0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41b0

// @f4 0x1424e41c0
namespace f4m_1424e41c0 {
class NiObject {
public:
    bool FUN_1424e41c0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e41c0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41c0

// @f4 0x1424e41d0
namespace f4m_1424e41d0 {
class NiObject {
public:
    bool FUN_1424e41d0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e41d0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41d0

// @f4 0x1424e41e0
namespace f4m_1424e41e0 {
class NiObject {
public:
    bool FUN_1424e41e0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e41e0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41e0

// @f4 0x1424e41f0
namespace f4m_1424e41f0 {
class NiObject {
public:
    bool FUN_1424e41f0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1424e41f0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1424e41f0

// @f4 0x1424e4200
namespace f4m_1424e4200 {
struct Object_1424e4200
{
    uint64_t* FUN_1424e4200(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1424e4200::FUN_1424e4200(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424e4200

// @f4 0x1424e4210
namespace f4m_1424e4210 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt8Stride24(const uint32_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 9;
}
}   // namespace f4m_1424e4210

// @f4 0x1424e4220
namespace f4m_1424e4220 {
// src: reasoned - returns *self + idx*48
void* FUN_1424e4220(void* self, int idx)
{
    return (char*)*(void**)self + (unsigned long long)(unsigned int)idx * 48ULL;
}
}   // namespace f4m_1424e4220

// @f4 0x1424e4230
namespace f4m_1424e4230 {
// src: reasoned - returns *self + idx*192
void* FUN_1424e4230(void* self, int idx)
{
    return (char*)*(void**)self + (unsigned long long)(unsigned int)idx * 192ULL;
}
}   // namespace f4m_1424e4230

// @f4 0x1424e4240
namespace f4m_1424e4240 {
struct Entry128 {
    char bytes[0x80];
};

// Returns the address of entry `index` in the array of 0x80-byte entries the object points to.
Entry128* FUN_1424e4240(Entry128** entries, unsigned int index)
{
    return *entries + index;
}
}   // namespace f4m_1424e4240

// @f4 0x1424e4250
namespace f4m_1424e4250 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8Stride38(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0x38;
}
}   // namespace f4m_1424e4250

// @f4 0x1424e4260
namespace f4m_1424e4260 {
struct Object_1424e4260
{
    uint64_t* FUN_1424e4260(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1424e4260::FUN_1424e4260(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424e4260

// @f4 0x1424e4270
namespace f4m_1424e4270 {
struct Object_1424e4270
{
    uint64_t* FUN_1424e4270(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_1424e4270::FUN_1424e4270(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_1424e4270

// @f4 0x1424e4280
namespace f4m_1424e4280 {
void FUN_141b45660();

typedef void (*TestFunction)();

// The "safe bool" conversion of a handle: FUN_141b45660 when the handle's pointer is set, otherwise null.
TestFunction FUN_1424e4280(void** handle)
{
    if (*handle == 0) {
        return 0;
    }
    return &FUN_141b45660;
}
}   // namespace f4m_1424e4280

// @f4 0x1424e42a0
namespace f4m_1424e42a0 {
__int64 FUN_1424e42a0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42a0

// @f4 0x1424e42b0
namespace f4m_1424e42b0 {
__int64 FUN_1424e42b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42b0

// @f4 0x1424e42c0
namespace f4m_1424e42c0 {
__int64 FUN_1424e42c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42c0

// @f4 0x1424e42d0
namespace f4m_1424e42d0 {
struct Object_1424e42d0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1424e42d0(const Object_1424e42d0* object)
{
    return object->value;
}
}   // namespace f4m_1424e42d0

// @f4 0x1424e42e0
namespace f4m_1424e42e0 {
__int64 FUN_1424e42e0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42e0

// @f4 0x1424e42f0
namespace f4m_1424e42f0 {
__int64 FUN_1424e42f0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e42f0

// @f4 0x1424e4300
namespace f4m_1424e4300 {
__int64 FUN_1424e4300(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4300

// @f4 0x1424e4310
namespace f4m_1424e4310 {
struct Object_1424e4310
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1424e4310(const Object_1424e4310* object)
{
    return object->value;
}
}   // namespace f4m_1424e4310

// @f4 0x1424e4320
namespace f4m_1424e4320 {
__int64 FUN_1424e4320(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4320

// @f4 0x1424e4330
namespace f4m_1424e4330 {
__int64 FUN_1424e4330(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4330

// @f4 0x1424e4340
namespace f4m_1424e4340 {
__int64 FUN_1424e4340(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1424e4340

// @f4 0x1424e4350
namespace f4m_1424e4350 {
struct Object_1424e4350
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1424e4350(const Object_1424e4350* object)
{
    return object->value;
}
}   // namespace f4m_1424e4350

// @f4 0x1424e4360
namespace f4m_1424e4360 {
struct Object_1424e4360
{
    Object_1424e4360& FUN_1424e4360();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object_1424e4360& Object_1424e4360::FUN_1424e4360()
{
    value += 0xc0;
    return *this;
}
}   // namespace f4m_1424e4360

// @f4 0x1424e4370
namespace f4m_1424e4370 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1424e4370(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1424e4370

// @f4 0x1424e4380
namespace f4m_1424e4380 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1424e4380(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1424e4380

// @f4 0x1424e4390
namespace f4m_1424e4390 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1424e4390(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace f4m_1424e4390

// @f4 0x1424e43a0
namespace f4m_1424e43a0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1424e43a0(Obj* self) { self->m_value += 0x20; return self; }
}   // namespace f4m_1424e43a0

// @f4 0x1424e43b0
namespace f4m_1424e43b0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1424e43b0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1424e43b0

// @f4 0x1424e43c0
namespace f4m_1424e43c0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1424e43c0(Obj* self) { self->m_value += 0x24; return self; }
}   // namespace f4m_1424e43c0

// @f4 0x1424e43d0
namespace f4m_1424e43d0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_1424e43d0(Obj* self) { self->m_value += 0x30; return self; }
}   // namespace f4m_1424e43d0

// @f4 0x1424e43e0
namespace f4m_1424e43e0 {
struct Object_1424e43e0
{
    Object_1424e43e0& FUN_1424e43e0();

    uint64_t value; // 0x00
};

// Advances the value by 0xc0 and returns the object.
Object_1424e43e0& Object_1424e43e0::FUN_1424e43e0()
{
    value += 0xc0;
    return *this;
}
}   // namespace f4m_1424e43e0

// @f4 0x1424e43f0
namespace f4m_1424e43f0 {
// FUN_1424e43f0: adds 0x80 to the qword it points to, returns the pointer.
__int64 *FUN_1424e43f0(__int64 *x)
{
    *x += 0x80;
    return x;
}
}   // namespace f4m_1424e43f0

// @f4 0x1424e4400
namespace f4m_1424e4400 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary100_1424e4400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x100;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_1424e4400

// @f4 0x1424e4430
namespace f4m_1424e4430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424e3cb0(void*, int);

void* FUN_1424e4430(void* apArg1, int apArg2)
{
    FUN_1424e3cb0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424e4430

// @f4 0x1424e4490
namespace f4m_1424e4490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424e3d60(void*, int);

void* FUN_1424e4490(void* apArg1, int apArg2)
{
    FUN_1424e3d60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424e4490

// @f4 0x1424e44f0
namespace f4m_1424e44f0 {
struct RenderResource
{
    virtual ~RenderResource();
    long references;
};

struct RenderBuffer
{
    virtual ~RenderBuffer();
    uint64_t bufferState[5];
    long references;
};

struct RenderBinding
{
    const void* dispatch;
    RenderResource* resource;
    uint64_t bindingState;
    RenderBuffer* buffer;
};

template <class Resource>
inline void ReleaseResource(Resource* resource)
{
    if (resource && !_InterlockedDecrement(&resource->references))
        delete resource;
}

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

RenderBinding* FUN_1424e44f0(RenderBinding* binding, uint32_t deletionFlags)
{
    ReleaseResource(binding->buffer);
    ReleaseResource(binding->resource);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, binding, false);
    }
    return binding;
}
}   // namespace f4m_1424e44f0

// @f4 0x1424e4580
namespace f4m_1424e4580 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;
struct Ref{virtual void DeleteThis(unsigned);void* field08;void* field10;void* field18;void* field20;void* field28;long count;};struct Part{void FUN_1407620b0();};struct Object{void* field0;Ref* first;Ref* second;Part part;Object* FUN_1424e4580(unsigned);};Object* Object::FUN_1424e4580(unsigned flags){part.FUN_1407620b0();Ref* p=second;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis(1);p=first;if(p&&!_InterlockedDecrement(&p->count))p->DeleteThis(1);if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,false);}return this;}
}   // namespace f4m_1424e4580

// @f4 0x1424e4620
namespace f4m_1424e4620 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x70];
    Object2* m70; // +0x70
    uint8_t pad78[0x18];
    unsigned char m90; // +0x90
    uint8_t pad91[0x17];
    unsigned char ma8; // +0xa8
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1407620b0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1424e4620(Object* apArg1, int apArg2)
{
    FUN_1407620b0(&apArg1->ma8);
    FUN_1407620b0(&apArg1->m90);
    if (apArg1->m70 != 0)
    {
        Object2* value3 = apArg1->m70;
        if (_InterlockedDecrement((long*)&apArg1->m70->m30) == 0)
        {
            value3->vf0(1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1424e4620

// @f4 0x1424e46c0
namespace f4m_1424e46c0 {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(NavMeshInfo* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NavMeshInfoPtrArray::Add(NavMeshInfo* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NavMeshInfo*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NavMeshInfo**>(data)[index]) NavMeshInfo*(item);
    }
    return index;
}
}   // namespace f4m_1424e46c0

// @f4 0x1424e4720
namespace f4m_1424e4720 {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;
struct Type4_18;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	unsigned __int64 u10;
	Type4_18* p18;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
	unsigned __int64 u10;
	Type4_18* p18;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};

struct Type4_18
{
	char pad00[0x30];
	volatile long u30;
};



unsigned int FUN_1424e4720(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x20);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->p8 = apArg1->p8;
	Type3_8* v3 = (Type3_8*)apArg1->p8;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->u10 = apArg1->u10;
	v2->p18 = apArg1->p18;
	Type4_18* v4 = (Type4_18*)apArg1->p18;
	if (v4)
	{
	_InterlockedIncrement(&v4->u30);
	}
	}
	}
	return v1;
}
}   // namespace f4m_1424e4720

// @f4 0x1424e47c0
namespace f4m_1424e47c0 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray_1424e47c0 : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t FUN_1424e47c0(ItemArray_1424e47c0* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1424e47c0

// @f4 0x1424e4800
namespace f4m_1424e4800 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1424e4800();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1424e4800()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 36);
}
}   // namespace f4m_1424e4800

// @f4 0x1424e4840
namespace f4m_1424e4840 {
extern const unsigned char DAT_142c496c8[];  // BSTArrayBase::IAllocatorFunctor vftable
extern const unsigned char DAT_142c4a948[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable

// BSTArray<NiPointer<BSNavmeshObstacleData>,BSTArrayHeapAllocator>::BSTArray(copy)  // src: PDB 1.10.155
extern void FUN_1424e2ec0(void* aDst, const void* aSrc);

// NavMesh  // src: PDB 1.10.155
struct NavMesh
{
    char pad[0x30];
    volatile long refCount;  // 0x30
};

// The dynamic list of obstacles carried by a replacement record.  // src: PDB 1.10.155
struct ObstacleArray
{
    char data[0x18];
};

// DynamicNavmesh::BuildThread::NavmeshReplacementRecord  // src: PDB 1.10.155
struct NavmeshReplacementRecord
{
    void* pInfo;                 // 0x00
    NavMesh* spNewNavmesh;       // 0x08
    NavMesh* spOriginalNavmesh;  // 0x10
    ObstacleArray spObstaclesA;  // 0x18
};

// BSTArray<NavmeshReplacementRecord,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct ReplacementArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const unsigned char* vftable;
    ReplacementArray* allocator;
};

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t FUN_1424e4840(ReplacementArray* array, const NavmeshReplacementRecord* aValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = array;
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
        array->allocator.capacity, sizeof(NavmeshReplacementRecord));
    arFunctor.vftable = DAT_142c496c8;

    if (index != 0xFFFFFFFFu)
    {
        NavmeshReplacementRecord* element =
            reinterpret_cast<NavmeshReplacementRecord*>(array->allocator.data) + index;
        if (element != nullptr)
        {
            element->pInfo = aValue->pInfo;
            element->spNewNavmesh = aValue->spNewNavmesh;
            if (aValue->spNewNavmesh != nullptr)
                _InterlockedIncrement(&aValue->spNewNavmesh->refCount);
            element->spOriginalNavmesh = aValue->spOriginalNavmesh;
            if (aValue->spOriginalNavmesh != nullptr)
                _InterlockedIncrement(&aValue->spOriginalNavmesh->refCount);
            FUN_1424e2ec0(&element->spObstaclesA, &aValue->spObstaclesA);
        }
    }
    return index;
}
}   // namespace f4m_1424e4840

// @f4 0x1424e48f0
namespace f4m_1424e48f0 {
extern void FUN_1424e2080(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeC0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0xc0);
    if (index != UINT32_MAX) {
        FUN_1424e2080(fields, index, 1, value);
    }
    return index;
}
}   // namespace f4m_1424e48f0

// @f4 0x1424e4a20
namespace f4m_1424e4a20 {
// DynamicNavmesh::PrecutActivationRecord  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct PrecutActivationRecord {
    PrecutActivationRecord() : weight(1.0f) {}

    uint8_t unset00[0x4C];  // src: reasoned (not set by the constructor)
    float weight;  // src: reasoned (1 by default)
    uint8_t unset50[0x30];
};

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t PrecutActivationRecordArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PrecutActivationRecord));
    if (index != (uint32_t)-1) {
        new (&static_cast<PrecutActivationRecord*>(data)[index]) PrecutActivationRecord;
    }
    return index;
}
}   // namespace f4m_1424e4a20

// @f4 0x1424e4a70
namespace f4m_1424e4a70 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x6];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned short u20;
	char pad22[0x6];
	unsigned int u28;
	char pad2c[0x4];
	unsigned int u30;
	char pad34[0x4];
};



unsigned int FUN_1424e4a70(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x38);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_8* v2 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u8 = (unsigned short)apArg1->u8;
	v2->u10 = apArg1->u10;
	v2->u18 = apArg1->u18;
	v2->u20 = (unsigned short)apArg1->u20;
	v2->u28 = apArg1->u28;
	v2->u30 = apArg1->u30;
	}
	}
	return v1;
}
}   // namespace f4m_1424e4a70

// @f4 0x1424e4b00
namespace f4m_1424e4b00 {
void FUN_14021ed80(void* member, const uint32_t* key);

// Hands the key it is given, by address, to FUN_14021ed80 for the object's member at +0x20.
void FUN_1424e4b00(char* object, uint32_t key)
{
    FUN_14021ed80(object + 0x20, &key);
}
}   // namespace f4m_1424e4b00

// @f4 0x1424e4b20
namespace f4m_1424e4b20 {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMeshInfo*));
}
}   // namespace f4m_1424e4b20

// @f4 0x1424e4b60
namespace f4m_1424e4b60 {
struct DynamicNavmesh_BuildThread_InjectedNavmeshRecord;  // DynamicNavmesh::BuildThread::InjectedNavmeshRecord

// BSTArray<DynamicNavmesh::BuildThread::InjectedNavmeshRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_InjectedNavmeshRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_InjectedNavmeshRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(DynamicNavmesh::BuildThread::InjectedNavmeshRecord) */);
}
}   // namespace f4m_1424e4b60

// @f4 0x1424e4ba0
namespace f4m_1424e4ba0 {
struct DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjection;  // `DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection
class ScrapHeap;

// BSTArray<`DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection, BSScrapArrayAllocator>
struct DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_InjectNewNavmeshesVoid_5_NavmeshInjectionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`DynamicNavmesh::BuildThread::InjectNewNavmeshes(void)'::`5'::NavmeshInjection) */);
}
}   // namespace f4m_1424e4ba0

// @f4 0x1424e4be0
namespace f4m_1424e4be0 {
struct DynamicNavmesh_NavmeshPartition;  // DynamicNavmesh::NavmeshPartition
class ScrapHeap;

// BSTArray<DynamicNavmesh::NavmeshPartition, BSScrapArrayAllocator>
struct DynamicNavmesh_NavmeshPartitionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_NavmeshPartitionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 36  /* sizeof(DynamicNavmesh::NavmeshPartition) */);
}
}   // namespace f4m_1424e4be0

// @f4 0x1424e4c20
namespace f4m_1424e4c20 {
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecord;  // DynamicNavmesh::BuildThread::NavmeshReplacementRecord

// BSTArray<DynamicNavmesh::BuildThread::NavmeshReplacementRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_NavmeshReplacementRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(DynamicNavmesh::BuildThread::NavmeshReplacementRecord) */);
}
}   // namespace f4m_1424e4c20

// @f4 0x1424e4c60
namespace f4m_1424e4c60 {
struct DynamicNavmesh_OperationRecord;  // DynamicNavmesh::OperationRecord

// BSTArray<DynamicNavmesh::OperationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_OperationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_OperationRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 192  /* sizeof(DynamicNavmesh::OperationRecord) */);
}
}   // namespace f4m_1424e4c60

// @f4 0x1424e4ca0
namespace f4m_1424e4ca0 {
struct DynamicNavmesh_PrecutActivationRecord;  // DynamicNavmesh::PrecutActivationRecord

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_PrecutActivationRecordArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 128  /* sizeof(DynamicNavmesh::PrecutActivationRecord) */);
}
}   // namespace f4m_1424e4ca0

// @f4 0x1424e4ce0
namespace f4m_1424e4ce0 {
struct DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLink;  // `DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink
class ScrapHeap;

// BSTArray<`DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink, BSScrapArrayAllocator>
struct DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLinkArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DynamicNavmesh_BuildThread_ConnectExternalPortalsVoid_2_ValidPortalLinkArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(`DynamicNavmesh::BuildThread::ConnectExternalPortals(void)'::`2'::ValidPortalLink) */);
}
}   // namespace f4m_1424e4ce0

// @f4 0x1424e4d40
namespace f4m_1424e4d40 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1424e4d40(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1424e4d40

// @f4 0x1424e4ee0
namespace f4m_1424e4ee0 {
struct NavMeshInfo;  // NavMeshInfo

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NavMeshInfoPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1424e4ee0

// @f4 0x1424e4f10
namespace f4m_1424e4f10 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    Object5* m0; // +0x0
    uint8_t pad8[0x8];
    Object4* m10; // +0x10
};

struct Object4
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Object5
{
    virtual void vf0(int);
    int m8; // +0x8
};


void FUN_141b111f0(Object*);

void FUN_1424e4f10(Object* apArg1, unsigned char apArg2)
{
    Object3* value8 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m10 != 0)
                {
                    Object4* value5 = cur->m10;
                    if (_InterlockedDecrement((long*)&cur->m10->m30) == 0)
                    {
                        value5->vf0(1);
                    }
                }
                if (cur->m0 != 0)
                {
                    Object5* value6 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->m8) == 0)
                    {
                        value6->vf0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x20);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            FUN_141b111f0(apArg1);
        }
        apArg1->m10 = 0;
        value8 = value7;
    }
}
}   // namespace f4m_1424e4f10

// @f4 0x1424e4fb0
namespace f4m_1424e4fb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1424e4fb0(bool enable);
};

void NiCamera::FUN_1424e4fb0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1424e4fb0

// @f4 0x1424e4fe0
namespace f4m_1424e4fe0 {
struct ScrapHeap;

struct ScrapArrayStorage
{
    ScrapHeap* heap;
    void* entries;
    uint32_t capacity;
};

void FUN_141b114b0(ScrapArrayStorage* storage);

struct ScrapArray
{
    ScrapArrayStorage storage;
    uint32_t count;

    void FUN_1424e4fe0(bool freeStorage);
};

void ScrapArray::FUN_1424e4fe0(bool freeStorage)
{
    if (storage.entries)
    {
        if (freeStorage)
            FUN_141b114b0(&storage);
        count = 0;
    }
}
}   // namespace f4m_1424e4fe0
