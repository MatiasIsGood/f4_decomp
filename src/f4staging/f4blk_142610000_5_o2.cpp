// src/f4staging/f4blk_142610000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x142615010
namespace f4m_142615010 {
extern "C" float DAT_142c5bf74;
extern "C" float DAT_142c48d60;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" float FUN_142615010(TargetStruct* self)
{
    float val = self->unk40;
    float threshold = DAT_142c5bf74;

    if (val > threshold)
    {
        return DAT_142c48d60;
    }

    return val;
}
}   // namespace f4m_142615010

// @f4 0x142615030
namespace f4m_142615030 {
class CallbackWrapper_142615030;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackWrapper_142615030Ptr
{
public:
    ~CallbackWrapper_142615030Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackWrapper_142615030* m_ptr;
    void (*m_deleter)(CallbackWrapper_142615030*);
};

CallbackWrapper_142615030Ptr FUN_142614500(CallbackWrapper_142615030& source);
FUN_142590ef0 FUN_142614840(CallbackWrapper_142615030Ptr&& source);

// bnet::CallbackWrapper, the instance whose MakePtr is at 0x142615030.
class CallbackWrapper_142615030
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x142615030
FUN_142590ef0 CallbackWrapper_142615030::MakePtr()
{
    return FUN_142614840(FUN_142614500(*this));
}
}   // namespace f4m_142615030

// @f4 0x1426152c0
namespace f4m_1426152c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426152c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426152c0

// @f4 0x142615390
namespace f4m_142615390 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142615740(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142615390(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142615740);
}
}   // namespace f4m_142615390

// @f4 0x1426153c0
namespace f4m_1426153c0 {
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
    class ChunkedUploadFlow;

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
    typedef CallbackBind<HttpResponseCallback, ChunkedUploadFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle
{
    ~CallbackHandle();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle FUN_142615390(bnet::HttpResponseCallback* callback);

// Copies a bound ChunkedUploadFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle FUN_1426153c0(const bnet::ChunkedUploadCallback& callback)
{
    return FUN_142615390(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_1426153c0

// @f4 0x142615480
namespace f4m_142615480 {
struct UploadCallback;
struct CallbackAllocator;
struct CallbackStorage;

struct CallbackBinding
{
    UploadCallback* callback;
    void (*destroy)(UploadCallback*);
};

UploadCallback* FUN_142615870(const UploadCallback* source, const UploadCallback* prototype,
                             CallbackAllocator* allocator, CallbackStorage* storage, uint32_t flags);
CallbackBinding* FUN_142615390(CallbackBinding* binding, UploadCallback* callback);

CallbackBinding* FUN_142615480(CallbackBinding* binding, const UploadCallback* source,
                             CallbackAllocator* allocator, CallbackStorage* storage)
{
    UploadCallback* callback = FUN_142615870(source, source, allocator, storage, 0);
    FUN_142615390(binding, callback);
    return binding;
}
}   // namespace f4m_142615480

// @f4 0x1426154b0
namespace f4m_1426154b0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142615770(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426154b0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142615770);
}
}   // namespace f4m_1426154b0

// @f4 0x1426154e0
namespace f4m_1426154e0 {
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet {

class HttpResponseInfo;
class ChunkedUploadFlow;

template <class TKey, class TValue>
class Callback {
public:
    Callback(const Callback& other)
        : id(other.id),
          active(other.active),
          request(0),
          status(-1),
          body(0),
          hasBody(false),
          headers(0),
          hasHeaders(false) {}
    virtual ~Callback();

    uint64_t id;
    bool active;
    uint8_t pad11[0xf];
    void* request;
    int64_t status;
    uint64_t pad30;
    void* body;
    bool hasBody;
    uint8_t pad41[0x207];
    void* headers;
    bool hasHeaders;
    uint8_t pad251[0x1ff];
};

template <class TBase, class TOwner>
class CallbackBind : public TBase {
public:
    CallbackBind(const CallbackBind& other)
        : TBase(other), owner(other.owner), method(other.method), adjust(other.adjust) {}
    virtual ~CallbackBind();

    TOwner* owner;
    void* method;
    uint64_t adjust;
};

}

typedef bnet::CallbackBind<bnet::Callback<unsigned __int64, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> UploadCallback;

struct CallbackPtr {
    ~CallbackPtr();

    void* callback;
    void (*destroy)(void* callback);
};

CallbackPtr FUN_1426154b0(UploadCallback* callback);

// Clones a bound upload-progress callback into a new heap object and wraps it.
CallbackPtr FUN_1426154e0(const UploadCallback& source) {
    void* memory = DAT_1465a34b8(sizeof(UploadCallback));
    UploadCallback* copy = memory ? new (memory) UploadCallback(source) : 0;
    return FUN_1426154b0(copy);
}
}   // namespace f4m_1426154e0

// @f4 0x1426155a0
namespace f4m_1426155a0 {
void* FUN_1426159c0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_1426154b0(void* self, void* value);

void* FUN_1426155a0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_1426159c0(input, input, settings, extra, 0);
    FUN_1426154b0(self, value);
    return self;
}
}   // namespace f4m_1426155a0

// @f4 0x1426155d0
namespace f4m_1426155d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_1426157a0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426155d0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_1426157a0);
}
}   // namespace f4m_1426155d0

// @f4 0x142615650
namespace f4m_142615650 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142615650(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142615650

// @f4 0x142615680
namespace f4m_142615680 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142615680(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142615680

// @f4 0x1426156b0
namespace f4m_1426156b0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426156b0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426156b0

// @f4 0x1426156e0
namespace f4m_1426156e0 {
extern void* DAT_1465a34c0;

void FUN_1425e03b0(void* apArg1);

void FUN_1426156e0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1425e03b0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426156e0

// @f4 0x142615710
namespace f4m_142615710 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142615710(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142615710

// @f4 0x142615740
namespace f4m_142615740 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142615740(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142615740

// @f4 0x142615770
namespace f4m_142615770 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142615770(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142615770

// @f4 0x1426157a0
namespace f4m_1426157a0 {
extern void* DAT_1465a34c0;

void FUN_1425e03b0(void* apArg1);

void FUN_1426157a0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1425e03b0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426157a0

// @f4 0x1426157d0
namespace f4m_1426157d0 {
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
class ChunkedUploadFlow;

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

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_1426157d0(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_1426157d0

// @f4 0x142615870
namespace f4m_142615870 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143051750[];
}

struct _142615870_Sub1 {
    uint64_t m00;
    _142615870_Sub1() : m00((uint64_t)-1) {}
};

struct _142615870_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142615870_Sub2() : m00(0), m08(0) {}
};

struct _142615870_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _142615870_Sub1 s1;
    uint8_t pad28[8];
    _142615870_Sub2 s2;
    uint8_t pad40[0x200];
    _142615870_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _142615870_Base(_142615870_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _142615870_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142615870_CallbackBind : public _142615870_Base {
    _142615870_Tail tail;

    _142615870_CallbackBind(_142615870_CallbackBind& o)
        : _142615870_Base(o)
    {
        vtbl = DAT_143051750;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _142615870_CallbackBind* Clone_142615870();
};

_142615870_CallbackBind* _142615870_CallbackBind::Clone_142615870() {
    return new _142615870_CallbackBind(*this);
}
}   // namespace f4m_142615870

// @f4 0x142615920
namespace f4m_142615920 {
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
class ChunkedUploadFlow;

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

typedef bnet::CallbackBind<bnet::Callback<uint64_t, bnet::HttpResponseInfo>, bnet::ChunkedUploadFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_142615920(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_142615920

// @f4 0x1426159c0
namespace f4m_1426159c0 {
extern "C" {
    extern void* (*const DAT_1465a34b8)(size_t);
    extern const void* DAT_1430516e0;
    extern const void* DAT_143051718;
}

// src: F4 staging obj f4blk_142610000_o2; name from FUN_ address (reasoned)
namespace bnet {
namespace _1426159c0 {

struct Callback {
    const void* vtable;         // 0x00
    uint64_t    f08;            // 0x08
    uint8_t     f10;            // 0x10
    uint8_t     pad11[7];       // 0x11
    uint64_t    f18;            // 0x18
    uint64_t    f20;            // 0x20
    uint64_t    f28;            // 0x28
    uint64_t    f30;            // 0x30
    uint64_t    f38;            // 0x38
    uint8_t     f40;            // 0x40
    uint8_t     pad41[0x207];   // 0x41..0x248
    uint64_t    f248;           // 0x248
    uint8_t     f250;           // 0x250
    uint8_t     pad251[0x1ff];  // -> 0x450
    uint64_t    f450;           // 0x450
    uint64_t    f458;           // 0x458
    uint64_t    f460;           // 0x460

    Callback(const Callback& o) {
        vtable = &DAT_1430516e0;
        f08   = o.f08;
        f10   = o.f10;
        f18   = o.f18;
        f20   = o.f20;
        uint64_t* p28 = &f28; *p28 = ~(uint64_t)0;
        f38   = 0;
        f40   = 0;
        f248  = 0;
        f250  = 0;
    }
};

struct CallbackBind : Callback {
    CallbackBind(const CallbackBind& o) : Callback(o) {
        vtable = &DAT_143051718;
        f450 = o.f450;
        f458 = o.f458;
        f460 = o.f460;
    }
};

} // namespace _1426159c0
} // namespace bnet

void* FUN_1426159c0(void* src)
{
    typedef bnet::_1426159c0::CallbackBind CB;
    CB* p = new (DAT_1465a34b8(0x468)) CB(*(const CB*)src);
    return p;
}
}   // namespace f4m_1426159c0

// @f4 0x142615a80
namespace f4m_142615a80 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

namespace FUN_1426974e0 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d);
};
}

// FUN_142615a80: allocate a 0x22668-byte object from the game allocator and
// construct it in place from three arguments and the word a pointer refers to.
// src: reasoned
void* FUN_142615a80(void* a, void* b, void** c, void* d)
{
    return new (DAT_1465a34b8(0x22668)) FUN_1426974e0::Obj(a, b, *c, d);
}
}   // namespace f4m_142615a80

// @f4 0x142615b00
namespace f4m_142615b00 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// FUN_142615b00: allocate a 0x22678-byte object from the big-object allocator
// and construct it in place, forwarding six caller arguments.
// src: reasoned from the allocator call and constructor forwarding sequence.
namespace FUN_142698580 {
struct Obj {
    Obj(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h);
};
}

void* FUN_142615b00(void* p1, void* p2, void** p3, void** p4,
                    void** p5, void** p6, void** p7, void* p8)
{
    FUN_142698580::Obj* o = new (DAT_1465a34b8(0x22678))
        FUN_142698580::Obj(p1, p2, *p3, *p4, *p5, *p6, *p7, p8);
    return o;
}
}   // namespace f4m_142615b00

// @f4 0x142615bc0
namespace f4m_142615bc0 {
extern void* (*DAT_1465a34b8)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Shared { uint8_t pad[8]; volatile long refs; };
struct Derived { uint8_t pad[0x1a0]; };

// src: reasoned
class Node28 {
public:
    Derived* p;
    int a;
    unsigned long long b;
    unsigned long long c;
    Shared* s;
    Node28(Derived* p_, int a_, unsigned long long b_, unsigned long long c_, Shared* s_) : p(p_), a(a_), b(b_), c(c_), s(s_) {
        _InterlockedExchangeAdd(&s->refs, 1);
    }
    static void* operator new(size_t size) throw() { return DAT_1465a34b8(size); }
};

// src: reasoned
Node28* FUN_142615bc0(int* a, unsigned long long* b, unsigned long long* c, Derived** d, Shared** s) throw() {
    return new Node28(*d ? (Derived*)((char*)*d + 0x1a0) : 0, *a, *b, *c, *s);
}
}   // namespace f4m_142615bc0

// @f4 0x142615c50
namespace f4m_142615c50 {
extern void* (*DAT_1465a34b8)(size_t size);  // src: reasoned, allocator pointer

// src: reasoned
struct Shared { uint8_t pad[8]; volatile long refs; };
struct Derived { uint8_t pad[0x1a0]; };

// src: reasoned
class Node28 {
public:
    Derived* p;
    int a;
    unsigned long long b;
    unsigned long long c;
    Shared* s;
    Node28(Derived* p_, int a_, unsigned b_, unsigned long long c_, Shared* s_) : p(p_), a(a_), b(b_), c(c_), s(s_) {
        _InterlockedExchangeAdd(&s->refs, 1);
    }
    static void* operator new(size_t size) throw() { return DAT_1465a34b8(size); }
};

// src: reasoned
Node28* FUN_142615c50(int* a, unsigned* b, unsigned long long* c, Derived** d, Shared** s) throw() {
    return new Node28(*d ? (Derived*)((char*)*d + 0x1a0) : 0, *a, *b, *c, *s);
}
}   // namespace f4m_142615c50

// @f4 0x142615ce0
namespace f4m_142615ce0 {
extern void* (*DAT_1465a34b8)(size_t);

class Object_FUN_142697730
{
public:
    Object_FUN_142697730(void* a, void* b, void* c, void* d, void* e);

    char data[0x22668];
};

Object_FUN_142697730* FUN_142615ce0(void* a, void* b, void** c, void** d, void* e)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_142697730))) Object_FUN_142697730(a, b, *c, *d, e);
}
}   // namespace f4m_142615ce0

// @f4 0x142615d70
namespace f4m_142615d70 {
// Bethesda.net request factory: allocates a 0x22668-byte request through the bnet allocation hook and constructs it
// in place from the caller's arguments (the optional id is passed on by value). Unknown name: placeholder kept.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned name (an optional 32-bit value: the value, then whether it is set)
    template <class T>
    class Optional
    {
    public:
        Optional(const Optional& arOther) : bHasValue(arOther.bHasValue)
        {
            if (bHasValue)
                value = arOther.value;
        }

        T value;          // 00
        bool bHasValue;   // 04
    };

    // The request class this factory builds (its constructor is unbound, so it is named after its address).
    namespace FUN_142697b10
    {
        class Request
        {
        public:
            Request(void* apSession, void* apOwner, void* apContext, Optional<unsigned int> aId, void* apFirst,
                void* apSecond, void* apCallback);

            char data[0x22668];
        };
    }
    using FUN_142697b10::Request;

    Request* FUN_142615d70(void* apSession, void* apOwner, void* const& arpContext, const Optional<unsigned int>& arId,
        void* const& arpFirst, void* const& arpSecond, void* apCallback)
    {
        return new (DAT_1465a34b8(sizeof(Request)))
            Request(apSession, apOwner, arpContext, arId, arpFirst, arpSecond, apCallback);
    }
}
}   // namespace f4m_142615d70

// @f4 0x142615e30
namespace f4m_142615e30 {
// Bethesda.net request factory: allocates a 0x22668-byte request through the bnet allocation hook and constructs it
// in place from the caller's arguments (the optional id is passed on by value). Unknown name: placeholder kept.

extern void* (*DAT_1465a34b8)(unsigned __int64 size);   // bnet allocation hook

namespace bnet
{
    // src: reasoned name (an optional 32-bit value: the value, then whether it is set)
    template <class T>
    class Optional
    {
    public:
        Optional(const Optional& arOther) : bHasValue(arOther.bHasValue)
        {
            if (bHasValue)
                value = arOther.value;
        }

        T value;          // 00
        bool bHasValue;   // 04
    };

    // The request class this factory builds (its constructor is unbound, so it is named after its address).
    namespace FUN_142697b10
    {
        class Request
        {
        public:
            Request(void* apSession, void* apOwner, void* apContext, Optional<unsigned int> aId, void* apFirst,
                void* apSecond, void* apCallback);

            char data[0x22668];
        };
    }
    using FUN_142697b10::Request;

    Request* FUN_142615e30(void* apSession, void* apOwner, void* const& arpContext, const Optional<unsigned int>& arId,
        void* const& arpFirst, void* const& arpSecond, void* apCallback)
    {
        return new (DAT_1465a34b8(sizeof(Request)))
            Request(apSession, apOwner, arpContext, arId, arpFirst, arpSecond, apCallback);
    }
}
}   // namespace f4m_142615e30

// @f4 0x142615f00
namespace f4m_142615f00 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_142615f00(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        FUN_142936d38(arg1, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x68));
        return arg1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_142615f00

// @f4 0x142615f30
namespace f4m_142615f30 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142615f30 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142615f30 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142615f30 inner;         // 0x18
};

void FUN_142615f30(Outer142615f30* self, Inner142615f30* other)
{
    self->hasValue = true;

    Inner142615f30& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142615f30* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142615f30

// @f4 0x142615f80
namespace f4m_142615f80 {
namespace bnet {

class BaseTarget_142615f80 {};
class DerivedSource_142615f80 : public BaseTarget_142615f80 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142615f80> FUN_142615f80(
    bnet::UniquePtr<bnet::DerivedSource_142615f80>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142615f80*))
{
    bnet::UniquePtr<bnet::DerivedSource_142615f80> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142615f80>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142615f80>(static_cast<bnet::BaseTarget_142615f80*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142615f80

// @f4 0x142615fb0
namespace f4m_142615fb0 {
struct Request142615fb0;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142615f80(Request142615fb0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142615fb0 {
    Request142615fb0* FUN_142615fb0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request142615fb0* Request142615fb0::FUN_142615fb0(void* name, void* unused, void* context)
{
    FUN_142615f80(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_142615fb0

// @f4 0x142615fe0
namespace f4m_142615fe0 {
namespace bnet {

class BaseTarget_142615fe0 {};
class DerivedSource_142615fe0 : public BaseTarget_142615fe0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142615fe0> FUN_142615fe0(
    bnet::UniquePtr<bnet::DerivedSource_142615fe0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142615fe0*))
{
    bnet::UniquePtr<bnet::DerivedSource_142615fe0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142615fe0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142615fe0>(static_cast<bnet::BaseTarget_142615fe0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142615fe0
