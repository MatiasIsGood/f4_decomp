// src/f4staging/f4blk_142670000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <algorithm>

// @f4 0x14267e080
namespace f4m_14267e080 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void FUN_142594df0(void* dst, const char* src) throw(...);
    void FUN_14264bc00(void* ctx);
    uint8_t* FUN_14267d1c0(void* p) throw(...);
    size_t FUN_14259b740(const char* s);
    void FUN_14260edc0(void* dst, const char* s, size_t lenWithNull) throw(...);
    void FUN_14267f160(void* self) throw(...);
}

struct BaseSub8_14267e080 {
    uint32_t f0;
    uint8_t f4;
    uint8_t pad5[3];

    BaseSub8_14267e080(uint8_t b) : f4(b) {}
    ~BaseSub8_14267e080() throw() {
        if (f4) {
            f4 = 0;
        }
    }
};

struct FixedStr128Base_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    char buf[0x80];

    FixedStr128Base_14267e080() {
        for (int i = 0; i < 0x20; ++i) {
            reinterpret_cast<uint8_t*>(this)[i] = 0;
        }
    }
    ~FixedStr128Base_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedStr128_14267e080 {
    FixedStr128Base_14267e080 base;
    FixedStr128_14267e080(const char* s) : base() {
        base.buf[0] = 0;
        base.cur = base.ptr;
        FUN_142594df0(this, s);
    }
    ~FixedStr128_14267e080() {}
};

template <typename T>
struct Optional_14267e080 {
    uint8_t storage[sizeof(T)];
    uint8_t active;
    uint8_t pad[7];

    Optional_14267e080() : active(0) {}
    template <typename Arg>
    Optional_14267e080(const Arg& a) {
        active = 1;
        void* p = storage;
        ::new (p) T(a);
    }
    ~Optional_14267e080() {
        if (active) {
            reinterpret_cast<T*>(storage)->~T();
            active = 0;
        }
    }
};

struct Sub178_14267e080 {
    void* f0;
    void* f8;
    uint8_t f10;
    uint8_t pad11[7];

    Sub178_14267e080(void* alloc) {
        FUN_14267d1c0(this);
    }
    ~Sub178_14267e080() {
        if (f8) {
            DAT_1465a34c0(f8);
            f8 = 0;
        }
        if (f0) {
            DAT_1465a34c0(f0);
            f0 = 0;
        }
    }
};

struct FixedWStrBase_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint16_t buf[0x7d0];

    FixedWStrBase_14267e080() {
        for (int i = 0; i < 0x20; ++i) {
            reinterpret_cast<uint8_t*>(this)[i] = 0;
        }
    }
    ~FixedWStrBase_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedWStr_14267e080 : public FixedWStrBase_14267e080 {
    FixedWStr_14267e080(const char* s) : FixedWStrBase_14267e080() {
        buf[0] = 0;
        cur = ptr;
        FUN_14260edc0(this, s, FUN_14259b740(s) + 1);
    }
    ~FixedWStr_14267e080() {}
};

struct FixedVec1160_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x18];

    FixedVec1160_14267e080() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1160_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1198_14267e080 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x20400];

    FixedVec1198_14267e080() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1198_14267e080() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

namespace bnet {
struct BaseHttpRequest {
    virtual void v0() {}

    BaseSub8_14267e080 m8;
    Optional_14267e080<FixedStr128_14267e080> m10;
    uint16_t mB8;
    uint8_t padBA[6];
    Optional_14267e080<FixedStr128_14267e080> mC0;
    void* m168;
    uint8_t pad170[8];
    Sub178_14267e080 m178;
    uint64_t m190;
    uint32_t m198;
    uint32_t pad19C;
    FixedWStr_14267e080 m1A0;
    FixedVec1160_14267e080 m1160;
    FixedVec1198_14267e080 m1198;
    uint8_t m215B8;
    uint8_t pad215B9[7];
    void* m215C0;
    uint16_t m215C8;
    uint8_t pad215CA[6];
    uint64_t m215D0;

    BaseHttpRequest(void* ctx, const char* host, uint16_t port, const char* path, uint32_t flags, bool b);
};
}

// Initializes a BaseHttpRequest with an explicit host, port, path, flags, and completion flag.
// src: PC_PDB_2019 0x14267e080
bnet::BaseHttpRequest::BaseHttpRequest(
    void* ctx, const char* host, uint16_t port, const char* path, uint32_t flags, bool b)
    : m8(0),
      m10(host),
      mB8(port),
      mC0(),
      m168(0),
      m178((FUN_14264bc00(ctx), (void*)0)),
      m190(0),
      m198(flags),
      m1A0(path),
      m1160(),
      m1198(),
      m215B8(b),
      m215C0(ctx),
      m215C8(0),
      m215D0(0)
{
    FUN_14267f160(this);
}
}   // namespace f4m_14267e080

// @f4 0x14267e1f0
namespace f4m_14267e1f0 {
extern "C" {
    extern void (*DAT_1465a34c0)(void* ptr) throw();
    void* FUN_14264bb10(void* ctx);
    void FUN_14264bc00(void* ctx);
    uint8_t* FUN_14267d1c0(void* p) throw(...);
    void FUN_14267f250(void* dst, void* p, uint32_t a, const char* s) throw(...);
    void FUN_14267e4a0(void* dst, const void* arg) throw(...);
    void FUN_14267f160(void* self) throw(...);
}

struct BaseSub8_14267e1f0 {
    uint32_t f0;
    uint8_t f4;
    uint8_t pad5[3];

    BaseSub8_14267e1f0(uint32_t a, uint8_t b) : f4(b) { f0 = a; }
    ~BaseSub8_14267e1f0() throw() {
        if (f4) {
            f4 = 0;
        }
    }
};

struct OptFixedStr128_14267e1f0 {
    uint8_t storage[0xa0];
    uint8_t active;
    uint8_t padA1[7];

    OptFixedStr128_14267e1f0() : active(0) {}
    ~OptFixedStr128_14267e1f0() {
        if (active) {
            if (*reinterpret_cast<void**>(storage)) {
                DAT_1465a34c0(*reinterpret_cast<void**>(storage));
                *reinterpret_cast<void**>(storage) = 0;
                reinterpret_cast<void**>(storage)[1] = 0;
                reinterpret_cast<void**>(storage)[2] = 0;
            }
            active = 0;
        }
    }
};

struct Sub178_14267e1f0 {
    void* f0;
    void* f8;
    uint8_t f10;
    uint8_t pad11[7];

    Sub178_14267e1f0(void* alloc) {
        FUN_14267d1c0(this);
    }
    ~Sub178_14267e1f0() {
        if (f8) {
            DAT_1465a34c0(f8);
            f8 = 0;
        }
        if (f0) {
            DAT_1465a34c0(f0);
            f0 = 0;
        }
    }
};

struct FixedWStr_14267e1f0 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint16_t buf[0x7d0];

    FixedWStr_14267e1f0(int) {}
    ~FixedWStr_14267e1f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1160Base_14267e1f0 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x18];

    FixedVec1160Base_14267e1f0() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1160Base_14267e1f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

struct FixedVec1160_14267e1f0 : public FixedVec1160Base_14267e1f0 {
    FixedVec1160_14267e1f0(const void* arg) : FixedVec1160Base_14267e1f0() {
        FUN_14267e4a0(this, arg);
    }
    ~FixedVec1160_14267e1f0() {}
};

struct FixedVec1198_14267e1f0 {
    void* ptr;
    void* cur;
    void* cap;
    uint64_t len;
    uint8_t buf[0x20400];

    FixedVec1198_14267e1f0() : ptr(0), cur(0), cap(0), len(0) {}
    ~FixedVec1198_14267e1f0() {
        if (ptr) {
            DAT_1465a34c0(ptr);
            ptr = 0;
            cur = 0;
            cap = 0;
        }
    }
};

namespace bnet {
struct BaseHttpRequest {
    virtual void v0() {}

    BaseSub8_14267e1f0 m8;
    OptFixedStr128_14267e1f0 m10;
    uint16_t mB8;
    uint8_t padBA[6];
    OptFixedStr128_14267e1f0 mC0;
    void* m168;
    uint8_t pad170[8];
    Sub178_14267e1f0 m178;
    uint64_t m190;
    uint32_t m198;
    uint32_t pad19C;
    FixedWStr_14267e1f0 m1A0;
    FixedVec1160_14267e1f0 m1160;
    FixedVec1198_14267e1f0 m1198;
    uint8_t m215B8;
    uint8_t pad215B9[7];
    void* m215C0;
    uint16_t m215C8;
    uint8_t pad215CA[6];
    uint64_t m215D0;

    BaseHttpRequest(void* ctx, uint32_t method, const char* path, uint32_t flags, const void* headers, bool b);
};
}

// Initializes a BaseHttpRequest from a context, method, path, flags, header list, and completion flag.
// src: PC_PDB_2019 0x14267e1f0
bnet::BaseHttpRequest::BaseHttpRequest(
    void* ctx, uint32_t method, const char* path, uint32_t flags, const void* headers, bool b)
    : m8(method, 1),
      m10(),
      mB8(0),
      mC0(),
      m168(FUN_14264bb10(ctx)),
      m178((FUN_14264bc00(ctx), (void*)0)),
      m190(0),
      m198(flags),
      m1A0((FUN_14267f250(&m1A0, FUN_14264bb10(ctx), method, path), 0)),
      m1160(headers),
      m1198(),
      m215B8(b),
      m215C0(ctx),
      m215C8(0),
      m215D0(0)
{
    FUN_14267f160(this);
}
}   // namespace f4m_14267e1f0

// @f4 0x14267e320
namespace f4m_14267e320 {
unsigned char* InitializeFields0And8And10_14267d1c0(unsigned char* pFields);

namespace bnet
{
    class Context;  // owner passed to every request (type name is a guess)

    // Field names are inferred from construction, append and destruction.
    template<class T, size_t N> struct FixedString
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];  // Inline characters used until the string grows.

        ~FixedString();
    };

    template<class T, size_t N> struct FixedVector
    {
        T* first;
        T* last;
        T* limit;
        size_t length;
        T local[N];  // Inline elements used until the container grows.

        FixedVector() : first(0), last(0), limit(0), length(0) {}
        ~FixedVector();
    };

    template<class T> struct OptionalValue
    {
        T value;
        bool present;

        OptionalValue() : present(false) {}
        ~OptionalValue();
        OptionalValue(const T& kValue)
        {
            present = true;
            value = kValue;
        }
    };

    struct HttpHeader
    {
        FixedString<wchar_t, 48> name;
        FixedString<wchar_t, 4048> value;
    };

    // Open handles of the request; zeroed by its own out-of-line constructor.
    struct HttpConnection
    {
        void* session;
        void* connection;
        bool secure;

        HttpConnection() { InitializeFields0And8And10_14267d1c0(reinterpret_cast<unsigned char*>(this)); }
        ~HttpConnection();
    };

    // Provider of the HTTP connection; the request notifies it when it is created.
    struct ProviderRef
    {
        void* pProvider;
        uint64_t uiUnknown08;  // meaning unknown

        ProviderRef(Context* pContext);
    };

    struct HttpStringBuffer
    {
        char* first;
        char* last;
        char* limit;
        size_t length;
        char local[128];  // Inline characters used until the string grows (real fixed buffer).
    };

    class BaseHttpRequest
    {
    public:
        BaseHttpRequest(Context* pContext, unsigned uiService, const char* pPath, unsigned uiUnknown, bool bUnknown);
        virtual ~BaseHttpRequest();

        OptionalValue<unsigned> service;
        OptionalValue<HttpStringBuffer> host;
        uint16_t port;
        OptionalValue<HttpStringBuffer> uiUnknownC0;  // meaning unknown
        ProviderRef kProvider;
        HttpConnection kConnection;
        uint64_t connectionResult;
        unsigned uiUnknown198;  // meaning unknown
        FixedString<wchar_t, 2000> url;
        FixedVector<const wchar_t*, 3> acceptedTypes;
        FixedVector<HttpHeader, 16> headers;
        bool uiUnknown215B8;  // meaning unknown
        Context* context;
        bool uiUnknown215C8;  // meaning unknown
        bool uiUnknown215C9;  // meaning unknown
        int64_t deadline;
    };
}

void* FUN_14264bb10(bnet::Context* pContext);
void FUN_14264bc00(bnet::Context* pContext);
bnet::FixedString<wchar_t, 2000> FUN_14267f250(void* pProvider, unsigned uiService, const char* pPath);
void FUN_14267f160(bnet::BaseHttpRequest* pRequest);

inline bnet::ProviderRef::ProviderRef(Context* pContext) :
    pProvider(FUN_14264bb10(pContext))
{
    FUN_14264bc00(pContext);
}

// src: RTTI bnet::BaseHttpRequest (vtable ??_7BaseHttpRequest@bnet@@6B@ stored here)
bnet::BaseHttpRequest::BaseHttpRequest(Context* pContext, unsigned uiService, const char* pPath, unsigned uiUnknown, bool bUnknown) :
    service(uiService),
    port(0),
    kProvider(pContext),
    connectionResult(0),
    uiUnknown198(uiUnknown),
    url(FUN_14267f250(FUN_14264bb10(pContext), uiService, pPath)),
    uiUnknown215B8(bUnknown),
    context(pContext),
    uiUnknown215C8(false),
    uiUnknown215C9(false),
    deadline(0)
{
    FUN_14267f160(this);
}
}   // namespace f4m_14267e320

// @f4 0x14267e450
namespace f4m_14267e450 {
namespace std{__declspec(dllimport) unsigned _Random_device();}struct Object{Object* FUN_14267e450();};Object* Object::FUN_14267e450(){std::_Random_device();return this;}
}   // namespace f4m_14267e450

// @f4 0x14267e470
namespace f4m_14267e470 {
void FUN_14260d1c0(void* self);

struct WidgetData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    uint16_t unk20;
};

WidgetData* FUN_14267e470(WidgetData* self)
{
    self->unk18 = 0;
    self->unk20 = 0;
    self->unk08 = self->unk00;
    FUN_14260d1c0(self);
    return self;
}
}   // namespace f4m_14267e470

// @f4 0x14267e4a0
namespace f4m_14267e4a0 {
// Element block that lives inside the owning object.
struct InlineArray {
    void* data;           // 0x00
    void* storage;        // 0x08
    uint32_t capacity;    // 0x10
    uint32_t unused;      // 0x14
    uint64_t count;       // 0x18
    uint64_t items[1];    // 0x20
};

void FUN_14267e580(InlineArray* self, const InlineArray* src);

InlineArray* FUN_14267e4a0(InlineArray* self, const InlineArray* src)
{
    if (self->data != self->storage)
        self->storage = self->data;
    self->count = 0;
    FUN_14267e580(self, src);
    if (src->data == src->storage) {
        for (uint64_t i = 0; i < src->count; ++i)
            new (&self->items[i]) uint64_t(src->items[i]);
    }
    self->count = src->count;
    return self;
}
}   // namespace f4m_14267e4a0

// @f4 0x14267e520
namespace f4m_14267e520 {
void FUN_14260d1c0(void*);

void* FUN_14267e520(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    FUN_14260d1c0(apArg1);
    return apArg1;
}
}   // namespace f4m_14267e520

// @f4 0x14267e550
namespace f4m_14267e550 {
void FUN_14260d1c0(void*);

void* FUN_14267e550(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0x18) = nullptr;
    *(uint16_t*)((uint8_t*)apArg1 + 0x20) = 0;
    void* ptr = *(void**)apArg1;
    *(void**)((uint8_t*)apArg1 + 8) = ptr;
    FUN_14260d1c0(apArg1);
    return apArg1;
}
}   // namespace f4m_14267e550

// @f4 0x14267e580
namespace f4m_14267e580 {
// src: PDB 1.10.155
namespace bnet {
namespace _impl {
    template <class T> class StdAllocator {};
}
}

namespace std {
    template <class T, class Alloc> class vector;
}

typedef const wchar_t* StringPtr;
typedef bnet::_impl::StdAllocator<StringPtr> StringAlloc;
typedef std::vector<StringPtr, StringAlloc> StringVector;

// src: reasoned from the uninitialized copy arguments
struct CopyTag {};

extern "C" {
    extern void (*DAT_1465a34c0)(void*);
    StringPtr* FUN_14267d990(StringPtr*, StringPtr*, StringPtr*) throw(...);
    StringPtr* FUN_14267dae0(StringPtr*, StringPtr*, StringPtr*, const StringAlloc&, CopyTag) throw(...);
    void FUN_14260fa30(StringVector*);  // src: reasoned from _Tidy on copy failure
    bool FUN_14267fa60(StringVector*, size_t) throw(...);
}

// src: PDB 1.10.155
namespace std {
    template <> class vector<StringPtr, StringAlloc> {
    public:
        vector& operator=(const vector& _Right);

    private:
        StringPtr* _Myfirst;
        StringPtr* _Mylast;
        StringPtr* _Myend;

        size_t size() const { return _Mylast - _Myfirst; }
        size_t capacity() const { return _Myend - _Myfirst; }
        bool empty() const { return _Myfirst == _Mylast; }
        void clear() { _Mylast = _Myfirst; }
        StringAlloc _Getal() const { return StringAlloc(); }

    };
}

inline StringPtr* copy_impl(StringPtr* _First, StringPtr* _Last, StringPtr* _Dest) {
    ptrdiff_t _Count = _Last - _First;
    memmove(_Dest, _First, _Count * sizeof(StringPtr));
    return _Dest + _Count;
}

// src: PDB 1.10.155
StringVector& StringVector::operator=(const StringVector& _Right) {
    if (this != &_Right) {
        if (_Right.empty()) {
            clear();
        } else {
            size_t rsize = _Right.size();
            if (rsize <= size()) {
                copy_impl(_Right._Myfirst, _Right._Mylast, _Myfirst);
                _Mylast = _Myfirst + _Right.size();
            } else if (rsize <= capacity()) {
                StringPtr* _Ptr = _Right._Myfirst + size();
                FUN_14267d990(_Right._Myfirst, _Ptr, _Myfirst);
                _Mylast = FUN_14267dae0(_Ptr, _Right._Mylast, _Mylast, _Getal(), CopyTag());
            } else {
                if (_Myfirst != 0) {
                    DAT_1465a34c0(_Myfirst);
                }
                if (FUN_14267fa60(this, _Right.size())) {
                    try {
                        _Mylast = FUN_14267dae0(_Right._Myfirst, _Right._Mylast, _Myfirst, _Getal(), CopyTag());
                    } catch (...) {
                        FUN_14260fa30(this);
                        throw;
                    }
                }
            }
        }
    }
    return *this;
}
}   // namespace f4m_14267e580

// @f4 0x14267e6d0
namespace f4m_14267e6d0 {
namespace bnet {
namespace _impl {
namespace _detail {

// Callee FUN_14267ef10 logs "Appending FixedString with nullptr" with inline capacity 2000 wchar_t elements.
struct FixedStringW2000 {
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    void FUN_14267ef10(const wchar_t* data, size_t count);

    size_t Capacity() const {
        return end - begin;
    }

    size_t Length() const {
        return len;
    }

    const wchar_t* Data() const {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& operator+=(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::operator+=(const FixedStringW2000& other) {
    FUN_14267ef10(other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_14267e6d0

// @f4 0x14267e710
namespace f4m_14267e710 {
extern "C" void* FUN_14264bc40(void* self);
extern "C" void FUN_14267d660(void* self, void* a, void* b);
extern "C" float DAT_1438bb3d0;

struct Cls_14267e710 {
    uint8_t unk00[0x215c0];
    void* ptr215c0;
};

extern "C" void FUN_14267e710(Cls_14267e710* self)
{
    void* p = FUN_14264bc40(self->ptr215c0);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x1f0) != nullptr) {
        void* q = FUN_14264bc40(self->ptr215c0);
        void* arg = reinterpret_cast<uint8_t*>(q) + 0x1f8;
        FUN_14267d660(self, &DAT_1438bb3d0, &arg);
    }
}
}   // namespace f4m_14267e710

// @f4 0x14267e760
namespace f4m_14267e760 {
struct ResourceQueue;
struct ResourceEntries;
struct ResourceCommand;

struct ResourceLoader
{
    ResourceQueue* Queue() const
    {
        const size_t queueOffset = 0x215c0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ResourceQueue* const*>(storage + queueOffset);
    }

    void FUN_14267e760();
};

extern const ResourceCommand DAT_1438bb370;

bool FUN_14264bcd0(ResourceQueue* queue);
ResourceEntries* FUN_14264bab0(ResourceQueue* queue);
void FUN_14267d660(ResourceLoader* loader, const ResourceCommand& command, ResourceEntries* const& entries);

void ResourceLoader::FUN_14267e760()
{
    if (FUN_14264bcd0(Queue()))
    {
        ResourceEntries* entries = FUN_14264bab0(Queue());
        FUN_14267d660(this, DAT_1438bb370, entries);
    }
}
}   // namespace f4m_14267e760

// @f4 0x14267e7b0
namespace f4m_14267e7b0 {
extern "C" int FUN_1425de000(void* self);
extern "C" void* FUN_142596fb0(int id);
extern "C" void FUN_14267d500(void* self, void* key, void** value);
extern "C" char DAT_1438bb390;

extern "C" void FUN_14267e7b0(void* self)
{
    int id = FUN_1425de000(self);
    void* name;
    if (id == 3) {
        name = const_cast<char*>("Windows");
    } else if (id == 5) {
        name = const_cast<char*>("Linux");
    } else {
        name = FUN_142596fb0(id);
    }
    void* value = name;
    FUN_14267d500(self, &DAT_1438bb390, &value);
}
}   // namespace f4m_14267e7b0

// @f4 0x14267e800
namespace f4m_14267e800 {
struct ResourceQueue;
struct ResourceEntries;
struct ResourceCommand;

struct ResourceLoader
{
    ResourceQueue* Queue() const
    {
        const size_t queueOffset = 0x215c0;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ResourceQueue* const*>(storage + queueOffset);
    }

    void FUN_14267e800();
};

extern const ResourceCommand DAT_1438bb368;

bool FUN_14264bcb0(ResourceQueue* queue);
ResourceEntries* FUN_14264baa0(ResourceQueue* queue);
void FUN_14267d660(ResourceLoader* loader, const ResourceCommand& command, ResourceEntries* const& entries);

void ResourceLoader::FUN_14267e800()
{
    if (FUN_14264bcb0(Queue()))
    {
        ResourceEntries* entries = FUN_14264baa0(Queue());
        FUN_14267d660(this, DAT_1438bb368, entries);
    }
}
}   // namespace f4m_14267e800

// @f4 0x14267e850
namespace f4m_14267e850 {
// Callee declarations by address (provenance: pack callee list).
extern "C" {
bool FUN_14264bcb0(void* obj);
uint64_t FUN_14264baa0(void* obj);
bool FUN_14264bcd0(void* obj);
uint64_t FUN_14264bab0(void* obj);
void FUN_14267d660(void* self, const void* data, void* value);
}

extern char DAT_1438bb368;
extern char DAT_1438bb370;

struct Inner;

struct Outer {
    char pad[0x215c0];
    Inner* ptr;
};

// FUN_14267e850: reports two state changes on the object at offset 0x215c0.
void FUN_14267e850(Outer* self)
{
    if (FUN_14264bcb0(self->ptr))
    {
        uint64_t value = FUN_14264baa0(self->ptr);
        FUN_14267d660(self, &DAT_1438bb368, &value);
    }
    if (FUN_14264bcd0(self->ptr))
    {
        uint64_t value = FUN_14264bab0(self->ptr);
        FUN_14267d660(self, &DAT_1438bb370, &value);
    }
}
}   // namespace f4m_14267e850

// @f4 0x14267e8d0
namespace f4m_14267e8d0 {
void FUN_14267d500(void* object, const char* format, void** destination);

extern char DAT_1438bb3b0[];

void FUN_14267e8d0(void* object, void* destination)
{
    FUN_14267d500(object, DAT_1438bb3b0, &destination);
}
}   // namespace f4m_14267e8d0

// @f4 0x14267e8f0
namespace f4m_14267e8f0 {
extern "C" void* FUN_14264bba0(void* self);
extern "C" void FUN_14267d7c0(void* self, void* a, void* b);
extern "C" float DAT_1438bb388;

extern "C" void FUN_14267e8f0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* r = FUN_14264bba0(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t local = reinterpret_cast<uint64_t>(r);
    FUN_14267d7c0(self, &DAT_1438bb388, &local);
}
}   // namespace f4m_14267e8f0

// @f4 0x14267e930
namespace f4m_14267e930 {
void FUN_14267d500(void* object, const char* format, void** destination);

extern char DAT_1438bb3b8[];

void FUN_14267e930(void* object, void* destination)
{
    FUN_14267d500(object, DAT_1438bb3b8, &destination);
}
}   // namespace f4m_14267e930

// @f4 0x14267e950
namespace f4m_14267e950 {
extern "C" uint32_t FUN_14264bbd0(void* self);
extern "C" uint64_t FUN_1425acaf0(uint32_t value);
extern "C" void FUN_14267d660(void* self, float* value, uint64_t* out);
extern "C" float DAT_1438bb398;

extern "C" void FUN_14267e950(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t r = FUN_14264bbd0(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t v = FUN_1425acaf0(r);
    uint64_t out = v;
    FUN_14267d660(self, &DAT_1438bb398, &out);
}
}   // namespace f4m_14267e950

// @f4 0x14267e990
namespace f4m_14267e990 {
void FUN_14267d500(void* object, const char* format, void** destination);

extern char DAT_1438bb390[];

void FUN_14267e990(void* object, void* destination)
{
    FUN_14267d500(object, DAT_1438bb390, &destination);
}
}   // namespace f4m_14267e990

// @f4 0x14267e9b0
namespace f4m_14267e9b0 {
extern "C" uint32_t FUN_1425de000(void* self);
extern "C" void* FUN_142596fb0(uint32_t id);
extern "C" void FUN_14267d660(void* self, void* a, void** b);
extern "C" float DAT_1438bb390;

extern "C" void FUN_14267e9b0(void* self)
{
    uint32_t id = FUN_1425de000(self);
    void* p = FUN_142596fb0(id);
    void* local = p;
    FUN_14267d660(self, &DAT_1438bb390, &local);
}
}   // namespace f4m_14267e9b0

// @f4 0x14267e9f0
namespace f4m_14267e9f0 {
extern "C" void* FUN_14264bc50(void* self);
extern "C" void FUN_14267d500(void* self, void* name, void** value);
extern "C" float DAT_1438bb3a8;

struct Cls_14267e9f0 {
    uint8_t unk00[0x215c0];
    void* ptr215c0;
};

extern "C" void FUN_14267e9f0(Cls_14267e9f0* self)
{
    void* result = FUN_14264bc50(self->ptr215c0);
    if (result != nullptr && *static_cast<uint8_t*>(result) != 0) {
        FUN_14267d500(self, &DAT_1438bb3a8, &result);
    }
}
}   // namespace f4m_14267e9f0

// @f4 0x14267eae0
namespace f4m_14267eae0 {
struct Platform_14267eae0
{
    void FUN_14267eae0();
};

int FUN_1425de000(Platform_14267eae0* self);
void FUN_14267d660(Platform_14267eae0* self, void* key, const char** name);
extern char DAT_1438bb390;

void Platform_14267eae0::FUN_14267eae0()
{
    const char* name;
    switch (FUN_1425de000(this))
    {
    case 0:
        name = "GOOGLEPLAY";
        break;
    case 1:
        name = "XBOXLIVE";
        break;
    case 2:
        name = "PLAYSTATIONNETWORK";
        break;
    case 4:
        name = "APPLEGAMECENTER";
        break;
    case 7:
        name = "NINTENDONETWORK";
        break;
    default:
        name = "BNET";
        break;
    }
    FUN_14267d660(this, &DAT_1438bb390, &name);
}
}   // namespace f4m_14267eae0

// @f4 0x14267eb60
namespace f4m_14267eb60 {
extern const char* DAT_1438bb380;
extern const char DAT_143067610[];

// Dynamic heap buffer backing a bnet FixedString when capacity is non-zero.
struct FixedStringHeap
{
    char* first;
    char* last;
    char* end;

    size_t Capacity() const
    {
        return static_cast<size_t>(end - first);
    }
};

// Small-buffer-optimized string storing inline text when heap capacity is zero.
struct FixedString
{
    FixedStringHeap heap;
    size_t length;
    char inlineBuffer[0x450];

    const char* CStr() const
    {
        if (heap.Capacity() != 0)
        {
            return heap.first;
        }
        return inlineBuffer;
    }
};

// Serializable record carrying a status code and an embedded message string.
struct ResponseRecord
{
    uint8_t header[0x100];
    FixedString message;
    int32_t statusCode;
};

// Streaming writer interface used to emit serialized response fields.
class ResponseWriter
{
public:
    virtual void Reset();
    virtual void BeginObject();
    virtual void EndObject();
    virtual void BeginArray();
    virtual void EndArray();
    virtual void WriteKey(const char* key);
    virtual void WriteString(const char* value);
    virtual void WriteInt(int32_t value);
    virtual void WriteUInt(uint32_t value);
    virtual void WriteInt64(int64_t value);
    virtual void WriteUInt64(uint64_t value);
    virtual void WriteDouble(double value);
    virtual void WriteBool(bool value);
    virtual void WriteRawTag(uint64_t tag);
};

void FUN_14267d660(ResponseWriter* writer, const char* const& key, const char* const& value);

// Writes a response record as either a tagged sentinel string (for status 6)
// or a key-value pair holding the record's message string.
void FUN_14267eb60(ResponseWriter* writer, const ResponseRecord* record)
{
    if (record->statusCode != 6)
    {
        FUN_14267d660(writer, DAT_1438bb380, record->message.CStr());
        return;
    }

    writer->WriteRawTag(0x1000000000001ull);
    writer->WriteString(DAT_143067610);
}
}   // namespace f4m_14267eb60

// @f4 0x14267ebd0
namespace f4m_14267ebd0 {
struct TextSource;
struct TextLabel;

struct TextBuffer
{
    const char* heapBegin;
    const char* heapCursor;
    const char* heapEnd;
    size_t length;
    char inlineText[1];

    const char* GetText() const
    {
        const char* text = heapBegin;
        if (heapEnd == text)
            text = inlineText;
        return text;
    }
};

struct PrimaryText
{
    TextBuffer buffer;

    const char* GetText() const
    {
        const char* text = buffer.heapBegin;
        const size_t heapCapacity = reinterpret_cast<uintptr_t>(buffer.heapEnd) - reinterpret_cast<uintptr_t>(text);
        if (heapCapacity == 0)
            text = buffer.inlineText;
        return text;
    }

    uint32_t GetType() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x470);
    }
};

struct TextOutput
{
    const uintptr_t* dispatch;

    void SetFormat(uint64_t format)
    {
        typedef void (*SetFormatFn)(TextOutput*, uint64_t);
        reinterpret_cast<SetFormatFn>(dispatch[13])(this, format);
    }

    void Write(const char* text)
    {
        typedef void (*WriteFn)(TextOutput*, const char*);
        return reinterpret_cast<WriteFn>(dispatch[6])(this, text);
    }
};

extern const TextLabel DAT_1438bb378;
extern const TextLabel DAT_1438bb380;
extern const char DAT_143067610[];
TextBuffer* FUN_1425dfa00(TextSource* source);
PrimaryText* FUN_1425df890(TextSource* source);
void FUN_14267d660(TextOutput* output, const TextLabel* label, const char* const& text);

void FUN_14267ebd0(TextOutput* output, TextSource* source)
{
    if (FUN_1425dfa00(source)->length > 0)
    {
        const char* text = FUN_1425dfa00(source)->GetText();
        FUN_14267d660(output, &DAT_1438bb378, text);
    }
    else if (FUN_1425df890(source)->GetType() != 6)
    {
        const char* text = FUN_1425df890(source)->GetText();
        FUN_14267d660(output, &DAT_1438bb380, text);
    }
    else
    {
        const uint64_t textFormat = (uint64_t(1) << 48) | 1;
        output->SetFormat(textFormat);
        return output->Write(DAT_143067610);
    }
}
}   // namespace f4m_14267ebd0

// @f4 0x14267eca0
namespace f4m_14267eca0 {
// src: reasoned names from the token storage and authentication error paths
struct AuthenticationContext;

struct AuthenticationToken
{
    const char* data;
    const char* storageLimit;
    const char* end;
    size_t length;
    char inlineStorage[0x450];
    int status;

    const char* GetString() const
    {
        const char* value = data;
        if (end - value == 0)
        {
            value = inlineStorage;
        }
        return value;
    }
};

// src: reasoned names from the header and error operations
struct AuthenticationRequest
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void SetErrorMessage(const char* message);
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void SetErrorCode(uint64_t code);

    void FUN_14267d660(const char* const& header, const char* const& value);
    void FUN_14267eca0(AuthenticationContext* context, bool requireBeamToken);
};

extern const char* const DAT_1438bb378;
extern const char* const DAT_1438bb380;
extern const char DAT_1430675d8[]; // src: string "Access token required. Need Beam authentication"
extern const char DAT_143067610[];

const AuthenticationToken* FUN_1425df890(AuthenticationContext* context);
const AuthenticationToken* FUN_1425dfa00(AuthenticationContext* context);

void AuthenticationRequest::FUN_14267eca0(AuthenticationContext* context, bool requireBeamToken)
{
    // src: reasoned names from the token status checks and error report
    const int missingToken = 6;
    const uint64_t authenticationRequired = 0x1000000000001ULL;

    const char* errorMessage;
    if (requireBeamToken)
    {
        if (FUN_1425df890(context)->status != missingToken)
        {
            goto useBeamToken;
        }
        SetErrorCode(authenticationRequired);
        errorMessage = DAT_1430675d8;
        goto reportError;
    }

    if (FUN_1425dfa00(context)->length > 0)
    {
        const char* value = FUN_1425dfa00(context)->GetString();
        FUN_14267d660(DAT_1438bb378, value);
        return;
    }

    if (FUN_1425df890(context)->status != missingToken)
    {
    useBeamToken:
        const char* value = FUN_1425df890(context)->GetString();
        FUN_14267d660(DAT_1438bb380, value);
        return;
    }

    SetErrorCode(authenticationRequired);
    errorMessage = DAT_143067610;
reportError:
    SetErrorMessage(errorMessage);
}
}   // namespace f4m_14267eca0

// @f4 0x14267eda0
namespace f4m_14267eda0 {
// FUN_14267eda0: 43 bytes.
// Selector forwarder: calls FUN_14267d500 with the object, the
// address of the caller's value argument, and one of two
// neighbouring data entries -- DAT_1438bb378 when the flag is
// clear, DAT_1438bb380 when it is set. The data entries
// themselves are not modelled; the shared headers do not define
// them yet.

extern const char DAT_1438bb378;
extern const char DAT_1438bb380;

void FUN_14267d500(void* object, const void* entry, void** valueAddress);

void FUN_14267eda0(void* object, void* value, bool flag)
{
    if (!flag)
        FUN_14267d500(object, &DAT_1438bb378, &value);
    else
        FUN_14267d500(object, &DAT_1438bb380, &value);
}
}   // namespace f4m_14267eda0

// @f4 0x14267edd0
namespace f4m_14267edd0 {
extern "C" uint32_t FUN_14264bbd0(void* self);
extern "C" uint64_t FUN_1425acaf0(uint32_t value);
extern "C" void FUN_14267d660(void* self, float* value, uint64_t* out);
extern "C" float DAT_1438bb3a0;

extern "C" void FUN_14267edd0(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t r = FUN_14264bbd0(*reinterpret_cast<void**>(p + 0x215C0));
    uint64_t v = FUN_1425acaf0(r);
    uint64_t out = v;
    FUN_14267d660(self, &DAT_1438bb3a0, &out);
}
}   // namespace f4m_14267edd0

// @f4 0x14267ee10
namespace f4m_14267ee10 {
// src: PC_PDB_2019 0x14267ee10
// bnet::BaseHttpRequest::AddVCCSPlatform — map the platform id to its platform name.

extern "C" int FUN_1425de000();
extern "C" void FUN_14267d660(void* self, const char* platformTag, const char** nameOut);
extern "C" const char DAT_14303b0e0[];
extern "C" const char DAT_14303b0e8[];
extern "C" const char DAT_14303b0f8[];
extern "C" const char DAT_14303b100[];
extern "C" const char DAT_14303b104[];
extern "C" const char DAT_143055648[];
extern "C" const char DAT_1430675a8[];
extern "C" const char DAT_1438bb390[];

class BaseHttpRequest
{
public:
    void AddVCCSPlatform();
};

void BaseHttpRequest::AddVCCSPlatform()
{
    int platform = FUN_1425de000();
    const char* name;
    if (platform != 3)
    {
        switch (platform)
        {
        case 0:  name = DAT_14303b0f8; break;
        case 1:  name = DAT_14303b100; break;
        case 2:  name = DAT_14303b104; break;
        case 4:  name = DAT_143055648; break;
        case 7:  name = DAT_14303b0e8; break;
        default: name = DAT_14303b0e0; break;
        }
    }
    else
    {
        name = DAT_1430675a8;
    }
    FUN_14267d660(this, DAT_1438bb390, &name);
}
}   // namespace f4m_14267ee10

// @f4 0x14267eea0
namespace f4m_14267eea0 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
size_t FUN_14259b760(const char* str);
void FUN_14267ef10(void* self, const char* src, size_t count);
}

void FUN_14267eea0(void* self, const char* src) {
    if (!src) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, "Appending FixedString with nullptr");
        }
        return;
    }
    size_t len = FUN_14259b760(src);
    FUN_14267ef10(self, src, len);
}
}   // namespace f4m_14267eea0

// @f4 0x14267ef10
namespace f4m_14267ef10 {
// Logging switches and the category tag the string code reports under.
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const uint8_t DAT_1430383c0;
extern const char DAT_14303b180[];

void FUN_142577820(int level, const void* category, const char* message, ...);

// Whether messages of this level are written.
inline bool ShouldLog(int level)
{
    return DAT_1465a22c8 != 0 && DAT_1438b09d4 <= level && DAT_1438b09d8 >= 0;
}

// A wide string with room for 2000 characters in place; longer contents move to a heap block.
struct FixedString2000
{
    wchar_t* heapBegin;
    wchar_t* unk08;
    wchar_t* heapEnd;
    size_t length;
    wchar_t buffer[0x7d0];

    size_t HeapCapacity() const
    {
        return heapEnd - heapBegin;
    }

    size_t MaxLength() const
    {
        size_t capacity = HeapCapacity();
        return capacity ? capacity - 1 : 0x7d0 - 1;
    }
};

void FUN_142610b40(FixedString2000* string, size_t capacity);

// Appends count characters from source.
void FUN_14267ef10(FixedString2000* string, const wchar_t* source, size_t count)
{
    if (source)
    {
        if (count)
        {
            size_t newLength = string->length + count;
            bool onHeap = string->HeapCapacity() != 0;
            if (!onHeap && newLength <= string->MaxLength())
            {
                if (string->MaxLength() < newLength && ShouldLog(4))
                    FUN_142577820(4, &DAT_1430383c0, "Source is bigger than available space on buffer");
                size_t available = string->MaxLength() - string->length;
                size_t copied = std::min(available, count);
                memcpy(string->buffer + string->length, source, copied * sizeof(wchar_t));
                string->length += copied;
                string->buffer[string->length] = 0;
            }
            else
            {
                FUN_142610b40(string, newLength + 1);
                if (!onHeap)
                {
                    if (ShouldLog(4))
                        FUN_142577820(4, &DAT_1430383c0, DAT_14303b180);
                    memcpy(string->heapBegin, string->buffer, (string->length + 1) * sizeof(wchar_t));
                    string->buffer[0] = 0;
                }
                memcpy(string->heapBegin + string->length, source, count * sizeof(wchar_t));
                string->heapBegin[newLength] = 0;
                string->length = newLength;
            }
        }
    }
    else if (count && ShouldLog(4))
    {
        return FUN_142577820(4, &DAT_1430383c0, "Appending FixedString with nullptr");
    }
}
}   // namespace f4m_14267ef10
