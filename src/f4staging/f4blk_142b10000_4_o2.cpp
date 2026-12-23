// src/f4staging/f4blk_142b10000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14060
namespace f4m_142b14060 {
extern const char* DAT_146576e50;
extern const char* DAT_146576e58;
extern void* DAT_146576e60;
extern void* DAT_146576e68;
extern void* DAT_146576e70;
extern unsigned __int64 DAT_146576e78;
void* FUN_141e12c00();
void FUN_141e12bd0(void* apObject);
void FUN_141e12bf0(void* apObject);

void FUN_142b14060()
{
	void* pType = FUN_141e12c00();
	DAT_146576e50 = "hkaFootstepAnalysisInfoContainer";
	DAT_146576e58 = "!hkaFootstepAnalysisInfoContainer";
	DAT_146576e60 = FUN_141e12bd0;
	DAT_146576e68 = FUN_141e12bf0;
	DAT_146576e70 = pType;
	DAT_146576e78 = 0x20;
}
}   // namespace f4m_142b14060

// @f4 0x142b140c0
namespace f4m_142b140c0 {
extern const void* DAT_146576dd0;
extern const void* DAT_146576dd8;
extern void (*DAT_146576de0)();
extern void (*DAT_146576de8)();
extern void* DAT_146576df0;
extern unsigned __int64 DAT_146576df8;
extern char DAT_142e98850[];
extern char DAT_142e98868[];
void* FUN_141e12ba0();
void FUN_141e12b70();
void FUN_141e12b90();

void FUN_142b140c0()
{
	void* pResult = FUN_141e12ba0();
	DAT_146576dd0 = DAT_142e98850;
	DAT_146576dd8 = DAT_142e98868;
	DAT_146576de0 = FUN_141e12b70;
	DAT_146576de8 = FUN_141e12b90;
	DAT_146576df0 = pResult;
	DAT_146576df8 = 0xd0;
}
}   // namespace f4m_142b140c0

// @f4 0x142b14120
namespace f4m_142b14120 {
extern unsigned char DAT_142e988e0[];
extern unsigned char DAT_145b08cf0[];
extern unsigned char DAT_146576e80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b14120()
{
    FUN_1414ff350(DAT_146576e80, "hkaInterleavedUncompressedAnimation", DAT_145b08cf0, 88, 0, 0, 0, 0, DAT_142e988e0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b14120

// @f4 0x142b14190
namespace f4m_142b14190 {
extern const void* DAT_146576ed0;
extern const void* DAT_146576ed8;
extern void (*DAT_146576ee0)();
extern void (*DAT_146576ee8)();
extern void* DAT_146576ef0;
extern unsigned __int64 DAT_146576ef8;
extern char DAT_142dddb70[];
extern char DAT_142e989e0[];
void* FUN_141e131f0();
void FUN_141e131c0();
void FUN_141e131e0();

void FUN_142b14190()
{
	void* pResult = FUN_141e131f0();
	DAT_146576ed0 = DAT_142dddb70;
	DAT_146576ed8 = DAT_142e989e0;
	DAT_146576ee0 = FUN_141e131c0;
	DAT_146576ee8 = FUN_141e131e0;
	DAT_146576ef0 = pResult;
	DAT_146576ef8 = 0x58;
}
}   // namespace f4m_142b14190

// @f4 0x142b141f0
namespace f4m_142b141f0 {
extern unsigned char DAT_142e98a40[];
extern unsigned char DAT_142e98a70[];
extern unsigned char DAT_145b08cf0[];
extern unsigned char DAT_146576f00[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b141f0()
{
    FUN_1414ff350(DAT_146576f00, "hkaLosslessCompressedAnimation", DAT_145b08cf0, 224, 0, 0, DAT_142e98a40, 1, DAT_142e98a70, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b141f0

// @f4 0x142b14260
namespace f4m_142b14260 {
extern const void* DAT_146576f50;
extern const void* DAT_146576f58;
extern void (*DAT_146576f60)();
extern void (*DAT_146576f68)();
extern void* DAT_146576f70;
extern unsigned __int64 DAT_146576f78;
extern char DAT_142e98e20[];
extern char DAT_142e98e40[];
void* FUN_141e133a0();
void FUN_141e13370();
void FUN_141e13390();

void FUN_142b14260()
{
	void* pResult = FUN_141e133a0();
	DAT_146576f50 = DAT_142e98e20;
	DAT_146576f58 = DAT_142e98e40;
	DAT_146576f60 = FUN_141e13370;
	DAT_146576f68 = FUN_141e13390;
	DAT_146576f70 = pResult;
	DAT_146576f78 = 0xe0;
}
}   // namespace f4m_142b14260

// @f4 0x142b142c0
namespace f4m_142b142c0 {
extern unsigned char DAT_142e98ea0[];
extern unsigned char DAT_142e98ed0[];
extern unsigned char DAT_146576c80[];
extern unsigned char DAT_146576f80[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b142c0()
{
    FUN_1414ff350(DAT_146576f80, "hkaParameterizedAnimationReferenceFrame", DAT_146576c80, 128, 0, 0, DAT_142e98ea0, 1, DAT_142e98ed0, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b142c0

// @f4 0x142b14330
namespace f4m_142b14330 {
extern const void* DAT_146576fd0;
extern const void* DAT_146576fd8;
extern void (*DAT_146576fe0)();
extern void (*DAT_146576fe8)();
extern void* DAT_146576ff0;
extern unsigned __int64 DAT_146576ff8;
extern char DAT_142e98fd0[];
extern char DAT_142e98ff8[];
void* FUN_141e13780();
void FUN_141e13750();
void FUN_141e13770();

void FUN_142b14330()
{
	void* pResult = FUN_141e13780();
	DAT_146576fd0 = DAT_142e98fd0;
	DAT_146576fd8 = DAT_142e98ff8;
	DAT_146576fe0 = FUN_141e13750;
	DAT_146576fe8 = FUN_141e13770;
	DAT_146576ff0 = pResult;
	DAT_146576ff8 = 0x80;
}
}   // namespace f4m_142b14330

// @f4 0x142b14390
namespace f4m_142b14390 {
extern unsigned char DAT_142e99030[];
extern unsigned char DAT_142e99310[];
extern unsigned char DAT_145b08cf0[];
extern unsigned char DAT_146577050[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void FUN_142b14390()
{
    FUN_1414ff350(DAT_146577050, "hkaPredictiveCompressedAnimation", DAT_145b08cf0, 192, 0, 0, DAT_142e99310, 3, DAT_142e99030, 11, 0, 0, 0, 1);
}
}   // namespace f4m_142b14390

// @f4 0x142b14410
namespace f4m_142b14410 {
extern unsigned char DAT_142e99390[];
extern unsigned char DAT_146577000[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b14410()
{
    FUN_1414ff350(DAT_146577000, "hkaPredictiveCompressedAnimationTrackCompressionParams", 0, 32, 0, 0, 0, 0, DAT_142e99390, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142b14410

// @f4 0x142b14470
namespace f4m_142b14470 {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo DAT_1465770a0;
void FUN_141e13970(void* object, int finishing);
void FUN_141e13990(void* object);
const void* FUN_141e139a0();

void FUN_142b14470()
{
    const void* animationVtable = FUN_141e139a0();
    DAT_1465770a0.name = "hkaPredictiveCompressedAnimation";
    DAT_1465770a0.scopedName = "!hkaPredictiveCompressedAnimation";
    DAT_1465770a0.finish = FUN_141e13970;
    DAT_1465770a0.cleanup = FUN_141e13990;
    DAT_1465770a0.vtable = animationVtable;
    DAT_1465770a0.objectSize = 0xc0;
}
}   // namespace f4m_142b14470

// @f4 0x142b144d0
namespace f4m_142b144d0 {
extern unsigned char DAT_142e998d0[];
extern unsigned char DAT_145b08cf0[];
extern unsigned char DAT_146577120[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b144d0()
{
    FUN_1414ff350(DAT_146577120, "hkaQuantizedAnimation", DAT_145b08cf0, 88, 0, 0, 0, 0, DAT_142e998d0, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b144d0

// @f4 0x142b14540
namespace f4m_142b14540 {
extern unsigned char DAT_142e99950[];
extern unsigned char DAT_1465770d0[];

void FUN_1414ff350(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b14540()
{
    FUN_1414ff350(DAT_1465770d0, "hkaQuantizedAnimationTrackCompressionParams", 0, 16, 0, 0, 0, 0, DAT_142e99950, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b14540

// @f4 0x142b145a0
namespace f4m_142b145a0 {
extern const void* DAT_146577170;
extern const void* DAT_146577178;
extern void (*DAT_146577180)();
extern void (*DAT_146577188)();
extern void* DAT_146577190;
extern unsigned __int64 DAT_146577198;
extern char DAT_142e99b00[];
extern char DAT_142e99b18[];
void* FUN_141e13a30();
void FUN_141e13a00();
void FUN_141e13a20();

void FUN_142b145a0()
{
	void* pResult = FUN_141e13a30();
	DAT_146577170 = DAT_142e99b00;
	DAT_146577178 = DAT_142e99b18;
	DAT_146577180 = FUN_141e13a00;
	DAT_146577188 = FUN_141e13a20;
	DAT_146577190 = pResult;
	DAT_146577198 = 0x58;
}
}   // namespace f4m_142b145a0

// @f4 0x142b14600
namespace f4m_142b14600 {
extern unsigned char DAT_142e99b30[];
extern unsigned char DAT_145b08cf0[];
extern unsigned char DAT_1465771a0[];

void FUN_1414ff350(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void FUN_142b14600()
{
    FUN_1414ff350(DAT_1465771a0, "hkaReferencePoseAnimation", DAT_145b08cf0, 64, 0, 0, 0, 0, DAT_142e99b30, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142b14600

// @f4 0x142b14670
namespace f4m_142b14670 {
extern const char* DAT_1465771f0;
extern const char* DAT_1465771f8;
extern void* DAT_146577200;
extern void* DAT_146577208;
extern void* DAT_146577210;
extern unsigned __int64 DAT_146577218;
void* FUN_141e13b70();
void FUN_141e13b40(void* apObject);
void FUN_141e13b60(void* apObject);

void FUN_142b14670()
{
	void* pType = FUN_141e13b70();
	DAT_1465771f0 = "hkaReferencePoseAnimation";
	DAT_1465771f8 = "!hkaReferencePoseAnimation";
	DAT_146577200 = FUN_141e13b40;
	DAT_146577208 = FUN_141e13b60;
	DAT_146577210 = pType;
	DAT_146577218 = 0x40;
}
}   // namespace f4m_142b14670

// @f4 0x142b146d0
namespace f4m_142b146d0 {
extern float DAT_14386364c;
extern float DAT_146577220;

// Derives one global setting from another at startup.
void FUN_142b146d0()
{
    DAT_146577220 = 1.0f / DAT_14386364c;
}
}   // namespace f4m_142b146d0

// @f4 0x142b146f0
namespace f4m_142b146f0 {
extern float DAT_143863680;
extern float DAT_146577230;

// Derives one global setting from another at startup.
void FUN_142b146f0()
{
    DAT_146577230 = 1.0f / DAT_143863680;
}
}   // namespace f4m_142b146f0

// @f4 0x142b14780
namespace f4m_142b14780 {
extern float DAT_146577230;
extern float DAT_146577240;
extern float DAT_146577244;
extern float DAT_146577248;

void FUN_142b14780()
{
	DAT_146577240 = DAT_146577230;
	DAT_146577244 = DAT_146577230;
	DAT_146577248 = DAT_146577230;
}
}   // namespace f4m_142b14780

// @f4 0x142b147b0
namespace f4m_142b147b0 {
extern float DAT_1438636d8;
extern float DAT_146577250;

// Derives one global setting from another at startup.
void FUN_142b147b0()
{
    DAT_146577250 = 1.0f / DAT_1438636d8;
}
}   // namespace f4m_142b147b0

// @f4 0x142b147d0
namespace f4m_142b147d0 {
extern float DAT_146577250;
extern float DAT_146577260;
extern float DAT_146577264;
extern float DAT_146577268;

void FUN_142b147d0()
{
	DAT_146577260 = DAT_146577250;
	DAT_146577264 = DAT_146577250;
	DAT_146577268 = DAT_146577250;
}
}   // namespace f4m_142b147d0

// @f4 0x142b14800
namespace f4m_142b14800 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* DAT_145edb528;
extern char DAT_143863718[];
void FUN_140024120();
void FUN_142c00960();
int FUN_142936bcc(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
void RegisterStaticEntry_143863718()
{
    uint32_t savedContext = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Register(DAT_143863718);
    DAT_146a8c9c0 = savedContext;
    FUN_142936bcc(FUN_142c00960);
}
}   // namespace f4m_142b14800

// @f4 0x142b14860
namespace f4m_142b14860 {
extern float DAT_143863710;
extern float DAT_146577270;

// Derives one global setting from another at startup.
void FUN_142b14860()
{
    DAT_146577270 = 1.0f / DAT_143863710;
}
}   // namespace f4m_142b14860

// @f4 0x142b14960
namespace f4m_142b14960 {
extern float DAT_146577270;
extern float DAT_146577280; // three consecutive floats (a vector)
extern float DAT_146577284;
extern float DAT_146577288;

// Start-up initialiser: fills a three-component vector with one value.
void FUN_142b14960()
{
    float value = DAT_146577270;
    DAT_146577280 = value;
    DAT_146577284 = value;
    DAT_146577288 = value;
}
}   // namespace f4m_142b14960

// @f4 0x142b14990
namespace f4m_142b14990 {
extern float DAT_143863790;
extern float DAT_146577290;

// Derives one global setting from another at startup.
void FUN_142b14990()
{
    DAT_146577290 = 1.0f / DAT_143863790;
}
}   // namespace f4m_142b14990

// @f4 0x142b149b0
namespace f4m_142b149b0 {
extern float DAT_146577290;
extern float DAT_1465772a0;
extern float DAT_1465772a4;
extern float DAT_1465772a8;

void FUN_142b149b0()
{
	DAT_1465772a0 = DAT_146577290;
	DAT_1465772a4 = DAT_146577290;
	DAT_1465772a8 = DAT_146577290;
}
}   // namespace f4m_142b149b0

// @f4 0x142b149e0
namespace f4m_142b149e0 {
class BSFixedString;

extern BSFixedString DAT_1465772c0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c00a20();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b149e0()
{
    FUN_141b41d40(&DAT_1465772c0, "P-CCStabilityBack");
    FUN_142936bcc(FUN_142c00a20);
}
}   // namespace f4m_142b149e0

// @f4 0x142b14a10
namespace f4m_142b14a10 {
class BSFixedString;

extern BSFixedString DAT_1465772b8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c00a30();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b14a10()
{
    FUN_141b41d40(&DAT_1465772b8, "P-CCStabilityFront");
    FUN_142936bcc(FUN_142c00a30);
}
}   // namespace f4m_142b14a10

// @f4 0x142b14a40
namespace f4m_142b14a40 {
class BSFixedString;

extern BSFixedString DAT_1465772c8;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c00a40();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b14a40()
{
    FUN_141b41d40(&DAT_1465772c8, "P-CCStabilityLeft");
    FUN_142936bcc(FUN_142c00a40);
}
}   // namespace f4m_142b14a40

// @f4 0x142b14a70
namespace f4m_142b14a70 {
class BSFixedString;

extern BSFixedString DAT_1465772d0;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c00a50();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b14a70()
{
    FUN_141b41d40(&DAT_1465772d0, "P-CCStabilityRight");
    FUN_142936bcc(FUN_142c00a50);
}
}   // namespace f4m_142b14a70

// @f4 0x142b14aa0
namespace f4m_142b14aa0 {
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
extern Setting DAT_1438637d8;   // INISetting "bUseCastFromOffset:Havok"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c00a60();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCastFromOffset:Havok": registers it with the INISettingCollection.
// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at DAT_1438637d8)
void InitINISetting_bUseCastFromOffset_Havok()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438637d8);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c00a60);
}
}   // namespace f4m_142b14aa0

// @f4 0x142b14b00
namespace f4m_142b14b00 {
extern float DAT_1438637cc;
extern float DAT_1465772b0;

// Derives one global setting from another at startup.
void FUN_142b14b00()
{
    DAT_1465772b0 = 1.0f / DAT_1438637cc;
}
}   // namespace f4m_142b14b00

// @f4 0x142b14b20
namespace f4m_142b14b20 {
extern float DAT_1465772b0;
extern float DAT_1465772e0;
extern float DAT_1465772e4;
extern float DAT_1465772e8;

void FUN_142b14b20()
{
	DAT_1465772e0 = DAT_1465772b0;
	DAT_1465772e4 = DAT_1465772b0;
	DAT_1465772e8 = DAT_1465772b0;
}
}   // namespace f4m_142b14b20

// @f4 0x142b14b50
namespace f4m_142b14b50 {
extern float DAT_1438638b0;
extern float DAT_146577310;

// Derives one global setting from another at startup.
void FUN_142b14b50()
{
    DAT_146577310 = 1.0f / DAT_1438638b0;
}
}   // namespace f4m_142b14b50

// @f4 0x142b14b70
namespace f4m_142b14b70 {
extern float DAT_142e9aef0;
extern float DAT_146577314;
extern __m128 DAT_142db9e00;
extern __m128 DAT_142db9e40;
extern __m128 DAT_142db9e50;
extern __m128 DAT_142db9e60;
extern __m128 DAT_142db9e70;
extern __m128 DAT_142db9e80;
extern __m128 DAT_142db9da0;
extern __m128 DAT_142db9db0;
extern __m128 DAT_142db9dc0;
extern __m128 DAT_142db9dd0;
extern __m128 DAT_142db9de0;
extern __m128 DAT_142db9df0;
extern __m128 DAT_142db9eb0;
extern __m128i DAT_142db9ec0;

void FUN_142b14b70()
{
    float degValue = DAT_142e9aef0;
    __m128 deg = _mm_load_ss(&degValue);
    __m128 c0 = DAT_142db9e00;
    __m128 c1 = DAT_142db9e40;
    __m128 c2 = DAT_142db9e50;
    __m128i magic = DAT_142db9ec0;
    __m128 v0 = _mm_andnot_ps(c0, deg);
    __m128 v1 = _mm_mul_ps(c1, v0);
    __m128i q = _mm_add_epi32(_mm_cvttps_epi32(v1), magic);
    __m128 c4 = DAT_142db9e60;
    __m128i magic2 = _mm_add_epi32(magic, magic);
    __m128i part = _mm_andnot_si128(magic, q);
    __m128 c5 = DAT_142db9e70;
    __m128 f = _mm_cvtepi32_ps(part);
    __m128i part2 = _mm_sub_epi32(part, magic2);
    __m128i part3 = _mm_and_si128(part2, magic2);
    __m128i magic4 = _mm_add_epi32(magic2, magic2);
    __m128 acc0 = _mm_mul_ps(c4, f);
    __m128 acc1 = _mm_mul_ps(c5, f);
    __m128 angle = _mm_mul_ps(c2, f);
    angle = _mm_add_ps(angle, v0);
    __m128i sign = _mm_andnot_si128(part2, magic4);
    angle = _mm_add_ps(angle, acc0);
    __m128 zero = _mm_setzero_ps();
    sign = _mm_slli_epi32(sign, 29);
    angle = _mm_add_ps(angle, acc1);
    __m128i eq = _mm_cmpeq_epi32(part3, _mm_castps_si128(zero));
    __m128 mask = _mm_castsi128_ps(eq);
    __m128 sq = _mm_mul_ps(angle, angle);
    __m128 polyB = _mm_mul_ps(sq, DAT_142db9eb0);
    __m128 polyC = _mm_mul_ps(sq, DAT_142db9dd0);
    polyC = _mm_add_ps(polyC, DAT_142db9de0);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_add_ps(polyC, DAT_142db9df0);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_mul_ps(polyC, sq);
    polyC = _mm_sub_ps(polyC, polyB);
    __m128 polyD = _mm_mul_ps(sq, DAT_142db9da0);
    polyC = _mm_add_ps(polyC, DAT_142db9e80);
    polyD = _mm_add_ps(polyD, DAT_142db9db0);
    mask = _mm_andnot_ps(mask, polyC);
    polyD = _mm_mul_ps(polyD, sq);
    polyD = _mm_add_ps(polyD, DAT_142db9dc0);
    polyD = _mm_mul_ps(polyD, sq);
    polyD = _mm_mul_ps(polyD, angle);
    polyD = _mm_add_ps(polyD, angle);
    polyD = _mm_and_ps(polyD, _mm_castsi128_ps(eq));
    mask = _mm_or_ps(mask, polyD);
    mask = _mm_min_ps(mask, DAT_142db9e80);
    mask = _mm_xor_ps(mask, _mm_castsi128_ps(sign));
    _mm_store_ss(&DAT_146577314, mask);
}
}   // namespace f4m_142b14b70

// @f4 0x142b14cb0
namespace f4m_142b14cb0 {
extern float DAT_146577310;
extern float DAT_146577320;
extern float DAT_146577324;
extern float DAT_146577328;

void FUN_142b14cb0()
{
	DAT_146577320 = DAT_146577310;
	DAT_146577324 = DAT_146577310;
	DAT_146577328 = DAT_146577310;
}
}   // namespace f4m_142b14cb0

// @f4 0x142b14ce0
namespace f4m_142b14ce0 {
// Runtime class information of the Ni object system (NiRTTI): name and parent.
struct NiRTTI
{
    const char* name;
    const NiRTTI* baseRTTI;
};

extern NiRTTI DAT_146577338;
extern NiRTTI DAT_145c08e80;

void FUN_141ba6400(NiRTTI* rtti, const char* name, const NiRTTI* baseRTTI);

// Dynamic initializer: the class information of bhkCharacterProxy.
void FUN_142b14ce0()
{
    FUN_141ba6400(&DAT_146577338, "bhkCharacterProxy", &DAT_145c08e80);
}
}   // namespace f4m_142b14ce0

// @f4 0x142b14d00
namespace f4m_142b14d00 {
extern float DAT_1438638ec;
extern float DAT_146577334;

// Derives one global setting from another at startup.
void FUN_142b14d00()
{
    DAT_146577334 = 1.0f / DAT_1438638ec;
}
}   // namespace f4m_142b14d00

// @f4 0x142b14d20
namespace f4m_142b14d20 {
extern float DAT_146577334;
extern float DAT_146577350;
extern float DAT_146577354;
extern float DAT_146577358;

void FUN_142b14d20()
{
	DAT_146577350 = DAT_146577334;
	DAT_146577354 = DAT_146577334;
	DAT_146577358 = DAT_146577334;
}
}   // namespace f4m_142b14d20

// @f4 0x142b14d50
namespace f4m_142b14d50 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146577368;
extern TypeInfo DAT_145c08e80;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkCharacterRigidBody type by name.  src: STRING "bhkCharacterRigidBody"
void FUN_142b14d50()
{
    FUN_141ba6400(&DAT_146577368, "bhkCharacterRigidBody", &DAT_145c08e80);
}
}   // namespace f4m_142b14d50

// @f4 0x142b14d70
namespace f4m_142b14d70 {
extern int DAT_14657737c;

void FUN_142b14d70()
{
    DAT_14657737c = 0;
}
}   // namespace f4m_142b14d70

// @f4 0x142b14d80
namespace f4m_142b14d80 {
extern float DAT_143863924;
extern float DAT_146577364;

// Derives one global setting from another at startup.
void FUN_142b14d80()
{
    DAT_146577364 = 1.0f / DAT_143863924;
}
}   // namespace f4m_142b14d80

// @f4 0x142b14da0
namespace f4m_142b14da0 {
extern float DAT_146577364;
extern float DAT_146577380;
extern float DAT_146577384;
extern float DAT_146577388;

void FUN_142b14da0()
{
	DAT_146577380 = DAT_146577364;
	DAT_146577384 = DAT_146577364;
	DAT_146577388 = DAT_146577364;
}
}   // namespace f4m_142b14da0

// @f4 0x142b14dd0
namespace f4m_142b14dd0 {
class BSFixedString;

extern BSFixedString DAT_146577398;
extern void FUN_141b41d40(BSFixedString* value, const char* text);
extern void FUN_142c00aa0();
extern int FUN_142936bcc(void (*cleanup)());

void FUN_142b14dd0()
{
    FUN_141b41d40(&DAT_146577398, "bhkThreadMemorySource");
    FUN_142936bcc(FUN_142c00aa0);
}
}   // namespace f4m_142b14dd0

// @f4 0x142b14e00
namespace f4m_142b14e00 {
extern "C" {
    extern void* DAT_145b06c80;
    extern void* DAT_143864528;
    extern float DAT_143864518;
}

void FUN_142b14e00() {
    void* temp = DAT_145b06c80;
    DAT_143864528 = temp;
    DAT_145b06c80 = (void*)&DAT_143864518;
}
}   // namespace f4m_142b14e00

// @f4 0x142b14e20
namespace f4m_142b14e20 {
// Four 32-bit values stored together.  src: reasoned name
struct Quad {
    int32_t first;   // 0x00
    int32_t second;  // 0x04
    int32_t third;   // 0x08
    int32_t fourth;  // 0x0c
};

extern "C" Quad* FUN_141ef6e90(Quad* self, int32_t first, int32_t second, int32_t third,
                               int32_t fourth);
extern "C" Quad DAT_1465773b8;

// Zeroes the shared quad.  src: reasoned name
void ResetQuad()
{
    FUN_141ef6e90(&DAT_1465773b8, 0, 0, 0, 0);
}
}   // namespace f4m_142b14e20

// @f4 0x142b14e50
namespace f4m_142b14e50 {
struct GlobalObject;
extern GlobalObject DAT_1465773c8;
void FUN_141f92890(GlobalObject* object);
void FUN_142c00ab0();
int FUN_142936bcc(void (*function)());

// Constructs a global object and schedules its destruction.
int FUN_142b14e50()
{
    FUN_141f92890(&DAT_1465773c8);
    return FUN_142936bcc(FUN_142c00ab0);
}
}   // namespace f4m_142b14e50

// @f4 0x142b14e70
namespace f4m_142b14e70 {
extern __m128 DAT_142eab0e0;
extern __m128 DAT_1465773f0;

// src: REASONED; Copies the static scalar value.
void FUN_142b14e70() {
    DAT_1465773f0 = DAT_142eab0e0;
}
}   // namespace f4m_142b14e70

// @f4 0x142b14e80
namespace f4m_142b14e80 {
extern __m128 DAT_142c4c7e0;
extern __m128 DAT_146577410;

// src: REASONED; Copies the static scalar value.
void FUN_142b14e80() {
    DAT_146577410 = DAT_142c4c7e0;
}
}   // namespace f4m_142b14e80

// @f4 0x142b14e90
namespace f4m_142b14e90 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b14e90()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b14e90

// @f4 0x142b14ee0
namespace f4m_142b14ee0 {
extern int DAT_1465774c4;

void FUN_142b14ee0()
{
    DAT_1465774c4 = 0;
}
}   // namespace f4m_142b14ee0

// @f4 0x142b14f40
namespace f4m_142b14f40 {
extern unsigned char DAT_1465774b8[];
void FUN_141b10910(void*);

void FUN_142b14f40()
{
    FUN_141b10910(DAT_1465774b8);
}
}   // namespace f4m_142b14f40

// @f4 0x142b14f50
namespace f4m_142b14f50 {
extern unsigned char DAT_1465774b0[];
void FUN_141b10910(void*);

void FUN_142b14f50()
{
    FUN_141b10910(DAT_1465774b0);
}
}   // namespace f4m_142b14f50

// @f4 0x142b14f60
namespace f4m_142b14f60 {
extern float DAT_1458d0810[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b14f60()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            DAT_1458d0810[row][col] = 0.0f;
    DAT_1458d0810[0][0] = 1.0f;
    DAT_1458d0810[1][1] = 1.0f;
    DAT_1458d0810[2][2] = 1.0f;
}
}   // namespace f4m_142b14f60
