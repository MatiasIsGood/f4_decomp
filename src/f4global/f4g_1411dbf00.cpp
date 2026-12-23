#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSIntrusiveRefCounted.h"
#include "Setting.h"

class HandleManager;
class CombatPathController;

// The path's timers are measured against the current time, a global the engine keeps.
extern float DAT_145ac7a08;

class PathTimer : public AITimer
{
public:
    static float Time() { return DAT_145ac7a08; }
    // A target time of -FLT_MAX marks a timer that was never set.
    bool IsUnset() const { return fTargetTime <= -3.4028234663852886e+38f; }
    bool IsStarted() const { return -3.4028234663852886e+38f < fStartTime; }
    bool Check() const { return Time() - fStartTime >= fTargetTime; }
    void Restart() { fStartTime = Time(); }
    void Start(float afDuration) { fStartTime = Time(); fTargetTime = afDuration; }
};

extern SettingT<GameSettingCollection> fCombatPathingRetryWaitTime;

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

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

struct HandleEntry
{
    uint32_t uiHandleEntryBits;
    BSHandleRefObject* pPointer;
};

extern HandleEntry DAT_1438cd030[];  // BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::HandleEntries

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
        NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pPointer);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiHandleEntryBits & 0x4000000) || (rEntry.uiHandleEntryBits & 0x3e00000) != uiAge
                || (aspObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    NiPointer<T> spObject;
    T* pObject;  // Q14: matches the 16-byte stack slot of each CombatHandlePtr local in the game.
};

class CombatObject : public NiRefObject
{
protected:
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(void*) const = 0;
    virtual void LoadGame(void*) = 0;
};

class CombatPath;

class CombatPathController : public CombatObject
{
public:
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*) = 0;
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath* apPath);

    NiPointer<CombatPathController> spNextController;
};

class CombatPathStateChangeEvent;

class CombatEventSource
{
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
};

class CombatController : public CombatEventSource
{
public:
    using CombatEventSource::NotifyInternal;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9
    };
    enum SPEED {};

    void Repath();

protected:
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();

    bool CanRetryPath() const;
    void SetState(STATE aeState);
    void RetryPath();
    void Fail();
    bool StartRetryWaitTimer();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    PathTimer RetryTimer;
    PathTimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathStateChangeEvent
{
public:
    Actor* pAttacker;
    CombatPath* pPath;
    CombatPath::STATE eOldState;
    CombatPath::STATE eNewState;
};

// @f4-second-body 0x1411dc520
void CombatPath::SetState(STATE aeState)
{
    STATE eOldState = eState;
    if (eOldState == aeState)
        return;

    eState = aeState;

    switch (aeState)
    {
    case FOLLOWING:
        RetryTimer.fStartTime = -3.4028234663852886e+38f;
        break;
    case COMPLETED:
        for (CombatPathController* pController = spPathController; pController;)
        {
            CombatPathController* pNext = pController->spNextController;
            pController->Finish(this);
            pController = pNext;
        }
        break;
    case FAILED:
        for (CombatPathController* pController = spPathController; pController;)
        {
            CombatPathController* pNext = pController->spNextController;
            pController->Fail(this);
            pController = pNext;
        }
        break;
    default:
        break;
    }

    CombatHandlePtr<Actor> spActor(hActor);
    if (Actor* pActor = spActor)
    {
        CombatController* pCombatController = pActor->pCombatController;
        if (pCombatController && (static_cast<unsigned char>(static_cast<unsigned int>(Flags.Flags) >> 4) & 1) == 0)  // Q14: retain the byte-sized flag test.
        {
            CombatPathStateChangeEvent event = { pActor, this, eOldState, eState };
            pCombatController->NotifyInternal<const CombatPathStateChangeEvent>(event);
        }
    }
}

// @f4-second-body 0x1411dbea0
bool CombatPath::StartRetryWaitTimer()
{
    if (RetryTimer.IsUnset())
        return false;
    if (RetryTimer.IsStarted() && RetryTimer.Check())
        return false;
    if (!RetryTimer.IsStarted())
        RetryTimer.Restart();
    WaitTimer.Start(fCombatPathingRetryWaitTime.uValue.f);
    return true;
}


// src: PC_PDB_2019 0x1411dbf00
void CombatPath::RetryPath()
{
    if (eState == RETRYING || eState == REQUEUING || CanRetryPath())
    {
        if (eState == BUILDING || eState == QUEUED)
        {
            SetState(StartRetryWaitTimer() ? (eState == QUEUED ? REQUEUING : RETRYING) : FAILED);
            return;
        }
        if (WaitTimer.Check())
            Repath();
        return;
    }

    SetState(FAILED);
}
