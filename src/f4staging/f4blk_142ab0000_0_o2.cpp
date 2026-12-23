// src/f4staging/f4blk_142ab0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142ab0000
namespace f4m_142ab0000 {
extern float DAT_14379a1bc;
extern float DAT_145ad3bbc;

// Derives one global setting from another at startup.
void FUN_142ab0000()
{
    DAT_145ad3bbc = 1.0f / DAT_14379a1bc;
}
}   // namespace f4m_142ab0000

// @f4 0x142ab0020
namespace f4m_142ab0020 {
extern float DAT_145ad3bb4;
extern float DAT_145ad3bb8;

void FUN_142ab0020()
{
    DAT_145ad3bb8 = DAT_145ad3bb4;
}
}   // namespace f4m_142ab0020

// @f4 0x142ab0040
namespace f4m_142ab0040 {
extern float DAT_145ad3ba8;
extern float DAT_145ad3bac;

void FUN_142ab0040()
{
    DAT_145ad3bac = DAT_145ad3ba8;
}
}   // namespace f4m_142ab0040

// @f4 0x142ab0060
namespace f4m_142ab0060 {
extern float DAT_145ad3ba8;
extern float DAT_145ad3bb0;

void FUN_142ab0060()
{
    DAT_145ad3bb0 = DAT_145ad3ba8;
}
}   // namespace f4m_142ab0060

// @f4 0x142ab0080
namespace f4m_142ab0080 {
extern float DAT_145ad3bbc;
extern float DAT_145ad3be0;
extern float DAT_145ad3be4;
extern float DAT_145ad3be8;

// Fills three global settings from one at startup.
void FUN_142ab0080()
{
    DAT_145ad3be0 = DAT_145ad3bbc;
    DAT_145ad3be4 = DAT_145ad3bbc;
    DAT_145ad3be8 = DAT_145ad3bbc;
}
}   // namespace f4m_142ab0080

// @f4 0x142ab00b0
namespace f4m_142ab00b0 {
extern float DAT_14379a1bc;
extern float DAT_145ad3bd0;
extern float DAT_145ad3bd4;
extern float DAT_145ad3bd8;

// Fills three global settings from one at startup.
void FUN_142ab00b0()
{
    DAT_145ad3bd0 = DAT_14379a1bc;
    DAT_145ad3bd4 = DAT_14379a1bc;
    DAT_145ad3bd8 = DAT_14379a1bc;
}
}   // namespace f4m_142ab00b0

// @f4 0x142ab00e0
namespace f4m_142ab00e0 {
extern float DAT_145ad3bfc;
extern float DAT_145ad3c08;

// Derives one global setting from another at startup.
void FUN_142ab00e0()
{
    DAT_145ad3c08 = DAT_145ad3bfc * 15.0f;
}
}   // namespace f4m_142ab00e0

// @f4 0x142ab0100
namespace f4m_142ab0100 {
extern float DAT_14379a480;
extern float DAT_145ad3bfc;

void FUN_142ab0100()
{
    DAT_145ad3bfc = DAT_14379a480;
}
}   // namespace f4m_142ab0100

// @f4 0x142ab0120
namespace f4m_142ab0120 {
extern float DAT_145ad3c08;
extern float DAT_145ad3c0c;

void FUN_142ab0120()
{
    DAT_145ad3c0c = DAT_145ad3c08;
}
}   // namespace f4m_142ab0120

// @f4 0x142ab0140
namespace f4m_142ab0140 {
extern float DAT_145ad3bfc;
extern float DAT_145ad3c00;

void FUN_142ab0140()
{
    DAT_145ad3c00 = DAT_145ad3bfc;
}
}   // namespace f4m_142ab0140

// @f4 0x142ab0160
namespace f4m_142ab0160 {
extern float DAT_145ad3bfc;
extern float DAT_145ad3c04;

void FUN_142ab0160()
{
    DAT_145ad3c04 = DAT_145ad3bfc;
}
}   // namespace f4m_142ab0160

// @f4 0x142ab0180
namespace f4m_142ab0180 {
extern unsigned char DAT_1438cd038[];
void FUN_142be57f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142ab0180() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142be57f0);
}
}   // namespace f4m_142ab0180

// @f4 0x142ab01b0
namespace f4m_142ab01b0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_142ab01b0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_142ab01b0

// @f4 0x142ab01c0
namespace f4m_142ab01c0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142ab01c0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142ab01c0

// @f4 0x142ab0210
namespace f4m_142ab0210 {
void FUN_142936bcc(void (*)());
void FUN_142be5850();

void FUN_142ab0210()
{
    FUN_142936bcc(FUN_142be5850);
}
}   // namespace f4m_142ab0210

// @f4 0x142ab0220
namespace f4m_142ab0220 {
void FUN_142936bcc(void (*)());
void FUN_142be5860();

void FUN_142ab0220()
{
    FUN_142936bcc(FUN_142be5860);
}
}   // namespace f4m_142ab0220

// @f4 0x142ab0230
namespace f4m_142ab0230 {
void FUN_142936bcc(void (*)());
void FUN_142be5870();

void FUN_142ab0230()
{
    FUN_142936bcc(FUN_142be5870);
}
}   // namespace f4m_142ab0230

// @f4 0x142ab0240
namespace f4m_142ab0240 {
void FUN_142936bcc(void (*)());
void FUN_142be5880();

void FUN_142ab0240()
{
    FUN_142936bcc(FUN_142be5880);
}
}   // namespace f4m_142ab0240

// @f4 0x142ab0250
namespace f4m_142ab0250 {
void FUN_142936bcc(void (*)());
void FUN_142be5890();

void FUN_142ab0250()
{
    FUN_142936bcc(FUN_142be5890);
}
}   // namespace f4m_142ab0250

// @f4 0x142ab0260
namespace f4m_142ab0260 {
void FUN_142936bcc(void (*)());
void FUN_142be58a0();

void FUN_142ab0260()
{
    FUN_142936bcc(FUN_142be58a0);
}
}   // namespace f4m_142ab0260

// @f4 0x142ab0270
namespace f4m_142ab0270 {
void FUN_142936bcc(void (*)());
void FUN_142be58b0();

void FUN_142ab0270()
{
    FUN_142936bcc(FUN_142be58b0);
}
}   // namespace f4m_142ab0270

// @f4 0x142ab0280
namespace f4m_142ab0280 {
extern float DAT_145ad4250;
extern float DAT_145ad425c;

// Derives one global setting from another at startup.
void FUN_142ab0280()
{
    DAT_145ad425c = DAT_145ad4250 * 15.0f;
}
}   // namespace f4m_142ab0280

// @f4 0x142ab02a0
namespace f4m_142ab02a0 {
extern float DAT_145ad4250;
extern float DAT_145ad4274;

// Derives one global setting from another at startup.
void FUN_142ab02a0()
{
    DAT_145ad4274 = DAT_145ad4250 * 180.0f;
}
}   // namespace f4m_142ab02a0

// @f4 0x142ab02c0
namespace f4m_142ab02c0 {
extern float DAT_14379a548;
extern float DAT_145ad4250;

void FUN_142ab02c0()
{
    DAT_145ad4250 = DAT_14379a548;
}
}   // namespace f4m_142ab02c0

// @f4 0x142ab02e0
namespace f4m_142ab02e0 {
extern float DAT_145ad4250;
extern float DAT_145ad4288;

// Derives one global setting from another at startup.
void FUN_142ab02e0()
{
    DAT_145ad4288 = DAT_145ad4250 * 90.0f;
}
}   // namespace f4m_142ab02e0

// @f4 0x142ab0300
namespace f4m_142ab0300 {
extern unsigned char DAT_145ad4268[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142ab0300()
{
	FUN_1414a5bf0(DAT_145ad4268, 0);
}
}   // namespace f4m_142ab0300

// @f4 0x142ab0380
namespace f4m_142ab0380 {
extern unsigned char DAT_145ad4278[];
void FUN_141b10910(void*);

void FUN_142ab0380()
{
    FUN_141b10910(DAT_145ad4278);
}
}   // namespace f4m_142ab0380

// @f4 0x142ab0390
namespace f4m_142ab0390 {
extern unsigned char DAT_145ad4280[];
void FUN_141b10910(void*);

void FUN_142ab0390()
{
    FUN_141b10910(DAT_145ad4280);
}
}   // namespace f4m_142ab0390

// @f4 0x142ab0410
namespace f4m_142ab0410 {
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
extern Setting DAT_14379a688;   // INIPrefSetting "bAlwaysRunByDefault:Controls"
void FUN_14010a0a0();   // creates the INIPrefSettingCollection singleton on first use
void FUN_142be59e0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bAlwaysRunByDefault:Controls": registers it with the INIPrefSettingCollection.
// src: STRING "bAlwaysRunByDefault:Controls" (the key of the setting at DAT_14379a688)
void InitINIPrefSetting_bAlwaysRunByDefault_Controls()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0();
    DAT_145b5be58->Add(&DAT_14379a688);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142be59e0);
}
}   // namespace f4m_142ab0410

// @f4 0x142ab0670
namespace f4m_142ab0670 {
extern float DAT_14379a57c;
extern float DAT_145ad4264;

// Derives one global setting from another at startup.
void FUN_142ab0670()
{
    DAT_145ad4264 = 1.0f / DAT_14379a57c;
}
}   // namespace f4m_142ab0670

// @f4 0x142ab07e0
namespace f4m_142ab07e0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1(void*);
};

extern Object* DAT_145b5be58;
extern __declspec(thread) int DAT_146a8c9c0;
extern float DAT_14379a6a8;
extern float DAT_14379a6c0;
extern unsigned char DAT_14379a6b8[];
void FUN_14010a0a0(float);
void FUN_142936bcc(void (*)());
void FUN_142be5d10();

void FUN_142ab07e0()
{
    DAT_14379a6c0 = DAT_14379a6a8;
    int value = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_14010a0a0(DAT_14379a6a8);
    DAT_145b5be58->vf1(DAT_14379a6b8);
    DAT_146a8c9c0 = value;
    FUN_142936bcc(FUN_142be5d10);
}
}   // namespace f4m_142ab07e0

// @f4 0x142ab0e80
namespace f4m_142ab0e80 {
extern float DAT_145ad425c;
extern float DAT_145ad4260;

void FUN_142ab0e80()
{
    DAT_145ad4260 = DAT_145ad425c;
}
}   // namespace f4m_142ab0e80

// @f4 0x142ab0ea0
namespace f4m_142ab0ea0 {
extern float DAT_145ad425c;
extern float DAT_145ad4270;

void FUN_142ab0ea0()
{
    DAT_145ad4270 = DAT_145ad425c;
}
}   // namespace f4m_142ab0ea0
