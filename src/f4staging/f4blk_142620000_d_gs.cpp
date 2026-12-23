// src/f4staging/f4blk_142620000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x14262d180
namespace f4m_14262d180 {
struct FixedStr_14262d180;
extern "C" void FUN_1425fc510(FixedStr_14262d180* dst, const char* src, size_t len);

struct FixedStr_14262d180 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14262d180& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14262d180 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14262d180 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14262d180 msg;
    FixedStr_14262d180 detail;
};

struct ResultObj_14262d180 {
    uint8_t pad[0x30];
    ErrorBlock_14262d180 err;
};

struct HttpResp_14262d180 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14262d180 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14262d180* result;

    void OnHttpError(HttpResp_14262d180* resp);
};

extern "C" RawBody_14262d180* FUN_142682790(HttpResp_14262d180* resp, RawBody_14262d180* out);
extern "C" void FUN_142608120(RawBody_14262d180* body, FixedStr_14262d180* out);
extern "C" uint32_t FUN_142682670(HttpResp_14262d180* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14262d180::OnHttpError(HttpResp_14262d180* resp) {
    RawBody_14262d180 rawBody;
    RawBody_14262d180* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14262d180 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14262d180 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14262d180* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14262d180* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14262d180* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14262d180*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14262d180*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14262d180

// @f4 0x14262d400
namespace f4m_14262d400 {
namespace bnet_std { struct void_t; }
struct CbBase_142625850 {};
extern const void *DAT_1438b82e0;
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern void (*DAT_1465a34c0)(void *);
extern const char DAT_1430383c0[];
extern void FUN_142577820(int logLevel, char const *format, ...);
extern size_t FUN_14259b740(const char *text);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator : public std::allocator<T> {
public:
    template<class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template<class U> StdAllocator(const StdAllocator<U> &) {}
    T *allocate(size_t count);
    void deallocate(T *p, size_t) { DAT_1465a34c0(p); }
};

template<unsigned N, bool Grow = true, bool Warn = true> class FixedString {
public:
    std::vector<char, StdAllocator<char> > m_dynamicBuffer;
    size_t m_length;
    char m_buffer[N];
    bool hasHeapStorage() const { return m_dynamicBuffer.capacity() > 0; }
    const char *data() const { return hasHeapStorage() ? m_dynamicBuffer.data() : m_buffer; }
};

template<class T, unsigned N> class FixedVector : private std::vector<T, StdAllocator<T> > {
    typedef std::vector<T, StdAllocator<T> > Base;
public:
    size_t m_size;
    unsigned char m_buffer[sizeof(T) * N];
    const T *buffer() const { return reinterpret_cast<const T *>(m_buffer); }
    const T *begin() const { return !Base::empty() ? Base::data() : buffer(); }
    const T *end() const { return !Base::empty() ? Base::data() + m_size : buffer() + m_size; }
};
}

template<class T, bool Copyable = true> struct Optional {
    T m_data;
    bool m_hasData;
};

using _impl::FixedString;
using _impl::FixedVector;
enum Platform { Android, XboxOne, PlayStation4, Windows, IOS, Linux, BNet, NintendoNetwork };
class UgcEditInfo {
public:
    FixedString<128> m_title;
    bool m_titleSet;
    FixedString<512, true, false> m_description;
    bool m_descriptionSet;
    FixedVector<FixedString<64>, 40> m_categories;
    bool m_categoriesSet;
    FixedString<50> m_language;
    bool m_languageSet;
    bool m_isPublic, m_isPublicSet;
    bool m_isPublished, m_isPublishedSet;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    bool m_requiredModsSet;
    FixedVector<FixedString<128>, 16> m_requiredDlc;
    bool m_requiredDlcSet;
    FixedVector<Platform, 10> m_publicPlatforms;
    bool m_publicPlatformsSet;
    FixedVector<Platform, 10> m_privatePlatforms;
    bool m_privatePlatformsSet;
    Optional<bool> m_wip;
};

namespace _impl {
namespace _detail {
class ToValue {
    FixedString<1800, true, false> m_str;
public:
    explicit ToValue(char *text);
    const char *data() const { return m_str.data(); }
};
}
class JsonBuilder {
    FixedString<4096> m_json;
    enum Mode { Object, Array };
    struct LevelData { Mode mode; bool needSeparator; };
    FixedVector<LevelData, 6> m_editionStack;
public:
    void AddSeparator();
};
}
}

using bnet::_impl::JsonBuilder;
using bnet::_impl::_detail::ToValue;

// Boolean conversion constructs a temporary in the caller and returns its address.
extern ToValue FUN_142675140(bool value);
extern void FUN_142606a30(JsonBuilder *json, const char *key, const char *value);
extern void FUN_142675770(JsonBuilder *json, const char *key);
extern void FUN_14262b890(JsonBuilder *json, const char *value);
extern void FUN_142675a40(JsonBuilder *json);
extern void FUN_1426072c0(JsonBuilder *json, const char *value, size_t size);
extern void FUN_142675300(JsonBuilder *json, const char *key);
extern void FUN_142676060(JsonBuilder *json);

inline bool LogWarnings() {
    return DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0;
}

class JsonWriter : public JsonBuilder {
public:
    void BeginObject();
    void Append(const char *text) {
        if (!text) {
            if (LogWarnings())
                FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
            return;
        }
        FUN_1426072c0(this, text, FUN_14259b740(text));
    }

    void Write(const char *value) {
        AddSeparator();
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, const char *value) {
        AddSeparator();
        FUN_142675300(this, key);
        Append(ToValue(const_cast<char *>(value)).data());
    }

    void Write(const char *key, bool value) {
        AddSeparator();
        FUN_142675300(this, key);
        Append(FUN_142675140(value).data());
    }
};

extern void FUN_14267e800(void *request);
extern void FUN_14267e8f0(void *request);
extern void FUN_14267eca0(void *request, const void *auth, bool enabled);
extern void FUN_14267e8d0(void *request, const char *contentType);

namespace bnet {
class User;
class GlobalInfo;
class HttpResponseInfo;
template<class T, class Info> class Callback : public CbBase_142625850 {};
typedef Callback<bnet_std::void_t, HttpResponseInfo> EditCallback;
template<class CallbackType> class HttpRequest {
public:
    // The base receives a reference to the callback after the method argument.
    HttpRequest(unsigned kind, const void *context, const void *endpoint, unsigned method,
                const CbBase_142625850 &callback, bool retry);
    virtual ~HttpRequest();
    char requestState[0x215d0];
    JsonWriter json;
};
typedef HttpRequest<Callback<bnet_std::void_t, HttpResponseInfo> > EditRequest;

class UgcEditRequest : public EditRequest {
public:
    UgcEditRequest(const User &user, const GlobalInfo &context, const char *contentId,
                   const UgcEditInfo &info, const EditCallback &callback);
    virtual ~UgcEditRequest();
};

inline const char *PlatformName(Platform platform) {
    switch (platform) {
    case Android: return "ANDROID";
    case XboxOne: return "XB1";
    case PlayStation4: return "PS4";
    case Windows: return "WINDOWS";
    case IOS: return "iOS";
    case Linux: return "LINUX";
    case BNet: return "BNET";
    case NintendoNetwork: return "NINTENDONETWORK";
    default: return "";
    }
}

// src: PDB 1.10.155
UgcEditRequest::UgcEditRequest(const User &user, const GlobalInfo &context, const char *contentId,
                               const UgcEditInfo &info, const EditCallback &callback)
    : EditRequest(6, &context, DAT_1438b82e0, 2, callback, false) {
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eca0(this, &user, true);
    FUN_14267e8d0(this, "application/json");
    json.BeginObject();
    FUN_142606a30(&json, "content_id", contentId);
    if (info.m_titleSet)
        FUN_142606a30(&json, "title", info.m_title.data());
    if (info.m_descriptionSet)
        FUN_142606a30(&json, "description", info.m_description.data());
    if (info.m_categoriesSet) {
        FUN_142675770(&json, "categories");
        for (const auto &category : info.m_categories)
            FUN_14262b890(&json, category.data());
        FUN_142675a40(&json);
    }
    if (info.m_requiredModsSet) {
        FUN_142675770(&json, "required_mods");
        for (const auto &mod : info.m_requiredMods)
            json.Write(mod.data());
        FUN_142675a40(&json);
    }
    if (info.m_requiredDlcSet) {
        FUN_142675770(&json, "required_dlc");
        for (const auto &dlc : info.m_requiredDlc)
            json.Write(dlc.data());
        FUN_142675a40(&json);
    }
    if (info.m_publicPlatformsSet) {
        FUN_142675770(&json, "public_platforms");
        for (Platform platform : info.m_publicPlatforms)
            json.Write(PlatformName(platform));
        FUN_142675a40(&json);
    }
    if (info.m_privatePlatformsSet) {
        FUN_142675770(&json, "private_platforms");
        for (Platform platform : info.m_privatePlatforms)
            json.Write(PlatformName(platform));
        FUN_142675a40(&json);
    }
    if (info.m_isPublicSet)
        json.Write("is_public", info.m_isPublic);
    if (info.m_isPublishedSet)
        json.Write("is_published", info.m_isPublished);
    if (info.m_languageSet)
        json.Write("lang", info.m_language.data());
    if (info.m_wip.m_hasData)
        json.Write("wip", info.m_wip.m_data);
    FUN_142676060(&json);
}
}
}   // namespace f4m_14262d400

// @f4 0x14262df80
namespace f4m_14262df80 {
// The library's free hook (the unit frees through this pointer).
extern void (*DAT_1465a34c0)(void* pMem);

// Reasoned layout: a string with an in-place buffer; the heap block is used when it has grown past the buffer.
struct FormatBuffer {
    ~FormatBuffer()
    {
        if (pData)
            DAT_1465a34c0(pData);
    }

    const char* c_str() const { return pCapacityEnd == pData ? kInline : pData; }

    char* pData;          // 00
    char* pEnd;           // 08
    char* pCapacityEnd;   // 10
    void* pad18;          // 18
    char kInline[0x710];  // 20
};

// Formats the given value into a new buffer.
FormatBuffer FUN_142674d40(int aiValue);
void FUN_142675480(void* apSelf, void* apArg, int aiValue);
void FUN_142675300(void* apSelf, void* apArg);
void FUN_142607250(void* apSelf, const char* apText);

// src: inferred 0x14262df80 (bnet region, no symbol)
void FUN_14262df80(void* apSelf, void* apArg, int aiValue)
{
    FUN_142675480(apSelf, apArg, aiValue);
    FUN_142675300(apSelf, apArg);
    FUN_142607250(apSelf, FUN_142674d40(aiValue).c_str());
}
}   // namespace f4m_14262df80
