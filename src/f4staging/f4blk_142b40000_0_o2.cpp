// src/f4staging/f4blk_142b40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b40010
namespace f4m_142b40010 {
extern float DAT_1438ad154;
extern float DAT_146595090;

void FUN_142b40010()
{
    DAT_146595090 = DAT_1438ad154;
}
}   // namespace f4m_142b40010

// @f4 0x142b40030
namespace f4m_142b40030 {
extern float DAT_14659509c;
extern float DAT_1465950a0;

void FUN_142b40030()
{
    DAT_1465950a0 = DAT_14659509c;
}
}   // namespace f4m_142b40030

// @f4 0x142b400c0
namespace f4m_142b400c0 {
extern float DAT_146595090;
extern float DAT_146595094;

void FUN_142b400c0()
{
    DAT_146595094 = DAT_146595090;
}
}   // namespace f4m_142b400c0

// @f4 0x142b400e0
namespace f4m_142b400e0 {
extern float DAT_146595090;
extern float DAT_146595098;

void FUN_142b400e0()
{
    DAT_146595098 = DAT_146595090;
}
}   // namespace f4m_142b400e0

// @f4 0x142b40170
namespace f4m_142b40170 {
extern float DAT_1438ad154;
extern float DAT_1465950a8;

// Derives one global setting from another at startup.
void FUN_142b40170()
{
    DAT_1465950a8 = DAT_1438ad154 * 120.0f;
}
}   // namespace f4m_142b40170

// @f4 0x142b40190
namespace f4m_142b40190 {
extern float DAT_1438ad154;
extern float DAT_1465950a4;

// Derives one global setting from another at startup.
void FUN_142b40190()
{
    DAT_1465950a4 = DAT_1438ad154 * 20.0f;
}
}   // namespace f4m_142b40190

// @f4 0x142b401b0
namespace f4m_142b401b0 {
extern float DAT_1438ad154;
extern float DAT_1465950ac;

// Derives one global setting from another at startup.
void FUN_142b401b0()
{
    DAT_1465950ac = DAT_1438ad154 * 60.0f;
}
}   // namespace f4m_142b401b0

// @f4 0x142b401d0
namespace f4m_142b401d0 {
extern float DAT_1465950b0;
extern float DAT_1465950bc;

// Derives one global setting from another at startup.
void FUN_142b401d0()
{
    DAT_1465950bc = DAT_1465950b0 * 15.0f;
}
}   // namespace f4m_142b401d0

// @f4 0x142b401f0
namespace f4m_142b401f0 {
extern float DAT_1438ad35c;
extern float DAT_1465950b0;

void FUN_142b401f0()
{
    DAT_1465950b0 = DAT_1438ad35c;
}
}   // namespace f4m_142b401f0

// @f4 0x142b40210
namespace f4m_142b40210 {
extern float DAT_1465950bc;
extern float DAT_1465950c0;

void FUN_142b40210()
{
    DAT_1465950c0 = DAT_1465950bc;
}
}   // namespace f4m_142b40210

// @f4 0x142b40230
namespace f4m_142b40230 {
extern float DAT_1465950b0;
extern float DAT_1465950b4;

void FUN_142b40230()
{
    DAT_1465950b4 = DAT_1465950b0;
}
}   // namespace f4m_142b40230

// @f4 0x142b40250
namespace f4m_142b40250 {
extern float DAT_1465950b0;
extern float DAT_1465950b8;

void FUN_142b40250()
{
    DAT_1465950b8 = DAT_1465950b0;
}
}   // namespace f4m_142b40250

// @f4 0x142b40270
namespace f4m_142b40270 {
extern float DAT_1438ad3ac;
extern float DAT_1465950dc;

void FUN_142b40270()
{
    DAT_1465950dc = DAT_1438ad3ac;
}
}   // namespace f4m_142b40270

// @f4 0x142b40290
namespace f4m_142b40290 {
extern float DAT_1465950dc;
extern float DAT_1465950d8;

// Derives one global setting from another at startup.
void FUN_142b40290()
{
    DAT_1465950d8 = DAT_1465950dc * 45.0f;
}
}   // namespace f4m_142b40290

// @f4 0x142b402b0
namespace f4m_142b402b0 {
extern float DAT_1438ad3bc;
extern float DAT_1465950d4;

// Derives one global setting from another at startup.
void FUN_142b402b0()
{
    DAT_1465950d4 = 1.0f / DAT_1438ad3bc;
}
}   // namespace f4m_142b402b0

// @f4 0x142b403b0
namespace f4m_142b403b0 {
extern float DAT_1465950d4;
extern float DAT_1465950f0;
extern float DAT_1465950f4;
extern float DAT_1465950f8;

void FUN_142b403b0()
{
	DAT_1465950f0 = DAT_1465950d4;
	DAT_1465950f4 = DAT_1465950d4;
	DAT_1465950f8 = DAT_1465950d4;
}
}   // namespace f4m_142b403b0

// @f4 0x142b403e0
namespace f4m_142b403e0 {
extern float DAT_1438ad3bc;
extern float DAT_1465950e0;
extern float DAT_1465950e4;
extern float DAT_1465950e8;

void FUN_142b403e0()
{
	DAT_1465950e0 = DAT_1438ad3bc;
	DAT_1465950e4 = DAT_1438ad3bc;
	DAT_1465950e8 = DAT_1438ad3bc;
}
}   // namespace f4m_142b403e0

// @f4 0x142b404f0
namespace f4m_142b404f0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438ad428;   // INISetting "iDefaultRetryCount:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c04080();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iDefaultRetryCount:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at DAT_1438ad428)
void InitINISetting_iDefaultRetryCount_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438ad428);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c04080);
}
}   // namespace f4m_142b404f0

// @f4 0x142b40550
namespace f4m_142b40550 {
extern float DAT_146595100;
extern float DAT_14659510c;

// Derives one global setting from another at startup.
void FUN_142b40550()
{
    DAT_14659510c = DAT_146595100 * 15.0f;
}
}   // namespace f4m_142b40550

// @f4 0x142b40570
namespace f4m_142b40570 {
extern float DAT_1438ad474;
extern float DAT_146595100;

void FUN_142b40570()
{
    DAT_146595100 = DAT_1438ad474;
}
}   // namespace f4m_142b40570

// @f4 0x142b40590
namespace f4m_142b40590 {
extern float DAT_146595100;
extern float DAT_146595114;

// Derives one global setting from another at startup.
void FUN_142b40590()
{
    DAT_146595114 = DAT_146595100 * 45.0f;
}
}   // namespace f4m_142b40590

// @f4 0x142b405b0
namespace f4m_142b405b0 {
extern float DAT_14659510c;
extern float DAT_146595110;

void FUN_142b405b0()
{
    DAT_146595110 = DAT_14659510c;
}
}   // namespace f4m_142b405b0

// @f4 0x142b405d0
namespace f4m_142b405d0 {
extern float DAT_146595100;
extern float DAT_146595104;

void FUN_142b405d0()
{
    DAT_146595104 = DAT_146595100;
}
}   // namespace f4m_142b405d0

// @f4 0x142b405f0
namespace f4m_142b405f0 {
extern float DAT_146595100;
extern float DAT_146595108;

void FUN_142b405f0()
{
    DAT_146595108 = DAT_146595100;
}
}   // namespace f4m_142b405f0

// @f4 0x142b40610
namespace f4m_142b40610 {
extern float DAT_146595118;
extern float DAT_146595124;

// Derives one global setting from another at startup.
void FUN_142b40610()
{
    DAT_146595124 = DAT_146595118 * 15.0f;
}
}   // namespace f4m_142b40610

// @f4 0x142b40630
namespace f4m_142b40630 {
extern float DAT_1438ad558;
extern float DAT_146595118;

void FUN_142b40630()
{
    DAT_146595118 = DAT_1438ad558;
}
}   // namespace f4m_142b40630

// @f4 0x142b40650
namespace f4m_142b40650 {
extern float DAT_146595124;
extern float DAT_146595128;

void FUN_142b40650()
{
    DAT_146595128 = DAT_146595124;
}
}   // namespace f4m_142b40650

// @f4 0x142b40670
namespace f4m_142b40670 {
extern float DAT_146595118;
extern float DAT_14659511c;

void FUN_142b40670()
{
    DAT_14659511c = DAT_146595118;
}
}   // namespace f4m_142b40670

// @f4 0x142b40690
namespace f4m_142b40690 {
extern float DAT_146595118;
extern float DAT_146595120;

void FUN_142b40690()
{
    DAT_146595120 = DAT_146595118;
}
}   // namespace f4m_142b40690

// @f4 0x142b406b0
namespace f4m_142b406b0 {
extern float DAT_14659512c;
extern float DAT_146595138;

// Derives one global setting from another at startup.
void FUN_142b406b0()
{
    DAT_146595138 = DAT_14659512c * 15.0f;
}
}   // namespace f4m_142b406b0

// @f4 0x142b406d0
namespace f4m_142b406d0 {
extern float DAT_1438ad5c0;
extern float DAT_14659512c;

void FUN_142b406d0()
{
    DAT_14659512c = DAT_1438ad5c0;
}
}   // namespace f4m_142b406d0

// @f4 0x142b406f0
namespace f4m_142b406f0 {
extern float DAT_146595138;
extern float DAT_14659513c;

void FUN_142b406f0()
{
    DAT_14659513c = DAT_146595138;
}
}   // namespace f4m_142b406f0

// @f4 0x142b40710
namespace f4m_142b40710 {
extern float DAT_14659512c;
extern float DAT_146595130;

void FUN_142b40710()
{
    DAT_146595130 = DAT_14659512c;
}
}   // namespace f4m_142b40710

// @f4 0x142b40730
namespace f4m_142b40730 {
extern float DAT_14659512c;
extern float DAT_146595134;

void FUN_142b40730()
{
    DAT_146595134 = DAT_14659512c;
}
}   // namespace f4m_142b40730

// @f4 0x142b40750
namespace f4m_142b40750 {
extern float DAT_146595140;
extern float DAT_14659514c;

// Derives one global setting from another at startup.
void FUN_142b40750()
{
    DAT_14659514c = DAT_146595140 * 15.0f;
}
}   // namespace f4m_142b40750

// @f4 0x142b40770
namespace f4m_142b40770 {
extern float DAT_1438ad628;
extern float DAT_146595140;

void FUN_142b40770()
{
    DAT_146595140 = DAT_1438ad628;
}
}   // namespace f4m_142b40770

// @f4 0x142b40790
namespace f4m_142b40790 {
extern float DAT_14659514c;
extern float DAT_146595154;

void FUN_142b40790()
{
    DAT_146595154 = DAT_14659514c;
}
}   // namespace f4m_142b40790

// @f4 0x142b407b0
namespace f4m_142b407b0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INISettingCollection* DAT_145edb528;   // the INISettingCollection singleton
extern Setting DAT_1438ad678;   // INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c040c0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPathFollowerTweenBackToPathCenter:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bPathFollowerTweenBackToPathCenter:Pathfinding" (the key of the setting at DAT_1438ad678)
void InitINISetting_bPathFollowerTweenBackToPathCenter_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438ad678);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c040c0);
}
}   // namespace f4m_142b407b0

// @f4 0x142b40880
namespace f4m_142b40880 {
extern float DAT_14659514c;
extern float DAT_146595150;

void FUN_142b40880()
{
    DAT_146595150 = DAT_14659514c;
}
}   // namespace f4m_142b40880

// @f4 0x142b408a0
namespace f4m_142b408a0 {
extern float DAT_146595140;
extern float DAT_146595144;

void FUN_142b408a0()
{
    DAT_146595144 = DAT_146595140;
}
}   // namespace f4m_142b408a0

// @f4 0x142b408c0
namespace f4m_142b408c0 {
extern float DAT_146595140;
extern float DAT_146595148;

void FUN_142b408c0()
{
    DAT_146595148 = DAT_146595140;
}
}   // namespace f4m_142b408c0

// @f4 0x142b408e0
namespace f4m_142b408e0 {
extern float DAT_146595158;
extern float DAT_146595164;

// Derives one global setting from another at startup.
void FUN_142b408e0()
{
    DAT_146595164 = DAT_146595158 * 15.0f;
}
}   // namespace f4m_142b408e0

// @f4 0x142b40900
namespace f4m_142b40900 {
extern float DAT_1438ad6d0;
extern float DAT_146595158;

void FUN_142b40900()
{
    DAT_146595158 = DAT_1438ad6d0;
}
}   // namespace f4m_142b40900

// @f4 0x142b40920
namespace f4m_142b40920 {
extern float DAT_146595164;
extern float DAT_146595168;

void FUN_142b40920()
{
    DAT_146595168 = DAT_146595164;
}
}   // namespace f4m_142b40920

// @f4 0x142b40940
namespace f4m_142b40940 {
extern float DAT_146595158;
extern float DAT_14659515c;

void FUN_142b40940()
{
    DAT_14659515c = DAT_146595158;
}
}   // namespace f4m_142b40940

// @f4 0x142b40960
namespace f4m_142b40960 {
extern float DAT_146595158;
extern float DAT_146595160;

void FUN_142b40960()
{
    DAT_146595160 = DAT_146595158;
}
}   // namespace f4m_142b40960

// @f4 0x142b40980
namespace f4m_142b40980 {
extern float DAT_146595170;
extern float DAT_14659517c;

// Derives one global setting from another at startup.
void FUN_142b40980()
{
    DAT_14659517c = DAT_146595170 * 15.0f;
}
}   // namespace f4m_142b40980

// @f4 0x142b409a0
namespace f4m_142b409a0 {
extern float DAT_1438ad748;
extern float DAT_146595170;

void FUN_142b409a0()
{
    DAT_146595170 = DAT_1438ad748;
}
}   // namespace f4m_142b409a0

// @f4 0x142b409c0
namespace f4m_142b409c0 {
extern float DAT_1438ad77c;
extern float DAT_146595184;

// Derives one global setting from another at startup.
void FUN_142b409c0()
{
    DAT_146595184 = 1.0f / DAT_1438ad77c;
}
}   // namespace f4m_142b409c0

// @f4 0x142b409e0
namespace f4m_142b409e0 {
extern float DAT_14659517c;
extern float DAT_146595180;

void FUN_142b409e0()
{
    DAT_146595180 = DAT_14659517c;
}
}   // namespace f4m_142b409e0

// @f4 0x142b40a00
namespace f4m_142b40a00 {
extern float DAT_146595170;
extern float DAT_146595174;

void FUN_142b40a00()
{
    DAT_146595174 = DAT_146595170;
}
}   // namespace f4m_142b40a00

// @f4 0x142b40a20
namespace f4m_142b40a20 {
extern float DAT_146595170;
extern float DAT_146595178;

void FUN_142b40a20()
{
    DAT_146595178 = DAT_146595170;
}
}   // namespace f4m_142b40a20

// @f4 0x142b40a40
namespace f4m_142b40a40 {
extern float DAT_146595184;
extern float DAT_1465951a0;
extern float DAT_1465951a4;
extern float DAT_1465951a8;

void FUN_142b40a40()
{
	DAT_1465951a0 = DAT_146595184;
	DAT_1465951a4 = DAT_146595184;
	DAT_1465951a8 = DAT_146595184;
}
}   // namespace f4m_142b40a40

// @f4 0x142b40a70
namespace f4m_142b40a70 {
extern float DAT_1438ad77c;
extern float DAT_146595190;
extern float DAT_146595194;
extern float DAT_146595198;

void FUN_142b40a70()
{
	DAT_146595190 = DAT_1438ad77c;
	DAT_146595194 = DAT_1438ad77c;
	DAT_146595198 = DAT_1438ad77c;
}
}   // namespace f4m_142b40a70

// @f4 0x142b40aa0
namespace f4m_142b40aa0 {
extern float DAT_1465951b0;
extern float DAT_1465951bc;

// Derives one global setting from another at startup.
void FUN_142b40aa0()
{
    DAT_1465951bc = DAT_1465951b0 * 15.0f;
}
}   // namespace f4m_142b40aa0

// @f4 0x142b40ac0
namespace f4m_142b40ac0 {
extern "C" float DAT_1438ad7b8;
extern "C" float DAT_1465951b0;

void FUN_142b40ac0()
{
    float val = DAT_1438ad7b8;
    DAT_1465951b0 = val;
}
}   // namespace f4m_142b40ac0

// @f4 0x142b40ae0
namespace f4m_142b40ae0 {
extern float DAT_1465951bc;
extern float DAT_1465951c0;

void FUN_142b40ae0()
{
    DAT_1465951c0 = DAT_1465951bc;
}
}   // namespace f4m_142b40ae0

// @f4 0x142b40b00
namespace f4m_142b40b00 {
extern "C" float DAT_1465951b0;
extern "C" float DAT_1465951b4;

void FUN_142b40b00()
{
    float val = DAT_1465951b0;
    DAT_1465951b4 = val;
}
}   // namespace f4m_142b40b00

// @f4 0x142b40b20
namespace f4m_142b40b20 {
extern float DAT_1465951b0;
extern float DAT_1465951b8;

void FUN_142b40b20()
{
    DAT_1465951b8 = DAT_1465951b0;
}
}   // namespace f4m_142b40b20

// @f4 0x142b40b40
namespace f4m_142b40b40 {
extern float DAT_1465951c4;
extern float DAT_1465951d0;

// Derives one global setting from another at startup.
void FUN_142b40b40()
{
    DAT_1465951d0 = DAT_1465951c4 * 15.0f;
}
}   // namespace f4m_142b40b40

// @f4 0x142b40b60
namespace f4m_142b40b60 {
extern float DAT_1438ad828;
extern float DAT_1465951c4;

void FUN_142b40b60()
{
    DAT_1465951c4 = DAT_1438ad828;
}
}   // namespace f4m_142b40b60

// @f4 0x142b40b80
namespace f4m_142b40b80 {
extern float DAT_1465951d0;
extern float DAT_1465951d4;

void FUN_142b40b80()
{
    DAT_1465951d4 = DAT_1465951d0;
}
}   // namespace f4m_142b40b80

// @f4 0x142b40ba0
namespace f4m_142b40ba0 {
extern float DAT_1465951c4;
extern float DAT_1465951c8;

void FUN_142b40ba0()
{
    DAT_1465951c8 = DAT_1465951c4;
}
}   // namespace f4m_142b40ba0

// @f4 0x142b40bc0
namespace f4m_142b40bc0 {
extern float DAT_1465951c4;
extern float DAT_1465951cc;

void FUN_142b40bc0()
{
    DAT_1465951cc = DAT_1465951c4;
}
}   // namespace f4m_142b40bc0

// @f4 0x142b40be0
namespace f4m_142b40be0 {
extern float DAT_1465951dc;
extern float DAT_1465951e4;

// Derives one global setting from another at startup.
void FUN_142b40be0()
{
    DAT_1465951e4 = DAT_1465951dc * 10.0f;
}
}   // namespace f4m_142b40be0

// @f4 0x142b40c00
namespace f4m_142b40c00 {
extern float DAT_1465951dc;
extern float DAT_146595200;

// Derives one global setting from another at startup.
void FUN_142b40c00()
{
    DAT_146595200 = DAT_1465951dc * 120.0f;
}
}   // namespace f4m_142b40c00

// @f4 0x142b40c20
namespace f4m_142b40c20 {
extern float DAT_1465951dc;
extern float DAT_146595204;

// Derives one global setting from another at startup.
void FUN_142b40c20()
{
    DAT_146595204 = DAT_1465951dc * 135.0f;
}
}   // namespace f4m_142b40c20

// @f4 0x142b40c40
namespace f4m_142b40c40 {
extern float DAT_1465951dc;
extern float DAT_146595208;

// Derives one global setting from another at startup.
void FUN_142b40c40()
{
    DAT_146595208 = DAT_1465951dc * 150.0f;
}
}   // namespace f4m_142b40c40

// @f4 0x142b40c60
namespace f4m_142b40c60 {
extern float DAT_1465951dc;
extern float DAT_1465951e8;

// Derives one global setting from another at startup.
void FUN_142b40c60()
{
    DAT_1465951e8 = DAT_1465951dc * 15.0f;
}
}   // namespace f4m_142b40c60

// @f4 0x142b40c80
namespace f4m_142b40c80 {
extern float DAT_1465951dc;
extern float DAT_14659520c;

// Derives one global setting from another at startup.
void FUN_142b40c80()
{
    DAT_14659520c = DAT_1465951dc * 180.0f;
}
}   // namespace f4m_142b40c80

// @f4 0x142b40ca0
namespace f4m_142b40ca0 {
extern float DAT_1438ad8f8;
extern float DAT_1465951dc;

void FUN_142b40ca0()
{
    DAT_1465951dc = DAT_1438ad8f8;
}
}   // namespace f4m_142b40ca0

// @f4 0x142b40cc0
namespace f4m_142b40cc0 {
extern float DAT_1465951dc;
extern float DAT_146595210;

// Derives one global setting from another at startup.
void FUN_142b40cc0()
{
    DAT_146595210 = DAT_1465951dc * 270.0f;
}
}   // namespace f4m_142b40cc0

// @f4 0x142b40ce0
namespace f4m_142b40ce0 {
extern float DAT_1465951dc;
extern float DAT_1465951ec;

// Derives one global setting from another at startup.
void FUN_142b40ce0()
{
    DAT_1465951ec = DAT_1465951dc * 30.0f;
}
}   // namespace f4m_142b40ce0

// @f4 0x142b40d00
namespace f4m_142b40d00 {
extern float DAT_1465951dc;
extern float DAT_146595214;

// Derives one global setting from another at startup.
void FUN_142b40d00()
{
    DAT_146595214 = DAT_1465951dc * 360.0f;
}
}   // namespace f4m_142b40d00

// @f4 0x142b40d20
namespace f4m_142b40d20 {
extern float DAT_1465951dc;
extern float DAT_1465951f0;

// Derives one global setting from another at startup.
void FUN_142b40d20()
{
    DAT_1465951f0 = DAT_1465951dc * 45.0f;
}
}   // namespace f4m_142b40d20

// @f4 0x142b40d40
namespace f4m_142b40d40 {
extern float DAT_1465951dc;
extern float DAT_1465951e0;

// Derives one global setting from another at startup.
void FUN_142b40d40()
{
    DAT_1465951e0 = DAT_1465951dc * 5.0f;
}
}   // namespace f4m_142b40d40

// @f4 0x142b40d60
namespace f4m_142b40d60 {
extern float DAT_1465951dc;
extern float DAT_1465951f4;

// Derives one global setting from another at startup.
void FUN_142b40d60()
{
    DAT_1465951f4 = DAT_1465951dc * 60.0f;
}
}   // namespace f4m_142b40d60

// @f4 0x142b40d80
namespace f4m_142b40d80 {
extern float DAT_1465951dc;
extern float DAT_1465951f8;

// Derives one global setting from another at startup.
void FUN_142b40d80()
{
    DAT_1465951f8 = DAT_1465951dc * 75.0f;
}
}   // namespace f4m_142b40d80

// @f4 0x142b40da0
namespace f4m_142b40da0 {
extern float DAT_1465951dc;
extern float DAT_1465951fc;

// Derives one global setting from another at startup.
void FUN_142b40da0()
{
    DAT_1465951fc = DAT_1465951dc * 90.0f;
}
}   // namespace f4m_142b40da0

// @f4 0x142b40dc0
namespace f4m_142b40dc0 {
extern float DAT_14659523c;
extern float DAT_146595244;

// Derives one global setting from another at startup.
void FUN_142b40dc0()
{
    DAT_146595244 = DAT_14659523c * 10.0f;
}
}   // namespace f4m_142b40dc0

// @f4 0x142b40de0
namespace f4m_142b40de0 {
extern float DAT_14659523c;
extern float DAT_146595260;

// Derives one global setting from another at startup.
void FUN_142b40de0()
{
    DAT_146595260 = DAT_14659523c * 120.0f;
}
}   // namespace f4m_142b40de0

// @f4 0x142b40e00
namespace f4m_142b40e00 {
extern float DAT_14659523c;
extern float DAT_146595264;

// Derives one global setting from another at startup.
void FUN_142b40e00()
{
    DAT_146595264 = DAT_14659523c * 135.0f;
}
}   // namespace f4m_142b40e00

// @f4 0x142b40e20
namespace f4m_142b40e20 {
extern float DAT_14659523c;
extern float DAT_146595268;

// Derives one global setting from another at startup.
void FUN_142b40e20()
{
    DAT_146595268 = DAT_14659523c * 150.0f;
}
}   // namespace f4m_142b40e20

// @f4 0x142b40e40
namespace f4m_142b40e40 {
extern float DAT_14659523c;
extern float DAT_146595248;

// Derives one global setting from another at startup.
void FUN_142b40e40()
{
    DAT_146595248 = DAT_14659523c * 15.0f;
}
}   // namespace f4m_142b40e40

// @f4 0x142b40e60
namespace f4m_142b40e60 {
extern float DAT_14659523c;
extern float DAT_14659526c;

// Derives one global setting from another at startup.
void FUN_142b40e60()
{
    DAT_14659526c = DAT_14659523c * 180.0f;
}
}   // namespace f4m_142b40e60

// @f4 0x142b40e80
namespace f4m_142b40e80 {
extern "C" float DAT_1438ad904;
extern "C" float DAT_14659523c;

void FUN_142b40e80()
{
    float val = DAT_1438ad904;
    DAT_14659523c = val;
}
}   // namespace f4m_142b40e80

// @f4 0x142b40ea0
namespace f4m_142b40ea0 {
extern float DAT_14659523c;
extern float DAT_146595270;

// Derives one global setting from another at startup.
void FUN_142b40ea0()
{
    DAT_146595270 = DAT_14659523c * 270.0f;
}
}   // namespace f4m_142b40ea0

// @f4 0x142b40ec0
namespace f4m_142b40ec0 {
extern float DAT_14659523c;
extern float DAT_14659524c;

// Derives one global setting from another at startup.
void FUN_142b40ec0()
{
    DAT_14659524c = DAT_14659523c * 30.0f;
}
}   // namespace f4m_142b40ec0

// @f4 0x142b40ee0
namespace f4m_142b40ee0 {
extern float DAT_14659523c;
extern float DAT_146595274;

// Derives one global setting from another at startup.
void FUN_142b40ee0()
{
    DAT_146595274 = DAT_14659523c * 360.0f;
}
}   // namespace f4m_142b40ee0

// @f4 0x142b40f00
namespace f4m_142b40f00 {
extern float DAT_14659523c;
extern float DAT_146595250;

// Derives one global setting from another at startup.
void FUN_142b40f00()
{
    DAT_146595250 = DAT_14659523c * 45.0f;
}
}   // namespace f4m_142b40f00

// @f4 0x142b40f20
namespace f4m_142b40f20 {
extern float DAT_14659523c;
extern float DAT_146595240;

// Derives one global setting from another at startup.
void FUN_142b40f20()
{
    DAT_146595240 = DAT_14659523c * 5.0f;
}
}   // namespace f4m_142b40f20

// @f4 0x142b40f40
namespace f4m_142b40f40 {
extern float DAT_14659523c;
extern float DAT_146595254;

// Derives one global setting from another at startup.
void FUN_142b40f40()
{
    DAT_146595254 = DAT_14659523c * 60.0f;
}
}   // namespace f4m_142b40f40

// @f4 0x142b40f60
namespace f4m_142b40f60 {
extern float DAT_14659523c;
extern float DAT_146595258;

// Derives one global setting from another at startup.
void FUN_142b40f60()
{
    DAT_146595258 = DAT_14659523c * 75.0f;
}
}   // namespace f4m_142b40f60

// @f4 0x142b40f80
namespace f4m_142b40f80 {
extern float DAT_14659523c;
extern float DAT_14659525c;

// Derives one global setting from another at startup.
void FUN_142b40f80()
{
    DAT_14659525c = DAT_14659523c * 90.0f;
}
}   // namespace f4m_142b40f80

// @f4 0x142b40fa0
namespace f4m_142b40fa0 {
extern float DAT_14659529c;
extern float DAT_1465952a4;

// Derives one global setting from another at startup.
void FUN_142b40fa0()
{
    DAT_1465952a4 = DAT_14659529c * 10.0f;
}
}   // namespace f4m_142b40fa0

// @f4 0x142b40fc0
namespace f4m_142b40fc0 {
extern float DAT_14659529c;
extern float DAT_1465952c0;

// Derives one global setting from another at startup.
void FUN_142b40fc0()
{
    DAT_1465952c0 = DAT_14659529c * 120.0f;
}
}   // namespace f4m_142b40fc0

// @f4 0x142b40fe0
namespace f4m_142b40fe0 {
extern float DAT_14659529c;
extern float DAT_1465952c4;

// Derives one global setting from another at startup.
void FUN_142b40fe0()
{
    DAT_1465952c4 = DAT_14659529c * 135.0f;
}
}   // namespace f4m_142b40fe0
