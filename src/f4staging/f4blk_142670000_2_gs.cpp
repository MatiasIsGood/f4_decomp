// src/f4staging/f4blk_142670000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142672860
namespace f4m_142672860 {

struct CbBase_142672640;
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
RequestString FUN_1426740b0(unsigned product);
struct RequestBodyWriter {
    void FUN_142675f20();
    void FUN_142606a30(const char* name, const char* value);
    void FUN_142676060();
};

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace Entitlements { class ConsumeResponse; }
typedef Entitlements::ConsumeResponse ConsumeRequestResult;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ConsumeRequestResult,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142672640&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267ebd0(const void*);
    void FUN_14267e8d0(const char*);
};
typedef HttpRequest<Callback<ConsumeRequestResult,HttpResponseInfo> > ConsumeRequestBase;
namespace Entitlements {
class ConsumeRequest : public ConsumeRequestBase {
public:
    ConsumeRequest(const void* options, const void* service, unsigned product, const char* consumptionSource, const CbBase_142672640& callback);
private:
    unsigned char storage[0x215d8 - sizeof(ConsumeRequestBase)];
    RequestBodyWriter writer;
};
// src: entitlement request RTTI and the optional consumptionSource JSON field.
ConsumeRequest::ConsumeRequest(const void* options, const void* service, unsigned product, const char* consumptionSource, const CbBase_142672640& callback)
    : ConsumeRequestBase(4, service, FUN_1426740b0(product).Data(), 2, callback, false)
{
    FUN_14267e800();
    FUN_14267ebd0(options);
    FUN_14267e8f0();
    FUN_14267e8d0("application/json");
    if (consumptionSource && strlen(consumptionSource)) {
        writer.FUN_142675f20();
        writer.FUN_142606a30("consumptionSource", consumptionSource);
        writer.FUN_142676060();
    }
}
}
}
}   // namespace f4m_142672860
