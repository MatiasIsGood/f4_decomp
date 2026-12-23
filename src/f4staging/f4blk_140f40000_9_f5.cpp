// src/f4staging/f4blk_140f40000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>

// @f4 0x140f49160
namespace f4m_140f49160 {
// src: PC_PDB_2019 0x140f49160
// AttackBlockHandler::HandleEvent: feeds one button event into the attack handlers. A debounced release is
// swallowed, a forced release ends every held attack, and any other event is checked for a dual attack and then
// dispatched to the left and the right attack handler.

namespace BSStringPool {
    class Entry;
}

// The members of the engine's interned string handle that this function uses.
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arRHS);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRHS);

    BSStringPool::Entry* pData;   // 0x0
};

extern const char DAT_142c4bb83[];   // ""

// The empty string the default input event starts with.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(DAT_142c4bb83);
    return empty;
}

namespace UserEvents
{
    const BSFixedString& QForceRelease();
    const BSFixedString& QPrimaryAttack();
    const BSFixedString& QSecondaryAttack();
}

// File-scope statics of the inlined UserEvents accessors this function uses.
extern BSFixedString DAT_145ad42c0;   // UserEvents::QDualAttack's "DualAttack"
extern unsigned int DAT_145ad42c8;    // init guard of that string
extern BSFixedString DAT_145ad42f0;   // UserEvents::QPrimaryAttack's "PrimaryAttack"
extern unsigned int DAT_145ad42f8;    // init guard of that string
extern BSFixedString DAT_145ad4310;   // UserEvents::QSecondaryAttack's "SecondaryAttack"
extern unsigned int DAT_145ad4318;    // init guard of that string
extern const char DAT_142d490a0[];    // "DualAttack"
extern const char DAT_142d490c8[];    // "PrimaryAttack"
extern const char DAT_142d490d8[];    // "SecondaryAttack"
void FUN_142be58d0();   // dynamic atexit destructor for "DualAttack"
void FUN_142be5980();   // dynamic atexit destructor for "PrimaryAttack"
void FUN_142be59a0();   // dynamic atexit destructor for "SecondaryAttack"

extern BSFixedString DAT_145b5cd80;   // IDEvent::DisabledEventSC, the user event of a disabled event

// The values the attack code stores in an input event (src: PDB 1.10.155).
enum INPUT_DEVICE_ID
{
    ID_NONE = -1
};

enum INPUT_EVENT_TYPE
{
    IET_BUTTON = 0,
    IET_NONE = 7
};

enum HANDLED_RESULT
{
    HR_UNHANDLED = 0,
    HR_HANDLED_CONTINUE = 1,
    HR_HANDLED_STOP = 2
};

class InputEvent
{
public:
    InputEvent()
        : eDevice(ID_NONE), deviceID(0), eEventType(IET_NONE), pNext(0), uiTimeCode(0xFFFFFFFF),
          eHandled(HR_UNHANDLED)
    {
    }
    virtual ~InputEvent() {}
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    void SetHandled(HANDLED_RESULT aeResult) const { eHandled = aeResult; }   // src: reasoned

    int eDevice;                       // 0x08
    int deviceID;                      // 0x0C
    int eEventType;                    // 0x10
    InputEvent* pNext;                 // 0x18
    unsigned int uiTimeCode;           // 0x20
    mutable HANDLED_RESULT eHandled;   // 0x24
};

class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(BSShaderDataEmptyPath()), iIDCode(-1), bDisabled(false) {}
    virtual bool HasIDCode() const { return true; }
    virtual const BSFixedString& QUserEvent() const { return bDisabled ? DAT_145b5cd80 : strUserEvent; }

    BSFixedString strUserEvent;   // 0x28
    int iIDCode;                  // 0x30
    bool bDisabled;               // 0x34
};

class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = IET_BUTTON; }
    ButtonEvent(const ButtonEvent& arEvent);

    bool IsDown() const { return fValue != 0.0f; }   // src: reasoned
    bool IsPressed() const { return IsDown() || fHeldDownSecs < 0.0f; }   // src: reasoned
    bool IsReleased() const { return !IsDown() && fHeldDownSecs >= 0.0f; }   // src: reasoned

    float fValue;         // 0x38
    float fHeldDownSecs;  // 0x3C
};

// The handler state HandleEvent reads, on top of the input user and held state bases (src: PDB 1.10.155).
class BSInputEventUser
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool bInputEventHandlingEnabled;   // 0x08
};

class PlayerInputHandler : public BSInputEventUser
{
public:
    void* pData;               // 0x10
    bool bInQuickContainer;    // 0x18
};

class HeldStateHandler : public PlayerInputHandler
{
public:
    bool bHeldStateActive;       // 0x20
    bool bTriggerReleaseEvent;   // 0x21
};

class AttackBlockHandler : public HeldStateHandler
{
public:
    void HandleEvent(const ButtonEvent* apEvent) override;

protected:
    void CheckForDualAttackInput(const ButtonEvent* apEvent, ButtonEvent& arOutEvent);
    void HandleDualAttackEvent(const ButtonEvent& arEvent);
    void HandleLeftAttackEvent(const ButtonEvent& arEvent);
    void HandleRightAttackEvent(const ButtonEvent& arEvent);
    bool PerformDualAttackCheck() const;

public:
    unsigned __int64 uiDualAttackStartTime;    // 0x28
    BSFixedString strDebounceEvent;            // 0x30
    int eCheckForPowerAttack;                  // 0x38
    unsigned int uiNumPowerAttacks;            // 0x3C
    void* pInitialDelay;                       // 0x40
    void* pSubsequentDelay;                    // 0x48
    float fAttackTimer;                        // 0x50
    unsigned __int64 uiRightAttackTimestamp;   // 0x58
    float fRightAttackHeldSeconds;             // 0x60
    float fRightAttackLastHeldSeconds;         // 0x64
    float fRightAttackLatchEngage;             // 0x68
    float fRightAttackLatchRelease;            // 0x6C
    bool bDebounce;                            // 0x70
    bool bCastAttemptMade;                     // 0x71
    bool bLeftAttackButtonHeld;                // 0x72
    bool bRightAttackButtonHeld;               // 0x73
    bool bRightAttackQueued;                   // 0x74
    bool bRightAttackPrevFrame;                // 0x75
    bool bSetAttackTimer;                      // 0x76
    bool bCheckPostMeleeActions;               // 0x77
    bool bCheckPostThrowActions;               // 0x78
};

void AttackBlockHandler::HandleEvent(const ButtonEvent* apEvent)
{
    if (bDebounce)
    {
        if (apEvent->IsPressed())
        {
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }

        if (apEvent->QUserEvent().pData == strDebounceEvent.pData)
        {
            bDebounce = false;
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }

        apEvent->SetHandled(HR_HANDLED_STOP);
        return;
    }

    if (bHeldStateActive)
    {
        const BSFixedString& rForceRelease = UserEvents::QForceRelease();
        if (apEvent->QUserEvent().pData == rForceRelease.pData)
        {
            {
                ButtonEvent dummyEvent;
                CheckForDualAttackInput(apEvent, dummyEvent);
                HandleDualAttackEvent(*apEvent);
                HandleLeftAttackEvent(*apEvent);
                HandleRightAttackEvent(*apEvent);
                bLeftAttackButtonHeld = false;
                bRightAttackButtonHeld = false;
            }
            apEvent->SetHandled(HR_HANDLED_STOP);
            return;
        }
    }

    {
        ButtonEvent attackEvent(*apEvent);

        if (PerformDualAttackCheck())
            CheckForDualAttackInput(apEvent, attackEvent);

        if ((DAT_145ad42c8 & 1) == 0)
        {
            DAT_145ad42c8 |= 1;
            new (&DAT_145ad42c0) BSFixedString(DAT_142d490a0);
            atexit(FUN_142be58d0);
        }
        if (attackEvent.QUserEvent().pData == DAT_145ad42c0.pData)
        {
            bLeftAttackButtonHeld = bRightAttackButtonHeld = !attackEvent.IsReleased();
            HandleDualAttackEvent(attackEvent);
            if (attackEvent.IsReleased())
            {
                bDebounce = true;
                const BSFixedString& rSecondaryAttack = UserEvents::QSecondaryAttack();
                strDebounceEvent = apEvent->QUserEvent().pData == rSecondaryAttack.pData
                                       ? UserEvents::QPrimaryAttack()
                                       : UserEvents::QSecondaryAttack();
            }
        }

        if ((DAT_145ad4318 & 1) == 0)
        {
            DAT_145ad4318 |= 1;
            new (&DAT_145ad4310) BSFixedString(DAT_142d490d8);
            atexit(FUN_142be59a0);
        }
        if (attackEvent.QUserEvent().pData == DAT_145ad4310.pData)
        {
            bLeftAttackButtonHeld = !attackEvent.IsReleased();
            HandleLeftAttackEvent(attackEvent);
        }

        if ((DAT_145ad42f8 & 1) == 0)
        {
            DAT_145ad42f8 |= 1;
            new (&DAT_145ad42f0) BSFixedString(DAT_142d490c8);
            atexit(FUN_142be5980);
        }
        if (attackEvent.QUserEvent().pData == DAT_145ad42f0.pData)
        {
            bRightAttackButtonHeld = !attackEvent.IsReleased();
            HandleRightAttackEvent(attackEvent);
        }
    }

    apEvent->SetHandled(HR_HANDLED_STOP);
}
}   // namespace f4m_140f49160
