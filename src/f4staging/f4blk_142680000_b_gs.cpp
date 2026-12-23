// src/f4staging/f4blk_142680000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14268b640
namespace f4m_14268b640 {
struct CbBase_142625850;

extern void (*DAT_1465a34c0)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    template <class T>
    class UniquePtr;

    namespace CCS
    {
        namespace Catalog
        {
            class Item;
        }
    }

    // A value that may be absent.
    template <class T>
    class Optional
    {
    public:
        Optional() : m_hasData(false) {}

    private:
        T m_data;
        bool m_hasData;
    };

    // The heap block a path string moves to once its text outgrows the local buffer.
    struct HeapCharVector
    {
        ~HeapCharVector()
        {
            if (pFirst)
            {
                DAT_1465a34c0(pFirst);
                pFirst = 0;
                pLast = 0;
                pEnd = 0;
            }
        }

        size_t Capacity() const { return static_cast<size_t>(pEnd - pFirst); }

        char* pFirst;
        char* pLast;
        char* pEnd;
    };

    // A string that keeps short text in its own buffer and moves to the heap when it grows.
    class PathString
    {
    public:
        const char* CStr() const { return m_heap.Capacity() != 0 ? m_heap.pFirst : m_local; }

    private:
        HeapCharVector m_heap;
        size_t m_length;
        char m_local[0xfb0];
    };

    struct CatalogAddress;

    // Builds the address of one catalog item. The roles of the three arguments are inferred from how they are
    // passed: a reference handed through, a 64-bit value by reference and a two-byte optional left empty.
    PathString FUN_14268ab80(const CatalogAddress& arCatalog, const uint64_t& aruiItemId, const Optional<bool>& arIncludeDetails);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase_142625850& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void FUN_14267e800();
        void FUN_14267e8f0();
        void FUN_14267edd0();

        uint8_t m_requestState[0x22660];
    };

    namespace VCCS
    {
        namespace Catalog
        {
            class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
            {
            public:
                GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog, uint64_t auiItemId,
                               const CbBase_142625850& arCallback);
                virtual ~GetItemRequest();
            };
        }
    }
}

// src: RTTI (bnet::VCCS::Catalog::GetItemRequest vtable)
// Builds the request for one catalog item: the item's address is formatted into a temporary path string.
bnet::VCCS::Catalog::GetItemRequest::GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog,
                                                    uint64_t auiItemId, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(
          10, apUrl, FUN_14268ab80(arCatalog, auiItemId, Optional<bool>()).CStr(), 0, arCallback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267edd0();
}
}   // namespace f4m_14268b640

// @f4 0x14268b730
namespace f4m_14268b730 {
struct CbBase_142625850;

extern void (*DAT_1465a34c0)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    template <class T>
    class UniquePtr;

    namespace CCS
    {
        namespace Catalog
        {
            class Item;
        }
    }

    // A value that may be absent.
    template <class T>
    class Optional
    {
    public:
        explicit Optional(const T& value) : m_hasData(true) { m_data = value; }

    private:
        T m_data;
        bool m_hasData;
    };

    // The heap block a path string moves to once its text outgrows the local buffer.
    struct HeapCharVector
    {
        ~HeapCharVector()
        {
            if (pFirst)
            {
                DAT_1465a34c0(pFirst);
                pFirst = 0;
                pLast = 0;
                pEnd = 0;
            }
        }

        size_t Capacity() const { return static_cast<size_t>(pEnd - pFirst); }

        char* pFirst;
        char* pLast;
        char* pEnd;
    };

    // A string that keeps short text in its own buffer and moves to the heap when it grows.
    class PathString
    {
    public:
        const char* CStr() const { return m_heap.Capacity() != 0 ? m_heap.pFirst : m_local; }

    private:
        HeapCharVector m_heap;
        size_t m_length;
        char m_local[0xfb0];
    };

    struct CatalogAddress;

    // Builds the address of one catalog item. The roles of the three arguments are inferred from how they are
    // passed: a reference handed through, a 64-bit value by reference and an optional inclusion flag.
    PathString FUN_14268ab80(const CatalogAddress& arCatalog, const uint64_t& aruiItemId, const Optional<bool>& arIncludeDetails);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase_142625850& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void FUN_14267e800();
        void FUN_14267e8f0();
        void FUN_14267edd0();


    };

    namespace VCCS
    {
        namespace Catalog
        {
            class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
            {
            public:
                GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog, uint64_t auiItemId, bool includeDetails,
                               const CbBase_142625850& arCallback);
                virtual ~GetItemRequest();
            };
        }
    }
}

// src: RTTI (bnet::VCCS::Catalog::GetItemRequest vtable)
// Builds the request for one catalog item: the item's address is formatted into a temporary path string.
bnet::VCCS::Catalog::GetItemRequest::GetItemRequest(const void* apUrl, const CatalogAddress& arCatalog,
                                                    uint64_t auiItemId, bool includeDetails, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(
          10, apUrl, FUN_14268ab80(arCatalog, auiItemId, Optional<bool>(includeDetails)).CStr(), 0, arCallback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267edd0();
}
}   // namespace f4m_14268b730

// @f4 0x14268b830
namespace f4m_14268b830 {
struct CbBase_142625850;
extern void (*DAT_1465a34c0)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
};

CatalogUrl FUN_14268ac40(const char* externalId, const unsigned& catalogId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, const char* externalId, unsigned catalogId,
                   const CbBase_142625850& callback);
    virtual ~GetItemRequest();
};

void FUN_14267e800(GetItemRequest*);
void FUN_14267e8f0(GetItemRequest*);
void FUN_14267edd0(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, const char* externalId, unsigned catalogId,
                               const CbBase_142625850& callback)
    : ItemHttpRequest(10, context, FUN_14268ac40(externalId, catalogId, OptionalFulfillments()).text(),
                      0, callback, false) {
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267edd0(this);
}
} }
}
}   // namespace f4m_14268b830

// @f4 0x14268b920
namespace f4m_14268b920 {
struct CbBase_142625850;
extern void (*DAT_1465a34c0)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
    explicit OptionalFulfillments(bool include) {
        present = true;
        value = include;
    }
};

CatalogUrl FUN_14268ac40(const char* externalId, const unsigned& catalogId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, const char* externalId, unsigned catalogId, bool includeFulfillments,
                   const CbBase_142625850& callback);
    virtual ~GetItemRequest();
};

void FUN_14267e800(GetItemRequest*);
void FUN_14267e8f0(GetItemRequest*);
void FUN_14267edd0(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, const char* externalId, unsigned catalogId, bool includeFulfillments,
                               const CbBase_142625850& callback)
    : ItemHttpRequest(10, context, FUN_14268ac40(externalId, catalogId, OptionalFulfillments(includeFulfillments)).text(),
                      0, callback, false) {
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267edd0(this);
}
} }
}
}   // namespace f4m_14268b920

// @f4 0x14268ba20
namespace f4m_14268ba20 {
struct CbBase_142625850;
extern void (*DAT_1465a34c0)(void*);

// CatalogUrl and OptionalFulfillments are inferred names.
// The URL builder can append up to 3999 characters before using heap storage.
struct CatalogUrl {
    char* first;
    char* last;
    char* limit;
    size_t inlineLength;
    char inlineText[4000];
    bool uiUnknownFC0; // meaning unknown
    char separator;

    ~CatalogUrl() {
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    const char* text() const {
        return limit == first ? inlineText : first;
    }
};

struct OptionalFulfillments {
    bool value;
    bool present;
    OptionalFulfillments() : present(false) {}
};

CatalogUrl FUN_14268c820(unsigned itemId,
                         const OptionalFulfillments& includeFulfillments);

namespace bnet {
namespace CCS { namespace Catalog { class Item; } }
template<class T> class UniquePtr;
class HttpResponseInfo;
template<class T, class U> class Callback;
template<class T> class HttpRequest {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
    virtual ~HttpRequest();
};

namespace VCCS { namespace Catalog {
typedef HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> > ItemHttpRequest;
class GetItemRequest : public ItemHttpRequest {
public:
    GetItemRequest(const void* context, unsigned itemId,
                   const CbBase_142625850& callback);
    virtual ~GetItemRequest();
};

void FUN_14267e800(GetItemRequest*);
void FUN_14267e8f0(GetItemRequest*);
void FUN_14267edd0(GetItemRequest*);

// src: RTTI GetItemRequest@Catalog@VCCS@bnet
GetItemRequest::GetItemRequest(const void* context, unsigned itemId,
                               const CbBase_142625850& callback)
    : ItemHttpRequest(10, context, FUN_14268c820(itemId, OptionalFulfillments()).text(),
                      0, callback, false) {
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267edd0(this);
}
} }
}
}   // namespace f4m_14268ba20

// @f4 0x14268bb00
namespace f4m_14268bb00 {
struct CbBase_142625850;
struct RequestOptions;

extern void (*DAT_1465a34c0)(void*);

namespace bnet {

class HttpResponseInfo;

template <class RESULT, class INFO>
class Callback;

// A request path built on the stack with an inline buffer; frees its heap block when it has one.
class Request
{
public:
    ~Request()
    {
        if (pBegin)
        {
            DAT_1465a34c0(pBegin);
            pBegin = 0;
            pCapacity = 0;
            pEnd = 0;
        }
    }
    const char* c_str() const { return pEnd == pBegin ? InlineData : pBegin; }

    char* pBegin;            // 0x00
    char* pCapacity;         // 0x08
    char* pEnd;              // 0x10
    void* pAllocator;        // 0x18
    char InlineData[0xfb0];  // 0x20
};

// what FUN_14268c820 is given besides the item count (only what this function needs)
struct ItemRequestFlags
{
    ItemRequestFlags(bool abFlag, bool abEnabled) { bEnabled = abEnabled; bFlag = abFlag; }

    bool bFlag;       // 0x00
    bool bEnabled;    // 0x01
};

Request FUN_14268c820(unsigned int auiCount, const ItemRequestFlags& arFlags);

class BaseHttpRequest
{
public:
    virtual ~BaseHttpRequest();
};

template <class CALLBACK>
class HttpRequest : public BaseHttpRequest
{
public:
    HttpRequest(unsigned int auiMethod, const void* apContext, const void* apPath, unsigned int auiFlags, const CbBase_142625850& arCallback, bool abFlag);
    virtual ~HttpRequest();

    unsigned char Data[0x48];
};

template <class T>
class UniquePtr;

namespace CCS {
namespace Catalog {
class Item;
}
}

namespace VCCS {
namespace Catalog {

class GetItemRequest : public HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >
{
public:
    GetItemRequest(const void* apContext, unsigned int auiCount, bool abFlag, const CbBase_142625850& arCallback);

    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267edd0();
};

// src: RTTI 0x14268bb00 (vftable ??_7GetItemRequest@Catalog@VCCS@bnet@@6B@; base ctor from its decorated name)
GetItemRequest::GetItemRequest(const void* apContext, unsigned int auiCount, bool abFlag, const CbBase_142625850& arCallback)
    : HttpRequest<Callback<UniquePtr<CCS::Catalog::Item>, HttpResponseInfo> >(10, apContext, FUN_14268c820(auiCount, ItemRequestFlags(abFlag, true)).c_str(), 0, arCallback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267edd0();
}

}
}

}
}   // namespace f4m_14268bb00
