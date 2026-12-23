// src/f4staging/f4blk_141020000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include "AITimeStamp.h"

// @f4 0x14102c0c0
namespace f4m_14102c0c0 {
class Actor;
class CombatBlackboard;
class HandleManager;

class BGSWorldLocation {
public:
    float position[3];
    void* space;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefHandle()
    {
        long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

enum ACTOR_COMBAT_STATE {
    kSearching = 2
};

class Actor : public TESObjectREFR {
public:
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE state);
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
struct SpTarget16 {
    NiPointer<T> sp;
    T* unused;
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& handle)
    {
        BSPointerHandle<T> handleCopy = handle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

class CombatTarget {
public:
    BSPointerHandle<Actor> hTarget;
    uint8_t targetData[0x14];
    BGSWorldLocation lastKnownLocation;
    uint8_t trackingData[0x48];
    BGSWorldLocation lastAttackLocation;
    BGSWorldLocation lastDetectionEventLocation;
    uint8_t detectionData[4];
    AITimeStamp lastDetectedTime;
    AITimeStamp lastKnownLocationTime;
    AITimeStamp lastAttackTime;
    AITimeStamp lastDetectionEventTime;
    uint8_t locationData[4];
    AITimeStamp lastLostTargetTime;
    uint8_t searchData[0xc];
};

struct CombatMember {
    BSPointerHandle<Actor> hMember;
    uint8_t memberData[0x14];
};

struct CombatSearchLocation {
    enum TYPE {
        kUnconfirmedLocation,
        kKnownLocation,
        kDetectionEvent,
        kAttackLocation
    };
};

class CombatDialogueManager {
public:
    bool StartDialogue(Actor* speaker, TESObjectREFR* target, int category,
                       int subtype, bool immediate, float delay) const;
    void SetDialogueTimer(CombatBlackboard* blackboard, int category, int subtype, float delay) const;
};

extern "C" float DAT_145ac7a08;
extern "C" const float DAT_142c4b1f4;

__forceinline AITimeStamp MakeTimeStamp(float f)
{
    AITimeStamp ts;
    ts.fTimeStamp = f;
    return ts;
}

__forceinline float GetElapsed(const AITimeStamp& ts)
{
    return DAT_145ac7a08 - ts.fTimeStamp;
}

__forceinline bool IsValidTimeStamp(const AITimeStamp& ts, float inv)
{
    return ts.fTimeStamp != inv;
}

struct AITimer {
    void Start(float interval)
    {
        startTime = DAT_145ac7a08;
        duration = interval;
    }

    float startTime;
    float duration;
};

template <class T>
struct CombatArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned int index) const { return static_cast<T*>(data)[index]; }
};

class CombatGroup {
public:
    void StartSearch();
    void UpdateSearchLocations();
    void ComputeSearchArea();
    void BuildSearchTeleportDoorArray();
    void AddSearchLocation(Actor* target, const BGSWorldLocation& location,
                           CombatSearchLocation::TYPE type, float radius, float time);
    Actor* FindClosestMemberToLocation(const BGSWorldLocation& location, Actor* exclude, float radius) const;

private:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    CombatArray<CombatTarget> TargetArray;
    CombatArray<CombatMember> MemberArray;
    uint8_t groupUpdateData[0x40];
    CombatBlackboard* pCombatBlackboard;
    uint8_t combatStrengthData[0x18];
    unsigned int uiSearchCount;
    uint8_t searchGridData[0xc];
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
};

extern SettingT<GameSettingCollection> fCombatSearchStartAttackLocationTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius;
extern SettingT<GameSettingCollection> fCombatSearchStartKnownLocationTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchStartDetectionEventTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventInitialRadius;
extern SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime;
extern "C" CombatDialogueManager* DAT_145a5c978;

static_assert(sizeof(CombatTarget) == 0xd0, "Combat target stride");
static_assert(sizeof(CombatMember) == 0x18, "Combat member stride");
static_assert(sizeof(CombatArray<CombatTarget>) == 0x18, "Combat array size");

// src: PC_PDB_2019 0x14102c0c0
void CombatGroup::StartSearch()
{
    const unsigned int targetCount = TargetArray.size;
    UpdateSearchLocations();
    const float invalidTime = DAT_142c4b1f4;

    for (unsigned int index = 0; index < targetCount; ++index) {
        const CombatTarget& target = TargetArray[index];
        CombatHandlePtr<Actor> sptarget(target.hTarget);
        if (Actor* actor = sptarget.get()) {
            if (GetElapsed(target.lastAttackTime) < fCombatSearchStartAttackLocationTimeLimit.uValue.f) {
                AddSearchLocation(actor, target.lastAttackLocation, CombatSearchLocation::kAttackLocation,
                                  fCombatSearchLocationAttackInitialRadius.uValue.f, invalidTime);
            } else if (GetElapsed(target.lastKnownLocationTime) < fCombatSearchStartKnownLocationTimeLimit.uValue.f) {
                int detected = (IsValidTimeStamp(target.lastDetectedTime, invalidTime) || IsValidTimeStamp(target.lastAttackTime, invalidTime)) ? 1 : 0;
                AddSearchLocation(actor, target.lastKnownLocation,
                                  static_cast<uint8_t>(detected) != 0 ? CombatSearchLocation::kKnownLocation : CombatSearchLocation::kUnconfirmedLocation,
                                  0.0f, invalidTime);
            }

            if (GetElapsed(target.lastDetectionEventTime) < fCombatSearchStartDetectionEventTimeLimit.uValue.f) {
                AddSearchLocation(actor, target.lastDetectionEventLocation, CombatSearchLocation::kDetectionEvent,
                                  fCombatSearchLocationEventInitialRadius.uValue.f, invalidTime);
            }
        }
    }

    ComputeSearchArea();
    BuildSearchTeleportDoorArray();
    uiSearchCount = 1;
    SearchUpdateTimer.duration = -1.0f;
    SearchAreaUpdateTimer.Start(fCombatSearchAreaUpdateTime.uValue.f);
    fSearchStartedTimeStamp = MakeTimeStamp(DAT_145ac7a08);

    AITimeStamp flastLostTargetTimeStamp = MakeTimeStamp(invalidTime);
    const CombatTarget* lastLostTarget = nullptr;
    for (unsigned int index = 0; index < targetCount; ++index) {
        const CombatTarget& target = TargetArray[index];
        if (flastLostTargetTimeStamp.fTimeStamp < target.lastLostTargetTime.fTimeStamp) {
            flastLostTargetTimeStamp = target.lastLostTargetTime;
            lastLostTarget = &target;
        }
    }

    if (lastLostTarget && IsValidTimeStamp(lastLostTarget->lastDetectedTime, invalidTime)) {
        SpTarget16<Actor> sptarget;
        BSPointerHandle<Actor> handle = lastLostTarget->hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget.sp);
        if (Actor* target = sptarget.sp.get()) {
            Actor* member = FindClosestMemberToLocation(target->GetWorldLocation(), nullptr, 1000000.0f);
            if (member)
                DAT_145a5c978->StartDialogue(member, target, 5, 0x47, true, -1.0f);
        }
    }

    for (unsigned int index = 0; index < MemberArray.size; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].hMember);
        if (Actor* member = spmember.get())
            member->NotifyCombatStateChanged(kSearching);
    }

    DAT_145a5c978->SetDialogueTimer(pCombatBlackboard, 5, 0x3f, -1.0f);
    DAT_145a5c978->SetDialogueTimer(pCombatBlackboard, 5, 0x40, -1.0f);
}
}   // namespace f4m_14102c0c0
