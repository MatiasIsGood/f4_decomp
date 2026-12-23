#include "f4_common.h"
#include <vector>

// Stateless allocator of the bnet StdAllocator kind. Neutral name: this erase copy's element type /
// allocator are not in the symbol map (the char/bnet::_impl::StdAllocator and unsigned char/std::allocator
// copies are bound to 0x14259a190 / 0x142933e70), so the exact instantiation is unknown.
template <class T>
class ByteAllocator_14261ea50
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef ByteAllocator_14261ea50<U> other; };

    ByteAllocator_14261ea50() {}
    template <class U> ByteAllocator_14261ea50(const ByteAllocator_14261ea50<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const ByteAllocator_14261ea50<T>&, const ByteAllocator_14261ea50<U>&) { return true; }
template <class T, class U> bool operator!=(const ByteAllocator_14261ea50<T>&, const ByteAllocator_14261ea50<U>&) { return false; }

typedef std::vector<char, ByteAllocator_14261ea50<char> > ByteVector_14261ea50;

// MSVC 2012 <vector> vector::erase(const_iterator, const_iterator), byte-vector instantiation
template ByteVector_14261ea50::iterator ByteVector_14261ea50::erase(ByteVector_14261ea50::const_iterator, ByteVector_14261ea50::const_iterator);
