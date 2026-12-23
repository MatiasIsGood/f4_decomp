// src/f4staging/f4blk_142660000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>

// @f4 0x1426600a0
namespace f4m_1426600a0 {
void FUN_1426600a0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426600a0

// @f4 0x1426600b0
namespace f4m_1426600b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426600b0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426600b0

// @f4 0x1426600c0
namespace f4m_1426600c0 {
struct Object_1426600c0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426600c0(const Object_1426600c0* object)
{
    return object->value;
}
}   // namespace f4m_1426600c0

// @f4 0x1426600d0
namespace f4m_1426600d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426600d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426600d0

// @f4 0x142660110
namespace f4m_142660110 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142660110(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142660110

// @f4 0x1426601a0
namespace f4m_1426601a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142660210(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426601a0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142660210);
}
}   // namespace f4m_1426601a0

// @f4 0x1426601e0
namespace f4m_1426601e0 {
extern void* DAT_1465a34c0;

void FUN_142660710(void* apArg1);

void FUN_1426601e0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142660710(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426601e0

// @f4 0x142660210
namespace f4m_142660210 {
extern void* DAT_1465a34c0;

void FUN_142660710(void* apArg1);

void FUN_142660210(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_142660710(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_142660210

// @f4 0x142660240
namespace f4m_142660240 {
typedef uint64_t code_t(...);


extern code_t *DAT_1465a34b8;

static __forceinline void Help_1(uint64_t * pu1)
{
    pu1[2] = 0;
    pu1[3] = 0;
}

static __forceinline void Help_2(uint64_t * pu1)
{
    *(uint8_t *)(pu1 + 0xd) = 0;
    pu1[10] = pu1[9];
}

static __forceinline void Help_3(uint64_t *& pu1)
{
    pu1[0x16] = 0;
    *(0x17 + pu1) = 0;
}

uint64_t * FUN_142660240(void)
{
  
  uint64_t *pu1;
  
  pu1 = (uint64_t *)(*DAT_1465a34b8)(0x130);
  uint64_t * ret_p2;
  if (pu1 != (uint64_t *)0x0) {
    *pu1 = 0;
    pu1[1] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        pu1_in1[2] = 0;
        pu1_in1[3u] = 0;
    }
    *(bool *)(pu1 + 4) = 0;
    pu1[1] = *pu1;
    pu1[9] = 0;
    *(10 + pu1) = 0;
    pu1[0xb] = 0;
    pu1[0xc] = 0;
    {
        uint64_t * pu1_in1 = pu1;
        *(uint8_t *)(pu1_in1 + 0xd) = 0;
        pu1_in1[10] = pu1_in1[9];
    }
    *(pu1 + 0x15) = 0;
    {
        uint64_t *& pu1_in1 = pu1;
        pu1_in1[0x16] = 0;
        *(0x17 + pu1_in1) = 0;
    }
    pu1[0x18] = 0;
    *(uint8_t *)(0x19 + pu1) = 0;
    pu1[0x16] = pu1[0x15];
    { ret_p2 = pu1; goto exit_p2; }
  }
  ret_p2 = (uint64_t *)0x0;
  exit_p2:
  return ret_p2;
}
}   // namespace f4m_142660240

// @f4 0x1426602f0
namespace f4m_1426602f0 {
struct MovePair_1426602f0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426602f0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426602f0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426602f0 pair;

    void FUN_1426602f0(MovePair_1426602f0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426602f0::FUN_1426602f0(MovePair_1426602f0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426602f0

// @f4 0x142660340
namespace f4m_142660340 {
namespace bnet {

class BaseTarget_142660340 {};
class DerivedSource_142660340 : public BaseTarget_142660340 {};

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
bnet::UniquePtr<bnet::BaseTarget_142660340> FUN_142660340(
    bnet::UniquePtr<bnet::DerivedSource_142660340>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142660340*))
{
    bnet::UniquePtr<bnet::DerivedSource_142660340> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142660340>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142660340>(static_cast<bnet::BaseTarget_142660340*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142660340

// @f4 0x142660370
namespace f4m_142660370 {
struct Request142660370;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142660340(Request142660370* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142660370 {
    Request142660370* FUN_142660370(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request142660370* Request142660370::FUN_142660370(void* name, void* unused, void* context)
{
    FUN_142660340(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_142660370

// @f4 0x1426603d0
namespace f4m_1426603d0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426603d0;
void FUN_14260e0f0(SmallVec_1426603d0* self, size_t cap);
void FUN_142610640(SmallVec_1426603d0* self, const char* const* val);

struct SmallVec_1426603d0 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_1426603d0 {
    uint8_t unk00[0x18];
    ~CbSlot_1426603d0();
};

struct CbBase_1426603d0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426603d0 Clone() const;
};

struct Member215d8_1426603d0;
void FUN_142674c80(Member215d8_1426603d0* self);
struct Member215d8_1426603d0 {
    uint8_t unk00[0x1070];
    Member215d8_1426603d0() { FUN_142674c80(this); }
    ~Member215d8_1426603d0();
};

struct HttpRequestBase_1426603d0;
void FUN_14267e320(HttpRequestBase_1426603d0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426603d0 {
    virtual ~HttpRequestBase_1426603d0();
    uint8_t unk08[0x1158];
    SmallVec_1426603d0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426603d0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142660960 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
class AccountInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426603d0 {
public:
    Member215d8_1426603d0 m_215d8;
    CbSlot_1426603d0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426603d0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426603d0& cb, bool a7)
    : HttpRequestBase_1426603d0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142660960*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426603d0

// @f4 0x1426604e0
namespace f4m_1426604e0 {
extern const void* DAT_1438ba2e8;

struct CbBase_1426603d0 {};

void FUN_14267e850(void* request);
void FUN_14267e8f0(void* request);
void FUN_14267ebd0(void* request, void* value);

namespace bnet {

class AccountInfoResult;

template <class T>
class UniquePtr;

class HttpResponseInfo;

template <class T, class U>
class Callback;

template <class T>
class HttpRequest {
public:
    HttpRequest(
        unsigned int method,
        const void* url,
        const void* host,
        unsigned int flags,
        const CbBase_1426603d0& callback,
        bool useCache);
    virtual ~HttpRequest();
};

class AccountInfoRequest
    : public HttpRequest<Callback<UniquePtr<AccountInfoResult>, HttpResponseInfo> > {
public:
    // src: RTTI 0x1426604e0
    AccountInfoRequest(
        const void* url,
        void* accountData,
        const CbBase_1426603d0& callback);
};

// src: RTTI 0x1426604e0
AccountInfoRequest::AccountInfoRequest(
    const void* url,
    void* accountData,
    const CbBase_1426603d0& callback)
    : HttpRequest<Callback<UniquePtr<AccountInfoResult>, HttpResponseInfo> >(
          1,
          url,
          DAT_1438ba2e8,
          0,
          callback,
          false) {
    FUN_14267e850(this);
    FUN_14267e8f0(this);
    FUN_14267ebd0(this, accountData);
}

} // namespace bnet
}   // namespace f4m_1426604e0

// @f4 0x1426605d0
namespace f4m_1426605d0 {
extern "C" {
    extern void* DAT_14305d288;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426605d0 {
    ~Member_1426605d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426605d0 {
    void* vftable;
    ~Base_1426605d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426605d0 : public Base_1426605d0 {
    char unk08[0x215d0];
    Member_1426605d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426605d0();
};

// src: PDB 1.10.155
HttpRequest_1426605d0::~HttpRequest_1426605d0() {
    vftable = &DAT_14305d288;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426605d0

// @f4 0x142660630
namespace f4m_142660630 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142660630(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142660630

// @f4 0x142660670
namespace f4m_142660670 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142660670(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142660670

// @f4 0x1426606b0
namespace f4m_1426606b0 {
extern "C" {
    extern void* DAT_14305d288;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426606b0 {
    ~Member_1426606b0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426606b0 {
    void* vftable;
    ~Base_1426606b0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426606b0 : public Base_1426606b0 {
    char unk08[0x215d0];
    Member_1426606b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426606b0();
};

// src: PDB 1.10.155
HttpRequest_1426606b0::~HttpRequest_1426606b0() {
    vftable = &DAT_14305d288;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426606b0

// @f4 0x142660710
namespace f4m_142660710 {
extern uint64_t (*DAT_1465a34c0)(uint64_t);

void FUN_142660710(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0xa8);
    if (!(value131 == 0)) {
        DAT_1465a34c0(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0xa8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0xb0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value541 == 0)) {
        DAT_1465a34c0(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x48) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x50) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x58) = static_cast<uint64_t>(0);
    }
    const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value811 == 0)) {
        DAT_1465a34c0(value811);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    }
}
}   // namespace f4m_142660710

// @f4 0x142660790
namespace f4m_142660790 {
struct CallbackOwnedPointer142660790 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142660790* MoveCallbackOwnedPointer_142660790(CallbackOwnedPointer142660790* destination, CallbackOwnedPointer142660790* source)
{
    const CallbackOwnedPointer142660790::Release sourceRelease = source->release;
    const CallbackOwnedPointer142660790::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142660790::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142660790

// @f4 0x142660830
namespace f4m_142660830 {
extern "C" {
    extern void* DAT_14305d288;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142660830 {
    ~Member_142660830() {
        FUN_14260c2a0(this);
    }
};

struct Base_142660830 {
    void* vftable;
    ~Base_142660830() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142660830 : public Base_142660830 {
    char unk08[0x215d0];
    Member_142660830 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142660830() {
        vftable = &DAT_14305d288;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142660830(HttpRequest_142660830* p, unsigned int flags) {
    p->~HttpRequest_142660830();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142660830

// @f4 0x1426608b0
namespace f4m_1426608b0 {
extern "C" {
    extern void* DAT_14305d288;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426608b0 {
    ~Member_1426608b0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426608b0 {
    void* vftable;
    ~Base_1426608b0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426608b0 : public Base_1426608b0 {
    char unk08[0x215d0];
    Member_1426608b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426608b0() {
        vftable = &DAT_14305d288;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426608b0(HttpRequest_1426608b0* p, unsigned int flags) {
    p->~HttpRequest_1426608b0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426608b0

// @f4 0x142660930
namespace f4m_142660930 {
void FUN_142660710(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142660930(void* apArg1, int apArg2)
{
    FUN_142660710(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142660930

// @f4 0x142660c30
namespace f4m_142660c30 {
struct Callback142660c30 {
    char pad000[0x258];
    char response[8];  // 258
};

// The shared empty response.
void* FUN_14267f480();

// Stand-in for bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::AccountInfoResult>, bnet::HttpResponseInfo>>.
struct HttpRequest142660c30 {
    char pad00000[0x22648];
    Callback142660c30* callback;  // 22648

    void* FUN_142660c30();
};

// src: RTTI - bnet::HttpRequest<...AccountInfoResult...>, virtual function slot 5: the callback's response info,
// or the shared empty one.
void* HttpRequest142660c30::FUN_142660c30()
{
    if (callback != NULL)
    {
        return callback->response;
    }
    return FUN_14267f480();
}
}   // namespace f4m_142660c30

// @f4 0x142660c50
namespace f4m_142660c50 {
extern uint8_t DAT_14305c3a0;

struct GameData {
    uint8_t unk22648[0x258];
};

void* FUN_14267f480(void* gameData, int index);

void* FUN_142660c50(GameData* gameData, int index)
{
    if (index == 0x191)
        return &DAT_14305c3a0;

    void* result = *(void**)(gameData->unk22648 + 0x22648);
    if (result != 0)
        return (char*)result + 0x258;

    return FUN_14267f480(gameData, index);
}
}   // namespace f4m_142660c50

// @f4 0x142660c80
namespace f4m_142660c80 {
// A large object that keeps its payload either in the heap block it points at or in its own inline area.
// src: reasoned name
struct BigBuffer {
    char pad00000[0x215d8];
    void* data;            // 0x215d8
    char pad215e0[8];
    void* inlineMark;      // 0x215e8
    char pad215f0[8];
    char inlineStorage[1]; // 0x215f8
};

// Returns the inline area while the object still points at the marker, otherwise the heap block.
// src: reasoned name
void* BigBuffer_GetData(BigBuffer* self)
{
    void* data = self->data;
    if (self->inlineMark == data)
        return self->inlineStorage;
    return data;
}
}   // namespace f4m_142660c80

// @f4 0x142660ca0
namespace f4m_142660ca0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142660ca0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142660ca0

// @f4 0x142660cb0
namespace f4m_142660cb0 {
// Stand-in for the object this getter reads; only the two leading pointers are known.
class Unk142660cb0 {
public:
    void* FUN_142660cb0();

    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8.
void* Unk142660cb0::FUN_142660cb0()
{
    return unk08;
}
}   // namespace f4m_142660cb0

// @f4 0x142660cc0
namespace f4m_142660cc0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142660cc0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142660cc0

// @f4 0x142660cd0
namespace f4m_142660cd0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142660cd0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142660cd0

// @f4 0x142660ce0
namespace f4m_142660ce0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142660ce0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142660ce0

// @f4 0x142660cf0
namespace f4m_142660cf0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142660cf0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142660cf0

// @f4 0x142660d00
namespace f4m_142660d00 {
void FUN_14260caf0(void* apArg1);

void FUN_142660d00(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142660d00

// @f4 0x142660d30
namespace f4m_142660d30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142660d30(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142660d30

// @f4 0x142660d40
namespace f4m_142660d40 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142660370(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142660d40(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142660370(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142660d40

// @f4 0x142660d80
namespace f4m_142660d80 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142660d80(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142660d80

// @f4 0x142660ee0
namespace f4m_142660ee0 {
void FUN_142660ee0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142660ee0

// @f4 0x142660ef0
namespace f4m_142660ef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142660ef0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142660ef0

// @f4 0x142660f00
namespace f4m_142660f00 {
struct Object_142660f00
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_142660f00(const Object_142660f00* object)
{
    return object->value;
}
}   // namespace f4m_142660f00

// @f4 0x142660f10
namespace f4m_142660f10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142660f10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142660f10

// @f4 0x142660f50
namespace f4m_142660f50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142660f50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142660f50
