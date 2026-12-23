// src/f4staging/f4blk_142620000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1426282b0
namespace f4m_1426282b0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_1426282b0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_1426282b0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_1426282b0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_1426282b0() : ptr(0), len(0) {}
    ~NetStringBase_1426282b0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_1426282b0 : NetStringBase_1426282b0 {
    wchar_t buf[48];

    NetString48_1426282b0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_1426282b0() {}
};

NetString2000_1426282b0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_1426282b0& name, const NetString2000_1426282b0& val);

struct HttpRequest_1426282b0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_1426282b0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_1426282b0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_1426282b0

// @f4 0x1426287e0
namespace f4m_1426287e0 {
extern "C" {
extern void (*DAT_1465a34c0)(void* ptr);
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
void FUN_142628390(void* self, const char* src, size_t len) throw(...);
size_t FUN_14259b6f0(wchar_t* dst, size_t dstCap, const char* src, size_t srcLen) throw(...);
void FUN_142628c30(void* self, size_t newLen) throw(...);
void FUN_142577820(int level, const char* fmt, ...);
}

struct FixedStringBase_1426287e0 {
    char* heap;
    char* end;
    char* cap;
    FixedStringBase_1426287e0() : heap(0), cap(0) {}
    ~FixedStringBase_1426287e0() {
        if (heap) {
            DAT_1465a34c0(heap);
        }
    }
};
struct FixedStringTmp_1426287e0 : FixedStringBase_1426287e0 {
    size_t len;
    char inlineBuf[4048];
    FixedStringTmp_1426287e0(const char* s, size_t n) {
        len = 0;
        inlineBuf[0] = 0;
        end = heap;
        FUN_142628390(this, s, n);
    }
    ~FixedStringTmp_1426287e0() {}
    const char* CStr() const {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
};

struct FixedWString_1426287e0 {
    wchar_t* heap;
    wchar_t* end;
    wchar_t* cap;
    size_t len;
    wchar_t inlineBuf[1];

    wchar_t* Data() {
        return (static_cast<size_t>(cap - heap) > 0) ? heap : inlineBuf;
    }
    void AssignChar_1426287e0(const char* src, size_t srcLen);
};

// Converts a UTF-8 string to wide characters and assigns it into this fixed-buffer wide string.
// src: reasoned name
void FixedWString_1426287e0::AssignChar_1426287e0(const char* src, size_t srcLen) {
    len = 0;
    inlineBuf[0] = 0;
    end = heap;
    if (!srcLen) {
        return;
    }
    FixedStringTmp_1426287e0 tmp(src, srcLen);
    size_t req = FUN_14259b6f0(0, 0, tmp.CStr(), srcLen);
    if (req == static_cast<size_t>(-1)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
            if (DAT_1438b09d8 >= 1) {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
            } else {
                FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
        }
    } else {
        FUN_142628c30(this, req);
        if (FUN_14259b6f0(Data(), req + 1, tmp.CStr(), srcLen) == static_cast<size_t>(-1)) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= 5) {
                if (DAT_1438b09d8 >= 1) {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", tmp.CStr());
                } else {
                    FUN_142577820(5, "FixedString Error: StringUtil::CharToWChar() failed");
                }
            }
        }
    }
}
}   // namespace f4m_1426287e0

// @f4 0x142628a10
namespace f4m_142628a10 {
struct FixedStr_142628a10;
extern "C" void FUN_1425fc510(FixedStr_142628a10* dst, const char* src, size_t len);

struct FixedStr_142628a10 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142628a10& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142628a10 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142628a10 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142628a10 msg;
    FixedStr_142628a10 detail;
};

struct ResultObj_142628a10 {
    uint8_t pad[0x20];
    ErrorBlock_142628a10 err;
};

struct HttpResp_142628a10 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142628a10 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142628a10* result;

    void OnHttpError(HttpResp_142628a10* resp);
};

extern "C" RawBody_142628a10* FUN_142682790(HttpResp_142628a10* resp, RawBody_142628a10* out);
extern "C" void FUN_142608120(RawBody_142628a10* body, FixedStr_142628a10* out);
extern "C" uint32_t FUN_142682670(HttpResp_142628a10* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142628a10::OnHttpError(HttpResp_142628a10* resp) {
    RawBody_142628a10 rawBody;
    RawBody_142628a10* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142628a10 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142628a10 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142628a10* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142628a10* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142628a10* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142628a10*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142628a10*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142628a10

// @f4 0x142628cf0
namespace f4m_142628cf0 {
extern void (*DAT_1465a34c0)(void*);

struct CbBase_142627c20;

struct UrlText {
	char* pFirst;
	char* pLast;
	char* pCapacityEnd;
	uint64_t uiLength;
	char acInline[4000];
	uint64_t unkFC0;
	uint64_t unkFC8;

	size_t capacity() const { return pCapacityEnd - pFirst; }
	const char* c_str() const { return capacity() == 0 ? acInline : pFirst; } // Q14: capacity() test, not a pointer compare, for the original registers

	~UrlText() throw()
	{
		if (pFirst)
			DAT_1465a34c0(pFirst);
	}
};

UrlText FUN_142628e90(const char* apMediaId);

// Q14: one-field wrapper around the size argument, kept to get the original code.
struct UploadSize {
	unsigned __int64 uiValue;
	operator unsigned __int64() const { return uiValue; }
};

namespace bnet {
namespace UgcType {
enum UploadStatus {};
}
class HttpResponseInfo;
template <class S, class I>
class Callback;

template <class C>
class UgcUploadRequest {
public:
	virtual ~UgcUploadRequest();
	UgcUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const void* a6, unsigned __int64 a7, const void* apUrl, const CbBase_142627c20& a8);
};

typedef UgcUploadRequest<Callback<UgcType::UploadStatus, HttpResponseInfo> > UploadBase;

class UgcImageUploadRequest : public UploadBase {
public:
	UgcImageUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* apMediaId, const void* a6, UploadSize a7, const CbBase_142627c20& a8);
	virtual ~UgcImageUploadRequest();
};

// src: RTTI (bnet::UgcImageUploadRequest)
UgcImageUploadRequest::UgcImageUploadRequest(const void* a1, const void* a2, const char* a3, const char* a4, const char* apMediaId, const void* a6, UploadSize a7, const CbBase_142627c20& a8)
	: UploadBase(a1, a2, a3, a4, a6, a7, FUN_142628e90(apMediaId).c_str(), a8)
{
}

}
}   // namespace f4m_142628cf0
