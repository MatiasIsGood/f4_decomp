// src/f4staging/f4blk_142a70000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a78000
namespace f4m_142a78000 {
extern float DAT_145a6033c;
extern float DAT_145a60350;
extern float DAT_145a60354;
extern float DAT_145a60358;

void FUN_142a78000()
{
	DAT_145a60350 = DAT_145a6033c;
	DAT_145a60354 = DAT_145a6033c;
	DAT_145a60358 = DAT_145a6033c;
}
}   // namespace f4m_142a78000

// @f4 0x142a78030
namespace f4m_142a78030 {
extern float DAT_14375c0fc;
extern float DAT_145a60340;
extern float DAT_145a60344;
extern float DAT_145a60348;

void FUN_142a78030()
{
	DAT_145a60340 = DAT_14375c0fc;
	DAT_145a60344 = DAT_14375c0fc;
	DAT_145a60348 = DAT_14375c0fc;
}
}   // namespace f4m_142a78030

// @f4 0x142a78060
namespace f4m_142a78060 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7ed0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a78060() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7ed0);
}
}   // namespace f4m_142a78060

// @f4 0x142a78090
namespace f4m_142a78090 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a78090()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a78090

// @f4 0x142a780a0
namespace f4m_142a780a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a780a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a780a0

// @f4 0x142a780f0
namespace f4m_142a780f0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7f30;

void FUN_142a780f0()
{
    FUN_142936bcc(&DAT_142bc7f30);
}
}   // namespace f4m_142a780f0

// @f4 0x142a78100
namespace f4m_142a78100 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7f40;

void FUN_142a78100()
{
    FUN_142936bcc(&DAT_142bc7f40);
}
}   // namespace f4m_142a78100

// @f4 0x142a78110
namespace f4m_142a78110 {
void FUN_142936bcc(void* object);
extern char DAT_142bc7f50;

void FUN_142a78110()
{
    FUN_142936bcc(&DAT_142bc7f50);
}
}   // namespace f4m_142a78110

// @f4 0x142a78120
namespace f4m_142a78120 {
extern float DAT_145a60458;
extern float DAT_142c494e8;
extern float DAT_145a60464;

void FUN_142a78120()
{
	DAT_145a60464 = DAT_142c494e8 * DAT_145a60458;
}
}   // namespace f4m_142a78120

// @f4 0x142a78140
namespace f4m_142a78140 {
extern float DAT_14375c990;
extern float DAT_145a60458;

void FUN_142a78140()
{
    DAT_145a60458 = DAT_14375c990;
}
}   // namespace f4m_142a78140

// @f4 0x142a78160
namespace f4m_142a78160 {
extern unsigned char DAT_145a60450[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a78160()
{
	FUN_1414a5bf0(DAT_145a60450, 0);
}
}   // namespace f4m_142a78160

// @f4 0x142a78170
namespace f4m_142a78170 {
extern float DAT_14375c9c4;
extern float DAT_145a6046c;

float FUN_142a78170()
{
    DAT_145a6046c = 1.0f / DAT_14375c9c4;
    return 1.0f / DAT_14375c9c4;
}
}   // namespace f4m_142a78170

// @f4 0x142a78190
namespace f4m_142a78190 {
extern float DAT_145a60464;
extern float DAT_145a60468;

void FUN_142a78190()
{
    DAT_145a60468 = DAT_145a60464;
}
}   // namespace f4m_142a78190

// @f4 0x142a781b0
namespace f4m_142a781b0 {
extern float DAT_145a60458;
extern float DAT_145a6045c;

void FUN_142a781b0()
{
    DAT_145a6045c = DAT_145a60458;
}
}   // namespace f4m_142a781b0

// @f4 0x142a781d0
namespace f4m_142a781d0 {
extern float DAT_145a60458;
extern float DAT_145a60460;

void FUN_142a781d0()
{
    DAT_145a60460 = DAT_145a60458;
}
}   // namespace f4m_142a781d0

// @f4 0x142a781f0
namespace f4m_142a781f0 {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INIPrefSettingCollection
{
public:
    virtual ~INIPrefSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern INIPrefSettingCollection* DAT_145b5be58;   // the INIPrefSettingCollection singleton
extern Setting DAT_14375c9c8;   // INIPrefSetting "uHUDActiveEffectWidget:Interface"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142bc7f60();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "uHUDActiveEffectWidget:Interface": registers it with the INIPrefSettingCollection.
// src: STRING "uHUDActiveEffectWidget:Interface" (the key of the setting at DAT_14375c9c8)
void InitINIPrefSetting_uHUDActiveEffectWidget_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_14375c9c8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bc7f60);
}
}   // namespace f4m_142a781f0

// @f4 0x142a78250
namespace f4m_142a78250 {
extern float DAT_145a6046c;
extern float DAT_145a60480;
extern float DAT_145a60484;
extern float DAT_145a60488;

void FUN_142a78250()
{
	DAT_145a60480 = DAT_145a6046c;
	DAT_145a60484 = DAT_145a6046c;
	DAT_145a60488 = DAT_145a6046c;
}
}   // namespace f4m_142a78250

// @f4 0x142a78280
namespace f4m_142a78280 {
extern float DAT_14375c9c4;
extern float DAT_145a60470;
extern float DAT_145a60474;
extern float DAT_145a60478;

void FUN_142a78280()
{
	DAT_145a60470 = DAT_14375c9c4;
	DAT_145a60474 = DAT_14375c9c4;
	DAT_145a60478 = DAT_14375c9c4;
}
}   // namespace f4m_142a78280

// @f4 0x142a782b0
namespace f4m_142a782b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc7fa0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a782b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc7fa0);
}
}   // namespace f4m_142a782b0

// @f4 0x142a782e0
namespace f4m_142a782e0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a782e0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a782e0

// @f4 0x142a782f0
namespace f4m_142a782f0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a782f0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a782f0

// @f4 0x142a78340
namespace f4m_142a78340 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8000;

void FUN_142a78340()
{
    FUN_142936bcc(&DAT_142bc8000);
}
}   // namespace f4m_142a78340

// @f4 0x142a78350
namespace f4m_142a78350 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8010;

void FUN_142a78350()
{
    FUN_142936bcc(&DAT_142bc8010);
}
}   // namespace f4m_142a78350

// @f4 0x142a78360
namespace f4m_142a78360 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8020;

void FUN_142a78360()
{
    FUN_142936bcc(&DAT_142bc8020);
}
}   // namespace f4m_142a78360

// @f4 0x142a78370
namespace f4m_142a78370 {
extern float DAT_145a60518;
extern float DAT_142c494e8;
extern float DAT_145a60524;

void FUN_142a78370()
{
	DAT_145a60524 = DAT_142c494e8 * DAT_145a60518;
}
}   // namespace f4m_142a78370

// @f4 0x142a78390
namespace f4m_142a78390 {
extern float DAT_14375ce98;
extern float DAT_145a60518;

void FUN_142a78390()
{
    DAT_145a60518 = DAT_14375ce98;
}
}   // namespace f4m_142a78390

// @f4 0x142a783b0
namespace f4m_142a783b0 {
extern unsigned char DAT_145a60510[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a783b0()
{
	FUN_1414a5bf0(DAT_145a60510, 0);
}
}   // namespace f4m_142a783b0

// @f4 0x142a783c0
namespace f4m_142a783c0 {
extern float DAT_14375cecc;
extern float DAT_145a6052c;

float FUN_142a783c0()
{
    DAT_145a6052c = 1.0f / DAT_14375cecc;
    return 1.0f / DAT_14375cecc;
}
}   // namespace f4m_142a783c0

// @f4 0x142a783e0
namespace f4m_142a783e0 {
extern float DAT_145a60524;
extern float DAT_145a60528;

void FUN_142a783e0()
{
    DAT_145a60528 = DAT_145a60524;
}
}   // namespace f4m_142a783e0

// @f4 0x142a78400
namespace f4m_142a78400 {
extern float DAT_145a60518;
extern float DAT_145a6051c;

void FUN_142a78400()
{
    DAT_145a6051c = DAT_145a60518;
}
}   // namespace f4m_142a78400

// @f4 0x142a78420
namespace f4m_142a78420 {
extern float DAT_145a60518;
extern float DAT_145a60520;

void FUN_142a78420()
{
    DAT_145a60520 = DAT_145a60518;
}
}   // namespace f4m_142a78420

// @f4 0x142a78440
namespace f4m_142a78440 {
extern float DAT_145a6052c;
extern float DAT_145a60540;
extern float DAT_145a60544;
extern float DAT_145a60548;

void FUN_142a78440()
{
	DAT_145a60540 = DAT_145a6052c;
	DAT_145a60544 = DAT_145a6052c;
	DAT_145a60548 = DAT_145a6052c;
}
}   // namespace f4m_142a78440

// @f4 0x142a78470
namespace f4m_142a78470 {
extern float DAT_14375cecc;
extern float DAT_145a60530;
extern float DAT_145a60534;
extern float DAT_145a60538;

void FUN_142a78470()
{
	DAT_145a60530 = DAT_14375cecc;
	DAT_145a60534 = DAT_14375cecc;
	DAT_145a60538 = DAT_14375cecc;
}
}   // namespace f4m_142a78470

// @f4 0x142a784a0
namespace f4m_142a784a0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc8030();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a784a0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc8030);
}
}   // namespace f4m_142a784a0

// @f4 0x142a784d0
namespace f4m_142a784d0 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a784d0()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a784d0

// @f4 0x142a784e0
namespace f4m_142a784e0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a784e0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a784e0

// @f4 0x142a78530
namespace f4m_142a78530 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8090;

void FUN_142a78530()
{
    FUN_142936bcc(&DAT_142bc8090);
}
}   // namespace f4m_142a78530

// @f4 0x142a78540
namespace f4m_142a78540 {
void FUN_142936bcc(void* object);
extern char DAT_142bc80a0;

void FUN_142a78540()
{
    FUN_142936bcc(&DAT_142bc80a0);
}
}   // namespace f4m_142a78540

// @f4 0x142a78550
namespace f4m_142a78550 {
extern unsigned char DAT_145a60550[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a78550()
{
	FUN_1414a5bf0(DAT_145a60550, 0);
}
}   // namespace f4m_142a78550

// @f4 0x142a78690
namespace f4m_142a78690 {
extern float DAT_145a60998;
extern float DAT_142c494e8;
extern float DAT_145a609a4;

void FUN_142a78690()
{
	DAT_145a609a4 = DAT_142c494e8 * DAT_145a60998;
}
}   // namespace f4m_142a78690

// @f4 0x142a786b0
namespace f4m_142a786b0 {
extern float DAT_14375f318;
extern float DAT_145a60998;

void FUN_142a786b0()
{
    DAT_145a60998 = DAT_14375f318;
}
}   // namespace f4m_142a786b0

// @f4 0x142a786d0
namespace f4m_142a786d0 {
extern unsigned char DAT_145a60990[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a786d0()
{
	FUN_1414a5bf0(DAT_145a60990, 0);
}
}   // namespace f4m_142a786d0

// @f4 0x142a786e0
namespace f4m_142a786e0 {
extern float DAT_14375f34c;
extern float DAT_145a609ac;

float FUN_142a786e0()
{
    DAT_145a609ac = 1.0f / DAT_14375f34c;
    return 1.0f / DAT_14375f34c;
}
}   // namespace f4m_142a786e0

// @f4 0x142a78700
namespace f4m_142a78700 {
extern float DAT_145a609a4;
extern float DAT_145a609a8;

void FUN_142a78700()
{
    DAT_145a609a8 = DAT_145a609a4;
}
}   // namespace f4m_142a78700

// @f4 0x142a78720
namespace f4m_142a78720 {
extern float DAT_145a609a4;
extern float DAT_145a609b0;

void FUN_142a78720()
{
    DAT_145a609b0 = DAT_145a609a4;
}
}   // namespace f4m_142a78720

// @f4 0x142a78740
namespace f4m_142a78740 {
extern float DAT_145a60998;
extern float DAT_145a6099c;

void FUN_142a78740()
{
    DAT_145a6099c = DAT_145a60998;
}
}   // namespace f4m_142a78740

// @f4 0x142a78760
namespace f4m_142a78760 {
extern float DAT_145a60998;
extern float DAT_145a609a0;

void FUN_142a78760()
{
    DAT_145a609a0 = DAT_145a60998;
}
}   // namespace f4m_142a78760

// @f4 0x142a78780
namespace f4m_142a78780 {
extern float DAT_145a609ac;
extern float DAT_145a609d0;
extern float DAT_145a609d4;
extern float DAT_145a609d8;

void FUN_142a78780()
{
	DAT_145a609d0 = DAT_145a609ac;
	DAT_145a609d4 = DAT_145a609ac;
	DAT_145a609d8 = DAT_145a609ac;
}
}   // namespace f4m_142a78780

// @f4 0x142a787b0
namespace f4m_142a787b0 {
extern float DAT_14375f34c;
extern float DAT_145a609c0;
extern float DAT_145a609c4;
extern float DAT_145a609c8;

void FUN_142a787b0()
{
	DAT_145a609c0 = DAT_14375f34c;
	DAT_145a609c4 = DAT_14375f34c;
	DAT_145a609c8 = DAT_14375f34c;
}
}   // namespace f4m_142a787b0

// @f4 0x142a787e0
namespace f4m_142a787e0 {
extern float DAT_145a609e8;
extern float DAT_142c66c1c;
extern float DAT_145a60a00;

void FUN_142a787e0()
{
	DAT_145a60a00 = DAT_142c66c1c * DAT_145a609e8;
}
}   // namespace f4m_142a787e0

// @f4 0x142a78800
namespace f4m_142a78800 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc8190();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a78800() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc8190);
}
}   // namespace f4m_142a78800

// @f4 0x142a78830
namespace f4m_142a78830 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a78830()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a78830

// @f4 0x142a78840
namespace f4m_142a78840 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78840()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a78840

// @f4 0x142a78890
namespace f4m_142a78890 {
void FUN_142936bcc(void* object);
extern char DAT_142bc81f0;

void FUN_142a78890()
{
    FUN_142936bcc(&DAT_142bc81f0);
}
}   // namespace f4m_142a78890

// @f4 0x142a788a0
namespace f4m_142a788a0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8200;

void FUN_142a788a0()
{
    FUN_142936bcc(&DAT_142bc8200);
}
}   // namespace f4m_142a788a0

// @f4 0x142a788b0
namespace f4m_142a788b0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8210;

void FUN_142a788b0()
{
    FUN_142936bcc(&DAT_142bc8210);
}
}   // namespace f4m_142a788b0

// @f4 0x142a788c0
namespace f4m_142a788c0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8220;

void FUN_142a788c0()
{
    FUN_142936bcc(&DAT_142bc8220);
}
}   // namespace f4m_142a788c0

// @f4 0x142a788d0
namespace f4m_142a788d0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8230;

void FUN_142a788d0()
{
    FUN_142936bcc(&DAT_142bc8230);
}
}   // namespace f4m_142a788d0

// @f4 0x142a788e0
namespace f4m_142a788e0 {
extern float DAT_145a609e8;
extern float DAT_142c494e8;
extern float DAT_145a609f4;

void FUN_142a788e0()
{
	DAT_145a609f4 = DAT_142c494e8 * DAT_145a609e8;
}
}   // namespace f4m_142a788e0

// @f4 0x142a78900
namespace f4m_142a78900 {
extern float DAT_145a609e8;
extern float DAT_142c54434;
extern float DAT_145a60a08;

void FUN_142a78900()
{
	DAT_145a60a08 = DAT_142c54434 * DAT_145a609e8;
}
}   // namespace f4m_142a78900

// @f4 0x142a78920
namespace f4m_142a78920 {
extern float DAT_14375f368;
extern float DAT_145a609e8;

void FUN_142a78920()
{
    DAT_145a609e8 = DAT_14375f368;
}
}   // namespace f4m_142a78920

// @f4 0x142a78940
namespace f4m_142a78940 {
extern float DAT_145a609e8;
extern float DAT_142c97380;
extern float DAT_145a60a0c;

void FUN_142a78940()
{
	DAT_145a60a0c = DAT_142c97380 * DAT_145a609e8;
}
}   // namespace f4m_142a78940

// @f4 0x142a78960
namespace f4m_142a78960 {
extern float DAT_145a609e8;
extern float DAT_142c4cd98;
extern float DAT_145a60a04;

void FUN_142a78960()
{
	DAT_145a60a04 = DAT_142c4cd98 * DAT_145a609e8;
}
}   // namespace f4m_142a78960

// @f4 0x142a78980
namespace f4m_142a78980 {
extern unsigned char DAT_145a609e0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a78980()
{
	FUN_1414a5bf0(DAT_145a609e0, 0);
}
}   // namespace f4m_142a78980

// @f4 0x142a78990
namespace f4m_142a78990 {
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
extern Setting DAT_14375f3a0;   // INISetting "bCompMarkerLog:Interface"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bc8240();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCompMarkerLog:Interface": registers it with the INISettingCollection.
// src: STRING "bCompMarkerLog:Interface" (the key of the setting at DAT_14375f3a0)
void InitINISetting_bCompMarkerLog_Interface()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_14375f3a0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bc8240);
}
}   // namespace f4m_142a78990

// @f4 0x142a78a50
namespace f4m_142a78a50 {
extern float DAT_14375f39c;
extern float DAT_145a609fc;

float FUN_142a78a50()
{
    DAT_145a609fc = 1.0f / DAT_14375f39c;
    return 1.0f / DAT_14375f39c;
}
}   // namespace f4m_142a78a50

// @f4 0x142a78a70
namespace f4m_142a78a70 {
extern float DAT_145a609f4;
extern float DAT_145a609f8;

void FUN_142a78a70()
{
    DAT_145a609f8 = DAT_145a609f4;
}
}   // namespace f4m_142a78a70

// @f4 0x142a78a90
namespace f4m_142a78a90 {
extern float DAT_145a609e8;
extern float DAT_145a609ec;

void FUN_142a78a90()
{
    DAT_145a609ec = DAT_145a609e8;
}
}   // namespace f4m_142a78a90

// @f4 0x142a78ab0
namespace f4m_142a78ab0 {
extern float DAT_145a609e8;
extern float DAT_145a609f0;

void FUN_142a78ab0()
{
    DAT_145a609f0 = DAT_145a609e8;
}
}   // namespace f4m_142a78ab0

// @f4 0x142a78ad0
namespace f4m_142a78ad0 {
extern float DAT_145a609fc;
extern float DAT_145a60a20;
extern float DAT_145a60a24;
extern float DAT_145a60a28;

void FUN_142a78ad0()
{
	DAT_145a60a20 = DAT_145a609fc;
	DAT_145a60a24 = DAT_145a609fc;
	DAT_145a60a28 = DAT_145a609fc;
}
}   // namespace f4m_142a78ad0

// @f4 0x142a78b00
namespace f4m_142a78b00 {
extern float DAT_14375f39c;
extern float DAT_145a60a10;
extern float DAT_145a60a14;
extern float DAT_145a60a18;

void FUN_142a78b00()
{
	DAT_145a60a10 = DAT_14375f39c;
	DAT_145a60a14 = DAT_14375f39c;
	DAT_145a60a18 = DAT_14375f39c;
}
}   // namespace f4m_142a78b00

// @f4 0x142a78b30
namespace f4m_142a78b30 {
extern unsigned char DAT_1438cd038[];
void FUN_142bc82c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a78b30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bc82c0);
}
}   // namespace f4m_142a78b30

// @f4 0x142a78b60
namespace f4m_142a78b60 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a78b60()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a78b60

// @f4 0x142a78b70
namespace f4m_142a78b70 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78b70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a78b70

// @f4 0x142a78bc0
namespace f4m_142a78bc0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8320;

void FUN_142a78bc0()
{
    FUN_142936bcc(&DAT_142bc8320);
}
}   // namespace f4m_142a78bc0

// @f4 0x142a78bd0
namespace f4m_142a78bd0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8330;

void FUN_142a78bd0()
{
    FUN_142936bcc(&DAT_142bc8330);
}
}   // namespace f4m_142a78bd0

// @f4 0x142a78be0
namespace f4m_142a78be0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8340;

void FUN_142a78be0()
{
    FUN_142936bcc(&DAT_142bc8340);
}
}   // namespace f4m_142a78be0

// @f4 0x142a78bf0
namespace f4m_142a78bf0 {
extern float DAT_145a60b38;
extern float DAT_142c494e8;
extern float DAT_145a60b44;

void FUN_142a78bf0()
{
	DAT_145a60b44 = DAT_142c494e8 * DAT_145a60b38;
}
}   // namespace f4m_142a78bf0

// @f4 0x142a78c10
namespace f4m_142a78c10 {
extern float DAT_145a60b38;
extern float DAT_142c54434;
extern float DAT_145a60b50;

void FUN_142a78c10()
{
	DAT_145a60b50 = DAT_142c54434 * DAT_145a60b38;
}
}   // namespace f4m_142a78c10

// @f4 0x142a78c30
namespace f4m_142a78c30 {
extern float DAT_14375fc68;
extern float DAT_145a60b38;

void FUN_142a78c30()
{
    DAT_145a60b38 = DAT_14375fc68;
}
}   // namespace f4m_142a78c30

// @f4 0x142a78c50
namespace f4m_142a78c50 {
extern unsigned char DAT_145a60b30[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a78c50()
{
	FUN_1414a5bf0(DAT_145a60b30, 0);
}
}   // namespace f4m_142a78c50

// @f4 0x142a78c60
namespace f4m_142a78c60 {
extern float DAT_14375fc9c;
extern float DAT_145a60b4c;

float FUN_142a78c60()
{
    DAT_145a60b4c = 1.0f / DAT_14375fc9c;
    return 1.0f / DAT_14375fc9c;
}
}   // namespace f4m_142a78c60

// @f4 0x142a78d60
namespace f4m_142a78d60 {
extern float DAT_145a60b44;
extern float DAT_145a60b48;

void FUN_142a78d60()
{
    DAT_145a60b48 = DAT_145a60b44;
}
}   // namespace f4m_142a78d60

// @f4 0x142a78d80
namespace f4m_142a78d80 {
extern float DAT_145a60b38;
extern float DAT_145a60b3c;

void FUN_142a78d80()
{
    DAT_145a60b3c = DAT_145a60b38;
}
}   // namespace f4m_142a78d80

// @f4 0x142a78da0
namespace f4m_142a78da0 {
extern float DAT_145a60b38;
extern float DAT_145a60b40;

void FUN_142a78da0()
{
    DAT_145a60b40 = DAT_145a60b38;
}
}   // namespace f4m_142a78da0

// @f4 0x142a78dc0
namespace f4m_142a78dc0 {
extern float DAT_145a60b4c;
extern float DAT_145a60b70;
extern float DAT_145a60b74;
extern float DAT_145a60b78;

void FUN_142a78dc0()
{
	DAT_145a60b70 = DAT_145a60b4c;
	DAT_145a60b74 = DAT_145a60b4c;
	DAT_145a60b78 = DAT_145a60b4c;
}
}   // namespace f4m_142a78dc0

// @f4 0x142a78df0
namespace f4m_142a78df0 {
extern float DAT_14375fc9c;
extern float DAT_145a60b60;
extern float DAT_145a60b64;
extern float DAT_145a60b68;
// src: reasoned name; initializes three floating-point components from one default.
void InitializeUniformFloatComponents()
{
    float value = DAT_14375fc9c;
    DAT_145a60b60 = value;
    DAT_145a60b64 = value;
    DAT_145a60b68 = value;
}
}   // namespace f4m_142a78df0

// @f4 0x142a78e20
namespace f4m_142a78e20 {
struct ReferenceObject;

struct ReferenceSlot {
    ReferenceObject* object;
    uint32_t handle;
    uint32_t nextFree;
};

extern ReferenceSlot DAT_1438cd038[0x200000];
void FUN_142bc83d0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a78e20()
{
    int32_t remaining = 0x1fffff;
    ReferenceSlot* slot = DAT_1438cd038;
    do {
        --remaining;
        slot->object = 0;
        ++slot;
    } while (remaining >= 0);
    return FUN_142936bcc(FUN_142bc83d0);
}
}   // namespace f4m_142a78e20

// @f4 0x142a78e50
namespace f4m_142a78e50 {
void FUN_141b10910(void* object);
extern char DAT_1438cd028;

void FUN_142a78e50()
{
    FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a78e50

// @f4 0x142a78e60
namespace f4m_142a78e60 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a78e60()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a78e60

// @f4 0x142a78eb0
namespace f4m_142a78eb0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8430;

void FUN_142a78eb0()
{
    FUN_142936bcc(&DAT_142bc8430);
}
}   // namespace f4m_142a78eb0

// @f4 0x142a78ec0
namespace f4m_142a78ec0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8440;

void FUN_142a78ec0()
{
    FUN_142936bcc(&DAT_142bc8440);
}
}   // namespace f4m_142a78ec0

// @f4 0x142a78ed0
namespace f4m_142a78ed0 {
void FUN_142936bcc(void* object);
extern char DAT_142bc8450;

void FUN_142a78ed0()
{
    FUN_142936bcc(&DAT_142bc8450);
}
}   // namespace f4m_142a78ed0

// @f4 0x142a78ee0
namespace f4m_142a78ee0 {
extern float DAT_145a60b88;
extern float DAT_142c494e8;
extern float DAT_145a60b94;

void FUN_142a78ee0()
{
	DAT_145a60b94 = DAT_142c494e8 * DAT_145a60b88;
}
}   // namespace f4m_142a78ee0

// @f4 0x142a78f00
namespace f4m_142a78f00 {
extern float DAT_14375fd70;
extern float DAT_145a60b88;

void FUN_142a78f00()
{
    DAT_145a60b88 = DAT_14375fd70;
}
}   // namespace f4m_142a78f00

// @f4 0x142a78f20
namespace f4m_142a78f20 {
extern unsigned char DAT_145a60b80[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a78f20()
{
	FUN_1414a5bf0(DAT_145a60b80, 0);
}
}   // namespace f4m_142a78f20

// @f4 0x142a78f30
namespace f4m_142a78f30 {
extern float DAT_14375fda4;
extern float DAT_145a60b9c;

float FUN_142a78f30()
{
    DAT_145a60b9c = 1.0f / DAT_14375fda4;
    return 1.0f / DAT_14375fda4;
}
}   // namespace f4m_142a78f30

// @f4 0x142a78fc0
namespace f4m_142a78fc0 {
extern float DAT_145a60b94;
extern float DAT_145a60b98;

void FUN_142a78fc0()
{
    DAT_145a60b98 = DAT_145a60b94;
}
}   // namespace f4m_142a78fc0

// @f4 0x142a78fe0
namespace f4m_142a78fe0 {
extern float DAT_145a60b88;
extern float DAT_145a60b8c;

void FUN_142a78fe0()
{
    DAT_145a60b8c = DAT_145a60b88;
}
}   // namespace f4m_142a78fe0
