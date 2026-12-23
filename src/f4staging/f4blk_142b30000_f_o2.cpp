// src/f4staging/f4blk_142b30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <locale>
#include <new>

// @f4 0x142b3f020
namespace f4m_142b3f020 {
extern float DAT_146594ebc;
extern float DAT_146594ec0;

void FUN_142b3f020()
{
    DAT_146594ec0 = DAT_146594ebc;
}
}   // namespace f4m_142b3f020

// @f4 0x142b3f040
namespace f4m_142b3f040 {
extern float DAT_146594eb0;
extern float DAT_146594eb4;

void FUN_142b3f040()
{
    DAT_146594eb4 = DAT_146594eb0;
}
}   // namespace f4m_142b3f040

// @f4 0x142b3f060
namespace f4m_142b3f060 {
extern float DAT_146594eb0;
extern float DAT_146594eb8;

void FUN_142b3f060()
{
    DAT_146594eb8 = DAT_146594eb0;
}
}   // namespace f4m_142b3f060

// @f4 0x142b3f080
namespace f4m_142b3f080 {
extern float DAT_146594ee0;
extern float DAT_142c494e8;
extern float DAT_146594eec;

void FUN_142b3f080()
{
	DAT_146594eec = DAT_142c494e8 * DAT_146594ee0;
}
}   // namespace f4m_142b3f080

// @f4 0x142b3f0a0
namespace f4m_142b3f0a0 {
extern float DAT_1438abcc8;
extern float DAT_146594ee0;

void FUN_142b3f0a0()
{
    DAT_146594ee0 = DAT_1438abcc8;
}
}   // namespace f4m_142b3f0a0

// @f4 0x142b3f1e0
namespace f4m_142b3f1e0 {
extern float DAT_146594eec;
extern float DAT_146594ef0;

void FUN_142b3f1e0()
{
    DAT_146594ef0 = DAT_146594eec;
}
}   // namespace f4m_142b3f1e0

// @f4 0x142b3f200
namespace f4m_142b3f200 {
extern float DAT_146594ee0;
extern float DAT_146594ee4;

void FUN_142b3f200()
{
    DAT_146594ee4 = DAT_146594ee0;
}
}   // namespace f4m_142b3f200

// @f4 0x142b3f220
namespace f4m_142b3f220 {
extern float DAT_146594ee0;
extern float DAT_146594ee8;

void FUN_142b3f220()
{
    DAT_146594ee8 = DAT_146594ee0;
}
}   // namespace f4m_142b3f220

// @f4 0x142b3f240
namespace f4m_142b3f240 {
extern float DAT_146594f10;
extern float DAT_142c494e8;
extern float DAT_146594f1c;

void FUN_142b3f240()
{
	DAT_146594f1c = DAT_142c494e8 * DAT_146594f10;
}
}   // namespace f4m_142b3f240

// @f4 0x142b3f260
namespace f4m_142b3f260 {
extern float DAT_1438abf34;
extern float DAT_146594f10;

void FUN_142b3f260()
{
    DAT_146594f10 = DAT_1438abf34;
}
}   // namespace f4m_142b3f260

// @f4 0x142b3f3a0
namespace f4m_142b3f3a0 {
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
extern Setting DAT_1438ac070;   // INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c03c70();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at DAT_1438ac070)
void InitINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438ac070);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c03c70);
}
}   // namespace f4m_142b3f3a0

// @f4 0x142b3f400
namespace f4m_142b3f400 {
extern float DAT_146594f1c;
extern float DAT_146594f20;

void FUN_142b3f400()
{
    DAT_146594f20 = DAT_146594f1c;
}
}   // namespace f4m_142b3f400

// @f4 0x142b3f420
namespace f4m_142b3f420 {
extern float DAT_1438abf30;
extern float DAT_146594f24;

void FUN_142b3f420()
{
    DAT_146594f24 = DAT_1438abf30;
}
}   // namespace f4m_142b3f420

// @f4 0x142b3f440
namespace f4m_142b3f440 {
extern float DAT_146594f10;
extern float DAT_146594f14;

void FUN_142b3f440()
{
    DAT_146594f14 = DAT_146594f10;
}
}   // namespace f4m_142b3f440

// @f4 0x142b3f460
namespace f4m_142b3f460 {
extern float DAT_146594f10;
extern float DAT_146594f18;

void FUN_142b3f460()
{
    DAT_146594f18 = DAT_146594f10;
}
}   // namespace f4m_142b3f460

// @f4 0x142b3f480
namespace f4m_142b3f480 {
extern float DAT_146594f40;
extern float DAT_142c494e8;
extern float DAT_146594f4c;

void FUN_142b3f480()
{
	DAT_146594f4c = DAT_142c494e8 * DAT_146594f40;
}
}   // namespace f4m_142b3f480

// @f4 0x142b3f4a0
namespace f4m_142b3f4a0 {
extern float DAT_1438ac2f8;
extern float DAT_146594f40;

void FUN_142b3f4a0()
{
    DAT_146594f40 = DAT_1438ac2f8;
}
}   // namespace f4m_142b3f4a0

// @f4 0x142b3f5e0
namespace f4m_142b3f5e0 {
extern float DAT_146594f4c;
extern float DAT_146594f50;

void FUN_142b3f5e0()
{
    DAT_146594f50 = DAT_146594f4c;
}
}   // namespace f4m_142b3f5e0

// @f4 0x142b3f600
namespace f4m_142b3f600 {
extern float DAT_146594f40;
extern float DAT_146594f44;

void FUN_142b3f600()
{
    DAT_146594f44 = DAT_146594f40;
}
}   // namespace f4m_142b3f600

// @f4 0x142b3f620
namespace f4m_142b3f620 {
extern float DAT_146594f40;
extern float DAT_146594f48;

void FUN_142b3f620()
{
    DAT_146594f48 = DAT_146594f40;
}
}   // namespace f4m_142b3f620

// @f4 0x142b3f640
namespace f4m_142b3f640 {
extern float DAT_146594f70;
extern float DAT_142c494e8;
extern float DAT_146594f7c;

void FUN_142b3f640()
{
	DAT_146594f7c = DAT_142c494e8 * DAT_146594f70;
}
}   // namespace f4m_142b3f640

// @f4 0x142b3f660
namespace f4m_142b3f660 {
extern float DAT_146594f70;
extern float DAT_142c54434;
extern float DAT_146594f90;

void FUN_142b3f660()
{
	DAT_146594f90 = DAT_142c54434 * DAT_146594f70;
}
}   // namespace f4m_142b3f660

// @f4 0x142b3f680
namespace f4m_142b3f680 {
extern float DAT_1438ac5a8;
extern float DAT_146594f70;

void FUN_142b3f680()
{
    DAT_146594f70 = DAT_1438ac5a8;
}
}   // namespace f4m_142b3f680

// @f4 0x142b3f6a0
namespace f4m_142b3f6a0 {
extern float DAT_146594f70;
extern float DAT_142c4cd98;
extern float DAT_146594f84;

void FUN_142b3f6a0()
{
	DAT_146594f84 = DAT_142c4cd98 * DAT_146594f70;
}
}   // namespace f4m_142b3f6a0

// @f4 0x142b3f7e0
namespace f4m_142b3f7e0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;
struct RegistryEntry;
extern RegistryEntry DAT_1438ac658;

struct Registry
{
    virtual void Clear() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};
extern Registry* DAT_145edb528;

void FUN_140024120();
void FUN_142c03cf0();
int FUN_142936bcc(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

int FUN_142b3f7e0()
{
    AllocationContextScope context;
    context.Enter(0x63);
    FUN_140024120();
    DAT_145edb528->Register(&DAT_1438ac658);
    context.Leave();
    return FUN_142936bcc(FUN_142c03cf0);
}
}   // namespace f4m_142b3f7e0

// @f4 0x142b3f840
namespace f4m_142b3f840 {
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
extern Setting DAT_1438ac640;   // INISetting "bAttemptTurnToRunAnimations:Pathfinding"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c03d30();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAttemptTurnToRunAnimations:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bAttemptTurnToRunAnimations:Pathfinding" (the key of the setting at DAT_1438ac640)
void InitINISetting_bAttemptTurnToRunAnimations_Pathfinding()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438ac640);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c03d30);
}
}   // namespace f4m_142b3f840

// @f4 0x142b3f8a0
namespace f4m_142b3f8a0 {
// dynamic initializer for 'bTweenToFullRotationSpeedS'  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                        // _tls_index
extern unsigned __int64 DAT_145edb528;                // INISettingCollection instance
extern unsigned char DAT_1438ac628[];                 // bTweenToFullRotationSpeedS setting
extern "C" __declspec(thread) int DAT_146a8c9c0;      // dynamic-initialization guard

void FUN_140024120();                    // initialize the INI settings collection
__int64 FUN_142936bcc(__int64);          // register an atexit callback
void FUN_142c03d70();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 FUN_142b3f8a0()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();

    void* collection = (void*)DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1438ac628);

    DAT_146a8c9c0 = savedGuard;

    return FUN_142936bcc((__int64)FUN_142c03d70);
}
}   // namespace f4m_142b3f8a0

// @f4 0x142b3f9e0
namespace f4m_142b3f9e0 {
extern float DAT_146594f7c;
extern float DAT_146594f80;

void FUN_142b3f9e0()
{
    DAT_146594f80 = DAT_146594f7c;
}
}   // namespace f4m_142b3f9e0

// @f4 0x142b3fa70
namespace f4m_142b3fa70 {
extern float DAT_146594f70;
extern float DAT_146594f74;

void FUN_142b3fa70()
{
    DAT_146594f74 = DAT_146594f70;
}
}   // namespace f4m_142b3fa70

// @f4 0x142b3fa90
namespace f4m_142b3fa90 {
extern float DAT_146594f70;
extern float DAT_146594f78;

void FUN_142b3fa90()
{
    DAT_146594f78 = DAT_146594f70;
}
}   // namespace f4m_142b3fa90

// @f4 0x142b3fab0
namespace f4m_142b3fab0 {
extern float DAT_146594fa8;
extern float DAT_142c494e8;
extern float DAT_146594fb4;

void FUN_142b3fab0()
{
	DAT_146594fb4 = DAT_142c494e8 * DAT_146594fa8;
}
}   // namespace f4m_142b3fab0

// @f4 0x142b3fad0
namespace f4m_142b3fad0 {
extern float DAT_1438ac8c0;
extern float DAT_146594fa8;

void FUN_142b3fad0()
{
    DAT_146594fa8 = DAT_1438ac8c0;
}
}   // namespace f4m_142b3fad0

// @f4 0x142b3faf0
namespace f4m_142b3faf0 {
extern int DAT_145ac67f8;
extern unsigned char DAT_146594fc0[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_1425547d0(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c03e80();

void FUN_142b3faf0()
{
    if (DAT_145ac67f8 == 0)
    {
        FUN_141b10470(&DAT_145ac67f8, "MovementMessageNewPath", 0, 0);
    }
    FUN_1425547d0(DAT_146594fc0, DAT_145ac67f8);
    FUN_142936bcc(FUN_142c03e80);
}
}   // namespace f4m_142b3faf0

// @f4 0x142b3fb40
namespace f4m_142b3fb40 {
extern int DAT_145ac6800;
extern unsigned char DAT_146594fc8[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_142554890(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c03e90();

void FUN_142b3fb40()
{
    if (DAT_145ac6800 == 0)
    {
        FUN_141b10470(&DAT_145ac6800, "MovementMessagePathComplete", 0, 0);
    }
    FUN_142554890(DAT_146594fc8, DAT_145ac6800);
    FUN_142936bcc(FUN_142c03e90);
}
}   // namespace f4m_142b3fb40

// @f4 0x142b3fb90
namespace f4m_142b3fb90 {
extern int DAT_145ac6804;
extern unsigned char DAT_146594fd0[];
void FUN_141b10470(void*, const char*, int, int);
void FUN_142554950(void*, int);
void FUN_142936bcc(void (*)());
void FUN_142c03ea0();

void FUN_142b3fb90()
{
    if (DAT_145ac6804 == 0)
    {
        FUN_141b10470(&DAT_145ac6804, "MovementMessagePathFailed", 0, 0);
    }
    FUN_142554950(DAT_146594fd0, DAT_145ac6804);
    FUN_142936bcc(FUN_142c03ea0);
}
}   // namespace f4m_142b3fb90

// @f4 0x142b3fbe0
namespace f4m_142b3fbe0 {
extern float DAT_146594fb4;
extern float DAT_146594fb8;

void FUN_142b3fbe0()
{
    DAT_146594fb8 = DAT_146594fb4;
}
}   // namespace f4m_142b3fbe0

// @f4 0x142b3fc00
namespace f4m_142b3fc00 {
extern float DAT_146594fa8;
extern float DAT_146594fac;

void FUN_142b3fc00()
{
    DAT_146594fac = DAT_146594fa8;
}
}   // namespace f4m_142b3fc00

// @f4 0x142b3fc20
namespace f4m_142b3fc20 {
extern float DAT_146594fa8;
extern float DAT_146594fb0;

void FUN_142b3fc20()
{
    DAT_146594fb0 = DAT_146594fa8;
}
}   // namespace f4m_142b3fc20

// @f4 0x142b3fc40
namespace f4m_142b3fc40 {
void FUN_142c03eb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b3fc40()
{
    FUN_142936bcc(FUN_142c03eb0);
}
}   // namespace f4m_142b3fc40

// @f4 0x142b3fc50
namespace f4m_142b3fc50 {
extern float DAT_146594fe4;
extern float DAT_142c494e8;
extern float DAT_146594ff0;

void FUN_142b3fc50()
{
	DAT_146594ff0 = DAT_142c494e8 * DAT_146594fe4;
}
}   // namespace f4m_142b3fc50

// @f4 0x142b3fc70
namespace f4m_142b3fc70 {
extern float DAT_1438ad06c;
extern float DAT_146594fe4;

void FUN_142b3fc70()
{
    DAT_146594fe4 = DAT_1438ad06c;
}
}   // namespace f4m_142b3fc70

// @f4 0x142b3fc90
namespace f4m_142b3fc90 {
extern float DAT_142c48d60;
extern float DAT_1438ad074;
extern float DAT_146594fe0;

void FUN_142b3fc90()
{
	DAT_146594fe0 = DAT_142c48d60 / DAT_1438ad074;
}
}   // namespace f4m_142b3fc90

// @f4 0x142b3fcb0
namespace f4m_142b3fcb0 {
extern float DAT_146594ff0;
extern float DAT_146594ff4;

void FUN_142b3fcb0()
{
    DAT_146594ff4 = DAT_146594ff0;
}
}   // namespace f4m_142b3fcb0

// @f4 0x142b3fcd0
namespace f4m_142b3fcd0 {
extern float DAT_146594fe4;
extern float DAT_146594fe8;

void FUN_142b3fcd0()
{
    DAT_146594fe8 = DAT_146594fe4;
}
}   // namespace f4m_142b3fcd0

// @f4 0x142b3fcf0
namespace f4m_142b3fcf0 {
extern float DAT_146594fe4;
extern float DAT_146594fec;

void FUN_142b3fcf0()
{
    DAT_146594fec = DAT_146594fe4;
}
}   // namespace f4m_142b3fcf0

// @f4 0x142b3fd10
namespace f4m_142b3fd10 {
extern float DAT_146594fe0;
extern float DAT_146595010;
extern float DAT_146595014;
extern float DAT_146595018;

void FUN_142b3fd10()
{
	DAT_146595010 = DAT_146594fe0;
	DAT_146595014 = DAT_146594fe0;
	DAT_146595018 = DAT_146594fe0;
}
}   // namespace f4m_142b3fd10

// @f4 0x142b3fd40
namespace f4m_142b3fd40 {
extern float DAT_1438ad074;
extern float DAT_146595000;
extern float DAT_146595004;
extern float DAT_146595008;

void FUN_142b3fd40()
{
	DAT_146595000 = DAT_1438ad074;
	DAT_146595004 = DAT_1438ad074;
	DAT_146595008 = DAT_1438ad074;
}
}   // namespace f4m_142b3fd40

// @f4 0x142b3fd70
namespace f4m_142b3fd70 {
void DAT_142c03ed0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2c8 is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category_142b3fd70()
{
    return FUN_142936bcc(DAT_142c03ed0);
}
}   // namespace f4m_142b3fd70

// @f4 0x142b3fd80
namespace f4m_142b3fd80 {
void DAT_142c03ee0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_1436dddb8 is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category_142b3fd80()
{
    return FUN_142936bcc(DAT_142c03ee0);
}
}   // namespace f4m_142b3fd80

// @f4 0x142b3fd90
namespace f4m_142b3fd90 {
void DAT_142c03ef0();
int FUN_142936bcc(void (*fn)());

// src: RTTI (the destroyed object DAT_14378a2d0 is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category_142b3fd90()
{
    return FUN_142936bcc(DAT_142c03ef0);
}
}   // namespace f4m_142b3fd90

// @f4 0x142b3fda0
namespace f4m_142b3fda0 {
extern std::locale::id DAT_145a73890;
extern std::locale::id DAT_145a73898;

typedef void (*InitIdFn)(std::locale::id*, unsigned __int64);
extern InitIdFn DAT_142c17798;

void FUN_142b3fda0()
{
    DAT_142c17798(&DAT_145a73890, 0);
}

void FUN_142b3fda0_alt()
{
    DAT_142c17798(&DAT_145a73898, 0);
}
}   // namespace f4m_142b3fda0

// @f4 0x142b3fdc0
namespace f4m_142b3fdc0 {
extern float DAT_14659508c;
extern float DAT_142c52e94;
extern float DAT_146595050;

void FUN_142b3fdc0()
{
	DAT_146595050 = DAT_142c52e94 * DAT_14659508c;
}
}   // namespace f4m_142b3fdc0

// @f4 0x142b3fde0
namespace f4m_142b3fde0 {
extern float DAT_14659508c;
extern float DAT_142c5617c;
extern float DAT_146595034;

void FUN_142b3fde0()
{
	DAT_146595034 = DAT_142c5617c * DAT_14659508c;
}
}   // namespace f4m_142b3fde0

// @f4 0x142b3fe00
namespace f4m_142b3fe00 {
extern float DAT_14659508c;
extern float DAT_142d39f80;
extern float DAT_146595068;

void FUN_142b3fe00()
{
	DAT_146595068 = DAT_142d39f80 * DAT_14659508c;
}
}   // namespace f4m_142b3fe00

// @f4 0x142b3fe20
namespace f4m_142b3fe20 {
extern float DAT_14659508c;
extern float DAT_142d2bb88;
extern float DAT_14659506c;

void FUN_142b3fe20()
{
	DAT_14659506c = DAT_142d2bb88 * DAT_14659508c;
}
}   // namespace f4m_142b3fe20

// @f4 0x142b3fe40
namespace f4m_142b3fe40 {
extern float DAT_14659508c;
extern float DAT_142c494e8;
extern float DAT_146595044;

void FUN_142b3fe40()
{
	DAT_146595044 = DAT_142c494e8 * DAT_14659508c;
}
}   // namespace f4m_142b3fe40

// @f4 0x142b3fe60
namespace f4m_142b3fe60 {
extern float DAT_14659508c;
extern float DAT_142c54434;
extern float DAT_146595048;

void FUN_142b3fe60()
{
	DAT_146595048 = DAT_142c54434 * DAT_14659508c;
}
}   // namespace f4m_142b3fe60

// @f4 0x142b3fe80
namespace f4m_142b3fe80 {
extern float DAT_1438ad140;
extern float DAT_14659508c;

void FUN_142b3fe80()
{
    DAT_14659508c = DAT_1438ad140;
}
}   // namespace f4m_142b3fe80

// @f4 0x142b3fea0
namespace f4m_142b3fea0 {
extern float DAT_14659508c;
extern float DAT_142c97380;
extern float DAT_14659504c;

void FUN_142b3fea0()
{
	DAT_14659504c = DAT_142c97380 * DAT_14659508c;
}
}   // namespace f4m_142b3fea0

// @f4 0x142b3fec0
namespace f4m_142b3fec0 {
extern float DAT_14659508c;
extern float DAT_142c6756c;
extern float DAT_14659502c;

void FUN_142b3fec0()
{
	DAT_14659502c = DAT_142c6756c * DAT_14659508c;
}
}   // namespace f4m_142b3fec0

// @f4 0x142b3fee0
namespace f4m_142b3fee0 {
extern float DAT_14659508c;
extern float DAT_142c66a6c;
extern float DAT_146595060;

void FUN_142b3fee0()
{
	DAT_146595060 = DAT_142c66a6c * DAT_14659508c;
}
}   // namespace f4m_142b3fee0

// @f4 0x142b3ff00
namespace f4m_142b3ff00 {
extern float DAT_14659508c;
extern float DAT_142c9737c;
extern float DAT_146595038;

void FUN_142b3ff00()
{
	DAT_146595038 = DAT_142c9737c * DAT_14659508c;
}
}   // namespace f4m_142b3ff00

// @f4 0x142b3ff20
namespace f4m_142b3ff20 {
extern float DAT_14659508c;
extern float DAT_142c4b1b8;
extern float DAT_146595030;

void FUN_142b3ff20()
{
	DAT_146595030 = DAT_142c4b1b8 * DAT_14659508c;
}
}   // namespace f4m_142b3ff20

// @f4 0x142b3ff40
namespace f4m_142b3ff40 {
extern float DAT_14659508c;
extern float DAT_142c4b1c0;
extern float DAT_146595040;

void FUN_142b3ff40()
{
	DAT_146595040 = DAT_142c4b1c0 * DAT_14659508c;
}
}   // namespace f4m_142b3ff40

// @f4 0x142b3ff60
namespace f4m_142b3ff60 {
extern float DAT_14659508c;
extern float DAT_142d2bb84;
extern float DAT_146595064;

void FUN_142b3ff60()
{
	DAT_146595064 = DAT_142d2bb84 * DAT_14659508c;
}
}   // namespace f4m_142b3ff60

// @f4 0x142b3ff80
namespace f4m_142b3ff80 {
extern float DAT_14659508c;
extern float DAT_142c4cd98;
extern float DAT_146595054;

void FUN_142b3ff80()
{
	DAT_146595054 = DAT_142c4cd98 * DAT_14659508c;
}
}   // namespace f4m_142b3ff80

// @f4 0x142b3fff0
namespace f4m_142b3fff0 {
extern float DAT_146595090;
extern float DAT_142c494e8;
extern float DAT_14659509c;

void FUN_142b3fff0()
{
	DAT_14659509c = DAT_142c494e8 * DAT_146595090;
}
}   // namespace f4m_142b3fff0
