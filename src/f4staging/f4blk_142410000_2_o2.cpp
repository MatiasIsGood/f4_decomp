// src/f4staging/f4blk_142410000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142412020
namespace f4m_142412020 {
// FUN_142412020: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (FUN_1421aca00 = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct StringHolder {
    uint8_t gap_00[0x60];
    ASStringNode* node;    // +0x60
};

// Virtual heap interface: Free is entry 12 (byte offset 0x60).
class MemoryHeap {
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Free(void* p);
};

extern MemoryHeap* DAT_146577eb0;          // Memory::GetGlobalHeap::heap
extern void FUN_1421aca00(ASStringNode* node);
extern void FUN_142219050(StringHolder* object);

void* FUN_142412020(StringHolder* object, uint32_t flags)
{
    ASStringNode* node = object->node;
    if (--node->refCount == 0)
        FUN_1421aca00(node);
    FUN_142219050(object);
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142412020

// @f4 0x142412070
namespace f4m_142412070 {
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
Object* FUN_142412070(Object* object, uint32_t flags)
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
}   // namespace f4m_142412070

// @f4 0x1424120e0
namespace f4m_1424120e0 {
// Heap interface with the release entry at slot 12.
struct Allocator
{
    virtual ~Allocator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* memory);
};

extern Allocator* DAT_146577eb0;

// Object kept on the shared allocator.
struct AllocatedObject
{
    AllocatedObject* FUN_1424120e0(uint32_t flags);
};

void FUN_14206bcd0(AllocatedObject* object);

// Deleting destructor: runs the destructor and returns the memory to the allocator when asked to.
AllocatedObject* AllocatedObject::FUN_1424120e0(uint32_t flags)
{
    FUN_14206bcd0(this);
    if (flags & 1)
        DAT_146577eb0->Free(this);
    return this;
}
}   // namespace f4m_1424120e0

// @f4 0x142412120
namespace f4m_142412120 {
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
void* Owner_Destroy_142412120(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142412120

// @f4 0x142412160
namespace f4m_142412160 {
// A garbage-collected object: the low 22 bits of refCount are the count.
struct GcObject142412160 {
    char pad00[0x20];
    uint32_t refCount;  // 20
};
// Called after a reference was dropped (collects when needed).
void FUN_1420c6790(GcObject142412160* object);

// The allocator; slot 12 frees an object.
struct Allocator142412160 {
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
extern Allocator142412160* DAT_146577eb0;

struct Object142412160 {
    char pad00[0x68];
    uintptr_t gcObject;  // 68 (bit 0 set: tagged, not owned)

    Object142412160* FUN_142412160(uint32_t flags);
};
// Base class destructor.
void FUN_142219050(Object142412160* object);

// Scalar deleting destructor: release the held GC object, destroy the base, free when asked.
Object142412160* Object142412160::FUN_142412160(uint32_t flags)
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
            GcObject142412160* object = reinterpret_cast<GcObject142412160*>(held);
            uint32_t count = object->refCount;
            if (count & 0x3fffff)
            {
                object->refCount = count - 1;
                FUN_1420c6790(object);
            }
        }
    }
    FUN_142219050(this);
    if (flags & 1)
    {
        DAT_146577eb0->Free(this);
    }
    return this;
}
}   // namespace f4m_142412160

// @f4 0x1424121d0
namespace f4m_1424121d0 {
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
Object* FUN_1424121d0(Object* object, uint32_t flags)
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
}   // namespace f4m_1424121d0

// @f4 0x142412240
namespace f4m_142412240 {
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

void* FUN_142412240(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142412240

// @f4 0x142412280
namespace f4m_142412280 {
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
Object* FUN_142412280(Object* object, uint32_t flags)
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
}   // namespace f4m_142412280

// @f4 0x1424122f0
namespace f4m_1424122f0 {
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

void* FUN_1424122f0(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1424122f0

// @f4 0x142412330
namespace f4m_142412330 {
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
void* Owner_Destroy_142412330(Owner* object, unsigned int flags)
{
    object->ReleaseResources();
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142412330

// @f4 0x142412370
namespace f4m_142412370 {
// FUN_142412370: scalar deleting destructor for a class that owns a
// reference-counted Scaleform string at +0x60.
// src: PDB 1.10.155 (FUN_1421aca00 = Scaleform::GFx::ASStringNode::ReleaseNode)

struct ASStringNode {
    uint8_t gap_00[0x18];
    int32_t refCount;      // +0x18
};

struct StringHolder {
    uint8_t gap_00[0x60];
    ASStringNode* node;    // +0x60
};

// Virtual heap interface: Free is entry 12 (byte offset 0x60).
class MemoryHeap {
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Free(void* p);
};

extern MemoryHeap* DAT_146577eb0;          // Memory::GetGlobalHeap::heap
extern void FUN_1421aca00(ASStringNode* node);
extern void FUN_142219050(StringHolder* object);

void* FUN_142412370(StringHolder* object, uint32_t flags)
{
    ASStringNode* node = object->node;
    if (--node->refCount == 0)
        FUN_1421aca00(node);
    FUN_142219050(object);
    if (flags & 1)
        DAT_146577eb0->Free(object);
    return object;
}
}   // namespace f4m_142412370

// @f4 0x1424123c0
namespace f4m_1424123c0 {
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
Object* FUN_1424123c0(Object* object, uint32_t flags)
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
}   // namespace f4m_1424123c0

// @f4 0x142412430
namespace f4m_142412430 {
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

void* FUN_142412430(void* apThis, unsigned int auiFlags)
{
	FUN_14206bcd0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142412430

// @f4 0x142412470
namespace f4m_142412470 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct GamePadAnalogEvent;

struct Object
{
    uint8_t pad0[0x60];
    unsigned char m60; // +0x60
    uint8_t pad61[0x1f];
    unsigned char m80; // +0x80
    uint8_t pad81[0x1f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x1f];
    unsigned char mc0; // +0xc0
};

struct GamePadAnalogEvent
{
    void AS3Constructor(int argc, Object* argv);
    uint8_t pad0[0x60];
    int m60; // +0x60
    int m64; // +0x64
    double m68; // +0x68
    double m70; // +0x70
};

void* FUN_1420872e0(void*, void*, void*);
void* FUN_142088350(void*, void*, void*);
void* FUN_14221cb90(void*, int, void*);

// src: PC_PDB_2019 0x142412470
void GamePadAnalogEvent::AS3Constructor(int argc, Object* argv)
{
    int tmp;
    int tmp2;
    FUN_14221cb90(this, argc, argv);
    if ((unsigned int)argc >= 4)
    {
        FUN_142088350(&argv->m60, &tmp2, &tmp);
        this->m60 = tmp;
    }
    if ((unsigned int)argc >= 5)
    {
        FUN_142088350(&argv->m80, &tmp2, &tmp);
        this->m64 = tmp;
    }
    if ((unsigned int)argc >= 6)
    {
        FUN_1420872e0(&argv->ma0, &tmp2, &tmp);
        this->m68 = (*(double*)&tmp);
    }
    if ((unsigned int)argc >= 7)
    {
        FUN_1420872e0(&argv->mc0, &tmp2, &tmp);
        this->m70 = (*(double*)&tmp);
    }
}
}   // namespace f4m_142412470

// @f4 0x142412550
namespace f4m_142412550 {
struct Object;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
	char pade8[0x14];
	unsigned int ufc;
};

unsigned __int64 FUN_142284070(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_142412550(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	unsigned __int64 r0 = FUN_142284070(apThis->ue0, auiArg1, auiArg2, auiArg3, auiArg4);
	unsigned __int64 v0 = r0;
	apThis->ufc = apThis->ufc | 0x10000;
}
}   // namespace f4m_142412550

// @f4 0x142412580
namespace f4m_142412580 {
uint64_t FUN_142067270(uint64_t);
class DispatchInterface142412580_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

void FUN_142412580(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x30);
    if (value2 == 0) {
        *reinterpret_cast<uint64_t*>(value1 + 0x30) = 0;
        return;
    }
    FUN_142067270(value2);
    const uint64_t value4 = DAT_146577eb0;
    reinterpret_cast<DispatchInterface142412580_2f*>(value4)->Invoke(value2);
    *reinterpret_cast<uint64_t*>(value1 + 0x30) = 0;
    return;
}
}   // namespace f4m_142412580

// @f4 0x1424125d0
namespace f4m_1424125d0 {
void FUN_1420c6790(void);
void FUN_14221df10(uint64_t, uint64_t);

int64_t * FUN_1424125d0(int64_t arg1,int64_t *arg2)
{
  uint64_t *value1;
  uint64_t *value2;
  int64_t value3;
  uint64_t value4;
  
  FUN_14221df10((uint64_t)(arg1), (uint64_t)(arg2));
  value3 = *arg2;
  value1 = (uint64_t *)(arg1 + 0x68);
  value2 = (uint64_t *)(value3 + 0x68);
  if (value1 != value2) {
    value4 = *value1;
    if (value4 != 0) {
      *(uint32_t *)(value4 + 0x20) = *(int *)(value4 + 0x20) + 1U & 0x8fbfffff;
    }
    value4 = *value2;
    if (value4 != 0) {
      if (value4 & 1) {
        *value2 = value4 - 1;
      }
      else {
        if ((*(uint32_t *)(value4 + 0x20) & 0x3fffff) != 0) {
          *(uint32_t *)(value4 + 0x20) = *(uint32_t *)(value4 + 0x20) - 1;
          FUN_1420c6790();
        }
      }
    }
    *value2 = *value1;
  }
  *(uint8_t *)(value3 + 0x60) = *(uint8_t *)(arg1 + 0x60);
  *(uint32_t *)(value3 + 100) = *(uint32_t *)(arg1 + 100);
  *(uint32_t *)(value3 + 0x70) = *(uint32_t *)(arg1 + 0x70);
  return arg2;
}
}   // namespace f4m_1424125d0

// @f4 0x142412680
namespace f4m_142412680 {
uint64_t FUN_14221df10();

uint64_t FUN_142412680(uint64_t arg1, uint64_t arg2)
{
    FUN_14221df10();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value2;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    *reinterpret_cast<uint64_t*>(value3 + 0x68) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x70);
    *reinterpret_cast<uint64_t*>(value3 + 0x70) = value7;
    return arg2;
}
}   // namespace f4m_142412680

// @f4 0x1424126c0
namespace f4m_1424126c0 {
uint64_t FUN_14221df10();

uint64_t FUN_1424126c0(uint64_t arg1, uint64_t arg2)
{
    FUN_14221df10();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x60);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint32_t*>(value3 + 0x60) = value2;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x64);
    *reinterpret_cast<uint32_t*>(value3 + 0x64) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x68);
    *reinterpret_cast<uint32_t*>(value3 + 0x68) = value7;
    const uint8_t value9 = *reinterpret_cast<const uint8_t*>(arg1 + 0x6c);
    *reinterpret_cast<uint8_t*>(value3 + 0x6c) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>(arg1 + 0x70);
    *reinterpret_cast<uint8_t*>(value3 + 0x70) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arg1 + 0x71);
    *reinterpret_cast<uint8_t*>(value3 + 0x71) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arg1 + 0x72);
    *reinterpret_cast<uint8_t*>(value3 + 0x72) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg1 + 0x73);
    *reinterpret_cast<uint8_t*>(value3 + 0x73) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg1 + 0x74);
    *reinterpret_cast<uint32_t*>(value3 + 0x74) = value19;
    const uint32_t value21 = *reinterpret_cast<const uint32_t*>(arg1 + 0x78);
    *reinterpret_cast<uint32_t*>(value3 + 0x78) = value21;
    return arg2;
}
}   // namespace f4m_1424126c0

// @f4 0x142412740
namespace f4m_142412740 {
struct RefObject_142412740
{
    char pad00[0x20];
    uint32_t refBits;       // 0x20: low 22 bits count
};

void FUN_1420c6790(RefObject_142412740* object);

struct Node_142412740;
void FUN_14221df10(Node_142412740* self, Node_142412740** out);

struct Node_142412740
{
    char pad00[0x60];
    uint32_t field60;                   // 0x60
    char pad64[4];
    RefObject_142412740* ref;           // 0x68
    uint64_t field70;                   // 0x70
    uint64_t field78;                   // 0x78
    uint32_t field80;                   // 0x80
    uint8_t byte84;                     // 0x84
    uint8_t byte85;                     // 0x85
    uint8_t byte86;                     // 0x86
    char pad87;
    uint32_t field88;                   // 0x88

    Node_142412740** FUN_142412740(Node_142412740** out);
};

Node_142412740** Node_142412740::FUN_142412740(Node_142412740** out)
{
    FUN_14221df10(this, out);
    Node_142412740* dst = *out;
    dst->byte84 = byte84;
    dst->byte85 = byte85;
    dst->byte86 = byte86;
    dst->field60 = field60;
    RefObject_142412740** srcRef = &ref;
    RefObject_142412740** dstRef = &dst->ref;
    if (srcRef != dstRef)
    {
        RefObject_142412740* n = *srcRef;
        if (n)
        {
            n->refBits++;
            n->refBits &= 0x8fbfffff;
        }
        RefObject_142412740* old = *dstRef;
        if (old)
        {
            if ((uintptr_t)old & 1)
                *dstRef = (RefObject_142412740*)((uintptr_t)old - 1);
            else
            {
                uint32_t bits = old->refBits;
                if (bits & 0x3fffff)
                {
                    old->refBits = bits - 1;
                    FUN_1420c6790(old);
                }
            }
        }
        *dstRef = *srcRef;
    }
    dst->field70 = field70;
    dst->field78 = field78;
    dst->field80 = field80;
    dst->field88 = field88;
    return out;
}
}   // namespace f4m_142412740

// @f4 0x142412830
namespace f4m_142412830 {
struct Shared_142412830 {
    char pad[0x18];
    int refs;
};

struct Dst_142412830 {
    char pad[0x60];
    Shared_142412830* shared;
    uint32_t a;
    uint32_t b;
};

struct Src_142412830 {
    char pad[0x60];
    Shared_142412830* shared;
    uint32_t a;
    uint32_t b;
};

void FUN_1421aca00(Shared_142412830* s);
void FUN_14221df10(Src_142412830* src, Dst_142412830** dst);

Dst_142412830** FUN_142412830(Src_142412830* src, Dst_142412830** out)
{
    FUN_14221df10(src, out);
    Dst_142412830* dst = *out;
    Shared_142412830* s = src->shared;
    ++s->refs;
    Shared_142412830* old = dst->shared;
    if (--old->refs == 0)
        FUN_1421aca00(old);
    dst->shared = s;
    dst->a = src->a;
    dst->b = src->b;
    return out;
}
}   // namespace f4m_142412830

// @f4 0x1424128c0
namespace f4m_1424128c0 {
void* FUN_14240b990(void* first, void* second, void* third, void* fourth);

void* FUN_1424128c0(void* first, void* second, void* third, void* fourth)
{
    void* result = FUN_14240b990(first, second, third, fourth);
    if (result != 0)
        return (char*)result + 8;
    return 0;
}
}   // namespace f4m_1424128c0

// @f4 0x1424129f0
namespace f4m_1424129f0 {
struct Object;
struct Type1_28;
struct Type2_80;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x340];
	unsigned __int64 u340;
};



unsigned __int64 FUN_1424129f0(Object* apThis)
{

	return apThis->p28->p80->u340;
}
}   // namespace f4m_1424129f0

// @f4 0x142412a10
namespace f4m_142412a10 {
struct Object;
struct Type1_28;
struct Type2_80;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x330];
	unsigned __int64 u330;
};



unsigned __int64 FUN_142412a10(Object* apThis)
{

	return apThis->p28->p80->u330;
}
}   // namespace f4m_142412a10

// @f4 0x142412a30
namespace f4m_142412a30 {
struct Object;
struct Type1_28;
struct Type2_80;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

struct Type1_28
{
	char pad00[0x80];
	Type2_80* p80;
};

struct Type2_80
{
	char pad00[0x328];
	unsigned __int64 u328;
};



unsigned __int64 FUN_142412a30(Object* apThis)
{

	return apThis->p28->p80->u328;
}
}   // namespace f4m_142412a30

// @f4 0x142412a50
namespace f4m_142412a50 {
struct Inner_142412a50
{
    char pad[0x318];
    void* value;
};

struct Middle_142412a50
{
    char pad[0x80];
    Inner_142412a50* inner;
};

class Holder_142412a50
{
public:
    void* FUN_142412a50() const;

    char pad[0x28];
    Middle_142412a50* middle;
};

void* Holder_142412a50::FUN_142412a50() const
{
    return middle->inner->value;
}
}   // namespace f4m_142412a50

// @f4 0x142412a70
namespace f4m_142412a70 {
void *FUN_142412a70(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *first = *reinterpret_cast<void *const *>(bytes + 0x28);
  void *second =
      *reinterpret_cast<void *const *>(static_cast<const char *>(first) + 0x80);
  return *reinterpret_cast<void *const *>(static_cast<const char *>(second) +
                                          0x350);
}
}   // namespace f4m_142412a70

// @f4 0x142412a90
namespace f4m_142412a90 {
uint32_t FUN_142412a90(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x2f50);
}
}   // namespace f4m_142412a90

// @f4 0x142412aa0
namespace f4m_142412aa0 {
// src: PC_PDB_2019 0x142412aa0

namespace Scaleform
{

namespace GFx
{

class IMECandidateListStyle
{
public:
    unsigned long TextColor;
    unsigned long BackgroundColor;
    unsigned long IndexBackgroundColor;
    unsigned long SelectedTextColor;
    unsigned long SelectedBackgroundColor;
    unsigned long SelectedIndexBackgroundColor;
    unsigned long ReadingWindowTextColor;
    unsigned long ReadingWindowBackgroundColor;
    unsigned int FontSize;
    unsigned int ReadingWindowFontSize;
    unsigned short Flags;

    unsigned int GetFontSize() const;
};

}

}

unsigned int Scaleform::GFx::IMECandidateListStyle::GetFontSize() const
{
    unsigned char b = Flags >> 6;
    if (b & 1)
        return FontSize;
    return 0;
}
}   // namespace f4m_142412aa0

// @f4 0x142412ac0
namespace f4m_142412ac0 {
struct Object;
struct Type1_2d0;
struct Type2_10;

struct Object
{
	char pad00[0x2d0];
	Type1_2d0* p2d0;
};

struct Type1_2d0
{
	char pad00[0x10];
	Type2_10* p10;
};

struct Type2_10
{
	char pad00[0x40];
	unsigned __int64 u40;
};



unsigned __int64 FUN_142412ac0(Object* apThis)
{

	return apThis->p2d0->p10->u40;
}
}   // namespace f4m_142412ac0

// @f4 0x142412ad0
namespace f4m_142412ad0 {
struct Obj {
    char m_pad_0x0[0x120];
    void* m_value;
};

void* FUN_142412ad0(Obj* self) { return self->m_value; }
}   // namespace f4m_142412ad0

// @f4 0x142412ae0
namespace f4m_142412ae0 {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

int FUN_142412ae0(Obj* self) { return self->m_value; }
}   // namespace f4m_142412ae0

// @f4 0x142412af0
namespace f4m_142412af0 {
struct Obj {
    char m_pad[0x9c];
    int m_value;
};

int FUN_142412af0(Obj* self) { return self->m_value; }
}   // namespace f4m_142412af0

// @f4 0x142412b00
namespace f4m_142412b00 {
namespace Scaleform
{

// Empty override-hook base: it holds no data, so the derived class keeps
// its first member at offset zero.
template <int>
class NewOverrideBase
{
};

namespace GFx
{

// Style attributes of an IME candidate list window: the color of each
// state, the font sizes, and a small bitmap of per-window options.
class IMECandidateListStyle : public NewOverrideBase<327>
{
private:
    unsigned long TextColor;
    unsigned long BackgroundColor;
    unsigned long IndexBackgroundColor;
    unsigned long SelectedTextColor;
    unsigned long SelectedBackgroundColor;
    unsigned long SelectedIndexBackgroundColor;
    unsigned long ReadingWindowTextColor;
    unsigned long ReadingWindowBackgroundColor;
    unsigned int FontSize;
    unsigned int ReadingWindowFontSize;
    unsigned short Flags;

public:
    unsigned long GetIndexBackgroundColor() const;
};

} // namespace GFx

} // namespace Scaleform

// src: PC_PDB_2019 0x142412b00
unsigned long Scaleform::GFx::IMECandidateListStyle::GetIndexBackgroundColor() const
{
    // The window option bits live in the low byte of Flags; bit 2 selects
    // whether the index column uses its own background color.
    if ((unsigned char)((Flags >> 2) & 1))
        return IndexBackgroundColor;
    return 0;
}
}   // namespace f4m_142412b00

// @f4 0x142412b20
namespace f4m_142412b20 {
struct Object;
struct Local8;
struct Type2_2d0;
struct Type3_10;
struct Result0;

struct Object
{
	char pad00[0x2d0];
	Type2_2d0* p2d0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Type2_2d0
{
	char pad00[0x10];
	Type3_10* p10;
};

struct Member10_Type3_10
{
	char data[0x8];
};

struct Type3_10
{
	char pad00[0x10];
	Member10_Type3_10 k10;
};

struct Result0
{
	unsigned __int64 u0;
};

Result0* FUN_142129fc0(void*, void*);
void FUN_14210ec90(unsigned __int64);

unsigned __int64 FUN_142412b20(Object* apThis)
{
	Local8 kLocal8;
	Result0* r0 = FUN_142129fc0(&apThis->p2d0->p10->k10, &kLocal8);
	unsigned __int64 v0 = kLocal8.u0;
	unsigned __int64 v1 = r0->u0;
	if (v0)
	{
	FUN_14210ec90(v0);
	}
	return v1;
}
}   // namespace f4m_142412b20

// @f4 0x142412f50
namespace f4m_142412f50 {
struct Obj {
    void* vtable;
    uint8_t unknown8[0x68];
    uint32_t f70;
};
extern void* DAT_142f18090;
void* FUN_142080150(void* arg);
void FUN_142216fa0(Obj* obj, void* arg);
// Allocates and initializes an object, storing it through out (null on failure).
Obj** FUN_142412f50(Obj** out, void* arg)
{
    Obj* obj = (Obj*)FUN_142080150(arg);
    if (obj) {
        FUN_142216fa0(obj, arg);
        obj->f70 = 0;
        obj->vtable = &DAT_142f18090;
        *out = obj;
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace f4m_142412f50

// @f4 0x142412fd0
namespace f4m_142412fd0 {
extern unsigned char DAT_142f17e20[];

struct CreatedObject
{
    unsigned char* unknown000;
};

struct ObjectOutput
{
    CreatedObject* object;
};

CreatedObject* FUN_142080150(void* source);
void FUN_142216d30(CreatedObject* object, void* source);

ObjectOutput* FUN_142412fd0(ObjectOutput* output, void* source)
{
    CreatedObject* object = FUN_142080150(source);
    if (object != NULL)
    {
        FUN_142216d30(object, source);
        output->object = object;
        object->unknown000 = DAT_142f17e20;
        return output;
    }
    output->object = NULL;
    return output;
}
}   // namespace f4m_142412fd0
