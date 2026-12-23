// src/f4staging/f4blk_1429d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>
#include <string.h>

// @f4 0x1429d7000
namespace f4m_1429d7000 {
extern float DAT_143715364;
extern float DAT_1459daf30;
extern float DAT_1459daf34;
extern float DAT_1459daf38;

void FUN_1429d7000()
{
	DAT_1459daf30 = DAT_143715364;
	DAT_1459daf34 = DAT_143715364;
	DAT_1459daf38 = DAT_143715364;
}
}   // namespace f4m_1429d7000

// @f4 0x1429d7030
namespace f4m_1429d7030 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6ee40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d7030() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6ee40);
}
}   // namespace f4m_1429d7030

// @f4 0x1429d7060
namespace f4m_1429d7060 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d7060(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d7060

// @f4 0x1429d7070
namespace f4m_1429d7070 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d7070()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_1429d7070

// @f4 0x1429d70c0
namespace f4m_1429d70c0 {
extern uint8_t DAT_142b6eea0;
void* FUN_142936bcc(void*);

void* FUN_1429d70c0(void) {
    return FUN_142936bcc(&DAT_142b6eea0);
}
}   // namespace f4m_1429d70c0

// @f4 0x1429d70d0
namespace f4m_1429d70d0 {
extern uint8_t DAT_142b6eeb0;
void* FUN_142936bcc(void*);

void* FUN_1429d70d0(void) {
    return FUN_142936bcc(&DAT_142b6eeb0);
}
}   // namespace f4m_1429d70d0

// @f4 0x1429d70e0
namespace f4m_1429d70e0 {
extern uint8_t DAT_142b6eec0;
void* FUN_142936bcc(void*);

void* FUN_1429d70e0(void) {
    return FUN_142936bcc(&DAT_142b6eec0);
}
}   // namespace f4m_1429d70e0

// @f4 0x1429d70f0
namespace f4m_1429d70f0 {
extern uint8_t DAT_142b6eed0;
void* FUN_142936bcc(void*);

void* FUN_1429d70f0(void) {
    return FUN_142936bcc(&DAT_142b6eed0);
}
}   // namespace f4m_1429d70f0

// @f4 0x1429d7100
namespace f4m_1429d7100 {
extern uint8_t DAT_142b6eee0;
void* FUN_142936bcc(void*);

void* FUN_1429d7100(void) {
    return FUN_142936bcc(&DAT_142b6eee0);
}
}   // namespace f4m_1429d7100

// @f4 0x1429d7110
namespace f4m_1429d7110 {
extern uint8_t DAT_142b6eef0;
void* FUN_142936bcc(void*);

void* FUN_1429d7110(void) {
    return FUN_142936bcc(&DAT_142b6eef0);
}
}   // namespace f4m_1429d7110

// @f4 0x1429d7120
namespace f4m_1429d7120 {
extern uint8_t DAT_142b6ef00;
void* FUN_142936bcc(void*);

void* FUN_1429d7120(void) {
    return FUN_142936bcc(&DAT_142b6ef00);
}
}   // namespace f4m_1429d7120

// @f4 0x1429d7130
namespace f4m_1429d7130 {
extern int DAT_1438cce04;
extern int DAT_1459dafe4;

void FUN_1429d7130()
{
	DAT_1459dafe4 = DAT_1438cce04;
}
}   // namespace f4m_1429d7130

// @f4 0x1429d7140
namespace f4m_1429d7140 {
extern uint8_t DAT_142b6ef10;
void* FUN_142936bcc(void*);

void* FUN_1429d7140(void) {
    return FUN_142936bcc(&DAT_142b6ef10);
}
}   // namespace f4m_1429d7140

// @f4 0x1429d7150
namespace f4m_1429d7150 {
extern uint8_t DAT_1459db060;
void* FUN_141b10910(void*);

void* FUN_1429d7150(void) {
    return FUN_141b10910(&DAT_1459db060);
}
}   // namespace f4m_1429d7150

// @f4 0x1429d7160
namespace f4m_1429d7160 {
extern unsigned char DAT_1459db068[];
extern unsigned char DAT_1459db078[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142b6ef40();

void FUN_1429d7160()
{
    FUN_141b10fd0(DAT_1459db068);
    FUN_141b10d00(DAT_1459db078);
    FUN_142936bcc(FUN_142b6ef40);
}
}   // namespace f4m_1429d7160

// @f4 0x1429d7190
namespace f4m_1429d7190 {
extern float DAT_1459dafc0;
extern float DAT_142c494e8;
extern float DAT_1459dafcc;

void FUN_1429d7190()
{
	DAT_1459dafcc = DAT_142c494e8 * DAT_1459dafc0;
}
}   // namespace f4m_1429d7190

// @f4 0x1429d71b0
namespace f4m_1429d71b0 {
extern float DAT_143715a18;
extern float DAT_1459dafc0;

void FUN_1429d71b0()
{
    DAT_1459dafc0 = DAT_143715a18;
}
}   // namespace f4m_1429d71b0

// @f4 0x1429d71d0
namespace f4m_1429d71d0 {
extern unsigned char DAT_1459dafd8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d71d0()
{
	FUN_1414a5bf0(DAT_1459dafd8, 0);
}
}   // namespace f4m_1429d71d0

// @f4 0x1429d71e0
namespace f4m_1429d71e0 {
extern unsigned char DAT_1459daff0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6efa0();

void FUN_1429d71e0()
{
    FUN_1402d1b70(DAT_1459daff0, "HelloTopicSubtypeKeyword_DO", 4, "Keyword indicating infos should be extracted from the hello topic.");
    FUN_142936bcc(FUN_142b6efa0);
}
}   // namespace f4m_1429d71e0

// @f4 0x1429d7220
namespace f4m_1429d7220 {
extern unsigned char DAT_1459db028[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6efb0();

void FUN_1429d7220()
{
    FUN_1402d1b70(DAT_1459db028, "IdleSubtypeKeyword_DO", 4, "Keyword indicating infos should be extracted from the idle topic.");
    FUN_142936bcc(FUN_142b6efb0);
}
}   // namespace f4m_1429d7220

// @f4 0x1429d7260
namespace f4m_1429d7260 {
extern uint8_t DAT_143715bc8;
extern __declspec(align(16)) __m128i DAT_143715c30;
extern __declspec(align(16)) __m128i DAT_143715c40;
extern uint64_t DAT_143715c50;
extern uint8_t DAT_143715c58;
extern uint8_t DAT_143715c60;
extern uint8_t DAT_143715c70;
extern uint8_t DAT_143715c78;
extern uint8_t DAT_143715c88;
extern uint64_t DAT_143715c90;
extern uint32_t DAT_143715c98;
extern uint8_t DAT_142b6efc0;

uint8_t* FUN_14072a720(uint8_t* fields);
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* array);
void FUN_142936bcc(void* function);

// src: PC_PDB_2019 0x1429d7260
void anonymous_namespace_dynamic_initializer_for_LocalStateData()
{
    FUN_14072a720(&DAT_143715bc8);
    uint8_t* allocator = &DAT_143715c60;
    DAT_143715c50 = 0;
    __m128i zeroA = _mm_setzero_si128();
    __m128i zeroB = _mm_set1_epi32(0);
    _mm_store_si128(&DAT_143715c30, zeroA);
    _mm_store_si128(&DAT_143715c40, zeroB);
    DAT_143715c58 = 0;
    FUN_141b10fd0(allocator);
    FUN_141b10d00(&DAT_143715c70);
    FUN_141b10fd0(&DAT_143715c78);
    FUN_141b10d00(&DAT_143715c88);
    DAT_143715c90 = 0;
    DAT_143715c98 = 0;
    *(uint8_t**)&DAT_143715c30 = (uint8_t*)allocator;
    FUN_142936bcc(&DAT_142b6efc0);
}
}   // namespace f4m_1429d7260

// @f4 0x1429d7300
namespace f4m_1429d7300 {
extern uint8_t DAT_142b6efd0;
void* FUN_142936bcc(void*);

void* FUN_1429d7300(void) {
    return FUN_142936bcc(&DAT_142b6efd0);
}
}   // namespace f4m_1429d7300

// @f4 0x1429d7310
namespace f4m_1429d7310 {
// src: PC_PDB_2019 0x1429d7310 (static initialiser of a file-scope object); hand-written, callees by address.


union Block_1429d7310 {
    __m128i quad;
    struct {
        void* first;
        uint64_t second;
    };
};

extern uint8_t DAT_143715ae8;
extern Block_1429d7310 DAT_143715b50;
extern Block_1429d7310 DAT_143715b60;
extern uint64_t DAT_143715b70;
extern uint8_t DAT_143715b78;
extern uint8_t DAT_143715b80;
extern uint8_t DAT_143715b90;
extern uint8_t DAT_143715b98;
extern uint8_t DAT_143715ba8;
extern uint64_t DAT_143715bb0;
extern uint32_t DAT_143715bb8;

void FUN_14072a720(void* params);
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);
void FUN_142b6efe0();

void FUN_1429d7310()
{
    FUN_14072a720(&DAT_143715ae8);
    DAT_143715b70 = 0;
    DAT_143715b50.quad = _mm_set1_epi32(0);
    DAT_143715b60.quad = _mm_setzero_si128();
    DAT_143715b78 = 0;
    FUN_141b10fd0(&DAT_143715b80);
    FUN_141b10d00(&DAT_143715b90);
    FUN_141b10fd0(&DAT_143715b98);
    FUN_141b10d00(&DAT_143715ba8);
    DAT_143715bb0 = 0;
    DAT_143715bb8 = 0;
    DAT_143715b50.first = &DAT_143715b80;
    atexit(FUN_142b6efe0);
}
}   // namespace f4m_1429d7310

// @f4 0x1429d73b0
namespace f4m_1429d73b0 {
extern float DAT_143715a7c;
extern float DAT_1459dafd4;

float FUN_1429d73b0()
{
    DAT_1459dafd4 = 1.0f / DAT_143715a7c;
    return 1.0f / DAT_143715a7c;
}
}   // namespace f4m_1429d73b0

// @f4 0x1429d73d0
namespace f4m_1429d73d0 {
extern float DAT_1459dafcc;
extern float DAT_1459dafd0;

void FUN_1429d73d0()
{
    DAT_1459dafd0 = DAT_1459dafcc;
}
}   // namespace f4m_1429d73d0

// @f4 0x1429d73f0
namespace f4m_1429d73f0 {
extern float DAT_1459dafcc;
extern float DAT_1459dafe0;

void FUN_1429d73f0()
{
    DAT_1459dafe0 = DAT_1459dafcc;
}
}   // namespace f4m_1429d73f0

// @f4 0x1429d7410
namespace f4m_1429d7410 {
extern float DAT_1459dafc0;
extern float DAT_1459dafc4;

void FUN_1429d7410()
{
    DAT_1459dafc4 = DAT_1459dafc0;
}
}   // namespace f4m_1429d7410

// @f4 0x1429d7430
namespace f4m_1429d7430 {
extern float DAT_1459dafc0;
extern float DAT_1459dafc8;

void FUN_1429d7430()
{
    DAT_1459dafc8 = DAT_1459dafc0;
}
}   // namespace f4m_1429d7430

// @f4 0x1429d74b0
namespace f4m_1429d74b0 {
extern void* DAT_143715aa0;
extern void* DAT_142cbb998[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6f210();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d74b0()
{
	FUN_140151bd0(0x50, &DAT_143715aa0);
	DAT_143715aa0 = DAT_142cbb998;
	FUN_142936bcc(FUN_142b6f210);
}
}   // namespace f4m_1429d74b0

// @f4 0x1429d74e0
namespace f4m_1429d74e0 {
// Fills a three-float global (x, y, z) with one value from another global.
// src: reasoned name unknown; kept as the placeholder.

extern float DAT_1459dafd4;
extern float DAT_1459db090;
extern float DAT_1459db094;
extern float DAT_1459db098;

void FUN_1429d74e0()
{
    float value = DAT_1459dafd4;
    DAT_1459db090 = value;
    DAT_1459db094 = value;
    DAT_1459db098 = value;
}
}   // namespace f4m_1429d74e0

// @f4 0x1429d7510
namespace f4m_1429d7510 {
extern float DAT_143715a7c;
extern float DAT_1459db080;
extern float DAT_1459db084;
extern float DAT_1459db088;

void FUN_1429d7510()
{
	DAT_1459db080 = DAT_143715a7c;
	DAT_1459db084 = DAT_143715a7c;
	DAT_1459db088 = DAT_143715a7c;
}
}   // namespace f4m_1429d7510

// @f4 0x1429d7540
namespace f4m_1429d7540 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6f240();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d7540() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6f240);
}
}   // namespace f4m_1429d7540

// @f4 0x1429d7570
namespace f4m_1429d7570 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d7570(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d7570

// @f4 0x1429d7580
namespace f4m_1429d7580 {
extern uint8_t DAT_142b6f2a0;
void* FUN_142936bcc(void*);

void* FUN_1429d7580(void) {
    return FUN_142936bcc(&DAT_142b6f2a0);
}
}   // namespace f4m_1429d7580

// @f4 0x1429d7590
namespace f4m_1429d7590 {
extern uint8_t DAT_142b6f2b0;
void* FUN_142936bcc(void*);

void* FUN_1429d7590(void) {
    return FUN_142936bcc(&DAT_142b6f2b0);
}
}   // namespace f4m_1429d7590

// @f4 0x1429d75a0
namespace f4m_1429d75a0 {
extern uint8_t DAT_142b6f2c0;
void* FUN_142936bcc(void*);

void* FUN_1429d75a0(void) {
    return FUN_142936bcc(&DAT_142b6f2c0);
}
}   // namespace f4m_1429d75a0

// @f4 0x1429d75b0
namespace f4m_1429d75b0 {
class BSFixedString;

extern BSFixedString DAT_1459db198;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6f2d0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d75b0()
{
    FUN_141b41d40(&DAT_1459db198, "QuestStage");
    FUN_142936bcc(FUN_142b6f2d0);
}
}   // namespace f4m_1429d75b0

// @f4 0x1429d75e0
namespace f4m_1429d75e0 {
extern float DAT_1459db174;
extern float DAT_142c494e8;
extern float DAT_1459db180;

void FUN_1429d75e0()
{
	DAT_1459db180 = DAT_142c494e8 * DAT_1459db174;
}
}   // namespace f4m_1429d75e0

// @f4 0x1429d7600
namespace f4m_1429d7600 {
extern float DAT_143715e18;
extern float DAT_1459db174;

void FUN_1429d7600()
{
    DAT_1459db174 = DAT_143715e18;
}
}   // namespace f4m_1429d7600

// @f4 0x1429d7620
namespace f4m_1429d7620 {
extern unsigned char DAT_1459db168[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d7620()
{
	FUN_1414a5bf0(DAT_1459db168, 0);
}
}   // namespace f4m_1429d7620

// @f4 0x1429d7630
namespace f4m_1429d7630 {
void FUN_142b6f2e0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_1429d7630()
{
    FUN_142936bcc(FUN_142b6f2e0);
}
}   // namespace f4m_1429d7630

// @f4 0x1429d7640
namespace f4m_1429d7640 {
extern float DAT_143715e20;
extern float DAT_1459db170;

float FUN_1429d7640()
{
    DAT_1459db170 = 1.0f / DAT_143715e20;
    return 1.0f / DAT_143715e20;
}
}   // namespace f4m_1429d7640

// @f4 0x1429d7660
namespace f4m_1429d7660 {
extern float DAT_1459db180;
extern float DAT_1459db184;

void FUN_1429d7660()
{
    DAT_1459db184 = DAT_1459db180;
}
}   // namespace f4m_1429d7660

// @f4 0x1429d7680
namespace f4m_1429d7680 {
extern float DAT_1459db174;
extern float DAT_1459db178;

void FUN_1429d7680()
{
    DAT_1459db178 = DAT_1459db174;
}
}   // namespace f4m_1429d7680

// @f4 0x1429d76a0
namespace f4m_1429d76a0 {
extern float DAT_1459db174;
extern float DAT_1459db17c;

void FUN_1429d76a0()
{
    DAT_1459db17c = DAT_1459db174;
}
}   // namespace f4m_1429d76a0

// @f4 0x1429d76c0
namespace f4m_1429d76c0 {
const char* FUN_141b41fe0(void* name);
void FUN_140434400(void* factory);
int FUN_142936bcc(void (*handler)());
void FUN_142b6f340();

extern char DAT_1459db198;
extern void* DAT_1459db1a0;
extern char DAT_1459db1a8[0x50];
extern void* DAT_1459db1f8;
extern void* DAT_142cbbd30[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void FUN_1429d76c0()
{
    const char* name = FUN_141b41fe0(&DAT_1459db198);
    DAT_1459db1a0 = DAT_142cbbd30;
    DAT_1459db1f8 = 0;
    strncpy_s(DAT_1459db1a8, 0x50, name, 0x4f);
    FUN_140434400(&DAT_1459db1a0);
    FUN_142936bcc(FUN_142b6f340);
}
}   // namespace f4m_1429d76c0

// @f4 0x1429d7720
namespace f4m_1429d7720 {
extern float DAT_1459db170;
extern float DAT_1459db210;
extern float DAT_1459db214;
extern float DAT_1459db218;

void FUN_1429d7720()
{
	DAT_1459db210 = DAT_1459db170;
	DAT_1459db214 = DAT_1459db170;
	DAT_1459db218 = DAT_1459db170;
}
}   // namespace f4m_1429d7720

// @f4 0x1429d7750
namespace f4m_1429d7750 {
extern float DAT_143715e20;
extern float DAT_1459db200;
extern float DAT_1459db204;
extern float DAT_1459db208;

void FUN_1429d7750()
{
	DAT_1459db200 = DAT_143715e20;
	DAT_1459db204 = DAT_143715e20;
	DAT_1459db208 = DAT_143715e20;
}
}   // namespace f4m_1429d7750

// @f4 0x1429d7780
namespace f4m_1429d7780 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6f370();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d7780() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6f370);
}
}   // namespace f4m_1429d7780

// @f4 0x1429d77b0
namespace f4m_1429d77b0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d77b0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d77b0

// @f4 0x1429d77c0
namespace f4m_1429d77c0 {
extern uint8_t DAT_142b6f3d0;
void* FUN_142936bcc(void*);

void* FUN_1429d77c0(void) {
    return FUN_142936bcc(&DAT_142b6f3d0);
}
}   // namespace f4m_1429d77c0

// @f4 0x1429d77d0
namespace f4m_1429d77d0 {
extern uint8_t DAT_142b6f3e0;
void* FUN_142936bcc(void*);

void* FUN_1429d77d0(void) {
    return FUN_142936bcc(&DAT_142b6f3e0);
}
}   // namespace f4m_1429d77d0

// @f4 0x1429d77e0
namespace f4m_1429d77e0 {
extern uint8_t DAT_142b6f3f0;
void* FUN_142936bcc(void*);

void* FUN_1429d77e0(void) {
    return FUN_142936bcc(&DAT_142b6f3f0);
}
}   // namespace f4m_1429d77e0

// @f4 0x1429d77f0
namespace f4m_1429d77f0 {
extern uint8_t DAT_142b6f400;
void* FUN_142936bcc(void*);

void* FUN_1429d77f0(void) {
    return FUN_142936bcc(&DAT_142b6f400);
}
}   // namespace f4m_1429d77f0

// @f4 0x1429d7800
namespace f4m_1429d7800 {
extern uint8_t DAT_142b6f410;
void* FUN_142936bcc(void*);

void* FUN_1429d7800(void) {
    return FUN_142936bcc(&DAT_142b6f410);
}
}   // namespace f4m_1429d7800

// @f4 0x1429d7810
namespace f4m_1429d7810 {
extern uint8_t DAT_142b6f420;
void* FUN_142936bcc(void*);

void* FUN_1429d7810(void) {
    return FUN_142936bcc(&DAT_142b6f420);
}
}   // namespace f4m_1429d7810

// @f4 0x1429d7820
namespace f4m_1429d7820 {
// FUN_1429d7820: static initialiser: DAT_1459db22c = DAT_1459db220 * 15.

extern float DAT_1459db22c;
extern float DAT_1459db220;

void FUN_1429d7820()
{
    DAT_1459db22c = DAT_1459db220 * 15.0f;
}
}   // namespace f4m_1429d7820

// @f4 0x1429d7840
namespace f4m_1429d7840 {
extern float DAT_143715f1c;
extern float DAT_1459db220;

void FUN_1429d7840()
{
    DAT_1459db220 = DAT_143715f1c;
}
}   // namespace f4m_1429d7840

// @f4 0x1429d7860
namespace f4m_1429d7860 {
extern unsigned char DAT_1459db238[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d7860()
{
	FUN_1414a5bf0(DAT_1459db238, 0);
}
}   // namespace f4m_1429d7860

// @f4 0x1429d7870
namespace f4m_1429d7870 {
extern float DAT_143715f58;
extern float DAT_1459db234;

float FUN_1429d7870()
{
    DAT_1459db234 = 1.0f / DAT_143715f58;
    return 1.0f / DAT_143715f58;
}
}   // namespace f4m_1429d7870

// @f4 0x1429d7890
namespace f4m_1429d7890 {
extern float DAT_1459db22c;
extern float DAT_1459db230;

void FUN_1429d7890()
{
    DAT_1459db230 = DAT_1459db22c;
}
}   // namespace f4m_1429d7890

// @f4 0x1429d78b0
namespace f4m_1429d78b0 {
extern float DAT_1459db220;
extern float DAT_1459db224;

void FUN_1429d78b0()
{
    DAT_1459db224 = DAT_1459db220;
}
}   // namespace f4m_1429d78b0

// @f4 0x1429d78d0
namespace f4m_1429d78d0 {
extern float DAT_1459db220;
extern float DAT_1459db228;

void FUN_1429d78d0()
{
    DAT_1459db228 = DAT_1459db220;
}
}   // namespace f4m_1429d78d0

// @f4 0x1429d78f0
namespace f4m_1429d78f0 {
extern float DAT_1459db234;
extern float DAT_1459db250;
extern float DAT_1459db254;
extern float DAT_1459db258;

void FUN_1429d78f0()
{
	DAT_1459db250 = DAT_1459db234;
	DAT_1459db254 = DAT_1459db234;
	DAT_1459db258 = DAT_1459db234;
}
}   // namespace f4m_1429d78f0

// @f4 0x1429d7920
namespace f4m_1429d7920 {
struct Point3
{
    float x;
    float y;
    float z;
};

extern float DAT_143715f58;
extern Point3 DAT_1459db240;

void FUN_1429d7920()
{
    const float component = DAT_143715f58;
    DAT_1459db240.x = component;
    DAT_1459db240.y = component;
    DAT_1459db240.z = component;
}
}   // namespace f4m_1429d7920

// @f4 0x1429d7950
namespace f4m_1429d7950 {
extern uint8_t DAT_142b6f430;
void* FUN_142936bcc(void*);

void* FUN_1429d7950(void) {
    return FUN_142936bcc(&DAT_142b6f430);
}
}   // namespace f4m_1429d7950

// @f4 0x1429d7960
namespace f4m_1429d7960 {
struct RegistrySlot
{
    void* entry;
    uint64_t state;
};

extern RegistrySlot DAT_1438cd038[];
void FUN_142b6f440();
void FUN_142936bcc(void (*cleanup)());

void FUN_1429d7960()
{
    int32_t remaining = 0x1fffff;
    RegistrySlot* slot = DAT_1438cd038;
    do
    {
        slot->entry = 0;
        ++slot;
    } while (--remaining >= 0);

    FUN_142936bcc(FUN_142b6f440);
}
}   // namespace f4m_1429d7960

// @f4 0x1429d7990
namespace f4m_1429d7990 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d7990(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d7990

// @f4 0x1429d79a0
namespace f4m_1429d79a0 {
extern uint8_t DAT_142b6f4a0;
void* FUN_142936bcc(void*);

void* FUN_1429d79a0(void) {
    return FUN_142936bcc(&DAT_142b6f4a0);
}
}   // namespace f4m_1429d79a0

// @f4 0x1429d79b0
namespace f4m_1429d79b0 {
extern uint8_t DAT_142b6f4b0;
void* FUN_142936bcc(void*);

void* FUN_1429d79b0(void) {
    return FUN_142936bcc(&DAT_142b6f4b0);
}
}   // namespace f4m_1429d79b0

// @f4 0x1429d79c0
namespace f4m_1429d79c0 {
extern uint8_t DAT_142b6f4c0;
void* FUN_142936bcc(void*);

void* FUN_1429d79c0(void) {
    return FUN_142936bcc(&DAT_142b6f4c0);
}
}   // namespace f4m_1429d79c0

// @f4 0x1429d79d0
namespace f4m_1429d79d0 {
extern uint8_t DAT_142b6f4d0;
void* FUN_142936bcc(void*);

void* FUN_1429d79d0(void) {
    return FUN_142936bcc(&DAT_142b6f4d0);
}
}   // namespace f4m_1429d79d0

// @f4 0x1429d79e0
namespace f4m_1429d79e0 {
extern uint8_t DAT_142b6f4e0;
void* FUN_142936bcc(void*);

void* FUN_1429d79e0(void) {
    return FUN_142936bcc(&DAT_142b6f4e0);
}
}   // namespace f4m_1429d79e0

// @f4 0x1429d79f0
namespace f4m_1429d79f0 {
extern uint8_t DAT_142b6f4f0;
void* FUN_142936bcc(void*);

void* FUN_1429d79f0(void) {
    return FUN_142936bcc(&DAT_142b6f4f0);
}
}   // namespace f4m_1429d79f0

// @f4 0x1429d7a00
namespace f4m_1429d7a00 {
class BSFixedString;

extern BSFixedString DAT_1459db3d0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142b6f500();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_1429d7a00()
{
    FUN_141b41d40(&DAT_1459db3d0, "Unnamed");
    FUN_142936bcc(FUN_142b6f500);
}
}   // namespace f4m_1429d7a00

// @f4 0x1429d7a30
namespace f4m_1429d7a30 {
extern unsigned char DAT_1459db328[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6f510();

void FUN_1429d7a30()
{
    FUN_1402d1b70(DAT_1459db328, "ActorTypeCreatureDLC03_DO", 4, "Keyword - DLC03 Creature");
    FUN_142936bcc(FUN_142b6f510);
}
}   // namespace f4m_1429d7a30

// @f4 0x1429d7a70
namespace f4m_1429d7a70 {
extern unsigned char DAT_1459db360[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6f520();

void FUN_1429d7a70()
{
    FUN_1402d1b70(DAT_1459db360, "ActorTypeCreatureNukaWorld_DO", 4, "Keyword - Nuka-World Creature");
    FUN_142936bcc(FUN_142b6f520);
}
}   // namespace f4m_1429d7a70

// @f4 0x1429d7ab0
namespace f4m_1429d7ab0 {
extern unsigned char DAT_1459db280[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6f530();

void FUN_1429d7ab0()
{
    FUN_1402d1b70(DAT_1459db280, "ActorTypeHuman_DO", 4, "Keyword - Human");
    FUN_142936bcc(FUN_142b6f530);
}
}   // namespace f4m_1429d7ab0

// @f4 0x1429d7af0
namespace f4m_1429d7af0 {
extern unsigned char DAT_1459db2b8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6f540();

void FUN_1429d7af0()
{
    FUN_1402d1b70(DAT_1459db2b8, "ActorTypeSynth_DO", 4, "Keyword - Synth");
    FUN_142936bcc(FUN_142b6f540);
}
}   // namespace f4m_1429d7af0

// @f4 0x1429d7b30
namespace f4m_1429d7b30 {
extern unsigned char DAT_1459db2f0[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6f550();

void FUN_1429d7b30()
{
    FUN_1402d1b70(DAT_1459db2f0, "ActorTypeTurret_DO", 4, "Keyword - Turret");
    FUN_142936bcc(FUN_142b6f550);
}
}   // namespace f4m_1429d7b30

// @f4 0x1429d7b70
namespace f4m_1429d7b70 {
extern unsigned char DAT_1459db398[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b6f560();

void FUN_1429d7b70()
{
    FUN_1402d1b70(DAT_1459db398, "ChargenOptionSortedList", 0x5e, "A sorted list of every option available in chargen");
    FUN_142936bcc(FUN_142b6f560);
}
}   // namespace f4m_1429d7b70

// @f4 0x1429d7bb0
namespace f4m_1429d7bb0 {
extern float DAT_1459db260;
extern float DAT_142c494e8;
extern float DAT_1459db26c;

void FUN_1429d7bb0()
{
	DAT_1459db26c = DAT_142c494e8 * DAT_1459db260;
}
}   // namespace f4m_1429d7bb0

// @f4 0x1429d7bd0
namespace f4m_1429d7bd0 {
extern float DAT_143715f88;
extern float DAT_1459db260;

void FUN_1429d7bd0()
{
    DAT_1459db260 = DAT_143715f88;
}
}   // namespace f4m_1429d7bd0

// @f4 0x1429d7bf0
namespace f4m_1429d7bf0 {
extern unsigned char DAT_1459db278[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_1429d7bf0()
{
	FUN_1414a5bf0(DAT_1459db278, 0);
}
}   // namespace f4m_1429d7bf0

// @f4 0x1429d7c00
namespace f4m_1429d7c00 {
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
extern Setting DAT_143715ff0;   // INISetting "bValidateStanceData:Animation"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142b6f570();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bValidateStanceData:Animation": registers it with the INISettingCollection.
// src: STRING "bValidateStanceData:Animation" (the key of the setting at DAT_143715ff0)
void InitINISetting_bValidateStanceData_Animation()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_143715ff0);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142b6f570);
}
}   // namespace f4m_1429d7c00

// @f4 0x1429d7c60
namespace f4m_1429d7c60 {
extern float DAT_143715fbc;
extern float DAT_1459db274;

float FUN_1429d7c60()
{
    DAT_1459db274 = 1.0f / DAT_143715fbc;
    return 1.0f / DAT_143715fbc;
}
}   // namespace f4m_1429d7c60

// @f4 0x1429d7e40
namespace f4m_1429d7e40 {
extern float DAT_1459db26c;
extern float DAT_1459db270;

void FUN_1429d7e40()
{
    DAT_1459db270 = DAT_1459db26c;
}
}   // namespace f4m_1429d7e40

// @f4 0x1429d7e60
namespace f4m_1429d7e60 {
extern float DAT_1459db260;
extern float DAT_1459db264;

void FUN_1429d7e60()
{
    DAT_1459db264 = DAT_1459db260;
}
}   // namespace f4m_1429d7e60

// @f4 0x1429d7e80
namespace f4m_1429d7e80 {
extern float DAT_1459db260;
extern float DAT_1459db268;

void FUN_1429d7e80()
{
    DAT_1459db268 = DAT_1459db260;
}
}   // namespace f4m_1429d7e80

// @f4 0x1429d7ea0
namespace f4m_1429d7ea0 {
extern void* DAT_143716008;
extern void* DAT_142cbc708[];
void FUN_140151bd0(unsigned char aucType, void* apFactory);
void FUN_142b6f6b0();
int FUN_142936bcc(void (*apFunc)());

void FUN_1429d7ea0()
{
	FUN_140151bd0(0x11, &DAT_143716008);
	DAT_143716008 = DAT_142cbc708;
	FUN_142936bcc(FUN_142b6f6b0);
}
}   // namespace f4m_1429d7ea0

// @f4 0x1429d7ed0
namespace f4m_1429d7ed0 {
extern float DAT_1459db274;
extern float DAT_1459db3f0;
extern float DAT_1459db3f4;
extern float DAT_1459db3f8;

void FUN_1429d7ed0()
{
	DAT_1459db3f0 = DAT_1459db274;
	DAT_1459db3f4 = DAT_1459db274;
	DAT_1459db3f8 = DAT_1459db274;
}
}   // namespace f4m_1429d7ed0

// @f4 0x1429d7f00
namespace f4m_1429d7f00 {
extern float DAT_143715fbc;
extern float DAT_1459db3e0;
extern float DAT_1459db3e4;
extern float DAT_1459db3e8;

void FUN_1429d7f00()
{
    const float coordinate = DAT_143715fbc;
    DAT_1459db3e0 = coordinate;
    DAT_1459db3e4 = coordinate;
    DAT_1459db3e8 = coordinate;
}
}   // namespace f4m_1429d7f00

// @f4 0x1429d7f30
namespace f4m_1429d7f30 {
extern unsigned char DAT_1438cd038[];
void FUN_142b6f6e0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_1429d7f30() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142b6f6e0);
}
}   // namespace f4m_1429d7f30

// @f4 0x1429d7f60
namespace f4m_1429d7f60 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_1429d7f60(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_1429d7f60

// @f4 0x1429d7f70
namespace f4m_1429d7f70 {
extern uint8_t DAT_142b6f740;
void* FUN_142936bcc(void*);

void* FUN_1429d7f70(void) {
    return FUN_142936bcc(&DAT_142b6f740);
}
}   // namespace f4m_1429d7f70

// @f4 0x1429d7f80
namespace f4m_1429d7f80 {
extern uint8_t DAT_142b6f750;
void* FUN_142936bcc(void*);

void* FUN_1429d7f80(void) {
    return FUN_142936bcc(&DAT_142b6f750);
}
}   // namespace f4m_1429d7f80

// @f4 0x1429d7f90
namespace f4m_1429d7f90 {
extern uint8_t DAT_142b6f760;
void* FUN_142936bcc(void*);

void* FUN_1429d7f90(void) {
    return FUN_142936bcc(&DAT_142b6f760);
}
}   // namespace f4m_1429d7f90

// @f4 0x1429d7fa0
namespace f4m_1429d7fa0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern GameSettingCollectionForRegistration* DAT_1458e1030;
extern unsigned char DAT_143716230[];
void FUN_1400240b0();
void FUN_142b6f770();
int FUN_142936bcc(void (*callback)());

// src: string iStandardEmotionValue; registers the game setting and its exit handler.
int RegisterIStandardEmotionValue() {
    const uint32_t previousCategory = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;
    FUN_1400240b0();
    DAT_1458e1030->Register(DAT_143716230);
    DAT_146a8c9c0 = previousCategory;
    return FUN_142936bcc(FUN_142b6f770);
}
}   // namespace f4m_1429d7fa0
