// src/f4staging/f4blk_142690000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14269a770
namespace f4m_14269a770 {
struct CbBase_14269a500;
struct Container_1426995c0;
extern void (*DAT_1465a34c0)(void* apMemory);
extern const char DAT_1430670d8[];  // header name for the token value

size_t FUN_14259b740(const char* apText);

// Heap part of a bnet fixed string; used once the text outgrows the inline storage.
template <class Char>
struct FixedStringBuffer {
    Char* pFirst;
    Char* pLast;
    Char* pEnd;

    FixedStringBuffer() : pFirst(0), pLast(0), pEnd(0) {}
    void clear() { pLast = pFirst; }
    ~FixedStringBuffer()
    {
        if (pFirst) {
            DAT_1465a34c0(pFirst);
            pFirst = 0;
            pLast = 0;
            pEnd = 0;
        }
    }
};

namespace bnet { namespace _impl {
template <class T> class StdAllocator;

namespace _detail {
// Template name and arguments from the Append symbols of the 256 and 32 character forms.
template <class Char, size_t Capacity, bool B1, bool B2, class Allocator>
struct FixedString {
    FixedStringBuffer<Char> kBuffer;
    uint64_t uiSize;
    Char aStorage[Capacity];  // inline text, used while the heap buffer is empty

    const Char* c_str() const { return kBuffer.pEnd != kBuffer.pFirst ? kBuffer.pFirst : aStorage; }
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, true, true, bnet::_impl::StdAllocator<char> > UrlString;
typedef bnet::_impl::_detail::FixedString<char, 32, true, true, bnet::_impl::StdAllocator<char> > IdString;

// Session text read at +0xEA8 of the session data; its inline capacity is not known, so only
// the first inline character is declared.
struct SessionString {
    FixedStringBuffer<char> kBuffer;
    uint64_t uiSize;
    char aStorage[1];

    const char* c_str() const { return kBuffer.pEnd != kBuffer.pFirst ? kBuffer.pFirst : aStorage; }
};

// Wide string with 4048 characters of inline storage (size 0x1FC0).
// The storage of an empty wide string.
struct WStringStorage {
    FixedStringBuffer<wchar_t> kBuffer;
    uint64_t uiSize;
    wchar_t aStorage[4048];

    WStringStorage() : uiSize(0)
    {
        aStorage[0] = 0;
        kBuffer.clear();
    }
};

struct FixedWString_1426287e0 : WStringStorage {

    explicit FixedWString_1426287e0(const char* apText)
    {
        AssignChar_1426287e0(apText, FUN_14259b740(apText) + 1);
    }
    void AssignChar_1426287e0(const char* apText, size_t auiLength);
    size_t capacity() const { return kBuffer.pEnd - kBuffer.pFirst; }
    const wchar_t* c_str() const { return capacity() > 0 ? kBuffer.pFirst : aStorage; }
    uint64_t size() const { return uiSize; }
    void Append(const FixedWString_1426287e0& arText);
};

void FUN_14260d230(FixedWString_1426287e0* apString, const wchar_t* apText, size_t auiLength);

inline void FixedWString_1426287e0::Append(const FixedWString_1426287e0& arText)
{
    FUN_14260d230(this, arText.c_str(), arText.size());
}

void AppendKV_1426995c0(Container_1426995c0* apHeaders, const void* apKey, const void* apValue);
const SessionString& FUN_1425df8b0(const void* apSession);

// Names guessed from the url built from the two ids ("/cdp-user/projects/<project>/branches/<branch>").
struct CdpBranchIds {
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    IdString kProjectId;   // +0x30
    IdString kBranchId;    // +0x70
};

UrlString FUN_14269ba90(const IdString& arProjectId, const IdString& arBranchId);

namespace bnet {
class CdpFileInfoResult;
class HttpResponseInfo;
template <class T> class UniquePtr;
template <class T, class U> class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(unsigned auiMethod, const void* apContext, const void* apUrl, unsigned auiFlags,
                const CbBase_14269a500& arCallback, bool abFlag);
    virtual ~HttpRequest();
};

typedef HttpRequest<Callback<UniquePtr<CdpFileInfoResult>, HttpResponseInfo> > CdpFileInfoHttpRequest;

class CdpFileInfoRequest : public CdpFileInfoHttpRequest {
public:
    CdpFileInfoRequest(const void* apContext, const void* apSession, const CdpBranchIds& arIds,
                       unsigned auiOption, const CbBase_14269a500& arCallback);
    virtual ~CdpFileInfoRequest();
};
}

void FUN_1426d6060(bnet::CdpFileInfoRequest* apRequest, const void* apContext, unsigned auiOption);
void FUN_14267ea30(bnet::CdpFileInfoRequest* apRequest, unsigned auiValue);

namespace bnet {
// src: RTTI CdpFileInfoRequest@bnet
CdpFileInfoRequest::CdpFileInfoRequest(const void* apContext, const void* apSession, const CdpBranchIds& arIds,
                                       unsigned auiOption, const CbBase_14269a500& arCallback)
    : CdpFileInfoHttpRequest(5, apContext, FUN_14269ba90(arIds.kProjectId, arIds.kBranchId).c_str(), 0,
                             arCallback, false)
{
    FUN_1426d6060(this, apContext, auiOption);
    FUN_14267ea30(this, 5);
    FixedWString_1426287e0 kValue("Token ");
    kValue.Append(FixedWString_1426287e0(FUN_1425df8b0(apSession).c_str()));
    AppendKV_1426995c0(reinterpret_cast<Container_1426995c0*>(this), DAT_1430670d8, &kValue);
}
}
}   // namespace f4m_14269a770

// @f4 0x14269af80
namespace f4m_14269af80 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_14269af80 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_14269af80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_14269af80 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_14269af80() : ptr(0), len(0) {}
    ~NetStringBase_14269af80() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_14269af80 : NetStringBase_14269af80 {
    wchar_t buf[48];

    NetString48_14269af80(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_14269af80() {}
};

NetString2000_14269af80 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_14269af80& name, const NetString2000_14269af80& val);

struct HttpRequest_14269af80 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_14269af80::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_14269af80(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_14269af80
