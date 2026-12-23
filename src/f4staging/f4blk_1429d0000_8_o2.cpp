// src/f4staging/f4blk_1429d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1429d8000
namespace f4m_1429d8000 {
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
extern Setting DAT_143716218;   // INISetting "sFileTypeFUZ:Voice"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6f7b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeFUZ:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeFUZ:Voice" (the key of the setting at DAT_143716218)
void InitINISetting_sFileTypeFUZ_Voice()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143716218);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6f7b0);
}
}   // namespace f4m_1429d8000

// @f4 0x1429d8060
namespace f4m_1429d8060 {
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
extern Setting DAT_1437161b8;   // INISetting "sFileTypeGame:Voice"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6f7f0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeGame:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeGame:Voice" (the key of the setting at DAT_1437161b8)
void InitINISetting_sFileTypeGame_Voice()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437161b8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6f7f0);
}
}   // namespace f4m_1429d8060

// @f4 0x1429d80c0
namespace f4m_1429d80c0 {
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
extern Setting DAT_143716200;   // INISetting "sFileTypeLTF:Voice"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6f830();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeLTF:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeLTF:Voice" (the key of the setting at DAT_143716200)
void InitINISetting_sFileTypeLTF_Voice()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143716200);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6f830);
}
}   // namespace f4m_1429d80c0

// @f4 0x1429d8120
namespace f4m_1429d8120 {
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
extern Setting DAT_1437161e8;   // INISetting "sFileTypeLip:Voice"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6f870();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeLip:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeLip:Voice" (the key of the setting at DAT_1437161e8)
void InitINISetting_sFileTypeLip_Voice()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437161e8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6f870);
}
}   // namespace f4m_1429d8120

// @f4 0x1429d8180
namespace f4m_1429d8180 {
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
extern Setting DAT_1437161d0;   // INISetting "sFileTypeSource:Voice"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6f8b0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sFileTypeSource:Voice": registers it with the INISettingCollection.
// src: STRING "sFileTypeSource:Voice" (the key of the setting at DAT_1437161d0)
void InitINISetting_sFileTypeSource_Voice()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1437161d0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6f8b0);
}
}   // namespace f4m_1429d8180

// @f4 0x1429d81e0
namespace f4m_1429d81e0 {
extern uint8_t DAT_142b6f8f0;
void* FUN_142936bcc(void*);

void* FUN_1429d81e0(void) {
    return FUN_142936bcc(&DAT_142b6f8f0);
}
}   // namespace f4m_1429d81e0

// @f4 0x1429d81f0
namespace f4m_1429d81f0 {
extern uint8_t DAT_142b6f900;
void* FUN_142936bcc(void*);

void* FUN_1429d81f0(void) {
    return FUN_142936bcc(&DAT_142b6f900);
}
}   // namespace f4m_1429d81f0

// @f4 0x1429d8200
namespace f4m_1429d8200 {
extern uint8_t DAT_142b6f910;
void* FUN_142936bcc(void*);

void* FUN_1429d8200(void) {
    return FUN_142936bcc(&DAT_142b6f910);
}
}   // namespace f4m_1429d8200

// @f4 0x1429d8210
namespace f4m_1429d8210 {
extern uint8_t DAT_142b6f920;
void* FUN_142936bcc(void*);

void* FUN_1429d8210(void) {
    return FUN_142936bcc(&DAT_142b6f920);
}
}   // namespace f4m_1429d8210

// @f4 0x1429d8220
namespace f4m_1429d8220 {
extern uint8_t DAT_142b6f930;
void* FUN_142936bcc(void*);

void* FUN_1429d8220(void) {
    return FUN_142936bcc(&DAT_142b6f930);
}
}   // namespace f4m_1429d8220

// @f4 0x1429d8230
namespace f4m_1429d8230 {
extern uint8_t DAT_142b6f940;
void* FUN_142936bcc(void*);

void* FUN_1429d8230(void) {
    return FUN_142936bcc(&DAT_142b6f940);
}
}   // namespace f4m_1429d8230

// @f4 0x1429d8240
namespace f4m_1429d8240 {
extern uint8_t DAT_142b6f950;
void* FUN_142936bcc(void*);

void* FUN_1429d8240(void) {
    return FUN_142936bcc(&DAT_142b6f950);
}
}   // namespace f4m_1429d8240

// @f4 0x1429d8250
namespace f4m_1429d8250 {
extern uint8_t DAT_1459db438;
void* FUN_141b10910(void*);

void* FUN_1429d8250(void) {
    return FUN_141b10910(&DAT_1459db438);
}
}   // namespace f4m_1429d8250

// @f4 0x1429d8260
namespace f4m_1429d8260 {
extern uint8_t DAT_1459db430;
void* FUN_141b10910(void*);

void* FUN_1429d8260(void) {
    return FUN_141b10910(&DAT_1459db430);
}
}   // namespace f4m_1429d8260

// @f4 0x1429d8270
namespace f4m_1429d8270 {
extern uint8_t DAT_1459db420;
void* FUN_141b10910(void*);

void* FUN_1429d8270(void) {
    return FUN_141b10910(&DAT_1459db420);
}
}   // namespace f4m_1429d8270

// @f4 0x1429d8280
namespace f4m_1429d8280 {
extern float DAT_1459db400;
extern float DAT_142c494e8;
extern float DAT_1459db40c;

void FUN_1429d8280()
{
	DAT_1459db40c = DAT_142c494e8 * DAT_1459db400;
}
}   // namespace f4m_1429d8280

// @f4 0x1429d82a0
namespace f4m_1429d82a0 {
extern float DAT_143716180;
extern float DAT_1459db400;

void FUN_1429d82a0()
{
    DAT_1459db400 = DAT_143716180;
}
}   // namespace f4m_1429d82a0

// @f4 0x1429d82c0
namespace f4m_1429d82c0 {
extern unsigned char DAT_1459db418[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d82c0()
{
	FUN_1414a5bf0(DAT_1459db418, 0);
}
}   // namespace f4m_1429d82c0

// @f4 0x1429d82d0
namespace f4m_1429d82d0 {
extern uint8_t DAT_1459db448;
void* FUN_141b10910(void*);

void* FUN_1429d82d0(void) {
    return FUN_141b10910(&DAT_1459db448);
}
}   // namespace f4m_1429d82d0

// @f4 0x1429d82e0
namespace f4m_1429d82e0 {
extern uint8_t DAT_1459db440;
void* FUN_141b10910(void*);

void* FUN_1429d82e0(void) {
    return FUN_141b10910(&DAT_1459db440);
}
}   // namespace f4m_1429d82e0

// @f4 0x1429d82f0
namespace f4m_1429d82f0 {
extern uint8_t DAT_1459db428;
void* FUN_141b10910(void*);

void* FUN_1429d82f0(void) {
    return FUN_141b10910(&DAT_1459db428);
}
}   // namespace f4m_1429d82f0

// @f4 0x1429d8300
namespace f4m_1429d8300 {
extern uint8_t DAT_1459db450;
void* FUN_141b10910(void*);

void* FUN_1429d8300(void) {
    return FUN_141b10910(&DAT_1459db450);
}
}   // namespace f4m_1429d8300

// @f4 0x1429d8310
namespace f4m_1429d8310 {
extern float DAT_1437161b4;
extern float DAT_1459db414;

float FUN_1429d8310()
{
    DAT_1459db414 = 1.0f / DAT_1437161b4;
    return 1.0f / DAT_1437161b4;
}
}   // namespace f4m_1429d8310

// @f4 0x1429d8330
namespace f4m_1429d8330 {
extern float DAT_1459db40c;
extern float DAT_1459db410;

void FUN_1429d8330()
{
    DAT_1459db410 = DAT_1459db40c;
}
}   // namespace f4m_1429d8330

// @f4 0x1429d8350
namespace f4m_1429d8350 {
extern float DAT_1459db400;
extern float DAT_1459db404;

void FUN_1429d8350()
{
    DAT_1459db404 = DAT_1459db400;
}
}   // namespace f4m_1429d8350

// @f4 0x1429d8370
namespace f4m_1429d8370 {
extern float DAT_1459db400;
extern float DAT_1459db408;

void FUN_1429d8370()
{
    DAT_1459db408 = DAT_1459db400;
}
}   // namespace f4m_1429d8370

// @f4 0x1429d8390
namespace f4m_1429d8390 {
extern float DAT_1459db414;
extern float DAT_1459db470;
extern float DAT_1459db474;
extern float DAT_1459db478;

void FUN_1429d8390()
{
	DAT_1459db470 = DAT_1459db414;
	DAT_1459db474 = DAT_1459db414;
	DAT_1459db478 = DAT_1459db414;
}
}   // namespace f4m_1429d8390

// @f4 0x1429d83c0
namespace f4m_1429d83c0 {
extern float DAT_1437161b4;
extern float DAT_1459db460;
extern float DAT_1459db464;
extern float DAT_1459db468;

void FUN_1429d83c0()
{
	DAT_1459db460 = DAT_1437161b4;
	DAT_1459db464 = DAT_1437161b4;
	DAT_1459db468 = DAT_1437161b4;
}
}   // namespace f4m_1429d83c0

// @f4 0x1429d83f0
namespace f4m_1429d83f0 {
extern uint8_t DAT_142b6f960;
void* FUN_142936bcc(void*);

void* FUN_1429d83f0(void) {
    return FUN_142936bcc(&DAT_142b6f960);
}
}   // namespace f4m_1429d83f0

// @f4 0x1429d8400
namespace f4m_1429d8400 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6f970();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d8400() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6f970);
}
}   // namespace f4m_1429d8400

// @f4 0x1429d8430
namespace f4m_1429d8430 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d8430(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d8430

// @f4 0x1429d8440
namespace f4m_1429d8440 {
extern uint8_t DAT_142b6f9d0;
void* FUN_142936bcc(void*);

void* FUN_1429d8440(void) {
    return FUN_142936bcc(&DAT_142b6f9d0);
}
}   // namespace f4m_1429d8440

// @f4 0x1429d8450
namespace f4m_1429d8450 {
extern uint8_t DAT_142b6f9e0;
void* FUN_142936bcc(void*);

void* FUN_1429d8450(void) {
    return FUN_142936bcc(&DAT_142b6f9e0);
}
}   // namespace f4m_1429d8450

// @f4 0x1429d8460
namespace f4m_1429d8460 {
extern uint8_t DAT_142b6f9f0;
void* FUN_142936bcc(void*);

void* FUN_1429d8460(void) {
    return FUN_142936bcc(&DAT_142b6f9f0);
}
}   // namespace f4m_1429d8460

// @f4 0x1429d8470
namespace f4m_1429d8470 {
extern uint8_t DAT_142b6fa00;
void* FUN_142936bcc(void*);

void* FUN_1429d8470(void) {
    return FUN_142936bcc(&DAT_142b6fa00);
}
}   // namespace f4m_1429d8470

// @f4 0x1429d8480
namespace f4m_1429d8480 {
extern uint8_t DAT_142b6fa10;
void* FUN_142936bcc(void*);

void* FUN_1429d8480(void) {
    return FUN_142936bcc(&DAT_142b6fa10);
}
}   // namespace f4m_1429d8480

// @f4 0x1429d8490
namespace f4m_1429d8490 {
extern float DAT_1459db48c;
extern float DAT_142c494e8;
extern float DAT_1459db498;

void FUN_1429d8490()
{
	DAT_1459db498 = DAT_142c494e8 * DAT_1459db48c;
}
}   // namespace f4m_1429d8490

// @f4 0x1429d84b0
namespace f4m_1429d84b0 {
extern float DAT_1437177b8;
extern float DAT_1459db48c;

void FUN_1429d84b0()
{
    DAT_1459db48c = DAT_1437177b8;
}
}   // namespace f4m_1429d84b0

// @f4 0x1429d84d0
namespace f4m_1429d84d0 {
extern unsigned char DAT_1459db4a0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d84d0()
{
	FUN_1414a5bf0(DAT_1459db4a0, 0);
}
}   // namespace f4m_1429d84d0

// @f4 0x1429d84e0
namespace f4m_1429d84e0 {
extern uint8_t DAT_142b6fa20;
void* FUN_142936bcc(void*);

void* FUN_1429d84e0(void) {
    return FUN_142936bcc(&DAT_142b6fa20);
}
}   // namespace f4m_1429d84e0

// @f4 0x1429d8550
namespace f4m_1429d8550 {
void FUN_142b6fa70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d8550()
{
    FUN_142936bcc(FUN_142b6fa70);
}
}   // namespace f4m_1429d8550

// @f4 0x1429d8560
namespace f4m_1429d8560 {
void FUN_142b6fad0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d8560()
{
    FUN_142936bcc(FUN_142b6fad0);
}
}   // namespace f4m_1429d8560

// @f4 0x1429d8570
namespace f4m_1429d8570 {
extern float DAT_14371781c;
extern float DAT_1459db4a8;

float FUN_1429d8570()
{
    DAT_1459db4a8 = 1.0f / DAT_14371781c;
    return 1.0f / DAT_14371781c;
}
}   // namespace f4m_1429d8570

// @f4 0x1429d8590
namespace f4m_1429d8590 {
extern float DAT_1459db498;
extern float DAT_1459db49c;

void FUN_1429d8590()
{
    DAT_1459db49c = DAT_1459db498;
}
}   // namespace f4m_1429d8590

// @f4 0x1429d85b0
namespace f4m_1429d85b0 {
extern float DAT_1459db48c;
extern float DAT_1459db490;

void FUN_1429d85b0()
{
    DAT_1459db490 = DAT_1459db48c;
}
}   // namespace f4m_1429d85b0

// @f4 0x1429d85d0
namespace f4m_1429d85d0 {
extern float DAT_1459db48c;
extern float DAT_1459db494;

void FUN_1429d85d0()
{
    DAT_1459db494 = DAT_1459db48c;
}
}   // namespace f4m_1429d85d0

// @f4 0x1429d85f0
namespace f4m_1429d85f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143717890[];
void FUN_1400240b0();
void FUN_142b6fb30();
int FUN_142936bcc(void (*callback)());

// src: string sDefaultPlayerAddressDisplayMiss; registers the game setting and its exit handler.
int RegisterSDefaultPlayerAddressDisplayMiss() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143717890);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6fb30);
}
}   // namespace f4m_1429d85f0

// @f4 0x1429d8650
namespace f4m_1429d8650 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143717860[];
void FUN_1400240b0();
void FUN_142b6fb70();
int FUN_142936bcc(void (*callback)());

// src: string sDefaultPlayerAddressDisplayMr; registers the game setting and its exit handler.
int RegisterSDefaultPlayerAddressDisplayMr() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143717860);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6fb70);
}
}   // namespace f4m_1429d8650

// @f4 0x1429d86b0
namespace f4m_1429d86b0 {
// FUN_1429d86b0: static initialiser. With the thread's context value set to 0x63 it builds the
// object, registers DAT_1437178a8 with the registry, then schedules the matching cleanup at exit.

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class Registry
{
public:
    virtual void Unk_00();
    virtual void Register(void* a_entry);
};

extern Registry* DAT_1458e1030;
extern unsigned char DAT_1437178a8[];

void FUN_1400240b0();
void FUN_142b6fbb0();
int FUN_142936bcc(void (*a_function)());

int FUN_1429d86b0()
{
    unsigned int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1437178a8);
    DAT_146a8c9c0 = saved;
    return FUN_142936bcc(FUN_142b6fbb0);
}
}   // namespace f4m_1429d86b0

// @f4 0x1429d8710
namespace f4m_1429d8710 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143717878[];
void FUN_1400240b0();
void FUN_142b6fbf0();
int FUN_142936bcc(void (*callback)());

// src: string sDefaultPlayerAddressFileMr; registers the game setting and its exit handler.
int RegisterSDefaultPlayerAddressFileMr() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143717878);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6fbf0);
}
}   // namespace f4m_1429d8710

// @f4 0x1429d87d0
namespace f4m_1429d87d0 {
extern unsigned char DAT_143717850[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6fc70();

void FUN_1429d87d0()
{
    FUN_140151bd0(0x4e, DAT_143717850);
    FUN_142936bcc(FUN_142b6fc70);
}
}   // namespace f4m_1429d87d0

// @f4 0x1429d8800
namespace f4m_1429d8800 {
extern float DAT_1459db4a8;
extern float DAT_1459db4e0;
extern float DAT_1459db4e4;
extern float DAT_1459db4e8;

void FUN_1429d8800()
{
	DAT_1459db4e0 = DAT_1459db4a8;
	DAT_1459db4e4 = DAT_1459db4a8;
	DAT_1459db4e8 = DAT_1459db4a8;
}
}   // namespace f4m_1429d8800

// @f4 0x1429d8830
namespace f4m_1429d8830 {
extern float DAT_14371781c;
extern float DAT_1459db4d0;
extern float DAT_1459db4d4;
extern float DAT_1459db4d8;

void FUN_1429d8830()
{
	DAT_1459db4d0 = DAT_14371781c;
	DAT_1459db4d4 = DAT_14371781c;
	DAT_1459db4d8 = DAT_14371781c;
}
}   // namespace f4m_1429d8830

// @f4 0x1429d8860
namespace f4m_1429d8860 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6fca0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d8860() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6fca0);
}
}   // namespace f4m_1429d8860

// @f4 0x1429d8890
namespace f4m_1429d8890 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d8890(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d8890

// @f4 0x1429d88a0
namespace f4m_1429d88a0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d88a0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d88a0

// @f4 0x1429d88f0
namespace f4m_1429d88f0 {
extern uint8_t DAT_142b6fd00;
void* FUN_142936bcc(void*);

void* FUN_1429d88f0(void) {
    return FUN_142936bcc(&DAT_142b6fd00);
}
}   // namespace f4m_1429d88f0

// @f4 0x1429d8900
namespace f4m_1429d8900 {
extern uint8_t DAT_142b6fd10;
void* FUN_142936bcc(void*);

void* FUN_1429d8900(void) {
    return FUN_142936bcc(&DAT_142b6fd10);
}
}   // namespace f4m_1429d8900

// @f4 0x1429d8910
namespace f4m_1429d8910 {
extern uint8_t DAT_142b6fd20;
void* FUN_142936bcc(void*);

void* FUN_1429d8910(void) {
    return FUN_142936bcc(&DAT_142b6fd20);
}
}   // namespace f4m_1429d8910

// @f4 0x1429d8920
namespace f4m_1429d8920 {
class BSFixedString;

extern BSFixedString DAT_1459db518;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6fd30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d8920()
{
    FUN_141b41d40(&DAT_1459db518, "TopicInfo");
    FUN_142936bcc(FUN_142b6fd30);
}
}   // namespace f4m_1429d8920

// @f4 0x1429d8950
namespace f4m_1429d8950 {
extern uint8_t DAT_142b6fd40;
void* FUN_142936bcc(void*);

void* FUN_1429d8950(void) {
    return FUN_142936bcc(&DAT_142b6fd40);
}
}   // namespace f4m_1429d8950

// @f4 0x1429d8960
namespace f4m_1429d8960 {
extern uint8_t DAT_142b6fd50;
void* FUN_142936bcc(void*);

void* FUN_1429d8960(void) {
    return FUN_142936bcc(&DAT_142b6fd50);
}
}   // namespace f4m_1429d8960

// @f4 0x1429d8970
namespace f4m_1429d8970 {
extern uint8_t DAT_142b6fd60;
void* FUN_142936bcc(void*);

void* FUN_1429d8970(void) {
    return FUN_142936bcc(&DAT_142b6fd60);
}
}   // namespace f4m_1429d8970

// @f4 0x1429d8980
namespace f4m_1429d8980 {
extern uint8_t DAT_142b6fd70;
void* FUN_142936bcc(void*);

void* FUN_1429d8980(void) {
    return FUN_142936bcc(&DAT_142b6fd70);
}
}   // namespace f4m_1429d8980

// @f4 0x1429d8990
namespace f4m_1429d8990 {
extern uint8_t DAT_142b6fd80;
void* FUN_142936bcc(void*);

void* FUN_1429d8990(void) {
    return FUN_142936bcc(&DAT_142b6fd80);
}
}   // namespace f4m_1429d8990

// @f4 0x1429d89a0
namespace f4m_1429d89a0 {
extern uint8_t DAT_142b6fd90;
void* FUN_142936bcc(void*);

void* FUN_1429d89a0(void) {
    return FUN_142936bcc(&DAT_142b6fd90);
}
}   // namespace f4m_1429d89a0

// @f4 0x1429d89b0
namespace f4m_1429d89b0 {
extern uint8_t DAT_142b6fda0;
void* FUN_142936bcc(void*);

void* FUN_1429d89b0(void) {
    return FUN_142936bcc(&DAT_142b6fda0);
}
}   // namespace f4m_1429d89b0

// @f4 0x1429d89c0
namespace f4m_1429d89c0 {
extern uint8_t DAT_142b6fdb0;
void* FUN_142936bcc(void*);

void* FUN_1429d89c0(void) {
    return FUN_142936bcc(&DAT_142b6fdb0);
}
}   // namespace f4m_1429d89c0

// @f4 0x1429d89d0
namespace f4m_1429d89d0 {
extern uint8_t DAT_142b6fdc0;
void* FUN_142936bcc(void*);

void* FUN_1429d89d0(void) {
    return FUN_142936bcc(&DAT_142b6fdc0);
}
}   // namespace f4m_1429d89d0

// @f4 0x1429d89e0
namespace f4m_1429d89e0 {
extern uint8_t DAT_142b6fdd0;
void* FUN_142936bcc(void*);

void* FUN_1429d89e0(void) {
    return FUN_142936bcc(&DAT_142b6fdd0);
}
}   // namespace f4m_1429d89e0

// @f4 0x1429d89f0
namespace f4m_1429d89f0 {
extern uint8_t DAT_142b6fde0;
void* FUN_142936bcc(void*);

void* FUN_1429d89f0(void) {
    return FUN_142936bcc(&DAT_142b6fde0);
}
}   // namespace f4m_1429d89f0

// @f4 0x1429d8a00
namespace f4m_1429d8a00 {
extern uint8_t DAT_142b6fdf0;
void* FUN_142936bcc(void*);

void* FUN_1429d8a00(void) {
    return FUN_142936bcc(&DAT_142b6fdf0);
}
}   // namespace f4m_1429d8a00

// @f4 0x1429d8a10
namespace f4m_1429d8a10 {
extern float DAT_1459db4fc;
extern float DAT_142c494e8;
extern float DAT_1459db508;

void FUN_1429d8a10()
{
    DAT_1459db508 = DAT_142c494e8 * DAT_1459db4fc;
}
}   // namespace f4m_1429d8a10

// @f4 0x1429d8a30
namespace f4m_1429d8a30 {
extern float DAT_143717950;
extern float DAT_1459db4fc;

void FUN_1429d8a30()
{
    DAT_1459db4fc = DAT_143717950;
}
}   // namespace f4m_1429d8a30

// @f4 0x1429d8a50
namespace f4m_1429d8a50 {
extern unsigned char DAT_1459db4f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d8a50()
{
	FUN_1414a5bf0(DAT_1459db4f0, 0);
}
}   // namespace f4m_1429d8a50

// @f4 0x1429d8a60
namespace f4m_1429d8a60 {
extern uint8_t DAT_1459db510;
void* FUN_141b10910(void*);

void* FUN_1429d8a60(void) {
    return FUN_141b10910(&DAT_1459db510);
}
}   // namespace f4m_1429d8a60

// @f4 0x1429d8a70
namespace f4m_1429d8a70 {
extern float DAT_143717958;
extern float DAT_1459db4f8;

float FUN_1429d8a70()
{
    DAT_1459db4f8 = 1.0f / DAT_143717958;
    return 1.0f / DAT_143717958;
}
}   // namespace f4m_1429d8a70

// @f4 0x1429d8a90
namespace f4m_1429d8a90 {
extern float DAT_1459db508;
extern float DAT_1459db50c;

void FUN_1429d8a90()
{
    DAT_1459db50c = DAT_1459db508;
}
}   // namespace f4m_1429d8a90

// @f4 0x1429d8ab0
namespace f4m_1429d8ab0 {
extern float DAT_1459db4fc;
extern float DAT_1459db500;

void FUN_1429d8ab0()
{
    DAT_1459db500 = DAT_1459db4fc;
}
}   // namespace f4m_1429d8ab0

// @f4 0x1429d8ad0
namespace f4m_1429d8ad0 {
extern float DAT_1459db4fc;
extern float DAT_1459db504;

void FUN_1429d8ad0()
{
    DAT_1459db504 = DAT_1459db4fc;
}
}   // namespace f4m_1429d8ad0

// @f4 0x1429d8e50
namespace f4m_1429d8e50 {
const char* FUN_141b41fe0(void* name);
void FUN_140434400(void* factory);
int FUN_142936bcc(void (*handler)());
void FUN_142b70040();

extern char DAT_1459db518;
extern void* DAT_1459db520;
extern char DAT_1459db528[0x50];
extern void* DAT_1459db578;
extern void* DAT_142cbe128[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void FUN_1429d8e50()
{
    const char* name = FUN_141b41fe0(&DAT_1459db518);
    DAT_1459db520 = DAT_142cbe128;
    DAT_1459db578 = 0;
    strncpy_s(DAT_1459db528, 0x50, name, 0x4f);
    FUN_140434400(&DAT_1459db520);
    FUN_142936bcc(FUN_142b70040);
}
}   // namespace f4m_1429d8e50

// @f4 0x1429d8eb0
namespace f4m_1429d8eb0 {
extern unsigned char DAT_143717ca8;   // shared table entry passed by address

void FUN_140151bd0(unsigned char marker, const void* entry);
void FUN_142936bcc(void* handler);
void FUN_142b70070();

// Reports the tagged marker with the table entry, then registers the local
// handler with the companion block.
void FUN_1429d8eb0()
{
    FUN_140151bd0(0x4F, &DAT_143717ca8);
    FUN_142936bcc(FUN_142b70070);
}
}   // namespace f4m_1429d8eb0

// @f4 0x1429d8ee0
namespace f4m_1429d8ee0 {
extern float DAT_1459db4f8;
extern float DAT_1459db590;
extern float DAT_1459db594;
extern float DAT_1459db598;

void FUN_1429d8ee0()
{
	DAT_1459db590 = DAT_1459db4f8;
	DAT_1459db594 = DAT_1459db4f8;
	DAT_1459db598 = DAT_1459db4f8;
}
}   // namespace f4m_1429d8ee0

// @f4 0x1429d8f10
namespace f4m_1429d8f10 {
extern float DAT_143717958;
extern float DAT_1459db580;
extern float DAT_1459db584;
extern float DAT_1459db588;

void FUN_1429d8f10()
{
	DAT_1459db580 = DAT_143717958;
	DAT_1459db584 = DAT_143717958;
	DAT_1459db588 = DAT_143717958;
}
}   // namespace f4m_1429d8f10

// @f4 0x1429d8f40
namespace f4m_1429d8f40 {
extern uint8_t DAT_142b700a0;
void* FUN_142936bcc(void*);

void* FUN_1429d8f40(void) {
    return FUN_142936bcc(&DAT_142b700a0);
}
}   // namespace f4m_1429d8f40

// @f4 0x1429d8f50
namespace f4m_1429d8f50 {
extern uint8_t DAT_142b700b0;
void* FUN_142936bcc(void*);

void* FUN_1429d8f50(void) {
    return FUN_142936bcc(&DAT_142b700b0);
}
}   // namespace f4m_1429d8f50

// @f4 0x1429d8f60
namespace f4m_1429d8f60 {
extern unsigned char DAT_1459db5a8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d8f60()
{
	FUN_1414a5bf0(DAT_1459db5a8, 0);
}
}   // namespace f4m_1429d8f60

// @f4 0x1429d8f70
namespace f4m_1429d8f70 {
extern float DAT_143717e48;
extern float DAT_1459db5a0;

float FUN_1429d8f70()
{
    DAT_1459db5a0 = 1.0f / DAT_143717e48;
    return 1.0f / DAT_143717e48;
}
}   // namespace f4m_1429d8f70

// @f4 0x1429d8f90
namespace f4m_1429d8f90 {
extern float DAT_1459db5a0;
extern float DAT_1459db5c0;
extern float DAT_1459db5c4;
extern float DAT_1459db5c8;

void FUN_1429d8f90()
{
	DAT_1459db5c0 = DAT_1459db5a0;
	DAT_1459db5c4 = DAT_1459db5a0;
	DAT_1459db5c8 = DAT_1459db5a0;
}
}   // namespace f4m_1429d8f90

// @f4 0x1429d8fc0
namespace f4m_1429d8fc0 {
extern float DAT_143717e48;
extern float DAT_1459db5b0;
extern float DAT_1459db5b4;
extern float DAT_1459db5b8;

void FUN_1429d8fc0()
{
	DAT_1459db5b0 = DAT_143717e48;
	DAT_1459db5b4 = DAT_143717e48;
	DAT_1459db5b8 = DAT_143717e48;
}
}   // namespace f4m_1429d8fc0

// @f4 0x1429d8ff0
namespace f4m_1429d8ff0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b700c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d8ff0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b700c0);
}
}   // namespace f4m_1429d8ff0
