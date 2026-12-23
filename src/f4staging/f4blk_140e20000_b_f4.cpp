// src/f4staging/f4blk_140e20000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140e2bb90
namespace f4m_140e2bb90 {
// src: PC_PDB_2019 0x140e2bb90
// AIProcess::SavePackageToExtraData(Actor* apMob)

class Actor;
class TESPackage;
class ActorPackageData;
class ExtraDataList;
class HandleManager;
class TESObjectREFR;

extern "C" {
bool FUN_14000ab60(const void* handle, void* out);
void FUN_140087ed0(void* extra, TESPackage* package, int flags, struct PackageHandle handle,
                   bool first, bool second, bool third);
ActorPackageData* FUN_140093c70(void* extra);
void FUN_140093b90(void* extra, ActorPackageData* data);
bool FUN_140717cf0(TESPackage* package);
void FUN_140e21bb0(void* package);
}

class HandleRefObject {
public:
    void** vtable;
    volatile long refCount;
};

class TESObjectREFR {
public:
    char pad0[0x20];
    HandleRefObject handleRef;
};

class NiPointerTESObjectREFR {
public:
    NiPointerTESObjectREFR() : ptr(0) {}
    ~NiPointerTESObjectREFR() {
        TESObjectREFR* object = ptr;
        if (!object) return;
        HandleRefObject* ref = &object->handleRef;
        long previous = _InterlockedExchangeAdd(&ref->refCount, -1);
        --previous;
        if ((previous & 0x3ff) == 0)
            ((void (*)(HandleRefObject*))ref->vtable[1])(ref);
    }
    TESObjectREFR* ptr;
};

struct PackageHandle {
    unsigned int bits;
    PackageHandle() {}
    PackageHandle(const PackageHandle& other) : bits(other.bits) {}
};

class ActorPackageData {
public:
    virtual void SaveData(int) = 0;
};

class TESPackage {
public:
    char pad0[8];
};

class ActorPackage {
public:
    char pad0[8];
    TESPackage* package;
    ActorPackageData* data;
    char pad1[4];
    int flags;
    char pad2[16];
};

class ExtraDataList {
public:
    char pad0[8];
};

class Actor {
public:
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void ProcessPackageUpdate(unsigned int) = 0;
    char pad0[0x100 - 8];
    ExtraDataList* extraDataList;
};

class AIProcess {
public:
    char pad0[0x18];
    ActorPackage CurrentPackage;
    char pad1[0xbc - 0x48];
    PackageHandle hTarget;
    char pad2[0xde - 0xc0];
    unsigned char ucLowProcessFlags;
    char pad3[9];

    void SavePackageToExtraData(Actor* apMob);
};

void AIProcess::SavePackageToExtraData(Actor* apMob)
{
    if (!CurrentPackage.package || FUN_140717cf0(CurrentPackage.package))
        return;

    NiPointerTESObjectREFR sptarget;
    FUN_14000ab60(&hTarget, &sptarget);

    const unsigned char flags = ucLowProcessFlags;
    FUN_140087ed0(apMob->extraDataList, CurrentPackage.package, CurrentPackage.flags, hTarget,
                  (flags >> 1) & 1, flags & 1, (flags >> 5) & 1);

    apMob->ProcessPackageUpdate(0x80000000u);

    ActorPackageData* data = CurrentPackage.data;
    if (data) {
        FUN_140e21bb0(&CurrentPackage);
        ActorPackageData* saved = FUN_140093c70(apMob->extraDataList);
        if (saved)
            saved->SaveData(1);
        FUN_140093b90(apMob->extraDataList, data);
    }
}
}   // namespace f4m_140e2bb90

// @f4 0x140e2bcb0
namespace f4m_140e2bcb0 {
class TESPackage;
class ActorPackageData;
class IAIWorldLocation;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;
class HandleManager;
class Actor;
class AIProcess;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    Handle kHandle;
};

// NiRefObject's reference count with the handle bits above it: the object is deleted when the low ten bits reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class ExtraDataList
{
public:
    TESPackage* GetPackageExtra() const;
    BSPointerHandle<class TESObjectREFR> GetPackageExtraTarget();
    int GetPackageExtraIndex();
    bool GetPackageExtraComplete();
    bool GetPackageExtraDoneOnce();
    bool GetPackageExtraActivate();
    void RemovePackageExtra();
    ActorPackageData* GetActorPackageData();
    void SetActorPackageData(ActorPackageData* apData);
    void RemoveActorPackageData();
    void RemovePackageStartLocation();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

// The handle table: one entry per handle index, holding the age and in-use bits of the handle using it and the object.
class HandleManager
{
public:
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = DAT_1438cd030[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class CombatController
{
public:
    void UpdatePackageData(TESPackage* apPackage);
};

enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_TYPE_NONE = -1
};

class Procedure
{
public:
    static int GetProcedureCount(PACKAGE_PROCEDURE_TYPE aeType);
};

// The package's procedure type (offset 0xc0) is not in the shared headers yet.
inline PACKAGE_PROCEDURE_TYPE QProcedureType(const TESPackage* apPackage)
{
    return *reinterpret_cast<const PACKAGE_PROCEDURE_TYPE*>(reinterpret_cast<const char*>(apPackage) + 0xc0);
}

class Actor : public TESObjectREFR
{
public:
    void AddChangeFlagsForPackage(TESPackage* apPackage);

    // pCurrentProcess (offset 0x300) and pCombatController (offset 0x328) are not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

inline Actor* AsActor(TESForm* apForm)
{
    return apForm->cFormType == 0x41 ? static_cast<Actor*>(apForm) : 0;
}

class ActorPackage
{
public:
    void Clear(Actor& arMob);
    void InitFromPackage(TESPackage* apPackage, TESObjectREFR* apTarget, Actor& arMob);
    void ReplaceInstanceData(ActorPackageData* apData);

    void* unk00;
    TESPackage* pPackage;
    ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR> hTarget;
    int iCurrentProcedureIndex;
    void* unk20;
    void* unk28;
};

class AITimer
{
public:
    float fStart;
    float fTarget;
};

enum LOW_PROCESS_FLAGS
{
    LPF_PACKAGE_ACTIVATE = 0x01,
    LPF_PACKAGE_COMPLETE = 0x02,
    LPF_PACKAGE_DONE_ONCE = 0x20,
    LPF_UNK40 = 0x40
};

class AIProcess
{
public:
    void LoadPackageFromExtraData(Actor* apMob);
    void ClearCurrentDataforProcess(Actor* apMob);
    void SetTarget_MiddleHigh(Actor* apMob, BSPointerHandle<TESObjectREFR> ahTarget);
    void ClearTarget_MiddleHigh();
    void SetSandboxLocation(const IAIWorldLocation* apLocation);
    bool CheckforNewPackage(Actor* apMob, bool abForce);

    void SetTarget(Actor* apMob, BSPointerHandle<TESObjectREFR> ahTarget)
    {
        if (pMiddleHigh)
            SetTarget_MiddleHigh(apMob, ahTarget);
        else
            hTarget = ahTarget;
    }

    void SetLowProcessFlag(unsigned char aucFlag, bool abSet)
    {
        if (abSet)
            ucLowProcessFlags |= aucFlag;
        else
            ucLowProcessFlags &= ~aucFlag;
    }

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR> hFollowTarget;
    BSPointerHandle<TESObjectREFR> hTarget;
    BSPointerHandle<TESObjectREFR> hGenericLocation;
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR> hPatrolLocation;
    BSPointerHandle<TESObjectREFR> hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

extern BSPointerHandle<TESObjectREFR> DAT_1438cce04; // the null reference handle

// src: PC_PDB_2019 0x140e2bcb0
void AIProcess::LoadPackageFromExtraData(Actor* apMob)
{
    if (apMob->QExtraList()->GetPackageExtra())
    {
        if (AsActor(apMob))
            ClearCurrentDataforProcess(apMob);

        CurrentPackage.InitFromPackage(apMob->QExtraList()->GetPackageExtra(), GetReference(apMob->QExtraList()->GetPackageExtraTarget()).get(),
                                       *apMob);

        apMob->AddChangeFlagsForPackage(CurrentPackage.pPackage);
        int iProcedureIndex = apMob->QExtraList()->GetPackageExtraIndex();
        PACKAGE_PROCEDURE_TYPE eType = QProcedureType(CurrentPackage.pPackage);
        if (eType != PACKAGE_PROCEDURE_TYPE_NONE && iProcedureIndex >= Procedure::GetProcedureCount(eType))
            iProcedureIndex = 0;
        CurrentPackage.iCurrentProcedureIndex = iProcedureIndex;

        SetTarget(apMob, apMob->QExtraList()->GetPackageExtraTarget());
        SetLowProcessFlag(LPF_PACKAGE_COMPLETE, apMob->QExtraList()->GetPackageExtraComplete());
        SetLowProcessFlag(LPF_PACKAGE_DONE_ONCE, apMob->QExtraList()->GetPackageExtraDoneOnce());
        SetLowProcessFlag(LPF_PACKAGE_ACTIVATE, apMob->QExtraList()->GetPackageExtraActivate());
        apMob->QExtraList()->RemovePackageExtra();

        ActorPackageData* pData = apMob->QExtraList()->GetActorPackageData();
        if (pData)
        {
            apMob->QExtraList()->SetActorPackageData(0);
            CurrentPackage.ReplaceInstanceData(pData);
            apMob->QExtraList()->RemoveActorPackageData();
        }
    }
    else
    {
        ClearCurrentDataforProcess(apMob);
        CurrentPackage.Clear(*apMob);
        if (pMiddleHigh)
            ClearTarget_MiddleHigh();
        else
            hTarget = DAT_1438cce04;
        ucLowProcessFlags &= ~(LPF_PACKAGE_ACTIVATE | LPF_PACKAGE_COMPLETE | LPF_PACKAGE_DONE_ONCE | LPF_UNK40);
        CurrentPackage.InitFromPackage(0, 0, *apMob);
        apMob->QExtraList()->RemovePackageStartLocation();
        SetSandboxLocation(0);
        if (apMob->QCombatController())
            apMob->QCombatController()->UpdatePackageData(0);
        apMob->QCurrentProcess()->CheckforNewPackage(apMob, true);
    }
}
}   // namespace f4m_140e2bcb0

// @f4 0x140e2bf70
namespace f4m_140e2bf70 {
class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long DecRef() { return _InterlockedDecrement(&refCount); }
private:
    volatile long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object = nullptr, TBO_InstanceData* data = nullptr);
    BGSObjectInstance(const BGSObjectInstance& other);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRef() == 0)
            delete data;
    }
private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

class BGSEquipSlot {
public:
    bool CheckForSlotConflict(const BGSEquipSlot* slot) const;
};
class EquippedItemData;
struct EquippedItem {
    BGSObjectInstance item;
    BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    EquippedItemData* equippedData;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T* GetData() const { return static_cast<const T*>(data); }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct MiddleHighProcessData {
    unsigned char otherData[0x280];
    BSSpinLock equippedItemsLock;
    BSTArray<EquippedItem> equippedItems;
};

class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot* slot) const;
private:
    BSSpinLock* FUN_140e7ace0() const;
    void* lowProcess;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e2bf70
BGSObjectInstance AIProcess::GetEquippedItem(const BGSEquipSlot* slot) const
{
    BSAutoLock<BSSpinLock> lock(FUN_140e7ace0());
    MiddleHighProcessData* process = middleHigh;
    uint32_t match;
    if (process) {
        const uint32_t count = process->equippedItems.size;
        match = uint32_t(-1);
        for (uint32_t index = 0; index < count; ++index) {
            if (match != uint32_t(-1))
                break;
            const BGSEquipSlot* candidateSlot = process->equippedItems[index].equipSlot;
            if (candidateSlot->CheckForSlotConflict(slot))
                match = index;
        }
    } else {
        match = uint32_t(-1);
    }
    return match != uint32_t(-1) ? (middleHigh->equippedItems.GetData() + match)->item : BGSObjectInstance();
}
}   // namespace f4m_140e2bf70
