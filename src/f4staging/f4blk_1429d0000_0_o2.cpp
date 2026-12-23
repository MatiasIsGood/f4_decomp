// src/f4staging/f4blk_1429d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1429d00d0
namespace f4m_1429d00d0 {
extern uint32_t DAT_1459d9b70;
extern void* DAT_1459d9b78;
extern char DAT_142c90df8;
extern char DAT_142c90e18;
extern char DAT_142b6bc70;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void FUN_141b10470(uint32_t* id, const char* name, int flag_a, int flag_b);
void* FUN_1404b8250();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flag);
bool FUN_1404b7460(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void FUN_1404b83a0(Registry* registry);
int FUN_142936bcc(void* function);

// Registers a creator with the factory manager during static initialisation.
int FUN_1429d00d0() {
    if (DAT_1459d9b70 == 0) {
        FUN_141b10470(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9b70;
        DAT_1459d9b78 = &DAT_142c90df8;
        void* factory = &DAT_1459d9b78;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(FUN_1404b8250()) + 8);
        uint32_t key;
        FUN_141b107a0(&key, id, 0);
        uint32_t hash = key;
        while (!FUN_1404b7460(registry, registry->table, hash, &id, &factory, &result)) {
            FUN_1404b83a0(registry);
        }
    }
    DAT_1459d9b78 = &DAT_142c90e18;
    return FUN_142936bcc(&DAT_142b6bc70);
}
}   // namespace f4m_1429d00d0

// @f4 0x1429d01d0
namespace f4m_1429d01d0 {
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

extern Setting DAT_1436ef9b8;
void DestroyINISetting_fMusicDuckingSeconds_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMusicDuckingSeconds:Audio"
void InitINISetting_fMusicDuckingSeconds_Audio()
{
    INISettingCollection::Register(&DAT_1436ef9b8, 6.0f);
    FUN_142936bcc(DestroyINISetting_fMusicDuckingSeconds_Audio);
}
}   // namespace f4m_1429d01d0

// @f4 0x1429d0240
namespace f4m_1429d0240 {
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

extern Setting DAT_1436ef9e8;
void DestroyINISetting_fMusicFinaleCrossFadeTimeIn_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMusicFinaleCrossFadeTimeIn:Audio"
void InitINISetting_fMusicFinaleCrossFadeTimeIn_Audio()
{
    INISettingCollection::Register(&DAT_1436ef9e8, 3.0f);
    FUN_142936bcc(DestroyINISetting_fMusicFinaleCrossFadeTimeIn_Audio);
}
}   // namespace f4m_1429d0240

// @f4 0x1429d02b0
namespace f4m_1429d02b0 {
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

extern Setting DAT_1436efa00;
void DestroyINISetting_fMusicFinaleCrossFadeTimeOut_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMusicFinaleCrossFadeTimeOut:Audio"
void InitINISetting_fMusicFinaleCrossFadeTimeOut_Audio()
{
    INISettingCollection::Register(&DAT_1436efa00, 6.0f);
    FUN_142936bcc(DestroyINISetting_fMusicFinaleCrossFadeTimeOut_Audio);
}
}   // namespace f4m_1429d02b0

// @f4 0x1429d0320
namespace f4m_1429d0320 {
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

extern Setting DAT_1436ef9d0;
void DestroyINISetting_fMusicUnDuckingSeconds_Audio();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fMusicUnDuckingSeconds:Audio"
void InitINISetting_fMusicUnDuckingSeconds_Audio()
{
    INISettingCollection::Register(&DAT_1436ef9d0, 8.0f);
    FUN_142936bcc(DestroyINISetting_fMusicUnDuckingSeconds_Audio);
}
}   // namespace f4m_1429d0320

// @f4 0x1429d0390
namespace f4m_1429d0390 {
extern uint32_t DAT_1459d9b80;
extern void* DAT_1459d9b88;
extern char DAT_142c90ef0;
extern char DAT_142c90f10;
extern char DAT_142b6bd80;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void FUN_141b10470(uint32_t* id, const char* name, int flag_a, int flag_b);
void* FUN_1404b8250();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flag);
bool FUN_1404b7460(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void FUN_1404b83a0(Registry* registry);
int FUN_142936bcc(void* function);

// Registers a creator with the factory manager during static initialisation.
int FUN_1429d0390() {
    if (DAT_1459d9b80 == 0) {
        FUN_141b10470(&DAT_1459d9b80, "BGSMusicSingleTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9b80;
        DAT_1459d9b88 = &DAT_142c90ef0;
        void* factory = &DAT_1459d9b88;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(FUN_1404b8250()) + 8);
        uint32_t key;
        FUN_141b107a0(&key, id, 0);
        uint32_t hash = key;
        while (!FUN_1404b7460(registry, registry->table, hash, &id, &factory, &result)) {
            FUN_1404b83a0(registry);
        }
    }
    DAT_1459d9b88 = &DAT_142c90f10;
    return FUN_142936bcc(&DAT_142b6bd80);
}
}   // namespace f4m_1429d0390

// @f4 0x1429d0500
namespace f4m_1429d0500 {
extern float DAT_1459d9b98;
extern float DAT_142c494e8;
extern float DAT_1459d9ba4;

void FUN_1429d0500()
{
	DAT_1459d9ba4 = DAT_142c494e8 * DAT_1459d9b98;
}
}   // namespace f4m_1429d0500

// @f4 0x1429d0520
namespace f4m_1429d0520 {
extern float DAT_1436efbc8;
extern float DAT_1459d9b98;

void FUN_1429d0520()
{
    DAT_1459d9b98 = DAT_1436efbc8;
}
}   // namespace f4m_1429d0520

// @f4 0x1429d0540
namespace f4m_1429d0540 {
extern unsigned char DAT_1459d9b90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d0540()
{
	FUN_1414a5bf0(DAT_1459d9b90, 0);
}
}   // namespace f4m_1429d0540

// @f4 0x1429d0550
namespace f4m_1429d0550 {
extern float DAT_1436efbfc;
extern float DAT_1459d9bac;

float FUN_1429d0550()
{
    DAT_1459d9bac = 1.0f / DAT_1436efbfc;
    return 1.0f / DAT_1436efbfc;
}
}   // namespace f4m_1429d0550

// @f4 0x1429d0570
namespace f4m_1429d0570 {
extern float DAT_1459d9ba4;
extern float DAT_1459d9ba8;

void FUN_1429d0570()
{
    DAT_1459d9ba8 = DAT_1459d9ba4;
}
}   // namespace f4m_1429d0570

// @f4 0x1429d0590
namespace f4m_1429d0590 {
extern float DAT_1459d9b98;
extern float DAT_1459d9b9c;

void FUN_1429d0590()
{
    DAT_1459d9b9c = DAT_1459d9b98;
}
}   // namespace f4m_1429d0590

// @f4 0x1429d05b0
namespace f4m_1429d05b0 {
extern float DAT_1459d9b98;
extern float DAT_1459d9ba0;

void FUN_1429d05b0()
{
    DAT_1459d9ba0 = DAT_1459d9b98;
}
}   // namespace f4m_1429d05b0

// @f4 0x1429d05d0
namespace f4m_1429d05d0 {
extern "C" float DAT_1459d9bac;
extern "C" float DAT_1459d9bc0;
extern "C" float DAT_1459d9bc4;
extern "C" float DAT_1459d9bc8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d05d0()
{
    float v = DAT_1459d9bac;
    DAT_1459d9bc0 = v;
    DAT_1459d9bc4 = v;
    DAT_1459d9bc8 = v;
}
}   // namespace f4m_1429d05d0

// @f4 0x1429d0600
namespace f4m_1429d0600 {
extern "C" float DAT_1436efbfc;
extern "C" float DAT_1459d9bb0;
extern "C" float DAT_1459d9bb4;
extern "C" float DAT_1459d9bb8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d0600()
{
    float v = DAT_1436efbfc;
    DAT_1459d9bb0 = v;
    DAT_1459d9bb4 = v;
    DAT_1459d9bb8 = v;
}
}   // namespace f4m_1429d0600

// @f4 0x1429d0630
namespace f4m_1429d0630 {
// Form-factory registration for BGSMusicTrackFormWrapper (form id 0x78).
// src: RTTI (ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,...> vtable in the image).

extern "C" {
    extern void* DAT_1436efc00;   // registration slot (holds a factory vtable pointer)
    extern unsigned char DAT_142c914d8;   // ConcreteObjectFormFactory<BGSMusicTrackFormWrapper,...> vtable
    void FUN_140151bd0(unsigned char, void*);
    void FUN_142b6be20();
    void FUN_142936bcc(void*);
}

void FUN_1429d0630()
{
    FUN_140151bd0(0x78, &DAT_1436efc00);
    DAT_1436efc00 = (void*)&DAT_142c914d8;
    return FUN_142936bcc((void*)&FUN_142b6be20);
}
}   // namespace f4m_1429d0630

// @f4 0x1429d0660
namespace f4m_1429d0660 {
extern uint8_t DAT_1436efcf0[];
extern uint8_t DAT_142c91888[];

void FUN_140151bd0(uint8_t formType, void* factory);
int FUN_142936bcc(void* callback);
void FUN_142b6be50();

// Dynamic initializer of the BGSMusicType form factory: registers the singleton with the form-type table, installs its
// vtable and queues its destructor.  src: reasoned name (RTTI: ConcreteObjectFormFactory<BGSMusicType, ...>)
void initializeMusicTypeFormFactory()
{
    FUN_140151bd0(0x71, DAT_1436efcf0);
    *(void**)DAT_1436efcf0 = DAT_142c91888;
    FUN_142936bcc(FUN_142b6be50);
}
}   // namespace f4m_1429d0660

// @f4 0x1429d0690
namespace f4m_1429d0690 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436efdf0[];
void FUN_1400240b0();
void FUN_142b6be80();
int FUN_142936bcc(void (*callback)());

// src: string sReverbClassNames; registers the game setting and its exit handler.
int RegisterSReverbClassNames() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436efdf0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6be80);
}
}   // namespace f4m_1429d0690

// @f4 0x1429d06f0
namespace f4m_1429d06f0 {
extern void* DAT_1436efdc8;
extern void* DAT_142c91c58[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bec0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d06f0()
{
	FUN_140151bd0(0x8a, &DAT_1436efdc8);
	DAT_1436efdc8 = DAT_142c91c58;
	FUN_142936bcc(FUN_142b6bec0);
}
}   // namespace f4m_1429d06f0

// @f4 0x1429d0720
namespace f4m_1429d0720 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436efdd8[];
void FUN_1400240b0();
void FUN_142b6bef0();
int FUN_142936bcc(void (*callback)());

// src: string uiReverbClassCount; registers the game setting and its exit handler.
int RegisteruiReverbClassCount() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436efdd8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6bef0);
}
}   // namespace f4m_1429d0720

// @f4 0x1429d0780
namespace f4m_1429d0780 {
// src: PC_PDB_2019 0x1429d0780
// BGSSoundCategoryUtils::`dynamic initializer for 'MenuVolChangedSrc''
// Shared/TESForms/Gameplay/BGSSoundCategory.cpp

extern volatile unsigned long long DAT_1459d9bd0;
extern volatile unsigned int DAT_1459d9bd4;
extern char DAT_1459d9bd8[];
extern char DAT_1459d9be8[];
extern char DAT_1459d9bf0[];
extern char DAT_1459d9c00[];
extern char DAT_1459d9c08[];
extern char DAT_1459d9c18[];
extern char DAT_1459d9c20[];
extern void DAT_142b6bf30();

extern "C" {
    void FUN_141b10fd0(void*);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void FUN_141b10d00(void*);   // BSTArrayBase::BSTArrayBase
}

namespace BGSSoundCategoryUtils {
void dynamic_initializer_for_MenuVolChangedSrc() {
    DAT_1459d9bd4 = 0;
    unsigned long long guard = DAT_1459d9bd0;
    (void)guard;
    FUN_141b10fd0(DAT_1459d9bd8);
    FUN_141b10d00(DAT_1459d9be8);
    FUN_141b10fd0(DAT_1459d9bf0);
    FUN_141b10d00(DAT_1459d9c00);
    FUN_141b10fd0(DAT_1459d9c08);
    FUN_141b10d00(DAT_1459d9c18);
    *(char*)DAT_1459d9c20 = 0;
    atexit(DAT_142b6bf30);
}
}
}   // namespace f4m_1429d0780

// @f4 0x1429d0800
namespace f4m_1429d0800 {
extern void* DAT_1436efed8;
extern void* DAT_142c92148[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bf40();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d0800()
{
	FUN_140151bd0(0x86, &DAT_1436efed8);
	DAT_1436efed8 = DAT_142c92148;
	FUN_142936bcc(FUN_142b6bf40);
}
}   // namespace f4m_1429d0800

// @f4 0x1429d0830
namespace f4m_1429d0830 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6bf70();

void FUN_1429d0830()
{
    FUN_142936bcc(FUN_142b6bf70);
}
}   // namespace f4m_1429d0830

// @f4 0x1429d0840
namespace f4m_1429d0840 {
extern void* DAT_1436effb8;
extern void* DAT_142c92488[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bf80();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d0840()
{
	FUN_140151bd0(0x84, &DAT_1436effb8);
	DAT_1436effb8 = DAT_142c92488;
	FUN_142936bcc(FUN_142b6bf80);
}
}   // namespace f4m_1429d0840

// @f4 0x1429d0870
namespace f4m_1429d0870 {
void DAT_142b6bfb0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436efff8 is statically initialised with the `anonymous namespace'::AlternatesInitializer vtable)
// Registers the exit-time destructor of that `anonymous namespace'::AlternatesInitializer object.
int RegisterExitDestructor_AlternatesInitializer()
{
    return FUN_142936bcc(DAT_142b6bfb0);
}
}   // namespace f4m_1429d0870

// @f4 0x1429d0880
namespace f4m_1429d0880 {
extern float DAT_142c86928;
extern float DAT_142c52e94;
extern float DAT_1459d9c28;

void FUN_1429d0880()
{
	DAT_1459d9c28 = DAT_142c52e94 * DAT_142c86928;
}
}   // namespace f4m_1429d0880

// @f4 0x1429d08a0
namespace f4m_1429d08a0 {
extern void* DAT_1436f00f0;
extern void* DAT_142c92958[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bfc0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d08a0()
{
	FUN_140151bd0(0x87, &DAT_1436f00f0);
	DAT_1436f00f0 = DAT_142c92958;
	FUN_142936bcc(FUN_142b6bfc0);
}
}   // namespace f4m_1429d08a0

// @f4 0x1429d0940
namespace f4m_1429d0940 {
extern float DAT_1459d9c34;
extern float DAT_142c494e8;
extern float DAT_1459d9c48;

void FUN_1429d0940()
{
	DAT_1459d9c48 = DAT_142c494e8 * DAT_1459d9c34;
}
}   // namespace f4m_1429d0940

// @f4 0x1429d0960
namespace f4m_1429d0960 {
extern float DAT_1436f0278;
extern float DAT_1459d9c34;

void FUN_1429d0960()
{
    DAT_1459d9c34 = DAT_1436f0278;
}
}   // namespace f4m_1429d0960

// @f4 0x1429d0980
namespace f4m_1429d0980 {
extern unsigned char DAT_1459d9c38[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d0980()
{
	FUN_1414a5bf0(DAT_1459d9c38, 0);
}
}   // namespace f4m_1429d0980

// @f4 0x1429d0990
namespace f4m_1429d0990 {
extern float DAT_1436f02ac;
extern float DAT_1459d9c50;

float FUN_1429d0990()
{
    DAT_1459d9c50 = 1.0f / DAT_1436f02ac;
    return 1.0f / DAT_1436f02ac;
}
}   // namespace f4m_1429d0990

// @f4 0x1429d09b0
namespace f4m_1429d09b0 {
extern float DAT_1459d9c48;
extern float DAT_1459d9c4c;

void FUN_1429d09b0()
{
    DAT_1459d9c4c = DAT_1459d9c48;
}
}   // namespace f4m_1429d09b0

// @f4 0x1429d09d0
namespace f4m_1429d09d0 {
extern float DAT_1459d9c34;
extern float DAT_1459d9c40;

void FUN_1429d09d0()
{
    DAT_1459d9c40 = DAT_1459d9c34;
}
}   // namespace f4m_1429d09d0

// @f4 0x1429d09f0
namespace f4m_1429d09f0 {
extern float DAT_1459d9c34;
extern float DAT_1459d9c44;

void FUN_1429d09f0()
{
    DAT_1459d9c44 = DAT_1459d9c34;
}
}   // namespace f4m_1429d09f0

// @f4 0x1429d0a10
namespace f4m_1429d0a10 {
extern uint32_t DAT_1459d9c30;
extern void* DAT_1459d9c58;
extern char DAT_142c92bd8;
extern char DAT_142c92bf8;
extern char DAT_142b6c080;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void FUN_141b10470(uint32_t* id, const char* name, int flag_a, int flag_b);
void* FUN_1402ccd30();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flag);
bool FUN_1402cbc20(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void FUN_1402ccea0(Registry* registry);
int FUN_142936bcc(void* function);

// Registers a creator with the factory manager during static initialisation.
int FUN_1429d0a10() {
    if (DAT_1459d9c30 == 0) {
        FUN_141b10470(&DAT_1459d9c30, "BGSStandardSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9c30;
        DAT_1459d9c58 = &DAT_142c92bd8;
        void* factory = &DAT_1459d9c58;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(FUN_1402ccd30()) + 8);
        uint32_t key;
        FUN_141b107a0(&key, id, 0);
        uint32_t hash = key;
        while (!FUN_1402cbc20(registry, registry->table, hash, &id, &factory, &result)) {
            FUN_1402ccea0(registry);
        }
    }
    DAT_1459d9c58 = &DAT_142c92bf8;
    return FUN_142936bcc(&DAT_142b6c080);
}
}   // namespace f4m_1429d0a10

// @f4 0x1429d0b10
namespace f4m_1429d0b10 {
extern "C" float DAT_1459d9c50;
extern "C" float DAT_1459d9c70;
extern "C" float DAT_1459d9c74;
extern "C" float DAT_1459d9c78;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d0b10()
{
    float v = DAT_1459d9c50;
    DAT_1459d9c70 = v;
    DAT_1459d9c74 = v;
    DAT_1459d9c78 = v;
}
}   // namespace f4m_1429d0b10

// @f4 0x1429d0b40
namespace f4m_1429d0b40 {
extern "C" float DAT_1436f02ac;
extern "C" float DAT_1459d9c60;
extern "C" float DAT_1459d9c64;
extern "C" float DAT_1459d9c68;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d0b40()
{
    float v = DAT_1436f02ac;
    DAT_1459d9c60 = v;
    DAT_1459d9c64 = v;
    DAT_1459d9c68 = v;
}
}   // namespace f4m_1429d0b40

// @f4 0x1429d0b70
namespace f4m_1429d0b70 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c090();

void FUN_1429d0b70()
{
    FUN_142936bcc(FUN_142b6c090);
}
}   // namespace f4m_1429d0b70

// @f4 0x1429d0b80
namespace f4m_1429d0b80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c0a0();

void FUN_1429d0b80()
{
    FUN_142936bcc(FUN_142b6c0a0);
}
}   // namespace f4m_1429d0b80

// @f4 0x1429d0b90
namespace f4m_1429d0b90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c0b0();

void FUN_1429d0b90()
{
    FUN_142936bcc(FUN_142b6c0b0);
}
}   // namespace f4m_1429d0b90

// @f4 0x1429d0ba0
namespace f4m_1429d0ba0 {
extern unsigned char DAT_1459d9c88[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d0ba0()
{
	FUN_1414a5bf0(DAT_1459d9c88, 0);
}
}   // namespace f4m_1429d0ba0

// @f4 0x1429d0bb0
namespace f4m_1429d0bb0 {
extern void* DAT_1436f0528;
extern void* DAT_142c93418[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6c0c0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d0bb0()
{
	FUN_140151bd0(9, &DAT_1436f0528);
	DAT_1436f0528 = DAT_142c93418;
	FUN_142936bcc(FUN_142b6c0c0);
}
}   // namespace f4m_1429d0bb0

// @f4 0x1429d0be0
namespace f4m_1429d0be0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c0f0();

void FUN_1429d0be0()
{
    FUN_142936bcc(FUN_142b6c0f0);
}
}   // namespace f4m_1429d0be0

// @f4 0x1429d0bf0
namespace f4m_1429d0bf0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c100();

void FUN_1429d0bf0()
{
    FUN_142936bcc(FUN_142b6c100);
}
}   // namespace f4m_1429d0bf0

// @f4 0x1429d0c00
namespace f4m_1429d0c00 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c110();

void FUN_1429d0c00()
{
    FUN_142936bcc(FUN_142b6c110);
}
}   // namespace f4m_1429d0c00

// @f4 0x1429d0c10
namespace f4m_1429d0c10 {
extern unsigned char DAT_1459d9c90[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d0c10()
{
	FUN_1414a5bf0(DAT_1459d9c90, 0);
}
}   // namespace f4m_1429d0c10

// @f4 0x1429d0c20
namespace f4m_1429d0c20 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6c120();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d0c20() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6c120);
}
}   // namespace f4m_1429d0c20

// @f4 0x1429d0c50
namespace f4m_1429d0c50 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d0c50()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d0c50

// @f4 0x1429d0c60
namespace f4m_1429d0c60 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c180();

void FUN_1429d0c60()
{
    FUN_142936bcc(FUN_142b6c180);
}
}   // namespace f4m_1429d0c60

// @f4 0x1429d0c70
namespace f4m_1429d0c70 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c190();

void FUN_1429d0c70()
{
    FUN_142936bcc(FUN_142b6c190);
}
}   // namespace f4m_1429d0c70

// @f4 0x1429d0c80
namespace f4m_1429d0c80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c1a0();

void FUN_1429d0c80()
{
    FUN_142936bcc(FUN_142b6c1a0);
}
}   // namespace f4m_1429d0c80

// @f4 0x1429d0c90
namespace f4m_1429d0c90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c1b0();

void FUN_1429d0c90()
{
    FUN_142936bcc(FUN_142b6c1b0);
}
}   // namespace f4m_1429d0c90

// @f4 0x1429d0ca0
namespace f4m_1429d0ca0 {
extern float DAT_1459d9ca4;
extern float DAT_142c494e8;
extern float DAT_1459d9cb8;

void FUN_1429d0ca0()
{
	DAT_1459d9cb8 = DAT_142c494e8 * DAT_1459d9ca4;
}
}   // namespace f4m_1429d0ca0

// @f4 0x1429d0cc0
namespace f4m_1429d0cc0 {
extern float DAT_1436f0680;
extern float DAT_1459d9ca4;

void FUN_1429d0cc0()
{
    DAT_1459d9ca4 = DAT_1436f0680;
}
}   // namespace f4m_1429d0cc0

// @f4 0x1429d0ce0
namespace f4m_1429d0ce0 {
extern unsigned char DAT_1459d9ca8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d0ce0()
{
	FUN_1414a5bf0(DAT_1459d9ca8, 0);
}
}   // namespace f4m_1429d0ce0

// @f4 0x1429d0cf0
namespace f4m_1429d0cf0 {
extern float DAT_1436f0688;
extern float DAT_1459d9ca0;

float FUN_1429d0cf0()
{
    DAT_1459d9ca0 = 1.0f / DAT_1436f0688;
    return 1.0f / DAT_1436f0688;
}
}   // namespace f4m_1429d0cf0

// @f4 0x1429d0d10
namespace f4m_1429d0d10 {
extern float DAT_1459d9cb8;
extern float DAT_1459d9cbc;

void FUN_1429d0d10()
{
    DAT_1459d9cbc = DAT_1459d9cb8;
}
}   // namespace f4m_1429d0d10

// @f4 0x1429d0d30
namespace f4m_1429d0d30 {
extern float DAT_1459d9ca4;
extern float DAT_1459d9cb0;

void FUN_1429d0d30()
{
    DAT_1459d9cb0 = DAT_1459d9ca4;
}
}   // namespace f4m_1429d0d30

// @f4 0x1429d0d50
namespace f4m_1429d0d50 {
extern float DAT_1459d9ca4;
extern float DAT_1459d9cb4;

void FUN_1429d0d50()
{
    DAT_1459d9cb4 = DAT_1459d9ca4;
}
}   // namespace f4m_1429d0d50

// @f4 0x1429d0d70
namespace f4m_1429d0d70 {
extern "C" float DAT_1459d9ca0;
extern "C" float DAT_1459d9cd0;
extern "C" float DAT_1459d9cd4;
extern "C" float DAT_1459d9cd8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d0d70()
{
    float v = DAT_1459d9ca0;
    DAT_1459d9cd0 = v;
    DAT_1459d9cd4 = v;
    DAT_1459d9cd8 = v;
}
}   // namespace f4m_1429d0d70

// @f4 0x1429d0da0
namespace f4m_1429d0da0 {
extern "C" float DAT_1436f0688;
extern "C" float DAT_1459d9cc0;
extern "C" float DAT_1459d9cc4;
extern "C" float DAT_1459d9cc8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429d0da0()
{
    float v = DAT_1436f0688;
    DAT_1459d9cc0 = v;
    DAT_1459d9cc4 = v;
    DAT_1459d9cc8 = v;
}
}   // namespace f4m_1429d0da0

// @f4 0x1429d0dd0
namespace f4m_1429d0dd0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6c1c0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d0dd0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6c1c0);
}
}   // namespace f4m_1429d0dd0

// @f4 0x1429d0e00
namespace f4m_1429d0e00 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429d0e00()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429d0e00

// @f4 0x1429d0e10
namespace f4m_1429d0e10 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d0e10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d0e10

// @f4 0x1429d0e60
namespace f4m_1429d0e60 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c220();

void FUN_1429d0e60()
{
    FUN_142936bcc(FUN_142b6c220);
}
}   // namespace f4m_1429d0e60

// @f4 0x1429d0e70
namespace f4m_1429d0e70 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c230();

void FUN_1429d0e70()
{
    FUN_142936bcc(FUN_142b6c230);
}
}   // namespace f4m_1429d0e70

// @f4 0x1429d0e80
namespace f4m_1429d0e80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c240();

void FUN_1429d0e80()
{
    FUN_142936bcc(FUN_142b6c240);
}
}   // namespace f4m_1429d0e80

// @f4 0x1429d0e90
namespace f4m_1429d0e90 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c250();

void FUN_1429d0e90()
{
    FUN_142936bcc(FUN_142b6c250);
}
}   // namespace f4m_1429d0e90

// @f4 0x1429d0ea0
namespace f4m_1429d0ea0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c260();

void FUN_1429d0ea0()
{
    FUN_142936bcc(FUN_142b6c260);
}
}   // namespace f4m_1429d0ea0

// @f4 0x1429d0eb0
namespace f4m_1429d0eb0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c270();

void FUN_1429d0eb0()
{
    FUN_142936bcc(FUN_142b6c270);
}
}   // namespace f4m_1429d0eb0

// @f4 0x1429d0ec0
namespace f4m_1429d0ec0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c280();

void FUN_1429d0ec0()
{
    FUN_142936bcc(FUN_142b6c280);
}
}   // namespace f4m_1429d0ec0

// @f4 0x1429d0ed0
namespace f4m_1429d0ed0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c290();

void FUN_1429d0ed0()
{
    FUN_142936bcc(FUN_142b6c290);
}
}   // namespace f4m_1429d0ed0

// @f4 0x1429d0ee0
namespace f4m_1429d0ee0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6c2a0();

void FUN_1429d0ee0()
{
    FUN_142936bcc(FUN_142b6c2a0);
}
}   // namespace f4m_1429d0ee0

// @f4 0x1429d0ef0
namespace f4m_1429d0ef0 {
extern float DAT_1459d9d24;
extern float DAT_142c494e8;
extern float DAT_1459d9d30;

void FUN_1429d0ef0()
{
	DAT_1459d9d30 = DAT_142c494e8 * DAT_1459d9d24;
}
}   // namespace f4m_1429d0ef0

// @f4 0x1429d0f10
namespace f4m_1429d0f10 {
extern float DAT_1459d9d24;
extern float DAT_142c54434;
extern float DAT_1459d9d7c;

void FUN_1429d0f10()
{
	DAT_1459d9d7c = DAT_142c54434 * DAT_1459d9d24;
}
}   // namespace f4m_1429d0f10

// @f4 0x1429d0f30
namespace f4m_1429d0f30 {
extern float DAT_1436f0710;
extern float DAT_1459d9d24;

void FUN_1429d0f30()
{
    DAT_1459d9d24 = DAT_1436f0710;
}
}   // namespace f4m_1429d0f30

// @f4 0x1429d0f50
namespace f4m_1429d0f50 {
extern float DAT_1459d9d24;
extern float DAT_142c97380;
extern float DAT_1459d9d88;

void FUN_1429d0f50()
{
	DAT_1459d9d88 = DAT_142c97380 * DAT_1459d9d24;
}
}   // namespace f4m_1429d0f50

// @f4 0x1429d0f70
namespace f4m_1429d0f70 {
extern float DAT_1459d9d24;
extern float DAT_142c66a6c;
extern float DAT_1459d9d78;

void FUN_1429d0f70()
{
	DAT_1459d9d78 = DAT_142c66a6c * DAT_1459d9d24;
}
}   // namespace f4m_1429d0f70

// @f4 0x1429d0f90
namespace f4m_1429d0f90 {
// dynamic initializer for DEG_45  // src: PDB 1.10.155
extern const float DAT_142c9737c;
extern float DAT_1459d9d24;
extern float DAT_1459d9d80;

void FUN_1429d0f90()
{
    DAT_1459d9d80 = DAT_142c9737c * DAT_1459d9d24;
}
}   // namespace f4m_1429d0f90

// @f4 0x1429d0fb0
namespace f4m_1429d0fb0 {
extern float DAT_1459d9d24;
extern float DAT_142c4cd98;
extern float DAT_1459d9d84;

void FUN_1429d0fb0()
{
	DAT_1459d9d84 = DAT_142c4cd98 * DAT_1459d9d24;
}
}   // namespace f4m_1429d0fb0

// @f4 0x1429d0fd0
namespace f4m_1429d0fd0 {
extern unsigned char DAT_1459d9d38[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d0fd0()
{
	FUN_1414a5bf0(DAT_1459d9d38, 0);
}
}   // namespace f4m_1429d0fd0
