// src/f4staging/f4blk_140c40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <stddef.h>
#include <atomic>

// @f4 0x140c40040
namespace f4m_140c40040 {
extern void* DAT_145a69b70;
extern void* DAT_145a69b78;
extern void* DAT_145a69b80;
extern void* DAT_145a69b88;
extern void* DAT_145a69b90;
extern void* DAT_145a69b98;
extern void* DAT_145a69ba0;
void* FUN_14006b1f0();

void FUN_140c40040()
{
    void* ptr1 = FUN_14006b1f0();
    DAT_145a69b70 = *(void**)((uint8_t*)ptr1 + 0x248);
    void* ptr2 = FUN_14006b1f0();
    DAT_145a69b78 = *(void**)((uint8_t*)ptr2 + 0x170);
    void* ptr3 = FUN_14006b1f0();
    DAT_145a69b80 = *(void**)((uint8_t*)ptr3 + 0xc0);
    void* ptr4 = FUN_14006b1f0();
    DAT_145a69b88 = *(void**)((uint8_t*)ptr4 + 0x88);
    void* ptr5 = FUN_14006b1f0();
    DAT_145a69b90 = *(void**)((uint8_t*)ptr5 + 0x100);
    void* ptr6 = FUN_14006b1f0();
    DAT_145a69b98 = *(void**)((uint8_t*)ptr6 + 0x18);
    void* ptr7 = FUN_14006b1f0();
    DAT_145a69ba0 = *(void**)((uint8_t*)ptr7 + 0x140);
}
}   // namespace f4m_140c40040

// @f4 0x140c400f0
namespace f4m_140c400f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_140c400f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140c400f0

// @f4 0x140c40170
namespace f4m_140c40170 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c40170(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c40170

// @f4 0x140c40200
namespace f4m_140c40200 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c40200(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c40200

// @f4 0x140c40220
namespace f4m_140c40220 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c40220(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c40220

// @f4 0x140c40270
namespace f4m_140c40270 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c40270 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c40270 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c40270* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c40270* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c40270(void* context, Entry140c40270** item)
{
    EntryManager140c40270* manager = DAT_1438ccfd0;
    Entry140c40270* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c40270

// @f4 0x140c402c0
namespace f4m_140c402c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c402c0(ManagedObject* const& object)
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
}   // namespace f4m_140c402c0

// @f4 0x140c40320
namespace f4m_140c40320 {
extern void* DAT_142d2c508[];
void FUN_140d3e560(void* apThis);

void** FUN_140c40320(void** apThis)
{
	*apThis = DAT_142d2c508;
	FUN_140d3e560(apThis);
	return apThis;
}
}   // namespace f4m_140c40320

// @f4 0x140c40350
namespace f4m_140c40350 {
extern void* DAT_142d2c508[];
extern void* DAT_142c4df38[];
void FUN_140d3e590(void* apThis);

void FUN_140c40350(void** apThis)
{
	*apThis = DAT_142d2c508;
	FUN_140d3e590(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_140c40350

// @f4 0x140c40390
namespace f4m_140c40390 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d2c508[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_140d3e590(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_140c40390 {
    void* vptr;

    FUN_140c40390(int flag);
};

FUN_140c40390::FUN_140c40390(int flag)
{
    vptr = DAT_142d2c508;
    FUN_140d3e590(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_140c40390

// @f4 0x140c40400
namespace f4m_140c40400 {
extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern char DAT_142d2a038[];
    extern char DAT_142d2a1a0[];
    void FUN_141b0f450(char*, unsigned int*);
}

struct PipboyValueChangedEvent;

template <class T>
class BSTEventSource {
public:
    ~BSTEventSource() throw();
};

// src: PC_PDB_2019 0x140c40400
extern "C" void* FUN_140c40400(void* p, unsigned int flags)
{
    char* self = (char*)p;
    unsigned int f = flags;
    *(void**)(self + 0x98) = DAT_142d2a1a0;
    *(void**)self = DAT_142d2a038;
    DeleteCriticalSection((CRITICAL_SECTION*)(self + 0x60));
    ((BSTEventSource<PipboyValueChangedEvent>*)(self + 8))->~BSTEventSource();
    if (f & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
    return p;
}
}   // namespace f4m_140c40400

// @f4 0x140c40480
namespace f4m_140c40480 {
void FUN_140c40040(void* object, const uint32_t& value);

int FUN_140c40480(void* object, const uint32_t& value)
{
    if (value == 2)
        FUN_140c40040(object, value);
    return 0;
}
}   // namespace f4m_140c40480

// @f4 0x140c40510
namespace f4m_140c40510 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c40510(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c40510

// @f4 0x140c40560
namespace f4m_140c40560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c40560(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c40560

// @f4 0x140c405b0
namespace f4m_140c405b0 {
// addr: 0x140c405b0
// src: reasoned name PipboyStatsData constructor (PC_PDB_2019 0x140c405b0, class layout from the same build)

class PipboyArray;
class PipboyThrottleManager;
class PipboyValue;

extern char DAT_142d2c658[];   // PipboyStatsData vtable, PipboyDataGroup part
extern char DAT_142d2c680[];   // BSTEventSink<ActorValueEvents::ActorValueChangedEvent> part
extern char DAT_142d2c698[];   // BSTEventSink<BGSInventoryListEvent::Event> part
extern char DAT_142d2c6b0[];   // BSTEventSink<PlayerActiveEffectChanged::Event> part
extern char DAT_142d2c6c8[];   // BSTEventSink<ConditionBoyEvent> part
extern char DAT_142d2c6e0[];   // BSTEventSink<ActorItemEquipped::Event> part
extern char DAT_142d2c6f8[];   // BSTEventSink<BGSInventoryItemEvent::Event> part
extern char DAT_1437860a8[];
extern char DAT_1437860ac[];

struct PipboyStatsData_140c405b0;

// PipboyDataGroup constructor
PipboyStatsData_140c405b0* FUN_140c05010(PipboyStatsData_140c405b0* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct ScatterTable_140c405b0
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;      // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct PipboyStatsData_140c405b0
{
    void* vtbl00;                                  // 00
    uint8_t pad08[0x90];
    void* vtbl98;                                  // 98
    void* vtblA0;                                  // A0
    void* vtblA8;                                  // A8
    void* vtblB0;                                  // B0
    void* vtblB8;                                  // B8
    void* vtblC0;                                  // C0
    PipboyValue* rPlayerStatsObject;               // C8
    PipboyArray* pActiveEffectsArray;              // D0
    ScatterTable_140c405b0 ActiveEffectsMap;        // D8
    ScatterTable_140c405b0 ActiveEffectEntriesMap;  // 108
};

PipboyStatsData_140c405b0* FUN_140c405b0(PipboyStatsData_140c405b0* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arStatsObject)
{
    FUN_140c05010(apThis, arThrottleManager, arStatsObject);
    apThis->vtbl00 = DAT_142d2c658;
    apThis->vtbl98 = DAT_142d2c680;
    apThis->vtblA0 = DAT_142d2c698;
    apThis->vtblA8 = DAT_142d2c6b0;
    apThis->vtblB0 = DAT_142d2c6c8;
    apThis->vtblB8 = DAT_142d2c6e0;
    apThis->vtblC0 = DAT_142d2c6f8;
    apThis->rPlayerStatsObject = &arStatsObject;
    apThis->pActiveEffectsArray = 0;
    ScatterTable_140c405b0* pA = &apThis->ActiveEffectsMap;
    pA->unk0C = 0;
    pA->unk10 = 0;
    pA->unk14 = 0;
    pA->unk18 = DAT_1437860a8;
    pA->unk28 = 0;
    ScatterTable_140c405b0* pB = &apThis->ActiveEffectEntriesMap;
    pB->unk0C = 0;
    pB->unk10 = 0;
    pB->unk14 = 0;
    pB->unk18 = DAT_1437860ac;
    pB->unk28 = 0;
    return apThis;
}
}   // namespace f4m_140c405b0

// @f4 0x140c40a40
namespace f4m_140c40a40 {
struct Object2;
struct Object4;

struct PipboyStatsData
{
    uint8_t pad0[0xc8];
    void* mc8;
    Object2* pActiveEffectsArray;
    uint8_t padd8[0xc];
    int me4;
    int me8;
    int mec;
    uint8_t padf0[0x10];
    Object2* m100;
    uint8_t pad108[0xc];
    int m114;
    int m118;
    int m11c;
    uint8_t pad120[0x10];
    Object2* m130;
};

struct Object2
{
    Object4* m0;
    void* m8;
    void* m10;
};

struct Object4
{
    virtual void* vf0(int);
    int m8;
};

extern "C" void FUN_140c09f90(void*, void*);
extern "C" void FUN_140c09fe0(void*, void*);
extern "C" void FUN_140c31460(void*);

void FUN_140c40a40(PipboyStatsData* a)
{
    Object2* entry;
    int count;
    a->pActiveEffectsArray = nullptr;
    entry = (&a->m100)[0];
    if (entry != nullptr)
    {
        count = a->me4;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    FUN_140c09f90(entry, &entry->m8);
                    entry->m10 = nullptr;
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->me4 = 0;
    }
    a->me8 = a->me4;
    (&a->mec)[0] = a->me4;
    entry = a->m130;
    if (entry != nullptr)
    {
        count = a->m114;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    FUN_140c09fe0(entry, &entry->m8);
                    Object4* sp = entry->m0;
                    entry->m10 = nullptr;
                    if (sp != nullptr)
                    {
                        if (_InterlockedDecrement((long*)&sp->m8) == 0)
                        {
                            sp->vf0(1);
                        }
                    }
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->m114 = 0;
    }
    a->m118 = a->m114;
    (&a->m11c)[0] = a->m114;
    return FUN_140c31460(a->mc8);
}
}   // namespace f4m_140c40a40

// @f4 0x140c40b40
namespace f4m_140c40b40 {
class PlayerCharacter;

// src: reasoned (the data object seen as one of its event-sink bases: null stays null)
inline void* PipboyStatsSink(void* data, size_t offset) throw()
{
    return data ? static_cast<char*>(data) + offset : 0;
}

extern uint8_t* DAT_145a64378;            // an event source (its dispatcher at +0x10)
extern PlayerCharacter* DAT_145aa4388;    // the player character (modding community: PlayerCharacter singleton)
void FUN_140b378e0(void* dispatcher, void* sink);           // removes the sink
void FUN_140c1cd80(void* dispatcher, void* sink);           // removes the sink from the player's +0x60 dispatcher
void FUN_1403fb3f0(PlayerCharacter* player, void* sink);    // removes the sink from the player
void FUN_140e96ef0(void* sink);                             // removes the sink from its global source
void FUN_140d6da00(void* sink);                             // removes the sink from its global source
void FUN_1401a8a30(void* sink);                             // removes the sink from its global source

// src: RTTI (slot 3 of PipboyStatsData's vtable); the function's name is not known. Unregisters the data's event
// sinks (its bases at +0x98 to +0xC0) from their sources.
void FUN_140c40b40(void* data)
{
    void* sinkB0 = PipboyStatsSink(data, 0xb0);
    if (DAT_145a64378) {
        FUN_140b378e0(DAT_145a64378 + 0x10, sinkB0);
    }
    if (DAT_145aa4388) {
        FUN_140c1cd80(reinterpret_cast<char*>(DAT_145aa4388) + 0x60, PipboyStatsSink(data, 0x98));
        FUN_1403fb3f0(DAT_145aa4388, PipboyStatsSink(data, 0xa0));
    }
    FUN_140e96ef0(PipboyStatsSink(data, 0xa8));
    FUN_140d6da00(PipboyStatsSink(data, 0xb8));
    FUN_1401a8a30(PipboyStatsSink(data, 0xc0));
}
}   // namespace f4m_140c40b40

// @f4 0x140c40c00
namespace f4m_140c40c00 {
void FUN_140c05110(char*);
void FUN_140c05130(char*);
void FUN_140c41300(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c40c00(char* arg0, char* arg1)
{
    FUN_140c05110((arg0 - 0x98));
    char* value2 = *reinterpret_cast<char**>(arg1);
    FUN_140c41300((arg0 - 0x98), value2);
    FUN_140c05130((arg0 - 0x98));
    return 0;
}
}   // namespace f4m_140c40c00

// @f4 0x140c40c50
namespace f4m_140c40c50 {
struct FormRef_140c40c50 {
    uint8_t unk00[0x14];
    uint32_t formId;      // 0x14
};

struct Event_140c40c50 {
    uint16_t kind;        // 0x00
    uint16_t unk02;
    uint32_t signature;   // 0x04
    FormRef_140c40c50* form;   // 0x08
};

struct StatValue_140c40c50 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    uint8_t fields08[0x10];
    uint32_t current;     // 0x18
};

struct Sink_140c40c50 {
    uint8_t unk00[0x28];
    void* values;         // 0x28
};

struct StatsData_140c40c50;
void FUN_140c05110(StatsData_140c40c50* data);
void FUN_140c05130(StatsData_140c40c50* data);

struct StatsData_140c40c50 {
    uint8_t unk00[0xa0];
    Sink_140c40c50 sink;  // 0xa0

    void Lock() { FUN_140c05110(this); }
    void Unlock() { FUN_140c05130(this); }
};

struct Player_140c451e0;

extern uint32_t DAT_145aa4390;
extern FormRef_140c40c50* DAT_1459dcbb0;
extern FormRef_140c40c50* DAT_1459dcc20;
extern Player_140c451e0* DAT_145aa4388;
extern uint8_t DAT_145a69c30;
extern uint8_t DAT_145a69c38;

StatValue_140c40c50* FUN_140c170c0(void* values, void* key);
uint32_t FUN_1403fb480(Player_140c451e0* player, FormRef_140c40c50* form);

// Stores a new amount in the stat for KEY and notifies it when it changed.
static inline void SetStat_140c40c50(Sink_140c40c50* sink, void* key, uint32_t amount)
{
    StatValue_140c40c50* value = FUN_140c170c0(sink->values, key);
    if (value->current != amount) {
        value->current = amount;
        value->unk28();
    }
}

int FUN_140c40c50(Sink_140c40c50* sink, Event_140c40c50* event)
{
    if (event->signature == DAT_145aa4390 && event->kind != 4 && event->form) {
        StatsData_140c40c50* data = (StatsData_140c40c50*)((uint8_t*)sink - offsetof(StatsData_140c40c50, sink));
        data->Lock();
        uint32_t formId = event->form->formId;
        if (formId == DAT_1459dcbb0->formId)
            SetStat_140c40c50(sink, &DAT_145a69c30, FUN_1403fb480(DAT_145aa4388, DAT_1459dcbb0));
        else if (formId == DAT_1459dcc20->formId)
            SetStat_140c40c50(sink, &DAT_145a69c38, FUN_1403fb480(DAT_145aa4388, DAT_1459dcc20));
        data->Unlock();
    }
    return 0;
}
}   // namespace f4m_140c40c50

// @f4 0x140c40d20
namespace f4m_140c40d20 {
// addr: 0x140c40d20
// src: reasoned from PC_PDB_2019 0x140c40d20

struct EffectSetting140c40d20 {
    char pad[0x70];
    uint32_t flags;
};

struct ActiveEffect140c40d20 {
    char pad[0x48];
    uint64_t effectId;
};

struct EffectPtr140c40d20 {
    ActiveEffect140c40d20* ptr;
};

struct EffectEvent140c40d20 {
    EffectPtr140c40d20 spEffect;
    int eStatus;
};

struct HashEntry140c40d20 {
    uint64_t key;
    void* value;
    HashEntry140c40d20* next;
};

struct Sink140c40d20 {
    char pad0[0x3c];
    uint32_t mapCapacity;
    char pad1[0x48 - 0x40];
    void* mapSentinel;
    char pad2[0x58 - 0x50];
    HashEntry140c40d20* mapBuckets;
};

extern "C" int FUN_140c421c0(EffectPtr140c40d20 const& effect);
extern "C" EffectSetting140c40d20* FUN_140c4eb80(ActiveEffect140c40d20 const* effect);
extern "C" void FUN_140c05110(void* obj);
extern "C" void FUN_140c05130(void* obj);
extern "C" void FUN_141b10830(uint32_t& crc, uint64_t key, uint32_t flags);
extern "C" void FUN_140c41520(void* obj, EffectPtr140c40d20 const& effect);
extern "C" void FUN_140c41ff0(void* obj, EffectPtr140c40d20 const& effect);
extern "C" void FUN_140c41d00(void* obj, EffectPtr140c40d20 const& effect);

int FUN_140c40d20(Sink140c40d20* sink, EffectEvent140c40d20 const& arEvent, void*)
{
    int icon = FUN_140c421c0(arEvent.spEffect);

    if (arEvent.spEffect.ptr) {
        EffectSetting140c40d20* setting = FUN_140c4eb80(arEvent.spEffect.ptr);
        uint8_t shifted = static_cast<uint8_t>(setting->flags >> 15);
        if (!(shifted & 1) && icon != 0x3b) {
            char* obj = reinterpret_cast<char*>(sink) - 0xa8;
            FUN_140c05110(obj);

            switch (arEvent.eStatus) {
            case 0:
                FUN_140c41520(obj, arEvent.spEffect);
                break;
            case 1:
                FUN_140c41d00(obj, arEvent.spEffect);
                break;
            case 2: {
                uint64_t key = arEvent.spEffect.ptr->effectId;
                uint32_t crc;
                FUN_141b10830(crc, key, 0);

                HashEntry140c40d20* buckets = sink->mapBuckets;
                HashEntry140c40d20* found = 0;
                if (buckets) {
                    uint32_t index = crc & (sink->mapCapacity - 1);
                    HashEntry140c40d20* bucket = &buckets[index];
                    if (bucket && bucket->next) {
                        for (;;) {
                            if (bucket->key == key) {
                                found = bucket;
                                break;
                            }
                            bucket = bucket->next;
                            if (!bucket)
                                break;
                            if (bucket != sink->mapSentinel)
                                continue;
                            break;
                        }
                    }
                }
                if (!found)
                    FUN_140c41520(obj, arEvent.spEffect);
                else
                    FUN_140c41ff0(obj, arEvent.spEffect);
                break;
            }
            }

            FUN_140c05130(obj);
        }
    }
    return 0;
}
}   // namespace f4m_140c40d20

// @f4 0x140c40e30
namespace f4m_140c40e30 {
void FUN_141b10830(uint32_t* crc, const void* value, uint32_t seed);

// A map key: the address of a pooled string.
struct Unknown140c40e30Key {
    const char* data;
};

extern Unknown140c40e30Key DAT_145a69c20;
extern Unknown140c40e30Key DAT_145a69c28;

// A value the map holds; the class is not identified yet.
class Unknown140c40e30Value {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();

    void SetState(uint32_t value)
    {
        if (state != value) {
            state = value;
            Unk28();
        }
    }

    uint64_t unk08;
    uint64_t unk10;
    uint32_t state;
};

// A key and its value.
struct Unknown140c40e30Pair {
    const char* key;
    Unknown140c40e30Value* value;
};

// Points at a pair of the map, or nowhere.
struct Unknown140c40e30Iterator {
    explicit Unknown140c40e30Iterator(Unknown140c40e30Pair* pair) : pair(pair) {}

    Unknown140c40e30Pair* pair;
};

// One slot of the map.
struct Unknown140c40e30Entry {
    Unknown140c40e30Pair pair;
    Unknown140c40e30Entry* next;
};

// A hash map from pooled strings to values.  src: modding community (BSTScatterTable layout)
struct Unknown140c40e30Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown140c40e30Entry* sentinel;
    void* unk20;
    Unknown140c40e30Entry* entries;

    Unknown140c40e30Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool Find(const Unknown140c40e30Key& key, Unknown140c40e30Value*& value)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key.data, 0);
        Unknown140c40e30Pair* found = nullptr;
        if (entries) {
            Unknown140c40e30Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->pair.key == key.data) {
                        found = &entry->pair;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown140c40e30Iterator it(found);
        bool result = it.pair != nullptr;
        if (result) {
            value = it.pair->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
struct Unknown140c40e30Holder {
    void* unk00;
    void* unk08;
    void* unk10;
    Unknown140c40e30Map values;
};

// The event: two optional values sharing one flag; the type is not identified yet.
struct Unknown140c40e30Event {
    uint32_t first;
    uint32_t second;
    bool valid;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const T& event, void* source);
};

// The primary part of the receiver; the class is not identified yet.
class Unknown140c40e30Base {
public:
    virtual ~Unknown140c40e30Base();

    void FUN_140c05110();
    void FUN_140c05130();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
};

// The receiver; the class is not identified yet.
class Unknown140c40e30 : public Unknown140c40e30Base, public BSTEventSink<Unknown140c40e30Event> {
public:
    virtual int ProcessEvent(const Unknown140c40e30Event& event, void* source);

    uint64_t unkb8;
    uint64_t unkc0;
    Unknown140c40e30Holder* holder;
};

// Copies the two values of the event into the two named entries, notifying each one that changes.
int Unknown140c40e30::ProcessEvent(const Unknown140c40e30Event& event, void* source)
{
    FUN_140c05110();
    uint32_t first = event.valid ? event.first : 0;
    Unknown140c40e30Value* firstValue = nullptr;
    holder->values.Find(DAT_145a69c20, firstValue);
    firstValue->SetState(first);
    uint32_t second = event.valid ? event.second : 0;
    Unknown140c40e30Value* secondValue = nullptr;
    holder->values.Find(DAT_145a69c28, secondValue);
    secondValue->SetState(second);
    FUN_140c05130();
    return 0;
}
}   // namespace f4m_140c40e30

// @f4 0x140c40fa0
namespace f4m_140c40fa0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};

extern unsigned char DAT_1459dcbb0[];
extern unsigned char DAT_1459dcc20[];
extern unsigned char DAT_145a69c30[];
extern unsigned char DAT_145a69c38[];
extern unsigned char DAT_145aa4388[];
__int64 FUN_1403fb480(__int64, __int64);
void FUN_140c05110(__int64);
void FUN_140c05130(__int64);
__int64 FUN_140c170c0(__int64, __int64);

int FUN_140c40fa0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1012;
    __int64 v1015;
    __int64 v1029;
    __int64 v1030;
    __int64 v1035;
    __int64 v1044;
    __int64 v1045;
    __int64 v1058;
    unsigned int v1059;
    __int64 v1064;
    __int64 v1073;
    __int64 v1074;
    __int64 v1088;
    unsigned int v1104;
    unsigned int v1106;
    v1004 = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
    v1005 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 8) == v1004) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)((__int64)(*(__int64*)DAT_1459dcbb0));
            if (v1007 != (__int64)0) {
                v1008 = (unsigned int)(*(int*)((char*)(v1007) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)(v1008)) {
                    v1009 = (unsigned char)((unsigned char)1);
                    v1010 = (unsigned int)((unsigned int)0);
                    goto L140c40fee;
                }
            }
            v1010 = (__int64)((__int64)(*(__int64*)DAT_1459dcc20));
            v1009 = (unsigned char)((unsigned char)0);
            L140c40fee:;
            std::atomic_signal_fence(std::memory_order_seq_cst); if (v1010 != (__int64)0) {
                v1010 = (unsigned int)(*(int*)((char*)(v1010) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)((unsigned int)(v1010))) {
                    v1011 = (unsigned char)((unsigned char)1);
                    goto L140c41001;
                }
            }
            v1011 = (unsigned char)((unsigned char)0);
            L140c41001:;
            if (v1009 == (unsigned char)0) {
                if (v1011 == (unsigned char)0) {
                    v1012 = (unsigned int)((unsigned int)0);
                    return (int)((int)(v1012));
                }
            }
            v1015 = (__int64)((__int64)(a0) + (__int64)(-184));
            FUN_140c05110((__int64)(v1015));
            v1029 = (__int64)((__int64)(*(__int64*)DAT_145aa4388));
            if (v1009 != (unsigned char)0) {
                v1030 = (__int64)((__int64)(*(__int64*)DAT_1459dcbb0));
                v1035 = (__int64)FUN_1403fb480((__int64)(v1029), (__int64)(v1030));
                v1044 = (__int64)((__int64)DAT_145a69c30);
            } else {
                v1045 = (__int64)((__int64)(*(__int64*)DAT_1459dcc20));
                v1035 = (__int64)FUN_1403fb480((__int64)(v1029), (__int64)(v1045));
                v1044 = (__int64)((__int64)DAT_145a69c38);
            }
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 16));
            v1059 = (unsigned int)((unsigned int)(v1035) + (unsigned int)(-1));
            v1064 = (__int64)FUN_140c170c0((__int64)(v1058), (__int64)(v1044));
            if ((int)*(int*)((char*)(v1064) + 24) != (int)(v1059)) {
                v1073 = (__int64)(*(__int64*)((char*)(v1064)));
                v1074 = (__int64)(v1064);
                *(int*)((char*)(v1064) + 24) = (int)(v1059);
                ((vc0*)(v1074))->s5();
            }
            v1088 = (__int64)(v1005 + (__int64)(-184));
            FUN_140c05130((__int64)(v1088));
            v1104 = (unsigned int)((unsigned int)0);
            return (int)((int)(v1104));
        }
    }
    v1106 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1106));
}
}   // namespace f4m_140c40fa0
