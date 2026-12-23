// src/f4staging/f4blk_140e30000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140e352d0
namespace f4m_140e352d0 {
class BGSAction;
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static void Destroy(const BSPointerHandle<T>& handle);
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCountAndHandle); }

    void DecRefCount()
    {
        const long count = _InterlockedExchangeAdd(&refCountAndHandle, -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    TESObjectREFR();
    BSPointerHandle<TESObjectREFR> GetHandle();

    void SetObjectReference(TESBoundObject* object)
    {
        typedef void (*SetBaseObject)(TESObjectREFR*, TESBoundObject*);
        (*reinterpret_cast<SetBaseObject* const*>(this))[0x550 / 8](this, object);
    }

private:
    unsigned char referenceData[0xe0];
};

void FUN_140153f00(TESForm* form);

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    void SetInitialPointer(T* value)
    {
        if (value) {
            value->IncRefCount();
            object = value;
        }
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

private:
    T* object;
};

class Actor : public TESObjectREFR {};
enum DEFAULT_OBJECT : int { kDefaultObjectCount = 0x18a };

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    BGSAction* GetAction(DEFAULT_OBJECT action) const { return objects[action]; }

private:
    unsigned char formData[0x20];
    BGSAction* objects[kDefaultObjectCount];
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const void* entry;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kHighPriority = 2 };
    struct Data {
        Data() : value(0.0f) {}

        float value;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data);

private:
    unsigned char inputData[0x20];
};

struct ActionEventNames {
    BSFixedString eventName;
    BSFixedString targetEventName;
};

class BGSActionData : public ActionInput, private ActionEventNames {
protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data)
        : ActionInput(priority, source, action, target, data), flags(0),
          sequence(nullptr), idle(nullptr), result(0), state(0) {}

public:
    virtual ~BGSActionData() {}

    bool HasIdle() const { return sequence || idle; }

private:
    uint32_t flags;
    __declspec(align(16)) void* sequence;
    void* idle;
    uint32_t result;
    unsigned char actionState[4];
    uint32_t state;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, const Data& data)
        : BGSActionData(priority, source, action, target, data) {}
    virtual ~TESActionData() {}
};

namespace BGSAnimationSystemUtils {
    bool RunActionOnActor(Actor& actor, TESActionData& actionData, bool queue);
}

extern const float DAT_14371acd0;

class HighProcessData {
public:
    unsigned char timingData[0x3e4];
    float specialIdleTimer;
    unsigned char animationData[0x189];
    bool specialIdleFailed;
};

class AIProcess {
public:
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeDefaultAction,
        TESBoundObject* apObject, TESObjectREFR* apRef);

private:
    void ResetSpecialIdleTimer()
    {
        if (pHigh)
            pHigh->specialIdleTimer = DAT_14371acd0;
    }

    unsigned char lowerProcessData[0x10];
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e352d0
bool AIProcess::FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeDefaultAction,
    TESBoundObject* apObject, TESObjectREFR* apRef)
{
    bool succeeded = false;
    if (pHigh) {
        NiPointer<TESObjectREFR> temporaryRef;
        if (!apRef && apObject) {
            void* memory = MemoryManager::Instance().Allocate(sizeof(TESObjectREFR), 16, true);
            if (memory)
                temporaryRef.SetInitialPointer(new (memory) TESObjectREFR);
            FUN_140153f00(temporaryRef.get());
            temporaryRef->SetObjectReference(apObject);
            apRef = temporaryRef.get();
        }

        BGSAction* action = BGSDefaultObjectManager::QInstance().GetAction(aeDefaultAction);
        TESActionData actionData(ActionInput::kHighPriority, &arActor, action, apRef, ActionInput::Data());
        if (BGSAnimationSystemUtils::RunActionOnActor(arActor, actionData, false) && actionData.HasIdle()) {
            pHigh->specialIdleFailed = false;
            ResetSpecialIdleTimer();
        } else {
            pHigh->specialIdleFailed = true;
        }

        if (temporaryRef.get())
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(temporaryRef->GetHandle());

        succeeded = !pHigh->specialIdleFailed;
    }

    return succeeded;
}
}   // namespace f4m_140e352d0

// @f4 0x140e358c0
namespace f4m_140e358c0 {
class TESPackage;
class ActorPackageData;
class MiddleLowProcessData;
class CachedValues;
class ObjectstoAcquire;
class BGSListForm;
class TESObjectREFR;
class Actor;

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

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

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
    static BSPointerHandle<T> CreateHandle(T* apObject);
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

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    unsigned int QLength() const;
    static const BSFixedString& QEmptyString();

    const char* pString;
};

enum ENUM_FORM_ID
{
    IDLM = 0x31 // idle marker
};

class TESForm
{
public:
    virtual ~TESForm();
    // Slots 1 to 49 are not called here.
    virtual void FormSlot01(); virtual void FormSlot02(); virtual void FormSlot03(); virtual void FormSlot04();
    virtual void FormSlot05(); virtual void FormSlot06(); virtual void FormSlot07(); virtual void FormSlot08();
    virtual void FormSlot09(); virtual void FormSlot10(); virtual void FormSlot11(); virtual void FormSlot12();
    virtual void FormSlot13(); virtual void FormSlot14(); virtual void FormSlot15(); virtual void FormSlot16();
    virtual void FormSlot17(); virtual void FormSlot18(); virtual void FormSlot19(); virtual void FormSlot20();
    virtual void FormSlot21(); virtual void FormSlot22(); virtual void FormSlot23(); virtual void FormSlot24();
    virtual void FormSlot25(); virtual void FormSlot26(); virtual void FormSlot27(); virtual void FormSlot28();
    virtual void FormSlot29(); virtual void FormSlot30(); virtual void FormSlot31(); virtual void FormSlot32();
    virtual void FormSlot33(); virtual void FormSlot34(); virtual void FormSlot35(); virtual void FormSlot36();
    virtual void FormSlot37(); virtual void FormSlot38(); virtual void FormSlot39(); virtual void FormSlot40();
    virtual void FormSlot41(); virtual void FormSlot42(); virtual void FormSlot43(); virtual void FormSlot44();
    virtual void FormSlot45(); virtual void FormSlot46(); virtual void FormSlot47(); virtual void FormSlot48();
    virtual void FormSlot49();
    virtual TESObjectREFR* IsReference();             // slot 51: a reference returns itself, other forms none
    virtual const TESObjectREFR* IsReference() const; // slot 50

    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESBoundObject : public TESForm
{
};

class BGSKeyword : public TESForm
{
};

class BGSAction : public BGSKeyword
{
};

// The idle marker's two keyword slots (offsets 0xd8 and 0xe0) are not in the shared headers yet.
class BGSIdleMarker : public TESBoundObject
{
public:
    BGSKeyword* QKeywordD8() const { return *reinterpret_cast<BGSKeyword* const*>(reinterpret_cast<const char*>(this) + 0xd8); }
    BGSKeyword* QKeywordE0() const { return *reinterpret_cast<BGSKeyword* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    // Slots 1 to 19 are not called here.
    virtual void HolderSlot01(); virtual void HolderSlot02(); virtual void HolderSlot03(); virtual void HolderSlot04();
    virtual void HolderSlot05(); virtual void HolderSlot06(); virtual void HolderSlot07(); virtual void HolderSlot08();
    virtual void HolderSlot09(); virtual void HolderSlot10(); virtual void HolderSlot11(); virtual void HolderSlot12();
    virtual void HolderSlot13(); virtual void HolderSlot14(); virtual void HolderSlot15(); virtual void HolderSlot16();
    virtual void HolderSlot17(); virtual void HolderSlot18(); virtual void HolderSlot19();
    virtual bool GetGraphVariableImplInt(const BSFixedString& arName, int& ariValue) const; // slot 20

    bool GetGraphVariableInt(const BSFixedString& arName, int& ariValue) const { return GetGraphVariableImplInt(arName, ariValue); }
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{
public:
    // data.objectReference (offset 0xe0) is not in the shared headers yet.
    TESBoundObject* GetObjectReference() const { return *reinterpret_cast<TESBoundObject* const*>(reinterpret_cast<const char*>(this) + 0xe0); }
};

class Actor : public TESObjectREFR
{
public:
    bool GetRequiresIdleStop() const;
};

namespace ActorUtils
{
bool ChangeAnimFlavor(Actor& arActor, const BGSKeyword* apKeyword);
}

namespace BGSAnimationSystemUtils
{
bool CancelLoadingIdle(const TESObjectREFR& arRef, const BSFixedString& arIdle);
}

// The reference a handle names, or none.
inline NiPointer<TESObjectREFR> GetReference(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spReference;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spReference);
    return spReference;
}

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Indices into the default object table (names from the executable's default object descriptions).
enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_ACTION_IDLE_STOP = 70,
    DEFAULT_OBJECT_ACTION_MOVE_START = 94,
    DEFAULT_OBJECT_ACTION_TURN_RIGHT = 96,
    DEFAULT_OBJECT_ACTION_TURN_LEFT = 97,
    DEFAULT_OBJECT_ACTION_IDLE_STOP_INSTANT = 105,
    DEFAULT_OBJECT_COUNT = 394
};

class BGSDefaultObjectManager : public TESForm
{
public:
    static BGSDefaultObjectManager& QInstance() { return BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance(); }

    template <class T>
    T* GetDefaultObject(DEFAULT_OBJECT eObject) const
    {
        return static_cast<T*>(pDefaultObjectA[eObject]);
    }

    TESForm* pDefaultObjectA[DEFAULT_OBJECT_COUNT];
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_0 = 0
    };

    struct Data
    {
        Data(float afValue) { Data* ap[1] = { this }; ap[0]->fValue = afValue; }

        float fValue;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data akData);

public:
    NiPointer<TESObjectREFR> spRef;
    NiPointer<TESObjectREFR> spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data kData;
};

// What an action produced: the animation events to send and the idle sequence chosen (member names as in the modding
// community's Skyrim layout, which this one extends).
class ActionOutput
{
public:
    ActionOutput() : eResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0), uiValue30(0) {}

    BSFixedString kAnimEvent;
    BSFixedString kTargetAnimEvent;
    unsigned int eResult;
    void* pSequence;
    void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    unsigned int uiValue2C;
    unsigned int uiValue30;
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, Data(0.0f))
    {
    }
    virtual ~BGSActionData() {}
    virtual bool DoIt() = 0;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef)
    {
    }
    virtual bool DoIt();
};

// Offsets in the process data that are not in the shared headers yet.
class MiddleHighProcessData
{
public:
    bool& QIdleStopFlag() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x4b2); }
};

class HighProcessData
{
public:
    char cData000[0x178];
    BSPointerHandle<TESObjectREFR> hHandle178;
    char cData17C[0x420 - 0x17c];
    BSFixedString kLoadingIdle;
};

class ActorPackage
{
public:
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

class AIProcess
{
public:
    bool StopCurrentIdle(Actor& arActor, bool abInstant, bool abKillFlavor);
    BSPointerHandle<TESObjectREFR> FUN_140e2a230() const; // the target handle
    BSPointerHandle<TESObjectREFR> FUN_140e2a250() const; // the idle target handle (GetIdleTarget in the 2019 symbols)
    void FUN_140e73b90(bool abValue);                     // SetFleeing in the 2019 symbols
    void SetIdleStopFlag(bool abValue) { pMiddleHigh->QIdleStopFlag() = abValue; }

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
extern const BSFixedString DAT_1458d5078;            // the graph variable name "iSyncIdleLocomotion"
extern const BSFixedString DAT_1458d5080;            // the graph variable name "iSyncTurnState"

// src: PC_PDB_2019 0x140e358c0
bool AIProcess::StopCurrentIdle(Actor& arActor, bool abInstant, bool abKillFlavor)
{
    bool bIdleRunning = true;
    if (pMiddleHigh && (!pHigh || pHigh->hHandle178 == DAT_1438cce04))
    {
        NiPointer<TESObjectREFR> spidletarget = GetReference(FUN_140e2a250());
        if (abKillFlavor && spidletarget)
        {
            TESBoundObject* pBase = spidletarget->GetObjectReference();
            if (pBase->cFormType == IDLM)
            {
                BGSIdleMarker* pMarker = static_cast<BGSIdleMarker*>(pBase);
                if (pMarker->QKeywordD8())
                    ActorUtils::ChangeAnimFlavor(arActor, 0);
                if (pMarker->QKeywordE0())
                    ActorUtils::ChangeAnimFlavor(arActor, 0);
            }
        }
        SetIdleStopFlag(false);
        NiPointer<TESObjectREFR> sptarget = GetReference(FUN_140e2a230());
        TESObjectREFR* pTarget = pItemBeingUsed ? pItemBeingUsed->IsReference() : sptarget.get();
        // <<SEL
        BGSAction* pAction;
        if (!abInstant)
        {
            pAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_IDLE_STOP);
        }
        else
        {
            pAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_IDLE_STOP_INSTANT);
            if (pAction)
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY_0, &arActor, pAction, pTarget);
                if (actionData.DoIt())
                    bIdleRunning = false;
            }
            if (!bIdleRunning)
            {
                BGSAction* pMoveTurnAction = 0;
                int isyncIdleLocomotion = 0;
                if (arActor.GetGraphVariableInt(DAT_1458d5078, isyncIdleLocomotion) && isyncIdleLocomotion == 1)
                {
                    pMoveTurnAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_MOVE_START);
                }
                else
                {
                    int isyncTurnState = 1;
                    if (arActor.GetGraphVariableInt(DAT_1458d5080, isyncTurnState))
                    {
                        if (isyncTurnState == 0)
                            pMoveTurnAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_TURN_RIGHT);
                        else if (isyncTurnState == 2)
                            pMoveTurnAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_TURN_LEFT);
                    }
                }
                if (pMoveTurnAction)
                {
                    TESActionData moveTurnActionData(ActionInput::ACTIONPRIORITY_0, &arActor, pMoveTurnAction, pTarget);
                    moveTurnActionData.DoIt();
                }
            }
            else
                pAction = BGSDefaultObjectManager::QInstance().GetDefaultObject<BGSAction>(DEFAULT_OBJECT_ACTION_IDLE_STOP);
        }
        if (!abInstant || bIdleRunning)
        {
            TESActionData actionData(ActionInput::ACTIONPRIORITY_0, &arActor, pAction, pTarget);
            if (!actionData.DoIt() && abInstant)
                SetIdleStopFlag(arActor.GetRequiresIdleStop());
        }
        // SEL>>
        if (!abInstant && pHigh && pHigh->kLoadingIdle.QLength())
        {
            BGSAnimationSystemUtils::CancelLoadingIdle(arActor, pHigh->kLoadingIdle);
            pHigh->kLoadingIdle = BSFixedString::QEmptyString();
        }
        FUN_140e73b90(false);
    }
    return !bIdleRunning;
}
}   // namespace f4m_140e358c0

// @f4 0x140e35ff0
namespace f4m_140e35ff0 {
// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// A BSTArray of event sinks on the heap allocator.
struct Unknown140d96eb0SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// An event source.  src: PC_PDB_2019 (BSTEventSource layout)
template <class T>
struct BSTEventSource {
    BSSpinLock lock;
    Unknown140d96eb0SinkArray sinks;
    Unknown140d96eb0SinkArray pendingRegisters;
    Unknown140d96eb0SinkArray pendingUnregisters;
    int8_t notifying;
};

// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 ActorValueOwner
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};


// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

struct MiddleLowProcessData;
struct HighProcessData;

// Process data of actors in the middle-high and high process levels.  src: PC_PDB_2019 MiddleHighProcessData
struct MiddleHighProcessData {
    // Fields before 0xb8 are not used here.
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    NiPoint3 Rotation;
    NiPoint3 RotationSpeed;
    NiPoint3 ActorMountPosition;
    NiPoint3 FurniturePathPoint;
    NiPoint3 lastSeenPosition;
};

// The process data of an actor.  src: PC_PDB_2019 AIProcess
class AIProcess {
public:
    void SetLastSeenLocationFromTarget();

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    // Fields from 0x18 to 0xbc are not used here.
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Remembers where the target is now as the place it was last seen.  Only high-process actors keep it.
// src: PC_PDB_2019 0x140e35ff0
void AIProcess::SetLastSeenLocationFromTarget()
{
    if (pHigh) {
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
        if (sptarget) {
            pMiddleHigh->lastSeenPosition = sptarget->data.Location;
        }
    }
}
}   // namespace f4m_140e35ff0
