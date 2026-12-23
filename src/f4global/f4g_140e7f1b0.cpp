#include "f4_common.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "AITimer.h"
#include <intrin.h>

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* apObject);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

static __forceinline bool ResolveHandle(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    long iRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void IncRef(T* apObj)
    {
        _InterlockedIncrement(&reinterpret_cast<BSIntrusiveRefCounted*>(apObj)->iRefCount);
    }
    static void DecRef(T* apObj)
    {
        BSIntrusiveRefCounted* p = reinterpret_cast<BSIntrusiveRefCounted*>(apObj);
        if (_InterlockedDecrement(&p->iRefCount) == 0)
            p->DeleteThis(1);
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apObj) : pPtr(apObj)
    {
        if (pPtr)
            RefCount<T>::IncRef(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCount<T>::DecRef(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                RefCount<T>::IncRef(pNew);
            pPtr = pNew;
            if (pOld)
                RefCount<T>::DecRef(pOld);
        }
        return *this;
    }
    __forceinline BSTSmartPointer& operator=(T* apNew)
    {
        T* pOld = pPtr;
        if (pOld != apNew) {
            if (apNew)
                RefCount<T>::IncRef(apNew);
            pPtr = apNew;
            if (pOld)
                RefCount<T>::DecRef(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSPathingAvoidNode;
class BSPathingAvoidNodeArray : public BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>
{
public:
    long iRefCount; // 0x18
};

void FUN_1406d84d0(BSPathingAvoidNodeArray* apArray);

template <class T>
struct BSPathingAvoidNodeRefCount
{
    static void IncRef(T* apObj)
    {
        _InterlockedIncrement(&apObj->iRefCount);
    }
    static void DecRef(T* apObj)
    {
        FUN_1406d84d0(apObj);
    }
};

class MagicItem
{
public:
    bool IsLoaded();
    bool IsLoading();
    void Unload(bool abA);
    void Preload();
};

class MagicCaster
{
public:
    bool CastSpell(MagicItem* apSpell, TESObjectREFR* apTarget, bool abA);
};

class PackageTarget
{
    friend class AIProcess;
private:
    ObjectRefHandle GetTargReference() const;
};

class TESPackage : public TESForm
{
public:
    unsigned int GetLocationRadius(Actor* apActor);

    unsigned char pad_020[0x20];
    PackageTarget* pPackTarg; // 0x40
};

class FleePackage : public TESPackage
{
public:
    void UpdateAvoidedRefList(Actor& arActor);
    ObjectRefHandle FUN_140f54a20(const ObjectRefHandle& ahActor);
    bool FindTeleportDoor(Actor* apActor, TESObjectREFR* apAvoid);
    BSPathingAvoidNodeArray* CreateAvoidNodeArray();

    unsigned char pad_048[0xa4];
    float fFleeTimer;          // 0xec
    unsigned char pad_0f0[4];
    ObjectRefHandle hFleeDest; // 0xf4
    unsigned char pad_0f8[2];
    bool bFleeFailed;          // 0xfa
};

class IMovementParameters : public BSIntrusiveRefCounted
{
};

class Pathing;
class TESWorldSpace;

BSPathingLocation* FUN_140768570(Pathing* apPathing, BSPathingLocation* apOut, const Actor* apActor);
BSPathingLocation& FUN_1424891f0(BSPathingLocation* apDst, const BSPathingLocation* apSrc);
void FUN_1424891c0(BSPathingLocation* apLoc);

struct PathingLocationTemp : public BSPathingLocation
{
    ~PathingLocationTemp() { FUN_1424891c0(this); }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    void SetActorAvoidanceParametersAllActors();

    void SetStartLocation(const BSPathingLocation& arLoc)
    {
        unsigned char ucOld = StartLocation.uiClientData;
        FUN_1424891f0(&StartLocation, &arLoc);
        StartLocation.uiClientData = ucOld;
    }

    BSPathingLocation StartLocation;                                      // 0x10
    float fStartRadius;                                                   // 0x40
    unsigned char pad_044[0x3e];
    unsigned char ucFlags82;                                              // 0x82
    unsigned char pad_083[0x9];
    float fRadius;                                                        // 0x8c
    unsigned char pad_090[0x8];
    BSTSmartPointer<BSPathingAvoidNodeArray, BSPathingAvoidNodeRefCount> spAvoidNodes; // 0x98
    unsigned char pad_0a0[0x38];
    unsigned int uiFlagsD8;                                               // 0xd8
    unsigned char ucTraversalFlags;                                       // 0xdc
    unsigned char pad_0dd[0x23];
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spMovementParams; // 0x100
    unsigned char pad_108[0x38];
};

class PathingRequestFlee : public BSPathingRequest
{
public:
    PathingRequestFlee();
    static void* operator new(size_t auiSize);

    float fFleeDistance; // 0x140
};

void* FUN_1400030d0(size_t auiSize);
inline void* PathingRequestFlee::operator new(size_t auiSize)
{
    return FUN_1400030d0(auiSize);
}

struct MiddleHighProcessData
{
    unsigned char pad_000[0x3d0];
    MagicItem* pCurrentSpell; // 0x3d0
};

struct TESObjectCELL_Fields
{
    unsigned char pad_000[0x40];
    unsigned short sCellFlags; // 0x40
};

struct TESRace_Fields
{
    unsigned char pad_000[0x1a0];
    unsigned int uiFlags; // 0x1a0
};

extern Pathing* DAT_1458cd038;
extern ObjectRefHandle DAT_1438cce04;
extern float DAT_145b5b6d0;
extern float DAT_14371b780;
extern float DAT_143727488;
extern float DAT_143727470;
extern const float DAT_142c48d68;

float FUN_14040f6f0(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abA, bool abB, bool abC);
bool FUN_140daf7c0(Actor* apActor);
unsigned char FUN_140d71b70(const Actor* apActor);
void FUN_140daf5f0(Actor* apActor, BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount>& arOut);
void FUN_140dae680(Actor* apActor, const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>& arReq);
TESWorldSpace* FUN_14040f290(TESObjectREFR* apRef);

class AIProcess
{
public:
    TESPackage* FUN_140e2a710();
    void AddToProcedureIndexRunning(Actor* apActor, int aiAmount);
    bool SetupPathFinding(Actor* apActor, const NiPoint3& arLoc, TESObjectCELL* apCell, TESWorldSpace* apWorld);

    MagicItem* GetCurrentSpell() const { return pMiddleHigh ? pMiddleHigh->pCurrentSpell : 0; }
    void SetCurrentSpell(MagicItem* apSpell) { if (pMiddleHigh) pMiddleHigh->pCurrentSpell = apSpell; }

private:
    void ProcessFlee_MiddleHigh(Actor* apActor);

public:
    void* pMiddleLow;                   // 0x0
    MiddleHighProcessData* pMiddleHigh; // 0x8
    void* pHigh;                        // 0x10
    ActorPackage CurrentPackage;        // 0x18
    unsigned char pad_048[0x50];
    float fEssentialDownTimer;          // 0x98
};

static inline ObjectRefHandle CreateRefHandle(TESObjectREFR* apRef)
{
    if (!apRef || (apRef->m_uiRefCount & 0x3ff) != 0)
        return RefHandleManager::CreateHandle(apRef);
    return DAT_1438cce04;
}

static inline MagicCaster* GetMagicCaster(Actor* apActor, int aiSource)
{
    typedef MagicCaster* (__fastcall *Fn)(Actor*, int);
    return (*reinterpret_cast<Fn**>(apActor))[0x3e0 / 8](apActor, aiSource);
}

static inline int GetSitSleepState(Actor* apActor)
{
    ActorState* pState = reinterpret_cast<ActorState*>(reinterpret_cast<char*>(apActor) + 0x128);
    typedef int (__fastcall *Fn)(ActorState*);
    return (*reinterpret_cast<Fn**>(pState))[0x120 / 8](pState);
}

static inline float GetActorRadius(Actor* apActor)
{
    typedef float (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x638 / 8](apActor);
}

static inline void InitiateDoNothingPackage(Actor* apActor)
{
    typedef void (__fastcall *Fn)(Actor*);
    (*reinterpret_cast<Fn**>(apActor))[0x7c8 / 8](apActor);
}

// src: PC_PDB_2019 0x140e7f1b0
void AIProcess::ProcessFlee_MiddleHigh(Actor* apActor)
{
    FleePackage* pFleePack = dynamic_cast<FleePackage*>(FUN_140e2a710());
    if (GetCurrentSpell()) {
        if (GetCurrentSpell()->IsLoaded()) {
            MagicCaster* pCaster = GetMagicCaster(apActor, 4);
            if (pCaster)
                pCaster->CastSpell(GetCurrentSpell(), apActor, false);
            GetCurrentSpell()->Unload(false);
            SetCurrentSpell(0);
            goto spell_done;
        }
        if (!GetCurrentSpell()->IsLoading())
            GetCurrentSpell()->Preload();
    } else {
    spell_done:

    if (!pFleePack)
        return;

    pFleePack->UpdateAvoidedRefList(*apActor);
    if (!pFleePack->pPackTarg)
        return;
    if (pFleePack->pPackTarg->GetTargReference().iBits == 0)
        return;
    {
        NiPointer<TESObjectREFR> spTarg;
        ResolveHandle(pFleePack->pPackTarg->GetTargReference(), spTarg);
        if (!spTarg)
            return;
    }

    float fFleeTimer = pFleePack->fFleeTimer;
    ObjectRefHandle hActor = CreateRefHandle(apActor);
    NiPointer<TESObjectREFR> spactor;
    ResolveHandle(pFleePack->FUN_140f54a20(hActor), spactor);

    if (!spactor) {
        pFleePack->bFleeFailed = true;
        pFleePack->fFleeTimer += DAT_145b5b6d0;
        if (fFleeTimer >= DAT_14371b780)
            AddToProcedureIndexRunning(apActor, 1);
        return;
    }

    int iSitSleep = GetSitSleepState(apActor);
    if (iSitSleep == 3 || iSitSleep == 7) {
        InitiateDoNothingPackage(apActor);
    } else {
        TESObjectCELL* pCell = apActor->pParentCell;
        if (pCell) {
            pFleePack->fFleeTimer -= DAT_145b5b6d0;
            float fDistSq = FUN_14040f6f0(apActor, spactor, false, false, true);
            float fFleeDist = (reinterpret_cast<TESObjectCELL_Fields*>(pCell)->sCellFlags & 1) ? DAT_143727488 : DAT_143727470;
            if (!(fDistSq >= fFleeDist * fFleeDist) && FUN_140daf7c0(apActor)) {
                NiPointer<TESObjectREFR> spfleeDest;
                ObjectRefHandle hDest = pFleePack->hFleeDest;
                ResolveHandle(hDest, spfleeDest);
                if (fEssentialDownTimer > 0.0f)
                    fEssentialDownTimer -= DAT_145b5b6d0;
                if (!spfleeDest) {
                    pFleePack->FindTeleportDoor(apActor, spactor);
                    BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> spfleeRequest(new PathingRequestFlee());
                    spfleeRequest->ucTraversalFlags = FUN_140d71b70(apActor);
                    {
                        PathingLocationTemp kLoc;
                        spfleeRequest->SetStartLocation(*FUN_140768570(DAT_1458cd038, &kLoc, apActor));
                    }
                    {
                        PathingRequestFlee* pReq = spfleeRequest;
                        BSPathingLocation& rLoc = pReq->StartLocation;
                        pReq->fStartRadius = GetActorRadius(apActor);
                        rLoc.uiClientData &= 0xfd;
                        rLoc.uiClientData |= 1;
                    }
                    {
                        unsigned int uiRaceFlags = reinterpret_cast<TESRace_Fields*>(apActor->pRace)->uiFlags;
                        unsigned char ucBit = static_cast<unsigned char>(~(static_cast<unsigned char>(uiRaceFlags >> 20)));
                        spfleeRequest->uiFlagsD8 = (spfleeRequest->uiFlagsD8 & ~4u) | (((ucBit & 1u) | 2u) << 2);
                    }
                    {
                        PathingRequestFlee* pReq = spfleeRequest;
                        float fRadius = static_cast<float>(pFleePack->GetLocationRadius(apActor));
                        if (!(fRadius > 0.0f))
                            fRadius = DAT_142c48d68;
                        pReq->fRadius = fRadius;
                    }
                    {
                        BSTSmartPointer<BSPathingAvoidNodeArray, BSPathingAvoidNodeRefCount> spAvoid(pFleePack->CreateAvoidNodeArray());
                        spfleeRequest->spAvoidNodes = static_cast<BSPathingAvoidNodeArray*>(spAvoid);
                    }
                    spfleeRequest->fFleeDistance = 1000.0f;
                    spfleeRequest->ucFlags82 |= 2;
                    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> spparameters;
                    FUN_140daf5f0(apActor, spparameters);
                    spfleeRequest->spMovementParams = spparameters;
                    spfleeRequest->SetActorAvoidanceParametersAllActors();
                    FUN_140dae680(apActor, spfleeRequest);
                } else {
                    TESObjectREFR* pDest = spfleeDest;
                    TESObjectCELL* pDestCell = pDest->pParentCell;
                    if (!SetupPathFinding(apActor, pDest->data.Location, pDestCell, FUN_14040f290(pDest)))
                        return;
                }
                pFleePack->bFleeFailed = false;
                pFleePack->fFleeTimer *= 0.0f;
            }

            if (FUN_140daf7c0(apActor)) {
                pFleePack->bFleeFailed = true;
                pFleePack->fFleeTimer += DAT_145b5b6d0;
                if (fFleeTimer >= DAT_14371b780)
                    AddToProcedureIndexRunning(apActor, 1);
            }
        }
    }
    }
}
