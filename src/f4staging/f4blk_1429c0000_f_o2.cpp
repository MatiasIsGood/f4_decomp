// src/f4staging/f4blk_1429c0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429cf000
namespace f4m_1429cf000 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb328[];
void FUN_1400240b0();
void FUN_142b6b130();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone03max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone03max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb328);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b130);
}
}   // namespace f4m_1429cf000

// @f4 0x1429cf060
namespace f4m_1429cf060 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb310[];
void FUN_1400240b0();
void FUN_142b6b170();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone03min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone03min() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb310);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b170);
}
}   // namespace f4m_1429cf060

// @f4 0x1429cf0c0
namespace f4m_1429cf0c0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb358[];
void FUN_1400240b0();
void FUN_142b6b1b0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone04max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone04max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb358);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b1b0);
}
}   // namespace f4m_1429cf0c0

// @f4 0x1429cf120
namespace f4m_1429cf120 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb340[];
void FUN_1400240b0();
void FUN_142b6b1f0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone04min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone04min() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb340);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b1f0);
}
}   // namespace f4m_1429cf120

// @f4 0x1429cf180
namespace f4m_1429cf180 {
struct Registration;

struct RegistrationSink
{
    virtual void Remove(Registration* registration);
    virtual void Add(Registration* registration);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern RegistrationSink* DAT_1458e1030;
extern Registration DAT_1436eb388;

void FUN_1400240b0();
void FUN_142b6b230();
void FUN_142936bcc(void (*cleanup)());

struct AllocationContextScope
{
    int32_t* contextSlot;
    int32_t previousContext;

    void Enter(int32_t context)
    {
        contextSlot = &DAT_146a8c9c0;
        previousContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        *contextSlot = previousContext;
    }
};

void FUN_1429cf180()
{
    AllocationContextScope scope;
    scope.Enter(0x63);
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436eb388);
    scope.Leave();
    return FUN_142936bcc(FUN_142b6b230);
}
}   // namespace f4m_1429cf180

// @f4 0x1429cf1e0
namespace f4m_1429cf1e0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb370[];
void FUN_1400240b0();
void FUN_142b6b270();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone05min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone05min() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb370);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b270);
}
}   // namespace f4m_1429cf1e0

// @f4 0x1429cf240
namespace f4m_1429cf240 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb3b8[];
void FUN_1400240b0();
void FUN_142b6b2b0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone06max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone06max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb3b8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b2b0);
}
}   // namespace f4m_1429cf240

// @f4 0x1429cf2a0
namespace f4m_1429cf2a0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb3a0[];
void FUN_1400240b0();
void FUN_142b6b2f0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone06min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone06min() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb3a0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b2f0);
}
}   // namespace f4m_1429cf2a0

// @f4 0x1429cf300
namespace f4m_1429cf300 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb3e8[];
void FUN_1400240b0();
void FUN_142b6b330();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone07max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone07max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb3e8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b330);
}
}   // namespace f4m_1429cf300

// @f4 0x1429cf360
namespace f4m_1429cf360 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb3d0[];
void FUN_1400240b0();
void FUN_142b6b370();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone07min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone07min() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb3d0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b370);
}
}   // namespace f4m_1429cf360

// @f4 0x1429cf3c0
namespace f4m_1429cf3c0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb418[];
void FUN_1400240b0();
void FUN_142b6b3b0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone08max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone08max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb418);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b3b0);
}
}   // namespace f4m_1429cf3c0

// @f4 0x1429cf420
namespace f4m_1429cf420 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb400[];
void FUN_1400240b0();
void FUN_142b6b3f0();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone08min; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone08min() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb400);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b3f0);
}
}   // namespace f4m_1429cf420

// @f4 0x1429cf480
namespace f4m_1429cf480 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436eb448[];
void FUN_1400240b0();
void FUN_142b6b430();
int FUN_142936bcc(void (*callback)());

// src: string uDefaultLevelZone09max; registers the game setting and its exit handler.
int RegisteruDefaultLevelZone09max() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436eb448);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6b430);
}
}   // namespace f4m_1429cf480

// @f4 0x1429cf4e0
namespace f4m_1429cf4e0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // memory context id of the running thread
extern GameSettingCollection* DAT_1458e1030;   // the GameSettingCollection singleton
extern Setting DAT_1436eb430;   // GameSetting "uDefaultLevelZone09min"
void FUN_1400240b0();   // creates the GameSettingCollection singleton on first use
void FUN_142b6b470();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uDefaultLevelZone09min": registers it with the GameSettingCollection.
// src: STRING "uDefaultLevelZone09min" (the key of the setting at DAT_1436eb430)
void InitGameSetting_uDefaultLevelZone09min()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    DAT_1458e1030->Add(&DAT_1436eb430);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6b470);
}
}   // namespace f4m_1429cf4e0

// @f4 0x1429cf540
namespace f4m_1429cf540 {
extern "C" float DAT_1459d979c;
extern "C" float DAT_1459d9810;
extern "C" float DAT_1459d9814;
extern "C" float DAT_1459d9818;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cf540()
{
    float v = DAT_1459d979c;
    DAT_1459d9810 = v;
    DAT_1459d9814 = v;
    DAT_1459d9818 = v;
}
}   // namespace f4m_1429cf540

// @f4 0x1429cf570
namespace f4m_1429cf570 {
extern "C" float DAT_1436eb220;
extern "C" float DAT_1459d9800;
extern "C" float DAT_1459d9804;
extern "C" float DAT_1459d9808;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cf570()
{
    float v = DAT_1436eb220;
    DAT_1459d9800 = v;
    DAT_1459d9804 = v;
    DAT_1459d9808 = v;
}
}   // namespace f4m_1429cf570

// @f4 0x1429cf5a0
namespace f4m_1429cf5a0 {
extern void* DAT_1436eb5a8;
extern void* DAT_142c8b328[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6b4b0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cf5a0()
{
	FUN_140151bd0(0x13, &DAT_1436eb5a8);
	DAT_1436eb5a8 = DAT_142c8b328;
	FUN_142936bcc(FUN_142b6b4b0);
}
}   // namespace f4m_1429cf5a0

// @f4 0x1429cf640
namespace f4m_1429cf640 {
extern unsigned char DAT_1436eb6b0[];
void FUN_140151bd0(unsigned char, void*);
void FUN_142936bcc(void (*)());
void FUN_142b6b530();

void FUN_1429cf640()
{
    FUN_140151bd0(0x64, DAT_1436eb6b0);
    FUN_142936bcc(FUN_142b6b530);
}
}   // namespace f4m_1429cf640

// @f4 0x1429cf6a0
namespace f4m_1429cf6a0 {
extern unsigned char DAT_1459d9858[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cf6a0()
{
	FUN_1414a5bf0(DAT_1459d9858, 0);
}
}   // namespace f4m_1429cf6a0

// @f4 0x1429cf6b0
namespace f4m_1429cf6b0 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6b590();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429cf6b0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6b590);
}
}   // namespace f4m_1429cf6b0

// @f4 0x1429cf6e0
namespace f4m_1429cf6e0 {
extern unsigned char DAT_1438cd028[];
void FUN_141b10910(void*);

void FUN_1429cf6e0()
{
    FUN_141b10910(DAT_1438cd028);
}
}   // namespace f4m_1429cf6e0

// @f4 0x1429cf6f0
namespace f4m_1429cf6f0 {
void FUN_142b6b5f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429cf6f0()
{
    FUN_142936bcc(FUN_142b6b5f0);
}
}   // namespace f4m_1429cf6f0

// @f4 0x1429cf700
namespace f4m_1429cf700 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6b600();

void FUN_1429cf700()
{
    FUN_142936bcc(FUN_142b6b600);
}
}   // namespace f4m_1429cf700

// @f4 0x1429cf710
namespace f4m_1429cf710 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6b610();

void FUN_1429cf710()
{
    FUN_142936bcc(FUN_142b6b610);
}
}   // namespace f4m_1429cf710

// @f4 0x1429cf720
namespace f4m_1429cf720 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6b620();

void FUN_1429cf720()
{
    FUN_142936bcc(FUN_142b6b620);
}
}   // namespace f4m_1429cf720

// @f4 0x1429cf730
namespace f4m_1429cf730 {
void FUN_1404a5bd0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142b6b630();
extern uint64_t DAT_1459d9890;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_1429cf730() {
    FUN_1404a5bd0(&DAT_1459d9890);
    FUN_142936bcc(DAT_142b6b630);
}
}   // namespace f4m_1429cf730

// @f4 0x1429cf750
namespace f4m_1429cf750 {
extern float DAT_1459d9868;
extern float DAT_142c494e8;
extern float DAT_1459d9874;

void FUN_1429cf750()
{
	DAT_1459d9874 = DAT_142c494e8 * DAT_1459d9868;
}
}   // namespace f4m_1429cf750

// @f4 0x1429cf770
namespace f4m_1429cf770 {
extern float DAT_1436eb91c;
extern float DAT_1459d9868;

void FUN_1429cf770()
{
    DAT_1459d9868 = DAT_1436eb91c;
}
}   // namespace f4m_1429cf770

// @f4 0x1429cf790
namespace f4m_1429cf790 {
extern unsigned char DAT_1459d9860[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cf790()
{
	FUN_1414a5bf0(DAT_1459d9860, 0);
}
}   // namespace f4m_1429cf790

// @f4 0x1429cf800
namespace f4m_1429cf800 {
extern float DAT_1436eb950;
extern float DAT_1459d9880;

float FUN_1429cf800()
{
    DAT_1459d9880 = 1.0f / DAT_1436eb950;
    return 1.0f / DAT_1436eb950;
}
}   // namespace f4m_1429cf800

// @f4 0x1429cfac0
namespace f4m_1429cfac0 {
extern float DAT_1459d9874;
extern float DAT_1459d9878;

void FUN_1429cfac0()
{
    DAT_1459d9878 = DAT_1459d9874;
}
}   // namespace f4m_1429cfac0

// @f4 0x1429cfae0
namespace f4m_1429cfae0 {
extern float DAT_1459d9874;
extern float DAT_1459d987c;

void FUN_1429cfae0()
{
    DAT_1459d987c = DAT_1459d9874;
}
}   // namespace f4m_1429cfae0

// @f4 0x1429cfb00
namespace f4m_1429cfb00 {
extern float DAT_1459d9868;
extern float DAT_1459d986c;

void FUN_1429cfb00()
{
    DAT_1459d986c = DAT_1459d9868;
}
}   // namespace f4m_1429cfb00

// @f4 0x1429cfb20
namespace f4m_1429cfb20 {
extern float DAT_1459d9868;
extern float DAT_1459d9870;

void FUN_1429cfb20()
{
    DAT_1459d9870 = DAT_1459d9868;
}
}   // namespace f4m_1429cfb20

// @f4 0x1429cfb40
namespace f4m_1429cfb40 {
extern void* DAT_1436eba00;
extern void* DAT_142c8bc68[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6b800();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfb40()
{
	FUN_140151bd0(0x63, &DAT_1436eba00);
	DAT_1436eba00 = DAT_142c8bc68;
	FUN_142936bcc(FUN_142b6b800);
}
}   // namespace f4m_1429cfb40

// @f4 0x1429cfb70
namespace f4m_1429cfb70 {
extern "C" float DAT_1459d9880;
extern "C" float DAT_1459d99e0;
extern "C" float DAT_1459d99e4;
extern "C" float DAT_1459d99e8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cfb70()
{
    float v = DAT_1459d9880;
    DAT_1459d99e0 = v;
    DAT_1459d99e4 = v;
    DAT_1459d99e8 = v;
}
}   // namespace f4m_1429cfb70

// @f4 0x1429cfba0
namespace f4m_1429cfba0 {
extern "C" float DAT_1436eb950;
extern "C" float DAT_1459d99d0;
extern "C" float DAT_1459d99d4;
extern "C" float DAT_1459d99d8;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429cfba0()
{
    float v = DAT_1436eb950;
    DAT_1459d99d0 = v;
    DAT_1459d99d4 = v;
    DAT_1459d99d8 = v;
}
}   // namespace f4m_1429cfba0

// @f4 0x1429cfbd0
namespace f4m_1429cfbd0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6b830();

void FUN_1429cfbd0()
{
    FUN_142936bcc(FUN_142b6b830);
}
}   // namespace f4m_1429cfbd0

// @f4 0x1429cfbe0
namespace f4m_1429cfbe0 {
extern void* DAT_1436ebaa8;
extern void* DAT_142c8c008[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6b840();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfbe0()
{
	FUN_140151bd0(0x88, &DAT_1436ebaa8);
	DAT_1436ebaa8 = DAT_142c8c008;
	FUN_142936bcc(FUN_142b6b840);
}
}   // namespace f4m_1429cfbe0

// @f4 0x1429cfc10
namespace f4m_1429cfc10 {
extern void* DAT_1436ebb98;
extern void* DAT_142c8c368[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6b870();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfc10()
{
	FUN_140151bd0(0x89, &DAT_1436ebb98);
	DAT_1436ebb98 = DAT_142c8c368;
	FUN_142936bcc(FUN_142b6b870);
}
}   // namespace f4m_1429cfc10

// @f4 0x1429cfc40
namespace f4m_1429cfc40 {
extern void* DAT_1436eee20;
extern void* DAT_142c8f118[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6b990();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfc40()
{
	FUN_140151bd0(0x72, &DAT_1436eee20);
	DAT_1436eee20 = DAT_142c8f118;
	FUN_142936bcc(FUN_142b6b990);
}
}   // namespace f4m_1429cfc40

// @f4 0x1429cfcd0
namespace f4m_1429cfcd0 {
extern void* DAT_1436eeef0;
extern void* DAT_142c8f428[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6ba00();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfcd0()
{
	FUN_140151bd0(0x73, &DAT_1436eeef0);
	DAT_1436eeef0 = DAT_142c8f428;
	FUN_142936bcc(FUN_142b6ba00);
}
}   // namespace f4m_1429cfcd0

// @f4 0x1429cfd70
namespace f4m_1429cfd70 {
class BGSImpactData;

// src: RTTI
struct IFormFactory
{
    virtual void unk00();
};

void FUN_140151bd0(uint8_t formType, IFormFactory* factory); // registers the factory for its form type
void FUN_142b6ba70();                                       // destroys the factory at exit
int  FUN_142936bcc(void (*function)());                     // atexit

// src: RTTI
template <class T, uint32_t FormType, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public IFormFactory
{
public:
    // The registration (FUN_140151bd0) runs before this; the constructor only installs the vtable.
    ConcreteObjectFormFactory() {}
    virtual void unk00();
};

typedef ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6> ImpactDataFactory;

extern ImpactDataFactory DAT_1436eeff0;

// Start-up initialiser: constructs the factory for impact data forms (form type 0x67) and registers its destructor.
int FUN_1429cfd70()
{
    FUN_140151bd0(103, &DAT_1436eeff0);
    DAT_1436eeff0.ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::ConcreteObjectFormFactory();
    return FUN_142936bcc(FUN_142b6ba70);
}
}   // namespace f4m_1429cfd70

// @f4 0x1429cfdd0
namespace f4m_1429cfdd0 {
extern unsigned char DAT_1459d9a58[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429cfdd0()
{
	FUN_1414a5bf0(DAT_1459d9a58, 0);
}
}   // namespace f4m_1429cfdd0

// @f4 0x1429cfde0
namespace f4m_1429cfde0 {
extern void* DAT_1436ef0c8;
extern void* DAT_142c8fb08[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bad0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfde0()
{
	FUN_140151bd0(0x68, &DAT_1436ef0c8);
	DAT_1436ef0c8 = DAT_142c8fb08;
	FUN_142936bcc(FUN_142b6bad0);
}
}   // namespace f4m_1429cfde0

// @f4 0x1429cfe10
namespace f4m_1429cfe10 {
extern void* DAT_1436ef188;
extern void* DAT_142c8fe28[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bb00();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfe10()
{
	FUN_140151bd0(0x5e, &DAT_1436ef188);
	DAT_1436ef188 = DAT_142c8fe28;
	FUN_142936bcc(FUN_142b6bb00);
}
}   // namespace f4m_1429cfe10

// @f4 0x1429cfe50
namespace f4m_1429cfe50 {
extern void* DAT_1436ef230;
extern void* DAT_142c901b8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bb40();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfe50()
{
	FUN_140151bd0(0x82, &DAT_1436ef230);
	DAT_1436ef230 = DAT_142c901b8;
	FUN_142936bcc(FUN_142b6bb40);
}
}   // namespace f4m_1429cfe50

// @f4 0x1429cfe80
namespace f4m_1429cfe80 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_142936bcc(void (*)());
void FUN_142b6bb70();

void FUN_1429cfe80()
{
    FUN_142936bcc(FUN_142b6bb70);
}
}   // namespace f4m_1429cfe80

// @f4 0x1429cfe90
namespace f4m_1429cfe90 {
extern void* DAT_1436ef368;
extern void* DAT_142c904c8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bb80();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfe90()
{
	FUN_140151bd0(0x66, &DAT_1436ef368);
	DAT_1436ef368 = DAT_142c904c8;
	FUN_142936bcc(FUN_142b6bb80);
}
}   // namespace f4m_1429cfe90

// @f4 0x1429cfec0
namespace f4m_1429cfec0 {
extern void* DAT_1436ef428;
extern void* DAT_142c90838[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bbb0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cfec0()
{
	FUN_140151bd0(0xa, &DAT_1436ef428);
	DAT_1436ef428 = DAT_142c90838;
	FUN_142936bcc(FUN_142b6bbb0);
}
}   // namespace f4m_1429cfec0

// @f4 0x1429cffa0
namespace f4m_1429cffa0 {
extern void* DAT_1436ef520;
extern void* DAT_142c90bf8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6bc20();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429cffa0()
{
	FUN_140151bd0(0x6c, &DAT_1436ef520);
	DAT_1436ef520 = DAT_142c90bf8;
	FUN_142936bcc(FUN_142b6bc20);
}
}   // namespace f4m_1429cffa0

// @f4 0x1429cffd0
namespace f4m_1429cffd0 {
extern uint32_t DAT_1459d9a60;
extern void* DAT_1459d9a68;
extern char DAT_142c90d08;
extern char DAT_142c90d28;
extern char DAT_142b6bc60;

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
int FUN_1429cffd0() {
    if (DAT_1459d9a60 == 0) {
        FUN_141b10470(&DAT_1459d9a60, "BGSMusicPaletteTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9a60;
        DAT_1459d9a68 = &DAT_142c90d08;
        void* factory = &DAT_1459d9a68;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(FUN_1404b8250()) + 8);
        uint32_t key;
        FUN_141b107a0(&key, id, 0);
        uint32_t hash = key;
        while (!FUN_1404b7460(registry, registry->table, hash, &id, &factory, &result)) {
            FUN_1404b83a0(registry);
        }
    }
    DAT_1459d9a68 = &DAT_142c90d28;
    return FUN_142936bcc(&DAT_142b6bc60);
}
}   // namespace f4m_1429cffd0
