#include "f4_common.h"

// FUN_14265fa50 -- src: RTTI vftable in the executable; bnet::SessionValidateRequest slot 0.
// Scalar deleting destructor of HttpRequest<Callback<UniquePtr<SessionValidateResult>, HttpResponseInfo> >.

void __cdecl FreeDefaultAlignedAllocation(void* p);
extern "C" void FUN_14260c2a0(void*) throw(...);
extern "C" void FUN_14260c030(void*) throw(...);
extern "C" { extern char DAT_14305d018[]; }   // ??_7?$HttpRequest@...6B@

namespace bnet {
namespace detail {

// Base sub-object at +0x0: its destructor is the out-of-line base teardown.
struct RequestBase {
    char m_pad[8];
    ~RequestBase() throw(...) { FUN_14260c030(this); }
};

// Destructible sub-object at +0x215d8.
struct CallbackHolder {
    ~CallbackHolder() throw(...) { FUN_14260c2a0(this); }
};

} // namespace detail

class SessionRequest : public detail::RequestBase {
    char m_pad08[0x215d8 - 0x8];             // padding up to callback holder
    detail::CallbackHolder m_callback;       // +0x215d8

public:
    ~SessionRequest()
    {
        *(void**)this = DAT_14305d018;
        void** cb = (void**)((char*)this + 0x22648);
        if (cb[1]) ((void (*)(void*))cb[1])(cb[0]);
        cb[0] = 0;
    }
    void operator delete(void* p) { ::FreeDefaultAlignedAllocation(p); }
};

// Force emission of the scalar deleting destructor as a stand-alone function.
template <class T> void trigger_delete(T* p) { delete p; }
template void trigger_delete<SessionRequest>(SessionRequest*);

} // namespace bnet
