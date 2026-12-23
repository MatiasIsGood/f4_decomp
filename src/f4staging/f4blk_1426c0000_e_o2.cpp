// src/f4staging/f4blk_1426c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <vector>
#include <stddef.h>

// @f4 0x1426ce190
namespace f4m_1426ce190 {
struct Arg;
void FUN_1426ce1b0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1426ce190(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1426ce1b0(a, b, c, d, false);
}
}   // namespace f4m_1426ce190

// @f4 0x1426ce330
namespace f4m_1426ce330 {
// FUN_1426ce330: reads the value of a key from a JSON object into the destination through FUN_1426ce450. When the
// key is missing it logs "<reader name>: "<key>" not found in JSON", records error 5 (category 0x20000) and returns
// false. The reader is a private stand-in in own words; EscapedStringView is named by the symbol
// map.

struct EscapedStringView
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1426ce450(const EscapedStringView* view, void* destination);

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

bool FUN_1426ce330(JsonReader* reader, const char* key, void* destination)
{
    EscapedStringView view = {};
    if (FUN_1426a0030(reader->object, key, &view) == 0)
    {
        FUN_1426ce450(&view, destination);
        return true;
    }
    FUN_142694bc0(reader->log, "%s: \"%s\" not found in JSON", reader->name, key);
    *reader->error = kKeyNotFound;
    return false;
}
}   // namespace f4m_1426ce330

// @f4 0x1426ce3c0
namespace f4m_1426ce3c0 {
// Reads a named string field out of a bnet JSON element and reports a
// descriptive parse failure on the owning reader object.

struct JsonSubString
{
    const char* text;
    size_t length;
};

struct ElementNode;
struct FixedStringBuffer;

// src: reasoned
int FUN_1426a0030(ElementNode* node, const char* name, JsonSubString& out);
void FUN_1426c9710(const JsonSubString& src, void* dest);
void FUN_142694bc0(FixedStringBuffer* message, const char* format, const char* readerName, const char* fieldName);

extern const char DAT_14306a278[];

// src: reasoned
struct JsonReader
{
    const char* readerName;
    ElementNode* node;
    unsigned __int64* status;
    FixedStringBuffer* message;
};

bool FUN_1426ce3c0(JsonReader* self, const char* fieldName, void* out)
{
    JsonSubString value;
    value.text = nullptr;
    value.length = 0;

    if (FUN_1426a0030(self->node, fieldName, value) == 0)
    {
        FUN_1426c9710(value, out);
        return true;
    }

    FUN_142694bc0(self->message, DAT_14306a278, self->readerName, fieldName);
    *self->status = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426ce3c0

// @f4 0x1426ce450
namespace f4m_1426ce450 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1426cf640(void* output, const char* bytes, unsigned int count);
size_t FUN_1426ce670(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426ce450(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426ce670(current - 1, 6, output);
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
        FUN_1426cf640(output, &value, 1);
    }
}
}   // namespace f4m_1426ce450

// @f4 0x1426ce500
namespace f4m_1426ce500 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426ce570(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426ce500(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426ce570);
}
}   // namespace f4m_1426ce500

// @f4 0x1426ce540
namespace f4m_1426ce540 {
extern void* DAT_1465a34c0;

void FUN_1426cf3f0(void* apArg1);

void FUN_1426ce540(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426cf3f0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ce540

// @f4 0x1426ce570
namespace f4m_1426ce570 {
extern void* DAT_1465a34c0;

void FUN_1426cf3f0(void* apArg1);

void FUN_1426ce570(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1426cf3f0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426ce570

// @f4 0x1426ce5a0
namespace f4m_1426ce5a0 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_1426ce5a0 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x730];
};

// Clears the block's first four pointers.
inline Block_1426ce5a0* InitBlock_1426ce5a0(Block_1426ce5a0* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x750-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_1426ce5a0* FUN_1426ce5a0()
{
    void* memory = DAT_1465a34b8(0x750);
    return memory ? InitBlock_1426ce5a0(static_cast<Block_1426ce5a0*>(memory)) : 0;
}
}   // namespace f4m_1426ce5a0

// @f4 0x1426ce5f0
namespace f4m_1426ce5f0 {
void FUN_142672740(void*);

void* FUN_1426ce5f0(void* object)
{
    if (object != 0) {
        FUN_142672740(object);
        return object;
    }
    return 0;
}
}   // namespace f4m_1426ce5f0

// @f4 0x1426ce620
namespace f4m_1426ce620 {
struct Obj_1426ce620;
void FUN_1426cec80(Obj_1426ce620* self, const Obj_1426ce620* src);

struct Obj_1426ce620
{
    char unk000[0x728];
    void* unk728;
    Obj_1426ce620(const Obj_1426ce620& o)
    {
        FUN_1426cec80(this, &o);
        unk728 = o.unk728;
    }
};

Obj_1426ce620* FUN_1426ce620(Obj_1426ce620* dest, const Obj_1426ce620* src)
{
    return new (dest) Obj_1426ce620(*src);
}
}   // namespace f4m_1426ce620

// @f4 0x1426ce670
namespace f4m_1426ce670 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426ce670

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1426cf640(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426ce670(const char* const pSrc, size_t length, FixedString128* out)
{
    const char* const pEnd = pSrc + length;

    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);

            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                FUN_1426cf640(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1426cf640(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1426cf640(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1426cf640(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426ce670

// @f4 0x1426ce7f0
namespace f4m_1426ce7f0 {
typedef uint8_t SlotStorage730[0x730];
extern void FUN_142672d70(SlotStorage730*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride730(SlotStorage730* begin, SlotStorage730* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142672d70(begin);
        }
    }
}
}   // namespace f4m_1426ce7f0

// @f4 0x1426ce830
namespace f4m_1426ce830 {
typedef uint8_t SlotStorage730[0x730];
extern void FUN_142672d70(SlotStorage730*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride730_1426ce830(SlotStorage730* begin, SlotStorage730* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142672d70(begin);
        }
    }
}
}   // namespace f4m_1426ce830

// @f4 0x1426ce880
namespace f4m_1426ce880 {
struct Tag {};

void FUN_142672740(void*);

void FUN_1426ce880(void* apArg1, void* apArg2, void* apArg3, Tag)
{
    if (apArg3 != 0)
    {
        FUN_142672740(apArg3);
    }
}
}   // namespace f4m_1426ce880

// @f4 0x1426ce8b0
namespace f4m_1426ce8b0 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void FUN_1426cec80(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value_1426ce8b0
{
    char base[0x728];
    void* tail;
    Value_1426ce8b0(const Value_1426ce8b0& other)
    {
        FUN_1426cec80(this, &other);
        tail = other.tail;
    }
};

struct Allocator_1426ce8b0
{
    void FUN_1426ce8b0(void* where, Value_1426ce8b0* p, const Value_1426ce8b0& value);
};

void Allocator_1426ce8b0::FUN_1426ce8b0(void* where, Value_1426ce8b0* p, const Value_1426ce8b0& value)
{
    ::new ((void*)p) Value_1426ce8b0(value);
}
}   // namespace f4m_1426ce8b0

// @f4 0x1426ce910
namespace f4m_1426ce910 {
struct Tag
{
};
void FUN_1426ce950(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426ce910(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426ce950(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426ce910

// @f4 0x1426ce950
namespace f4m_1426ce950 {
// src: reasoned from the record constructor and the following pointer
struct Record_1426cec80;
void FUN_142672d70(Record_1426cec80* record);

struct Record_1426cec80 {
    std::aligned_storage<0x728, 8>::type storage;
    Record_1426cec80(Record_1426cec80&);
    ~Record_1426cec80() { FUN_142672d70(this); }
};

// src: PDB 1.10.155
namespace bnet {
namespace Entitlements {
class Mapping {
public:
    Record_1426cec80 record;
    void* extra;
};
}
namespace _impl {
template <class T> class StdAllocator;
}
}

namespace std {
template <class T> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};
}

using bnet::Entitlements::Mapping;

// src: PDB 1.10.155
namespace std {
template <class Input, class Output, class Allocator, class T>
Output _Uninit_move(Input, Input, Output, _Wrap_alloc<Allocator>&, T*, _Nonscalar_ptr_iterator_tag);

template <>
Mapping* _Uninit_move(Mapping* first, Mapping* last, Mapping* dest,
    std::_Wrap_alloc<bnet::_impl::StdAllocator<Mapping> >&, Mapping*,
    std::_Nonscalar_ptr_iterator_tag) {
    Mapping* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (dest) Mapping(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            if (next) {
                next->~Mapping();
            }
        }
        throw;
    }
    return dest;
}
}
}   // namespace f4m_1426ce950

// @f4 0x1426ce9c0
namespace f4m_1426ce9c0 {
// FUN_1426ce9c0: passes its four arguments on to FUN_1426ce950 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426ce9c0 {
};

void FUN_1426ce950(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426ce9c0 a_tag);

void FUN_1426ce9c0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426ce9c0 tag;
    FUN_1426ce950(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426ce9c0

// @f4 0x1426cea10
namespace f4m_1426cea10 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void FUN_1426cec80(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value_1426cea10
{
    char base[0x728];
    void* tail;
    Value_1426cea10(const Value_1426cea10& other)
    {
        FUN_1426cec80(this, &other);
        tail = other.tail;
    }
};

struct Allocator_1426cea10
{
    void FUN_1426cea10(Value_1426cea10* p, const Value_1426cea10& value);
};

void Allocator_1426cea10::FUN_1426cea10(Value_1426cea10* p, const Value_1426cea10& value)
{
    ::new ((void*)p) Value_1426cea10(value);
}
}   // namespace f4m_1426cea10

// @f4 0x1426cea60
namespace f4m_1426cea60 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void FUN_1426cec80(void* self, const void* other); // copy-constructs the first 0x728 bytes (base part)

struct Value_1426cea60
{
    char base[0x728];
    void* tail;
    Value_1426cea60(const Value_1426cea60& other)
    {
        FUN_1426cec80(this, &other);
        tail = other.tail;
    }
};

struct Allocator_1426cea60
{
    void FUN_1426cea60(Value_1426cea60* p, const Value_1426cea60& value);
};

void Allocator_1426cea60::FUN_1426cea60(Value_1426cea60* p, const Value_1426cea60& value)
{
    ::new ((void*)p) Value_1426cea60(value);
}
}   // namespace f4m_1426cea60

// @f4 0x1426ceaf0
namespace f4m_1426ceaf0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (FUN_142673c00) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426ceaf0
{
public:
    FixedString_1426ceaf0(const FixedString_1426ceaf0& that);

private:
    void FUN_142673c00(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426ceaf0::FixedString_1426ceaf0(const FixedString_1426ceaf0& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142673c00(that.c_str(), that.length());
}
}   // namespace f4m_1426ceaf0

// @f4 0x1426ceb50
namespace f4m_1426ceb50 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (FUN_142673c00) is not in the symbol map, so the buffer size is unknown.
class FixedString_1426ceb50
{
public:
    FixedString_1426ceb50(const FixedString_1426ceb50& that);

private:
    void FUN_142673c00(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_1426ceb50::FixedString_1426ceb50(const FixedString_1426ceb50& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142673c00(that.c_str(), that.length());
}
}   // namespace f4m_1426ceb50

// @f4 0x1426cec80
namespace f4m_1426cec80 {
extern "C" void FUN_142673c00(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_1425ab850(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_14263ebe0(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_14257a230(void*, const char*, unsigned __int64) throw(...);
extern "C" void FUN_1426cef00(void*, const void*) throw(...);

struct Entitlement
{
    struct Blob512
    {
        unsigned __int64 field00;
        unsigned __int64 field08;
        unsigned __int64 field10;
        unsigned __int64 field18;
        char m_buffer[512];
    };
    struct Blob112
    {
        unsigned __int64 field00;
        unsigned __int64 field08;
        unsigned __int64 field10;
        unsigned __int64 field18;
        char m_buffer[112];
    };

    Blob512 field000;
    Blob512 field220;
    Blob112 field440;

    Entitlement(const Entitlement& other);

    ~Entitlement();
};

struct DynStrA_1426cec80
{
    struct DynBufA_1426cec80
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufA_1426cec80() : first(0), last(0), end(0)
        {
        }

        ~DynBufA_1426cec80();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[56];

    DynStrA_1426cec80(DynStrA_1426cec80& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        FUN_142673c00(this, text, other.length);
    }

    ~DynStrA_1426cec80();
};

struct DynStrB_1426cec80
{
    struct DynBufB_1426cec80
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufB_1426cec80() : first(0), last(0), end(0)
        {
        }

        ~DynBufB_1426cec80();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[40];

    DynStrB_1426cec80(DynStrB_1426cec80& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        FUN_1425ab850(this, text, other.length);
    }

    ~DynStrB_1426cec80();
};

struct DynStrC_1426cec80
{
    struct DynBufC_1426cec80
    {
        char* volatile first;
        char* volatile last;
        char* end;

        DynBufC_1426cec80() : first(0), last(0), end(0)
        {
        }

        ~DynBufC_1426cec80();
    } dynamicBuffer;
    unsigned __int64 length;
    char m_buffer[40];

    DynStrC_1426cec80(DynStrC_1426cec80& other) : dynamicBuffer(), length(0)
    {
        m_buffer[0] = 0;
        dynamicBuffer.last = dynamicBuffer.first;

        const char* text = other.dynamicBuffer.first;
        if (other.dynamicBuffer.end == text)
            text = other.m_buffer;
        FUN_14263ebe0(this, text, other.length);
    }

    ~DynStrC_1426cec80();
};

struct FixedStrE_1426cec80
{
    unsigned __int64 unk00;
    unsigned __int64 length;
    char m_buffer[256];

    FixedStrE_1426cec80(FixedStrE_1426cec80& other) : length(0)
    {
        m_buffer[0] = 0;

        FUN_14257a230(this, other.m_buffer, other.length);
    }
};

// Two numbers and the name that goes with them.
struct Identifier
{
    int field00;
    int field04;
    DynStrA_1426cec80 name;

    Identifier(Identifier& other) : field00(other.field00), field04(other.field04), name(other.name)
    {
    }
    ~Identifier();
};

struct Record_1426cec80
{
    int field00;
    int unk04;
    Identifier id08;
    Entitlement entitlement68;
    DynStrB_1426cec80 str538;
    int field580;
    DynStrC_1426cec80 str588;
    DynStrC_1426cec80 str5d0;
    FixedStrE_1426cec80 str618;

    Record_1426cec80(Record_1426cec80& other);
};

// src: reasoned copy constructor matching FUN_1426cec80 at 0x1426cec80
Record_1426cec80::Record_1426cec80(Record_1426cec80& other)
    : field00(other.field00),
      id08(other.id08),
      entitlement68(other.entitlement68),
      str538(other.str538),
      field580(other.field580),
      str588(other.str588),
      str5d0(other.str5d0),
      str618(other.str618)
{
}
}   // namespace f4m_1426cec80

// @f4 0x1426cee20
namespace f4m_1426cee20 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

struct DynFixedString_142673c00
{
    __forceinline DynFixedString_142673c00(const DynFixedString_142673c00& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cee20
{
    StringRecord_1426cee20(const StringRecord_1426cee20& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;
};

StringRecord_1426cee20::StringRecord_1426cee20(const StringRecord_1426cee20& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace f4m_1426cee20

// @f4 0x1426cee90
namespace f4m_1426cee90 {

// The growing part of the string. Only this has a destructor, so only this is undone when a
// constructor fails.
struct TextBuffer
{
    TextBuffer() : first(0), last(0), end(0) {}
    ~TextBuffer();

    void Clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

struct DynFixedString_142673c00
{
    __forceinline DynFixedString_142673c00(const DynFixedString_142673c00& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        Append(other.c_str(), other.length());
    }
    size_t capacity() const { return m_data.end - m_data.first; }
    const char* c_str() const { return capacity() ? &m_data.first[0] : m_buffer; }
    uint64_t length() const { return m_length; }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[1];       // +0x20
};

// src: reasoned name for a copy constructor with two scalar fields and a string
struct StringRecord_1426cee90
{
    StringRecord_1426cee90(const StringRecord_1426cee90& source);

    uint32_t firstValue;
    uint32_t secondValue;
    DynFixedString_142673c00 text;
};

StringRecord_1426cee90::StringRecord_1426cee90(const StringRecord_1426cee90& source)
    : firstValue(source.firstValue), secondValue(source.secondValue), text(source.text)
{
}

}   // namespace f4m_1426cee90

// @f4 0x1426cef00
namespace f4m_1426cef00 {
extern void (*DAT_1465a34c0)(void *);
namespace bnet {
enum Platform : int;
namespace _impl {
template <class T> class StdAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef StdAllocator<U> other;
  };
  void deallocate(T *p, size_t) { DAT_1465a34c0(p); }
  T *allocate(size_t);
};
} // namespace _impl
} // namespace bnet
template <size_t N> struct BNetText {
  std::vector<char, bnet::_impl::StdAllocator<char>> buffer;
  size_t length;
  char local[N];
  const char *text() const { return buffer.capacity() ? buffer.data() : local; }
  void append(const char *, size_t);
  BNetText(const BNetText &rhs) {
    length = 0;
    local[0] = 0;
    buffer.clear();
    append(rhs.text(), rhs.length);
  }
};
void FUN_142673c00(BNetText<50> *, const char *, size_t);
void FUN_1426715f0(BNetText<200> *, const char *, size_t);
void FUN_142612520(BNetText<80> *, const char *, size_t);
template <> inline void BNetText<50>::append(const char *s, size_t n) {
  FUN_142673c00(this, s, n);
}
template <> inline void BNetText<200>::append(const char *s, size_t n) {
  FUN_1426715f0(this, s, n);
}
template <> inline void BNetText<80>::append(const char *s, size_t n) {
  FUN_142612520(this, s, n);
}
template <int kPart> struct EntitlementIdentifier {
  unsigned status, id;
  BNetText<50> name;

  ~EntitlementIdentifier();
};
struct BNetFixedString {
  void *type;
  size_t used;
  char text[256];
  void FUN_14257a230(const char *, size_t);
  BNetFixedString(const BNetFixedString &rhs) {
    used = 0;
    text[0] = 0;
    FUN_14257a230(rhs.text, rhs.used);
  }
};
template <class T> struct RecordList {
  std::vector<T, bnet::_impl::StdAllocator<T>> records;
  size_t count;
  T local[8];
};
struct PlatformIDs;
struct Platforms;
PlatformIDs *FUN_142671080(PlatformIDs *, const PlatformIDs *);
Platforms *FUN_142671100(Platforms *, const Platforms *);
struct PlatformIDs : RecordList<int> {
  PlatformIDs(const PlatformIDs &src) {
    count = 0;
    FUN_142671080(this, &src);
  }
};
struct Platforms : RecordList<bnet::Platform> {
  Platforms(const Platforms &src) {
    count = 0;
    FUN_142671100(this, &src);
  }
};
struct Entitlement {
  Entitlement(const Entitlement &);
  EntitlementIdentifier<0> entitlementID;
  BNetText<200> description;
  EntitlementIdentifier<1> categoryID;
  EntitlementIdentifier<2> publisherID;
  EntitlementIdentifier<3> productID;
  EntitlementIdentifier<4> franchiseID;
  BNetText<80> businessID;
  BNetFixedString inGameID;
  unsigned status;
  bool stackable, consumable, expired;
  PlatformIDs platformIDs;
  Platforms platforms;
};

// src: reasoned from the entitlement assignment and member order
Entitlement::Entitlement(const Entitlement &src)
    : entitlementID(src.entitlementID), description(src.description),
      categoryID(src.categoryID), publisherID(src.publisherID), productID(src.productID),
      franchiseID(src.franchiseID), businessID(src.businessID), inGameID(src.inGameID),
      status(src.status), stackable(src.stackable), consumable(src.consumable),
      expired(src.expired), platformIDs(src.platformIDs), platforms(src.platforms) {}
}   // namespace f4m_1426cef00
