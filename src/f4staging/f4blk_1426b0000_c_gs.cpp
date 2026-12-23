// src/f4staging/f4blk_1426b0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>

// @f4 0x1426bc0c0
namespace f4m_1426bc0c0 {
extern const char DAT_142dd7d98[];  // The shared items key.
extern void (*DAT_1465a34c0)(void*);
namespace bnet {
class ElementNode;
template<class T> class UniquePtr;
class BaseCallback;
namespace _impl {
template<class T> class StdAllocator {};
template<class T, int Capacity, int Grow, class Allocator> class FixedVector {
public:
    T* first;
    T* last;
    T* limit;
    size_t count;
    unsigned char local[sizeof(T) * Capacity];

    FixedVector() : first(0), last(0), limit(0), count(0) {}
    void Clear() {
        if (first != last)
            last = first;
        count = 0;
    }
    ~FixedVector() {
        Clear();
        if (first) {
            DAT_1465a34c0(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }
};
}
class ElementNode {
public:
    enum ErrorCode { Success };
    template<class V> ErrorCode GetElementNodeArray(const char*, V&) const;
};
}
typedef bnet::_impl::FixedVector<const bnet::ElementNode*, 5, 1,
    bnet::_impl::StdAllocator<const bnet::ElementNode*> > ItemNodes;
struct ErrorText {
    size_t capacity, length;
    char text[512];
    ErrorText() : length(0) { text[0] = 0; }
};
struct OwnedItems {
    void* data;
    void (*release)(void*);
    OwnedItems() : data(0), release(0) {}
    ~OwnedItems() { if (release) release(data); }
    OwnedItems& operator=(OwnedItems&& other) {
        void (*oldRelease)(void*) = release;
        release = other.release;
        other.release = oldRelease;
        void* oldData = data;
        data = other.data;
        other.data = oldData;
        if (oldRelease)
            oldRelease(oldData);
        other.data = 0;
        return *this;
    }
};
struct ResponseData {
    char responseHeader[0x10];
    bool completed;
    OwnedItems items;
    const void* status;
};
namespace bnet {
template<> class UniquePtr<BaseCallback> {
public:
    ResponseData* data;
    void* pad;
    UniquePtr(const UniquePtr& other);
    ~UniquePtr();
};
}
typedef bnet::UniquePtr<bnet::BaseCallback> RequestResult;
extern RequestResult* FUN_14264dad0(RequestResult*, const RequestResult*);
inline bnet::UniquePtr<bnet::BaseCallback>::UniquePtr(const bnet::UniquePtr<bnet::BaseCallback>& other) { FUN_14264dad0(this, &other); }
struct HttpResp_1426bc440 {
    unsigned transport;
    unsigned status;
};
extern unsigned FUN_142682670(const HttpResp_1426bc440*);
extern const void* FUN_142679c70(unsigned, unsigned);
extern bool FUN_142682e30(const HttpResp_1426bc440*);
extern const bnet::ElementNode* FUN_142682760(const HttpResp_1426bc440*);
extern OwnedItems FUN_1426db360(ItemNodes&, const void*&, ErrorText&);
class ReqHandler_1426bc440 {
public:
    virtual ~ReqHandler_1426bc440();
    virtual void Start();
    virtual void Cancel();
    virtual void Complete();
    virtual RequestResult Error(const void* status);
    virtual void Prepare();
    virtual void LogError(const char*);
    void OnHttpError(HttpResp_1426bc440*);
    RequestResult FUN_1426bc0c0(HttpResp_1426bc440* response);

    char requestState[0x22640];
    RequestResult result;
};

// src: request handler for an items response
RequestResult ReqHandler_1426bc440::FUN_1426bc0c0(HttpResp_1426bc440* response)
{
    OnHttpError(response);
    unsigned status = response->status;
    const void* error = FUN_142679c70(status, FUN_142682670(response));
    if (FUN_142682e30(response))
        return Error(error);
    OwnedItems items;
    ItemNodes nodes;
    if (FUN_142682760(response)->GetElementNodeArray(DAT_142dd7d98, nodes) == bnet::ElementNode::Success) {
        const void* parseError = 0;
        ErrorText message;
        items = FUN_1426db360(nodes, parseError, message);
        if (parseError) {
            LogError(message.text);
            return Error(parseError);
        }
    }
    result.data->status = error;
    ResponseData* data = result.data;
    data->completed = true;
    data->items = std::move(items);
    return result;
}
}   // namespace f4m_1426bc0c0

// @f4 0x1426bc440
namespace f4m_1426bc440 {
struct FixedStr_1426bc440;
extern "C" void FUN_1425fc510(FixedStr_1426bc440* dst, const char* src, size_t len);

struct FixedStr_1426bc440 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_1426bc440& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_1426bc440 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_1426bc440 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_1426bc440 msg;
    FixedStr_1426bc440 detail;
};

struct ResultObj_1426bc440 {
    uint8_t pad[0x30];
    ErrorBlock_1426bc440 err;
};

struct HttpResp_1426bc440 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_1426bc440 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_1426bc440* result;

    void OnHttpError(HttpResp_1426bc440* resp);
};

extern "C" RawBody_1426bc440* FUN_142682790(HttpResp_1426bc440* resp, RawBody_1426bc440* out);
extern "C" void FUN_142608120(RawBody_1426bc440* body, FixedStr_1426bc440* out);
extern "C" uint32_t FUN_142682670(HttpResp_1426bc440* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_1426bc440::OnHttpError(HttpResp_1426bc440* resp) {
    RawBody_1426bc440 rawBody;
    RawBody_1426bc440* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_1426bc440 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_1426bc440 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_1426bc440* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_1426bc440* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_1426bc440* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_1426bc440*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_1426bc440*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_1426bc440

// @f4 0x1426bc800
namespace f4m_1426bc800 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

extern void (*DAT_1465a34c0)(void*);
size_t FUN_14259b760(const wchar_t* text);

struct ConvertedSegment {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[128];
    explicit ConvertedSegment(const wchar_t* name) : first(nullptr), limit(nullptr), length(0) {
        local[0] = 0;
        last = first;
        FUN_1426b8440(name, FUN_14259b760(name) + 1);
    }
    ~ConvertedSegment() {
        if (first) DAT_1465a34c0(first);
    }
    const char* Data() const { return limit - first ? first : local; }
    void FUN_1426b8440(const wchar_t*, size_t);
};
namespace bnet
{
class AccountUtil
{
public:
    static Url GenerateVerifyFingerprintUrl(const char* basePath, const wchar_t* account);
};
}

// src: PDB 1.10.155 0x1426bc800
Url bnet::AccountUtil::GenerateVerifyFingerprintUrl(const char* basePath, const wchar_t* account)
{
    Url url(basePath);
    ConvertedSegment segment(account);
    FUN_142684860(&url, segment.Data());
    FUN_142684860(&url, "verify");
    return url;
}
}   // namespace f4m_1426bc800

// @f4 0x1426bce70
namespace f4m_1426bce70 {
typedef void (*FreeFunc)(void*);
extern FreeFunc DAT_1465a34c0;

struct Pool_1426bce70
{
	void Reset()
	{
		next = 0;
		full = 0;
		cur = begin;
	}
	void FUN_1425ab850(char* a_buffer, uint64_t a_flags);

	char* begin;     // 00
	char* cur;       // 08
	char* end;       // 10
	void* next;      // 18
	uint8_t full;    // 20
};

struct Buffer_1426bce70
{
	Buffer_1426bce70() : data(0), unk10(0), unk14(0)
	{
		unk18 = 0;
		text[0] = 0;
		unk08 = 0;
	}
	~Buffer_1426bce70() { if (data) DAT_1465a34c0(data); }

	void* data;    // 00
	void* unk08;   // 08
	uint32_t unk10;   // 10
	uint32_t unk14;
	void* unk18;   // 18
	char text[0x30];  // 20
};

class Object_1426bce70
{
public:
	void FUN_1426bce70();

	uint8_t unk00[0x18];
	Pool_1426bce70 pool;  // 18
};

void Object_1426bce70::FUN_1426bce70()
{
	Buffer_1426bce70 temp;
	pool.Reset();
	pool.FUN_1425ab850(temp.text, 0);
}
}   // namespace f4m_1426bce70
