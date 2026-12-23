// src/f4staging/f4blk_1426d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <stdint.h>

// @f4 0x1426d0020
namespace f4m_1426d0020 {
struct Object_1426d0020 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x730 bytes into it).
void* FUN_1426d0020(Object_1426d0020* object)
{
    return object->member - 0x730;
}
}   // namespace f4m_1426d0020

// @f4 0x1426d0030
namespace f4m_1426d0030 {
// src: REASONED returns the last byte index, or the observed default for an empty range.
size_t LastByteIndexOr24(const unsigned char* const* fields) {
    const size_t size = fields[2] - fields[0];
    if (size) {
        return size - 1;
    }
    return 0x24;
}
}   // namespace f4m_1426d0030

// @f4 0x1426d0050
namespace f4m_1426d0050 {
struct Entry_1426d0050 {
    char data[0x730];
};
struct Object_1426d0050 {
    Entry_1426d0050* begin;     // 00
    Entry_1426d0050* end;       // 08
    Entry_1426d0050* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t FUN_1426d0050(Object_1426d0050* object)
{
    Entry_1426d0050* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace f4m_1426d0050

// @f4 0x1426d0090
namespace f4m_1426d0090 {
struct FUN_1426d0090_Element
{
    uint8_t data[1840];
};

// Reasoned: vector size for 1840-byte elements.
struct FUN_1426d0090_Vector
{
    ptrdiff_t FUN_1426d0090() const;

    FUN_1426d0090_Element* begin; // 0x00
    FUN_1426d0090_Element* end;   // 0x08
    FUN_1426d0090_Element* last;  // 0x10
};

ptrdiff_t FUN_1426d0090_Vector::FUN_1426d0090() const
{
    return last - begin;
}
}   // namespace f4m_1426d0090

// @f4 0x1426d00c0
namespace f4m_1426d00c0 {
struct StandInStruct {
    void* first;
    void* second;

};

void* FUN_1426d00c0(StandInStruct* obj)
{
    if (obj->first == obj->second) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(obj) + 0x20);
    }
    return obj->first;
}
}   // namespace f4m_1426d00c0

// @f4 0x1426d00d0
namespace f4m_1426d00d0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" uint64_t FUN_1426d00d0(TargetStruct* self)
{
    uint64_t rdx = self->unk00;
    uint64_t rax = self->unk18;

    if (rdx != self->unk08)
    {
        return (rdx + rax * 8);
    }

    return (uintptr_t)self + (rax + 4) * 8;
}
}   // namespace f4m_1426d00d0

// @f4 0x1426d00f0
namespace f4m_1426d00f0 {
extern "C" void FUN_142672d70(void* self);
extern "C" void FUN_1426d0170(void* self);

struct Cls_1426d00f0 {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20[0x730];
};

extern "C" void FUN_1426d00f0(Cls_1426d00f0* self)
{
    if (self->unk00 == self->unk08) {
        uint64_t i = 0;
        if (self->unk18 > 0) {
            uint8_t* p = self->unk20;
            do {
                FUN_142672d70(p);
                ++i;
                p += 0x730;
            } while (i < self->unk18);
            self->unk18 = 0;
            return;
        }
        self->unk18 = 0;
        return;
    }
    FUN_1426d0170(self);
    self->unk18 = 0;
}
}   // namespace f4m_1426d00f0

// @f4 0x1426d0170
namespace f4m_1426d0170 {
struct Element730_1426d0170 {
    uint8_t unk00[0x730];
};

struct ElementRange_1426d0170 {
    Element730_1426d0170* begin;
    Element730_1426d0170* end;
};

void FUN_142672d70(Element730_1426d0170* element);

void FUN_1426d0170(ElementRange_1426d0170* range)
{
    Element730_1426d0170* end = range->end;
    Element730_1426d0170* element = range->begin;

    if (element != end)
    {
        do
        {
            if (element != 0)
                FUN_142672d70(element);
            element = (Element730_1426d0170*)((uint8_t*)element + 0x730);
        } while (element != end);

        range->end = range->begin;
        return;
    }

    range->end = element;
}
}   // namespace f4m_1426d0170

// @f4 0x1426d01e0
namespace f4m_1426d01e0 {
struct Base_FUN_1426cec80
{
    Base_FUN_1426cec80(const Base_FUN_1426cec80& src);
    char data[0x728];
};

struct Item_1426d01e0 : Base_FUN_1426cec80
{
    Item_1426d01e0(const Item_1426d01e0& src) : Base_FUN_1426cec80(src), extra(src.extra) {}
    uint64_t extra;     // 0x728
};


void FUN_1426d01e0(void* unused, Item_1426d01e0* dst, const Item_1426d01e0* src)
{
    new (dst) Item_1426d01e0(*src);
}
}   // namespace f4m_1426d01e0

// @f4 0x1426d0360
namespace f4m_1426d0360 {
struct Element_1426d0360 {
    char data[0x730];
};
struct Vector_1426d0360 {
    Element_1426d0360* first;
    Element_1426d0360* last;
    Element_1426d0360* end;
};
void FUN_1426cfe30(Vector_1426d0360* vector, size_t count);
void FUN_142672740(Element_1426d0360* element);

// Appends a default-constructed element (FUN_142672740), growing the vector by one when it is full.
void FUN_1426d0360(Vector_1426d0360* vector)
{
    if (vector->last == vector->end) {
        FUN_1426cfe30(vector, 1);
    }
    Element_1426d0360* slot = vector->last;
    if (slot) {
        FUN_142672740(slot);
    }
    ++vector->last;
}
}   // namespace f4m_1426d0360

// @f4 0x1426d0410
namespace f4m_1426d0410 {
struct RecordPayload {
    unsigned __int64 storage[0x728 / 8];
    void FUN_1426cec80(const RecordPayload& source);
    RecordPayload(const RecordPayload& source) { FUN_1426cec80(source); }
};
struct Record {
    RecordPayload payload;
    unsigned __int64 value;
};
static_assert(sizeof(Record) == 0x730, "record stride");
class RecordVector {
public:
    Record* first;
    Record* last;
    Record* limit;

    void FUN_1426cfe30(size_t extra);
    void push_back(const Record& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void RecordVector::push_back(const Record& entry)
{
    std::allocator<Record> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            FUN_1426cfe30(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, first[index]);
    } else {
        if (last == limit)
            FUN_1426cfe30(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, entry);
    }
    ++last;
}
}   // namespace f4m_1426d0410

// @f4 0x1426d0560
namespace f4m_1426d0560 {
// FUN_1426d0560 std::vector-like reserve: ensure capacity for at least `count` elements.
// Each element occupies 0x730 bytes; the stored end pointers are byte addresses.
// src: MSVC std::vector<T>::reserve pattern (max_size magic and "vector<T> too long" string).

namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

struct VectorBytes {
    char* begin;    // +0x00
    char* last;     // +0x08
    char* endcap;   // +0x10
};

void FUN_1426cfd40(VectorBytes* self, size_t count);

void FUN_1426d0560(VectorBytes* self, size_t count)
{
    ptrdiff_t capacityBytes = self->endcap - self->begin;
    size_t capacity = (size_t)(capacityBytes / (ptrdiff_t)0x730);
    if (capacity >= count)
        return;
    if (count > 0x239e0d5b450239ULL) {
        std::_Xlength_error("vector<T> too long");
    }
    FUN_1426cfd40(self, count);
}
}   // namespace f4m_1426d0560

// @f4 0x1426d0630
namespace f4m_1426d0630 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_1426d0e70(uint64_t* in, void* out);

bool FUN_1426d0630(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        FUN_1426d0e70(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0630

// @f4 0x1426d0680
namespace f4m_1426d0680 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_1426629d0(uint64_t* in, void* out);

bool FUN_1426d0680(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        FUN_1426629d0(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0680

// @f4 0x1426d06d0
namespace f4m_1426d06d0 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_1426c97c0(uint64_t* in, void* out);

bool FUN_1426d06d0(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        FUN_1426c97c0(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d06d0

// @f4 0x1426d0720
namespace f4m_1426d0720 {
void FUN_1426d0740(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1426d0720(void* first, void* second, void* third, void* fourth)
{
    FUN_1426d0740(first, second, third, fourth, 1);
}
}   // namespace f4m_1426d0720

// @f4 0x1426d08b0
namespace f4m_1426d08b0 {
void FUN_1426d08d0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_1426d08b0(void* first, void* second, void* third, void* fourth)
{
    FUN_1426d08d0(first, second, third, fourth, 1);
}
}   // namespace f4m_1426d08b0

// @f4 0x1426d0a40
namespace f4m_1426d0a40 {
struct Arg;
void FUN_1426d0a60(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1426d0a40(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1426d0a60(a, b, c, d, false);
}
}   // namespace f4m_1426d0a40

// @f4 0x1426d0bd0
namespace f4m_1426d0bd0 {
// src: reasoned
// Looks up an entry through the owning object's table, passes it to the
// callback along with the caller's value and two of the owner's members, then
// reports whether the owner's entry list ended up empty.

typedef bool (*LookupCallback)(void* entry, void* value, void** entries, void* extra);

int FUN_14269fb10(void* table, void* key, void** out);

struct LookupOwner
{
    int pad_00;
    void* table;      // +0x08
    void** entries;   // +0x10
    void* extra;      // +0x18
};

bool FUN_1426d0bd0(LookupOwner* owner, void* key, LookupCallback callback, void* value)
{
    void* entry;
    bool empty = false;

    if (FUN_14269fb10(owner->table, key, &entry) == 0)
    {
        callback(entry, value, owner->entries, owner->extra);
        empty = *owner->entries == 0;
    }

    return empty;
}
}   // namespace f4m_1426d0bd0

// @f4 0x1426d0c40
namespace f4m_1426d0c40 {
// FUN_1426d0c40: reads one named member of a JSON object through a reader function. When the member is found it is
// handed to the reader (a null member is skipped when asked) and the read succeeds unless an error was recorded;
// when it is missing and not optional, a "not found" message is reported and the error set. The reader context, the
// JSON value and the error are private stand-ins in own words.

struct JsonObject;
struct MessageSink;

struct JsonValue
{
    int32_t type;
};

typedef void (*ReadFunction)(JsonValue* value, void* out, uint64_t* error, MessageSink* messages);

int FUN_14269fb10(JsonObject* object, const char* key, JsonValue** value);   // finds a member by name
void FUN_142694bc0(MessageSink* messages, const char* format, ...);         // reports a formatted message

struct JsonReader
{
    bool FUN_1426d0c40(const char* key, ReadFunction read, void* out, bool optional, bool skipNull);

    const char* name;
    JsonObject* object;
    uint64_t* error;
    MessageSink* messages;
};

bool JsonReader::FUN_1426d0c40(const char* key, ReadFunction read, void* out, bool optional, bool skipNull)
{
    JsonValue* value;
    if (FUN_14269fb10(object, key, &value) == 0)
    {
        if (skipNull && value->type == 6)
            return false;
        read(value, out, error, messages);
        return *error == 0;
    }
    if (!optional)
    {
        FUN_142694bc0(messages, "%s: \"%s\" not found in JSON", name, key);
        *error = 0x2000000000005;
    }
    return false;
}
}   // namespace f4m_1426d0c40

// @f4 0x1426d0cf0
namespace f4m_1426d0cf0 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_1426d0e70(uint64_t* in, void* out);

bool FUN_1426d0cf0(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        FUN_1426d0e70(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0cf0

// @f4 0x1426d0d40
namespace f4m_1426d0d40 {
// FUN_1426d0d40: reads the value of a key from a JSON object into the destination through FUN_1426d0e70. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1426d0e70(const EscapedStringView* view, void* destination);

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

bool FUN_1426d0d40(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_1426d0e70(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426d0d40

// @f4 0x1426d0dd0
namespace f4m_1426d0dd0 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_1426629d0(uint64_t* in, void* out);

bool FUN_1426d0dd0(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        FUN_1426629d0(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0dd0

// @f4 0x1426d0e20
namespace f4m_1426d0e20 {
extern int FUN_1426a0030(void* obj, void* arg, uint64_t* out);
extern void FUN_1426c97c0(uint64_t* in, void* out);

bool FUN_1426d0e20(const void* self, void* arg, void* out)
{
    uint64_t tmp[2];
    tmp[0] = 0;
    tmp[1] = 0;
    if (FUN_1426a0030(*reinterpret_cast<void* const*>(static_cast<const uint8_t*>(self) + 0x8), arg, tmp) == 0) {
        FUN_1426c97c0(tmp, out);
        return true;
    }
    return false;
}
}   // namespace f4m_1426d0e20

// @f4 0x1426d0e70
namespace f4m_1426d0e70 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_142690f50(void* output, const char* bytes, unsigned int count);
size_t FUN_1426d10c0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426d0e70(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426d10c0(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_142690f50(output, &value, 1);
    }
}
}   // namespace f4m_1426d0e70

// @f4 0x1426d0f20
namespace f4m_1426d0f20 {
// reasoned: a position inside the string buffer
struct Iterator_1426d0f20
{
	Iterator_1426d0f20() : m_pos(0)
	{
	}

	char* m_pos;
};

// reasoned: a string with an inline buffer of N characters (begin/end/capacity over m_local)
template <unsigned N> class FixedString_1426d0f20
{
public:
	FixedString_1426d0f20() : m_capacity(0), m_allocated(0)
	{
		m_local[0] = 0;
		m_end = m_begin;
	}

	Iterator_1426d0f20 m_begin;   // 00
	Iterator_1426d0f20 m_end;     // 08
	char* m_capacity;    // 10
	char* m_allocated;   // 18
	char m_local[N];     // 20
};

// reasoned: an error code followed by two inline strings
struct ErrorStrings_1426d0f20
{
	ErrorStrings_1426d0f20() : m_error(0)
	{
	}

	int m_error;                             // 000
	FixedString_1426d0f20<200> m_first;      // 008
	FixedString_1426d0f20<200> m_second;     // 0f0
};

// reasoned: placement construct helper; no name or signature is known
ErrorStrings_1426d0f20* FUN_1426d0f20(ErrorStrings_1426d0f20* apObject)
{
	return new (apObject) ErrorStrings_1426d0f20();
}
}   // namespace f4m_1426d0f20

// @f4 0x1426d0f80
namespace f4m_1426d0f80 {
struct _FUN_14268ec60 { int unk00; _FUN_14268ec60(const _FUN_14268ec60& src); };

_FUN_14268ec60* FUN_1426d0f80(_FUN_14268ec60* dest, const _FUN_14268ec60* src)
{ return new (dest) _FUN_14268ec60(*src); }
}   // namespace f4m_1426d0f80

// @f4 0x1426d0fb0
namespace f4m_1426d0fb0 {
// FUN_1426d0fb0: copy-constructs one element of the block's element type into
// storage the caller provides, and hands the storage back.
// The element type's copy constructor is out of line at 0x14268ed30, so the
// stand-in class carries that address; only its copy constructor matters here.
struct _FUN_14268ed30
{
    int unk00;

    _FUN_14268ed30(const _FUN_14268ed30& src);
};

_FUN_14268ed30* FUN_1426d0fb0(_FUN_14268ed30* dest, const _FUN_14268ed30* src)
{
    return new (dest) _FUN_14268ed30(*src);
}
}   // namespace f4m_1426d0fb0
