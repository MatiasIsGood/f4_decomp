// src/f4staging/f4blk_142620000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x14262b030
namespace f4m_14262b030 {
struct FixedStr_14262b030;
extern "C" void FUN_1425fc510(FixedStr_14262b030* dst, const char* src, size_t len);

struct FixedStr_14262b030 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_14262b030& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_14262b030 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_14262b030 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_14262b030 msg;
    FixedStr_14262b030 detail;
};

struct ResultObj_14262b030 {
    uint8_t pad[0x30];
    ErrorBlock_14262b030 err;
};

struct HttpResp_14262b030 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_14262b030 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_14262b030* result;

    void OnHttpError(HttpResp_14262b030* resp);
};

extern "C" RawBody_14262b030* FUN_142682790(HttpResp_14262b030* resp, RawBody_14262b030* out);
extern "C" void FUN_142608120(RawBody_14262b030* body, FixedStr_14262b030* out);
extern "C" uint32_t FUN_142682670(HttpResp_14262b030* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_14262b030::OnHttpError(HttpResp_14262b030* resp) {
    RawBody_14262b030 rawBody;
    RawBody_14262b030* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_14262b030 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_14262b030 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_14262b030* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_14262b030* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_14262b030* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_14262b030*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_14262b030*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_14262b030

// @f4 0x14262b530
namespace f4m_14262b530 {
extern void (*DAT_1465a34c0)(void*);

struct Result_14262b530
{
    void* data;
    uint8_t unk08[0x08];
    void* bufferPtr;
    uint8_t unk18[0x08];
    uint8_t buffer[0x710];
    void* Get() const { void* v = data; if (bufferPtr == v) v = (void*)buffer; return v; }
    ~Result_14262b530() { if (data) DAT_1465a34c0(data); }
};

void FUN_142675480(void* object, void* data);
void FUN_142675300(void* object, void* data);
Result_14262b530 FUN_142675140(uint8_t flag);
void FUN_142607250(void* object, void* value);

void FUN_14262b530(void* object, void* data, uint8_t flag)
{
    FUN_142675480(object, data);
    FUN_142675300(object, data);

    FUN_142607250(object, FUN_142675140(flag).Get());
}
}   // namespace f4m_14262b530

// @f4 0x14262b890
namespace f4m_14262b890 {
extern "C" {
    extern void (*DAT_1465a34c0)(void*);
    void FUN_142675480(void* ctx);
}

struct FixedString1800 {
    char* data;
    char* end;
    char* alloc;
    size_t size;
    char buf[1800];

    ~FixedString1800() {
        if (data) {
            DAT_1465a34c0(data);
        }
    }
    const char* c_str() const {
        return (alloc == data) ? buf : data;
    }
};

FixedString1800 FUN_142674f30(const void* key);
void FUN_142607250(void* ctx, const char* path);

// src: reasoned name 0x14262b890
void BnetFetchByKey(void* ctx, const void* key)
{
    FUN_142675480(ctx);
    FUN_142607250(ctx, FUN_142674f30(key).c_str());
}
}   // namespace f4m_14262b890

// @f4 0x14262bf40
namespace f4m_14262bf40 {
struct CbBase_14262bcb0 {};
extern const void *DAT_1438b8220;
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern void (*DAT_1465a34c0)(void *);
extern const char DAT_1430383c0[], DAT_1430543d0[];
extern void FUN_142577820(int logLevel, char const *format, ...);
extern char const *FUN_142596fb0(int platform);
extern int FUN_1425de000();
extern void FUN_14262b780(int severity, const char *format, ...);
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
class UgcCreationInfo {
public:
    FixedString<128> m_title;
    FixedString<512, true, false> m_description;
    bool m_notesSet;
    FixedString<256> m_notes;
    FixedVector<FixedString<64>, 40> m_categories;
    bool m_langSet;
    FixedString<50> m_lang;
    bool m_productNameSet;
    FixedString<128> m_productName;
    FixedVector<Platform, 10> m_platforms;
    FixedVector<FixedString<10>, 16> m_requiredMods;
    FixedVector<FixedString<32>, 16> m_requiredDlcs;
    Optional<bool> m_wip, m_cc_isCreationClubContent, m_isBundle;
    FixedString<96> m_cc_authorEmail;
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
class UgcCreationResult;
class HttpResponseInfo;
template<class T> class UniquePtr;
template<class T, class Info> class Callback : public CbBase_14262bcb0 {};
typedef Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> CreationCallback;
template<class CallbackType> class HttpRequest {
public:
    // The base receives a reference to the callback after the method argument.
    HttpRequest(unsigned kind, const void *context, const void *endpoint, unsigned method,
                const CbBase_14262bcb0 &callback, bool retry);
    virtual ~HttpRequest();
    char requestState[0x215d0];
    JsonWriter json;
};
typedef HttpRequest<Callback<UniquePtr<UgcCreationResult>, HttpResponseInfo> > CreationRequest;

class UgcCreationRequest : public CreationRequest {
public:
    UgcCreationRequest(const User &user, const GlobalInfo &context, const UgcCreationInfo &info,
                       const CreationCallback &callback);
    virtual ~UgcCreationRequest();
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
UgcCreationRequest::UgcCreationRequest(const User &user, const GlobalInfo &context,
                                       const UgcCreationInfo &info, const CreationCallback &callback)
    : CreationRequest(6, &context, DAT_1438b8220, 1, callback, false) {
    FUN_14267e800(this);
    FUN_14267e8f0(this);
    FUN_14267eca0(this, &user, true);
    FUN_14267e8d0(this, "application/json");
    json.BeginObject();
    FUN_142606a30(&json, "title", info.m_title.data());
    FUN_142606a30(&json, "description", info.m_description.data());
    if (info.m_notesSet)
        FUN_142606a30(&json, "notes", info.m_notes.data());
    if (info.m_langSet)
        FUN_142606a30(&json, "lang", info.m_lang.data());
    if (info.m_productNameSet)
        FUN_142606a30(&json, "product_name", info.m_productName.data());
    if (info.m_categories.m_size) {
        FUN_142675770(&json, "categories");
        for (const auto &category : info.m_categories)
            FUN_14262b890(&json, category.data());
        FUN_142675a40(&json);
    }
    if (info.m_platforms.m_size) {
        FUN_142675770(&json, "platforms");
        for (Platform platform : info.m_platforms)
            json.Write(PlatformName(platform));
    } else {
        FUN_142675770(&json, "platforms");
        FUN_14262b890(&json, FUN_142596fb0(FUN_1425de000()));
        if (LogWarnings())
            FUN_14262b780(4, DAT_1430543d0);
    }
    FUN_142675a40(&json);
    if (info.m_requiredMods.m_size) {
        FUN_142675770(&json, "required_mods");
        for (const auto &mod : info.m_requiredMods)
            json.Write(mod.data());
        FUN_142675a40(&json);
    }
    if (info.m_requiredDlcs.m_size) {
        FUN_142675770(&json, "required_dlc");
        for (const auto &dlc : info.m_requiredDlcs)
            json.Write(dlc.data());
        FUN_142675a40(&json);
    }
    if (info.m_wip.m_hasData)
        json.Write("wip", info.m_wip.m_data);
    if (info.m_cc_isCreationClubContent.m_hasData) {
        const bool isCreation = info.m_cc_isCreationClubContent.m_data;
        json.Write("cc_mod", isCreation);
        if (isCreation && info.m_cc_authorEmail.m_length > 0)
            json.Write("author_email", info.m_cc_authorEmail.data());
    } else {
        json.Write("cc_mod", false);
    }
    if (info.m_isBundle.m_hasData)
        json.Write("bundle", info.m_isBundle.m_data);
    FUN_142676060(&json);
}
}
}   // namespace f4m_14262bf40
