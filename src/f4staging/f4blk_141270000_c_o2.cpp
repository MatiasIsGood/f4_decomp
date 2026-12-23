// src/f4staging/f4blk_141270000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>

// @f4 0x14127c250
namespace f4m_14127c250 {
class BSFixedString;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class NiAVObject;
class Sky;

struct NiUpdateData {
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : fTime(t), pCamera(0), uiFlags(f), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};

class NiAVObject {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void SetAppCulled(bool abAppCulled);
};
class NiNode : public NiAVObject {};

struct TESWeather {
  char pad[0xa77];
  unsigned char ucWeatherFlags;
};

class Sky {
public:
  char pad[0x48];
  TESWeather *pCurrentWeather;
  static Sky *GetInstance();
};

extern bool FUN_1404de550(Sky *self);
extern float FUN_140d86f30(Actor const *self, NiPoint3 const &arPoint, TESObjectCELL *apCell, void *aphOutWaterHandle);
extern bool FUN_14040f230(TESObjectREFR const *self);
extern TESImageSpaceModifier *FUN_14039b610();
extern BSFixedString const &FUN_14127d940();
extern void *FUN_140ae5ca0(BSFixedString const &astrName);
extern void *FUN_140ae59b0(BSFixedString const &astrName, int aeDepth, float aFOV, bool aAlwaysRenderWhenEnabled);
extern void FUN_140ae5bc0(void *self, bool aUnhideGeometries);
extern void FUN_140ae5c10(void *self);
extern void ProcessForwardableRequest(void *, void *);
extern ImageSpaceModifierInstanceForm *FUN_140396a70(TESImageSpaceModifier *apMod, float afStrength, NiAVObject *apTarget);
extern void FUN_140396c50(TESImageSpaceModifier *apMod);

extern Actor *DAT_145aa4388;
extern unsigned __int64 DAT_145b5b6d8;

static __forceinline void *GetHUDRainRenderer() {
  const BSFixedString &name = FUN_14127d940();
  void *pRenderer = FUN_140ae5ca0(name);
  if (!pRenderer)
    pRenderer = FUN_140ae59b0(name, 6, 0.0f, false);
  return pRenderer;
}

class PowerArmorGeometry {
public:
  char pad[0x168];
  NiNode *spdbHUDRain;
  bool bHudRain;

private:
  void UpdateHUDRain();
};

// src: PC_PDB_2019 0x14127c250
void PowerArmorGeometry::UpdateHUDRain() {
  if (!spdbHUDRain)
    return;
  bool bRaining = FUN_1404de550(Sky::GetInstance()) && Sky::GetInstance()->pCurrentWeather &&
                  (Sky::GetInstance()->pCurrentWeather->ucWeatherFlags & 0x80);
  bool bUnderwater = FUN_140d86f30(DAT_145aa4388, DAT_145aa4388->data.Location, DAT_145aa4388->pParentCell, 0) >= 1.1f;
  if (!bHudRain) {
    if (!FUN_14040f230(DAT_145aa4388) && bRaining && !bUnderwater)
      bHudRain = true;
  }
  if (bHudRain) {
    if (FUN_14040f230(DAT_145aa4388) || !bRaining || bUnderwater)
      bHudRain = false;
  }
  TESImageSpaceModifier *pHudRain = FUN_14039b610();
  if (bHudRain) {
    FUN_140ae5bc0(GetHUDRainRenderer(), false);
    spdbHUDRain->SetAppCulled(false);
    NiUpdateData updateData((float)DAT_145b5b6d8 * 0.001f, 1);
    ProcessForwardableRequest(spdbHUDRain, &updateData);
    FUN_140396a70(pHudRain, 1.0f, 0);
  } else {
    FUN_140ae5c10(GetHUDRainRenderer());
    spdbHUDRain->SetAppCulled(true);
    FUN_140396c50(pHudRain);
  }
}
}   // namespace f4m_14127c250

// @f4 0x14127c540
namespace f4m_14127c540 {
struct RuntimeVTable;
extern const RuntimeVTable DAT_142d87c98;
extern const RuntimeVTable DAT_142d87ce8;
extern const RuntimeVTable DAT_142d87d00;
extern const RuntimeVTable DAT_142d87c78;

struct PowerArmorLightSink
{
    const RuntimeVTable* dispatch;
};

struct DisplayObject {};
struct PowerArmorLightEventSource {};

struct PowerArmorHud
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    PowerArmorLightEventSource powerLightEvents;
};

struct LowBatteryWarningText
{
    const RuntimeVTable* dispatch;
    std::aligned_storage<0x48, 8>::type textData;
    const RuntimeVTable* navigationDispatch;
    std::aligned_storage<0xa0, 8>::type navigationData;
    PowerArmorLightSink lightSink;
    DisplayObject warningDisplay;
};

extern PowerArmorHud* DAT_145adbc50;
void FUN_141288e40(PowerArmorLightEventSource* source, PowerArmorLightSink* sink);
void FUN_14210d590(DisplayObject* display);
void FUN_140a04fa0(LowBatteryWarningText* warning);

void FUN_14127c540(LowBatteryWarningText* warning)
{
    warning->dispatch = &DAT_142d87c98;
    warning->navigationDispatch = &DAT_142d87ce8;
    warning->lightSink.dispatch = &DAT_142d87d00;

    if (DAT_145adbc50)
        FUN_141288e40(&DAT_145adbc50->powerLightEvents, &warning->lightSink);

    FUN_14210d590(&warning->warningDisplay);
    warning->lightSink.dispatch = &DAT_142d87c78;
    FUN_140a04fa0(warning);
}
}   // namespace f4m_14127c540

// @f4 0x14127c5c0
namespace f4m_14127c5c0 {
extern void* DAT_143730028;

void FUN_1420f10c0(void* target, const char* name, void* value);

class HUDPowerArmorLowBatterWarningText
{
public:
    void FUN_14127c5c0();
    uint8_t FUN_140a22d70();
    void FUN_140a22cc0();
    void FUN_140a22ce0();
    void FUN_140a22b10();

    char pad00[0x108];
    char member108[0x48];
    uint8_t warningShown;       // 0x150
};

void HUDPowerArmorLowBatterWarningText::FUN_14127c5c0()
{
    uint8_t wasShown = warningShown;
    if (wasShown != FUN_140a22d70())
    {
        if (wasShown)
        {
            FUN_1420f10c0(member108, "warningText", DAT_143730028);
            FUN_140a22cc0();
        }
        else
        {
            FUN_140a22ce0();
        }
    }
    FUN_140a22b10();
}
}   // namespace f4m_14127c5c0

// @f4 0x14127c640
namespace f4m_14127c640 {
struct Object_14127c640
{
    uint32_t FUN_14127c640(const bool* value);

    uint8_t unk00[0x58];
    bool    flag; // 0x58
};

// Sets the flag from the value; always returns 0.
uint32_t Object_14127c640::FUN_14127c640(const bool* value)
{
    flag = *value;
    return 0;
}
}   // namespace f4m_14127c640

// @f4 0x14127c650
namespace f4m_14127c650 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	unsigned int uf8;
};
extern void* DAT_142d87d18[];
void FUN_140b34770(Object* apThis);
extern void* DAT_142d87d68[];

Object* FUN_14127c650(Object* apThis)
{
	FUN_140b34770(apThis);
	apThis->pVtable = DAT_142d87d18;
	apThis->uf8 = 0;
	apThis->pVtable50 = DAT_142d87d68;
	return apThis;
}
}   // namespace f4m_14127c650

// @f4 0x14127c690
namespace f4m_14127c690 {
extern void* DAT_145a60c50;
extern void* DAT_145a60c58;

const char* FUN_141b42900(const void* value);
void FUN_141b10470(uint32_t* result, const char* text, int mode, uint32_t seed);
bool FUN_140a22d70(void* obj);
void FUN_140a22cc0(void* obj);
void FUN_140a22ce0();
void FUN_140b347e0(void* obj, const char* text, float value, bool changed, uint8_t flag);

struct HUDDataBase
{
    uint8_t pad00[0x18];
    void* MessageType;
    uint8_t pad20[8];
    uint8_t pad28[0x14];
    uint8_t flag;
    uint8_t pad3D[0xB];
    float value;
};

struct HUDStealthMeter
{
    uint8_t pad00[0xF8];
    uint32_t LastTextCRC;

    bool ProcessHUDMessage(const HUDDataBase& arHUDDataBase);
};

// src: PC_PDB_2019 0x14127c690
bool HUDStealthMeter::ProcessHUDMessage(const HUDDataBase& arHUDDataBase)
{
    void* messageType = arHUDDataBase.MessageType;
    if (messageType == DAT_145a60c50)
    {
        uint32_t crc;
        FUN_141b10470(&crc, FUN_141b42900((const uint8_t*)&arHUDDataBase + 0x28), 0, 0);

        bool enabled = FUN_140a22d70(this);
        uint32_t oldCRC = LastTextCRC;
        bool changed;
        if (enabled && oldCRC == crc)
            changed = false;
        else
            changed = true;

        LastTextCRC = crc;
        FUN_140a22cc0(this);
        FUN_140b347e0(this, FUN_141b42900((const uint8_t*)&arHUDDataBase + 0x28), arHUDDataBase.value, changed, arHUDDataBase.flag);
        return true;
    }
    if (messageType == DAT_145a60c58)
    {
        FUN_140a22ce0();
        return true;
    }
    return false;
}
}   // namespace f4m_14127c690

// @f4 0x14127c770
namespace f4m_14127c770 {
extern "C" void FUN_140b34910(void* self);
extern "C" void* DAT_142d87d88;
extern "C" void* DAT_142d87dd8;

struct HUDLocationText_14127c770 {
    void* vtable;
    uint8_t unk08[0x48];
    void* vtable50;
    uint8_t unk58[0xb8];
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    uint32_t unk140;
};

extern "C" HUDLocationText_14127c770* FUN_14127c770(HUDLocationText_14127c770* self)
{
    FUN_140b34910(self);
    self->vtable = &DAT_142d87d88;
    self->vtable50 = &DAT_142d87dd8;
    void** p = &self->unk110;
    p[0] = nullptr;
    p[1] = reinterpret_cast<void*>(p);
    p[2] = nullptr;
    p[3] = nullptr;
    p[4] = nullptr;
    p[5] = nullptr;
    *reinterpret_cast<uint32_t*>(p + 6) = 0;
    return self;
}
}   // namespace f4m_14127c770

// @f4 0x14127cab0
namespace f4m_14127cab0 {
extern "C" void FUN_140b34ca0(void* self);
extern "C" void FUN_141282520(void* self);
extern "C" void* DAT_142d87e28;
extern "C" void* DAT_142d87e78;

extern "C" void* FUN_14127cab0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_140b34ca0(p);
    *reinterpret_cast<void**>(p) = &DAT_142d87e28;
    *reinterpret_cast<void**>(p + 0x50) = &DAT_142d87e78;
    FUN_141282520(p + 0x110);
    return self;
}
}   // namespace f4m_14127cab0

// @f4 0x14127caf0
namespace f4m_14127caf0 {
// The Scaleform object a HUD component draws itself through; its members are not used here.
class BSGFxShaderFXTarget {
public:
	virtual ~BSGFxShaderFXTarget();

private:
	uint8_t m_scaleformTarget[0xA8];
};

// The HUD's shared base for its components.  src: modding community (CommonLibF4)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
	virtual void UpdateDisplayObject();   // 0x140a22b10

	uint64_t unkB0;       // 0xB0
	uint64_t unkB8;       // 0xB8
	bool     unkC0;       // 0xC0
	uint64_t unkC8[4];    // 0xC8  the component's HUD modes
	float    unkE8;       // 0xE8
	float    unkEC;       // 0xEC
	bool     unkF0;       // 0xF0
	bool     unkF1;       // 0xF1
	bool     unkF2;       // 0xF2
};

// The base classes' destructors, which the shared header does not declare yet.
void FUN_141b10fc0(BSTArrayBase* base);               // 0x141b10fc0
void FUN_141b11250(BSTArrayHeapAllocator* allocator); // 0x141b11250

// The engine's dynamic array of T.  src: RTTI (class key)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	BSTArray() {}                      // 0x141b10fd0
	BSTArray(const BSTArray& other);   // 0x140a28840
};

// One directional hit indicator's data.
struct HUDExplosiveIndicatorData;

// The hit indicators the component currently holds.  src: PC_PDB_2019 (declaration of ProcessActiveExplosives)
class Unknown140a32570
	: public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	Unknown140a32570() {}
	Unknown140a32570(const Unknown140a32570& other) throw();
};

class HUDExplosiveIndicatorDataArray
	: public BSTArrayHeapAllocator, public BSTArrayBase {};

// The HUD's directional hit indicators, before the results of a hit are known.
class FlashExplosiveIndicators : public HUDComponentBase {
protected:
	void ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray& hits);   // 0x140b35790

	HUDExplosiveIndicatorDataArray m_activeHits;   // 0xF8
};

// The directional hit indicators: the hit data, and the last hit result.  src: PC_PDB_2019
class ExplosiveIndicators : public FlashExplosiveIndicators {
public:
	virtual void UpdateDisplayObject();   // 0x14127cc30

	uint8_t  unk110[0x8];                                 // 0x110  the last DirectionalHitIndicatorResultEvent
	Unknown140a32570 m_indicatorData;  // 0x118
	bool     m_bIndicatorsChanged;                        // 0x130
	uint32_t unk134;                                      // 0x134
	bool     m_bShowIndicators;                           // 0x138
	uint32_t unk13C;                                      // 0x13C
	BSSpinLock m_lock;                                    // 0x140
};

static_assert(sizeof(HUDComponentBase) == 0xF8, "HUDComponentBase layout");
static_assert(sizeof(FlashExplosiveIndicators) == 0x110, "FlashExplosiveIndicators layout");
static_assert(sizeof(ExplosiveIndicators) == 0x148, "ExplosiveIndicators layout");

void FUN_140a22cc0(HUDComponentBase* component);   // shows the component's widget
void FUN_140a22ce0(HUDComponentBase* component);   // hides the component's widget

// The hit data one update carries: the array itself, whether it was copied out at all, and the
// indicator flag the update consumed.
struct ExplosiveUpdate {
	Unknown140a32570 data;   // 0x00
	bool bHaveData;                             // 0x18
	__declspec(align(8)) bool bShow;            // 0x20
};

// src: PC_PDB_2019 0x14127cc30
void ExplosiveIndicators::UpdateDisplayObject()
{
	ExplosiveUpdate update;

	{
		BSAutoLock<BSSpinLock> lock(m_lock);

		update.bHaveData = false;
		if (m_bIndicatorsChanged) {
			new (&update.data) Unknown140a32570(m_indicatorData);
			update.bHaveData = true;
		}

		update.bShow = m_bShowIndicators;
		m_bShowIndicators = false;
	}

	if (update.bShow) {
		if (update.bHaveData) {
			FUN_140a22cc0(this);
			ProcessActiveExplosives(*reinterpret_cast<const HUDExplosiveIndicatorDataArray*>(&update.data));
		} else {
			FUN_140a22ce0(this);
		}
	}

	HUDComponentBase::UpdateDisplayObject();

	if (update.bHaveData) {
		if (update.data.data) {
			update.data.Deallocate();
			update.data.size = 0;
		}
		FUN_141b10fc0(&update.data);
		FUN_141b11250(&update.data);
	}
}
}   // namespace f4m_14127caf0

// @f4 0x14127cbf0
namespace f4m_14127cbf0 {
struct Member110
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xb8];
	Member110 k110;
};
void FUN_140b35430(Object* apThis);
extern void* DAT_142d87ec8[];
extern void* DAT_142d87f18[];
void FUN_141282470(void* apThis);

Object* FUN_14127cbf0(Object* apThis)
{
	FUN_140b35430(apThis);
	apThis->pVtable = DAT_142d87ec8;
	apThis->pVtable50 = DAT_142d87f18;
	FUN_141282470(&apThis->k110);
	return apThis;
}
}   // namespace f4m_14127cbf0

// @f4 0x14127cd30
namespace f4m_14127cd30 {
struct Object;

struct Memberf8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object kf8;
};

extern void* DAT_142d87f38[];
extern void* DAT_142d87f88[];
unsigned __int64 FUN_140a4f8e0();
void FUN_140a22a70(Object*, unsigned __int64, unsigned __int64, unsigned __int64);
void FUN_1412825d0(void*);

Object* FUN_14127cd30(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = FUN_140a4f8e0();
	unsigned __int64 v0 = r0;
	FUN_140a22a70(apThis, auiArg1, auiArg2, v0);
	apThis->pVtable = DAT_142d87f38;
	apThis->pVtable50 = DAT_142d87f88;
	FUN_1412825d0(&apThis->kf8);
	return apThis;
}
}   // namespace f4m_14127cd30

// @f4 0x14127cda0
namespace f4m_14127cda0 {
struct EventLock
{
    long ownerThread;
    volatile long depth;

    void Unlock()
    {
        const long held = depth;
        const long remaining = held - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, held);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void FUN_1400244d0(EventLock* lock, uint32_t spinCount);

struct LockScope
{
    EventLock* lock;

    void Enter(EventLock* stateLock)
    {
        lock = stateLock;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct OptionalFlag
{
    bool value;
    bool available;

    OptionalFlag(const OptionalFlag& source) : available(false)
    {
        if (source.available)
        {
            new (&value) bool(source.value);
            available = true;
        }
    }
};

struct HUDPerkVaultBoy
{
    uint8_t menuState[0x100];
    OptionalFlag visibility;
    bool visibilityChanged;
    EventLock lock;

    void FUN_14127cda0();
};

void FUN_140a22cc0(HUDPerkVaultBoy* menu);
void FUN_140a22ce0(HUDPerkVaultBoy* menu);
void FUN_140a22b10(HUDPerkVaultBoy* menu);

void HUDPerkVaultBoy::FUN_14127cda0()
{
    LockScope scope;
    scope.Enter(&lock);
    struct VisibilityChange
    {
        OptionalFlag visible;
        bool changed;
    };
    const VisibilityChange snapshot = {visibility, visibilityChanged};

    visibilityChanged = false;
    scope.Leave();

    if (snapshot.changed)
    {
        if (snapshot.visible.available && snapshot.visible.value)
            FUN_140a22cc0(this);
        else
            FUN_140a22ce0(this);
    }
    return FUN_140a22b10(this);
}
}   // namespace f4m_14127cda0

// @f4 0x14127ce70
namespace f4m_14127ce70 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14127ce70(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_14127ce70

// @f4 0x14127cea0
namespace f4m_14127cea0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_14127cea0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_14127cea0

// @f4 0x14127cec0
namespace f4m_14127cec0 {
extern int DAT_145adb848;
extern unsigned char DAT_145adb840[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e60();

void* FUN_14127cec0()
{
    if ((DAT_145adb848 & 1) == 0)
    {
        DAT_145adb848 = DAT_145adb848 | 1;
        FUN_141b41d40(DAT_145adb840, "fHUD_HPDial");
        FUN_142936bcc(FUN_142bf1e60);
    }
    return DAT_145adb840;
}
}   // namespace f4m_14127cec0

// @f4 0x14127cf20
namespace f4m_14127cf20 {
extern int DAT_145adb858;
extern unsigned char DAT_145adb850[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e80();

void* FUN_14127cf20()
{
    if ((DAT_145adb858 & 1) == 0)
    {
        DAT_145adb858 = DAT_145adb858 | 1;
        FUN_141b41d40(DAT_145adb850, "fHUD_PowerDial");
        FUN_142936bcc(FUN_142bf1e80);
    }
    return DAT_145adb850;
}
}   // namespace f4m_14127cf20

// @f4 0x14127cf80
namespace f4m_14127cf80 {
extern int DAT_145adb868;
extern unsigned char DAT_145adb860[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1e90();

void* FUN_14127cf80()
{
    if ((DAT_145adb868 & 1) == 0)
    {
        DAT_145adb868 = DAT_145adb868 | 1;
        FUN_141b41d40(DAT_145adb860, "fHUD_RadioDial");
        FUN_142936bcc(FUN_142bf1e90);
    }
    return DAT_145adb860;
}
}   // namespace f4m_14127cf80

// @f4 0x14127cfe0
namespace f4m_14127cfe0 {
extern int DAT_145adb878;
extern unsigned char DAT_145adb870[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf1ec0();

void* FUN_14127cfe0()
{
    if ((DAT_145adb878 & 1) == 0)
    {
        DAT_145adb878 = DAT_145adb878 | 1;
        FUN_141b41d40(DAT_145adb870, "fHUD_RadsDial");
        FUN_142936bcc(FUN_142bf1ec0);
    }
    return DAT_145adb870;
}
}   // namespace f4m_14127cfe0
