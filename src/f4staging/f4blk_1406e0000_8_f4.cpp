// src/f4staging/f4blk_1406e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1406e80d0
namespace f4m_1406e80d0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

struct UnkArray_1406e80d0
{
    UnkArray_1406e80d0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e80d0
{
    UnkList_1406e80d0() { unk18 = false; }

    UnkArray_1406e80d0 unk00;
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

    UnkList_1406e80d0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureKeepAnEyeOn : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureKeepAnEyeOn();
};

BGSProcedureBase* FUN_1406e80d0()
{
    return new BGSProcedureKeepAnEyeOn();
}
}   // namespace f4m_1406e80d0

// @f4 0x1406e8a40
namespace f4m_1406e8a40 {
class TESForm;
class TESObjectREFR;
class Actor;
class AIProcess;
class TESObjectCELL;

class BSFixedString
{
public:
    ~BSFixedString();
    void ClearFlagBits() { uiBits &= ~3ull; }

    union
    {
        const char* pData;
        uint64_t uiBits;
    };
};

class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle() {}
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual const NiPoint3& GetLocation() const;
    virtual TESObjectCELL* GetCell() const;
};

class IPackageData
{
public:
    virtual ~IPackageData() {}
};

class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData
{
};

template <class T>
class BGSNamedPackageData : public T
{
public:
    ~BGSNamedPackageData() { name.ClearFlagBits(); }

    BSFixedString name;
};

class PackageLocation
{
public:
    virtual ~PackageLocation();
    void FUN_1407268b0(TESForm* apObject);
};

template <class T, class D, const BSFixedString& NAME>
class BGSPackageDataPointerTemplate : public BGSNamedPackageData<T>
{
public:
    BGSPackageDataPointerTemplate();
    ~BGSPackageDataPointerTemplate()
    {
        if (pPointer)
            delete pPointer;
    }

    D* pPointer;
};

extern const BSFixedString kPackageDataLocationTypeName;

class BGSPackageDataLocation : public BGSPackageDataPointerTemplate<IPackageDataAIWorldLocationHandle, PackageLocation, kPackageDataLocationTypeName>
{
public:
    BGSPackageDataLocation() {}
    virtual const NiPoint3& GetLocation() const;
};

namespace AIProcessUtils
{
    bool LockDoorsatLocation(TESObjectREFR* apRef, __int64 aData);
    bool UnLockDoorsatLocation(TESObjectREFR* apRef, __int64 aData);
}

namespace LockUtils
{
    struct FindActorToWarn
    {
        FindActorToWarn(Actor* apActor) : pActor(apActor), pActorToWarn(0), bWait(false) {}

        Actor* pActor;
        Actor* pActorToWarn;
        bool bWait;
    };
}

class AIProcess
{
public:
    template <class F>
    __declspec(noalias) void ForEachActorKnowledge(F& arFunctor);
};

class TESObjectCELL
{
public:
    bool IsInterior() const { return bInterior; }
    bool GetFlag9() const { return bFlag9; }
    bool GetFlag5() const { return bFlag5; }

    bool EnumReferencesCloseToPoint(const NiPoint3& arPoint, float afRadius, const NiPoint3& arPoint2, float afRadius2, bool (*apFunc)(TESObjectREFR*, __int64), __int64 aData);
    void SetWarnToLeave(bool abWarn);

    char pad00[0x40];
    uint16_t bInterior : 1;
    uint16_t bFlag1 : 1;
    uint16_t bFlag2 : 1;
    uint16_t bFlag3 : 1;
    uint16_t bFlag4 : 1;
    uint16_t bFlag5 : 1;
    uint16_t bFlag6 : 1;
    uint16_t bFlag7 : 1;
    uint16_t bFlag8 : 1;
    uint16_t bFlag9 : 1;
    uint16_t bFlags10 : 6;
    char pad42[2];
    uint8_t cCellState;
};

class Actor
{
public:
    void InitiateWarnToLeavePackage(Actor* apActor, const IPackageDataAIWorldLocationHandle* apLocation);

    char pad00[0x300];
    AIProcess* currentProcess;
};

struct BGSProcessParams
{
    Actor* pActor;
    char pad08[0x2c - 0x08];
    int iCount;
};

class IProcedureTreeExecState;

class BGSProcessContext
{
public:
    void FUN_1407170e0();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureLockUnlockExecState
{
public:
    void Process(BGSProcessContext& arContext);

    void* pVTable;
    const IAIWorldLocationHandle* pLocation;
    bool bLock;
    bool bDone;
    bool bWarnBeforeLocking;
};

void BGSProcedureLockUnlockExecState::Process(BGSProcessContext& arContext)
{
    if (!bDone)
    {
        TESObjectCELL* pCell = pLocation->GetCell();
        if (!pCell || !pCell->IsInterior())
        {
            bDone = true;
        }
        else if ((uint8_t)(pCell->cCellState - 1) > 2)
        {
            bool bDoLock = bLock;
            bDone = true;
            Actor* pActor = arContext.rParams.pActor;
            int iCount = arContext.rParams.iCount;
            AIProcess* pProcess = pActor->currentProcess;
            const NiPoint3& rLocation = pLocation->GetLocation();
            Actor* pActorToWarn = 0;
            if (bLock)
            {
                if (pCell->GetFlag9())
                    goto done;
                if (!pCell->GetFlag5() && bWarnBeforeLocking && !iCount)
                {
                    LockUtils::FindActorToWarn functor(pActor);
                    pProcess->ForEachActorKnowledge(functor);
                    if (functor.pActorToWarn)
                    {
                        bDoLock = false;
                        pActorToWarn = functor.pActorToWarn;
                        bDone = false;
                    }
                    else if (functor.bWait)
                    {
                        bDone = false;
                        goto done;
                    }
                }
            }
            pCell->EnumReferencesCloseToPoint(rLocation, FLT_MAX, rLocation, FLT_MAX, bDoLock ? AIProcessUtils::LockDoorsatLocation : AIProcessUtils::UnLockDoorsatLocation, (__int64)pActor);
            if (pActorToWarn)
            {
                BGSPackageDataLocation whileWithinCell;
                whileWithinCell.pPointer->FUN_1407268b0((TESForm*)pCell);
                pCell->SetWarnToLeave(true);
                pActor->InitiateWarnToLeavePackage(pActorToWarn, &whileWithinCell);
            }
        }
    }
done:
    if (bDone)
        arContext.FUN_1407170e0();
}
}   // namespace f4m_1406e8a40
