// src/f4staging/f4blk_1429a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1429a6010
namespace f4m_1429a6010 {
extern float DAT_1458d063c;
extern float DAT_1458d0644;

void FUN_1429a6010()
{
    DAT_1458d0644 = DAT_1458d063c;
}
}   // namespace f4m_1429a6010

// @f4 0x1429a6030
namespace f4m_1429a6030 {
extern float DAT_1458d0630;
extern float DAT_1458d0634;

void FUN_1429a6030()
{
    DAT_1458d0634 = DAT_1458d0630;
}
}   // namespace f4m_1429a6030

// @f4 0x1429a6050
namespace f4m_1429a6050 {
extern float DAT_1458d0630;
extern float DAT_1458d0638;

void FUN_1429a6050()
{
    DAT_1458d0638 = DAT_1458d0630;
}
}   // namespace f4m_1429a6050

// @f4 0x1429a60d0
namespace f4m_1429a60d0 {
extern "C" float DAT_1458d0624;
extern "C" float DAT_1458d0670;
extern "C" float DAT_1458d0674;
extern "C" float DAT_1458d0678;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a60d0()
{
    float v = DAT_1458d0624;
    DAT_1458d0670 = v;
    DAT_1458d0674 = v;
    DAT_1458d0678 = v;
}
}   // namespace f4m_1429a60d0

// @f4 0x1429a6100
namespace f4m_1429a6100 {
extern "C" float DAT_1436d12a8;
extern "C" float DAT_1458d0660;
extern "C" float DAT_1458d0664;
extern "C" float DAT_1458d0668;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a6100()
{
    float v = DAT_1436d12a8;
    DAT_1458d0660 = v;
    DAT_1458d0664 = v;
    DAT_1458d0668 = v;
}
}   // namespace f4m_1429a6100

// @f4 0x1429a6130
namespace f4m_1429a6130 {
extern unsigned char DAT_1438cd038[];
void FUN_142b544a0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a6130() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b544a0);
}
}   // namespace f4m_1429a6130

// @f4 0x1429a6160
namespace f4m_1429a6160 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a6160(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a6160

// @f4 0x1429a6170
namespace f4m_1429a6170 {
extern uint32_t DAT_1458d06fc;

void FUN_1429a6170()
{
    DAT_1458d06fc = 0;
}
}   // namespace f4m_1429a6170

// @f4 0x1429a6180
namespace f4m_1429a6180 {
extern uint32_t DAT_1458d06f4;

void FUN_1429a6180()
{
    DAT_1458d06f4 = 0;
}
}   // namespace f4m_1429a6180

// @f4 0x1429a6190
namespace f4m_1429a6190 {
void DAT_142b54500();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a6190()
{
    return FUN_142936bcc(DAT_142b54500);
}
}   // namespace f4m_1429a6190

// @f4 0x1429a61a0
namespace f4m_1429a61a0 {
void DAT_142b54510();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a61a0()
{
    return FUN_142936bcc(DAT_142b54510);
}
}   // namespace f4m_1429a61a0

// @f4 0x1429a61b0
namespace f4m_1429a61b0 {
void DAT_142b54520();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a61b0()
{
    return FUN_142936bcc(DAT_142b54520);
}
}   // namespace f4m_1429a61b0

// @f4 0x1429a61c0
namespace f4m_1429a61c0 {
void DAT_142b54530();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a61c0()
{
    return FUN_142936bcc(DAT_142b54530);
}
}   // namespace f4m_1429a61c0

// @f4 0x1429a61d0
namespace f4m_1429a61d0 {
void DAT_142b54540();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a61d0()
{
    return FUN_142936bcc(DAT_142b54540);
}
}   // namespace f4m_1429a61d0

// @f4 0x1429a61e0
namespace f4m_1429a61e0 {
void DAT_142b54550();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a61e0()
{
    return FUN_142936bcc(DAT_142b54550);
}
}   // namespace f4m_1429a61e0

// @f4 0x1429a61f0
namespace f4m_1429a61f0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char DAT_1458d0718[];
extern unsigned char DAT_1458d0728[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b54560();

void FUN_1429a61f0()
{
    FUN_141b10fd0(DAT_1458d0718);
    FUN_141b10d00(DAT_1458d0728);
    FUN_142936bcc(FUN_142b54560);
}
}   // namespace f4m_1429a61f0

// @f4 0x1429a6220
namespace f4m_1429a6220 {
void DAT_142b545c0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a6220()
{
    return FUN_142936bcc(DAT_142b545c0);
}
}   // namespace f4m_1429a6220

// @f4 0x1429a6230
namespace f4m_1429a6230 {
extern float DAT_1458d06d0;
extern float DAT_1458d06dc;

// Derives one global setting from another at startup.
void FUN_1429a6230()
{
    DAT_1458d06dc = DAT_1458d06d0 * 15.0f;
}
}   // namespace f4m_1429a6230

// @f4 0x1429a6250
namespace f4m_1429a6250 {
extern float DAT_1458d06d0;
extern float DAT_1458d0700;

// Derives one global setting from another at startup.
void FUN_1429a6250()
{
    DAT_1458d0700 = DAT_1458d06d0 * 180.0f;
}
}   // namespace f4m_1429a6250

// @f4 0x1429a6270
namespace f4m_1429a6270 {
extern float DAT_1436d2948;
extern float DAT_1458d06d0;

void FUN_1429a6270()
{
    DAT_1458d06d0 = DAT_1436d2948;
}
}   // namespace f4m_1429a6270

// @f4 0x1429a6290
namespace f4m_1429a6290 {
extern float DAT_1458d06d0;
extern float DAT_1458d06ec;

// Derives one global setting from another at startup.
void FUN_1429a6290()
{
    DAT_1458d06ec = DAT_1458d06d0 * 90.0f;
}
}   // namespace f4m_1429a6290

// @f4 0x1429a62b0
namespace f4m_1429a62b0 {
struct BSFixedString;
extern BSFixedString DAT_1458d0708;
void FUN_141b41d40(BSFixedString* string, const char* text);
void FUN_142b545d0();
int FUN_142936bcc(void (*function)());

// Builds the global "DestructionNode" string and schedules its release.  src: STRING "DestructionNode"
int FUN_1429a62b0()
{
    FUN_141b41d40(&DAT_1458d0708, "DestructionNode");
    return FUN_142936bcc(FUN_142b545d0);
}
}   // namespace f4m_1429a62b0

// @f4 0x1429a62e0
namespace f4m_1429a62e0 {
extern unsigned char DAT_1458d06c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a62e0()
{
	FUN_1414a5bf0(DAT_1458d06c8, 0);
}
}   // namespace f4m_1429a62e0

// @f4 0x1429a62f0
namespace f4m_1429a62f0 {
extern "C" char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* heap, int32_t* state);

// Registers the table's teardown routine.  src: traced callee
extern "C" void FUN_142936bcc(void* routine);
extern "C" char DAT_142b545e0[];

// The shared table counters and its bucket array.  src: reasoned name
extern "C" uint32_t DAT_1436d2eec;
extern "C" uint32_t DAT_1436d2ef0;
extern "C" uint32_t DAT_1436d2ef4;
extern "C" void* DAT_1436d2f08;

// One hash bucket: a key, the stored value and the chain link.  src: reasoned name
struct Bucket {
    uint32_t key;      // +0x00
    uint32_t pad04;    // +0x04
    uint64_t value;    // +0x08
    Bucket* next;      // +0x10
};

// Initialises the shared hash table: picks the bucket count, publishes it and
// clears every bucket's chain link.  src: reasoned name
void FUN_1429a62f0()
{
    // Grow the bucket count to 0x100, stopping early when the shift budget
    // runs out.  src: reasoned name
    uint32_t count = 1;
    uint32_t remaining = 0x1f;
    for (;;) {
        uint32_t stopped = remaining--;
        if (stopped == 0)
            break;
        count += count;
        if (count < 0x100)
            continue;
        break;
    }

    DAT_1436d2eec = count;
    DAT_1436d2ef0 = count;
    DAT_1436d2ef4 = count;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Bucket* buckets = static_cast<Bucket*>(
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(count * sizeof(Bucket), 0, false));
    DAT_1436d2f08 = buckets;

    if (buckets != NULL) {
        uint32_t left = DAT_1436d2eec;
        if (left != 0) {
            Bucket* bucket = buckets;
            do {
                bucket->next = NULL;
                ++bucket;
            } while (--left);
        }
    }

    FUN_142936bcc(DAT_142b545e0);
}
}   // namespace f4m_1429a62f0

// @f4 0x1429a63a0
namespace f4m_1429a63a0 {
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

extern Setting DAT_1436d2e80;
void SettingDestructor_fAttachedArrowAgeMax();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fAttachedArrowAgeMax"
void InitGameSetting_fAttachedArrowAgeMax()
{
    GameSettingCollection::Register(&DAT_1436d2e80, 30.0f);
    FUN_142936bcc(SettingDestructor_fAttachedArrowAgeMax);
}
}   // namespace f4m_1429a63a0

// @f4 0x1429a6410
namespace f4m_1429a6410 {
extern float DAT_1436d2988;
extern float DAT_1458d06e4;

// Derives one global setting from another at startup.
void FUN_1429a6410()
{
    DAT_1458d06e4 = 1.0f / DAT_1436d2988;
}
}   // namespace f4m_1429a6410

// @f4 0x1429a6430
namespace f4m_1429a6430 {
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

extern Setting DAT_1436d2eb0;
void DestroyINISetting_fBreakableFXExpireTimeSec_Breakables();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fBreakableFXExpireTimeSec:Breakables"
void InitINISetting_fBreakableFXExpireTimeSec_Breakables()
{
    INISettingCollection::Register(&DAT_1436d2eb0, 2.5f);
    FUN_142936bcc(DestroyINISetting_fBreakableFXExpireTimeSec_Breakables);
}
}   // namespace f4m_1429a6430

// @f4 0x1429a64a0
namespace f4m_1429a64a0 {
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

extern Setting DAT_1436d2ec8;
void DestroyINISetting_fBreakableFXStopTimeSec_Breakables();
int FUN_142936bcc(void (*apFunc)());

// src: STRING "fBreakableFXStopTimeSec:Breakables"
void InitINISetting_fBreakableFXStopTimeSec_Breakables()
{
    INISettingCollection::Register(&DAT_1436d2ec8, 1.0f);
    FUN_142936bcc(DestroyINISetting_fBreakableFXStopTimeSec_Breakables);
}
}   // namespace f4m_1429a64a0

// @f4 0x1429a6a50
namespace f4m_1429a6a50 {
extern float DAT_1458d06dc;
extern float DAT_1458d06e0;

void FUN_1429a6a50()
{
    DAT_1458d06e0 = DAT_1458d06dc;
}
}   // namespace f4m_1429a6a50

// @f4 0x1429a6a70
namespace f4m_1429a6a70 {
extern float DAT_1458d06dc;
extern float DAT_1458d06e8;

void FUN_1429a6a70()
{
    DAT_1458d06e8 = DAT_1458d06dc;
}
}   // namespace f4m_1429a6a70

// @f4 0x1429a6b00
namespace f4m_1429a6b00 {
extern float DAT_1458d06d0;
extern float DAT_1458d06d4;

void FUN_1429a6b00()
{
    DAT_1458d06d4 = DAT_1458d06d0;
}
}   // namespace f4m_1429a6b00

// @f4 0x1429a6b20
namespace f4m_1429a6b20 {
extern float DAT_1458d06d0;
extern float DAT_1458d06d8;

void FUN_1429a6b20()
{
    DAT_1458d06d8 = DAT_1458d06d0;
}
}   // namespace f4m_1429a6b20
