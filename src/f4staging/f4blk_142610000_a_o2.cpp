// src/f4staging/f4blk_142610000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>

// @f4 0x14261a010
namespace f4m_14261a010 {
extern "C" void* DAT_142c17928;

extern "C" void* FUN_14261a010(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14261a010

// @f4 0x14261a050
namespace f4m_14261a050 {
// Copies the half-open byte range [a1, a2) to the destination a3 and returns
// the address just past the end of the copied destination range.
char* FUN_14261a050(char* a1, char* a2, char* a3) {
    size_t n = static_cast<size_t>(a2 - a1);
    memmove(a3, a1, n);
    return a3 + n;
}
}   // namespace f4m_14261a050

// @f4 0x14261a100
namespace f4m_14261a100 {
extern "C" void* DAT_142c17928;

extern "C" void* FUN_14261a100(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14261a100

// @f4 0x14261a140
namespace f4m_14261a140 {
extern "C" void* DAT_142c17928;

extern "C" void* FUN_14261a140(void* dst, void* src, void* end)
{
    size_t count = reinterpret_cast<uint8_t*>(src) - reinterpret_cast<uint8_t*>(dst);
    void* result = reinterpret_cast<uint8_t*>(end) + count;
    memmove(end, dst, count);
    return result;
}
}   // namespace f4m_14261a140

// @f4 0x14261a180
namespace f4m_14261a180 {
// The result block the callee fills in; this caller does not read it.
struct Result1a180
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tag1a180
{
};

int FUN_14261a1e0(void* a_first, void* a_second, void* a_third, Result1a180* a_result, Tag1a180 a_tag);

// Drops its first argument and calls FUN_14261a1e0 with the other three, a local result block and a tag.
int FUN_14261a180(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Result1a180 result;
	return FUN_14261a1e0(a_first, a_second, a_third, &result, Tag1a180());
}
}   // namespace f4m_14261a180

// @f4 0x14261a1b0
namespace f4m_14261a1b0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_14261a280(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_14261a1b0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_14261a1b0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_14261a280(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14261a1b0

// @f4 0x14261a1e0
namespace f4m_14261a1e0 {
unsigned char* FUN_14261a1e0(const unsigned char* first, const unsigned char* last, unsigned char* dest)
{
    unsigned char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) unsigned char(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace f4m_14261a1e0

// @f4 0x14261a210
namespace f4m_14261a210 {
struct Tag
{
};
void FUN_14261a1e0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14261a210(void* apA, void* apB, void* apC, void* apD)
{
	FUN_14261a1e0(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14261a210

// @f4 0x14261a230
namespace f4m_14261a230 {
// FUN_14261a230: clears n bytes at p, ignoring a null pointer.
void FUN_14261a230(unsigned char *p, unsigned long long n)
{
    try
    {
        while (n)
        {
            if (p)
                *p = 0;
            ++p;
            --n;
        }
    }
    catch (...)
    {
        throw;
    }
}
}   // namespace f4m_14261a230

// @f4 0x14261a260
namespace f4m_14261a260 {
struct Tag
{
};
void FUN_14261a230(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void FUN_14261a260(void* apA, void* apB, void* apC)
{
	FUN_14261a230(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14261a260

// @f4 0x14261a280
namespace f4m_14261a280 {
unsigned char* FUN_14261a280(const unsigned char* first, const unsigned char* last, unsigned char* dest)
{
    unsigned char* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) unsigned char(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace f4m_14261a280

// @f4 0x14261a2b0
namespace f4m_14261a2b0 {
struct NonscalarPtrIteratorTag {};

void* FUN_14261a280(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14261a2b0(void* first, void* last, void* dest, void* allocator)
{
    return FUN_14261a280(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14261a2b0

// @f4 0x14261a2d0
namespace f4m_14261a2d0 {
struct Tag
{
};
void FUN_14261a1e0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14261a2d0(void* apA, void* apB, void* apC, void* apD)
{
	FUN_14261a1e0(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_14261a2d0

// @f4 0x14261a2f0
namespace f4m_14261a2f0 {
struct Tag
{
};
void FUN_14261a230(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void FUN_14261a2f0(void* apA, void* apB, void* apC)
{
	FUN_14261a230(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_14261a2f0

// @f4 0x14261a310
namespace f4m_14261a310 {
struct NonscalarPtrIteratorTag {};

void* FUN_14261a280(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_14261a310(void* first, void* last, void* dest, void* allocator)
{
    return FUN_14261a280(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_14261a310

// @f4 0x14261ad70
namespace f4m_14261ad70 {
namespace bnet {
namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

template <int N, int A, int B, class Alloc> class FixedString;

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
    friend class bnet::_impl::FixedString<N, A, B, Alloc>;

    FixedString() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    void Append(const C* ptr, size_t len);
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
public:
    FixedString() {}
    FixedString(const FixedString& that)
    {
        this->Append(that.c_str(), that.length());
    }
};

}

// name: callee_names (_detail::FixedString<char,10,1,1,StdAllocator<char> >::Append);
// class shape: sibling copy ctor // src: PC_PDB_2019 0x1425dc310 (N = 50)
template _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> >::FixedString(const _impl::FixedString<10, 1, 1, _impl::StdAllocator<char> >&);

}
}   // namespace f4m_14261ad70

// @f4 0x14261add0
namespace f4m_14261add0 {
void FUN_14261ae50(void* apThis);

void* FUN_14261add0(void* apThis)
{
	FUN_14261ae50(apThis);
	return apThis;
}
}   // namespace f4m_14261add0

// @f4 0x14261adf0
namespace f4m_14261adf0 {
// src: PC_PDB_2019 0x142594330 (Append) -- copy constructor of the bnet fixed string: clears, then appends the source text.
namespace bnet { namespace _impl {
template <class T> class StdAllocator;
namespace _detail {
template <class T, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other);
    const T* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
private:
    void Append(const T* text, unsigned __int64 length);
    std::vector<T> m_heap;
    volatile unsigned __int64 m_length;
    T m_inline[N];
};

template <class T, int N, int A, int B, class Alloc>
FixedString<T, N, A, B, Alloc>::FixedString(const FixedString& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}

template FixedString<char, 10, 1, 1, StdAllocator<char> >::FixedString(const FixedString<char, 10, 1, 1, StdAllocator<char> >&);
} } }
}   // namespace f4m_14261adf0

// @f4 0x14261ae50
namespace f4m_14261ae50 {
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

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_14261ae50

// @f4 0x14261af00
namespace f4m_14261af00 {
// src: PC_PDB_2019 0x14261af00
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14261af00 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14261af00(void* apFirst, void* apLast);
};

void FUN_14261bc40(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14261af00::FixedVectorImpl_14261af00(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_14261bc40(this, apFirst, apLast);
}
}   // namespace f4m_14261af00
