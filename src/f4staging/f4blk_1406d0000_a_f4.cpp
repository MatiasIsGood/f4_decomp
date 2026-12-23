// src/f4staging/f4blk_1406d0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"

// @f4 0x1406da1b0
namespace f4m_1406da1b0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406da1b0
{
    UnkArray_1406da1b0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406da1b0
{
    UnkList_1406da1b0() { unk18 = false; }

    UnkArray_1406da1b0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406da1b0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureFlightGrab : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureFlightGrab();
};

BGSProcedureBase* FUN_1406da1b0()
{
    return new BGSProcedureFlightGrab();
}
}   // namespace f4m_1406da1b0

// @f4 0x1406da600
namespace f4m_1406da600 {
class TESObjectREFR;
class TESPackage;
class Actor;
class HandleManager;

template <uint32_t IndexBits = 21, uint32_t AgeBits = 5>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const {
        return m_pObject;
    }

    T* m_pObject;
};

struct HandleEntry {
    volatile uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOutPtr) {
        uint32_t uiRaw = arHandle.uiHandle;
        if (!uiRaw) {
            arOutPtr = 0;
            return false;
        }
        uint32_t uiIndex = uiRaw & 0x1fffffu;
        uint32_t uiAge = uiRaw & 0x3e00000u;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        T* pObj = static_cast<T*>(rEntry.pObject);
        arOutPtr = pObj;
        if (pObj) {
            uint32_t uiCurFlags = rEntry.uiFlags;
            if ((uiCurFlags & 0x3e00000u) != uiAge || (uiCurFlags & 0x4000000u) == 0) {
                arOutPtr = 0;
                arHandle.uiHandle = 0;
                return false;
            }
            if ((pObj->m_uiRefCount & 0x3ff) == 0) {
                arOutPtr = 0;
                return false;
            }
            return true;
        }
        arHandle.uiHandle = 0;
        return false;
    }

    static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOutPtr) {
        uint32_t uiRaw = arHandle.uiHandle;
        if (!uiRaw) {
            arOutPtr = 0;
            return false;
        }
        uint32_t uiIndex = uiRaw & 0x1fffffu;
        uint32_t uiAge = uiRaw & 0x3e00000u;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        T* pObj = static_cast<T*>(rEntry.pObject);
        arOutPtr = pObj;
        if (pObj) {
            uint32_t uiCurFlags = rEntry.uiFlags;
            if ((uiCurFlags & 0x3e00000u) != uiAge || (uiCurFlags & 0x4000000u) == 0) {
                arOutPtr = 0;
                return false;
            }
            if ((pObj->m_uiRefCount & 0x3ff) == 0) {
                arOutPtr = 0;
                return false;
            }
            return true;
        }
        return false;
    }
};

class AIProcess;
void FUN_140e2a2f0(AIProcess* apProcess, BSPointerHandle<TESObjectREFR> ahTarget);

struct ActorBodyBlock {
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
    uint64_t f40, f48, f50, f58, f60, f68, f70, f78;
};

class Actor : public TESObjectREFR {
public:
    ActorBodyBlock block030;
    ActorBodyBlock block0B0;
    ActorBodyBlock block130;
    ActorBodyBlock block1B0;
    ActorBodyBlock block230;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    AIProcess* pCurrentProcess;
};

class IPackageData {
public:
    virtual ~IPackageData();
};

class BGSProcedureTargetContext {
public:
    Actor* pActor;
    void* pContextData;
};

class BGSProcedureTargetBase {
public:
    virtual ~BGSProcedureTargetBase();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual BSPointerHandle<TESObjectREFR> GetTargetHandle(const BGSProcedureTargetContext& arContext) const;
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual bool HasMoreTargets() const;
    virtual void AdvanceTarget();
};

class BGSProcedureDataTarget : public BGSProcedureTargetBase, public IPackageData {
public:
};

struct BGSProcedureDataBool {
    void* vtable;
    bool bFlag0 : 1;
    bool bValue : 1;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState {
public:
    BSPointerHandle<TESObjectREFR> hTarget;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    bool bFlag68;
    bool bFlag69;
};

struct BGSProcessParams {
    Actor* pActor;
    void* pContextData;
    TESPackage* pPackage;
};

class BGSProcessContext {
public:
    void SetNodeFailed();

    TESPackage* GetPackage() const {
        return rParams.pPackage;
    }

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

void* FUN_1406c09e0(const void* apParamArray, uint32_t auiIndex, TESPackage* apPackage);

class BGSProcedureFollow {
public:
    virtual ~BGSProcedureFollow();
    virtual void InitExecState(BGSProcessContext& arContext) const;

    uint64_t paramsData[6];
};

// src: PC_PDB_2019 0x1406da600
void BGSProcedureFollow::InitExecState(BGSProcessContext& arContext) const {
    BGSProcedureFollowExecState& rExecState = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;

    IPackageData* pRawTarget = static_cast<IPackageData*>(FUN_1406c09e0(paramsData, 0, arContext.GetPackage()));
    BGSProcedureDataTarget* pTarget = static_cast<BGSProcedureDataTarget*>(pRawTarget);
    if (pTarget) {
        BGSProcedureTargetContext targContext;
        targContext.pContextData = arContext.rParams.pContextData;
        targContext.pActor = pActor;

        BSPointerHandle<TESObjectREFR> htarget = pTarget->GetTargetHandle(targContext);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptarget);

        while (!sptarget && pTarget->HasMoreTargets()) {
            pTarget->AdvanceTarget();
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                pTarget->GetTargetHandle(targContext),
                sptarget);
        }

        if (!sptarget) {
            arContext.SetNodeFailed();
            return;
        }

        rExecState.hTarget = htarget;
        if (pActor->pCurrentProcess) {
            FUN_140e2a2f0(pActor->pCurrentProcess, htarget);
        }

        BGSProcedureDataBool* pBool3 = static_cast<BGSProcedureDataBool*>(FUN_1406c09e0(paramsData, 3, arContext.GetPackage()));
        rExecState.bFlag69 = pBool3 ? pBool3->bValue : false;

        BGSProcedureDataBool* pBool5 = static_cast<BGSProcedureDataBool*>(FUN_1406c09e0(paramsData, 5, arContext.GetPackage()));
        rExecState.bFlag68 = pBool5 ? pBool5->bValue : false;
    } else {
        arContext.SetNodeFailed();
    }
}
}   // namespace f4m_1406da600

// @f4 0x1406da820
namespace f4m_1406da820 {
class HandleManager;
class Actor;
class TESQuest;
class IPackageData;
class BGSPackageDataList;

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle hUntyped;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game's unit sees this body; it keeps no pointer to arSmartPointerOut, so the caller keeps the resolved
    // pointer in a register across later calls. noalias states that here.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut);
};

// Package data the procedure reads: a bool keeps its value in bit 1 of the flags byte, a float at +0x10.
class IPackageData
{
public:
    virtual ~IPackageData();
    uint8_t ucFlags;     // 08
    uint8_t pad09[7];
};

class BGSPackageDataBool : public IPackageData
{
public:
    bool GetValue() const { return (ucFlags >> 1) & 1; }
};

class BGSPackageDataFloat : public IPackageData
{
public:
    float fValue;        // 10
};

class BGSProcessParams
{
public:
    Actor* pActor;                       // 00
    TESQuest* pQuest;                    // 08
    BGSPackageDataList* pPackageData;    // 10
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;               // 00
    IProcedureTreeExecState& rExecState;     // 08
    bool bNodeDone;                          // 10
    bool bNodeSucceeded;                     // 11
    bool bSuccessCompletesPackage;           // 12
};

class BGSProcedureFollowExecState : public IProcedureTreeExecState
{
public:
    void Process(BGSProcessContext& arContext, bool abMatchSpeed);

    BSPointerHandle<TESObjectREFR> hTarget;   // 08
    uint8_t pad0c[0x50];                      // 0c
    float fMinDistance;                       // 5c
    float fMaxDistance;                       // 60
};

void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apPackageData);

extern float DAT_14371c158;
extern float DAT_14371c1a0;

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void InitExecState(BGSProcessContext& arContext) const;   // 48

    template <class T> const T* GetParamL(unsigned int auiIndex, BGSPackageDataList* apList) const
    {
        return (const T*)PackageDataArray_GetAt_1406c09e0((void*)Parameters, auiIndex, apList);
    }

    uint8_t Parameters[0x20];   // 08
};

// src: PC_PDB_2019 0x1406da820
class BGSProcedureFollow : public BGSProcedureBase
{
public:
    virtual void Process(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406da820
void BGSProcedureFollow::Process(BGSProcessContext& arContext) const
{
    BGSProcedureFollowExecState& rExecState = static_cast<BGSProcedureFollowExecState&>(arContext.rExecState);

    const BGSPackageDataBool* pMatchSpeed = GetParamL<BGSPackageDataBool>(4, arContext.rParams.pPackageData);
    bool bMatchSpeed = pMatchSpeed ? pMatchSpeed->GetValue() : false;

    float fMin = DAT_14371c158;
    const BGSPackageDataFloat* pMin = GetParamL<BGSPackageDataFloat>(1, arContext.rParams.pPackageData);
    if (pMin)
        fMin = pMin->fValue;
    rExecState.fMinDistance = fMin;

    float fMax = DAT_14371c1a0;
    const BGSPackageDataFloat* pMax = GetParamL<BGSPackageDataFloat>(2, arContext.rParams.pPackageData);
    if (pMax)
        fMax = pMax->fValue;
    rExecState.fMaxDistance = fMax;

    if (!(rExecState.fMaxDistance >= rExecState.fMinDistance))
    {
        float fTemp = rExecState.fMinDistance;
        rExecState.fMinDistance = rExecState.fMaxDistance;
        rExecState.fMaxDistance = fTemp;
    }

    NiPointer<TESObjectREFR> sptarget;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, sptarget);
    if (sptarget)
    {
        rExecState.Process(arContext, bMatchSpeed);
    }
    else
    {
        InitExecState(arContext);
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, sptarget);
        if (sptarget)
            rExecState.Process(arContext, bMatchSpeed);
    }
}
}   // namespace f4m_1406da820

// @f4 0x1406dac60
namespace f4m_1406dac60 {
class Actor;
class TESPackage;
class BGSPackageDataList;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandles;

class AIProcess {
public:
  void FUN_140e2a2f0(ObjectHandle ahRef);
};
class Actor {
public:
  char actorData[0x300];
  AIProcess *currentProcess;
};

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package) : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &);
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget();
  virtual void NextTarget();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

class IAIWorldLocation;
class BGSProcedureFollowToExecState {
public:
  void *vtable;
  ObjectHandle hTarget;
  const IAIWorldLocation *pLocation;
  char pad18[0x50];
  bool bFlag68;
  bool bFlag69;
  char pad6a[2];
  bool bProtectLeader;
};

struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureFollowToExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
  void SetNodeFailed();
};
class IPackageDataAIWorldLocationHandle;
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const;
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *AllocateLocation(BGSProcessContext &, unsigned, const IAIWorldLocation *&) const;
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.FUN_1406c09e0(index, context.Data());
    return pParam ? pParam->Boolean() : false;
  }
};

class BGSProcedureFollowTo : public BGSProcedureBase {
public:
  char pad[0x38 - 0x20];
  bool bProtectLeader;
  virtual void InitExecState(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x1406dac60
void BGSProcedureFollowTo::InitExecState(BGSProcessContext &arContext) const {
  BGSProcedureFollowToExecState *pState = arContext.state;
  Actor &actor = *arContext.package->actor;
  TargetData *pTarget = static_cast<TargetData *>(Parameters.FUN_1406c09e0(0, arContext.Data()));
  if (pTarget) {
    TargetContext targContext(actor, arContext.package->package);
    ObjectHandle htarget = pTarget->GetTarget(targContext);
    NiPointer<TESObjectREFR> sptarget;
    RefrHandles::GetSmartPointer(htarget, sptarget);
    while (!sptarget && pTarget->HasNextTarget()) {
      pTarget->NextTarget();
      RefrHandles::GetSmartPointer(pTarget->GetTarget(targContext), sptarget);
    }
    if (sptarget) {
      pState->hTarget = htarget;
      if (actor.currentProcess)
        actor.currentProcess->FUN_140e2a2f0(htarget);
      AllocateLocation(arContext, 1, pState->pLocation);
      pState->bFlag69 = GetBool(arContext, 4);
      pState->bFlag68 = GetBool(arContext, 6);
      pState->bProtectLeader = bProtectLeader;
    } else
      arContext.SetNodeFailed();
  } else
    arContext.SetNodeFailed();
}
}   // namespace f4m_1406dac60
