// src/f4staging/f4blk_142690000_8_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdlib.h>

// @f4 0x142698140
namespace f4m_142698140 {
struct FixedStr_142698140;
extern "C" void FUN_1425fc510(FixedStr_142698140* dst, const char* src, size_t len);

struct FixedStr_142698140 {
    uint64_t pad0;
    size_t len;
    char buf[0x200];

    void Clear() { len = 0; buf[0] = 0; }
    void Assign(const FixedStr_142698140& o) {
        len = 0;
        buf[0] = 0;
        FUN_1425fc510(this, o.buf, o.len);
    }
};

struct RawBody_142698140 {
    uint64_t a;
    uint64_t b;
};

struct ErrorBlock_142698140 {
    uint32_t statusCode;
    uint32_t errorCode;
    FixedStr_142698140 msg;
    FixedStr_142698140 detail;
};

struct ResultObj_142698140 {
    uint8_t pad[0x28];
    ErrorBlock_142698140 err;
};

struct HttpResp_142698140 {
    uint32_t pad0;
    uint32_t statusCode;
};

struct ReqHandler_142698140 {
    void** vtbl;
    uint8_t pad08[0x22640];
    ResultObj_142698140* result;

    void OnHttpError(HttpResp_142698140* resp);
};

extern "C" RawBody_142698140* FUN_142682790(HttpResp_142698140* resp, RawBody_142698140* out);
extern "C" void FUN_142608120(RawBody_142698140* body, FixedStr_142698140* out);
extern "C" uint32_t FUN_142682670(HttpResp_142698140* resp);

// Extracts HTTP error details from the response, copies them into the result object, and dispatches error callbacks.
// src: reasoned name
void ReqHandler_142698140::OnHttpError(HttpResp_142698140* resp) {
    RawBody_142698140 rawBody;
    RawBody_142698140* bodyPtr = FUN_142682790(resp, &rawBody);
    FixedStr_142698140 bodyStr;
    bodyStr.Clear();
    FUN_142608120(bodyPtr, &bodyStr);

    ErrorBlock_142698140 err;
    err.statusCode = resp->statusCode;
    err.errorCode = FUN_142682670(resp);
    err.msg.Assign(bodyStr);

    ResultObj_142698140* __restrict res = this->result;
    size_t mlen = err.msg.len;
    res->err.statusCode = err.statusCode;
    res->err.errorCode = err.errorCode;
    FixedStr_142698140* dm = &res->err.msg;
    dm->Clear();
    err.detail.Clear();
    FUN_1425fc510(dm, err.msg.buf, mlen);

    FixedStr_142698140* __restrict dd = &res->err.detail;
    size_t dlen = err.detail.len;
    dd->len = 0;
    err.msg.len = 0;
    dd->buf[0] = 0;
    err.msg.buf[0] = 0;
    FUN_1425fc510(dd, err.detail.buf, dlen);

    uint32_t st = resp->statusCode;
    void** vt = this->vtbl;
    uint32_t ec = FUN_142682670(resp);
    void* mapped = ((void* (*)(ReqHandler_142698140*, uint32_t, uint32_t))vt[5])(this, st, ec);
    ((void (*)(ReqHandler_142698140*, void*))vt[6])(this, mapped);
}
}   // namespace f4m_142698140

// @f4 0x1426982c0
namespace f4m_1426982c0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const void* src) throw(...);
    void FUN_14260c3c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_1426982c0 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_1426982c0() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_1426982c0() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_1426982c0 {
    BNetBuf_1426982c0 s0;
    BNetBuf_1426982c0 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_1426982c0 {
    Entry2040_1426982c0* end;
    Entry2040_1426982c0* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_1426982c0* Back() {
        Entry2040_1426982c0* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_1426982c0*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_1426982c0 {
    uint8_t pad00[0x1198];
    Ring_1426982c0 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_1426982c0(Container_1426982c0* self, const void* pKey, const void* pVal) {
    {
        Entry2040_1426982c0 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    Entry2040_1426982c0* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    FUN_14260cf40(&b1->s0, pKey);

    Entry2040_1426982c0* b2 = self->ring.Back();
    FUN_14260c3c0(&b2->s1, pVal);
}
}   // namespace f4m_1426982c0

// @f4 0x142698410
namespace f4m_142698410 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_1426104d0(void* ring, const void* item) throw(...);
    void FUN_14260cf40(void* dst, const void* src) throw(...);
    void FUN_14260c3c0(void* dst, const void* src) throw(...);
}

struct BNetBuf_142698410 {
    void* ptr;
    void* cur;
    uint64_t cap;
    uint64_t len;
    uint16_t flags;
    uint8_t pad22[0x5e];

    BNetBuf_142698410() : ptr(0), cap(0), len(0), flags(0) { cur = ptr; }
    ~BNetBuf_142698410() throw() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct Entry2040_142698410 {
    BNetBuf_142698410 s0;
    BNetBuf_142698410 s1;
    uint8_t pad100[0x1f40];
};

struct Ring_142698410 {
    Entry2040_142698410* end;
    Entry2040_142698410* begin;
    uint64_t pad10;
    uint64_t cap;

    Entry2040_142698410* Back() {
        Entry2040_142698410* e = end;
        uint64_t c = cap;
        if (e != begin) {
            return (e - 1) + c;
        }
        return reinterpret_cast<Entry2040_142698410*>(reinterpret_cast<uint8_t*>(this) - 0x2020) + c;
    }
};

struct Container_142698410 {
    uint8_t pad00[0x1198];
    Ring_142698410 ring;
};

// Appends a key-value entry to the BNet ring buffer and populates both buffer fields.
// src: reasoned name
void AppendKV_142698410(Container_142698410* self, const void* pKey, const void* pVal) {
    {
        Entry2040_142698410 tmp;
        FUN_1426104d0(&self->ring, &tmp);
    }
    Entry2040_142698410* b1 = self->ring.Back();
    b1->s0.len = 0;
    b1->s0.flags = 0;
    b1->s0.cur = b1->s0.ptr;
    FUN_14260cf40(&b1->s0, pKey);

    Entry2040_142698410* b2 = self->ring.Back();
    FUN_14260c3c0(&b2->s1, pVal);
}
}   // namespace f4m_142698410

// @f4 0x142698580
namespace f4m_142698580 {
struct CbBase_142697a10;
struct Container_142698410;
struct Container_1426982c0;

void AppendKV_142698410(Container_142698410* apContainer, const void* apKey, const void* apValue);
void AppendKV_1426982c0(Container_1426982c0* apContainer, const void* apKey, const void* apValue);

extern const void* DAT_1438bbbd8;
extern const char DAT_14306af28[];
extern const char DAT_14306aea8[];
extern const char DAT_14306af50[];
extern const char DAT_14306af70[];
extern const char DAT_14306af80[];
extern void (*DAT_1465a34c0)(void* apMemory);

namespace bnet
{
    class HttpResponseInfo;

    template <class Result, class Info>
    class Callback;

    // A pointer to heap text and its length, also addressable as one 128-bit value.
    union TextSpan
    {
        struct
        {
            char* m_data;
            uint64_t m_length;
        };
        __m128i m_bits;
    };

    // A string that formats into a stack buffer and only allocates when the text does not fit.
    class StackString
    {
    public:
        StackString()
        {
            m_text.m_data = 0;
            m_capacity = 0;
            m_reserved = 0;
            m_flags = 0;
            m_text.m_length = 0;
        }

        ~StackString()
        {
            if (m_text.m_data)
            {
                DAT_1465a34c0(m_text.m_data);
                m_text.m_bits = _mm_setzero_si128();
                m_capacity = 0;
            }
        }

        TextSpan m_text;
        uint64_t m_capacity;
        uint64_t m_reserved;
        uint16_t m_flags;
        char m_buffer[0x1f98];
    };

    void FUN_142698970(StackString* apResult, const char* apFormat, uint64_t auiValue);

    template <class CallbackType>
    class HttpRequest
    {
    public:
        HttpRequest(unsigned int auiMethod, const void* apUrl, const void* apHost, unsigned int auiFlags,
                    const CbBase_142697a10& arCallback, bool abAuthenticated);
        virtual ~HttpRequest();

        void FUN_14267e800();
        void FUN_14267e8f0();
        void FUN_14267eb60(const void* apBody);
        void FUN_14267e8d0(const char* apContentType);
        void FUN_142627830(const char* apName, const uint64_t* apValue);

        uint8_t m_requestState[0x22660];
    };

    class UgcChunkUploadRequest : public HttpRequest<Callback<unsigned __int64, HttpResponseInfo> >
    {
    public:
        UgcChunkUploadRequest(const void* apBody, const void* apUrl, uint64_t auiContentLength, uint64_t auiChunkIndex,
                              uint64_t auiUploadId, void* apCompletion, void* apCompletionContext,
                              const CbBase_142697a10& arCallback);
        virtual ~UgcChunkUploadRequest();

        void* m_completion;
        void* m_completionContext;
    };
}

// Builds the chunk upload request: binary body, content length and the two query values naming the upload and chunk.
bnet::UgcChunkUploadRequest::UgcChunkUploadRequest(const void* apBody, const void* apUrl, uint64_t auiContentLength,
                                                   uint64_t auiChunkIndex, uint64_t auiUploadId, void* apCompletion,
                                                   void* apCompletionContext, const CbBase_142697a10& arCallback)
    : HttpRequest<Callback<unsigned __int64, HttpResponseInfo> >(6, apUrl, DAT_1438bbbd8, 1, arCallback, true),
      m_completion(apCompletion),
      m_completionContext(apCompletionContext)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eb60(apBody);
    FUN_14267e8d0("application/octet-stream");
    FUN_142627830(DAT_14306af28, &auiContentLength);

    StackString uploadId;
    FUN_142698970(&uploadId, DAT_14306aea8, auiUploadId);
    AppendKV_142698410(reinterpret_cast<Container_142698410*>(this), DAT_14306af50, &uploadId);

    StackString chunkIndex;
    FUN_142698970(&chunkIndex, DAT_14306af70, auiChunkIndex);
    AppendKV_1426982c0(reinterpret_cast<Container_1426982c0*>(this), DAT_14306af80, &chunkIndex);
}
}   // namespace f4m_142698580

// @f4 0x142698dd0
namespace f4m_142698dd0 {
extern const unsigned DAT_14306afa0[64];

void FUN_142698dd0(unsigned *state, const unsigned block[16]) {
  unsigned working[8], schedule[16];
  for (unsigned n = 0; n < 8; ++n)
    working[n] = state[n];
  for (unsigned base = 0; base < 64; base += 16) {
    // The previous 16 words form a ring. The next slot supplies the word from
    // 15 rounds ago.
    size_t next = 1;
    for (unsigned i = 0; i < 16; ++i, ++next) {
      unsigned word;
      if (base) {
        unsigned y = schedule[(i - 2) & 15], x = schedule[next & 15];
        unsigned &dst = schedule[(next - 1) & 15];
        dst += (_rotr(x, 7) ^ _rotr(x, 18) ^ (x >> 3)) +
               (_rotr(y, 17) ^ _rotr(y, 19) ^ (y >> 10)) +
               schedule[(i - 7) & 15];
        word = dst;
      } else {
        word = schedule[i] = block[i];
      }
      unsigned e = working[(4 - i) & 7], f = working[(5 - i) & 7],
               g = working[(6 - i) & 7];
      unsigned &h = working[(7 - i) & 7];
      h += (_rotr(e, 6) ^ _rotr(e, 11) ^ _rotr(e, 25)) + (g ^ (e & (f ^ g))) +
           DAT_14306afa0[base + i] + word;
      working[(3 - i) & 7] += h;
      unsigned a = working[(0u - i) & 7], b = working[(1 - i) & 7],
               c = working[(2 - i) & 7];
      h += (_rotr(a, 2) ^ _rotr(a, 13) ^ _rotr(a, 22)) +
           ((a & b) | (c & (a | b)));
    }
  }
  for (unsigned i = 0; i < 8; ++i)
    state[i] += working[i];
}
}   // namespace f4m_142698dd0
