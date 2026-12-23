// src/f4staging/f4blk_1426d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <intrin.h>

// @f4 0x1426dc160
namespace f4m_1426dc160 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<1800, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425df2d0
{
public:
    FUN_1425df2d0() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_1425df2d0();

    TextStorage storage;
    uint64_t length;
    char local[1800];
};
typedef FUN_1425df2d0 FixedString1800;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_1426dbd40(FixedString1800& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426dc160
template <>
FixedString1800 bnet::JsonSubString::str<FixedString1800>() const
{
    FixedString1800 result;
    FUN_1426dbd40(result);
    return result;
}
}   // namespace f4m_1426dc160

// @f4 0x1426dc1b0
namespace f4m_1426dc1b0 {
void FUN_1426dc1d0(void* apThis);

void* FUN_1426dc1b0(void* apThis)
{
	FUN_1426dc1d0(apThis);
	return apThis;
}
}   // namespace f4m_1426dc1b0

// @f4 0x1426dc1d0
namespace f4m_1426dc1d0 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

void FUN_1426bf740(void* self, const char* s, size_t n);

struct FixedString_1426dc1d0 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426dc1d0(FixedString_1426dc1d0&& other);
};

FixedString_1426dc1d0::FixedString_1426dc1d0(FixedString_1426dc1d0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_1426bf740(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426dc1d0

// @f4 0x1426dc260
namespace f4m_1426dc260 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_1426dc260;
void FUN_14260e0f0(SmallVec_1426dc260* self, size_t cap);
void FUN_142610640(SmallVec_1426dc260* self, const char* const* val);

struct SmallVec_1426dc260 {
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

struct CbSlot_1426dc260 {
    uint8_t unk00[0x18];
    ~CbSlot_1426dc260();
};

struct CbBase_1426dc260 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_1426dc260 Clone() const;
};

struct Member215d8_1426dc260;
void FUN_142674c80(Member215d8_1426dc260* self);
struct Member215d8_1426dc260 {
    uint8_t unk00[0x1070];
    Member215d8_1426dc260() { FUN_142674c80(this); }
    ~Member215d8_1426dc260();
};

struct HttpRequestBase_1426dc260;
void FUN_14267e320(HttpRequestBase_1426dc260* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_1426dc260 {
    virtual ~HttpRequestBase_1426dc260();
    uint8_t unk08[0x1158];
    SmallVec_1426dc260 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_1426dc260(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426dc6f0 { void AddUserAgentHeader(const void* globalInfo); };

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
class CdpAuthenticationResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_1426dc260 {
public:
    Member215d8_1426dc260 m_215d8;
    CbSlot_1426dc260 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dc260& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpAuthenticationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_1426dc260& cb, bool a7)
    : HttpRequestBase_1426dc260(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426dc6f0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_1426dc260

// @f4 0x1426dc370
namespace f4m_1426dc370 {
void FUN_1426dc1d0(void* apThis);

void* FUN_1426dc370(void* apThis)
{
	FUN_1426dc1d0(apThis);
	return apThis;
}
}   // namespace f4m_1426dc370

// @f4 0x1426dc390
namespace f4m_1426dc390 {
void FUN_1426dc1d0(void* apThis);

void* FUN_1426dc390(void* apThis)
{
	FUN_1426dc1d0(apThis);
	return apThis;
}
}   // namespace f4m_1426dc390

// @f4 0x1426dc3b0
namespace f4m_1426dc3b0 {
struct CbBase_1426dc260;
struct RequestBodyWriter {
    void FUN_142675f20();
    void FUN_142606a30(const char* name, const char* value);
    void FUN_142676060();
};
extern const char* DAT_1438bcbd0;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class CdpAuthenticationResult;
typedef UniquePtr<CdpAuthenticationResult> CdpAuthenticationResultCallbackValue;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<CdpAuthenticationResultCallbackValue,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_1426dc260&, bool);
    virtual ~HttpRequest();

};
typedef HttpRequest<Callback<CdpAuthenticationResultCallbackValue,HttpResponseInfo> > CdpAuthenticationResultRequestBase;
class CdpAuthenticationRequest : public CdpAuthenticationResultRequestBase {
public:
    CdpAuthenticationRequest(const void* service, const char* token, unsigned mode, const CbBase_1426dc260& callback);
private:
    unsigned char storage[0x215d8 - sizeof(CdpAuthenticationResultRequestBase)];
    RequestBodyWriter writer;
    void FUN_1426d6060(const void* service, unsigned mode);
};

// src: bnet::CdpAuthenticationRequest RTTI and the bound HTTP base constructor.
CdpAuthenticationRequest::CdpAuthenticationRequest(const void* service, const char* token, unsigned mode, const CbBase_1426dc260& callback)
    : CdpAuthenticationResultRequestBase(5, service, DAT_1438bcbd0, 1, callback, false)
{
    FUN_1426d6060(service, mode);
    writer.FUN_142675f20();
    writer.FUN_142606a30("access_token", token);
    writer.FUN_142676060();
}
}
}   // namespace f4m_1426dc3b0

// @f4 0x1426dc470
namespace f4m_1426dc470 {
void FUN_1426dc1d0(void* apThis);

void* FUN_1426dc470(void* apThis)
{
	FUN_1426dc1d0(apThis);
	return apThis;
}
}   // namespace f4m_1426dc470

// @f4 0x1426dc490
namespace f4m_1426dc490 {
extern "C" {
    extern void* DAT_143078c98;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426dc490 {
    ~Member_1426dc490() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426dc490 {
    void* vftable;
    ~Base_1426dc490() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426dc490 : public Base_1426dc490 {
    char unk08[0x215d0];
    Member_1426dc490 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426dc490();
};

// src: PDB 1.10.155
HttpRequest_1426dc490::~HttpRequest_1426dc490() {
    vftable = &DAT_143078c98;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426dc490

// @f4 0x1426dc4f0
namespace f4m_1426dc4f0 {
extern "C" {
    extern void* DAT_143078c98;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_1426dc4f0 {
    ~Member_1426dc4f0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426dc4f0 {
    void* vftable;
    ~Base_1426dc4f0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426dc4f0 : public Base_1426dc4f0 {
    char unk08[0x215d0];
    Member_1426dc4f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426dc4f0();
};

// src: PDB 1.10.155
HttpRequest_1426dc4f0::~HttpRequest_1426dc4f0() {
    vftable = &DAT_143078c98;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_1426dc4f0

// @f4 0x1426dc550
namespace f4m_1426dc550 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void FUN_1426dc550(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1426dc550

// @f4 0x1426dc5a0
namespace f4m_1426dc5a0 {
extern "C" {
    extern void* DAT_143078c98;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426dc5a0 {
    ~Member_1426dc5a0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426dc5a0 {
    void* vftable;
    ~Base_1426dc5a0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426dc5a0 : public Base_1426dc5a0 {
    char unk08[0x215d0];
    Member_1426dc5a0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426dc5a0() {
        vftable = &DAT_143078c98;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426dc5a0(HttpRequest_1426dc5a0* p, unsigned int flags) {
    p->~HttpRequest_1426dc5a0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426dc5a0

// @f4 0x1426dc620
namespace f4m_1426dc620 {
extern "C" {
    extern void* DAT_143078c98;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426dc620 {
    ~Member_1426dc620() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426dc620 {
    void* vftable;
    ~Base_1426dc620() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426dc620 : public Base_1426dc620 {
    char unk08[0x215d0];
    Member_1426dc620 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426dc620() {
        vftable = &DAT_143078c98;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426dc620(HttpRequest_1426dc620* p, unsigned int flags) {
    p->~HttpRequest_1426dc620();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426dc620

// @f4 0x1426dc6a0
namespace f4m_1426dc6a0 {
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_1426dc6a0(FUN_142622ef0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_1426dc6a0

// @f4 0x1426dc9c0
namespace f4m_1426dc9c0 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* GetData();
};

void* DataContainer::GetData()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_1426dc9c0

// @f4 0x1426dc9e0
namespace f4m_1426dc9e0 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_1426dc9e0(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_1426dc9e0

// @f4 0x1426dca00
namespace f4m_1426dca00 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_1426dca00(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_1426dca00

// @f4 0x1426dca10
namespace f4m_1426dca10 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_1426dca10(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_1426dca10

// @f4 0x1426dca20
namespace f4m_1426dca20 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_1426dca20(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1426dca20

// @f4 0x1426dca30
namespace f4m_1426dca30 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426dca30(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426dca30

// @f4 0x1426dca40
namespace f4m_1426dca40 {
void FUN_14260caf0(void* apArg1);

void FUN_1426dca40(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426dca40

// @f4 0x1426dca70
namespace f4m_1426dca70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_1426dca70(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_1426dca70

// @f4 0x1426dca80
namespace f4m_1426dca80 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1426dbf90(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_1426dca80(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_1426dbf90(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_1426dca80

// @f4 0x1426dcac0
namespace f4m_1426dcac0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_1426dcac0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_1426dcac0

// @f4 0x1426dcc20
namespace f4m_1426dcc20 {
struct Obj {
    char m_pad_0x0[0x22660];
    void* m_value;
};

void FUN_1426dcc20(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426dcc20

// @f4 0x1426dcc30
namespace f4m_1426dcc30 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426dcc30(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426dcc30

// @f4 0x1426dcc40
namespace f4m_1426dcc40 {
void FUN_1426bf740(void* apThis);

void* FUN_1426dcc40(void* apThis)
{
	FUN_1426bf740(apThis);
	return apThis;
}
}   // namespace f4m_1426dcc40

// @f4 0x1426dcc90
namespace f4m_1426dcc90 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void FUN_1426dcd00(BNetOwnedObject* object);

// src: reasoned name (bnet object pointer wrapped with its delete function)
std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> MakeBNetUniquePtr_1426dcc90(BNetOwnedObject* object)
{
    return std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)>(object, FUN_1426dcd00);
}
}   // namespace f4m_1426dcc90

// @f4 0x1426dccd0
namespace f4m_1426dccd0 {
extern void* DAT_1465a34c0;

void FUN_1425df630(void* apArg1);

void FUN_1426dccd0(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1425df630(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426dccd0

// @f4 0x1426dcd00
namespace f4m_1426dcd00 {
extern void* DAT_1465a34c0;

void FUN_1425df630(void* apArg1);

void FUN_1426dcd00(void* apArg1)
{
    if (apArg1 != 0)
    {
        FUN_1425df630(apArg1);
        typedef void (*FuncType)(void*);
        FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
        func(apArg1);
    }
}
}   // namespace f4m_1426dcd00

// @f4 0x1426dcd30
namespace f4m_1426dcd30 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_1425df270 { public: _FUN_1425df270(); };
_FUN_1425df270* FUN_1426dcd30() { return new(DAT_1465a34b8(0x10)) _FUN_1425df270; }
}   // namespace f4m_1426dcd30

// @f4 0x1426dcd80
namespace f4m_1426dcd80 {
// src: reasoned name bnet::InternalUser::_Do_enable (std::_Do_enable)

typedef struct {
    char pad[4];
    volatile long weaks;

    virtual void Destroy();
    virtual void DeleteThis();

    void IncWeak() {
        _InterlockedIncrement(&weaks);
    }

    void DecWeak() {
        if (_InterlockedDecrement(&weaks) == 0) {
            DeleteThis();
        }
    }
} RefCount;

typedef struct {
    void* ptr;
    RefCount* rep;
} WeakPtr;

void _Do_enable(void* ptr, WeakPtr* es, RefCount* refptr) {
    if (refptr) {
        refptr->IncWeak();
    }
    if (es->rep) {
        es->rep->DecWeak();
    }
    es->rep = refptr;
    es->ptr = ptr;
}
}   // namespace f4m_1426dcd80

// @f4 0x1426dce20
namespace f4m_1426dce20 {
void FUN_14264c0c0(void*, void*, void*);
void FUN_1426dcd80(void*, void*, void*);

void FUN_1426dce20(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14264c0c0(apArg1, apArg2, apArg3);
    if (apArg2 != 0)
    {
        FUN_1426dcd80(apArg2, apArg2, apArg3);
    }
}
}   // namespace f4m_1426dce20

// @f4 0x1426dce60
namespace f4m_1426dce60 {
extern void* (*DAT_1465a34b8)(size_t size);
extern void (*DAT_1465a34c0)(void* p);

struct WeakPtr;
struct RefCount;
void _Do_enable(void* apObject, WeakPtr* apWeak, RefCount* apRefCount);

namespace bnet
{
	namespace _impl
	{
		template <class T>
		class StdAllocator
		{
		public:
			typedef T value_type;
			typedef T* pointer;
			typedef const T* const_pointer;
			typedef T& reference;
			typedef const T& const_reference;
			typedef size_t size_type;
			typedef ptrdiff_t difference_type;

			template <class U>
			struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() throw() {}
			template <class U>
			StdAllocator(const StdAllocator<U>&) throw() {}

			pointer allocate(size_type n)
			{
				return static_cast<pointer>(DAT_1465a34b8(n * sizeof(T)));
			}

			void deallocate(pointer p, size_type)
			{
				DAT_1465a34c0(p);
			}

			void construct(pointer p, const T& val)
			{
				::new (static_cast<void*>(p)) T(val);
			}

			void destroy(pointer p)
			{
				p->~T();
			}

			size_type max_size() const throw()
			{
				return static_cast<size_type>(-1) / sizeof(T);
			}
		};

		template <>
		class StdAllocator<void>
		{
		public:
			typedef void value_type;
			typedef void* pointer;
			typedef const void* const_pointer;

			template <class U>
			struct rebind
			{
				typedef StdAllocator<U> other;
			};

			StdAllocator() throw() {}
			template <class U>
			StdAllocator(const StdAllocator<U>&) throw() {}
		};
	}

	struct Block64
	{
		uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
	};

	struct Block512
	{
		Block64 b0, b1, b2, b3, b4, b5, b6, b7;
	};


	class InternalUser
	{
	public:
		InternalUser();

		Block512 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
		uint64_t h0, h1, h2, h3, h4, h5;
	};
}

// std::allocate_shared<bnet::InternalUser, bnet::_impl::StdAllocator<void> > (body of the VC11 <memory> template; enable_shared_from_this hook written out)
std::shared_ptr<bnet::InternalUser> FUN_1426dce60(const bnet::_impl::StdAllocator<void>& _Al_arg)
{
	typedef std::_Ref_count_obj_alloc<bnet::InternalUser, bnet::_impl::StdAllocator<void> > _Refoa;
	bnet::_impl::StdAllocator<void>::rebind<_Refoa>::other _Alref = _Al_arg;
	_Refoa* _Rx = _Alref.allocate(1);
	try
	{
		::new (_Rx) _Refoa(_Al_arg);
	}
	catch (...)
	{
		_Alref.deallocate(_Rx, 1);
		throw;
	}
	std::shared_ptr<bnet::InternalUser> _Ret;
	bnet::InternalUser* pObj = _Rx->_Getptr();
	_Ret._Resetp0(pObj, _Rx);
	if (pObj)
		_Do_enable(pObj, (WeakPtr*)pObj, (RefCount*)_Rx);
	return (_Ret);
}
}   // namespace f4m_1426dce60
