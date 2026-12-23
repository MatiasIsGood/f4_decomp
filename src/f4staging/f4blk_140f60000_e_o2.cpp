// src/f4staging/f4blk_140f60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <stdlib.h>
#include "BSFixedString.h"

// @f4 0x140f6e060
namespace f4m_140f6e060 {
uint64_t FUN_140d73a00(uint64_t);

uint8_t FUN_140f6e060(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140d73a00(arg2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x300) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x300) | 0x2000000);
    return 1;
}
}   // namespace f4m_140f6e060

// @f4 0x140f6e090
namespace f4m_140f6e090 {
uint64_t FUN_140d73a00(uint64_t);

uint8_t FUN_140f6e090(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140d73a00(arg2);
    if (callResult1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(callResult1 + 0x300) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x300) & 0xfdffffffu);
    *reinterpret_cast<uint32_t*>(callResult1 + 0x334) = 0;
    return 1;
}
}   // namespace f4m_140f6e090

// @f4 0x140f6e0d0
namespace f4m_140f6e0d0 {
class Actor;

class BSFixedString;

class JumpAnimEventHandler;

// src: reasoned layout from this function: the actor's character controller (slot 64 gives an object; a state at +0x2A0)
class JumpCharacterController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void* v64();

    uint8_t unk008[0x298];
    uint8_t unk2A0[8];   // 2A0
};

// src: RTTI (.?AVActor@@); fields from this function
struct JumpActorView {
    uint8_t unk000[0x43c];
    uint32_t flags43C;   // 43C (bit 1)

    bool TestFlag(uint32_t bit) const throw() { return (flags43C >> bit) & 1; }
};

extern float DAT_14372aae8;   // the jump scale
extern float DAT_14372ab00;   // the extra scale for state 5
JumpCharacterController* FUN_140d73a00(Actor* actor);         // the actor's character controller
bool FUN_140024370(Actor* actor);                            // a state test
float FUN_1403f8540(Actor* actor);                           // the actor's jump value
int32_t FUN_1416a60d0(void* state);                          // the controller's state
void FUN_141d98de0(JumpCharacterController* controller, float value);  // starts the jump

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (JumpAnimEventHandler). Starts the jump on the actor's character controller with the scaled jump value (scaled again
// in state 5 without flag bit 1) and reports the event handled.
bool ExecuteHandler(JumpAnimEventHandler* handler, Actor& actor, const BSFixedString& tag)
{
    JumpCharacterController* controller = FUN_140d73a00(&actor);
    if (controller && controller->v64() && !FUN_140024370(&actor)) {
        float scale = DAT_14372aae8;
        float value = FUN_1403f8540(&actor) * scale;
        if (FUN_1416a60d0(controller->unk2A0) == 5 && !reinterpret_cast<JumpActorView*>(&actor)->TestFlag(1)) {
            value *= DAT_14372ab00;
        }
        FUN_141d98de0(controller, value);
    }
    return true;
}
}   // namespace f4m_140f6e0d0

// @f4 0x140f6e180
namespace f4m_140f6e180 {
class IdleDialogueEnterHandler;

bool FUN_140f6e180(const IdleDialogueEnterHandler*)
{
    return true;
}
}   // namespace f4m_140f6e180

// @f4 0x140f6e190
namespace f4m_140f6e190 {
struct Actor;
struct ActorProcess;
struct ActorPackage;
struct ObjectReference;

struct ReferenceHandle
{
    uint32_t value;

};

struct ActorProcess { const ReferenceHandle* FUN_140e46070(ReferenceHandle* result); };

struct ReferenceCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long references;
};

struct ObjectReference
{
    const void* formDispatch;
    uint32_t formFlags;
    uint32_t formId;
    void* formData;
    void* formSource;
    ReferenceCounted lifetime;
};

struct ReferenceLookup
{
    ObjectReference* reference;

    ReferenceLookup() : reference(0) {}

    void Release() const
    {
        ObjectReference* current = reference;
        if (current)
        {
            ReferenceCounted* lifetime = &current->lifetime;
            if ((_InterlockedDecrement(&lifetime->references) & 0x3ff) == 0)
                lifetime->DeleteThis();
        }
    }
};

struct Actor
{
    ActorProcess* Process() const
    {
        const size_t processOffset = 0x300;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ActorProcess* const*>(storage + processOffset);
    }
};

struct ActorTask
{
    bool FUN_140f6e190(Actor* actor, uint32_t taskFlags);
};

ActorPackage* FUN_140e46030(ActorProcess* process);

bool FUN_14000ac90(const ReferenceHandle* handle, ObjectReference** reference);
void FUN_140e35510(ActorProcess* process, Actor* actor, uint32_t reason,
                   ActorPackage* package, bool immediate, ObjectReference* target);

bool ActorTask::FUN_140f6e190(Actor* actor, uint32_t taskFlags)
{
    ActorProcess* process = actor->Process();
    if (process)
    {
        ActorPackage* package = FUN_140e46030(process);

        ReferenceHandle returnedHandle;
        const ReferenceHandle* handle = process->FUN_140e46070(&returnedHandle);

        ReferenceLookup lookup;
        FUN_14000ac90(handle, &lookup.reference);
        const ReferenceLookup target = lookup;
        if (package)
            FUN_140e35510(process, actor, 0x35, package, true, target.reference);
        target.Release();
    }
    return true;
}
}   // namespace f4m_140f6e190

// @f4 0x140f6e250
namespace f4m_140f6e250 {
extern void* DAT_145ac64f0;

void FUN_140d5fbc0(void*, void*, int);

bool FUN_140f6e250(void*, void*, void* object)
{
    FUN_140d5fbc0(DAT_145ac64f0, object, 0);
    return true;
}
}   // namespace f4m_140f6e250

// @f4 0x140f6e280
namespace f4m_140f6e280 {
extern void* DAT_145ac64f0;

void FUN_140d5fbc0(void*, void*, bool);

bool FUN_140f6e280(void*, void*, void* object)
{
    FUN_140d5fbc0(DAT_145ac64f0, object, true);
    return true;
}
}   // namespace f4m_140f6e280

// @f4 0x140f6e2b0
namespace f4m_140f6e2b0 {
extern void* DAT_1458ceb28;

void FUN_14124beb0(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_140f6e2b0(void* context, void* const& item)
{
    FUN_14124beb0(DAT_1458ceb28, item);
    return true;
}
}   // namespace f4m_140f6e2b0

// @f4 0x140f6e2d0
namespace f4m_140f6e2d0 {
extern void* DAT_1458ceb28;

void FUN_14124d5a0(void*, bool);
uint8_t FUN_14124e7f0(void*, int);

bool FUN_140f6e2d0()
{
    if (FUN_14124e7f0(DAT_1458ceb28, 0) != 0) {
        FUN_14124d5a0(DAT_1458ceb28, true);
    }
    return true;
}
}   // namespace f4m_140f6e2d0

// @f4 0x140f6e310
namespace f4m_140f6e310 {
extern void* DAT_1458ceb28;

void FUN_14124d5a0(void*, int);
uint8_t FUN_14124e7f0(void*, int);

bool FUN_140f6e310()
{
    if (FUN_14124e7f0(DAT_1458ceb28, 0) != 0) {
        FUN_14124d5a0(DAT_1458ceb28, 0);
    }
    return true;
}
}   // namespace f4m_140f6e310

// @f4 0x140f6e350
namespace f4m_140f6e350 {
extern void* DAT_1458ceb28;

void FUN_14124d5c0(void*, bool);

bool FUN_140f6e350()
{
    FUN_14124d5c0(DAT_1458ceb28, true);
    return true;
}
}   // namespace f4m_140f6e350

// @f4 0x140f6e370
namespace f4m_140f6e370 {
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    unsigned int QLength() const;
    // Q14: declared throw() for the bytes, for the same reason as Actor::GetWeaponEquipIndex below.
    const char* QString() const throw();

    BSStringPool::Entry* pData;
};

class TESAmmo;
class AlchemyItem;

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    explicit BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}

    unsigned int uiIndex;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long iRefCount;
};

// A reference-counted pointer: the object is deleted when its count drops to zero.
template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        Release(pObject);
    }

    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
            delete apObject;
    }

    T* pObject;
};

// An object form and its instance data.
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
public:
    // The weapon data of an instance (also embedded in the weapon form itself).
    class InstanceData : public TBO_InstanceData
    {
    public:
        unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x110); }
        bool QAutomatic() const { return (QFlags() >> 15) & 1; } // flag 0x8000
    };

    const InstanceData& QWeaponData() const { return *reinterpret_cast<const InstanceData*>(reinterpret_cast<const char*>(this) + 0x198); }

    // Q14: declared throw() for the bytes, as Actor::GetAttackState below.
    static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon, TESObjectREFR* apShooter, BGSEquipIndex aeEquipIndex,
                     TESAmmo* apAmmo, AlchemyItem* apPoison) throw();
};


// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_DRAW = 1,
    ATTACK_STATE_SWING = 2,
    ATTACK_STATE_HIT = 3,
    ATTACK_STATE_NEXT_ATTACK = 4,
    ATTACK_STATE_FOLLOW_THROUGH = 5,
    ATTACK_STATE_BASH = 6,
    ATTACK_STATE_BOW_DRAW = 8,
    ATTACK_STATE_BOW_ATTACHED = 9,
    ATTACK_STATE_BOW_DRAWN = 10,
    ATTACK_STATE_BOW_FOLLOW_THROUGH = 14,
    ATTACK_STATE_FIRE = 15,
    ATTACK_STATE_FIRING = 16,
    ATTACK_STATE_FIRED = 17
};

class Actor : public TESObjectREFR
{
public:
    // Q14: declared throw() for the bytes: the game function has no exception frame although a temporary with a
    // destructor is alive across these calls, which under /EHsc means they could not throw.
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon) const throw();
    ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aeEquipIndex) const throw();
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState) throw();
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aeEquipIndex) const;
};

namespace NVFlex
{
    // Q14: declared throw() for the bytes, as Actor::GetAttackState above.
    void SpawnDebrisFromCreature(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon, Actor& arActor, BGSEquipIndex aeEquipIndex) throw();
}

// Whether the weapon fires automatically, from its instance data when it has one.
inline bool IsAutomatic(const BGSObjectInstanceT<TESObjectWEAP>& akWeapon)
{
    return akWeapon.spInstanceData.pObject ? static_cast<const TESObjectWEAP::InstanceData*>(akWeapon.spInstanceData.pObject)->QAutomatic()
                                           : static_cast<const TESObjectWEAP*>(akWeapon.pObject)->QWeaponData().QAutomatic();
}


class WeaponFireHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6e370
bool WeaponFireHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0))
                                                        : BGSEquipIndex(atoi(arPayload.QString()));
    BGSObjectInstanceT<TESObjectWEAP> weapon = arActor.GetCurrentWeapon(equipIndex);
    ATTACK_STATE_ENUM eState = arActor.GetAttackState(equipIndex);
    if (weapon.pObject)
    {
        if (eState >= ATTACK_STATE_FIRE && eState <= ATTACK_STATE_FIRED)
        {
            if (eState == ATTACK_STATE_FIRE)
                arActor.SetAttackState(equipIndex, IsAutomatic(weapon) ? ATTACK_STATE_FIRING : ATTACK_STATE_FIRED);
            TESObjectWEAP::Fire(weapon, &arActor, equipIndex, 0, 0);
        }
        if (weapon.pObject)
            NVFlex::SpawnDebrisFromCreature(weapon, arActor, equipIndex);
    }
    return true;
}
}   // namespace f4m_140f6e370

// @f4 0x140f6e4e0
namespace f4m_140f6e4e0 {
class Actor;

class BSFixedString;

class ReloadStateChangeHandler;

// src: reasoned layout from this function: the actor's state interface at +0x128 (slot 38 takes a flag)
class ReloadActorState {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38(bool flag);
};

// src: RTTI (.?AVActor@@); fields from this function
struct ReloadActorView {
    uint8_t unk000[0x128];
    ReloadActorState state;   // 128
};

// src: modding community (BSFixedString compares by its interned pointer)
inline bool SameReloadTag(const BSFixedString& a, const BSFixedString& b) throw()
{
    return *reinterpret_cast<const void* const*>(&a) == *reinterpret_cast<const void* const*>(&b);
}

const BSFixedString* FUN_14161b6b0();                              // the "reload started" tag
const BSFixedString* FUN_14161b710();                              // the "reload ended" tag
void FUN_140e22eb0(ReloadActorState* state, uint32_t kind, bool on);  // sets the reload state

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (ReloadStateChangeHandler). Sets or clears reload state 4 for the two reload tags and reports the event handled.
bool ExecuteHandler(ReloadStateChangeHandler* handler, Actor& actor, const BSFixedString& tag)
{
    ReloadActorView* view = reinterpret_cast<ReloadActorView*>(&actor);
    if (SameReloadTag(tag, *FUN_14161b6b0())) {
        FUN_140e22eb0(&view->state, 4, true);
        view->state.v38(true);
    } else if (SameReloadTag(tag, *FUN_14161b710())) {
        FUN_140e22eb0(&view->state, 4, false);
        view->state.v38(false);
    }
    return true;
}
}   // namespace f4m_140f6e4e0

// @f4 0x140f6e560
namespace f4m_140f6e560 {
class TESForm { };
class TESObjectWEAP : public TESForm { };

// Q14: the out-of-line functions declared in this file carry throw(); see the note above ReloadCurrentWeapon.
class BSFixedString
{
public:
    unsigned int QLength() const throw();
    const char* QString() const throw();
    void* pData;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() throw();
    long uiRefCount;   // 0x8
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr) throw()
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData) throw();

    TESForm* pObject;                               // 0x0
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject = 0, TBO_InstanceData* apInstanceData = 0) : BGSObjectInstance(apObject, apInstanceData) {}
};

class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0) {}
    BGSEquipIndex(unsigned int auiIndex) : uiIndex(auiIndex) {}
    unsigned int uiIndex;
};

class Actor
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
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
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
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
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
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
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
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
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
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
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
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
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
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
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
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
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
    virtual void Unk08A();
    virtual void Unk08B();
    virtual void Unk08C();
    virtual void Unk08D();
    virtual void Unk08E();
    virtual void Unk08F();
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
    virtual void Unk09A();
    virtual void Unk09B();
    virtual void Unk09C();
    virtual void Unk09D();
    virtual void Unk09E();
    virtual void Unk09F();
    virtual void Unk0A0();
    virtual void Unk0A1();
    virtual void Unk0A2();
    virtual void Unk0A3();
    virtual void Unk0A4();
    virtual void Unk0A5();
    virtual void Unk0A6();
    virtual void Unk0A7();
    virtual void Unk0A8();
    virtual void Unk0A9();
    virtual void Unk0AA();
    virtual void Unk0AB();
    virtual void Unk0AC();
    virtual void Unk0AD();
    virtual void Unk0AE();
    virtual void Unk0AF();
    virtual void Unk0B0();
    virtual void Unk0B1();
    virtual void Unk0B2();
    virtual void Unk0B3();
    virtual void Unk0B4();
    virtual void Unk0B5();
    virtual void Unk0B6();
    virtual void Unk0B7();
    virtual void Unk0B8();
    virtual void Unk0B9();
    virtual void Unk0BA();
    virtual void Unk0BB();
    virtual void Unk0BC();
    virtual void Unk0BD();
    virtual void Unk0BE();
    virtual void Unk0BF();
    virtual void Unk0C0();
    virtual void Unk0C1();
    virtual void Unk0C2();
    virtual void Unk0C3();
    virtual void Unk0C4();
    virtual void Unk0C5();
    virtual void Unk0C6();
    virtual void Unk0C7();
    virtual void Unk0C8();
    virtual void Unk0C9();
    virtual void Unk0CA();
    virtual void Unk0CB();
    virtual void Unk0CC();
    virtual void Unk0CD();
    virtual void Unk0CE();
    virtual void Unk0CF();
    virtual void Unk0D0();
    virtual void Unk0D1();
    virtual void Unk0D2();
    virtual void Unk0D3();
    virtual void Unk0D4();
    virtual void Unk0D5();
    virtual void Unk0D6();
    virtual void Unk0D7();
    virtual void Unk0D8();
    virtual void Unk0D9();
    virtual void Unk0DA();
    virtual void Unk0DB();
    virtual void Unk0DC();
    virtual void Unk0DD();
    virtual void Unk0DE();
    virtual void Unk0DF();
    virtual void Unk0E0();
    virtual void Unk0E1();
    virtual void Unk0E2();
    virtual void Unk0E3();
    virtual void Unk0E4();
    virtual void Unk0E5();
    virtual void Unk0E6();
    virtual void Unk0E7();
    virtual void Unk0E8();
    virtual void Unk0E9();
    virtual void Unk0EA();
    virtual void Unk0EB();
    virtual void Unk0EC();
    virtual void Unk0ED();
    virtual void Unk0EE();
    virtual void ReloadWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex) throw();   // slot 0xEF

    void ReloadCurrentWeapon(BGSEquipIndex aEquipIndex) throw();
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const throw();
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const throw();
};

// Q14: the callees and this helper are declared throw() so that the temporary's constructed flag is stored
// after its constructor call, as in the game, without an exception frame.
inline void Actor::ReloadCurrentWeapon(BGSEquipIndex aEquipIndex) throw()
{
    ReloadWeapon(GetCurrentWeapon(aEquipIndex), aEquipIndex);
}

class ReloadCompleteHandler
{
protected:
    virtual bool executeHandler(Actor& arActor, const BSFixedString& arPayload);
};

// src: PC_PDB_2019 0x140f6e560
bool ReloadCompleteHandler::executeHandler(Actor& arActor, const BSFixedString& arPayload)
{
    BGSEquipIndex equipIndex = arPayload.QLength() == 0 ? arActor.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()) : BGSEquipIndex(atoi(arPayload.QString()));
    arActor.ReloadCurrentWeapon(equipIndex);
    return true;
}
}   // namespace f4m_140f6e560

// @f4 0x140f6e640
namespace f4m_140f6e640 {
void FUN_140f70c00(void*, void*);

bool FUN_140f6e640(void*, void* object, void* object2)
{
    FUN_140f70c00(object, object2);
    return true;
}
}   // namespace f4m_140f6e640

// @f4 0x140f6e660
namespace f4m_140f6e660 {
class PlayerCharacter {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void v4f();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v5a();
    virtual void v5b();
    virtual void v5c();
    virtual void v5d();
    virtual void v5e();
    virtual void v5f();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v6a();
    virtual void v6b();
    virtual void v6c();
    virtual void v6d();
    virtual void v6e();
    virtual void v6f();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v7a();
    virtual void v7b();
    virtual void v7c();
    virtual void v7d();
    virtual void v7e();
    virtual void v7f();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v8a();
    virtual void v8b();
    virtual void v8c();
    virtual void v8d();
    virtual bool IsInCombatState();

    uint8_t unk08[0xdfa];
    uint8_t playerFlags;
};

extern PlayerCharacter* DAT_145aa4388;

struct TESForm;
TESForm** FUN_14161b710();

struct TargetList;
void FUN_140f70c00(TargetList* list, TESForm** form);

struct TargetFilter {
    bool FUN_140f6e660(TargetList* list, TESForm** form);
};

// Adds the form unless the player is in the special state and it is the current form.
bool TargetFilter::FUN_140f6e660(TargetList* list, TESForm** form) {
    PlayerCharacter* player = DAT_145aa4388;
    if (!(player->playerFlags & 2) || player->IsInCombatState() || *form != *FUN_14161b710()) {
        FUN_140f70c00(list, form);
    }
    return true;
}
}   // namespace f4m_140f6e660

// @f4 0x140f6e6c0
namespace f4m_140f6e6c0 {
class BSStringPool
{
public:
    struct Entry;
};

class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPool::Entry* pData;
};

namespace BSAnimationGraphEventUtils
{
    const BSFixedString& QStateEnterPayload();
    const BSFixedString& QStateExitPayload();
}

// Which equipped item an attack uses.
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

extern const BGSEquipIndex DAT_1436e000c; // no particular equip index

// Attack states (names as in the modding community's Fallout 4 headers).
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0,
    ATTACK_STATE_FIRE = 15
};

enum GUN_STATE
{
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Closure of the lambda this function passes to Actor::ForEachAttackState (<lambda_7a2acddf96a8d48b6213a8e566565283>):
// it has no captures.
struct AttackStateLambda
{
};

class Actor
{
public:
    void SetAttackState(BGSEquipIndex aeEquipIndex, ATTACK_STATE_ENUM aeState);
    bool IsRangedAttacking(BGSEquipIndex aeEquipIndex) const;
    void SetGunState(GUN_STATE aeState, bool abValue);
    // Actor::ForEachAttackState<lambda> (the map has no name for this instance)
    BSContainer::ForEachResult FUN_140f71c30(const AttackStateLambda& akFunctor);
};

class AttackStateChangeHandler
{
public:
    void HandleAttackStateChange(Actor& arActor, const BSFixedString& arPayload, BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 0x140f6e6c0
void AttackStateChangeHandler::HandleAttackStateChange(Actor& arActor, const BSFixedString& arPayload, BGSEquipIndex aEquipIndex)
{
    if (arPayload == BSAnimationGraphEventUtils::QStateEnterPayload())
    {
        arActor.SetAttackState(aEquipIndex, ATTACK_STATE_FIRE);
        arActor.SetGunState(static_cast<GUN_STATE>(7), true);
    }
    else if (arPayload == BSAnimationGraphEventUtils::QStateExitPayload())
    {
        if (arActor.IsRangedAttacking(DAT_1436e000c))
            arActor.SetAttackState(aEquipIndex, ATTACK_STATE_NONE);
        if (arActor.FUN_140f71c30(AttackStateLambda()) != BSContainer::kStop)
            arActor.SetGunState(static_cast<GUN_STATE>(7), false);
    }
}
}   // namespace f4m_140f6e6c0

// @f4 0x140f6e760
namespace f4m_140f6e760 {
class Actor;

class BSFixedString;

class AttackStateChangeHandler;

// src: modding community (BSIntrusiveRefCounted: the reference count at +8; the last release deletes it)
class AttackStateRefCounted {
public:
    virtual void DeletingDestructor(uint32_t flags);  // slot 0: the scalar deleting destructor (1 frees the memory)

    volatile long refCount;  // 08
};

// src: reasoned layout from FUN_1402f7b50: a value and a reference held on its owner
struct AttackStateValue {
    void* unk00;                       // 00
    AttackStateRefCounted* owner;      // 08 (holds a reference)
};

void FUN_1402f7b50(AttackStateValue* value, void* object, uint32_t flags);                         // builds an empty value
uint32_t* FUN_140dffdd0(Actor* actor, uint32_t* result, AttackStateValue* value);                  // the actor's attack state for it
void FUN_140f6e6c0(AttackStateChangeHandler* handler, Actor* actor, const BSFixedString& tag, uint32_t state);  // the change itself

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AttackStateChangeHandler). Applies the attack-state change for the actor's current state and reports the event
// handled.
bool ExecuteHandler(AttackStateChangeHandler* handler, Actor& actor, const BSFixedString& tag)
{
    AttackStateValue value;
    FUN_1402f7b50(&value, 0, 0);
    uint32_t state;
    FUN_140f6e6c0(handler, &actor, tag, *FUN_140dffdd0(&actor, &state, &value));
    AttackStateRefCounted* owner = value.owner;
    if (owner && _InterlockedDecrement(&owner->refCount) == 0) {
        owner->DeletingDestructor(1);
    }
    return true;
}
}   // namespace f4m_140f6e760

// @f4 0x140f6e7f0
namespace f4m_140f6e7f0 {
class Actor;

class BSFixedString;

class AttackStateChangeHandler0;

void FUN_140f6e6c0(AttackStateChangeHandler0* handler, Actor& actor, const BSFixedString& tag, uint32_t state);   // the shared handling

// src: modding community (IHandlerFunctor<Actor, BSFixedString>::ExecuteHandler, vtable slot 1) and RTTI
// (AttackStateChangeHandler0). Runs the shared attack-state handling for state 0 and reports the event handled.
bool ExecuteHandler(AttackStateChangeHandler0* handler, Actor& actor, const BSFixedString& tag)
{
    FUN_140f6e6c0(handler, actor, tag, 0);
    return true;
}
}   // namespace f4m_140f6e7f0

// @f4 0x140f6e810
namespace f4m_140f6e810 {
void FUN_140f6e6c0(void* a, void* b, void* c, uint32_t kind);

bool FUN_140f6e810(void* a, void* b, void* c)
{
    FUN_140f6e6c0(a, b, c, 1);
    return true;
}
}   // namespace f4m_140f6e810

// @f4 0x140f6e830
namespace f4m_140f6e830 {
void FUN_140f6e6c0(void* a, void* b, void* c, uint32_t kind);

bool FUN_140f6e830(void* a, void* b, void* c)
{
    FUN_140f6e6c0(a, b, c, 2);
    return true;
}
}   // namespace f4m_140f6e830

// @f4 0x140f6e850
namespace f4m_140f6e850 {
void FUN_140f6e6c0(void* a, void* b, void* c, uint32_t kind);

bool FUN_140f6e850(void* a, void* b, void* c)
{
    FUN_140f6e6c0(a, b, c, 3);
    return true;
}
}   // namespace f4m_140f6e850

// @f4 0x140f6e870
namespace f4m_140f6e870 {
void FUN_140f6e6c0(void* a, void* b, void* c, uint32_t kind);

bool FUN_140f6e870(void* a, void* b, void* c)
{
    FUN_140f6e6c0(a, b, c, 4);
    return true;
}
}   // namespace f4m_140f6e870

// @f4 0x140f6e890
namespace f4m_140f6e890 {
void** FUN_14161b6b0(void* object);
void** FUN_14161b710(void* object);
void FUN_140e04f00(void* target, int mode, bool flag);

// Notifies the target with a flag saying which of the object's two handles the argument matched; always true.
bool FUN_140f6e890(void* object, void* target, void** handle)
{
    void* first = *FUN_14161b6b0(object);
    if (*handle == first) {
        FUN_140e04f00(target, 1, true);
    } else {
        void* second = *FUN_14161b710(first);
        if (*handle == second) {
            FUN_140e04f00(target, 1, false);
        }
    }
    return true;
}
}   // namespace f4m_140f6e890

// @f4 0x140f6e8f0
namespace f4m_140f6e8f0 {
struct Actor_140f6e8f0;
struct Event_140f6e8f0 {
    uint64_t type;
};

const uint64_t* FUN_14161b6b0() throw();
const uint64_t* FUN_14161b710() throw();
void FUN_140e04f00(Actor_140f6e8f0* actor, int a, bool b) throw();

class AlertStateChangeHandler {
public:
    virtual void Slot0();
    virtual bool FUN_140f6e8f0(Actor_140f6e8f0* actor, const Event_140f6e8f0* event);
};

bool AlertStateChangeHandler::FUN_140f6e8f0(Actor_140f6e8f0* actor, const Event_140f6e8f0* event)
{
    if (event->type == *FUN_14161b6b0())
        FUN_140e04f00(actor, 3, true);
    else if (event->type == *FUN_14161b710())
        FUN_140e04f00(actor, 3, false);
    return true;
}
}   // namespace f4m_140f6e8f0

// @f4 0x140f6e950
namespace f4m_140f6e950 {
extern void** FUN_14161b6b0();
extern void** FUN_14161b710();
extern void FUN_140e04f00(void* object, unsigned int flag, bool enabled);
// src: reasoned name; toggles object flag 5 for paired interned-string events.
bool HandlePairedObjectFlagEvent(void* handler, void* object, void* const* event)
{
    if (*event == *FUN_14161b6b0())
        FUN_140e04f00(object, 5, true);
    else if (*event == *FUN_14161b710())
        FUN_140e04f00(object, 5, false);
    return true;
}
}   // namespace f4m_140f6e950

// @f4 0x140f6e9b0
namespace f4m_140f6e9b0 {
void* FUN_14161b6b0();
void* FUN_14161b710();
void FUN_140e04f00(void* object, int flags, bool value);

bool FUN_140f6e9b0(void* unused, void* object, uint64_t* expected)
{
    (void)unused;
    uint64_t* first = (uint64_t*)FUN_14161b6b0();
    uint64_t value = *first;
    if (*expected == value)
    {
        FUN_140e04f00(object, 2, true);
    }
    else
    {
        uint64_t* second = (uint64_t*)FUN_14161b710();
        if (*expected == *second)
        {
            FUN_140e04f00(object, 2, false);
        }
    }
    return true;
}
}   // namespace f4m_140f6e9b0

// @f4 0x140f6ea10
namespace f4m_140f6ea10 {
// The object whose virtual is called.  src: reasoned name
struct Obj
{
    void* m_pVtable;   // 0x00
};

// The object's vtable, with the entry this function uses.  src: reasoned name
struct VTable
{
    char pad000[0x900];
    void (*m_pVf900)(void* aObj, bool aFlag);   // 0x900
};

// The comparison source.  src: reasoned name
extern "C" void** FUN_14161b6b0(void* a1);

// The alternative comparison source.  src: reasoned name
extern "C" void** FUN_14161b710(void* a1);

// Selects the flag from the current pointer and applies it.
// src: reasoned name
bool FUN_140f6ea10(void* self, Obj* a2, void** a3)
{
    void* p = *FUN_14161b6b0(self);
    if (*a3 == p)
        ((VTable*)a2->m_pVtable)->m_pVf900(a2, true);
    else if (*a3 == *FUN_14161b710(p))
        ((VTable*)a2->m_pVtable)->m_pVf900(a2, false);

    return true;
}
}   // namespace f4m_140f6ea10

// @f4 0x140f6ea60
namespace f4m_140f6ea60 {
class Actor_140f6ea60 {
public:
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void Reserved60();
    virtual void Reserved61();
    virtual void Reserved62();
    virtual void Reserved63();
    virtual void Reserved64();
    virtual void Reserved65();
    virtual void Reserved66();
    virtual void Reserved67();
    virtual void Reserved68();
    virtual void Reserved69();
    virtual void Reserved70();
    virtual void Reserved71();
    virtual void Reserved72();
    virtual void Reserved73();
    virtual void Reserved74();
    virtual void Reserved75();
    virtual void Reserved76();
    virtual void Reserved77();
    virtual void Reserved78();
    virtual void Reserved79();
    virtual void Reserved80();
    virtual void Reserved81();
    virtual void Reserved82();
    virtual void Reserved83();
    virtual void Reserved84();
    virtual void Reserved85();
    virtual void Reserved86();
    virtual void Reserved87();
    virtual void Reserved88();
    virtual void Reserved89();
    virtual void Reserved90();
    virtual void Reserved91();
    virtual void Reserved92();
    virtual void Reserved93();
    virtual void Reserved94();
    virtual void Reserved95();
    virtual void Reserved96();
    virtual void Reserved97();
    virtual void Reserved98();
    virtual void Reserved99();
    virtual void Reserved100();
    virtual void Reserved101();
    virtual void Reserved102();
    virtual void Reserved103();
    virtual void Reserved104();
    virtual void Reserved105();
    virtual void Reserved106();
    virtual void Reserved107();
    virtual void Reserved108();
    virtual void Reserved109();
    virtual void Reserved110();
    virtual void Reserved111();
    virtual void Reserved112();
    virtual void Reserved113();
    virtual void Reserved114();
    virtual void Reserved115();
    virtual void Reserved116();
    virtual void Reserved117();
    virtual void Reserved118();
    virtual void Reserved119();
    virtual void Reserved120();
    virtual void Reserved121();
    virtual void Reserved122();
    virtual void Reserved123();
    virtual void Reserved124();
    virtual void Reserved125();
    virtual void Reserved126();
    virtual void Reserved127();
    virtual void Reserved128();
    virtual void Reserved129();
    virtual void Reserved130();
    virtual void Reserved131();
    virtual void Reserved132();
    virtual void Reserved133();
    virtual void Reserved134();
    virtual void Reserved135();
    virtual void Reserved136();
    virtual void Reserved137();
    virtual void Reserved138();
    virtual void Reserved139();
    virtual void Reserved140();
    virtual void Reserved141();
    virtual void Reserved142();
    virtual void Reserved143();
    virtual void Reserved144();
    virtual void Reserved145();
    virtual void Reserved146();
    virtual void Reserved147();
    virtual void Reserved148();
    virtual void Reserved149();
    virtual void Reserved150();
    virtual void Reserved151();
    virtual void Reserved152();
    virtual void Reserved153();
    virtual void Reserved154();
    virtual void Reserved155();
    virtual void Reserved156();
    virtual void Reserved157();
    virtual void Reserved158();
    virtual void Reserved159();
    virtual void Reserved160();
    virtual void Reserved161();
    virtual void Reserved162();
    virtual void Reserved163();
    virtual void Reserved164();
    virtual void Reserved165();
    virtual void Reserved166();
    virtual void Reserved167();
    virtual void Reserved168();
    virtual void Reserved169();
    virtual void Reserved170();
    virtual void Reserved171();
    virtual void Reserved172();
    virtual void Reserved173();
    virtual void Reserved174();
    virtual void Reserved175();
    virtual void Reserved176();
    virtual void Reserved177();
    virtual void Reserved178();
    virtual void Reserved179();
    virtual void Reserved180();
    virtual void Reserved181();
    virtual void Reserved182();
    virtual void Reserved183();
    virtual void Reserved184();
    virtual void Reserved185();
    virtual void Reserved186();
    virtual void Reserved187();
    virtual void Reserved188();
    virtual void Reserved189();
    virtual void Reserved190();
    virtual void Reserved191();
    virtual void Reserved192();
    virtual void Reserved193();
    virtual void Reserved194();
    virtual void Reserved195();
    virtual void Reserved196();
    virtual void Reserved197();
    virtual void Reserved198();
    virtual void Reserved199();
    virtual void Reserved200();
    virtual void Reserved201();
    virtual void Reserved202();
    virtual void Reserved203();
    virtual void Reserved204();
    virtual void Reserved205();
    virtual void Reserved206();
    virtual void Reserved207();
    virtual void Reserved208();
    virtual void Reserved209();
    virtual void Reserved210();
    virtual void Reserved211();
    virtual void Reserved212();
    virtual void Reserved213();
    virtual void Reserved214();
    virtual void Reserved215();
    virtual void Reserved216();
    virtual void Reserved217();
    virtual void Reserved218();
    virtual void Reserved219();
    virtual void Reserved220();
    virtual void Reserved221();
    virtual void Reserved222();
    virtual void Reserved223();
    virtual void Reserved224();
    virtual void Reserved225();
    virtual void Reserved226();
    virtual void Reserved227();
    virtual void Reserved228();
    virtual void Reserved229();
    virtual void Reserved230();
    virtual void Reserved231();
    virtual void Reserved232();
    virtual void Reserved233();
    virtual void Reserved234();
    virtual void Reserved235();
    virtual void Reserved236();
    virtual void Reserved237();
    virtual void Reserved238();
    virtual void Reserved239();
    virtual void Reserved240();
    virtual void Reserved241();
    virtual void Reserved242();
    virtual void Reserved243();
    virtual void Reserved244();
    virtual void Reserved245();
    virtual void Reserved246();
    virtual void Reserved247();
    virtual void Reserved248();
    virtual void Reserved249();
    virtual void Reserved250();
    virtual void Reserved251();
    virtual void Reserved252();
    virtual void Reserved253();
    virtual void Reserved254();
    virtual void Reserved255();
    virtual void Reserved256();
    virtual void Reserved257();
    virtual void Reserved258();
    virtual void Reserved259();
    virtual void Reserved260();
    virtual void Reserved261();
    virtual void Reserved262();
    virtual void Reserved263();
    virtual void Reserved264();
    virtual void Reserved265();
    virtual void Reserved266();
    virtual void Reserved267();
    virtual void Reserved268();
    virtual void Reserved269();
    virtual void Reserved270();
    virtual void Reserved271();
    virtual void Reserved272();
    virtual void Reserved273();
    virtual void Reserved274();
    virtual void Reserved275();
    virtual void Reserved276();
    virtual void Reserved277();
    virtual void Reserved278();
    virtual void Reserved279();
    virtual void Reserved280();
    virtual void Reserved281();
    virtual void Reserved282();
    virtual void Reserved283();
    virtual void Reserved284();
    virtual void Reserved285();
    virtual void Reserved286();
    virtual void Reserved287();
    virtual void SetSneaking(bool sneaking);
};

struct Player_140f6ea60 {
    char pad[0xe02];
    uint8_t flags;
};
extern Player_140f6ea60* DAT_145aa4388;

struct Event_140f6ea60 {
    uint64_t id;
};
struct Id_140f6ea60 {
    uint64_t value;
};

Id_140f6ea60* FUN_14161b6b0();
Id_140f6ea60* FUN_14161b710();

struct PlayerSneakStateChangeHandler_140f6ea60 {
    virtual void Reserved0();
    virtual bool FUN_140f6ea60(Actor_140f6ea60* actor, const Event_140f6ea60* event);
};

bool PlayerSneakStateChangeHandler_140f6ea60::FUN_140f6ea60(Actor_140f6ea60* actor, const Event_140f6ea60* event)
{
    if (!(DAT_145aa4388->flags & 2)) {
        if (event->id == FUN_14161b6b0()->value)
            actor->SetSneaking(true);
        else if (event->id == FUN_14161b710()->value)
            actor->SetSneaking(false);
    }
    return true;
}
}   // namespace f4m_140f6ea60

// @f4 0x140f6eac0
namespace f4m_140f6eac0 {
extern void* DAT_1459d6fd0;
extern void* DAT_145aa4388;

void FUN_140ead060(void*);

bool FUN_140f6eac0(void*, void* value2)
{
    if (value2 == DAT_1459d6fd0) {
        FUN_140ead060(DAT_145aa4388);
    }
    return true;
}
}   // namespace f4m_140f6eac0

// @f4 0x140f6ebd0
namespace f4m_140f6ebd0 {
void FUN_140411730(void*, void*, int);

void FUN_140f6ebd0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140411730(apArg2, apArg3, 0);
}
}   // namespace f4m_140f6ebd0

// @f4 0x140f6ebf0
namespace f4m_140f6ebf0 {
struct RefCounted_140f6ebf0 {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Reference_140f6ebf0 {
    char pad[0x20];
    RefCounted_140f6ebf0 handleRef;
};

struct Actor_140f6ebf0 {
    char pad[0x300];
    void* process;
};

extern uint32_t DAT_1438cce04;
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);
void FUN_14000ab60(const uint32_t* handle, Reference_140f6ebf0** reference);
bool FUN_140411730(Reference_140f6ebf0* ref, void* arg, bool flag);

struct CullFurnitureBoneHandler {
    virtual void v0();
    virtual bool FUN_140f6ebf0(Actor_140f6ebf0* actor, void* arg);
};

bool CullFurnitureBoneHandler::FUN_140f6ebf0(Actor_140f6ebf0* actor, void* arg)
{
    uint32_t tmp;
    uint32_t a, b;
    const uint32_t* src;
    if (actor->process) {
        a = *AIProcess_GetCurrentFurnitureHandle(actor->process, &tmp);
        src = &a;
    } else {
        b = DAT_1438cce04;
        src = &b;
    }
    uint32_t handle = *src;
    Reference_140f6ebf0* held = 0;
    FUN_14000ab60(&handle, &held);
    Reference_140f6ebf0* ref = held;
    if (ref) {
        bool result = FUN_140411730(ref, arg, true);
        RefCounted_140f6ebf0* c = &ref->handleRef;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
        return result;
    }
    return false;
}
}   // namespace f4m_140f6ebf0

// @f4 0x140f6ecb0
namespace f4m_140f6ecb0 {
struct RefCounted_140f6ecb0 {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Reference_140f6ecb0 {
    char pad[0x20];
    RefCounted_140f6ecb0 handleRef;
};

struct Actor_140f6ecb0 {
    char pad[0x300];
    void* process;
};

extern uint32_t DAT_1438cce04;
uint32_t* AIProcess_GetCurrentFurnitureHandle(void* process, uint32_t* out);
void FUN_14000ab60(const uint32_t* handle, Reference_140f6ecb0** reference);
bool FUN_140411730(Reference_140f6ecb0* ref, void* arg, int flag);

struct UncullFurnitureBoneHandler {
    virtual void v0();
    virtual bool FUN_140f6ecb0(Actor_140f6ecb0* actor, void* arg);
};

bool UncullFurnitureBoneHandler::FUN_140f6ecb0(Actor_140f6ecb0* actor, void* arg)
{
    uint32_t tmp;
    uint32_t a, b;
    const uint32_t* src;
    if (actor->process) {
        a = *AIProcess_GetCurrentFurnitureHandle(actor->process, &tmp);
        src = &a;
    } else {
        b = DAT_1438cce04;
        src = &b;
    }
    uint32_t handle = *src;
    Reference_140f6ecb0* held = 0;
    FUN_14000ab60(&handle, &held);
    Reference_140f6ecb0* ref = held;
    if (ref) {
        bool result = FUN_140411730(ref, arg, 0);
        RefCounted_140f6ecb0* c = &ref->handleRef;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->DeleteThis();
        return result;
    }
    return false;
}
}   // namespace f4m_140f6ecb0

// @f4 0x140f6ed70
namespace f4m_140f6ed70 {
struct Obj
{
    uint8_t m_auGap00[0x300];
    void*   m_pField300;
};
extern "C" bool FUN_140e7a7d0(void* a1, void* a2, bool a3, int a4);
bool FUN_140f6ed70(void* self, Obj* obj)
{
    void* p = obj->m_pField300;
    if (p && FUN_140e7a7d0(p, obj, true, 1))
        return true;
    return false;
}
}   // namespace f4m_140f6ed70

// @f4 0x140f6edb0
namespace f4m_140f6edb0 {
struct Arg1;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

unsigned char FUN_140e7a7d0(unsigned __int64, Arg1*, unsigned int, unsigned int);

unsigned char FUN_140f6edb0(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u300;
	if (v0)
	{
	unsigned char r0 = FUN_140e7a7d0(v0, apArg1, 0, 1);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140f6edb0

// @f4 0x140f6edf0
namespace f4m_140f6edf0 {
struct BGSAction;
struct ActionInputData { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    ActionInputData ActionData;
};

struct ActionOutput { // src: PDB 1.10.155
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

struct BGSActionData : ActionInput, ActionOutput { // src: PDB 1.10.155
    unsigned int uiFlags;
};

struct TESActionData : BGSActionData { // src: PDB 1.10.155
};

struct Actor { // src: PDB 1.10.155
    char pad_000[0x48];
    char IAnimationGraphManagerHolder;
};

extern "C" {
extern const unsigned char DAT_142c4a270[];
extern const unsigned char DAT_142c4a2a8[];
extern unsigned char DAT_145ad6248[];

int FUN_141b42170(void* aPayload);                       // BSFixedString::QLength  // src: PDB 1.10.155
const char* FUN_141b41fe0(void* aPayload);               // BSFixedString::QString  // src: PDB 1.10.155
__declspec(dllimport) int atoi(const char* aString);
void FUN_14081d3f0(void* pMgr, const BSFixedString* pName, int aValue); // IAnimationGraphManagerHolder::SetGraphVariable  // src: PDB 1.10.155
void* FUN_140802c90();                                   // AnimationSystemUtils::GetDefaultObjectForActionIdleFlavor  // src: PDB 1.10.155
void FUN_14016a990(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef, ActionInputData actionData); // ActionInput::ActionInput  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* pString);              // BSFixedString::BSFixedString  // src: PDB 1.10.155
bool FUN_140f92190(Actor* arActor, TESActionData* pData, bool bForce); // BGSAnimationSystemUtils::RunActionOnActor  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* pString);              // BSFixedString::~BSFixedString  // src: PDB 1.10.155
void FUN_14016a880(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
}

bool FUN_140f6edf0(void* aThis, Actor* arActor, void* arPayload) // IdleFlavorHandler::executeHandler  // src: PDB 1.10.155
{
    if (FUN_141b42170(arPayload) != 0)
    {
        const char* payloadString = FUN_141b41fe0(arPayload);
        int flavorIndex = atoi(payloadString);
        FUN_14081d3f0(&arActor->IAnimationGraphManagerHolder, (const BSFixedString*)DAT_145ad6248, flavorIndex);
    }

    ActionInputData actionInputData;
    actionInputData.fData = 0.0f;
    BGSAction* action = (BGSAction*)FUN_140802c90();

    TESActionData actionData;
    FUN_14016a990(&actionData, 2, arActor, action, nullptr, actionInputData);
    FUN_141b41ca0(&actionData.AnimEvent);
    FUN_141b41ca0(&actionData.TargetAnimEvent);
    actionData.pSequence = nullptr;
    actionData.pAnimObjIdle = nullptr;
    actionData.vftable = (void**)DAT_142c4a2a8;
    actionData.iResult = 0;
    actionData.uiSequenceIndex = 0;
    actionData.uiFlags = 0;

    bool result = FUN_140f92190(arActor, &actionData, false);
    FUN_14081d3f0(&arActor->IAnimationGraphManagerHolder, (const BSFixedString*)DAT_145ad6248, -1);
    actionData.vftable = (void**)DAT_142c4a270;
    FUN_141b41e60(&actionData.TargetAnimEvent);
    FUN_141b41e60(&actionData.AnimEvent);
    FUN_14016a880(&actionData);
    return result;
}
}   // namespace f4m_140f6edf0

// @f4 0x140f6ef10
namespace f4m_140f6ef10 {
// The object that owns the target pointer.  src: reasoned name
struct Holder
{
    uint8_t m_auUnk000[0x300];
    void* m_pTarget;   // 0x300
};

// Runs the target with the given flag.  src: reasoned name
extern "C" void FUN_140e35270(void* pTarget, bool bFlag);

// Runs the holder's target when it is present.  src: reasoned name
bool FUN_140f6ef10(void* pUnused, Holder* pHolder)
{
    if (pHolder->m_pTarget != NULL)
        FUN_140e35270(pHolder->m_pTarget, true);
    return true;
}
}   // namespace f4m_140f6ef10
