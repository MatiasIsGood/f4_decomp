// src/f4staging/f4blk_1412a0000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>

// @f4 0x1412ab100
namespace f4m_1412ab100 {
// src: PC_PDB_2019 0x1412ab100 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, enumerator and parameter names, layouts, virtual
// slots; the memory context guard, the user event helpers with their local strings, the singletons and their members)

// src: PDB 1.10.155 (enumeration, the enumerator used here)
enum MEM_CONTEXT
{
    MC_UI_SYSTEM = 0x42
};

// src: PDB 1.10.155 (member, constructor and its parameters, destructor): files the thread's allocations under one
// context while it lives (the thread's context is the shared Setting.h's placeholder)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(DAT_146a8c9c0);
        DAT_146a8c9c0 = memContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (member)
struct BSStringPool
{
    struct Entry;
};

// src: PDB 1.10.155 (member, the constructor from a C string, the destructor, the comparison)
class BSFixedString
{
public:
    BSFixedString(const char*);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    BSStringPool::Entry* pData;
};

// src: f4decomp symbol map (QPause 0x1412ac430, QConsole 0x1412ac1d0, QVATS, QConsoleToggles, QCameraPath); the names
// of the user events, each a function-local static of its function
namespace UserEvents
{
    const BSFixedString& QPause();
    const BSFixedString& QConsole();
    const BSFixedString& QVATS();
    const BSFixedString& QConsoleToggles();
    const BSFixedString& QCameraPath();

    // src: PDB 1.10.155 (enumeration, the enumerators used here)
    enum USER_EVENT_FLAG
    {
        UEF_MENU = 8,
        UEF_FIGHTING = 0x40,
        UEF_VATS = 0x800
    };
}

// src: PDB 1.10.155 (namespace, enumeration, the enumerator used here)
namespace OtherInputEvents
{
    enum OTHER_EVENT_FLAG
    {
        OEF_VATS = 0x10
    };
}

extern unsigned int DAT_145adc298;    // QPause's guard bit
extern BSFixedString DAT_145adc290;   // QPause's PauseStr (src: PDB 1.10.155)
void FUN_142bf5040();                 // PauseStr's destructor, run at exit
extern unsigned int DAT_145adc248;    // QConsole's guard bit
extern BSFixedString DAT_145adc240;   // QConsole's ConsoleStr (src: PDB 1.10.155)
void FUN_142bf4ff0();                 // ConsoleStr's destructor, run at exit

// The function-local static of UserEvents::QPause, which the game inlines here, written out as the compiler generates it
// (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& UserEvents::QPause()
{
    if ((DAT_145adc298 & 1) == 0)
    {
        DAT_145adc298 |= 1;
        new (&DAT_145adc290) BSFixedString("Pause");
        atexit(FUN_142bf5040);
    }
    return DAT_145adc290;
}

// The function-local static of UserEvents::QConsole, which the game inlines here, written out as the compiler generates
// it (guard bit, construction, registration), because the checker binds only placeholders.
inline const BSFixedString& UserEvents::QConsole()
{
    if ((DAT_145adc248 & 1) == 0)
    {
        DAT_145adc248 |= 1;
        new (&DAT_145adc240) BSFixedString("Console");
        atexit(FUN_142bf4ff0);
    }
    return DAT_145adc240;
}

// src: PDB 1.10.155 (members, enumeration and the enumerator used here, virtual slots 1 and 2)
class InputEvent
{
public:
    enum HANDLED_RESULT
    {
        HR_HANDLED_STOP = 2
    };

    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint8_t unknown008[0x1c];
    mutable HANDLED_RESULT eHandled;
};

// src: PDB 1.10.155 (members, QReleased)
class ButtonEvent : public InputEvent
{
public:
    bool QReleased(float heldSeconds) const { return fValue == 0.0f && fHeldDownSecs >= heldSeconds; }

    uint8_t unknown028[0x10];
    float fValue;
    float fHeldDownSecs;
};

// src: PDB 1.10.155 (UserEventEnabled, OtherEventEnabled and its parameter, BSTSingletonSDM's QInstance)
class BSInputEnableManager
{
public:
    static BSInputEnableManager& QInstance();

    bool UserEventEnabled(unsigned int) const;
    bool OtherEventEnabled(unsigned int auiOtherEventFlags) const;
};

extern BSInputEnableManager* DAT_1458d0780;   // the input enable manager's singleton

inline BSInputEnableManager& BSInputEnableManager::QInstance()
{
    return *DAT_1458d0780;
}

// src: PDB 1.10.155 (member at 0x40, its enumeration and the enumerator used here, BSTSingletonSDM's QInstance)
class VATS
{
public:
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE = 0
    };

    static VATS& QInstance();

    uint8_t unknown000[0x40];
    VATS_MODE_ENUM eMode;
};

extern VATS* DAT_1458e2a30;   // the VATS singleton

inline VATS& VATS::QInstance()
{
    return *DAT_1458e2a30;
}

// src: PDB 1.10.155 (member, BSTAtomicValue)
template <class T>
class BSTAtomicValue
{
public:
    T Value;
};

// src: PDB 1.10.155 (members at 0x1e0 / 0x1e8, QMenuMode, QPauseMenuDisabled, BSTSingletonSDM's QInstance)
class UI
{
public:
    static UI& QInstance();

    bool QMenuMode() const { return uiMenuMode > 0; }
    bool QPauseMenuDisabled() const { return _PauseMenuDisableCt.Value > 0; }

    uint8_t unknown000[0x1e0];
    unsigned int uiMenuMode;
    uint8_t unknown1e4[0x4];
    BSTAtomicValue<unsigned int> _PauseMenuDisableCt;
};

extern UI* DAT_1458d0898;   // the UI singleton

inline UI& UI::QInstance()
{
    return *DAT_1458d0898;
}

// src: PDB 1.10.155 (member at 0x1c6, BSTSingletonSDM's QInstance)
class PipboyManager
{
public:
    static PipboyManager& QInstance();

    uint8_t unknown000[0x1c6];
    bool bPipboyOpening;
};

extern PipboyManager* DAT_1459d9dd0;   // the Pip-Boy manager's singleton

inline PipboyManager& PipboyManager::QInstance()
{
    return *DAT_1459d9dd0;
}

// src: PDB 1.10.155 (QInstance, slots 1 to 5)
class BSGameStreamUtility
{
public:
    static BSGameStreamUtility& QInstance();

    virtual ~BSGameStreamUtility();
    virtual bool IsChunkInstalled(unsigned int);
    virtual void doInitialize(bool, bool, unsigned int, unsigned int, unsigned int, bool, bool);
    virtual void doDestroy();
    virtual float doGetInstallProgress();
    virtual bool doGetAllGameDataAvailable();
};

// src: PDB 1.10.155 (GetPowerArmorState)
class ExtraDataList
{
public:
    char GetPowerArmorState() const;
};

// src: PDB 1.10.155 (member, operator->)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (enumeration, the enumerators used here)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2
};

// src: PDB 1.10.155 (member bit fields, GetLifeState)
class ActorState
{
public:
    virtual ~ActorState();

    ACTOR_LIFE_STATE GetLifeState() const { return static_cast<ACTOR_LIFE_STATE>(nLifeState); }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
};

// src: PDB 1.10.155 (enumeration, the enumerator used here)
enum DifficultyLevel
{
    DIFFICULTY_TRUE_SURVIVAL = 6
};

// src: PDB 1.10.155 (member at 0x100); a private stand-in until include/ has the reference types
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    uint8_t unknown008[0xf8];
    BSTSmartPointer<ExtraDataList> spExtraList;
    uint8_t unknown108[0x20];
};

// src: PDB 1.10.155 (bases: the ActorState base at 0x128)
class Actor : public TESObjectREFR, public ActorState
{
};

// src: PDB 1.10.155 (base, GetDifficultyLevel)
class PlayerCharacter : public Actor
{
public:
    DifficultyLevel GetDifficultyLevel() const;
};

// src: PDB 1.10.155 (member, operator->, the test)
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter> DAT_145aa4388;   // pPlayer (src: PDB 1.10.155)

// src: PDB 1.10.155 (class and function names)
class VATSMenu
{
public:
    static void HandleMenuButton(const ButtonEvent&);
};

// src: PDB 1.10.155 (class and function names)
class Console
{
public:
    static void ToggleOpenConsole();
    static void ToggleOpenConsoleToggles();
};

// src: PDB 1.10.155 (class and function names)
class PauseMenu
{
public:
    static void TogglePauseMenu();
};

// src: PDB 1.10.155 (class and function names)
class BGSSaveLoadManager
{
public:
    void BufferSceneScreenShot();
};

extern BGSSaveLoadManager* DAT_145a735c8;   // pSaveLoadManager (src: PDB 1.10.155)

// src: PDB 1.10.155 (namespace and function names)
namespace SettingHandlerMap
{
    void SettingUpdated(const Setting&);
}

// src: f4decomp symbol map (the two settings)
extern SettingT<INISettingCollection> bCameraPathStart;
extern SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival;

extern bool DAT_145adbfa4;   // MainMenu::bNewGameSelected (src: PDB 1.10.155)
extern bool DAT_145adc1e0;   // MenuOpenHandler::bMenuOpenedThisFrame (src: PDB 1.10.155)

// src: PDB 1.10.155 (base, slot 8)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
};

// src: PDB 1.10.155 (struct, base, HandleEvent)
struct MenuOpenHandler : public BSInputEventUser
{
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// Opens the menus the buttons ask for: VATS while the player is alive and out of menus, then on release the console
// and its toggles (in survival only when the setting allows), the camera path, and the pause menu.
void MenuOpenHandler::HandleEvent(const ButtonEvent* apEvent)
{
    AutoMemContext memContext(MC_UI_SYSTEM, false, __FILE__, __LINE__);
    const bool pauseOrConsole =
        apEvent->QUserEvent() == UserEvents::QPause() || apEvent->QUserEvent() == UserEvents::QConsole();
    const bool menusAllowed = BSInputEnableManager::QInstance().UserEventEnabled(UserEvents::UEF_MENU) &&
        VATS::QInstance().eMode == VATS::VATS_MODE_NONE;
    const bool playerDying = DAT_145aa4388 &&
        (DAT_145aa4388->GetLifeState() == ACTOR_LIFE_STATE_DYING || DAT_145aa4388->GetLifeState() == ACTOR_LIFE_STATE_DEAD);
    const int powerArmorState = DAT_145aa4388 ? DAT_145aa4388->spExtraList->GetPowerArmorState() : 0;

    if (!UI::QInstance().QMenuMode() && !playerDying && apEvent->QUserEvent() == UserEvents::QVATS() &&
        BSInputEnableManager::QInstance().UserEventEnabled(UserEvents::UEF_VATS | UserEvents::UEF_FIGHTING) &&
        BSInputEnableManager::QInstance().OtherEventEnabled(OtherInputEvents::OEF_VATS) &&
        (powerArmorState == 0 || powerArmorState == 2 || powerArmorState == 7))
    {
        VATSMenu::HandleMenuButton(*apEvent);
        DAT_145adc1e0 = true;
    }
    else if (apEvent->QReleased(0.0f) && !DAT_145adc1e0 && (menusAllowed || pauseOrConsole))
    {
        if (DAT_145aa4388->GetDifficultyLevel() != DIFFICULTY_TRUE_SURVIVAL || bEnableConsoleMenuDuringSurvival.uValue.b)
        {
            if (apEvent->QReleased(0.0f) && apEvent->QUserEvent() == UserEvents::QConsole() &&
                BSGameStreamUtility::QInstance().doGetAllGameDataAvailable())
            {
                Console::ToggleOpenConsole();
                DAT_145adc1e0 = true;
            }
            if (apEvent->QReleased(0.0f) && apEvent->QUserEvent() == UserEvents::QConsoleToggles() &&
                BSGameStreamUtility::QInstance().doGetAllGameDataAvailable())
            {
                Console::ToggleOpenConsoleToggles();
                DAT_145adc1e0 = true;
            }
        }
        if (!UI::QInstance().QMenuMode() && !playerDying && apEvent->QUserEvent() == UserEvents::QCameraPath())
        {
            bCameraPathStart.uValue.b = true;
            SettingHandlerMap::SettingUpdated(bCameraPathStart);
        }
        else if (apEvent->QUserEvent() == UserEvents::QPause() && !UI::QInstance().QPauseMenuDisabled() &&
            !PipboyManager::QInstance().bPipboyOpening && !DAT_145adbfa4)
        {
            DAT_145a735c8->BufferSceneScreenShot();
            PauseMenu::TogglePauseMenu();
            DAT_145adc1e0 = true;
        }
    }
    apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
}
}   // namespace f4m_1412ab100

// @f4 0x1412ab7f0
namespace f4m_1412ab7f0 {
// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

// The base of every input event.
class IDEvent
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual const BSFixedString* GetUserEvent() const;

    unsigned int device;            // 0x08
    unsigned int unk0C;             // 0x0C
    void* unk10;                    // 0x10
    void* unk18;                    // 0x18
    unsigned int unk20;             // 0x20
    unsigned int unk24;             // 0x24
    void* unk28;                    // 0x28
    unsigned int id;                // 0x30
    unsigned int unk34;             // 0x34
};

// One button of a device: its value and how long it has been held.
class ButtonEvent : public IDEvent
{
public:
    float fValue;                   // 0x38
    float fHeldDownSecs;            // 0x3C
};

// src: PC_PDB_2019 0x1412ab7f0
// Receives the input events of the interface.
class BSInputEventUser
{
public:
    virtual void Slot0();

    void* unk08;                    // 0x08
};

// src: PC_PDB_2019 0x1412ab7f0
class ScreenshotHandler : public BSInputEventUser
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool bScreenshotQueued;         // 0x10
    bool bMultiScreenshotQueued;    // 0x11
};

// The thread's memory context.
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern unsigned int DAT_145adc2c8;      // guard of ScreenshotStr
extern BSFixedString DAT_145adc2c0;     // ScreenshotStr
extern void FUN_142bf5070();            // destructor of ScreenshotStr

// Files what is allocated inside a scope under the given memory context, and restores the old one at its end.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(unsigned int a_context)
        : m_oldContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = a_context;
    }

    ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = m_oldContext;
    }

private:
    unsigned int m_oldContext;
};

// src: PC_PDB_2019 0x1412ab7f0
void ScreenshotHandler::HandleEvent(const ButtonEvent* apEvent)
{
    ScopedMemoryContext memoryContext(0x42);

    if (apEvent->fValue == 0.0f && apEvent->fHeldDownSecs >= 0.0f)
    {
        // Q14: initialisation of the local static ScreenshotStr, written out.
        unsigned int flags = DAT_145adc2c8;
        if ((flags & 1) == 0)
        {
            flags |= 1;
            DAT_145adc2c8 = flags;
            new (&DAT_145adc2c0) BSFixedString("Screenshot");
            atexit(FUN_142bf5070);
        }

        bScreenshotQueued = apEvent->GetUserEvent()->pData == DAT_145adc2c0.pData;
    }
    const_cast<ButtonEvent*>(apEvent)->unk24 = 2;
}
}   // namespace f4m_1412ab7f0
