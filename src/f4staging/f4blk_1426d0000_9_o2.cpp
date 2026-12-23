// src/f4staging/f4blk_1426d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdarg>
#include <new>

// @f4 0x1426d9870
namespace f4m_1426d9870 {
void FUN_1426d9aa0(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426d9870(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426d9aa0(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426d9870

// @f4 0x1426d98a0
namespace f4m_1426d98a0 {
void FUN_1426d9b80(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426d98a0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426d9b80(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426d98a0

// @f4 0x1426d98d0
namespace f4m_1426d98d0 {
void FUN_1426d9c00(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_1426d98d0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_1426d9c00(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_1426d98d0

// @f4 0x1426d9920
namespace f4m_1426d9920 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_1426d9920 {
    char* first;
    char* last;
    char* end;
};
void FUN_142577820(int level, const char* file, const char* message);
void FUN_142598ad0(Bytes_1426d9920* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x7d0.
void FUN_1426d9920(Bytes_1426d9920* bytes, size_t count)
{
    if (count > 0x7d0) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142598ad0(bytes, count);
        }
    }
}
}   // namespace f4m_1426d9920

// @f4 0x1426d99c0
namespace f4m_1426d99c0 {
// A growable byte buffer with its begin, end and capacity pointers.
// src: reasoned name
struct GrowableBuffer {
    char* m_begin;  // +0x00
    char* m_end;    // +0x08
    char* m_capacity;  // +0x10
};

// FixedString warning state.  src: reasoned name
extern "C" void* DAT_1465a22c8;
extern "C" int32_t DAT_1438b09d4;
extern "C" int32_t DAT_1438b09d8;

// Warning format and message.  src: string in the executable
extern "C" char DAT_1430383c0[];
extern "C" char DAT_14303b180[];

// Reports a FixedString warning.  src: reasoned name
extern "C" void FUN_142577820(int32_t kind, const char* format, const char* message);

// Reallocates the buffer for the requested byte count.  src: reasoned name
extern "C" void FUN_142598ad0(GrowableBuffer* self, size_t count);

// The standard library's length-error reporter.  src: CRT
namespace std {
__declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

// Grows the buffer so it can hold count bytes; small requests stay inline.
// src: reasoned name
void ReserveBuffer(GrowableBuffer* self, size_t count)
{
    if (count <= 0x800)
        return;

    if (DAT_1465a22c8 != 0 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0)
        FUN_142577820(4, DAT_1430383c0, DAT_14303b180);

    if ((size_t)(self->m_capacity - self->m_begin) < count) {
        if (count > (size_t)-1)
            std::_Xlength_error("vector<T> too long");
        FUN_142598ad0(self, count);
    }
}
}   // namespace f4m_1426d99c0

// @f4 0x1426d9aa0
namespace f4m_1426d9aa0 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_1426d9aa0 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x7d0];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x7cf);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_1426d9920(DynFixedString_1426d9aa0* self, size_t needed);

int DynFixedString_1426d9aa0::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_1426d9920(this, neededSize + 1);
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
}   // namespace f4m_1426d9aa0

// @f4 0x1426d9b80
namespace f4m_1426d9b80 {
struct Range_1426d9b80 {
    uint64_t unk00;
    uint64_t value;
    uint64_t unk10;
};

int FUN_14259bb30(void* unused, int start, void* end, void* value);

int FUN_1426d9b80(Range_1426d9b80* range, void* end, void* value)
{
    int last = FUN_14259bb30(0, 0, end, value);
    if (last >= 0)
    {
        last = FUN_14259bb30(&range->unk10, 0x7d0, end, value);
        if (last >= 0 && (unsigned __int64)(__int64)last <= 0x7cf)
        {
            range->value = (__int64)last;
            return last;
        }
        range->value = 0x7cf;
        last = -1;
    }
    return last;
}
}   // namespace f4m_1426d9b80

// @f4 0x1426d9c00
namespace f4m_1426d9c00 {
int FUN_14259bb30(char* buffer, size_t size, const char* format, va_list arguments);

struct FormatBuffer
{
    char* begin;
    char* allocation;
    char* end;
    size_t length;
    char inlineBuffer[2048];

    size_t Capacity() const
    {
        const size_t bytes = end - begin;
        return bytes ? bytes - 1 : sizeof(inlineBuffer) - 1;
    }

    char* Data()
    {
        return (end - begin) != 0 ? begin : inlineBuffer;
    }

    void FUN_1426d99c0(size_t bytes);
    int FUN_1426d9c00(const char* format, va_list arguments);
};

int FormatBuffer::FUN_1426d9c00(const char* format, va_list arguments)
{
    int written = FUN_14259bb30(0, 0, format, arguments);
    if (written >= 0)
    {
        const size_t required = written;
        if (required > Capacity())
            FUN_1426d99c0(required + 1);

        written = FUN_14259bb30(Data(), Capacity() + 1, format, arguments);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity())
            length = written;
        else
        {
            length = Capacity();
            written = -1;
        }
    }
    return written;
}
}   // namespace f4m_1426d9c00

// @f4 0x1426d9cf0
namespace f4m_1426d9cf0 {
struct Handle_1426d9cf0 {
    void* pointer;
};
struct Object_1426d9cf0 {
    char pad00[0x7f0];
    Handle_1426d9cf0 a;  // 7F0
    Handle_1426d9cf0 b;  // 7F8
};
void FUN_142667990(Object_1426d9cf0* object, void* source);

// Constructs through FUN_142667990, then stores a and b at +0x7f0.
Object_1426d9cf0* FUN_1426d9cf0(Object_1426d9cf0* object, void* source, Handle_1426d9cf0 a, Handle_1426d9cf0 b)
{
    FUN_142667990(object, source);
    object->a = a;
    object->b = b;
    return object;
}
}   // namespace f4m_1426d9cf0

// @f4 0x1426d9e70
namespace f4m_1426d9e70 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426d9e70;
void FUN_14260e0f0(SmallVec_1426d9e70* self, size_t cap);
void FUN_142610640(SmallVec_1426d9e70* self, const char* const* val);

struct SmallVec_1426d9e70 {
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

struct CbSlot_1426d9e70 {
    uint8_t unk00[0x18];
    ~CbSlot_1426d9e70();
};

struct CbBase_1426d9e70 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426d9e70 Clone() const;
};

struct Member215d8_1426d9e70;
void FUN_142674c80(Member215d8_1426d9e70* self);
struct Member215d8_1426d9e70 {
    uint8_t unk00[0x1070];
    Member215d8_1426d9e70() { FUN_142674c80(this); }
    ~Member215d8_1426d9e70();
};

struct HttpRequestBase_1426d9e70;
void FUN_14267e320(HttpRequestBase_1426d9e70* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426d9e70 {
    virtual ~HttpRequestBase_1426d9e70();
    uint8_t unk08[0x1158];
    SmallVec_1426d9e70 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426d9e70(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426da1c0 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class SessionAuthResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426d9e70 {
public:
    Member215d8_1426d9e70 m_215d8;
    CbSlot_1426d9e70 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426d9e70& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426d9e70& cb, bool a7)
    : HttpRequestBase_1426d9e70(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426da1c0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426d9e70

// @f4 0x1426d9f70
namespace f4m_1426d9f70 {

struct CbBase_1426d9e70;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class SessionAuthResult;
typedef SessionAuthResult SessionAuthResultResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<SessionAuthResultResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426d9e70&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char* contentType);
};
typedef HttpRequest<Callback<SessionAuthResultResultType,HttpResponseInfo> > SessionTokenRequestBase;
class SessionTokenRequest : public SessionTokenRequestBase {
public:
    SessionTokenRequest(const void* service, const void* url, const CbBase_1426d9e70& callback);
private:
    unsigned char storage[0x22668 - sizeof(SessionTokenRequestBase)];
    bool flag;
};

// src: RTTI for bnet::SessionTokenRequest and the bound HTTP base constructor.
SessionTokenRequest::SessionTokenRequest(const void* service, const void* url, const CbBase_1426d9e70& callback)
    : SessionTokenRequestBase(2, service, url, 1, callback, false), flag(false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
}
}
}   // namespace f4m_1426d9f70
