// src/f4staging/f4blk_1406f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1406f5e30
namespace f4m_1406f5e30 {
class TESObjectREFR;
class IAITarget;
class IAIWorldLocation;
class PackageTarget;
class BGSProcessParams;

enum PACK_TARG_TYPE
{
    PTT_REF = 0
};

namespace BGSSandbox
{
    enum PROCEDURE
    {
        PROC_SIT = 0,
        PROC_SLEEP = 1,
        PROC_EAT = 2,
        PROC_FURNITURE = 3,
        PROC_WANDER = 4,
        PROC_IDLE_MARKER = 5,
        PROC_ANY_FURNITURE = 6
    };
}

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->iBits = aRhs.iBits;
        return *this;
    }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

class AiFormulas
{
public:
    static float ComputeRandomSandboxSubProcessDuration(float afEnergy, int aeProcedure);
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

struct BGSProcedureCleanUpContext
{
    void* pActor;      // 00
    void* pTarget;     // 08
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext& arContext);
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual const BSFixedString& GetTypeName() const;
};

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual T* CreateObject() const;
    virtual void DestroyObject(T* apObject) const;
};

struct FactoryEntry
{
    BSFixedString key;                                  // 00
    IBSTCreator<IProcedureTreeExecState>* pValue;       // 08
    FactoryEntry* pNext;                                // 10
};

class BSTProcedureFactoryManager
{
public:
    uint32_t unk00;              // 00
    uint32_t unk04;              // 04
    uint32_t uiFree;             // 08
    uint32_t uiSize;             // 0C
    uint32_t unk10;              // 10
    uint32_t unk14;              // 14
    FactoryEntry* pTerminator;   // 18
    uint8_t Storage[0x1800];     // 20
    FactoryEntry* pTable;        // 1820
};

BSTProcedureFactoryManager& FUN_1406bf130();
IBSTCreator<IProcedureTreeExecState>* FUN_1406beae0(BSTProcedureFactoryManager& arManager, const BSFixedString& arName);

class Calendar;
extern Calendar* DAT_1458d0ac0;
float FUN_140d1dae0(Calendar* apCalendar);

extern BSFixedString DAT_145a031f8;
extern BSFixedString DAT_145a030e8;
extern BSFixedString DAT_145a03248;
extern BSFixedString DAT_145a03208;

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    void InitSit(IAITarget* apTarget);
    void InitSleep(IAITarget* apTarget);
};

class BGSProcedureEatExecState : public IProcedureTreeExecState
{
public:
    void Init(bool abStart);
};

class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    void Init(const IAIWorldLocation* apLocation, bool abPreferred, float afMinDist);
};

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<TESObjectREFR> ahMarker, bool abStart);
};

class BGSProcessParams
{
public:
    void* pActor;        // 00
    uint8_t unk08[0x10];
    void* pTarget;       // 18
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

class BGSPackageDataRef
{
public:
    void* pVTable;                 // 00
    uint8_t unk08[0x10];
    PackageTarget* pTarget;        // 18
};

class BGSProcedureSandboxExecState
{
public:
    void SetProcedureAndTarget(BGSProcessContext& arContext, BGSSandbox::PROCEDURE aeProcedure,
                               BSPointerHandle<TESObjectREFR> ahTarget);

    void* pVTable;                                     // 00
    uint8_t unk08[0x38];
    const IAIWorldLocation* pLocation;                 // 40
    uint8_t unk48[0x20];
    BGSSandbox::PROCEDURE eProcedure;                  // 68
    IProcedureTreeExecState* pProcedureExecState;      // 70
    BGSPackageDataRef TargetWrapper;                   // 78
    float fProcedureDuration;                          // 98
    float fLastTimeChanged;                            // 9C
    uint8_t unkA0[0x18];
    BSPointerHandle<TESObjectREFR> hCurrentTargetObject; // B8
    uint8_t unkBC[0x14];
    float fEnergy;                                     // D0
    float fMinWanderDist;                              // D4
    uint8_t unkD8[0xF];
    bool bWanderPreferred;                             // E7
};

static const FactoryEntry* GetAt(const BSTProcedureFactoryManager& arManager, unsigned int aHashValue,
                                 const BSFixedString& aKey)
{
    const FactoryEntry* result = 0;
    if (arManager.pTable)
    {
        const FactoryEntry* entry = &arManager.pTable[(arManager.uiSize - 1) & aHashValue];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key.pData == aKey.pData)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != arManager.pTerminator);
        }
    }
    return result;
}

static __forceinline IProcedureTreeExecState* CreateExecState(const BSFixedString& aName)
{
    IProcedureTreeExecState* result = 0;
    BSTProcedureFactoryManager& manager = FUN_1406bf130();
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aName.pData, 0);
    const FactoryEntry* entry = GetAt(manager, hash, aName);
    if (entry)
    {
        IBSTCreator<IProcedureTreeExecState>* creator = entry->pValue;
        if (creator)
            result = creator->CreateObject();
    }
    return result;
}

// src: PC_PDB_2019 0x1406f5e30
void BGSProcedureSandboxExecState::SetProcedureAndTarget(BGSProcessContext& arContext,
                                                         BGSSandbox::PROCEDURE aeProcedure,
                                                         BSPointerHandle<TESObjectREFR> ahTarget)
{
    if (pProcedureExecState)
    {
        BGSProcedureCleanUpContext cleanUpContext;
        cleanUpContext.pActor = arContext.rParams.pActor;
        cleanUpContext.pTarget = arContext.rParams.pTarget;
        pProcedureExecState->CleanUp(cleanUpContext);
        IProcedureTreeExecState* old = pProcedureExecState;
        if (old)
        {
            const BSFixedString& name = old->GetTypeName();
            IBSTCreator<IProcedureTreeExecState>* creator = FUN_1406beae0(FUN_1406bf130(), name);
            if (creator)
                creator->DestroyObject(old);
        }
        pProcedureExecState = 0;
    }
    eProcedure = aeProcedure;
    hCurrentTargetObject = ahTarget;
    fLastTimeChanged = FUN_140d1dae0(DAT_1458d0ac0);
    fProcedureDuration = AiFormulas::ComputeRandomSandboxSubProcessDuration(fEnergy, eProcedure);
    PackageTarget* target = TargetWrapper.pTarget;
    target->SetTargType(PTT_REF);
    target->SetTargReference(hCurrentTargetObject);

    IProcedureTreeExecState* state;
    switch (aeProcedure)
    {
    case BGSSandbox::PROC_SIT:
    case BGSSandbox::PROC_FURNITURE:
    case BGSSandbox::PROC_ANY_FURNITURE:
        state = CreateExecState(DAT_145a031f8);
        pProcedureExecState = state;
        static_cast<BGSProcedureSitSleepExecState*>(state)->InitSit((IAITarget*)&TargetWrapper);
        break;
    case BGSSandbox::PROC_SLEEP:
        state = CreateExecState(DAT_145a031f8);
        pProcedureExecState = state;
        static_cast<BGSProcedureSitSleepExecState*>(state)->InitSleep((IAITarget*)&TargetWrapper);
        break;
    case BGSSandbox::PROC_EAT:
        state = CreateExecState(DAT_145a030e8);
        pProcedureExecState = state;
        static_cast<BGSProcedureEatExecState*>(state)->Init(true);
        break;
    case BGSSandbox::PROC_WANDER:
        state = CreateExecState(DAT_145a03248);
        pProcedureExecState = state;
        static_cast<BGSProcedureWanderExecState*>(state)->Init(pLocation, bWanderPreferred, fMinWanderDist);
        break;
    case BGSSandbox::PROC_IDLE_MARKER:
        state = CreateExecState(DAT_145a03208);
        pProcedureExecState = state;
        static_cast<BGSProcedureUseIdleMarkerExecState*>(state)->Init(hCurrentTargetObject, false);
        break;
    }
}
}   // namespace f4m_1406f5e30
