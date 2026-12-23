// src/f4staging/f4blk_1425b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>

// @f4 0x1425bc030
namespace f4m_1425bc030 {
namespace bnet
{
    class AccountResult;
    template<class T> class UniquePtr;
    enum AccountAuthenticationStatus : uint32_t;
}

class __single_inheritance AccountManager;
typedef void (AccountManager::*AccountCallback)(bnet::UniquePtr<bnet::AccountResult>, bnet::AccountAuthenticationStatus);

struct AccountCallbackBinding
{
    const void* dispatch;
    std::aligned_storage<0xbe0, 8>::type callbackState;
    AccountManager* manager;
    AccountCallback callback;
};

extern const void* const DAT_143045b20[];
void FUN_1425bb980(AccountCallbackBinding* binding);

AccountCallbackBinding* FUN_1425bc030(AccountCallbackBinding* binding, AccountManager* manager, AccountCallback callback)
{
    FUN_1425bb980(binding);
    binding->manager = manager;
    binding->dispatch = DAT_143045b20;
    binding->callback = callback;
    return binding;
}
}   // namespace f4m_1425bc030

// @f4 0x1425bc080
namespace f4m_1425bc080 {
extern "C" void FUN_1425bb8e0(void* self);
extern "C" void* DAT_143045b20;

struct CallbackBind_1425bbfe0 {
    void* vtable;
    uint8_t unk08[0xbe0];
    void* unkbe8;
    void* unkbf0;
};

extern "C" CallbackBind_1425bbfe0* FUN_1425bc080(CallbackBind_1425bbfe0* self, CallbackBind_1425bbfe0* other)
{
    FUN_1425bb8e0(self);
    self->vtable = &DAT_143045b20;
    self->unkbe8 = other->unkbe8;
    self->unkbf0 = other->unkbf0;
    return self;
}
}   // namespace f4m_1425bc080

// @f4 0x1425bc190
namespace f4m_1425bc190 {
struct Object
{
	void** pVtable;
	char pad08[0x440];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

struct Source
{
	char pad00[0x448];
	unsigned __int64 u448;
	unsigned __int64 u450;
};

void FUN_1425bba40(Object* apThis, Source* apOther);
extern void* DAT_143045c38[];

Object* FUN_1425bc190(Object* apThis, Source* apOther)
{
	FUN_1425bba40(apThis, apOther);
	apThis->pVtable = DAT_143045c38;
	apThis->u448 = apOther->u448;
	apThis->u450 = apOther->u450;
	return apThis;
}
}   // namespace f4m_1425bc190

// @f4 0x1425bc1e0
namespace f4m_1425bc1e0 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    struct Vec : public std::_Container_base0
    {
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        C* _Myfirst;        // 0x00
        C* _Mylast;         // 0x08
        C* _Myend;          // 0x10
    };

    ~FixedString() throw();
    void Append(const C* ptr);

    Vec m_data;             // 0x00
    uint64_t m_length;      // 0x18
    C m_buffer[N];          // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const char* ptr);
};

// src: PC_PDB_2019 0x1425bc1e0
template <>
FixedString<32, 1, 1, StdAllocator<char> >::FixedString(const char* ptr)
{
    this->m_data._Myfirst = 0;
    this->m_data._Mylast = 0;
    this->m_data._Myend = 0;
    this->m_length = 0;
    this->m_buffer[0] = 0;
    this->m_data.clear();
    this->Append(ptr);
}

}
}
}   // namespace f4m_1425bc1e0

// @f4 0x1425bc240
namespace f4m_1425bc240 {
void FUN_1425bc3f0(void* apThis);

void* FUN_1425bc240(void* apThis)
{
	FUN_1425bc3f0(apThis);
	return apThis;
}
}   // namespace f4m_1425bc240

// @f4 0x1425bc260
namespace f4m_1425bc260 {
namespace std {
class _Container_base0
{
public:
    __declspec(dllimport) void _Orphan_all();
};
}

extern "C" void FUN_1425bfa10(void* self, const char* text, unsigned __int64 length);

struct FixedString
{
    unsigned __int64 f0;
    unsigned __int64 f8;
    unsigned __int64 f10;
    volatile unsigned __int64 f18;
    unsigned char f20;

    FixedString* FUN_1425bc260(const FixedString& other);
};

// src: PC_PDB_2019 0x1425bc260
FixedString* FixedString::FUN_1425bc260(const FixedString& other)
{
    try {
        f0 = 0;
        f8 = 0;
        f10 = 0;
        f18 = 0;
        f20 = 0;
        ((std::_Container_base0*)this)->_Orphan_all();
        f8 = f0;
        unsigned __int64 length = other.f18;
        const char* text = (const char*)other.f0;
        if (other.f10 == other.f0)
            text = (const char*)&other + 0x20;
        FUN_1425bfa10(this, text, length);
    } catch (...) {
        FUN_1425bfa10(this, "", 0);
        throw;
    }
    return this;
}
}   // namespace f4m_1425bc260

// @f4 0x1425bc2d0
namespace f4m_1425bc2d0 {
namespace std
{
    // Iterator-debugging base of the standard containers, imported from the C++ runtime.
    struct __declspec(dllimport) _Container_base0
    {
        void _Orphan_all();
    };
}

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class StdAllocator
        {
        };

        // Heap storage of a fixed string: the layout of std::vector<T, StdAllocator<T> >.
        template <class T, class Alloc>
        class HeapVector : public std::_Container_base0
        {
        public:
            HeapVector() : first(0), last(0), end(0) {}
            ~HeapVector();

            void clear()
            {
                _Orphan_all();
                last = first;
            }

            T* first;   // 0x00
            T* last;    // 0x08
            T* end;     // 0x10
        };

        namespace _detail
        {
            // Text kept in a fixed inline buffer, spilling into a heap vector when it outgrows it.
            template <class C, int N, int A, int B, class Alloc>
            class FixedString
            {
            public:
                FixedString(const C* ptr) : m_length(0)
                {
                    m_buffer[0] = 0;
                    m_heap.clear();
                    Append(ptr);
                }

            private:
                void Append(const C* ptr);

                HeapVector<C, Alloc> m_heap;    // 0x00
                size_t m_length;                // 0x18
                C m_buffer[N];                  // 0x20
            };
        }

        template <int N, int A, int B, class Alloc>
        class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
        {
        public:
            FixedString(const char* ptr);
        };

        // Builds the string from a C string.
        // src: PC_PDB_2019 0x1425bc2d0
        template <>
        FixedString<1024, 1, 1, StdAllocator<char> >::FixedString(const char* ptr)
            : _detail::FixedString<char, 1024, 1, 1, StdAllocator<char> >(ptr)
        {
        }
    }
}
}   // namespace f4m_1425bc2d0

// @f4 0x1425bc330
namespace f4m_1425bc330 {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T> class StdAllocator {};

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    struct Vec : public std::_Container_base0
    {
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        C* _Myfirst;        // 0x00
        C* _Mylast;         // 0x08
        C* _Myend;          // 0x10
    };

    ~FixedString() throw();
    void Append(const C* ptr);

    Vec m_data;             // 0x00
    uint64_t m_length;      // 0x18
    C m_buffer[N];          // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString(const char* ptr);
};

// src: PC_PDB_2019 0x1425bc330
template <>
FixedString<96, 1, 1, StdAllocator<char> >::FixedString(const char* ptr)
{
    this->m_data._Myfirst = 0;
    this->m_data._Mylast = 0;
    this->m_data._Myend = 0;
    this->m_length = 0;
    this->m_buffer[0] = 0;
    this->m_data.clear();
    this->Append(ptr);
}

}
}
}   // namespace f4m_1425bc330

// @f4 0x1425bc390
namespace f4m_1425bc390 {
// src: PC_PDB_2019 0x1425bc390

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void FUN_1425bf740(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_1425bf740(this, ptr);
}

template FixedString<char, 32, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_1425bc390

// @f4 0x1425bc3f0
namespace f4m_1425bc3f0 {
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
        vector& operator=(vector&& right);

        unsigned __int64 capacity() const { return _Myend - _Myfirst; }
        void clear()
        {
            this->_Orphan_all();
            _Mylast = _Myfirst;
        }

        T* _Myfirst;
        T* _Mylast;
        T* _Myend;
    };

    template <class T>
    T&& move(T& value) { return static_cast<T&&>(value); }
}

// src: PC_PDB_2019 0x1425bc3f0
// bnet::_impl::_detail::FixedString<char,1024,1,1,StdAllocator<char> > move constructor. A string longer than the
// inline buffer lives in the vector and is moved over; a short one is appended from the inline buffer. The source is
// left empty.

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
        FixedString(FixedString&& other);

    private:
        void Append(const CharT* str, unsigned __int64 count);

        std::vector<CharT, Alloc> m_dynamicBuffer;   // 00 used once the text no longer fits the inline buffer
        unsigned __int64 m_length;                  // 18
        CharT m_buffer[N];                          // 20
    };

    template <>
    FixedString<char, 1024, 1, 1, StdAllocator<char> >::FixedString(FixedString&& other)
        : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (other.m_dynamicBuffer.capacity() != 0)
        {
            m_dynamicBuffer = std::move(other.m_dynamicBuffer);
            m_length = other.m_length;
        }
        else
        {
            Append(other.m_buffer, other.m_length);
        }
        other.m_length = 0;
        other.m_buffer[0] = 0;
        other.m_dynamicBuffer.clear();
    }
}
}
}
}   // namespace f4m_1425bc3f0

// @f4 0x1425bc490
namespace f4m_1425bc490 {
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

namespace _detail {

template <class CharT, size_t N, int A, int B, class Allocator = bnet::_impl::StdAllocator<CharT> >
class FixedString {
private:
    void Append(const CharT* str, unsigned __int64 len);

public:
    std::vector<CharT, Allocator> m_dynamicBuffer;
    unsigned __int64 m_length;
    CharT m_buffer[N];

    FixedString(const FixedString& other);
};

template <class CharT, size_t N, int A, int B, class Allocator>
FixedString<CharT, N, A, B, Allocator>::FixedString(const FixedString& other) // src: PC_PDB_2019 0x1425bc490
{
    m_dynamicBuffer._Myfirst = 0;
    m_dynamicBuffer._Mylast = 0;
    m_dynamicBuffer._Myend = 0;
    m_length = 0;
    m_buffer[0] = 0;
    ((std::_Container_base0*)&m_dynamicBuffer)->_Orphan_all();
    m_dynamicBuffer._Mylast = m_dynamicBuffer._Myfirst;

    const unsigned __int64 len = other.m_length;
    const CharT* str = (other.m_dynamicBuffer._Myend != other.m_dynamicBuffer._Myfirst)
        ? other.m_dynamicBuffer._Myfirst
        : other.m_buffer;
    Append(str, len);
}

template FixedString<char, 1024, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(const FixedString<char, 1024, 1, 1, bnet::_impl::StdAllocator<char> >&);

} // namespace _detail
} // namespace _impl
} // namespace bnet
}   // namespace f4m_1425bc490

// @f4 0x1425bc500
namespace f4m_1425bc500 {
// src: PC_PDB_2019 0x1425bc500

namespace std {
class _Container_base0 {
public:
	__declspec(dllimport) void _Orphan_all();
};
}

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator {
public:
	StdAllocator() {}
	~StdAllocator();
};

namespace _detail {

extern void FUN_1425bf9a0(void *self, const char *s);

// The three pointers and the destructor that frees them; the string itself adds nothing to clean up.
template <class Alloc>
class FixedStringStorage : public std::_Container_base0 {
public:
	FixedStringStorage() : first(0), second(0), third(0) {}
	~FixedStringStorage();
	void clear() { this->_Orphan_all(); second = first; }
	unsigned long long first;
	unsigned long long second;
	unsigned long long third;
};
template <class C, int N, int A, int B, class Alloc>
class FixedString : public FixedStringStorage<Alloc> {
public:
	FixedString(const C *ptr);

	unsigned long long fourth;
	unsigned char flag;
};

template <class C, int N, int A, int B, class Alloc>
FixedString<C, N, A, B, Alloc>::FixedString(const C *ptr)
{
	this->fourth = 0;
	this->flag = 0;
	this->clear();
	FUN_1425bf9a0(this, ptr);
}

template FixedString<char, 1024, 1, 1, StdAllocator<char> >::FixedString(const char *);

}
}
}
}   // namespace f4m_1425bc500

// @f4 0x1425bc560
namespace f4m_1425bc560 {
namespace std {
struct __declspec(dllimport) _Container_base0 {
    void _Orphan_all();
};
}
template <class T, class A>
class VectorStandIn : public std::_Container_base0 {
public:
    VectorStandIn() : _Myfirst(0), _Mylast(0), _Myend(0) {}
    ~VectorStandIn();
    void clear() {
        this->_Orphan_all();
        _Mylast = _Myfirst;
    }
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
namespace bnet { namespace _impl {
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    void construct(pointer p, const T& v) { ::new (static_cast<void*>(p)) T(v); }
    void destroy(pointer p) { p->~T(); }
};
template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {
template <class C, size_t N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(const C* other);
private:
    void Append(const C* other);
    VectorStandIn<C, Alloc> m_dynamicBuffer;   // 00 std::vector<C, Alloc>
    size_t m_length;                         // 18
    C m_buffer[N];                           // 20
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 96, 1, 1, bnet::_impl::StdAllocator<char> > FixedString96;

// src: PC_PDB_2019 0x1425bc560
template <>
FixedString96::FixedString(const char* other) : m_length(0) {
    m_buffer[0] = 0;
    m_dynamicBuffer.clear();
    Append(other);
}
}   // namespace f4m_1425bc560

// @f4 0x1425bc630
namespace f4m_1425bc630 {
// Reports a failed assertion; returns true when the debugger should break.
bool FUN_14259b540(const char* condition, const char* message, const char* file, int line);

// Frees the object a unique pointer owns.
typedef void (*UniquePtrDeleter)(void* object);

// Owning pointer with a deleter function.
struct UniquePtr {
    UniquePtr* FUN_1425bc630(void* ptr, UniquePtrDeleter deleter);

    void* m_ptr;
    UniquePtrDeleter m_deleter;
};

// Takes ownership of ptr; a non-null pointer needs a deleter.
UniquePtr* UniquePtr::FUN_1425bc630(void* ptr, UniquePtrDeleter deleter)
{
    m_ptr = ptr;
    m_deleter = deleter;
    if (!(m_ptr == nullptr || m_deleter != nullptr)) {
        if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer",
                          "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\impl/memory/UniquePtrFactory.h", 90))
            __debugbreak();
    }
    return this;
}
}   // namespace f4m_1425bc630

// @f4 0x1425bc770
namespace f4m_1425bc770 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425bc770(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc770

// @f4 0x1425bc7c0
namespace f4m_1425bc7c0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425bc7c0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc7c0

// @f4 0x1425bc810
namespace f4m_1425bc810 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425bc810(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc810

// @f4 0x1425bc860
namespace f4m_1425bc860 {
struct OwnedPointer
{
    void *pointer;
    void *deleter;
};

extern char DAT_143038420;
bool FUN_14259b540(const char *condition, const char *message, const char *file, int line);

OwnedPointer *FUN_1425bc860(OwnedPointer *owner, void *pointer, void *deleter)
{
    owner->pointer = pointer;
    owner->deleter = deleter;
    if (pointer && !deleter) {
        if (FUN_14259b540("m_ptr == nullptr || m_deleter != nullptr", "Expected no deleter with null pointer", &DAT_143038420, 90))
            __debugbreak();
    }
    return owner;
}
}   // namespace f4m_1425bc860

// @f4 0x1425bc8b0
namespace f4m_1425bc8b0 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425bc8b0(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc8b0

// @f4 0x1425bc900
namespace f4m_1425bc900 {
extern "C" {
    extern const char DAT_1430384a0[];
    extern const char DAT_143038478[];
    extern const char DAT_143038420[];
    bool FUN_14259b540(const char* a, const char* b, const char* c, int line);
}

struct Pair {
    void* a;
    void* b;
};

Pair* FUN_1425bc900(Pair* self, void* a, void* b) {
    self->a = a;
    self->b = b;
    if (a && !b && FUN_14259b540(DAT_1430384a0, DAT_143038478, DAT_143038420, 0x5a)) {
        __debugbreak();
    }
    return self;
}
}   // namespace f4m_1425bc900

// @f4 0x1425bcf00
namespace f4m_1425bcf00 {
// src: PC_PDB_2019 0x1425bcf00

// The callable holder base of the standard function wrapper.
class FuncBase
{
public:
    ~FuncBase();
};

class Function : public FuncBase
{
public:
    Function(Function&& other);
    ~Function();

private:
    unsigned char m_unknown[0x28]; // 0x00: the stored callable
};

// Takes the other wrapper's callable over.
extern void FUN_1425c2250(void* pThis, void* pOther);

Function::Function(Function&& other)
{
    FUN_1425c2250(this, &other);
}
}   // namespace f4m_1425bcf00
