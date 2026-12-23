// src/f4staging/f4blk_142670000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142670bf0
namespace f4m_142670bf0 {

struct CbBase_142670610;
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
RequestString FUN_142671a80(unsigned);

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
namespace Entitlements { class Item; }
namespace _impl { template<class T> class Vector; }
typedef _impl::Vector<Entitlements::Item> Items;
typedef UniquePtr<Items> ItemsCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142670610&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267e8d0(const char* contentType);
    void FUN_14267ebd0(const void* options);
};
typedef HttpRequest<Callback<ItemsCallbackValue,HttpResponseInfo> > ItemsRequestBase;
namespace Entitlements {
class ListRequest : public ItemsRequestBase {
public:
    ListRequest(const void* options, const void* service, unsigned product, const CbBase_142670610& callback);
};

// src: bnet::Entitlements::ListRequest RTTI and the bound HTTP base constructor.
ListRequest::ListRequest(const void* options, const void* service, unsigned product, const CbBase_142670610& callback)
    : ItemsRequestBase(4, service, FUN_142671a80(product).Data(), 0, callback, false)
{
    FUN_14267e800();
    FUN_14267ebd0(options);
    FUN_14267e8f0();
}
}
}
}   // namespace f4m_142670bf0
