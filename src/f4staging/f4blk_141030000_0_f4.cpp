// src/f4staging/f4blk_141030000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x141030610
namespace f4m_141030610 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;   // the invalid handle

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatGroup;

// src: PC_PDB_2019 (CombatManager)
class CombatManager
{
public:
    __declspec(noalias) void NotifyCombatGroupRemovedMember(CombatGroup* apGroup, Actor* apActor) throw();
};

extern CombatManager* DAT_1459d9dc8;   // the combat manager

// The member's shared combat data (reference counted).
class CombatMemberData : public NiRefObject
{
};

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first, shared data at 0x10)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    char cData04[0x0c];
    NiPointer<CombatMemberData> spData;   // 0x10
};

// src: PC_PDB_2019 (CombatTarget, 0xd0 bytes: the handle of the member attacking it at 0xc4)
struct CombatTarget
{
    char cData00[0xc4];
    BSPointerHandle<Actor> hAttackedBy;   // 0xc4
    char cDataC8[0x08];
};

// src: PC_PDB_2019 (CombatGroup: TargetArray at 0x08, MemberArray at 0x20, the target member at 0xbc)
class CombatGroup
{
public:
    void RemoveMember(Actor* apActor);

private:
    void RemoveMember(unsigned int auiIndex);

public:
    char cData00[0x08];
    BSTArray<CombatTarget> TargetArray;   // 0x08
    BSTArray<CombatMember> MemberArray;   // 0x20
    char cData38[0x84];
    BSPointerHandle<Actor> hTargetMember;   // 0xbc
};

// Removes a member: the combat manager is told, nobody keeps targeting it or counting it as an attacker, and it
// leaves the member list.
// src: PC_PDB_2019 0x141030610
void CombatGroup::RemoveMember(unsigned int auiIndex)
{
    CombatMember& rMember = MemberArray[auiIndex];
    ActorPtr spActor(rMember.hActor);
    if (spActor)
        DAT_1459d9dc8->NotifyCombatGroupRemovedMember(this, spActor);
    if (hTargetMember.kHandle.uiBits == rMember.hActor.kHandle.uiBits)
        hTargetMember.kHandle.uiBits = DAT_1438cce04.kHandle.uiBits;
    if (MemberArray.size > 1)
    {
        for (unsigned int i = 0; i < TargetArray.size; ++i)
        {
            CombatTarget& rTarget = TargetArray[i];
            if (rTarget.hAttackedBy.kHandle.uiBits == rMember.hActor.kHandle.uiBits)
                rTarget.hAttackedBy.kHandle.uiBits = DAT_1438cce04.kHandle.uiBits;
        }
    }
    MemberArray.RemoveFast(auiIndex, 1);
}
}   // namespace f4m_141030610

// @f4 0x141030850
namespace f4m_141030850 {
class Actor;
class HandleManager;

extern float DAT_145ac7a08;
extern SettingT<GameSettingCollection> fCombatDetectionFleeingLostRemoveTime;
extern SettingT<GameSettingCollection> fCombatDetectionLostRemoveTime;
extern SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistanceTime;
extern SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistance;
extern SettingT<GameSettingCollection> fCombatStealthPointMax;

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
    Handle hHandle;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
            DeleteThis();
    }
};

class TESForm {
public:
    virtual void Form0(); virtual void Form1(); virtual void Form2(); virtual void Form3();
    virtual void Form4(); virtual void Form5(); virtual void Form6(); virtual void Form7();
    virtual void Form8(); virtual void Form9(); virtual void Form10(); virtual void Form11();
    virtual void Form12(); virtual void Form13(); virtual void Form14(); virtual void Form15();
    virtual void Form16(); virtual void Form17(); virtual void Form18(); virtual void Form19();
    virtual void Form20(); virtual void Form21(); virtual void Form22(); virtual void Form23();
    virtual void Form24(); virtual void Form25(); virtual void Form26(); virtual void Form27();
    virtual void Form28(); virtual void Form29(); virtual void Form30(); virtual void Form31();
    virtual void Form32(); virtual void Form33(); virtual void Form34(); virtual void Form35();
    virtual void Form36(); virtual void Form37(); virtual void Form38(); virtual void Form39();
    virtual void Form40(); virtual void Form41(); virtual void Form42(); virtual void Form43();
    virtual void Form44(); virtual void Form45(); virtual void Form46(); virtual void Form47();
    virtual void Form48(); virtual void Form49(); virtual void Form50(); virtual void Form51();
    virtual void Form52(); virtual void Form53(); virtual void Form54(); virtual void Form55();
    virtual void Form56(); virtual void Form57(); virtual void Form58(); virtual void Form59();
    virtual void Form60(); virtual void Form61(); virtual void Form62(); virtual void Form63();
    virtual void Form64(); virtual void Form65(); virtual void Form66(); virtual void Form67();
    virtual void Form68(); virtual void Form69(); virtual void Form70(); virtual void Form71();
    virtual void Form72(); virtual void Form73(); virtual void Form74(); virtual void Form75();
    virtual void Form76(); virtual void Form77(); virtual void Form78(); virtual void Form79();
    virtual void Form80(); virtual void Form81(); virtual void Form82(); virtual void Form83();
    virtual void Form84(); virtual void Form85(); virtual void Form86(); virtual void Form87();
    virtual void Form88(); virtual void Form89(); virtual void Form90(); virtual void Form91();
    virtual void Form92(); virtual void Form93(); virtual void Form94(); virtual void Form95();
    virtual void Form96(); virtual void Form97(); virtual void Form98(); virtual void Form99();
    virtual void Form100(); virtual void Form101(); virtual void Form102(); virtual void Form103();
    virtual void Form104(); virtual void Form105(); virtual void Form106(); virtual void Form107();
    virtual void Form108(); virtual void Form109(); virtual void Form110(); virtual void Form111();
    virtual void Form112(); virtual void Form113(); virtual void Form114(); virtual void Form115();
    virtual void Form116(); virtual void Form117(); virtual void Form118(); virtual void Form119();
    virtual void Form120(); virtual void Form121(); virtual void Form122(); virtual void Form123();
    virtual void Form124(); virtual void Form125(); virtual void Form126(); virtual void Form127();
    virtual void Form128(); virtual void Form129(); virtual void Form130(); virtual void Form131();
    virtual void Form132(); virtual void Form133(); virtual void Form134(); virtual void Form135();
    virtual void Form136(); virtual void Form137(); virtual void Form138(); virtual void Form139();
    virtual void Form140(); virtual void Form141(); virtual void Form142(); virtual void Form143();
    virtual void Form144(); virtual void Form145(); virtual void Form146(); virtual void Form147();
    virtual void Form148(); virtual void Form149(); virtual void Form150(); virtual void Form151();
    virtual void Form152(); virtual void Form153(); virtual void Form154(); virtual void Form155();
    virtual void Form156(); virtual void Form157(); virtual void Form158(); virtual void Form159();
    virtual void Form160(); virtual void Form161(); virtual void Form162(); virtual void Form163();
    virtual void Form164(); virtual void Form165(); virtual void Form166(); virtual void Form167();
    virtual void Form168(); virtual void Form169(); virtual void Form170(); virtual void Form171();
    virtual void Form172(); virtual void Form173(); virtual void Form174(); virtual void Form175();
    virtual void Form176(); virtual void Form177(); virtual void Form178(); virtual void Form179();
    virtual void Form180(); virtual void Form181(); virtual void Form182(); virtual void Form183();
    virtual void Form184(); virtual void Form185(); virtual void Form186(); virtual void Form187();
    virtual void Form188(); virtual void Form189(); virtual void Form190(); virtual void Form191();
    virtual bool IsDead(bool abNotEssential) const;
    char formData8[8];
    unsigned iFormFlags;
    unsigned iFormID;
    char formData18[8];
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }
};
class TESObjectREFR : public TESForm {
public:
    BSHandleRefObject handleRef;
    char refData[0x110 - 0x30];
};
class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void Target1();
    virtual void Target2();
    virtual void Target3();
    virtual bool Target4();
    char targetData[0x10];
};
class ActorState {
public:
    virtual void State0();
    unsigned moveMode : 14;
    unsigned flyState : 3;
    unsigned lifeState : 4;
    unsigned knockState : 4;
    unsigned meleeAttackState : 3;
    unsigned talkingToPlayer : 1;
    unsigned forceRun : 1;
    unsigned forceSneak : 1;
    unsigned headTracking : 1;
    unsigned moreState;
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    bool IsFleeing();
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->handleRef.m_uiRefCount);
            m_pObject = apObject;
            if (pOld)
                pOld->handleRef.DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct BSHandleEntry {
    unsigned uiEntryData;
    BSHandleRefObject *pPointer;
};
extern BSHandleEntry DAT_1438cd030[];
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    unsigned uiHandle = aHandle.hHandle.uiHandle;
    if (uiHandle) {
        unsigned uiIndex = uiHandle & 0x1fffff;
        unsigned uiAge = uiHandle & 0x3e00000;
        BSHandleEntry &rEntry = DAT_1438cd030[uiIndex];
        spSmartPointerOut = rEntry.pPointer ? (T *)((char *)rEntry.pPointer - 0x20) : 0;
        unsigned uiEntryData = rEntry.uiEntryData;
        if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
            ((unsigned)spSmartPointerOut.m_pObject->handleRef.m_uiRefCount >> 11) != uiIndex) {
            aHandle.hHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else
        spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

template <class T> class CombatHandlePtr {
public:
    NiPointer<T> spReference;
    T *pObject;
    CombatHandlePtr(ActorHandle ahHandle) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spReference);
        pObject = spReference.m_pObject;
    }
    T *operator->() const { return pObject; }
    operator T *() const { return pObject; }
};

struct AITimeStamp {
    float fTimeStamp;
    float GetElapsedTime() const { return DAT_145ac7a08 - fTimeStamp; }
};

class CombatActor {
public:
    ActorHandle hActor;
    float fWeightedDPS, fCombatStrength;
    unsigned Flags;
    bool GetFlag(unsigned auiBit) const { return (Flags >> auiBit) & 1; }
};
class CombatTarget : public CombatActor {
public:
    short sVisualLevel, sSoundLevel;
    float fStealthPoints;
    char locations[0xa8 - 0x18];
    AITimeStamp fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp, fLastDetectedEventTimeStamp, fSuspectedTimeStamp, fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

struct CheckMemberFunctor {};
extern int FUN_141036850(const class CombatGroup *self, CheckMemberFunctor &arFunctor, Actor *apIgnore);

class CombatGroup {
public:
    Actor *FindMemberNearActor(Actor *apActor, float afRadius) const;

private:
    bool CheckRemoveCombatTarget(CombatTarget *apCombatTarget) const;

    char groupData[0x98];
    unsigned uiSearchCount;
    char groupData9c[0x114 - 0x9c];
    unsigned uiFleeingMemberCount;
    unsigned uiNonFleeingMemberCount;
};

// src: PC_PDB_2019 0x141030850
bool CombatGroup::CheckRemoveCombatTarget(CombatTarget *apCombatTarget) const {
    bool bRemove = false;
    CombatHandlePtr<Actor> sptarget(apCombatTarget->hActor);
    if (!sptarget)
        return true;
    if (apCombatTarget->GetFlag(17)) {
        float fTime = Min(Min(Min(apCombatTarget->fLostTimeStamp.GetElapsedTime(), apCombatTarget->fLastKnownTimeStamp.GetElapsedTime()),
                              apCombatTarget->fLastAttackTimeStamp.GetElapsedTime()),
                          apCombatTarget->fLastDetectedEventTimeStamp.GetElapsedTime());
        if (uiNonFleeingMemberCount == 0 && uiFleeingMemberCount != 0 && fTime > fCombatDetectionFleeingLostRemoveTime.uValue.f)
            bRemove = true;
        else if (fTime > fCombatDetectionLostRemoveTime.uValue.f) {
            if (apCombatTarget->usAttackerCount == 0)
                bRemove = true;
            else if (fTime > fCombatDetectionLostRemoveDistanceTime.uValue.f &&
                     !FindMemberNearActor(sptarget, fCombatDetectionLostRemoveDistance.uValue.f))
                bRemove = true;
        }
    }
    if (!bRemove) {
        if (uiSearchCount > 0 && !(fCombatStealthPointMax.uValue.f > apCombatTarget->fStealthPoints))
            bRemove = true;
        else if (sptarget->lifeState == 3 || sptarget->IsDisabled() || sptarget->IsDeleted() || sptarget->IsDead(false))
            bRemove = true;
    }
    if (!bRemove && sptarget->IsFleeing() && sptarget->Target4()) {
        CheckMemberFunctor functor;
        if (FUN_141036850(this, functor, 0))
            bRemove = true;
    }
    return bRemove;
}
}   // namespace f4m_141030850
