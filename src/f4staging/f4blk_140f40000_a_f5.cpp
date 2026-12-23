// src/f4staging/f4blk_140f40000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140f4a130
namespace f4m_140f4a130 {
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();

    const char* pData;
};

class IDEvent
{
public:
    virtual ~IDEvent();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint32_t uiUnknown20;   // meaning unknown
    uint32_t uiUnknown24;   // set to 2 once the event is handled (meaning is a guess)
    BSFixedString strUserEvent;
    uint64_t uiUnknown30;   // meaning unknown
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;
};

class TutorialEvent
{
public:
    TutorialEvent(const BSFixedString& arEventName) : strEventName(arEventName), uiUnknown08(0) {}

    BSFixedString strEventName;
    uint64_t uiUnknown08;   // meaning unknown
};

template <class T>
class BSTEventSource
{
public:
    void Notify(const T& arEvent);
};

enum DEFAULT_OBJECT { DEFAULT_OBJECT_SNEAK = 0x30 };

struct ActionInput
{
    enum ACTIONPRIORITY { kPriority2 = 2 };
};

class PlayerCharacterState
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint32_t uiUnknown130;   // meaning unknown
    uint32_t uiMoveFlags;   // bits 0x3800 hold the sneak state (guess)

    bool IsSneaking() const { return (uiMoveFlags & 0x3800) == 0x800; }
};

class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class UI
{
public:

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    BSTEventSource<TutorialEvent> kTutorialEventSource;
};

class PlayerInputHandler
{
public:
    virtual ~PlayerInputHandler();

    uint64_t uiUnknown08;   // meaning unknown
};

class SneakHandler : public PlayerInputHandler
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

extern PlayerCharacterState* DAT_145aa4388;

extern PlayerControls* DAT_1459da218; // PlayerControls::pinstanceS (unbound in the map)
extern UI* DAT_1458d0898; // UI::pinstanceS (unbound in the map)

// src: PC_PDB_2019 0x140f4a130
void SneakHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        if (DAT_1459da218->DoAction(DEFAULT_OBJECT_SNEAK, ActionInput::kPriority2))
        {
            DAT_1458d0898->kTutorialEventSource.Notify(TutorialEvent(BSFixedString(DAT_145aa4388->IsSneaking() ? "SneakModeExited" : "SneakModeEntered")));
        }
    }
    const_cast<ButtonEvent*>(apEvent)->uiUnknown24 = 2;
}
}   // namespace f4m_140f4a130

// @f4 0x140f4aac0
namespace f4m_140f4aac0 {
class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    enum HandledResult { HR_UNHANDLED, HR_HANDLED_CONTINUE, HR_HANDLED_STOP };

    unsigned eDevice;
    int deviceID;
    unsigned eEventType;
    InputEvent* pNext;
    unsigned uiTimeCode;
    mutable HandledResult eHandled;

    void SetHandled(HandledResult result) const { eHandled = result; }
};

class IDEvent : public InputEvent
{
public:
    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

class ButtonEvent : public IDEvent
{
public:
    float fValue;
    float fHeldDownSecs;

    bool IsDown() const { return fValue != 0.0f; }
    bool IsPressed() const { return IsDown() && fHeldDownSecs == 0.0f; }
    bool IsReleased() const { return !IsDown() && fHeldDownSecs >= 0.0f; }
    bool IsHeld(float seconds) const { return IsDown() && fHeldDownSecs >= seconds; }
};

class BSInputEnableLayer;
class PlayerCharacter;
struct PlayerControlsData;

struct ActivateHandler
{
    unsigned char inputEventUser[0x10];
    PlayerControlsData* rData;
    bool InQuickContainer;
    unsigned char heldState[0xF];
    BSInputEnableLayer* spInputLayer;
    bool bPressRegistered;
    bool bButtonHoldDebounceGrab;
    bool bButtonHoldDebounceExitPowerArmor;
    bool bHeldButtonActionSuccess;

    void HandleNormalActivate(const ButtonEvent* apEvent);
    void DisableInput();
    bool CanActivateRegisteredPress(const PlayerCharacter& player) const;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned iBits;
};

template<class T, class Handle>
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template<class T>
class NiPointer
{
public:
    T* m_pObject;

    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ReferenceHandle GetHandle();

    template<class T>
    T* As()
    {
        return cFormType == T::FORM_TYPE ? static_cast<T*>(this) : nullptr;
    }

    unsigned char referenceData[0xe0];
};

enum GunState : unsigned { GUN_STATE_SIGHTED = 6, GUN_STATE_FIRING_SIGHTED = 8 };

class ActorState
{
public:
    virtual ~ActorState();
    unsigned nMoveMode : 14;
    unsigned nFlyState : 3;
    unsigned nLifeState : 4;
    unsigned movementFlags : 11;
    unsigned combatFlags : 14;
    GunState nGunState : 4;
    unsigned interactionFlags : 14;

    GunState GetGunState() const
    {
        return nGunState;
    }

    bool IsSighting() const
    {
        // Q14: A single offset mask recognizes both sighted gun states.
        const unsigned firingOffset = GUN_STATE_FIRING_SIGHTED - GUN_STATE_SIGHTED;
        const unsigned stateOffset = GetGunState() - GUN_STATE_SIGHTED;
        return (stateOffset & ~firingOffset) == 0;
    }
};

struct MagicTarget
{
    virtual ~MagicTarget();
    void* postUpdateDispelList;
    unsigned char ucFlags;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    enum { FORM_TYPE = 0x41 };

    bool IsOnMount() const;
    bool IsJumping();
    bool IsFalling();
    bool GetCanDoFavor(bool) const;
    void SetCommandState(bool, bool);
};

enum GrabType { GRAB_NONE, GRAB_NORMAL };

class PlayerCharacter : public Actor
{
public:
    unsigned char playerState[0xbb0];
    GrabType eGrabType;

    GrabType GetGrabType() const { return eGrabType; }

    Actor* GetActorDoingPlayerCommand();
    void GetAutoAimActor(NiPointer<Actor>&) const;
    bool ActivatePickRef();
    void StartGrabObject();
    void EndGrabObject();
};

template<class T>
struct HandleSmartPointer : NiPointer<T>
{
    using NiPointer<T>::m_pObject;

    explicit HandleSmartPointer(T* object)
    {
        m_pObject = object;
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~HandleSmartPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    void AssignTo(NiPointer<T>& destination) const
    {
        T* oldObject = destination.m_pObject;
        if (oldObject != m_pObject)
        {
            if (m_pObject)
                m_pObject->IncRefCount();
            destination.m_pObject = m_pObject;
            if (oldObject)
                oldObject->DecRefCount();
        }
    }
};

struct VATS
{
    unsigned char targetingState[0x40];
    unsigned eMode;
};

struct MenuTopicManager
{
    unsigned char topicState[0x4c];
    bool bMenuOpen;
};

class PlayerControls
{
public:
    unsigned char controlState[0x8a];
    bool bTogglePOV;
};

class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const ReferenceHandle&, NiPointer<T>&);

    static NiPointer<T> Resolve(const ReferenceHandle& handle, NiPointer<T>& pointer)
    {
        pointer.m_pObject = nullptr;
        GetSmartPointer(handle, pointer);
        return pointer;
    }
};

class ViewCasterBase
{
public:
    ReferenceHandle QActivatePickRef() const;
};

class ViewCaster : public ViewCasterBase
{
};

class BSInputEnableManager
{
public:
    bool OtherEventEnabled(unsigned) const;
};

class BGSSoundDescriptorForm;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor&);
    bool IsExitLocationClear(const Actor&, TESObjectREFR**);
    void SwitchFromPowerArmorStart(Actor&);
}

namespace ActorUtils
{
    bool PlayerCanCommandHealTarget(const Actor&);
}

namespace TESAudio
{
    BGSSoundDescriptorForm* GetNoActivationSound();
}

namespace UIUtils
{
    void PlayMenuSound(const BGSSoundDescriptorForm*, bool);
}

namespace SendHUDMessage
{
    void ShowHUDMessage(const char*, const char*, bool, bool);
}

extern unsigned DAT_145ad42d8;
extern BSFixedString DAT_145ad42d0;
extern const char DAT_142d490b0[];  // "ForceRelease"
extern float DAT_14379a840;
extern float DAT_14379a8e8;
extern ReferenceHandle DAT_1438cce04;
extern const char* DAT_143730d00;
extern MenuTopicManager* DAT_1458ceb30;
extern BSInputEnableManager* DAT_1458d0780;
extern VATS* DAT_1458e2a30;
extern ViewCaster* DAT_1458e2b30;
extern PlayerControls* DAT_1459da218;
extern bool DAT_145a60020;
extern unsigned DAT_145a6004c;
extern NiPointer<PlayerCharacter> DAT_145aa4388;

void FUN_141b41d40(BSFixedString*, const char*);
void FUN_142be5920();
int FUN_142936bcc(void (*)());

inline bool ActivateHandler::CanActivateRegisteredPress(const PlayerCharacter& player) const
{
    // Q14: Keep the gun-state snapshot separate from the registration test.
    const unsigned firingOffset = GUN_STATE_FIRING_SIGHTED - GUN_STATE_SIGHTED;
    const unsigned stateOffset = player.GetGunState() - GUN_STATE_SIGHTED;
    return bPressRegistered && (stateOffset & ~firingOffset) != 0;
}

// src: PC_PDB_2019 0x140f4aac0
void ActivateHandler::HandleNormalActivate(const ButtonEvent* apEvent)
{
    if (!(DAT_145ad42d8 & 1))
    {
        DAT_145ad42d8 |= 1;
        FUN_141b41d40(&DAT_145ad42d0, DAT_142d490b0);
        FUN_142936bcc(FUN_142be5920);
    }

    if (apEvent->QUserEvent().pData == DAT_145ad42d0.pData)
        return;

    if (apEvent->IsPressed())
    {
        bButtonHoldDebounceGrab = false;
        bButtonHoldDebounceExitPowerArmor = false;
        bHeldButtonActionSuccess = false;
    }

    if (apEvent->IsPressed() && !InQuickContainer)
    {
        bPressRegistered = true;
    }
    else if (!bButtonHoldDebounceGrab && apEvent->IsHeld(DAT_14379a840) &&
        !DAT_145aa4388->GetActorDoingPlayerCommand() && DAT_1458d0780->OtherEventEnabled(0x80))
    {
        if (DAT_145aa4388->eGrabType == GRAB_NONE)
        {
            DAT_145aa4388->StartGrabObject();
            bHeldButtonActionSuccess = DAT_145aa4388->eGrabType != GRAB_NONE;
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        bButtonHoldDebounceGrab = true;
    }

    NiPointer<TESObjectREFR> sppickRef;
    auto pickedObject = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Resolve(
        DAT_1458e2b30->QActivatePickRef(), sppickRef);

    if (!bButtonHoldDebounceExitPowerArmor && apEvent->IsHeld(DAT_14379a8e8) &&
        !DAT_145aa4388->GetActorDoingPlayerCommand())
    {
        const bool canExitWithTarget =
            DAT_1458e2b30->QActivatePickRef().iBits == DAT_1438cce04.iBits ||
            pickedObject.m_pObject->As<Actor>() != nullptr;

        if (DAT_145aa4388->eGrabType == GRAB_NONE && canExitWithTarget && !bHeldButtonActionSuccess &&
            PowerArmor::QActorInPowerArmor(*DAT_145aa4388) && !DAT_145aa4388->IsJumping() &&
            !DAT_145aa4388->IsFalling() && !DAT_145aa4388->IsOnMount() &&
            DAT_1458e2a30->eMode == 0)
        {
            if (!DAT_145aa4388->IsSighting() && !DAT_1459da218->bTogglePOV)
            {
                if (PowerArmor::IsExitLocationClear(*DAT_145aa4388, nullptr))
                {
                    PowerArmor::SwitchFromPowerArmorStart(*DAT_145aa4388);
                    bPressRegistered = false;
                }
                else
                {
                    UIUtils::PlayMenuSound(TESAudio::GetNoActivationSound(), true);
                    SendHUDMessage::ShowHUDMessage(DAT_143730d00, nullptr, true, true);
                }
            }
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
            bHeldButtonActionSuccess = true;
        }
        bButtonHoldDebounceExitPowerArmor = true;
    }

    if (apEvent->IsReleased())
    {
        NiPointer<Actor> spCompanionActor = { nullptr };
        DAT_145aa4388->GetAutoAimActor(spCompanionActor);
        if (!spCompanionActor.m_pObject && pickedObject.m_pObject)
        {
            Actor* actor = pickedObject.m_pObject->As<Actor>();
            if (actor)
            {
                HandleSmartPointer<Actor>(actor).AssignTo(spCompanionActor);
                pickedObject = sppickRef;
            }
        }
        const bool commandCompanion = spCompanionActor.m_pObject &&
            spCompanionActor.m_pObject->GetCanDoFavor(true) &&
            pickedObject.m_pObject == spCompanionActor.m_pObject &&
            !ActorUtils::PlayerCanCommandHealTarget(*spCompanionActor.m_pObject);

        if (DAT_145aa4388->GetActorDoingPlayerCommand() && DAT_145aa4388->ActivatePickRef())
        {
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        else if (commandCompanion)
        {
            if (spCompanionActor.m_pObject->nLifeState != 7 &&
                !DAT_1458ceb30->bMenuOpen)
            {
                spCompanionActor.m_pObject->SetCommandState(true, false);
                const ReferenceHandle companionHandle = spCompanionActor.m_pObject->GetHandle();
                DAT_145a6004c = companionHandle.iBits;
                DAT_145a60020 = true;
                bHeldButtonActionSuccess = DAT_145aa4388->GetActorDoingPlayerCommand() != nullptr;
                if (DAT_145aa4388->eGrabType == GRAB_NORMAL)
                    DAT_145aa4388->EndGrabObject();
            }
            apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
        }
        else if (!bHeldButtonActionSuccess)
        {
            const NiPointer<PlayerCharacter> player = DAT_145aa4388;
            if (player->GetGrabType() == GRAB_NORMAL)
            {
                player->EndGrabObject();
                apEvent->SetHandled(InputEvent::HR_HANDLED_STOP);
            }
            else if (CanActivateRegisteredPress(*player))
            {
                DisableInput();
                apEvent->SetHandled(DAT_145aa4388->ActivatePickRef() ?
                    InputEvent::HR_HANDLED_STOP : InputEvent::HR_HANDLED_CONTINUE);
            }
        }
        bPressRegistered = false;
        if (spCompanionActor.m_pObject)
        {
            spCompanionActor.m_pObject->DecRefCount();
            pickedObject = sppickRef;
        }
    }
    if (pickedObject.m_pObject)
        pickedObject.m_pObject->DecRefCount();
}
}   // namespace f4m_140f4aac0
