// src/f4staging/f4blk_141270000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include <math.h>

// @f4 0x14127b2b0
namespace f4m_14127b2b0 {
// PowerArmorGeometry::UpdateRadsMeter (0x14127b2b0)

class TESImageSpaceModifier;
namespace PreloadPowerArmor {
    struct Event;
}
namespace ExitPowerArmor {
    struct Event;
}

// The value an event carried, and whether one has arrived.  src: PC_PDB_2019 (layout)
template <class T>
struct BSTEventValue
{
    T value;
    bool bValid;
};

struct PipboyLightEvent
{
    bool bOn;
};

struct PlayerAmmoCountEvent
{
    unsigned int uiClipCount;
    unsigned int uiAmmoCount;
};

struct PlayerWeaponReloadEvent
{
    bool unk000;
};

struct CurrentRadsDisplayMagnitude
{
    float fMagnitude;
};

struct CurrentRadsPercentOfLethal
{
    float fPercent;
};

struct CurrentRadiationSourceCount
{
    unsigned int uiCount;
};

// An event sink that keeps the last value it received.  src: PC_PDB_2019 (layout)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    BSTEventValue<T> value;
    bool bDirty;
    BSSpinLock lock;
};

// A reference-counted object.  src: PC_PDB_2019 (layout)
class BSIntrusiveRefCounted
{
public:
    unsigned int m_uiRefCount;
};

// A singleton that lives in a static buffer.  src: PC_PDB_2019 (layout)
class BSTSingletonSDMOpStaticBuffer {};
template <class T, class T1>
class BSTSingletonSDM {};

// The power armor part of the HUD.  src: PC_PDB_2019 (layout, size 0x178)
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    unsigned char unused08[0x10];
};

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder,
                           public BSTEventSink<PreloadPowerArmor::Event>,
                           public BSTEventSink<ExitPowerArmor::Event>,
                           public BSIntrusiveRefCounted,
                           public BSTSingletonSDM<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSTValueEventSink<PipboyLightEvent> PipboySpotLightEvent;   // 0x30
    BSTValueEventSink<PlayerAmmoCountEvent> NextAmmoCount;   // 0x48
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloaded;   // 0x68
    BSTValueEventSink<CurrentRadsDisplayMagnitude> RadsCount;   // 0x80
    BSTValueEventSink<CurrentRadsPercentOfLethal> RadsPercentOfLethal;   // 0xa0
    BSTValueEventSink<CurrentRadiationSourceCount> RadiationSourceCount;   // 0xc0
    TESImageSpaceModifier* pPAPipboyEffect;   // 0xe0
    unsigned char unused0E8[0x78];   // spPADashDials, spPipboyPAGlass, the dash lights, pPlane, pCompass, Queued3D, ValidHUDModes
    float fRadiationSmoother;   // 0x160

    void UpdateRadsMeter();
};

// src: PC_PDB_2019 0x14081d410
extern bool FUN_14081d410(IAnimationGraphManagerHolder* apThis, const BSFixedString& arName, float afValue);

// src: PC_PDB_2019 0x141b41d40
extern void FUN_141b41d40(BSFixedString* apThis, const char* apString);

namespace {
// The name of the rads dial variable.  src: PC_PDB_2019 0x14127cfe0
const BSFixedString& QfHUD_RadsDial();
}

extern "C" int atexit(void (*)());

// Q14: the function-local static "fHUD_RadsDial" and its guard are not in the symbol map
extern BSFixedString DAT_145adb870;
extern unsigned int DAT_145adb878;
extern void FUN_142bf1ec0();

// src: PC_PDB_2019 0x14127b2b0
void PowerArmorGeometry::UpdateRadsMeter()
{
    // The last value read from a sink
    struct __declspec(align(16)) RadsSnapshot
    {
        float fMagnitude;
        bool bValid;
    };
    struct __declspec(align(16)) CountSnapshot
    {
        unsigned int uiCount;
        bool bValid;
    };

    RadsSnapshot currentRads;
    CountSnapshot radiationSourceCount;
    RadsSnapshot* pRads = &currentRads;
    CountSnapshot* pCount = &radiationSourceCount;
    {
        BSAutoLock<BSSpinLock> lock(RadsCount.lock);
        pRads->bValid = false;
        if (RadsCount.value.bValid) {
            pRads->fMagnitude = RadsCount.value.value.fMagnitude;
            pRads->bValid = true;
        }
        RadsCount.bDirty = false;
    }
    {
        BSAutoLock<BSSpinLock> lock(RadiationSourceCount.lock);
        pCount->bValid = false;
        if (RadiationSourceCount.value.bValid) {
            pCount->uiCount = RadiationSourceCount.value.value.uiCount;
            pCount->bValid = true;
        }
        RadiationSourceCount.bDirty = false;
    }

    unsigned int uiSourceCount = pCount->bValid ? pCount->uiCount : 0;
    if (pRads->bValid) {
        float fRads = pRads->fMagnitude * 0.1f;
        if (fRads > 1.0f)
            fRads = 1.0f;
        else if (!(fRads >= 0.0f))
            fRads = 0.0f;

        // Q14: static BSFixedString fHUD_RadsDialStr("fHUD_RadsDial");
        unsigned int uiGuard = DAT_145adb878;
        float fSmoother = fRadiationSmoother * 9.0f;
        fSmoother = fSmoother + fRads;
        fSmoother = fSmoother * 0.1f;
        fRadiationSmoother = fSmoother;

        if (!(uiGuard & 1)) {
            uiGuard |= 1;
            DAT_145adb878 = uiGuard;
            FUN_141b41d40(&DAT_145adb870, "fHUD_RadsDial");
            atexit(FUN_142bf1ec0);
        }
        FUN_14081d410(this, DAT_145adb870, fRadiationSmoother);
    } else if (uiSourceCount == 0 && fRadiationSmoother > 0.0f) {
        fRadiationSmoother = fRadiationSmoother * 9.0f * 0.1f;
        if (!(fabsf(fRadiationSmoother) > 0.001f))
            fRadiationSmoother = 0.0f;
        FUN_14081d410(this, QfHUD_RadsDial(), fRadiationSmoother);
    }
}
}   // namespace f4m_14127b2b0
