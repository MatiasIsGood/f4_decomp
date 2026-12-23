// src/f4staging/f4blk_142620000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <memory>
#include <new>

// @f4 0x14262a000
namespace f4m_14262a000 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14262a000(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262a000

// @f4 0x14262a010
namespace f4m_14262a010 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14262a010(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262a010

// @f4 0x14262a020
namespace f4m_14262a020 {
extern const char* DAT_1438b80a8;
extern void (*DAT_1465a34c0)(void*);

// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
    ~TextStorage()
    {
        if (first)
            DAT_1465a34c0(first);
    }
};

// bnet::_impl::FixedString<1024, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425bdb50
{
public:
    FUN_1425bdb50(const char* text) : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
        FUN_1425bf9a0(text);
    }
    ~FUN_1425bdb50();

    // Appends text.
    void FUN_1425bf9a0(const char* text);

    TextStorage storage;
    uint64_t length;
    char local[1024];
};
typedef FUN_1425bdb50 FixedString1024;

namespace bnet
{
class UgcContentRequest
{
private:
    static FixedString1024 GetQuery(const char* contentId);
};
}

// src: PDB 1.10.155 0x14262a020
FixedString1024 bnet::UgcContentRequest::GetQuery(const char* contentId)
{
    FixedString1024 query(DAT_1438b80a8);
    query.FUN_1425bf9a0(contentId);
    return query;
}
}   // namespace f4m_14262a020

// @f4 0x14262a090
namespace f4m_14262a090 {
// Virtual slot 1 of bnet::UgcContentRequest / bnet::HttpRequest<...> (src: RTTI).
// Returns the request's response value stored at offset 0x22660.
struct UgcContentRequestData
{
    char reserved[0x22660];
    __int64 responseValue;
};

__int64 FUN_14262a090(UgcContentRequestData* self)
{
    return self->responseValue;
}
}   // namespace f4m_14262a090

// @f4 0x14262a0a0
namespace f4m_14262a0a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14262a0a0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14262a0a0

// @f4 0x14262a0b0
namespace f4m_14262a0b0 {
struct Cls_14262a0b0 {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint64_t unk18;
    uint8_t unk20;
};

extern "C" void FUN_14262a0b0(Cls_14262a0b0* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* v = self->unk00;
    self->unk08 = v;
}
}   // namespace f4m_14262a0b0

// @f4 0x14262a0d0
namespace f4m_14262a0d0 {
void FUN_14260caf0(void* apArg1);

void FUN_14262a0d0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14262a0d0

// @f4 0x14262a100
namespace f4m_14262a100 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14262a100(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14262a100

// @f4 0x14262a110
namespace f4m_14262a110 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426292e0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14262a110(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426292e0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14262a110

// @f4 0x14262a150
namespace f4m_14262a150 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14262a150(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14262a150

// @f4 0x14262a2b0
namespace f4m_14262a2b0 {
void FUN_14262a2b0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262a2b0

// @f4 0x14262a2c0
namespace f4m_14262a2c0 {
void* __cdecl FUN_1425fc200(void* destination, const void* source);

struct HttpRequestHolder {
    __int64 unk0;
    __int64 unk8;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 payload;
};

// src: reasoned forwarder to the payload copy at 0x1425fc200
void* __cdecl ForwardHttpRequestPayload(HttpRequestHolder* holder, const void* source)
{
    return FUN_1425fc200(&holder->payload, source);
}
}   // namespace f4m_14262a2c0

// @f4 0x14262a2d0
namespace f4m_14262a2d0 {
__int64 FUN_14262a2d0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14262a2d0

// @f4 0x14262a2e0
namespace f4m_14262a2e0 {
// FUN_14262a2e0: calls the function the global DAT_1465a34b8 points to with 0x230.
// src: reasoned (name unknown)
extern void (*DAT_1465a34b8)(uint32_t a_value);

void FUN_14262a2e0()
{
    DAT_1465a34b8(0x230);
}
}   // namespace f4m_14262a2e0

// @f4 0x14262a2f0
namespace f4m_14262a2f0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14262a360(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14262a2f0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14262a360);
}
}   // namespace f4m_14262a2f0

// @f4 0x14262a330
namespace f4m_14262a330 {
extern void* DAT_1465a34c0;

void FUN_14262a8b0(void* apArg1);

void FUN_14262a330(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14262a8b0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14262a330

// @f4 0x14262a360
namespace f4m_14262a360 {
extern void* DAT_1465a34c0;

void FUN_14262a8b0(void* apArg1);

void FUN_14262a360(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_14262a8b0(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_14262a360

// @f4 0x14262a390
namespace f4m_14262a390 {
extern void* (*DAT_1465a34b8)(int);

void FUN_14262a6a0(void*);

void FUN_14262a390()
{
    void* result = DAT_1465a34b8(560);
    if (result != 0) {
        FUN_14262a6a0(result);
    }
}
}   // namespace f4m_14262a390

// @f4 0x14262a3d0
namespace f4m_14262a3d0 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner14262a3d0 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer14262a3d0 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner14262a3d0 inner;         // 0x18
};

void FUN_14262a3d0(Outer14262a3d0* self, Inner14262a3d0* other)
{
    self->hasValue = true;

    Inner14262a3d0& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner14262a3d0* src = other;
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
}   // namespace f4m_14262a3d0

// @f4 0x14262a420
namespace f4m_14262a420 {
namespace bnet {

class BaseTarget_14262a420 {};
class DerivedSource_14262a420 : public BaseTarget_14262a420 {};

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
bnet::UniquePtr<bnet::BaseTarget_14262a420> FUN_14262a420(
    bnet::UniquePtr<bnet::DerivedSource_14262a420>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262a420*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262a420> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262a420>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262a420>(static_cast<bnet::BaseTarget_14262a420*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262a420

// @f4 0x14262a450
namespace f4m_14262a450 {
struct Request14262a450;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14262a420(Request14262a450* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14262a450 {
    Request14262a450* FUN_14262a450(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request14262a450* Request14262a450::FUN_14262a450(void* name, void* unused, void* context)
{
    FUN_14262a420(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_14262a450

// @f4 0x14262a4b0
namespace f4m_14262a4b0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14262a4b0;
void FUN_14260e0f0(SmallVec_14262a4b0* self, size_t cap);
void FUN_142610640(SmallVec_14262a4b0* self, const char* const* val);

struct SmallVec_14262a4b0 {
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

struct CbSlot_14262a4b0 {
    uint8_t unk00[0x18];
    ~CbSlot_14262a4b0();
};

struct CbBase_14262a4b0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262a4b0 Clone() const;
};

struct Member215d8_14262a4b0;
void FUN_142674c80(Member215d8_14262a4b0* self);
struct Member215d8_14262a4b0 {
    uint8_t unk00[0x1070];
    Member215d8_14262a4b0() { FUN_142674c80(this); }
    ~Member215d8_14262a4b0();
};

struct HttpRequestBase_14262a4b0;
void FUN_14267e320(HttpRequestBase_14262a4b0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262a4b0 {
    virtual ~HttpRequestBase_14262a4b0();
    uint8_t unk08[0x1158];
    SmallVec_14262a4b0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262a4b0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262ab10 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcUploadDetails;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262a4b0 {
public:
    Member215d8_14262a4b0 m_215d8;
    CbSlot_14262a4b0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262a4b0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcUploadDetails>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262a4b0& cb, bool a7)
    : HttpRequestBase_14262a4b0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262ab10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14262a4b0

// @f4 0x14262a6a0
namespace f4m_14262a6a0 {
struct Pool_14262a6a0 {
    uint64_t data;
    uint64_t cursor;
    uint64_t end;
    uint64_t limit;
    uint8_t flag;
    void Init() throw() { uint64_t* d = &data; *d = 0; cursor = 0; end = 0; limit = 0; flag = 0; cursor = *d; }
};

struct Obj_14262a6a0 {
    uint32_t kind;                  // 0x00
    char pad04[4];
    Pool_14262a6a0 pool0;           // 0x08
    char pad30[0x50 - 0x30];
    uint64_t f50;                   // 0x50
    uint64_t f58;                   // 0x58
    Pool_14262a6a0 pool1;           // 0x60
    char pad88[0xc8 - 0x88];
    Pool_14262a6a0 pool2;           // 0xc8
    char padF0[0x1e8 - 0xf0];
    uint64_t f1e8;
    uint64_t f1f0;
    uint64_t f1f8;
    Pool_14262a6a0 pool3;           // 0x200
};

extern "C" Obj_14262a6a0* FUN_14262a6a0(Obj_14262a6a0* self)
{
    self->kind = 0x17;
    self->pool0.Init();
    self->f50 = 0;
    self->f58 = 0;
    self->pool1.Init();
    self->pool2.Init();
    self->f1e8 = 0;
    self->f1f0 = 0;
    self->f1f8 = 0x1000000000000ULL;
    self->pool3.Init();
    return self;
}
}   // namespace f4m_14262a6a0

// @f4 0x14262a770
namespace f4m_14262a770 {
extern "C" {
    extern void* DAT_143053e58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262a770 {
    ~Member_14262a770() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262a770 {
    void* vftable;
    ~Base_14262a770() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262a770 : public Base_14262a770 {
    char unk08[0x215d0];
    Member_14262a770 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262a770();
};

// src: PDB 1.10.155
HttpRequest_14262a770::~HttpRequest_14262a770() {
    vftable = &DAT_143053e58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262a770

// @f4 0x14262a7d0
namespace f4m_14262a7d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14262a7d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262a7d0

// @f4 0x14262a810
namespace f4m_14262a810 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14262a810(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262a810

// @f4 0x14262a850
namespace f4m_14262a850 {
extern "C" {
    extern void* DAT_143053e58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262a850 {
    ~Member_14262a850() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262a850 {
    void* vftable;
    ~Base_14262a850() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262a850 : public Base_14262a850 {
    char unk08[0x215d0];
    Member_14262a850 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262a850();
};

// src: PDB 1.10.155
HttpRequest_14262a850::~HttpRequest_14262a850() {
    vftable = &DAT_143053e58;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262a850

// @f4 0x14262a8b0
namespace f4m_14262a8b0 {
typedef void (*deleter_t)(void*);
extern deleter_t DAT_1465a34c0;

struct UgcUploadDetails // src: PDB 1.10.155
{
    char pad_0[8];
    void* field_8;
    char pad_10[0x50];
    void* field_60;
    char pad_68[0x60];
    void* field_c8;
    char pad_d0[0x130];
    void* field_200;
};

void FUN_14262a8b0(UgcUploadDetails* thisPtr) // src: PDB 1.10.155 bnet::UgcUploadDetails::~UgcUploadDetails
{
    void* ptr = thisPtr->field_200;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_200 = 0;
        *(void**)((char*)thisPtr + 0x208) = 0;
        *(void**)((char*)thisPtr + 0x210) = 0;
    }
    ptr = thisPtr->field_c8;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_c8 = 0;
        *(void**)((char*)thisPtr + 0xd0) = 0;
        *(void**)((char*)thisPtr + 0xd8) = 0;
    }
    ptr = thisPtr->field_60;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_60 = 0;
        *(void**)((char*)thisPtr + 0x68) = 0;
        *(void**)((char*)thisPtr + 0x70) = 0;
    }
    ptr = thisPtr->field_8;
    if (ptr)
    {
        DAT_1465a34c0(ptr);
        thisPtr->field_8 = 0;
        *(void**)((char*)thisPtr + 0x10) = 0;
        *(void**)((char*)thisPtr + 0x18) = 0;
    }
}
}   // namespace f4m_14262a8b0

// @f4 0x14262a950
namespace f4m_14262a950 {
struct CallbackOwnedPointer14262a950 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14262a950* MoveCallbackOwnedPointer_14262a950(CallbackOwnedPointer14262a950* destination, CallbackOwnedPointer14262a950* source)
{
    const CallbackOwnedPointer14262a950::Release sourceRelease = source->release;
    const CallbackOwnedPointer14262a950::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14262a950::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14262a950

// @f4 0x14262a9e0
namespace f4m_14262a9e0 {
extern "C" {
    extern void* DAT_143053e58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262a9e0 {
    ~Member_14262a9e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262a9e0 {
    void* vftable;
    ~Base_14262a9e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262a9e0 : public Base_14262a9e0 {
    char unk08[0x215d0];
    Member_14262a9e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262a9e0() {
        vftable = &DAT_143053e58;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262a9e0(HttpRequest_14262a9e0* p, unsigned int flags) {
    p->~HttpRequest_14262a9e0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262a9e0

// @f4 0x14262aa60
namespace f4m_14262aa60 {
extern "C" {
    extern void* DAT_143053e58;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262aa60 {
    ~Member_14262aa60() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262aa60 {
    void* vftable;
    ~Base_14262aa60() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262aa60 : public Base_14262aa60 {
    char unk08[0x215d0];
    Member_14262aa60 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262aa60() {
        vftable = &DAT_143053e58;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262aa60(HttpRequest_14262aa60* p, unsigned int flags) {
    p->~HttpRequest_14262aa60();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262aa60

// @f4 0x14262aae0
namespace f4m_14262aae0 {
void FUN_14262a8b0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14262aae0(void* apArg1, int apArg2)
{
    FUN_14262a8b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14262aae0

// @f4 0x14262ade0
namespace f4m_14262ade0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_14262ade0();
};

void* DataContainer::FUN_14262ade0()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_14262ade0

// @f4 0x14262ae00
namespace f4m_14262ae00 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_14262ae00(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14262ae00

// @f4 0x14262ae20
namespace f4m_14262ae20 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_14262ae20(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14262ae20

// @f4 0x14262ae30
namespace f4m_14262ae30 {
// Answers the block's secondary link.
void* FUN_14262ae30(void** block)
{
    return block[1];
}
}   // namespace f4m_14262ae30

// @f4 0x14262ae40
namespace f4m_14262ae40 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_14262ae40(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14262ae40

// @f4 0x14262af70
namespace f4m_14262af70 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_14262af70(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14262af70

// @f4 0x14262af80
namespace f4m_14262af80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_14262af80(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_14262af80

// @f4 0x14262af90
namespace f4m_14262af90 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_14262af90(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_14262af90

// @f4 0x14262afa0
namespace f4m_14262afa0 {
void FUN_14260caf0(void* apArg1);

void FUN_14262afa0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_14262afa0

// @f4 0x14262afd0
namespace f4m_14262afd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_14262afd0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14262afd0

// @f4 0x14262afe0
namespace f4m_14262afe0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_14262a450(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14262afe0(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_14262a450(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14262afe0
