// src/f4staging/f4blk_142a50000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142a59000
namespace f4m_142a59000 {
extern float DAT_145a050e0;
extern float DAT_145a05100;
extern float DAT_145a05104;
extern float DAT_145a05108;

void FUN_142a59000()
{
	DAT_145a05100 = DAT_145a050e0;
	DAT_145a05104 = DAT_145a050e0;
	DAT_145a05108 = DAT_145a050e0;
}
}   // namespace f4m_142a59000

// @f4 0x142a59030
namespace f4m_142a59030 {
extern float DAT_14373c514;
extern float DAT_145a050f0;
extern float DAT_145a050f4;
extern float DAT_145a050f8;

void FUN_142a59030()
{
	DAT_145a050f0 = DAT_14373c514;
	DAT_145a050f4 = DAT_14373c514;
	DAT_145a050f8 = DAT_14373c514;
}
}   // namespace f4m_142a59030

// @f4 0x142a59060
namespace f4m_142a59060 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb9890();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a59060() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb9890);
}
}   // namespace f4m_142a59060

// @f4 0x142a59090
namespace f4m_142a59090 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a59090(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a59090

// @f4 0x142a590a0
namespace f4m_142a590a0 {
extern uint8_t DAT_142bb98f0;
void* FUN_142936bcc(void*);

void* FUN_142a590a0(void) {
    return FUN_142936bcc(&DAT_142bb98f0);
}
}   // namespace f4m_142a590a0

// @f4 0x142a590b0
namespace f4m_142a590b0 {
extern uint8_t DAT_142bb9900;
void* FUN_142936bcc(void*);

void* FUN_142a590b0(void) {
    return FUN_142936bcc(&DAT_142bb9900);
}
}   // namespace f4m_142a590b0

// @f4 0x142a590c0
namespace f4m_142a590c0 {
extern uint8_t DAT_142bb9910;
void* FUN_142936bcc(void*);

void* FUN_142a590c0(void) {
    return FUN_142936bcc(&DAT_142bb9910);
}
}   // namespace f4m_142a590c0

// @f4 0x142a590d0
namespace f4m_142a590d0 {
extern uint8_t DAT_142bb9920;
void* FUN_142936bcc(void*);

void* FUN_142a590d0(void) {
    return FUN_142936bcc(&DAT_142bb9920);
}
}   // namespace f4m_142a590d0

// @f4 0x142a590e0
namespace f4m_142a590e0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9930();
extern uint64_t DAT_145a030b0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a590e0() {
    FUN_141b41ca0(&DAT_145a030b0);
    FUN_142936bcc(DAT_142bb9930);
}
}   // namespace f4m_142a590e0

// @f4 0x142a59100
namespace f4m_142a59100 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9940();
extern uint64_t DAT_1458cd128;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a59100() {
    FUN_141b41ca0(&DAT_1458cd128);
    FUN_142936bcc(DAT_142bb9940);
}
}   // namespace f4m_142a59100

// @f4 0x142a59120
namespace f4m_142a59120 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9950();
extern uint64_t DAT_145a030e0;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a59120() {
    FUN_141b41ca0(&DAT_145a030e0);
    FUN_142936bcc(DAT_142bb9950);
}
}   // namespace f4m_142a59120

// @f4 0x142a59140
namespace f4m_142a59140 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9960();
extern uint64_t DAT_1458cd050;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a59140() {
    FUN_141b41ca0(&DAT_1458cd050);
    FUN_142936bcc(DAT_142bb9960);
}
}   // namespace f4m_142a59140

// @f4 0x142a59160
namespace f4m_142a59160 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9970();
extern uint64_t DAT_145a030b8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a59160() {
    FUN_141b41ca0(&DAT_145a030b8);
    FUN_142936bcc(DAT_142bb9970);
}
}   // namespace f4m_142a59160

// @f4 0x142a59180
namespace f4m_142a59180 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9980();
extern uint64_t DAT_1458cd120;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a59180() {
    FUN_141b41ca0(&DAT_1458cd120);
    FUN_142936bcc(DAT_142bb9980);
}
}   // namespace f4m_142a59180

// @f4 0x142a591a0
namespace f4m_142a591a0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb9990();
extern uint64_t DAT_145a030e8;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a591a0() {
    FUN_141b41ca0(&DAT_145a030e8);
    FUN_142936bcc(DAT_142bb9990);
}
}   // namespace f4m_142a591a0

// @f4 0x142a591c0
namespace f4m_142a591c0 {
void FUN_141b41ca0(void* object);
void FUN_142936bcc(void (*callback)());
void DAT_142bb99a0();
extern uint64_t DAT_1458cd130;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void FUN_142a591c0() {
    FUN_141b41ca0(&DAT_1458cd130);
    FUN_142936bcc(DAT_142bb99a0);
}
}   // namespace f4m_142a591c0

// @f4 0x142a591e0
namespace f4m_142a591e0 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb99b0();

void FUN_142a591e0()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bb99b0);
}
}   // namespace f4m_142a591e0

// @f4 0x142a59200
namespace f4m_142a59200 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb99c0();

void FUN_142a59200()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bb99c0);
}
}   // namespace f4m_142a59200

// @f4 0x142a59220
namespace f4m_142a59220 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb99d0();

void FUN_142a59220()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bb99d0);
}
}   // namespace f4m_142a59220

// @f4 0x142a59240
namespace f4m_142a59240 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb99e0();

void FUN_142a59240()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bb99e0);
}
}   // namespace f4m_142a59240

// @f4 0x142a59260
namespace f4m_142a59260 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb99f0();

void FUN_142a59260()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bb99f0);
}
}   // namespace f4m_142a59260

// @f4 0x142a59280
namespace f4m_142a59280 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9a00();

void FUN_142a59280()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bb9a00);
}
}   // namespace f4m_142a59280

// @f4 0x142a592a0
namespace f4m_142a592a0 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9a10();

void FUN_142a592a0()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bb9a10);
}
}   // namespace f4m_142a592a0

// @f4 0x142a592c0
namespace f4m_142a592c0 {
extern unsigned char DAT_1458cd150[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9a20();

void FUN_142a592c0()
{
    FUN_141b41ca0(DAT_1458cd150);
    FUN_142936bcc(FUN_142bb9a20);
}
}   // namespace f4m_142a592c0

// @f4 0x142a592e0
namespace f4m_142a592e0 {
extern float DAT_145a05144;
extern float DAT_142c494e8;
extern float DAT_145a05140;

void FUN_142a592e0()
{
	DAT_145a05140 = DAT_142c494e8 * DAT_145a05144;
}
}   // namespace f4m_142a592e0

// @f4 0x142a59300
namespace f4m_142a59300 {
extern float DAT_14373c8a8;
extern float DAT_145a05144;

void FUN_142a59300()
{
    DAT_145a05144 = DAT_14373c8a8;
}
}   // namespace f4m_142a59300

// @f4 0x142a59320
namespace f4m_142a59320 {
extern unsigned char DAT_145a05158[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a59320()
{
	FUN_1414a5bf0(DAT_145a05158, 0);
}
}   // namespace f4m_142a59320

// @f4 0x142a59330
namespace f4m_142a59330 {
extern float DAT_14373c90c;
extern float DAT_145a05160;

float FUN_142a59330()
{
    DAT_145a05160 = 1.0f / DAT_14373c90c;
    return 1.0f / DAT_14373c90c;
}
}   // namespace f4m_142a59330

// @f4 0x142a59350
namespace f4m_142a59350 {
extern float DAT_145a05140;
extern float DAT_145a05154;

void FUN_142a59350()
{
    DAT_145a05154 = DAT_145a05140;
}
}   // namespace f4m_142a59350

// @f4 0x142a59370
namespace f4m_142a59370 {
extern float DAT_145a05140;
extern float DAT_145a05148;

void FUN_142a59370()
{
    DAT_145a05148 = DAT_145a05140;
}
}   // namespace f4m_142a59370

// @f4 0x142a59390
namespace f4m_142a59390 {
extern float DAT_145a05144;
extern float DAT_145a0514c;

void FUN_142a59390()
{
    DAT_145a0514c = DAT_145a05144;
}
}   // namespace f4m_142a59390

// @f4 0x142a593b0
namespace f4m_142a593b0 {
extern float DAT_145a05144;
extern float DAT_145a05150;

void FUN_142a593b0()
{
    DAT_145a05150 = DAT_145a05144;
}
}   // namespace f4m_142a593b0

// @f4 0x142a593d0
namespace f4m_142a593d0 {
extern const char* DAT_14373c8c8;
extern int DAT_1458cd1c0;
extern int DAT_1458cea88;
extern unsigned char DAT_142c49cc8[];
extern unsigned char DAT_142c4a2e0[];
extern unsigned char DAT_14373c8c0;
extern unsigned char DAT_14373c8d8;
extern void* DAT_14373c8b8;
extern void* DAT_14373c8d0;
extern void* DAT_1458cd1b8;
extern void* DAT_1458cea80;
void* FUN_142936bcc(void (*)());
void FUN_142b519d0();
void FUN_142b51ba0();

void* FUN_142a593d0()
{
    if ((DAT_1458cea88 & 1) == 0)
    {
        DAT_1458cea88 = DAT_1458cea88 | 1;
        DAT_1458cea80 = DAT_142c4a2e0;
        FUN_142936bcc(FUN_142b51ba0);
    }
    DAT_14373c8c0 = 0;
    DAT_14373c8b8 = &DAT_1458cea80;
    DAT_14373c8c8 = "CreateFakeFood";
    if ((DAT_1458cd1c0 & 1) == 0)
    {
        DAT_1458cd1c0 = DAT_1458cd1c0 | 1;
        DAT_1458cd1b8 = DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373c8d8 = 0;
    DAT_14373c8d0 = &DAT_1458cd1b8;
    return &DAT_1458cd1b8;
}
}   // namespace f4m_142a593d0

// @f4 0x142a59470
namespace f4m_142a59470 {
extern float DAT_145a05160;
extern float DAT_145a05180;
extern float DAT_145a05184;
extern float DAT_145a05188;

void FUN_142a59470()
{
	DAT_145a05180 = DAT_145a05160;
	DAT_145a05184 = DAT_145a05160;
	DAT_145a05188 = DAT_145a05160;
}
}   // namespace f4m_142a59470

// @f4 0x142a594a0
namespace f4m_142a594a0 {
extern float DAT_14373c90c;
extern float DAT_145a05170;
extern float DAT_145a05174;
extern float DAT_145a05178;

void FUN_142a594a0()
{
	DAT_145a05170 = DAT_14373c90c;
	DAT_145a05174 = DAT_14373c90c;
	DAT_145a05178 = DAT_14373c90c;
}
}   // namespace f4m_142a594a0

// @f4 0x142a594d0
namespace f4m_142a594d0 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb9a40();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a594d0() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb9a40);
}
}   // namespace f4m_142a594d0

// @f4 0x142a59500
namespace f4m_142a59500 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a59500(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a59500

// @f4 0x142a59510
namespace f4m_142a59510 {
extern uint8_t DAT_142bb9aa0;
void* FUN_142936bcc(void*);

void* FUN_142a59510(void) {
    return FUN_142936bcc(&DAT_142bb9aa0);
}
}   // namespace f4m_142a59510

// @f4 0x142a59520
namespace f4m_142a59520 {
extern uint8_t DAT_142bb9ab0;
void* FUN_142936bcc(void*);

void* FUN_142a59520(void) {
    return FUN_142936bcc(&DAT_142bb9ab0);
}
}   // namespace f4m_142a59520

// @f4 0x142a59530
namespace f4m_142a59530 {
extern uint8_t DAT_142bb9ac0;
void* FUN_142936bcc(void*);

void* FUN_142a59530(void) {
    return FUN_142936bcc(&DAT_142bb9ac0);
}
}   // namespace f4m_142a59530

// @f4 0x142a59540
namespace f4m_142a59540 {
extern uint8_t DAT_142bb9ad0;
void* FUN_142936bcc(void*);

void* FUN_142a59540(void) {
    return FUN_142936bcc(&DAT_142bb9ad0);
}
}   // namespace f4m_142a59540

// @f4 0x142a59550
namespace f4m_142a59550 {
extern uint8_t DAT_142bb9ae0;
void* FUN_142936bcc(void*);

void* FUN_142a59550(void) {
    return FUN_142936bcc(&DAT_142bb9ae0);
}
}   // namespace f4m_142a59550

// @f4 0x142a59560
namespace f4m_142a59560 {
extern uint8_t DAT_142bb9af0;
void* FUN_142936bcc(void*);

void* FUN_142a59560(void) {
    return FUN_142936bcc(&DAT_142bb9af0);
}
}   // namespace f4m_142a59560

// @f4 0x142a59570
namespace f4m_142a59570 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b00();

void FUN_142a59570()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bb9b00);
}
}   // namespace f4m_142a59570

// @f4 0x142a59590
namespace f4m_142a59590 {
extern unsigned char DAT_145a030f0[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b10();

void FUN_142a59590()
{
    FUN_141b41ca0(DAT_145a030f0);
    FUN_142936bcc(FUN_142bb9b10);
}
}   // namespace f4m_142a59590

// @f4 0x142a595b0
namespace f4m_142a595b0 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b20();

void FUN_142a595b0()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bb9b20);
}
}   // namespace f4m_142a595b0

// @f4 0x142a595d0
namespace f4m_142a595d0 {
extern unsigned char DAT_145a030f8[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b30();

void FUN_142a595d0()
{
    FUN_141b41ca0(DAT_145a030f8);
    FUN_142936bcc(FUN_142bb9b30);
}
}   // namespace f4m_142a595d0

// @f4 0x142a595f0
namespace f4m_142a595f0 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b40();

void FUN_142a595f0()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bb9b40);
}
}   // namespace f4m_142a595f0

// @f4 0x142a59610
namespace f4m_142a59610 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b50();

void FUN_142a59610()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bb9b50);
}
}   // namespace f4m_142a59610

// @f4 0x142a59630
namespace f4m_142a59630 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b60();

void FUN_142a59630()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bb9b60);
}
}   // namespace f4m_142a59630

// @f4 0x142a59650
namespace f4m_142a59650 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b70();

void FUN_142a59650()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bb9b70);
}
}   // namespace f4m_142a59650

// @f4 0x142a59670
namespace f4m_142a59670 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b80();

void FUN_142a59670()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bb9b80);
}
}   // namespace f4m_142a59670

// @f4 0x142a59690
namespace f4m_142a59690 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9b90();

void FUN_142a59690()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bb9b90);
}
}   // namespace f4m_142a59690

// @f4 0x142a596b0
namespace f4m_142a596b0 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9ba0();

void FUN_142a596b0()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bb9ba0);
}
}   // namespace f4m_142a596b0

// @f4 0x142a596d0
namespace f4m_142a596d0 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9bb0();

void FUN_142a596d0()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bb9bb0);
}
}   // namespace f4m_142a596d0

// @f4 0x142a596f0
namespace f4m_142a596f0 {
struct FixedString;
extern FixedString DAT_1458cd150;

void FUN_141b41ca0(FixedString* string);
void DAT_142bb9bc0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142a596f0()
{
    FUN_141b41ca0(&DAT_1458cd150);
    return FUN_142936bcc(DAT_142bb9bc0);
}
}   // namespace f4m_142a596f0

// @f4 0x142a59710
namespace f4m_142a59710 {
extern unsigned char DAT_145a051c8[];
void FUN_1402d1b70(void*, const char*, unsigned char, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bb9bd0();

void FUN_142a59710()
{
    FUN_1402d1b70(DAT_145a051c8, "ActionEscortWait_DO", 6, "Action for an escorting actor who is waiting for its follower(s) to catch up.");
    FUN_142936bcc(FUN_142bb9bd0);
}
}   // namespace f4m_142a59710

// @f4 0x142a59750
namespace f4m_142a59750 {
extern float DAT_145a051a0;
extern float DAT_142c494e8;
extern float DAT_145a051ac;

void FUN_142a59750()
{
	DAT_145a051ac = DAT_142c494e8 * DAT_145a051a0;
}
}   // namespace f4m_142a59750

// @f4 0x142a59770
namespace f4m_142a59770 {
extern float DAT_14373cb44;
extern float DAT_145a051a0;

void FUN_142a59770()
{
    DAT_145a051a0 = DAT_14373cb44;
}
}   // namespace f4m_142a59770

// @f4 0x142a59790
namespace f4m_142a59790 {
extern unsigned char DAT_145a051b8[];
void FUN_1414a5bf0(void* apData, int aiValue);

void FUN_142a59790()
{
	FUN_1414a5bf0(DAT_145a051b8, 0);
}
}   // namespace f4m_142a59790

// @f4 0x142a597a0
namespace f4m_142a597a0 {
extern float DAT_14373cd18;
extern float DAT_145a051c0;

float FUN_142a597a0()
{
    DAT_145a051c0 = 1.0f / DAT_14373cd18;
    return 1.0f / DAT_14373cd18;
}
}   // namespace f4m_142a597a0

// @f4 0x142a597c0
namespace f4m_142a597c0 {
extern float DAT_145a051ac;
extern float DAT_145a051b0;

void FUN_142a597c0()
{
    DAT_145a051b0 = DAT_145a051ac;
}
}   // namespace f4m_142a597c0

// @f4 0x142a597e0
namespace f4m_142a597e0 {
extern float DAT_145a051ac;
extern float DAT_145a051b4;

void FUN_142a597e0()
{
    DAT_145a051b4 = DAT_145a051ac;
}
}   // namespace f4m_142a597e0

// @f4 0x142a59800
namespace f4m_142a59800 {
extern float DAT_145a051a0;
extern float DAT_145a051a4;

void FUN_142a59800()
{
    DAT_145a051a4 = DAT_145a051a0;
}
}   // namespace f4m_142a59800

// @f4 0x142a59820
namespace f4m_142a59820 {
extern float DAT_145a051a0;
extern float DAT_145a051a8;

void FUN_142a59820()
{
    DAT_145a051a8 = DAT_145a051a0;
}
}   // namespace f4m_142a59820

// @f4 0x142a59840
namespace f4m_142a59840 {
// Fills the parameter table of a package procedure (NumberToEscort, Destination, EscortWaitDist, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char DAT_142c49cc8;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1b8;
extern uint32_t DAT_1458cd1c0;
void FUN_142b519d0();
extern const char DAT_142c49cf0;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cd1c8;
extern uint32_t DAT_1458cd1d0;
void FUN_142b519e0();
extern const char DAT_142c4b0d0;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458ceb08;
extern uint32_t DAT_1458ceb10;
void FUN_142b51d60();
extern const char DAT_142c4b6d8;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck DAT_1458cebc0;
extern uint32_t DAT_1458cebc8;
void FUN_142b52430();
extern const char DAT_142cf2de8;   // BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle> vtable  src: RTTI
extern PackageDataTypeCheck DAT_145a05130;
extern uint32_t DAT_145a05138;
void FUN_142bb9860();
extern PackageDataParam DAT_14373cb80[17];

int FUN_142936bcc(void (*function)());

void FUN_142a59840()
{
    if (!(DAT_1458cebc8 & 1))
    {
        DAT_1458cebc8 |= 1;
        DAT_1458cebc0.vtable = &DAT_142c4b6d8;
        FUN_142936bcc(FUN_142b52430);
    }
    DAT_14373cb80[0].typeCheck = &DAT_1458cebc0;
    DAT_14373cb80[0].unk10 = true;
    DAT_14373cb80[1].name = "NumberToEscort";
    if (!(DAT_1458ceb10 & 1))
    {
        DAT_1458ceb10 |= 1;
        DAT_1458ceb08.vtable = &DAT_142c4b0d0;
        FUN_142936bcc(FUN_142b51d60);
    }
    DAT_14373cb80[1].typeCheck = &DAT_1458ceb08;
    DAT_14373cb80[1].unk10 = true;
    DAT_14373cb80[2].name = "Destination";
    if (!(DAT_145a05138 & 1))
    {
        DAT_145a05138 |= 1;
        DAT_145a05130.vtable = &DAT_142cf2de8;
        FUN_142936bcc(FUN_142bb9860);
    }
    DAT_14373cb80[2].typeCheck = &DAT_145a05130;
    DAT_14373cb80[2].unk10 = true;
    DAT_14373cb80[3].name = "EscortWaitDist";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[3].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[3].unk10 = true;
    DAT_14373cb80[4].name = "FollowMinDist";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[4].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[4].unk10 = true;
    DAT_14373cb80[5].name = "FollowMaxDist";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[5].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[5].unk10 = true;
    DAT_14373cb80[6].name = "RideHorseIfPossible";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373cb80[6].typeCheck = &DAT_1458cd1b8;
    DAT_14373cb80[6].unk10 = false;
    DAT_14373cb80[7].name = "PreferPreferredPath";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373cb80[7].typeCheck = &DAT_1458cd1b8;
    DAT_14373cb80[7].unk10 = false;
    DAT_14373cb80[8].name = "RunIfBehindDist";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[8].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[8].unk10 = false;
    DAT_14373cb80[9].name = "Meander";
    if (!(DAT_1458cd1c0 & 1))
    {
        DAT_1458cd1c0 |= 1;
        DAT_1458cd1b8.vtable = &DAT_142c49cc8;
        FUN_142936bcc(FUN_142b519d0);
    }
    DAT_14373cb80[9].typeCheck = &DAT_1458cd1b8;
    DAT_14373cb80[9].unk10 = false;
    DAT_14373cb80[10].name = "MeanderMinAmplitude";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[10].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[10].unk10 = false;
    DAT_14373cb80[11].name = "MeanderMaxAmplitude";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[11].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[11].unk10 = false;
    DAT_14373cb80[12].name = "MeanderMinWavelength";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[12].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[12].unk10 = false;
    DAT_14373cb80[13].name = "MeanderMaxWavelength";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[13].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[13].unk10 = false;
    DAT_14373cb80[14].name = "SlowDownDist";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[14].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[14].unk10 = false;
    DAT_14373cb80[15].name = "WaitAnimRepeatDelayMin";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[15].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[15].unk10 = false;
    DAT_14373cb80[16].name = "WaitAnimRepeatDelayMax";
    if (!(DAT_1458cd1d0 & 1))
    {
        DAT_1458cd1d0 |= 1;
        DAT_1458cd1c8.vtable = &DAT_142c49cf0;
        FUN_142936bcc(FUN_142b519e0);
    }
    DAT_14373cb80[16].typeCheck = &DAT_1458cd1c8;
    DAT_14373cb80[16].unk10 = false;
}
}   // namespace f4m_142a59840

// @f4 0x142a59d20
namespace f4m_142a59d20 {
extern float DAT_145a051c0;
extern float DAT_145a05210;
extern float DAT_145a05214;
extern float DAT_145a05218;

void FUN_142a59d20()
{
	DAT_145a05210 = DAT_145a051c0;
	DAT_145a05214 = DAT_145a051c0;
	DAT_145a05218 = DAT_145a051c0;
}
}   // namespace f4m_142a59d20

// @f4 0x142a59d50
namespace f4m_142a59d50 {
extern float DAT_14373cd18;
extern float DAT_145a05200;
extern float DAT_145a05204;
extern float DAT_145a05208;

void FUN_142a59d50()
{
	DAT_145a05200 = DAT_14373cd18;
	DAT_145a05204 = DAT_14373cd18;
	DAT_145a05208 = DAT_14373cd18;
}
}   // namespace f4m_142a59d50

// @f4 0x142a59d80
namespace f4m_142a59d80 {
extern unsigned char DAT_1438cd038[];
void FUN_142bb9bf0();
int FUN_142936bcc(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int FUN_142a59d80() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return FUN_142936bcc(FUN_142bb9bf0);
}
}   // namespace f4m_142a59d80

// @f4 0x142a59db0
namespace f4m_142a59db0 {
extern uint8_t DAT_1438cd028;
void* FUN_141b10910(void*);

void* FUN_142a59db0(void) {
    return FUN_141b10910(&DAT_1438cd028);
}
}   // namespace f4m_142a59db0

// @f4 0x142a59dc0
namespace f4m_142a59dc0 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a59dc0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142a59dc0

// @f4 0x142a59e10
namespace f4m_142a59e10 {
extern uint8_t DAT_142bb9c50;
void* FUN_142936bcc(void*);

void* FUN_142a59e10(void) {
    return FUN_142936bcc(&DAT_142bb9c50);
}
}   // namespace f4m_142a59e10

// @f4 0x142a59e20
namespace f4m_142a59e20 {
extern uint8_t DAT_142bb9c60;
void* FUN_142936bcc(void*);

void* FUN_142a59e20(void) {
    return FUN_142936bcc(&DAT_142bb9c60);
}
}   // namespace f4m_142a59e20

// @f4 0x142a59e30
namespace f4m_142a59e30 {
extern uint8_t DAT_142bb9c70;
void* FUN_142936bcc(void*);

void* FUN_142a59e30(void) {
    return FUN_142936bcc(&DAT_142bb9c70);
}
}   // namespace f4m_142a59e30

// @f4 0x142a59e40
namespace f4m_142a59e40 {
extern uint8_t DAT_142bb9c80;
void* FUN_142936bcc(void*);

void* FUN_142a59e40(void) {
    return FUN_142936bcc(&DAT_142bb9c80);
}
}   // namespace f4m_142a59e40

// @f4 0x142a59e50
namespace f4m_142a59e50 {
extern uint8_t DAT_142bb9c90;
void* FUN_142936bcc(void*);

void* FUN_142a59e50(void) {
    return FUN_142936bcc(&DAT_142bb9c90);
}
}   // namespace f4m_142a59e50

// @f4 0x142a59e60
namespace f4m_142a59e60 {
extern uint8_t DAT_142bb9ca0;
void* FUN_142936bcc(void*);

void* FUN_142a59e60(void) {
    return FUN_142936bcc(&DAT_142bb9ca0);
}
}   // namespace f4m_142a59e60

// @f4 0x142a59e70
namespace f4m_142a59e70 {
extern unsigned char DAT_1458cd128[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9cb0();

void FUN_142a59e70()
{
    FUN_141b41ca0(DAT_1458cd128);
    FUN_142936bcc(FUN_142bb9cb0);
}
}   // namespace f4m_142a59e70

// @f4 0x142a59e90
namespace f4m_142a59e90 {
extern unsigned char DAT_145a03100[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9cc0();

void FUN_142a59e90()
{
    FUN_141b41ca0(DAT_145a03100);
    FUN_142936bcc(FUN_142bb9cc0);
}
}   // namespace f4m_142a59e90

// @f4 0x142a59eb0
namespace f4m_142a59eb0 {
extern char DAT_1458cd050[8];
void FUN_141b41ca0(void* str);
void DAT_142bb9cd0();
int FUN_142936bcc(void (*fn)());

// src: reasoned name (constructs the global empty string and registers its exit-time destructor)
int InitGlobalFixedString_1458cd050()
{
    FUN_141b41ca0(DAT_1458cd050);
    return FUN_142936bcc(DAT_142bb9cd0);
}
}   // namespace f4m_142a59eb0

// @f4 0x142a59ed0
namespace f4m_142a59ed0 {
extern unsigned char DAT_1458cd120[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9ce0();

void FUN_142a59ed0()
{
    FUN_141b41ca0(DAT_1458cd120);
    FUN_142936bcc(FUN_142bb9ce0);
}
}   // namespace f4m_142a59ed0

// @f4 0x142a59ef0
namespace f4m_142a59ef0 {
extern unsigned char DAT_145a03108[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9cf0();

void FUN_142a59ef0()
{
    FUN_141b41ca0(DAT_145a03108);
    FUN_142936bcc(FUN_142bb9cf0);
}
}   // namespace f4m_142a59ef0

// @f4 0x142a59f10
namespace f4m_142a59f10 {
extern unsigned char DAT_1458cd130[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d00();

void FUN_142a59f10()
{
    FUN_141b41ca0(DAT_1458cd130);
    FUN_142936bcc(FUN_142bb9d00);
}
}   // namespace f4m_142a59f10

// @f4 0x142a59f30
namespace f4m_142a59f30 {
extern unsigned char DAT_1458cd168[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d10();

void FUN_142a59f30()
{
    FUN_141b41ca0(DAT_1458cd168);
    FUN_142936bcc(FUN_142bb9d10);
}
}   // namespace f4m_142a59f30

// @f4 0x142a59f50
namespace f4m_142a59f50 {
extern unsigned char DAT_1458cd170[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d20();

void FUN_142a59f50()
{
    FUN_141b41ca0(DAT_1458cd170);
    FUN_142936bcc(FUN_142bb9d20);
}
}   // namespace f4m_142a59f50

// @f4 0x142a59f70
namespace f4m_142a59f70 {
extern unsigned char DAT_1458cd138[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d30();

void FUN_142a59f70()
{
    FUN_141b41ca0(DAT_1458cd138);
    FUN_142936bcc(FUN_142bb9d30);
}
}   // namespace f4m_142a59f70

// @f4 0x142a59f90
namespace f4m_142a59f90 {
extern unsigned char DAT_1458cd140[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d40();

void FUN_142a59f90()
{
    FUN_141b41ca0(DAT_1458cd140);
    FUN_142936bcc(FUN_142bb9d40);
}
}   // namespace f4m_142a59f90

// @f4 0x142a59fb0
namespace f4m_142a59fb0 {
extern unsigned char DAT_1458cd158[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d50();

void FUN_142a59fb0()
{
    FUN_141b41ca0(DAT_1458cd158);
    FUN_142936bcc(FUN_142bb9d50);
}
}   // namespace f4m_142a59fb0

// @f4 0x142a59fd0
namespace f4m_142a59fd0 {
extern unsigned char DAT_1458cd160[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d60();

void FUN_142a59fd0()
{
    FUN_141b41ca0(DAT_1458cd160);
    FUN_142936bcc(FUN_142bb9d60);
}
}   // namespace f4m_142a59fd0

// @f4 0x142a59ff0
namespace f4m_142a59ff0 {
extern unsigned char DAT_1458cd148[];
void FUN_141b41ca0(void*);
void FUN_142936bcc(void (*)());
void FUN_142bb9d70();

void FUN_142a59ff0()
{
    FUN_141b41ca0(DAT_1458cd148);
    FUN_142936bcc(FUN_142bb9d70);
}
}   // namespace f4m_142a59ff0
