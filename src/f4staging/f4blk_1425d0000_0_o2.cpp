// src/f4staging/f4blk_1425d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xutility>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <functional>

// @f4 0x1425d0120
namespace f4m_1425d0120 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048bf8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425d0120(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048bf8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425d0120

// @f4 0x1425d01a0
namespace f4m_1425d01a0 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_143048df8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425d01a0(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_143048df8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425d01a0

// @f4 0x1425d0220
namespace f4m_1425d0220 {
// Shared engine heap manager and its one-time setup guard.
extern char DAT_1438cc980;
extern int DAT_1438cce00;
// Vtable of the callback implementation class.
extern char DAT_1430489b8;

void FUN_141b0f450(void* heap, int* guard);
void* FUN_141b0efd0(void* heap, uint64_t size, unsigned int flags, bool zeroed);

struct CallbackCapture
{
    uint64_t field_00;
    uint64_t field_08;
};

struct CallbackImpl
{
    void* vtable;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct CallbackOwner
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    CallbackImpl* impl;
};

// Stores a new callback implementation holding a copy of the capture.
void FUN_1425d0220(CallbackOwner* owner, const CallbackCapture* capture)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    CallbackImpl* impl = static_cast<CallbackImpl*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(CallbackImpl), 0, false));
    if (!impl)
        std::_Xbad_alloc();
    impl->vtable = &DAT_1430489b8;
    impl->field_08 = capture->field_00;
    impl->field_10 = capture->field_08;
    owner->impl = impl;
}
}   // namespace f4m_1425d0220

// @f4 0x1425d02b0
namespace f4m_1425d02b0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Lock-ceremony globals (claim 115 family).
extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Giant std lambda Func_impl vtable via the DAT address form.
extern char DAT_143048c78;

extern void FUN_141b0f450(void*, void*);
extern void* FUN_141b0efd0(void*, int, int, int);

// Allocated functor: vtable + two captured qwords.
struct F180 {
    void* vtbl;             // +0x00
    uint64_t a;             // +0x08 capture 1
    uint64_t b;             // +0x10 capture 2
};

// Param2: the two captured values.
struct P2_180 {
    uint64_t a;             // +0x00
    uint64_t b;             // +0x08
};

// Holder: functor pointer at +0x18.
struct H180 {
    char pad1[0x18];        // Q4 debt
    F180* f18;              // +0x18
};

void FUN_1425d02b0(H180* self, P2_180* p2)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, 0);
    if (!mem) {
        std::_Xbad_alloc();
    }
    F180* f = (F180*)mem;
    f->vtbl = &DAT_143048c78;
    f->a = p2->a;
    f->b = p2->b;
    self->f18 = f;
}
}   // namespace f4m_1425d02b0

// @f4 0x1425d0e90
namespace f4m_1425d0e90 {
struct Base
{
    virtual Base *clone(Base *outer);
};

struct Holder
{
    char pad0[0x18];
    Base *member;     // +0x18
    void *tail;       // +0x20
};

struct Guard
{
    void *p;
    Guard(void *v) { p = v; }
    ~Guard() { p = 0; }
};

// src: reasoned (copy constructor of an object holding a cloned pointer member)
Holder *FUN_1425d0e90(Holder *dst, Holder *src)
{
    Guard guard(dst);
    Base *m = src->member;

    if (!m)
    {
        dst->member = 0;
    }
    else
    {
        if (m == (Base *)src)
            dst->member = m->clone((Base *)dst);
        else
            dst->member = m->clone(0);
    }

    dst->tail = src->tail;
    return dst;
}
}   // namespace f4m_1425d0e90

// @f4 0x1425d0ef0
namespace f4m_1425d0ef0 {
class BSCreationClubManager;

// Closure captured by value: the owning manager and the completion callback.
struct CreationClubCallbackClosure
{
    BSCreationClubManager* pManager;
    std::function<void(bool)> fnCallback;

    CreationClubCallbackClosure(const CreationClubCallbackClosure& __that);
};

// src: PC_PDB_2019 0x1425d0ef0
CreationClubCallbackClosure::CreationClubCallbackClosure(const CreationClubCallbackClosure& __that)
    : pManager(__that.pManager), fnCallback(__that.fnCallback)
{
}
}   // namespace f4m_1425d0ef0

// @f4 0x1425d0f80
#pragma push_macro("_VARIADIC_MAX")
namespace f4m_1425d0f80 {
#define _VARIADIC_MAX 10

extern "C" __declspec(dllimport) __int64 __cdecl _Xtime_get_ticks();

template <class T, class Allocator>
class BSTArray;

class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();

	const char* pData;
};

namespace bnet
{
	class AsyncOperationProxy
	{
	public:
		unsigned char m_observer[0x18];
		unsigned __int64 m_operationId;
	};
}

namespace BSPlatform
{
	enum BNetResult
	{
	};

	// The request's async proxy, moved in by the SDK's move constructor (no symbol yet).
	class AsyncProxyHolder
	{
	public:
		explicit AsyncProxyHolder(bnet::AsyncOperationProxy&& arProxy) { FUN_1425ada40(static_cast<bnet::AsyncOperationProxy&&>(arProxy)); }
		~AsyncProxyHolder();

		void FUN_1425ada40(bnet::AsyncOperationProxy&& arProxy);

		bnet::AsyncOperationProxy Proxy;
	};

	class BSAsyncRequestBase
	{
	public:
		__forceinline explicit BSAsyncRequestBase(bnet::AsyncOperationProxy&& aAsyncProxy) :
			AsyncProxy(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy)),
			uiStartTime(0),
			uiStatus(0)
		{
			uiStartTime = _Xtime_get_ticks() / 10000;
		}
		virtual ~BSAsyncRequestBase();

		AsyncProxyHolder AsyncProxy;
		unsigned __int64 uiStartTime;
		BSFixedString sName;
		unsigned int uiStatus;
	};

	template <class Callback>
	class BSAsyncRequest : public BSAsyncRequestBase
	{
	public:
		BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback);
		virtual ~BSAsyncRequest() {}

		Callback fCallback;
	};
}

// src: PC_PDB_2019 0x1425d0f80
template <class Callback>
BSPlatform::BSAsyncRequest<Callback>::BSAsyncRequest(bnet::AsyncOperationProxy&& aAsyncProxy, Callback&& aCallback) :
	BSAsyncRequestBase(static_cast<bnet::AsyncOperationProxy&&>(aAsyncProxy)),
	fCallback(static_cast<Callback&&>(aCallback))
{
}

template class BSPlatform::BSAsyncRequest<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSTArray<unsigned int, BSTArrayHeapAllocator>&)> >;
}   // namespace f4m_1425d0f80
#pragma pop_macro("_VARIADIC_MAX")
