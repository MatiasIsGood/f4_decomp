// src/f4staging/f4blk_1406d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1406d91a0
namespace f4m_1406d91a0 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
struct BSTSmartPointerIntrusiveRefCount;

class BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(unsigned int auiFlags);

    void IncRef() { _InterlockedIncrement(&iRefCount); }

    long iRefCount;   // 08
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->iRefCount) == 0)
            apPtr->DeleteThis(1);
    }
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pPtr;
        T* pOld = pPtr;
        if (pNew)
            pNew->IncRef();
        pPtr = pNew;
        if (pOld)
            Release(pOld);
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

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

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ObjectRefHandle GetHandle();
    TESWorldSpace* GetWorldspace();
    TESObjectCELL* GetParentCell() const { return parentCell; }
    const NiPoint3& GetLocation() const { return location; }

    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    TESObjectCELL* parentCell;   // b8
    NiPoint3 angle;              // c0
    unsigned int unkCC;
    NiPoint3 location;           // d0
    unsigned int uiUnkDC;        // dc
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual int GetType() const;

    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned short unk80;
    unsigned char unk82;
    unsigned char bFlag0 : 1;    // 83
    unsigned char bFlag1 : 1;
    unsigned int uiUnk84;

    void SetFlightFlags() { bFlag0 = false; bFlag1 = true; }        // 84
};

class PathingRequestFly : public BSPathingRequest {
public:
    PathingRequestFly();

    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    ObjectRefHandle hActor;      // 140
    unsigned int unk144;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
};

// PathingRequestFly::GetClassType
int FUN_1407926c0();

// Q14: the interface id has no name in the symbol map
struct BSPathingInterfaceID;
extern BSPathingInterfaceID DAT_146594838;

class IMovementPathAgent {
public:
    virtual ~IMovementPathAgent();
    virtual void GetCurrentRequest(BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual void unk10();
    virtual int GetRequestState(const BSTSmartPointer<BSPathingRequest>& arRequest);
    virtual int GetRequestResult(const BSTSmartPointer<BSPathingRequest>& arRequest);
};

class MovementControllerNPC : public BSIntrusiveRefCounted {
public:
    virtual void unk08();
    virtual void unk10();
    virtual IMovementPathAgent* QueryInterface(BSPathingInterfaceID* apID);
};

enum FLY_STATE {
    FLY_STATE_NONE = 0
};

class AIProcess;

class Actor : public TESObjectREFR {
public:
    // Actor::DoesFly
    bool FUN_140d71a40() const;
    bool SetFlyState(FLY_STATE aeState);
    const BSTSmartPointer<MovementControllerNPC>& QMovementControllerNPC() const;
    void Kill(Actor* apAttacker, float afDamage, bool abSendEvent, bool abRagdollInstant);
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& arRequest, const NiPoint3& arLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid, bool abFlag);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& arRequest);
    FLY_STATE GetFlyState() const { return (FLY_STATE)((uiActorStateFlags >> 14) & 7); }

    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned int uiActorStateFlags;   // 130
    unsigned int unk134;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1A0;
    unsigned __int64 unk1A8;
    unsigned __int64 unk1B0;
    unsigned __int64 unk1B8;
    unsigned __int64 unk1C0;
    unsigned __int64 unk1C8;
    unsigned __int64 unk1D0;
    unsigned __int64 unk1D8;
    unsigned __int64 unk1E0;
    unsigned __int64 unk1E8;
    unsigned __int64 unk1F0;
    unsigned __int64 unk1F8;
    unsigned __int64 unk200;
    unsigned __int64 unk208;
    unsigned __int64 unk210;
    unsigned __int64 unk218;
    unsigned __int64 unk220;
    unsigned __int64 unk228;
    unsigned __int64 unk230;
    unsigned __int64 unk238;
    unsigned __int64 unk240;
    unsigned __int64 unk248;
    unsigned __int64 unk250;
    unsigned __int64 unk258;
    unsigned __int64 unk260;
    unsigned __int64 unk268;
    unsigned __int64 unk270;
    unsigned __int64 unk278;
    unsigned __int64 unk280;
    unsigned __int64 unk288;
    unsigned __int64 unk290;
    unsigned __int64 unk298;
    unsigned __int64 unk2A0;
    unsigned __int64 unk2A8;
    unsigned __int64 unk2B0;
    unsigned __int64 unk2B8;
    unsigned __int64 unk2C0;
    unsigned __int64 unk2C8;
    unsigned __int64 unk2D0;
    unsigned __int64 unk2D8;
    unsigned __int64 unk2E0;
    unsigned __int64 unk2E8;
    unsigned __int64 unk2F0;
    unsigned __int64 unk2F8;
    AIProcess* currentProcess;        // 300
};

class BGSAIOperationsMeter {
public:
    void LogPathing();
};

// BGSAIOperationsMeter::pinstanceS
extern BGSAIOperationsMeter* DAT_145a01710;

struct BSAutoMemoryContext {
    BSAutoMemoryContext(unsigned int auiContext) : uiOldContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~BSAutoMemoryContext() { DAT_146a8c9c0 = uiOldContext; }
    unsigned int uiOldContext;
};

// Q14: the default flight pathing radius
extern const float DAT_142c48d68;

struct BGSProcessParams {
    Actor* pActor;       // 00
    void* pPackage;      // 08
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

class BGSProcedureFlightGrabExecState : public IProcedureTreeExecState {
public:
    ObjectRefHandle hTarget;                        // 08
    BSTSmartPointer<PathingRequestFly> spRequest;   // 10
};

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

class BGSProcedureFlightGrab {
protected:
    void UpdateExecState(BGSProcessContext& arContext) const;
    void ProcessLow(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406d91a0
void BGSProcedureFlightGrab::ProcessLow(BGSProcessContext& arContext) const
{
    BGSProcedureFlightGrabExecState& rExec = static_cast<BGSProcedureFlightGrabExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;
    if (pActor->currentProcess) {
        UpdateExecState(arContext);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExec.hTarget, sptarget);
        if (sptarget) {
        if (pActor->FUN_140d71a40()) {
            FLY_STATE eFlyState = pActor->GetFlyState();
            if (eFlyState == 0 || eFlyState == 5)
                pActor->SetFlyState((FLY_STATE)2);
            bool bNewRequest = true;
            if (rExec.spRequest && rExec.spRequest->GetType() == FUN_1407926c0()) {
                BSTSmartPointer<MovementControllerNPC> spController;
                spController = pActor->QMovementControllerNPC();
                TESObjectREFR* pTargetRef = sptarget;
                if (spController) {
                    IMovementPathAgent* pAgent = spController->QueryInterface(&DAT_146594838);
                    if (pAgent) {
                        BSTSmartPointer<BSPathingRequest> sprequest;
                        pAgent->GetCurrentRequest(sprequest);
                        if (sprequest && rExec.spRequest == sprequest) {
                            if (pAgent->GetRequestState(sprequest) == 1) {
                                bNewRequest = false;
                                Actor* pTarget = pTargetRef->cFormType == 0x41 ? static_cast<Actor*>(pTargetRef) : 0;
                                if (pTarget)
                                    pTarget->Kill(0, 0.0f, true, false);
                                arContext.SetNodeSucceeded();
                            } else {
                                bNewRequest = pAgent->GetRequestResult(sprequest) == 1;
                            }
                        }
                    }
                }
            }
            if (bNewRequest) {
                BSAutoMemoryContext memContext(0x4a);
                BSTSmartPointer<PathingRequestFly> sprequest(new PathingRequestFly);
                sprequest->hActor = pActor->GetHandle();
                rExec.spRequest = sprequest;
                DAT_145a01710->LogPathing();
                pActor->BuildRequest(rExec.spRequest, sptarget->location, sptarget->GetParentCell(), sptarget->GetWorldspace(), DAT_142c48d68, 0, false);
                rExec.spRequest->SetFlightFlags();
                pActor->SetPathfindingGoal(rExec.spRequest);
            }
        }
        }
    }
}
}   // namespace f4m_1406d91a0
