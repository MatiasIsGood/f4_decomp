// src/f4staging/f4blk_142640000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14264d000
namespace f4m_14264d000 {
// FUN_14264d000: calls the function the global DAT_1465a34b8 points to with 0x470.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_14264d000()
{
    DAT_1465a34b8(0x470);
}
}   // namespace f4m_14264d000

// @f4 0x14264d010
namespace f4m_14264d010 {
// FUN_14264d010: calls the function the global DAT_1465a34b8 points to with 0x22668.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_14264d010()
{
    DAT_1465a34b8(0x22668);
}
}   // namespace f4m_14264d010

// @f4 0x14264d020
namespace f4m_14264d020 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14264d2c0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14264d020(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14264d2c0);
}
}   // namespace f4m_14264d020

// @f4 0x14264d050
namespace f4m_14264d050 {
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
    class ListLegalDocumentsFlow;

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
    typedef CallbackBind<HttpResponseCallback, ListLegalDocumentsFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_14264d050
{
    ~CallbackHandle_14264d050();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_14264d050 FUN_14264d020(bnet::HttpResponseCallback* callback);

// Copies a bound ListLegalDocumentsFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_14264d050 FUN_14264d050(const bnet::ChunkedUploadCallback& callback)
{
    return FUN_14264d020(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_14264d050

// @f4 0x14264d110
namespace f4m_14264d110 {
void* FUN_14264d3f0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14264d020(void* self, void* value);

void* FUN_14264d110(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14264d3f0(input, input, settings, extra, 0);
    FUN_14264d020(self, value);
    return self;
}
}   // namespace f4m_14264d110

// @f4 0x14264d140
namespace f4m_14264d140 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14264d2f0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14264d140(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14264d2f0);
}
}   // namespace f4m_14264d140

// @f4 0x14264d170
namespace f4m_14264d170 {
void* FUN_14264d4a0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14264d140(void* self, void* value);

void* FUN_14264d170(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14264d4a0(input, input, settings, extra, 0);
    FUN_14264d140(self, value);
    return self;
}
}   // namespace f4m_14264d170

// @f4 0x14264d1a0
namespace f4m_14264d1a0 {
void* FUN_14264d550(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14264d140(void* self, void* value);

void* FUN_14264d1a0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14264d550(input, input, settings, extra, 0);
    FUN_14264d140(self, value);
    return self;
}
}   // namespace f4m_14264d1a0

// @f4 0x14264d1d0
namespace f4m_14264d1d0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14264d320(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14264d1d0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14264d320);
}
}   // namespace f4m_14264d1d0

// @f4 0x14264d230
namespace f4m_14264d230 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14264d230(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d230

// @f4 0x14264d260
namespace f4m_14264d260 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14264d260(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d260

// @f4 0x14264d290
namespace f4m_14264d290 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14264d290(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d290

// @f4 0x14264d2c0
namespace f4m_14264d2c0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14264d2c0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d2c0

// @f4 0x14264d2f0
namespace f4m_14264d2f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14264d2f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d2f0

// @f4 0x14264d320
namespace f4m_14264d320 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14264d320(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14264d320

// @f4 0x14264d350
namespace f4m_14264d350 {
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
class ListLegalDocumentsFlow;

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

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::ListLegalDocumentsFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_14264d350(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_14264d350

// @f4 0x14264d3f0
namespace f4m_14264d3f0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_143059a70[];
}

struct _14264d3f0_Sub1 {
    uint64_t m00;
    _14264d3f0_Sub1() : m00((uint64_t)-1) {}
};

struct _14264d3f0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264d3f0_Sub2() : m00(0), m08(0) {}
};

struct _14264d3f0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14264d3f0_Sub1 s1;
    uint8_t pad28[8];
    _14264d3f0_Sub2 s2;
    uint8_t pad40[0x200];
    _14264d3f0_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14264d3f0_Base(_14264d3f0_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14264d3f0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264d3f0_CallbackBind : public _14264d3f0_Base {
    _14264d3f0_Tail tail;

    _14264d3f0_CallbackBind(_14264d3f0_CallbackBind& o)
        : _14264d3f0_Base(o)
    {
        vtbl = DAT_143059a70;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14264d3f0_CallbackBind* Clone_14264d3f0();
};

_14264d3f0_CallbackBind* _14264d3f0_CallbackBind::Clone_14264d3f0() {
    return new _14264d3f0_CallbackBind(*this);
}
}   // namespace f4m_14264d3f0

// @f4 0x14264d4a0
namespace f4m_14264d4a0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143059a38[];
}

struct _14264d4a0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14264d4a0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14264d4a0_Sub1 {
    uint64_t m00;
    _14264d4a0_Sub1() : m00((uint64_t)-1) {}
};

struct _14264d4a0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264d4a0_Sub2() : m00(0), m08(0) {}
};

struct _14264d4a0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14264d4a0_Zero3 z;
    _14264d4a0_Sub1 s1;
    uint8_t pad38[8];
    _14264d4a0_Sub2 s2;
    uint8_t pad50[0x200];
    _14264d4a0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14264d4a0_Base(const _14264d4a0_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14264d4a0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264d4a0_CallbackBind : public _14264d4a0_Base {
    _14264d4a0_Tail tail;

    _14264d4a0_CallbackBind(const _14264d4a0_CallbackBind& o)
        : _14264d4a0_Base(o)
    {
        vtbl = DAT_143059a38;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14264d4a0_CallbackBind* Clone();
};

_14264d4a0_CallbackBind* _14264d4a0_CallbackBind::Clone() {
    return new _14264d4a0_CallbackBind(*this);
}
}   // namespace f4m_14264d4a0

// @f4 0x14264d550
namespace f4m_14264d550 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_143045de8[];
    extern void* DAT_143059a38[];
}

struct _14264d550_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14264d550_MovePair(_14264d550_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14264d550_Sub1 {
    uint64_t m00;
    _14264d550_Sub1() : m00((uint64_t)-1) {}
};

struct _14264d550_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14264d550_Sub2() : m00(0), m08(0) {}
};

struct _14264d550_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14264d550_MovePair mp;
    uint64_t p28;
    _14264d550_Sub1 s1;
    uint8_t pad38[8];
    _14264d550_Sub2 s2;
    uint8_t pad50[0x200];
    _14264d550_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14264d550_Base(_14264d550_Base& o)
        : vtbl(DAT_143045de8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14264d550_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14264d550_CallbackBind : public _14264d550_Base {
    _14264d550_Tail tail;

    _14264d550_CallbackBind(_14264d550_CallbackBind& o)
        : _14264d550_Base(o)
    {
        vtbl = DAT_143059a38;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14264d550_CallbackBind* MoveClone();
};

_14264d550_CallbackBind* _14264d550_CallbackBind::MoveClone() {
    return new _14264d550_CallbackBind(*this);
}
}   // namespace f4m_14264d550

// @f4 0x14264d610
namespace f4m_14264d610 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_1426bb720 { public: _FUN_1426bb720(void*,unsigned int,unsigned int,void*); };
_FUN_1426bb720* FUN_14264d610(void* first,const unsigned int& second,const unsigned int& third,void* fourth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_1426bb720(first,second,third,fourth);
}
}   // namespace f4m_14264d610

// @f4 0x14264d690
namespace f4m_14264d690 {
class Obj_FUN_1426bb900
{
public:
    Obj_FUN_1426bb900(void* a1, uint32_t a2, uint32_t a3, uint32_t a4, void* a5);
    char storage[0x22668];
};

extern void* (*DAT_1465a34b8)(size_t);

Obj_FUN_1426bb900* FUN_14264d690(void* a1, const uint32_t& a2, const uint32_t& a3, const uint32_t& a4, void* a5)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_1426bb900))) Obj_FUN_1426bb900(a1, a2, a3, a4, a5);
}
}   // namespace f4m_14264d690

// @f4 0x14264d720
namespace f4m_14264d720 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// FUN_14264d720: allocate a 0x22668-byte object and construct it in place.
// src: reasoned (twin of FUN_14264d850)
namespace FUN_1426bb800 {
struct Obj {
    Obj(void* p1, unsigned int d2, void* p3, unsigned int d4, unsigned int d5, void* p6);
};
}

void* FUN_14264d720(void* p1, int* p2, void* p3, int* p4, int* p5, void* p6)
{
    FUN_1426bb800::Obj* o = new (DAT_1465a34b8(0x22668))
        FUN_1426bb800::Obj(p1, (unsigned int)*p2, p3, (unsigned int)*p4, (unsigned int)*p5, p6);
    return o;
}
}   // namespace f4m_14264d720

// @f4 0x14264d7c0
namespace f4m_14264d7c0 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426bb9f0 { public: _FUN_1426bb9f0(void*,void*,int,int,void*); };
_FUN_1426bb9f0* FUN_14264d7c0(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_1426bb9f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_14264d7c0

// @f4 0x14264d850
namespace f4m_14264d850 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// FUN_14264d850: allocate a 0x22668-byte object and construct it in place.
// src: reasoned
namespace FUN_1426bbc00 {
struct Obj {
    Obj(void* p1, void* p2, unsigned int d3, unsigned int d4, unsigned int d5, void* p6);
};
}

void* FUN_14264d850(void* p1, void* p2, int* p3, int* p4, int* p5, void* p6)
{
    FUN_1426bbc00::Obj* o = new (DAT_1465a34b8(0x22668))
        FUN_1426bbc00::Obj(p1, p2, (unsigned int)*p3, (unsigned int)*p4, (unsigned int)*p5, p6);
    return o;
}
}   // namespace f4m_14264d850

// @f4 0x14264d8f0
namespace f4m_14264d8f0 {
typedef unsigned __int64 (*AllocateFn)(unsigned __int64 size);
extern AllocateFn DAT_1465a34b8;

inline void* operator new(size_t, void* place) { return place; }
inline void operator delete(void*, void*) {}

namespace FUN_1426bbaf0 {
struct ListRequiredLegalDocumentsRequest {
    char storage[0x22668];
    ListRequiredLegalDocumentsRequest(void* user, void* info, unsigned int language,
                                      void* format, unsigned int country,
                                      unsigned int platform, void* callback);
};
}

// bnet::_impl::Memory::New<bnet::ListRequiredLegalDocumentsRequest>  // src: PDB 1.10.155
void* FUN_14264d8f0(void* user, void* info, unsigned int* language,
                    void* format, unsigned int* country, unsigned int* platform,
                    void* callback)
{
    void* memory = (void*)DAT_1465a34b8(0x22668);
    return new (memory) FUN_1426bbaf0::ListRequiredLegalDocumentsRequest(
        user, info, *language, format, *country, *platform, callback);
}
}   // namespace f4m_14264d8f0

// @f4 0x14264d990
namespace f4m_14264d990 {
struct MovePair_14264d990 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14264d990& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14264d990 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14264d990 pair;

    void FUN_14264d990(MovePair_14264d990* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14264d990::FUN_14264d990(MovePair_14264d990* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14264d990

// @f4 0x14264d9e0
namespace f4m_14264d9e0 {
namespace bnet {

class BaseTarget_14264d9e0 {};
class DerivedSource_14264d9e0 : public BaseTarget_14264d9e0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14264d9e0> FUN_14264d9e0(
    bnet::UniquePtr<bnet::DerivedSource_14264d9e0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264d9e0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264d9e0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264d9e0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264d9e0>(static_cast<bnet::BaseTarget_14264d9e0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264d9e0

// @f4 0x14264da10
namespace f4m_14264da10 {
struct OwnedObject;
typedef void (*ObjectDeleter)(OwnedObject* object);

struct ObjectOwner
{
    OwnedObject* object;
    ObjectDeleter deleter;

    ObjectOwner* FUN_14264da10(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter);
};

void FUN_142587520(OwnedObject* object);
ObjectOwner* FUN_14264d9e0(ObjectOwner* owner, OwnedObject*& source,
    ObjectDeleter deleter, ObjectDeleter sourceDeleter, int32_t movePolicy);

ObjectOwner* ObjectOwner::FUN_14264da10(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter)
{
    FUN_14264d9e0(this, source, FUN_142587520, sourceDeleter, 0);
    return this;
}
}   // namespace f4m_14264da10

// @f4 0x14264da40
namespace f4m_14264da40 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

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

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> FUN_14264da40(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    bnet::UniquePtr<bnet::TargetObject> tmp(ptr.Release(), newDeleter);
    bnet::UniquePtr<bnet::TargetObject> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_14264da40

// @f4 0x14264da70
namespace f4m_14264da70 {
struct Request14264da70;
// The completion callback.
void FUN_1425b9260(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14264da40(Request14264da70* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14264da70 {
    Request14264da70* FUN_14264da70(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425b9260 as its callback.
Request14264da70* Request14264da70::FUN_14264da70(void* name, void* unused, void* context)
{
    FUN_14264da40(this, name, FUN_1425b9260, context, 0);
    return this;
}
}   // namespace f4m_14264da70

// @f4 0x14264daa0
namespace f4m_14264daa0 {
// src: PDB 1.10.155
namespace bnet {
class LegalDocument;
class HttpResponseInfo;
class BaseCallback {};

namespace _impl {
template <class T> class StdAllocator;
template <class T, int Capacity, int Growth, class Allocator> class FixedVector;
}

template <class T, class Info> class Callback : public BaseCallback {};

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);

    UniquePtr(T* ptr, Deleter deleter) : ptr(ptr), deleter(deleter) {}
    UniquePtr(UniquePtr&& src) : ptr(src.Release()), deleter(src.deleter) {}

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    T* Release() {
        T* result = ptr;
        ptr = 0;
        return result;
    }

private:
    T* ptr;
    Deleter deleter;
};

typedef _impl::FixedVector<LegalDocument, 5, 1, _impl::StdAllocator<LegalDocument> > Documents;
typedef Callback<UniquePtr<Documents>, HttpResponseInfo> DocumentCallback;

}

// src: PDB 1.10.155
// bnet::UniquePtr<DocumentCallback>::StaticCast<BaseCallback, DocumentCallback>
bnet::UniquePtr<bnet::BaseCallback> FUN_14264daa0(
    bnet::UniquePtr<bnet::DocumentCallback>&& src, void (*deleter)(bnet::BaseCallback*)) {
    bnet::UniquePtr<bnet::DocumentCallback> owner(static_cast<bnet::UniquePtr<bnet::DocumentCallback>&&>(src));
    return bnet::UniquePtr<bnet::BaseCallback>(owner.Release(), deleter);
}
}   // namespace f4m_14264daa0

// @f4 0x14264dad0
namespace f4m_14264dad0 {
struct Request14264dad0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14264daa0(Request14264dad0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14264dad0 {
    Request14264dad0* FUN_14264dad0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request14264dad0* Request14264dad0::FUN_14264dad0(void* name, void* unused, void* context)
{
    FUN_14264daa0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_14264dad0

// @f4 0x14264db00
namespace f4m_14264db00 {
namespace bnet {

class BaseTarget_14264db00 {};
class DerivedSource_14264db00 : public BaseTarget_14264db00 {};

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
bnet::UniquePtr<bnet::BaseTarget_14264db00> FUN_14264db00(
    bnet::UniquePtr<bnet::DerivedSource_14264db00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14264db00*))
{
    bnet::UniquePtr<bnet::DerivedSource_14264db00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14264db00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14264db00>(static_cast<bnet::BaseTarget_14264db00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14264db00

// @f4 0x14264db30
namespace f4m_14264db30 {
extern const char DAT_1425aeeb0[];
void FUN_14264db00(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14264db30(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14264db00(self, input, DAT_1425aeeb0, key, 0);
    return self;
}
}   // namespace f4m_14264db30
