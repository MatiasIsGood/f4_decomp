// src/f4staging/f4blk_1429b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429bb010
namespace f4m_1429bb010 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc138;
void DestroyINISetting_fEffectShaderDrawCountPerGeometry_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fEffectShaderDrawCountPerGeometry:Workshop"
void InitINISetting_fEffectShaderDrawCountPerGeometry_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc138, 0.75f);
    FUN_142936bcc(DestroyINISetting_fEffectShaderDrawCountPerGeometry_Workshop);
}
}   // namespace f4m_1429bb010

// @f4 0x1429bb080
namespace f4m_1429bb080 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbeb0;
void DestroyINISetting_fItemHoldDistantSpeed_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fItemHoldDistantSpeed:Workshop"
void InitINISetting_fItemHoldDistantSpeed_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbeb0, 10.0f);
    FUN_142936bcc(DestroyINISetting_fItemHoldDistantSpeed_Workshop);
}
}   // namespace f4m_1429bb080

// @f4 0x1429bb0f0
namespace f4m_1429bb0f0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbf58;
void DestroyINISetting_fItemPlacementRadius_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fItemPlacementRadius:Workshop"
void InitINISetting_fItemPlacementRadius_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbf58, 5000.0f);
    FUN_142936bcc(DestroyINISetting_fItemPlacementRadius_Workshop);
}
}   // namespace f4m_1429bb0f0

// @f4 0x1429bb160
namespace f4m_1429bb160 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbe98;
void DestroyINISetting_fItemRotationSpeed_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fItemRotationSpeed:Workshop"
void InitINISetting_fItemRotationSpeed_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbe98, 5.0f);
    FUN_142936bcc(DestroyINISetting_fItemRotationSpeed_Workshop);
}
}   // namespace f4m_1429bb160

// @f4 0x1429bb1d0
namespace f4m_1429bb1d0 {
extern float DAT_1458df63c;
extern float DAT_1458df650;

void FUN_1429bb1d0()
{
    DAT_1458df650 = DAT_1458df63c;
}
}   // namespace f4m_1429bb1d0

// @f4 0x1429bb1f0
namespace f4m_1429bb1f0 {
extern float DAT_1458df63c;
extern float DAT_1458df644;

void FUN_1429bb1f0()
{
    DAT_1458df644 = DAT_1458df63c;
}
}   // namespace f4m_1429bb1f0

// @f4 0x1429bb210
namespace f4m_1429bb210 {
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

extern Setting DAT_1436dbe50;
void SettingDestructor_fMaxPushAwayDistance();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMaxPushAwayDistance"
void InitGameSetting_fMaxPushAwayDistance()
{
    GameSettingCollection::Register(&DAT_1436dbe50, 1024.0f);
    FUN_142936bcc(SettingDestructor_fMaxPushAwayDistance);
}
}   // namespace f4m_1429bb210

// @f4 0x1429bb280
namespace f4m_1429bb280 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbe20;
void DestroyINISetting_fMinIntersectToleranceMult_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMinIntersectToleranceMult:Workshop"
void InitINISetting_fMinIntersectToleranceMult_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbe20, 0.5f);
    FUN_142936bcc(DestroyINISetting_fMinIntersectToleranceMult_Workshop);
}
}   // namespace f4m_1429bb280

// @f4 0x1429bb2f0
namespace f4m_1429bb2f0 {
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

extern Setting DAT_1436dc2c0;
void SettingDestructor_fPlayerOutsideBuildAreaTimerDuration();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPlayerOutsideBuildAreaTimerDuration"
void InitGameSetting_fPlayerOutsideBuildAreaTimerDuration()
{
    GameSettingCollection::Register(&DAT_1436dc2c0, 5.0f);
    FUN_142936bcc(SettingDestructor_fPlayerOutsideBuildAreaTimerDuration);
}
}   // namespace f4m_1429bb2f0

// @f4 0x1429bb360
namespace f4m_1429bb360 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbe38;
void DestroyINISetting_fPointInFrustumRadius_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fPointInFrustumRadius:Workshop"
void InitINISetting_fPointInFrustumRadius_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbe38, 32.0f);
    FUN_142936bcc(DestroyINISetting_fPointInFrustumRadius_Workshop);
}
}   // namespace f4m_1429bb360

// @f4 0x1429bb3d0
namespace f4m_1429bb3d0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc150;
void DestroyINISetting_fRecalculateResourcesMaxTime_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fRecalculateResourcesMaxTime:Workshop"
void InitINISetting_fRecalculateResourcesMaxTime_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc150, 0.5f);
    FUN_142936bcc(DestroyINISetting_fRecalculateResourcesMaxTime_Workshop);
}
}   // namespace f4m_1429bb3d0

// @f4 0x1429bb440
namespace f4m_1429bb440 {
extern float DAT_1458df640;
extern float DAT_1458df648;

void FUN_1429bb440()
{
    DAT_1458df648 = DAT_1458df640;
}
}   // namespace f4m_1429bb440

// @f4 0x1429bb460
namespace f4m_1429bb460 {
extern float DAT_1458df640;
extern float DAT_1458df64c;

void FUN_1429bb460()
{
    DAT_1458df64c = DAT_1458df640;
}
}   // namespace f4m_1429bb460

// @f4 0x1429bb480
namespace f4m_1429bb480 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbee0;
void DestroyINISetting_fSnapHorizontalUnits_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSnapHorizontalUnits:Workshop"
void InitINISetting_fSnapHorizontalUnits_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbee0, 32.0f);
    FUN_142936bcc(DestroyINISetting_fSnapHorizontalUnits_Workshop);
}
}   // namespace f4m_1429bb480

// @f4 0x1429bb4f0
namespace f4m_1429bb4f0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbef8;
void DestroyINISetting_fSnapRotationDegrees_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSnapRotationDegrees:Workshop"
void InitINISetting_fSnapRotationDegrees_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbef8, 45.0f);
    FUN_142936bcc(DestroyINISetting_fSnapRotationDegrees_Workshop);
}
}   // namespace f4m_1429bb4f0

// @f4 0x1429bb560
namespace f4m_1429bb560 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbec8;
void DestroyINISetting_fSnapVerticalUnits_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSnapVerticalUnits:Workshop"
void InitINISetting_fSnapVerticalUnits_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbec8, 32.0f);
    FUN_142936bcc(DestroyINISetting_fSnapVerticalUnits_Workshop);
}
}   // namespace f4m_1429bb560

// @f4 0x1429bb5d0
namespace f4m_1429bb5d0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbc70;
void DestroyINISetting_fWireConnectEffectColorB_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWireConnectEffectColorB:Workshop"
void InitINISetting_fWireConnectEffectColorB_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbc70, 0.9f);
    FUN_142936bcc(DestroyINISetting_fWireConnectEffectColorB_Workshop);
}
}   // namespace f4m_1429bb5d0

// @f4 0x1429bb640
namespace f4m_1429bb640 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbc58;
void DestroyINISetting_fWireConnectEffectColorG_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWireConnectEffectColorG:Workshop"
void InitINISetting_fWireConnectEffectColorG_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbc58, 0.8f);
    FUN_142936bcc(DestroyINISetting_fWireConnectEffectColorG_Workshop);
}
}   // namespace f4m_1429bb640

// @f4 0x1429bb6b0
namespace f4m_1429bb6b0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbc40;
void DestroyINISetting_fWireConnectEffectColorR_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWireConnectEffectColorR:Workshop"
void InitINISetting_fWireConnectEffectColorR_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbc40, 0.8f);
    FUN_142936bcc(DestroyINISetting_fWireConnectEffectColorR_Workshop);
}
}   // namespace f4m_1429bb6b0

// @f4 0x1429bb720
namespace f4m_1429bb720 {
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

extern Setting DAT_1436dbe68;
void SettingDestructor_fWorkshopBuildBaseTimer();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopBuildBaseTimer"
void InitGameSetting_fWorkshopBuildBaseTimer()
{
    GameSettingCollection::Register(&DAT_1436dbe68, 0.1f);
    FUN_142936bcc(SettingDestructor_fWorkshopBuildBaseTimer);
}
}   // namespace f4m_1429bb720

// @f4 0x1429bb790
namespace f4m_1429bb790 {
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

extern Setting DAT_1436dbe80;
void SettingDestructor_fWorkshopBuildResourceTimer();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopBuildResourceTimer"
void InitGameSetting_fWorkshopBuildResourceTimer()
{
    GameSettingCollection::Register(&DAT_1436dbe80, 0.4f);
    FUN_142936bcc(SettingDestructor_fWorkshopBuildResourceTimer);
}
}   // namespace f4m_1429bb790

// @f4 0x1429bb800
namespace f4m_1429bb800 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbce8;
void DestroyINISetting_fWorkshopDropProxyMaxZDelta_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopDropProxyMaxZDelta:Workshop"
void InitINISetting_fWorkshopDropProxyMaxZDelta_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbce8, 1.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopDropProxyMaxZDelta_Workshop);
}
}   // namespace f4m_1429bb800

// @f4 0x1429bb870
namespace f4m_1429bb870 {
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

extern Setting DAT_1436dbc10;
void SettingDestructor_fWorkshopExperienceBase();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopExperienceBase"
void InitGameSetting_fWorkshopExperienceBase()
{
    GameSettingCollection::Register(&DAT_1436dbc10, 0.0f);
    FUN_142936bcc(SettingDestructor_fWorkshopExperienceBase);
}
}   // namespace f4m_1429bb870

// @f4 0x1429bb8e0
namespace f4m_1429bb8e0 {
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

extern Setting DAT_1436dbc28;
void SettingDestructor_fWorkshopExperienceMax();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopExperienceMax"
void InitGameSetting_fWorkshopExperienceMax()
{
    GameSettingCollection::Register(&DAT_1436dbc28, 200.0f);
    FUN_142936bcc(SettingDestructor_fWorkshopExperienceMax);
}
}   // namespace f4m_1429bb8e0

// @f4 0x1429bb950
namespace f4m_1429bb950 {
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

extern Setting DAT_1436dbbf8;
void SettingDestructor_fWorkshopExperienceMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopExperienceMult"
void InitGameSetting_fWorkshopExperienceMult()
{
    GameSettingCollection::Register(&DAT_1436dbbf8, 0.5f);
    FUN_142936bcc(SettingDestructor_fWorkshopExperienceMult);
}
}   // namespace f4m_1429bb950

// @f4 0x1429bb9c0
namespace f4m_1429bb9c0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc240;
void DestroyINISetting_fWorkshopForwardCastMaxXYBound_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopForwardCastMaxXYBound:Workshop"
void InitINISetting_fWorkshopForwardCastMaxXYBound_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc240, 0.75f);
    FUN_142936bcc(DestroyINISetting_fWorkshopForwardCastMaxXYBound_Workshop);
}
}   // namespace f4m_1429bb9c0

// @f4 0x1429bba30
namespace f4m_1429bba30 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbdd8;
void DestroyINISetting_fWorkshopItemConnectPointQueryRadius_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopItemConnectPointQueryRadius:Workshop"
void InitINISetting_fWorkshopItemConnectPointQueryRadius_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbdd8, 48.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopItemConnectPointQueryRadius_Workshop);
}
}   // namespace f4m_1429bba30

// @f4 0x1429bbaa0
namespace f4m_1429bbaa0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbd00;
void DestroyINISetting_fWorkshopItemWouldBeSnappedDistance_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopItemWouldBeSnappedDistance:Workshop"
void InitINISetting_fWorkshopItemWouldBeSnappedDistance_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbd00, 8.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopItemWouldBeSnappedDistance_Workshop);
}
}   // namespace f4m_1429bbaa0

// @f4 0x1429bbb10
namespace f4m_1429bbb10 {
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

extern Setting DAT_1436dbbe0;
void SettingDestructor_fWorkshopRepairComponentMult();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopRepairComponentMult"
void InitGameSetting_fWorkshopRepairComponentMult()
{
    GameSettingCollection::Register(&DAT_1436dbbe0, 0.1f);
    FUN_142936bcc(SettingDestructor_fWorkshopRepairComponentMult);
}
}   // namespace f4m_1429bbb10

// @f4 0x1429bbb80
namespace f4m_1429bbb80 {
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

extern Setting DAT_1436dbf88;
void SettingDestructor_fWorkshopRestrictedBuildMaxFloraRadius();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildMaxFloraRadius"
void InitGameSetting_fWorkshopRestrictedBuildMaxFloraRadius()
{
    GameSettingCollection::Register(&DAT_1436dbf88, 50.0f);
    FUN_142936bcc(SettingDestructor_fWorkshopRestrictedBuildMaxFloraRadius);
}
}   // namespace f4m_1429bbb80

// @f4 0x1429bbbf0
namespace f4m_1429bbbf0 {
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

extern Setting DAT_1436dbfb8;
void SettingDestructor_fWorkshopRestrictedBuildMaxKeywordRadius();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildMaxKeywordRadius"
void InitGameSetting_fWorkshopRestrictedBuildMaxKeywordRadius()
{
    GameSettingCollection::Register(&DAT_1436dbfb8, 50.0f);
    FUN_142936bcc(SettingDestructor_fWorkshopRestrictedBuildMaxKeywordRadius);
}
}   // namespace f4m_1429bbbf0

// @f4 0x1429bbc60
namespace f4m_1429bbc60 {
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

extern Setting DAT_1436dbfa0;
void SettingDestructor_fWorkshopRestrictedBuildMaxTurretRadius();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildMaxTurretRadius"
void InitGameSetting_fWorkshopRestrictedBuildMaxTurretRadius()
{
    GameSettingCollection::Register(&DAT_1436dbfa0, 70.0f);
    FUN_142936bcc(SettingDestructor_fWorkshopRestrictedBuildMaxTurretRadius);
}
}   // namespace f4m_1429bbc60

// @f4 0x1429bbcd0
namespace f4m_1429bbcd0 {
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

extern Setting DAT_1436dbfd0;
void SettingDestructor_fWorkshopRestrictedBuildSpacing();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopRestrictedBuildSpacing"
void InitGameSetting_fWorkshopRestrictedBuildSpacing()
{
    GameSettingCollection::Register(&DAT_1436dbfd0, 32.0f);
    FUN_142936bcc(SettingDestructor_fWorkshopRestrictedBuildSpacing);
}
}   // namespace f4m_1429bbcd0

// @f4 0x1429bbd40
namespace f4m_1429bbd40 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbcb8;
void DestroyINISetting_fWorkshopShaderOutlineBurstAmount_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopShaderOutlineBurstAmount:Workshop"
void InitINISetting_fWorkshopShaderOutlineBurstAmount_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbcb8, -2.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopShaderOutlineBurstAmount_Workshop);
}
}   // namespace f4m_1429bbd40

// @f4 0x1429bbe20
namespace f4m_1429bbe20 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc228;
void DestroyINISetting_fWorkshopShapeCastMinNormal_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopShapeCastMinNormal:Workshop"
void InitINISetting_fWorkshopShapeCastMinNormal_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc228, 0.8f);
    FUN_142936bcc(DestroyINISetting_fWorkshopShapeCastMinNormal_Workshop);
}
}   // namespace f4m_1429bbe20

// @f4 0x1429bbe90
namespace f4m_1429bbe90 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dc168;
void DestroyINISetting_fWorkshopShelterCheckHeight_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopShelterCheckHeight:Workshop"
void InitINISetting_fWorkshopShelterCheckHeight_Workshop()
{
    INISettingCollection::Register(&DAT_1436dc168, 500.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopShelterCheckHeight_Workshop);
}
}   // namespace f4m_1429bbe90

// @f4 0x1429bbf70
namespace f4m_1429bbf70 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbe08;
void DestroyINISetting_fWorkshopSnapIntersectOffset_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopSnapIntersectOffset:Workshop"
void InitINISetting_fWorkshopSnapIntersectOffset_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbe08, 32.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopSnapIntersectOffset_Workshop);
}
}   // namespace f4m_1429bbf70

// @f4 0x1429bbfe0
namespace f4m_1429bbfe0 {
class Setting;

extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_140024120();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* DAT_145edb528;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(apSetting);
    DAT_146a8c9c0 = uiSaved;
}

extern Setting DAT_1436dbdf0;
void DestroyINISetting_fWorkshopSnapIntersectTolerance_Workshop();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fWorkshopSnapIntersectTolerance:Workshop"
void InitINISetting_fWorkshopSnapIntersectTolerance_Workshop()
{
    INISettingCollection::Register(&DAT_1436dbdf0, 15.0f);
    FUN_142936bcc(DestroyINISetting_fWorkshopSnapIntersectTolerance_Workshop);
}
}   // namespace f4m_1429bbfe0
