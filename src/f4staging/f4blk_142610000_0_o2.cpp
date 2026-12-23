// src/f4staging/f4blk_142610000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <vector>
#include <memory>
#include <utility>
#include <stdint.h>
#include <algorithm>

// @f4 0x142610040
namespace f4m_142610040 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void FUN_14260aae0(void* self, const void* other); // copy-constructs the base part
void FUN_14260ac20(void* self, const void* other);  // copy-constructs the member

struct Base_142610040
{
    char data[0x80];
    Base_142610040(const Base_142610040& other) { FUN_14260aae0(this, &other); }
    ~Base_142610040();
};

struct Member_142610040
{
    void* data[2];
    Member_142610040(const Member_142610040& other) { FUN_14260ac20(this, &other); }
    ~Member_142610040();
};

struct Value_142610040 : Base_142610040
{
    Member_142610040 member;
    Value_142610040(const Value_142610040& other) : Base_142610040(other), member(other.member)
    {
    }
};

struct Allocator_142610040
{
    void FUN_142610040(Value_142610040* p, const Value_142610040& value);
};

void Allocator_142610040::FUN_142610040(Value_142610040* p, const Value_142610040& value)
{
    ::new ((void*)p) Value_142610040(value);
}
}   // namespace f4m_142610040

// @f4 0x1426101e0
namespace f4m_1426101e0 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_1426101e0 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_1426101e0 {
    _Vec_1426101e0 a;
    uint8_t pad18[0x68];
    _Vec_1426101e0 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_1426101e0(void* unused, _Pair_1426101e0* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_1426101e0

// @f4 0x1426102a0
namespace f4m_1426102a0 {
// std::vector<uint16_t>; the member below is its range erase (VS2012 <vector>).
struct WordVector : std::vector<uint16_t>
{
    iterator FUN_1426102a0(const_iterator first_arg, const_iterator last_arg);
};

// erase(first, last): clears when the range is the whole vector, else moves the tail down over the hole.
WordVector::iterator WordVector::FUN_1426102a0(const_iterator first_arg, const_iterator last_arg)
{
    if (first_arg == begin() && last_arg == end())
        clear();
    else if (first_arg != last_arg)
    {
        iterator first = _Make_iter(first_arg);
        iterator last = _Make_iter(last_arg);

        if (first != last)
        {
            pointer ptr = std::_Move(last._Ptr, this->_Mylast, first._Ptr);
            _Destroy(ptr, this->_Mylast);
            this->_Mylast = ptr;
        }
    }
    return _Make_iter(first_arg);
}
}   // namespace f4m_1426102a0

// @f4 0x142610450
namespace f4m_142610450 {
extern void FUN_14260e0f0(void* self, uint64_t newCap);
extern void FUN_142610640(void* self, const uint64_t* val);

void FUN_142610450(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x3) {
            FUN_14260e0f0(self, nextCount);
            FUN_142610640(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        FUN_142610640(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_142610450

// @f4 0x1426104d0
namespace f4m_1426104d0 {
namespace bnet
{
    // Wide fixed-capacity string (name part of an HTTP header, 0x80 bytes).
    class HeaderName
    {
    public:
        HeaderName(HeaderName&& arOther) { FUN_14260aae0(this, &arOther); }
        ~HeaderName();

        static void FUN_14260aae0(HeaderName* apThis, HeaderName* apOther);

        void* pBegin;        // 00
        void* pEnd;          // 08
        void* pCapacity;     // 10
        unsigned __int64 uiLength;  // 18
        wchar_t Local[48];   // 20
    };

    // Wide fixed-capacity string (value part of an HTTP header, 0x1FC0 bytes).
    class HeaderValue
    {
    public:
        HeaderValue(HeaderValue&& arOther) { FUN_14260ac20(this, &arOther); }
        ~HeaderValue();

        static void FUN_14260ac20(HeaderValue* apThis, HeaderValue* apOther);

        void* pBegin;        // 00
        void* pEnd;          // 08
        void* pCapacity;     // 10
        unsigned __int64 uiLength;  // 18
        wchar_t Local[4048]; // 20
    };

    struct HttpHeader
    {
        __forceinline HttpHeader(HttpHeader&& arOther) : Name(static_cast<HeaderName&&>(arOther.Name)), Value(static_cast<HeaderValue&&>(arOther.Value)) {}

        HeaderName Name;     // 0000
        HeaderValue Value;   // 0080
    };

    class HttpHeaderVector
    {
    public:
        void push_back(HttpHeader&& arHeader) { FUN_1426106d0(this, &arHeader); }
        static void FUN_1426106d0(HttpHeaderVector* apThis, HttpHeader* apHeader);

        HttpHeader* pBegin;     // 00
        HttpHeader* pEnd;       // 08
        HttpHeader* pCapacity;  // 10
    };

    class HttpHeaderList
    {
    public:
        enum { LOCAL_CAPACITY = 16 };

        void PushBack(HttpHeader&& arHeader);
        void MoveToHeap(unsigned __int64 auiCapacity) { FUN_14260e1e0(this, auiCapacity); }
        static void FUN_14260e1e0(HttpHeaderList* apThis, unsigned __int64 auiCapacity);

        HttpHeaderVector Heap;          // 00
        unsigned __int64 uiSize;        // 18
        HttpHeader* GetLocal() { return reinterpret_cast<HttpHeader*>(LocalStorage); }
        char LocalStorage[LOCAL_CAPACITY * sizeof(HttpHeader)];  // 20
    };

    // src: reasoned name (append to a header list with 16 in-place slots that spills into a vector)
    void HttpHeaderList::PushBack(HttpHeader&& arHeader)
    {
        if (Heap.pBegin != Heap.pEnd)
        {
            Heap.push_back(static_cast<HttpHeader&&>(arHeader));
            uiSize = Heap.pEnd - Heap.pBegin;
            return;
        }

        unsigned __int64 uiNewSize = uiSize + 1;
        if (uiNewSize > LOCAL_CAPACITY)
        {
            MoveToHeap(uiNewSize);
            Heap.push_back(static_cast<HttpHeader&&>(arHeader));
            uiSize = Heap.pEnd - Heap.pBegin;
        }
        else
        {
            new (&GetLocal()[uiNewSize - 1]) HttpHeader(static_cast<HttpHeader&&>(arHeader));
            ++uiSize;
        }
    }
}
}   // namespace f4m_1426104d0

// @f4 0x1426105b0
namespace f4m_1426105b0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_14260f870(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_1426105b0(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_14260f870(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_14260f870(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1426105b0

// @f4 0x142610640
namespace f4m_142610640 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void FUN_14260f870(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void FUN_142610640(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            FUN_14260f870(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            FUN_14260f870(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_142610640

// @f4 0x1426106d0
namespace f4m_1426106d0 {
// src: vector reserve symbol and element constructors in the target.

namespace bnet {
template <size_t Capacity>
struct NetStringStorage {
    wchar_t* begin;
    wchar_t* end;
    wchar_t* limit;
    size_t length;
    wchar_t local[Capacity];
};
struct HeaderName : NetStringStorage<48> {
    void FUN_14260aae0(HeaderName& source);
    HeaderName(HeaderName&& source) { FUN_14260aae0(source); }
    void FUN_14260bda0();
    ~HeaderName() { FUN_14260bda0(); }
};
struct HeaderValue : NetStringStorage<4048> {
    void FUN_14260ac20(HeaderValue& source);
    HeaderValue(HeaderValue&& source) { FUN_14260ac20(source); }
};
struct HttpHeader {
    HeaderName name;
    HeaderValue value;
    HttpHeader(HttpHeader&& source)
        : name(std::move(source.name)), value(std::move(source.value)) {}
};
}
static_assert(sizeof(bnet::HttpHeader) == 8256, "HTTP header stride");

class bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector {
public:
    bnet::HttpHeader* first;
    bnet::HttpHeader* last;
    bnet::HttpHeader* limit;

    void _Reserve(size_t extra);
    void push_back(bnet::HttpHeader&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector::push_back(bnet::HttpHeader&& entry)
{
    std::allocator<bnet::HttpHeader> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::HttpHeader> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<bnet::HttpHeader> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_1426106d0

// @f4 0x1426107e0
namespace f4m_1426107e0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void FUN_14260f680(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void FUN_1426107e0(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14260f680(vector, count);
    }
}
}   // namespace f4m_1426107e0

// @f4 0x142610820
namespace f4m_142610820 {
struct _142610820_Item {
    uint8_t data[0x2040];
};

extern "C" void __fastcall FUN_14260f710(void* v, size_t n);


struct _142610820_Vec {
    _142610820_Item* first;
    _142610820_Item* last;
    _142610820_Item* end;

    // src: reasoned name
    void Reserve_142610820(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _142610820_Vec::Reserve_142610820(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x7f01fc07f01fcull) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14260f710(this, n);
    }
}
}   // namespace f4m_142610820

// @f4 0x142610880
namespace f4m_142610880 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142610880(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142610880

// @f4 0x1426108c0
namespace f4m_1426108c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426108c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426108c0

// @f4 0x142610900
namespace f4m_142610900 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142610900(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142610900

// @f4 0x142610940
namespace f4m_142610940 {
// FUN_142610940: 154 bytes.  // src: reasoned (DynFixedString family; sibling 0x1426123e0)
// Resize a fixed-capacity (0x28) string to n bytes.

typedef struct {
    void*  m_p;
    size_t m_len;
    char   m_buf[0x28];
} D;

void FUN_142610940(D* self, size_t n)
{
    size_t cap = 0x28;
    const size_t& clamped = std::min(n, cap);
    if (clamped > cap) {
        memcpy(0, self->m_buf, self->m_len + 1);
    } else if (clamped > self->m_len) {
        memset(self->m_buf + self->m_len, 0, clamped - self->m_len + 1);
    } else {
        self->m_buf[clamped] = 0;
    }

    self->m_len = clamped;
}
}   // namespace f4m_142610940

// @f4 0x1426109e0
namespace f4m_1426109e0 {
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

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void FUN_142609cc0(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_142609cc0(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void FUN_14260f7e0(size_t count);
    void FUN_142610b40(size_t _Newsize);

};

struct FixedWideString_1426109e0 : WideVector
{
    size_t m_size;
    wchar_t m_buffer[2000];

    void FUN_1426109e0(size_t a_newSize);
};

void FixedWideString_1426109e0::FUN_1426109e0(size_t a_newSize)
{
    if (capacity() > 0)
    {
        FUN_142610b40(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 1999)
    {
        FUN_142610b40(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace f4m_1426109e0

// @f4 0x142610a90
namespace f4m_142610a90 {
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

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void FUN_142609cc0(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_142609cc0(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void FUN_14260f7e0(size_t count);
    void FUN_142610b40(size_t _Newsize);

};

struct FixedWideString_142610a90 : WideVector
{
    size_t m_size;
    wchar_t m_buffer[150];

    void FUN_142610a90(size_t a_newSize);
};

void FixedWideString_142610a90::FUN_142610a90(size_t a_newSize)
{
    if (capacity() > 0)
    {
        FUN_142610b40(a_newSize + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > 149)
    {
        FUN_142610b40(a_newSize + 1);
        memcpy(&*begin(), m_buffer, m_size + 1);
        m_size = a_newSize;
        return;
    }
    if (a_newSize > m_size)
    {
        memset(&m_buffer[m_size], 0, a_newSize - m_size + 1);
        m_size = a_newSize;
        return;
    }
    m_buffer[a_newSize] = 0;
    m_size = a_newSize;
}
}   // namespace f4m_142610a90

// @f4 0x142610b40
namespace f4m_142610b40 {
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

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void FUN_142609cc0(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_142609cc0(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void FUN_1425b0dc0();  // _Tidy
    void FUN_14260f7e0(size_t count);
    void FUN_142610b40(size_t newSize);

};

// src: PDB 1.10.155
// std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> >::resize
void WideVector::FUN_142610b40(size_t newSize)
{
    if (newSize < size())
        erase(begin() + newSize, end());
    else if (size() < newSize)
    {
        _Alty allocator(this->_Getal());
        size_t additional = newSize - size();
        if (_Unused_capacity() < additional)
        {
            if (max_size() - size() < additional)
                _Xlen();
            size_t wanted = size() + additional;
            size_t newCapacity = capacity();
            newCapacity = max_size() - newCapacity / 2 < newCapacity ? 0 : newCapacity + newCapacity / 2;
            if (newCapacity < wanted)
                newCapacity = wanted;
            FUN_14260f7e0(newCapacity);
        }
        try
        {
            UninitDefFillN(this->_Mylast, newSize - size(), allocator, std::_Val_type(this->_Mylast), std::_Ptr_cat(this->_Mylast, this->_Mylast));
        }
        catch (...)
        {
            FUN_1425b0dc0();
            throw;
        }
        this->_Mylast += newSize - size();
    }
}
}   // namespace f4m_142610b40

// @f4 0x142610dc0
namespace f4m_142610dc0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142610ea0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142610dc0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142610ea0);
}
}   // namespace f4m_142610dc0

// @f4 0x142610df0
namespace f4m_142610df0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142610ed0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142610df0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142610ed0);
}
}   // namespace f4m_142610df0

// @f4 0x142610e40
namespace f4m_142610e40 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142610e40(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610e40

// @f4 0x142610e70
namespace f4m_142610e70 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142610e70(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610e70

// @f4 0x142610ea0
namespace f4m_142610ea0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142610ea0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610ea0

// @f4 0x142610ed0
namespace f4m_142610ed0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142610ed0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142610ed0

// @f4 0x142610f00
namespace f4m_142610f00 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_142684ef0 { public: _FUN_142684ef0(void*,void*,unsigned int,void*,void*); };
_FUN_142684ef0* FUN_142610f00(void* first,void* second,const unsigned int& third,void* const& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_142684ef0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142610f00

// @f4 0x142610f90
namespace f4m_142610f90 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_142684ff0 { public: _FUN_142684ff0(void*,void*,int,int,void*); };
_FUN_142684ff0* FUN_142610f90(void* first,void* second,const int& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_142684ff0(first,second,third,fourth,fifth);
}
}   // namespace f4m_142610f90
