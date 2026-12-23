// src/f4staging/f4blk_142620000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142625a70
namespace f4m_142625a70 {
struct CbBase_142625850;
namespace bnet {
    namespace _impl {
        template<class T> class StdAllocator;
        template<unsigned N, bool Expand, bool NullTerminate, class A> class FixedString;
        template<class T, unsigned N, bool Expand, class A> class FixedVector;
    }
    template<class T> class Count;
    template<class T> class UniquePtr;
    template<class T, class Info> class Callback;
    class HttpResponseInfo;
    template<class C> class HttpRequest {
    public:
        HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142625850&, bool);
        virtual ~HttpRequest();
        void FUN_14267e800();
        void FUN_14267e8f0();
        void FUN_14267e950();
    };
    typedef _impl::FixedString<64, true, true, _impl::StdAllocator<char> > CategoryName;
    typedef Count<CategoryName> CategoryCount;
    typedef _impl::FixedVector<CategoryCount, 40, true, _impl::StdAllocator<CategoryCount> > CategoryCounts;
    typedef HttpRequest<Callback<UniquePtr<CategoryCounts>, HttpResponseInfo> > CountRequestBase;
}
extern void (*DAT_1465a34c0)(void*);
struct RequestString {
    char* first;
    char* last;
    char* end;
    size_t length;
    char local[4000];
    char delimiters[2];
    const char* Data() const { return end == first ? local : first; }
    ~RequestString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            end = nullptr;
        }
    }
};
struct RequestOptions {
    unsigned char prefix[0x1258];
    char field[1];
};
extern const char* DAT_1438b7d78;
RequestString FUN_1426b51e0(const char*, const RequestOptions*, const char*);

namespace bnet {
    class UgcCategoryCountRequest : public CountRequestBase {
    public:
        UgcCategoryCountRequest(const void*, const RequestOptions*, const CbBase_142625850&);
    };

    // src: RTTI for bnet::UgcCategoryCountRequest
    UgcCategoryCountRequest::UgcCategoryCountRequest(const void* service, const RequestOptions* options,
        const CbBase_142625850& callback)
        : CountRequestBase(6, service, FUN_1426b51e0(DAT_1438b7d78, options,
            options ? options->field : nullptr).Data(), 0, callback, false)
    {
        FUN_14267e800();
        FUN_14267e8f0();
        FUN_14267e950();
    }
}
}   // namespace f4m_142625a70

// @f4 0x142625ff0
namespace f4m_142625ff0 {
extern "C" {
    extern const wchar_t DAT_143050698[];
    extern void (*DAT_1465a34c0)(void*);
    unsigned long long FUN_14259b760(const wchar_t* s);
}
void FUN_14260cfb0(void* fixedStr, const wchar_t* s, unsigned long long len);

struct NetString2000_142625ff0 {
    void* ptr;
    char unk08[0x1fb8];
    ~NetString2000_142625ff0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetStringBase_142625ff0 {
    void* ptr;
    unsigned long long unk08;
    unsigned long long len;
    unsigned long long cap;
    NetStringBase_142625ff0() : ptr(0), len(0) {}
    ~NetStringBase_142625ff0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
        }
    }
};

struct NetString48_142625ff0 : NetStringBase_142625ff0 {
    wchar_t buf[48];

    NetString48_142625ff0(const wchar_t* s) {
        cap = 0;
        buf[0] = 0;
        unk08 = 0;
        unsigned long long l = FUN_14259b760(s);
        FUN_14260cfb0(this, s, l);
    }
    ~NetString48_142625ff0() {}
};

NetString2000_142625ff0 FUN_1426088d0(const void* globalInfo);
void FUN_142607f90(void* req, const NetString48_142625ff0& name, const NetString2000_142625ff0& val);

struct HttpRequest_142625ff0 {
    void AddUserAgentHeader(const void* globalInfo);
};

// src: PDB 1.10.155
void HttpRequest_142625ff0::AddUserAgentHeader(const void* globalInfo) {
    FUN_142607f90(this, NetString48_142625ff0(DAT_143050698), FUN_1426088d0(globalInfo));
}
}   // namespace f4m_142625ff0
