// src/f4staging/f4blk_140a10000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140a1c990
namespace f4m_140a1c990 {
namespace Scaleform {
namespace GFx {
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

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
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
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
struct ApplyColorUpdateEvent;

// A movie object the game holds.  src: PC_PDB_2019 (class name and layout)
class BSGFxDisplayObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad08[0x48];
};
// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name, bases and field names)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableVerticalGradient();

    uint8_t ShaderFX[0x38];                                  // +58
    PointerArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;     // +90
    HUDColorTypes eHUDColorType;                             // +A8
    BackgroundColorTypes eBackgroundColorType;               // +AC
};

// The HUD modes a part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// The base of the HUD's parts.  src: PC_PDB_2019 (class name and layout)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    uint8_t padB0[0x48];
};

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound name)
    const HUDModeInitParams& QCompassModesA();
}

// The base of the compass.  src: PC_PDB_2019 (class name); layout src: reasoned (two shaded objects at +F8 and +1A8)
class HUDCompassBase : public HUDComponentBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompassBase(const Scaleform::GFx::Value& parent, const char* path, const HUDModeInitParams& modes);

    BSGFxShaderFXTarget CompassBar;          // +F8
    BSGFxShaderFXTarget CompassBackground;   // +1A8
    uint8_t pad258[0x310];
};

// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[0x18];
};
class ShowingLongSubtitleEvent;

// The compass.  src: PC_PDB_2019 (class name and field names)
class HUDCompass : public HUDCompassBase {
public:
    // src: PC_PDB_2019 (bound name)
    HUDCompass(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName);
    virtual ~HUDCompass();

    BSTValueEventSink<ShowingLongSubtitleEvent> ShowingLongSubtitle;   // +568
    bool TestWhetherSitWaitIsVisible;                                  // +580
};

// Builds the compass with its HUD modes: the bar shaded for the HUD and the background with a vertical gradient,
// both kept with the compass's shaded objects.
// src: PC_PDB_2019 0x140a1c990
HUDCompass::HUDCompass(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDCompassBase(arFlashObject, apMemberName, nsHUDModes::QCompassModesA())
{
    float alpha = DAT_142c48d60;
    TestWhetherSitWaitIsVisible = false;
    CompassBar.CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
    ShaderFXObjectsA.push_back(&CompassBar);
    CompassBackground.EnableShadedBackground(kBackgroundColor_HUD, DAT_142c48d60);
    CompassBackground.EnableVerticalGradient();
    ShaderFXObjectsA.push_back(&CompassBackground);
}
}   // namespace f4m_140a1c990
