// src/f4staging/f4blk_140bb0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>

// @f4 0x140bbb180
namespace f4m_140bbb180 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class SPECIALMenu : public IMenu {
public:
    // SPECIALMenu::SPECIALMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    SPECIALMenu* FUN_140bb8780(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pSPECIALMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a SPECIALMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<SPECIALMenu, &g_pSPECIALMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x118);  // sizeof(SPECIALMenu)
    if (memory) {
        return static_cast<SPECIALMenu*>(memory)->FUN_140bb8780(message);
    }
    return 0;
}
}   // namespace f4m_140bbb180

// @f4 0x140bbba70
namespace f4m_140bbba70 {
// The engine's optional value.  src: PC_PDB_2019 (class name); layout src: reasoned (the flag after the value)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            value.~T();
            hasValue = false;
        }
    }
    union {
        T value;
    };
    bool hasValue;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A movie object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint32_t refCount;
};

// The input side of a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};

// What a menu does while it is open.  src: modding community (CommonLibF4 UI_MENU_FLAGS)
enum UI_MENU_FLAGS : unsigned int {
    kPausesGame = 1 << 0,
    kUsesMenuContext = 1 << 3,
    kTopmostRenderedMenu = 1 << 9,
    kAllowSaving = 1 << 11,
    kCustomRendering = 1 << 15,
    kUsesMovementToDirection = 1 << 27,
};

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: menuFlags at +58)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    uint8_t pad20[0x38];
    unsigned int menuFlags;   // +58
};

// The base of the game's full-screen menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the first member of
// StartMenuBase at +E0)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    virtual ~GameMenuBase();
public:
    uint8_t pad5C[0x80];
};

namespace UserEvents {
    // An input context.  src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound names)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// Lists and loads saved games.  src: PC_PDB_2019 (class name)
class UISaveLoadManager {
public:
    // src: PC_PDB_2019 (bound name)
    void Shutdown();
};
// The save/load manager.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* DAT_1459da208;

// The menu the main menu and its submenus share.  src: PC_PDB_2019 (class name and layout)
// A game difficulty.  src: PC_PDB_2019 (enum name)
enum DifficultyLevel {
};

class StartMenuBase : public GameMenuBase {
public:
    StartMenuBase();
    virtual ~StartMenuBase();

    std::unique_ptr<BSGFxShaderFXTarget> pMainPanel;   // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pVersionText;   // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pMainPanelBackground;   // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBackground;   // +F8
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBrackets;   // +100
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelList;   // +108
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelPlayerInfo;   // +110
    std::unique_ptr<BSGFxShaderFXTarget> pConfirmText;   // +118
    std::unique_ptr<BSGFxShaderFXTarget> pLevelText;   // +120
    std::unique_ptr<BSGFxShaderFXTarget> pPlaytimeText;   // +128
    std::unique_ptr<BSGFxShaderFXTarget> pLocationText;   // +130
    std::unique_ptr<BSGFxShaderFXTarget> pLevelMeter;   // +138
    std::unique_ptr<BSGFxShaderFXTarget> pModsLoadedText;   // +140
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsCategoryList;   // +148
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsList;   // +150
    std::unique_ptr<BSGFxShaderFXTarget> pDLCList;   // +158
    std::unique_ptr<BSGFxShaderFXTarget> pLoadingIcon;   // +160
    std::unique_ptr<BSGFxShaderFXTarget> pColorReference;   // +168
    std::unique_ptr<BSGFxShaderFXTarget> pSplashScreenText;   // +170
    std::unique_ptr<BSGFxShaderFXTarget> pControlsPanel;   // +178
    std::unique_ptr<BSGFxShaderFXTarget> pHelpPanelBackground;   // +180
    std::unique_ptr<BSGFxShaderFXTarget> pHelpListBackground;   // +188
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagPanel;   // +190
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagText;   // +198
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagIcon;   // +1A0
    std::unique_ptr<BSGFxShaderFXTarget> pBethesdaLogo;   // +1A8
    std::unique_ptr<BSGFxShaderFXTarget> pCharacterSelectList;   // +1B0
    std::unique_ptr<BSGFxShaderFXTarget> pRemapPrompt;   // +1B8
    std::unique_ptr<BSGFxShaderFXTarget> pSettingGuideText;   // +1C0
    std::unique_ptr<BSGFxShaderFXTarget> pBlackBackground;   // +1C8
    std::unique_ptr<BSGFxShaderFXTarget> pModManager;   // +1D0
    std::unique_ptr<BSGFxShaderFXTarget> pDLCImageSizer;   // +1D8
    std::unique_ptr<BSGFxShaderFXTarget> pDLCPanelBrackets;   // +1E0
    std::unique_ptr<BSGFxShaderFXTarget> pLoginObj;   // +1E8
    std::unique_ptr<BSGFxShaderFXTarget> pMotD;   // +1F0
    BSTOptional<DifficultyLevel> CurrentDisplayDifficultyLevel;   // +1F8
    Scaleform::GFx::Value SaveLoadPanelObj;                     // +200
    bool GameDataReady;                                         // +220
    bool bControlsChanged;                                      // +221
};

// The open start menu, and a flag.  src: reasoned
extern StartMenuBase* DAT_145a68af0;
extern bool DAT_145a68af8;

// Opens the start menu: sets its menu flags, pushes its input context and records it as the open start menu.
// src: PC_PDB_2019 0x140bbba70
StartMenuBase::StartMenuBase()
{
    menuFlags |= kPausesGame | kUsesMenuContext | kTopmostRenderedMenu | kAllowSaving | kCustomRendering
        | kUsesMovementToDirection;
    GameDataReady = false;
    bControlsChanged = false;
    DAT_1459da210->PushInputContext(UserEvents::INPUT_CONTEXT_ID(3));
    DAT_145a68af0 = this;
    DAT_145a68af8 = false;
}
}   // namespace f4m_140bbba70

// @f4 0x140bbbbe0
namespace f4m_140bbbbe0 {
// The engine's optional value.  src: PC_PDB_2019 (class name); layout src: reasoned (the flag after the value)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            value.~T();
            hasValue = false;
        }
    }
    union {
        T value;
    };
    bool hasValue;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A movie object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint32_t refCount;
};

// The input side of a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};

// What a menu does while it is open.  src: modding community (CommonLibF4 UI_MENU_FLAGS)
enum UI_MENU_FLAGS : unsigned int {
    kPausesGame = 1 << 0,
    kUsesMenuContext = 1 << 3,
    kTopmostRenderedMenu = 1 << 9,
    kAllowSaving = 1 << 11,
    kCustomRendering = 1 << 15,
    kUsesMovementToDirection = 1 << 27,
};

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: menuFlags at +58)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    uint8_t pad20[0x38];
    unsigned int menuFlags;   // +58
};

// The base of the game's full-screen menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the first member of
// StartMenuBase at +E0)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    virtual ~GameMenuBase();
public:
    uint8_t pad5C[0x80];
};

namespace UserEvents {
    // An input context.  src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound names)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// Lists and loads saved games.  src: PC_PDB_2019 (class name)
class UISaveLoadManager {
public:
    // src: PC_PDB_2019 (bound name)
    void Shutdown();
};
// The save/load manager.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* DAT_1459da208;

// The menu the main menu and its submenus share.  src: PC_PDB_2019 (class name and layout)
// A game difficulty.  src: PC_PDB_2019 (enum name)
enum DifficultyLevel {
};

class StartMenuBase : public GameMenuBase {
public:
    StartMenuBase();
    virtual ~StartMenuBase();

    std::unique_ptr<BSGFxShaderFXTarget> pMainPanel;   // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pVersionText;   // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pMainPanelBackground;   // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBackground;   // +F8
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBrackets;   // +100
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelList;   // +108
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelPlayerInfo;   // +110
    std::unique_ptr<BSGFxShaderFXTarget> pConfirmText;   // +118
    std::unique_ptr<BSGFxShaderFXTarget> pLevelText;   // +120
    std::unique_ptr<BSGFxShaderFXTarget> pPlaytimeText;   // +128
    std::unique_ptr<BSGFxShaderFXTarget> pLocationText;   // +130
    std::unique_ptr<BSGFxShaderFXTarget> pLevelMeter;   // +138
    std::unique_ptr<BSGFxShaderFXTarget> pModsLoadedText;   // +140
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsCategoryList;   // +148
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsList;   // +150
    std::unique_ptr<BSGFxShaderFXTarget> pDLCList;   // +158
    std::unique_ptr<BSGFxShaderFXTarget> pLoadingIcon;   // +160
    std::unique_ptr<BSGFxShaderFXTarget> pColorReference;   // +168
    std::unique_ptr<BSGFxShaderFXTarget> pSplashScreenText;   // +170
    std::unique_ptr<BSGFxShaderFXTarget> pControlsPanel;   // +178
    std::unique_ptr<BSGFxShaderFXTarget> pHelpPanelBackground;   // +180
    std::unique_ptr<BSGFxShaderFXTarget> pHelpListBackground;   // +188
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagPanel;   // +190
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagText;   // +198
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagIcon;   // +1A0
    std::unique_ptr<BSGFxShaderFXTarget> pBethesdaLogo;   // +1A8
    std::unique_ptr<BSGFxShaderFXTarget> pCharacterSelectList;   // +1B0
    std::unique_ptr<BSGFxShaderFXTarget> pRemapPrompt;   // +1B8
    std::unique_ptr<BSGFxShaderFXTarget> pSettingGuideText;   // +1C0
    std::unique_ptr<BSGFxShaderFXTarget> pBlackBackground;   // +1C8
    std::unique_ptr<BSGFxShaderFXTarget> pModManager;   // +1D0
    std::unique_ptr<BSGFxShaderFXTarget> pDLCImageSizer;   // +1D8
    std::unique_ptr<BSGFxShaderFXTarget> pDLCPanelBrackets;   // +1E0
    std::unique_ptr<BSGFxShaderFXTarget> pLoginObj;   // +1E8
    std::unique_ptr<BSGFxShaderFXTarget> pMotD;   // +1F0
    BSTOptional<DifficultyLevel> CurrentDisplayDifficultyLevel;   // +1F8
    Scaleform::GFx::Value SaveLoadPanelObj;                     // +200
    bool GameDataReady;                                         // +220
    bool bControlsChanged;                                      // +221
};

// The open start menu, and a flag.  src: reasoned
extern StartMenuBase* DAT_145a68af0;
extern bool DAT_145a68af8;

// Closes the start menu: drops its input context, shuts the save list down and frees its movie parts.
// src: PC_PDB_2019 0x140bbbbe0
StartMenuBase::~StartMenuBase()
{
    DAT_145a68af0 = 0;
    DAT_1459da210->PopInputContext(UserEvents::INPUT_CONTEXT_ID(3));
    UISaveLoadManager* saveLoadManager = DAT_1459da208;
    if (saveLoadManager) {
        saveLoadManager->Shutdown();
    }
}
}   // namespace f4m_140bbbbe0
