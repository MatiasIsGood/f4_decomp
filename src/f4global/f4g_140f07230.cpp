#include "Actor.h"
#include "AIProcess.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"

class PackageLocation;
class PackageTarget;
class DialoguePackage;

// A returned handle occupies caller storage and the resolver receives its address.
template <class T> class TargetHandle : public BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> {
  public:
    TargetHandle() {}
    TargetHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &other) {
        this->iBits = other.iBits;
    }
    TargetHandle(const TargetHandle &other) { this->iBits = other.iBits; }
};
typedef TargetHandle<Actor> ActorHandle;
typedef TargetHandle<TESObjectREFR> ObjectRefHandle;
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
extern ObjectRefHandle DAT_1438cce04;

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x140023740
bool FUN_140023740(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

// The resolver receives a handle by address and fills the owning pointer.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}

__forceinline NiPointer<TESObjectREFR>
GetDialogueTarget(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &aHandle) {
    NiPointer<TESObjectREFR> spResult;
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = DAT_1438cd030[iIndex];
        spResult = static_cast<TESObjectREFR *>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spResult->m_uiRefCount >> 11) != iIndex) {
            spResult = nullptr;
        }
    }
    return spResult;
}

class ActorTarget : public NiPointer<Actor> {
  public:
    ActorTarget(const ActorHandle &aHandle) { FUN_140023870(aHandle, *this); }
};
inline NiPointer<Actor> GetFollower(const ActorHandle &hActor) {
    NiPointer<Actor> spFollower;
    FUN_140023870(hActor, spFollower);
    return spFollower;
}
class RefTarget : public NiPointer<TESObjectREFR> {
  public:
    RefTarget(const ObjectRefHandle &aHandle) { FUN_14000ac90(aHandle, *this); }
};

inline Actor *AsActor(TESObjectREFR *ref) { return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0; }
inline bool IsDeleted(const TESObjectREFR *ref) { return ((ref->iFormFlags >> 21) & 1) != 0; }
inline void StopInteractingQuick(Actor *actor) {
    typedef void (*Fn)(Actor *);
    (*reinterpret_cast<Fn **>(actor))[246](actor);
}

// Each getter takes the object first and returns the address of the handle written to its second argument.
extern ActorHandle *FUN_140f53000(DialoguePackage *, ActorHandle *);
// GetIdleTarget writes directly into the caller's idle handle.
extern ObjectRefHandle *FUN_140e2a230(AIProcess *, ObjectRefHandle *);
// GetCurrentPackageTarget returns the handle buffer passed after the actor.
extern ObjectRefHandle *FUN_140d7f750(Actor *, ObjectRefHandle *);
// GetTargReference returns a handle in caller storage before the const lookup.
class PackageTarget {
  public:
    ObjectRefHandle FUN_14072a210() const;
};

class BSTArrayIteratorBase {
  public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T *pCurrent;
    explicit BSTArrayIterator(T *p) : pCurrent(p) {}
    T &operator*() const { return *pCurrent; }
    BSTArrayIterator &operator++() {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};

template <class T> struct TargetArray : BSTArray<T, BSTArrayHeapAllocator> {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
    T &operator[](unsigned int auiIndex) { return static_cast<T *>(data)[auiIndex]; }
};

class BSAutoReadLock {
  public:
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock *pLock;
};

struct FollowerInfo {
    ActorHandle hActor;
    float fFollowDistance;
};

class ExtraFollower {
  public:
    char extraData[0x18];
    TargetArray<FollowerInfo> Followers;
};

class ExtraDataList {
  public:
    char listStorage[0x20];
    BSReadWriteLock Lock;
    BSReadWriteLock *QLock() { return &Lock; }
};

extern ExtraFollower *FUN_1400891b0(ExtraDataList *self);

class TESPackage {
  public:
    char packageHeader[0x24];
    unsigned char ucPackType;
    char packageSettings[0x38 - 0x25];
    PackageLocation *pLocation;
    PackageTarget *pTarget;
};

class DialoguePackage : public TESPackage {};
extern Actor *DAT_145aa4388;
// The process level is compared as a signed integer.
extern int FUN_140db8920(const Actor *self);
extern void FUN_140e3a3a0(AIProcess *self, const TESObjectREFR *apRef);
extern void FUN_140e39bb0(AIProcess *self, Actor *apActor);
extern TESPackage *FUN_140e72bb0(AIProcess *self);
extern ActorPackage *FUN_140e72d30(AIProcess *self);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern TESPackage *FUN_140da8e60(const Actor *self);
extern TESObjectREFR *FUN_140726700(const PackageLocation *self);
extern void FUN_140726850(PackageLocation *self, TESObjectREFR *apRef);
extern void FUN_14089df30(CombatController *self, Actor *apActor);
extern bool FUN_140da8e80(Actor *self);
extern bool FUN_140717cf0(TESPackage *self);
extern void FUN_140e2a670(AIProcess *self, Actor &arActor);
extern void FUN_140e72c50(AIProcess *self, Actor &arActor);
extern void FUN_140e3b320(AIProcess *self, bool abFlag);
extern void FUN_140e3cc70(AIProcess *self);
extern void FUN_140e2b400(AIProcess *self, TESObjectREFR *apRef);

inline void ClearPackageLocation(TESPackage *apPackage, TESObjectREFR *apRef) {
    if (apPackage && apPackage->pLocation && FUN_140726700(apPackage->pLocation) == apRef)
        FUN_140726850(apPackage->pLocation, 0);
}

inline void EndTargetedPackage(Actor *apActor, AIProcess *apProcess) {
    if (FUN_140da8e80(apActor)) {
        StopInteractingQuick(apActor);
    } else if (FUN_140717cf0(FUN_140da8e60(apActor))) {
        FUN_140d892e0(apActor, false);
    } else {
        FUN_140e2a670(apProcess, *apActor);
        FUN_140e72c50(apProcess, *apActor);
    }
}

class ProcessLists {
  public:
    void NullOutTargetRef(TESObjectREFR *apRef, bool abDeleted);

    char processState[0xa0];
    TargetArray<ActorHandle> *AllProcessArrays[4];
    char actorLists[0x168 - 0xc0];
    TargetArray<ObjectRefHandle> TempShouldMoveArray;
};

// src: PC_PDB_2019 0x140f07230
void ProcessLists::NullOutTargetRef(TESObjectREFR *apRef, bool abDeleted) {
    for (TargetArray<ActorHandle> *pArray : AllProcessArrays) {
        if (!pArray)
            continue;
        for (ActorHandle hactor : *pArray) {
            NiPointer<Actor> spactor;
            FUN_140023740(hactor, spactor);
            if (spactor && !IsDeleted(spactor)) {
                TargetArray<FollowerInfo> *pFollowers = 0;
                BSAutoReadLock lock(DAT_145aa4388->spExtraList.pPtr->QLock());
                unsigned int uiFollower = 0;
                ExtraFollower *pExtra = FUN_1400891b0(spactor->spExtraList.pPtr);
                if (pExtra)
                    pFollowers = &pExtra->Followers;
                while (spactor) {
                    AIProcess *pProcess = spactor->pCurrentProcess;
                    if (!pProcess) {
                        spactor = nullptr;
                        continue;
                    }
                    if (FUN_140db8920(spactor) < 2) {
                        FUN_140e3a3a0(pProcess, apRef);
                        if (AsActor(apRef))
                            FUN_140e39bb0(pProcess, static_cast<Actor *>(apRef));
                        TESPackage *pRunOnce = FUN_140e72bb0(pProcess);
                        if (pRunOnce) {
                            ActorPackage *pRunning = FUN_140e72d30(pProcess);
                            if (pRunning) {
                                RefTarget sppactarget(pRunning->hTarget);
                                if (sppactarget == apRef)
                                    FUN_140d892e0(spactor, false);
                            } else if (pRunOnce->ucPackType == 0x1c) {
                                ActorHandle hDialogue;
                                ActorTarget sptargetactor(
                                    *FUN_140f53000(static_cast<DialoguePackage *>(pRunOnce), &hDialogue));
                                if (sptargetactor == apRef)
                                    StopInteractingQuick(spactor);
                            }
                        }
                    }
                    if (abDeleted) {
                        ClearPackageLocation(FUN_140da8e60(spactor), apRef);
                        ClearPackageLocation(pProcess->CurrentPackage.pPackage, apRef);
                    }
                    if (spactor->pCombatController)
                        FUN_14089df30(spactor->pCombatController, static_cast<Actor *>(apRef));
                    ObjectRefHandle hIdle;
                    RefTarget spidletarget(*FUN_140e2a230(pProcess, &hIdle));
                    TESPackage *pRunOnce = FUN_140e72bb0(pProcess);
                    ObjectRefHandle hCurrent;
                    RefTarget sptarget(*FUN_140d7f750(spactor, &hCurrent));
                    bool bTargeted =
                        sptarget == apRef || (pRunOnce && pRunOnce->pTarget &&
                                              RefTarget(pRunOnce->pTarget->FUN_14072a210()) == apRef);
                    if (bTargeted)
                        EndTargetedPackage(spactor, pProcess);
                    if (pFollowers && uiFollower < pFollowers->size) {
                        spactor = GetFollower((*pFollowers)[uiFollower].hActor);
                        ++uiFollower;
                    } else {
                        spactor = nullptr;
                    }
                }
            }
        }
    }
    for (ObjectRefHandle href : TempShouldMoveArray) {
        unsigned int uiFollower = 0;
        NiPointer<TESObjectREFR> spref;
        FUN_14000ab60(href, spref);
        if (spref && !IsDeleted(spref)) {
            Actor *pActor = AsActor(spref);
            if (pActor) {
                BSAutoReadLock lock(pActor->spExtraList.pPtr->QLock());
                ExtraFollower *pExtra = FUN_1400891b0(pActor->spExtraList.pPtr);
                TargetArray<FollowerInfo> *pFollowers = pExtra ? &pExtra->Followers : 0;
                do {
                    AIProcess *pProcess = pActor->pCurrentProcess;
                    if (GetDialogueTarget(pActor->hDialogueItemTarget) == apRef) {
                        pActor->hDialogueItemTarget = DAT_1438cce04;
                        if (pProcess) {
                            FUN_140e3b320(pProcess, false);
                            FUN_140e3cc70(pProcess);
                        }
                    }
                    if (!pProcess)
                        break;
                    FUN_140e2b400(pProcess, apRef);
                    ClearPackageLocation(FUN_140da8e60(pActor), apRef);
                    ClearPackageLocation(pProcess->CurrentPackage.pPackage, apRef);
                    if (pActor->pCombatController)
                        FUN_14089df30(pActor->pCombatController, static_cast<Actor *>(apRef));
                    TESPackage *pRunOnce = FUN_140e72bb0(pProcess);
                    ObjectRefHandle hCurrent;
                    bool bTargeted = RefTarget(*FUN_140d7f750(pActor, &hCurrent)) == apRef ||
                                     (pRunOnce && pRunOnce->pTarget &&
                                      RefTarget(pRunOnce->pTarget->FUN_14072a210()) == apRef);
                    if (bTargeted)
                        EndTargetedPackage(pActor, pProcess);
                    if (!pFollowers || uiFollower >= pFollowers->size)
                        break;
                    pActor = GetFollower((*pFollowers)[uiFollower].hActor);
                    ++uiFollower;
                } while (pActor);
            }
        }
    }
}
