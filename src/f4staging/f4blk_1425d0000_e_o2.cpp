// src/f4staging/f4blk_1425d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <memory>
#include <new>
#include <type_traits>
#include <chrono>
#include <vector>

// @f4 0x1425de000
namespace f4m_1425de000 {
extern "C" {
    extern void* DAT_1466a3978;
}

extern "C" int32_t FUN_1425de000()
{
    void* p = DAT_1466a3978;
    if (p != nullptr)
    {
        return *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + 0x1c7d0);
    }

    return 3;
}
}   // namespace f4m_1425de000

// @f4 0x1425de020
namespace f4m_1425de020 {
uint32_t FUN_1425de020()
{
    return 3;
}
}   // namespace f4m_1425de020

// @f4 0x1425de030
namespace f4m_1425de030 {
struct Obj {
    char m_pad_0x0[0x1c7d0];
    int m_value;
};

int FUN_1425de030(Obj* self) { return self->m_value; }
}   // namespace f4m_1425de030

// @f4 0x1425de040
namespace f4m_1425de040 {
uint64_t FUN_1425de040(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg6;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg4;
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = 0;
    reinterpret_cast<std::atomic<uint32_t>*>(arg6 + 0x8)->fetch_add(1);
    return arg1;
}
}   // namespace f4m_1425de040

// @f4 0x1425de070
namespace f4m_1425de070 {
// src: reasoned from disassembly -- a refcounted lock object holding a CRITICAL_SECTION
// at +0x10, and an owner that locks it around a virtual call then releases its ref.
extern "C" {
    void FUN_1425ddfd0(void*);       // EnterCriticalSection thunk
    void FUN_1425ddfe0(void*);       // LeaveCriticalSection thunk
    extern void* DAT_1465a34c0;      // global free function pointer
}

struct LockObj {
    void* vftable;              // +0x00
    volatile long refCount;     // +0x08
    long refCountPad;           // +0x0c
    char criticalSection[0x18]; // +0x10
};

struct TargetObj {
    void* pTarget;      // +0x00
    LockObj* pLock;     // +0x08
};

// Scoped lock guard: the destructor unlocks, and MSVC emits the EH funclet for it.
struct AutoLock {
    LockObj* lock;
    AutoLock(LockObj* l) : lock(l) { if (lock) FUN_1425ddfd0(&lock->criticalSection); }
    ~AutoLock() { if (lock) FUN_1425ddfe0(&lock->criticalSection); }
};

void FUN_1425de070(TargetObj* self)
{
    {
        AutoLock guard(self->pLock);
        void* target = self->pTarget;
        if (target) {
            void** vt = *(void***)target;
            ((void (*)(void*, TargetObj*))vt[1])(target, self);
        }
    }
    LockObj* lock = self->pLock;
    if (_InterlockedDecrement(&lock->refCount) <= 0 && lock) {
        void** vt = *(void***)lock;
        ((void (*)(void*, void*))vt[0])(lock, 0);
        ((void (*)(void*))DAT_1465a34c0)(lock);
    }
}
}   // namespace f4m_1425de070

// @f4 0x1425de0f0
namespace f4m_1425de0f0 {
struct Target1425de0f0 {
    virtual uint64_t invoke(void* arg, void* tag) = 0;
};

struct GuardPart1425de0f0 {
    uint64_t unk00;
};

struct Guard1425de0f0 {
    uint64_t unk00;
    uint64_t unk08;
    GuardPart1425de0f0 part;
};

void FUN_1425ddfd0(GuardPart1425de0f0* part);
void FUN_1425ddfe0(GuardPart1425de0f0* part);

struct GuardLock1425de0f0 {
    Guard1425de0f0* guard;

    GuardLock1425de0f0(Guard1425de0f0* g) : guard(g) {
        if (guard)
            FUN_1425ddfd0(&guard->part);
    }
    ~GuardLock1425de0f0() {
        if (guard)
            FUN_1425ddfe0(&guard->part);
    }
};

struct Context1425de0f0 {
    Target1425de0f0* target;
    Guard1425de0f0* guard;
    uint8_t unk10[0x18];
    uint8_t flag;
};

uint64_t FUN_1425de0f0(Context1425de0f0* context, void* arg, void* tag)
{
    GuardLock1425de0f0 lock(context->guard);

    if (context->flag)
        return 0x17000000000002ULL;
    if (!context->target)
        return 0x17000000000000ULL;

    context->flag = 1;
    return context->target->invoke(arg, tag);
}
}   // namespace f4m_1425de0f0

// @f4 0x1425de200
namespace f4m_1425de200 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425de5d0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425de200(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425de5d0);
}
}   // namespace f4m_1425de200

// @f4 0x1425de230
namespace f4m_1425de230 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049988[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425de200(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de230 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425de230 {
    size_t status;
    uint64_t state;
    RespText_1425de230<0x208> textBuf;
    RespText_1425de230<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425de230 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425de230 resp;

    CallbackBase_1425de230(const CallbackBase_1425de230& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de230 : CallbackBase_1425de230 {
    DerivedCB_1425de230(const CallbackBase_1425de230& o)
        : CallbackBase_1425de230(o)
    {
        vtbl = DAT_143049988;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425de230 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de230(const CallbackBase_1425de230* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425de230::CallbackHandle_1425de230(const CallbackBase_1425de230* src, void* a3, void* a4)
{
    FUN_1425de200(this, new (src, a3, a4, 0) DerivedCB_1425de230(*src));
}
}   // namespace f4m_1425de230

// @f4 0x1425de2d0
namespace f4m_1425de2d0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049988[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425de200(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de2d0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425de2d0 {
    size_t status;
    uint64_t state;
    RespText_1425de2d0<0x208> textBuf;
    RespText_1425de2d0<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425de2d0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t fn;
    HttpResp_1425de2d0 resp;

    CallbackBase_1425de2d0(const CallbackBase_1425de2d0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), fn(o.fn)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de2d0 : CallbackBase_1425de2d0 {
    DerivedCB_1425de2d0(const CallbackBase_1425de2d0& o)
        : CallbackBase_1425de2d0(o)
    {
        vtbl = DAT_143049988;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425de2d0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de2d0(const CallbackBase_1425de2d0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet CallbackWrapper, then registers it.
CallbackHandle_1425de2d0::CallbackHandle_1425de2d0(const CallbackBase_1425de2d0* src, void* a3, void* a4)
{
    FUN_1425de200(this, new (src, a3, a4, 0) DerivedCB_1425de2d0(*src));
}
}   // namespace f4m_1425de2d0

// @f4 0x1425de370
namespace f4m_1425de370 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425de600(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425de370(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425de600);
}
}   // namespace f4m_1425de370

// @f4 0x1425de3a0
namespace f4m_1425de3a0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049950[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425de370(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de3a0 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425de3a0 {
    size_t status;
    uint64_t state;
    RespText_1425de3a0<0x208> textBuf;
    RespText_1425de3a0<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425de3a0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425de3a0 resp;

    CallbackBase_1425de3a0(const CallbackBase_1425de3a0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de3a0 : CallbackBase_1425de3a0 {
    DerivedCB_1425de3a0(const CallbackBase_1425de3a0& o)
        : CallbackBase_1425de3a0(o)
    {
        vtbl = DAT_143049950;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425de3a0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de3a0(const CallbackBase_1425de3a0* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425de3a0::CallbackHandle_1425de3a0(const CallbackBase_1425de3a0* src, void* a3, void* a4)
{
    FUN_1425de370(this, new (src, a3, a4, 0) DerivedCB_1425de3a0(*src));
}
}   // namespace f4m_1425de3a0

// @f4 0x1425de440
namespace f4m_1425de440 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_143049950[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425de370(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425de440 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1425de440 {
    size_t len;
    char text[0x208];

    HdrBuf_1425de440() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1425de440 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1425de440<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1425de440(const CallbackBase_1425de440& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425de440 : CallbackBase_1425de440 {
    HdrBuf_1425de440 headerBuf;

    DerivedCB_1425de440(const CallbackBase_1425de440& o)
        : CallbackBase_1425de440(o)
    {
        vtbl = DAT_143049950;
    }
};


struct CallbackHandle_1425de440 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425de440(const CallbackBase_1425de440* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1425de440::CallbackHandle_1425de440(const CallbackBase_1425de440* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_1425de440), src, a3, a4, 0);
    DerivedCB_1425de440* p = mem ? new (mem) DerivedCB_1425de440(*src) : 0;
    FUN_1425de370(this, p);
}
}   // namespace f4m_1425de440

// @f4 0x1425de4e0
namespace f4m_1425de4e0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425de630(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425de4e0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425de630);
}
}   // namespace f4m_1425de4e0

// @f4 0x1425de540
namespace f4m_1425de540 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425de540(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de540

// @f4 0x1425de570
namespace f4m_1425de570 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425de570(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de570

// @f4 0x1425de5a0
namespace f4m_1425de5a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425de5a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de5a0

// @f4 0x1425de5d0
namespace f4m_1425de5d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425de5d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de5d0

// @f4 0x1425de600
namespace f4m_1425de600 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425de600(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de600

// @f4 0x1425de630
namespace f4m_1425de630 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425de630(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425de630

// @f4 0x1425de660
namespace f4m_1425de660 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143049988[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_1425de660(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_143049988;
    return self;
}
}   // namespace f4m_1425de660

// @f4 0x1425de6b0
namespace f4m_1425de6b0 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_143049950[];

typedef volatile int64_t vint64;
typedef volatile uint8_t vuint8;

struct VolLocal { volatile uint32_t count; char rest[8]; };

// bnet::CallbackWrapper<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >
// src: PDB 1.10.155
struct CallbackObject
{
    const void* vtable;   // +0x000
    vint64 operationId;   // +0x008
    vuint8 dataSet;       // +0x010
    char pad11[7];
    vint64 field18;       // +0x018
    vint64 field20;       // +0x020
    vint64 pad28;
    vint64 field30;       // +0x030
    vuint8 field38;       // +0x038
    char pad39[0x207];
    vint64 field240;      // +0x240
    vuint8 field248;      // +0x248
    char pad249[0x1b7];
};

// bnet::MakeCallback<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, <lambda> >  // src: PDB 1.10.155
CallbackObject* FUN_1425de6b0(CallbackObject* self, const void* lambda)
{
    VolLocal vl;
    self->operationId = -1;
    memset((void*)&self->dataSet, 0, 1);
    self->field18 = 0;
    self->field20 = -1;
    self->field30 = 0;
    self->field38 = 0;
    self->field240 = 0;
    self->field248 = 0;
    vl.count = 0;
    self->vtable = DAT_143049950;
    return self;
}
}   // namespace f4m_1425de6b0

// @f4 0x1425de700
namespace f4m_1425de700 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143049988[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_bcae189c : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_bcae189c(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143049988;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_bcae189c* CreateHttpResponseWrapper_bcae189c(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_bcae189c(*callback);
}
}   // namespace f4m_1425de700

// @f4 0x1425de770
namespace f4m_1425de770 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143049988[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143049988; }

    ResponseCallbackWrapper* FUN_1425de770() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_1425de770() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1425de770

// @f4 0x1425de7f0
namespace f4m_1425de7f0 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_143049950[];

// src: reasoned name from the callback's inline callable storage.
struct CallbackFunctionStorage
{
    void* callable;
    bool ownsCallable;
    __declspec(align(16)) std::aligned_storage<512, 16>::type inlineCallable;

    CallbackFunctionStorage() : callable(nullptr), ownsCallable(false) {}
};

// src: RTTI identifies the HTTP response callback and its wrapper.
struct HttpResponseCallback
{
    const void* const* virtualTable;
    void* context;
    bool enabled;

    HttpResponseCallback(const HttpResponseCallback& callback)
        : virtualTable(DAT_14303b2f8), context(callback.context), enabled(callback.enabled)
    {
    }
};

// src: reasoned name for the pending request pointer and its invalid ID.
struct CallbackRequestState
{
    CallbackRequestState()
    {
        // Q14: Clear the stored request pointer before setting the invalid ID.
        memset(&request, 0, sizeof(request));
        id = -1;
    }

    void* request;
    int64_t id;
};

// src: RTTI identifies the wrapper for the HTTP response callback.
struct HttpResponseCallbackWrapper_c211967a : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_c211967a(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_143049950;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_c211967a* CreateHttpResponseWrapper_c211967a(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_c211967a(*callback);
}
}   // namespace f4m_1425de7f0

// @f4 0x1425de860
namespace f4m_1425de860 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_143049950[];

// bnet::Callback<void_t, HttpResponseInfo>.  src: RTTI
struct ResponseCallback {
    void** vtable;

    ResponseCallback() { vtable = DAT_14303b2f8; }
};

// The captured state of the HTTP response lambda.  src: reasoned name
struct ResponseLambda {
    void* owner;
    bool flag;
    void* context;

    ResponseLambda(const ResponseLambda& other) : owner(other.owner), flag(other.flag), context(other.context) {}
};

// One buffer of the response (pointer, flag and inline storage).  src: reasoned name
struct ResponseBuffer {
    void* data;
    bool owned;
    char storage[0x207];

    ResponseBuffer() : data(0), owned(false) {}
};

// The result slot the wrapper fills in.  src: reasoned name
struct ResponseResult {
    int64_t status;
    int64_t unknown008;
    ResponseBuffer header;
    ResponseBuffer body;

    ResponseResult() : status(-1) {}
};

// bnet::CallbackWrapper holding an HTTP response lambda.  src: RTTI
struct ResponseCallbackWrapper : ResponseCallback {
    ResponseLambda lambda;
    ResponseResult result;

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_143049950; }

    ResponseCallbackWrapper* FUN_1425de860() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_1425de860() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1425de860

// @f4 0x1425de8e0
namespace f4m_1425de8e0 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// src: reasoned (f4blk_1425d0000 staging obj)
namespace FUN_142614ae0 {
typedef struct { void* m_pad; void* m_payload; } ObjView;
struct Obj {
    Obj(void* a1, void* a2, void* a3, void* a4, void* a5);
};
}

void* FUN_1425de8e0(void* a1, void* a2, void* a3, void* a4, void* a5)
{
    return new (DAT_1465a34b8(0x170)) FUN_142614ae0::Obj(
        a1, a2, a3 ? (void*)&((FUN_142614ae0::ObjView*)a3)->m_payload : 0, a4, a5);
}
}   // namespace f4m_1425de8e0

// @f4 0x1425de980
namespace f4m_1425de980 {
extern void* (*DAT_1465a34b8)(size_t size);

class Object_FUN_142614a10
{
public:
    Object_FUN_142614a10(void* a, void* b);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x170];
};

Object_FUN_142614a10* FUN_1425de980(void* a, void* b)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_142614a10))) Object_FUN_142614a10(a, b);
}
}   // namespace f4m_1425de980

// @f4 0x1425de9e0
namespace f4m_1425de9e0 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> FUN_1425de9e0(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    UniquePtr<void> tmp(ptr.Release(), newDeleter);
    UniquePtr<void> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_1425de9e0

// @f4 0x1425dea10
namespace f4m_1425dea10 {
extern const char DAT_142587520[];
void FUN_1425de9e0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425dea10(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425de9e0(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_1425dea10

// @f4 0x1425dea40
namespace f4m_1425dea40 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace {

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace

UniquePtr<void> FUN_1425dea40(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    UniquePtr<void> tmp(ptr.Release(), newDeleter);
    UniquePtr<void> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_1425dea40

// @f4 0x1425dea70
namespace f4m_1425dea70 {
extern const char DAT_142587520[];
void FUN_1425dea40(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_1425dea70(void* self, void* input, const void*, uintptr_t key)
{
    FUN_1425dea40(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_1425dea70

// @f4 0x1425def70
namespace f4m_1425def70 {
namespace bnet {
template<unsigned storageBytes>
struct UserString {
    std::vector<char> overflow;
    unsigned __int64 localSize;
    char storage[storageBytes];

    UserString() : localSize(0) {
        storage[localSize] = 0;
        overflow.clear();
    }
};

struct UserAccountDetails {
    UserString<64> identity;
    UserString<32> platform;
    UserString<40> externalId;
    UserString<40> displayName;
};

struct InternalUser : std::enable_shared_from_this<InternalUser> {
    UserString<40> accountId;
    UserString<40> profileId;
    UserString<64> userName;
    UserString<1104> credentials;
    unsigned platformType;
    UserString<2000> platformTicket;
    unsigned __int64 accountHandle;
    unsigned __int64 platformHandle;
    UserAccountDetails details;
    UserString<1800> accessToken;
    std::atomic<long> state;
    unsigned __int64 sessionHandle;
    UserString<40> sessionId;
    std::chrono::system_clock::time_point updated;

    InternalUser();
};

// src: RTTI from the shared-pointer allocation that constructs InternalUser
InternalUser::InternalUser()
    : platformType(6), accountHandle(0), platformHandle(0), state(0),
      updated(std::chrono::system_clock::now()) {}
}
}   // namespace f4m_1425def70
