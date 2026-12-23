// src/f4staging/f4blk_1429c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x1429c5010
namespace f4m_1429c5010 {
extern float DAT_1436e4024;
extern float DAT_1458e38fc;

float FUN_1429c5010()
{
    DAT_1458e38fc = 1.0f / DAT_1436e4024;
    return 1.0f / DAT_1436e4024;
}
}   // namespace f4m_1429c5010

// @f4 0x1429c5030
namespace f4m_1429c5030 {
extern float DAT_1458e38f4;
extern float DAT_1458e38f8;

void FUN_1429c5030()
{
    DAT_1458e38f8 = DAT_1458e38f4;
}
}   // namespace f4m_1429c5030

// @f4 0x1429c5050
namespace f4m_1429c5050 {
extern float DAT_1458e38e8;
extern float DAT_1458e38ec;

void FUN_1429c5050()
{
    DAT_1458e38ec = DAT_1458e38e8;
}
}   // namespace f4m_1429c5050

// @f4 0x1429c5070
namespace f4m_1429c5070 {
extern float DAT_1458e38e8;
extern float DAT_1458e38f0;

void FUN_1429c5070()
{
    DAT_1458e38f0 = DAT_1458e38e8;
}
}   // namespace f4m_1429c5070

// @f4 0x1429c5090
namespace f4m_1429c5090 {
extern void* DAT_1436e4040;
extern void* DAT_142c7b678[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b64a50();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c5090()
{
	FUN_140151bd0(0x69, &DAT_1436e4040);
	DAT_1436e4040 = DAT_142c7b678;
	FUN_142936bcc(FUN_142b64a50);
}
}   // namespace f4m_1429c5090

// @f4 0x1429c50c0
namespace f4m_1429c50c0 {
extern "C" float DAT_1458e38fc;
extern "C" float DAT_1458e3910;
extern "C" float DAT_1458e3914;
extern "C" float DAT_1458e3918;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c50c0()
{
    float v = DAT_1458e38fc;
    DAT_1458e3910 = v;
    DAT_1458e3914 = v;
    DAT_1458e3918 = v;
}
}   // namespace f4m_1429c50c0

// @f4 0x1429c50f0
namespace f4m_1429c50f0 {
extern "C" float DAT_1436e4024;
extern "C" float DAT_1458e3900;
extern "C" float DAT_1458e3904;
extern "C" float DAT_1458e3908;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c50f0()
{
    float v = DAT_1436e4024;
    DAT_1458e3900 = v;
    DAT_1458e3904 = v;
    DAT_1458e3908 = v;
}
}   // namespace f4m_1429c50f0

// @f4 0x1429c5120
namespace f4m_1429c5120 {
extern unsigned char DAT_1438cd038[];
void FUN_142b64a80();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c5120() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b64a80);
}
}   // namespace f4m_1429c5120

// @f4 0x1429c5150
namespace f4m_1429c5150 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c5150(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c5150

// @f4 0x1429c5160
namespace f4m_1429c5160 {
extern uint8_t DAT_142b64ae0;
void* FUN_142936bcc(void*);

void* FUN_1429c5160(void) {
    return FUN_142936bcc(&DAT_142b64ae0);
}
}   // namespace f4m_1429c5160

// @f4 0x1429c5170
namespace f4m_1429c5170 {
extern uint8_t DAT_142b64af0;
void* FUN_142936bcc(void*);

void* FUN_1429c5170(void) {
    return FUN_142936bcc(&DAT_142b64af0);
}
}   // namespace f4m_1429c5170

// @f4 0x1429c5180
namespace f4m_1429c5180 {
extern uint8_t DAT_142b64b00;
void* FUN_142936bcc(void*);

void* FUN_1429c5180(void) {
    return FUN_142936bcc(&DAT_142b64b00);
}
}   // namespace f4m_1429c5180

// @f4 0x1429c5190
namespace f4m_1429c5190 {
extern uint8_t DAT_142b64b10;
void* FUN_142936bcc(void*);

void* FUN_1429c5190(void) {
    return FUN_142936bcc(&DAT_142b64b10);
}
}   // namespace f4m_1429c5190

// @f4 0x1429c51a0
namespace f4m_1429c51a0 {
extern unsigned char DAT_1458e3934[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140330cc0();

void FUN_1429c51a0()
{
    FUN_140151e10(DAT_1458e3934, 0x1d, FUN_140330cc0);
}
}   // namespace f4m_1429c51a0

// @f4 0x1429c51c0
namespace f4m_1429c51c0 {
extern float DAT_1458e3920;
extern float DAT_142c494e8;
extern float DAT_1458e392c;

void FUN_1429c51c0()
{
	DAT_1458e392c = DAT_142c494e8 * DAT_1458e3920;
}
}   // namespace f4m_1429c51c0

// @f4 0x1429c51e0
namespace f4m_1429c51e0 {
extern float DAT_1436e4128;
extern float DAT_1458e3920;

void FUN_1429c51e0()
{
    DAT_1458e3920 = DAT_1436e4128;
}
}   // namespace f4m_1429c51e0

// @f4 0x1429c5200
namespace f4m_1429c5200 {
extern unsigned char DAT_1458e3938[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c5200()
{
	FUN_1414a5bf0(DAT_1458e3938, 0);
}
}   // namespace f4m_1429c5200

// @f4 0x1429c5210
namespace f4m_1429c5210 {
extern float DAT_1458e392c;
extern float DAT_1458e3930;

void FUN_1429c5210()
{
    DAT_1458e3930 = DAT_1458e392c;
}
}   // namespace f4m_1429c5210

// @f4 0x1429c54d0
namespace f4m_1429c54d0 {
extern float DAT_1458e3920;
extern float DAT_1458e3924;

void FUN_1429c54d0()
{
    DAT_1458e3924 = DAT_1458e3920;
}
}   // namespace f4m_1429c54d0

// @f4 0x1429c54f0
namespace f4m_1429c54f0 {
extern float DAT_1458e3920;
extern float DAT_1458e3928;

void FUN_1429c54f0()
{
    DAT_1458e3928 = DAT_1458e3920;
}
}   // namespace f4m_1429c54f0

// @f4 0x1429c5510
namespace f4m_1429c5510 {
class TESObjectARMO;
extern void FUN_140151bd0(unsigned char formType, void* factory);
extern void FUN_142b64ca0();
extern int FUN_142936bcc(void (*cleanup)());

template<class Form, int FormType, int Category, int Subcategory>
class ConcreteBoundObjectFormFactory {
public:
    virtual ~ConcreteBoundObjectFormFactory();
};

typedef ConcreteBoundObjectFormFactory<TESObjectARMO, 29, 1, 1> ArmorFactory;
extern ArmorFactory DAT_1436e42a0;
extern char DAT_1436e4160;
extern void* DAT_1436e42b0;

// src: RTTI identifies the concrete factory for TESObjectARMO.
int InitializeArmorFormFactory() {
    FUN_140151bd0(29, &DAT_1436e42a0);
    new (&DAT_1436e42a0) ArmorFactory;
    DAT_1436e42b0 = &DAT_1436e4160;
    return FUN_142936bcc(FUN_142b64ca0);
}
}   // namespace f4m_1429c5510

// @f4 0x1429c58b0
namespace f4m_1429c58b0 {
extern unsigned char DAT_1458e3960[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_140337210();

void FUN_1429c58b0()
{
    FUN_140151e10(DAT_1458e3960, 0x1e, FUN_140337210);
}
}   // namespace f4m_1429c58b0

// @f4 0x1429c58d0
namespace f4m_1429c58d0 {
extern float DAT_1458e3948;
extern float DAT_142c494e8;
extern float DAT_1458e3954;

void FUN_1429c58d0()
{
	DAT_1458e3954 = DAT_142c494e8 * DAT_1458e3948;
}
}   // namespace f4m_1429c58d0

// @f4 0x1429c58f0
namespace f4m_1429c58f0 {
extern float DAT_1436e4700;
extern float DAT_1458e3948;

void FUN_1429c58f0()
{
    DAT_1458e3948 = DAT_1436e4700;
}
}   // namespace f4m_1429c58f0

// @f4 0x1429c5910
namespace f4m_1429c5910 {
extern unsigned char DAT_1458e3940[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c5910()
{
	FUN_1414a5bf0(DAT_1458e3940, 0);
}
}   // namespace f4m_1429c5910

// @f4 0x1429c5920
namespace f4m_1429c5920 {
extern float DAT_1436e473c;
extern float DAT_1458e395c;

float FUN_1429c5920()
{
    DAT_1458e395c = 1.0f / DAT_1436e473c;
    return 1.0f / DAT_1436e473c;
}
}   // namespace f4m_1429c5920

// @f4 0x1429c5940
namespace f4m_1429c5940 {
extern float DAT_1458e3954;
extern float DAT_1458e3958;

void FUN_1429c5940()
{
    DAT_1458e3958 = DAT_1458e3954;
}
}   // namespace f4m_1429c5940

// @f4 0x1429c5960
namespace f4m_1429c5960 {
extern float DAT_1458e3948;
extern float DAT_1458e394c;

void FUN_1429c5960()
{
    DAT_1458e394c = DAT_1458e3948;
}
}   // namespace f4m_1429c5960

// @f4 0x1429c5980
namespace f4m_1429c5980 {
extern float DAT_1458e3948;
extern float DAT_1458e3950;

void FUN_1429c5980()
{
    DAT_1458e3950 = DAT_1458e3948;
}
}   // namespace f4m_1429c5980

// @f4 0x1429c59a0
namespace f4m_1429c59a0 {
extern void* DAT_1436e4740;
extern void* DAT_142c7caf8[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b65010();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c59a0()
{
	FUN_140151bd0(0x1e, &DAT_1436e4740);
	DAT_1436e4740 = DAT_142c7caf8;
	FUN_142936bcc(FUN_142b65010);
}
}   // namespace f4m_1429c59a0

// @f4 0x1429c59d0
namespace f4m_1429c59d0 {
extern "C" float DAT_1458e395c;
extern "C" float DAT_1458e3980;
extern "C" float DAT_1458e3984;
extern "C" float DAT_1458e3988;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c59d0()
{
    float v = DAT_1458e395c;
    DAT_1458e3980 = v;
    DAT_1458e3984 = v;
    DAT_1458e3988 = v;
}
}   // namespace f4m_1429c59d0

// @f4 0x1429c5a00
namespace f4m_1429c5a00 {
extern "C" float DAT_1436e473c;
extern "C" float DAT_1458e3970;
extern "C" float DAT_1458e3974;
extern "C" float DAT_1458e3978;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c5a00()
{
    float v = DAT_1436e473c;
    DAT_1458e3970 = v;
    DAT_1458e3974 = v;
    DAT_1458e3978 = v;
}
}   // namespace f4m_1429c5a00

// @f4 0x1429c5a30
namespace f4m_1429c5a30 {
extern unsigned char DAT_1438cd038[];
void FUN_142b65040();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c5a30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b65040);
}
}   // namespace f4m_1429c5a30

// @f4 0x1429c5a60
namespace f4m_1429c5a60 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c5a60(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c5a60

// @f4 0x1429c5a70
namespace f4m_1429c5a70 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c5a70()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429c5a70

// @f4 0x1429c5ac0
namespace f4m_1429c5ac0 {
extern uint8_t DAT_142b650a0;
void* FUN_142936bcc(void*);

void* FUN_1429c5ac0(void) {
    return FUN_142936bcc(&DAT_142b650a0);
}
}   // namespace f4m_1429c5ac0

// @f4 0x1429c5ad0
namespace f4m_1429c5ad0 {
extern uint8_t DAT_142b650b0;
void* FUN_142936bcc(void*);

void* FUN_1429c5ad0(void) {
    return FUN_142936bcc(&DAT_142b650b0);
}
}   // namespace f4m_1429c5ad0

// @f4 0x1429c5ae0
namespace f4m_1429c5ae0 {
extern uint8_t DAT_142b650c0;
void* FUN_142936bcc(void*);

void* FUN_1429c5ae0(void) {
    return FUN_142936bcc(&DAT_142b650c0);
}
}   // namespace f4m_1429c5ae0

// @f4 0x1429c5af0
namespace f4m_1429c5af0 {
extern uint8_t DAT_142b650d0;
void* FUN_142936bcc(void*);

void* FUN_1429c5af0(void) {
    return FUN_142936bcc(&DAT_142b650d0);
}
}   // namespace f4m_1429c5af0

// @f4 0x1429c5b00
namespace f4m_1429c5b00 {
extern uint8_t DAT_142b650e0;
void* FUN_142936bcc(void*);

void* FUN_1429c5b00(void) {
    return FUN_142936bcc(&DAT_142b650e0);
}
}   // namespace f4m_1429c5b00

// @f4 0x1429c5b10
namespace f4m_1429c5b10 {
extern uint8_t DAT_142b650f0;
void* FUN_142936bcc(void*);

void* FUN_1429c5b10(void) {
    return FUN_142936bcc(&DAT_142b650f0);
}
}   // namespace f4m_1429c5b10

// @f4 0x1429c5b20
namespace f4m_1429c5b20 {
extern unsigned char DAT_1458e3a14[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_14033a210();

void FUN_1429c5b20()
{
    FUN_140151e10(DAT_1458e3a14, 0x1f, FUN_14033a210);
}
}   // namespace f4m_1429c5b20

// @f4 0x1429c5b40
namespace f4m_1429c5b40 {
extern float DAT_1458e39fc;
extern float DAT_142c494e8;
extern float DAT_1458e39f8;

void FUN_1429c5b40()
{
	DAT_1458e39f8 = DAT_142c494e8 * DAT_1458e39fc;
}
}   // namespace f4m_1429c5b40

// @f4 0x1429c5b60
namespace f4m_1429c5b60 {
extern float DAT_1436e4830;
extern float DAT_1458e39fc;

void FUN_1429c5b60()
{
    DAT_1458e39fc = DAT_1436e4830;
}
}   // namespace f4m_1429c5b60

// @f4 0x1429c5b80
namespace f4m_1429c5b80 {
extern unsigned char DAT_1458e3a50[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b65100();

void FUN_1429c5b80()
{
    FUN_1402d1b70(DAT_1458e3a50, "DefaultTakeAllSound", 0x84, "Sound to play for TakeAll on a container if one is not hand tagged.");
    FUN_142936bcc(FUN_142b65100);
}
}   // namespace f4m_1429c5b80

// @f4 0x1429c5bc0
namespace f4m_1429c5bc0 {
extern unsigned char DAT_1458e39f0[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c5bc0()
{
	FUN_1414a5bf0(DAT_1458e39f0, 0);
}
}   // namespace f4m_1429c5bc0

// @f4 0x1429c5bd0
namespace f4m_1429c5bd0 {
extern unsigned char DAT_1458e3a18[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b65110();

void FUN_1429c5bd0()
{
    FUN_1402d1b70(DAT_1458e3a18, "LootableChestKeyword_DO", 4, "Keyword indicating that a container is a lootable chest and should be tracked as such.");
    FUN_142936bcc(FUN_142b65110);
}
}   // namespace f4m_1429c5bd0

// @f4 0x1429c5c10
namespace f4m_1429c5c10 {
extern float DAT_1436e486c;
extern float DAT_1458e3a10;

float FUN_1429c5c10()
{
    DAT_1458e3a10 = 1.0f / DAT_1436e486c;
    return 1.0f / DAT_1436e486c;
}
}   // namespace f4m_1429c5c10

// @f4 0x1429c5c30
namespace f4m_1429c5c30 {
extern float DAT_1458e39f8;
extern float DAT_1458e3a0c;

void FUN_1429c5c30()
{
    DAT_1458e3a0c = DAT_1458e39f8;
}
}   // namespace f4m_1429c5c30

// @f4 0x1429c5c50
namespace f4m_1429c5c50 {
extern float DAT_1458e39f8;
extern float DAT_1458e3a00;

void FUN_1429c5c50()
{
    DAT_1458e3a00 = DAT_1458e39f8;
}
}   // namespace f4m_1429c5c50

// @f4 0x1429c5c70
namespace f4m_1429c5c70 {
extern float DAT_1458e39fc;
extern float DAT_1458e3a04;

void FUN_1429c5c70()
{
    DAT_1458e3a04 = DAT_1458e39fc;
}
}   // namespace f4m_1429c5c70

// @f4 0x1429c5c90
namespace f4m_1429c5c90 {
extern float DAT_1458e39fc;
extern float DAT_1458e3a08;

void FUN_1429c5c90()
{
    DAT_1458e3a08 = DAT_1458e39fc;
}
}   // namespace f4m_1429c5c90

// @f4 0x1429c5cb0
namespace f4m_1429c5cb0 {
extern void* DAT_1436e4870;
extern void* DAT_142c7d378[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b65120();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429c5cb0()
{
	FUN_140151bd0(0x1f, &DAT_1436e4870);
	DAT_1436e4870 = DAT_142c7d378;
	FUN_142936bcc(FUN_142b65120);
}
}   // namespace f4m_1429c5cb0

// @f4 0x1429c5ce0
namespace f4m_1429c5ce0 {
extern float DAT_1458e3a10;
extern NiPoint3 DAT_1458e3aa0;

// Sets all three components of a static point to the same value.
void FUN_1429c5ce0() {
    DAT_1458e3aa0.x = DAT_1458e3a10;
    DAT_1458e3aa0.y = DAT_1458e3a10;
    DAT_1458e3aa0.z = DAT_1458e3a10;
}
}   // namespace f4m_1429c5ce0

// @f4 0x1429c5d10
namespace f4m_1429c5d10 {
extern "C" float DAT_1436e486c;
extern "C" float DAT_1458e3a90;
extern "C" float DAT_1458e3a94;
extern "C" float DAT_1458e3a98;

// src: reasoned name - copies the source float into the three component globals.
void FUN_1429c5d10()
{
    float v = DAT_1436e486c;
    DAT_1458e3a90 = v;
    DAT_1458e3a94 = v;
    DAT_1458e3a98 = v;
}
}   // namespace f4m_1429c5d10

// @f4 0x1429c5d40
namespace f4m_1429c5d40 {
extern unsigned char DAT_1438cd038[];
void FUN_142b65150();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429c5d40() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b65150);
}
}   // namespace f4m_1429c5d40

// @f4 0x1429c5d70
namespace f4m_1429c5d70 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429c5d70(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429c5d70

// @f4 0x1429c5d80
namespace f4m_1429c5d80 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c5d80()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429c5d80

// @f4 0x1429c5dd0
namespace f4m_1429c5dd0 {
extern uint8_t DAT_142b651b0;
void* FUN_142936bcc(void*);

void* FUN_1429c5dd0(void) {
    return FUN_142936bcc(&DAT_142b651b0);
}
}   // namespace f4m_1429c5dd0

// @f4 0x1429c5de0
namespace f4m_1429c5de0 {
void FUN_142b651c0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c5de0()
{
    FUN_142936bcc(FUN_142b651c0);
}
}   // namespace f4m_1429c5de0

// @f4 0x1429c5df0
namespace f4m_1429c5df0 {
void FUN_142b651d0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c5df0()
{
    FUN_142936bcc(FUN_142b651d0);
}
}   // namespace f4m_1429c5df0

// @f4 0x1429c5e00
namespace f4m_1429c5e00 {
extern uint8_t DAT_142b651e0;
void* FUN_142936bcc(void*);

void* FUN_1429c5e00(void) {
    return FUN_142936bcc(&DAT_142b651e0);
}
}   // namespace f4m_1429c5e00

// @f4 0x1429c5e10
namespace f4m_1429c5e10 {
void FUN_142b651f0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c5e10()
{
    FUN_142936bcc(FUN_142b651f0);
}
}   // namespace f4m_1429c5e10

// @f4 0x1429c5e20
namespace f4m_1429c5e20 {
void FUN_142b65200();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c5e20()
{
    FUN_142936bcc(FUN_142b65200);
}
}   // namespace f4m_1429c5e20

// @f4 0x1429c5e30
namespace f4m_1429c5e30 {
void FUN_142b65210();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c5e30()
{
    FUN_142936bcc(FUN_142b65210);
}
}   // namespace f4m_1429c5e30

// @f4 0x1429c5e40
namespace f4m_1429c5e40 {
void FUN_142b65220();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429c5e40()
{
    FUN_142936bcc(FUN_142b65220);
}
}   // namespace f4m_1429c5e40

// @f4 0x1429c5e50
namespace f4m_1429c5e50 {
extern float DAT_1458e3ad0;
extern float DAT_142c494e8;
extern float DAT_1458e3adc;

void FUN_1429c5e50()
{
	DAT_1458e3adc = DAT_142c494e8 * DAT_1458e3ad0;
}
}   // namespace f4m_1429c5e50

// @f4 0x1429c5e70
namespace f4m_1429c5e70 {
extern float DAT_1436e4990;
extern float DAT_1458e3ad0;

void FUN_1429c5e70()
{
    DAT_1458e3ad0 = DAT_1436e4990;
}
}   // namespace f4m_1429c5e70

// @f4 0x1429c5e90
namespace f4m_1429c5e90 {
extern unsigned char DAT_1458e3ac1[];
void FUN_140151e10(void*, unsigned char, void (*)());
void FUN_14033f7c0();

void FUN_1429c5e90()
{
    FUN_140151e10(DAT_1458e3ac1, 0x20, FUN_14033f7c0);
}
}   // namespace f4m_1429c5e90

// @f4 0x1429c5eb0
namespace f4m_1429c5eb0 {
extern unsigned char DAT_1458e3ac8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429c5eb0()
{
	FUN_1414a5bf0(DAT_1458e3ac8, 0);
}
}   // namespace f4m_1429c5eb0

// @f4 0x1429c5ec0
namespace f4m_1429c5ec0 {
struct Setting;
extern Setting DAT_1458e3b98;
extern const char DAT_142c7dd30[];

void FUN_1402d1b70(Setting* setting, const char* name, uint8_t kind, const char* description);
void FUN_142b65230();
void FUN_142936bcc(void (*cleanup)());

void FUN_1429c5ec0()
{
    FUN_1402d1b70(&DAT_1458e3b98, "KeywordNoPackageLockUnlock_DO", 4, DAT_142c7dd30);
    FUN_142936bcc(FUN_142b65230);
}
}   // namespace f4m_1429c5ec0

// @f4 0x1429c5f00
namespace f4m_1429c5f00 {
struct Setting_1429c5f00;
struct Default_1429c5f00;

extern Setting_1429c5f00 DAT_1458e3af0;
extern Default_1429c5f00 DAT_142c7dba0;

void FUN_1402d1b70(Setting_1429c5f00* object, const char* name, uint8_t formType, Default_1429c5f00* defaults);
void DAT_142b65240();                   // exit-time clean-up for this initialiser
int  FUN_142936bcc(void (*function)()); // atexit

// Start-up initialiser for the "TransitionCellBoundObject_DO" default object.
void FUN_1429c5f00()
{
    FUN_1402d1b70(&DAT_1458e3af0, "TransitionCellBoundObject_DO", 0x1B, &DAT_142c7dba0);
    FUN_142936bcc(DAT_142b65240);
}
}   // namespace f4m_1429c5f00

// @f4 0x1429c5f40
namespace f4m_1429c5f40 {
extern unsigned char DAT_1458e3b28[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b65250();

void FUN_1429c5f40()
{
    FUN_1402d1b70(DAT_1458e3b28, "TransitionCellEnterEffect_DO", 0x5d, "This image space effect is played on entering an transition cell.");
    FUN_142936bcc(FUN_142b65250);
}
}   // namespace f4m_1429c5f40

// @f4 0x1429c5f80
namespace f4m_1429c5f80 {
extern unsigned char DAT_1458e3b60[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b65260();

void FUN_1429c5f80()
{
    FUN_1402d1b70(DAT_1458e3b60, "TransitionCellExitEffect_DO", 0x5d, "This image space effect is played on exiting an transition cell.");
    FUN_142936bcc(FUN_142b65260);
}
}   // namespace f4m_1429c5f80
