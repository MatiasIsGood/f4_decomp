#include "f4_common.h"

// FUN_1426862c0 -- src: RTTI vftable in the executable.
// Scalar deleting destructor of
// bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CCS::Wallet::PurchaseResult>, bnet::HttpResponseInfo> >

void __cdecl FreeDefaultAlignedAllocation(void* p);

namespace bnet {
class VCCS { public: class Wallet { public: class PurchaseResult {}; }; };
template<class T> class UniquePtr { T* p; };
class HttpResponseInfo {};
template<class T, class U> class Callback {};
}

// out-of-line base destructor binds to FUN_14260c030; primary polymorphic base at offset 0
namespace FUN_14260c030 {
struct Base {
    virtual ~Base();
    void __cdecl operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};
}

// member destructor binds to FUN_14260c2a0
namespace FUN_14260c2a0 {
struct Member { ~Member(); };
}

namespace bnet {

template<class T> class HttpRequest : public FUN_14260c030::Base {
    // vptr inherited from Base at offset 0
    char m_pad[0x215d8 - 8];
    FUN_14260c2a0::Member m_member;   // offset 0x215d8
    char m_pad2[0x22648 - 0x215d8 - sizeof(FUN_14260c2a0::Member)];
    void* m_arg;                      // offset 0x22648
    void (*m_fn)(void*);              // offset 0x22650
public:
    virtual ~HttpRequest()
    {
        if (m_fn)
            m_fn(m_arg);
        m_arg = 0;
    }
};

template class HttpRequest< Callback< UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo > >;

} // namespace bnet
