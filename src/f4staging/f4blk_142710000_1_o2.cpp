// src/f4staging/f4blk_142710000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142711120
namespace f4m_142711120 {
extern "C" int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern "C" void* FUN_141b41fe0(void* self);
extern "C" void* FUN_141b41e70(void* self, const char* str);
extern "C" const char DAT_14307bb30[];

struct FUN_1426f12f0_Struct
{
    void* unk00;
};

extern "C" void* FUN_142711120(FUN_1426f12f0_Struct* self, void* param_rdx)
{
    char buffer[0x400];
    void* name = FUN_141b41fe0(self->unk00);
    FUN_1400431d0(buffer, 0x400, DAT_14307bb30, name);
    return FUN_141b41e70(param_rdx, buffer);
}
}   // namespace f4m_142711120

// @f4 0x142711180
namespace f4m_142711180 {
// addr: 0x142711180
// src: reasoned name -- virtual dispatch helper followed by a first-word comparison

void* FUN_142719d10(void* fn, void* out, void* arg2, bool flag);

struct Obj_142711180 { void* vtable; };
struct VT_142711180 { void* fn0; };

bool FUN_142711180(Obj_142711180* obj, void* arg2, const void** arg3)
{
    void* fn = ((VT_142711180*)obj->vtable)->fn0;
    void* local;
    void* result = FUN_142719d10(fn, &local, arg2, true);
    return *arg3 == *(const void**)result;
}
}   // namespace f4m_142711180

// @f4 0x142711400
namespace f4m_142711400 {
// src: PC_PDB_2019 0x142711400
// Adds the name to the string table, builds a type-name string in a
// temporary, adds that too, then releases the temporary.

struct ScriptStringTemp {
    void* data;

};

void* FUN_14270e710(void* table, const void* name);
void FUN_141b41ca0(ScriptStringTemp* self);
void FUN_141b41e60(ScriptStringTemp* self);
void FUN_142710580(const void* type, ScriptStringTemp* out);

int FUN_142711400(void* self, const void* asName, const void* akType, const void* formal)
{
    void* table = *(void**)self;
    const void* type = akType;
    FUN_14270e710(table, asName);
    ScriptStringTemp tmp;
    FUN_141b41ca0(&tmp);
    FUN_142710580(type, &tmp);
    FUN_14270e710(table, &tmp);
    FUN_141b41e60(&tmp);
    return 1;
}
}   // namespace f4m_142711400

// @f4 0x142711470
namespace f4m_142711470 {
class BSFixedString {
    const void* entry;
};

namespace BSScript {
class StringTable;
class TypeInfo;
}

extern void FUN_14270e710(BSScript::StringTable* table, const BSFixedString& name);
extern BSFixedString* FUN_141b41ca0(BSFixedString* string);
extern bool FUN_142710580(const BSScript::TypeInfo& type, BSFixedString& name);
extern void FUN_141b41e60(BSFixedString* string);

// src: Reasoned from interning a name and its script type name in the same table.
int CollectScriptTypeStrings(BSScript::StringTable* const& table, const BSFixedString& name,
                             const BSScript::TypeInfo& type) {
    BSScript::StringTable* const strings = table;
    FUN_14270e710(strings, name);

    BSFixedString typeName;
    FUN_141b41ca0(&typeName);
    FUN_142710580(type, typeName);
    FUN_14270e710(strings, typeName);
    FUN_141b41e60(&typeName);

    return 1;
}
}   // namespace f4m_142711470

// @f4 0x142711730
namespace f4m_142711730 {
uint64_t FUN_1426f33d0(uint64_t, uint64_t, uint64_t, uint8_t);

uint64_t FUN_142711730(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    FUN_1426f33d0(value2, arg2, arg3, 1);
    return arg2;
}
}   // namespace f4m_142711730

// @f4 0x142711920
namespace f4m_142711920 {
void FUN_142719d10(void* target, void* result, void* argument, bool flag);

// Calls FUN_142719d10 on the object behind the holder with the flag set, returning the result.
void* FUN_142711920(void*** holder, void* result, void* argument)
{
    FUN_142719d10(**holder, result, argument, true);
    return result;
}
}   // namespace f4m_142711920

// @f4 0x142711970
namespace f4m_142711970 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* str);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void* FUN_141b41fe0(void* p);

struct Holder {
    void* a;
    uint8_t* b;
    void* c;
    void* d;
    void FUN_142711970(BSFixedString* str);
};

void Holder::FUN_142711970(BSFixedString* __restrict str)
{
    auto t1 = this->d;
    void* x = FUN_141b41fe0(t1);
    void* y = FUN_141b41fe0(this->c);
    char buf[0x400];
    void* z = FUN_141b41fe0(this->a);
    const char* kind = (*this->b != 0) ? "struct" : "script";
    FormatTextBuffer(buf, 0x400, "Type of variable %s on %s %s, which is %s, doesn't match the type loaded in the actual object. This variable will be skipped.", z, kind, y, x);
    *str = buf;
}
}   // namespace f4m_142711970

// @f4 0x142711a40
namespace f4m_142711a40 {
class BSFixedString;
int BSsprintf(char *, unsigned __int64, char const *, ...);
void FUN_142711a40(uint64_t *a1,uint8_t *a2);
class BSFixedString {
public:
    char const * QString() const;
};

uint8_t * FUN_141b41e70(uint8_t *, char *);

void FUN_142711a40(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { char *v; } w_v2;
    char *v3;
    char *v4;
    char s408 [1024];

    v1 = ((char *)(((BSFixedString *)((uint8_t *)a1[3]))->QString()));
    w_v2.v = ((char *)(((BSFixedString *)((uint8_t *)a1[2]))->QString()));
    v3 = ((char *)(((BSFixedString *)((uint8_t *)*a1))->QString()));
    v4 = "script";
    BSsprintf(s408, 0x400, (char const *)("Variable %s on %s %s has an invalid type %s loaded from save. This variable will be skipped."), v3, (*(char *)a1[1] != '\0' ? "struct" : v4), w_v2.v, v1);
    FUN_141b41e70(a2,s408);
    return;
}
}   // namespace f4m_142711a40

// @f4 0x142711b10
namespace f4m_142711b10 {
// src: PC_PDB_2019 0x142711b10
// <lambda_a37fb42c2da9174967d3aa76047bd6c6>::operator()

int FUN_1400431d0(char* buffer, size_t count, const char* format, ...);
void* FUN_141b41e70(void* fixedString, const char* str);
const char* FUN_141b41fe0(const void* fixedString);

struct lambda_a37fb42c2da9174967d3aa76047bd6c6
{
    const void* varName;
    const bool* isStruct;
    const void* ownerName;

    void operator()(void* arsError) const;
};

void lambda_a37fb42c2da9174967d3aa76047bd6c6::operator()(void* arsError) const
{
    char serror[1024];

    const char* ownerString = FUN_141b41fe0(ownerName);
    const char* varString = FUN_141b41fe0(varName);
    FUN_1400431d0(serror, sizeof(serror),
                  "Variable %s on %s %s loaded from save not found within the actual object. This variable will be skipped.",
                  varString,
                  *isStruct ? "struct" : "script",
                  ownerString);
    FUN_141b41e70(arsError, serror);
}
}   // namespace f4m_142711b10

// @f4 0x142711bc0
namespace f4m_142711bc0 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* str);
};

int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);
void* FUN_141b41fe0(void* p);

struct Holder {
    void* a;
    uint8_t* b;
    void* c;
    void* d;
    void FUN_142711bc0(BSFixedString* str);
};

void Holder::FUN_142711bc0(BSFixedString* __restrict str)
{
    auto t1 = this->d;
    void* x = FUN_141b41fe0(t1);
    void* y = FUN_141b41fe0(this->c);
    char buf[0x400];
    void* z = FUN_141b41fe0(this->a);
    const char* kind = (*this->b != 0) ? "struct" : "script";
    FormatTextBuffer(buf, 0x400, "Type of variable %s on %s %s, which is %s, doesn't match the type loaded in the actual object. This variable will be skipped.", z, kind, y, x);
    *str = buf;
}
}   // namespace f4m_142711bc0

// @f4 0x142711c90
namespace f4m_142711c90 {
class BSFixedString;
int BSsprintf(char *, unsigned __int64, char const *, ...);
void FUN_142711c90(uint64_t *a1,uint8_t *a2);
class BSFixedString {
public:
    char const * QString() const;
};

uint8_t * FUN_141b41e70(uint8_t *, char *);

void FUN_142711c90(uint64_t *a1,uint8_t *a2)
{
    char *v1;
    struct { char *v; } w_v2;
    char *v3;
    char *v4;
    char s408 [1024];

    v1 = ((char *)(((BSFixedString *)((uint8_t *)a1[3]))->QString()));
    w_v2.v = ((char *)(((BSFixedString *)((uint8_t *)a1[2]))->QString()));
    v3 = ((char *)(((BSFixedString *)((uint8_t *)*a1))->QString()));
    v4 = "script";
    BSsprintf(s408, 0x400, (char const *)("Variable %s on %s %s has an invalid type %s loaded from save. This variable will be skipped."), v3, (*(char *)a1[1] != '\0' ? "struct" : v4), w_v2.v, v1);
    FUN_141b41e70(a2,s408);
    return;
}
}   // namespace f4m_142711c90

// @f4 0x142711d60
namespace f4m_142711d60 {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char DAT_14307bd20[]; // "%s %s %s"-style format

const char* FUN_141b41fe0(void* str);                   // the text of a fixed string
void        FUN_141b41e70(void* str, const char* text); // sets a fixed string

// src: reasoned (a script type description)
struct TypeInfo_142711d60
{
    void FUN_142711d60(void* out) const;

    void*       name;     // 0x00
    const bool* isStruct; // 0x08
    void*       owner;    // 0x10
};

// Formats "<name> <script|struct> <owner>" into the output string.
void TypeInfo_142711d60::FUN_142711d60(void* out) const
{
    const char* ownerName = FUN_141b41fe0(owner);
    const char* typeName = FUN_141b41fe0(name);
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), DAT_14307bd20, typeName, *isStruct ? "struct" : "script", ownerName);
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142711d60

// @f4 0x142711e10
namespace f4m_142711e10 {
// src: RTTI (BSFixedString), only the pointer is needed here
struct BSFixedString
{
    bool operator==(const BSFixedString& other) const { return data == other.data; }

    const char* data;
};

// A scrap-heap BSTArray of strings: allocator pointer, then data, capacity and size.
struct BSScrapStringArray
{
    void* allocator;        // 00
    BSFixedString* data;    // 08
    uint32_t capacity;      // 10
    uint32_t capacityPad;   // 14
    uint32_t size;          // 18
};

const BSFixedString& FUN_140158810();                                     // the shared empty string
inline bool IsEmptyAt(const BSFixedString* data, uint32_t index)
{
    return data[index] == FUN_140158810();
}

void FUN_141b41ed0(BSFixedString* dest, const BSFixedString& source);      // BSFixedString::operator=

namespace BSContainer
{
    // src: modding community (CommonLibF4 BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Fills one still-empty slot of a string array that starts at a base index; the result
// says whether the slot was in range and empty.  src: reasoned name
struct FillEmptyStringSlotFunctor
{
    bool* ok;                       // 00
    const uint32_t* baseIndex;      // 08
    BSScrapStringArray* strings;    // 10

    BSContainer::ForEachResult operator()(const BSFixedString& value, uint32_t index) const;
};

BSContainer::ForEachResult FillEmptyStringSlotFunctor::operator()(const BSFixedString& value, uint32_t index) const
{
    *ok = index >= *baseIndex;
    if (*ok)
    {
        index -= *baseIndex;
        *ok = index < strings->size && IsEmptyAt(strings->data, index);
        if (*ok)
            FUN_141b41ed0(&strings->data[index], value);
    }
    return *ok ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace f4m_142711e10

// @f4 0x142711fc0
namespace f4m_142711fc0 {
class BSFixedString;
int FUN_142711fc0(uint64_t *a1,uint8_t *a2,uint32_t a3);
class BSFixedString {
public:
    static BSFixedString const & QEmptyString();
};

uint8_t * FUN_141b41ed0(uint8_t *, uint8_t *);

int FUN_142711fc0(uint64_t *a1,uint8_t *a2,uint32_t a3)
{
    int64_t v1;
    uint8_t *v2;
    uint32_t v3;

    *(bool *)*a1 = a3 >= *(uint32_t *)a1[1];
    if (*(char *)*a1 == '\0') goto LAB_14271204a;
    a3 = a3 - *(int *)a1[1];
    if (a3 < *(uint32_t *)(a1[2] + 0x18)) {
        v1 = *(int64_t *)(a1[2] + 8);
        v2 = ((uint8_t *)&(BSFixedString::QEmptyString()));
        if (*(int64_t *)(v1 + (uint64_t)a3 * 8) != *(int64_t *)v2) goto LAB_142712022;
        v3 = 1;
    }
    else {
LAB_142712022:
        v3 = 0;
    }
    *(uint8_t *)*a1 = v3;
    if (*(char *)*a1 != '\0') {
        FUN_141b41ed0((uint8_t *)(*(int64_t *)(a1[2] + 8) + (uint64_t)a3 * 8),a2);
    }
LAB_14271204a:
    return *(char *)*a1 != '\0';
}
}   // namespace f4m_142711fc0
