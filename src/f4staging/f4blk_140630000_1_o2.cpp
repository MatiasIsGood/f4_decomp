// src/f4staging/f4blk_140630000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <atomic>
#include <stdint.h>

// @f4 0x1406311d0
namespace f4m_1406311d0 {
class NiAVObject;
class ActorValueInfo;

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    void DecRefCount() throw() {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0) DeleteThis();
    }
};
struct NiAVObjectBase : NiRefObject { NiAVObjectBase* m_pkParent; };

struct ActorCause {
    uint32_t actorHandle;
    void DecRefCount() throw();
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() throw() {
        uint32_t newRefCount = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0) DeleteThis();
    }
};

struct TESForm {
    virtual ~TESForm();
    char pad0[0x8];
    uint32_t flags;
    char pad1[0x20 - 0x14];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject) throw();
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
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
    virtual void Slot100();
    virtual void SetLastHitCause(ActorCause* apCause) throw();
};
struct TESObjectREFRPtr {
    TESObjectREFR* p;
    TESObjectREFRPtr(TESObjectREFR* r) throw() : p(r) { p->IncRefCount(); }
    ~TESObjectREFRPtr() throw() { p->DecRefCount(); }
};
enum PLAYER_ACTION { PLAYER_ACTION_DESTROY_OBJECT = 9 };
class PlayerCharacter {
public: void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apRefr) throw(); };
class TaskQueueInterface {
public: void QueueUpdateDestructibleObject(TESObjectREFR* __restrict apRefr, float afDamage, const ActorValueInfo* apAV, bool abForce) throw(); };

extern TaskQueueInterface* DAT_145ac64f0;
extern uint32_t DAT_145aa4390;
extern PlayerCharacter* DAT_145aa4388;

struct ObjectDamageImpactData {
    NiAVObjectBase* spObject;
    float fDamage;
    ActorCause* pCause;
};

struct DamageArray {
    ObjectDamageImpactData* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct FOCollisionListener {
    void DealObjectDamage() throw();
    char pad[0x10];
    DamageArray DamageImpactA;
};

// src: PC_PDB_2019 0x1406311d0
void FOCollisionListener::DealObjectDamage() throw()
{
    ObjectDamageImpactData* first;
    if (!DamageImpactA.size) first = 0; else first = DamageImpactA.data;
    ObjectDamageImpactData* last;
    if (!DamageImpactA.size) last = 0; else last = DamageImpactA.data + DamageImpactA.size;
    for (ObjectDamageImpactData* it = first; it != last; ++it) {
        if (it->spObject && !(0.0f >= it->fDamage) && it->spObject->m_pkParent) {
            TESObjectREFR* found = TESObjectREFR::FindReferenceFor3D((NiAVObject*)it->spObject->m_pkParent);
            if (found) {
                TESObjectREFRPtr refr(found);
                refr.p->SetLastHitCause(it->pCause);
                DAT_145ac64f0->QueueUpdateDestructibleObject(refr.p, it->fDamage, 0, false);
                if (((uint8_t)(refr.p->flags >> 23) & 1)) {
                    if (it->pCause && it->pCause->actorHandle == DAT_145aa4390)
                        DAT_145aa4388->AddPlayerAction(PLAYER_ACTION_DESTROY_OBJECT, refr.p);
                }
            }
        }
    }
    if (DamageImpactA.data) {
        uint32_t count = DamageImpactA.size;
        if (count) {
            ObjectDamageImpactData* p = DamageImpactA.data;
            uint64_t n = count;
            do {
                if (p->pCause) p->pCause->DecRefCount();
                NiAVObjectBase* obj = p->spObject;
                if (obj) obj->DecRefCount();
                ++p;
                --n;
            } while (n);
        }
        DamageImpactA.size = 0;
    }
}
}   // namespace f4m_1406311d0

// @f4 0x140631350
namespace f4m_140631350 {
// addr: 0x140631350
// src: reasoned; PC_PDB_2019 0x140631350 (FOCollisionListener::ClearDamageImpacts)

// Reference-counted base; the second virtual slot frees the object.
class NiRefObject_140631350
{
public:
    virtual ~NiRefObject_140631350();
    virtual void DeleteThis();

    long DecRefCount() throw()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
        return count;
    }

    long m_uiRefCount; // +0x08
};

class bhkRigidBody_140631350 : public NiRefObject_140631350
{
};

// The cause of a hit; its release is out of line.
class ActorCause_140631350;
void FUN_140699cc0(ActorCause_140631350* apThis);

// Releases the hit cause through the out of line routine.
struct ActorCausePtr_140631350
{
    ~ActorCausePtr_140631350() throw()
    {
        if (m_pObject)
            FUN_140699cc0(m_pObject);
    }

    ActorCause_140631350* m_pObject;
};

template <class T>
struct NiPointer_140631350
{
    ~NiPointer_140631350() throw()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// One queued damage impact: the hit body, its damage and the cause.
struct ObjectDamageImpactData_140631350
{
    NiPointer_140631350<bhkRigidBody_140631350> spRigidBody; // +0x00
    float fDamage;                                           // +0x08
    uint32_t unk0C;                                          // +0x0C
    ActorCausePtr_140631350 spActorCause; // +0x10
};

template <class T>
struct ImpactArray_140631350 : BSTArrayHeapAllocator, BSTArrayBase
{
};

typedef ImpactArray_140631350<ObjectDamageImpactData_140631350> DamageImpactArray_140631350;

class FOCollisionListener_140631350
{
public:
    void* m_vtable;                            // +0x00
    uint64_t m_unk08;                          // +0x08
    DamageImpactArray_140631350 DamageImpactA; // +0x10

    void FUN_140631350();
};

void FOCollisionListener_140631350::FUN_140631350()
{
    ObjectDamageImpactData_140631350* items = (ObjectDamageImpactData_140631350*)DamageImpactA.data;
    if (items) {
        uint32_t count = DamageImpactA.size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~ObjectDamageImpactData_140631350();
            ++items;
        }
        DamageImpactA.size = 0;
    }
}
}   // namespace f4m_140631350

// @f4 0x1406313c0
namespace f4m_1406313c0 {
// src: reasoned (the actor queries used here: slots 182 and 199)
class Actor_1406313c0
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void* GetProcess();  // slot 182
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual bool  IsReady();     // slot 199
};

void FUN_140fb92b0(Actor_1406313c0* actor, void* a, void* b, void* c);

// src: reasoned
struct Owner_1406313c0
{
    void FUN_1406313c0(Actor_1406313c0* actor, void* a, void* b, void* c);
};

// Passes the request on for an actor that has a process and is ready.
void Owner_1406313c0::FUN_1406313c0(Actor_1406313c0* actor, void* a, void* b, void* c)
{
    if (actor && actor->GetProcess() && actor->IsReady())
        FUN_140fb92b0(actor, a, b, c);
}
}   // namespace f4m_1406313c0

// @f4 0x140631430
namespace f4m_140631430 {
// src: PC_PDB_2019 0x140631430
// FOCollisionListener::StoreObjectDamage: a collision fast enough to do damage records it for both sides (each
// body/reference as the one hit by the other).

extern float DAT_143727fc8;  // minimum projected speed for collision damage (500)

class bhkNPCollisionObject;
class TESObjectREFR;

class FOCollisionListener
{
protected:
    void StoreObjectDamage(float afProjectedVelocity, bhkNPCollisionObject* apBodyA, bhkNPCollisionObject* apBodyB,
                           TESObjectREFR* apRefA, TESObjectREFR* apRefB);
    void StoreObjectDamageHelper(float afProjectedVelocity, bhkNPCollisionObject* apBodyA,
                                 bhkNPCollisionObject* apBodyB, TESObjectREFR* apRefA, TESObjectREFR* apRefB);
};

void FOCollisionListener::StoreObjectDamage(float afProjectedVelocity, bhkNPCollisionObject* apBodyA,
                                            bhkNPCollisionObject* apBodyB, TESObjectREFR* apRefA,
                                            TESObjectREFR* apRefB)
{
    const float fSpeed = afProjectedVelocity < 0 ? -afProjectedVelocity : afProjectedVelocity;
    if (fSpeed >= DAT_143727fc8)
    {
        StoreObjectDamageHelper(fSpeed, apBodyA, apBodyB, apRefA, apRefB);
        StoreObjectDamageHelper(fSpeed, apBodyB, apBodyA, apRefB, apRefA);
    }
}
}   // namespace f4m_140631430

// @f4 0x140631620
namespace f4m_140631620 {
class DispatchInterface140631620_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t FUN_140699cc0(uint64_t);

void FUN_140631620(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        if (value2 == 0) {
            return;
        }
        const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
        if (atomicValue3 != 0) {
            return;
        }
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
        reinterpret_cast<DispatchInterface140631620_2d*>(value2)->Invoke();
        return;
    }
    FUN_140699cc0(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value3 == 0) {
        return;
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface140631620_2d*>(value3)->Invoke();
    return;
}
}   // namespace f4m_140631620

// @f4 0x140631670
namespace f4m_140631670 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140631670(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140631670

// @f4 0x1406316f0
namespace f4m_1406316f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406316f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406316f0

// @f4 0x140631780
namespace f4m_140631780 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140631780(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140631780

// @f4 0x1406317a0
namespace f4m_1406317a0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406317a0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406317a0

// @f4 0x1406317f0
namespace f4m_1406317f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1406317f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406317f0

// @f4 0x140631840
namespace f4m_140631840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140631840(ManagedObject* const& object)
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
}   // namespace f4m_140631840

// @f4 0x1406318c0
namespace f4m_1406318c0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1406318c0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1406318c0

// @f4 0x1406319d0
namespace f4m_1406319d0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_140699cc0(void*);
void FUN_141b10fc0(void*);
void FUN_141b111f0(Object*);
void FUN_141b11250(Object*);

void FUN_1406319d0(Object* apArg1)
{
    Object2* value10 = (Object2*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value8 = (Object2*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m0;
            int value2 = apArg1->m10;
            Object2* cur = (Object2*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m10 != 0)
                {
                    FUN_140699cc0(cur->m10);
                }
                if (cur->m0 != 0)
                {
                    Object3* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object2*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        FUN_141b111f0(apArg1);
        apArg1->m10 = 0;
        value10 = value8;
    }
    FUN_141b10fc0(&apArg1->m10);
    FUN_141b11250(apArg1);
}
}   // namespace f4m_1406319d0

// @f4 0x140631aa0
namespace f4m_140631aa0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140631aa0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140631aa0

// @f4 0x140631b20
namespace f4m_140631b20 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbe458[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_1458d0ad0;
void* FUN_140631350(Object*, int);
void* FUN_1406319d0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140631b20(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cbe458;
    FUN_140631350(apArg1, apArg2);
    FUN_1406319d0(&apArg1->m10);
    DAT_1458d0ad0 = 0;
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
}   // namespace f4m_140631b20

// @f4 0x140631ba0
namespace f4m_140631ba0 {
struct ReferencedObject
{
    virtual ~ReferencedObject();
    virtual void DeleteThis();
    long references;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* address, bool aligned);
void FUN_140699cc0(void* data);

struct ResourceHolder
{
    ReferencedObject* object;
    uint64_t state;
    void* data;

    ResourceHolder* FUN_140631ba0(uint32_t deletionFlags);
};

ResourceHolder* ResourceHolder::FUN_140631ba0(uint32_t deletionFlags)
{
    if (data)
    {
        FUN_140699cc0(data);
    }
    ReferencedObject* previous = object;
    if (previous && _InterlockedDecrement(&previous->references) == 0)
    {
        previous->DeleteThis();
    }
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140631ba0

// @f4 0x140631c20
namespace f4m_140631c20 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RefObject_140631c20
{
    virtual void Unused() throw();
    virtual void Destroy() throw();
    volatile long refCount;     // 0x08
};

void FUN_140699cc0(void* handle) throw();

struct Ptr_140631c20
{
    RefObject_140631c20* object;
    ~Ptr_140631c20() throw()
    {
        RefObject_140631c20* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->Destroy();
    }
};

struct Handle_140631c20
{
    void* handle;
    ~Handle_140631c20() throw()
    {
        if (handle)
            FUN_140699cc0(handle);
    }
};

struct Element_140631c20
{
    Ptr_140631c20 first;        // 0x00
    uint64_t pad08;
    Handle_140631c20 second;    // 0x10
};

struct Array_140631c20 : public BSTArrayHeapAllocator, public BSTArrayBase
{
    void FUN_140631c20(bool deallocate);
};

void Array_140631c20::FUN_140631c20(bool deallocate)
{
    Element_140631c20* element = (Element_140631c20*)data;
    if (element)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t i = count;
            do
            {
                element->~Element_140631c20();
                ++element;
                --i;
            } while (i);
        }
        if (deallocate)
            Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140631c20

// @f4 0x140631cb0
namespace f4m_140631cb0 {
// Destroys a run of 0x18-byte array elements in place: releases each element's handle at +10, then its counted
// reference at +0.

class NiRefObject  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long refCount;  // 08
};

void FUN_140699cc0(void* a_handle);  // releases a handle

struct PairedElement
{
	void Destroy()
	{
		if (handle)
			FUN_140699cc0(handle);
		NiRefObject* held = object;
		if (held && _InterlockedDecrement(&held->refCount) == 0)
			held->DeleteThis();
	}

	NiRefObject* object;  // 00
	uint64_t unk08;       // 08
	void* handle;         // 10
};

struct PairedElementArray
{
	void FUN_140631cb0(uint32_t a_index, uint32_t a_count);

	PairedElement* data;  // 00
};

void PairedElementArray::FUN_140631cb0(uint32_t a_index, uint32_t a_count)
{
	PairedElement* element = &data[a_index];
	for (uint32_t i = 0; i < a_count; ++i) {
		element->Destroy();
		++element;
	}
}
}   // namespace f4m_140631cb0

// @f4 0x140631df0
namespace f4m_140631df0 {
uint64_t FUN_1416b2a20(uint64_t);
uint64_t FUN_1416b2aa0(uint64_t);

uint32_t FUN_140631df0(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x19);
    if (!(value1 != 1)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + ((static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2)) * 8) + 0x10);
        return value4;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = FUN_1416b2a20(value2);
    const uint64_t callResult2 = FUN_1416b2aa0(callResult1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(callResult2);
    return value5;
}
}   // namespace f4m_140631df0

// @f4 0x140631e30
namespace f4m_140631e30 {
uint64_t FUN_1416b2a20(uint64_t);
uint64_t FUN_1416b2aa0(uint64_t);

uint32_t FUN_140631e30(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x19);
    if (!(value1 != 1)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + ((static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2) + static_cast<uint64_t>(static_cast<uint32_t>(value2)) + (static_cast<uint64_t>(static_cast<uint32_t>(value2)) * 2)) * 8) + 0x14);
        return value4;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult1 = FUN_1416b2a20(value2);
    const uint64_t callResult2 = FUN_1416b2aa0(callResult1);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(callResult2 + 0x4);
    return value5;
}
}   // namespace f4m_140631e30

// @f4 0x140631ee0
namespace f4m_140631ee0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140631ee0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140631ee0

// @f4 0x140631f30
namespace f4m_140631f30 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140631f30(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140631f30
