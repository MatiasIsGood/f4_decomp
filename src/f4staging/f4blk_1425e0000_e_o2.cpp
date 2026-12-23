// src/f4staging/f4blk_1425e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdarg.h>
#include <stdint.h>
#include <type_traits>
#include <cstdint>
#include <string.h>

// @f4 0x1425ee1d0
namespace f4m_1425ee1d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425ee570(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425ee1d0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425ee570);
}
}   // namespace f4m_1425ee1d0

// @f4 0x1425ee200
namespace f4m_1425ee200 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304cd38[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425ee1d0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425ee200 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425ee200 {
    size_t status;
    uint64_t state;
    RespText_1425ee200<0x208> textBuf;
    RespText_1425ee200<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425ee200 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425ee200 resp;

    CallbackBase_1425ee200(const CallbackBase_1425ee200& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425ee200 : CallbackBase_1425ee200 {
    DerivedCB_1425ee200(const CallbackBase_1425ee200& o)
        : CallbackBase_1425ee200(o)
    {
        vtbl = DAT_14304cd38;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425ee200 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425ee200(const CallbackBase_1425ee200* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425ee200::CallbackHandle_1425ee200(const CallbackBase_1425ee200* src, void* a3, void* a4)
{
    FUN_1425ee1d0(this, new (src, a3, a4, 0) DerivedCB_1425ee200(*src));
}
}   // namespace f4m_1425ee200

// @f4 0x1425ee2a0
namespace f4m_1425ee2a0 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304cd38[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425ee1d0(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425ee2a0 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1425ee2a0 {
    size_t len;
    char text[0x208];

    HdrBuf_1425ee2a0() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1425ee2a0 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1425ee2a0<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1425ee2a0(const CallbackBase_1425ee2a0& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425ee2a0 : CallbackBase_1425ee2a0 {
    HdrBuf_1425ee2a0 headerBuf;

    DerivedCB_1425ee2a0(const CallbackBase_1425ee2a0& o)
        : CallbackBase_1425ee2a0(o)
    {
        vtbl = DAT_14304cd38;
    }
};


struct CallbackHandle_1425ee2a0 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425ee2a0(const CallbackBase_1425ee2a0* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1425ee2a0::CallbackHandle_1425ee2a0(const CallbackBase_1425ee2a0* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_1425ee2a0), src, a3, a4, 0);
    DerivedCB_1425ee2a0* p = mem ? new (mem) DerivedCB_1425ee2a0(*src) : 0;
    FUN_1425ee1d0(this, p);
}
}   // namespace f4m_1425ee2a0

// @f4 0x1425ee340
namespace f4m_1425ee340 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1425ee5a0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1425ee340(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1425ee5a0);
}
}   // namespace f4m_1425ee340

// @f4 0x1425ee370
namespace f4m_1425ee370 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304cd00[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425ee340(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425ee370 {
    size_t len;
    char text[Cap];

    void Clear()
    {
        len = 0;
        text[0] = '\0';
    }
};

struct HttpResp_1425ee370 {
    size_t status;
    uint64_t state;
    RespText_1425ee370<0x208> textBuf;
    RespText_1425ee370<0x208> headerBuf;

    void Reset()
    {
        status = (size_t)-1;
        textBuf.Clear();
        headerBuf.Clear();
    }
};

struct CallbackBase_1425ee370 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[0x7];
    uint64_t m20;
    HttpResp_1425ee370 resp;

    CallbackBase_1425ee370(const CallbackBase_1425ee370& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m20(0)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425ee370 : CallbackBase_1425ee370 {
    DerivedCB_1425ee370(const CallbackBase_1425ee370& o)
        : CallbackBase_1425ee370(o)
    {
        vtbl = DAT_14304cd00;
    }

    void* operator new(size_t sz, const void* a2, void* a3, void* a4, uint32_t z)
    {
        return DAT_1465a34b8(sz, a2, a3, a4, z);
    }

    void operator delete(void*, const void*, void*, void*, uint32_t) {}
};


struct CallbackHandle_1425ee370 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425ee370(const CallbackBase_1425ee370* src, void* a3, void* a4);
};


// Allocates and copy-constructs a bnet EmptyTerminationCB wrapper, then registers it.
CallbackHandle_1425ee370::CallbackHandle_1425ee370(const CallbackBase_1425ee370* src, void* a3, void* a4)
{
    FUN_1425ee340(this, new (src, a3, a4, 0) DerivedCB_1425ee370(*src));
}
}   // namespace f4m_1425ee370

// @f4 0x1425ee410
namespace f4m_1425ee410 {
extern "C" {
    extern const void* const DAT_14303b2f8[];
    extern const void* const DAT_14304cd00[];
    extern void* (__fastcall *DAT_1465a34b8)(size_t, const void*, void*, void*, uint32_t);
    void FUN_1425ee340(void* self, void* cb);
}

template<size_t Cap>
struct RespText_1425ee410 {
    size_t len;
    char text[Cap];

    void Clear() {
        len = 0;
        text[0] = '\0';
    }
};

struct HdrBuf_1425ee410 {
    size_t len;
    char text[0x208];

    HdrBuf_1425ee410() : len(0) {
        text[0] = '\0';
    }
};

struct CallbackBase_1425ee410 {
    const void* vtbl;
    uint64_t context;
    uint8_t enabled;
    uint8_t pad11[7];
    uint64_t m18;
    struct Resp {
        size_t status;
        uint64_t state;
        RespText_1425ee410<0x208> textBuf;

        void Reset() {
            status = (size_t)-1;
            textBuf.Clear();
        }
    } resp;

    CallbackBase_1425ee410(const CallbackBase_1425ee410& o)
        : vtbl(DAT_14303b2f8), context(o.context), enabled(o.enabled), m18(o.m18)
    {
        resp.Reset();
    }
};

struct DerivedCB_1425ee410 : CallbackBase_1425ee410 {
    HdrBuf_1425ee410 headerBuf;

    DerivedCB_1425ee410(const CallbackBase_1425ee410& o)
        : CallbackBase_1425ee410(o)
    {
        vtbl = DAT_14304cd00;
    }
};


struct CallbackHandle_1425ee410 {
    void* cb;

    // src: reasoned name
    CallbackHandle_1425ee410(const CallbackBase_1425ee410* src, void* a3, void* a4);
};


// Allocates and constructs a callback wrapper object, then registers it.
CallbackHandle_1425ee410::CallbackHandle_1425ee410(const CallbackBase_1425ee410* src, void* a3, void* a4) {
    void* mem = DAT_1465a34b8(sizeof(DerivedCB_1425ee410), src, a3, a4, 0);
    DerivedCB_1425ee410* p = mem ? new (mem) DerivedCB_1425ee410(*src) : 0;
    FUN_1425ee340(this, p);
}
}   // namespace f4m_1425ee410

// @f4 0x1425ee510
namespace f4m_1425ee510 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425ee510(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425ee510

// @f4 0x1425ee540
namespace f4m_1425ee540 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425ee540(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425ee540

// @f4 0x1425ee570
namespace f4m_1425ee570 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425ee570(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425ee570

// @f4 0x1425ee5a0
namespace f4m_1425ee5a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1425ee5a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425ee5a0

// @f4 0x1425ee5d0
namespace f4m_1425ee5d0 {
struct Entry_1425ee5d0;
struct Pool_1425ee5d0 { char data[8]; };

struct Cache_1425ee5d0
{
    char pad00[0x168];
    Pool_1425ee5d0 pool;            // 0x168

    Entry_1425ee5d0* FUN_1425ea2a0(void* key);
    void FUN_1425ea640(Entry_1425ee5d0* e);
    Entry_1425ee5d0* FUN_1425ee5d0(void* key, int a, void* b);
};

Entry_1425ee5d0* FUN_1425ea850(Pool_1425ee5d0* pool, void* key, int a);
void FUN_1425f3400(Entry_1425ee5d0* e, void* b);

Entry_1425ee5d0* Cache_1425ee5d0::FUN_1425ee5d0(void* key, int a, void* b)
{
    Entry_1425ee5d0* e = FUN_1425ea2a0(key);
    if (e)
        return e;
    e = FUN_1425ea850(&pool, key, a);
    FUN_1425f3400(e, b);
    FUN_1425ea640(e);
    return e;
}
}   // namespace f4m_1425ee5d0

// @f4 0x1425ee650
namespace f4m_1425ee650 {
// Whether the channel's messages are written.  src: reasoned name
extern bool DAT_1438b09dd;
// The channel's id.  src: reasoned name
extern int32_t DAT_1438b09e0;

// Writes one formatted message to a log channel.  src: reasoned name
void FUN_1425a7380(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "BDK Network" channel when it is enabled.  src: STRING "BDK Network"
void FUN_1425ee650(int32_t level, const char* format, ...)
{
    if (DAT_1438b09dd) {
        va_list args;
        va_start(args, format);
        FUN_1425a7380(level, DAT_1438b09e0, "BDK Network", format, args);
    }
}
}   // namespace f4m_1425ee650

// @f4 0x1425ee690
namespace f4m_1425ee690 {
// Virtual table of the callback wrapper (bnet::CallbackWrapper<...>::vftable).
extern const unsigned char DAT_14304cd38[];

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
CallbackObject* FUN_1425ee690(CallbackObject* self, const void* lambda)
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
    self->vtable = DAT_14304cd38;
    return self;
}
}   // namespace f4m_1425ee690

// @f4 0x1425ee6e0
namespace f4m_1425ee6e0 {
// Vtable installed on the callback wrapper.
extern "C" char DAT_14304cd00[];

struct CallbackBlock {
    void* vtable;            // 0x000
    int64_t value08;         // 0x008
    uint8_t value10;         // 0x010
    uint8_t reserved11[7];   // 0x011
    int64_t value18;         // 0x018
    int64_t value20;         // 0x020
    uint8_t reserved28[8];   // 0x028
    int64_t value30;         // 0x030
    uint8_t value38;         // 0x038
    uint8_t reserved39[0x207]; // 0x039
    int64_t value240;        // 0x240
    uint8_t value248;        // 0x248
};

// Scratch record whose flag is observed by the callback machinery.
struct CallbackScratch {
    volatile int flag;
    char reserved[8];
};

// src: reasoned name
CallbackBlock* FUN_1425ee6e0(CallbackBlock* self)
{
    self->value08 = -1;
    memset(&self->value10, 0, 1);
    self->value18 = 0;
    memset(&self->value20, 0xff, sizeof(self->value20));
    self->value30 = 0;
    self->value38 = 0;
    self->value240 = 0;
    self->value248 = 0;
    CallbackScratch scratch;
    scratch.flag = 0;
    self->vtable = DAT_14304cd00;
    return self;
}
}   // namespace f4m_1425ee6e0

// @f4 0x1425ee750
namespace f4m_1425ee750 {
extern uint64_t (*DAT_1465a34b8)(uint32_t);

uint64_t FUN_1425ee750(uint64_t arg1)
{
    const uint64_t callResult1 = DAT_1465a34b8(8);
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
        *reinterpret_cast<uint64_t*>(callResult1) = value2;
        return callResult1;
    }
    return callResult1;
}
}   // namespace f4m_1425ee750

// @f4 0x1425ee780
namespace f4m_1425ee780 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304cd38[];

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
struct HttpResponseCallbackWrapper_9399aef1 : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper_9399aef1(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_14304cd38;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper_9399aef1* CreateHttpResponseWrapper_9399aef1(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper_9399aef1(*callback);
}
}   // namespace f4m_1425ee780

// @f4 0x1425ee7f0
namespace f4m_1425ee7f0 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_14304cd38[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_14304cd38; }

    ResponseCallbackWrapper* FUN_1425ee7f0() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_1425ee7f0() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1425ee7f0

// @f4 0x1425ee870
namespace f4m_1425ee870 {
extern void* (*DAT_1465a34b8)(size_t);
extern const void* const DAT_14303b2f8[];
extern const void* const DAT_14304cd00[];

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
struct HttpResponseCallbackWrapper : HttpResponseCallback
{
    CallbackRequestState pendingRequest;
    CallbackFunctionStorage onResponse;
    CallbackFunctionStorage onError;

    static void* operator new(size_t bytes) throw()
    {
        return DAT_1465a34b8(bytes);
    }

    static void operator delete(void* memory);

    explicit HttpResponseCallbackWrapper(const HttpResponseCallback& callback)
        : HttpResponseCallback(callback)
    {
        virtualTable = DAT_14304cd00;
    }
};

// src: reasoned name for allocating and initializing an HTTP response callback wrapper.
HttpResponseCallbackWrapper* FUN_1425ee870(const HttpResponseCallback* callback)
{
    return new HttpResponseCallbackWrapper(*callback);
}
}   // namespace f4m_1425ee870

// @f4 0x1425ee8e0
namespace f4m_1425ee8e0 {
// The bnet library's allocation hook.  src: reasoned name
typedef void* (*BnetAllocate)(size_t size);
extern BnetAllocate DAT_1465a34b8;

// bnet::Callback<void_t, HttpResponseInfo> vtable.  src: RTTI
extern void* DAT_14303b2f8[];
// bnet::CallbackWrapper<..., lambda> vtable.  src: RTTI
extern void* DAT_14304cd00[];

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

    ResponseCallbackWrapper(const ResponseCallbackWrapper& other) : lambda(other.lambda) { vtable = DAT_14304cd00; }

    ResponseCallbackWrapper* FUN_1425ee8e0() const;
};

// Makes a heap copy of this callback.
ResponseCallbackWrapper* ResponseCallbackWrapper::FUN_1425ee8e0() const
{
    ResponseCallbackWrapper* copy = 0;
    void* memory = DAT_1465a34b8(sizeof(ResponseCallbackWrapper));
    if (memory)
        copy = new (memory) ResponseCallbackWrapper(*this);
    return copy;
}
}   // namespace f4m_1425ee8e0

// @f4 0x1425ee960
namespace f4m_1425ee960 {
namespace bnet {

class NetworkLoop;

template <class F, class A>
class Caller
{
public:
    Caller(F f, A a) throw() : func(f), arg(a) {}
    virtual void Call();

    F func;   // 0x08
    A arg;    // 0x10
};

template <class F, class A>
void Caller<F, A>::Call() {}

typedef Caller<void (*)(NetworkLoop*), NetworkLoop*> LoopCaller_1425ee960;
template class Caller<void (*)(NetworkLoop*), NetworkLoop*>;

}

extern void* (*DAT_1465a34b8)(size_t);

void* FUN_1425ee960(void (**func)(bnet::NetworkLoop*), bnet::NetworkLoop** arg)
{
    void* mem = DAT_1465a34b8(sizeof(bnet::LoopCaller_1425ee960));
    return mem ? new (mem) bnet::LoopCaller_1425ee960(*func, *arg) : 0;
}
}   // namespace f4m_1425ee960

// @f4 0x1425ee9c0
namespace f4m_1425ee9c0 {
void FUN_1425ee9c0(void* self) {
    if (self != nullptr) {
        void* func_ptr = *(void**)((uint8_t*)self + 0x8);
        if (func_ptr != nullptr) {
            void* first_arg = *(void**)self;
            ((void (*)(void*))func_ptr)(first_arg);
        }
        *(void**)self = nullptr;
    }
}
}   // namespace f4m_1425ee9c0

// @f4 0x1425eeaf0
namespace f4m_1425eeaf0 {
// src: reasoned name (no PDB entry). Copy-constructs a { 64-bit key, FixedString<char,256> } pair of the
// Bethesda.net library into raw storage (placement new) and returns it.

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString(const FixedString& other) : m_length(0)
        {
            m_buffer[0] = 0;
            Append(other.m_buffer, other.m_length);
        }

    private:
        void Append(const CharT* str, unsigned __int64 count);

        Alloc m_allocator;                // 00
        unsigned __int64 m_length;        // 08
        CharT m_buffer[N];                // 10
    };
}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > BnetFixedString256;

// src: reasoned (key/value pair holding a FixedString)
struct BnetKeyedString
{
    unsigned __int64 key;         // 00
    BnetFixedString256 value;     // 08
};

BnetKeyedString* FUN_1425eeaf0(void* apStorage, const BnetKeyedString& arSource)
{
    return new (apStorage) BnetKeyedString(arSource);
}
}   // namespace f4m_1425eeaf0

// @f4 0x1425eeb50
namespace f4m_1425eeb50 {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString& other)
    {
        length = 0;
        buffer[0] = 0;
        Append(other.buffer, other.length);
        other.length = 0;
        other.buffer[0] = 0;
    }
private:
    void Append(const C* data, size_t count);
public:
    uint64_t field00;
    size_t length;          // 0x08
    C buffer[N];            // 0x10
};

} } }

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str_1425eeb50;

struct Elem_1425eeb50
{
    Elem_1425eeb50(Elem_1425eeb50& other) : key(other.key), str(other.str) {}
    uint64_t key;           // 0x00
    Str_1425eeb50 str;      // 0x08
};

Elem_1425eeb50* FUN_1425eeb50(Elem_1425eeb50* dest, Elem_1425eeb50* src)
{
    return new (dest) Elem_1425eeb50(*src);
}
}   // namespace f4m_1425eeb50

// @f4 0x1425eebd0
namespace f4m_1425eebd0 {
class _FUN_142646380 { public: _FUN_142646380(void*,unsigned int,void*,void*,void*,void*); };
_FUN_142646380* FUN_1425eebd0(_FUN_142646380* storage,void* first,const unsigned int& second,void* third,void* const& fourth,void* fifth,void* sixth) {
 return new(storage) _FUN_142646380(first,second,third,fourth,fifth,sixth);
}
}   // namespace f4m_1425eebd0

// @f4 0x1425eec30
namespace f4m_1425eec30 {
namespace FUN_1425eda60 {
    struct Object {
        Object(uint64_t, uint64_t, uint64_t, uint32_t);
    };
}

FUN_1425eda60::Object* FUN_1425eec30(void* storage, uint64_t* a, uint64_t* b, uint64_t* c, uint32_t* d) {
    return ::new (storage) FUN_1425eda60::Object(*a, *b, *c, *d);
}
}   // namespace f4m_1425eec30

// @f4 0x1425eeca0
namespace f4m_1425eeca0 {
// src: PC_PDB_2019 0x1425eeca0

namespace bnet {

template <class T, class Status>
class Callback;

namespace _impl {

template <class T>
class StdAllocator {};

namespace _detail {

template <class C, unsigned N, unsigned P0, unsigned P1, class Alloc>
class FixedString {
    template <class, class> friend class bnet::Callback;

public:
    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
    }

private:
    void Append(const C* text, uint64_t length);

    uint64_t m_reserved;
    uint64_t m_length;
    C m_buffer[N];
};

} // namespace _detail
} // namespace _impl

struct BNetErrorResult {
    uint64_t code;
    uint64_t reserved;
    uint64_t length;
    char text[0x100];
};

struct EmptyStatus {};

template <class T, class Status>
class Callback {
public:
    template <class U>
    void SetData(U&& result)
    {
        m_hasData = true;
        m_code = result.code;
        m_text.Clear();
        m_text.Append(result.text, result.length);
        result.length = 0;
        result.text[0] = 0;
    }

private:
    uint64_t m_owner;
    uint64_t m_userData;
    bool m_hasData;
    uint64_t m_code;
    _impl::_detail::FixedString<char, 0x100, 0, 0, _impl::StdAllocator<char> > m_text;
};

} // namespace bnet

template void bnet::Callback<bnet::BNetErrorResult, bnet::EmptyStatus>::SetData<bnet::BNetErrorResult>(bnet::BNetErrorResult&&);
}   // namespace f4m_1425eeca0

// @f4 0x1425eecf0
namespace f4m_1425eecf0 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425eecf0 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425eecf0;

Owner FUN_1425eecf0(Owner&& source, Deleter newDeleter) {
    Payload* object = source.Release();
    Owner result;
    result.Reset(object, newDeleter);
    return result;
}
}   // namespace f4m_1425eecf0

// @f4 0x1425eed20
namespace f4m_1425eed20 {
struct Request1425eed20;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425eecf0(Request1425eed20* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425eed20 {
    Request1425eed20* FUN_1425eed20(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request1425eed20* Request1425eed20::FUN_1425eed20(void* name, void* unused, void* context)
{
    FUN_1425eecf0(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_1425eed20

// @f4 0x1425eed50
namespace f4m_1425eed50 {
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

UniquePtr<void> FUN_1425eed50(UniquePtr<void>&& ptr, void (*newDeleter)(void*)) {
    UniquePtr<void> tmp(ptr.Release(), newDeleter);
    UniquePtr<void> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_1425eed50

// @f4 0x1425eed80
namespace f4m_1425eed80 {
struct Request1425eed80;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425eed50(Request1425eed80* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425eed80 {
    Request1425eed80* FUN_1425eed80(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request1425eed80* Request1425eed80::FUN_1425eed80(void* name, void* unused, void* context)
{
    FUN_1425eed50(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_1425eed80

// @f4 0x1425eedb0
namespace f4m_1425eedb0 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1425eedb0 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1425eedb0;

Owner FUN_1425eedb0(Owner&& source, Deleter newDeleter) {
    Payload* object = source.Release();
    Owner result;
    result.Reset(object, newDeleter);
    return result;
}
}   // namespace f4m_1425eedb0

// @f4 0x1425eede0
namespace f4m_1425eede0 {
struct Request1425eede0;
// The completion callback.
void FUN_1425aeeb0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1425eedb0(Request1425eede0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1425eede0 {
    Request1425eede0* FUN_1425eede0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425aeeb0 as its callback.
Request1425eede0* Request1425eede0::FUN_1425eede0(void* name, void* unused, void* context)
{
    FUN_1425eedb0(this, name, FUN_1425aeeb0, context, 0);
    return this;
}
}   // namespace f4m_1425eede0

// @f4 0x1425eee10
namespace f4m_1425eee10 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *FUN_1425eee10(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_1425eee10

// @f4 0x1425eee50
namespace f4m_1425eee50 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *MoveRange(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_1425eee50

// @f4 0x1425eee90
namespace f4m_1425eee90 {
extern void* (*DAT_142c17928)(void* destination, const void* source, uint64_t count);

uint64_t* FUN_1425eee90(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    uint64_t count = sourceEnd - sourceBegin;
    DAT_142c17928(destination, sourceBegin, count * sizeof(uint64_t));
    return destination + count;
}
}   // namespace f4m_1425eee90

// @f4 0x1425eeed0
namespace f4m_1425eeed0 {
extern void* (*DAT_142c17928)(void* destination, const void* source, uint64_t count);

uint64_t* FUN_1425eeed0(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    uint64_t count = sourceEnd - sourceBegin;
    DAT_142c17928(destination, sourceBegin, count * sizeof(uint64_t));
    return destination + count;
}
}   // namespace f4m_1425eeed0

// @f4 0x1425eef10
namespace f4m_1425eef10 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425eef10(Element_1425af1e0* begin, Element_1425af1e0* end)
{
    if (begin == end) {
        return;
    }
    Element_1425af1e0* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_1425eef10

// @f4 0x1425eef60
namespace f4m_1425eef60 {
struct Element_1425af1e0 {
    void* ptr;
    void (*fn)(void*);
};

extern "C" void FUN_1425eef60(Element_1425af1e0* begin, Element_1425af1e0* end)
{
    if (begin == end) {
        return;
    }
    Element_1425af1e0* it = begin;
    do {
        if (it != nullptr) {
            void (*fn)(void*) = it->fn;
            if (fn != nullptr) {
                fn(it->ptr);
            }
            it->ptr = nullptr;
        }
        ++it;
    } while (it != end);
}
}   // namespace f4m_1425eef60
