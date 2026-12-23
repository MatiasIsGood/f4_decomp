// src/f4staging/f4blk_1425a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x1425ac760
namespace f4m_1425ac760 {
extern "C" int FUN_14259b780(char const*, char const*);

namespace bnet {
enum Country {
    COUNTRY_INVALID = 0xed
};

struct StringCountryPair {
    char const* first;
    Country second;
};

struct FixedVector {
    volatile size_t count;
    StringCountryPair items[237];

    const StringCountryPair* begin() const { return items; }
    const StringCountryPair* end() const { return items + count; }
};

struct Compare {
    bool operator()(const StringCountryPair& a, char const* b) const {
        return FUN_14259b780(a.first, b) < 0;
    }
    bool operator()(char const* a, const StringCountryPair& b) const {
        return FUN_14259b780(a, b.first) < 0;
    }
};
}

bnet::Country FUN_1425ac760(bnet::FixedVector const& countries, char const* country)
{
    const bnet::StringCountryPair* it = std::lower_bound(countries.begin(), countries.end(), country, bnet::Compare());
    if (it != countries.end() && bnet::Compare()(country, *it)) {
        it = countries.end();
    }
    if (it != countries.end()) {
        return it->second;
    }
    return bnet::COUNTRY_INVALID;
}
}   // namespace f4m_1425ac760

// @f4 0x1425ac860
namespace f4m_1425ac860 {
struct Elem {
    uint64_t a;
    uint64_t b;
};

struct Container {
    uint32_t count;
    uint32_t pad;
    Elem items[1];
};

Elem* FUN_1425ac860(Container* self, size_t index) {
    return &self->items[index];
}
}   // namespace f4m_1425ac860

// @f4 0x1425ac870
namespace f4m_1425ac870 {
struct FUN_1425ac870_Entry
{
    uint8_t data[0x10];
};

// Reasoned: the entry at an index of the inline array at 0x8.
struct FUN_1425ac870_Table
{
    FUN_1425ac870_Entry* FUN_1425ac870(uint64_t index);

    uint8_t      unk00[0x8];
    FUN_1425ac870_Entry entries[1]; // 0x8
};

FUN_1425ac870_Entry* FUN_1425ac870_Table::FUN_1425ac870(uint64_t index)
{
    return &entries[index];
}
}   // namespace f4m_1425ac870

// @f4 0x1425ac880
namespace f4m_1425ac880 {
struct C {
    long long unk00;
    char unk08;
};

void* FUN_1425ac880(C* self)
{
    return &self->unk08;
}
}   // namespace f4m_1425ac880

// @f4 0x1425ac890
namespace f4m_1425ac890 {
struct C {
    long long unk00;
    char unk08;
};

void* FUN_1425ac890(C* self)
{
    return &self->unk08;
}
}   // namespace f4m_1425ac890

// @f4 0x1425ac8a0
namespace f4m_1425ac8a0 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr27(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x27;
}
}   // namespace f4m_1425ac8a0

// @f4 0x1425ac8c0
namespace f4m_1425ac8c0 {
int FUN_1425ac8c0()
{
    return 237;
}
}   // namespace f4m_1425ac8c0

// @f4 0x1425ac8d0
namespace f4m_1425ac8d0 {
// Returns zero.
int FUN_1425ac8d0() { return 0; }
}   // namespace f4m_1425ac8d0

// @f4 0x1425ac8e0
namespace f4m_1425ac8e0 {
struct Obj {
    void* m_value;
};

void FUN_1425ac8e0(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1425ac8e0

// @f4 0x1425ac8f0
namespace f4m_1425ac8f0 {
// Does nothing (an empty override or callback).
void FUN_1425ac8f0()
{
}
}   // namespace f4m_1425ac8f0

// @f4 0x1425ac900
namespace f4m_1425ac900 {
struct StandInStruct {
    void* field0;
    uint8_t pad8[0x8];
    void* field10;
    uint8_t pad18[0x8];
    void* field20;
};

void* FUN_1425ac900(StandInStruct* obj)
{
    void* rax = obj->field0;
    if (obj->field10 != rax) {
        return rax;
    }
    return &obj->field20;
}
}   // namespace f4m_1425ac900

// @f4 0x1425ac910
namespace f4m_1425ac910 {
// Returns zero.
int FUN_1425ac910() { return 0; }
}   // namespace f4m_1425ac910

// @f4 0x1425ac920
namespace f4m_1425ac920 {
// Returns zero.
int FUN_1425ac920() { return 0; }
}   // namespace f4m_1425ac920

// @f4 0x1425ac930
namespace f4m_1425ac930 {
// Always true (a trivial override).
bool FUN_1425ac930()
{
    return true;
}
}   // namespace f4m_1425ac930

// @f4 0x1425ac940
namespace f4m_1425ac940 {
// A 16-byte entry.
struct InlineEntry16
{
	void* m_key;    // 00
	void* m_value;  // 08
};

// A count followed by its entries in place.
struct InlineEntries_1425ac940
{
	unsigned long long m_count;     // 00
	InlineEntry16 m_entries[1]; // 08

	InlineEntry16* FUN_1425ac940();
};

// The end of the entries: one past the last.
InlineEntry16* InlineEntries_1425ac940::FUN_1425ac940()
{
	return m_entries + m_count;
}
}   // namespace f4m_1425ac940

// @f4 0x1425ac950
namespace f4m_1425ac950 {
// A 16-byte entry.
struct InlineEntry16
{
	void* m_key;    // 00
	void* m_value;  // 08
};

// A count followed by its entries in place.
struct InlineEntries_1425ac950
{
	unsigned long long m_count;     // 00
	InlineEntry16 m_entries[1]; // 08

	InlineEntry16* FUN_1425ac950();
};

// The end of the entries: one past the last.
InlineEntry16* InlineEntries_1425ac950::FUN_1425ac950()
{
	return m_entries + m_count;
}
}   // namespace f4m_1425ac950

// @f4 0x1425ac960
namespace f4m_1425ac960 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    void* unk18;
};

void* FUN_1425ac960(C* self)
{
    return self->unk18;
}
}   // namespace f4m_1425ac960

// @f4 0x1425ac970
namespace f4m_1425ac970 {
struct Cls_1425ac970 {
    uint64_t count;
};

extern "C" void FUN_1425ac970(Cls_1425ac970* self, const void* src)
{
    uint64_t idx = self->count + 1;
    if (idx <= 0xed) {
        uint8_t* dst = reinterpret_cast<uint8_t*>(self) - 8 + (idx << 4);
        if (dst != nullptr) {
            *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<const uint64_t*>(src);
            *reinterpret_cast<uint64_t*>(dst + 8) = *reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(src) + 8);
        }
        ++self->count;
    }
}
}   // namespace f4m_1425ac970

// @f4 0x1425ac9a0
namespace f4m_1425ac9a0 {
// Does nothing (an empty override or callback).
void FUN_1425ac9a0()
{
}
}   // namespace f4m_1425ac9a0

// @f4 0x1425ac9b0
namespace f4m_1425ac9b0 {
// Does nothing (an empty override or callback).
void FUN_1425ac9b0()
{
}
}   // namespace f4m_1425ac9b0

// @f4 0x1425ac9c0
namespace f4m_1425ac9c0 {
// Stand-in layout for the object this getter reads; fields named by offset.
struct Unk1425AC9C0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the pointer stored at offset 0x18 of the object.
void* FUN_1425ac9c0(Unk1425AC9C0* obj) {
    return obj->unk18;
}
}   // namespace f4m_1425ac9c0

// @f4 0x1425ac9d0
namespace f4m_1425ac9d0 {
__int64 FUN_1425ac9d0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1425ac9d0

// @f4 0x1425ac9e0
namespace f4m_1425ac9e0 {
// Returns zero.
int FUN_1425ac9e0() { return 0; }
}   // namespace f4m_1425ac9e0

// @f4 0x1425ac9f0
namespace f4m_1425ac9f0 {
// Maps 8 to 13 and 11 to 10; every other value is returned unchanged.  src: reasoned name
int RemapCodes8And11(int code)
{
    switch (code) {
    case 8:
        return 13;
    case 11:
        return 10;
    default:
        return code;
    }
}
}   // namespace f4m_1425ac9f0

// @f4 0x1425aca10
namespace f4m_1425aca10 {
extern "C" const char DAT_1430422f8[];
extern "C" const char DAT_143042320[];
extern "C" const char DAT_143042340[];
extern "C" const char DAT_14304234c[];
extern "C" const char DAT_14304235c[];
extern "C" const char DAT_143042370[];
extern "C" const char DAT_143042380[];
extern "C" const char DAT_143042390[];
extern "C" const char DAT_1430423a8[];
extern "C" const char DAT_1430423c8[];
extern "C" const char DAT_1430423d8[];
extern "C" const char DAT_1430423f8[];
extern "C" const char DAT_143042410[];
extern "C" const char DAT_143042420[];
extern "C" const char DAT_143042430[];
extern "C" const char DAT_142c4bb83[];

extern "C" const char* FUN_1425aca10(int32_t index)
{
    switch (index) {
    case 0: return DAT_1430422f8;
    case 1: return DAT_143042320;
    case 2: return DAT_143042340;
    case 3: return DAT_14304234c;
    case 4: return DAT_14304235c;
    case 5: return DAT_143042370;
    case 6: return DAT_143042380;
    case 7: return DAT_143042390;
    case 8: return DAT_1430423a8;
    case 9: return DAT_1430423c8;
    case 10: return DAT_1430423d8;
    case 11: return DAT_1430423f8;
    case 12: return DAT_143042410;
    case 13: return DAT_143042420;
    case 14: return DAT_143042430;
    default: return DAT_142c4bb83;
    }
}
}   // namespace f4m_1425aca10

// @f4 0x1425acaf0
namespace f4m_1425acaf0 {
extern const char DAT_14304231c[];
extern const char DAT_14304233c[];
extern const char DAT_143042354[];
extern const char DAT_143042364[];
extern const char DAT_14304236c[];
extern const char DAT_14304237c[];
extern const char DAT_1430423c0[];
extern const char DAT_1430423d0[];
extern const char DAT_1430423f4[];
extern const char DAT_143042418[];
extern const char DAT_143042428[];
extern const char DAT_142c4bb83[];

const char* FUN_1425acaf0(int language)
{
    switch (language) {
    case 0: return "zh-CN";
    case 1: return "zh-TW";
    case 2: return DAT_14304231c;
    case 3: return DAT_14304233c;
    case 4: return DAT_143042354;
    case 5: return DAT_143042364;
    case 6: return DAT_14304236c;
    case 7: return DAT_14304237c;
    case 8: return "es-419";
    case 9: return DAT_1430423c0;
    case 10: return DAT_1430423d0;
    case 11: return "pt-BR";
    case 12: return DAT_1430423f4;
    case 13: return DAT_143042418;
    case 14: return DAT_143042428;
    default: return DAT_142c4bb83;
    }
}
}   // namespace f4m_1425acaf0

// @f4 0x1425acbd0
namespace f4m_1425acbd0 {
// src: PC_PDB_2019 0x1425acbd0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1430422f0[];
extern uint8_t DAT_143042314[];
extern uint8_t DAT_143042338[];
extern uint8_t DAT_143042348[];
extern uint8_t DAT_143042358[];
extern uint8_t DAT_143042368[];
extern uint8_t DAT_143042378[];
extern uint8_t DAT_14304238c[];
extern uint8_t DAT_1430423a0[];
extern uint8_t DAT_1430423c4[];
extern uint8_t DAT_1430423d4[];
extern uint8_t DAT_1430423ec[];
extern uint8_t DAT_14304240c[];
extern uint8_t DAT_14304241c[];
extern uint8_t DAT_14304242c[];
uint64_t FUN_14259b6d0(uint64_t, uint8_t*);

uint32_t FUN_1425acbd0(uint64_t a0)
{
    uint64_t r0;
    uint64_t r1;
    uint64_t r2;
    uint64_t r3;
    uint64_t r4;
    uint64_t r5;
    uint64_t r6;
    uint64_t r7;
    uint64_t r8;
    uint64_t r9;
    uint64_t r10;
    uint64_t r11;
    uint64_t r12;
    uint64_t r13;
    uint64_t r14;
    r0 = FUN_14259b6d0(a0, DAT_1430422f0);
    if (((uint32_t)r0 == 0)) {
        return (uint32_t)(uint64_t)0;
    } else {
        r1 = FUN_14259b6d0(a0, DAT_143042314);
        if (((uint32_t)r1 == 0)) {
            return 1;
        } else {
            r2 = FUN_14259b6d0(a0, DAT_143042338);
            if (((uint32_t)r2 == 0)) {
                return 2;
            } else {
                r3 = FUN_14259b6d0(a0, DAT_143042348);
                if (((uint32_t)r3 == 0)) {
                    return 3;
                } else {
                    r4 = FUN_14259b6d0(a0, DAT_143042358);
                    if (((uint32_t)r4 == 0)) {
                        return 4;
                    } else {
                        r5 = FUN_14259b6d0(a0, DAT_143042368);
                        if (((uint32_t)r5 == 0)) {
                            return 5;
                        } else {
                            r6 = FUN_14259b6d0(a0, DAT_143042378);
                            if (((uint32_t)r6 == 0)) {
                                return 6;
                            } else {
                                r7 = FUN_14259b6d0(a0, DAT_14304238c);
                                if (((uint32_t)r7 == 0)) {
                                    return 7;
                                } else {
                                    r8 = FUN_14259b6d0(a0, DAT_1430423a0);
                                    if (((uint32_t)r8 == 0)) {
                                        return 8;
                                    } else {
                                        r9 = FUN_14259b6d0(a0, DAT_1430423c4);
                                        if (((uint32_t)r9 == 0)) {
                                            return 9;
                                        } else {
                                            r10 = FUN_14259b6d0(a0, DAT_1430423d4);
                                            if (((uint32_t)r10 == 0)) {
                                                return 0xa;
                                            } else {
                                                r11 = FUN_14259b6d0(a0, DAT_1430423ec);
                                                if (((uint32_t)r11 == 0)) {
                                                    return 0xb;
                                                } else {
                                                    r12 = FUN_14259b6d0(a0, DAT_14304240c);
                                                    if (((uint32_t)r12 == 0)) {
                                                        return 0xc;
                                                    } else {
                                                        r13 = FUN_14259b6d0(a0, DAT_14304241c);
                                                        if (((uint32_t)r13 == 0)) {
                                                            return 0xd;
                                                        } else {
                                                            r14 = FUN_14259b6d0(a0, DAT_14304242c);
                                                            return ((uint32_t)((uint32_t)r14 != 0) + 0xe);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1425acbd0

// @f4 0x1425acda0
namespace f4m_1425acda0 {
extern int FUN_14259b6d0(const char* left, const char* right);

enum class Language
{
    ChineseSimplified,
    ChineseTraditional,
    English,
    French,
    German,
    Italian,
    Japanese,
    Korean,
    LatinAmericanSpanish,
    Polish,
    Portuguese,
    BrazilianPortuguese,
    Russian,
    Spanish,
    Turkish,
    Unknown
};

Language FUN_1425acda0(const char* name)
{
    if (FUN_14259b6d0(name, "zh-CN") == 0 || FUN_14259b6d0(name, "Chinese, Simplified") == 0)
        return Language::ChineseSimplified;
    if (FUN_14259b6d0(name, "zh-TW") == 0 || FUN_14259b6d0(name, "Chinese, Traditional") == 0)
        return Language::ChineseTraditional;
    if (FUN_14259b6d0(name, "en") == 0 || FUN_14259b6d0(name, "English") == 0)
        return Language::English;
    if (FUN_14259b6d0(name, "fr") == 0 || FUN_14259b6d0(name, "French") == 0)
        return Language::French;
    if (FUN_14259b6d0(name, "de") == 0 || FUN_14259b6d0(name, "German") == 0)
        return Language::German;
    if (FUN_14259b6d0(name, "it") == 0 || FUN_14259b6d0(name, "Italian") == 0)
        return Language::Italian;
    if (FUN_14259b6d0(name, "ja") == 0 || FUN_14259b6d0(name, "Japanese") == 0)
        return Language::Japanese;
    if (FUN_14259b6d0(name, "ko") == 0 || FUN_14259b6d0(name, "Korean") == 0)
        return Language::Korean;
    if (FUN_14259b6d0(name, "es-419") == 0 || FUN_14259b6d0(name, "Latin American Spanish") == 0)
        return Language::LatinAmericanSpanish;
    if (FUN_14259b6d0(name, "pl") == 0 || FUN_14259b6d0(name, "Polish") == 0)
        return Language::Polish;
    if (FUN_14259b6d0(name, "pt") == 0 || FUN_14259b6d0(name, "Portuguese") == 0)
        return Language::Portuguese;
    if (FUN_14259b6d0(name, "pt-BR") == 0 || FUN_14259b6d0(name, "Portuguese-Brazil") == 0)
        return Language::BrazilianPortuguese;
    if (FUN_14259b6d0(name, "ru") == 0 || FUN_14259b6d0(name, "Russian") == 0)
        return Language::Russian;
    if (FUN_14259b6d0(name, "es") == 0 || FUN_14259b6d0(name, "Spanish") == 0)
        return Language::Spanish;
    if (FUN_14259b6d0(name, "tr") == 0 || FUN_14259b6d0(name, "Turkish") == 0)
        return Language::Turkish;
    return Language::Unknown;
}
}   // namespace f4m_1425acda0
