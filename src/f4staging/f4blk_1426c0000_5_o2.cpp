// src/f4staging/f4blk_1426c0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <cstdarg>
#include <memory>

// @f4 0x1426c5060
namespace f4m_1426c5060 {
extern "C" int FUN_1426a0030(void* self, void* a2, void* a3);
extern "C" void FUN_142630f30(const void* view, void* out);
extern "C" void FUN_142694bc0(void* a1, const char* fmt, uint64_t a3, void* a4);

struct FUN_1426c5060_Struct {
    uint64_t unk00;
    void* unk08;
    uint64_t* unk10;
    void* unk18;
};

extern "C" bool FUN_1426c5060(FUN_1426c5060_Struct* self, void* a2, void* a3)
{
    uint64_t view[2];
    view[0] = 0;
    view[1] = 0;

    if (FUN_1426a0030(self->unk08, a2, view) == 0) {
        FUN_142630f30(view, a3);
        return true;
    }

    FUN_142694bc0(self->unk18, "%s: \"%s\" not found in JSON", self->unk00, a2);
    *self->unk10 = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426c5060

// @f4 0x1426c50f0
namespace f4m_1426c50f0 {
struct JsonDocument;
struct ErrorLog;

// A JSON value handle (two words, empty when zero).
struct JsonValue
{
    uint64_t node;
    uint64_t document;
};

int FUN_1426a0030(JsonDocument* document, const char* name, JsonValue* value);
void FUN_1426629d0(JsonValue* value, void* out);
void FUN_142694bc0(ErrorLog* log, const char* format, const char* context, const char* name);

// Reads named members out of a JSON object, logging and recording an error for missing ones.
struct JsonObjectReader
{
    const char* context;   // 0x00
    JsonDocument* object;  // 0x08
    uint64_t* result;      // 0x10
    ErrorLog* log;         // 0x18

    bool FUN_1426c50f0(const char* name, void* out);
};

// Reads member name into out; returns false (and records "not found") when the object lacks it.
bool JsonObjectReader::FUN_1426c50f0(const char* name, void* out)
{
    JsonValue value = { 0, 0 };
    if (FUN_1426a0030(object, name, &value) == 0)
    {
        FUN_1426629d0(&value, out);
        return true;
    }
    FUN_142694bc0(log, "%s: \"%s\" not found in JSON", context, name);
    *result = 0x2000000000005;
    return false;
}
}   // namespace f4m_1426c50f0

// @f4 0x1426c5180
namespace f4m_1426c5180 {
// FUN_1426c5180: reads the value of a key from a JSON object into the destination through FUN_142624c00. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_142624c00(const EscapedStringView* view, void* destination);

const uint64_t kKeyNotFound = 0x0002000000000005;   // error 5 in category 0x20000

class JsonObject;
class Log;

struct JsonReader
{
    const char* name;
    JsonObject* object;
    uint64_t* error;
    Log* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, EscapedStringView* view);
void FUN_142694bc0(Log* log, const char* format, ...);

bool FUN_1426c5180(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_142624c00(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426c5180

// @f4 0x1426c5240
namespace f4m_1426c5240 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<32, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_142590870
{
public:
    FUN_142590870() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_142590870();

    TextStorage storage;
    uint64_t length;
    char local[32];
};
typedef FUN_142590870 FixedString32;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_142630f30(FixedString32& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5240
template <>
FixedString32 bnet::JsonSubString::str<FixedString32>() const
{
    FixedString32 result;
    FUN_142630f30(result);
    return result;
}
}   // namespace f4m_1426c5240

// @f4 0x1426c5290
namespace f4m_1426c5290 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<40, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425a90e0
{
public:
    FUN_1425a90e0() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_1425a90e0();

    TextStorage storage;
    uint64_t length;
    char local[40];
};
typedef FUN_1425a90e0 FixedString40;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_1426629d0(FixedString40& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426c5290
template <>
FixedString40 bnet::JsonSubString::str<FixedString40>() const
{
    FixedString40 result;
    FUN_1426629d0(result);
    return result;
}
}   // namespace f4m_1426c5290

// @f4 0x1426c5b40
namespace f4m_1426c5b40 {
struct Object;
struct Type1_10;

struct Object
{
	unsigned __int64 u0;
	char pad08[0x8];
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Type1_10
{
	unsigned __int64 u0;
};

extern char DAT_14306a278[];
void FUN_142694bc0(unsigned __int64, void*, unsigned __int64, unsigned __int64);

void FUN_1426c5b40(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u18;
	FUN_142694bc0(v0, DAT_14306a278, apThis->u0, auiArg1);
	Type1_10* v1 = apThis->p10;
	apThis->p10->u0 = 0x2000000000005;
}
}   // namespace f4m_1426c5b40

// @f4 0x1426c5b90
namespace f4m_1426c5b90 {
void FUN_1426c5bc0(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426c5b90(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426c5bc0(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426c5b90

// @f4 0x1426c5bc0
namespace f4m_1426c5bc0 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426c5bc0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x40];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x3f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_142683cf0(DynFixedString_1426c5bc0* self, size_t needed);

int DynFixedString_1426c5bc0::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_142683cf0(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_1426c5bc0

// @f4 0x1426c5ce0
namespace f4m_1426c5ce0 {
struct ConvertStringT
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct FlagBits
{
    bool value; // +0x0
};

void FUN_142630f30(void*, void*);
int FUN_1426a0030(void*, void*, void*, unsigned char);
bool FUN_1426c5060(ConvertStringT*, void*, void*, bool);

bool FUN_1426c5ce0(ConvertStringT* apArg1, void* apArg2, void* apArg3, unsigned char apArg4)
{
    FlagBits flags = {};
    if (apArg4 != 0)
    {
        StackObj20 tmp;
        tmp.m0 = 0;
        tmp.m8 = 0;
        if (FUN_1426a0030(apArg1->m8, apArg2, &tmp, apArg4) == 0)
        {
            FUN_142630f30(&tmp, apArg3);
            return true;
        }
        return false;
    }
    return FUN_1426c5060(apArg1, apArg2, apArg3, flags.value);
}
}   // namespace f4m_1426c5ce0

// @f4 0x1426c5d40
namespace f4m_1426c5d40 {
// 16-byte value filled by the JSON lookup (zero-initialized before the call).
struct Pair_1426c5d40 { uint64_t a; uint64_t b; };

int FUN_1426a0030(void* inner, void* a, Pair_1426c5d40* out);
void FUN_142624c00(Pair_1426c5d40* p, void* b);

// Empty tag passed by value: FUN_1426c5180 (the "required field" reader that logs
// "%s: \"%s\" not found in JSON") never reads its 4th argument, and the caller passes an
// arbitrary register byte for it, as MSVC does for an empty class argument.
struct Tag_1426c5180 {};

struct Owner_1426c5d40
{
    char pad00[8];
    void* inner;        // 0x08
    bool FUN_1426c5180(void* a, void* b, Tag_1426c5180 tag);
    bool FUN_1426c5d40(void* a, void* b, bool optional);
};

bool Owner_1426c5d40::FUN_1426c5d40(void* a, void* b, bool optional)
{
    if (optional)
    {
        Pair_1426c5d40 tmp = { 0, 0 };
        if (FUN_1426a0030(inner, a, &tmp) == 0)
        {
            FUN_142624c00(&tmp, b);
            return true;
        }
        return false;
    }
    return FUN_1426c5180(a, b, Tag_1426c5180());
}
}   // namespace f4m_1426c5d40

// @f4 0x1426c5dc0
namespace f4m_1426c5dc0 {
struct EscapedStringView {
    uint64_t a;
    uint64_t b;
};
extern "C" int FUN_1426a0030(void* p, void* key, EscapedStringView* out);
void UnescapeString(const EscapedStringView* view, void* out);
bool FUN_1426c5dc0(void** self, void* key, void* out) {
    EscapedStringView view = {0, 0};
    if (FUN_1426a0030(self[1], key, &view) == 0) {
        UnescapeString(&view, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c5dc0

// @f4 0x1426c5e10
namespace f4m_1426c5e10 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_142624c00(uint64_t* in, void* out);

bool FUN_1426c5e10(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 8), arg, tmp) == 0) {
        FUN_142624c00(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426c5e10

// @f4 0x1426c5e60
namespace f4m_1426c5e60 {
struct JsonObject;
struct JsonReaderLog;
struct DecodedText;

struct TextView
{
    const char* data;
    size_t size;
};

struct JsonReadError
{
    static const uint64_t MissingKey = 0x0002000000000005ULL;
    uint64_t code;
};

struct JsonReader
{
    const char* context;
    JsonObject* object;
    JsonReadError* error;
    JsonReaderLog* log;
};

int FUN_1426a0030(JsonObject* object, const char* key, TextView* text);
void FUN_142699720(const TextView* text, DecodedText* destination);
void FUN_142694bc0(JsonReaderLog* log, const char* format, ...);

bool FUN_1426c5e60(JsonReader* reader, const char* key, DecodedText* destination)
{
    TextView text = { 0, 0 };
    if (FUN_1426a0030(reader->object, key, &text) == 0)
    {
        FUN_142699720(&text, destination);
        return true;
    }

    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->context, key);
    reader->error->code = JsonReadError::MissingKey;
    return false;
}
}   // namespace f4m_1426c5e60

// @f4 0x1426c5ef0
namespace f4m_1426c5ef0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426c5f60(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426c5ef0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426c5f60);
}
}   // namespace f4m_1426c5ef0

// @f4 0x1426c5f30
namespace f4m_1426c5f30 {
extern void* DAT_1465a34c0;

void FUN_1426c6120(void* apArg1);

void FUN_1426c5f30(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426c6120(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c5f30

// @f4 0x1426c5f60
namespace f4m_1426c5f60 {
extern void* DAT_1465a34c0;

void FUN_1426c6120(void* apArg1);

void FUN_1426c5f60(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426c6120(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426c5f60

// @f4 0x1426c5f90
namespace f4m_1426c5f90 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0x44f];
    unsigned int m470; // +0x470
    uint8_t pad474[0x4];
    void* __restrict m478; // +0x478
    void* m480; // +0x480
    void* m488; // +0x488
    void* m490; // +0x490
    unsigned char m498; // +0x498
    uint8_t pad499[0x27];
    void* m4c0; // +0x4c0
    void* m4c8; // +0x4c8
    void* m4d0; // +0x4d0
    void* m4d8; // +0x4d8
    unsigned char m4e0; // +0x4e0
};

extern Object* (*DAT_1465a34b8)(int);

static inline void Help_1(Object*& ret_p2, Object*& result)
{
    ret_p2 = result;
}

Object* FUN_1426c5f90()
{
    Object* ret_p2;
    Object* result = (Object*)DAT_1465a34b8(0x520);
    if (result != 0)
    {
        result->m0 = 0;
        (&result->m8)[0] = 0;
        result->m10 = 0;
        (&result->m18)[0] = 0;
        (&result->m20)[0] = 0;
        result->m8 = result->m0;
        result->m470 = 6;
        result->m478 = 0;
        result->m480 = 0;
        (&result->m488)[0] = 0;
        result->m490 = 0;
        result->m498 = 0;
        (&result->m480)[0] = result->m478;
        result->m4c0 = 0;
        (&result->m4c8)[0] = 0;
        result->m4d0 = 0;
        result->m4d8 = 0;
        result->m4e0 = 0;
        (&result->m4c8)[0] = result->m4c0;
        { {
            Object*& ret_p2_in1 = ret_p2;
            Object*& result_in1 = result;
            ret_p2_in1 = result_in1;
        } goto exit_p2; }
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426c5f90
