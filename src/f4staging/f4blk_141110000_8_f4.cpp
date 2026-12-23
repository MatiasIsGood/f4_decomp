// src/f4staging/f4blk_141110000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141118870
namespace f4m_141118870 {
class Actor;
class BSPathingLocation;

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
    __forceinline NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class CombatTargetLocation : public NiRefObject
{
};

class CombatTargetLocationSearchResult
{
public:
    bool GetResult(NiPointer<CombatTargetLocation>& aspLocation);
};

class BGSWorldLocation
{
public:
    BGSWorldLocation(const BSPathingLocation& arLocation);

    NiPoint3 kLocation;
    void* pWorldSpace;
};

class CombatPathDestination
{
public:
    char pad000[0x58];
    char kPathingLocation[0x30];   // 58

    const BSPathingLocation& GetPathingLocation() const { return *reinterpret_cast<const BSPathingLocation*>(kPathingLocation); }
};

class CombatObjectBase
{
public:
    static unsigned int GenerateClassType(const char* apName);
};

class CombatPathController
{
public:
    char pad000[0x34];
    uint8_t ucFlags;   // 34
};

extern unsigned int DAT_145ad9020;
extern unsigned int DAT_145ad9024;
extern const char DAT_142d69ad0[35];

class CombatApproachTargetPathController
{
public:
    // The class type is generated once, on first use.
    static unsigned int GetObjectClassType()
    {
        if (!(DAT_145ad9024 & 1))
        {
            DAT_145ad9024 |= 1;
            DAT_145ad9020 = CombatObjectBase::GenerateClassType(DAT_142d69ad0);
        }
        return DAT_145ad9020;
    }
};

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void CombatPath_v01();
    virtual void CombatPath_v02();
    virtual void CombatPath_v03();
    virtual void CombatPath_v04();
    virtual void Update();   // 28
    virtual void CombatPath_v06();
    virtual void CombatPath_v07();
    virtual void CombatPath_v08();
    virtual void CombatPath_v09();
    virtual void CombatPath_v0a();
    virtual void CombatPath_v0b();
    virtual void CombatPath_v0c();
    virtual void CombatPath_v0d();
    virtual void CombatPath_v0e();
    virtual void CombatPath_v0f();
    virtual void CombatPath_v10();
    virtual const CombatPathDestination* GetDestination() const;   // 88

    CombatPathController* GetPathController(unsigned int auiClassType) const;
    void Stop();

    bool IsPathing() const { return iPathState >= 1 && iPathState <= 4; }

    char pad008[0xc];
    int iPathState;   // 14
    int iRequestState;   // 18
};

class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apActor, const BGSWorldLocation& arLocation, float afDistance, bool abFlag);
};

class CombatGroup
{
public:
    char pad000[0x48];
    CombatState* pCombatState;   // 48
};

class CombatController
{
public:
    char pad000[0x68];
    CombatGroup* pCombatGroup;   // 68
};

struct CombatBehaviorStackFrame
{
    void* pNode;
    uint32_t uiContextOffset;
};

struct CombatBehaviorStack
{
    char* pBuffer;
    uint64_t uiBufferSize;
    uint32_t uiFrameCapacity;
    uint32_t uiFrameCount;

    CombatBehaviorStackFrame* GetFrames()
    {
        return (uiFrameCapacity & 0x80000000) ? reinterpret_cast<CombatBehaviorStackFrame*>(&pFrames) : pFrames;
    }

    CombatBehaviorStackFrame* pFrames;
};

struct CombatBehaviorFrameRef
{
    CombatBehaviorStack* pStack;
    uint32_t uiFrameIndex;

    __forceinline void* GetContext() const
    {
        return pStack->pBuffer + pStack->GetFrames()[uiFrameIndex].uiContextOffset;
    }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    char pad000[0x128];
    CombatBehaviorFrameRef kCurrentFrame;   // 128
    char pad138[0x158 - 0x138];
    CombatController* pCombatController;   // 158

    __forceinline void* GetContext()
    {
        CombatBehaviorFrameRef frame = kCurrentFrame;
        return frame.pStack->pBuffer + frame.pStack->GetFrames()[frame.uiFrameIndex].uiContextOffset;
    }

};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextFlankingMovement
{
public:
    bool CheckShouldStop(float afDistance);

    NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatBehavior
{
protected:
    bool CheckTargetChanged();
};

template <class Context>
class CombatBehaviorContextAction : public CombatBehavior
{
public:
    __forceinline static Context* GetContext() { return static_cast<Context*>(DAT_146a8c8f0->GetContext()); }
};


struct CombatBehaviorChaseData
{
    char pad000[0x60];
    float fDistance;   // 60
    char pad064[4];
    int iMode;   // 68
};

class CombatBehaviorChase : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
    void Update();


    CombatPath* pPath;
    CombatBehaviorChaseData* pData;
    CombatTargetLocationSearchResult* pSearchResult;
    void* pUnk18;
};

// src: PC_PDB_2019
void CombatBehaviorChase::Update()
{
    pPath->Update();

    NiPointer<CombatTargetLocation> sptargetLocation;
    if (pPath->iRequestState == 1 || pPath->iRequestState == 7)
    {
        int istate = pPath->iPathState;
        if (istate != 1 && istate != 3 && istate != 7 && istate != 9 && pSearchResult->GetResult(sptargetLocation))
        {
            CombatTargetLocation* plocation = sptargetLocation;
            GetContext()->spTargetLocation = plocation;
        }
    }

    CombatPath* ppath = pPath;
    if (ppath->IsPathing() && (ppath->GetPathController(CombatApproachTargetPathController::GetObjectClassType())->ucFlags & 1))
    {
        float fdistance = pData->fDistance;
        if (GetContext()->CheckShouldStop(fdistance))
            pPath->Stop();
    }

    if (pPath->iPathState == 6)
    {
        if (pData->iMode != 2)
        {
            BGSWorldLocation location(pPath->GetDestination()->GetPathingLocation());
            DAT_146a8c8f0->pCombatController->pCombatGroup->pCombatState->ModifyUnreachableTargetDistance(0, location, pData->fDistance, true);
        }
        CombatBehaviorThread* pthread = DAT_146a8c8f0;
        pthread->SetFailed(true);
        pthread->Ascend();
    }
    else if (!pPath->IsPathing() || CheckTargetChanged())
    {
        DAT_146a8c8f0->Ascend();
    }
}
}   // namespace f4m_141118870
