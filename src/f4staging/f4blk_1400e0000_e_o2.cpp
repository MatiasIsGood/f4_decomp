// src/f4staging/f4blk_1400e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1400ee160
namespace f4m_1400ee160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400ee160(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400ee160

// @f4 0x1400ee1a0
namespace f4m_1400ee1a0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_1400ee1a0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_1400ee1a0

// @f4 0x1400ee1f0
namespace f4m_1400ee1f0 {
// FUN_1400ee1f0: deleter for pooled entries. Destroys the entry's data member, then the entry
// itself, and returns the block to the pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

struct EntryData
{
    unsigned char pad00[0x8];
};

struct PooledEntry
{
    unsigned char pad00[0x20];
    EntryData data;
};

void FUN_14035c240(EntryData* a_data);
void FUN_141b6d030(PooledEntry* a_entry);

struct PooledEntryDeleter
{
    void FUN_1400ee1f0(PooledEntry* a_entry);
};

void PooledEntryDeleter::FUN_1400ee1f0(PooledEntry* a_entry)
{
    if (a_entry) {
        FUN_14035c240(&a_entry->data);
        FUN_141b6d030(a_entry);
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, a_entry, 0);
    }
}
}   // namespace f4m_1400ee1f0

// @f4 0x1400ee290
namespace f4m_1400ee290 {
struct Arg1;
class Type1_20;

struct Arg1
{
	char pad00[0x20];
	Type1_20* p20;
};

class Type1_20
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b6d030(Arg1*);
void FUN_141b0f450(void*, void*);

void FUN_1400ee290(void*, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_20* v0 = apArg1->p20;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	FUN_141b6d030(apArg1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apArg1, false);
	}
}
}   // namespace f4m_1400ee290

// @f4 0x1400ee3c0
namespace f4m_1400ee3c0 {
void FUN_1400ed720(void*, bool);

void FUN_1400ee3c0(void* apArg1)
{
    FUN_1400ed720((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace f4m_1400ee3c0

// @f4 0x1400ee3d0
namespace f4m_1400ee3d0 {
void FUN_1400e79b0(void* apThis, void* apOut);

void FUN_1400ee3d0(char* apThis)
{
	char acBuffer[8];
	FUN_1400e79b0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_1400ee3d0

// @f4 0x1400ee3f0
namespace f4m_1400ee3f0 {
struct UnkTarget_1400ee3f0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot_1400ee3f0
{
    UnkTarget_1400ee3f0* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray_1400ee3f0
{
    unsigned int capacity;  // 0x00
    UnkSlot_1400ee3f0* heapSlots;     // 0x08

    UnkSlot_1400ee3f0* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot_1400ee3f0*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList_1400ee3f0
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray_1400ee3f0 slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int FUN_1400ee3f0(UnkSlotList_1400ee3f0* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget_1400ee3f0* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace f4m_1400ee3f0

// @f4 0x1400ee490
namespace f4m_1400ee490 {
typedef void (*CompletionCallback)(void*);

extern "C" void FUN_141ca8b90(void* self);

// src: reasoned name, performs the base operation and invokes the optional completion callback.
void CompleteOperation(void* self)
{
    FUN_141ca8b90(self);

    unsigned char* object = static_cast<unsigned char*>(self);
    CompletionCallback callback = *reinterpret_cast<CompletionCallback*>(object + 0xd8);
    if (callback)
        callback(*reinterpret_cast<void**>(object + 0xd0));
}
}   // namespace f4m_1400ee490

// @f4 0x1400ee4c0
namespace f4m_1400ee4c0 {
// Does nothing (an empty override or callback).
void FUN_1400ee4c0()
{
}
}   // namespace f4m_1400ee4c0

// @f4 0x1400ee4d0
namespace f4m_1400ee4d0 {
struct Object1400ee4d0 {
    uint8_t unk00[0xf];
    uint8_t unk0F;
    uint8_t unk10[0x50];
    void* member60;
};

struct Manager1400ee4d0;
extern Manager1400ee4d0* DAT_1458d0800;

void FUN_141b6d1c0(Manager1400ee4d0* manager, void** member, uint8_t value);

// Passes the object's member at +0x60 and its byte at +0xF to the global manager.
void FUN_1400ee4d0(Object1400ee4d0* object)
{
    FUN_141b6d1c0(DAT_1458d0800, object ? &object->member60 : nullptr, object->unk0F);
}
}   // namespace f4m_1400ee4d0

// @f4 0x1400ee4f0
namespace f4m_1400ee4f0 {
void** FUN_1400ee4f0(char* apThis, void** apOut)
{
	char* pBase = *reinterpret_cast<char**>(apThis + 0x28);
	if (pBase)
	{
		char* pEnd = pBase + *reinterpret_cast<unsigned int*>(apThis + 0xc) * 24ull;
		apOut[0] = pEnd;
		apOut[1] = pEnd;
		return apOut;
	}
	apOut[0] = 0;
	apOut[1] = 0;
	return apOut;
}
}   // namespace f4m_1400ee4f0

// @f4 0x1400ee520
namespace f4m_1400ee520 {
uint64_t FUN_1400ee520(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    if (value2 < (value1 + 0xc00)) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value1 + 0xc00));
    *reinterpret_cast<uint64_t*>(arg2) = (value3 != 0) ? value3 : value2;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
    return arg2;
}
}   // namespace f4m_1400ee520

// @f4 0x1400ee560
namespace f4m_1400ee560 {
uint64_t FUN_1400ee560(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value1 == 0) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    if (value2 < (value1 + 0x30)) {
        *reinterpret_cast<uint64_t*>(arg2) = value2;
        *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
        return arg2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((value1 + 0x30));
    *reinterpret_cast<uint64_t*>(arg2) = (value3 != 0) ? value3 : value2;
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = 0;
    return arg2;
}
}   // namespace f4m_1400ee560

// @f4 0x1400ee590
namespace f4m_1400ee590 {
struct E24 { uint64_t a, b, c; };
struct EntryRange24 { E24* first; E24* last; };
struct EntryTable24_1400ee590 { uint32_t pad; uint32_t index; uint64_t pad2[3]; E24* data; EntryRange24 GetRangeAtIndex() const; };
EntryRange24 EntryTable24_1400ee590::GetRangeAtIndex() const { EntryRange24 r; if (data) { E24* p = data + index; r.first = p; r.last = p; } else { r.first = 0; r.last = 0; } return r; }
}   // namespace f4m_1400ee590

// @f4 0x1400ee5c0
namespace f4m_1400ee5c0 {
struct E24 { uint64_t a, b, c; };
struct EntryRange24 { E24* first; E24* last; };
struct EntryTable24_1400ee5c0 { uint32_t pad; uint32_t index; uint64_t pad2[3]; E24* data; EntryRange24 GetRangeAtIndex() const; };
EntryRange24 EntryTable24_1400ee5c0::GetRangeAtIndex() const { EntryRange24 r; if (data) { E24* p = data + index; r.first = p; r.last = p; } else { r.first = 0; r.last = 0; } return r; }
}   // namespace f4m_1400ee5c0

// @f4 0x1400ee5f0
namespace f4m_1400ee5f0 {
unsigned int FUN_1400ee5f0(unsigned __int64 auiArg0)
{

	return (unsigned int)(auiArg0 >> 4) & 0x1fff;
}
}   // namespace f4m_1400ee5f0

// @f4 0x1400ee600
namespace f4m_1400ee600 {
unsigned int FUN_1400ee600(unsigned __int64 auiArg0)
{

	return (unsigned int)(auiArg0 >> 4) & 0x3ff;
}
}   // namespace f4m_1400ee600

// @f4 0x1400ee610
namespace f4m_1400ee610 {
unsigned int FUN_1400ee610(unsigned __int64 auiArg0)
{

	return (unsigned int)(auiArg0 >> 4) & 0x7ff;
}
}   // namespace f4m_1400ee610

// @f4 0x1400ee620
namespace f4m_1400ee620 {
// Does nothing (an empty override or callback).
void FUN_1400ee620()
{
}
}   // namespace f4m_1400ee620

// @f4 0x1400ee630
namespace f4m_1400ee630 {
uint64_t FUN_1400e78b0(uint64_t, uint64_t);

uint64_t FUN_1400ee630(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = FUN_1400e78b0((arg1 + 0x88600), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1400ee630

// @f4 0x1400ee650
namespace f4m_1400ee650 {
extern "C" void FUN_1400e78b0(void* destination, uint8_t** source);

// src: reasoned name
void ProcessEmbeddedRegion(uint8_t* object, bool repeat)
{
    if (repeat) {
        uint8_t* source = object + 0x100;
        uint8_t* destination = source + 0x88600;
        uint64_t remaining = 0x200;
        do {
            FUN_1400e78b0(destination, &source);
        } while (--remaining);
    } else {
        uint8_t* source = object + 0x100;
        FUN_1400e78b0(source + 0x88600, &source);
    }
}
}   // namespace f4m_1400ee650

// @f4 0x1400ee780
namespace f4m_1400ee780 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void FUN_1400ee8d0(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t FUN_1400ee780(uint8_t* arena, HandleStateWord** slot)
{
    HandleStateWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400ee8d0(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_1400ee780

// @f4 0x1400ee7e0
namespace f4m_1400ee7e0 {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord_1400ee7e0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void FUN_1400ee940(void* arena, HandleStateWord_1400ee7e0* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t FUN_1400ee7e0(uint8_t* arena, HandleStateWord_1400ee7e0** slot)
{
    HandleStateWord_1400ee7e0* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400ee940(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace f4m_1400ee7e0

// @f4 0x1400ee840
namespace f4m_1400ee840 {
void FUN_1400e79b0(void* apThis, void* apOut);

void FUN_1400ee840(char* apThis)
{
	char acBuffer[8];
	FUN_1400e79b0(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace f4m_1400ee840

// @f4 0x1400ee860
namespace f4m_1400ee860 {
struct LocalString_1400ee860
{
    uint64_t unk00;
    uint64_t unk08;
};

struct LookupOptions_1400ee860
{
    uint64_t unk00;
    uint8_t unk08;
};

struct OwnerObject_1400ee860
{
    uint8_t unk00[0x100];
    uint64_t table;
};

void FUN_141b41ca0(void* str);
void* FUN_1400f0230(void* table, void* key, LookupOptions_1400ee860* options);
void FUN_1400ef830(OwnerObject_1400ee860* owner, void* key, LookupOptions_1400ee860* options, void* unused);
void FUN_141b41e60(void**);

void FUN_1400ee860(OwnerObject_1400ee860* owner, void* key)
{
    LocalString_1400ee860 localString;
    LookupOptions_1400ee860 options;
    options.unk00 = 0;
    options.unk08 = 1;

    FUN_141b41ca0(&localString);

    void* entry = FUN_1400f0230((void*)((uint8_t*)owner + 0x100), key, &options);
    if (entry != 0)
        FUN_1400ef830(owner, key, &options, 0);

    FUN_141b41e60((void**)&localString);
}
}   // namespace f4m_1400ee860

// @f4 0x1400ee8d0
namespace f4m_1400ee8d0 {
extern "C" {
void FUN_14035c010(void* entry);
void FUN_141b41ca0(void* guard);
void* FUN_1400efff0(void* index, const void* key, void* entry);
void FUN_1400ef9a0(void* owner, const void* key, void* entry, uint32_t flags);
void FUN_141b41e60(void* guard);
void FUN_14035c100(void* entry);
}

// src: reasoned name
void ProcessIndexedEntry(void* owner, const void* key)
{
    uint64_t storage[4];
    FUN_14035c010(storage);
    FUN_141b41ca0(&storage[3]);
    if (FUN_1400efff0(static_cast<uint8_t*>(owner) + 0x100, key, storage)) {
        FUN_1400ef9a0(owner, key, storage, 0);
    }
    FUN_141b41e60(&storage[3]);
    FUN_14035c100(storage);
}
}   // namespace f4m_1400ee8d0

// @f4 0x1400ee940
namespace f4m_1400ee940 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct StackObj20
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t mc;
    uint8_t mc_hi; // +0xc
    unsigned char me; // +0xe
};

void FUN_1400efb10(void*, void*, void*, int);
void* FUN_1400f0110(void*, void*, void*);
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);

void FUN_1400ee940(Object* apEntry, void* apArg1)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    FUN_141b41ca0(&tmp);
    tmp.m8 = 0;
    tmp.mc = 0x0; tmp.mc_hi = 0x0;
    tmp.me = 0;
    FUN_141b41ca0(tmp2);
    if ((FUN_1400f0110(&apEntry->m100, apArg1, &tmp)) != 0)
    {
        FUN_1400efb10(apEntry, apArg1, &tmp, 0);
    }
    FUN_141b41e60(tmp2);
    FUN_141b41e60(&tmp);
}
}   // namespace f4m_1400ee940

// @f4 0x1400ee9d0
namespace f4m_1400ee9d0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint8_t);
extern void FUN_141b0f450(uint64_t, uint64_t);

void FUN_1400ee9d0(uint64_t argument1,int64_t argument2)
{
  if (argument2 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
    }
    FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(argument2), (uint8_t)(1));
  }
  return;
}
}   // namespace f4m_1400ee9d0

// @f4 0x1400eea50
namespace f4m_1400eea50 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSTextureDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1400eea50
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSTextureDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1400eea50

// @f4 0x1400eeaa0
namespace f4m_1400eeaa0 {
struct Obj {
    char m_pad_0x0[0x2d0];
    void* m_value;
};

void* FUN_1400eeaa0(Obj* self) { return self->m_value; }
}   // namespace f4m_1400eeaa0

// @f4 0x1400eeab0
namespace f4m_1400eeab0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1400eeab0(Obj* self) { return (Obj*)((char*)self + 0x170); }
}   // namespace f4m_1400eeab0

// @f4 0x1400eeac0
namespace f4m_1400eeac0 {
class QueuedReference {
public:
    virtual void Release(int deleteFlags);
    uint64_t queueData[5];
    volatile long referenceCount;
};

struct QueueEntry {
    uint32_t handle;
    QueuedReference* value;
};

struct QueueIterator {
    const QueueEntry* current;
};

struct QueueMap {
    void FUN_1400eeac0(const QueueIterator& position, uint32_t& handle, QueuedReference*& value);
};

void QueueMap::FUN_1400eeac0(const QueueIterator& position, uint32_t& handle, QueuedReference*& value)
{
    if (!position.current) {
        return;
    }

    handle = position.current->handle;
    QueuedReference* previous = value;
    QueuedReference* incoming = position.current->value;
    if (previous == incoming) {
        return;
    }

    if (incoming) {
        _InterlockedIncrement(&incoming->referenceCount);
    }
    value = incoming;
    if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
        previous->Release(1);
    }
}
}   // namespace f4m_1400eeac0

// @f4 0x1400eeb00
namespace f4m_1400eeb00 {
struct HashTable;

void FUN_141b107a0(uint32_t& hash, uint32_t keyValue, uint32_t seed);
bool FUN_1400e75e0(HashTable* table, void* entries, uint32_t hash, const uint32_t* key, void* value);

struct HashTable
{
    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

bool FUN_1400eeb00(TableOwner* owner, const uint32_t* key, void* value)
{
    HashTable* table = &owner->table;
    uint32_t hash;
    FUN_141b107a0(hash, *key, 0);
    return FUN_1400e75e0(table, table->entries, hash, key, value);
}
}   // namespace f4m_1400eeb00

// @f4 0x1400eeb60
namespace f4m_1400eeb60 {
// One entry of the hash map: key, value, chain link.
struct Entry1400eeb60 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1400eeb60* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1400eeb60 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1400eeb60* sentinel;   // 10 (end of chain)

    Entry1400eeb60* FUN_1400eeb60(Entry1400eeb60* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1400eeb60* ScatterTable1400eeb60::FUN_1400eeb60(Entry1400eeb60* entries, uint32_t hash, const uint32_t& key)
{
    Entry1400eeb60* result = NULL;
    if (entries != NULL)
    {
        Entry1400eeb60* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1400eeb60

// @f4 0x1400eec00
namespace f4m_1400eec00 {
struct Source;
struct Owner;

void FUN_141b107a0(uint32_t& result, uint32_t value, uint32_t seed);
bool FUN_1400e75e0(Owner* owner, void* field, uint32_t hash, Source* source, void* extra);

struct Source
{
    uint32_t unknown000;
};

struct Owner
{
    uint8_t unknown000[0x20];
    void* unknown020;
};

bool FUN_1400eec00(Owner* owner, Source* source, void* extra)
{
    uint32_t hash;
    FUN_141b107a0(hash, source->unknown000, 0);
    return FUN_1400e75e0(owner, owner->unknown020, hash, source, extra);
}
}   // namespace f4m_1400eec00

// @f4 0x1400eed40
namespace f4m_1400eed40 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiPointer<QueuedReference>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values NiPointer<QueuedReference>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* FUN_1400eed40(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntryKernel::FUN_1400eed40(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215NiPointerQueuedReferenceEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1400eed40

// @f4 0x1400eeeb0
namespace f4m_1400eeeb0 {
struct TextStorage;

struct TextHandle
{
    TextStorage* storage;
};

struct TextEntry
{
    uint64_t entryKey;
    TextHandle text;
    uint64_t metadata10;
    uint64_t metadata18;
    uint64_t metadata20;
    uint64_t metadata28;
};

uint32_t FUN_141b42170(const TextHandle* text);

TextEntry* FUN_1400eeeb0(TextEntry* entries, int32_t index, bool alternate)
{
    const ptrdiff_t entryIndex = index;
    TextEntry* entry = entries + (alternate ? entryIndex + 6 : entryIndex + 4);
    return !FUN_141b42170(&entry->text) ? entries + 4 : entry;
}
}   // namespace f4m_1400eeeb0
