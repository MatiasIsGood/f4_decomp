// src/f4staging/f4blk_142680000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <memory>
#include <new>

// @f4 0x142684000
namespace f4m_142684000 {
// src: PC_PDB_2019 0x142684000
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142684000 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142684000();
};

void FUN_142684600(void* apThis);

FixedVectorImpl2_142684000::FixedVectorImpl2_142684000()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142684600(this);
}
}   // namespace f4m_142684000

// @f4 0x142684060
namespace f4m_142684060 {
namespace bnet { namespace _impl { template <class T> class StdAllocator {}; } }

namespace std
{
template <class T, class A>
class vector
{
public:
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& right);
    T* first;
    T* last;
    T* end;
};
}

struct DynFixedString_142684670
{
    void Append(const char* text, size_t length);

    DynFixedString_142684670() : count(0) { buf[0] = 0; buffer.last = buffer.first; }
    DynFixedString_142684670(DynFixedString_142684670&& other);

    void Clear() throw()
    {
        count = 0;
        buf[0] = 0;
        buffer.last = buffer.first;
    }

    std::vector<char, bnet::_impl::StdAllocator<char> > buffer;
    uint64_t count;
    char buf[1];
};

// src: PC_PDB_2019 0x142684060 (stand-in name)
DynFixedString_142684670::DynFixedString_142684670(DynFixedString_142684670&& other)
    : count(0)
{
    buf[0] = 0;
    buffer.last = buffer.first;
    if (other.buffer.end - other.buffer.first != 0)
    {
        buffer = (std::vector<char, bnet::_impl::StdAllocator<char> >&&)other.buffer;
        count = other.count;
    }
    else
    {
        Append(other.buf, other.count);
    }
    other.Clear();
}
}   // namespace f4m_142684060

// @f4 0x1426840f0
namespace f4m_1426840f0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class DynFixedString_142684670 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[4000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue4000 : public DynFixedString_142684670 {
public:
    InlineStringValue4000(const InlineStringValue4000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue4000::InlineStringValue4000(const InlineStringValue4000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_1426840f0

// @f4 0x142684150
namespace f4m_142684150 {
// src: PC_PDB_2019 0x142684150
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_142684150 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_142684150();
};

void FUN_142684600(void* apThis);

FixedVectorImpl2_142684150::FixedVectorImpl2_142684150()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142684600(this);
}
}   // namespace f4m_142684150

// @f4 0x1426841b0
namespace f4m_1426841b0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0xfc0];
	unsigned char ufc0;
	unsigned char ufc1;
};

struct Object
{
	char pad00[0xfc0];
	unsigned char ufc0;
	unsigned char ufc1;
};

void FUN_142684060();

Object* FUN_1426841b0(Object* apThis, Arg1* apArg1)
{
	FUN_142684060();
	apThis->ufc0 = (unsigned char)apArg1->ufc0;
	apThis->ufc1 = (unsigned char)apArg1->ufc1;
	return apThis;
}
}   // namespace f4m_1426841b0

// @f4 0x1426841f0
namespace f4m_1426841f0 {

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

struct DynFixedString_142684670
{
    __forceinline DynFixedString_142684670(const DynFixedString_142684670& other) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        const uint64_t count = other.m_length;
        const char* text = other.m_data.first;
        if (other.m_data.end == other.m_data.first)
            text = other.m_buffer;
        Append(text, count);
    }
    void Append(const char* text, uint64_t length);

    TextBuffer m_data;      // +0x0
    uint64_t m_length;      // +0x18
    char m_buffer[0xfa0];       // +0x20
};

struct UrlRecord_1426841f0
{
    UrlRecord_1426841f0(const UrlRecord_1426841f0& other);

    DynFixedString_142684670 m_text;
    bool m_flagA;
    bool m_flagB;
};

UrlRecord_1426841f0::UrlRecord_1426841f0(const UrlRecord_1426841f0& other)
    : m_text(other.m_text), m_flagA(other.m_flagA), m_flagB(other.m_flagB)
{
}

}   // namespace f4m_1426841f0

// @f4 0x142684270
namespace f4m_142684270 {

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

struct Body_142684270;
void FUN_142684600(Body_142684270* a_object);

struct Body_142684270
{
    __forceinline Body_142684270() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.Clear();
        FUN_142684600(this);
    }

    TextBuffer m_data;
    uint64_t m_length;
    char m_buffer[0xFC0 - 0x20];
};

struct Object_142684270
{
    Object_142684270();

    Body_142684270 m_body;
    unsigned short m_lowFC0 : 8;
    unsigned short m_highFC0 : 8;
};

Object_142684270::Object_142684270()
{
    m_lowFC0 = 0;
    m_highFC0 = 0x3B;
}

}   // namespace f4m_142684270

// @f4 0x1426842c0
namespace f4m_1426842c0 {
struct DynFixedString
{
    std::vector<char> m_heap;
    size_t m_len;
    char m_buf[4000];

    DynFixedString(const char* text)
        : m_heap()
        , m_len(0)
    {
        m_buf[0] = '\0';
        m_heap.clear();
        FUN_142684600(this, text);
    }

    static void FUN_142684600(DynFixedString* str, const char* text);
};

struct FUN_1426842c0
{
    DynFixedString m_str;
    uint8_t m_unkFC0;
    uint8_t m_unkFC1;

    FUN_1426842c0(const char* text, uint8_t flag);
};

FUN_1426842c0::FUN_1426842c0(const char* text, uint8_t flag)
    : m_str(text)
    , m_unkFC0(0)
    , m_unkFC1(flag)
{
}
}   // namespace f4m_1426842c0

// @f4 0x142684380
namespace f4m_142684380 {
struct Move_142684380 {
    char* begin; char* cur; char* p10; void* count; char buf[1];
    void Clear() { count = 0; buf[0] = 0; cur = begin; }
};
void FUN_1425926e0(Move_142684380* self, Move_142684380* other);
void FUN_142684670(Move_142684380* self, void* buf, void* count);
Move_142684380* FUN_142684380(Move_142684380* self, Move_142684380* other)
{
    self->Clear();
    if (other->p10 - other->begin != 0) {
        FUN_1425926e0(self, other);
        self->count = other->count;
    } else {
        FUN_142684670(self, other->buf, other->count);
    }
    other->Clear();
    return self;
}
}   // namespace f4m_142684380

// @f4 0x1426843f0
namespace f4m_1426843f0 {
// A text buffer with 4000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426843f0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[4000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142684670(const char* a_text, unsigned long long a_length);
	TextBuffer_1426843f0* FUN_1426843f0(const TextBuffer_1426843f0& a_other);
};

TextBuffer_1426843f0* TextBuffer_1426843f0::FUN_1426843f0(const TextBuffer_1426843f0& a_other)
{
	Clear();
	FUN_142684670(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426843f0

// @f4 0x142684440
namespace f4m_142684440 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142684670(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142684440(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142684670(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142684440

// @f4 0x1426844b0
namespace f4m_1426844b0 {
// A text buffer with 4000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_1426844b0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[4000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142684670(const char* a_text, unsigned long long a_length);
	TextBuffer_1426844b0* FUN_1426844b0(const TextBuffer_1426844b0& a_other);
};

TextBuffer_1426844b0* TextBuffer_1426844b0::FUN_1426844b0(const TextBuffer_1426844b0& a_other)
{
	Clear();
	FUN_142684670(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_1426844b0

// @f4 0x142684500
namespace f4m_142684500 {
// src: PDB 1.10.155
// A fixed-capacity string: short text lives in the inline buffer below, longer text in a heap vector whose
// three pointers sit at the start of the object. The class name comes from the mangled name of its Append
// method, which the shared symbol map binds at 0x142684670.
struct DynFixedString_142684670
{
    char* mData;                        // 0x000: inline buffer address, or the heap vector's begin
    char* mEnd;                         // 0x008: end of the vector / write position
    char* mCapacity;                    // 0x010: capacity pointer; equals mData while inline
    unsigned long long mLength;         // 0x018: character count
    char mInline[0xfa0];                // 0x020: storage for a short string

    void Append(const char* data, unsigned long long count);
};

namespace bnet
{
struct Url : DynFixedString_142684670
{
    bool mHeapAllocated;                // 0xfc0
    bool mOwnsBuffer;                   // 0xfc1

    Url& operator=(Url&& other);
};
}

// The heap vector's move assignment; the vector is the three pointers at the start of the object.
void FUN_1425926e0(void* self, void* other);

bnet::Url& bnet::Url::operator=(Url&& other)
{
    mLength = 0;
    mInline[0] = 0;
    mEnd = mData;

    if (other.mCapacity - other.mData != 0)
    {
        FUN_1425926e0(this, &other);
        mLength = other.mLength;
    }
    else
    {
        Append(other.mInline, other.mLength);
    }

    other.mLength = 0;
    other.mInline[0] = 0;
    other.mEnd = other.mData;
    mHeapAllocated = other.mHeapAllocated;
    mOwnsBuffer = other.mOwnsBuffer;
    return *this;
}
}   // namespace f4m_142684500

// @f4 0x142684590
namespace f4m_142684590 {
struct FixedText
{
    char* heapBegin;
    char* heapEnd;
    char* heapCapacityEnd;
    size_t length;
    char inlineText[4000];
    bool truncated;
    bool formatError;

    const char* Data() const
    {
        const char* heapText = heapBegin;
        return heapCapacityEnd == heapText ? inlineText : heapText;
    }
};

void FUN_142684670(FixedText* text, const char* input, size_t length);

FixedText* FUN_142684590(FixedText* destination, const FixedText& source)
{
    destination->length = 0;
    destination->inlineText[0] = '\0';
    destination->heapEnd = destination->heapBegin;

    FUN_142684670(destination, source.Data(), source.length);
    destination->truncated = source.truncated;
    destination->formatError = source.formatError;
    return destination;
}
}   // namespace f4m_142684590

// @f4 0x142684600
namespace f4m_142684600 {
struct FixedString;
struct Logger;
extern Logger* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];

void FUN_142577820(int32_t severity, const char* channel, const char* message, ...);
size_t FUN_14259b740(const char* text);
void FUN_142684670(FixedString* destination, const char* text, size_t length);

void FUN_142684600(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        {
            return FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
    else
    {
        FUN_142684670(destination, text, FUN_14259b740(text));
    }
}
}   // namespace f4m_142684600

// @f4 0x142684670
namespace f4m_142684670 {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern char DAT_1430383c0[];
extern void FUN_142577820(int32_t level, const char* tag, const char* msg);

struct DynFixedString_142684670 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0xfa0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0xf9f);
    }

    // src: reasoned name (append character range to inline-or-heap fixed string)
    void Append(const char* src, size_t count);
};

extern void FUN_14259b0e0(DynFixedString_142684670* self, size_t needed);

void DynFixedString_142684670::Append(const char* src, size_t count) {
    if (src) {
        if (count == 0) {
            return;
        }
        bool isHeap = (m_heapEnd - m_heapStart) != 0;
        size_t newLen = m_length + count;
        if (isHeap || newLen > Capacity()) {
            FUN_14259b0e0(this, newLen + 1);
            if (!isHeap) {
                memcpy(m_heapStart, m_inlineBuf, m_length + 1);
                m_inlineBuf[0] = '\0';
            }
            memcpy(m_heapStart + m_length, src, count);
            m_heapStart[newLen] = '\0';
            m_length = newLen;
        } else {
            size_t copyLen = std::min(Capacity() - m_length, count);
            memcpy(m_inlineBuf + m_length, src, copyLen);
            m_length += copyLen;
            m_inlineBuf[m_length] = '\0';
        }
    } else if (count != 0) {
        if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
    }
}
}   // namespace f4m_142684670

// @f4 0x1426847d0
namespace f4m_1426847d0 {
uint64_t FUN_142684670(uint64_t, uint64_t, uint32_t);
uint64_t FUN_142684600(uint64_t, uint64_t);

extern unsigned char DAT_142c4c170[];
extern unsigned char DAT_142c9e97c[];

uint8_t FUN_1426847d0(uint64_t arg1, uint64_t arg2)
{
    uint8_t result;
    if (!(arg2 == 0)) {
        const uint8_t value211 = *reinterpret_cast<const uint8_t*>(arg2);
        if (!(value211 == 0)) {
            const uint8_t value261 = *reinterpret_cast<const uint8_t*>(arg1 + 0xfc0);
            if (!(value261 != 0)) {
                const uint64_t value351 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
                *reinterpret_cast<uint8_t*>(arg1 + 0xfc0) = 1;
                if (!(value351 <= 0)) {
                    const uint64_t callResult711 = FUN_142684670(arg1, reinterpret_cast<uintptr_t>(DAT_142c9e97c), 1);
                }
            } else {
                const uint64_t callResult711 = FUN_142684670(arg1, arg1 + 0xfc1, 1);
            }
            FUN_142684600(arg1, arg2);
            FUN_142684670(arg1, reinterpret_cast<uintptr_t>(DAT_142c4c170), 1);
            result = 1;
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}
}   // namespace f4m_1426847d0

// @f4 0x142684860
namespace f4m_142684860 {
// src: reasoned name. Appends one percent-encoded path segment to a URL being built in a fixed-capacity string:
// adds the '/' separator unless the URL already ends with one, then encodes the segment (callee FUN_142683ec0
// escapes every character that is not URL-unreserved). Does nothing once the string has overflowed or for an
// empty segment.

// src: shared symbol map (DynFixedString_142684670: a fixed 4000-byte buffer that moves to a heap vector when it
// grows past it)
class DynFixedString_142684670
{
public:
    void Append(const char* str, size_t len);

    char Back() const { return GetString()[uiLength - 1]; }
    const char* GetString() const { return (pHeapCapacityEnd - pHeapBegin) != 0 ? pHeapBegin : cBuffer; }

    const char* pHeapBegin;         // +000  heap vector: first
    const char* pHeapLast;          // +008  heap vector: last
    const char* pHeapCapacityEnd;   // +010  heap vector: end of storage
    size_t uiLength;                // +018
    char cBuffer[4000];             // +020
    bool bOverflow;                 // +FC0
};

void FUN_142683ec0(const char* str, DynFixedString_142684670* url);   // append str URL-encoded

void AppendUrlPathSegment(DynFixedString_142684670* url, const char* segment)
{
    if (!url->bOverflow && segment && *segment) {
        size_t length = url->uiLength;
        if (!length || url->Back() != '/') {
            url->Append("/", 1);
        }
        FUN_142683ec0(segment, url);
    }
}
}   // namespace f4m_142684860

// @f4 0x1426848d0
namespace f4m_1426848d0 {
void FUN_142683ec0(void*, void*);
uint8_t FUN_1426847d0();

void FUN_1426848d0(void* object, void*, void* object2)
{
    if (object2 != 0) {
        if (FUN_1426847d0() != 0) {
            FUN_142683ec0(object2, object);
        }
    }
}
}   // namespace f4m_1426848d0

// @f4 0x142684910
namespace f4m_142684910 {
// permuter: matched under flags: /O2 /GS- /MD /EHsc /GR

extern void FUN_142684670(uint64_t, int64_t, uint64_t);
extern int8_t FUN_1426847d0(void);

void FUN_142684910(uint64_t url, uint64_t key, uint64_t* query) {
    if (FUN_1426847d0()) {
        uint64_t length = query[3];
        uint64_t value;
        value = query[0];
        if (query[0x2] != query[0]) {
            value = query[0];
        } else {
            value = (uint64_t)((char*)query + 0x20);
        }
        FUN_142684670(url, value, length);
    }
}
}   // namespace f4m_142684910

// @f4 0x1426849b0
namespace f4m_1426849b0 {
void FUN_142684600(void* apThis);

void* FUN_1426849b0(void* apThis)
{
	FUN_142684600(apThis);
	return apThis;
}
}   // namespace f4m_1426849b0

// @f4 0x1426849d0
namespace f4m_1426849d0 {
void FUN_142684670(void* apThis);

void* FUN_1426849d0(void* apThis)
{
	FUN_142684670(apThis);
	return apThis;
}
}   // namespace f4m_1426849d0

// @f4 0x142684a50
namespace f4m_142684a50 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_1466a3ca8;
uint8_t FUN_1426b57b0(char *, char *, uint32_t);
uint64_t FUN_1426cdcf0(int);
uint32_t FUN_1426cdd20(uint8_t *, int, int64_t, uint32_t);
uint32_t FUN_1426cdf00(uint8_t *, int64_t, uint32_t);
uint32_t FUN_1426cdf90(uint8_t *, int64_t, int64_t);

uint32_t FUN_142684a50(int a1,int64_t a2,uint32_t a3,int64_t a4, uint32_t a5,int64_t a6,int64_t a7)
{
    uint32_t v1;
    uint64_t v2;
    uint8_t *_Memory;

    if (a2 == 0) {
        FUN_1426b57b0("key != NULL","src\\mac\\hmac\\hmac_memory.c",0x27);
    }
    if (a4 == 0) {
        FUN_1426b57b0("in != NULL","src\\mac\\hmac\\hmac_memory.c",0x28);
    }
    if (a6 == 0) {
        FUN_1426b57b0("out != NULL","src\\mac\\hmac\\hmac_memory.c",0x29);
    }
    if (a7 == 0) {
        FUN_1426b57b0("outlen != NULL","src\\mac\\hmac\\hmac_memory.c",0x2a);
    }
    v2 = FUN_1426cdcf0(a1);
    if ((int)v2 == 0) {
        if (*(vfunc_t **)(&DAT_1466a3ca8 + (int64_t)a1 * 0x80) != (vfunc_t *)0x0) {
            v2 = (**(vfunc_t **)(&DAT_1466a3ca8 + (int64_t)a1 * 0x80)) (a2,a3,a4,a5,a6,a7);
        }
        else {
            _Memory = (uint8_t *)(malloc(0x230));
            if (_Memory == (uint8_t *)0x0) {
                v2 = 0xd;
            }
            else {
                v1 = FUN_1426cdd20(_Memory,a1,a2,a3);
                v2 = (uint64_t)v1;
                if (v1 == 0) {
                    v1 = FUN_1426cdf00(_Memory,a4,a5);
                    v2 = (uint64_t)v1;
                    if (v1 == 0) {
                        v1 = FUN_1426cdf90(_Memory,a6,a7);
                        v2 = (uint64_t)v1;
                    }
                }
                free(_Memory);
            }
        }
    }
    return (uint32_t)(v2);
}
}   // namespace f4m_142684a50

// @f4 0x142684bd0
namespace f4m_142684bd0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142684c50(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142684bd0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142684c50);
}
}   // namespace f4m_142684bd0

// @f4 0x142684c10
namespace f4m_142684c10 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142684c10 {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};

// Frees the object's block (through the function at 0x1465a34c0), then the object.
void FUN_142684c10(Object_142684c10* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142684c10

// @f4 0x142684c50
namespace f4m_142684c50 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142684c50 {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};

// Frees the object's block (through the function at 0x1465a34c0), then the object.
void FUN_142684c50(Object_142684c50* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142684c50

// @f4 0x142684c90
namespace f4m_142684c90 {
// src: PC_PDB_2019 0x142684c90 (declaration types; members are read and written at byte offsets)

extern uint8_t* DAT_1465a34b8;

uint64_t FUN_142684c90()
{
    uint64_t r0;
    r0 = ((uint64_t (*)(uint32_t))DAT_1465a34b8)(0x80);
    if (r0) {
        *(uint64_t*)((uint8_t*)r0 + 0x8) = 0;
        ((uint64_t*)((uint8_t*)r0 + 0x10))[0] = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x18) = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x20) = 0;
        ((uint8_t*)((uint8_t*)r0 + 0x28))[0] = 0;
        *(uint64_t*)((uint8_t*)r0 + 0x10) = *(uint64_t*)((uint8_t*)r0 + 0x8);
        *(uint32_t*)((uint8_t*)r0 + 0x78) = 0;
    } else {
        r0 = 0;
    }
    return r0;
}
}   // namespace f4m_142684c90

// @f4 0x142684cf0
namespace f4m_142684cf0 {
// A callback: the object it is called with and the function to call.  src: reasoned name
struct Callback {
    void* object;              // 0x00
    void (*fn)(void*);         // 0x08
};

// Holds one callback together with the flag that marks it as handed over.
// src: reasoned name
struct Owner {
    unsigned char unknown00[0x10];  // 0x00
    bool active;                    // 0x10
    unsigned char unknown11[7];     // 0x11
    Callback callback;              // 0x18
};

// Swaps the owner's callback with the target's, then calls the callback the owner
// held and clears the target's object.  src: reasoned name
void HandOverCallback(Owner* self, Callback* target)
{
    self->active = true;
    Callback& cb = self->callback;
    void (*fn)(void*) = target->fn;
    void (*mine)(void*) = cb.fn;
    cb.fn = fn;
    target->fn = mine;
    void* theirs = target->object;
    void* ours = cb.object;
    cb.object = theirs;
    target->object = ours;
    if (target->fn)
        target->fn(target->object);
    target->object = 0;
}
}   // namespace f4m_142684cf0

// @f4 0x142684d40
namespace f4m_142684d40 {
namespace bnet {

class BaseTarget_142684d40 {};
class DerivedSource_142684d40 : public BaseTarget_142684d40 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142684d40> FUN_142684d40(
    bnet::UniquePtr<bnet::DerivedSource_142684d40>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142684d40*))
{
    bnet::UniquePtr<bnet::DerivedSource_142684d40> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142684d40>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142684d40>(static_cast<bnet::BaseTarget_142684d40*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142684d40

// @f4 0x142684d70
namespace f4m_142684d70 {
extern const char DAT_1425fbb30[];
void FUN_142684d40(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142684d70(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142684d40(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142684d70

// @f4 0x142684db0
namespace f4m_142684db0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142625850;
void FUN_14260e0f0(SmallVec_142625850* self, size_t cap);
void FUN_142610640(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void FUN_142674c80(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { FUN_142674c80(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void FUN_14267e320(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142685350 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_142684db0 {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; }; };
extern const void* DAT_143067e28;
struct VtStore_142684db0 { VtStore_142684db0(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase_142625850, public VtStore_142684db0 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Wallet::Balance>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , VtStore_142684db0(this, &DAT_143067e28)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142685350*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142684db0
