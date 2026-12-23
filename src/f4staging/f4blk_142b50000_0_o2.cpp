// src/f4staging/f4blk_142b50000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x142b50040
namespace f4m_142b50040 {
void FUN_142936bcc(void (*)());
void FUN_142c0ba70();

void FUN_142b50040()
{
    FUN_142936bcc(FUN_142c0ba70);
}
}   // namespace f4m_142b50040

// @f4 0x142b50050
namespace f4m_142b50050 {
void FUN_142936bcc(void (*)());
void FUN_142c0ba80();

void FUN_142b50050()
{
    FUN_142936bcc(FUN_142c0ba80);
}
}   // namespace f4m_142b50050

// @f4 0x142b50060
namespace f4m_142b50060 {
void FUN_142936bcc(void (*)());
void FUN_142c0ba90();

void FUN_142b50060()
{
    FUN_142936bcc(FUN_142c0ba90);
}
}   // namespace f4m_142b50060

// @f4 0x142b50070
namespace f4m_142b50070 {
void FUN_142936bcc(void (*)());
void FUN_142c0baa0();

void FUN_142b50070()
{
    FUN_142936bcc(FUN_142c0baa0);
}
}   // namespace f4m_142b50070

// @f4 0x142b50080
namespace f4m_142b50080 {
struct IniSetting;

struct SettingCollection
{
    virtual void Destroy();
    virtual void Add(IniSetting* setting);
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern SettingCollection* DAT_145edb528;
extern IniSetting DAT_1438cbb00;

void FUN_140024120();
void FUN_142c0bab0();
int FUN_142936bcc(void (*cleanup)());

int FUN_142b50080()
{
    int32_t* context = &DAT_146a8c9c0;
    int32_t previous = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438cbb00);
    *context = previous;

    return FUN_142936bcc(FUN_142c0bab0);
}
}   // namespace f4m_142b50080

// @f4 0x142b500e0
namespace f4m_142b500e0 {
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
extern Setting DAT_1438cbb18;   // INISetting "bDoHUDQuadsMerge:Display"
void FUN_140024120();   // creates the INISettingCollection singleton on first use
void FUN_142c0baf0();   // the setting's atexit destructor
int FUN_142936bcc(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDoHUDQuadsMerge:Display": registers it with the INISettingCollection.
// src: STRING "bDoHUDQuadsMerge:Display" (the key of the setting at DAT_1438cbb18)
void InitINISetting_bDoHUDQuadsMerge_Display()
{
    unsigned int uiSaved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    DAT_145edb528->Add(&DAT_1438cbb18);
    DAT_146a8c9c0 = uiSaved;
    FUN_142936bcc(FUN_142c0baf0);
}
}   // namespace f4m_142b500e0

// @f4 0x142b502b0
namespace f4m_142b502b0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_146733698;
extern TypeInfo DAT_145c0a0f0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebrisInstanceDataOwner type by name.  src: STRING "DebrisInstanceDataOwner"
void FUN_142b502b0()
{
    FUN_141ba6400(&DAT_146733698, "DebrisInstanceDataOwner", &DAT_145c0a0f0);
}
}   // namespace f4m_142b502b0

// @f4 0x142b502d0
namespace f4m_142b502d0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DAT_1467336a8;
extern TypeInfo DAT_1467331d0;
void FUN_141ba6400(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLODMultiIndexTriShape type by name.  src: STRING "BSLODMultiIndexTriShape"
void FUN_142b502d0()
{
    FUN_141ba6400(&DAT_1467336a8, "BSLODMultiIndexTriShape", &DAT_1467331d0);
}
}   // namespace f4m_142b502d0

// @f4 0x142b502f0
namespace f4m_142b502f0 {
void FUN_142936bcc(void* object);
extern char DAT_142c0bc20;

void FUN_142b502f0()
{
    FUN_142936bcc(&DAT_142c0bc20);
}
}   // namespace f4m_142b502f0

// @f4 0x142b50300
namespace f4m_142b50300 {
void FUN_142936bcc(void* object);
extern char DAT_142c0bc30;

void FUN_142b50300()
{
    FUN_142936bcc(&DAT_142c0bc30);
}
}   // namespace f4m_142b50300

// @f4 0x142b50310
namespace f4m_142b50310 {
void FUN_142936bcc(void (*)());
void FUN_142c0bc40();

void FUN_142b50310()
{
    FUN_142936bcc(FUN_142c0bc40);
}
}   // namespace f4m_142b50310

// @f4 0x142b50320
namespace f4m_142b50320 {
extern __m128 DAT_1430a0900;
extern __m128 DAT_146733700;

// src: REASONED; Copies the static scalar value.
void FUN_142b50320() {
    DAT_146733700 = DAT_1430a0900;
}
}   // namespace f4m_142b50320

// @f4 0x142b50330
namespace f4m_142b50330 {
extern const __m128i DAT_1430a0b80;
extern __m128i DAT_146733720;

// Copies the 16-byte constant at 0x1430a0b80 into 0x146733720.
void FUN_142b50330()
{
    DAT_146733720 = DAT_1430a0b80;
}
}   // namespace f4m_142b50330

// @f4 0x142b50350
namespace f4m_142b50350 {
extern __m128 DAT_1430a0900;
extern __m128 DAT_146733710;

// src: REASONED; Copies the static scalar value.
void FUN_142b50350() {
    DAT_146733710 = DAT_1430a0900;
}
}   // namespace f4m_142b50350

// @f4 0x142b50360
namespace f4m_142b50360 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50360: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733730;

void FUN_142b50360()
{
    DAT_146733730 = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, 0));
}
}   // namespace f4m_142b50360

// @f4 0x142b50370
namespace f4m_142b50370 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50370: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733760;

void FUN_142b50370()
{
    DAT_146733760 = _mm_castsi128_ps(_mm_set_epi32(0, 0, -1, 0));
}
}   // namespace f4m_142b50370

// @f4 0x142b50380
namespace f4m_142b50380 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50380: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733750;

void FUN_142b50380()
{
    DAT_146733750 = _mm_castsi128_ps(_mm_set_epi32(0, -1, -1, 0));
}
}   // namespace f4m_142b50380

// @f4 0x142b50390
namespace f4m_142b50390 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b50390: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733740;

void FUN_142b50390()
{
    DAT_146733740 = _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1));
}
}   // namespace f4m_142b50390

// @f4 0x142b503a0
namespace f4m_142b503a0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.
// FUN_142b503a0: sets a static 16-byte SIMD value to a constant lane mask; the value is a placeholder
// global.

extern __m128 DAT_146733780;

void FUN_142b503a0()
{
    DAT_146733780 = _mm_castsi128_ps(_mm_set_epi32(0, -1, 0, -1));
}
}   // namespace f4m_142b503a0

// @f4 0x142b503b0
namespace f4m_142b503b0 {
extern __m128i DAT_142ea1ca0;
extern __m128 DAT_146733770;

void FUN_142b503b0() {
  __m128i value = _mm_load_si128(&DAT_142ea1ca0);
  _mm_store_ps(reinterpret_cast<float *>(&DAT_146733770),
               _mm_castsi128_ps(value));
}
}   // namespace f4m_142b503b0

// @f4 0x142b503c0
namespace f4m_142b503c0 {
extern __m128 DAT_1430a1b70;
extern __m128 DAT_146733810;

// src: REASONED; Copies the static scalar value.
void FUN_142b503c0() {
    DAT_146733810 = DAT_1430a1b70;
}
}   // namespace f4m_142b503c0

// @f4 0x142b503d0
namespace f4m_142b503d0 {
extern __m128 DAT_1430a1ba0;
extern __m128 DAT_1467337c0;

// src: REASONED; Copies the static scalar value.
void FUN_142b503d0() {
    DAT_1467337c0 = DAT_1430a1ba0;
}
}   // namespace f4m_142b503d0

// @f4 0x142b503e0
namespace f4m_142b503e0 {
extern __m128 DAT_1430a1bb0;
extern __m128 DAT_1467337d0;

// src: REASONED; Copies the static scalar value.
void FUN_142b503e0() {
    DAT_1467337d0 = DAT_1430a1bb0;
}
}   // namespace f4m_142b503e0

// @f4 0x142b503f0
namespace f4m_142b503f0 {
extern __m128 DAT_1430a1b80;
extern __m128 DAT_146733800;

// src: REASONED; Copies the static scalar value.
void FUN_142b503f0() {
    DAT_146733800 = DAT_1430a1b80;
}
}   // namespace f4m_142b503f0

// @f4 0x142b50400
namespace f4m_142b50400 {
extern __m128 DAT_142c66af0;
extern __m128 DAT_1467337f0;

// src: REASONED; Copies the static scalar value.
void FUN_142b50400() {
    DAT_1467337f0 = DAT_142c66af0;
}
}   // namespace f4m_142b50400

// @f4 0x142b50410
namespace f4m_142b50410 {
extern __m128 DAT_1430a1b90;
extern __m128 DAT_146733820;

// src: REASONED; Copies the static scalar value.
void FUN_142b50410() {
    DAT_146733820 = DAT_1430a1b90;
}
}   // namespace f4m_142b50410

// @f4 0x142b50420
namespace f4m_142b50420 {
// Static initializer: copies the 16-byte vector constant DAT_142d55230 into DAT_1467337e0.

extern const __m128 DAT_142d55230;
extern __m128 DAT_1467337e0;

void FUN_142b50420()
{
	DAT_1467337e0 = DAT_142d55230;
}
}   // namespace f4m_142b50420

// @f4 0x142b50430
namespace f4m_142b50430 {
void FUN_142936bcc(void* object);
extern char DAT_142c0bc50;

void FUN_142b50430()
{
    FUN_142936bcc(&DAT_142c0bc50);
}
}   // namespace f4m_142b50430

// @f4 0x142b50440
namespace f4m_142b50440 {
void FUN_142936bcc(void* object);
extern char DAT_142c0bc60;

void FUN_142b50440()
{
    FUN_142936bcc(&DAT_142c0bc60);
}
}   // namespace f4m_142b50440

// @f4 0x142b50450
namespace f4m_142b50450 {
class BSFixedString;

extern BSFixedString DAT_146733850;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c0bc70();

// src: The initializer's string literal supplies the name.
void InitializeNAFixedString()
{
    FUN_141b41d40(&DAT_146733850, "NA");
    FUN_142936bcc(FUN_142c0bc70);
}
}   // namespace f4m_142b50450

// @f4 0x142b50480
namespace f4m_142b50480 {
struct ArrayStorage;
struct ArrayCount;

extern volatile uint64_t DAT_1467338b0;
extern volatile uint32_t DAT_1467338b4;
extern ArrayStorage DAT_1467338b8;
extern ArrayCount DAT_1467338c8;
extern ArrayStorage DAT_1467338d0;
extern ArrayCount DAT_1467338e0;
extern ArrayStorage DAT_1467338e8;
extern ArrayCount DAT_1467338f8;
extern bool DAT_146733900;

ArrayStorage* FUN_141b10fd0(ArrayStorage* storage);
ArrayCount* FUN_141b10d00(ArrayCount* count);
void DAT_142c0bc80();
int FUN_142936bcc(void (*cleanup)());

void FUN_142b50480()
{
    DAT_1467338b4 = 0;
    (void)DAT_1467338b0;
    FUN_141b10fd0(&DAT_1467338b8);
    FUN_141b10d00(&DAT_1467338c8);
    FUN_141b10fd0(&DAT_1467338d0);
    FUN_141b10d00(&DAT_1467338e0);
    FUN_141b10fd0(&DAT_1467338e8);
    FUN_141b10d00(&DAT_1467338f8);
    DAT_146733900 = false;
    FUN_142936bcc(DAT_142c0bc80);
}
}   // namespace f4m_142b50480

// @f4 0x142b50550
namespace f4m_142b50550 {
class BSFixedString;

extern BSFixedString DAT_146733848;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c0bc90();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonMemOpsFixedString()
{
    FUN_141b41d40(&DAT_146733848, "BSSysMonMemOps");
    FUN_142936bcc(FUN_142c0bc90);
}
}   // namespace f4m_142b50550

// @f4 0x142b50580
namespace f4m_142b50580 {
class BSFixedString;

extern BSFixedString DAT_146733840;
extern BSFixedString* FUN_141b41d40(BSFixedString* string, const char* text);
extern int FUN_142936bcc(void (*callback)());
extern void FUN_142c0bca0();

// src: The initializer's string literal supplies the name.
void InitializeBSSysMonSocketFixedString()
{
    FUN_141b41d40(&DAT_146733840, "BSSysMonSocket");
    FUN_142936bcc(FUN_142c0bca0);
}
}   // namespace f4m_142b50580

// @f4 0x142b505b0
namespace f4m_142b505b0 {
struct Timer_142b505b0
{
    __m128i start;
    float value10;
    float value14;
    uint64_t value18;
    uint64_t value20;
    uint64_t value28;
    __m128i stop;
    uint64_t value40;
};

extern Timer_142b505b0 DAT_146733860;

// src: PC_PDB_2019 0x142b505b0
void FUN_142b505b0()
{
    DAT_146733860.value10 = 0.0f;
    DAT_146733860.value14 = 0.0f;
    DAT_146733860.value18 = 0;
    DAT_146733860.value20 = 0;
    DAT_146733860.value28 = 0;
    DAT_146733860.start = _mm_setzero_si128();
    DAT_146733860.stop = _mm_setzero_si128();
    DAT_146733860.value40 = 0;
}
}   // namespace f4m_142b505b0

// @f4 0x142b505f0
namespace f4m_142b505f0 {
void FUN_142936bcc(void (*)());
void FUN_142c0bcb0();

void FUN_142b505f0()
{
    FUN_142936bcc(FUN_142c0bcb0);
}
}   // namespace f4m_142b505f0

// @f4 0x142b50600
namespace f4m_142b50600 {
void FUN_142936bcc(void* object);
extern char DAT_142c0bcc0;

void FUN_142b50600()
{
    FUN_142936bcc(&DAT_142c0bcc0);
}
}   // namespace f4m_142b50600

// @f4 0x142b50610
namespace f4m_142b50610 {
void FUN_142936bcc(void* object);
extern char DAT_142c0bcd0;

void FUN_142b50610()
{
    FUN_142936bcc(&DAT_142c0bcd0);
}
}   // namespace f4m_142b50610

// @f4 0x142b50620
namespace f4m_142b50620 {
// std::locale::id with dllimport constructor to force DLL import calls.
// src: PDB 1.10.155
namespace std {
    class locale {
    public:
        class id {
        public:
            __declspec(dllimport) __declspec(nothrow) id(unsigned __int64);
        };
    };
}

// Two adjacent facet id stamps built by the standard library's id constructor.
// Declared as unsigned char[] per DECLS.txt; the real type is std::locale::id.
extern unsigned char DAT_145a73890[];
extern unsigned char DAT_145a73898[];

// Dynamic initializer for 'std::num_put<char,std::back_insert_iterator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::id'
// src: PDB 1.10.155
void FUN_142b50620()
{
    new (static_cast<void*>(DAT_145a73890)) std::locale::id(0);
}
}   // namespace f4m_142b50620

// @f4 0x142b50640
namespace f4m_142b50640 {
extern float DAT_146733974;
extern float DAT_142c52e94;
extern float DAT_14673393c;

void FUN_142b50640()
{
	DAT_14673393c = DAT_142c52e94 * DAT_146733974;
}
}   // namespace f4m_142b50640

// @f4 0x142b50660
namespace f4m_142b50660 {
extern float DAT_146733974;
extern float DAT_142c5617c;
extern float DAT_146733924;

void FUN_142b50660()
{
	DAT_146733924 = DAT_142c5617c * DAT_146733974;
}
}   // namespace f4m_142b50660

// @f4 0x142b50680
namespace f4m_142b50680 {
extern float DAT_146733974;
extern float DAT_142d39f80;
extern float DAT_146733950;

void FUN_142b50680()
{
	DAT_146733950 = DAT_142d39f80 * DAT_146733974;
}
}   // namespace f4m_142b50680

// @f4 0x142b506a0
namespace f4m_142b506a0 {
extern float DAT_146733974;
extern float DAT_142d2bb88;
extern float DAT_146733954;

void FUN_142b506a0()
{
	DAT_146733954 = DAT_142d2bb88 * DAT_146733974;
}
}   // namespace f4m_142b506a0

// @f4 0x142b506c0
namespace f4m_142b506c0 {
extern float DAT_146733974;
extern float DAT_142c494e8;
extern float DAT_146733930;

void FUN_142b506c0()
{
	DAT_146733930 = DAT_142c494e8 * DAT_146733974;
}
}   // namespace f4m_142b506c0

// @f4 0x142b506e0
namespace f4m_142b506e0 {
extern float DAT_146733974;
extern float DAT_142c54434;
extern float DAT_146733934;

void FUN_142b506e0()
{
	DAT_146733934 = DAT_142c54434 * DAT_146733974;
}
}   // namespace f4m_142b506e0

// @f4 0x142b50700
namespace f4m_142b50700 {
extern float DAT_1438cbeac;
extern float DAT_146733974;

void FUN_142b50700()
{
    DAT_146733974 = DAT_1438cbeac;
}
}   // namespace f4m_142b50700

// @f4 0x142b50720
namespace f4m_142b50720 {
extern float DAT_146733974;
extern float DAT_142c97380;
extern float DAT_146733938;

void FUN_142b50720()
{
	DAT_146733938 = DAT_142c97380 * DAT_146733974;
}
}   // namespace f4m_142b50720

// @f4 0x142b50740
namespace f4m_142b50740 {
extern float DAT_146733974;
extern float DAT_142c6756c;
extern float DAT_14673391c;

void FUN_142b50740()
{
	DAT_14673391c = DAT_142c6756c * DAT_146733974;
}
}   // namespace f4m_142b50740

// @f4 0x142b50760
namespace f4m_142b50760 {
extern float DAT_146733974;
extern float DAT_142c66a6c;
extern float DAT_146733948;

void FUN_142b50760()
{
	DAT_146733948 = DAT_142c66a6c * DAT_146733974;
}
}   // namespace f4m_142b50760

// @f4 0x142b50780
namespace f4m_142b50780 {
extern float DAT_146733974;
extern float DAT_142c9737c;
extern float DAT_146733928;

void FUN_142b50780()
{
	DAT_146733928 = DAT_142c9737c * DAT_146733974;
}
}   // namespace f4m_142b50780

// @f4 0x142b507a0
namespace f4m_142b507a0 {
extern float DAT_146733974;
extern float DAT_142c4b1b8;
extern float DAT_146733920;

void FUN_142b507a0()
{
	DAT_146733920 = DAT_142c4b1b8 * DAT_146733974;
}
}   // namespace f4m_142b507a0

// @f4 0x142b507c0
namespace f4m_142b507c0 {
extern float DAT_146733974;
extern float DAT_142c4b1c0;
extern float DAT_14673392c;

void FUN_142b507c0()
{
	DAT_14673392c = DAT_142c4b1c0 * DAT_146733974;
}
}   // namespace f4m_142b507c0

// @f4 0x142b507e0
namespace f4m_142b507e0 {
extern float DAT_146733974;
extern float DAT_142d2bb84;
extern float DAT_14673394c;

void FUN_142b507e0()
{
	DAT_14673394c = DAT_142d2bb84 * DAT_146733974;
}
}   // namespace f4m_142b507e0

// @f4 0x142b50800
namespace f4m_142b50800 {
extern float DAT_146733974;
extern float DAT_142c4cd98;
extern float DAT_146733940;

void FUN_142b50800()
{
	DAT_146733940 = DAT_142c4cd98 * DAT_146733974;
}
}   // namespace f4m_142b50800

// @f4 0x142b50820
namespace f4m_142b50820 {
extern unsigned char DAT_146733978[];
extern unsigned char DAT_146733988[];
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);
void FUN_142936bcc(void (*)());
void FUN_142c0bce0();

void FUN_142b50820()
{
    FUN_141b10fd0(DAT_146733978);
    FUN_141b10d00(DAT_146733988);
    FUN_142936bcc(FUN_142c0bce0);
}
}   // namespace f4m_142b50820

// @f4 0x142b50900
namespace f4m_142b50900 {
extern float DAT_146734404;
extern float DAT_142c52e94;
extern float DAT_1467343cc;

void FUN_142b50900()
{
	DAT_1467343cc = DAT_142c52e94 * DAT_146734404;
}
}   // namespace f4m_142b50900

// @f4 0x142b50920
namespace f4m_142b50920 {
extern float DAT_146734404;
extern float DAT_142c5617c;
extern float DAT_1467343b4;

void FUN_142b50920()
{
	DAT_1467343b4 = DAT_142c5617c * DAT_146734404;
}
}   // namespace f4m_142b50920

// @f4 0x142b50940
namespace f4m_142b50940 {
extern float DAT_146734404;
extern float DAT_142d39f80;
extern float DAT_1467343e0;

void FUN_142b50940()
{
	DAT_1467343e0 = DAT_142d39f80 * DAT_146734404;
}
}   // namespace f4m_142b50940

// @f4 0x142b50960
namespace f4m_142b50960 {
extern float DAT_146734404;
extern float DAT_142d2bb88;
extern float DAT_1467343e4;

void FUN_142b50960()
{
	DAT_1467343e4 = DAT_142d2bb88 * DAT_146734404;
}
}   // namespace f4m_142b50960

// @f4 0x142b50980
namespace f4m_142b50980 {
extern float DAT_146734404;
extern float DAT_142c494e8;
extern float DAT_1467343c0;

void FUN_142b50980()
{
	DAT_1467343c0 = DAT_142c494e8 * DAT_146734404;
}
}   // namespace f4m_142b50980

// @f4 0x142b509a0
namespace f4m_142b509a0 {
extern float DAT_146734404;
extern float DAT_142c54434;
extern float DAT_1467343c4;

void FUN_142b509a0()
{
	DAT_1467343c4 = DAT_142c54434 * DAT_146734404;
}
}   // namespace f4m_142b509a0

// @f4 0x142b509c0
namespace f4m_142b509c0 {
extern float DAT_1438cc074;
extern float DAT_146734404;

void FUN_142b509c0()
{
    DAT_146734404 = DAT_1438cc074;
}
}   // namespace f4m_142b509c0

// @f4 0x142b509e0
namespace f4m_142b509e0 {
extern float DAT_146734404;
extern float DAT_142c97380;
extern float DAT_1467343c8;

void FUN_142b509e0()
{
	DAT_1467343c8 = DAT_142c97380 * DAT_146734404;
}
}   // namespace f4m_142b509e0

// @f4 0x142b50a00
namespace f4m_142b50a00 {
extern float DAT_146734404;
extern float DAT_142c6756c;
extern float DAT_1467343ac;

void FUN_142b50a00()
{
	DAT_1467343ac = DAT_142c6756c * DAT_146734404;
}
}   // namespace f4m_142b50a00

// @f4 0x142b50a20
namespace f4m_142b50a20 {
extern float DAT_146734404;
extern float DAT_142c66a6c;
extern float DAT_1467343d8;

void FUN_142b50a20()
{
	DAT_1467343d8 = DAT_142c66a6c * DAT_146734404;
}
}   // namespace f4m_142b50a20

// @f4 0x142b50a40
namespace f4m_142b50a40 {
extern float DAT_146734404;
extern float DAT_142c9737c;
extern float DAT_1467343b8;

void FUN_142b50a40()
{
	DAT_1467343b8 = DAT_142c9737c * DAT_146734404;
}
}   // namespace f4m_142b50a40

// @f4 0x142b50a60
namespace f4m_142b50a60 {
extern float DAT_146734404;
extern float DAT_142c4b1b8;
extern float DAT_1467343b0;

void FUN_142b50a60()
{
	DAT_1467343b0 = DAT_142c4b1b8 * DAT_146734404;
}
}   // namespace f4m_142b50a60

// @f4 0x142b50a80
namespace f4m_142b50a80 {
extern float DAT_146734404;
extern float DAT_142c4b1c0;
extern float DAT_1467343bc;

void FUN_142b50a80()
{
	DAT_1467343bc = DAT_142c4b1c0 * DAT_146734404;
}
}   // namespace f4m_142b50a80

// @f4 0x142b50aa0
namespace f4m_142b50aa0 {
extern float DAT_146734404;
extern float DAT_142d2bb84;
extern float DAT_1467343dc;

void FUN_142b50aa0()
{
	DAT_1467343dc = DAT_142d2bb84 * DAT_146734404;
}
}   // namespace f4m_142b50aa0

// @f4 0x142b50ac0
namespace f4m_142b50ac0 {
extern float DAT_146734404;
extern float DAT_142c4cd98;
extern float DAT_1467343d0;

void FUN_142b50ac0()
{
	DAT_1467343d0 = DAT_142c4cd98 * DAT_146734404;
}
}   // namespace f4m_142b50ac0

// @f4 0x142b50ae0
namespace f4m_142b50ae0 {
void FUN_142936bcc(void (*)());
void FUN_142c0be50();

void FUN_142b50ae0()
{
    FUN_142936bcc(FUN_142c0be50);
}
}   // namespace f4m_142b50ae0

// @f4 0x142b50af0
namespace f4m_142b50af0 {
void FUN_142c0be60();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50af0()
{
    FUN_142936bcc(FUN_142c0be60);
}
}   // namespace f4m_142b50af0

// @f4 0x142b50b00
namespace f4m_142b50b00 {
void FUN_142c0be70();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50b00()
{
    FUN_142936bcc(FUN_142c0be70);
}
}   // namespace f4m_142b50b00

// @f4 0x142b50b10
namespace f4m_142b50b10 {
extern void* DAT_145a73890;

void FUN_142b50b10()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b50b10

// @f4 0x142b50b20
namespace f4m_142b50b20 {
extern void* DAT_145a73898;

void FUN_142b50b20()
{
    DAT_145a73898 = 0;
}
}   // namespace f4m_142b50b20

// @f4 0x142b50b30
namespace f4m_142b50b30 {
void FUN_142c0be80();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50b30()
{
    FUN_142936bcc(FUN_142c0be80);
}
}   // namespace f4m_142b50b30

// @f4 0x142b50b40
namespace f4m_142b50b40 {
void FUN_142c0be90();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50b40()
{
    FUN_142936bcc(FUN_142c0be90);
}
}   // namespace f4m_142b50b40

// @f4 0x142b50b50
namespace f4m_142b50b50 {
void FUN_142c0bea0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50b50()
{
    FUN_142936bcc(FUN_142c0bea0);
}
}   // namespace f4m_142b50b50

// @f4 0x142b50b60
namespace f4m_142b50b60 {
extern void* DAT_145a73890;

void FUN_142b50b60()
{
    DAT_145a73890 = 0;
}
}   // namespace f4m_142b50b60

// @f4 0x142b50b70
namespace f4m_142b50b70 {
extern __int64 DAT_145a73898;

void FUN_142b50b70()
{
	DAT_145a73898 = 0;
}
}   // namespace f4m_142b50b70

// @f4 0x142b50b80
namespace f4m_142b50b80 {
extern float DAT_1467346e4;
extern float DAT_142c52e94;
extern float DAT_1467346ac;

void FUN_142b50b80()
{
	DAT_1467346ac = DAT_142c52e94 * DAT_1467346e4;
}
}   // namespace f4m_142b50b80

// @f4 0x142b50ba0
namespace f4m_142b50ba0 {
extern float DAT_1467346e4;
extern float DAT_142c5617c;
extern float DAT_146734694;

void FUN_142b50ba0()
{
	DAT_146734694 = DAT_142c5617c * DAT_1467346e4;
}
}   // namespace f4m_142b50ba0

// @f4 0x142b50bc0
namespace f4m_142b50bc0 {
extern float DAT_1467346e4;
extern float DAT_142d39f80;
extern float DAT_1467346c0;

void FUN_142b50bc0()
{
	DAT_1467346c0 = DAT_142d39f80 * DAT_1467346e4;
}
}   // namespace f4m_142b50bc0

// @f4 0x142b50be0
namespace f4m_142b50be0 {
extern float DAT_1467346e4;
extern float DAT_142d2bb88;
extern float DAT_1467346c4;

void FUN_142b50be0()
{
	DAT_1467346c4 = DAT_142d2bb88 * DAT_1467346e4;
}
}   // namespace f4m_142b50be0

// @f4 0x142b50c00
namespace f4m_142b50c00 {
extern float DAT_1467346e4;
extern float DAT_142c494e8;
extern float DAT_1467346a0;

void FUN_142b50c00()
{
	DAT_1467346a0 = DAT_142c494e8 * DAT_1467346e4;
}
}   // namespace f4m_142b50c00

// @f4 0x142b50c20
namespace f4m_142b50c20 {
extern float DAT_1467346e4;
extern float DAT_142c54434;
extern float DAT_1467346a4;

void FUN_142b50c20()
{
	DAT_1467346a4 = DAT_142c54434 * DAT_1467346e4;
}
}   // namespace f4m_142b50c20

// @f4 0x142b50c40
namespace f4m_142b50c40 {
extern float DAT_1438cc140;
extern float DAT_1467346e4;

void FUN_142b50c40()
{
    DAT_1467346e4 = DAT_1438cc140;
}
}   // namespace f4m_142b50c40

// @f4 0x142b50c60
namespace f4m_142b50c60 {
extern float DAT_1467346e4;
extern float DAT_142c97380;
extern float DAT_1467346a8;

void FUN_142b50c60()
{
	DAT_1467346a8 = DAT_142c97380 * DAT_1467346e4;
}
}   // namespace f4m_142b50c60

// @f4 0x142b50c80
namespace f4m_142b50c80 {
extern float DAT_1467346e4;
extern float DAT_142c6756c;
extern float DAT_14673468c;

void FUN_142b50c80()
{
	DAT_14673468c = DAT_142c6756c * DAT_1467346e4;
}
}   // namespace f4m_142b50c80

// @f4 0x142b50ca0
namespace f4m_142b50ca0 {
extern float DAT_1467346e4;
extern float DAT_142c66a6c;
extern float DAT_1467346b8;

void FUN_142b50ca0()
{
	DAT_1467346b8 = DAT_142c66a6c * DAT_1467346e4;
}
}   // namespace f4m_142b50ca0

// @f4 0x142b50cc0
namespace f4m_142b50cc0 {
extern float DAT_1467346e4;
extern float DAT_146734698;

void FUN_142b50cc0()
{
    DAT_146734698 = DAT_1467346e4 * 45.0f;
}
}   // namespace f4m_142b50cc0

// @f4 0x142b50ce0
namespace f4m_142b50ce0 {
extern float DAT_1467346e4;
extern float DAT_142c4b1b8;
extern float DAT_146734690;

void FUN_142b50ce0()
{
	DAT_146734690 = DAT_142c4b1b8 * DAT_1467346e4;
}
}   // namespace f4m_142b50ce0

// @f4 0x142b50d00
namespace f4m_142b50d00 {
extern float DAT_1467346e4;
extern float DAT_142c4b1c0;
extern float DAT_14673469c;

void FUN_142b50d00()
{
	DAT_14673469c = DAT_142c4b1c0 * DAT_1467346e4;
}
}   // namespace f4m_142b50d00

// @f4 0x142b50d20
namespace f4m_142b50d20 {
extern float DAT_1467346e4;
extern float DAT_142d2bb84;
extern float DAT_1467346bc;

void FUN_142b50d20()
{
	DAT_1467346bc = DAT_142d2bb84 * DAT_1467346e4;
}
}   // namespace f4m_142b50d20

// @f4 0x142b50d40
namespace f4m_142b50d40 {
extern float DAT_1467346e4;
extern float DAT_142c4cd98;
extern float DAT_1467346b0;

void FUN_142b50d40()
{
	DAT_1467346b0 = DAT_142c4cd98 * DAT_1467346e4;
}
}   // namespace f4m_142b50d40

// @f4 0x142b50d60
namespace f4m_142b50d60 {
void FUN_142c0beb0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50d60()
{
    FUN_142936bcc(FUN_142c0beb0);
}
}   // namespace f4m_142b50d60

// @f4 0x142b50d70
namespace f4m_142b50d70 {
void FUN_142c0bec0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50d70()
{
    FUN_142936bcc(FUN_142c0bec0);
}
}   // namespace f4m_142b50d70

// @f4 0x142b50d80
namespace f4m_142b50d80 {
void FUN_142c0bed0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50d80()
{
    FUN_142936bcc(FUN_142c0bed0);
}
}   // namespace f4m_142b50d80

// @f4 0x142b50d90
namespace f4m_142b50d90 {
extern __int64 DAT_145a73890;

void FUN_142b50d90()
{
	DAT_145a73890 = 0;
}
}   // namespace f4m_142b50d90

// @f4 0x142b50da0
namespace f4m_142b50da0 {
extern __int64 DAT_145a73898;

void FUN_142b50da0()
{
	DAT_145a73898 = 0;
}
}   // namespace f4m_142b50da0

// @f4 0x142b50db0
namespace f4m_142b50db0 {
extern float DAT_146734744;
extern float DAT_142c52e94;
extern float DAT_14673470c;

void FUN_142b50db0()
{
	DAT_14673470c = DAT_142c52e94 * DAT_146734744;
}
}   // namespace f4m_142b50db0

// @f4 0x142b50dd0
namespace f4m_142b50dd0 {
extern float DAT_146734744;
extern float DAT_142c5617c;
extern float DAT_1467346f4;

void FUN_142b50dd0()
{
	DAT_1467346f4 = DAT_142c5617c * DAT_146734744;
}
}   // namespace f4m_142b50dd0

// @f4 0x142b50df0
namespace f4m_142b50df0 {
extern float DAT_146734744;
extern float DAT_142d39f80;
extern float DAT_146734720;

void FUN_142b50df0()
{
	DAT_146734720 = DAT_142d39f80 * DAT_146734744;
}
}   // namespace f4m_142b50df0

// @f4 0x142b50e10
namespace f4m_142b50e10 {
extern float DAT_146734744;
extern float DAT_142d2bb88;
extern float DAT_146734724;

void FUN_142b50e10()
{
	DAT_146734724 = DAT_142d2bb88 * DAT_146734744;
}
}   // namespace f4m_142b50e10

// @f4 0x142b50e30
namespace f4m_142b50e30 {
extern float DAT_146734744;
extern float DAT_142c494e8;
extern float DAT_146734700;

void FUN_142b50e30()
{
	DAT_146734700 = DAT_142c494e8 * DAT_146734744;
}
}   // namespace f4m_142b50e30

// @f4 0x142b50e50
namespace f4m_142b50e50 {
extern float DAT_146734744;
extern float DAT_142c54434;
extern float DAT_146734704;

void FUN_142b50e50()
{
	DAT_146734704 = DAT_142c54434 * DAT_146734744;
}
}   // namespace f4m_142b50e50

// @f4 0x142b50e70
namespace f4m_142b50e70 {
extern float DAT_1438cc14c;
extern float DAT_146734744;

void FUN_142b50e70()
{
    DAT_146734744 = DAT_1438cc14c;
}
}   // namespace f4m_142b50e70

// @f4 0x142b50e90
namespace f4m_142b50e90 {
extern float DAT_146734744;
extern float DAT_146734708;

// Derives DAT_146734708 as 270 times DAT_146734744.
void FUN_142b50e90()
{
    DAT_146734708 = DAT_146734744 * 270.0f;
}
}   // namespace f4m_142b50e90

// @f4 0x142b50eb0
namespace f4m_142b50eb0 {
extern float DAT_146734744;
extern float DAT_142c6756c;
extern float DAT_1467346ec;

void FUN_142b50eb0()
{
	DAT_1467346ec = DAT_142c6756c * DAT_146734744;
}
}   // namespace f4m_142b50eb0

// @f4 0x142b50ed0
namespace f4m_142b50ed0 {
extern float DAT_146734744;
extern float DAT_142c66a6c;
extern float DAT_146734718;

void FUN_142b50ed0()
{
	DAT_146734718 = DAT_142c66a6c * DAT_146734744;
}
}   // namespace f4m_142b50ed0

// @f4 0x142b50ef0
namespace f4m_142b50ef0 {
extern float DAT_146734744;
extern float DAT_142c9737c;
extern float DAT_1467346f8;

void FUN_142b50ef0()
{
	DAT_1467346f8 = DAT_142c9737c * DAT_146734744;
}
}   // namespace f4m_142b50ef0

// @f4 0x142b50f10
namespace f4m_142b50f10 {
extern float DAT_1467346f0;
extern float DAT_146734744;
extern const float DAT_142c4b1b8;

// Initialises the scaled value from its base setting.
void FUN_142b50f10()
{
    DAT_1467346f0 = DAT_142c4b1b8 * DAT_146734744;
}
}   // namespace f4m_142b50f10

// @f4 0x142b50f30
namespace f4m_142b50f30 {
extern float DAT_1467346fc;
extern float DAT_146734744;

// src: PDB 1.10.155 - dynamic initializer for 'DEG_60'
void FUN_142b50f30()
{
    DAT_1467346fc = DAT_146734744 * 60.0f;
}
}   // namespace f4m_142b50f30

// @f4 0x142b50f50
namespace f4m_142b50f50 {
extern float DAT_146734744;
extern float DAT_142d2bb84;
extern float DAT_14673471c;

void FUN_142b50f50()
{
	DAT_14673471c = DAT_142d2bb84 * DAT_146734744;
}
}   // namespace f4m_142b50f50

// @f4 0x142b50f70
namespace f4m_142b50f70 {
extern float DAT_146734744;
extern float DAT_142c4cd98;
extern float DAT_146734710;

void FUN_142b50f70()
{
	DAT_146734710 = DAT_142c4cd98 * DAT_146734744;
}
}   // namespace f4m_142b50f70

// @f4 0x142b50f90
namespace f4m_142b50f90 {
void FUN_142c0bee0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50f90()
{
    FUN_142936bcc(FUN_142c0bee0);
}
}   // namespace f4m_142b50f90

// @f4 0x142b50fa0
namespace f4m_142b50fa0 {
void FUN_142c0bef0();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50fa0()
{
    FUN_142936bcc(FUN_142c0bef0);
}
}   // namespace f4m_142b50fa0

// @f4 0x142b50fb0
namespace f4m_142b50fb0 {
void FUN_142c0bf00();
void FUN_142936bcc(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void FUN_142b50fb0()
{
    FUN_142936bcc(FUN_142c0bf00);
}
}   // namespace f4m_142b50fb0

// @f4 0x142b50fc0
namespace f4m_142b50fc0 {
extern __int64 DAT_145a73890;

void FUN_142b50fc0()
{
	DAT_145a73890 = 0;
}
}   // namespace f4m_142b50fc0

// @f4 0x142b50fd0
namespace f4m_142b50fd0 {
extern __int64 DAT_145a73898;

void FUN_142b50fd0()
{
	DAT_145a73898 = 0;
}
}   // namespace f4m_142b50fd0

// @f4 0x142b50fe0
namespace f4m_142b50fe0 {
extern float DAT_1467347a4;
extern float DAT_142c52e94;
extern float DAT_14673476c;

void FUN_142b50fe0()
{
	DAT_14673476c = DAT_142c52e94 * DAT_1467347a4;
}
}   // namespace f4m_142b50fe0
