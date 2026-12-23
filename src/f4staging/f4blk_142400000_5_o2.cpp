// src/f4staging/f4blk_142400000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>

// @f4 0x142405020
namespace f4m_142405020 {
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

void* FUN_142405020(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142405020

// @f4 0x142405060
namespace f4m_142405060 {
class Allocator_142405060
{
public:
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
    virtual void Free(void* memory);
};

extern Allocator_142405060* DAT_146577eb0;

struct Shared_142405060
{
    char pad00[0x20];
    uint32_t refCount;          // 0x20
};

void FUN_1420c6790(Shared_142405060* object) throw();

class Base_FUN_14206e3c0
{
public:
    ~Base_FUN_14206e3c0() throw();
    char pad[0xc8];
};

class Obj_142405060 : public Base_FUN_14206e3c0
{
public:
    static void operator delete(void* memory)
    {
        DAT_146577eb0->Free(memory);
    }

    void* FUN_142405060(uint32_t flags);

    Shared_142405060* shared;   // 0xC8
};

void* Obj_142405060::FUN_142405060(uint32_t flags)
{
    Shared_142405060* object = shared;
    if (object)
    {
        if ((uintptr_t)object & 1)
        {
            shared = (Shared_142405060*)((uintptr_t)object - 1);
        }
        else
        {
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                FUN_1420c6790(object);
            }
        }
    }
    this->Base_FUN_14206e3c0::~Base_FUN_14206e3c0();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_142405060

// @f4 0x1424050d0
namespace f4m_1424050d0 {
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
void* Owner_Destroy_1424050d0(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_1424050d0

// @f4 0x142405110
namespace f4m_142405110 {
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

void* FUN_142405110(void* apThis, unsigned int auiFlags)
{
	FUN_14206c290(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142405110

// @f4 0x142405150
namespace f4m_142405150 {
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
Object* FUN_142405150(Object* object, uint32_t flags)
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
}   // namespace f4m_142405150

// @f4 0x1424051c0
namespace f4m_1424051c0 {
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
Object* FUN_1424051c0(Object* object, uint32_t flags)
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
}   // namespace f4m_1424051c0

// @f4 0x142405230
namespace f4m_142405230 {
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

void* FUN_142405230(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142405230

// @f4 0x142405270
namespace f4m_142405270 {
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
Object* FUN_142405270(Object* object, uint32_t flags)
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
}   // namespace f4m_142405270

// @f4 0x1424052e0
namespace f4m_1424052e0 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject1424052e0 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void FUN_1420c6790(GcObject1424052e0* object);

// The allocator; slot 12 frees an object.
struct Allocator1424052e0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern Allocator1424052e0* DAT_146577eb0;

struct Object1424052e0 {
    char pad00[0x70];
    uintptr_t gcObject;  // 70 (bit 0 set: tagged, not owned)

    Object1424052e0* FUN_1424052e0(uint32_t flags);
};
// Base class destructor.
void FUN_14206bcd0(Object1424052e0* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object1424052e0* Object1424052e0::FUN_1424052e0(uint32_t flags)
{
    uintptr_t held = gcObject;
    if (held != 0)
    {
        if (held & 1)
        {
            gcObject = held - 1;
        }
        else
        {
            GcObject1424052e0* object = reinterpret_cast<GcObject1424052e0*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                FUN_1420c6790(object);
            }
        }
    }
    FUN_14206bcd0(this);
    if (flags & 1)
    {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_1424052e0

// @f4 0x142405350
namespace f4m_142405350 {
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
Object* FUN_142405350(Object* object, uint32_t flags)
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
}   // namespace f4m_142405350

// @f4 0x1424053c0
namespace f4m_1424053c0 {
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

void* FUN_1424053c0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424053c0

// @f4 0x142405400
namespace f4m_142405400 {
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
Object* FUN_142405400(Object* object, uint32_t flags)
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
}   // namespace f4m_142405400

// @f4 0x142405470
namespace f4m_142405470 {
// Forward declarations

extern unsigned __int64 DAT_146577eb0; // Scaleform::Memory::pGlobalHeap // src: PDB 1.10.155

void FUN_14206bcd0(void *thisptr); // Scaleform::GFx::AS3::Class::~Class // src: PDB 1.10.155

// Scalar deleting destructor for Scaleform::GFx::AS3::Classes::fl_ui::MouseCursor // src: PDB 1.10.155
void *FUN_142405470(void *thisptr, int doFree)
{
    FUN_14206bcd0(thisptr);
    if (doFree & 1)
    {
        void **heap = (void **)DAT_146577eb0;
        void **vtable = (void **)*heap;
        ((void(*)(void *, void *))vtable[0xC])(heap, thisptr);
    }
    return thisptr;
}
}   // namespace f4m_142405470

// @f4 0x1424054b0
namespace f4m_1424054b0 {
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
Object* FUN_1424054b0(Object* object, uint32_t flags)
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
}   // namespace f4m_1424054b0

// @f4 0x142405520
namespace f4m_142405520 {
struct ResourceNode;
struct ScaleformHeap;

struct HeapDispatch
{
    void (*otherOperations[12])();
    void (*free)(ScaleformHeap* heap, void* storage);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

extern ScaleformHeap* DAT_146577eb0;
void FUN_14206bcd0(ResourceNode* node);

ResourceNode* FUN_142405520(ResourceNode* node, uint32_t flags)
{
    FUN_14206bcd0(node);
    if (flags & 1)
    {
        ScaleformHeap* heap = DAT_146577eb0;
        heap->dispatch->free(heap, node);
    }
    return node;
}
}   // namespace f4m_142405520

// @f4 0x142405560
namespace f4m_142405560 {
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
Object* FUN_142405560(Object* object, uint32_t flags)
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
}   // namespace f4m_142405560

// @f4 0x1424055d0
namespace f4m_1424055d0 {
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

void* FUN_1424055d0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424055d0

// @f4 0x1424056a0
namespace f4m_1424056a0 {
extern unsigned char DAT_142f13770[];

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

ObjectOutput* FUN_1424056a0(ObjectOutput* output, void* source)
{
    CreatedObject* object = FUN_142080150(source);
    if (object != NULL)
    {
        FUN_142216e20(object, source);
        output->object = object;
        object->unknown000 = DAT_142f13770;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_1424056a0

// @f4 0x142405710
namespace f4m_142405710 {
uint64_t FUN_142080150(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142166f40(uint64_t, uint64_t);

extern unsigned char DAT_142f13410[];

uint64_t FUN_142405710(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = FUN_142080150(arg2, arg2, arg3, arg4);
    if (!(callResult1 == 0)) {
        FUN_142166f40(callResult1, arg2);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0x1010101;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f13410);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x44) = 0x1010101;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142405710

// @f4 0x142405790
namespace f4m_142405790 {
uint64_t FUN_142080150(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_142166f40(uint64_t, uint64_t);

extern unsigned char DAT_142f13590[];

uint64_t FUN_142405790(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = FUN_142080150(arg2, arg2, arg3, arg4);
    if (!(callResult1 == 0)) {
        FUN_142166f40(callResult1, arg2);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x40) = 0;
        *reinterpret_cast<uint64_t*>(callResult1) = reinterpret_cast<uintptr_t>(DAT_142f13590);
        *reinterpret_cast<uint8_t*>(callResult1 + 0x44) = 1;
        *reinterpret_cast<uint64_t*>(arg1) = callResult1;
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = 0;
    return arg1;
}
}   // namespace f4m_142405790

// @f4 0x142405810
namespace f4m_142405810 {
extern unsigned char DAT_142f13770[];

struct CreatedObject
{
    unsigned char* unknown000;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142216e20(CreatedObject* object, void* source);
void* FUN_1420be0d0(void* output, CreatedObject* object);

void* FUN_142405810(void* object, void* output, void* source)
{
    CreatedObject* created = FUN_142080150(source);
    if (created != NULL)
    {
        FUN_142216e20(created, source);
        created->unknown000 = DAT_142f13770;
    }
    else
    {
        created = NULL;
    }
    return FUN_1420be0d0(output, created);
}
}   // namespace f4m_142405810

// @f4 0x142405870
namespace f4m_142405870 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned int u40;
	unsigned int u44;
};

extern char DAT_142f13410[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142166f40(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_142405870(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142166f40(r0, auiArg2);
	r0->u40 = 0x1010101;
	r0->p0 = DAT_142f13410;
	r0->u44 = 0x1010101;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_142405870

// @f4 0x1424058e0
namespace f4m_1424058e0 {
struct Result0;

struct Result0
{
	char* p0;
	char pad08[0x38];
	unsigned int u40;
	unsigned char u44;
};

extern char DAT_142f13590[];
Result0* FUN_142080150(unsigned __int64);
void FUN_142166f40(Result0*, unsigned __int64);
void FUN_1420be0d0(unsigned __int64, Result0*);

void FUN_1424058e0(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Result0* r0 = FUN_142080150(auiArg2);
	Result0* v0;
	if (r0)
	{
	FUN_142166f40(r0, auiArg2);
	r0->u40 = 0;
	r0->p0 = DAT_142f13590;
	r0->u44 = 1;
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	FUN_1420be0d0(auiArg1, v0);
}
}   // namespace f4m_1424058e0

// @f4 0x142405980
namespace f4m_142405980 {
extern char DAT_142f138f0[];

struct Dummy_142405980
{
    void* p;
};

class Target_142405980
{
public:
    virtual void Slot0();
    virtual void Slot1(uint32_t kind, const char* name);
};

struct Holder_142405980
{
    char pad0[0x20];
    Target_142405980* target;     // 0x20
};

struct Movie_142405980
{
    char pad0[0x80];
    Holder_142405980* holder;     // 0x80
};

struct Menu_142405980
{
    char pad0[0x28];
    Movie_142405980* movie;       // 0x28
};

void FUN_1420dc340(Holder_142405980* holder, Dummy_142405980* result, void* out, const char* name, uint32_t a, void* b);

void* FUN_142405980(Menu_142405980* self, void* out)
{
    *(void**)out = 0;
    self->movie->holder->target->Slot1(2, DAT_142f138f0);
    Dummy_142405980 result;
    FUN_1420dc340(self->movie->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
    return out;
}
}   // namespace f4m_142405980

// @f4 0x142405a00
namespace f4m_142405a00 {
extern char DAT_142f138f0[];

struct Dummy_142405a00
{
    void* p;
};

class Target_142405a00
{
public:
    virtual void Slot0();
    virtual void Slot1(uint32_t kind, const char* name);
};

struct Holder_142405a00
{
    char pad0[0x20];
    Target_142405a00* target;     // 0x20
};

struct Movie_142405a00
{
    char pad0[0x80];
    Holder_142405a00* holder;     // 0x80
};

struct Menu_142405a00
{
    char pad0[0x28];
    Movie_142405a00* movie;       // 0x28
};

void FUN_1420dc340(Holder_142405a00* holder, Dummy_142405a00* result, void* out, const char* name, uint32_t a, void* b);

void FUN_142405a00(Menu_142405a00* self, void* out)
{
    self->movie->holder->target->Slot1(2, DAT_142f138f0);
    Dummy_142405a00 result;
    FUN_1420dc340(self->movie->holder, &result, out, "flash.ui.ContextMenuBuiltInItems", 0, 0);
}
}   // namespace f4m_142405a00

// @f4 0x142405a70
namespace f4m_142405a70 {
struct Log_142405a70
{
    virtual ~Log_142405a70();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405a70 { unsigned char unknown[0x20]; Log_142405a70* log; };
struct Runtime_142405a70 { unsigned char unknown[0x80]; Services_142405a70* services; };
struct Binding_142405a70 { unsigned char unknown[0x28]; Runtime_142405a70* runtime; };
extern const char DAT_142f13960[];

void FUN_142405a70(const Binding_142405a70* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13960);
}
}   // namespace f4m_142405a70

// @f4 0x142405aa0
namespace f4m_142405aa0 {
extern "C" void FUN_1421ad1d0(void* self, uint8_t* out);

extern "C" void FUN_142405aa0(void* self, uint8_t* out)
{
    void* a = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* b = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x80);
    void* c = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x2D0);
    uint8_t* d = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x10)) + 0x2230;
    uint8_t result;
    FUN_1421ad1d0(d, &result);
    *out = (result >> 3) & 1;
}
}   // namespace f4m_142405aa0

// @f4 0x142405af0
namespace f4m_142405af0 {
struct Log_142405af0
{
    virtual ~Log_142405af0();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405af0 { unsigned char unknown[0x20]; Log_142405af0* log; };
struct Runtime_142405af0 { unsigned char unknown[0x80]; Services_142405af0* services; };
struct Binding_142405af0 { unsigned char unknown[0x28]; Runtime_142405af0* runtime; };
extern const char DAT_142f13a48[];

void FUN_142405af0(const Binding_142405af0* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13a48);
}
}   // namespace f4m_142405af0

// @f4 0x142405b20
namespace f4m_142405b20 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142405b20;
struct Object2_142405b20;
struct Object3_142405b20;

struct Object_142405b20
{
    uint8_t pad0[0x28];
    Object2_142405b20* m28; // +0x28
};

struct Object2_142405b20
{
    uint8_t pad0[0x80];
    Object3_142405b20* m80; // +0x80
};

struct Object3_142405b20
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void FUN_1420a8870(void*, void*, int);

void FUN_142405b20(Object_142405b20* apArg1, void* apArg2)
{
    FUN_1420a8870(apArg1->m28->m80->m2d0, apArg2, 0);
}
}   // namespace f4m_142405b20

// @f4 0x142405b40
namespace f4m_142405b40 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_142405b40;
struct Object2_142405b40;
struct Object3_142405b40;

struct Object_142405b40
{
    uint8_t pad0[0x28];
    Object2_142405b40* m28; // +0x28
};

struct Object2_142405b40
{
    uint8_t pad0[0x80];
    Object3_142405b40* m80; // +0x80
};

struct Object3_142405b40
{
    uint8_t pad0[0x2d0];
    void* m2d0; // +0x2d0
};

void FUN_1420d0bf0(void*, void*, int);

void FUN_142405b40(Object_142405b40* apArg1, void* apArg2, void* apArg3)
{
    FUN_1420d0bf0(apArg1->m28->m80->m2d0, apArg3, 0);
}
}   // namespace f4m_142405b40

// @f4 0x142405b60
namespace f4m_142405b60 {
struct Self;
struct Result;
void FUN_142405b80(Self* self, Result** out);

// Clears the out pointer, lets the helper fill it, and returns it.
Result** FUN_142405b60(Self* self, Result** out)
{
    *out = 0;
    FUN_142405b80(self, out);
    return out;
}
}   // namespace f4m_142405b60

// @f4 0x142405b80
namespace f4m_142405b80 {
struct Object_142405b80;
struct Object2_142405b80;
struct Object3_142405b80;
struct Object4_142405b80;
struct Object5_142405b80;
struct Object6_142405b80;
struct Object7_142405b80;

struct Object_142405b80
{
    uint8_t pad0[0x28];
    Object2_142405b80* m28; 
};

struct Object2_142405b80
{
    uint8_t pad0[0x80];
    Object6_142405b80* m80; 
};

struct Object3_142405b80
{
    Object5_142405b80* m0; 
};

struct Object4_142405b80
{
    void* m0; 
};

struct Object5_142405b80
{
    uint8_t pad0[0x20];
    int m20; 
};

struct Object6_142405b80
{
    uint8_t pad0[0x20];
    Object7_142405b80* m20; 
};

struct Object7_142405b80
{
    virtual void unk0();
    virtual void unk8(int, const char*);
};

Object4_142405b80* FUN_1420b6ec0(void*, void*);
void* FUN_1420c6790(void*);

extern char DAT_142f139b0[];

void FUN_142405b80(Object_142405b80* apArg1, Object3_142405b80* apArg2)
{
    Object2_142405b80* first28 = apArg1->m28;
    Object6_142405b80* first80 = first28->m80;
    Object4_142405b80* result;
    {
        __int64 tmp;
        result = (Object4_142405b80*)(FUN_1420b6ec0(first80, &tmp));
    }
    void* value10 = result->m0;
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value9 = result->m0;
        if (apArg2->m0 != 0)
        {
            void* value8;
            if ((((unsigned __int64)apArg2->m0) & 1) != 0)
            {
                void* value3 = result->m0;
                apArg2->m0 = (Object5_142405b80*)((uint8_t*)apArg2->m0 - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = result->m0;
                if ((apArg2->m0->m20 & 0x3fffff) != 0)
                {
                    void* value4 = apArg2->m0;
                    void* value5 = result->m0;
                    apArg2->m0->m20 = apArg2->m0->m20 - 1;
                    FUN_1420c6790(value4);
                    value7 = value5;
                }
                value8 = value7;
            }
            value9 = value8;
        }
        apArg2->m0 = (Object5_142405b80*)value9;
        value10 = value9;
    }
    apArg1->m28->m80->m20->unk8(2, DAT_142f139b0);
}
}   // namespace f4m_142405b80

// @f4 0x142405c10
namespace f4m_142405c10 {
struct Log_142405c10
{
    virtual ~Log_142405c10();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405c10 { unsigned char unknown[0x20]; Log_142405c10* log; };
struct Runtime_142405c10 { unsigned char unknown[0x80]; Services_142405c10* services; };
struct Binding_142405c10 { unsigned char unknown[0x28]; Runtime_142405c10* runtime; };
extern const char DAT_142f13a00[];

void FUN_142405c10(const Binding_142405c10* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13a00);
}
}   // namespace f4m_142405c10

// @f4 0x142405c40
namespace f4m_142405c40 {
// src: reasoned names for the state entries whose purposes are not yet known.
struct Reference {
    void* object;
};

struct EventPayload {
    void* target;
};

struct Event {
    Event(uint32_t eventType) : handled(false), payload() { type = eventType; }
    uint32_t type;
    bool handled;
    EventPayload payload;
};

struct EventSink {
    virtual void Reserved() = 0;
    virtual void Dispatch(void* owner, Event* event) = 0;
};

struct FallbackObject {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t property;
};

struct Owner;
struct Owner {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    EventSink* sink;
};

struct OwnerLink {
    uint64_t state00;
    uint64_t state01;
    Owner* owner;
};

struct ViewState {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    uint64_t state16;
    uint64_t state17;
    uint64_t state18;
    uint64_t state19;
    uint64_t state20;
    uint64_t state21;
    uint64_t state22;
    uint64_t state23;
    uint64_t state24;
    uint64_t state25;
    uint64_t state26;
    uint64_t state27;
    uint64_t state28;
    uint64_t state29;
    uint64_t state30;
    uint64_t state31;
    uint64_t state32;
    uint64_t state33;
    uint64_t state34;
    uint64_t state35;
    uint64_t state36;
    uint64_t state37;
    uint64_t state38;
    uint64_t state39;
    uint64_t state40;
    uint64_t state41;
    uint64_t state42;
    uint64_t state43;
    uint64_t state44;
    uint64_t state45;
    uint64_t state46;
    uint64_t state47;
    uint64_t state48;
    uint64_t state49;
    uint64_t state50;
    uint64_t state51;
    uint64_t state52;
    uint64_t state53;
    uint64_t state54;
    uint64_t state55;
    uint64_t state56;
    uint64_t state57;
    uint64_t state58;
    uint64_t state59;
    uint64_t state60;
    uint64_t state61;
    uint64_t state62;
    uint64_t state63;
    uint64_t state64;
    uint64_t state65;
    uint64_t state66;
    uint64_t state67;
    uint64_t state68;
    uint64_t state69;
    uint64_t state70;
    uint64_t state71;
    uint64_t state72;
    uint64_t state73;
    uint64_t state74;
    uint64_t state75;
    uint64_t state76;
    uint64_t state77;
    uint64_t state78;
    uint64_t state79;
    uint64_t state80;
    uint64_t state81;
    uint64_t state82;
    uint64_t state83;
    uint64_t state84;
    uint64_t state85;
    uint64_t state86;
    uint64_t state87;
    uint64_t state88;
    uint64_t state89;
    OwnerLink* link;
};

struct View {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    uint64_t state05;
    uint64_t state06;
    uint64_t state07;
    uint64_t state08;
    uint64_t state09;
    uint64_t state10;
    uint64_t state11;
    uint64_t state12;
    uint64_t state13;
    uint64_t state14;
    uint64_t state15;
    ViewState* state;
};

struct Action {
    uint64_t state00;
    uint64_t state01;
    uint64_t state02;
    uint64_t state03;
    uint64_t state04;
    View* view;
};

extern Reference* FUN_14212a020(void* source, Reference* result);
extern void FUN_14210ec90(void* object);
extern void FUN_1420b6d50(void* property, const void* value);
extern const uint64_t DAT_142f14090;

// src: reasoned name retained as an address placeholder pending identification.
void FUN_142405c40(Action* action) {
    Owner* owner = action->view->state->link->owner;
    if (owner->sink) {
        Event event(22);
        owner->sink->Dispatch(owner, &event);
    } else {
        void* source = &owner->state02;
        void* objectToCheck;
        {
            Reference reference;
            objectToCheck = FUN_14212a020(source, &reference)->object;
            if (reference.object)
                FUN_14210ec90(reference.object);
        }
        if (objectToCheck) {
            Reference reference;
            FallbackObject* object = static_cast<FallbackObject*>(FUN_14212a020(source, &reference)->object);
            FUN_1420b6d50(&object->property, &DAT_142f14090);
            if (reference.object)
                FUN_14210ec90(reference.object);
        }
    }
}
}   // namespace f4m_142405c40

// @f4 0x142405d00
namespace f4m_142405d00 {
struct Log_142405d00
{
    virtual ~Log_142405d00();
    virtual void Write(unsigned level, const char* message);
};
struct Services_142405d00 { unsigned char unknown[0x20]; Log_142405d00* log; };
struct Runtime_142405d00 { unsigned char unknown[0x80]; Services_142405d00* services; };
struct Binding_142405d00 { unsigned char unknown[0x28]; Runtime_142405d00* runtime; };
extern const char DAT_142f13a90[];

void FUN_142405d00(const Binding_142405d00* binding)
{
    binding->runtime->services->log->Write(2, DAT_142f13a90);
}
}   // namespace f4m_142405d00

// @f4 0x142405df0
namespace f4m_142405df0 {
struct Delegate_142405df0
{
    char pad00[0x2d0];
    struct Target_142405df0* target;    // 0x2d0
};

struct Target_142405df0
{
    char pad00[0x10];
    void* object;                       // 0x10
};

struct Owner_142405df0
{
    char pad00[0x80];
    Delegate_142405df0* delegate;       // 0x80
};

struct Holder_142405df0
{
    char pad00[0x28];
    Owner_142405df0* owner;             // 0x28
};

struct Value_142405df0
{
    const char* string;
};

void FUN_142109bf0(void* object, int mode);

void FUN_142405df0(Holder_142405df0* self, void* unused, Value_142405df0** value)
{
    Delegate_142405df0* delegate = self->owner->delegate;
    int mode = 0;
    const char* name = (*value)->string;
    if (strcmp(name, "touchPoint") == 0)
        mode = 1;
    else if (strcmp(name, "gesture") == 0)
        mode = 2;
    else if (strcmp(name, "mixed") == 0)
        mode = 3;
    FUN_142109bf0(delegate->target->object, mode);
}
}   // namespace f4m_142405df0

// @f4 0x142405eb0
namespace f4m_142405eb0 {
void FUN_142405eb0(void*, unsigned char* result)
{
    *result = 0;
}
}   // namespace f4m_142405eb0

// @f4 0x142405ec0
namespace f4m_142405ec0 {
struct Node3 {
    uint8_t field_0[0x10];
    void* field_10;
};

struct Node2 {
    uint8_t field_0[0x2d0];
    Node3* field_2d0;
};

struct Node1 {
    uint8_t field_0[0x80];
    Node2* field_80;
};

struct Node0 {
    uint8_t field_0[0x28];
    Node1* field_28;
};

int32_t FUN_142101290(void* node);

void FUN_142405ec0(Node0* object, int32_t* result) {
    Node2* second = object->field_28->field_80;
    Node3* third = second->field_2d0;
    void* node = third->field_10;
    *result = FUN_142101290(node);
}
}   // namespace f4m_142405ec0

// @f4 0x142405ef0
namespace f4m_142405ef0 {
extern "C" void FUN_1421ad1d0(void* self, void* out);

extern "C" void FUN_142405ef0(void* self, uint8_t* out)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x80);
    void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x2d0);
    void* s = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x10);
    uint8_t buf;
    FUN_1421ad1d0(reinterpret_cast<uint8_t*>(s) + 0x2230, &buf);
    *out = (buf >> 4) & 1;
}
}   // namespace f4m_142405ef0

// @f4 0x142405f40
namespace f4m_142405f40 {
struct Watched;

// A report event delivered to the handler.  src: reasoned name
struct WatchedEvent {
    int32_t type;       // 0x00
    uint8_t flag;       // 0x04
    char pad05[3];      // 0x05
    uint32_t dataLo;    // 0x08
    uint32_t dataHi;    // 0x0c
};

// The handler installed on the watched object.  src: reasoned name
struct WatchedHandler {
    virtual void Unused();
    virtual void Report(Watched* watched, WatchedEvent* event);
};

// The source object whose chain of members leads to the watched object.  src: reasoned name
struct Root {
    char pad00[0x28];   // 0x000
    void* ownerA;       // 0x028
};

struct OwnerA {
    char pad00[0x80];   // 0x000
    void* ownerB;       // 0x080
};

struct OwnerB {
    char pad00[0x2d0];  // 0x000
    void* ownerC;       // 0x2d0
};

struct OwnerC {
    char pad00[0x10];   // 0x000
    Watched* watched;   // 0x010
};

// The watched object and the report handler installed on it.  src: reasoned name
struct Watched {
    char pad00[0x10];         // 0x000
    char registry[0x218];     // 0x010
    WatchedHandler* handler;  // 0x228
};

extern "C" void** FUN_14212a020(void* self, void** result);
extern "C" void FUN_14210ec90(void* object);
extern "C" void FUN_1420b6d50(void* object, const char* name);
extern "C" char DAT_142f14090[];

// Reports an unavailable watched object, or records the failure when no handler
// is installed.  src: reasoned name
void FUN_142405f40(Root* self)
{
    OwnerC* c = (OwnerC*)((OwnerB*)((OwnerA*)self->ownerA)->ownerB)->ownerC;
    Watched* watched = c->watched;

    if (watched->handler != NULL) {
        WatchedEvent event;
        event.flag = 0;
        event.type = 0x15;
        event.dataLo = 0;
        event.dataHi = 0;
        watched->handler->Report(watched, &event);
        return;
    }

    void* slot;
    void** ref = FUN_14212a020(watched->registry, &slot);
    void* found = *ref;
    if (slot != NULL)
        FUN_14210ec90(slot);

    if (found != NULL) {
        void** ref2 = FUN_14212a020(watched->registry, &slot);
        FUN_1420b6d50((char*)*ref2 + 0x18, DAT_142f14090);
        if (slot != NULL)
            FUN_14210ec90(slot);
    }
}
}   // namespace f4m_142405f40
