// src/f4staging/f4blk_141500000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141507190
namespace f4m_141507190 {
// src: PC_PDB_2019 0x141507190

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytesIn) = 0;
    virtual void blockFree(void* p, int numBytesIn) = 0;
};

struct LifoImplementation
{
    uint64_t reserved0;
    uint64_t reserved1;
    uint64_t reserved2;
    uint64_t reserved3;
    uint32_t m_numExternalAllocations; // 0x20
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    LifoImplementation* m_impl;            // 0x08
    const int m_slabSize;                  // 0x10
    void* m_cur;                           // 0x18
    void* m_end;                           // 0x20
    void* m_firstNonLifoEnd;               // 0x28
    void* m_cachedEmptySlab;               // 0x30
    hkMemoryAllocator* m_slabAllocator;    // 0x38
    hkMemoryAllocator* m_largeAllocator;   // 0x40
    hkMemoryAllocator* m_internalAllocator;// 0x48

    void slowBlockFree(void* p, int numBytesIn); // src: PC_PDB_2019 0x141507190
};

void FUN_141507060(hkLifoAllocator* allocator);                       // popNonLifoFrees
void FUN_1415071e0(hkLifoAllocator* allocator, void* p, int aligned); // insertNonLifoFree

void hkLifoAllocator::slowBlockFree(void* p, int numBytesIn)
{
    if (p == nullptr)
        return;

    if (numBytesIn <= m_slabSize)
    {
        int aligned = (numBytesIn + 15) & 0xfffffff0;
        if (static_cast<char*>(p) + aligned == m_cur)
        {
            m_cur = p;
            FUN_141507060(this);
        }
        else
        {
            FUN_1415071e0(this, p, aligned);
        }
    }
    else
    {
        --m_impl->m_numExternalAllocations;
        m_largeAllocator->blockFree(p, numBytesIn);
    }
}
}   // namespace f4m_141507190

// @f4 0x1415071e0
namespace f4m_1415071e0 {
// src: PC_PDB_2019 0x1415071e0

struct hkLifoFreeBlock {
    void* m_start;
    void* m_end;
    int m_slabIndex;
    int m_pad;
};

struct hkLifoImpl {
    hkArrayBase<hkLifoFreeBlock> m_blocks;
    hkArrayBase<void*> m_sortedSlabs;
};

class hkLifoAllocatorAccess : public hkLifoAllocator {
public:
    void FUN_1415071e0(void* pstart, int nbytes);
};

// src: PC_PDB_2019 0x1415071e0
void hkLifoAllocatorAccess::FUN_1415071e0(void* pstart, int nbytes)
{
    int slabIndex = -1;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs.getSize() - 1; i >= 0; --i) {
        uintptr_t delta = (uintptr_t)pstart - (uintptr_t)reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs[i];
        if (delta < (uintptr_t)(intptr_t)m_slabSize) {
            slabIndex = i;
            break;
        }
    }

    void* pend = (char*)pstart + nbytes;
    int insertIndex = 0;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() - 1; i >= 0; --i) {
        hkLifoFreeBlock& block = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks[i];
        if (block.m_slabIndex == slabIndex) {
            if (pstart == block.m_end) {
                block.m_end = pend;
                goto updateTail;
            }
            if (pend == block.m_start) {
                block.m_start = pstart;
                goto updateTail;
            }
            if (pstart > block.m_start) {
                insertIndex = i + 1;
                break;
            }
        } else if (block.m_slabIndex < slabIndex) {
            insertIndex = i + 1;
            break;
        }
    }

    {
        hkLifoFreeBlock* newBlock = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks._expandAt(*m_internalAllocator, insertIndex, 1);
        newBlock->m_start = pstart;
        newBlock->m_end = pend;
        newBlock->m_slabIndex = slabIndex;
    }

updateTail:
    if (reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() != 0) {
        m_firstNonLifoEnd = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.back().m_end;
    } else {
        m_firstNonLifoEnd = 0;
    }
}
}   // namespace f4m_1415071e0

// @f4 0x141507530
namespace f4m_141507530 {
void FUN_14174c980(void*);

void* FUN_141507530(void* apArg1)
{
    FUN_14174c980(apArg1);
    return apArg1;
}
}   // namespace f4m_141507530

// @f4 0x141507550
namespace f4m_141507550 {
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


// src: PC_PDB_2019 0x141507550
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<void*>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141507550

// @f4 0x1415075b0
namespace f4m_1415075b0 {
// src: PC_PDB_2019 0x1415075b0

struct hkMemoryAllocator_1415075b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_1415075b0 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_1415075b0(hkArrayBase_1415075b0* self, hkMemoryAllocator_1415075b0* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_1415075b0

// @f4 0x141507600
namespace f4m_141507600 {
class hkMemoryAllocator;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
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

namespace hkLifoAllocator
{
    namespace Implementation
    {
        struct NonLifoFree
        {
            void* start;
            void* end;
            int slabIndex;
        };
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hkLifoAllocator::Implementation::NonLifoFree* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert);
};

// src: PC_PDB_2019 0x141507600
template <>
hkLifoAllocator::Implementation::NonLifoFree* hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
{
    typedef hkLifoAllocator::Implementation::NonLifoFree NonLifoFree;
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int numToMove = oldSize - index;
    if (newSize > capacity && (m_capacityAndFlags & 0x3fffffff) < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(NonLifoFree));
    }
    hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numToMove * sizeof(NonLifoFree));
    m_size = newSize;
    return m_data + index;
}
}   // namespace f4m_141507600

// @f4 0x1415076b0
namespace f4m_1415076b0 {
// src: PC_PDB_2019 0x1415076b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkLifoAllocator
{
	namespace Implementation
	{
		struct NonLifoFree
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415076b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>;
}   // namespace f4m_1415076b0

// @f4 0x141507700
namespace f4m_141507700 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141507700
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<void*>::_pushBack(hkMemoryAllocator& alloc, void* const& t);
}   // namespace f4m_141507700

// @f4 0x141507750
namespace f4m_141507750 {
struct HashSlot_141507750
{
    uint32_t value;
};

struct HashTable_141507750
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_141507750* slot, void* key, HashTable_141507750* table, int capacity, int mode);

HashSlot_141507750* FUN_141507750(HashTable_141507750* table, HashSlot_141507750* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141507750

// @f4 0x1415077f0
namespace f4m_1415077f0 {
int FUN_1415077f0(__int64, __int64, int p)
{
    return p;
}
}   // namespace f4m_1415077f0

// @f4 0x141507800
namespace f4m_141507800 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_141507800(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141507800

// @f4 0x141507810
namespace f4m_141507810 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int FUN_141507810(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace f4m_141507810

// @f4 0x141507820
namespace f4m_141507820 {
class hkMemoryAllocator
{
public:
    struct MemoryStatistics;
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const;
};

// src: PC_PDB_2019 0x141507820
void hkLifoAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const
{
}
}   // namespace f4m_141507820

// @f4 0x141507830
namespace f4m_141507830 {
// src: PC_PDB_2019 0x141507830  void hkArrayBase<void*>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141507830() const;
};

int hkArrayBase::FUN_141507830() const
{
    return size;
}
}   // namespace f4m_141507830

// @f4 0x141507840
namespace f4m_141507840 {
// src: PC_PDB_2019 0x141507840  int hkArrayBase<void*>::FUN_141507840() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int FUN_141507840() const;
};

int hkArrayBase::FUN_141507840() const
{
    return size;
}
}   // namespace f4m_141507840

// @f4 0x141507850
namespace f4m_141507850 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* FUN_141507850(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m8 == 0);
    return apArg2;
}
}   // namespace f4m_141507850

// @f4 0x141507860
namespace f4m_141507860 {
// src: PC_PDB_2019 0x141507860  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_141507860

// @f4 0x141507870
namespace f4m_141507870 {
// src: PC_PDB_2019 0x141507870  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::FUN_141507870
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void FUN_141507870(int numToRemove);
};

void hkArrayBase::FUN_141507870(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace f4m_141507870

// @f4 0x141507880
namespace f4m_141507880 {
__m128i FUN_141507880(const __m128i& value)
{
    __m128i result = _mm_slli_epi32(value, 1);
    return _mm_srli_epi32(result, 1);
}
}   // namespace f4m_141507880

// @f4 0x1415078a0
namespace f4m_1415078a0 {
class hkSimdFloat32 { public: __m128 m_real; };
class hkVector4f { public: __m128 m_quad; };
class hkMatrix3f
{
public:
    bool isApproximatelyEqualSimd(const hkMatrix3f& m, const hkSimdFloat32& zero) const;
    hkVector4f m_col0, m_col1, m_col2;
};
class hkRotationf : public hkMatrix3f {};

class hkTransformf
{
public:
    bool isApproximatelyEqual(const hkTransformf& t, float zero) const;
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

// src: PC_PDB_2019 0x1415078a0
bool hkTransformf::isApproximatelyEqual(const hkTransformf& t, float zero) const
{
    hkSimdFloat32 sZ;
    sZ.m_real = _mm_shuffle_ps(_mm_load_ss(&zero), _mm_load_ss(&zero), 0);
    if (m_rotation.isApproximatelyEqualSimd(t.m_rotation, sZ)) {
        __m128 diff = _mm_sub_ps(m_translation.m_quad, t.m_translation.m_quad);
    __m128 absDiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(absDiff, sZ.m_real)) & 7) == 7)
            return true;
    }
    return false;
}
}   // namespace f4m_1415078a0

// @f4 0x141507920
namespace f4m_141507920 {
struct Vec4_141507920
{
    float x;   
    float y;   
    float z;   
    float w;   
};

struct Bounds_141507920
{
    Vec4_141507920 unk00;   
    Vec4_141507920 unk10;   
    Vec4_141507920 unk20;   
    Vec4_141507920 unk30;   
};

int FUN_141507920(const Bounds_141507920* a, const Bounds_141507920* b, const Vec4_141507920* tolerance)
{
    __m128 d3 = _mm_sub_ps(*(const __m128*)&b->unk30, *(const __m128*)&a->unk30);
    __m128 d2 = _mm_sub_ps(*(const __m128*)&b->unk20, *(const __m128*)&a->unk20);
    __m128 d1 = _mm_sub_ps(*(const __m128*)&b->unk10, *(const __m128*)&a->unk10);

    d3 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d3), 1), 1));
    d2 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d2), 1), 1));
    d1 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d1), 1), 1));

    __m128 m2 = _mm_max_ps(d2, d3);

    __m128 d0 = _mm_sub_ps(*(const __m128*)&b->unk00, *(const __m128*)&a->unk00);
    d0 = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d0), 1), 1));

    __m128 m0 = _mm_max_ps(d0, d1);
    m0 = _mm_max_ps(m0, m2);

    __m128 cmp = _mm_cmple_ps(m0, *(const __m128*)tolerance);
    int mask = _mm_movemask_ps(cmp) & 7;
    return mask == 7;
}
}   // namespace f4m_141507920

// @f4 0x141507a10
namespace f4m_141507a10 {
typedef __int64 hkLong;

class hkVector4f
{
public:
    void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

class hkMatrix3f
{
public:
    const hkVector4f& getColumn(int i) const { return (&m_col0)[i]; }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    const hkRotationf& getRotation() const { return m_rotation; }

    const hkVector4f& getColumn(int i) const { return (&m_rotation.m_col0)[i]; }

    hkVector4f& getColumn(int i) { return (&m_rotation.m_col0)[i]; }

    void setMul(const hkTransformf& aTb, const hkTransformf& bTc);

    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

namespace hkVector4fUtil
{
    __forceinline void rotatePoints(const hkMatrix3f& t, const hkVector4f* vectorsIn, int numVectors, hkVector4f* vectorsOut)
    {
        const __m128 c0 = t.getColumn(0).m_quad;
        const __m128 c1 = t.getColumn(1).m_quad;
        const __m128 c2 = t.getColumn(2).m_quad;
        __int64 i = numVectors - 1;
        const hkVector4f* pIn = vectorsIn + i;
        const hkLong offset = (const char*)vectorsOut - (const char*)vectorsIn;
        for (; i >= 0; --i, --pIn)
        {
            const __m128 b = pIn->m_quad;
            const __m128 x = _mm_shuffle_ps(b, b, _MM_SHUFFLE(0, 0, 0, 0));
            const __m128 y = _mm_shuffle_ps(b, b, _MM_SHUFFLE(1, 1, 1, 1));
            const __m128 z = _mm_shuffle_ps(b, b, _MM_SHUFFLE(2, 2, 2, 2));
            ((hkVector4f*)((char*)pIn + offset))->m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));
        }
    }
}

// src: PC_PDB_2019 0x141507a10 (Havok/Common/Base/Math/Matrix/hkTransformf.cpp)
void hkTransformf::setMul(const hkTransformf& aTb, const hkTransformf& bTc)
{
    hkVector4fUtil::rotatePoints(aTb.getRotation(), &bTc.getColumn(0), 4, &getColumn(0));
    m_translation.add(aTb.m_translation);
}
}   // namespace f4m_141507a10

// @f4 0x141507d90
namespace f4m_141507d90 {
extern __m128 DAT_143828480;

class hkVector4f { public: float m_values[4]; };
class hkRotationf { public: hkVector4f m_columns[3]; };
class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    void get4x4ColumnMajor(double* d) const;
};

// src: PC_PDB_2019 0x141507d90
void hkTransformf::get4x4ColumnMajor(double* d) const
{
    __m128 c0 = _mm_load_ps((const float*)m_rotation.m_columns[0].m_values);
    __m128 c1 = _mm_load_ps((const float*)m_rotation.m_columns[1].m_values);
    __m128 c2 = _mm_load_ps((const float*)m_rotation.m_columns[2].m_values);
    __m128 t  = _mm_load_ps((const float*)m_translation.m_values);

    c0 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(c0), 4), 4));
    c1 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(c1), 4), 4));
    c2 = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(c2), 4), 4));

    __m128 hi = _mm_unpackhi_ps(t, DAT_143828480);
    t = _mm_shuffle_ps(t, hi, 0xc4);

    _mm_store_pd(d,      _mm_cvtps_pd(c0));
    _mm_store_pd(d + 2,  _mm_cvtps_pd(_mm_movehl_ps(c0, c0)));
    _mm_store_pd(d + 4,  _mm_cvtps_pd(c1));
    _mm_store_pd(d + 6,  _mm_cvtps_pd(_mm_movehl_ps(c1, c1)));
    _mm_store_pd(d + 8,  _mm_cvtps_pd(c2));
    _mm_store_pd(d + 10, _mm_cvtps_pd(_mm_movehl_ps(c2, c2)));
    _mm_store_pd(d + 12, _mm_cvtps_pd(t));
    _mm_store_pd(d + 14, _mm_cvtps_pd(_mm_movehl_ps(t, t)));
}
}   // namespace f4m_141507d90

// @f4 0x141507e80
#pragma push_macro("g_vectorfConstants")
namespace f4m_141507e80 {
#define g_vectorfConstants DAT_143828450

// src: PC_PDB_2019 0x141507e80
void setTransformFromDoubleColumns(hkTransformf* __restrict transform, const double* input)
{
    hkVector4f col0, col1, col2, col3;
    col0.load<4>(input + 0);
    col1.load<4>(input + 4);
    col2.load<4>(input + 8);
    col3.load<4>(input + 12);
    col0.zeroComponent<3>();
    col1.zeroComponent<3>();
    col2.zeroComponent<3>();
    col3.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    transform->getRotation().setCols(col0, col1, col2);
    transform->setTranslation(col3);
}
}   // namespace f4m_141507e80
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141507fe0
namespace f4m_141507fe0 {
struct Transform_141507fe0
{
    uint8_t unk00[0x30];
    float x;      
    float y;      
    float z;      
    float w;      
};

bool FUN_1416a3a50(void* object);

bool FUN_141507fe0(void* object)
{
    Transform_141507fe0* transform = (Transform_141507fe0*)object;
    __m128 v = _mm_load_ps(&transform->x);
    int mask = _mm_movemask_ps(_mm_cmpord_ps(v, v)) & 7;
    if (mask == 7)
    {
        if (FUN_1416a3a50(object))
            return true;
    }
    return false;
}
}   // namespace f4m_141507fe0
