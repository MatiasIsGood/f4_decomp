// src/f4staging/f4blk_140d70000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>

// @f4 0x140d79580
namespace f4m_140d79580 {
class Actor;
class TESObjectREFR;
// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    void* pVTable;
};

template <int I, int J> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// The invalid handle value.
extern BSUntypedPointerHandle<21, 5> DAT_1438cce04;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle& arHandle) : Handle(arHandle) {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

class HandleManager;

template <class T> class NiPointer;

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff))
            return DAT_1438cce04;
        return CreateHandle(apObject);
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    void* pPresence;
    void* pTail;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (ExtraAnimGraphPreload)
class ExtraAnimGraphPreload : public BSExtraData
{
public:
    bool IsFinishedLoading();

    char pad008[0x148];
    BSUntypedPointerHandle<21, 5> hFurniture;
    char pad154[0x2];
    bool bLoaded;
};

// src: PC_PDB_2019 (TESFurniture)
class TESFurniture
{
public:
    bool CanSleepOn();
};

// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int uiRefCount;    // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes) and the TESObjectREFR/Actor virtual functions up to the one used here
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c();
    virtual void Virtual8d(); virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90();
    virtual void Virtual91(); virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94();
    virtual void Virtual95(); virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98();
    virtual void Virtual99(); virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c();
    virtual void Virtual9d(); virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual void Virtuala1(); virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4();
    virtual void Virtuala5(); virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8();
    virtual void Virtuala9(); virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac();
    virtual void Virtualad(); virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0();
    virtual void Virtualb1(); virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4();
    virtual void Virtualb5(); virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8();
    virtual void Virtualb9(); virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc();
    virtual void Virtualbd(); virtual void Virtualbe(); virtual void Virtualbf(); virtual void Virtualc0();
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5(); virtual void Virtualc6(); virtual void Virtualc7(); virtual void Virtualc8();
    virtual void VirtualC9(bool abValue);   // c9: name unknown, called with false after HideShield

    void* pSourceFiles;         // 08
    uint32_t uiFormFlags;       // 10
    uint32_t uiFormID;          // 14
    uint16_t usInGameFormFlags; // 18
    uint8_t ucFormType;         // 1a
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    // src: reasoned name (the base object of the reference)
    void* GetObjectReference() const { return pObjectReference; }

    uint8_t pad30[0xe0 - 0x30];
    void* pObjectReference;     // e0
    uint8_t padE8[0x100 - 0xe8];
    ExtraDataList* spExtraList; // 100
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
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

    T* m_pObject;
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

// src: PC_PDB_2019 (SIT_SLEEP_STATE)
enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_WANT_TO_SIT = 1,
    SIT_SLEEP_STATE_IS_SITTING = 3,
    SIT_SLEEP_STATE_WANT_TO_SLEEP = 5,
    SIT_SLEEP_STATE_IS_SLEEPING = 7
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void SetFurniture(Actor& arActor, BSPointerHandle<TESObjectREFR> ahFurniture);
    void SetFurnitureMarkerID(unsigned int auiIndex);
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
    void SetPreloadedFurnitureSubgraph(const Actor& arActor, ExtraAnimGraphPreload& arPreload);
    bool PerformInstantInteractionAnimationIfQueued(Actor& arActor, bool abForce);
    bool LoadInstantInteractionAnimations(Actor& arActor);
    // AIProcess::IsInstantInteractionInProgress.
    bool FUN_140e38a80() const;
    // AIProcess::CloseEyes.
    void FUN_140e78c30(Actor* apActor);
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    void AddActorToInitAnimPositionQueue(BSPointerHandle<Actor> ahActor);
};

extern ProcessLists* DAT_1458cee98;

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool InitializeChairBedQuickAnim(TESObjectREFR& arFurniture, unsigned int auiIndex, bool abQueueQuickPosition);
    void HideShield(bool abHide);
    void StopInteractingQuick(bool abA, bool abB, bool abC);

    char pad108[0x1f8];
    AIProcess* pCurrentProcess;     // 300
};

// src: PC_PDB_2019 0x140d79580
bool Actor::InitializeChairBedQuickAnim(TESObjectREFR& arFurniture, unsigned int auiIndex, bool abQueueQuickPosition)
{
    if (pCurrentProcess)
    {
        HideShield(true);
        VirtualC9(false);
        BSUntypedPointerHandle<21, 5> hFurniture = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(&arFurniture);
        TESFurniture* pFurniture = arFurniture.IsFurniture() ? static_cast<TESFurniture*>(arFurniture.GetObjectReference()) : 0;
        bool bSleep = pFurniture && pFurniture->CanSleepOn();
        pCurrentProcess->SetFurniture(*this, hFurniture);
        pCurrentProcess->SetFurnitureMarkerID(auiIndex);
        pCurrentProcess->SetSitSleepState(this, bSleep ? SIT_SLEEP_STATE_WANT_TO_SLEEP : SIT_SLEEP_STATE_WANT_TO_SIT);
        ExtraAnimGraphPreload* pPreload = static_cast<ExtraAnimGraphPreload*>(spExtraList->GetByType(0xce));
        const BSUntypedPointerHandle<21, 5>* phandle = pPreload ? &pPreload->hFurniture : &DAT_1438cce04;
        NiPointer<TESObjectREFR> sppreloadFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*phandle, sppreloadFurniture);
        bool bResult;
        if (pPreload && pPreload->bLoaded && sppreloadFurniture == &arFurniture && pPreload->IsFinishedLoading())
        {
            pCurrentProcess->SetPreloadedFurnitureSubgraph(*this, *pPreload);
            bResult = pCurrentProcess->PerformInstantInteractionAnimationIfQueued(*this, true);
        }
        else
        {
            bResult = pCurrentProcess->LoadInstantInteractionAnimations(*this);
            if (bResult)
            {
                if (!pCurrentProcess->FUN_140e38a80())
                {
                    if (bSleep)
                    {
                        pCurrentProcess->FUN_140e78c30(this);
                        pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_STATE_IS_SLEEPING);
                    }
                    else
                    {
                        pCurrentProcess->SetSitSleepState(this, SIT_SLEEP_STATE_IS_SITTING);
                    }
                }
                if (abQueueQuickPosition)
                    DAT_1458cee98->AddActorToInitAnimPositionQueue(BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(this));
            }
        }
        if (!bResult)
            StopInteractingQuick(true, true, true);
        return bResult;
    }
    return false;
}
}   // namespace f4m_140d79580

// @f4 0x140d79c90
namespace f4m_140d79c90 {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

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

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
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

    long m_uiRefCount;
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry DAT_1438cd030[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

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

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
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
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class Actor;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool SetMarkerReserved(unsigned int auiMarkerIndex, Actor* apActor, bool abReserved, bool abSkipReservationCheck);
};

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

class AIProcess
{
public:
    BSPointerHandle<TESObjectREFR> FUN_140e75370() const; // the furniture the actor is using
    unsigned int GetFurnitureIndex() const;
};

class Actor : public TESObjectREFR
{
public:
    void ClearFurnitureReservation();

    // pCurrentProcess (offset 0x300) is not in the shared headers yet.
    AIProcess* QCurrentProcess() const { return *reinterpret_cast<AIProcess* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};

// src: PC_PDB_2019 0x140d79c90
void Actor::ClearFurnitureReservation()
{
    AIProcess* pProcess = QCurrentProcess();
    if (pProcess)
    {
        NiPointer<TESObjectREFR> spFurniture = GetReference(pProcess->FUN_140e75370());
        if (spFurniture)
            spFurniture->SetMarkerReserved(pProcess->GetFurnitureIndex(), this, false, false);
    }
}
}   // namespace f4m_140d79c90

// @f4 0x140d79d70
#pragma push_macro("VPAD10")
#pragma push_macro("VPAD40")
namespace f4m_140d79d70 {
// src: PC_PDB_2019 0x140d79d70

class NiRTTI;
extern const NiRTTI DAT_145ac7b00;
extern const float DAT_1458d08b4;
extern const float DAT_14371c560;
extern const float DAT_14371c548;

class Actor;
extern Actor* DAT_145aa4388;

class MemoryManager {
protected:
    static void UpdateInitState(char* apMemoryManager, unsigned int* apInitState);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);
    static MemoryManager* GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager* MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

class NiTimeController;

class NiObjectNET {
public:
    virtual ~NiObjectNET();
    uint64_t f08[0x60 / 8];
    float f68;
    float scale; // +0x6c

    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
};

#define VPAD10(n) virtual void v##n##_0(); virtual void v##n##_1(); virtual void v##n##_2(); virtual void v##n##_3(); virtual void v##n##_4(); virtual void v##n##_5(); virtual void v##n##_6(); virtual void v##n##_7(); virtual void v##n##_8(); virtual void v##n##_9()
#define VPAD40(n) VPAD10(n##0); VPAD10(n##1); VPAD10(n##2); VPAD10(n##3)

class NiTimeController {
public:
    virtual ~NiTimeController();
    VPAD10(a); VPAD10(b); VPAD10(c);
    virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void Start(float fTime); // +0x140 (40)
    virtual void v41();
    virtual void v42();
    virtual void SetTarget(NiObjectNET* pkTarget); // +0x158 (43)

    uint64_t f08;
    uint16_t m_uFlags;
    uint16_t pad12;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime; // +0x1c
    uint64_t f20[(0x48 - 0x20) / 8];
};

class BSSimpleScaleController : public NiTimeController {
public:
    BSSimpleScaleController();
    float fStartScale; // +0x48
    float fEndScale;   // +0x4c
    float fEndTime;    // +0x50
    uint32_t pad54;
};

class Actor {
public:
    virtual ~Actor();
    VPAD40(a); VPAD40(b); VPAD40(c);
    VPAD10(d);
    virtual void v131(); virtual void v132(); virtual void v133(); virtual void v134();
    virtual void v135(); virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual NiObjectNET* Get3D() const; // +0x460 (140)

    void StartFurnitureScaleAnim(float afTargetScale);
};

// src: PC_PDB_2019 0x140d79d70
void Actor::StartFurnitureScaleAnim(float afTargetScale)
{
    NiObjectNET* p3D = Get3D();
    if (!p3D) {
        return;
    }
    BSSimpleScaleController* pCtrl =
        static_cast<BSSimpleScaleController*>(p3D->GetController(&DAT_145ac7b00));
    if (!pCtrl) {
        void* pMem = MemoryManager::GetSingleton()->Allocate(sizeof(BSSimpleScaleController), 0, false);
        pCtrl = pMem ? new (pMem) BSSimpleScaleController() : 0;
        pCtrl->SetTarget(p3D);
    }
    pCtrl->fStartScale = Get3D()->scale;
    pCtrl->fEndScale = afTargetScale;
    pCtrl->m_fLoKeyTime = DAT_1458d08b4;
    pCtrl->fEndTime = DAT_1458d08b4 + (this == DAT_145aa4388 ? DAT_14371c560 : DAT_14371c548);
    pCtrl->Start(DAT_1458d08b4);
}
}   // namespace f4m_140d79d70
#pragma pop_macro("VPAD10")
#pragma pop_macro("VPAD40")
