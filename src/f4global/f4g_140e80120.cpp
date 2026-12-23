#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include "NiPointer.h"
#include <intrin.h>

class RefrInteraction
{
public:
    virtual ~RefrInteraction();
    long iRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    T* pPtr;
};

template <class T, class Allocator>
struct ArrayIterTraits
{
    static __forceinline T* getBegin(T* data, uint32_t size) { T* p = 0; if (size) p = data; return p; }
    template <class A> static __forceinline T* getEnd(A* a) { if (!a->size) return 0; return static_cast<T*>(a->data) + a->size; }
};
template <class T>
struct ArrayIterTraits<T, BSScrapArrayAllocator>
{
    static __forceinline T* getBegin(T* data, uint32_t size) { T* p = data; if (!size) p = 0; return p; }
    template <class A> static __forceinline T* getEnd(A* a) { if (!a->size) return 0; return static_cast<T*>(a->data) + a->size; }
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase
{
public:
    __forceinline BSTArrayT(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }
    __forceinline ~BSTArrayT()
    {
        if (Allocator::QBuffer()) {
            uint32_t n = size;
            T* p = static_cast<T*>(Allocator::data);
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }
    struct iterator
    {
        T* p;
        bool operator!=(const iterator& o) const { return p != o.p; }
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
    };
    iterator begin() { iterator it; it.p = ArrayIterTraits<T, Allocator>::getBegin(static_cast<T*>(Allocator::data), size); return it; }
    iterator end() { iterator it; it.p = ArrayIterTraits<T, Allocator>::getEnd(this); return it; }
};

class ExtraInteraction : public BSExtraData
{
public:
    BSTArrayT<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator> InteractionsA; // 0x18
};

class ExtraDataList;
class TESActorBase;
class TESNPC;
class TESPackage;
class CombatController;
class PlayerCharacter : public Actor {};

enum PROCESS_TYPE {};

struct CollectRidersFunctor
{
    BSTArrayT<NiPointer<Actor>, BSScrapArrayAllocator>* pRiderArray;
    unsigned int operator()(BSTSmartPointer<RefrInteraction> aspInteraction) const;
};

class AIProcess
{
public:
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apAlly);
    bool GetIgnoringCombat() const;
    void InitiateCombatInterruptOverridePackage_MiddleHigh(Actor& arActor, TESPackage& arPackage, TESObjectREFR* apTarget);
    void ClearMovementStopped();
private:
    bool EnterCombat_MiddleHigh(Actor* apActor, Actor* apTarget, Actor* apAlly);
    bool EnterCombat_Low(Actor* apActor, Actor* apTarget, Actor* apAlly);
    void ProcessCustom(Actor* apActor, bool abA, bool abB, float afValue);
public:
    void* pMiddleLow;                   // 0x0
    void* pMiddleHigh;                  // 0x8
    void* pHigh;                        // 0x10
    ActorPackage CurrentPackage;        // 0x18
    unsigned char pad_048[0x40];
    void* pAcquireObject;               // 0x88
    void* pSavedAcquireObject;          // 0x90
};

struct PackageTypeView
{
    unsigned char pad_000[0x24];
    unsigned char cType; // 0x24
};

extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;
extern int DAT_14371af10;
extern BSSpinLock DAT_1458d0658;

bool FUN_140e0f3d0(const Actor* apActor, NiPointer<Actor>& arRider);
bool FUN_140e0fe20(const Actor* apActor);
TESActorBase* FUN_140d702a0(const Actor* apActor);
TESPackage* FUN_1405b38f0(TESNPC* apNPC, Actor* apActor);
bool FUN_14089df50(const CombatController* apController, Actor* apTarget);
PROCESS_TYPE FUN_140d73dd0(const Actor* apActor);
int FUN_140efd190(PlayerCharacter* apPlayer);
bool FUN_140e23070(const ActorState* apState, unsigned short ausBits);
bool FUN_140d71ad0(const Actor* apActor);
bool FUN_140d71b00(const Actor* apActor);
bool FUN_140d719a0(const Actor* apActor);
bool FUN_140dfed60(Actor* apActor, Actor* apTarget, Actor* apAlly);
void FUN_140e378f0(AIProcess* apProcess, bool abFlag);
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char acType);
int FUN_140daa580(PlayerCharacter* apPlayer, Actor* apActor, int aiPriority);
void FUN_140efbc40(PlayerCharacter* apPlayer, Actor* apActor);

static inline void* Get3D(Actor* apActor)
{
    typedef void* (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x460 / 8](apActor);
}

static inline void StopDialogue(Actor* apActor)
{
    typedef void (__fastcall *Fn)(Actor*);
    (*reinterpret_cast<Fn**>(apActor))[0x7b0 / 8](apActor);
}

static inline bool IsInCombat(Actor* apActor)
{
    typedef bool (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x7f0 / 8](apActor);
}

struct EnterCombatFunctor
{
    EnterCombatFunctor(Actor*& arTarget, Actor*& arAlly) : rTarget(arTarget), rAlly(arAlly) {}
    void operator()(const NiPointer<Actor>& arRider) const
    {
        Actor* pRider = arRider;
        if (pRider->pCurrentProcess)
            pRider->pCurrentProcess->EnterCombat(pRider, rTarget, rAlly);
    }
    Actor*& rTarget;
    Actor*& rAlly;
};

// src: PC_PDB_2019 0x140e80120
bool AIProcess::EnterCombat_MiddleHigh(Actor* apActor, Actor* apTarget, Actor* apAlly)
{
    if (!apActor)
        return false;
    unsigned int uiLifeState = apActor->nLifeState;
    if (uiLifeState == 6 || uiLifeState == 3)
        return false;

    bool bStarted = false;
    NiPointer<Actor> sprider;
    if (FUN_140e0f3d0(apActor, sprider) && sprider && sprider != DAT_1459d6fd0 && !FUN_140e0fe20(sprider)) {
        if (sprider->pCurrentProcess)
            bStarted = sprider->pCurrentProcess->EnterCombat(sprider, apTarget, apAlly);
    } else {
        bool bInterrupt = false;
        TESActorBase* pBase = FUN_140d702a0(apActor);
        if (pBase && !GetIgnoringCombat() && (!pHigh || Get3D(apActor))) {
            TESPackage* pPackage = FUN_1405b38f0(reinterpret_cast<TESNPC*>(pBase), apActor);
            if (pPackage && pPackage != CurrentPackage.pPackage) {
                InitiateCombatInterruptOverridePackage_MiddleHigh(*apActor, *pPackage, apTarget);
                bInterrupt = true;
            }
        }

        if (apTarget || apAlly) {
            if (apTarget) {
                PROCESS_TYPE eType = FUN_140d73dd0(apActor);
                if (FUN_140d73dd0(apTarget) != eType && !Get3D(apActor))
                    return EnterCombat_Low(apActor, apTarget, apAlly);
            }

            if (apActor->pCombatController && apTarget && !apAlly && FUN_14089df50(apActor->pCombatController, apTarget))
                return true;

            PlayerCharacter* pPlayer = DAT_145aa4388;
            if (apTarget == pPlayer) {
                int iMax = DAT_14371af10;
                if (FUN_140efd190(pPlayer) >= iMax)
                    return false;
            }

            if (apTarget) {
                bool bSwimming = FUN_140e23070(apTarget, 0x400);
                if (!FUN_140d71ad0(apActor) && !FUN_140d71b00(apActor) && bSwimming)
                    return false;
                if (FUN_140d719a0(apActor) && !bSwimming)
                    return false;
            }

            ClearMovementStopped();
            bool bWasInCombat = apActor->pCombatController != 0;
            if (!bWasInCombat) {
                StopDialogue(apActor);
                pSavedAcquireObject = pAcquireObject;
                pAcquireObject = 0;
            }
            bStarted = FUN_140dfed60(apActor, apTarget, apAlly);
            if (!bWasInCombat && !GetIgnoringCombat()) {
                FUN_140e378f0(this, false);
                if ((bool)((apActor->uiFlags >> 1) & 1)) {
                    ExtraInteraction* pExtra = static_cast<ExtraInteraction*>(FUN_1400436a0(apActor->spExtraList.pPtr, 0xa9));
                    if (pExtra) {
                        BSTArrayT<NiPointer<Actor>, BSScrapArrayAllocator> riderArray(pExtra->InteractionsA.size);
                        CollectRidersFunctor kFunctor;
                        kFunctor.pRiderArray = &riderArray;
                        DAT_1458d0658.Lock(0);
                        typedef BSTArrayT<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::iterator IIt;
                        IIt it = pExtra->InteractionsA.begin();
                        IIt* pIt = &it;
                        IIt e = pExtra->InteractionsA.end();
                        for (; *pIt != e; ++*pIt) {
                            if (kFunctor(**pIt) != 1)
                                break;
                        }
                        DAT_1458d0658.Unlock();
                        EnterCombatFunctor kEnter(apTarget, apAlly);
                        typedef BSTArrayT<NiPointer<Actor>, BSScrapArrayAllocator>::iterator RIt;
                        RIt rit = riderArray.begin();
                        RIt* pRit = &rit;
                        RIt re = riderArray.end();
                        for (; *pRit != re; ++*pRit)
                            kEnter(**pRit);
                    }
                }
            }

            if (bStarted && bInterrupt) {
                TESPackage* pPackage = CurrentPackage.pPackage;
                if (pPackage && reinterpret_cast<PackageTypeView*>(pPackage)->cType == 0x12)
                    ProcessCustom(apActor, true, false, 0.0f);
            }

            if (apTarget == DAT_145aa4388 && IsInCombat(apActor) && FUN_140daa580(DAT_145aa4388, apActor, 3) > 0)
                FUN_140efbc40(DAT_145aa4388, apActor);
        }
    }

    return bStarted;
}
