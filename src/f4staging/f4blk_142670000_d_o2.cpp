// src/f4staging/f4blk_142670000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <stdlib.h>
#include <string.h>

// @f4 0x14267d190
namespace f4m_14267d190 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned char u10;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned char u10;
};



Object* FUN_14267d190(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	unsigned char v0 = apArg1->u10;
	apThis->u10 = (unsigned char)v0;
	apArg1->u0 = 0;
	apArg1->u8 = 0;
	return apThis;
}
}   // namespace f4m_14267d190

// @f4 0x14267d1c0
namespace f4m_14267d1c0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10_14267d1c0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    fields[16] = 0;
    return fields;
}
}   // namespace f4m_14267d1c0

// @f4 0x14267d1d0
namespace f4m_14267d1d0 {
extern "C" __declspec(dllimport) bool __stdcall WinHttpCloseHandle(void* handle);
extern "C" void* DAT_142c18230;

struct Cls_14267d1d0 {
    void* handle0;
    void* handle8;
};

extern "C" void FUN_14267d1d0(Cls_14267d1d0* self)
{
    void* h = self->handle8;
    if (h != nullptr) {
        WinHttpCloseHandle(h);
        self->handle8 = nullptr;
    }
    void* h0 = self->handle0;
    if (h0 != nullptr) {
        WinHttpCloseHandle(h0);
        self->handle0 = nullptr;
    }
}
}   // namespace f4m_14267d1d0

// @f4 0x14267d240
namespace f4m_14267d240 {
extern "C" __declspec(dllimport) int __stdcall WinHttpCloseHandle(void* handle);

struct Cls_14267d240 {
    void* handle0;
    void* handle8;
};

extern "C" int FUN_14267d240(Cls_14267d240* self)
{
    if (self->handle8 != nullptr) {
        WinHttpCloseHandle(self->handle8);
        self->handle8 = nullptr;
    }
    if (self->handle0 != nullptr) {
        WinHttpCloseHandle(self->handle0);
        self->handle0 = nullptr;
    }
    return 0;
}
}   // namespace f4m_14267d240

// @f4 0x14267d280
namespace f4m_14267d280 {
extern "C" __declspec(dllimport) void* __stdcall WinHttpOpen(const wchar_t* agent, unsigned long accessType, const wchar_t* proxy, const wchar_t* bypass, unsigned long flags);
extern "C" __declspec(dllimport) int __stdcall WinHttpSetOption(void* handle, unsigned long option, void* buffer, unsigned long length);
extern "C" __declspec(dllimport) void* __stdcall WinHttpConnect(void* session, const wchar_t* server, unsigned short port, unsigned long reserved);

extern const wchar_t DAT_143066fd8[];

struct Config_14267d280
{
    wchar_t* host;              // 0x00
    char pad08[8];
    wchar_t* hostEnd;           // 0x10
    char pad18[8];
    wchar_t hostInline[1];      // 0x20
    char pad22[0x240 - 0x22];
    uint16_t port;              // 0x240
    char pad242[1];

    const wchar_t* Name() const
    {
        ptrdiff_t count = hostEnd - host;
        __assume(count >= 0);
        return count != 0 ? host : hostInline;
    }
    size_t Length() const { return hostEnd - host; }
};

struct Session_14267d280
{
    void* session;              // 0x00
    void* connection;           // 0x08
    uint8_t flag;               // 0x10

    uint64_t FUN_14267d280(Config_14267d280* config);
    void FUN_14267d240();
};

uint64_t FUN_142643170();

uint64_t Session_14267d280::FUN_14267d280(Config_14267d280* config)
{
    if (connection)
        return 0x3000000000004ULL;
    flag = *((uint8_t*)config + 0x242);
    session = WinHttpOpen(DAT_143066fd8, 0, 0, 0, 0x10000000);
    if (!session)
        return FUN_142643170();
    unsigned long option = 0xa80;
    WinHttpSetOption(session, 0x54, &option, 4);
    uint16_t port = config->port;
    const wchar_t* server = config->Name();
    connection = WinHttpConnect(session, server, port, 0);
    if (!connection)
    {
        uint64_t error = FUN_142643170();
        FUN_14267d240();
        return error;
    }
    WinHttpSetOption(connection, 0x54, &option, 4);
    return 0;
}
}   // namespace f4m_14267d280

// @f4 0x14267d3a0
namespace f4m_14267d3a0 {
void FUN_142594df0(void* self, const char* text);

struct Vec_14267d3a0 {
    char* first;
    char* last;
    char* end;
    Vec_14267d3a0() : first(0), last(0), end(0) {}
    ~Vec_14267d3a0();
    void clear() { last = first; }
};

struct FixedString128_14267d3a0 {
    Vec_14267d3a0 m_vec;
    size_t m_len;
    char m_buf[0x80];

    void Clear() {
        m_len = 0;
        m_buf[0] = 0;
        m_vec.clear();
    }

    FixedString128_14267d3a0(const char* text) : m_vec() {
        Clear();
        FUN_142594df0(this, text);
    }
};

struct OptionalString_14267d3a0 {
    unsigned char storage[0xa0];
    bool initialized;
    OptionalString_14267d3a0* FUN_14267d3a0(const char* const& text, void*);
};

OptionalString_14267d3a0* OptionalString_14267d3a0::FUN_14267d3a0(const char* const& text, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) FixedString128_14267d3a0(text);
    return this;
}
}   // namespace f4m_14267d3a0

// @f4 0x14267d3f0
namespace f4m_14267d3f0 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    FixedString(const C* s) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        Append(s);
    }

    void Append(const C* ptr, size_t len);
    void Append(const C* ptr);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString() {}
    FixedString(const char* s) : _detail::FixedString<char, N, A, B, Alloc>(s) {}
    FixedString(const FixedString& that)
    {
        this->Append(that.c_str(), that.length());
    }
};

}
}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > String128_14267d3f0;
// bnet optional-style holder: raw storage for a FixedString<128> + engaged flag (neutral stand-in name;
// layout from the stores: string 0x00..0x9f, flag at 0xa0).
struct Optional_14267d3f0
{
    Optional_14267d3f0(const char* const& value, void* unused);

    char m_storage[sizeof(String128_14267d3f0)];    // 0x00
    bool m_valid;                                   // 0xa0
};

Optional_14267d3f0::Optional_14267d3f0(const char* const& value, void* unused)
{
    m_valid = true;
    void* where = m_storage;
    new (where) String128_14267d3f0(value);
}
}   // namespace f4m_14267d3f0

// @f4 0x14267d4b0
namespace f4m_14267d4b0 {
namespace std {
    __declspec(dllimport) unsigned int _Random_device();
}

extern "C" {
    extern const double DAT_142d20df0;
    extern const double DAT_142c5ac18;
}

struct RandomRange {
    double minValue;
    double maxValue;
};

double FUN_14267d4b0(RandomRange* self)
{
    const unsigned int r = std::_Random_device();
    const double divisor = DAT_142d20df0 - 0.0 + DAT_142c5ac18;
    return self->minValue + (self->maxValue - self->minValue) * (static_cast<double>(r) / divisor);
}
}   // namespace f4m_14267d4b0

// @f4 0x14267d920
namespace f4m_14267d920 {
namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    StdAllocator() {}
};

namespace _detail {

struct CharVec_14267d920 {
    char* first;
    char* last;
    char* end;

    CharVec_14267d920() : first(0), last(0), end(0) {}
    ~CharVec_14267d920();
    void clear() { last = first; }
};

template <class T, int N, bool A, bool B, class Alloc>
class FixedString {
public:
    FixedString(const T* str)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        Append(str);
    }

private:
    void Append(const T* str);

    CharVec_14267d920 vec;
    unsigned long long length;
    T buffer[N];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 128, true, true, bnet::_impl::StdAllocator<char> > FixedStringA128_14267d920;

FixedStringA128_14267d920* FUN_14267d920(void* mem, const char** str)
{
    return new (mem) FixedStringA128_14267d920(*str);
}
}   // namespace f4m_14267d920

// @f4 0x14267d990
namespace f4m_14267d990 {
extern void* (*DAT_142c17928)(void* destination, const void* source, uint64_t count);

uint64_t* FUN_14267d990(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    uint64_t count = sourceEnd - sourceBegin;
    DAT_142c17928(destination, sourceBegin, count * sizeof(uint64_t));
    return destination + count;
}
}   // namespace f4m_14267d990

// @f4 0x14267d9d0
namespace f4m_14267d9d0 {
extern void* (*DAT_142c17928)(void* dest, const void* src, size_t n);

uint64_t* FUN_14267d9d0(uint64_t* first, uint64_t* last, uint64_t* dest)
{
    size_t count = last - first;
    DAT_142c17928(dest, first, count * sizeof(uint64_t));
    return dest + count;
}
}   // namespace f4m_14267d9d0

// @f4 0x14267dab0
namespace f4m_14267dab0 {
// The result block the callee fills in; this caller does not read it.
struct Result7dab0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag7dab0
{
};

int FUN_14267dae0(void* a_first, void* a_second, void* a_third, Result7dab0* a_result, Tag7dab0 a_tag);

// Drops its first argument and calls FUN_14267dae0 with the other three, a local result block and a tag.
int FUN_14267dab0(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result7dab0 result;
	return FUN_14267dae0(a_first, a_second, a_third, &result, Tag7dab0());
}
}   // namespace f4m_14267dab0

// @f4 0x14267dae0
namespace f4m_14267dae0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_14267dae0(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_14267dae0

// @f4 0x14267db20
namespace f4m_14267db20 {
struct Tag
{
};
void FUN_14267dae0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14267db20(void* apA, void* apB, void* apC, void* apD)
{
	FUN_14267dae0(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14267db20

// @f4 0x14267db40
namespace f4m_14267db40 {
struct Tag
{
};
void FUN_14267dae0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14267db40(void* apA, void* apB, void* apC, void* apD)
{
	FUN_14267dae0(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14267db40

// @f4 0x14267dbb0
namespace f4m_14267dbb0 {
void FUN_14260c570(void* dst, void* src);
void FUN_14267ef10(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW2000 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[2000];

    FixedStringW2000(FixedStringW2000&& other);
};

FixedStringW2000::FixedStringW2000(FixedStringW2000&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        FUN_14260c570(this, &other);
        length = other.length;
    } else {
        FUN_14267ef10(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_14267dbb0

// @f4 0x14267dc40
namespace f4m_14267dc40 {

// The growing part of the buffer; it frees itself when the rest of the constructor fails.
struct GrowingBuffer
{
    GrowingBuffer() : first(0), last(0), end(0) {}
    ~GrowingBuffer();

    void* first;
    void* last;
    void* end;
};

struct Buf;
void FUN_14267eea0(Buf* state, void* arg);

struct Buf
{
    __forceinline Buf(void* arg) : unk18(0), unk20(0)
    {
        buffer.last = buffer.first;
        FUN_14267eea0(this, arg);
    }

    GrowingBuffer buffer;
    void* unk18;
    unsigned short unk20;
};

Buf* FUN_14267dc40(Buf* state, void* arg)
{
    state->Buf::Buf(arg);
    return state;
}

}   // namespace f4m_14267dc40

// @f4 0x14267dc90
namespace f4m_14267dc90 {
// src: PC_PDB_2019 0x14267dc90
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14267dc90 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14267dc90(void* apFirst, void* apLast);
};

void FUN_14267e4a0(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14267dc90::FixedVectorImpl_14267dc90(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_14267e4a0(this, apFirst, apLast);
}
}   // namespace f4m_14267dc90

// @f4 0x14267dd10
namespace f4m_14267dd10 {
void FUN_14267dbb0(void* apThis);

void* FUN_14267dd10(void* apThis)
{
	FUN_14267dbb0(apThis);
	return apThis;
}
}   // namespace f4m_14267dd10

// @f4 0x14267dd30
namespace f4m_14267dd30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 FUN_14259b740(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14267dd30
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14267dd30() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14267dd30();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14267dd30 : public WideStringBase_14267dd30
{
public:
    WideString_14267dd30(const wchar_t* text);
    void FUN_14260edc0(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14267dd30::WideString_14267dd30(const wchar_t* text)
{
    FUN_14260edc0(text, FUN_14259b740(text) + 1);
}
}   // namespace f4m_14267dd30

// @f4 0x14267dd90
namespace f4m_14267dd90 {

// The growing part of the buffer; it frees itself when the rest of the constructor fails.
struct RecordBuffer
{
    RecordBuffer() : first(0), last(0), end(0) {}
    ~RecordBuffer();

    void* first;
    void* last;
    void* end;
};

struct RecordSlots;
void FUN_14267eea0(RecordSlots* record);

struct RecordSlots
{
	__forceinline RecordSlots() : pEnd(0), uiFlags(0)
	{
		buffer.last = buffer.first;
		FUN_14267eea0(this);
	}

	RecordBuffer buffer;
	void* pEnd;
	unsigned short uiFlags;
};

// src: PC_PDB_2019 0x14267dd90
// Clears the record, hands the head pointer to the tail and runs the block's setup routine. If
// that setup throws, the record is released here and the exception carries on to the caller.
RecordSlots* FUN_14267dd90(RecordSlots* record)
{
	record->RecordSlots::RecordSlots();
	return record;
}

}   // namespace f4m_14267dd90

// @f4 0x14267dde0
namespace f4m_14267dde0 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 FUN_14259b740(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14267dde0
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14267dde0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14267dde0();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14267dde0 : public WideStringBase_14267dde0
{
public:
    WideString_14267dde0(const wchar_t* text);
    void FUN_142645630(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14267dde0::WideString_14267dde0(const wchar_t* text)
{
    FUN_142645630(text, FUN_14259b740(text) + 1);
}
}   // namespace f4m_14267dde0

// @f4 0x14267de40
namespace f4m_14267de40 {
void FUN_14267dbb0(void* apThis);

void* FUN_14267de40(void* apThis)
{
	FUN_14267dbb0(apThis);
	return apThis;
}
}   // namespace f4m_14267de40

// @f4 0x14267de60
namespace f4m_14267de60 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 FUN_14259b740(const wchar_t* text); // string length

// Owns the text; its constructor leaves an empty string behind.
class WideStringBase_14267de60
{
public:
    struct Range
    {
        wchar_t* m_begin;
        wchar_t* m_end;
        wchar_t* m_capacity;
        Range() : m_begin(0), m_end(0), m_capacity(0) {}
        void clear() { m_end = m_begin; }
    };
    WideStringBase_14267de60() : m_length(0)
    {
        m_buffer[0] = 0;
        m_range.clear();
    }
    ~WideStringBase_14267de60();
    Range m_range;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

class WideString_14267de60 : public WideStringBase_14267de60
{
public:
    WideString_14267de60(const wchar_t* text);
    void FUN_14260edc0(const wchar_t* text, unsigned __int64 count); // append
};

WideString_14267de60::WideString_14267de60(const wchar_t* text)
{
    FUN_14260edc0(text, FUN_14259b740(text) + 1);
}
}   // namespace f4m_14267de60

// @f4 0x14267dec0
namespace f4m_14267dec0 {
void FUN_14267eea0(void* self);

struct Buffer_14267dec0
{
    void* first;
    void* last;
    void* end;
    Buffer_14267dec0() : first(0), last(0), end(0) {}
    ~Buffer_14267dec0();
};

struct Obj_14267dec0
{
    Buffer_14267dec0 buffer;
    void* extra;
    short flags;
    Obj_14267dec0();
};

Obj_14267dec0::Obj_14267dec0() : extra(0), flags(0)
{
    buffer.last = buffer.first;
    FUN_14267eea0(this);
}
}   // namespace f4m_14267dec0

// @f4 0x14267df10
namespace f4m_14267df10 {
size_t FUN_14259b740(const char* str);
void FUN_142645630(void* self, const char* str, size_t len);

struct StringBufferBase {
    char* begin;
    char* end;
    uint64_t field10;
    uint64_t field18;
    uint16_t field20;

    StringBufferBase() {
        memset(this, 0, 0x22);
        end = begin;
    }

    ~StringBufferBase();
};

// src: reasoned (string buffer constructor from C string)
struct StringBuffer : StringBufferBase {
    explicit StringBuffer(const char* str);
};

StringBuffer::StringBuffer(const char* str) {
    size_t len = FUN_14259b740(str);
    FUN_142645630(this, str, len + 1);
}
}   // namespace f4m_14267df10
