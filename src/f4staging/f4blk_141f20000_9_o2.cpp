// src/f4staging/f4blk_141f20000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f29070
namespace f4m_141f29070 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum b) { m_enum = b; }
    __forceinline hkResult& operator=(hkResultEnum e) { m_enum = e; return *this; }
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    __forceinline hkResult reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(Element));
        }
        return HK_SUCCESS;
    }

    __forceinline Element* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
    {
        const int newsize = numtoinsert + m_size;
        const int numtomove = m_size - index;
        if (newsize > getCapacity())
        {
            reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numtomove * sizeof(Element));
        m_size = newsize;
        return m_data + index;
    }
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    int* expandAt(int i, int n);
};

// src: PC_PDB_2019 0x141f29070
template <>
int* hkArray<int, hkContainerHeapAllocator>::expandAt(int i, int n)
{
    return _expandAt(DAT_14382a4d0, i, n);
}
}   // namespace f4m_141f29070

// @f4 0x141f29120
namespace f4m_141f29120 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    T* expandBy(int n);
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { int64_t m_iEqn[4]; double m_dEqn[4]; }; }
typedef hkcdPlanarGeometryPrimitives::Plane GPlane;

// src: PC_PDB_2019 0x141f29120
template <>
GPlane* hkArray<GPlane, hkContainerHeapAllocator>::expandBy(int n) {
    const int oldSize = this->m_size;
    this->_reserve(hkContainerHeapAllocator::get(), oldSize + n);
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace f4m_141f29120

// @f4 0x141f291a0
namespace f4m_141f291a0 {
extern void* DAT_14382a4d0;

void FUN_1414d72a0(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct HashTable_141f291a0
{
    void* entries;                     
    uint32_t count;                    
    uint32_t capacityBits;             
};

void FUN_141f291a0(HashTable_141f291a0* table, uint32_t count, uint32_t grow)
{
    uint32_t newCapacity;
    if (grow != 0)
    {
        newCapacity = count + table->count;
    }
    else
    {
        uint32_t v = count - 1 + table->count;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(table->capacityBits & 0x3fffffff))
    {
        FUN_1414d72a0(&DAT_14382a4d0, table, 0x40, 0, newCapacity);
    }
}
}   // namespace f4m_141f291a0

// @f4 0x141f29210
namespace f4m_141f29210 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f29210 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f29210 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f29210
template <>
hkResult hkArray<Elem_141f29210, Alloc_141f29210>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141f29210::get(), this, newCap, static_cast<int>(sizeof(Elem_141f29210)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f29210

// @f4 0x141f29270
namespace f4m_141f29270 {
// addr: 0x141f29270
// src: Fallout standard vector store implementation

struct DataBlock_141f29270_141f29270 {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};

void FUN_141f29270(DataBlock_141f29270_141f29270* dst, uint64_t rdx, uint64_t r8, uint64_t r9, uint64_t stack50)
{
    __m128i x0;
    x0.m128i_u64[0] = rdx;
    x0.m128i_u64[1] = r8;
    
    __m128i x1;
    x1.m128i_u64[0] = r9;
    x1.m128i_u64[1] = stack50;

    _mm_store_si128((__m128i*)&dst->v0, x0);
    _mm_store_si128((__m128i*)&dst->v2, x1);
}
}   // namespace f4m_141f29270

// @f4 0x141f29e70
namespace f4m_141f29e70 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f29e70 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f29e70 {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f29e70
template <>
void hkArray<Elem_141f29e70, Alloc_141f29e70>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f29e70::get(), this, newCap, static_cast<int>(sizeof(Elem_141f29e70)));
    }
    m_size = n;
}
}   // namespace f4m_141f29e70
