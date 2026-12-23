// src/f4staging/f4blk_142af0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <stdlib.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142af7030
namespace f4m_142af7030 {
extern float DAT_146542b4c;
extern float DAT_146542b84;

void FUN_142af7030()
{
    DAT_146542b4c = DAT_146542b84 * 1e+01f;
}
}   // namespace f4m_142af7030

// @f4 0x142af7050
namespace f4m_142af7050 {
extern float DAT_146542b34;
extern float DAT_146542b84;

void FUN_142af7050()
{
    DAT_146542b34 = DAT_146542b84 * 1.2e+02f;
}
}   // namespace f4m_142af7050

// @f4 0x142af7070
namespace f4m_142af7070 {
extern float DAT_146542b60;
extern float DAT_146542b84;

void FUN_142af7070()
{
    DAT_146542b60 = DAT_146542b84 * 135.0f;
}
}   // namespace f4m_142af7070

// @f4 0x142af7090
namespace f4m_142af7090 {
extern float DAT_146542b64;
extern float DAT_146542b84;

void FUN_142af7090()
{
    DAT_146542b64 = DAT_146542b84 * 1.5e+02f;
}
}   // namespace f4m_142af7090

// @f4 0x142af70b0
namespace f4m_142af70b0 {
extern float DAT_146542b40;
extern float DAT_146542b84;

void FUN_142af70b0()
{
    DAT_146542b40 = DAT_146542b84 * 15.0f;
}
}   // namespace f4m_142af70b0

// @f4 0x142af70d0
namespace f4m_142af70d0 {
extern float DAT_146542b84;
extern float DAT_142c54434;
extern float DAT_146542b44;

// Scales the stored value by the constant factor.
void FUN_142af70d0()
{
    DAT_146542b44 = DAT_142c54434 * DAT_146542b84;
}
}   // namespace f4m_142af70d0

// @f4 0x142af70f0
namespace f4m_142af70f0 {
extern float DAT_143850d2c;
extern float DAT_146542b84;

void FUN_142af70f0()
{
    DAT_146542b84 = DAT_143850d2c;
}
}   // namespace f4m_142af70f0

// @f4 0x142af7110
namespace f4m_142af7110 {
extern float DAT_146542b48;
extern float DAT_146542b84;

void FUN_142af7110()
{
    DAT_146542b48 = DAT_146542b84 * 2.7e+02f;
}
}   // namespace f4m_142af7110

// @f4 0x142af7130
namespace f4m_142af7130 {
extern float DAT_146542b2c;
extern float DAT_146542b84;

void FUN_142af7130()
{
    DAT_146542b2c = DAT_146542b84 * 3e+01f;
}
}   // namespace f4m_142af7130

// @f4 0x142af7150
namespace f4m_142af7150 {
extern float DAT_146542b58;
extern float DAT_146542b84;

void FUN_142af7150()
{
    DAT_146542b58 = DAT_146542b84 * 3.6e+02f;
}
}   // namespace f4m_142af7150

// @f4 0x142af7170
namespace f4m_142af7170 {
extern float DAT_146542b38;
extern float DAT_146542b84;

void FUN_142af7170()
{
    DAT_146542b38 = DAT_146542b84 * 45.0f;
}
}   // namespace f4m_142af7170

// @f4 0x142af7190
namespace f4m_142af7190 {
extern float DAT_146542b30;
extern float DAT_146542b84;

void FUN_142af7190()
{
    DAT_146542b30 = DAT_146542b84 * 5.0f;
}
}   // namespace f4m_142af7190

// @f4 0x142af71b0
namespace f4m_142af71b0 {
extern float DAT_146542b3c;
extern float DAT_146542b84;

void FUN_142af71b0()
{
    DAT_146542b3c = DAT_146542b84 * 6e+01f;
}
}   // namespace f4m_142af71b0

// @f4 0x142af71d0
namespace f4m_142af71d0 {
extern float DAT_146542b5c;
extern float DAT_146542b84;

void FUN_142af71d0()
{
    DAT_146542b5c = DAT_146542b84 * 75.0f;
}
}   // namespace f4m_142af71d0

// @f4 0x142af71f0
namespace f4m_142af71f0 {
extern float DAT_146542b50;
extern float DAT_146542b84;

void FUN_142af71f0()
{
    DAT_146542b50 = DAT_146542b84 * 9e+01f;
}
}   // namespace f4m_142af71f0

// @f4 0x142af7210
namespace f4m_142af7210 {
// src: placeholder name FUN_142af7210 (dynamic initializer for 'iMaxNumberOfCopiesPerFrame', PC_PDB_2019 0x142af7210)

extern SettingT<INISettingCollection> DAT_143851a48;
extern void FUN_142bff900();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&DAT_143851a48);
    }
};

int FUN_142af7210()
{
    reinterpret_cast<SettingInit &>(DAT_143851a48).SettingInit::SettingInit();
    return atexit(FUN_142bff900);
}
}   // namespace f4m_142af7210

// @f4 0x142af7280
namespace f4m_142af7280 {
void FUN_142bff950();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af7280()
{
    FUN_142936bcc(FUN_142bff950);
}
}   // namespace f4m_142af7280

// @f4 0x142af7290
namespace f4m_142af7290 {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name FUN_142af7290 (dynamic initializer for 'iMaxAnisotropy', PC_PDB_2019 0x142af7290)

extern SettingT<INIPrefSettingCollection> DAT_143851c40;
extern void FUN_142bff960();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~ContextScope() { DAT_146a8c9c0 = previous; }
};

int FUN_142af7290()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&DAT_143851c40);
        }
    };
    reinterpret_cast<SettingInit &>(DAT_143851c40).SettingInit::SettingInit();
    return atexit(FUN_142bff960);
}
}   // namespace f4m_142af7290

// @f4 0x142af7300
namespace f4m_142af7300 {
class BSFixedString;

extern BSFixedString DAT_146542bd8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bff9b0();

// src: The initializer's string literal supplies the name.
void InitializeChildOriginFixedString()
{
    FUN_141b41d40(&DAT_146542bd8, "ChildOrigin");
    FUN_142936bcc(FUN_142bff9b0);
}
}   // namespace f4m_142af7300

// @f4 0x142af7330
namespace f4m_142af7330 {
class BSFixedString;

extern BSFixedString DAT_146542ba8;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bff9c0();

// src: The initializer's string literal supplies the name.
void InitializeCPTFixedString()
{
    FUN_141b41d40(&DAT_146542ba8, "CPT");
    FUN_142936bcc(FUN_142bff9c0);
}
}   // namespace f4m_142af7330

// @f4 0x142af7360
namespace f4m_142af7360 {
class BSFixedString;

extern BSFixedString DAT_146542bc0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bff9d0();

// src: The initializer's string literal supplies the name.
void InitializeCPAFixedString()
{
    FUN_141b41d40(&DAT_146542bc0, "CPA");
    FUN_142936bcc(FUN_142bff9d0);
}
}   // namespace f4m_142af7360

// @f4 0x142af7390
namespace f4m_142af7390 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146542bc8;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::ChildOrigin type by name.  src: STRING "BSConnectPoint::ChildOrigin"
void FUN_142af7390()
{
    FUN_141ba6400(&DAT_146542bc8, "BSConnectPoint::ChildOrigin", &DAT_145c08e90);
}
}   // namespace f4m_142af7390

// @f4 0x142af73b0
namespace f4m_142af73b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146542b98;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::Children type by name.  src: STRING "BSConnectPoint::Children"
void FUN_142af73b0()
{
    FUN_141ba6400(&DAT_146542b98, "BSConnectPoint::Children", &DAT_145c08e90);
}
}   // namespace f4m_142af73b0

// @f4 0x142af73d0
namespace f4m_142af73d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146542bb0;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSConnectPoint::Parents type by name.  src: STRING "BSConnectPoint::Parents"
void FUN_142af73d0()
{
    FUN_141ba6400(&DAT_146542bb0, "BSConnectPoint::Parents", &DAT_145c08e90);
}
}   // namespace f4m_142af73d0

// @f4 0x142af73f0
namespace f4m_142af73f0 {
extern unsigned char DAT_146542c88[];
extern unsigned char DAT_142bff9e0[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void FUN_142936bcc(void (*)());

void FUN_142af73f0()
{
    InitializeCriticalSection(&DAT_146542c88);
    FUN_142936bcc((void (*)())&DAT_142bff9e0);
}
}   // namespace f4m_142af73f0

// @f4 0x142af7420
namespace f4m_142af7420 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.


int FUN_142936bcc(void* destructor);

extern unsigned char DAT_142bff9f0[];
extern HANDLE DAT_146542cb0;

void FUN_142af7420()
{
    DAT_146542cb0 = CreateSemaphoreA(NULL, 0, 0x40000000, NULL);
    FUN_142936bcc(DAT_142bff9f0);
}
}   // namespace f4m_142af7420

// @f4 0x142af7450
namespace f4m_142af7450 {
extern unsigned char DAT_146542cb8[];
extern unsigned char DAT_146542cc8[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bffa00();

void FUN_142af7450()
{
    FUN_141b10fd0(DAT_146542cb8);
    FUN_141b10d00(DAT_146542cc8);
    FUN_142936bcc(FUN_142bffa00);
}
}   // namespace f4m_142af7450

// @f4 0x142af7480
namespace f4m_142af7480 {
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
extern Setting DAT_143851f10;   // INISetting "bFindContactPointsOnAdd:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bffac0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFindContactPointsOnAdd:HAVOK": registers it with the INISettingCollection.
// src: STRING "bFindContactPointsOnAdd:HAVOK" (the key of the setting at DAT_143851f10)
void InitINISetting_bFindContactPointsOnAdd_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143851f10);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bffac0);
}
}   // namespace f4m_142af7480

// @f4 0x142af74e0
namespace f4m_142af74e0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146542c58;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkWorld type by name.  src: STRING "bhkWorld"
void FUN_142af74e0()
{
    FUN_141ba6400(&DAT_146542c58, "bhkWorld", &DAT_145c08e80);
}
}   // namespace f4m_142af74e0

// @f4 0x142af7500
namespace f4m_142af7500 {
void FUN_142bffb00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af7500()
{
    FUN_142936bcc(FUN_142bffb00);
}
}   // namespace f4m_142af7500

// @f4 0x142af7510
namespace f4m_142af7510 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
int FUN_142936bcc(void (*function)());
void FUN_142bffb60();

extern BSTArrayHeapAllocator DAT_146542cd0;
extern BSTArrayBase DAT_146542ce0;

// Constructs the global array at startup and registers its destructor.
void FUN_142af7510()
{
    FUN_141b10fd0(&DAT_146542cd0);
    FUN_141b10d00(&DAT_146542ce0);
    FUN_142936bcc(FUN_142bffb60);
}
}   // namespace f4m_142af7510

// @f4 0x142af7540
namespace f4m_142af7540 {
extern unsigned char DAT_146542c70[];
extern unsigned char DAT_146542c80[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bffbd0();

void FUN_142af7540()
{
    FUN_141b10fd0(DAT_146542c70);
    FUN_141b10d00(DAT_146542c80);
    FUN_142936bcc(FUN_142bffbd0);
}
}   // namespace f4m_142af7540

// @f4 0x142af7570
namespace f4m_142af7570 {
extern uint32_t DAT_146542cec;

void FUN_142af7570()
{
    DAT_146542cec = 0;
}
}   // namespace f4m_142af7570

// @f4 0x142af7580
namespace f4m_142af7580 {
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
extern Setting DAT_143851f58;   // INISetting "bDebugMultithreaded:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bffcb0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDebugMultithreaded:HAVOK": registers it with the INISettingCollection.
// src: STRING "bDebugMultithreaded:HAVOK" (the key of the setting at DAT_143851f58)
void InitINISetting_bDebugMultithreaded_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143851f58);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bffcb0);
}
}   // namespace f4m_142af7580

// @f4 0x142af75e0
namespace f4m_142af75e0 {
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
extern Setting DAT_143851f88;   // INISetting "bEnableContactCaching:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bffcf0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bEnableContactCaching:HAVOK": registers it with the INISettingCollection.
// src: STRING "bEnableContactCaching:HAVOK" (the key of the setting at DAT_143851f88)
void InitINISetting_bEnableContactCaching_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143851f88);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bffcf0);
}
}   // namespace f4m_142af75e0

// @f4 0x142af7640
namespace f4m_142af7640 {
extern unsigned DAT_1467347b4;                        // _tls_index
extern unsigned __int64 DAT_145edb528;                // game-settings collection pointer
extern unsigned char DAT_143851f40[];                 // bEnableThreadSafetyChecks setting
extern "C" __declspec(thread) int DAT_146a8c9c0;      // dynamic-initialization guard

void FUN_140024120();                    // initialize the game-settings collection
__int64 FUN_142936bcc(__int64);          // register an atexit callback
void FUN_142bffd30();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

// Registers the thread-safety-checks setting with the game-settings collection. // src: PDB 1.10.155
__int64 FUN_142af7640()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();

    void* collection = (void*)DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_143851f40);

    DAT_146a8c9c0 = savedGuard;

    return FUN_142936bcc((__int64)FUN_142bffd30);
}
}   // namespace f4m_142af7640

// @f4 0x142af76a0
namespace f4m_142af76a0 {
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
extern Setting DAT_143851f70;   // INISetting "bUseWorldLock:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bffd70();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseWorldLock:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseWorldLock:HAVOK" (the key of the setting at DAT_143851f70)
void InitINISetting_bUseWorldLock_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143851f70);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bffd70);
}
}   // namespace f4m_142af76a0

// @f4 0x142af7700
namespace f4m_142af7700 {
extern float DAT_143851f00;
extern float DAT_146542c50;

void FUN_142af7700()
{
    DAT_146542c50 = 1.0f / DAT_143851f00;
}
}   // namespace f4m_142af7700

// @f4 0x142af7870
namespace f4m_142af7870 {
void FUN_142bffe70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af7870()
{
    FUN_142936bcc(FUN_142bffe70);
}
}   // namespace f4m_142af7870

// @f4 0x142af7880
namespace f4m_142af7880 {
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
extern Setting DAT_143851fb0;   // INISetting "uNumSimSettleSteps:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bffed0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uNumSimSettleSteps:Cloth": registers it with the INISettingCollection.
// src: STRING "uNumSimSettleSteps:Cloth" (the key of the setting at DAT_143851fb0)
void InitINISetting_uNumSimSettleSteps_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143851fb0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bffed0);
}
}   // namespace f4m_142af7880

// @f4 0x142af78e0
namespace f4m_142af78e0 {
extern float DAT_146542c50;
extern float DAT_146542cf0;
extern float DAT_146542cf4;
extern float DAT_146542cf8;

void FUN_142af78e0()
{
	DAT_146542cf0 = DAT_146542c50;
	DAT_146542cf4 = DAT_146542c50;
	DAT_146542cf8 = DAT_146542c50;
}
}   // namespace f4m_142af78e0

// @f4 0x142af7910
namespace f4m_142af7910 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146543d30;
extern TypeInfo DAT_146543d10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObject type by name.  src: STRING "bhkNPCollisionObject"
void FUN_142af7910()
{
    FUN_141ba6400(&DAT_146543d30, "bhkNPCollisionObject", &DAT_146543d10);
}
}   // namespace f4m_142af7910

// @f4 0x142af7930
namespace f4m_142af7930 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146543d10;
extern TypeInfo DAT_146736290;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObjectBase type by name.  src: STRING "bhkNPCollisionObjectBase"
void FUN_142af7930()
{
    FUN_141ba6400(&DAT_146543d10, "bhkNPCollisionObjectBase", &DAT_146736290);
}
}   // namespace f4m_142af7930

// @f4 0x142af7950
namespace f4m_142af7950 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146543d40;
extern TypeInfo DAT_146543d30;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionObjectUnlinked type by name.  src: STRING "bhkNPCollisionObjectUnlinked"
void FUN_142af7950()
{
    FUN_141ba6400(&DAT_146543d40, "bhkNPCollisionObjectUnlinked", &DAT_146543d30);
}
}   // namespace f4m_142af7950

// @f4 0x142af7970
namespace f4m_142af7970 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146543d20;
extern TypeInfo DAT_146543d10;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkNPCollisionProxyObject type by name.  src: STRING "bhkNPCollisionProxyObject"
void FUN_142af7970()
{
    FUN_141ba6400(&DAT_146543d20, "bhkNPCollisionProxyObject", &DAT_146543d10);
}
}   // namespace f4m_142af7970

// @f4 0x142af7990
namespace f4m_142af7990 {
extern float DAT_143852c28;
extern float DAT_146543d0c;

void FUN_142af7990()
{
    DAT_146543d0c = 1.0f / DAT_143852c28;
}
}   // namespace f4m_142af7990

// @f4 0x142af79b0
namespace f4m_142af79b0 {
extern float DAT_146543d0c;
extern float DAT_146543d60;
extern float DAT_146543d64;
extern float DAT_146543d68;

void FUN_142af79b0()
{
	DAT_146543d60 = DAT_146543d0c;
	DAT_146543d64 = DAT_146543d0c;
	DAT_146543d68 = DAT_146543d0c;
}
}   // namespace f4m_142af79b0

// @f4 0x142af79e0
namespace f4m_142af79e0 {
extern float DAT_143852c28;
extern float DAT_146543d50;
extern float DAT_146543d54;
extern float DAT_146543d58;

void FUN_142af79e0()
{
	DAT_146543d50 = DAT_143852c28;
	DAT_146543d54 = DAT_143852c28;
	DAT_146543d58 = DAT_143852c28;
}
}   // namespace f4m_142af79e0

// @f4 0x142af7a10
namespace f4m_142af7a10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146543d78;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkPhysicsSystem type by name.  src: STRING "bhkPhysicsSystem"
void FUN_142af7a10()
{
    FUN_141ba6400(&DAT_146543d78, "bhkPhysicsSystem", &DAT_145c08e80);
}
}   // namespace f4m_142af7a10

// @f4 0x142af7a30
namespace f4m_142af7a30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146543d88;
extern TypeInfo DAT_146543d78;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkRagdollSystem type by name.  src: STRING "bhkRagdollSystem"
void FUN_142af7a30()
{
    FUN_141ba6400(&DAT_146543d88, "bhkRagdollSystem", &DAT_146543d78);
}
}   // namespace f4m_142af7a30

// @f4 0x142af7a50
namespace f4m_142af7a50 {
extern float DAT_143852d44;
extern float DAT_146543d70;

// Derives one global setting from another at startup.
void FUN_142af7a50()
{
    DAT_146543d70 = 1.0f / DAT_143852d44;
}
}   // namespace f4m_142af7a50

// @f4 0x142af7a70
namespace f4m_142af7a70 {
extern float DAT_146543d70;
extern float DAT_146543da0;
extern float DAT_146543da4;
extern float DAT_146543da8;

void FUN_142af7a70()
{
	DAT_146543da0 = DAT_146543d70;
	DAT_146543da4 = DAT_146543d70;
	DAT_146543da8 = DAT_146543d70;
}
}   // namespace f4m_142af7a70

// @f4 0x142af7aa0
namespace f4m_142af7aa0 {
class BSFixedString;

extern BSFixedString DAT_146543dc0;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142bfff10();

// src: The initializer's string literal supplies the name.
void InitializeNPCFixedString()
{
    FUN_141b41d40(&DAT_146543dc0, "NPC");
    FUN_142936bcc(FUN_142bfff10);
}
}   // namespace f4m_142af7aa0

// @f4 0x142af7ad0
namespace f4m_142af7ad0 {
extern float DAT_1438531fc;
extern float DAT_146543db8;

// Derives one global setting from another at startup.
void FUN_142af7ad0()
{
    DAT_146543db8 = 1.0f / DAT_1438531fc;
}
}   // namespace f4m_142af7ad0

// @f4 0x142af7af0
namespace f4m_142af7af0 {
extern float DAT_146543db8;
extern float DAT_146543dd0;
extern float DAT_146543dd4;
extern float DAT_146543dd8;

void FUN_142af7af0()
{
    const float initialValue = DAT_146543db8;
    DAT_146543dd0 = initialValue;
    DAT_146543dd4 = initialValue;
    DAT_146543dd8 = initialValue;
}
}   // namespace f4m_142af7af0

// @f4 0x142af7b20
namespace f4m_142af7b20 {
extern __m128 DAT_142d41200;
extern __m128 DAT_146543e30;

// src: REASONED; Copies the static scalar value.
void FUN_142af7b20() {
    DAT_146543e30 = DAT_142d41200;
}
}   // namespace f4m_142af7b20

// @f4 0x142af7b30
namespace f4m_142af7b30 {
extern __m128 DAT_142c66a90;
extern __m128 DAT_146543e20;

// src: REASONED; Copies the static scalar value.
void FUN_142af7b30() {
    DAT_146543e20 = DAT_142c66a90;
}
}   // namespace f4m_142af7b30

// @f4 0x142af7b40
namespace f4m_142af7b40 {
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
extern Setting DAT_1438532e8;   // INISetting "bUseCharacterRB:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142bfff20();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCharacterRB:HAVOK": registers it with the INISettingCollection.
// src: STRING "bUseCharacterRB:HAVOK" (the key of the setting at DAT_1438532e8)
void InitINISetting_bUseCharacterRB_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438532e8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142bfff20);
}
}   // namespace f4m_142af7b40

// @f4 0x142af7c10
namespace f4m_142af7c10 {
void FUN_142bfffa0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142af7c10()
{
    FUN_142936bcc(FUN_142bfffa0);
}
}   // namespace f4m_142af7c10

// @f4 0x142af7c20
namespace f4m_142af7c20 {
extern __m128 DAT_142dd1ef0;
extern __m128 DAT_146543e00;

// src: REASONED; Copies the static scalar value.
void FUN_142af7c20() {
    DAT_146543e00 = DAT_142dd1ef0;
}
}   // namespace f4m_142af7c20

// @f4 0x142af7c30
namespace f4m_142af7c30 {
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
extern Setting DAT_143853300;   // INISetting "bAllowCharacterBumper:HAVOK"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00010();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAllowCharacterBumper:HAVOK": registers it with the INISettingCollection.
// src: STRING "bAllowCharacterBumper:HAVOK" (the key of the setting at DAT_143853300)
void InitINISetting_bAllowCharacterBumper_HAVOK()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143853300);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00010);
}
}   // namespace f4m_142af7c30

// @f4 0x142af7c90
namespace f4m_142af7c90 {
extern float DAT_1438532c8;
extern float DAT_146543df4;

// Derives one global setting from another at startup.
void FUN_142af7c90()
{
    DAT_146543df4 = 1.0f / DAT_1438532c8;
}
}   // namespace f4m_142af7c90

// @f4 0x142af7cb0
namespace f4m_142af7cb0 {
extern float DAT_146543df4;
extern float DAT_146543df8;

// Derives one global setting from another at startup.
void FUN_142af7cb0()
{
    DAT_146543df8 = DAT_146543df4 * 32.0f;
}
}   // namespace f4m_142af7cb0

// @f4 0x142af7e20
namespace f4m_142af7e20 {
extern float DAT_146543df4;
extern float DAT_146543e50;
extern float DAT_146543e54;
extern float DAT_146543e58;

void FUN_142af7e20()
{
	DAT_146543e50 = DAT_146543df4;
	DAT_146543e54 = DAT_146543df4;
	DAT_146543e58 = DAT_146543df4;
}
}   // namespace f4m_142af7e20

// @f4 0x142af7e50
namespace f4m_142af7e50 {
extern float DAT_1438532c8;
extern float DAT_146543e40;
extern float DAT_146543e44;
extern float DAT_146543e48;

void FUN_142af7e50()
{
	DAT_146543e40 = DAT_1438532c8;
	DAT_146543e44 = DAT_1438532c8;
	DAT_146543e48 = DAT_1438532c8;
}
}   // namespace f4m_142af7e50

// @f4 0x142af7e80
namespace f4m_142af7e80 {
extern float DAT_1438537c8;
extern float DAT_1465441e0;

// Derives one global setting from another at startup.
void FUN_142af7e80()
{
    DAT_1465441e0 = 1.0f / DAT_1438537c8;
}
}   // namespace f4m_142af7e80

// @f4 0x142af7ea0
namespace f4m_142af7ea0 {
extern float DAT_1465441e0;
extern float DAT_1465441f0;
extern float DAT_1465441f4;
extern float DAT_1465441f8;

void FUN_142af7ea0()
{
	DAT_1465441f0 = DAT_1465441e0;
	DAT_1465441f4 = DAT_1465441e0;
	DAT_1465441f8 = DAT_1465441e0;
}
}   // namespace f4m_142af7ea0

// @f4 0x142af7ed0
namespace f4m_142af7ed0 {
class BSFixedString;

extern BSFixedString DAT_146544208;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c00110();

// src: The initializer's string literal supplies the name.
void InitializeCEDFixedString()
{
    FUN_141b41d40(&DAT_146544208, "CED");
    FUN_142936bcc(FUN_142c00110);
}
}   // namespace f4m_142af7ed0

// @f4 0x142af7f00
namespace f4m_142af7f00 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146544210;
extern TypeInfo DAT_145c08e90;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSClothExtraData type by name.  src: STRING "BSClothExtraData"
void FUN_142af7f00()
{
    FUN_141ba6400(&DAT_146544210, "BSClothExtraData", &DAT_145c08e90);
}
}   // namespace f4m_142af7f00

// @f4 0x142af7f20
namespace f4m_142af7f20 {
extern float DAT_1438537d0;
extern float DAT_146544200;

// Derives one global setting from another at startup.
void FUN_142af7f20()
{
    DAT_146544200 = 1.0f / DAT_1438537d0;
}
}   // namespace f4m_142af7f20

// @f4 0x142af7f40
namespace f4m_142af7f40 {
extern float DAT_146544200;
extern float DAT_146544220;
extern float DAT_146544224;
extern float DAT_146544228;

void FUN_142af7f40()
{
	DAT_146544220 = DAT_146544200;
	DAT_146544224 = DAT_146544200;
	DAT_146544228 = DAT_146544200;
}
}   // namespace f4m_142af7f40

// @f4 0x142af7f70
namespace f4m_142af7f70 {
class BSFixedString;

extern BSFixedString DAT_146544230;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c00120();

// src: The initializer's string literal supplies the name.
void InitializeCachedGeomNameFixedString()
{
    FUN_141b41d40(&DAT_146544230, "CachedGeomName");
    FUN_142936bcc(FUN_142c00120);
}
}   // namespace f4m_142af7f70

// @f4 0x142af7fa0
namespace f4m_142af7fa0 {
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
extern Setting DAT_143853858;   // INISetting "bAnimClothLOD:Cloth"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00130();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAnimClothLOD:Cloth": registers it with the INISettingCollection.
// src: STRING "bAnimClothLOD:Cloth" (the key of the setting at DAT_143853858)
void InitINISetting_bAnimClothLOD_Cloth()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143853858);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00130);
}
}   // namespace f4m_142af7fa0
