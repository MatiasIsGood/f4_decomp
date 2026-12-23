// src/f4staging/f4blk_1406c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x1406c1780
namespace f4m_1406c1780 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406c1780
{
    UnkArray_1406c1780()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406c1780
{
    UnkList_1406c1780() { unk18 = false; }

    UnkArray_1406c1780 unk00;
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

    UnkList_1406c1780 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureDone : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureDone();
};

BGSProcedureBase* FUN_1406c1780()
{
    return new BGSProcedureDone();
}
}   // namespace f4m_1406c1780

// @f4 0x1406c1b60
namespace f4m_1406c1b60 {
class HandleManager;

// src: the handle reference count lives in a base at +0x20 of the reference.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (((_InterlockedExchangeAdd(&iRefCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }

    long iRefCount;
};

class TESObjectREFR
{
public:
    uint64_t uiFormData[4];
    BSHandleRefObject kHandleRef;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->kHandleRef.DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
     __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class Actor;

class BGSProcessParams
{
public:
    Actor& rActor;
    void* pTarget;
    void* pPackageParams;
};

class BGSProcessContext
{
public:
    void FUN_1407170e0();
    void SetNodeSucceeded() { FUN_1407170e0(); }
    void SetNodeFailed();

    BGSProcessParams& rParams;
    void* pExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class AITargetContext
{
public:
    AITargetContext() {}
    AITargetContext(Actor& arActor, void* apTarget) : pActor(&arActor), pTarget(apTarget) {}
    Actor* pActor;
    void* pTarget;
};

class IPackageData
{
public:
    virtual ~IPackageData();
};

class IAITarget
{
public:
    virtual ~IAITarget();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual bool HasNextTarget();
    virtual void NextTarget();
};

class BGSPackageDataTarget : public IAITarget, public IPackageData
{
};

class BGSPackageDataInt : public IPackageData
{
public:
    uint64_t uiFlags;
    int iValue;
};

class BGSPackageDataBool : public IPackageData
{
public:
    uint8_t : 1;
    uint8_t bValue : 1;
};

class BGSProcedureAcquireExecState
{
public:
    bool SetTargetIfValid(IAITarget& arTarget, AITargetContext& arContext, bool abA, bool abB, bool abC);

    void* pVTable;
    uint32_t uiCount;
    BSPointerHandle<TESObjectREFR> hAcquireRef;
    uint64_t uiData;
    TESObjectREFR* pAcquired;
};

class BGSProcedureBase
{
public:
    class ParameterArray
    {
    public:
        IPackageData* FUN_1406c09e0(uint32_t auiIndex, void* apParams) const;
        IPackageData* GetParam(uint32_t auiIndex, void* apParams) const { return FUN_1406c09e0(auiIndex, apParams); }

        uint64_t uiData[5];
    };

    virtual void InitExecState(BGSProcessContext& arContext) const;

    ParameterArray kParams;
};

class BGSProcedureAcquire : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406c1b60.
void BGSProcedureAcquire::InitExecState(BGSProcessContext& arContext) const
{
    BGSProcedureAcquireExecState& rExec = (BGSProcedureAcquireExecState&)*(BGSProcedureAcquireExecState*)arContext.pExecState;
    Actor& rActor = arContext.rParams.rActor;
    if (rExec.uiCount == 0x7fffffff) {
        uint32_t uiCount = 1;
        const BGSPackageDataInt* pCount = static_cast<const BGSPackageDataInt*>(kParams.GetParam(1, arContext.rParams.pPackageParams));
        if (pCount)
            uiCount = pCount->iValue;
        rExec.uiCount = uiCount;
    }
    if (rExec.uiCount > 0) {
        NiPointer<TESObjectREFR> spacquireRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExec.hAcquireRef, spacquireRef);
        if (!rExec.pAcquired || !spacquireRef) {
            IAITarget* pTarget = static_cast<BGSPackageDataTarget*>(kParams.GetParam(0, arContext.rParams.pPackageParams));
            bool bValid = false;
            if (pTarget) {
                AITargetContext targContext;
                targContext.pTarget = arContext.rParams.pTarget;
                targContext.pActor = &rActor;
                const BGSPackageDataBool* pA = static_cast<const BGSPackageDataBool*>(kParams.GetParam(2, arContext.rParams.pPackageParams));
                const BGSPackageDataBool* pB = static_cast<const BGSPackageDataBool*>(kParams.GetParam(3, arContext.rParams.pPackageParams));
                const BGSPackageDataBool* pC = static_cast<const BGSPackageDataBool*>(kParams.GetParam(4, arContext.rParams.pPackageParams));
                bool bA = pA ? pA->bValue : false;
                bool bB = pB ? pB->bValue : false;
                bool bC = pC ? pC->bValue : false;
                do {
                    bValid = rExec.SetTargetIfValid(*pTarget, targContext, bA, bB, bC);
                    if (bValid)
                        break;
                } while (pTarget->HasNextTarget() ? (pTarget->NextTarget(), true) : false);
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExec.hAcquireRef, spacquireRef);
                if (!bValid || !rExec.pAcquired || !spacquireRef)
                    arContext.SetNodeFailed();
            } else {
                arContext.SetNodeFailed();
            }
        }
    } else {
        arContext.SetNodeSucceeded();
    }
}
}   // namespace f4m_1406c1b60

// @f4 0x1406c1f20
namespace f4m_1406c1f20 {
class Actor;
class AIProcess;
class HandleManager;
class IProcedureTreeExecState;
class TESObjectREFR;

template <class Base, int N>
struct VTableTag {};

template <class Base, int N>
class VTablePad : public VTablePad<Base, N - 1>
{
public:
    virtual void PadSlot(VTableTag<Base, N>*);
};

template <class Base>
class VTablePad<Base, 0> : public Base
{
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
        {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int UI_BITS, unsigned int UI_AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class HandleT = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    HandleT handle;
};

template <class T, class ManagerT>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arPointer);
};

class TESObjectREFRBase : public VTablePad<TESForm, 118>, public BSHandleRefObject
{
};

class TESObjectREFR : public TESObjectREFRBase
{
public:
    virtual bool IsDead(bool abNotEssential) const;

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }
};

class ScopedTargetRef
{
public:
    ScopedTargetRef(TESObjectREFR* apTarget) : m_pObject(apTarget) {}
    ~ScopedTargetRef()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    TESObjectREFR* m_pObject;
};

class ActorStateBase
{
public:
    virtual ~ActorStateBase();
};

class ActorState : public VTablePad<ActorStateBase, 35>
{
public:
    virtual uint32_t GetSitSleepState() const;
};

class Actor : public VTablePad<TESObjectREFR, 56>
{
public:
    virtual void StandUp();

    bool IsInSittingSleepingState(bool abIncludeWantTo);

    uint64_t unk30[31];
    ActorState actorState;
    uint64_t unk130[58];
    AIProcess* pCurrentProcess;
};

class AIProcess
{
public:
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apCombatTarget);
};

void* FUN_140e2a710(AIProcess* apProcess);
void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apPackageData);

class BGSProcessParams
{
public:
    Actor* pActor;
    uint64_t unk08;
    void* pPackageData;

    void* GetPackageData() const { return pPackageData; }
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureAcquireExecState : public IProcedureTreeExecState
{
public:
    uint32_t unk08;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    uint32_t eAcquireType;
    uint32_t unk14;
    uint64_t pTargetObj;
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSPackageDataBool
{
public:
    void* vtbl;
    uint64_t uiFlags;

    bool GetBool() const
    {
        return (uiFlags & 2) != 0;
    }
};

class BGSProcedureAcquire
{
public:
    virtual ~BGSProcedureAcquire();

protected:
    void ProcessHigh(BGSProcessContext& arContext) const;
    void SubProcessActivate(BGSProcessContext& arContext) const;
    void SubProcessSneakAndActivate(BGSProcessContext& arContext) const;
    void SubProcedureComplete(BGSProcessContext& arContext, bool abSuccess) const;

    uint8_t paramArray[48];
};

// src: PC_PDB_2019 0x1406c1f20
void BGSProcedureAcquire::ProcessHigh(BGSProcessContext& arContext) const
{
    BGSProcedureAcquireExecState& rExecState = static_cast<BGSProcedureAcquireExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;

    if (rExecState.eAcquireType == 0 && rExecState.pTargetObj == 0)
    {
        return;
    }

    AIProcess* pProcess = pActor->pCurrentProcess;
    if (!pProcess || !FUN_140e2a710(pProcess))
    {
        return;
    }

    NiPointer<TESObjectREFR> spTemp;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, spTemp);
    ScopedTargetRef sptarget(spTemp.m_pObject);
    if (!sptarget.m_pObject)
    {
        return;
    }

    uint32_t uiSitSleep = pActor->actorState.GetSitSleepState();
    if (uiSitSleep != 3 && uiSitSleep != 7)
    {
        switch (rExecState.eAcquireType)
        {
        case 0:
            SubProcedureComplete(arContext, true);
            break;
        case 3:
        {
            BGSPackageDataBool* pAllowSteal = static_cast<BGSPackageDataBool*>(
                PackageDataArray_GetAt_1406c09e0(const_cast<uint8_t*>(paramArray), 2, arContext.rParams.GetPackageData()));
            if (pAllowSteal && pAllowSteal->GetBool())
            {
                SubProcessSneakAndActivate(arContext);
            }
            break;
        }
        case 4:
        case 5:
        {
            if (sptarget.m_pObject->AsActor() && !sptarget.m_pObject->IsDead(false))
            {
                BGSPackageDataBool* pAllowPickpocket = static_cast<BGSPackageDataBool*>(
                    PackageDataArray_GetAt_1406c09e0(const_cast<uint8_t*>(paramArray), 3, arContext.rParams.GetPackageData()));
                BGSPackageDataBool* pAllowKill = static_cast<BGSPackageDataBool*>(
                    PackageDataArray_GetAt_1406c09e0(const_cast<uint8_t*>(paramArray), 4, arContext.rParams.GetPackageData()));
                if (pAllowPickpocket && pAllowPickpocket->GetBool())
                {
                    SubProcessSneakAndActivate(arContext);
                }
                else if (pAllowKill && pAllowKill->GetBool())
                {
                    pProcess->EnterCombat(pActor, sptarget.m_pObject->AsActor(), 0);
                }
            }
            else
            {
                SubProcessActivate(arContext);
            }
            break;
        }
        default:
            SubProcessActivate(arContext);
            break;
        }
    }
    else if (pActor->IsInSittingSleepingState(false))
    {
        pActor->StandUp();
    }
}
}   // namespace f4m_1406c1f20
