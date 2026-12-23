// src/f4staging/f4blk_1406c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1406c62d0
namespace f4m_1406c62d0 {
class TESBoundObject;
class BGSKeyword;
class TBO_InstanceData;
class BSPathingAvoidNodeArray;
class BSPathingRequest;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// Q14: the invalid handle value has no name in the symbol map
extern unsigned int DAT_1438cce04;

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(DAT_1438cce04) {}
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle;

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer);
};

class BSTEventSinkStub30 { public: virtual ~BSTEventSinkStub30(); };
class IAnimationGraphManagerHolderStub { public: virtual ~IAnimationGraphManagerHolderStub(); };
class IStub40 { public: virtual ~IStub40(); };
class IStub48 { public: virtual ~IStub48(); };
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkStub30, public IAnimationGraphManagerHolderStub, public IStub40, public IStub48, public IKeywordFormBase {
public:
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual void unk5f8();
    virtual bool unk600(bool abArg);

    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObjectToGet, int aiCount, bool abDefaultProcessingOnly, bool abFromScript, bool abLooping);
    unsigned int SetFirstFreeMarkerUsed(Actor& arActor, bool abUsed);
    bool IsFurniture() const;
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    char unk58[0xe0 - 0x58];
    TESBoundObject* pObjectReference;   // e0
};

class AIProcess {
public:
    void SetTargetActivated(bool abActivated);
};

class Actor : public TESObjectREFR {
public:
    virtual void unk608();
    virtual void unk610();
    virtual void unk618();
    virtual void unk620();
    virtual void unk628();
    virtual void unk630();
    virtual void unk638();
    virtual void unk640();
    virtual void unk648();
    virtual void unk650();
    virtual void unk658();
    virtual void unk660();
    virtual void unk668(TESObjectREFR* apFurniture, unsigned int auiMarker);

    bool SetPathfindingGoal(TESObjectREFR* apTarget, float afRadius, BSPathingAvoidNodeArray* apAvoid);
    void FUN_140dae8e0(BSTSmartPointer<BSPathingRequest>& arRequest);   // GetCurrentPathingSolution
    bool FUN_140daf7c0() const;   // IsPathingComplete
    int FUN_140db8920() const;   // GetProcessLevel

    char unkE8[0x300 - 0xe8];
    AIProcess* currentProcess;   // 300
};

class PlayerCharacter : public Actor {
public:
    bool IsSleepingorResting();
    void InterruptSleep();

    char unk308[0xdfc - 0x308];
    unsigned char cSleepFlags;   // dfc
};

// Q14: the player singleton has no name in the symbol map
extern PlayerCharacter* DAT_145aa4388;
// Q14: the default pathing radius
extern const float DAT_142c4b1f0;

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
void SwitchToPowerArmor(Actor& arActor, TESObjectREFR* apFurniture, bool abInstant);
void SwitchFromPowerArmorStart(Actor& arActor);

}

// PowerArmor::GetPipboyLightOverrideKeyword
BGSKeyword* FUN_1401e29d0();

// `anonymous namespace'::ShouldExitPowerArmor
bool FUN_1406c7250(Actor& arActor, ObjectRefHandle aTarget);

struct BGSProcessParams {
    Actor* pActor;       // 00
    void* pPackage;      // 08
};

struct TargetContext {
    TargetContext(Actor* apActor, void* apPackage) : pActor(apActor), pPackage(apPackage) {}

    Actor* pActor;       // 00
    void* pPackage;      // 08
};

class IProcedureTreeExecState;

class BGSProcessContext {
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;              // 00
    IProcedureTreeExecState& rExecState;    // 08
    bool bNodeDone;                         // 10
    bool bNodeSucceeded;                    // 11
    bool bSuccessCompletesPackage;          // 12
};

class IAITarget {
public:
    virtual ~IAITarget();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ObjectRefHandle GetTargetRef(const TargetContext& arContext) const;
    virtual TESBoundObject* GetTargetObject(const TargetContext& arContext) const;
    virtual int GetTargetType() const;
    virtual void unk38();
    virtual bool CanFindNewTarget() const;
    virtual void FindNewTarget();
};

class IAIWorldLocation {
public:
    virtual ~IAIWorldLocation();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual bool IsActorAtLocation(Actor* apActor) const;
};

static __forceinline ObjectRefHandle GetTarget(const IAITarget* apTarget, const TargetContext& arContext)
{
    if (apTarget)
        return apTarget->GetTargetRef(arContext);
    return ObjectRefHandle();
}

class BGSDeferredPathHelper {
public:
    void* unk00;
    void* unk08;
    void* unk10;
};

class BGSProcedureActivateExecState {
public:
    void ProcessLow(BGSProcessContext& arContext);
protected:
    void SetLocationFromTarget(BGSProcessContext& arContext);
public:

    void* vtbl00;                                   // 00
    void* vtbl08;                                   // 08
    void* vtbl10;                                   // 10
    BGSDeferredPathHelper DeferredPathHelper;       // 18
    IAITarget* pActivateItem;                       // 30
    TESBoundObject* pActivateObject;                // 38
    const IAIWorldLocation* pLocation;              // 40
    BSTSmartPointer<BSPathingRequest> spRequest;    // 48
    void* pCompletionInfo;                          // 50
    int iNumToActivate;                             // 58
    float fActivateAnimTimer;                       // 5c
    bool bActivateAnim;                             // 60
    bool bLocationIsExactForFurniture;              // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;          // 62
    bool bWalkingEnterFailed;                       // 63
    bool bFailedPathingToFurniture;                 // 64
};

// src: PC_PDB_2019 0x1406c62d0
void BGSProcedureActivateExecState::ProcessLow(BGSProcessContext& arContext)
{
    bool bDone = false;
    bool bFindNewTarget = false;
    bool bFailed = false;
    Actor* pActor = arContext.rParams.pActor;
    AIProcess* pProcess = pActor->currentProcess;
    if (iNumToActivate > 0) {
        if (pProcess) {
            TargetContext targContext(pActor, arContext.rParams.pPackage);
            ObjectRefHandle htarget = pActivateItem ? ObjectRefHandle(pActivateItem->GetTargetRef(targContext)) : ObjectRefHandle();
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptarget);
            if (sptarget) {
                if (FUN_1406c7250(*pActor, htarget)) {
                    PowerArmor::SwitchFromPowerArmorStart(*pActor);
                    iNumToActivate = 0;
                } else if (pLocation->IsActorAtLocation(pActor)) {
                    bool bInventory = sptarget->pObjectReference != pActivateObject;
                    int iCount = bInventory ? sptarget->GetInventoryObjectCount(pActivateObject) : 1;
                    int iNum = iNumToActivate;
                    if (iCount < iNum)
                        iNum = iCount;
                    bool bCanActivate = sptarget->unk600(false);
                    Actor* pTargetActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
                    if (pTargetActor) {
                        if (pActor == pTargetActor && pActivateItem->GetTargetType() == 0) {
                            int iLeft = iNumToActivate - iNum;
                            iNumToActivate = iLeft < 0 ? 0 : iLeft;
                            pProcess->SetTargetActivated(true);
                            if (iNumToActivate > 0)
                                bFindNewTarget = true;
                            else
                                bDone = true;
                        } else if (sptarget == DAT_145aa4388 && DAT_145aa4388->IsSleepingorResting() && !(DAT_145aa4388->cSleepFlags & 8)) {
                            DAT_145aa4388->InterruptSleep();
                        } else if (bInventory) {
                            if (bCanActivate) {
                                sptarget->ActivateRef(pActor, pActivateObject, iNum, false, false, false);
                                iNumToActivate -= iNum;
                            }
                        } else if (sptarget != DAT_145aa4388) {
                            bFindNewTarget = true;
                        }
                    } else {
                        if (sptarget->IsFurniture()) {
                            if (pActor->FUN_140db8920() <= 1) {
                                unsigned int uiMarker = sptarget->SetFirstFreeMarkerUsed(*pActor, true);
                                if (uiMarker != 0xffffffff)
                                    pActor->unk668(sptarget, uiMarker);
                            } else if (!PowerArmor::QActorInPowerArmor(*pActor) && !sptarget->IsDisabled()) {
                                BGSKeyword* pKeyword = FUN_1401e29d0();
                                if (static_cast<IKeywordFormBase*>(static_cast<TESObjectREFR*>(sptarget))->HasKeyword(pKeyword, 0))
                                    PowerArmor::SwitchToPowerArmor(*pActor, sptarget, false);
                            }
                        } else {
                            sptarget->ActivateRef(pActor, pActivateObject, iNum, false, false, false);
                        }
                        iNumToActivate -= iNum;
                        if (pActor->currentProcess)
                            pActor->currentProcess->SetTargetActivated(true);
                        if (iNumToActivate > 0)
                            bFindNewTarget = true;
                        else
                            bDone = true;
                    }
                } else if (pActor->FUN_140daf7c0()) {
                    if (!pActor->SetPathfindingGoal(sptarget, DAT_142c4b1f0, 0))
                        bFindNewTarget = true;
                    pActor->FUN_140dae8e0(spRequest);
                }
            } else {
                bFailed = true;
            }
        } else {
            bFailed = true;
        }
        if (!bDone && bFindNewTarget) {
            if (pActivateItem && pActivateItem->CanFindNewTarget()) {
                TargetContext targContext2(pActor, arContext.rParams.pPackage);
                pActivateItem->FindNewTarget();
                pActivateObject = pActivateItem->GetTargetObject(targContext2);
                SetLocationFromTarget(arContext);
            } else {
                arContext.SetNodeFailed();
            }
        }
    } else {
        bDone = true;
    }
    if (bDone)
        arContext.SetNodeSucceeded();
    else if (bFailed)
        arContext.SetNodeFailed();
}
}   // namespace f4m_1406c62d0

// @f4 0x1406c66b0
namespace f4m_1406c66b0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class HandleManager;
class TESObjectREFR;

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

class TESForm {
public:
  virtual ~TESForm();
  char pad8[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  float GetRadius() const;
};

class BSFixedString;
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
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
  virtual const BSFixedString &GetFactoryName() const;
};

template <class T> struct IBSTCreator {
  virtual ~IBSTCreator();
  virtual T *Create() const;
  virtual void Destroy(T *apObject) const;
};

class BSTSingletonImplicit;
template <class K, class V, int N, class S> class BSTFactoryManager {
public:
  const V *GetFactory(const K &arName);
};
typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16,
                          BSTSingletonImplicit>
    LocationFactoryManager;
extern LocationFactoryManager &FUN_140005480();

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius,
           float afHeight);
};

struct BGSProcessContextData {
  void *p0;
  void *p1;
  BGSProcessContextData(void *a0, void *a1) : p0(a0), p1(a1) {}
};
class BGSProcessContext {
public:
  BGSProcessContextData *pData;
};

class IAITarget {
public:
  virtual ~IAITarget();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual BSPointerHandle<TESObjectREFR>
  GetTargetRef(const BGSProcessContextData &arContext) const;
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual bool HasNextTarget() const;
  virtual void NextTarget();
};

class TESBoundObject;
extern float DAT_14371aa18;
extern float DAT_14371aa30;

class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};

class BGSProcedureActivateExecState : public IProcedureTreeExecState {
public:
  char pad8[0x28];
  IAITarget *pActivateItem;
  TESBoundObject *pActivateObject;
  const IAIWorldLocation *pLocation;
  void *spRequest;
  void *pCompletionInfo;
  int iNumToActivate;
  float fActivateAnimTimer;
  bool bActivateAnim;
  bool bLocationIsExactForFurniture;
  bool bCheckedIfCanMaintainSpeedAtGoal;
  bool bWalkingEnterFailed;
  bool bFailedPathingToFurniture;

protected:
  void SetLocationFromTarget(BGSProcessContext &arContext);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

// src: PC_PDB_2019 0x1406c66b0
void BGSProcedureActivateExecState::SetLocationFromTarget(
    BGSProcessContext &arContext) {
  MemoryContext memContext(0x70);
  BGSProcessContextData context(arContext.pData->p0, arContext.pData->p1);
  BSPointerHandle<TESObjectREFR> htarget =
      pActivateItem->GetTargetRef(context);
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(htarget, sptarget);
  while (!sptarget && pActivateItem->HasNextTarget()) {
    pActivateItem->NextTarget();
    htarget = pActivateItem->GetTargetRef(context);
    RefrHandles::GetSmartPointer(htarget, sptarget);
  }
  if (sptarget) {
    float fRadius = sptarget->GetRadius();
    float fLocRadius = DAT_14371aa18 + fRadius;
    float fLocHeight = DAT_14371aa30 + fRadius;
    const IAIWorldLocation *pOld = pLocation;
    if (pOld) {
      const IBSTCreator<IAIWorldLocation> *pFactory =
          FUN_140005480().GetFactory(
              pOld->GetFactoryName());
      if (pFactory)
        pFactory->Destroy(const_cast<IAIWorldLocation *>(pOld));
    }
    pLocation = BGSAIWorldLocationRefRadius::Allocate(sptarget, fLocRadius,
                                                      fLocHeight);
    bLocationIsExactForFurniture = false;
  }
}
}   // namespace f4m_1406c66b0

// @f4 0x1406c6880
namespace f4m_1406c6880 {
class TESObjectREFR;
class TESBoundObject;
class TESQuest;
class IAIWorldLocation;
class AIWorldLocationContext;
class BGSPackageDataList;
class Actor;

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t context) : previousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previousContext; }

private:
    uint32_t previousContext;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle
{
    uint32_t bits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
extern const ObjectRefHandle DAT_1438cce04;

class AIProcess
{
public:
    void SetTarget(Actor* actor, ObjectRefHandle target);
    void ClearActionHeadTrackTarget(Actor* actor, bool clearImmediately);
};

class Actor
{
public:
    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }

private:
    char actorData[0x300];
    AIProcess* pCurrentProcess;
};

class BGSProcessParams
{
public:
    Actor& rActor;
    TESQuest* pQuest;
    BGSPackageDataList& rPackageData;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    void SetNodeSucceeded();
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class AITargetContext
{
public:
    Actor& rActor;
    TESQuest* pQuest;
};

class IPackageData
{
public:
    virtual ~IPackageData();
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
    virtual const IAIWorldLocation* AllocateLocation(AIWorldLocationContext&) const = 0;
    virtual void ReleaseLocation(const IAIWorldLocation*) const = 0;
    virtual bool IsRefAtLocation(AIWorldLocationContext&, TESObjectREFR*) const = 0;
};

class IAITarget : public IAIWorldLocationHandle, public IPackageData
{
public:
    virtual ObjectRefHandle GetRef(AITargetContext&) const = 0;
    virtual TESBoundObject* GetObjectA(AITargetContext&) const = 0;
    virtual int GetTargetType() const = 0;
    virtual bool IsValidTarget(AITargetContext&, const TESObjectREFR&) const = 0;
    virtual bool HasNext() const = 0;
    virtual void Next() = 0;
};

class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
protected:
    void AdvanceToNextTargetOrSetProcedureComplete(BGSProcessContext& context);
    void SetLocationFromTarget(BGSProcessContext& context);

private:
    char procedureState[0x30 - sizeof(IProcedureTreeExecState)];
    IAITarget* pTarget;
    TESBoundObject* pTargetObject;
    const IAIWorldLocation* pLocation;
    char activationState[0x10];
    int remainingCount;
    int activationCount;
    bool bActivationPending;
};

// src: PC_PDB_2019 0x1406c6880
void BGSProcedureActivateExecState::AdvanceToNextTargetOrSetProcedureComplete(BGSProcessContext& context)
{
    ScopedMemoryContext memoryContext(0x70);
    const bool needsMoreActivations = remainingCount > 0;
    Actor& actor = context.rParams.rActor;
    AIProcess* process = actor.GetCurrentProcess();
    if (needsMoreActivations && pTarget->HasNext()) {
        TESQuest* quest = context.rParams.pQuest;
        AITargetContext targetContext = { actor, quest };
        pTarget->Next();
        pTargetObject = pTarget->GetObjectA(targetContext);
        process->SetTarget(&actor, pTarget->GetRef(targetContext));
        SetLocationFromTarget(context);
    } else {
        bActivationPending = false;
        process->ClearActionHeadTrackTarget(&actor, true);
        process->SetTarget(&actor, DAT_1438cce04);
        if (needsMoreActivations)
            context.SetNodeFailed();
        else
            context.SetNodeSucceeded();
    }
}
}   // namespace f4m_1406c6880

// @f4 0x1406c69b0
#pragma push_macro("V1")
#pragma push_macro("V16")
#pragma push_macro("V4")
namespace f4m_1406c69b0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() { this->value = 0; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->DecRef();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

class NiAVObject;
class AIProcess {
public:
  void SetTargetActivated(bool abFlag) throw();
};

class TESBoundObject {
public:
  virtual ~TESBoundObject() throw();
  char pad08[0x12];
  unsigned char formType;
};

#define V1(n) virtual void n() throw();
#define V4(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3)
#define V16(n) V4(n##0) V4(n##1) V4(n##2) V4(n##3)

class TESForm {
public:
  virtual ~TESForm() throw();
  V16(a0) V16(a1) V16(a2) V16(a3) V16(a4) V16(a5) V16(a6) V16(a7)
  V4(b0) V4(b1) V1(c0) V1(c1) V1(c2)
  virtual NiAVObject *GetCurrent3D() const throw();
  char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xe0 - 0x30];
  TESBoundObject *baseObject;
  unsigned int GetInventoryObjectCount(const TESBoundObject *apObject) const throw();
  bool ActivateRef(TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount,
                   bool abDefaultProcessingOnly, bool abFromScript, bool abLooping) throw();
};

enum ENUM_FORM_ID {};

class Actor : public TESObjectREFR {
public:
  char padE8[0x300 - 0xe8];
  AIProcess *currentProcess;
  void QueueAttachDogObject(ENUM_FORM_ID aeType, NiAVObject *apObject, TESBoundObject *apBound) throw();
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
struct ScopedMemoryContext {
  unsigned int saved;
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
};

extern void FUN_140003110(void *apPtr) throw();

enum BSEventNotifyControl { BSEVENT_CONTINUE, BSEVENT_STOP };
template <class Event> class BSTEventSource;
template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw();
  virtual BSEventNotifyControl ProcessEvent(const Event &arEvent, BSTEventSource<Event> *apSource) = 0;
};

struct TESFurnitureEvent;
namespace AttachReference {
struct Event {
  TESObjectREFR *pRef;
};
}
extern void FUN_140d6df30(BSTEventSink<AttachReference::Event> *apSink) throw();

class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState() throw();
};
template <class T, class Base> class BGSTypedItem : public Base {};

class BGSProcedureActivateExecState
    : public BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>,
      public BSTEventSink<AttachReference::Event>,
      public BSTEventSink<TESFurnitureEvent> {
public:
  struct ActivationCompletionInfo {
    ObjectRefHandle hActor;
    ObjectRefHandle hTarget;
    static void operator delete(void *p) throw() { FUN_140003110(p); }
  };
  char DeferredPathHelper[0x18];
  void *pActivateItem;
  TESBoundObject *pActivateObject;
  const void *pLocation;
  void *spRequest;
  ActivationCompletionInfo *pCompletionInfo;
  int iNumToActivate;
  float fActivateAnimTimer;
  bool bActivateAnim;
  bool bLocationIsExactForFurniture;
  bool bCheckedIfCanMaintainSpeedAtGoal;
  bool bWalkingEnterFailed;
  bool bFailedPathingToFurniture;

protected:
  virtual BSEventNotifyControl ProcessEvent(const AttachReference::Event &arEvent,
                                            BSTEventSource<AttachReference::Event> *);
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleManager;

// src: PC_PDB_2019 0x1406c69b0
BSEventNotifyControl BGSProcedureActivateExecState::ProcessEvent(const AttachReference::Event &arEvent,
                                                                 BSTEventSource<AttachReference::Event> *) {
  if (pCompletionInfo) {
    NiPointer<TESObjectREFR> spactor;
    RefHandleManager::GetSmartPointer(pCompletionInfo->hActor, spactor);
    if (spactor == arEvent.pRef) {
      NiPointer<TESObjectREFR> spref;
      RefHandleManager::GetSmartPointer(pCompletionInfo->hTarget, spref);
      if (spref) {
        Actor *pActor = static_cast<Actor *>(spactor.ptr);
        AIProcess *pProcess = pActor->currentProcess;
        NiAVObject *p3D = spref->GetCurrent3D();
        int iCount = spref->baseObject == pActivateObject ? 1 : spref->GetInventoryObjectCount(pActivateObject);
        int iNum = iCount < iNumToActivate ? iCount : iNumToActivate;
        if (p3D)
          pActor->QueueAttachDogObject((ENUM_FORM_ID)spref->baseObject->formType, p3D, spref->baseObject);
        spref->ActivateRef(pActor, 0, 1, false, false, false);
        iNumToActivate -= iNum;
        if (pProcess)
          pProcess->SetTargetActivated(true);
        ScopedMemoryContext scope(0x70);
        delete pCompletionInfo;
        pCompletionInfo = 0;
        FUN_140d6df30(this);
      }
    }
  }
  return BSEVENT_CONTINUE;
}
}   // namespace f4m_1406c69b0
#pragma pop_macro("V1")
#pragma pop_macro("V16")
#pragma pop_macro("V4")

// @f4 0x1406c6b90
namespace f4m_1406c6b90 {
class HandleManager;

// src: reasoned name (the memory context of the current thread; 0x70 is the context used here)
extern __declspec(thread) int32_t DAT_146a8c9c0;

// src: reasoned name (switches the thread's memory context for its scope and restores the previous one)
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(int32_t aiContext)
    {
        iPrevious = DAT_146a8c9c0;
        DAT_146a8c9c0 = aiContext;
    }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = iPrevious; }

    int32_t iPrevious;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl
{
    BSEVENT_CONTINUE = 0,
    BSEVENT_STOP = 1
};

// src: PC_PDB_2019 (TESFurnitureEvent; 0x18 bytes)
struct TESFurnitureEvent
{
    // src: PC_PDB_2019 (TESFurnitureEvent::FurnitureEventType)
    enum FurnitureEventType
    {
        ENTER = 0,
        EXIT = 1
    };

    NiPointer<TESObjectREFR> hActor;            // 00
    NiPointer<TESObjectREFR> hTargetFurniture;  // 08
    FurnitureEventType eType;                   // 10
};

template <class Event> class BSTEventSource;

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& arEvt, BSTEventSource<Event>* apSource) = 0;
};

namespace AttachReference
{
    struct Event;
}

// src: PC_PDB_2019 (IProcedureTreeExecState; its virtual functions are not needed here)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

// src: PC_PDB_2019 0x140435e80 (TESObjectREFR_Events::UnregisterForFurniture, a name not bound to its address yet)
void FUN_140435e80(BSTEventSink<TESFurnitureEvent>* apSink);

// src: PC_PDB_2019 (BGSDeferredPathHelper; 0x18 bytes, its members are not used here)
class BGSDeferredPathHelper
{
public:
    void* pData0;   // 00
    void* pData1;   // 08
    void* pData2;   // 10
};

// src: PC_PDB_2019 (BGSProcedureActivateExecState; 0x68 bytes, the members up to the activation count)
class BGSProcedureActivateExecState : public IProcedureTreeExecState,
    public BSTEventSink<AttachReference::Event>,
    public BSTEventSink<TESFurnitureEvent>
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        BSPointerHandle<TESObjectREFR> hActor;      // 00
        BSPointerHandle<TESObjectREFR> hFurniture;  // 04
    };

protected:
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent& arEvt, BSTEventSource<TESFurnitureEvent>*);

public:
    BGSDeferredPathHelper DeferredPathHelper;       // 18
    void* pActivateItem;                            // 30  IAITarget*
    void* pActivateObject;                          // 38  TESBoundObject*
    const void* pLocation;                          // 40  const IAIWorldLocation*
    void* spRequest;                                // 48  BSTSmartPointer<BSPathingRequest>
    ActivationCompletionInfo* pCompletionInfo;      // 50
    int32_t iNumToActivate;                         // 58
};

// src: PC_PDB_2019 0x1406c6b90
// When the actor of the activation enters the furniture it was sent to, the activation is complete: count it, stop
// listening for furniture events and free the completion record.
BSEventNotifyControl BGSProcedureActivateExecState::ProcessEvent(const TESFurnitureEvent& arEvt,
    BSTEventSource<TESFurnitureEvent>*)
{
    if (pCompletionInfo) {
        // Look the actor up and compare it with the one that used the furniture.
        // Q14: each lookup goes through an inline helper whose result is copied into the owning holder; one holder
        // with a destructor handed straight to GetSmartPointer reloads both pointers from the stack after the calls.
        BSScopedHandleRef<TESObjectREFR> spactor(LookupRefByHandle(pCompletionInfo->hActor));
        if (spactor == arEvt.hActor && arEvt.eType == TESFurnitureEvent::ENTER) {
            // The same for the furniture.
            BSScopedHandleRef<TESObjectREFR> sptarget(LookupRefByHandle(pCompletionInfo->hFurniture));
            if (sptarget == arEvt.hTargetFurniture) {
                --iNumToActivate;
                ScopedMemoryContext context(0x70);
                // Q14: the record is read into a local before the sink is unregistered; deleting the member after
                // the call reads it only then and keeps one saved register fewer.
                ActivationCompletionInfo* pInfo = pCompletionInfo;
                FUN_140435e80(this);
                pCompletionInfo = 0;
                delete pInfo;
            }
        }
    }
    return BSEVENT_CONTINUE;
}
}   // namespace f4m_1406c6b90
