// src/f4staging/f4blk_142660000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x14266b020
namespace f4m_14266b020 {
struct AuthenticationFlow;

struct CallbackHeader
{
    const void* vtable;
    int64_t requestId;
    bool cancelled;
};

struct ResponseState
{
    uint8_t storage[0xa28];
};

template <size_t Capacity>
struct InlineText
{
    uint64_t length;
    char text[Capacity];

    void Clear()
    {
        length = 0;
        text[0] = '\0';
    }
};

struct ResponseMetadata
{
    uint64_t completionTime;
    int64_t responseId;
    uint64_t responseFlags;

    void Reset()
    {
        memset(&completionTime, 0, sizeof(completionTime));
        responseId = -1;
    }
};

struct CallbackMethod
{
    void* function;
    intptr_t thisAdjustment;
};

struct AuthenticationCallback
{
    CallbackHeader header;
    ResponseState response;
    ResponseMetadata metadata;
    InlineText<0x208> responseText;
    InlineText<0x200> diagnosticText;
    AuthenticationFlow* receiver;
    CallbackMethod method;
};

extern const void* DAT_14304e2d8[];
extern const void* DAT_14305ec90[];
void FUN_1425fea60(ResponseState* response);

AuthenticationCallback* FUN_14266b020(AuthenticationCallback* callback, AuthenticationFlow* receiver,
                                      const CallbackMethod& method)
{
    callback->header.requestId = -1;
    callback->header.cancelled = false;
    callback->header.vtable = DAT_14304e2d8;
    FUN_1425fea60(&callback->response);

    callback->metadata.Reset();
    callback->responseText.Clear();
    callback->diagnosticText.Clear();

    callback->receiver = receiver;
    callback->header.vtable = DAT_14305ec90;
    callback->method = method;
    return callback;
}
}   // namespace f4m_14266b020

// @f4 0x14266b0c0
namespace f4m_14266b0c0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ec90[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266b0c0_Sub1 {
    uint64_t m00;
    _14266b0c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266b0c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266b0c0_Sub2() : m00(0), m08(0) {}
};

struct _14266b0c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266b0c0_Base(const _14266b0c0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14266b0c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266b0c0_CallbackWrapper : public _14266b0c0_Base {
    uint64_t a40;
    _14266b0c0_Sub1 s1;
    uint8_t padA50[8];
    _14266b0c0_Sub2 s2;
    uint8_t padA68[0x200];
    _14266b0c0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266b0c0_Tail tail;

    _14266b0c0_CallbackWrapper(const _14266b0c0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266b0c0_CallbackWrapper::_14266b0c0_CallbackWrapper(const _14266b0c0_CallbackWrapper& o)
    : _14266b0c0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305ec90;
    tail = o.tail;
}
}   // namespace f4m_14266b0c0

// @f4 0x14266b4e0
namespace f4m_14266b4e0 {
extern "C" {
    extern void* DAT_14305b578;
    extern void* DAT_143038348;
}

struct CallbackBase_14266b4e0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14266b4e0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14266b4e0 : public CallbackBase_14266b4e0 {
    ~Callback_14266b4e0();
};

// src: PDB 1.10.155
Callback_14266b4e0::~Callback_14266b4e0() {
    vftable = &DAT_14305b578;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14266b4e0

// @f4 0x14266b530
namespace f4m_14266b530 {
extern "C" char DAT_14304e2d8;
extern "C" char DAT_143038348;
extern "C" void FUN_1425ff040(void*);

struct Obj
{
    void* m_vtable;
    unsigned __int64 m_f00;
    unsigned __int64 m_f08;
    unsigned __int64 m_f10;
    unsigned __int64 m_f18;
    unsigned __int64 m_f20;
    unsigned __int64 m_f28;
    unsigned __int64 m_f30;
    unsigned __int64 m_f38;
};

// src: PC_PDB_2019 0x14266b530
void FUN_14266b530(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_14266b530

// @f4 0x14266b570
namespace f4m_14266b570 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266b570(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266b570

// @f4 0x14266b5b0
namespace f4m_14266b5b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266b5b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266b5b0

// @f4 0x14266b610
namespace f4m_14266b610 {
// src: placeholder name FUN_14266b610 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14266b610)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14305b578;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_14266b610(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305b578;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266b610

// @f4 0x14266b680
namespace f4m_14266b680 {
// src: placeholder name FUN_14266b680 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *DAT_14304e2d8;
extern void *DAT_143038348;
void FUN_1425ff040(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { FUN_1425ff040(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *FUN_14266b680(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266b680

// @f4 0x14266b6e0
namespace f4m_14266b6e0 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266b6e0(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266b6e0

// @f4 0x14266b710
namespace f4m_14266b710 {
// src: PDB 1.10.155

struct UniquePtr_14266b710 {
    void* ptr;
    void (*deleter)(void*);
    __forceinline UniquePtr_14266b710(UniquePtr_14266b710& other) {
        void (*d)(void*) = other.deleter;
        other.deleter = 0;
        deleter = d;
        void* p = other.ptr;
        other.ptr = 0;
        ptr = p;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_14266b710() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14266b710 {
    uint8_t data[0x428];
};

struct BaseA_14266b710 { int a; };
struct BaseB_14266b710 { int b; };
struct TargetObj_14266b710 : BaseA_14266b710, BaseB_14266b710 {};

struct CallbackBind_14266b710 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14266b710 up;
    void* arg2;
    Arg3_14266b710 arg3;
    TargetObj_14266b710* obj;
    void (TargetObj_14266b710::*fn)(void*, UniquePtr_14266b710&, void*, const Arg3_14266b710&);

    void Call();
};

void CallbackBind_14266b710::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14266b710 tmp(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14266b710

// @f4 0x14266b7a0
namespace f4m_14266b7a0 {
extern "C" void FUN_1425fd700(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void FUN_14266b7a0(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266b7a0

// @f4 0x14266b800
namespace f4m_14266b800 {
class CallbackBind_14266b800;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426576f0
{
public:
    ~FUN_1426576f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b800Ptr
{
public:
    ~CallbackBind_14266b800Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b800* m_ptr;
    void (*m_deleter)(CallbackBind_14266b800*);
};

CallbackBind_14266b800Ptr FUN_14266a680(const CallbackBind_14266b800& source);
FUN_1426576f0 FUN_14266ad30(CallbackBind_14266b800Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b800.
class CallbackBind_14266b800
{
public:
    virtual FUN_1426576f0 Clone() const;
};

// src: PDB 1.10.155 0x14266b800
FUN_1426576f0 CallbackBind_14266b800::Clone() const
{
    return FUN_14266ad30(FUN_14266a680(*this));
}
}   // namespace f4m_14266b800

// @f4 0x14266b860
namespace f4m_14266b860 {
class CallbackBind_14266b860;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b860Ptr
{
public:
    ~CallbackBind_14266b860Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b860* m_ptr;
    void (*m_deleter)(CallbackBind_14266b860*);
};

CallbackBind_14266b860Ptr FUN_14266a710(const CallbackBind_14266b860& source);
FUN_1425fee70 FUN_14266ad90(CallbackBind_14266b860Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266b860.
class CallbackBind_14266b860
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14266b860
FUN_1425fee70 CallbackBind_14266b860::Clone() const
{
    return FUN_14266ad90(FUN_14266a710(*this));
}
}   // namespace f4m_14266b860

// @f4 0x14266b8c0
namespace f4m_14266b8c0 {
class CallbackBind_14266b8c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426576f0
{
public:
    ~FUN_1426576f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b8c0Ptr
{
public:
    ~CallbackBind_14266b8c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b8c0* m_ptr;
    void (*m_deleter)(CallbackBind_14266b8c0*);
};

CallbackBind_14266b8c0Ptr FUN_14266a6b0(CallbackBind_14266b8c0& source);
FUN_1426576f0 FUN_14266ad30(CallbackBind_14266b8c0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b8c0.
class CallbackBind_14266b8c0
{
public:
    virtual FUN_1426576f0 MakePtr();
};

// src: PDB 1.10.155 0x14266b8c0
FUN_1426576f0 CallbackBind_14266b8c0::MakePtr()
{
    return FUN_14266ad30(FUN_14266a6b0(*this));
}
}   // namespace f4m_14266b8c0

// @f4 0x14266b920
namespace f4m_14266b920 {
class CallbackBind_14266b920;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266b920Ptr
{
public:
    ~CallbackBind_14266b920Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266b920* m_ptr;
    void (*m_deleter)(CallbackBind_14266b920*);
};

CallbackBind_14266b920Ptr FUN_14266a770(CallbackBind_14266b920& source);
FUN_1425fee70 FUN_14266ad90(CallbackBind_14266b920Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266b920.
class CallbackBind_14266b920
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14266b920
FUN_1425fee70 CallbackBind_14266b920::MakePtr()
{
    return FUN_14266ad90(FUN_14266a770(*this));
}
}   // namespace f4m_14266b920

// @f4 0x14266b980
namespace f4m_14266b980 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266b980(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266b980

// @f4 0x14266b9c0
namespace f4m_14266b9c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266b9c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266b9c0

// @f4 0x14266ba30
namespace f4m_14266ba30 {
// The destroy hook stored into the wrapper. src: shared symbol map
void FUN_14266bd10();

typedef volatile uint32_t published_word;

struct HookedObject {
    void* context;
    void* destroy;
};

// Builds a hooked-object wrapper: the caller's context plus the destroy hook, returned in rax.
// src: name paired with the shared DestroyHookedObject symbol at 0x14266bd40 (HookedObject builder).
HookedObject* CreateHookedObject(HookedObject* self, void* arg) {
    uint32_t scratch[4];
    // Publish the initial zero word before the wrapper is filled in.
    ((published_word*)scratch)[0] = 0;
    self->context = arg;
    self->destroy = (void*)&FUN_14266bd10;
    return self;
}
}   // namespace f4m_14266ba30

// @f4 0x14266ba60
namespace f4m_14266ba60 {
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class GameAccountExternalAuthenticationFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return DAT_1465a34b8(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, GameAccountExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_14266ba60
{
    ~CallbackHandle_14266ba60();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_14266ba60 FUN_14266ba30(bnet::HttpResponseCallback* callback);

// Copies a bound GameAccountExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_14266ba60 FUN_14266ba60(const bnet::ChunkedUploadCallback& callback)
{
    return FUN_14266ba30(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_14266ba60

// @f4 0x14266bb20
namespace f4m_14266bb20 {
struct HttpResponseCallback;
struct CallbackHandle;
struct CallbackStorage;
struct CallbackContext;

HttpResponseCallback* FUN_14266bf20(const HttpResponseCallback* callback,
                                    const HttpResponseCallback* source,
                                    CallbackStorage* storage, CallbackContext* context,
                                    uint32_t flags);
CallbackHandle* FUN_14266ba30(CallbackHandle* handle, HttpResponseCallback* callback);

CallbackHandle* FUN_14266bb20(CallbackHandle* handle, const HttpResponseCallback* source,
                              CallbackStorage* storage, CallbackContext* context)
{
    HttpResponseCallback* callback = FUN_14266bf20(source, source, storage, context, 0);
    FUN_14266ba30(handle, callback);
    return handle;
}
}   // namespace f4m_14266bb20

// @f4 0x14266bb50
namespace f4m_14266bb50 {
class HookedObject
{
public:
    virtual void* Destroy(unsigned int flags) = 0;
};

void DestroyHookedObject(HookedObject* object);

typedef std::unique_ptr<HookedObject, void (*)(HookedObject*)> HookedObjectPtr;

// src: reasoned name (pointer wrapped with its delete function DestroyHookedObject)
HookedObjectPtr MakeHookedObjectUniquePtr_14266bb50(HookedObject* object)
{
    return HookedObjectPtr(object, DestroyHookedObject);
}
}   // namespace f4m_14266bb50

// @f4 0x14266bb80
namespace f4m_14266bb80 {
// src: Reasoned allocator interface forwarding the caller's allocation context.
extern void* (*DAT_1465a34b8)(size_t size, const void* source, void* allocationContext, void* allocationTag, unsigned flags);
extern void* FUN_14266c580(void* storage, const void* source);
extern void FUN_14266bb50(void* destination, void* value);

// src: Reasoned allocation and initialization of a wrapper.
void* FUN_14266bb80(void* destination, const void* source, void* allocationContext, void* allocationTag)
{
    void* value = 0;
    void* storage = DAT_1465a34b8(0xE88, source, allocationContext, allocationTag, 0);
    if (storage)
        value = FUN_14266c580(storage, source);
    FUN_14266bb50(destination, value);
    return destination;
}
}   // namespace f4m_14266bb80

// @f4 0x14266bbe0
namespace f4m_14266bbe0 {
extern "C" {
    extern void* (*const DAT_1465a34b8)(size_t);
    void FUN_1425fdff0(void* self, void const* src) throw(...);
    char DAT_14305efc8[];
}

class HookedObject {};
namespace std {
template <class T, class D> class unique_ptr {
    T* m_p; D m_d;
public:
    unique_ptr() : m_p(0), m_d(0) {}
    unique_ptr(unique_ptr const& o) : m_p(o.m_p), m_d(o.m_d) {}
    ~unique_ptr() { if (m_p) m_d(m_p); }
    unique_ptr& operator=(unique_ptr const& o) { m_p=o.m_p; m_d=o.m_d; return *this; }
};
}
typedef std::unique_ptr<HookedObject, void(__cdecl*)(HookedObject*)> UniqueObjPtr;
UniqueObjPtr MakeHookedObjectUniquePtr_14266bb50(HookedObject* p) throw(...);

namespace bnet {
struct CB {
    char m_pad[0xe70];
    void* f_e70; void* f_e78; void* f_e80;
    CB(CB const& src) throw(...)
    {
        FUN_1425fdff0(this, &src);
        *(void**)this = DAT_14305efc8;
        f_e70 = src.f_e70; f_e78 = src.f_e78; f_e80 = src.f_e80;
    }
};
}

UniqueObjPtr FUN_14266bbe0(bnet::CB const& src)
{
    bnet::CB* obj = new (DAT_1465a34b8(0xe88)) bnet::CB(src);
    return MakeHookedObjectUniquePtr_14266bb50((HookedObject*)obj);
}
}   // namespace f4m_14266bbe0

// @f4 0x14266bcb0
namespace f4m_14266bcb0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266bcb0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266bcb0

// @f4 0x14266bce0
namespace f4m_14266bce0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266bce0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266bce0

// @f4 0x14266bd10
namespace f4m_14266bd10 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266bd10(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266bd10

// @f4 0x14266bd40
namespace f4m_14266bd40 {
class HookedObject
{
public:
    virtual void* Destroy(unsigned int flags);
};

extern void (*DAT_1465a34c0)(void* memory);

// src: reasoned name (runs the object's destructor, then frees it through the installed free hook)
void DestroyHookedObject(HookedObject* object)
{
    if (object) {
        object->Destroy(0);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266bd40

// @f4 0x14266bd70
namespace f4m_14266bd70 {
// src: RTTI (bnet::CallbackBind over bnet::Callback<void, HttpResponseInfo>, bound to GameAccountExternalAuthenticationFlow)
// Builds a callback bind: the member-function pointer is copied in, the flow reference is kept for the call.

extern void* DAT_14305f000;

struct MemberFuncPtr {
    uint64_t address;
    uint64_t adjustment;
};

struct FixedBufferA {
    uint64_t length;
    char data[0x208];

    FixedBufferA() : length(0) {
        data[0] = 0;
    }
};

struct FixedBufferB {
    uint64_t length;
    char data[0x200];

    FixedBufferB() : length(0) {
        data[0] = 0;
    }
};

struct HttpResponseInfo {
    int64_t field20;
    uint64_t field28;
    FixedBufferA bufferA;
    FixedBufferB bufferB;

    HttpResponseInfo()
        : field20(-1)
    {
    }
};

struct CallbackBase {
    void* vtable;
    int64_t field08;
    uint8_t field10;
    uint64_t field18;
    HttpResponseInfo response;

    CallbackBase()
        : field08(-1),
          field10(0),
          field18(0)
    {
    }
};

struct CallbackBind : public CallbackBase {
    void* flow;
    MemberFuncPtr method;

    CallbackBind(void* inFlow, MemberFuncPtr inMethod)
        : flow(inFlow),
          method(inMethod)
    {
        vtable = &DAT_14305f000;
    }

    ~CallbackBind();
};

CallbackBind FUN_14266bd70(void* flow, MemberFuncPtr method)
{
    return CallbackBind(flow, method);
}
}   // namespace f4m_14266bd70

// @f4 0x14266bdd0
namespace f4m_14266bdd0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305efc8[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_14266bdd0 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266bdd0 {
    uint8_t buf[0xA28];
    InnerObj_14266bdd0() { FUN_1425fea60(this); }
    ~InnerObj_14266bdd0();
};

struct SubA_14266bdd0 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266bdd0() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266bdd0 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266bdd0() : ptr(0), flag(0) {}
};

struct CallbackBase_14266bdd0 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266bdd0 inner;
    SubA_14266bdd0 subA;
    SubBuf_14266bdd0 subB;
    SubBuf_14266bdd0 subC;

    CallbackBase_14266bdd0()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266bdd0();
};

struct CallbackBind_14266bdd0 : CallbackBase_14266bdd0 {
    void* target;
    MemFnPtr_14266bdd0 fn;

    CallbackBind_14266bdd0(void* t, MemFnPtr_14266bdd0 f) : CallbackBase_14266bdd0(), target(t), fn(f) {
        vftable = DAT_14305efc8;
    }
};

CallbackBind_14266bdd0 FUN_14266bdd0(void* target, MemFnPtr_14266bdd0 fn) {
    return CallbackBind_14266bdd0(target, fn);
}
}   // namespace f4m_14266bdd0

// @f4 0x14266be80
namespace f4m_14266be80 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class GameAccountExternalAuthenticationFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::GameAccountExternalAuthenticationFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_14266be80(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_14266be80

// @f4 0x14266bf20
namespace f4m_14266bf20 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305f000[];
}

struct _14266bf20_Sub1 {
    uint64_t m00;
    _14266bf20_Sub1() : m00((uint64_t)-1) {}
};

struct _14266bf20_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266bf20_Sub2() : m00(0), m08(0) {}
};

struct _14266bf20_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14266bf20_Sub1 s1;
    uint8_t pad28[8];
    _14266bf20_Sub2 s2;
    uint8_t pad40[0x200];
    _14266bf20_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14266bf20_Base(_14266bf20_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14266bf20_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266bf20_CallbackBind : public _14266bf20_Base {
    _14266bf20_Tail tail;

    _14266bf20_CallbackBind(_14266bf20_CallbackBind& o)
        : _14266bf20_Base(o)
    {
        vtbl = DAT_14305f000;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266bf20_CallbackBind* Clone_14266bf20();
};

_14266bf20_CallbackBind* _14266bf20_CallbackBind::Clone_14266bf20() {
    return new _14266bf20_CallbackBind(*this);
}
}   // namespace f4m_14266bf20

// @f4 0x14266bfd0
namespace f4m_14266bfd0 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_14266c580(void*, void*);

void FUN_14266bfd0(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_14266c580(result, apArg1);
    }
}
}   // namespace f4m_14266bfd0
