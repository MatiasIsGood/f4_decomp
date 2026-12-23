// src/f4staging/f4blk_1423b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1423bb000
namespace f4m_1423bb000 {
struct CountedRep {
    void* field00;
    void* field08;
    void* field10;
    int32_t refCount;
};

struct HolderOfReps {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    CountedRep* rep40;
    CountedRep* rep48;
    CountedRep* rep50;
    CountedRep* rep58;
    CountedRep* rep60;
    CountedRep* rep68;
    CountedRep* rep70;
};

void FUN_1421aca00(CountedRep* rep);
void FUN_14206c290(HolderOfReps* self);

void FUN_1423bb000(HolderOfReps* self)
{
    {
        CountedRep* rep = self->rep70;
        if (--rep->refCount == 0) {
            FUN_1421aca00(rep);
        }
    }
    {
        CountedRep* rep = self->rep68;
        if (--rep->refCount == 0) {
            FUN_1421aca00(rep);
        }
    }
    {
        CountedRep* rep = self->rep60;
        if (--rep->refCount == 0) {
            FUN_1421aca00(rep);
        }
    }
    {
        CountedRep* rep = self->rep58;
        if (--rep->refCount == 0) {
            FUN_1421aca00(rep);
        }
    }
    {
        CountedRep* rep = self->rep50;
        if (--rep->refCount == 0) {
            FUN_1421aca00(rep);
        }
    }
    {
        CountedRep* rep = self->rep48;
        if (--rep->refCount == 0) {
            FUN_1421aca00(rep);
        }
    }
    {
        CountedRep* rep = self->rep40;
        if (--rep->refCount == 0) {
            FUN_1421aca00(rep);
        }
    }
    FUN_14206c290(self);
}
}   // namespace f4m_1423bb000

// @f4 0x1423bb080
namespace f4m_1423bb080 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bb080(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bb080

// @f4 0x1423bb0f0
namespace f4m_1423bb0f0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bb0f0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bb0f0

// @f4 0x1423bb170
namespace f4m_1423bb170 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bb170(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bb170

// @f4 0x1423bb1f0
namespace f4m_1423bb1f0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bb1f0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bb1f0

// @f4 0x1423bb270
namespace f4m_1423bb270 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bb270(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bb270

// @f4 0x1423bb2e0
namespace f4m_1423bb2e0 {
extern "C" void FUN_14206e3c0(void* self);
extern "C" void FUN_1420c6790(void* o);

struct RefObj {
    uint64_t unk00[4];
    uint32_t refCount;
};

struct Host {
    uint64_t unk00[25];
    uintptr_t unkC8;
};

void FUN_1423bb2e0(Host* self) {
    uintptr_t ptr = self->unkC8;
    if (ptr) {
        if (ptr & 1) {
            self->unkC8 = ptr - 1;
            FUN_14206e3c0(self);
            return;
        }
        RefObj* o = (RefObj*)ptr;
        if ((o->refCount & 0x3fffff) != 0) {
            o->refCount--;
            FUN_1420c6790(o);
        }
    }
    FUN_14206e3c0(self);
}
}   // namespace f4m_1423bb2e0

// @f4 0x1423bb360
namespace f4m_1423bb360 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bb360(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb360

// @f4 0x1423bb3d0
namespace f4m_1423bb3d0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1423bb3d0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb3d0

// @f4 0x1423bb410
namespace f4m_1423bb410 {
struct GcObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
};

void FUN_1420c6790(GcObject* object);

struct GcPointer
{
    uintptr_t taggedObject;

    void Release()
    {
        if (taggedObject)
        {
            if (taggedObject & 1)
            {
                taggedObject -= 1;
            }
            else
            {
                GcObject* object = reinterpret_cast<GcObject*>(taggedObject);
                if (object->referenceState & 0x3fffff)
                {
                    --object->referenceState;
                    FUN_1420c6790(object);
                }
            }
        }
    }
};

struct ScaleformHeap
{
    enum { kFreeSlot = 12 };
    void** dispatch;

    void Free(void* memory)
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[kFreeSlot])(this, memory);
    }
};

extern ScaleformHeap* DAT_146577eb0;

struct ScriptObject
{
    void* dispatch;
    uintptr_t collectorAndFlags;
    GcObject* next;
    GcObject* previous;
    uint32_t referenceState;
    uint32_t objectFlags;
    uint64_t objectData28;
    uint64_t objectData30;
    uint64_t propertyData38;
    uint64_t propertyData40;
    uint64_t propertyData48;
    uint64_t propertyData50;
    uint64_t propertyData58;
    uint64_t propertyData60;
    uint64_t propertyData68;
    uint64_t propertyData70;
    uint64_t propertyData78;
    uint64_t propertyData80;
    GcPointer objectLink;
    GcPointer ownerLink;
    uint64_t memberData98;
    uint64_t memberDataA0;
    void* memberStorage;
    uint64_t memberStorageSize;
    uint64_t objectDataB8;
    uint64_t objectDataC0;
    GcPointer retainedObject;

    ScriptObject* FUN_1423bb410(unsigned deleteFlags);
};

void FUN_14206e3c0(ScriptObject* object);

ScriptObject* ScriptObject::FUN_1423bb410(unsigned deleteFlags)
{
    retainedObject.Release();
    FUN_14206e3c0(this);
    if (deleteFlags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_1423bb410

// @f4 0x1423bb480
namespace f4m_1423bb480 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb480(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb480

// @f4 0x1423bb4c0
namespace f4m_1423bb4c0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_1423bb000(void* apThis);

void* FUN_1423bb4c0(void* apThis, unsigned int auiFlags)
{
	FUN_1423bb000(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb4c0

// @f4 0x1423bb500
namespace f4m_1423bb500 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bb500(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb500

// @f4 0x1423bb570
namespace f4m_1423bb570 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1423bb570(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb570

// @f4 0x1423bb5b0
namespace f4m_1423bb5b0 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bb5b0(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb5b0

// @f4 0x1423bb620
namespace f4m_1423bb620 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb620(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb620

// @f4 0x1423bb660
namespace f4m_1423bb660 {
extern "C" void FUN_142219160(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *Destroy(unsigned int flag);
};

void *ObjectStub::Destroy(unsigned int flag)
{
    FUN_142219160(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_1423bb660

// @f4 0x1423bb6a0
namespace f4m_1423bb6a0 {
struct Allocator_1423bb6a0
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_1423bb6a0* DAT_146577eb0;

struct Resource_1423bb6a0
{
    uint8_t  unk00[0x20];
    uint32_t refCount; // 0x20, low 22 bits count references
};

void FUN_1420c6790(Resource_1423bb6a0* resource);

struct Object_1423bb6a0
{
    Object_1423bb6a0* FUN_1423bb6a0(uint32_t flags);

    uint8_t unk00[0xC8];
    // 0xC8: a resource pointer, or a tagged value when the low bit is set
    Resource_1423bb6a0* resource;
};

void FUN_14206e3c0(Object_1423bb6a0* object); // base destructor

// Deleting destructor: releases the resource, runs the base destructor and frees the object when bit 0 is set.
Object_1423bb6a0* Object_1423bb6a0::FUN_1423bb6a0(uint32_t flags)
{
    Resource_1423bb6a0* r = resource;
    if (r)
    {
        if (reinterpret_cast<uintptr_t>(r) & 1)
        {
            resource = reinterpret_cast<Resource_1423bb6a0*>(reinterpret_cast<uintptr_t>(r) - 1);
        }
        else
        {
            uint32_t count = r->refCount;
            if (count & 0x3FFFFF)
            {
                r->refCount = count - 1;
                FUN_1420c6790(r);
            }
        }
    }
    FUN_14206e3c0(this);
    if (flags & 1)
    {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_1423bb6a0

// @f4 0x1423bb710
namespace f4m_1423bb710 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb710(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb710

// @f4 0x1423bb750
namespace f4m_1423bb750 {
struct Deletable;

// The allocator singleton: a virtual interface whose Free slot the deleting destructor uses.  src: reasoned name
class HeapManager {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Free(void* object);  // 0x60
};

extern "C" HeapManager* DAT_146577eb0;
extern "C" void FUN_142219160(Deletable* self);

// Destroys the object and releases its storage through the allocator when the low flag asks for it.
// src: reasoned name
Deletable* Deletable_ScalarDeletingDtor(Deletable* self, unsigned int flags)
{
    FUN_142219160(self);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(self);
    return self;
}
}   // namespace f4m_1423bb750

// @f4 0x1423bb790
namespace f4m_1423bb790 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bb790(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb790

// @f4 0x1423bb800
namespace f4m_1423bb800 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb800(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb800

// @f4 0x1423bb840
namespace f4m_1423bb840 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423bb840(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb840

// @f4 0x1423bb880
namespace f4m_1423bb880 {
struct Counted {
    char field_00[0x20];
    uint32_t refs;
};

struct Object {
    char field_00[0xc8];
    int64_t tagged;
};

struct Allocator {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void Free(void* memory);
};

void FUN_14206e3c0(Object* object);
void FUN_1420c6790(Counted* counted);
extern Allocator* DAT_146577eb0;

// Drops a tagged reference held by the object, runs the base teardown and optionally frees the object.
Object* FUN_1423bb880(Object* object, uint32_t flags)
{
    int64_t tagged = object->tagged;
    if (tagged != 0) {
        if ((tagged & 1) != 0) {
            object->tagged = tagged - 1;
        } else {
            Counted* counted = reinterpret_cast<Counted*>(tagged);
            uint32_t refs = counted->refs;
            if ((refs & 0x3fffff) != 0) {
                counted->refs = refs - 1;
                FUN_1420c6790(counted);
            }
        }
    }
    FUN_14206e3c0(object);
    if ((flags & 1) != 0)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb880

// @f4 0x1423bb8f0
namespace f4m_1423bb8f0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206bcd0(void* apThis);

void* FUN_1423bb8f0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb8f0

// @f4 0x1423bb9a0
namespace f4m_1423bb9a0 {
// The global heap; slot 12 frees a block.
class ScaleformMemoryHeap {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Free(void* block);
};

class Owner {
public:
    void ReleaseResources();
};

extern ScaleformMemoryHeap* DAT_146577eb0;

// src: reasoned name (releases the owner's resources, then frees it from the global heap when flag bit 0 is set)
void* Owner_Destroy_1423bb9a0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1423bb9a0

// @f4 0x1423bb9e0
namespace f4m_1423bb9e0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14206c290(void* apThis);

void* FUN_1423bb9e0(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423bb9e0

// @f4 0x1423bbad0
namespace f4m_1423bbad0 {
void *FUN_142080150(void *key);
void *FUN_1423ba9f0(void *parent, void *key);

void **FUN_1423bbad0(void **slot, void *key)
{
    void *parent = FUN_142080150(key);
    if (parent)
        *slot = FUN_1423ba9f0(parent, key);
    else
        *slot = 0;
    return slot;
}
}   // namespace f4m_1423bbad0

// @f4 0x1423bbb20
namespace f4m_1423bbb20 {
extern unsigned char DAT_142f072c0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142216e20(CreatedObject* object, void* source);

ObjectOutput* FUN_1423bbb20(ObjectOutput* output, void* source)
{
    CreatedObject* object = FUN_142080150(source);
    if (object != NULL)
    {
        FUN_142216e20(object, source);
        output->object = object;
        object->unknown000 = DAT_142f072c0;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423bbb20

// @f4 0x1423bbb90
namespace f4m_1423bbb90 {
extern void* FUN_142080150(void*);
extern void FUN_142216e20(void*, void*);
extern char DAT_142f07140;          // the games vtable

// Created object: manual vtable store at 0.
struct New151 {
    void* vtbl;                 // +0x00
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls1423bbb90 {
public:
    void* f00;                  // +0x00 holder slot

    Cls1423bbb90* FUN_1423bbb90(void* p2);
};

Cls1423bbb90* Cls1423bbb90::FUN_1423bbb90(void* p2)
{
    New151* o = (New151*)FUN_142080150(p2);
    if (o) {
        FUN_142216e20(o, p2);
        f00 = o;
        o->vtbl = &DAT_142f07140;
    } else {
        f00 = 0;
    }
    return this;
}
}   // namespace f4m_1423bbb90

// @f4 0x1423bbc00
namespace f4m_1423bbc00 {
uint64_t FUN_142080150(uint64_t);
uint64_t FUN_142166f40(uint64_t, uint64_t);

extern unsigned char DAT_142f07440[];

uint64_t FUN_1423bbc00(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_142080150(arg2);
    if (!(callResult1 == 0)) {
        FUN_142166f40(callResult1, arg2);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x48) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f07440);
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        *reinterpret_cast<uint64_t*>(callResult1 + 0x40) = 0x408f400000000000ULL;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_1423bbc00

// @f4 0x1423bbc80
namespace f4m_1423bbc80 {
extern unsigned char DAT_142f06fc0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142166f40(CreatedObject* object, void* source);

ObjectOutput* FUN_1423bbc80(ObjectOutput* output, void* source)
{
    CreatedObject* object = FUN_142080150(source);
    if (object != NULL)
    {
        FUN_142166f40(object, source);
        output->object = object;
        object->unknown000 = DAT_142f06fc0;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1423bbc80

// @f4 0x1423bbcf0
namespace f4m_1423bbcf0 {
void* FUN_142080150(void* object);
void* FUN_1423ba9f0(void* object, void* source);
void* FUN_1420be0d0(void* destination, void* value);

void* FUN_1423bbcf0(void* object, void* destination, void* source)
{
    void* found = FUN_142080150(source);
    if (found)
        found = FUN_1423ba9f0(found, source);
    return FUN_1420be0d0(destination, found);
}
}   // namespace f4m_1423bbcf0

// @f4 0x1423bbd30
namespace f4m_1423bbd30 {
extern unsigned char DAT_142f072c0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142216e20(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1423bbd30(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142216e20(created, source);
        created->unknown000 = DAT_142f072c0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1423bbd30

// @f4 0x1423bbd90
namespace f4m_1423bbd90 {
extern unsigned char DAT_142f07140[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142216e20(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1423bbd90(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142216e20(created, source);
        created->unknown000 = DAT_142f07140;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1423bbd90

// @f4 0x1423bbdf0
namespace f4m_1423bbdf0 {
extern "C" void* FUN_142080150(void* t);
extern "C" void FUN_142166f40(void* obj, void* t);
extern "C" void FUN_1420be0d0(void* result, void* obj);
extern const unsigned char DAT_142f07440[];

// Allocated GFx AS3 object layout (src: reasoned)
struct GfxAs3Object
{
    void* pStaticData;   // offset 0x00
    unsigned char pad8[0x38];
    void* pVTable;       // offset 0x40
    unsigned char unkFlag; // offset 0x48
};

// src: PDB 1.10.155
void FUN_1423bbdf0(void* this_, void* result, void* t)
{
    GfxAs3Object* v5 = reinterpret_cast<GfxAs3Object*>(FUN_142080150(t));
    GfxAs3Object* v6 = v5;
    if (v5 != nullptr) {
        FUN_142166f40(v5, t);
        v6->unkFlag = 0;
        v6->pStaticData = (void*)DAT_142f07440;
        v6->pVTable = reinterpret_cast<void*>(0x408F400000000000ULL);
    } else {
        v6 = nullptr;
    }
    FUN_1420be0d0(result, v6);
}
}   // namespace f4m_1423bbdf0

// @f4 0x1423bbe60
namespace f4m_1423bbe60 {
extern unsigned char DAT_142f06fc0[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142166f40(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_1423bbe60(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142166f40(created, source);
        created->unknown000 = DAT_142f06fc0;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_1423bbe60

// @f4 0x1423bbef0
namespace f4m_1423bbef0 {
struct Log_1423bbef0
{
    virtual ~Log_1423bbef0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbef0 { unsigned char unknown[0x20]; Log_1423bbef0* log; };
struct Runtime_1423bbef0 { unsigned char unknown[0x80]; Services_1423bbef0* services; };
struct Binding_1423bbef0 { unsigned char unknown[0x28]; Runtime_1423bbef0* runtime; };
extern const char DAT_142f075c0[];

void FUN_1423bbef0(const Binding_1423bbef0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f075c0);
}
}   // namespace f4m_1423bbef0

// @f4 0x1423bbf20
namespace f4m_1423bbf20 {
struct Log_1423bbf20
{
    virtual ~Log_1423bbf20();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbf20 { unsigned char unknown[0x20]; Log_1423bbf20* log; };
struct Runtime_1423bbf20 { unsigned char unknown[0x80]; Services_1423bbf20* services; };
struct Binding_1423bbf20 { unsigned char unknown[0x28]; Runtime_1423bbf20* runtime; };
extern const char DAT_142f075f8[];

void FUN_1423bbf20(const Binding_1423bbf20* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f075f8);
}
}   // namespace f4m_1423bbf20

// @f4 0x1423bbf50
namespace f4m_1423bbf50 {
struct Log_1423bbf50
{
    virtual ~Log_1423bbf50();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbf50 { unsigned char unknown[0x20]; Log_1423bbf50* log; };
struct Runtime_1423bbf50 { unsigned char unknown[0x80]; Services_1423bbf50* services; };
struct Binding_1423bbf50 { unsigned char unknown[0x28]; Runtime_1423bbf50* runtime; };
extern const char DAT_142f07700[];

void FUN_1423bbf50(const Binding_1423bbf50* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07700);
}
}   // namespace f4m_1423bbf50

// @f4 0x1423bbfc0
namespace f4m_1423bbfc0 {
struct Log_1423bbfc0
{
    virtual ~Log_1423bbfc0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbfc0 { unsigned char unknown[0x20]; Log_1423bbfc0* log; };
struct Runtime_1423bbfc0 { unsigned char unknown[0x80]; Services_1423bbfc0* services; };
struct Binding_1423bbfc0 { unsigned char unknown[0x28]; Runtime_1423bbfc0* runtime; };
extern const char DAT_142f07630[];

void FUN_1423bbfc0(const Binding_1423bbfc0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07630);
}
}   // namespace f4m_1423bbfc0

// @f4 0x1423bbff0
namespace f4m_1423bbff0 {
struct Log_1423bbff0
{
    virtual ~Log_1423bbff0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_1423bbff0 { unsigned char unknown[0x20]; Log_1423bbff0* log; };
struct Runtime_1423bbff0 { unsigned char unknown[0x80]; Services_1423bbff0* services; };
struct Binding_1423bbff0 { unsigned char unknown[0x28]; Runtime_1423bbff0* runtime; };
extern const char DAT_142f07660[];

void FUN_1423bbff0(const Binding_1423bbff0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f07660);
}
}   // namespace f4m_1423bbff0
