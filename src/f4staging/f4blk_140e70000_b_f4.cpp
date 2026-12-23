// src/f4staging/f4blk_140e70000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "ActorPackage.h"
#include "TESForm.h"
#include "Actor.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e7b990
namespace f4m_140e7b990 {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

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
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandleManager;

static __forceinline bool ResolveRef(ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arOut)
{
    arOut.pObject = 0;
    return RefHandleManager::GetSmartPointer(arHandle, arOut);
}

static __forceinline bool ResolveActor(const ActorHandle& arHandle, NiPointer<Actor>& arOut)
{
    arOut.pObject = 0;
    return ActorHandleManager::GetSmartPointer(arHandle, arOut);
}

class TBO_InstanceData;
class TESFaction;
struct REFR_LOCK;
class TESBoundObject : public TESForm {};
class TESActorBase : public TESForm {};
class TESNPC : public TESActorBase {};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;

    long iRefCount;
};

template <class T>
struct ExtraDataSmartPtr
{
    ExtraDataSmartPtr(const ExtraDataSmartPtr& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->iRefCount);
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESValueForm
{
public:
    static int GetFormValue(const TESForm* apForm, const TBO_InstanceData* apInstance);
};

enum PACKAGE_OBJECT_TYPE
{
    POT_NONE = 0
};

struct ObjectstoAcquire
{
    ObjectstoAcquire(const ObjectstoAcquire& arOther)
        : hRef(arOther.hRef)
        , pObject(arOther.pObject)
        , iamount(arOther.iamount)
        , iWantValue(arOther.iWantValue)
        , spExtra(arOther.spExtra)
        , eType(arOther.eType)
        , bSteal(arOther.bSteal)
        , bKill(arOther.bKill)
    {}

    static void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0, false);
    }

    ObjectRefHandle hRef;               // 0x00
    TESBoundObject* pObject;            // 0x08
    int iamount;                        // 0x10
    int iWantValue;                     // 0x14
    ExtraDataSmartPtr<ExtraDataList> spExtra; // 0x18
    int eType;                          // 0x20
    bool bSteal;                        // 0x24
    bool bKill;                         // 0x25
};

struct EvaluateForAcquire_Results
{
    Actor* pActor;                                         // 0x00
    class AIProcess* pProcess;                             // 0x08
    PACKAGE_OBJECT_TYPE eFormType;                         // 0x10
    TESBoundObject* pObjecttoAcquire;                      // 0x18
    TESFaction* pFactionToAcquire;                         // 0x20
    BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> resultsA; // 0x28
};

class TESPackage : public TESForm
{
public:
    unsigned char pad_020[0x0a];
    unsigned short usFlags; // 0x2a
};

class ProcessLists
{
public:
    ActorHandle GetActorRefInHigh(TESNPC* apNPC, bool abFlag);
};

extern ProcessLists* DAT_1458cee98;
extern TESBoundObject* DAT_1459d6f60;

TESForm* FUN_14047ed20(const TESObjectREFR* apRef);
float FUN_14040f620(const TESObjectREFR* apRef, const TESObjectREFR* apOther, bool abA, bool abB);
unsigned int FUN_1403fa8d0(const TESObjectREFR* apRef);
bool FUN_140d7ee00(Actor* apActor, TESBoundObject* apObj, bool abA, bool abB, bool abC, bool abD);
bool FUN_140d90410(const Actor* apActor, TESBoundObject* apObj, PACKAGE_OBJECT_TYPE aeType, int aiCount, unsigned int auiFlags, PACKAGE_OBJECT_TYPE& aeOut);
REFR_LOCK* FUN_14047fee0(const TESObjectREFR* apRef);
void FUN_1403f4c10(TESObjectREFR* apRef, bool abFlag);

static inline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

static inline bool IsDead(TESObjectREFR* apRef, bool abNotEssential)
{
    typedef bool (__fastcall *Fn)(TESObjectREFR*, bool);
    return (*reinterpret_cast<Fn**>(apRef))[0x600 / 8](apRef, abNotEssential);
}

static inline bool IsPlayerTeammate(Actor* apActor)
{
    typedef bool (__fastcall *Fn)(Actor*);
    return (*reinterpret_cast<Fn**>(apActor))[0x7f0 / 8](apActor);
}

static __forceinline void AddTail(BSSimpleList<ObjectstoAcquire*>& arList, ObjectstoAcquire* apItem)
{
    BSSimpleList<ObjectstoAcquire*>* pTail = &arList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;
    if (pTail->m_item) {
        struct ListNode : BSSimpleList<ObjectstoAcquire*> {
            ListNode(ObjectstoAcquire* p) { m_item = p; m_pkNext = 0; }
            static void* operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
        };
        pTail->m_pkNext = new ListNode(apItem);
    } else {
        pTail->m_item = apItem;
    }
}

class AIProcess
{
public:
    TESPackage* FUN_140e2a710();

private:
    void EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results& arResults);
    void SortObjectListByType();
    void SortObjectListByDistance();

public:
    void* pMiddleLow;                           // 0x00
    void* pMiddleHigh;                          // 0x08
    void* pHigh;                                // 0x10
    ActorPackage CurrentPackage;                // 0x18
    unsigned char pad_048[0x20];
    BSSimpleList<ObjectstoAcquire*> ObjectList; // 0x68
};

// src: PC_PDB_2019 0x140e7b990
void AIProcess::EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results& arResults)
{
    TESPackage* pPackage = FUN_140e2a710();
    bool bAllowBuy;
    bool bAllowSteal;
    bool bAllowKill;
    if (pPackage) {
        unsigned short usFlags = pPackage->usFlags;
        bAllowBuy = ((usFlags >> 8) & 1) != 0;
        bAllowSteal = ((usFlags >> 10) & 1) != 0;
        bAllowKill = ((usFlags >> 9) & 1) != 0;
    } else {
        bAllowBuy = false;
        bAllowSteal = false;
        bAllowKill = false;
    }

    for (unsigned int i = 0; i < arResults.resultsA.size; ++i) {
        ObjectstoAcquire& rEntry = static_cast<ObjectstoAcquire*>(arResults.resultsA.data)[i];
        NiPointer<TESObjectREFR> spref;
        ResolveRef(rEntry.hRef, spref);
        TESBoundObject* pObj = rEntry.pObject;
        if (spref) {
            bool bAdd = true;
            bool bReady = false;
            if (!FUN_14047ed20(spref) && !AsActor(spref)) {
                rEntry.iWantValue = static_cast<int>(FUN_14040f620(arResults.pActor, spref, false, false));
                bReady = true;
            } else {
                TBO_InstanceData* pInst;
                if (rEntry.spExtra)
                    pInst = rEntry.spExtra->GetInstanceData();
                else
                    pInst = 0;
                int iValue = TESValueForm::GetFormValue(pObj, pInst);
                if (!IsDead(spref, false) && static_cast<int>(FUN_1403fa8d0(arResults.pActor)) >= iValue) {
                    Actor* pSeller = AsActor(spref);
                    if (!pSeller) {
                        TESNPC* pNPC = dynamic_cast<TESNPC*>(FUN_14047ed20(spref));
                        if (pNPC) {
                            NiPointer<Actor> spSeller;
                            ResolveActor(DAT_1458cee98->GetActorRefInHigh(pNPC, false), spSeller);
                            pSeller = spSeller;
                        }
                    }
                    if (pSeller && bAllowBuy && FUN_140d7ee00(pSeller, pObj, false, false, false, false)
                        && static_cast<int>(FUN_1403fa8d0(arResults.pActor)) >= iValue) {
                        if (!IsPlayerTeammate(arResults.pActor)) {
                            rEntry.eType = 3;
                            rEntry.iWantValue = static_cast<int>(FUN_14040f620(arResults.pActor, spref, false, false));
                            bReady = true;
                        } else {
                            bAdd = false;
                        }
                    }
                }
                if (!bReady) {
                    if (AsActor(spref) && IsDead(spref, false))
                        bAdd = true;
                    if (bAllowSteal || bAllowKill) {
                        if (!AsActor(spref)) {
                            if (rEntry.eType == 2) {
                                rEntry.eType = 5;
                                PACKAGE_OBJECT_TYPE eUseItem = POT_NONE;
                                if (!FUN_140d90410(arResults.pActor, DAT_1459d6f60, POT_NONE, 1, 0, eUseItem) && FUN_14047fee0(spref))
                                    bAdd = false;
                            } else {
                                rEntry.eType = 4;
                            }
                        } else if (bAllowSteal) {
                            if (!IsPlayerTeammate(arResults.pActor))
                                rEntry.eType = 5;
                            else
                                bAdd = false;
                        } else if (bAllowKill) {
                            if (!IsPlayerTeammate(arResults.pActor))
                                rEntry.eType = 6;
                            else
                                bAdd = false;
                        }
                        rEntry.bSteal = bAllowSteal;
                        rEntry.bKill = bAllowKill;
                        bReady = bAdd;
                    }
                }
            }

            if (bReady) {
                FUN_1403f4c10(spref, true);
                ObjectstoAcquire* pNew = new ObjectstoAcquire(rEntry);
                if (pNew)
                    AddTail(ObjectList, pNew);
            }
        }
    }

    SortObjectListByType();
    SortObjectListByDistance();
}
}   // namespace f4m_140e7b990

// @f4 0x140e7bea0
namespace f4m_140e7bea0 {
class Actor;
class TESForm;

class ActiveEffect {
public:
    void Dispel(bool force);
    char beforeMagicItem[0x48];
    TESForm* magicItem;
};

struct CommandedActorData {
    uint32_t actorHandle;
    ActiveEffect* effect;
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

struct CommandedActorSearch {
    CommandedActorData* weakest;
    const CommandedActorData& candidate;
    bool alreadyCommanded;
};

extern "C" void FUN_140e89d40(BSTArray<CommandedActorData>*, CommandedActorSearch*);

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }
private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModMaxCommandedActors = 0x44 };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

class BGSSaveLoadGame {
public:
    bool IsLoading() const { return ((flags >> 1) & 1) != 0; }
private:
    char beforeFlags[0x360];
    uint32_t flags;
};

extern BGSSaveLoadGame* DAT_145a73360;
extern "C" const uint32_t DAT_14372de98;
extern "C" const float DAT_142c4b1a0;

class MiddleHighProcessData {
public:
    char beforeCommandedActors[0x108];
    BSTArray<CommandedActorData> commandedActors;
};

class AIProcess {
    void AddCommandedActor(CommandedActorData&, Actor*);
    void RemoveCommandedActor(CommandedActorData&);
    char beforeMiddleHigh[8];
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e7bea0
void AIProcess::AddCommandedActor(CommandedActorData& actorData, Actor* commander)
{
    if (!middleHigh)
        return;

    CommandedActorSearch search = { nullptr, actorData, false };
    FUN_140e89d40(&middleHigh->commandedActors, &search);
    if (search.alreadyCommanded)
        return;

    if (!DAT_145a73360->IsLoading()) {
        float maximum = static_cast<float>(DAT_14372de98);
        BGSObjectInstance source(actorData.effect ? actorData.effect->magicItem : nullptr, nullptr);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModMaxCommandedActors, commander, &source, &maximum);
        const int whole = static_cast<int>(maximum);
        const float roundedMaximum = static_cast<float>(whole + (maximum - static_cast<float>(whole) >= DAT_142c4b1a0));
        int excess = middleHigh->commandedActors.size - static_cast<int>(roundedMaximum) + 1;
        if (excess > 0) {
            CommandedActorData* weakest = search.weakest;
            do {
                if (weakest) {
                    if (weakest->effect)
                        weakest->effect->Dispel(false);
                    RemoveCommandedActor(*weakest);
                }
                if (--excess) {
                    search.weakest = nullptr;
                    search.alreadyCommanded = false;
                    FUN_140e89d40(&middleHigh->commandedActors, &search);
                    weakest = search.weakest;
                }
            } while (excess > 0);
        }
    }
    middleHigh->commandedActors.Add(actorData);
}
}   // namespace f4m_140e7bea0
