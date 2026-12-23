// src/f4staging/f4blk_1428f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1428f1d80
namespace f4m_1428f1d80 {
// Appends one element to an Umbra array of integers, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f1d80
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<int>::pushBack(const int& element);
}
}   // namespace f4m_1428f1d80

// @f4 0x1428f1ea0
namespace f4m_1428f1ea0 {
namespace Umbra { class OutOfMemoryException {}; }

struct BoundsRecord {
    uint32_t a[8];
    uint64_t b;
    uint64_t c;
    BoundsRecord& operator=(const BoundsRecord& o)
    {
        a[0] = o.a[0]; a[1] = o.a[1]; a[2] = o.a[2]; a[3] = o.a[3];
        a[4] = o.a[4]; a[5] = o.a[5]; a[6] = o.a[6]; a[7] = o.a[7];
        const uint64_t* tail = (const uint64_t*)((const char*)&o + 0x20);
        b = tail[0]; c = tail[1];
        return *this;
    }
};

class IAllocator {
public:
    virtual void* Reserved();
    virtual void* Allocate(size_t size, size_t align);
    virtual void Free(void* p);
};

struct BoundsRecordArray {
    IAllocator* mAllocator;
    BoundsRecord* mData;
    int mCapacity;
    int mSize;
    bool pushBack(BoundsRecord& rec);
};

BoundsRecord* ConstructBoundsRecords(void* arr, void* mem, int n);
void FUN_1428e9150(BoundsRecord* dst, BoundsRecord* src, int count);

template <class T> const T& Min(const T& a, const T& b) { return a <= b ? a : b; }
template <class T> const T& Max(const T& a, const T& b) { return !(a < b) ? a : b; }

// pushBack on the record array // src: PDB 1.10.155
bool BoundsRecordArray::pushBack(BoundsRecord& rec)
{
    int* pSize = &mSize;
    int oldSize = *pSize;
    int newSize = oldSize + 1;
    if (newSize > mCapacity) {
        int cap = Max(16, newSize * 2);
        void* mem = mAllocator->Allocate((size_t)cap * 48 + 16, 0);
        if (!mem) {
            throw Umbra::OutOfMemoryException();
        }
        BoundsRecord* fresh = ConstructBoundsRecords(this, mem, cap);
        mCapacity = cap;
        if (fresh) {
            if (mData) {
                if (*pSize)
                    FUN_1428e9150(fresh, mData, Min(*pSize, newSize));
                if (mData)
                    mAllocator->Free((char*)mData - 16);
            }
            mData = fresh;
        }
    }
    *pSize = newSize;
    mData[oldSize] = rec;
    return true;
}
}   // namespace f4m_1428f1ea0
