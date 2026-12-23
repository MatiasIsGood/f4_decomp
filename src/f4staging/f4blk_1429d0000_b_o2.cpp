// src/f4staging/f4blk_1429d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429db050
namespace f4m_1429db050 {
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

extern Setting DAT_143718f10;
void DestroyINISetting_fSkyStaticFadeStart_Weather();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSkyStaticFadeStart:Weather"
void InitINISetting_fSkyStaticFadeStart_Weather()
{
    INISettingCollection::Register(&DAT_143718f10, 20000.0f);
    FUN_142936bcc(DestroyINISetting_fSkyStaticFadeStart_Weather);
}
}   // namespace f4m_1429db050

// @f4 0x1429db0c0
namespace f4m_1429db0c0 {
extern float DAT_1459db99c;
extern float DAT_1459db9a0;

void FUN_1429db0c0()
{
    DAT_1459db9a0 = DAT_1459db99c;
}
}   // namespace f4m_1429db0c0

// @f4 0x1429db0e0
namespace f4m_1429db0e0 {
extern float DAT_1459db99c;
extern float DAT_1459db9a4;

void FUN_1429db0e0()
{
    DAT_1459db9a4 = DAT_1459db99c;
}
}   // namespace f4m_1429db0e0

// @f4 0x1429db850
namespace f4m_1429db850 {
extern float DAT_1459db998;
extern float DAT_1459dba00;
extern float DAT_1459dba04;
extern float DAT_1459dba08;

void FUN_1429db850()
{
	DAT_1459dba00 = DAT_1459db998;
	DAT_1459dba04 = DAT_1459db998;
	DAT_1459dba08 = DAT_1459db998;
}
}   // namespace f4m_1429db850

// @f4 0x1429db880
namespace f4m_1429db880 {
extern float DAT_143718c1c;
extern float DAT_1459db9f0;
extern float DAT_1459db9f4;
extern float DAT_1459db9f8;

// Copies the default value into the three components.  src: reasoned name
void Globals_InitDefaultVector()
{
    float value = DAT_143718c1c;
    DAT_1459db9f0 = value;
    DAT_1459db9f4 = value;
    DAT_1459db9f8 = value;
}
}   // namespace f4m_1429db880

// @f4 0x1429db8b0
namespace f4m_1429db8b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b71550();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429db8b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b71550);
}
}   // namespace f4m_1429db8b0

// @f4 0x1429db8e0
namespace f4m_1429db8e0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429db8e0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429db8e0

// @f4 0x1429db8f0
namespace f4m_1429db8f0 {
extern uint8_t DAT_142b715b0;
void* FUN_142936bcc(void*);

void* FUN_1429db8f0(void) {
    return FUN_142936bcc(&DAT_142b715b0);
}
}   // namespace f4m_1429db8f0

// @f4 0x1429db900
namespace f4m_1429db900 {
extern uint8_t DAT_142b715c0;
void* FUN_142936bcc(void*);

void* FUN_1429db900(void) {
    return FUN_142936bcc(&DAT_142b715c0);
}
}   // namespace f4m_1429db900

// @f4 0x1429db910
namespace f4m_1429db910 {
extern unsigned char DAT_1459dba30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429db910()
{
	FUN_1414a5bf0(DAT_1459dba30, 0);
}
}   // namespace f4m_1429db910

// @f4 0x1429dbae0
namespace f4m_1429dbae0 {
void FUN_142b716d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429dbae0()
{
    FUN_142936bcc(FUN_142b716d0);
}
}   // namespace f4m_1429dbae0

// @f4 0x1429dbaf0
namespace f4m_1429dbaf0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b71730();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429dbaf0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b71730);
}
}   // namespace f4m_1429dbaf0

// @f4 0x1429dbb20
namespace f4m_1429dbb20 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429dbb20(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429dbb20

// @f4 0x1429dbb30
namespace f4m_1429dbb30 {
extern uint8_t DAT_142b71790;
void* FUN_142936bcc(void*);

void* FUN_1429dbb30(void) {
    return FUN_142936bcc(&DAT_142b71790);
}
}   // namespace f4m_1429dbb30

// @f4 0x1429dbb40
namespace f4m_1429dbb40 {
extern uint8_t DAT_142b717a0;
void* FUN_142936bcc(void*);

void* FUN_1429dbb40(void) {
    return FUN_142936bcc(&DAT_142b717a0);
}
}   // namespace f4m_1429dbb40

// @f4 0x1429dbb50
namespace f4m_1429dbb50 {
extern uint8_t DAT_142b717b0;
void* FUN_142936bcc(void*);

void* FUN_1429dbb50(void) {
    return FUN_142936bcc(&DAT_142b717b0);
}
}   // namespace f4m_1429dbb50

// @f4 0x1429dbb60
namespace f4m_1429dbb60 {
extern uint8_t DAT_142b717c0;
void* FUN_142936bcc(void*);

void* FUN_1429dbb60(void) {
    return FUN_142936bcc(&DAT_142b717c0);
}
}   // namespace f4m_1429dbb60

// @f4 0x1429dbb70
namespace f4m_1429dbb70 {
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

extern Setting DAT_1437191f0;
void SettingDestructor_fSunAlphaTransTime();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunAlphaTransTime"
void InitGameSetting_fSunAlphaTransTime()
{
    GameSettingCollection::Register(&DAT_1437191f0, 2.0f);
    FUN_142936bcc(SettingDestructor_fSunAlphaTransTime);
}
}   // namespace f4m_1429dbb70

// @f4 0x1429dbbe0
namespace f4m_1429dbbe0 {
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

extern Setting DAT_143719190;
void DestroyINISetting_fSunBaseSize_Weather();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunBaseSize:Weather"
void InitINISetting_fSunBaseSize_Weather()
{
    INISettingCollection::Register(&DAT_143719190, 425.0f);
    FUN_142936bcc(DestroyINISetting_fSunBaseSize_Weather);
}
}   // namespace f4m_1429dbbe0

// @f4 0x1429dbc50
namespace f4m_1429dbc50 {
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

extern Setting DAT_1437191a8;
void DestroyINISetting_fSunGlareSize_Weather();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunGlareSize:Weather"
void InitINISetting_fSunGlareSize_Weather()
{
    INISettingCollection::Register(&DAT_1437191a8, 600.0f);
    FUN_142936bcc(DestroyINISetting_fSunGlareSize_Weather);
}
}   // namespace f4m_1429dbc50

// @f4 0x1429dbcc0
namespace f4m_1429dbcc0 {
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

extern Setting DAT_1437191c0;
void SettingDestructor_fSunMinimumGlareScale();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunMinimumGlareScale"
void InitGameSetting_fSunMinimumGlareScale()
{
    GameSettingCollection::Register(&DAT_1437191c0, 0.25f);
    FUN_142936bcc(SettingDestructor_fSunMinimumGlareScale);
}
}   // namespace f4m_1429dbcc0

// @f4 0x1429dbd30
namespace f4m_1429dbd30 {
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

extern Setting DAT_1437191d8;
void SettingDestructor_fSunReduceGlareSpeed();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunReduceGlareSpeed"
void InitGameSetting_fSunReduceGlareSpeed()
{
    GameSettingCollection::Register(&DAT_1437191d8, 4.0f);
    FUN_142936bcc(SettingDestructor_fSunReduceGlareSpeed);
}
}   // namespace f4m_1429dbd30

// @f4 0x1429dbda0
namespace f4m_1429dbda0 {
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

extern Setting DAT_143719250;
void SettingDestructor_fSunShadowMinAngle();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunShadowMinAngle"
void InitGameSetting_fSunShadowMinAngle()
{
    GameSettingCollection::Register(&DAT_143719250, 30.0f);
    FUN_142936bcc(SettingDestructor_fSunShadowMinAngle);
}
}   // namespace f4m_1429dbda0

// @f4 0x1429dbe10
namespace f4m_1429dbe10 {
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

extern Setting DAT_143719268;
void SettingDestructor_fSunShadowScale();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunShadowScale"
void InitGameSetting_fSunShadowScale()
{
    GameSettingCollection::Register(&DAT_143719268, 0.0f);
    FUN_142936bcc(SettingDestructor_fSunShadowScale);
}
}   // namespace f4m_1429dbe10

// @f4 0x1429dbe80
namespace f4m_1429dbe80 {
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

extern Setting DAT_143719208;
void SettingDestructor_fSunXExtreme();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunXExtreme"
void InitGameSetting_fSunXExtreme()
{
    GameSettingCollection::Register(&DAT_143719208, 400.0f);
    FUN_142936bcc(SettingDestructor_fSunXExtreme);
}
}   // namespace f4m_1429dbe80

// @f4 0x1429dbef0
namespace f4m_1429dbef0 {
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

extern Setting DAT_143719220;
void SettingDestructor_fSunYExtreme();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunYExtreme"
void InitGameSetting_fSunYExtreme()
{
    GameSettingCollection::Register(&DAT_143719220, 25.0f);
    FUN_142936bcc(SettingDestructor_fSunYExtreme);
}
}   // namespace f4m_1429dbef0

// @f4 0x1429dbf60
namespace f4m_1429dbf60 {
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

extern Setting DAT_143719238;
void SettingDestructor_fSunZExtreme();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fSunZExtreme"
void InitGameSetting_fSunZExtreme()
{
    GameSettingCollection::Register(&DAT_143719238, -100.0f);
    FUN_142936bcc(SettingDestructor_fSunZExtreme);
}
}   // namespace f4m_1429dbf60

// @f4 0x1429dbfd0
namespace f4m_1429dbfd0 {
extern unsigned char DAT_1459dba40[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429dbfd0()
{
	FUN_1414a5bf0(DAT_1459dba40, 0);
}
}   // namespace f4m_1429dbfd0
