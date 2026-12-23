// src/f4staging/f4blk_142630000_a_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>

// @f4 0x14263a020
namespace f4m_14263a020 {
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

namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<C, Alloc> m_dynamicBuffer;
    unsigned __int64 m_length;
    C m_buffer[N];

    FixedString(FixedString&& arOther) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (arOther.UsesDynamicBuffer()) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else if (arOther.UsesInlineBuffer()) {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
    }

    FixedString& operator=(FixedString&& arOther)
    {
        Clear();
        if (arOther.UsesDynamicBuffer()) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else if (arOther.UsesInlineBuffer()) {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
        return *this;
    }

    bool UsesDynamicBuffer() const { return m_dynamicBuffer.capacity() != 0; }
    bool UsesInlineBuffer() const { return m_dynamicBuffer.capacity() == 0; }

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};
}
}

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > FixedStringT;

void FUN_142639a30(FixedStringT* apFirst, __int64 aiHole, __int64 aiBottom, FixedStringT&& arValue);

void FUN_14263a020(FixedStringT* apFirst, FixedStringT* apLast, __int64* apDiff, FixedStringT* apValue)
{
    __int64 iBottom = apLast - apFirst;
    for (__int64 iHole = iBottom / 2; 0 < iHole;) {
        --iHole;
        FixedStringT kValue(std::move(*(apFirst + iHole)));
        FUN_142639a30(apFirst, iHole, iBottom, std::move(kValue));
    }
}
}   // namespace f4m_14263a020

// @f4 0x14263a560
namespace f4m_14263a560 {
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

namespace _detail
{
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    std::vector<C, Alloc> m_dynamicBuffer;
    unsigned __int64 m_length;
    C m_buffer[N];

    FixedString(FixedString&& arOther) : m_length(0)
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
        if (arOther.m_dynamicBuffer.capacity() != 0) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
    }

    FixedString& operator=(FixedString&& arOther)
    {
        Clear();
        if (arOther.m_dynamicBuffer.capacity() != 0) {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        } else {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.Clear();
        return *this;
    }

    void Clear()
    {
        m_length = 0;
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

private:
    void Append(const C* apData, size_t auiCount);
};
}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};
}
}

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > FixedStringT;

void FUN_142639a30(FixedStringT* apFirst, __int64 aiHole, __int64 aiBottom, FixedStringT&& arValue);

void FUN_14263a560(FixedStringT* apFirst, FixedStringT* apLast, FixedStringT* apValue)
{
    FixedStringT kValue(std::move(*(apLast - 1)));
    *(apLast - 1) = std::move(*apFirst);
    FUN_142639a30(apFirst, 0, (apLast - 1) - apFirst, std::move(kValue));
}
}   // namespace f4m_14263a560
