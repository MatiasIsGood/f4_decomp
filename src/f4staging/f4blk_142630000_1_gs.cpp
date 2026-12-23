// src/f4staging/f4blk_142630000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142631aa0
namespace f4m_142631aa0 {

struct CbBase_142631970;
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
RequestString FUN_1426323d0(const void*);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace _impl { template<unsigned N, bool Expand, bool Terminate, class A> class FixedString; }
typedef _impl::FixedString<32, true, true, _impl::StdAllocator<char> > DlcName;
typedef _impl::FixedVector<DlcName, 16, true, _impl::StdAllocator<DlcName> > DlcNames;
typedef UniquePtr<DlcNames> DlcNamesCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<DlcNamesCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142631970&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
};
typedef HttpRequest<Callback<DlcNamesCallbackValue,HttpResponseInfo> > DlcNamesRequestBase;
class UgcListDlcRequest : public DlcNamesRequestBase {
public:
    UgcListDlcRequest(const void* service, const CbBase_142631970& callback);
};

// src: bnet::UgcListDlcRequest RTTI and the bound HTTP base constructor.
UgcListDlcRequest::UgcListDlcRequest(const void* service, const CbBase_142631970& callback)
    : DlcNamesRequestBase(6, service, FUN_1426323d0(service).Data(), 0, callback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
}
}
}   // namespace f4m_142631aa0
