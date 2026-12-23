// src/f4staging/f4blk_1429a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a1010
namespace f4m_1429a1010 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc400;
void DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingComfortZoneFalloffDistanceSC"
void InitGameSetting_fRangingComfortZoneFalloffDistanceSC()
{
    GameSettingCollection::Register(&DAT_1436cc400, 64.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingComfortZoneFalloffDistanceSC);
}
}   // namespace f4m_1429a1010

// @f4 0x1429a1080
namespace f4m_1429a1080 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc370;
void DestroyGameSetting_fRangingComfortZoneFarHScaleSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingComfortZoneFarHScaleSC"
void InitGameSetting_fRangingComfortZoneFarHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc370, 2.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingComfortZoneFarHScaleSC);
}
}   // namespace f4m_1429a1080

// @f4 0x1429a10f0
namespace f4m_1429a10f0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc358;
void DestroyGameSetting_fRangingComfortZoneNearHScaleSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingComfortZoneNearHScaleSC"
void InitGameSetting_fRangingComfortZoneNearHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc358, 5.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingComfortZoneNearHScaleSC);
}
}   // namespace f4m_1429a10f0

// @f4 0x1429a1160
namespace f4m_1429a1160 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc3d0;
void DestroyGameSetting_fRangingComfortZoneStartSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingComfortZoneStartSC"
void InitGameSetting_fRangingComfortZoneStartSC()
{
    GameSettingCollection::Register(&DAT_1436cc3d0, 256.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingComfortZoneStartSC);
}
}   // namespace f4m_1429a1160

// @f4 0x1429a11d0
namespace f4m_1429a11d0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc430;
void DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingCompanionFailsAtDistanceRatio"
void InitGameSetting_fRangingCompanionFailsAtDistanceRatio()
{
    GameSettingCollection::Register(&DAT_1436cc430, 5.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingCompanionFailsAtDistanceRatio);
}
}   // namespace f4m_1429a11d0

// @f4 0x1429a1240
namespace f4m_1429a1240 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc328;
void DestroyGameSetting_fRangingGoalRadiusSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingGoalRadiusSC"
void InitGameSetting_fRangingGoalRadiusSC()
{
    GameSettingCollection::Register(&DAT_1436cc328, 32.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingGoalRadiusSC);
}
}   // namespace f4m_1429a1240

// @f4 0x1429a12b0
namespace f4m_1429a12b0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc388;
void DestroyGameSetting_fRangingLeaderLOSHScaleSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingLeaderLOSHScaleSC"
void InitGameSetting_fRangingLeaderLOSHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc388, 1.5f);
    FUN_142936bcc(DestroyGameSetting_fRangingLeaderLOSHScaleSC);
}
}   // namespace f4m_1429a12b0

// @f4 0x1429a1390
namespace f4m_1429a1390 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc2f8;
void DestroyGameSetting_fRangingSearchDistanceSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingSearchDistanceSC"
void InitGameSetting_fRangingSearchDistanceSC()
{
    GameSettingCollection::Register(&DAT_1436cc2f8, 760.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingSearchDistanceSC);
}
}   // namespace f4m_1429a1390

// @f4 0x1429a1400
namespace f4m_1429a1400 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc340;
void DestroyGameSetting_fRangingStickyHScaleSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingStickyHScaleSC"
void InitGameSetting_fRangingStickyHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc340, 2.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingStickyHScaleSC);
}
}   // namespace f4m_1429a1400

// @f4 0x1429a1470
namespace f4m_1429a1470 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc3b8;
void DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingTargetDirDoesNotCrossLeaderHScaleSC"
void InitGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc3b8, 4.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingTargetDirDoesNotCrossLeaderHScaleSC);
}
}   // namespace f4m_1429a1470

// @f4 0x1429a14e0
namespace f4m_1429a14e0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc3a0;
void DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingTargetInCameraFrustumHScaleSC"
void InitGameSetting_fRangingTargetInCameraFrustumHScaleSC()
{
    GameSettingCollection::Register(&DAT_1436cc3a0, 2.5f);
    FUN_142936bcc(DestroyGameSetting_fRangingTargetInCameraFrustumHScaleSC);
}
}   // namespace f4m_1429a14e0

// @f4 0x1429a1550
namespace f4m_1429a1550 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1400240b0();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* DAT_1458e1030;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436cc310;
void DestroyGameSetting_fRangingearchHeightSC();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRangingearchHeightSC"
void InitGameSetting_fRangingearchHeightSC()
{
    GameSettingCollection::Register(&DAT_1436cc310, 64.0f);
    FUN_142936bcc(DestroyGameSetting_fRangingearchHeightSC);
}
}   // namespace f4m_1429a1550

// @f4 0x1429a15c0
namespace f4m_1429a15c0 {
extern float DAT_1458cea94;
extern float DAT_1458cea9c;

void FUN_1429a15c0()
{
    DAT_1458cea9c = DAT_1458cea94;
}
}   // namespace f4m_1429a15c0

// @f4 0x1429a15e0
namespace f4m_1429a15e0 {
extern float DAT_1458cea94;
extern float DAT_1458ceaa0;

void FUN_1429a15e0()
{
    DAT_1458ceaa0 = DAT_1458cea94;
}
}   // namespace f4m_1429a15e0

// @f4 0x1429a1600
namespace f4m_1429a1600 {
// Fills the parameter table of a package procedure (MaxRadius, MaxDistance, Offset, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char DAT_142c49c98;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1a8;
extern uint32_t DAT_1458cd1b0;
void FUN_142b519f0();
extern const char DAT_142c49cc8;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1b8;
extern uint32_t DAT_1458cd1c0;
void FUN_142b519d0();
extern const char DAT_142c49cf0;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1c8;
extern uint32_t DAT_1458cd1d0;
void FUN_142b519e0();
extern const char DAT_142c4b0d0;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458ceb08;
extern uint32_t DAT_1458ceb10;
void FUN_142b51d60();
extern PackageDataParam DAT_1436cc140[15];

int FUN_142936bcc(void (*function)());

void FUN_1429a1600()
{
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[0].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[0].unk10 = false;
    DAT_1436cc140[1].name = "MaxRadius";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[1].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[1].unk10 = false;
    DAT_1436cc140[2].name = "MaxDistance";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[2].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[2].unk10 = false;
    DAT_1436cc140[3].name = "Offset";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[3].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[3].unk10 = false;
    DAT_1436cc140[4].name = "Meander";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1436cc140[4].typeCheck = &DAT_1458cd1b8;
    DAT_1436cc140[4].unk10 = false;
    DAT_1436cc140[5].name = "MeanderMinAmplitude";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[5].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[5].unk10 = false;
    DAT_1436cc140[6].name = "MeanderMaxAmplitude";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[6].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[6].unk10 = false;
    DAT_1436cc140[7].name = "MeanderMinWavelength";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[7].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[7].unk10 = false;
    DAT_1436cc140[8].name = "MeanderMaxWavelength";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[8].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[8].unk10 = false;
    DAT_1436cc140[9].name = "IdleWanderMinRadius";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[9].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[9].unk10 = false;
    DAT_1436cc140[10].name = "IdleWanderMaxRadius";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[10].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[10].unk10 = false;
    DAT_1436cc140[11].name = "Leader";
    if (!(DAT_1458cd1b0 & 1))
    {
        DAT_1458cd1b0 |= 1;
        DAT_1458cd1a8.vtable = &DAT_142c49c98;
        FUN_142936bcc(FUN_142b519f0);
    }
    DAT_1436cc140[11].typeCheck = &DAT_1458cd1a8;
    DAT_1436cc140[11].unk10 = false;
    DAT_1436cc140[12].name = "IdleWhenLeaderStops";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1436cc140[12].typeCheck = &DAT_1458cd1b8;
    DAT_1436cc140[12].unk10 = false;
    DAT_1436cc140[13].name = "FormationGroup";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_1436cc140[13].typeCheck = &DAT_1458ceb08;
    DAT_1436cc140[13].unk10 = false;
    DAT_1436cc140[14].name = "FormationRowSpacing";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436cc140[14].typeCheck = &DAT_1458cd1c8;
    DAT_1436cc140[14].unk10 = false;
}
}   // namespace f4m_1429a1600

// @f4 0x1429a1a50
namespace f4m_1429a1a50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436cc418[];
void FUN_1400240b0();
void FUN_142b52240();
int FUN_142936bcc(void (*callback)());

// src: string uRangingCompanionFailsBeforeWarpAttempt; registers the game setting and its exit handler.
int RegisteruRangingCompanionFailsBeforeWarpAttempt() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436cc418);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b52240);
}
}   // namespace f4m_1429a1a50

// @f4 0x1429a1ab0
namespace f4m_1429a1ab0 {
extern "C" float DAT_1458ceab0;
extern "C" float DAT_1458cead0;
extern "C" float DAT_1458cead4;
extern "C" float DAT_1458cead8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a1ab0()
{
    float v = DAT_1458ceab0;
    DAT_1458cead0 = v;
    DAT_1458cead4 = v;
    DAT_1458cead8 = v;
}
}   // namespace f4m_1429a1ab0

// @f4 0x1429a1ae0
namespace f4m_1429a1ae0 {
// FUN_1429a1ae0: static initialiser: sets all three components of the global point
// DAT_1458ceac0 to the global value DAT_1436cc2d8.

struct Point3
{
    float x;
    float y;
    float z;
};

extern float DAT_1436cc2d8;
extern Point3 DAT_1458ceac0;

void FUN_1429a1ae0()
{
    float value = DAT_1436cc2d8;
    DAT_1458ceac0.x = value;
    DAT_1458ceac0.y = value;
    DAT_1458ceac0.z = value;
}
}   // namespace f4m_1429a1ae0

// @f4 0x1429a1b10
namespace f4m_1429a1b10 {
extern unsigned char DAT_1438cd038[];
void FUN_142b52280();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a1b10() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b52280);
}
}   // namespace f4m_1429a1b10

// @f4 0x1429a1b40
namespace f4m_1429a1b40 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a1b40(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a1b40

// @f4 0x1429a1b50
namespace f4m_1429a1b50 {
void DAT_142b522e0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a1b50()
{
    return FUN_142936bcc(DAT_142b522e0);
}
}   // namespace f4m_1429a1b50

// @f4 0x1429a1b60
namespace f4m_1429a1b60 {
void DAT_142b522f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a1b60()
{
    return FUN_142936bcc(DAT_142b522f0);
}
}   // namespace f4m_1429a1b60

// @f4 0x1429a1b70
namespace f4m_1429a1b70 {
void DAT_142b52300();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a1b70()
{
    return FUN_142936bcc(DAT_142b52300);
}
}   // namespace f4m_1429a1b70

// @f4 0x1429a1b80
namespace f4m_1429a1b80 {
void DAT_142b52310();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a1b80()
{
    return FUN_142936bcc(DAT_142b52310);
}
}   // namespace f4m_1429a1b80

// @f4 0x1429a1b90
namespace f4m_1429a1b90 {
void DAT_142b52320();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a1b90()
{
    return FUN_142936bcc(DAT_142b52320);
}
}   // namespace f4m_1429a1b90

// @f4 0x1429a1ba0
namespace f4m_1429a1ba0 {
void DAT_142b52330();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a1ba0()
{
    return FUN_142936bcc(DAT_142b52330);
}
}   // namespace f4m_1429a1ba0

// @f4 0x1429a1bb0
namespace f4m_1429a1bb0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52340();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1bb0() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142b52340);
}
}   // namespace f4m_1429a1bb0

// @f4 0x1429a1bd0
namespace f4m_1429a1bd0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52350();
extern uint64_t DAT_1458ceb90;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1bd0() {
    FUN_141b41ca0(&DAT_1458ceb90);
    FUN_142936bcc(DAT_142b52350);
}
}   // namespace f4m_1429a1bd0

// @f4 0x1429a1bf0
namespace f4m_1429a1bf0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52360();
extern uint64_t DAT_1458ceba0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1bf0() {
    FUN_141b41ca0(&DAT_1458ceba0);
    FUN_142936bcc(DAT_142b52360);
}
}   // namespace f4m_1429a1bf0

// @f4 0x1429a1c10
namespace f4m_1429a1c10 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52370();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1c10() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142b52370);
}
}   // namespace f4m_1429a1c10

// @f4 0x1429a1c30
namespace f4m_1429a1c30 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52380();
extern uint64_t DAT_1458ceb98;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1c30() {
    FUN_141b41ca0(&DAT_1458ceb98);
    FUN_142936bcc(DAT_142b52380);
}
}   // namespace f4m_1429a1c30

// @f4 0x1429a1c50
namespace f4m_1429a1c50 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52390();
extern uint64_t DAT_1458ceba8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1c50() {
    FUN_141b41ca0(&DAT_1458ceba8);
    FUN_142936bcc(DAT_142b52390);
}
}   // namespace f4m_1429a1c50

// @f4 0x1429a1c70
namespace f4m_1429a1c70 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b523a0();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1c70() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142b523a0);
}
}   // namespace f4m_1429a1c70

// @f4 0x1429a1c90
namespace f4m_1429a1c90 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b523b0();
extern uint64_t DAT_1458cd168;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1c90() {
    FUN_141b41ca0(&DAT_1458cd168);
    FUN_142936bcc(DAT_142b523b0);
}
}   // namespace f4m_1429a1c90

// @f4 0x1429a1cb0
namespace f4m_1429a1cb0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b523c0();
extern uint64_t DAT_1458cd170;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1cb0() {
    FUN_141b41ca0(&DAT_1458cd170);
    FUN_142936bcc(DAT_142b523c0);
}
}   // namespace f4m_1429a1cb0

// @f4 0x1429a1cd0
namespace f4m_1429a1cd0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b523d0();
extern uint64_t DAT_1458cd138;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1cd0() {
    FUN_141b41ca0(&DAT_1458cd138);
    FUN_142936bcc(DAT_142b523d0);
}
}   // namespace f4m_1429a1cd0

// @f4 0x1429a1cf0
namespace f4m_1429a1cf0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b523e0();
extern uint64_t DAT_1458cd140;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1cf0() {
    FUN_141b41ca0(&DAT_1458cd140);
    FUN_142936bcc(DAT_142b523e0);
}
}   // namespace f4m_1429a1cf0

// @f4 0x1429a1d10
namespace f4m_1429a1d10 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b523f0();
extern uint64_t DAT_1458cd158;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1d10() {
    FUN_141b41ca0(&DAT_1458cd158);
    FUN_142936bcc(DAT_142b523f0);
}
}   // namespace f4m_1429a1d10

// @f4 0x1429a1d30
namespace f4m_1429a1d30 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52400();
extern uint64_t DAT_1458cd160;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1d30() {
    FUN_141b41ca0(&DAT_1458cd160);
    FUN_142936bcc(DAT_142b52400);
}
}   // namespace f4m_1429a1d30

// @f4 0x1429a1d50
namespace f4m_1429a1d50 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52410();
extern uint64_t DAT_1458cd148;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1d50() {
    FUN_141b41ca0(&DAT_1458cd148);
    FUN_142936bcc(DAT_142b52410);
}
}   // namespace f4m_1429a1d50

// @f4 0x1429a1d70
namespace f4m_1429a1d70 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b52420();
extern uint64_t DAT_1458cd150;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429a1d70() {
    FUN_141b41ca0(&DAT_1458cd150);
    FUN_142936bcc(DAT_142b52420);
}
}   // namespace f4m_1429a1d70

// @f4 0x1429a1d90
namespace f4m_1429a1d90 {
extern float DAT_1458ceb44;
extern float DAT_1458ceb40;

// Derives one global setting from another at startup.
void FUN_1429a1d90()
{
    DAT_1458ceb40 = DAT_1458ceb44 * 15.0f;
}
}   // namespace f4m_1429a1d90

// @f4 0x1429a1db0
namespace f4m_1429a1db0 {
extern float DAT_1436ccb74;
extern float DAT_1458ceb44;

void FUN_1429a1db0()
{
    DAT_1458ceb44 = DAT_1436ccb74;
}
}   // namespace f4m_1429a1db0

// @f4 0x1429a1dd0
namespace f4m_1429a1dd0 {
extern unsigned char DAT_1458ceb58[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a1dd0()
{
	FUN_1414a5bf0(DAT_1458ceb58, 0);
}
}   // namespace f4m_1429a1dd0

// @f4 0x1429a1de0
namespace f4m_1429a1de0 {
extern float DAT_1436ccc2c;
extern float DAT_1458ceb60;

// Derives one global setting from another at startup.
void FUN_1429a1de0()
{
    DAT_1458ceb60 = 1.0f / DAT_1436ccc2c;
}
}   // namespace f4m_1429a1de0

// @f4 0x1429a1e00
namespace f4m_1429a1e00 {
extern float DAT_1458ceb40;
extern float DAT_1458ceb54;

void FUN_1429a1e00()
{
    DAT_1458ceb54 = DAT_1458ceb40;
}
}   // namespace f4m_1429a1e00

// @f4 0x1429a1e20
namespace f4m_1429a1e20 {
extern float DAT_1458ceb40;
extern float DAT_1458ceb48;

void FUN_1429a1e20()
{
    DAT_1458ceb48 = DAT_1458ceb40;
}
}   // namespace f4m_1429a1e20

// @f4 0x1429a1e40
namespace f4m_1429a1e40 {
extern float DAT_1458ceb44;
extern float DAT_1458ceb4c;

void FUN_1429a1e40()
{
    DAT_1458ceb4c = DAT_1458ceb44;
}
}   // namespace f4m_1429a1e40

// @f4 0x1429a1e60
namespace f4m_1429a1e60 {
extern float DAT_1458ceb44;
extern float DAT_1458ceb50;

void FUN_1429a1e60()
{
    DAT_1458ceb50 = DAT_1458ceb44;
}
}   // namespace f4m_1429a1e60

// @f4 0x1429a1e80
namespace f4m_1429a1e80 {
extern const char* DAT_1436ccb98;
extern const char* DAT_1436ccbb0;
extern const char* DAT_1436ccbc8;
extern const char* DAT_1436ccbe0;
extern const char* DAT_1436ccbf8;
extern int DAT_1458cd1c0;
extern int DAT_1458cd1d0;
extern int DAT_1458cebc8;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c49cf0[];
extern unsigned char DAT_142c4b6d8[];
extern unsigned char DAT_1436ccb90;
extern unsigned char DAT_1436ccba8;
extern unsigned char DAT_1436ccbc0;
extern unsigned char DAT_1436ccbd8;
extern unsigned char DAT_1436ccbf0;
extern unsigned char DAT_1436ccc08;
extern void* DAT_1436ccb88;
extern void* DAT_1436ccba0;
extern void* DAT_1436ccbb8;
extern void* DAT_1436ccbd0;
extern void* DAT_1436ccbe8;
extern void* DAT_1436ccc00;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cd1c8;
extern void* DAT_1458cebc0;
void* FUN_142936bcc(void (*)());
void FUN_142b519d0();
void FUN_142b519e0();
void FUN_142b52430();

void FUN_1429a1e80()
{
    if ((DAT_1458cebc8 & 1) == 0)
    {
        DAT_1458cebc8 = DAT_1458cebc8 | 1;
        DAT_1458cebc0 = DAT_142c4b6d8;
        FUN_142936bcc(FUN_142b52430);
    }
    DAT_1436ccb90 = 0;
    DAT_1436ccb88 = &DAT_1458cebc0;
    DAT_1436ccb98 = "StayAwayDist";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436ccba8 = 1;
    DAT_1436ccba0 = &DAT_1458cd1c8;
    DAT_1436ccbb0 = "PathGoalRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436ccbb8 = &DAT_1458cd1c8;
    DAT_1436ccbc0 = 1;
    DAT_1436ccbc8 = "AvoidNodeRadius";
    if ((DAT_1458cd1d0 & 1) == 0)
    {
        DAT_1458cd1c8 = DAT_142c49cf0;
        DAT_1458cd1d0 = DAT_1458cd1d0 | 1;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_1436ccbd0 = &DAT_1458cd1c8;
    DAT_1436ccbd8 = 1;
    DAT_1436ccbe0 = "Quiet";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1436ccbf0 = 0;
    DAT_1436ccbe8 = &DAT_1458cd1b8;
    DAT_1436ccbf8 = "FaceTarget";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1b8 = DAT_142c49cc8;
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_1436ccc00 = &DAT_1458cd1b8;
    DAT_1436ccc08 = 0;
}
}   // namespace f4m_1429a1e80
