// src/f4staging/f4blk_141020000_e_f5_mbsscraparray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "NiPointer.h"
#include "AITimer.h"
#include "Setting.h"

// @f4 0x14102e5f0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
namespace f4m_14102e5f0 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

static inline void SetActor(Actor *&slot, Actor *actor) {
    if (slot != actor) {
        Actor *old = slot;
        if (actor)
            actor->IncRefCount();
        slot = actor;
        if (old)
            old->DecRefCount();
    }
}

// The output is the first field of CombatHandlePtr. Use its owning Actor*
// slot directly because both copies increment the count before storing either
// field. The smart pointer copy constructor stores the pointer first.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, Actor *&spSmartPointerOut) {
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[iIndex];
        SetActor(spSmartPointerOut, static_cast<Actor *>(entry.pObject));
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
                (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            SetActor(spSmartPointerOut, 0);
        }
    } else {
        SetActor(spSmartPointerOut, 0);
    }
    return spSmartPointerOut != 0;
}

// The two actor member calls pass the actor first.
extern bool FUN_140d97220(Actor* self);
extern float FUN_140dfe680(Actor* self, Actor* apTarget);

template <class T> class CombatHandlePtr {
public:
    T* reference;
    T* actor;
    explicit CombatHandlePtr(ActorHandle aHandle) : reference(0) {
        FUN_140023740(aHandle, reference);
        actor = reference;
    }
    CombatHandlePtr(const CombatHandlePtr& other) {
        if (other.reference)
            other.reference->IncRefCount();
        reference = other.reference;
        actor = other.actor;
    }
    ~CombatHandlePtr() {
        if (reference)
            reference->DecRefCount();
    }
    operator bool() const { return actor != 0; }
};

class CombatActor {
public:
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    unsigned uiFlags;
    void SetQueued(bool abQueued) {
        if (abQueued)
            uiFlags |= 1;
        else
            uiFlags &= ~1u;
    }
    bool IsQueued() const { return (uiFlags & 1) != 0; }
};
class CombatMember : public CombatActor {
public:
    NiPointer<class CombatCluster> spCluster;
};
class CombatTarget : public CombatActor {
public:
    char targetState[0xc0];
};

class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    T *current;
    BSTArrayIterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    BSTArrayIterator &operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template<class T, class A>
inline BSTArrayIterator<T> begin(const BSTArray<T, A> &array) {
    T *first = 0;
    if (array.size)
        first = static_cast<T *>(array.data);
    return BSTArrayIterator<T>(first);
}
template<class T, class A>
inline BSTArrayIterator<T> end(const BSTArray<T, A> &array) {
    T *last;
    if (!array.size)
        last = 0;
    else
        last = static_cast<T *>(array.data) + array.size;
    return BSTArrayIterator<T>(last);
}

// The array base is constructed and destroyed separately from the scrap allocation.
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned reserve) {
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        InitialReserve(functor, reserve, sizeof(T));
    }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    BSTArrayIterator<T> begin() const {
        return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(data));
    }
    BSTArrayIterator<T> end() const {
        return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(data) + size);
    }
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};

struct CombatStrengthActorData {
    CombatActor* pCombatActor;
    Actor* pActor;
    float fHealth;
    bool UpdateCombatStrengthInline(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth,
                                    bool abQueueUpdate) const {
        pCombatActor->SetQueued(abQueueUpdate && pCombatActor->fWeightedDPS >= 0.0f);
        if (!pCombatActor->IsQueued()) {
            pCombatActor->fWeightedDPS = 0.0f;
            for (const CombatStrengthActorData& target : arTargetArray) {
                float fDPS = FUN_140dfe680(pActor, target.pActor);
                pCombatActor->fWeightedDPS += fDPS * target.fHealth;
            }
            pCombatActor->fWeightedDPS /= afTotalHealth;
            pCombatActor->fCombatStrength = pCombatActor->fWeightedDPS * fHealth;
        }
        return pCombatActor->IsQueued();
    }
};
// The first pass calls the update out of line with the data record first.
// The other three passes perform the same calculation inside the loop.
extern bool FUN_14103d050(const CombatStrengthActorData* self, const BSScrapArray<CombatStrengthActorData>& arTargetArray,
                          float afTotalHealth, bool abQueueUpdate);
// Both Add calls take the array first, followed by an element pointer
// and an owning copy of the resolved handle.
extern unsigned FUN_141032f90(BSScrapArray<CombatStrengthActorData>* self, CombatMember* aP0,
                              CombatHandlePtr<Actor> aP1);
extern unsigned FUN_141033090(BSScrapArray<CombatStrengthActorData>* self, CombatTarget* aP0,
                              CombatHandlePtr<Actor> aP1);

extern float DAT_145ac7a08;
static inline bool IsFinished(const AITimer &timer) { return DAT_145ac7a08 - timer.fStartTime >= timer.fTargetTime; }
static inline bool IsStarted(const AITimer &timer) { return timer.fTargetTime > -3.402823466e+38F; }
static inline void Start(AITimer &timer, float duration) {
    timer.fStartTime = DAT_145ac7a08;
    timer.fTargetTime = duration;
}
extern Setting DAT_143726670;
extern Setting DAT_143726658;
extern float DAT_143845850;
extern int64_t FUN_141b158f0();

class CombatGroupDetectionListener;
class CombatBlackboard;
class CombatGroup {
public:
    unsigned uiGroupID;
    unsigned uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    void UpdateCombatStrength();
};

// src: PC_PDB_2019 0x14102e5f0
void CombatGroup::UpdateCombatStrength() {
    if (!IsFinished(CombatStrengthTimer))
        return;
    fMemberTotalHealth = 0.0f;
    fMemberWeightedDPS = 0.0f;
    fMemberCombatStrength = 0.0f;
    fTargetTotalHealth = 0.0f;
    fTargetWeightedDPS = 0.0f;
    fTargetCombatStrength = 0.0f;
    BSScrapArray<CombatStrengthActorData> memberDataArray(MemberArray.size);
    BSScrapArray<CombatStrengthActorData> targetDataArray(TargetArray.size);
    for (CombatMember& member : MemberArray) {
        CombatHandlePtr<Actor> pActor(member.hActor);
        if (pActor && !FUN_140d97220(pActor.actor)) {
            unsigned uiIndex = FUN_141032f90(&memberDataArray, &member, pActor);
            fMemberTotalHealth += memberDataArray[uiIndex].fHealth;
        }
    }
    for (CombatTarget& target : TargetArray) {
        CombatHandlePtr<Actor> pActor(target.hActor);
        if (pActor && !FUN_140d97220(pActor.actor)) {
            unsigned uiIndex = FUN_141033090(&targetDataArray, &target, pActor);
            fTargetTotalHealth += targetDataArray[uiIndex].fHealth;
        }
    }
    if (fTargetTotalHealth > 0.0f) {
        float fTimeLimit = DAT_143726670.uValue.f;
        int64_t iStart = FUN_141b158f0();
        int64_t iLimit = static_cast<int64_t>(DAT_143845850 * fTimeLimit);
        unsigned uiQueued = 0;
        if (IsStarted(CombatStrengthTimer)) {
            for (CombatStrengthActorData& data : memberDataArray)
                uiQueued += FUN_14103d050(&data, targetDataArray, fTargetTotalHealth, true);
            for (CombatStrengthActorData& data : targetDataArray)
                uiQueued += data.UpdateCombatStrengthInline(memberDataArray, fMemberTotalHealth, true);
            Start(CombatStrengthTimer, uiQueued ? -3.402823466e+38F : DAT_143726658.uValue.f);
        }
        if (!IsStarted(CombatStrengthTimer)) {
            if (!uiQueued || FUN_141b158f0() - iStart <= iLimit) {
                bool bTimeUp = false;
                for (unsigned i = 0; i < memberDataArray.size && !bTimeUp; ++i) {
                    if (memberDataArray[i].pCombatActor->IsQueued()) {
                        memberDataArray[i].UpdateCombatStrengthInline(targetDataArray, fTargetTotalHealth, false);
                        bTimeUp = FUN_141b158f0() - iStart > iLimit;
                    }
                }
                for (unsigned i = 0; i < targetDataArray.size && !bTimeUp; ++i) {
                    if (targetDataArray[i].pCombatActor->IsQueued()) {
                        targetDataArray[i].UpdateCombatStrengthInline(memberDataArray, fMemberTotalHealth, false);
                        bTimeUp = FUN_141b158f0() - iStart > iLimit;
                    }
                }
                Start(CombatStrengthTimer, bTimeUp ? -3.402823466e+38F : DAT_143726658.uValue.f);
            }
        }
    } else {
        Start(CombatStrengthTimer, DAT_143726658.uValue.f);
    }
    fMemberWeightedDPS = 0.0f;
    fMemberCombatStrength = 0.0f;
    for (CombatMember& member : MemberArray) {
        CombatHandlePtr<Actor> pActor(member.hActor);
        if (pActor && !FUN_140d97220(pActor.actor)) {
            fMemberWeightedDPS += member.fWeightedDPS;
            fMemberCombatStrength += member.fCombatStrength;
        }
    }
    fTargetWeightedDPS = 0.0f;
    fTargetCombatStrength = 0.0f;
    for (CombatTarget& target : TargetArray) {
        CombatHandlePtr<Actor> pActor(target.hActor);
        if (pActor && !FUN_140d97220(pActor.actor)) {
            fTargetWeightedDPS += target.fWeightedDPS;
            fTargetCombatStrength += target.fCombatStrength;
        }
    }
}
}   // namespace f4m_14102e5f0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
