// src/f4staging/f4blk_141270000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x1412781b0
namespace f4m_1412781b0 {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    // src: PC_PDB_2019
    ~BSFixedString();

    uint64_t unk00;
};

class HelpMessageManager
{
public:
    // An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
    class Data
    {
    public:
        uint64_t unk00;
        BSFixedString unk08;
        BSFixedString unk10;
        BSFixedString unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count);
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x1412781b0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = FUN_141b10ff0(this, newSize, sizeof(T));
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<HelpMessageManager::Data, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace f4m_1412781b0

// @f4 0x141278970
namespace f4m_141278970 {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    Allocator allocator;
    BSTArrayBase base;
};
// A dynamic array that keeps its first items inside itself.  src: PC_PDB_2019 (class name BSTSmallArray); layout
// src: modding community (CommonLibF4: capacity, the local flag in bit 31, then the storage)
template <class T, unsigned int LocalCount>
class BSTSmallArray {
public:
    BSTSmallArray() : capacityAndLocal(0x80000000) { FUN_141b10d00(&base); }
    unsigned int capacityAndLocal;
    union {
        void* heap;
        char local[LocalCount * sizeof(T)];
    } storage;
    BSTArrayBase base;
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* DAT_1458cec18;

struct RequestHUDModesEvent;
class UserEventEnabledEvent;
// The HUD mode request event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS, cBuffer)
extern BSTGlobalEvent::EventSource<RequestHUDModesEvent>* DAT_145adbc48;
extern uint64_t DAT_145adbc60[];
// The HUD mode request event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<RequestHUDModesEvent>* GetRequestHUDModesEventSource()
{
    if (!DAT_145adbc48) {
        DAT_145adbc48 = new (DAT_145adbc60) BSTGlobalEvent::EventSource<RequestHUDModesEvent>(DAT_1458cec18->eventSources);
    }
    return DAT_145adbc48;
}

// The layers of switched-off input.  src: PC_PDB_2019 (class name)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* sink);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* DAT_1458d0780;

// The loader of files in the background.  src: PC_PDB_2019 (class name)
class IOManager {
public:
    // src: PC_PDB_2019 (bound names)
    void Pause();
    void Resume();
};
// The IO manager singleton.  src: reasoned
extern IOManager* DAT_145fff088;

// The HUD's helpers.  src: PC_PDB_2019 (namespace name)
namespace HUDMenuUtils {
    // src: PC_PDB_2019 (bound name)
    void InitializeMarkerDistances();
}

// The power armor's 3D parts on the HUD.  src: PC_PDB_2019 (class name)
class PowerArmorGeometry {
public:
    // src: PC_PDB_2019 (bound name)
    PowerArmorGeometry();
};
// The power armor geometry, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS, cBuffer)
extern PowerArmorGeometry* DAT_145a601b0;
extern uint64_t DAT_145adbad0[];

// The HUD's 3D screen model.  src: PC_PDB_2019 (class name); layout src: reasoned (its renderer name at +10)
class HUDScreenModel {
public:
    uint8_t pad00[0x10];
    BSFixedString name;   // +10
};
// The HUD screen model singleton.  src: PC_PDB_2019 (HUDScreenModel* pinstanceS)
extern HUDScreenModel* DAT_145a60168;

class HUDComponentBase;
class HUDQuestVaultBoy;
class HUDObjectiveUpdates;
class HUDQuestUpdates;
class HUDTutorialText;
class HUDExperienceMeter;
class HUDMessages;
class HUDEnemyHealthMeter;
class HUDStealthMeter;
class FlashVaultBoyCondition;
class ExplosiveIndicators;
class DirectionalHitIndicators;
class HUDCrosshair;
class HUDRollover;
class FlashHitIndicator;
class HUDQuickContainer;
class HUDRadiationMeter;
class HUDLocationText;
class HUDPlayerHealthMeter;
class HUDCompass;
class HUDSubtitleText;
class HUDPerkVaultBoy;
class HUDCriticalMeter;
class HUDFlashLightWidget;
class HUDActionPointMeter;
class HUDActiveEffectsDisplay;
class HUDAmmoCounter;
class HUDExplosiveAmmoCounter;
class HUDPowerArmorLowBatterWarningText;
class HUDFatigueWarning;
class HUDFloatingQuestMarkers;

// The HUD.  src: PC_PDB_2019 (class name, bases and field names)
class HUDMenu : public GameMenuBase, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<RequestHUDModesEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    HUDMenu(const UIMessage& arMessage);
    virtual ~HUDMenu();

    // Whether the HUD shows the menus.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ShowMenuState {
        kShowMenu_None = 0,
    };

private:
    // src: PC_PDB_2019 (bound names)
    template <class T>
    void AddHUDObject(const char* path);
    void InitializeHUD();

public:
    BSTSmallArray<std::unique_ptr<HUDComponentBase>, 32> HUDObjectsA;   // +F0
    BSTArray<HUDModeType, BSTArrayHeapAllocator> HUDModesA;            // +200
    ShowMenuState eHUDShowMenuState;                                    // +218
};

// Builds the HUD: listens for HUD mode requests, loads its movie with the file loader paused, adds every part of
// the HUD, listens for input being switched on or off, makes the power armor parts on first use, and sets it up.
// src: PC_PDB_2019 0x141278970
HUDMenu::HUDMenu(const UIMessage&)
    : eHUDShowMenuState(kShowMenu_None)
{
    MemoryContextScope context(66);
    GetRequestHUDModesEventSource()->source.RegisterSink(this);
    uiMenuFlags |= 0x80c800;
    ucDepthPriority = 5;
    CustomRendererName = DAT_145a60168->name;
    DAT_145fff088->Pause();
    HUDMenuUtils::InitializeMarkerDistances();
    if (DAT_1458de410->LoadMovie(*this, pUIMovie, "HUDMenu", "root1", Scaleform::GFx::Movie::kExactFit, 0.0f)) {
        BSGFxObject::make_unique_ptr(filterHolder, MenuObj);
        AddHUDObject<HUDQuestVaultBoy>("HUDNotificationsGroup_mc.QuestVaultBoy_mc");
        AddHUDObject<HUDObjectiveUpdates>("HUDNotificationsGroup_mc.ObjectiveUpdates_mc");
        AddHUDObject<HUDQuestUpdates>("HUDNotificationsGroup_mc.QuestUpdates_mc");
        AddHUDObject<HUDTutorialText>("HUDNotificationsGroup_mc.TutorialText_mc");
        AddHUDObject<HUDExperienceMeter>("HUDNotificationsGroup_mc.XPMeter_mc");
        AddHUDObject<HUDMessages>("HUDNotificationsGroup_mc.Messages_mc");
        AddHUDObject<HUDEnemyHealthMeter>("TopCenterGroup_mc.EnemyHealthMeter_mc");
        AddHUDObject<HUDStealthMeter>("TopCenterGroup_mc.StealthMeter_mc");
        AddHUDObject<FlashVaultBoyCondition>("TopRightGroup_mc.VaultBoyCondition_mc");
        AddHUDObject<ExplosiveIndicators>("CenterGroup_mc.ExplosiveIndicatorBase_mc");
        AddHUDObject<DirectionalHitIndicators>("CenterGroup_mc.DirectionalHitIndicatorBase_mc");
        AddHUDObject<HUDCrosshair>("CenterGroup_mc.HUDCrosshair_mc");
        AddHUDObject<HUDRollover>("CenterGroup_mc.RolloverWidget_mc");
        AddHUDObject<FlashHitIndicator>("CenterGroup_mc.HitIndicator_mc");
        AddHUDObject<HUDQuickContainer>("CenterGroup_mc.QuickContainerWidget_mc");
        AddHUDObject<HUDRadiationMeter>("LeftMeters_mc.RadsMeter_mc");
        AddHUDObject<HUDLocationText>("LeftMeters_mc.LocationText_mc.RegionText");
        AddHUDObject<HUDPlayerHealthMeter>("LeftMeters_mc.HPMeter_mc");
        AddHUDObject<HUDCompass>("BottomCenterGroup_mc.CompassWidget_mc");
        AddHUDObject<HUDSubtitleText>("BottomCenterGroup_mc.SubtitleText_mc");
        AddHUDObject<HUDPerkVaultBoy>("BottomCenterGroup_mc.PerkVaultBoy_mc");
        AddHUDObject<HUDCriticalMeter>("BottomCenterGroup_mc.CritMeter_mc");
        AddHUDObject<HUDFlashLightWidget>("RightMeters_mc.FlashLightWidget_mc");
        AddHUDObject<HUDActionPointMeter>("RightMeters_mc.ActionPointMeter_mc");
        AddHUDObject<HUDActiveEffectsDisplay>("RightMeters_mc.HUDActiveEffectsWidget_mc");
        AddHUDObject<HUDAmmoCounter>("RightMeters_mc.AmmoCount_mc");
        AddHUDObject<HUDExplosiveAmmoCounter>("RightMeters_mc.ExplosiveAmmoCount_mc");
        AddHUDObject<HUDPowerArmorLowBatterWarningText>("RightMeters_mc.PowerArmorLowBatteryWarning_mc");
        AddHUDObject<HUDFatigueWarning>("RightMeters_mc.FatigueWarning_mc");
        AddHUDObject<HUDFloatingQuestMarkers>("FloatingQuestMarkerBase");
    }
    DAT_1458d0780->RegisterForUserEventEnabled(this);
    DAT_145fff088->Resume();
    if (!DAT_145a601b0) {
        DAT_145a601b0 = new (DAT_145adbad0) PowerArmorGeometry();
    }
    InitializeHUD();
}
}   // namespace f4m_141278970
