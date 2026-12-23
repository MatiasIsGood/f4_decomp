// src/f4staging/f4blk_140840000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140848120
namespace f4m_140848120 {
extern float DAT_145ac7a08;  // the current game time, in seconds

// src: reasoned name. A timed object with its end time at +0x3c.
struct TimedCheck {
    char unk00[0x3c];
    float endTime;  // 3C
};

bool FUN_140848160(TimedCheck* check);  // the check

// src: reasoned name. Whether the time is up and the check passes.
bool FUN_140848120(TimedCheck* check)
{
    return !(check->endTime - DAT_145ac7a08 > 0.0f) && FUN_140848160(check);
}
}   // namespace f4m_140848120

// @f4 0x140848160
namespace f4m_140848160 {
// src: PC_PDB_2019 0x140848160
// CombatBehaviorContextChargingMovement::QCanSideswipe: the thread's current combat attacker may sideswipe when its
// combat style allows it and it is not mobility-crippled.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20

    // src: PC_PDB_2019 (Actor::GetMobilityCrippled)
    unsigned char GetMobilityCrippled() const throw();
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle DAT_1438cce04;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool FUN_140023870(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            FUN_140023870(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat style settings the controller uses.
struct CombatStyleData
{
    char unk00[0x22];
    bool bAllowSideswipe;   // 22
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x48];
    CombatStyleData* pStyleData;  // 048
    char unk050[0x68 - 0x50];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorTreeData
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorTreeData* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;   // the thread's current behavior-tree run

class CombatBehaviorContextChargingMovement
{
public:
    bool QCanSideswipe() const throw();
};

bool CombatBehaviorContextChargingMovement::QCanSideswipe() const throw()
{
    bool bCanSideswipe = false;
    ActorReferenceLock spattacker(DAT_146a8c8f0->pTreeData->pCombatController->GetAttacker());
    if (spattacker.pActor)
        bCanSideswipe = DAT_146a8c8f0->pTreeData->pCombatController->pStyleData->bAllowSideswipe && !spattacker.pActor->GetMobilityCrippled();
    return bCanSideswipe;
}
}   // namespace f4m_140848160

// @f4 0x140848260
namespace f4m_140848260 {
struct Record_140848260
{
    unsigned char unknown[0x50];
    unsigned value;
};

void FUN_140848260(Record_140848260* self)
{
    self->value = 0;
}
}   // namespace f4m_140848260

// @f4 0x1408482d0
namespace f4m_1408482d0 {
struct Source
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct Object
{
    uint8_t unknown000[0x20];
    uint32_t unknown020;
};

extern uint32_t DAT_1438cce04;

void FUN_1400229c0(uint32_t* result);

void FUN_1408482d0(Object* object, const Source* source)
{
    uint32_t field;
    if (source && (source->unknown028 & 0x3ff) == 0)
        field = DAT_1438cce04;
    else
        FUN_1400229c0(&field);
    object->unknown020 = field;
}
}   // namespace f4m_1408482d0

// @f4 0x140848320
namespace f4m_140848320 {
struct HandleCount {
    virtual void Unk00();
    virtual void DeleteThis();
    uint32_t count;
};

struct Reference {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Slot3D();
    virtual void Slot3E();
    virtual void Slot3F();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot4A();
    virtual void Slot4B();
    virtual void Slot4C();
    virtual void Slot4D();
    virtual void Slot4E();
    virtual void Slot4F();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot5A();
    virtual void Slot5B();
    virtual void Slot5C();
    virtual void Slot5D();
    virtual void Slot5E();
    virtual void Slot5F();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot6A();
    virtual void Slot6B();
    virtual void Slot6C();
    virtual void Slot6D();
    virtual void Slot6E();
    virtual void Slot6F();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot7A();
    virtual void Slot7B();
    virtual void Slot7C();
    virtual void Slot7D();
    virtual void Slot7E();
    virtual void Slot7F();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot8A();
    virtual void Slot8B();
    virtual void Slot8C();
    virtual void Slot8D();
    virtual void Slot8E();
    virtual void Slot8F();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot9A();
    virtual void Slot9B();
    virtual void Slot9C();
    virtual void Slot9D();
    virtual void Slot9E();
    virtual void Slot9F();
    virtual void SlotA0();
    virtual void SlotA1();
    virtual void SlotA2();
    virtual void SlotA3();
    virtual void SlotA4();
    virtual void SlotA5();
    virtual void SlotA6();
    virtual void SlotA7();
    virtual void SlotA8();
    virtual void SlotA9();
    virtual void SlotAA();
    virtual void SlotAB();
    virtual void SlotAC();
    virtual void SlotAD();
    virtual void SlotAE();
    virtual void SlotAF();
    virtual void SlotB0();
    virtual void SlotB1();
    virtual void SlotB2();
    virtual void SlotB3();
    virtual void SlotB4();
    virtual void SlotB5();
    virtual void SlotB6();
    virtual void SlotB7();
    virtual void SlotB8();
    virtual void SlotB9();
    virtual void SlotBA();
    virtual void SlotBB();
    virtual void SlotBC();
    virtual void SlotBD();
    virtual void SlotBE();
    virtual void SlotBF();
    virtual bool Check(int mode);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    HandleCount handleCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t handle;
};

struct ReferenceSlot {
    Reference* ref;
    void* unk08;
};

void FUN_140023740(const uint32_t* handle, ReferenceSlot* out);

bool FUN_140848320(Owner* self)
{
    uint32_t handle = self->handle;
    ReferenceSlot slot;
    slot.ref = 0;
    FUN_140023740(&handle, &slot);
    Reference* held = slot.ref;
    bool result;
    if (held && !held->Check(0))
        result = true;
    else
        result = false;
    if (held) {
        HandleCount* h = &held->handleCount;
        if (((_InterlockedExchangeAdd((long*)&h->count, -1) - 1) & 0x3ff) == 0)
            h->DeleteThis();
    }
    return result;
}
}   // namespace f4m_140848320

// @f4 0x140848570
namespace f4m_140848570 {
// src: PC_PDB_2019 0x140848570 (declaration types; members are read and written at byte offsets)

bool FUN_140009f10(uint8_t*, uint8_t*);
bool FUN_14001de60(uint8_t*, uint8_t*);
uint8_t* FUN_14108b190(uint8_t*);
void FUN_1408462b0(uint8_t*, uint8_t*);
void FUN_140d06e20(uint8_t*, uint8_t*, uint32_t, uint32_t);
void FUN_140e8f200(uint8_t*, uint8_t*);
void FUN_1410f7b50(uint8_t*, uint8_t*);

void FUN_140848570(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* r0;
    uint64_t t1;
    int32_t r2;
    uint8_t* r3;
    uint64_t t4;
    int32_t r5;
    uint64_t t6;
    uint64_t r7;
    FUN_1410f7b50(self, a1);
    r0 = FUN_14108b190(a1);
    t1 = *(uint64_t*)(self + 0x18);
    if ((t1 != (uint64_t)r0)) {
        if (((uint64_t)r0 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r0 + 0x8));
            v0 = r0;
        } else {
            v0 = 0;
        }
        *(uint64_t*)(self + 0x18) = (uint64_t)v0;
        if ((t1 != (uint64_t)0)) {
            r2 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t1 + 0x8));
            if ((r2 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t1) + 0x8))();
            }
        }
    }
    r3 = FUN_14108b190(a1);
    t4 = *(uint64_t*)(self + 0x28);
    if ((t4 != (uint64_t)r3)) {
        if (((uint64_t)r3 != (uint64_t)0)) {
            _InterlockedIncrement((long*)(r3 + 0x8));
            v1 = r3;
        } else {
            v1 = 0;
        }
        *(uint64_t*)(self + 0x28) = (uint64_t)v1;
        if ((t4 != (uint64_t)0)) {
            r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
            if ((r5 == 0)) {
                ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))();
            }
        }
    }
    FUN_140e8f200((self + 0x30), a1);
    FUN_140e8f200((self + 0x34), a1);
    FUN_140e8f200((self + 0x38), a1);
    FUN_140e8f200((self + 0x3c), a1);
    FUN_140e8f200((self + 0x40), a1);
    t6 = *(uint64_t*)(a1);
    r7 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x8))(a1);
    if (((uint8_t)r7 >= (uint8_t)0x6)) {
        FUN_140e8f200((self + 0x44), a1);
    }
    FUN_140009f10(a1, (self + 0x48));
    FUN_140d06e20(a1, (self + 0x50), 4, 4);
    FUN_140d06e20(a1, (self + 0x4c), 4, 4);
    FUN_140d06e20(a1, (self + 0x54), 1, 1);
    FUN_14001de60(a1, (self + 0x20));
    FUN_1408462b0((self + 0x58), a1);
}
}   // namespace f4m_140848570

// @f4 0x1408486c0
namespace f4m_1408486c0 {
// src: reasoned name. An object with a value tracker at +0x58 and a pending flag at +0x54.
struct TrackedValueOwner {
    char unk00[0x54];
    bool pending;     // 54
    char unk55[3];
    char tracker[8];  // 58
};

extern float DAT_14371ffd0;  // the rate the tracker uses

void FUN_140845fc0(void* tracker, const uint32_t* value, float rate);  // feeds the tracker

// src: reasoned name. Feeds a copy of the value to the tracker at the usual rate and clears the pending flag.
void FUN_1408486c0(TrackedValueOwner* owner, const uint32_t* value)
{
    uint32_t copy = *value;
    FUN_140845fc0(owner->tracker, &copy, DAT_14371ffd0);
    owner->pending = false;
}
}   // namespace f4m_1408486c0

// @f4 0x140848700
namespace f4m_140848700 {
// src: reasoned name. A set at +0x58 of its owner keyed by 32-bit ids.
class IdSet {
public:
    void FUN_140846050(uint32_t* id);  // works on the id through its address
};

// src: reasoned name. An owner with its id set at +0x58.
class IdSetOwner {
public:
    void FUN_140848700(const uint32_t& id);

    char unk00[0x58];
    IdSet ids;  // 58
};

// Passes a copy of the id to the set.
void IdSetOwner::FUN_140848700(const uint32_t& id)
{
    uint32_t copy = id;
    ids.FUN_140846050(&copy);
}
}   // namespace f4m_140848700
