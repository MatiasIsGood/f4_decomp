// src/f4staging/f4blk_1426a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>

// @f4 0x1426a80b0
namespace f4m_1426a80b0 {
struct Element_1426a80b0 {
    char data[0x30];
};
void FUN_1426a5150(Element_1426a80b0* first, Element_1426a80b0* middle, Element_1426a80b0* last, void* a, void* b);

// Rotates [first, last) at middle (FUN_1426a5150), returning where first's element ends up.
Element_1426a80b0* FUN_1426a80b0(Element_1426a80b0* first, Element_1426a80b0* middle, Element_1426a80b0* last)
{
    if (first != middle && middle != last) {
        FUN_1426a5150(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a80b0

// @f4 0x1426a8120
namespace f4m_1426a8120 {
struct Element_1426a8120 {
    char data[0x60];
};
void FUN_1426a52b0(Element_1426a8120* first, Element_1426a8120* middle, Element_1426a8120* last, void* a, void* b);

// Rotates [first, last) at middle (FUN_1426a52b0), returning where first's element ends up.
Element_1426a8120* FUN_1426a8120(Element_1426a8120* first, Element_1426a8120* middle, Element_1426a8120* last)
{
    if (first != middle && middle != last) {
        FUN_1426a52b0(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8120

// @f4 0x1426a8190
namespace f4m_1426a8190 {
// One 0xa0-byte element of the container.  src: reasoned name
struct Element {
    char pad00[0xa0];
};

void FUN_1426a5410(Element* begin, Element* position, Element* end, uint32_t flags, void* extra);

// Destroys the elements between two positions and returns the matching iterator.  src: reasoned name
Element* FUN_1426a8190(Element* begin, Element* position, Element* end)
{
    if (begin != position && position != end)
        FUN_1426a5410(begin, position, end, 0, NULL);

    return begin + (end - position);
}
}   // namespace f4m_1426a8190

// @f4 0x1426a8200
namespace f4m_1426a8200 {
struct Element_1426a8200 {
    char data[0x4f0];
};
void FUN_1426a5570(Element_1426a8200* first, Element_1426a8200* middle, Element_1426a8200* last, void* a, void* b);

// Rotates [first, last) at middle (FUN_1426a5570), returning where first's element ends up.
Element_1426a8200* FUN_1426a8200(Element_1426a8200* first, Element_1426a8200* middle, Element_1426a8200* last)
{
    if (first != middle && middle != last) {
        FUN_1426a5570(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8200

// @f4 0x1426a8270
namespace f4m_1426a8270 {
struct Element_1426a8270 {
    char data[0x178];
};
void FUN_1426a56d0(Element_1426a8270* first, Element_1426a8270* middle, Element_1426a8270* last, void* a, void* b);

// Rotates [first, last) at middle (FUN_1426a56d0), returning where first's element ends up.
Element_1426a8270* FUN_1426a8270(Element_1426a8270* first, Element_1426a8270* middle, Element_1426a8270* last)
{
    if (first != middle && middle != last) {
        FUN_1426a56d0(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8270

// @f4 0x1426a82e0
namespace f4m_1426a82e0 {
namespace bnet
{
struct MediaLink
{
    char data[448];
};
}

void FUN_1426a5830(bnet::MediaLink* first, bnet::MediaLink* middle, bnet::MediaLink* last,
                   void* differenceTag, void* valueTag);

// std::rotate over a range of media links.  // src: PDB 1.10.155
bnet::MediaLink* FUN_1426a82e0(bnet::MediaLink* first, bnet::MediaLink* middle, bnet::MediaLink* last)
{
    if (first != middle && middle != last)
        FUN_1426a5830(first, middle, last, nullptr, nullptr);
    return first + (last - middle);
}
}   // namespace f4m_1426a82e0

// @f4 0x1426a8350
namespace f4m_1426a8350 {
struct Element_1426a8350 {
    char data[0x710];
};
void FUN_1426a5990(Element_1426a8350* first, Element_1426a8350* middle, Element_1426a8350* last, void* a, void* b);

// Rotates [first, last) at middle (FUN_1426a5990), returning where first's element ends up.
Element_1426a8350* FUN_1426a8350(Element_1426a8350* first, Element_1426a8350* middle, Element_1426a8350* last)
{
    if (first != middle && middle != last) {
        FUN_1426a5990(first, middle, last, 0, 0);
    }
    return first + (last - middle);
}
}   // namespace f4m_1426a8350

// @f4 0x1426a83c0
namespace f4m_1426a83c0 {
// src: reasoned name (VS2012 <algorithm> std::rotate shape, instantiated for a 0x330-byte element type):
// rotates [first, last) so mid becomes the first element, through the random-access _Rotate helper, and returns
// where the old first element ended up.

struct Element330
{
    char data[0x330];
};

void FUN_1426a5af0(Element330* first, Element330* mid, Element330* last, ptrdiff_t* distanceTag, Element330* valueTag);

Element330* RotateElements330(Element330* first, Element330* mid, Element330* last)
{
    if (first != mid && mid != last)
        FUN_1426a5af0(first, mid, last, (ptrdiff_t*)0, (Element330*)0);
    first += last - mid;
    return first;
}
}   // namespace f4m_1426a83c0

// @f4 0x1426a8430
namespace f4m_1426a8430 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<64, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_142590930
{
public:
    FUN_142590930() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_142590930();

    TextStorage storage;
    uint64_t length;
    char local[64];
};
typedef FUN_142590930 FixedString64;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_142624c00(FixedString64& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426a8430
template <>
FixedString64 bnet::JsonSubString::str<FixedString64>() const
{
    FixedString64 result;
    FUN_142624c00(result);
    return result;
}
}   // namespace f4m_1426a8430

// @f4 0x1426a8c20
namespace f4m_1426a8c20 {
// src: PC_PDB_2019 0x1426a8c20
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426a8c20 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426a8c20();
};

void FUN_1426ac650(void* apThis);

FixedVectorImpl2_1426a8c20::FixedVectorImpl2_1426a8c20()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426ac650(this);
}
}   // namespace f4m_1426a8c20

// @f4 0x1426a8c60
namespace f4m_1426a8c60 {
void FUN_1426a8e00(void* apThis);

void* FUN_1426a8c60(void* apThis)
{
	FUN_1426a8e00(apThis);
	return apThis;
}
}   // namespace f4m_1426a8c60

// @f4 0x1426a8c80
namespace f4m_1426a8c80 {
void FUN_1426a8e90(void* apThis);

void* FUN_1426a8c80(void* apThis)
{
	FUN_1426a8e90(apThis);
	return apThis;
}
}   // namespace f4m_1426a8c80

// @f4 0x1426a8ca0
namespace f4m_1426a8ca0 {
void FUN_1426a8f20(void* apThis);

void* FUN_1426a8ca0(void* apThis)
{
	FUN_1426a8f20(apThis);
	return apThis;
}
}   // namespace f4m_1426a8ca0

// @f4 0x1426a8cc0
namespace f4m_1426a8cc0 {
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

// name: callee_names (_detail::FixedString<char,512,1,0,StdAllocator<char> >::Append);
// class shape: sibling copy ctor // src: PC_PDB_2019 0x1425dc310 (N = 50)
template _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> >::FixedString(const _impl::FixedString<512, 1, 0, _impl::StdAllocator<char> >&);

}
}   // namespace f4m_1426a8cc0

// @f4 0x1426a8d20
namespace f4m_1426a8d20 {
void FUN_1426a9010(void* apThis);

void* FUN_1426a8d20(void* apThis)
{
	FUN_1426a9010(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d20

// @f4 0x1426a8d40
namespace f4m_1426a8d40 {
void FUN_1426a90a0(void* apThis);

void* FUN_1426a8d40(void* apThis)
{
	FUN_1426a90a0(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d40

// @f4 0x1426a8d60
namespace f4m_1426a8d60 {
void FUN_1426a9130(void* apThis);

void* FUN_1426a8d60(void* apThis)
{
	FUN_1426a9130(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d60

// @f4 0x1426a8d80
namespace f4m_1426a8d80 {
void FUN_1426a91c0(void* apThis);

void* FUN_1426a8d80(void* apThis)
{
	FUN_1426a91c0(apThis);
	return apThis;
}
}   // namespace f4m_1426a8d80

// @f4 0x1426a8dc0
namespace f4m_1426a8dc0 {
// src: PC_PDB_2019 0x1426a8dc0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1426a8dc0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1426a8dc0();
};

void FUN_1426ac650(void* apThis);

FixedVectorImpl2_1426a8dc0::FixedVectorImpl2_1426a8dc0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1426ac650(this);
}
}   // namespace f4m_1426a8dc0

// @f4 0x1426a8e00
namespace f4m_1426a8e00 {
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

void FUN_142690f50(void* self, const char* s, size_t n);

struct FixedString_1426a8e00 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a8e00(FixedString_1426a8e00&& other);
};

FixedString_1426a8e00::FixedString_1426a8e00(FixedString_1426a8e00&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_142690f50(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a8e00

// @f4 0x1426a8e90
namespace f4m_1426a8e90 {
// src: reasoned (Bethesda.net string template bnet::_impl::FixedString<20,...>, named in the RTTI of its siblings):
// move constructor. A string longer than the 19-character inline buffer lives in the vector and is moved over;
// a short one is copied out of the inline buffer. The source is left empty.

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

    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString;
}
}

typedef bnet::_impl::FixedString<20, true, true, bnet::_impl::StdAllocator<char> > FixedString20;

// Assigns count characters to the string (unbound member of the template).
void FUN_1426ac840(FixedString20* self, const char* str, size_t count);

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N, bool B1, bool B2, class Alloc>
    class FixedString
    {
    public:
        FixedString(FixedString&& other);

        std::vector<char, Alloc> m_heap;    // 00 used once the text no longer fits the inline buffer
        size_t m_length;                    // 18
        char m_local[N];                    // 20
    };

    template <>
    FixedString<20, true, true, StdAllocator<char> >::FixedString(FixedString&& other)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        if (other.m_heap.capacity() != 0)
        {
            m_heap = std::move(other.m_heap);
            m_length = other.m_length;
        }
        else
        {
            FUN_1426ac840(this, other.m_local, other.m_length);
        }
        other.m_length = 0;
        other.m_local[0] = 0;
        other.m_heap.clear();
    }
}
}
}   // namespace f4m_1426a8e90

// @f4 0x1426a8f20
namespace f4m_1426a8f20 {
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

struct DynFixedString_1425947f0 { void Append(const char* s, size_t n); };

struct FixedString_1426a8f20 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_1426a8f20(FixedString_1426a8f20&& other);
};

FixedString_1426a8f20::FixedString_1426a8f20(FixedString_1426a8f20&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        reinterpret_cast<DynFixedString_1425947f0*>(this)->Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_1426a8f20

// @f4 0x1426a8fb0
namespace f4m_1426a8fb0 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_1425947f0
{
public:
    DynFixedString_1425947f0(const DynFixedString_1425947f0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_1425947f0::DynFixedString_1425947f0(const DynFixedString_1425947f0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace f4m_1426a8fb0
