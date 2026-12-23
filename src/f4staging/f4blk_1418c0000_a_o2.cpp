// src/f4staging/f4blk_1418c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x1418ca320
namespace f4m_1418ca320 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    // this += a * b
    void addMul(const __m128 a, const hkVector4f& b) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a, b.m_quad)); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);

    void setMul(const hkMatrixfNm& a, const hkMatrixfNm& b);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Broadcasts lane I of v.
template<int I>
static inline __m128 broadcast(const hkVector4f& v)
{
    return _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
}

// Sets this to a * b (a.numRows x b.numCols).
// src: PC_PDB_2019 0x1418ca320
void hkMatrixfNm::setMul(const hkMatrixfNm& a, const hkMatrixfNm& b)
{
    setSize(a.m_numRows, b.m_numCols);
    const int innerSize = b.m_numRows;
    const int numRowVecs = (a.m_numRows + 3) >> 2;
    hkVector4f* dst = m_elements.begin();
    const hkVector4f* bColumn = b.m_elements.begin();
    const int numBlocks = innerSize >> 2;
    const int remainder = innerSize & 3;
    const int bColumnStride = (innerSize + 3) >> 2;
    for (int c = 0; c < b.m_numCols; c++)
    {
        for (int i = 0; i < numRowVecs; i++)
        {
            const hkVector4f* col = a.m_elements.begin() + i;
            const hkVector4f* src = bColumn;
            hkVector4f total;
            total.setZero();
            for (int j = 0; j < numBlocks; j++)
            {
                const hkVector4f bv = *src++;
                total.addMul(broadcast<0>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<1>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<2>(bv), *col);
                col += numRowVecs;
                total.addMul(broadcast<3>(bv), *col);
                col += numRowVecs;
            }
            if (remainder)
            {
                const hkVector4f bv = *src;
                switch (remainder)
                {
                case 3:
                    total.addMul(broadcast<2>(bv), col[numRowVecs * 2]);
                case 2:
                    total.addMul(broadcast<1>(bv), col[numRowVecs]);
                case 1:
                    total.addMul(broadcast<0>(bv), col[0]);
                default:
                    break;
                }
            }
            *dst++ = total;
        }
        bColumn += bColumnStride;
    }
}
}   // namespace f4m_1418ca320

// @f4 0x1418ca6f0
namespace f4m_1418ca6f0 {
// The heap allocator singleton used by hkArray; its virtual table holds the
// allocate and deallocate entry points at the offsets the game calls through.
struct AllocatorVTable
{
    void* reserved[3];
    void* (*allocate)(void* allocator, int* bytesInOut);
    void (*deallocate)(void* allocator, void* block, int bytes);
};
struct Allocator
{
    AllocatorVTable* vtable;
};
extern Allocator DAT_14382a4d0;

// hkArray's 16-byte element, copied with one aligned vector move.
typedef __m128 hkVector4f;

// hkArray with the capacity/flag word used by the Havok container.
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray()
    {
        m_data = nullptr;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }

    __forceinline hkArray& operator=(const hkArray& rhs)
    {
        if ((m_capacityAndFlags & 0x3fffffff) < rhs.m_size)
        {
            if (m_capacityAndFlags >= 0)
            {
                int oldBytes = (m_capacityAndFlags & 0x3fffffff) * 16;
                DAT_14382a4d0.vtable->deallocate(&DAT_14382a4d0, m_data, oldBytes);
            }
            int bytes = rhs.m_size * 16;
            void* block = DAT_14382a4d0.vtable->allocate(&DAT_14382a4d0, &bytes);
            m_data = static_cast<T*>(block);
            m_capacityAndFlags = bytes / 16;
        }
        int n = rhs.m_size;
        m_size = n;
        T* dst = m_data;
        T* src = rhs.m_data;
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
        return *this;
    }
};

class hkMatrixfNm
{
public:
    hkArray<hkVector4f> m_elements;
    int m_numRows;
    int m_numCols;

    hkMatrixfNm(const hkMatrixfNm& rhs);
};

// src: PC_PDB_2019 0x1418ca6f0
hkMatrixfNm::hkMatrixfNm(const hkMatrixfNm& rhs)
{
    m_numCols = rhs.m_numCols;
    m_numRows = rhs.m_numRows;
    m_elements = rhs.m_elements;
}
}   // namespace f4m_1418ca6f0

// @f4 0x1418ca7d0
namespace f4m_1418ca7d0 {
class hkMemoryAllocator;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};
class hkVector4f { public: float m_f[4]; };
template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    __forceinline void reserve(int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    __forceinline void setSize(int n) {
        reserve(n);
        m_size = n;
    }
    T* begin() { return m_data; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkMatrixfNm {
public:
    hkMatrixfNm(int numRows, int numCols, const float* values);
protected:
    static void _setValues(int numRows, int numCols, const float* values, hkVector4f* vecsOut);
public:
    hkArray<hkVector4f> m_elements;   // 00
    int m_numRows;                    // 10
    int m_numCols;                    // 14
};

// src: PC_PDB_2019 0x1418ca7d0
hkMatrixfNm::hkMatrixfNm(int numRows, int numCols, const float* values) {
    m_numCols = numCols;
    m_numRows = numRows;
    if (numRows > 0 && numCols > 0) {
        const int numEle = ((numRows + 3) >> 2) * numCols;
        m_elements.setSize(numEle);
        _setValues(numRows, numCols, values, m_elements.begin());
    }
}
}   // namespace f4m_1418ca7d0

// @f4 0x1418ca890
namespace f4m_1418ca890 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* begin() { return m_data; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(this), n); }
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
protected:
    void _setSize(int numRows, int numCols);

public:
    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Resizes the storage for numRows x numCols and zeroes the last (padded) vector of each column.
// src: PC_PDB_2019 0x1418ca890
void hkMatrixfNm::_setSize(int numRows, int numCols)
{
    const int numVecRows = (numRows + 3) >> 2;
    const int size = numVecRows * numCols;
    if (size > 0)
    {
        m_elements.setSize(size);
        // (the original tests the column count here, not the row count)
        if (numCols & 3)
        {
            hkVector4f* end = m_elements.begin() + size;
            for (hkVector4f* v = m_elements.begin() + numVecRows - 1; v < end; v += numVecRows)
            {
                v->setZero();
            }
        }
    }
    m_numCols = numCols;
    m_numRows = numRows;
}
}   // namespace f4m_1418ca890

// @f4 0x1418ca960
namespace f4m_1418ca960 {
typedef float hkReal;
typedef unsigned __int64 hkUlong;

// Lane-mask bits that keep the first n lanes, indexed by n (0..3).
extern const int DAT_142dd0010[4];
// The 16 lane masks (four 32-bit words each), indexed by their bit pattern.
extern const unsigned int DAT_142dcff10[64];

// Byte copy (the symbol map names this address hkString::memSet).
void FUN_1416550a0(void* dst, const void* src, int numBytes);

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrixfNm
{
protected:
    static void _setValues(int numRows, int numCols, const hkReal* v, hkVector4f* dst);
};

// Copies a column-major numRows x numCols block of reals into padded column vectors, zeroing the padding.
// src: PC_PDB_2019 0x1418ca960
void hkMatrixfNm::_setValues(int numRows, int numCols, const hkReal* v, hkVector4f* dst)
{
    const int numVecRows = (numRows + 3) >> 2;
    if ((numRows & 3) == 0)
    {
        FUN_1416550a0(dst, v, numVecRows * numCols * static_cast<int>(sizeof(hkVector4f)));
        return;
    }

    const __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142dcff10[DAT_142dd0010[numRows & 3] * 4]));
    for (int c = 0; c < numCols; c++)
    {
        hkVector4f* end = dst + numVecRows;
        if ((hkUlong(v) & 0xf) == 0)
        {
            const hkVector4f* src = reinterpret_cast<const hkVector4f*>(v);
            while (dst != end)
            {
                *dst++ = *src++;
            }
        }
        else
        {
            const hkReal* src = v;
            while (dst != end)
            {
                dst->m_quad = _mm_loadu_ps(src);
                dst++;
                src += 4;
            }
        }
        dst[-1].m_quad = _mm_and_ps(dst[-1].m_quad, mask);
        v += numRows;
    }
}
}   // namespace f4m_1418ca960

// @f4 0x1418cab40
namespace f4m_1418cab40 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418cab40)

struct hkMemoryAllocator_1418cab40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1418cab40 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418cab40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418cab40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418cab40<Elem_1418cab40>;
}   // namespace f4m_1418cab40

// @f4 0x1418cabb0
namespace f4m_1418cabb0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1418cabb0(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418cabb0

// @f4 0x1418cac10
namespace f4m_1418cac10 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() { releaseMemory(); }
    void releaseMemory() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, unsigned N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray();
    T m_storage[N];
};

// src: PC_PDB_2019 0x1418cac10
template <>
hkInplaceArray<float*, 32, hkContainerHeapAllocator>::~hkInplaceArray() {
}
}   // namespace f4m_1418cac10

// @f4 0x1418cad60
namespace f4m_1418cad60 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1418cad60(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1418cad60

// @f4 0x1418cadc0
namespace f4m_1418cadc0 {
struct HashSlot_1418cadc0
{
    uint32_t value;
};

struct HashTable_1418cadc0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1418cadc0* slot, void* key, HashTable_1418cadc0* table, int capacity, int mode);

HashSlot_1418cadc0* FUN_1418cadc0(HashTable_1418cadc0* table, HashSlot_1418cadc0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418cadc0

// @f4 0x1418cae10
namespace f4m_1418cae10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418cae10 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418cae10
template <>
void hkArrayBase<Elem_1418cae10>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418cae10)));
    }
    m_size = n;
}
}   // namespace f4m_1418cae10

// @f4 0x1418cae80
namespace f4m_1418cae80 {
// src: PC_PDB_2019 0x1418cae80
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(T* p, int numElem) { bufFree(p, numElem * int(sizeof(T))); }
};

// The heap allocator behind hkContainerHeapAllocator (unnamed in the symbol map).
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};


namespace hkArrayUtil {
template <typename T>
inline void destruct(T* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~T();
}
}

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate() { this->_clearAndDeallocate(Allocator::get()); }
};

template void hkArray<float*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_1418cae80

// @f4 0x1418cafa0
namespace f4m_1418cafa0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_1418cafa0 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_1418cafa0 {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x1418cafa0
template <>
void hkArray<Elem_1418cafa0, Alloc_1418cafa0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418cafa0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418cafa0)));
    }
    m_size = n;
}
}   // namespace f4m_1418cafa0
