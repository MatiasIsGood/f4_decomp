// src/f4staging/f4blk_141080000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14108d250
namespace f4m_14108d250 {
// src: PC_PDB_2019 0x14108d250
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019
enum ACTOR_LOS_LOCATION : int;

class Actor;

// src: PC_PDB_2019 0x140023870
template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}

    Handle handle;
};

class HandleManager;

// src: modding community
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

private:
    long refCount;
};

// src: reasoned name for the primary base preceding the handle reference base
class TESForm {
public:
    virtual ~TESForm();

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: modding community
class Actor : public TESForm, public BSHandleRefObject {
public:
    virtual void UnidentifiedSlot001();
    virtual void UnidentifiedSlot002();
    virtual void UnidentifiedSlot003();
    virtual void UnidentifiedSlot004();
    virtual void UnidentifiedSlot005();
    virtual void UnidentifiedSlot006();
    virtual void UnidentifiedSlot007();
    virtual void UnidentifiedSlot008();
    virtual void UnidentifiedSlot009();
    virtual void UnidentifiedSlot00A();
    virtual void UnidentifiedSlot00B();
    virtual void UnidentifiedSlot00C();
    virtual void UnidentifiedSlot00D();
    virtual void UnidentifiedSlot00E();
    virtual void UnidentifiedSlot00F();
    virtual void UnidentifiedSlot010();
    virtual void UnidentifiedSlot011();
    virtual void UnidentifiedSlot012();
    virtual void UnidentifiedSlot013();
    virtual void UnidentifiedSlot014();
    virtual void UnidentifiedSlot015();
    virtual void UnidentifiedSlot016();
    virtual void UnidentifiedSlot017();
    virtual void UnidentifiedSlot018();
    virtual void UnidentifiedSlot019();
    virtual void UnidentifiedSlot01A();
    virtual void UnidentifiedSlot01B();
    virtual void UnidentifiedSlot01C();
    virtual void UnidentifiedSlot01D();
    virtual void UnidentifiedSlot01E();
    virtual void UnidentifiedSlot01F();
    virtual void UnidentifiedSlot020();
    virtual void UnidentifiedSlot021();
    virtual void UnidentifiedSlot022();
    virtual void UnidentifiedSlot023();
    virtual void UnidentifiedSlot024();
    virtual void UnidentifiedSlot025();
    virtual void UnidentifiedSlot026();
    virtual void UnidentifiedSlot027();
    virtual void UnidentifiedSlot028();
    virtual void UnidentifiedSlot029();
    virtual void UnidentifiedSlot02A();
    virtual void UnidentifiedSlot02B();
    virtual void UnidentifiedSlot02C();
    virtual void UnidentifiedSlot02D();
    virtual void UnidentifiedSlot02E();
    virtual void UnidentifiedSlot02F();
    virtual void UnidentifiedSlot030();
    virtual void UnidentifiedSlot031();
    virtual void UnidentifiedSlot032();
    virtual void UnidentifiedSlot033();
    virtual void UnidentifiedSlot034();
    virtual void UnidentifiedSlot035();
    virtual void UnidentifiedSlot036();
    virtual void UnidentifiedSlot037();
    virtual void UnidentifiedSlot038();
    virtual void UnidentifiedSlot039();
    virtual void UnidentifiedSlot03A();
    virtual void UnidentifiedSlot03B();
    virtual void UnidentifiedSlot03C();
    virtual void UnidentifiedSlot03D();
    virtual void UnidentifiedSlot03E();
    virtual void UnidentifiedSlot03F();
    virtual void UnidentifiedSlot040();
    virtual void UnidentifiedSlot041();
    virtual void UnidentifiedSlot042();
    virtual void UnidentifiedSlot043();
    virtual void UnidentifiedSlot044();
    virtual void UnidentifiedSlot045();
    virtual void UnidentifiedSlot046();
    virtual void UnidentifiedSlot047();
    virtual void UnidentifiedSlot048();
    virtual void UnidentifiedSlot049();
    virtual void UnidentifiedSlot04A();
    virtual void UnidentifiedSlot04B();
    virtual void UnidentifiedSlot04C();
    virtual void UnidentifiedSlot04D();
    virtual void UnidentifiedSlot04E();
    virtual void UnidentifiedSlot04F();
    virtual void UnidentifiedSlot050();
    virtual void UnidentifiedSlot051();
    virtual void UnidentifiedSlot052();
    virtual void UnidentifiedSlot053();
    virtual void UnidentifiedSlot054();
    virtual void UnidentifiedSlot055();
    virtual void UnidentifiedSlot056();
    virtual void UnidentifiedSlot057();
    virtual void UnidentifiedSlot058();
    virtual void UnidentifiedSlot059();
    virtual void UnidentifiedSlot05A();
    virtual void UnidentifiedSlot05B();
    virtual void UnidentifiedSlot05C();
    virtual void UnidentifiedSlot05D();
    virtual void UnidentifiedSlot05E();
    virtual void UnidentifiedSlot05F();
    virtual void UnidentifiedSlot060();
    virtual void UnidentifiedSlot061();
    virtual void UnidentifiedSlot062();
    virtual void UnidentifiedSlot063();
    virtual void UnidentifiedSlot064();
    virtual void UnidentifiedSlot065();
    virtual void UnidentifiedSlot066();
    virtual void UnidentifiedSlot067();
    virtual void UnidentifiedSlot068();
    virtual void UnidentifiedSlot069();
    virtual void UnidentifiedSlot06A();
    virtual void UnidentifiedSlot06B();
    virtual void UnidentifiedSlot06C();
    virtual void UnidentifiedSlot06D();
    virtual void UnidentifiedSlot06E();
    virtual void UnidentifiedSlot06F();
    virtual void UnidentifiedSlot070();
    virtual void UnidentifiedSlot071();
    virtual void UnidentifiedSlot072();
    virtual void UnidentifiedSlot073();
    virtual void UnidentifiedSlot074();
    virtual void UnidentifiedSlot075();
    virtual void UnidentifiedSlot076();
    virtual void UnidentifiedSlot077();
    virtual void UnidentifiedSlot078();
    virtual void UnidentifiedSlot079();
    virtual void UnidentifiedSlot07A();
    virtual void UnidentifiedSlot07B();
    virtual void UnidentifiedSlot07C();
    virtual void UnidentifiedSlot07D();
    virtual void UnidentifiedSlot07E();
    virtual void UnidentifiedSlot07F();
    virtual void UnidentifiedSlot080();
    virtual void UnidentifiedSlot081();
    virtual void UnidentifiedSlot082();
    virtual void UnidentifiedSlot083();
    virtual void UnidentifiedSlot084();
    virtual void UnidentifiedSlot085();
    virtual void UnidentifiedSlot086();
    virtual void UnidentifiedSlot087();
    virtual void UnidentifiedSlot088();
    virtual void UnidentifiedSlot089();
    virtual void UnidentifiedSlot08A();
    virtual void UnidentifiedSlot08B();
    virtual void UnidentifiedSlot08C();
    virtual void UnidentifiedSlot08D();
    virtual void UnidentifiedSlot08E();
    virtual void UnidentifiedSlot08F();
    virtual void UnidentifiedSlot090();
    virtual void UnidentifiedSlot091();
    virtual void UnidentifiedSlot092();
    virtual void UnidentifiedSlot093();
    virtual void UnidentifiedSlot094();
    virtual void UnidentifiedSlot095();
    virtual void UnidentifiedSlot096();
    virtual void UnidentifiedSlot097();
    virtual void UnidentifiedSlot098();
    virtual void UnidentifiedSlot099();
    virtual void UnidentifiedSlot09A();
    virtual void UnidentifiedSlot09B();
    virtual void UnidentifiedSlot09C();
    virtual void UnidentifiedSlot09D();
    virtual void UnidentifiedSlot09E();
    virtual void UnidentifiedSlot09F();
    virtual void UnidentifiedSlot0A0();
    virtual void UnidentifiedSlot0A1();
    virtual void UnidentifiedSlot0A2();
    virtual void UnidentifiedSlot0A3();
    virtual void UnidentifiedSlot0A4();
    virtual void UnidentifiedSlot0A5();
    virtual void UnidentifiedSlot0A6();
    virtual void UnidentifiedSlot0A7();
    virtual void UnidentifiedSlot0A8();
    virtual void UnidentifiedSlot0A9();
    virtual void UnidentifiedSlot0AA();
    virtual void UnidentifiedSlot0AB();
    virtual void UnidentifiedSlot0AC();
    virtual void UnidentifiedSlot0AD();
    virtual void UnidentifiedSlot0AE();
    virtual void UnidentifiedSlot0AF();
    virtual void UnidentifiedSlot0B0();
    virtual void UnidentifiedSlot0B1();
    virtual void UnidentifiedSlot0B2();
    virtual void UnidentifiedSlot0B3();
    virtual void UnidentifiedSlot0B4();
    virtual void UnidentifiedSlot0B5();
    virtual void UnidentifiedSlot0B6();
    virtual void UnidentifiedSlot0B7();
    virtual void UnidentifiedSlot0B8();
    virtual void UnidentifiedSlot0B9();
    virtual void UnidentifiedSlot0BA();
    virtual void UnidentifiedSlot0BB();
    virtual void UnidentifiedSlot0BC();
    virtual void UnidentifiedSlot0BD();
    virtual void UnidentifiedSlot0BE();
    virtual void UnidentifiedSlot0BF();
    virtual void UnidentifiedSlot0C0();
    virtual void UnidentifiedSlot0C1();
    virtual void UnidentifiedSlot0C2();
    virtual void UnidentifiedSlot0C3();
    virtual void UnidentifiedSlot0C4();
    virtual void UnidentifiedSlot0C5();
    virtual void UnidentifiedSlot0C6();
    virtual void UnidentifiedSlot0C7();
    virtual void UnidentifiedSlot0C8();
    virtual void UnidentifiedSlot0C9();
    virtual void UnidentifiedSlot0CA();
    virtual void UnidentifiedSlot0CB();
    virtual void UnidentifiedSlot0CC();
    virtual void UnidentifiedSlot0CD();
    virtual void UnidentifiedSlot0CE();
    virtual void UnidentifiedSlot0CF();
    virtual void UnidentifiedSlot0D0();
    virtual void UnidentifiedSlot0D1();
    virtual void UnidentifiedSlot0D2();
    virtual void UnidentifiedSlot0D3();
    virtual void UnidentifiedSlot0D4();
    virtual void UnidentifiedSlot0D5();
    virtual void UnidentifiedSlot0D6();
    virtual void UnidentifiedSlot0D7();
    virtual void UnidentifiedSlot0D8();
    virtual void UnidentifiedSlot0D9();
    virtual void UnidentifiedSlot0DA();
    virtual void UnidentifiedSlot0DB();
    virtual void UnidentifiedSlot0DC();
    virtual void UnidentifiedSlot0DD();
    virtual void UnidentifiedSlot0DE();
    virtual void UnidentifiedSlot0DF();
    virtual void UnidentifiedSlot0E0();
    virtual void UnidentifiedSlot0E1();
    virtual void UnidentifiedSlot0E2();
    virtual void UnidentifiedSlot0E3();
    virtual void UnidentifiedSlot0E4();
    virtual void UnidentifiedSlot0E5();
    virtual void UnidentifiedSlot0E6();
    virtual void UnidentifiedSlot0E7();
    virtual void UnidentifiedSlot0E8();
    virtual void UnidentifiedSlot0E9();
    virtual void UnidentifiedSlot0EA();
    virtual void UnidentifiedSlot0EB();
    virtual void UnidentifiedSlot0EC();
    virtual void UnidentifiedSlot0ED();
    virtual void UnidentifiedSlot0EE();
    virtual void UnidentifiedSlot0EF();
    virtual void UnidentifiedSlot0F0();
    virtual void UnidentifiedSlot0F1();
    virtual void UnidentifiedSlot0F2();
    virtual void UnidentifiedSlot0F3();
    virtual void UnidentifiedSlot0F4();
    virtual void UnidentifiedSlot0F5();
    virtual void UnidentifiedSlot0F6();
    virtual void UnidentifiedSlot0F7();
    virtual void UnidentifiedSlot0F8();
    virtual void UnidentifiedSlot0F9();
    virtual void UnidentifiedSlot0FA();
    virtual void UnidentifiedSlot0FB();
    virtual void UnidentifiedSlot0FC();
    virtual void UnidentifiedSlot0FD();
    virtual void UnidentifiedSlot0FE();
    virtual void UnidentifiedSlot0FF();
    virtual void UnidentifiedSlot100();
    virtual void UnidentifiedSlot101();
    virtual void UnidentifiedSlot102();
    virtual void UnidentifiedSlot103();
    virtual void UnidentifiedSlot104();
    virtual void UnidentifiedSlot105();
    virtual void UnidentifiedSlot106();
    virtual void UnidentifiedSlot107();
    virtual void UnidentifiedSlot108();
    virtual void UnidentifiedSlot109();
    virtual void UnidentifiedSlot10A();
    virtual void UnidentifiedSlot10B();
    virtual void UnidentifiedSlot10C();
    virtual void UnidentifiedSlot10D();
    virtual void UnidentifiedSlot10E();
    virtual void UnidentifiedSlot10F();
    virtual void UnidentifiedSlot110();
    virtual void UnidentifiedSlot111();
    virtual void UnidentifiedSlot112();
    // src: PC_PDB_2019 0x140dab330
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION location) const;
};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    void Release()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019 0x140023870
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

extern const BSPointerHandle<Actor> DAT_1438cce04;
extern float DAT_145ac7a08;
extern const float DAT_14371ce50;

// src: reasoned name for a target with either fast cached access or a handle
struct CombatTargetHandle {
    CombatTargetHandle(Actor* cachedTarget, const BSPointerHandle<Actor>& handle)
        : cachedTarget(cachedTarget), handle(cachedTarget ? DAT_1438cce04 : handle) {}

    Actor* cachedTarget;
    BSPointerHandle<Actor> handle;
};

// src: reasoned name for a scoped target lookup
class CombatTargetPointer {
public:
    CombatTargetPointer(const CombatTargetHandle& target, Actor*& owned)
    {
        owned = nullptr;
        if (target.handle.handle.value) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(target.handle, ownedActor);
            actor = ownedActor.get();
            owned = actor;
        } else {
            actor = target.cachedTarget;
        }
    }

    Actor* get() const { return actor; }

private:
    NiPointer<Actor> ownedActor;
    Actor* actor;
};

// src: PC_PDB_2019 0x14089c630
class CombatController {
public:
    CombatTargetHandle GetTarget() const
    {
        BSPointerHandle<Actor> handle = targetHandle;
        Actor* cachedTarget = cachedTargetActor;
        return CombatTargetHandle(cachedTarget, handle);
    }

private:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint32_t unk068;
    BSPointerHandle<Actor> targetHandle;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    Actor* cachedTargetActor;
};

class CombatUnreachableTarget;
class CombatThreat;
class UnreachableLocation;

// src: PC_PDB_2019 0x14108d250
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class AITimeStamp {
public:
    float GetElapsedTime() const { return DAT_145ac7a08 - time; }

private:
    float time;
};

class AITimer {
    AITimeStamp startTime;
    float duration;
};

// src: PC_PDB_2019 0x14108d250
class CombatState {
public:
    bool GetTargetLastVisibleLocation(NiPoint3& arLastVisibleLocation) const;

private:
    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    ACTOR_LOS_LOCATION eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    AITimeStamp fTargetLastSeenTimeStamp;
    AITimeStamp fTargetLastDetectedTimeStamp;
    AITimeStamp fTargetLastObstructedTimeStamp;
    float fTargetVisibility;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastAttackedTimeStamp;
    AITimeStamp fLastDamagedTimeStamp;
    AITimeStamp fLastIncapacitatedTimeStamp;
    AITimeStamp fPathStartedTimeStamp;
    bool bInitializing;
    bool bFleeing;
    unsigned char cStartingConfidence;
    unsigned char cCurrentConfidence;
    float fThreatRatio;
    float fConfidenceModifier;
    float fContinuousDamageTaken;
    float fThreatScore;
    BSTArray<NiPointer<CombatThreat>, BSTArrayHeapAllocator> AnticipatedThreatArray;
    BSTArray<UnreachableLocation, BSTArrayHeapAllocator> UnreachableLocations;
    AITimer ThreatRatioUpdateTimer;
    AITimer ThreatUpdateTimer;
};

// src: PC_PDB_2019 0x14108d250
bool CombatState::GetTargetLastVisibleLocation(NiPoint3& arLastVisibleLocation) const
{
    if (!(fTargetLastSeenTimeStamp.GetElapsedTime() >= DAT_14371ce50)) {
        Actor* owned;
        CombatTargetPointer sptarget(pCombatController->GetTarget(), owned);
        arLastVisibleLocation = sptarget.get() && bTargetLOS
                                    ? sptarget.get()->CalculateLOSLocation(eTargetLOSLocation)
                                    : TargetLastVisibleLocation;
        if (owned) {
            owned->DecRefCount();
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14108d250

// @f4 0x14108d8d0
namespace f4m_14108d8d0 {
// src: PC_PDB_2019 0x14108d8d0

extern float DAT_14371cdf0;
extern float DAT_14371ce08;
extern float DAT_14371ce20;
extern unsigned char DAT_1438cce04[];
extern float DAT_145ac7a08;

struct RefObject
{
    virtual void destructorSlot() {}
    virtual void DeleteThis() {}
    unsigned int m_uiRefCount;
};

struct Actor
{
    char pad0[0x20];
    RefObject handleRefObject;
};

struct CombatController
{
    char pad0[0x6c];
    unsigned int targetHandleBits;
    char pad1[4];
    int currentStance;
    char pad2[0x108];
    Actor* cachedTarget;
};

struct CombatState
{
    char pad0[0x18];
    CombatController* pCombatController;
    bool bTargetDetected;
    bool bTargetLost;
    bool bTargetKnown;
    bool bTargetSuspected;
    bool bTargetInvestigated;
    bool bTargetConfirmed;
    bool bTargetLOS;
    bool bTarget360LOS;
    bool bTargetObstructed;
    char pad1[3];
    int eTargetLOSLocation;
    NiPoint3 TargetLastSeenLocation;
    NiPoint3 TargetLastVisibleLocation;
    float fTargetLastSeenTimeStamp;
    bool CheckTargetEngaged() const;
};

struct UntypedHandle
{
    unsigned int iBits;
};

struct TargetHandles
{
    Actor* smartObject;
    Actor* pObject;
    Actor* cachedObject;
    unsigned int targetBits;
};

extern "C" void FUN_140023870(__int64 aHandle, __int64 aOut);
extern "C" float FUN_1410b6b10(const Actor* aActor, const NiPoint3* aLocation);

bool CombatState::CheckTargetEngaged() const
{
    bool engaged = false;

    unsigned int handleBits = pCombatController->targetHandleBits;
    Actor* cached = pCombatController->cachedTarget;

    TargetHandles targets;
    targets.cachedObject = cached;
    UntypedHandle* source = cached ? (UntypedHandle*)DAT_1438cce04 : (UntypedHandle*)&handleBits;
    unsigned int bits = source->iBits;
    TargetHandles tmp;
    tmp.smartObject = nullptr;
    tmp.targetBits = bits;
    targets.smartObject = tmp.smartObject;
    targets.targetBits = tmp.targetBits;

    Actor* smartActor = nullptr;
    if (targets.targetBits != 0)
    {
        FUN_140023870((__int64)&targets.targetBits, (__int64)&targets.smartObject);
        smartActor = targets.smartObject;
        targets.pObject = smartActor;
    }
    else
    {
        targets.pObject = cached;
    }

    float elapsed = DAT_145ac7a08 - fTargetLastSeenTimeStamp;
    if (!(elapsed >= DAT_14371cdf0))
    {
        engaged = true;
    }
    else if (bTargetKnown && !bTargetObstructed)
    {
        engaged = true;
    }
    else if (!bTargetLost && pCombatController->currentStance == 3)
    {
        engaged = true;
    }
    else if (bTargetKnown && !(elapsed >= DAT_14371ce08))
    {
        float maxDistance = DAT_14371ce20;
        float distance = FUN_1410b6b10(targets.pObject, &TargetLastSeenLocation);
        if (distance < maxDistance * maxDistance)
            engaged = true;
    }

    if (smartActor)
    {
        RefObject* ref = &smartActor->handleRefObject;
        if ((_InterlockedDecrement((long*)&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return engaged;
}
}   // namespace f4m_14108d8d0

// @f4 0x14108d9f0
namespace f4m_14108d9f0 {
extern float DAT_145ac7a08; // a running game time, in seconds

// Reasoned name: true while fewer than 15 seconds have passed since the time stored at +0x48.
struct FUN_14108d9f0_Owner
{
    uint8_t unk00[0x48];
    float   startTime; // 0x48
    bool    FUN_14108d9f0() const;
};

bool FUN_14108d9f0_Owner::FUN_14108d9f0() const
{
    return DAT_145ac7a08 - startTime < 15.0f;
}
}   // namespace f4m_14108d9f0
