// src/f4staging/f4blk_1425b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1425bd2b0
namespace f4m_1425bd2b0 {
void FUN_1425bd620();
void FUN_1425be470();
void FUN_142937244(void*, uint32_t, uint32_t, void (*)(), void (*)());

void* FUN_1425bd2b0(void* object)
{
    FUN_142937244(object, 600, 5, FUN_1425bd620, FUN_1425be470);
    return object;
}
}   // namespace f4m_1425bd2b0

// @f4 0x1425bd2f0
namespace f4m_1425bd2f0 {
// The msvcp110 container base, as the Bethesda.net library sees it: its _Orphan_all is called through the DLL import
// (the <xutility> one is an empty inline), so the reduced std::vector below stands in for <vector>.
namespace std
{
    struct _Container_base0
    {
        __declspec(dllimport) void _Orphan_all();
    };

    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector : public _Container_base0
    {
    public:
        vector() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        ~vector();
        void clear()
        {
            this->_Orphan_all();
            _Mylast = _Myfirst;
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };
}

// src: PC_PDB_2019 0x1425bd2f0
// bnet::AccountQuickCreationInfo::AccountQuickCreationInfo (BSPlatform/BSBNetAccountManager.cpp)

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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

        StdAllocator() {}
        template <class U>
        StdAllocator(const StdAllocator<U>&) {}

        T* allocate(size_t count);
        void deallocate(T* p, size_t count);
    };

    template <class T, class U>
    bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
    template <class T, class U>
    bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail
{
    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedString<CharT, N, ?, ?, Alloc>, reduced)
    template <class CharT, int N, int A, int B, class Alloc>
    class FixedString
    {
    public:
        FixedString() : m_length(0)
        {
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
        }

        FixedString(const CharT* str) : m_length(0)
        {
            m_buffer[0] = 0;
            m_dynamicBuffer.clear();
            Append(str);
        }

    private:
        void Append(const CharT* str);

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };

    // src: PC_PDB_2019 (bnet::_impl::_detail::FixedVector<T, N, ?, Alloc>, reduced)
    template <class T, int N, int A, class Alloc>
    class FixedVector
    {
    public:
        FixedVector() : m_size(0) {}

        std::vector<T, Alloc> m_dynamicBuffer;      // 00
        unsigned __int64 m_size;                    // 18
        T m_buffer[N];                              // 20
    };
}

    // src: PC_PDB_2019 (bnet::_impl::FixedString<N, ?, ?, Alloc>)
    template <int N, int A, int B, class Alloc>
    class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
    {
    public:
        FixedString() {}
        FixedString(const char* str) : _detail::FixedString<char, N, A, B, Alloc>(str) {}
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedVector<T, N, ?, Alloc>)
    template <class T, int N, int A, class Alloc>
    class FixedVector : public _detail::FixedVector<T, N, A, Alloc>
    {
    };
}

    // src: PC_PDB_2019 (bnet::Country)
    enum Country
    {
    };

    // src: PC_PDB_2019 (bnet::Language)
    enum Language
    {
    };

    // src: PC_PDB_2019 (bnet::AccountQuickCreationInfo)
    class AccountQuickCreationInfo
    {
    public:
        AccountQuickCreationInfo(const char* email, Country country, Language language, bool newsOfferOptIn,
                                 bool coppaCompliant);

        _impl::FixedString<96, 1, 1, _impl::StdAllocator<char> > m_email;                // 000
        Country m_country;                                                              // 080
        Language m_language;                                                            // 084
        bool m_newsOfferOptIn;                                                          // 088
        bool m_coppaCompliant;                                                          // 089
        _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > m_username;             // 090
        _impl::FixedVector<int, 16, 1, _impl::StdAllocator<int> > m_legalDocuments;      // 0f0
        bool m_emailVerificationRequired;                                               // 150
    };

    AccountQuickCreationInfo::AccountQuickCreationInfo(const char* email, Country country, Language language,
                                                       bool newsOfferOptIn, bool coppaCompliant) :
        m_email(email),
        m_country(country),
        m_language(language),
        m_newsOfferOptIn(newsOfferOptIn),
        m_coppaCompliant(coppaCompliant),
        m_emailVerificationRequired(false)
    {
    }
}
}   // namespace f4m_1425bd2f0

// @f4 0x1425bd3e0
namespace f4m_1425bd3e0 {
class DynamicMemoryManagementPol {};

template <typename CharT, int Size, typename Policy>
class BSStringT {
public:
    char* data;
    uint16_t dataLen;
    uint16_t bufLen;

    BSStringT(const BSStringT& other) : data(0), dataLen(0), bufLen(0) {
        Set(other.data ? other.data : "", 0);
    }
    ~BSStringT();
    bool Set(const char* str, uint64_t maxLen);
};

namespace BSPlatform {

class BSEntitlement {
public:
    enum Status {
        kStatus_None = 0
    };

    int iEntitlementId;
    int iMappingId;
    Status eStatus;
    BSStringT<char, -1, DynamicMemoryManagementPol> sName;
    BSStringT<char, -1, DynamicMemoryManagementPol> sDescription;

    // src: PC_PDB_2019 0x1425bd3e0
    BSEntitlement(BSEntitlement const& __that);
};

BSEntitlement::BSEntitlement(BSEntitlement const& __that)
    : iEntitlementId(__that.iEntitlementId)
    , iMappingId(__that.iMappingId)
    , eStatus(__that.eStatus)
    , sName(__that.sName)
    , sDescription(__that.sDescription) {}

}
}   // namespace f4m_1425bd3e0

// @f4 0x1425bd480
namespace f4m_1425bd480 {
namespace std
{
struct __declspec(dllimport) _Container_base0
{
    void _Orphan_all();
};

template <class T, class Alloc>
class vector : public _Container_base0
{
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;

    vector()
        : _Myfirst(0)
        , _Mylast(0)
        , _Myend(0)
    {
    }

    ~vector();

    void clear()
    {
        this->_Orphan_all();
        this->_Mylast = this->_Myfirst;
    }
};
} // namespace std

namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
};

namespace _detail
{
template <class CharT, size_t InlineCap, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<CharT, Alloc> m_heap;
    size_t m_len;
    CharT m_buf[InlineCap];

    FixedString(const CharT* str)
        : m_heap()
        , m_len(0)
    {
        m_buf[0] = 0;
        m_heap.clear();
        Append(str);
    }

private:
    void Append(const CharT* str);
};
} // namespace _detail

template <size_t InlineCap, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, InlineCap, A, B, Alloc>
{
public:
    FixedString(const char* str)
        : _detail::FixedString<char, InlineCap, A, B, Alloc>(str)
    {
    }
};
} // namespace _impl

namespace Legal
{
class DocumentFormat
{
public:
    DocumentFormat(char const* customFormat);

private:
    _impl::FixedString<32, 1, 1, _impl::StdAllocator<char> > m_format;
};
} // namespace Legal
} // namespace bnet

// src: PC_PDB_2019 0x1425bd480
bnet::Legal::DocumentFormat::DocumentFormat(char const* customFormat)
    : m_format(customFormat)
{
}
}   // namespace f4m_1425bd480

// @f4 0x1425bd4e0
namespace f4m_1425bd4e0 {
namespace std
{
// src: runtime import for the release container base.
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet
{
enum AuthScheme : int; // src: PC_PDB_2019 0x1425bd4e0

namespace _impl
{
template <class CharT>
class StdAllocator; // src: PC_PDB_2019 0x1425bfa10

namespace _detail
{
// src: reasoned from the heap buffer's begin, end, and capacity pointers.
template <class CharT>
class FixedStringStorage : private std::_Container_base0
{
public:
    FixedStringStorage() : m_begin(0), m_end(0), m_capacityEnd(0) {}
    ~FixedStringStorage();

    void Clear()
    {
        _Orphan_all();
        m_end = m_begin;
    }

    const CharT* Data() const
    {
        return m_begin;
    }

    bool HasCapacity() const
    {
        return m_capacityEnd != m_begin;
    }

private:
    CharT* m_begin;
    CharT* m_end;
    CharT* m_capacityEnd;
};

// src: PC_PDB_2019 0x1425bc490
template <class CharT, size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& other) : m_size(0)
    {
        m_buffer[0] = CharT();
        m_dynamic.Clear();
        Append(other.Data(), other.Size());
    }

private:
    const CharT* Data() const
    {
        return m_dynamic.HasCapacity() ? m_dynamic.Data() : m_buffer;
    }

    size_t Size() const
    {
        return m_size;
    }

    void Append(const CharT* text, size_t size); // src: PC_PDB_2019 0x1425bfa10

    // src: reasoned from the heap storage, length, and inline character buffer.
    FixedStringStorage<CharT> m_dynamic;
    size_t m_size;
    CharT m_buffer[Capacity];
};
}

// src: PC_PDB_2019 0x1425c1430
template <size_t Capacity, bool AllowOverflow, bool NullTerminated, class Allocator>
class FixedString : public _detail::FixedString<char, Capacity, AllowOverflow, NullTerminated, Allocator>
{
};
}

// src: PC_PDB_2019 0x1425bd4e0
struct ExternalAuthInfo
{
    virtual ~ExternalAuthInfo();

protected:
    ExternalAuthInfo(const ExternalAuthInfo& other);

private:
    AuthScheme m_scheme;
    _impl::FixedString<1024, true, true, _impl::StdAllocator<char> > m_payload;
};

// src: PC_PDB_2019 0x1425bd4e0
ExternalAuthInfo::ExternalAuthInfo(const ExternalAuthInfo& other)
    : m_scheme(other.m_scheme), m_payload(other.m_payload)
{
}
}
}   // namespace f4m_1425bd4e0

// @f4 0x1425bd570
namespace f4m_1425bd570 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1425bd4e0(ConstructedObject* object);

extern const char DAT_143045ac0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1425bd570(ConstructedObject* object)
{
    FUN_1425bd4e0(object);
    object->vtable = &DAT_143045ac0;
    return object;
}
}   // namespace f4m_1425bd570

// @f4 0x1425bd5a0
namespace f4m_1425bd5a0 {
extern unsigned char g_142c176f8[]; extern unsigned char g_1465a34c0[];
extern unsigned char g_143045aa8[]; extern unsigned char g_143045ac0[];
typedef void (*Fn)(void*);
struct Tmp {
    __int64 data, size, capacity;
    char rest[1032];
    ~Tmp() { if (data) { (*(Fn*)g_142c176f8)(this); (*(Fn*)g_1465a34c0)((void*)data); } data = 0; size = 0; capacity = 0; }
};
Tmp FUN_1425c1430();
void FUN_1425bc3f0(__int64, const Tmp&);
inline void base_init(__int64 a0, const Tmp& t)
{
    *(__int64*)a0 = (__int64)g_143045aa8;
    *(int*)(a0 + 8) = 2;
    FUN_1425bc3f0(a0 + 16, t);
}
__int64 FUN_1425bd5a0(__int64 a0)
{
    base_init(a0, FUN_1425c1430());
    *(__int64*)a0 = (__int64)g_143045ac0;
    return a0;
}
}   // namespace f4m_1425bd5a0

// @f4 0x1425bd620
namespace f4m_1425bd620 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};

template <class T, class Alloc>
class vector {
public:
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    ~vector();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
    typedef T value_type;
};

template <size_t N, int A, int B, class Allocator = StdAllocator<char> >
class FixedString {
public:
    std::vector<char, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[N];

    FixedString() {
        m_dynamicBuffer._Myfirst = 0;
        m_dynamicBuffer._Mylast = 0;
        m_dynamicBuffer._Myend = 0;
        m_length = 0;
        m_buffer[0] = 0;
        ((std::_Container_base0*)&m_dynamicBuffer)->_Orphan_all();
        m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;
    }
};

} // namespace _impl

namespace AccountAuthenticationStatus {

class System {
public:
    int m_systemStatus;
    unsigned __int64 m_error;
    int m_httpStatus;
    int m_httpCode;
    _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_serverMessage;
    _impl::FixedString<256, 1, 1, _impl::StdAllocator<char> > m_additionalInformation;

    System();
};

} // namespace AccountAuthenticationStatus
} // namespace bnet

bnet::AccountAuthenticationStatus::System::System() // src: PC_PDB_2019 0x1425bd620
    : m_systemStatus(2), m_error(0), m_httpStatus(-1), m_httpCode(-1)
{
}
}   // namespace f4m_1425bd620

// @f4 0x1425bd6d0
namespace f4m_1425bd6d0 {
// src: placeholder name FUN_1425bd6d0 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425bd6d0)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425bd6d0(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425bd6d0

// @f4 0x1425bd750
namespace f4m_1425bd750 {
// src: placeholder name FUN_1425bd750 (BSPlatform::BSAsyncRequest<std::function<...> >::~BSAsyncRequest; PC_PDB_2019 0x1425bd750)
// Destructor: reset the stored callback, destroy it as a member, then the base destructor: store the base
// vtable, destroy the name string and release the observer.
void FUN_142597100(void *observer);

class BSFixedString {
public:
    ~BSFixedString();
    void *data;
};

namespace bnet {
enum BNetError { BNetErrorNone };
namespace _impl {
class AsyncOperation;
template <class Operation, int Error> class Observable;
template <class Subject> class Observer {
public:
    ~Observer() { FUN_142597100(this); }
    char storage[0x28];
};
}
}

struct FunctionImpl {
    virtual void Copy();
    virtual void Move();
    virtual void Call();
    virtual void Type();
    virtual void DeleteThis(bool deallocate);
};

struct FunctionBox {
    char space[0x18];
    FunctionImpl *impl;
    void Reset()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl *>(this));
            impl = 0;
        }
    }
    ~FunctionBox() { Reset(); }
};

extern void *DAT_14303b1d0;

namespace BSPlatform {
class BSAsyncRequestBase {
public:
    void *vtable;
    ~BSAsyncRequestBase() { vtable = &DAT_14303b1d0; }
    bnet::_impl::Observer<bnet::_impl::Observable<bnet::_impl::AsyncOperation, 0> > observer;
    BSFixedString name;
    void *pad;
};

class BSAsyncRequestDerived : public BSAsyncRequestBase {
public:
    FunctionBox callback;
};
}

void FUN_1425bd750(BSPlatform::BSAsyncRequestDerived *self)
{
    self->callback.Reset();
    self->callback.~FunctionBox();
    self->BSPlatform::BSAsyncRequestBase::~BSAsyncRequestBase();
}
}   // namespace f4m_1425bd750

// @f4 0x1425bd7d0
namespace f4m_1425bd7d0 {
// src: PC_PDB_2019 0x1425bd7d0
// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::~BSTArray() (BSPlatform/BSBNetAccountManager.cpp):
// destroys the entitlements, frees the heap block, then the BSTArrayBase and allocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BSEntitlement, 0x30 bytes, out-of-line destructor)
    class BSEntitlement
    {
    public:
        ~BSEntitlement();

        char unk00[0x30];
    };
}

// The allocator and count parts with their (out-of-line) destructors, so the array's destructor unwinds them.
template <class Allocator>
struct BSTArrayAllocatorPart;

template <>
struct BSTArrayAllocatorPart<BSTArrayHeapAllocator> : public BSTArrayHeapAllocator
{
    ~BSTArrayAllocatorPart() { FUN_141b11250(this); }
};

struct BSTArrayBasePart : public BSTArrayBase
{
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
public:
    ~BSTArray()
    {
        if (this->data) {
            unsigned int count = this->size;
            T* items = (T*)this->data;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

template class BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>;
}   // namespace f4m_1425bd7d0

// @f4 0x1425bd860
namespace f4m_1425bd860 {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback();
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;

// src: PC_PDB_2019 0x1425bd860
template <>
LegalCallback::~Callback() {
}
}   // namespace f4m_1425bd860

// @f4 0x1425bd8b0
namespace f4m_1425bd8b0 {
extern "C" {
    extern void* DAT_143045ee8;
    extern void* DAT_143038348;
}

struct CallbackBase_1425bd8b0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425bd8b0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425bd8b0 : public CallbackBase_1425bd8b0 {
    ~Callback_1425bd8b0();
};

// src: PC_PDB_2019 0x1425bd8b0
Callback_1425bd8b0::~Callback_1425bd8b0() {
    vftable = &DAT_143045ee8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425bd8b0

// @f4 0x1425bd900
namespace f4m_1425bd900 {
extern "C" {
    extern void* DAT_143045c98;
    extern void* DAT_143038348;
}

struct CallbackBase_1425bd900 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425bd900() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425bd900 : public CallbackBase_1425bd900 {
    ~Callback_1425bd900();
};

// src: PC_PDB_2019 0x1425bd900
Callback_1425bd900::~Callback_1425bd900() {
    vftable = &DAT_143045c98;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425bd900

// @f4 0x1425bd950
namespace f4m_1425bd950 {
extern const unsigned char DAT_143045ae8[];
extern const unsigned char DAT_143038348[];

extern "C" void FUN_1429372a8(void* base, unsigned __int64 size, int count, void (*dtor)(void*)) throw();
extern "C" void FUN_1425be470(void* status) throw();

class AccountResult;

class CallbackState
{
public:
    void* vftable;
    unsigned __int64 m_operationId;
    bool m_dataSet;
    AccountResult* m_ptr;
    void (*m_deleter)(AccountResult*);
    unsigned __int64 m_error;
    char m_status[5 * 0x258];
};

// src: PC_PDB_2019 0x1425bd950
void FUN_1425bd950(CallbackState* self)
{
    self->vftable = (void*)DAT_143045ae8;
    try
    {
        FUN_1429372a8(&self->m_status, 0x258, 5, FUN_1425be470);
        if (self->m_deleter)
            self->m_deleter(self->m_ptr);
        self->m_ptr = nullptr;
        self->vftable = (void*)DAT_143038348;
    }
    catch (...)
    {
        self->vftable = (void*)DAT_143038348;
    }
}
}   // namespace f4m_1425bd950

// @f4 0x1425bd9d0
namespace f4m_1425bd9d0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425bd9d0(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425bd9d0

// @f4 0x1425bd9e0
namespace f4m_1425bd9e0 {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual ~CallbackBind();
    L* m_listener;
};
}
typedef bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::LegalDocument, 5, 1, bnet::_impl::StdAllocator<bnet::LegalDocument> > >, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425bd9e0
template <>
LegalCallbackBind::~CallbackBind() {
}
}   // namespace f4m_1425bd9e0

// @f4 0x1425bda30
namespace f4m_1425bda30 {
extern "C" {
    extern void* DAT_143045ee8;
    extern void* DAT_143038348;
}

struct CallbackBase_1425bda30 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_1425bda30() {
        vftable = &DAT_143038348;
    }
};

struct Callback_1425bda30 : public CallbackBase_1425bda30 {
    ~Callback_1425bda30();
};

// src: PC_PDB_2019 0x1425bda30
Callback_1425bda30::~Callback_1425bda30() {
    vftable = &DAT_143045ee8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_1425bda30

// @f4 0x1425bda80
namespace f4m_1425bda80 {
namespace bnet {
class HttpResponseInfo { public: char unk[0x428]; };
class LegalDocument;
namespace _impl {
template <class T> class StdAllocator {};
template <class T, int N, int G, class A> class FixedVector {};
}
template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T*);
    ~UniquePtr() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = 0;
    }
    T* m_ptr;
    Deleter m_deleter;
};
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    uint64_t m_operationId;   // 08
};
template <class T, class S>
class Callback : public BaseCallback {
public:
    virtual ~Callback() {}
    bool m_dataSet;     // 10
    T m_data;           // 18
    uint64_t m_error;   // 28
    S m_status;         // 30
};
}

namespace BSPlatform { class BSBNetAccountManager; }
namespace bnet {
template <class CB, class L>
class CallbackBind : public CB {
public:
    virtual ~CallbackBind();
    L* m_listener;
};
}
namespace bnet { class AccountLinkingResult; }
typedef bnet::Callback<bnet::UniquePtr<bnet::AccountLinkingResult>, bnet::HttpResponseInfo> LegalCallback;
typedef bnet::CallbackBind<LegalCallback, BSPlatform::BSBNetAccountManager> LegalCallbackBind;

// src: PC_PDB_2019 0x1425bda80
template <>
LegalCallbackBind::~CallbackBind() {
}
}   // namespace f4m_1425bda80

// @f4 0x1425bdad0
namespace f4m_1425bdad0 {
namespace BSPlatform { class BSBNetAccountManager; }

namespace bnet {
class AccountResult;
template <class T> class UniquePtr;

class AccountAuthenticationStatus
{
public:
    class System
    {
    public:
        ~System();
        char data[0x258];
    };
};

struct CleanupHolder
{
    void* m_obj;                // 0x18
    void (*m_fct)(void*);       // 0x20
    ~CleanupHolder()
    {
        if (m_fct)
            m_fct(m_obj);
        m_obj = 0;
    }
};

class BaseCallback
{
public:
    virtual ~BaseCallback() throw() {}
};

template <class R, class A> class Callback : public BaseCallback
{
public:
    virtual ~Callback() {}

    char pad08[0x18 - 0x08];
    CleanupHolder cleanup;      // 0x18
    char pad28[0x30 - 0x28];
    AccountAuthenticationStatus::System systems[5];    // 0x30
};

template <class C, class L> class CallbackBind : public C
{
public:
    virtual ~CallbackBind();
    L* m_listener;
    void* m_fct;
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>, BSPlatform::BSBNetAccountManager> AccountCallbackBind;

// src: PC_PDB_2019 0x1425bdad0
template <>
bnet::CallbackBind<bnet::Callback<bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus>, BSPlatform::BSBNetAccountManager>::~CallbackBind()
{
}
}   // namespace f4m_1425bdad0

// @f4 0x1425bdb40
namespace f4m_1425bdb40 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_1425bdb40(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_1425bdb40

// @f4 0x1425bdb50
namespace f4m_1425bdb50 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425bdb50(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425bdb50

// @f4 0x1425bdb90
namespace f4m_1425bdb90 {
namespace std
{
	struct _Container_base0
	{
		__declspec(dllimport) void _Orphan_all();
	};
}
extern void (*DAT_1465a34c0)(void* apMemory);

struct Vector3P : std::_Container_base0
{
	void* pFirst;
	void* pLast;
	void* pEnd;
};

void FUN_1425bdb90(Vector3P* apThis)
{
	if (apThis->pFirst)
	{
		apThis->_Orphan_all();
		DAT_1465a34c0(apThis->pFirst);
		apThis->pFirst = 0;
		apThis->pLast = 0;
		apThis->pEnd = 0;
	}
}
}   // namespace f4m_1425bdb90

// @f4 0x1425bdbd0
namespace f4m_1425bdbd0 {
namespace std {
class _Container_base0
{
public:
    __declspec(dllimport) void _Orphan_all();
};
}

extern void (*DAT_1465a34c0)(void*);

namespace bnet {
namespace _impl {

template <class T> class StdAllocator;

template <class T, size_t N, bool B, class A> class FixedVector;

template <class T, size_t N, bool B>
class FixedVector<T, N, B, StdAllocator<T> > : public std::_Container_base0
{
public:
    ~FixedVector();

private:
    T* m_begin;
    T* m_end;
    T* m_capacity;
    unsigned __int64 m_size;
    unsigned char m_buffer[N * sizeof(T)];
    volatile unsigned char m_catchFlag;
};

// src: PC_PDB_2019 0x1425bdbd0
template <class T, size_t N, bool B>
FixedVector<T, N, B, StdAllocator<T> >::~FixedVector()
{
    try
    {
        if (m_begin != m_end)
        {
            _Orphan_all();
            m_end = m_begin;
        }
        m_size = 0;
        if (m_begin != nullptr)
        {
            _Orphan_all();
            DAT_1465a34c0(m_begin);
            m_begin = nullptr;
            m_end = nullptr;
            m_capacity = nullptr;
        }
    }
    catch (...)
    {
        (void)m_catchFlag;
        throw;
    }
}

template class FixedVector<int, 16, 1, StdAllocator<int> >;

}
}
}   // namespace f4m_1425bdbd0

// @f4 0x1425bdc40
namespace f4m_1425bdc40 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425bdc40(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425bdc40

// @f4 0x1425bdc50
namespace f4m_1425bdc50 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1425bdc50(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1425bdc50

// @f4 0x1425bdc60
namespace f4m_1425bdc60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdc60(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdc60

// @f4 0x1425bdca0
namespace f4m_1425bdca0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdca0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdca0

// @f4 0x1425bdce0
namespace f4m_1425bdce0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdce0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdce0

// @f4 0x1425bdd20
namespace f4m_1425bdd20 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdd20(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdd20

// @f4 0x1425bdd60
namespace f4m_1425bdd60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdd60(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdd60

// @f4 0x1425bdda0
namespace f4m_1425bdda0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdda0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdda0

// @f4 0x1425bdde0
namespace f4m_1425bdde0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdde0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdde0

// @f4 0x1425bde20
namespace f4m_1425bde20 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bde20(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bde20

// @f4 0x1425bde60
namespace f4m_1425bde60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bde60(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bde60

// @f4 0x1425bdea0
namespace f4m_1425bdea0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdea0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdea0

// @f4 0x1425bdee0
namespace f4m_1425bdee0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdee0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdee0

// @f4 0x1425bdf20
namespace f4m_1425bdf20 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdf20(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdf20

// @f4 0x1425bdf60
namespace f4m_1425bdf60 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdf60(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdf60

// @f4 0x1425bdfa0
namespace f4m_1425bdfa0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdfa0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdfa0

// @f4 0x1425bdfe0
namespace f4m_1425bdfe0 {
// Clears a callback slot: runs the stored callback on the context, then clears the context.
struct CallbackSlot {
  void* context;
  void (*callback)(void*);
};

void FUN_1425bdfe0(CallbackSlot* slot) {
  void (*callback)(void*) = slot->callback;
  if (callback != 0) {
    callback(slot->context);
  }
  slot->context = 0;
}
}   // namespace f4m_1425bdfe0
