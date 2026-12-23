// src/f4staging/f4blk_1429a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1429a40a0
namespace f4m_1429a40a0 {
extern float DAT_1458d048c;
extern float DAT_1458d04a0;
extern float DAT_1458d04a4;
extern float DAT_1458d04a8;

void FUN_1429a40a0()
{
    const float defaultComponent = DAT_1458d048c;
    DAT_1458d04a0 = defaultComponent;
    DAT_1458d04a4 = defaultComponent;
    DAT_1458d04a8 = defaultComponent;
}
}   // namespace f4m_1429a40a0

// @f4 0x1429a40d0
namespace f4m_1429a40d0 {
extern "C" float DAT_1436cf93c;
extern "C" float DAT_1458d0490;
extern "C" float DAT_1458d0494;
extern "C" float DAT_1458d0498;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429a40d0()
{
    float v = DAT_1436cf93c;
    DAT_1458d0490 = v;
    DAT_1458d0494 = v;
    DAT_1458d0498 = v;
}
}   // namespace f4m_1429a40d0

// @f4 0x1429a4100
namespace f4m_1429a4100 {
void DAT_142b53080();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4100()
{
    return FUN_142936bcc(DAT_142b53080);
}
}   // namespace f4m_1429a4100

// @f4 0x1429a4110
namespace f4m_1429a4110 {
void DAT_142b53090();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4110()
{
    return FUN_142936bcc(DAT_142b53090);
}
}   // namespace f4m_1429a4110

// @f4 0x1429a4120
namespace f4m_1429a4120 {
extern void* DAT_1436cfb48;
extern void* DAT_142c4e6e8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b530a0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429a4120()
{
	FUN_140151bd0(0x15, &DAT_1436cfb48);
	DAT_1436cfb48 = DAT_142c4e6e8;
	FUN_142936bcc(FUN_142b530a0);
}
}   // namespace f4m_1429a4120

// @f4 0x1429a4150
namespace f4m_1429a4150 {
void FUN_142b530d0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4150()
{
    return FUN_142936bcc(FUN_142b530d0);
}
}   // namespace f4m_1429a4150

// @f4 0x1429a4160
namespace f4m_1429a4160 {
void DAT_142b530f0();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4160()
{
    return FUN_142936bcc(DAT_142b530f0);
}
}   // namespace f4m_1429a4160

// @f4 0x1429a4170
namespace f4m_1429a4170 {
void DAT_142b53100();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4170()
{
    return FUN_142936bcc(DAT_142b53100);
}
}   // namespace f4m_1429a4170

// @f4 0x1429a4180
namespace f4m_1429a4180 {
void DAT_142b53110();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4180()
{
    return FUN_142936bcc(DAT_142b53110);
}
}   // namespace f4m_1429a4180

// @f4 0x1429a4190
namespace f4m_1429a4190 {
void DAT_142b53120();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4190()
{
    return FUN_142936bcc(DAT_142b53120);
}
}   // namespace f4m_1429a4190

// @f4 0x1429a41a0
namespace f4m_1429a41a0 {
extern void* DAT_1436cfcc8;
extern void* DAT_142c4eca8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b53130();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429a41a0()
{
	FUN_140151bd0(0x18, &DAT_1436cfcc8);
	DAT_1436cfcc8 = DAT_142c4eca8;
	FUN_142936bcc(FUN_142b53130);
}
}   // namespace f4m_1429a41a0

// @f4 0x1429a41f0
namespace f4m_1429a41f0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436cfdf0[];
void FUN_1400240b0();
void FUN_142b53180();
int FUN_142936bcc(void (*callback)());

// src: string iIngredientAlchemyUses; registers the game setting and its exit handler.
int RegisterIIngredientAlchemyUses() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436cfdf0);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b53180);
}
}   // namespace f4m_1429a41f0

// @f4 0x1429a4250
namespace f4m_1429a4250 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436cfdd8[];
void FUN_1400240b0();
void FUN_142b531c0();
int FUN_142936bcc(void (*callback)());

// src: string iIngredientUseEffectThreshold; registers the game setting and its exit handler.
int RegisterIIngredientUseEffectThreshold() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436cfdd8);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b531c0);
}
}   // namespace f4m_1429a4250

// @f4 0x1429a42b0
namespace f4m_1429a42b0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_1436cfe08[];
void FUN_1400240b0();
void FUN_142b53200();
int FUN_142936bcc(void (*callback)());

// src: string iIngredientWortcraftUses; registers the game setting and its exit handler.
int RegisterIIngredientWortcraftUses() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_1436cfe08);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b53200);
}
}   // namespace f4m_1429a42b0

// @f4 0x1429a4310
namespace f4m_1429a4310 {
void DAT_142b53240();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4310()
{
    return FUN_142936bcc(DAT_142b53240);
}
}   // namespace f4m_1429a4310

// @f4 0x1429a4390
namespace f4m_1429a4390 {
// Registers the IngredientItem concrete object-form factory at startup.
extern "C" {
    extern void* DAT_1436cfe70;
    extern char DAT_142c4f4d8[];
    void FUN_140151bd0(char aFormType, void* aSlot);
    void FUN_142b53290();
    void FUN_142936bcc(void (*aFactory)());
}

void FUN_1429a4390() {
    FUN_140151bd0(0x21, &DAT_1436cfe70);
    DAT_1436cfe70 = (void*)DAT_142c4f4d8;
    FUN_142936bcc(&FUN_142b53290);
}
}   // namespace f4m_1429a4390

// @f4 0x1429a43f0
namespace f4m_1429a43f0 {
extern unsigned char DAT_1458d04c8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a43f0()
{
	FUN_1414a5bf0(DAT_1458d04c8, 0);
}
}   // namespace f4m_1429a43f0

// @f4 0x1429a4400
namespace f4m_1429a4400 {
extern unsigned char DAT_1438cd038[];
void FUN_142b532f0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429a4400() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b532f0);
}
}   // namespace f4m_1429a4400

// @f4 0x1429a4430
namespace f4m_1429a4430 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429a4430(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429a4430

// @f4 0x1429a4440
namespace f4m_1429a4440 {
void DAT_142b53350();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4440()
{
    return FUN_142936bcc(DAT_142b53350);
}
}   // namespace f4m_1429a4440

// @f4 0x1429a4450
namespace f4m_1429a4450 {
void DAT_142b53360();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4450()
{
    return FUN_142936bcc(DAT_142b53360);
}
}   // namespace f4m_1429a4450

// @f4 0x1429a4460
namespace f4m_1429a4460 {
void DAT_142b53370();
int FUN_142936bcc(void (*fn)());

// Registers an exit-time cleanup routine.
int FUN_1429a4460()
{
    return FUN_142936bcc(DAT_142b53370);
}
}   // namespace f4m_1429a4460

// @f4 0x1429a4470
namespace f4m_1429a4470 {
extern float DAT_1458d04f0;
extern float DAT_1458d04fc;

// Derives one global setting from another at startup.
void FUN_1429a4470()
{
    DAT_1458d04fc = DAT_1458d04f0 * 15.0f;
}
}   // namespace f4m_1429a4470

// @f4 0x1429a4490
namespace f4m_1429a4490 {
extern float DAT_1436d0570;
extern float DAT_1458d04f0;

void FUN_1429a4490()
{
    DAT_1458d04f0 = DAT_1436d0570;
}
}   // namespace f4m_1429a4490

// @f4 0x1429a44b0
namespace f4m_1429a44b0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void FUN_141b10fd0(void* object);
void FUN_141b10d00(void* object);
void FUN_142b53380();
void FUN_142936bcc(void (*destructor)());

extern unsigned char DAT_1458d0508[];
extern unsigned char DAT_1458d0518[];

void FUN_1429a44b0()
{
    FUN_141b10fd0(DAT_1458d0508);
    FUN_141b10d00(DAT_1458d0518);
    FUN_142936bcc(FUN_142b53380);
}
}   // namespace f4m_1429a44b0

// @f4 0x1429a44e0
namespace f4m_1429a44e0 {
extern unsigned char DAT_1458d04e8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429a44e0()
{
	FUN_1414a5bf0(DAT_1458d04e8, 0);
}
}   // namespace f4m_1429a44e0

// @f4 0x1429a44f0
namespace f4m_1429a44f0 {
extern float DAT_1436d05a4;
extern float DAT_1458d0504;

// Derives one global setting from another at startup.
void FUN_1429a44f0()
{
    DAT_1458d0504 = 1.0f / DAT_1436d05a4;
}
}   // namespace f4m_1429a44f0

// @f4 0x1429a4a50
namespace f4m_1429a4a50 {
extern float DAT_1458d04fc;
extern float DAT_1458d0500;

void FUN_1429a4a50()
{
    DAT_1458d0500 = DAT_1458d04fc;
}
}   // namespace f4m_1429a4a50

// @f4 0x1429a4a70
namespace f4m_1429a4a70 {
extern float DAT_1458d04f0;
extern float DAT_1458d04f4;

void FUN_1429a4a70()
{
    DAT_1458d04f4 = DAT_1458d04f0;
}
}   // namespace f4m_1429a4a70

// @f4 0x1429a4a90
namespace f4m_1429a4a90 {
extern float DAT_1458d04f0;
extern float DAT_1458d04f8;

void FUN_1429a4a90()
{
    DAT_1458d04f8 = DAT_1458d04f0;
}
}   // namespace f4m_1429a4a90
