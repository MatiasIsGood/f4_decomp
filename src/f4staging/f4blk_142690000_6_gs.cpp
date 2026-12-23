// src/f4staging/f4blk_142690000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x142696120
namespace f4m_142696120 {
// Bethesda.net service status: fills one platform entry of an ExtServerStatusResult from a "platform.response"
// member (platform name -> status text). The name and the raw text are copied, and the text is also parsed into
// a status value (unknown when it is neither "Up" nor "Down").

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
    // src: reasoned (Bethesda.net error codes are 64-bit)
    enum BNetError : __int64
    {
        kBNetError_None = 0
    };

namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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

        template <class U>
        struct rebind
        {
            typedef StdAllocator<U> other;
        };

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };

namespace _detail
{
    // src: shared symbol map (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        const CharT* c_str() const { return m_dynamicBuffer.capacity() != 0 ? &m_dynamicBuffer[0] : m_buffer; }

        void Assign(const CharT* str, unsigned __int64 count)
        {
            m_length = 0;
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
            Append(str, count);
        }

    private:
        void Append(const CharT* str, unsigned __int64 count);

    public:
        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };
}
}

    // src: reasoned (a {pointer, length} view into the parsed response)
    struct StringRef
    {
        _impl::_detail::FixedString<char, 128, 1, 1, _impl::StdAllocator<char> > FUN_142697170() const;   // copy out

        const char* m_data;      // 00
        unsigned __int64 m_size; // 08
    };

    // src: reasoned (one member of a parsed JSON object)
    struct JsonMember
    {
        int m_type;          // 00
        StringRef m_key;     // 08
        StringRef m_value;   // 18
    };

    // src: reasoned (value-or-nothing result of a parse)
    template <class T>
    struct Optional
    {
        ~Optional() { m_hasValue = false; }

        const T& Value() const { return *reinterpret_cast<const T*>(m_storage); }
        T ValueOr(T fallback) const { return m_hasValue ? Value() : fallback; }

        unsigned char m_storage[sizeof(T)];   // 00 the value, constructed in place when present
        bool m_hasValue;                      // 04
    };

namespace Status
{
    // src: shared symbol map (bnet::Status::ExtServerStatusResult::StatusEntry)
    class ExtServerStatusResult
    {
    public:
        enum ServerStatus
        {
            kUp,
            kDown,
            kUnknown
        };

        class StatusEntry
        {
        public:
            _impl::_detail::FixedString<char, 50, 1, 1, _impl::StdAllocator<char> > m_platform;   // 00
            ServerStatus m_status;                                                              // 58
            _impl::_detail::FixedString<char, 64, 1, 1, _impl::StdAllocator<char> > m_message;    // 60
        };
    };
}
}

bnet::Optional<bnet::Status::ExtServerStatusResult::ServerStatus> FUN_1426142c0(const char* text);   // "Up"/"Down" -> status

void FUN_142696120(const bnet::JsonMember& member, bnet::Status::ExtServerStatusResult::StatusEntry& entry,
                   bnet::BNetError& error, void* errorMessage)
{
    error = bnet::kBNetError_None;
    entry.m_platform.Assign(member.m_key.m_data, member.m_key.m_size);
    entry.m_status = FUN_1426142c0(member.m_value.FUN_142697170().c_str())
                         .ValueOr(bnet::Status::ExtServerStatusResult::kUnknown);
    const bnet::StringRef& value = member.m_value;
    auto& message = entry.m_message;
    message.Assign(value.m_data, value.m_size);
}
}   // namespace f4m_142696120

// @f4 0x142696210
namespace f4m_142696210 {
// The allocator hooks of bnet: function pointers in the global allocator objects.
extern void* (*DAT_1465a34b8)(size_t uiSize);
extern void (*DAT_1465a34c0)(void* pBlock);

// "platform.response" contains non-string value
extern const char DAT_14306a7a8[];

namespace bnet
{
    // src: PDB 1.10.155
    enum BNetError : __int64;

    namespace _impl
    {
        // src: PDB 1.10.155
        template <class T>
        struct StdAllocator
        {
        };

        // The dynamic tail of a FixedString: the std::vector the text spills into.
        // src: PDB 1.10.155
        struct StringBuffer
        {
            char* _Myfirst;
            char* _Mylast;
            char* _Myend;

            StringBuffer() : _Myfirst(0), _Mylast(0), _Myend(0)
            {
            }

            ~StringBuffer()
            {
                if (_Myfirst)
                    DAT_1465a34c0(_Myfirst);
            }
        };

        // bnet::_impl::_detail::FixedString<char,50,1,1,StdAllocator<char> >
        // src: PDB 1.10.155
        struct FixedString50
        {
            StringBuffer m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[50];

            FixedString50() : m_length(0)
            {
                m_buffer[0] = 0;
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            void Append(const char* pszText, unsigned __int64 uiLength);
        };

        // bnet::_impl::_detail::FixedString<char,64,1,1,StdAllocator<char> >
        // src: PDB 1.10.155
        struct FixedString64
        {
            StringBuffer m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[64];

            FixedString64() : m_length(0)
            {
                m_buffer[0] = 0;
                m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
            }

            void Append(const char* pszText, unsigned __int64 uiLength);
        };

        // bnet::_impl::_detail::FixedString<char,512,0,0,StdAllocator<char> >: the fixed-only string the
        // converter writes its message into.
        // src: PDB 1.10.155
        struct FixedString512
        {
            struct FakeVector
            {
            };

            FakeVector m_dynamicBuffer;
            unsigned __int64 m_length;
            char m_buffer[512];

            void Append(const char* pszText, unsigned __int64 uiLength);
        };
    }

    // src: PDB 1.10.155
    struct ElementNode
    {
        int m_type;                       // +0x00
        int m_unknown04;                  // +0x04
        const char* m_name;               // +0x08
        unsigned __int64 m_nameLength;    // +0x10
        const char* m_value;              // +0x18
        unsigned __int64 m_valueLength;   // +0x20
        unsigned __int64 m_unknown28;     // +0x28
        unsigned __int64 m_childCount;    // +0x30
        ElementNode* m_children;          // +0x38
        unsigned __int64 m_unknown40;     // +0x40
    };

    // Owning pointer with a function-pointer deleter.
    template <class T>
    struct UniquePtr
    {
        T* m_ptr;
        void (*m_deleter)(T*);

        UniquePtr() : m_ptr(0), m_deleter(0)
        {
        }

        UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
        {
            arOther.m_ptr = 0;
            arOther.m_deleter = 0;
        }

        ~UniquePtr()
        {
            if (m_deleter)
                m_deleter(m_ptr);
            m_ptr = 0;
        }
    };

    namespace Status
    {
        // src: PDB 1.10.155
        struct ExtServerStatusResult
        {
            // src: PDB 1.10.155
            struct StatusEntry
            {
                ~StatusEntry() throw() {}
                _impl::FixedString50 m_name;
                int m_value;
                _impl::FixedString64 m_valueRepresentation;
            };

            // src: PDB 1.10.155
            template <int Capacity>
            struct FixedVector
            {
                StatusEntry* _Myfirst;
                StatusEntry* _Mylast;
                StatusEntry* _Myend;
                unsigned __int64 m_size;
                unsigned __int8 m_buffer[Capacity * sizeof(StatusEntry)];

                FixedVector() : _Myfirst(0), _Mylast(0), _Myend(0), m_size(0)
                {
                }

                bool empty() const { return _Myfirst == _Mylast; }
                unsigned __int64 capacity() const { return !empty() ? (unsigned __int64)(_Myend - _Myfirst) : Capacity; }
                StatusEntry* data() { return !empty() ? _Myfirst : (StatusEntry*)m_buffer; }
                StatusEntry& back() { return !empty() ? _Myfirst[m_size - 1] : ((StatusEntry*)m_buffer)[m_size - 1]; }

                void reserve(unsigned __int64 uiCount)
                {
                    if (uiCount > capacity())
                        FUN_1426970e0(this, uiCount);
                }
            };

            FixedVector<4> m_statuses;
        };

        // src: PDB 1.10.155
        struct ExtServerStatusResultConverter
        {
            static UniquePtr<ExtServerStatusResult> ConvertStatuses(const ElementNode* pNode,
                BNetError& arError, _impl::FixedString512& arMessage);
        };
    }

    namespace _impl
    {
        // bnet's own allocator: allocate, then build in place.
        template <class T>
        struct Memory
        {
            static T* New()
            {
                T* pObject = (T*)DAT_1465a34b8(sizeof(T));
                return pObject ? new (pObject) T : 0;
            }
        };

        // The factory that wraps a raw object into a UniquePtr with its deleter.
        template <class T>
        struct UniquePtrFactory
        {
            static UniquePtr<T> Create(T* pObject);
        };
    }
}

// Out-of-line members of bnet's containers, at their own addresses.
void FUN_142696e70(bnet::Status::ExtServerStatusResult::FixedVector<4>* pVector,
                             const bnet::Status::ExtServerStatusResult::StatusEntry* pEntry);
extern "C" void FUN_1426970e0(bnet::Status::ExtServerStatusResult::FixedVector<4>* pVector,
                             unsigned __int64 uiCount);
extern "C" void FUN_142696120(const bnet::ElementNode* pNode,
                             bnet::Status::ExtServerStatusResult::StatusEntry* pEntry,
                             bnet::BNetError* pError, bnet::_impl::FixedString512* pMessage);
bnet::UniquePtr<bnet::Status::ExtServerStatusResult> FUN_142695000(bnet::Status::ExtServerStatusResult* pObject) throw();
extern "C" void FUN_1425fc510(bnet::_impl::FixedString512* pString, const char* pszText,
                             unsigned __int64 uiLength);
extern "C" unsigned __int64 FUN_14259b740(const char* pszText);

// src: PDB 1.10.155 bnet::Status::ExtServerStatusResultConverter::ConvertStatuses
bnet::UniquePtr<bnet::Status::ExtServerStatusResult>
bnet::Status::ExtServerStatusResultConverter::ConvertStatuses(const ElementNode* pNode,
    BNetError& arError, _impl::FixedString512& arMessage)
{
    ExtServerStatusResult* pResult = _impl::Memory<ExtServerStatusResult>::New();
    arError = (BNetError)0;

    pResult->m_statuses.reserve(pNode->m_childCount);

    const ElementNode* pChild = pNode->m_children;
    const ElementNode* pEnd = pChild + pNode->m_childCount;

    while (pChild != pEnd)
    {
        if (pChild->m_type != 3)
        {
            arMessage.m_length = 0;
            arMessage.m_buffer[0] = 0;
            FUN_1425fc510(&arMessage, DAT_14306a7a8, FUN_14259b740(DAT_14306a7a8));
            arError = (BNetError)0x2000000000006LL;
            return UniquePtr<ExtServerStatusResult>();
        }

        {
            ExtServerStatusResult::StatusEntry kEntry;
            FUN_142696e70(&pResult->m_statuses, &kEntry);
        }

        FUN_142696120(pChild, &pResult->m_statuses.back(), &arError, &arMessage);

        if (arError != (BNetError)0)
            return UniquePtr<ExtServerStatusResult>();

        ++pChild;
    }

    {
        UniquePtr<ExtServerStatusResult> result(FUN_142695000(pResult));
        return result;
    }
}
}   // namespace f4m_142696210

// @f4 0x1426966e0
namespace f4m_1426966e0 {
struct FixedStr_1426966e0;
extern "C" void FUN_1425fc510(FixedStr_1426966e0* dst, const char* src, size_t len);

struct FixedStr_1426966e0 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426966e0& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426966e0 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426966e0 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426966e0 msg;
    FixedStr_1426966e0 detail;
};

struct ResultObj_1426966e0 {
    uint8_t pad[0x30];
    ErrorBlock_1426966e0 err;
};

struct HttpResp_1426966e0 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426966e0 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426966e0* result;

    void OnHttpError(HttpResp_1426966e0* resp);
};

extern "C" RawBody_1426966e0* FUN_142682790(HttpResp_1426966e0* resp, RawBody_1426966e0* out);
extern "C" void FUN_142608120(RawBody_1426966e0* body, FixedStr_1426966e0* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426966e0* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426966e0::OnHttpError(HttpResp_1426966e0* resp) {
    RawBody_1426966e0 rawBody;
    RawBody_1426966e0* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426966e0 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426966e0 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426966e0* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426966e0* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426966e0* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426966e0*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426966e0*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426966e0
