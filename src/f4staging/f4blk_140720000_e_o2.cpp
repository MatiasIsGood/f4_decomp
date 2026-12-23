// src/f4staging/f4blk_140720000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x14072e040
namespace f4m_14072e040 {
struct Arg1;
struct Arg2;

struct Arg1
{
	unsigned short u0;
};

struct Arg2
{
	unsigned short u0;
};



void FUN_14072e040(unsigned int auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = (unsigned short)auiArg0;
	apArg2->u0 = (unsigned short)((unsigned int)auiArg0 >> 0x10);
}
}   // namespace f4m_14072e040

// @f4 0x14072e060
namespace f4m_14072e060 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_14072e060(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14072e060

// @f4 0x14072e070
namespace f4m_14072e070 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072e070(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072e070

// @f4 0x14072e0f0
namespace f4m_14072e0f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14072e0f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072e0f0

// @f4 0x14072e170
namespace f4m_14072e170 {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* DAT_1438ccfd0;
void FUN_140006a20(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool FUN_14072e170(Resource* const& entry) const;
};

bool SetResourcePriority::FUN_14072e170(Resource* const& entry) const
{
    Resource* resource = entry;
    if (resource)
        FUN_140006a20(&DAT_1438ccfd0->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace f4m_14072e170

// @f4 0x14072e200
namespace f4m_14072e200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14072e200(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072e200

// @f4 0x14072e220
namespace f4m_14072e220 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14072e220(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072e220

// @f4 0x14072e250
namespace f4m_14072e250 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14072e250 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14072e250 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14072e250* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry14072e250* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_14072e250(void* context, Entry14072e250** item)
{
    EntryManager14072e250* manager = DAT_1458cd0a0;
    Entry14072e250* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14072e250

// @f4 0x14072e2a0
namespace f4m_14072e2a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072e2a0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072e2a0

// @f4 0x14072e320
namespace f4m_14072e320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072e320(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072e320

// @f4 0x14072e370
namespace f4m_14072e370 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14072e370(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072e370

// @f4 0x14072e410
namespace f4m_14072e410 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" uint8_t DAT_145a05dd0;
extern "C" uint64_t DAT_145a05df0[12];

extern "C" void* FUN_14072e410(uint8_t index)
{
    if (DAT_145a05dd0 == 0) {
        FUN_142936d38(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    if (index < 0xC) {
        return reinterpret_cast<void*>(DAT_145a05df0[index]);
    }
    return nullptr;
}
}   // namespace f4m_14072e410

// @f4 0x14072e470
namespace f4m_14072e470 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" uint8_t DAT_145a05dd0;
extern "C" void* DAT_145a05df0;

extern "C" void FUN_14072e470(uint8_t index, void* value)
{
    if (DAT_145a05dd0 == 0) {
        FUN_142936d38(&DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    if (index < 0xC) {
        reinterpret_cast<void**>(&DAT_145a05df0)[index] = value;
    }
}
}   // namespace f4m_14072e470

// @f4 0x14072e4d0
namespace f4m_14072e4d0 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);
extern "C" uint8_t DAT_145a05dd0;
extern "C" uint8_t DAT_145a05df0;

extern "C" void FUN_14072e4d0(uint8_t index)
{
    if (DAT_145a05dd0 == 0) {
        FUN_142936d38(&DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    if (index < 0xC) {
        *reinterpret_cast<uint64_t*>(&DAT_145a05df0 + index * 8) = 0;
    }
}
}   // namespace f4m_14072e4d0

// @f4 0x14072e530
namespace f4m_14072e530 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};
extern void* DAT_142cfcf68[];
void FUN_141b94ee0(Object* apThis);

Object* FUN_14072e530(Object* apThis)
{
	FUN_141b94ee0(apThis);
	apThis->pVtable = DAT_142cfcf68;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u24 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_14072e530

// @f4 0x14072e570
namespace f4m_14072e570 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	float f10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int DAT_1437437b8;
extern void* DAT_142cfcf68[];
void FUN_141b94ee0();

Object* FUN_14072e570(Object* apThis, unsigned __int64 auiArg1, float afArg2)
{
	FUN_141b94ee0();
	apThis->u18 = auiArg1;
	apThis->f10 = afArg2;
	apThis->u20 = 0;
	apThis->u24 = 0;
	apThis->pVtable = DAT_142cfcf68;
	apThis->u28 = DAT_1437437b8;
	DAT_1437437b8 = (DAT_1437437b8 + 1) == 0xffffffff ? 1 : (DAT_1437437b8 + 1);
	return apThis;
}
}   // namespace f4m_14072e570

// @f4 0x14072e5f0
namespace f4m_14072e5f0 {
// src: RTTI
struct NiRefObject {
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

extern uint32_t DAT_145c08e70;
extern void* DAT_142c4cc38;

void FUN_14072e5f0(NiRefObject* object)
{
    object->unk18 = 0;
    object->unk10 = 0;
    object->unk20 = 0;
    object->unk24 = 0;
    object->vtable = &DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
}
}   // namespace f4m_14072e5f0

// @f4 0x14072e620
namespace f4m_14072e620 {
// Ages the effect by the elapsed time; whether it is still within its lifetime.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiObject)
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (BSTempEffect); the fields are named in our own words
class BSTempEffect : public NiObject
{
public:
    bool FUN_14072e620(float elapsed);

    float lifetime;   // 010
    unsigned char unknown014[0xC];
    float age;        // 020
};

bool BSTempEffect::FUN_14072e620(float elapsed)
{
    age += elapsed;
    return !(age > lifetime);
}
}   // namespace f4m_14072e620

// @f4 0x14072e640
namespace f4m_14072e640 {
class BSTempEffect;

int FUN_14072e640(const BSTempEffect*)
{
    return 0;
}
}   // namespace f4m_14072e640

// @f4 0x14072e650
namespace f4m_14072e650 {
struct Object_14072e650
{
    uint64_t unk00;
    uint64_t unk08;
    float    unk10;
    uint64_t unk14;
    float    unk20;
    uint8_t  unk24;
    uint32_t unk28;
};

struct Writer_14072e650
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

void FUN_140d0a110(void* writer, uint32_t size);

static inline void WriterFloat_14072e650(Writer_14072e650* writer, float value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    *(float*)&writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterByte_14072e650(Writer_14072e650* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

static inline void WriterUInt32_14072e650(Writer_14072e650* writer, uint32_t value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        FUN_140d0a110(writer, end);

    *(uint32_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

void FUN_14072e650(Object_14072e650* location, Writer_14072e650* writer)
{
    WriterFloat_14072e650(writer, location->unk10);
    WriterFloat_14072e650(writer, location->unk20);
    WriterByte_14072e650(writer, location->unk24);
    WriterUInt32_14072e650(writer, location->unk28);
}
}   // namespace f4m_14072e650

// @f4 0x14072e730
namespace f4m_14072e730 {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_14072e730(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140d06e20(auiArg1, &apThis->k10, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k20, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k24, 1, 1);
	FUN_140d06e20(auiArg1, &apThis->k28, 4, 4);
}
}   // namespace f4m_14072e730

// @f4 0x14072e7b0
namespace f4m_14072e7b0 {
// Does nothing (an empty override or callback).
void FUN_14072e7b0()
{
}
}   // namespace f4m_14072e7b0

// @f4 0x14072e7c0
namespace f4m_14072e7c0 {
class DispatchInterface14072e7c0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

extern uint8_t DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];

uint64_t FUN_14072e7c0(uint32_t arg1)
{
    const uint8_t value101 = DAT_145a05dd0;
    if (!(value101 != 0)) {
        FUN_142936d38(reinterpret_cast<uintptr_t>(DAT_145a05df0), 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x60));
        DAT_145a05dd0 = 1;
    }
    if (!(static_cast<uint8_t>(arg1) >= 12)) {
        const uint64_t value571 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DAT_145a05df0) + (static_cast<uint64_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg1))) * 8));
        if (!(value571 == 0)) {
            const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value571);
            return reinterpret_cast<DispatchInterface14072e7c0_4f*>(value571)->Invoke();
        } else {
            return static_cast<uint64_t>(0);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_14072e7c0

// @f4 0x14072e830
namespace f4m_14072e830 {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool FUN_14072e830(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace f4m_14072e830

// @f4 0x14072e840
namespace f4m_14072e840 {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool FUN_14072e840(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace f4m_14072e840

// @f4 0x14072e850
namespace f4m_14072e850 {
namespace {
class BSTempEffectScreenSpaceDecal;
}

bool FUN_14072e850(const BSTempEffectScreenSpaceDecal*)
{
    return false;
}
}   // namespace f4m_14072e850

// @f4 0x14072e860
namespace f4m_14072e860 {
// Does nothing (an empty override or callback).
void FUN_14072e860()
{
}
}   // namespace f4m_14072e860

// @f4 0x14072e870
namespace f4m_14072e870 {
// Does nothing (an empty override or callback).
void FUN_14072e870()
{
}
}   // namespace f4m_14072e870

// @f4 0x14072e880
namespace f4m_14072e880 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	char pad08[0x10];
	unsigned __int64 u18;
};



void FUN_14072e880(Object* apThis)
{
	apThis->u18 = 0;
	apThis->V57();
}
}   // namespace f4m_14072e880

// @f4 0x14072e8a0
namespace f4m_14072e8a0 {
void* FUN_14072e8a0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14072e8a0

// @f4 0x14072e8b0
namespace f4m_14072e8b0 {
void FUN_140005ae0(void*);

void FUN_14072e8b0(void* apArg1)
{
    FUN_140005ae0(*(void**)apArg1);
}
}   // namespace f4m_14072e8b0

// @f4 0x14072e8c0
namespace f4m_14072e8c0 {
void* FUN_14072e8c0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14072e8c0

// @f4 0x14072e8d0
namespace f4m_14072e8d0 {
void FUN_140005de0(void*);

void FUN_14072e8d0(void* apArg1)
{
    FUN_140005de0(*(void**)apArg1);
}
}   // namespace f4m_14072e8d0

// @f4 0x14072e8e0
namespace f4m_14072e8e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142cfd168[];
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern void* DAT_145a05df8;
void FUN_142936d38(void*, int, int);

void* FUN_14072e8e0(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142cfd168;
    if (!DAT_145a05dd0)
    {
        FUN_142936d38(DAT_145a05df0, 0, 0x60 + 0);
        DAT_145a05dd0 = 1;
        DAT_145a05df8 = apArg1;
        return apArg1;
    }
    DAT_145a05df8 = apArg1;
    return apArg1;
}
}   // namespace f4m_14072e8e0

// @f4 0x14072e940
namespace f4m_14072e940 {
extern "C" void* DAT_142cfd180;
extern "C" void FUN_142936d38(void* dst, int value, size_t size);
extern "C" char DAT_145a05dd0;
extern "C" char DAT_145a05df0;
extern "C" void* DAT_145a05e10;

struct ConcreteTempEffectFactory_14072e940 {
    void* vtable;
};

extern "C" ConcreteTempEffectFactory_14072e940* FUN_14072e940(ConcreteTempEffectFactory_14072e940* self)
{
    if (DAT_145a05dd0 == 0) {
        self->vtable = &DAT_142cfd180;
        FUN_142936d38(&DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
        DAT_145a05e10 = self;
    } else {
        self->vtable = &DAT_142cfd180;
        DAT_145a05e10 = self;
    }
    return self;
}
}   // namespace f4m_14072e940

// @f4 0x14072e9a0
namespace f4m_14072e9a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142cfd198[];
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern void* DAT_145a05e18;
void FUN_142936d38(void*, int, int);

void* FUN_14072e9a0(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142cfd198;
    if (!DAT_145a05dd0)
    {
        FUN_142936d38(DAT_145a05df0, 0, 0x60 + 0);
        DAT_145a05dd0 = 1;
        DAT_145a05e18 = apArg1;
        return apArg1;
    }
    DAT_145a05e18 = apArg1;
    return apArg1;
}
}   // namespace f4m_14072e9a0

// @f4 0x14072ea00
namespace f4m_14072ea00 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142cfd150[];
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern void* DAT_145a05e28;
void FUN_142936d38(void*, int, int);

void* FUN_14072ea00(Object* __restrict apArg1)
{
    apArg1->m0 = DAT_142cfd150;
    if (!DAT_145a05dd0)
    {
        FUN_142936d38(DAT_145a05df0, 0, 0x60 + 0);
        DAT_145a05dd0 = 1;
        DAT_145a05e28 = apArg1;
        return apArg1;
    }
    DAT_145a05e28 = apArg1;
    return apArg1;
}
}   // namespace f4m_14072ea00

// @f4 0x14072ea60
namespace f4m_14072ea60 {
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern unsigned char DAT_145a05df8[];
extern unsigned char DAT_142cfd168[];
extern unsigned char DAT_142c5afb8[];
void* memset(void*, int, size_t);

void FUN_14072ea60(void* __restrict apArg1)
{
    void* __restrict lValue = DAT_142cfd168;
    *(void**)apArg1 = lValue;
    if (DAT_145a05dd0 == 0)
    {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    lValue = DAT_142c5afb8;
    *(void**)DAT_145a05df8 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace f4m_14072ea60

// @f4 0x14072eab0
namespace f4m_14072eab0 {
// The vtable installed first, from the inlined construction of the concrete
// factory.  src: RTTI (??_7?$ConcreteTempEffectFactory@VBSTempEffect@@$03@@6B@)
extern char DAT_142cfd180[];
// The interface vtable installed last.  src: RTTI (??_7ITempEffectFactory@@6B@)
extern char DAT_142c5afb8[];

// The one-time initialisation guard, the zeroed static block it protects and
// the singleton slot cleared on every construction.  src: data references
extern char DAT_145a05dd0;
extern char DAT_145a05df0[0x60];
extern void* DAT_145a05e10;

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void FUN_14072eab0(void** self)
{
    if (DAT_145a05dd0 == 0 ? (*self = DAT_142cfd180, true) : (*self = DAT_142cfd180, false)) {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e10 = 0;
    *self = DAT_142c5afb8;
}
}   // namespace f4m_14072eab0

// @f4 0x14072eb00
namespace f4m_14072eb00 {
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern unsigned char DAT_145a05e18[];
extern unsigned char DAT_142cfd198[];
extern unsigned char DAT_142c5afb8[];
void* memset(void*, int, size_t);

void FUN_14072eb00(void* __restrict apArg1)
{
    void* __restrict lValue = DAT_142cfd198;
    *(void**)apArg1 = lValue;
    if (DAT_145a05dd0 == 0)
    {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    lValue = DAT_142c5afb8;
    *(void**)DAT_145a05e18 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace f4m_14072eb00

// @f4 0x14072eb50
namespace f4m_14072eb50 {
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern unsigned char DAT_145a05e28[];
extern unsigned char DAT_142cfd150[];
extern unsigned char DAT_142c5afb8[];
void* memset(void*, int, size_t);

void FUN_14072eb50(void* __restrict apArg1)
{
    void* __restrict lValue = DAT_142cfd150;
    *(void**)apArg1 = lValue;
    if (DAT_145a05dd0 == 0)
    {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    lValue = DAT_142c5afb8;
    *(void**)DAT_145a05e28 = 0;
    *(void**)apArg1 = lValue;
}
}   // namespace f4m_14072eb50

// @f4 0x14072eba0
namespace f4m_14072eba0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c5afb8[];
extern uint8_t DAT_142cfd168[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_145a05dd0;
extern unsigned char DAT_145a05df0[];
extern void* DAT_145a05df8;
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_142936d38(void*, int, int);

Object* FUN_14072eba0(Object* __restrict apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cfd168;
    if (!DAT_145a05dd0)
    {
        FUN_142936d38(DAT_145a05df0, 0, 0 + 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05df8 = 0;
    apArg1->m0 = DAT_142c5afb8;
    if ((apArg2 & 0x1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14072eba0

// @f4 0x14072ec40
namespace f4m_14072ec40 {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char DAT_142cfd180[];
// The interface vtable installed last.  src: RTTI
extern char DAT_142c5afb8[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char DAT_145a05dd0;
extern char DAT_145a05df0[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* DAT_145a05e10;

// Registration state and the manager it registers with.  src: data references
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Manager helpers.  src: call sites
void FUN_141b0f450(void* manager, void* state);
void FUN_141b0f2e0(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* FUN_14072ece0(void** self, uint32_t registerFactory)
{
    if (DAT_145a05dd0 == 0 ? (*self = DAT_142cfd180, true) : (*self = DAT_142cfd180, false)) {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e10 = 0;
    *self = DAT_142c5afb8;
    if (registerFactory & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14072ec40

// @f4 0x14072ece0
namespace f4m_14072ece0 {
// The vtable installed before the guarded static setup, from the inlined
// construction of the concrete temporary-effect factory.  src: RTTI
extern char DAT_142cfd198[];
// The interface vtable installed last.  src: RTTI
extern char DAT_142c5afb8[];

// The one-time initialisation guard and the zeroed static block it protects.  src: data references
extern char DAT_145a05dd0;
extern char DAT_145a05df0[0x60];
// The singleton slot cleared on every construction.  src: data references
extern void* DAT_145a05e18;

// Registration state and the manager it registers with.  src: data references
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980[];

// Manager helpers.  src: call sites
void FUN_141b0f450(void* manager, void* state);
void FUN_141b0f2e0(void* manager, void* factory, void* reserved);

// Construct a temporary-effect factory.  The concrete vtable is written before
// the guarded static setup so the clear cannot be discarded, and the interface
// vtable is written after the singleton slot is cleared.
void* FUN_14072ece0(void** self, uint32_t registerFactory)
{
    if (DAT_145a05dd0 == 0 ? (*self = DAT_142cfd198, true) : (*self = DAT_142cfd198, false)) {
        memset(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }
    DAT_145a05e18 = 0;
    *self = DAT_142c5afb8;
    if (registerFactory & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14072ece0

// @f4 0x14072ed80
namespace f4m_14072ed80 {
extern uint8_t DAT_145a05dd0;
extern uint8_t DAT_145a05df0[0x60];
extern void* DAT_145a05e28;
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern const void* const DAT_142cfd150[];
extern const void* const DAT_142c5afb8[];

void FUN_141b0f450(uint64_t* manager, int* state);
void FUN_142936d38(void* dest, uint32_t value, size_t count);

struct EffectFactory_14072ed80 {
    const void* const* vtable;   
};

EffectFactory_14072ed80* FUN_14072ed80(EffectFactory_14072ed80* __restrict object, uint32_t flags)
{
    object->vtable = DAT_142cfd150;

    if (DAT_145a05dd0 == 0) {
        FUN_142936d38(DAT_145a05df0, 0, 0x60);
        DAT_145a05dd0 = 1;
    }

    DAT_145a05e28 = 0;
    object->vtable = DAT_142c5afb8;

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(object, false);
    }

    return object;
}
}   // namespace f4m_14072ed80

// @f4 0x14072ee20
namespace f4m_14072ee20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    unsigned char m24; // +0x24
};


extern int DAT_1438cce00;
extern int DAT_145c08e70;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_14072ee20(Object* apArg1, unsigned char apArg2)
{
    apArg1->m18 = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m24 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement((long*)&DAT_145c08e70);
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
}   // namespace f4m_14072ee20

// @f4 0x14072ee90
namespace f4m_14072ee90 {
// The temporary effect's virtual table.
extern const void* const DAT_142cfcf68[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct BSTempEffect
{
    const void* const* vtable; // 0x00
    uint64_t unk08;
    int unk10;                 // 0x10
    uint32_t unk14;
    void* unk18;               // 0x18
    int unk20;                 // 0x20
    bool unk24;                // 0x24
    uint8_t unk25;             // 0x25
    uint16_t unk26;            // 0x26
    int unk28;                 // 0x28
};

void FUN_141b0f450(uint64_t* heap, int* state);
void* FUN_141b0efd0(uint64_t* heap, size_t size, int alignment, int flags);
void FUN_141b94ee0(BSTempEffect* effect);

BSTempEffect* FUN_14072ee90()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    BSTempEffect* effect = (BSTempEffect*)FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, 0);
    if (effect)
    {
        FUN_141b94ee0(effect);
        effect->vtable = DAT_142cfcf68;
        effect->unk10 = 0;
        effect->unk18 = 0;
        effect->unk20 = 0;
        effect->unk24 = false;
        effect->unk28 = 0;

        return effect;
    }

    return 0;
}
}   // namespace f4m_14072ee90

// @f4 0x14072ef10
namespace f4m_14072ef10 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cfcf68[];
void FUN_141b0f450(void*, void*);
void FUN_141b94ee0(Result1*);

Result1* FUN_14072ef10()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	FUN_141b94ee0(r1);
	r1->pVtable = DAT_142cfcf68;
	r1->u10 = 0;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u24 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14072ef10

// @f4 0x14072ef90
namespace f4m_14072ef90 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	unsigned int u20;
	unsigned char u24;
	char pad25[0x3];
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142cfcf68[];
void FUN_141b0f450(void*, void*);
void FUN_141b94ee0(Result1*);

Result1* FUN_14072ef90()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	FUN_141b94ee0(r1);
	r1->pVtable = DAT_142cfcf68;
	r1->u10 = 0;
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u24 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_14072ef90
