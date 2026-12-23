// src/f4staging/f4blk_142680000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1426850f0
namespace f4m_1426850f0 {
extern "C" {
    extern void* DAT_143067e28;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426850f0 {
    ~Member_1426850f0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426850f0 {
    void* vftable;
    ~Base_1426850f0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426850f0 : public Base_1426850f0 {
    char unk08[0x215d0];
    Member_1426850f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426850f0();
};

// src: PDB 1.10.155
HttpRequest_1426850f0::~HttpRequest_1426850f0() {
    vftable = &DAT_143067e28;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426850f0

// @f4 0x142685150
namespace f4m_142685150 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void FUN_142685150(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142685150

// @f4 0x142685180
namespace f4m_142685180 {
extern "C" {
    extern void* DAT_143067e28;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142685180 {
    ~Member_142685180() {
        FUN_14260c2a0(this);
    }
};

struct Base_142685180 {
    void* vftable;
    ~Base_142685180() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142685180 : public Base_142685180 {
    char unk08[0x215d0];
    Member_142685180 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142685180();
};

// src: PDB 1.10.155
HttpRequest_142685180::~HttpRequest_142685180() {
    vftable = &DAT_143067e28;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142685180

// @f4 0x142685200
namespace f4m_142685200 {
extern "C" {
    extern void* DAT_143067e28;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142685200 {
    ~Member_142685200() {
        FUN_14260c2a0(this);
    }
};

struct Base_142685200 {
    void* vftable;
    ~Base_142685200() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142685200 : public Base_142685200 {
    char unk08[0x215d0];
    Member_142685200 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142685200() {
        vftable = &DAT_143067e28;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142685200(HttpRequest_142685200* p, unsigned int flags) {
    p->~HttpRequest_142685200();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142685200

// @f4 0x142685280
namespace f4m_142685280 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_142685280 {
    char pad00[8];
    void* first;  // 08
    void* last;   // 10
    void* end;    // 18
};
void FUN_140003110(void* memory);

// Frees the object's block (through the function at 0x1465a34c0), freeing the object when flags bit 0 is set.
Object_142685280* FUN_142685280(Object_142685280* object, uint32_t flags)
{
    if (object->first) {
        DAT_1465a34c0(object->first);
        object->first = 0;
        object->last = 0;
        object->end = 0;
    }
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_142685280

// @f4 0x1426852d0
namespace f4m_1426852d0 {
extern "C" {
    extern void* DAT_143067e28;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426852d0 {
    ~Member_1426852d0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426852d0 {
    void* vftable;
    ~Base_1426852d0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426852d0 : public Base_1426852d0 {
    char unk08[0x215d0];
    Member_1426852d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426852d0() {
        vftable = &DAT_143067e28;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426852d0(HttpRequest_1426852d0* p, unsigned int flags) {
    p->~HttpRequest_1426852d0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426852d0

// @f4 0x142685630
namespace f4m_142685630 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
namespace VCCS
{
namespace Wallet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WalletBalanceFile
{
// src: PDB 1.10.155 0x142685630
Url BuildUrl(const char* currencyExternalId)
{
    Url url("/wallet/balance");
    FUN_1426848d0(&url, "currency_external_id", currencyExternalId);
    return url;
}
}
}
}
}
}   // namespace f4m_142685630

// @f4 0x142685770
namespace f4m_142685770 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142685770();
};

void* DataContainer::FUN_142685770()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142685770

// @f4 0x142685790
namespace f4m_142685790 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142685790(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142685790

// @f4 0x1426857b0
namespace f4m_1426857b0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426857b0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426857b0

// @f4 0x1426857c0
namespace f4m_1426857c0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426857c0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426857c0

// @f4 0x1426857d0
namespace f4m_1426857d0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426857d0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426857d0

// @f4 0x1426857e0
namespace f4m_1426857e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426857e0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426857e0

// @f4 0x1426857f0
namespace f4m_1426857f0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426857f0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426857f0

// @f4 0x142685820
namespace f4m_142685820 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142685820(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142685820

// @f4 0x142685830
namespace f4m_142685830 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142684d70(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142685830(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142684d70(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142685830

// @f4 0x142685870
namespace f4m_142685870 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142685870(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142685870

// @f4 0x1426859d0
namespace f4m_1426859d0 {
void FUN_1426859d0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426859d0

// @f4 0x1426859e0
namespace f4m_1426859e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426859e0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426859e0

// @f4 0x1426859f0
namespace f4m_1426859f0 {
struct Object_1426859f0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426859f0(const Object_1426859f0* object)
{
    return object->value;
}
}   // namespace f4m_1426859f0

// @f4 0x142685b60
namespace f4m_142685b60 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142685c10(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142685b60(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142685c10);
}
}   // namespace f4m_142685b60

// @f4 0x142685ba0
namespace f4m_142685ba0 {
extern void* DAT_1465a34c0;

typedef void (*ReleaseFn)(void*);

static inline void Free(void* p)
{
    ((ReleaseFn)DAT_1465a34c0)(p);
}

struct Resource
{
    void* value;
    ReleaseFn release;

    ~Resource()
    {
        ReleaseFn fn = release;
        if (fn != 0)
        {
            fn(value);
        }
        value = 0;
    }
};

struct Storage
{
    void* first;
    void* last;
    void* end;

    ~Storage()
    {
        void* p = first;
        if (p != 0)
        {
            Free(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct PurchaseResult
{
    Resource resource;
    Storage storage;
};

void FUN_142685ba0(PurchaseResult* result)
{
    if (result != 0)
    {
        result->~PurchaseResult();
        Free(result);
    }
}
}   // namespace f4m_142685ba0

// @f4 0x142685c10
namespace f4m_142685c10 {
extern void* DAT_1465a34c0;

typedef void (*ReleaseFn)(void*);

static inline void Free(void* p)
{
    ((ReleaseFn)DAT_1465a34c0)(p);
}

struct Resource
{
    void* value;
    ReleaseFn release;

    ~Resource()
    {
        ReleaseFn fn = release;
        if (fn != 0)
        {
            fn(value);
        }
        value = 0;
    }
};

struct Storage
{
    void* first;
    void* last;
    void* end;

    ~Storage()
    {
        void* p = first;
        if (p != 0)
        {
            Free(p);
            first = 0;
            last = 0;
            end = 0;
        }
    }
};

struct PurchaseResult
{
    Resource resource;
    Storage storage;
};

void FUN_142685c10(PurchaseResult* result)
{
    if (result != 0)
    {
        result->~PurchaseResult();
        Free(result);
    }
}
}   // namespace f4m_142685c10

// @f4 0x142685c80
namespace f4m_142685c80 {
extern "C" void* (*DAT_1465a34b8)(size_t);
inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

// Nullable pointer member.
struct RawPtr
{
    RawPtr() : p(0) {}
    void* p;
};

// Result flag block at +0x30.
struct PurchaseFlag
{
    PurchaseFlag() : set(false) {}
    bool set;
};

// bnet purchase result: 0x58-byte allocation, first 0x31 bytes initialized.
struct PurchaseResult
{
    PurchaseResult()
    {
        cur = begin;
    }
    RawPtr field00;
    RawPtr field08;
    RawPtr begin;
    RawPtr cur;
    RawPtr end;
    RawPtr cap;
    PurchaseFlag flag;
    uint8_t remainder[0x27];
};

// Allocates and constructs a purchase result through the bnet allocator.
PurchaseResult* FUN_142685c80()
{
    void* memory = DAT_1465a34b8(sizeof(PurchaseResult));
    return memory ? new (memory) PurchaseResult : 0;
}
}   // namespace f4m_142685c80

// @f4 0x142685ce0
namespace f4m_142685ce0 {
struct MovePair_142685ce0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_142685ce0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_142685ce0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_142685ce0 pair;

    void FUN_142685ce0(MovePair_142685ce0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_142685ce0::FUN_142685ce0(MovePair_142685ce0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_142685ce0

// @f4 0x142685d30
namespace f4m_142685d30 {
namespace bnet {

class BaseTarget_142685d30 {};
class DerivedSource_142685d30 : public BaseTarget_142685d30 {};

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
bnet::UniquePtr<bnet::BaseTarget_142685d30> FUN_142685d30(
    bnet::UniquePtr<bnet::DerivedSource_142685d30>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142685d30*))
{
    bnet::UniquePtr<bnet::DerivedSource_142685d30> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142685d30>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142685d30>(static_cast<bnet::BaseTarget_142685d30*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142685d30

// @f4 0x142685d60
namespace f4m_142685d60 {
extern const char DAT_1425fbb30[];
void FUN_142685d30(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142685d60(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142685d30(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142685d60

// @f4 0x142685de0
namespace f4m_142685de0 {
// HttpRequest<Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo>> vftable
extern const unsigned char DAT_1430681b8[];
// "application/json" in wide characters
extern const unsigned char DAT_143067ba0[];

// bnet::BaseHttpRequest::BaseHttpRequest(bnet::GlobalInfo&, bnet::BNetServer, char*, bnet::HttpMethod, bool)
// src: PDB 1.10.155
void FUN_14267e320(void* self, void* info, int server, char* url, int method, bool flag);
// bnet::BaseHttpRequest::~BaseHttpRequest()
// src: PDB 1.10.155
void FUN_14260c030(void* self);
// bnet::_impl::JsonBuilder::JsonBuilder()
// src: PDB 1.10.155
void FUN_142674c80(void* builder);
// bnet::_impl::JsonBuilder::~JsonBuilder()
// src: PDB 1.10.155
void FUN_14260c2a0(void* builder);
// bnet::_impl::FixedVector<wchar_t*,3,1,StdAllocator<wchar_t*>>::CopyStaticToDynamic(unsigned __int64)
// src: PDB 1.10.155
void FUN_14260e0f0(void* values, unsigned __int64 newCapacity);
// std::vector<wchar_t*,bnet::_impl::StdAllocator<wchar_t*>>::push_back(wchar_t*&)
// src: PDB 1.10.155
void FUN_142610640(void* values, wchar_t* const* value);
// bnet::HttpRequest<...>::AddUserAgentHeader(bnet::GlobalInfo&)
// src: PDB 1.10.155
void FUN_142686440(void* self, void* info);
// bnet::Callback<...>::~Callback()
// src: PDB 1.10.155
void FUN_1425d3b30(void* callback);

namespace bnet {

// bnet::GlobalInfo  // src: PDB 1.10.155
class GlobalInfo;

// bnet::_impl::FixedVector<wchar_t*,3,1,bnet::_impl::StdAllocator<wchar_t*>>  // src: PDB 1.10.155
// Keeps up to three pointers inline and switches to a heap vector beyond that.
class HeaderList
{
public:
    void push_back(wchar_t* const& value)
    {
        if (m_begin != m_end)
        {
            FUN_142610640(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        unsigned __int64 newSize = m_size + 1;
        if (newSize > 3)
        {
            FUN_14260e0f0(this, newSize);
            FUN_142610640(this, &value);
            m_size = m_end - m_begin;
            return;
        }

        wchar_t** slot = &m_staticData[newSize - 1];
        if (slot != nullptr)
            *slot = value;
        ++m_size;
    }

private:
    wchar_t** m_begin;          // 0x00  heap storage, first element
    wchar_t** m_end;            // 0x08  heap storage, last element
    wchar_t** m_endAllocated;   // 0x10  heap storage end
    unsigned __int64 m_size;    // 0x18  element count
    wchar_t* m_staticData[3];   // 0x20  inline storage
};

// bnet::_impl::JsonBuilder  // src: PDB 1.10.155
class JsonBuilder
{
public:
    JsonBuilder() { FUN_142674c80(this); }
    ~JsonBuilder() { FUN_14260c2a0(this); }

private:
    unsigned char m_builder[0x1070];
};

class CallbackSlot;

// The callback object handed to the request; it is copied into the request through its own vtable.
// bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>
// src: PDB 1.10.155
class CallbackSource
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void CopyTo(CallbackSlot& destination);   // slot 4, offset 0x20
};

// The callback pair the request keeps.  // src: reasoned
class CallbackSlot
{
public:
    ~CallbackSlot() { FUN_1425d3b30(this); }

    void* m_argument;   // 0x00
    void* m_function;   // 0x08
    void* m_owner;      // 0x10
};

// Installs the completed object's vftable at its construction point.
// src: reasoned
struct VftableInstaller
{
    explicit VftableInstaller(void* object, const unsigned char* vftable)
    {
        *(const unsigned char**)object = vftable;
    }
};

// bnet::BaseHttpRequest  // src: PDB 1.10.155
class BaseHttpRequest
{
public:
    BaseHttpRequest(GlobalInfo& info, int server, char* url, int method, bool flag)
    {
        FUN_14267e320(this, &info, server, url, method, flag);
    }
    ~BaseHttpRequest() { FUN_14260c030(this); }

    const unsigned char* m_vftable;          // 0x0000
    unsigned char m_request[0x1160 - 0x08];  // 0x0008  request state owned by the base class
    HeaderList m_headers;                    // 0x1160
    unsigned char m_transport[0x215d8 - 0x1198];   // 0x1198  transport state owned by the base class
};

// bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::VCCS::Wallet::PurchaseResult>,bnet::HttpResponseInfo>>
// src: PDB 1.10.155
class HttpRequest : public BaseHttpRequest, private VftableInstaller
{
public:
    HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback, bool flag);

    JsonBuilder m_json;          // 0x215d8
    CallbackSlot m_callback;     // 0x22648
    __int64 m_responseValue;     // 0x22660
};

// src: PDB 1.10.155
HttpRequest::HttpRequest(int server, GlobalInfo& info, char* url, int method, CallbackSource& callback,
                         bool flag)
    : BaseHttpRequest(info, server, url, method, flag)
    , VftableInstaller(this, DAT_1430681b8)
    , m_json()
    , m_callback()
{
    callback.CopyTo(m_callback);
    __nop();
    m_responseValue = 0;
    FUN_142686440(this, &info);

    m_headers.push_back(reinterpret_cast<wchar_t*>(const_cast<unsigned char*>(DAT_143067ba0)));
}

}   // namespace bnet
}   // namespace f4m_142685de0

// @f4 0x142685f00
namespace f4m_142685f00 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143067f40[];
extern unsigned char DAT_143068238[];
extern unsigned char DAT_1430682a8[];
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267ebd0(__int64, __int64);
void FUN_142685ac0(__int64, __int64, int);
void FUN_142685de0(__int64, int, __int64, __int64, int, __int64, unsigned char);

struct M0_142685f00_FUN_142686150 { __int64 d[1]; M0_142685f00_FUN_142686150(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_142685de0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_142685f00_FUN_142686150(); };
struct C_142685f00 {
    M0_142685f00_FUN_142686150 m0;
    C_142685f00(__int64 value, __int64 arg2, int value2, __int64 arg4);
};
C_142685f00::C_142685f00(__int64 value, __int64 arg2, int value2, __int64 arg4)
    : m0(10, arg2, (__int64)DAT_143067f40, 1, arg4, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143068238;
    FUN_14267e800(self);
    FUN_14267ebd0(self, value);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
    FUN_14267e8f0(self);
    FUN_142675f20(self + 136664);
    FUN_142685ac0(self + 136664, (__int64)DAT_1430682a8, (unsigned int)value2);
    FUN_142676060(self + 136664);
}
}   // namespace f4m_142685f00

// @f4 0x142685fd0
namespace f4m_142685fd0 {
extern unsigned char DAT_1430501f8[];
extern unsigned char DAT_143067f40[];
extern unsigned char DAT_143068238[];
extern unsigned char DAT_1430682a8[];
extern unsigned char DAT_1430682b8[];
void FUN_142606a30(__int64, __int64, __int64);
void FUN_142675f20(__int64);
void FUN_142676060(__int64);
void FUN_14267e800(__int64);
void FUN_14267e8d0(__int64, __int64);
void FUN_14267e8f0(__int64);
void FUN_14267ebd0(__int64, __int64);
void FUN_142685ac0(__int64, __int64, int);
void FUN_142685de0(__int64, int, __int64, __int64, int, __int64, unsigned char);

struct M0_142685fd0_FUN_142686150 { __int64 d[1]; M0_142685fd0_FUN_142686150(int p0, __int64 p1, __int64 p2, int p3, __int64 p4, unsigned char p5) { FUN_142685de0((__int64)this, p0, p1, p2, p3, p4, p5); } ~M0_142685fd0_FUN_142686150(); };
struct C_142685fd0 {
    M0_142685fd0_FUN_142686150 m0;
    C_142685fd0(__int64 value, __int64 arg2, int value2, __int64 value3, __int64 arg5);
};
C_142685fd0::C_142685fd0(__int64 value, __int64 arg2, int value2, __int64 value3, __int64 arg5)
    : m0(10, arg2, (__int64)DAT_143067f40, 1, arg5, 0)
{
    __int64 self = (__int64)this;
    *(__int64*)self = (__int64)DAT_143068238;
    FUN_14267e800(self);
    FUN_14267ebd0(self, value);
    FUN_14267e8d0(self, (__int64)DAT_1430501f8);
    FUN_14267e8f0(self);
    FUN_142675f20(self + 136664);
    FUN_142685ac0(self + 136664, (__int64)DAT_1430682a8, (unsigned int)value2);
    FUN_142606a30(self + 136664, (__int64)DAT_1430682b8, value3);
    FUN_142676060(self + 136664);
}
}   // namespace f4m_142685fd0
