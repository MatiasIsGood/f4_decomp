// src/f4staging/f4blk_142ac0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142acf000
namespace f4m_142acf000 {
extern float DAT_145adc49c;
extern float DAT_142c494e8;
extern float DAT_145adc498;

void FUN_142acf000()
{
	DAT_145adc498 = DAT_142c494e8 * DAT_145adc49c;
}
}   // namespace f4m_142acf000

// @f4 0x142acf020
namespace f4m_142acf020 {
extern float DAT_143809de8;
extern float DAT_145adc49c;

void FUN_142acf020()
{
    DAT_145adc49c = DAT_143809de8;
}
}   // namespace f4m_142acf020

// @f4 0x142acf040
namespace f4m_142acf040 {
extern unsigned char DAT_145adc490[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142acf040()
{
	FUN_1414a5bf0(DAT_145adc490, 0);
}
}   // namespace f4m_142acf040

// @f4 0x142acf050
namespace f4m_142acf050 {
extern unsigned char DAT_145adc4b8[];
void FUN_141b10910(void*);

void FUN_142acf050()
{
    FUN_141b10910(DAT_145adc4b8);
}
}   // namespace f4m_142acf050

// @f4 0x142acf120
namespace f4m_142acf120 {
extern float DAT_143809e1c;
extern float DAT_145adc4b0;

float FUN_142acf120()
{
    DAT_145adc4b0 = 1.0f / DAT_143809e1c;
    return 1.0f / DAT_143809e1c;
}
}   // namespace f4m_142acf120

// @f4 0x142acf140
namespace f4m_142acf140 {
extern float DAT_145adc498;
extern float DAT_145adc4ac;

void FUN_142acf140()
{
    DAT_145adc4ac = DAT_145adc498;
}
}   // namespace f4m_142acf140

// @f4 0x142acf160
namespace f4m_142acf160 {
extern float DAT_145adc498;
extern float DAT_145adc4a0;

void FUN_142acf160()
{
    DAT_145adc4a0 = DAT_145adc498;
}
}   // namespace f4m_142acf160

// @f4 0x142acf1f0
namespace f4m_142acf1f0 {
extern float DAT_145adc49c;
extern float DAT_145adc4a4;

void FUN_142acf1f0()
{
    DAT_145adc4a4 = DAT_145adc49c;
}
}   // namespace f4m_142acf1f0

// @f4 0x142acf210
namespace f4m_142acf210 {
extern float DAT_145adc49c;
extern float DAT_145adc4a8;

void FUN_142acf210()
{
    DAT_145adc4a8 = DAT_145adc49c;
}
}   // namespace f4m_142acf210

// @f4 0x142acf230
namespace f4m_142acf230 {
extern float DAT_145adc4b0;
extern float DAT_145adc4d0;
extern float DAT_145adc4d4;
extern float DAT_145adc4d8;

void FUN_142acf230()
{
	DAT_145adc4d0 = DAT_145adc4b0;
	DAT_145adc4d4 = DAT_145adc4b0;
	DAT_145adc4d8 = DAT_145adc4b0;
}
}   // namespace f4m_142acf230

// @f4 0x142acf260
namespace f4m_142acf260 {
extern float DAT_143809e1c;
extern float DAT_145adc4c0;
extern float DAT_145adc4c4;
extern float DAT_145adc4c8;

void FUN_142acf260()
{
	DAT_145adc4c0 = DAT_143809e1c;
	DAT_145adc4c4 = DAT_143809e1c;
	DAT_145adc4c8 = DAT_143809e1c;
}
}   // namespace f4m_142acf260

// @f4 0x142acf290
namespace f4m_142acf290 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142acf290()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142acf290

// @f4 0x142acf2e0
namespace f4m_142acf2e0 {
// dynamic initializer for 'g_TitleSequenceMenuFactory'  // src: PDB 1.10.155

extern const char DAT_143809e80[];     // g_pTitleSequenceMenuNameA  // src: STRING "TitleSequenceMenu"
extern void* DAT_1458d0898;            // the shared UI instance (pinstanceS)
extern unsigned char DAT_145a66dd0[];  // static buffer backing the UI instance

// TMenuFactory<TitleSequenceMenu>::CreateMenu  // src: PDB 1.10.155
void* FUN_1412b5160(const void* message);

// UI::UI, constructed in place in its static buffer  // src: PDB 1.10.155
void* FUN_1420419c0(void* instanceBuffer);

// UI::RegisterMenu  // src: PDB 1.10.155
typedef void* (*CreateMenuFn)(const void*);
void FUN_142043cf0(void* ui, const char* menuName, CreateMenuFn factory, void* reserved);

void FUN_142acf2e0()
{
    void* ui = DAT_1458d0898;
    if (ui == NULL) {
        ui = FUN_1420419c0(DAT_145a66dd0);
        DAT_1458d0898 = ui;
    }
    FUN_142043cf0(ui, DAT_143809e80, FUN_1412b5160, NULL);
}
}   // namespace f4m_142acf2e0

// @f4 0x142acf3d0
namespace f4m_142acf3d0 {
extern unsigned char DAT_145adc4f8[];
extern unsigned char DAT_145adc508[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bf5720();

void FUN_142acf3d0()
{
    FUN_141b10fd0(DAT_145adc4f8);
    FUN_141b10d00(DAT_145adc508);
    FUN_142936bcc(FUN_142bf5720);
}
}   // namespace f4m_142acf3d0

// @f4 0x142acf400
namespace f4m_142acf400 {
extern unsigned char DAT_145adc4e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142acf400()
{
	FUN_1414a5bf0(DAT_145adc4e8, 0);
}
}   // namespace f4m_142acf400

// @f4 0x142acf470
namespace f4m_142acf470 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* FUN_1420419c0(const char* registry);
uint64_t FUN_142043cf0(void* manager, const char* name, void* callback, int flags);
void FUN_1412b5e90();

uint64_t FUN_142acf470()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    }

    return FUN_142043cf0(DAT_1458d0898, "TutorialMenu", (void*)&FUN_1412b5e90, 0);
}
}   // namespace f4m_142acf470

// @f4 0x142acf9d0
namespace f4m_142acf9d0 {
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

extern Setting DAT_143809ff0;
void DestroyINISetting_fBookLightDimmerValue_Interface();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fBookLightDimmerValue:Interface"
void InitINISetting_fBookLightDimmerValue_Interface()
{
    INISettingCollection::Register(&DAT_143809ff0, 1.75f);
    FUN_142936bcc(DestroyINISetting_fBookLightDimmerValue_Interface);
}
}   // namespace f4m_142acf9d0

// @f4 0x142acfa40
namespace f4m_142acfa40 {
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

extern Setting DAT_143809fd8;
void DestroyINISetting_fBookLightRadius_Interface();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fBookLightRadius:Interface"
void InitINISetting_fBookLightRadius_Interface()
{
    INISettingCollection::Register(&DAT_143809fd8, 400.0f);
    FUN_142936bcc(DestroyINISetting_fBookLightRadius_Interface);
}
}   // namespace f4m_142acfa40

// @f4 0x142acfab0
namespace f4m_142acfab0 {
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

extern Setting DAT_143809f48;
void DestroyINISetting_fBookLightX_Interface();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fBookLightX:Interface"
void InitINISetting_fBookLightX_Interface()
{
    INISettingCollection::Register(&DAT_143809f48, 100.0f);
    FUN_142936bcc(DestroyINISetting_fBookLightX_Interface);
}
}   // namespace f4m_142acfab0

// @f4 0x142acfb20
namespace f4m_142acfb20 {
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

extern Setting DAT_143809f60;
void DestroyINISetting_fBookLightY_Interface();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fBookLightY:Interface"
void InitINISetting_fBookLightY_Interface()
{
    INISettingCollection::Register(&DAT_143809f60, 350.0f);
    FUN_142936bcc(DestroyINISetting_fBookLightY_Interface);
}
}   // namespace f4m_142acfb20

// @f4 0x142acfb90
namespace f4m_142acfb90 {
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

extern Setting DAT_143809f78;
void DestroyINISetting_fBookLightZ_Interface();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fBookLightZ:Interface"
void InitINISetting_fBookLightZ_Interface()
{
    INISettingCollection::Register(&DAT_143809f78, 100.0f);
    FUN_142936bcc(DestroyINISetting_fBookLightZ_Interface);
}
}   // namespace f4m_142acfb90
