#include "f4_common.h"
#include "MemoryManager.h"

// src: PC_PDB_2019 0x140b800f0 (function name)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

enum DifficultyLevel
{
    DIFFICULTY_VERY_EASY = 0,
    DIFFICULTY_LOW = 0,
    DIFFICULTY_EASY = 1,
    DIFFICULTY_NORMAL = 2,
    DIFFICULTY_HARD = 3,
    DIFFICULTY_VERY_HARD = 4,
    DIFFICULTY_SURVIVAL = 5,
    DIFFICULTY_TRUE_SURVIVAL = 6,
    DIFFICULTY_HIGH = 6,
};

enum WARNING_TYPES
{
    WARN_MENUS = 0x14,
};

// src: PDB 1.10.155 (class)
class Actor
{
public:
    virtual ~Actor();
};

// src: PDB 1.10.155 (members)
class PlayerCharacter : public Actor
{
public:
    DifficultyLevel GetDifficultyLevel() const;
    void SetDifficultyLevel(DifficultyLevel aeLevel, bool abShowMessage, bool abForce);
    bool IsPipboyLightOn() const;
    void ShowPipboyLight(bool abLightOn, bool abForce);
};

// src: PDB 1.10.155 (member)
namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

// src: PDB 1.10.155 (members)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// PlayerCharacter::pPlayer (src: PDB 1.10.155), the game's singleton smart pointer the shared map does not name
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PDB 1.10.155 (members, QValue, QHasValue, ClearValue)
template <class T>
class BSTOptional
{
public:
    T& QValue() { return AlignedBuffer; }
    bool QHasValue() const { return hasValue; }
    void ClearValue() { if (hasValue) hasValue = false; }

    T AlignedBuffer;  // 000
    bool hasValue;  // 004
};

// src: PDB 1.10.155 (members)
class StartMenuBase
{
public:
    virtual ~StartMenuBase();

    unsigned char unknown008[0x1f0];                            // 008
    BSTOptional<DifficultyLevel> CurrentDisplayDifficultyLevel;  // 1f8
    unsigned char unknown200[0x28];                              // 200
};

// src: PDB 1.10.155 (base, members)
class PauseMenu : public StartMenuBase
{
public:
    virtual ~PauseMenu();

protected:
    virtual void SaveSettings_Derived();

public:
    unsigned char unknown228[0x40];  // 228
};

// src: PDB 1.10.155 (members)
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;  // 000
};

// src: PDB 1.10.155 (members, operator())
class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback() {}
    virtual void operator()(char acResponse) = 0;
};

// src: PDB 1.10.155 (base, constructor, member)
class DefaultMessageBoxCallback : public IMessageBoxCallback
{
public:
    DefaultMessageBoxCallback(void (*afpCallback)(char)) : fpCallback(afpCallback) {}
    virtual void operator()(char acResponse);

    void (*fpCallback)(char);  // 010
};

// src: PDB 1.10.155 (base, member)
class MessageMenuManager
{
public:
    void Create(const char* apTitle, const char* apMessage, IMessageBoxCallback* apCallback, WARNING_TYPES aeWarning,
                const char* apButton1, const char* apButton2, const char* apButton3, const char* apButton4, bool abFlag);
};

// the MessageMenuManager singleton instance (src: PDB 1.10.155), a static the shared map does not name
extern MessageMenuManager* DAT_1458d0ae8;

namespace
{
    void SetToSurvivalConfirm(char acResponse);

    // src: PDB 1.10.155 (base, constructor, member)
    class ExitSurvivalModeCallback : public IMessageBoxCallback
    {
    public:
        ExitSurvivalModeCallback(DifficultyLevel aeLevel) : eLevel(aeLevel) {}
        virtual void operator()(char acResponse);

        DifficultyLevel eLevel;  // 010
    };
}

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// src: PC_PDB_2019 0x140003110 (the parameter apPtr)
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x140b800f0
void PauseMenu::SaveSettings_Derived()
{
    if (CurrentDisplayDifficultyLevel.QHasValue())
    {
        DifficultyLevel eDisplayed = CurrentDisplayDifficultyLevel.QValue();
        DifficultyLevel eCurrent = DAT_145aa4388->GetDifficultyLevel();
        if (eCurrent <= DIFFICULTY_VERY_HARD && eDisplayed == DIFFICULTY_TRUE_SURVIVAL)
        {
            DAT_1458d0ae8->Create("", "$SetToSurvivalConfirmMessage", new DefaultMessageBoxCallback(SetToSurvivalConfirm),
                                  WARN_MENUS, "$No", "$Yes", 0, 0, false);
        }
        else if (eCurrent == DIFFICULTY_TRUE_SURVIVAL && eDisplayed <= DIFFICULTY_VERY_HARD)
        {
            DAT_1458d0ae8->Create("", "$ExitSurvivalConfirmMessage", new ExitSurvivalModeCallback(eDisplayed),
                                  WARN_MENUS, "$No", "$Yes", 0, 0, false);
        }
        else
        {
            DAT_145aa4388->SetDifficultyLevel(eDisplayed, false, true);
        }
        CurrentDisplayDifficultyLevel.ClearValue();
    }
    if (DAT_145aa4388 && !PowerArmor::QActorInPowerArmor(*DAT_145aa4388) && DAT_145aa4388->IsPipboyLightOn())
    {
        DAT_145aa4388->ShowPipboyLight(false, false);
        DAT_145aa4388->ShowPipboyLight(true, false);
    }
}
