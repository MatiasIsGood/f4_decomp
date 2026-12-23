// src/f4staging/f4blk_142640000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <vector>
#include <algorithm>

// @f4 0x142644180
namespace f4m_142644180 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned short m20; // +0x20
    uint8_t pad22[0xfe];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    void* m138; // +0x138
    unsigned short m140; // +0x140
    uint8_t pad142[0xfe];
    unsigned short m240; // +0x240
    unsigned char m242; // +0x242
    uint8_t pad243[0x5];
    void* m248; // +0x248
    void* m250; // +0x250
    void* m258; // +0x258
    void* m260; // +0x260
    unsigned char m268; // +0x268
};


Object* FUN_142644180(Object* apArg1)
{
    apArg1->m0 = 0;
    (&apArg1->m8)[0] = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    (&apArg1->m20)[0] = 0;
    apArg1->m8 = apArg1->m0;
    (&apArg1->m120)[0] = 0;
    apArg1->m128 = 0;
    apArg1->m130 = 0;
    apArg1->m138 = 0;
    apArg1->m140 = 0;
    apArg1->m128 = (&apArg1->m120)[0];
    (&apArg1->m240)[0] = 0;
    apArg1->m242 = 0;
    (&apArg1->m248)[0] = 0;
    apArg1->m250 = 0;
    apArg1->m258 = 0;
    apArg1->m260 = 0;
    apArg1->m268 = 0;
    apArg1->m250 = (&apArg1->m248)[0];
    return apArg1;
}
}   // namespace f4m_142644180

// @f4 0x142644210
namespace f4m_142644210 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142644e60(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142644210(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142644e60(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142644210

// @f4 0x142644280
namespace f4m_142644280 {
// A text buffer with 2048 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142644280
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2048];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142644e60(const char* a_text, unsigned long long a_length);
	TextBuffer_142644280* FUN_142644280(const TextBuffer_142644280& a_other);
};

TextBuffer_142644280* TextBuffer_142644280::FUN_142644280(const TextBuffer_142644280& a_other)
{
	Clear();
	FUN_142644e60(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142644280

// @f4 0x1426442d0
namespace f4m_1426442d0 {
struct BnetBuffer_1426442d0;
void FUN_142644df0(BnetBuffer_1426442d0* self);
struct BnetBuffer_1426442d0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1426442d0& Reset();
};
BnetBuffer_1426442d0& BnetBuffer_1426442d0::Reset() { Clear(); FUN_142644df0(this); return *this; }
}   // namespace f4m_1426442d0

// @f4 0x142644300
namespace f4m_142644300 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142644e60(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142644300(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142644e60(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142644300

// @f4 0x142644370
namespace f4m_142644370 {
// A text buffer with 2048 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_142644370
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2048];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142644e60(const char* a_text, unsigned long long a_length);
	TextBuffer_142644370* FUN_142644370(const TextBuffer_142644370& a_other);
};

TextBuffer_142644370* TextBuffer_142644370::FUN_142644370(const TextBuffer_142644370& a_other)
{
	Clear();
	FUN_142644e60(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_142644370

// @f4 0x1426443c0
namespace f4m_1426443c0 {
struct BnetBuffer_1426443c0;
void FUN_142644df0(BnetBuffer_1426443c0* self);
struct BnetBuffer_1426443c0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1426443c0& Reset();
};
BnetBuffer_1426443c0& BnetBuffer_1426443c0::Reset() { Clear(); FUN_142644df0(this); return *this; }
}   // namespace f4m_1426443c0

// @f4 0x1426443f0
namespace f4m_1426443f0 {
struct FixedString128;
struct FixedString48;
void FUN_142645050(FixedString128*, const wchar_t*, size_t);
void FUN_14260c570(void*, void*);

// Wide string with heap range plus a small inline buffer
struct WideString_1426443f0 {
    wchar_t* m_begin;
    wchar_t* m_cursor;
    wchar_t* m_end;
    size_t m_length;
    wchar_t m_inline[1];
};

// src: reasoned name unknown; move-constructs a wide string, emptying the source
WideString_1426443f0* FUN_1426443f0(WideString_1426443f0* self, WideString_1426443f0* other)
{
    self->m_length = 0;
    self->m_inline[0] = 0;
    self->m_cursor = self->m_begin;
    if ((size_t)(other->m_end - other->m_begin) > 0) {
        FUN_14260c570(self, other);
        self->m_length = other->m_length;
    } else {
        FUN_142645050(reinterpret_cast<FixedString128*>((FixedString48*)self), other->m_inline, other->m_length);
    }
    other->m_length = 0;
    other->m_inline[0] = 0;
    other->m_cursor = other->m_begin;
    return self;
}
}   // namespace f4m_1426443f0

// @f4 0x142644460
namespace f4m_142644460 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& FUN_142644460(const WideText& text);
};

void FUN_142645050(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::FUN_142644460(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    FUN_142645050(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_142644460

// @f4 0x1426444b0
namespace f4m_1426444b0 {
void FUN_1426443f0(void* apThis);

void* FUN_1426444b0(void* apThis)
{
	FUN_1426443f0(apThis);
	return apThis;
}
}   // namespace f4m_1426444b0

// @f4 0x1426444d0
namespace f4m_1426444d0 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& FUN_1426444d0(const WideText& text);
};

void FUN_142645050(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::FUN_1426444d0(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    FUN_142645050(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_1426444d0

// @f4 0x142644520
namespace f4m_142644520 {
struct ByteString;

size_t FUN_14259b740(const char* text);
void FUN_142645630(ByteString* string, const char* data, size_t size);

// Assigns a C string, keeping its terminator, and returns the string.
ByteString* FUN_142644520(ByteString* string, const char* text)
{
    FUN_142645630(string, text, FUN_14259b740(text) + 1);
    return string;
}
}   // namespace f4m_142644520

// @f4 0x142644560
namespace f4m_142644560 {
void FUN_1426443f0(void* apThis);

void* FUN_142644560(void* apThis)
{
	FUN_1426443f0(apThis);
	return apThis;
}
}   // namespace f4m_142644560

// @f4 0x142644580
namespace f4m_142644580 {
// A wide string with a small inline buffer: heap storage when capacity is non-zero.  src: reasoned name
struct WideText {
    wchar_t* begin;
    char unknown008[0x8];
    wchar_t* capacityEnd;
    size_t length;
    wchar_t inlineBuffer[1];

    const wchar_t* Data() const { return (size_t)(capacityEnd - begin) > 0 ? begin : inlineBuffer; }
};

// A buffer that text is written into.  src: reasoned name
struct TextWriter {
    wchar_t* base;
    wchar_t* cursor;
    char unknown010[0x8];
    size_t written;
    uint16_t pending;

    TextWriter& FUN_142644580(const WideText& text);
};

void FUN_142645050(TextWriter* writer, const wchar_t* text, size_t length);

// Restarts the writer and writes the text into it.
TextWriter& TextWriter::FUN_142644580(const WideText& text)
{
    written = 0;
    pending = 0;
    cursor = base;
    size_t length = text.length;
    FUN_142645050(this, text.Data(), length);
    return *this;
}
}   // namespace f4m_142644580

// @f4 0x1426445d0
namespace f4m_1426445d0 {
__int64 FUN_14259b740(const void* apString);
void FUN_142645630(void* apThis, const void* apString, __int64 aiLength);

void* FUN_1426445d0(void* apThis, const void* apString)
{
	FUN_142645630(apThis, apString, FUN_14259b740(apString) + 1);
	return apThis;
}
}   // namespace f4m_1426445d0

// @f4 0x142644610
namespace f4m_142644610 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
    __declspec(dllimport) void _Swap_all(_Container_base0 &);
};
} // namespace std

extern void (*DAT_1465a34c0)(void *);
struct WideBuffer {
    wchar_t *begin, *end, *limit;
    size_t capacity() const { return limit - begin; }
    void clear() { end = begin; }
    void take(WideBuffer &other) {
        if (this != &other) {
            if (begin) {
                DAT_1465a34c0(begin);
                begin = 0;
                end = 0;
                limit = 0;
            }
            begin = other.begin;
            end = other.end;
            limit = other.limit;
            other.begin = 0;
            other.end = 0;
            other.limit = 0;
        }
    }
};

struct ByteBuffer : std::_Container_base0 {
    char *begin, *end, *limit;
    size_t capacity() const { return limit - begin; }
    void clear() {
        _Orphan_all();
        end = begin;
    }
    void take(ByteBuffer &other) {
        if (this != &other) {
            if (begin) {
                _Orphan_all();
                DAT_1465a34c0(begin);
                begin = 0;
                end = 0;
                limit = 0;
            }
            _Swap_all(other);
            begin = other.begin;
            end = other.end;
            limit = other.limit;
            other.begin = 0;
            other.end = 0;
            other.limit = 0;
        }
    }
};
template <class T, class Buffer, unsigned N> struct InlineString {
    Buffer buffer;
    size_t length;
    T local[N];
    void clear() {
        length = 0;
        local[0] = 0;
        buffer.clear();
    }
    void assign(const T *data, size_t size);
    void take(InlineString &other) {
        clear();
        if (other.buffer.capacity() > 0) {
            buffer.take(other.buffer);
            length = other.length;
        } else {
            assign(other.local, other.length);
        }
        other.clear();
    }
};
typedef InlineString<wchar_t, WideBuffer, 128> WideString;
typedef InlineString<char, ByteBuffer, 2048> ByteString;
extern void FUN_142645050(WideString *, const wchar_t *, size_t);
extern void FUN_142644e60(ByteString *, const char *, size_t);
template <> inline void WideString::assign(const wchar_t *data, size_t size) {
    FUN_142645050(this, data, size);
}
template <> inline void ByteString::assign(const char *data, size_t size) {
    FUN_142644e60(this, data, size);
}
struct Record {
    WideString first, second;
    unsigned short category;
    unsigned char flags;
    unsigned id;
    ByteString text;
    Record &operator=(Record &&other) {
        first.take(other.first);
        second.take(other.second);
        category = other.category;
        flags = other.flags;
        id = other.id;
        text.take(other.text);
        return *this;
    }
};
struct RecordTable {
    Record records[20];
};
RecordTable *FUN_142644610(RecordTable *dest, RecordTable *source) {
    for (size_t i = 21; i > 1; --i) {
        dest->records[21 - i] = static_cast<Record &&>(source->records[21 - i]);
    }
    return dest;
}
}   // namespace f4m_142644610

// @f4 0x142644930
namespace f4m_142644930 {
class FixedString
{
public:
    void Append(const char* a_str, size_t a_len);

    const char* c_str() const { return end != data ? data : inlineBuffer; }

    FixedString& operator=(const FixedString& a_rhs)
    {
        length = 0;
        inlineBuffer[0] = 0;
        cursor = data;
        Append(a_rhs.c_str(), a_rhs.length);
        return *this;
    }

    char* data;                // 00
    char* cursor;              // 08
    char* end;                 // 10
    size_t length;             // 18
    char inlineBuffer[0x800];  // 20
};

struct FixedWString;
void FUN_142645050(FixedWString* a_this, const wchar_t* a_str, size_t a_len);

struct FixedWString
{
    size_t capacity() const { return end - data; }
    bool usesHeap() const { return capacity() > 0; }
    const wchar_t* c_str() const { return usesHeap() ? data : inlineBuffer; }

    FixedWString& operator=(const FixedWString& a_rhs)
    {
        length = 0;
        inlineBuffer[0] = 0;
        cursor = data;
        FUN_142645050(this, a_rhs.c_str(), a_rhs.length);
        return *this;
    }

    wchar_t* data;              // 00
    wchar_t* cursor;            // 08
    wchar_t* end;               // 10
    size_t length;              // 18
    wchar_t inlineBuffer[0x80]; // 20
};

struct Entry142644930
{
    Entry142644930& operator=(const Entry142644930& a_rhs)
    {
        first = a_rhs.first;
        second = a_rhs.second;
        unk240 = a_rhs.unk240;
        unk242 = a_rhs.unk242;
        unk244 = a_rhs.unk244;
        third = a_rhs.third;
        return *this;
    }

    FixedWString first;   // 000
    FixedWString second;  // 120
    uint16_t unk240;      // 240
    uint8_t unk242;       // 242
    uint32_t unk244;      // 244
    FixedString third;    // 248
};

struct EntryTable142644930
{
    EntryTable142644930& operator=(const EntryTable142644930& a_rhs);

    Entry142644930 entries[20];
};

// src: reasoned name (copy assignment: copies each of the 20 entries, returns *this)
EntryTable142644930& EntryTable142644930::operator=(const EntryTable142644930& a_rhs)
{
    for (unsigned short i = 0; i < 20; ++i)
        entries[i] = a_rhs.entries[i];
    return *this;
}
}   // namespace f4m_142644930

// @f4 0x142644aa0
namespace f4m_142644aa0 {
struct FixedString
{
    void* m0;
    void* m8;
    void* volatile m10;
    uint64_t m18;
    char m20;
};

struct Object
{
    uint8_t pad0[0x120];
    unsigned char m120;
    uint8_t pad121[0x11f];
    unsigned short m240;
    unsigned char m242;
    uint8_t pad243[0x1];
    int m244;
    FixedString m248;
};

void FUN_1425926e0(FixedString*, FixedString*);
void FUN_1426443f0(void*, void*);
void FUN_142644e60(FixedString*, char*, uint64_t);

Object* FUN_142644aa0(Object* apArg1, Object* apArg2)
{
    FUN_1426443f0(apArg1, apArg2);
    FUN_1426443f0(&apArg1->m120, &apArg2->m120);
    apArg1->m240 = apArg2->m240;
    apArg1->m242 = apArg2->m242;
    apArg1->m244 = apArg2->m244;
    FixedString* sub = &apArg1->m248;
    sub->m18 = 0;
    (&sub->m20)[0] = 0;
    sub->m8 = sub->m0;
    FixedString* sub2 = &apArg2->m248;
    if (sub2->m10 != sub2->m0)
    {
        FUN_1425926e0(sub, sub2);
        sub->m18 = sub2->m18;
    }
    else
    {
        FUN_142644e60(sub, &sub2->m20, sub2->m18);
    }
    sub2->m18 = 0;
    (&sub2->m20)[0] = 0;
    sub2->m8 = sub2->m0;
    return apArg1;
}
}   // namespace f4m_142644aa0

// @f4 0x142644b70
namespace f4m_142644b70 {
// bnet-style fixed wide string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310,
// instantiated for wchar_t): std::vector<wchar_t> storage + length + 128-wchar inline buffer.
// Neutral stand-in name: this instantiation's Append (FUN_142645050) is not in the symbol map.
class FixedWString_142644b70
{
public:
    FixedWString_142644b70& operator=(const FixedWString_142644b70& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        FUN_142645050(that.c_str(), that.length());
        return *this;
    }

private:
    void FUN_142645050(const wchar_t* ptr, size_t len);     // Append
    const wchar_t* c_str() const { return m_data.capacity() > 0 ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<wchar_t> m_data;    // 0x00
    size_t m_length;                // 0x18
    wchar_t m_buffer[128];          // 0x20
};

// Char fixed string: the symbol map binds its Append as ?Append@FixedString@@QEAAXPEBD_K@Z.
class FixedString
{
public:
    FixedString& operator=(const FixedString& that)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_data.clear();
        Append(that.c_str(), that.length());
        return *this;
    }

    void Append(const char* ptr, size_t len);

private:
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

struct Strings_142644b70
{
    Strings_142644b70* FUN_142644b70(const Strings_142644b70& other);

    FixedWString_142644b70 first;   // 0x000
    FixedWString_142644b70 second;  // 0x120
    uint16_t flags16;               // 0x240
    uint8_t flags8;                 // 0x242
    uint32_t flags32;               // 0x244
    FixedString path;               // 0x248
};

// Implicit-style member-wise copy assignment.
Strings_142644b70* Strings_142644b70::FUN_142644b70(const Strings_142644b70& other)
{
    first = other.first;
    second = other.second;
    flags16 = other.flags16;
    flags8 = other.flags8;
    flags32 = other.flags32;
    path = other.path;
    return this;
}
}   // namespace f4m_142644b70

// @f4 0x142644c70
namespace f4m_142644c70 {
// src: PDB 1.10.155 - bnet::_impl::_detail::FixedString<char,2048,1,1,bnet::_impl::StdAllocator<char> >
struct CharBuffer
{
    char* m_begin;        // 0x00
    char* m_end;          // 0x08
    char* m_capacityEnd;  // 0x10

    __int64 capacity() const { return m_capacityEnd - m_begin; }
};

struct FixedString
{
    CharBuffer m_dynamicBuffer;  // 0x00
    unsigned __int64 m_length;   // 0x18
    char m_buffer[2048];         // 0x20

    const char* c_str() const
    {
        return m_dynamicBuffer.capacity() == 0 ? m_buffer : m_dynamicBuffer.m_begin;
    }

    bool operator==(const FixedString& other) const;
};

extern "C"
{
    int FUN_14259b790(const char* a, const char* b, size_t count);
}

// src: PDB 1.10.155 - FixedString<char,2048,1,1,StdAllocator<char> >::operator==
bool FixedString::operator==(const FixedString& other) const
{
    if (m_length == other.m_length)
    {
        if (FUN_14259b790(c_str(), other.c_str(), (std::min)(m_length + 1, other.m_length + 1)) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_142644c70

// @f4 0x142644ce0
namespace f4m_142644ce0 {
// src: reasoned name unknown; kept as the placeholder.
// Equality of two wide strings with small-buffer storage: same length, then the same characters.

int FUN_14259b7b0(const wchar_t* left, const wchar_t* right, size_t count);

struct WideString142644ce0
{
    wchar_t* heapBegin;
    void* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t local[1];

    const wchar_t* Data() const
    {
        const wchar_t* data = heapBegin;
        if ((size_t)(heapEnd - heapBegin) <= 0)
            data = local;
        return data;
    }

    bool FUN_142644ce0(const WideString142644ce0& other) const;
};

bool WideString142644ce0::FUN_142644ce0(const WideString142644ce0& other) const
{
    if (length == other.length && FUN_14259b7b0(Data(), other.Data(), std::min(length + 1, other.length + 1)) == 0)
        return true;
    return false;
}
}   // namespace f4m_142644ce0

// @f4 0x142644d60
namespace f4m_142644d60 {
struct Part{void* field000;void* field008;void* field010;void* field018;void* field020;void* field028;void* field030;void* field038;void* field040;void* field048;void* field050;void* field058;void* field060;void* field068;void* field070;void* field078;void* field080;void* field088;void* field090;void* field098;void* field0a0;void* field0a8;void* field0b0;void* field0b8;void* field0c0;void* field0c8;void* field0d0;void* field0d8;void* field0e0;void* field0e8;void* field0f0;void* field0f8;void* field100;void* field108;void* field110;void* field118;bool FUN_142644ce0(const Part*);};struct Tail{bool FUN_142644c70(const Tail*);};struct Object{Part first,second;unsigned short field240;unsigned char field242,field243;unsigned field244;Tail tail;bool FUN_142644d60(const Object*);};bool Object::FUN_142644d60(const Object* other){if(first.FUN_142644ce0(&other->first)&&second.FUN_142644ce0(&other->second)&&field240==other->field240&&field242==other->field242&&field244==other->field244&&tail.FUN_142644c70(&other->tail))return true;return false;}
}   // namespace f4m_142644d60

// @f4 0x142644df0
namespace f4m_142644df0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b740(const char* str);
void FUN_142644e60(void* self, const char* src, size_t count);
}

void FUN_142644df0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b740(src);
    FUN_142644e60(self, src, len);
}
}   // namespace f4m_142644df0

// @f4 0x142644e60
namespace f4m_142644e60 {
// A string whose content stays in an inline buffer until it outgrows it; longer
// text moves into a heap block described by its begin, end and capacity pointers.
// src: STRING "Appending FixedString with nullptr"
class FixedString
{
public:
    void Append(const char* src, size_t len);

    // Characters that fit without touching the heap block.
    size_t MaxLength() const
    {
        size_t capacity = m_pHeapCapacity - m_pHeapBegin;
        return capacity != 0 ? capacity - 1 : kInlineCapacity;
    }

private:
    enum { kInlineCapacity = 0x7FF };

    char* m_pHeapBegin;    // 0x00
    char* m_pHeapEnd;      // 0x08
    char* m_pHeapCapacity; // 0x10
    size_t m_uiLength;     // 0x18
    char m_inline[0x800];  // 0x20
};

// Reports a formatting problem through the engine's warning channel.
void FUN_142577820(int level, const char* category, const char* message);
// Grows the heap block so that it can hold newSize characters and a terminator.
void FUN_14259b0e0(FixedString* string, size_t newSize);

extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];

static __forceinline void Warn(const char* message)
{
    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        FUN_142577820(4, DAT_1430383c0, message);
}

void FixedString::Append(const char* src, size_t len)
{
    if (src == NULL || len == 0) {
        if (len != 0)
            Warn("Appending FixedString with nullptr");
        return;
    }

    size_t newLength = m_uiLength + len;
    bool onHeap = m_pHeapCapacity - m_pHeapBegin != 0;

    if (onHeap || newLength > MaxLength()) {
        FUN_14259b0e0(this, newLength + 1);
        if (!onHeap) {
            Warn(DAT_14303b180);
            memcpy(m_pHeapBegin, m_inline, m_uiLength + 1);
            m_inline[0] = 0;
        }
        memcpy(m_pHeapBegin + m_uiLength, src, len);
        m_pHeapBegin[newLength] = 0;
        m_uiLength = newLength;
        return;
    }
    if (MaxLength() < newLength)
        Warn("Source is bigger than available space on buffer");
    size_t count = std::min(MaxLength() - m_uiLength, len);
    memcpy(m_inline + m_uiLength, src, count);
    m_uiLength += count;
    m_inline[m_uiLength] = 0;
}
}   // namespace f4m_142644e60
