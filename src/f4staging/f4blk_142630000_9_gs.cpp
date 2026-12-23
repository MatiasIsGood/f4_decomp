// src/f4staging/f4blk_142630000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>
#include <vector>

// @f4 0x142639110
namespace f4m_142639110 {
namespace bnet
{
    // bnet's free hook (set at startup).
    extern void (*DAT_1465a34c0)(void* apMemory);
}

// The pointers of a string's storage (a vector in the original).
struct TextStorage
{
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
        {
            bnet::DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
    void clear() { last = first; }

    char* first;
    char* last;
    char* limit;
};

// A number formatted as text: bnet::_impl::FixedString<128, 1, 1, StdAllocator<char>>.
class NumberText
{
public:
    NumberText() : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }
    const char* c_str() const
    {
        return m_dynamicBuffer.limit - m_dynamicBuffer.first != 0 ? m_dynamicBuffer.first : m_buffer;
    }
    uint64_t length() const { return m_length; }

private:
    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[128];
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425bdb50
{
public:
    FUN_1425bdb50() : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }
    ~FUN_1425bdb50();

    FUN_1425bdb50& operator=(const char* text)
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        FUN_1425bf9a0(text);
        return *this;
    }
    FUN_1425bdb50& operator+=(const NumberText& number)
    {
        FUN_1425bfa10(number.c_str(), number.length());
        return *this;
    }

private:
    // Append text, and append a number of characters.
    void FUN_1425bf9a0(const char* text);
    void FUN_1425bfa10(const char* text, uint64_t count);

    TextStorage m_dynamicBuffer;
    uint64_t m_length;
    char m_buffer[1024];
};
typedef FUN_1425bdb50 FixedString1024;

// The request path prefix "/ugc-notification/get?count=".
extern const char* DAT_1438b89e8;

// Formats into a string (printf style) and returns it.
NumberText& FUN_14262b1f0(NumberText& text, const char* format, ...);

namespace bnet
{
class UgcListNotificationRequest
{
private:
    static FixedString1024 GetQuery(int count);
};
}

// src: PDB 1.10.155 0x142639110
FixedString1024 bnet::UgcListNotificationRequest::GetQuery(int count)
{
    FixedString1024 query;
    NumberText number;
    FUN_14262b1f0(number, "%d", count);
    query = DAT_1438b89e8;
    query += number;
    return query;
}
}   // namespace f4m_142639110

// @f4 0x142639300
namespace f4m_142639300 {
struct FixedStr_142639300;
extern "C" void FUN_1425fc510(FixedStr_142639300* dst, const char* src, size_t len);

struct FixedStr_142639300 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142639300& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142639300 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142639300 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142639300 msg;
    FixedStr_142639300 detail;
};

struct ResultObj_142639300 {
    uint8_t pad[0x30];
    ErrorBlock_142639300 err;
};

struct HttpResp_142639300 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142639300 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142639300* result;

    void OnHttpError(HttpResp_142639300* resp);
};

extern "C" RawBody_142639300* FUN_142682790(HttpResp_142639300* resp, RawBody_142639300* out);
extern "C" void FUN_142608120(RawBody_142639300* body, FixedStr_142639300* out);
extern "C" uint32_t FUN_142682670(HttpResp_142639300* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142639300::OnHttpError(HttpResp_142639300* resp) {
    RawBody_142639300 rawBody;
    RawBody_142639300* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142639300 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142639300 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142639300* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142639300* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142639300* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142639300*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142639300*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142639300

// @f4 0x142639c90
namespace f4m_142639c90 {
extern void (*DAT_1465a34c0)(void*);

int FUN_14259b790(const char* left, const char* right, size_t count);

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator // src: allocator type in the vector move assignment symbol
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}

    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    void deallocate(T* memory, size_t)
    {
        DAT_1465a34c0(memory);
    }

    T* allocate(size_t count);
    size_t max_size() const { return size_t(-1) / sizeof(T); }

    template <class U>
    bool operator==(const StdAllocator<U>&) const { return true; }

    template <class U>
    bool operator!=(const StdAllocator<U>&) const { return false; }
};

namespace _detail {

template <class Char, size_t Capacity, bool Terminated, bool CanGrow, class Allocator>
class FixedString // src: type in the Append symbol
{
public:
    FixedString(FixedString&& source)
    {
        Clear();
        MoveFrom(source);
    }

    FixedString& operator=(FixedString&& source)
    {
        Clear();
        MoveFrom(source);
        return *this;
    }

    bool operator<(const FixedString& right) const
    {
        return FUN_14259b790(Data(), right.Data(), (std::min)(length + 1, right.length + 1)) < 0;
    }

private:
    void Append(const Char* text, size_t count); // src: Append symbol

    const Char* Data() const
    {
        return UsesHeap() ? storage.data() : inlineText;
    }

    bool UsesHeap() const
    {
        return storage.capacity() != 0;
    }

    void Clear()
    {
        length = 0;
        inlineText[0] = Char();
        storage.clear();
    }

    void MoveFrom(FixedString& source)
    {
        if (source.UsesHeap())
        {
            storage = std::move(source.storage);
            length = source.length;
        }
        else
        {
            Append(source.Data(), source.length);
        }
        source.Clear();
    }

    std::vector<Char, Allocator> storage;
    size_t length;
    Char inlineText[Capacity];
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

// src: specialization in the Append symbol
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;

String* FUN_14263a3b0(String* first, String* last, String* result, std::bidirectional_iterator_tag);

// src: reasoned insertion sort over a range of fixed strings
void FUN_142639c90(String* first, String* last)
{
    if (first == last)
        return;

    for (String* next = first; ++next != last;)
    {
        String* hole = next;
        String value = std::move(*next);
        if (value < *first)
        {
            FUN_14263a3b0(first, next, ++hole, std::bidirectional_iterator_tag());
            *first = std::move(value);
        }
        else
        {
            for (String* previous = hole; value < *--previous; hole = previous)
                *hole = std::move(*previous);
            *hole = std::move(value);
        }
    }
}
}   // namespace f4m_142639c90
