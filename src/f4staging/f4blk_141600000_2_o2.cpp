// src/f4staging/f4blk_141600000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <emmintrin.h>

// @f4 0x141602000
namespace f4m_141602000 {
struct hkByteArray_141602000
{
    char* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

extern char DAT_14382a4d0;
void FUN_1414d7140(int* result, void* info, hkByteArray_141602000* array, int newCapacity, int elemSize);

void FUN_141602000(hkByteArray_141602000* array, int newSize, const char* fill)
{
    int capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int result;
        int doubled = capacity * 2;
        int newCap = newSize < doubled ? doubled : newSize;
        FUN_1414d7140(&result, &DAT_14382a4d0, array, newCap, 1);
    }
    int count = newSize - array->size;
    char* p = array->data + array->size;
    for (int i = 0; i < count; ++i)
        p[i] = *fill;
    array->size = newSize;
}
}   // namespace f4m_141602000

// @f4 0x141602090
namespace f4m_141602090 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141602090(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 4);
    }
    self->m_size = numElem;
}
}   // namespace f4m_141602090

// @f4 0x1416020f0
namespace f4m_1416020f0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1416020f0(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_1416020f0

// @f4 0x141602190
namespace f4m_141602190 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141602190(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace f4m_141602190

// @f4 0x141602230
namespace f4m_141602230 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141602230(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 4);
    }
    self->m_size = numElem;
}
}   // namespace f4m_141602230

// @f4 0x141602290
namespace f4m_141602290 {
struct hkArray_141602290
{
    char* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

extern char DAT_14382a4d0;
void FUN_1414d7140(int* result, void* info, hkArray_141602290* array, int newCapacity, int elemSize);

void FUN_141602290(hkArray_141602290* array, int newSize)
{
    int capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int result;
        int doubled = capacity * 2;
        int newCap = newSize < doubled ? doubled : newSize;
        FUN_1414d7140(&result, &DAT_14382a4d0, array, newCap, 5);
    }
    array->size = newSize;
}
}   // namespace f4m_141602290

// @f4 0x1416022f0
namespace f4m_1416022f0 {
// hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::setSize (0x1416022f0): the header's force-inlined
// setSize (hkArrayBase::_setSize: reserve, then default-construct the new links) kept out of line for this array.



enum
{
    HK_INVALID_INDEX = -1
};

// Three links of a static mesh tree node; a new node is unlinked (all -1).
struct hkcdStaticMeshTreeBase
{
    struct Links
    {
        hkInt32 m_parent;
        hkInt32 m_left;

        // Q14: the constructor stores the right link one byte at a time, so the field is also declared as four bytes.
        union
        {
            hkInt32 m_right;
            struct
            {
                hkUint8 m_rightByte0;
                hkUint8 m_rightByte1;
                hkUint8 m_rightByte2;
                hkUint8 m_rightByte3;
            };
        };

        Links() : m_parent(HK_INVALID_INDEX), m_left(HK_INVALID_INDEX), m_rightByte0(0xff), m_rightByte1(0xff),
                  m_rightByte2(0xff), m_rightByte3(0xff) {}
    };
};

// The links array; its out-of-line copy of the header's force-inlined setSize is 0x1416022f0.
struct hkcdLinksArray : hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>
{
    void FUN_1416022f0(int size);
};

// hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::setSize, kept out of line for this array.
void hkcdLinksArray::FUN_1416022f0(int size)
{
    hkArrayBase<hkcdStaticMeshTreeBase::Links>::_reserve(AllocatorType().get(this), size);

    // Q14: the new links are constructed by an unsigned index; the signed count only guards the loop.
    int count = size - m_size;
    hkcdStaticMeshTreeBase::Links* t = m_data + m_size;
    if (count > 0)
    {
        for (unsigned int i = 0; i < (unsigned int)count; ++i)
        {
            new (t + i) hkcdStaticMeshTreeBase::Links();
        }
    }
    m_size = size;
}
}   // namespace f4m_1416022f0

// @f4 0x141602380
namespace f4m_141602380 {
struct ArrayAllocator;
struct ConstraintRecord;
struct ConstraintArray;

extern ArrayAllocator DAT_14382a4d0;
void FUN_1414d7140(int32_t* result, ArrayAllocator* allocator,
                  ConstraintArray* array, int32_t capacity, int32_t elementSize);

struct ConstraintArray
{
    ConstraintRecord* entries;
    int32_t size;
    int32_t capacityAndFlags;

    void FUN_141602380(int32_t count);
};

void ConstraintArray::FUN_141602380(int32_t count)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < count)
    {
        const int32_t grownCapacity = capacity * 2;
        int32_t result;
        FUN_1414d7140(&result, &DAT_14382a4d0, this,
                      count < grownCapacity ? grownCapacity : count, 0x70);
    }
    size = count;
}
}   // namespace f4m_141602380

// @f4 0x1416023e0
namespace f4m_1416023e0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1416023e0(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 4);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1416023e0

// @f4 0x141602440
namespace f4m_141602440 {
struct SizedArray {
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct GrowResult {
    uint32_t status;
};

extern const uint8_t DAT_14382a4d0[];
void FUN_1414d7140(GrowResult* result, const void* heap, SizedArray* array, int32_t capacity, uint32_t elementSize);

// Sets the array's size, first growing the 12-byte-element buffer (at least doubling it) when needed.
void FUN_141602440(SizedArray* array, int32_t size) {
    int32_t capacity = static_cast<int32_t>(array->capacityAndFlags & 0x3fffffff);
    if (capacity < size) {
        int32_t doubled = capacity * 2;
        GrowResult result;
        FUN_1414d7140(&result, DAT_14382a4d0, array, size < doubled ? doubled : size, 12);
    }
    array->size = size;
}
}   // namespace f4m_141602440

// @f4 0x1416024a0
namespace f4m_1416024a0 {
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
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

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
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1416024a0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


class hkVector4f
{
public:
    void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
        mask = _mm_shuffle_epi32(mask, 0x0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

// The (HK_REAL_MAX x4) hkVector4f constant in the game's data.
extern const hkVector4f DAT_143828660;

class hkAabb
{
public:
    void setEmpty()
    {
        m_min.m_quad = DAT_143828660.m_quad;
        m_max.setNeg4(m_min);
    }

    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // A 4-byte compressed tree node.
    struct Codec3Axis4
    {
        unsigned char m_xyz[3];
        unsigned char m_data;
    };
}

class hkcdStaticMeshTreeBase
{
public:
    struct Section
    {
        Section()
        {
            m_domain.setEmpty();
        }

        hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator> m_nodes;
        hkAabb                                                         m_domain;
        uint64_t                                                       unk30;
        uint64_t                                                       unk38;
        uint64_t                                                       unk40;
        uint64_t                                                       unk48;
        uint64_t                                                       unk50;
        uint64_t                                                       unk58;
    };
};

template void hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_1416024a0

// @f4 0x1416025e0
namespace f4m_1416025e0 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_1416025e0(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    self->m_size = numElem;
}
}   // namespace f4m_1416025e0

// @f4 0x141602640
namespace f4m_141602640 {
struct Allocator;extern Allocator DAT_14382a4d0;
struct Element {void* data;int count,capacity;Element():data(0),count(0),capacity(-1){}void FUN_1416dc710(Allocator*);void FUN_1416dc570();~Element(){FUN_1416dc710(&DAT_14382a4d0);FUN_1416dc570();}};
struct Array_FUN_141602640;void FUN_1414d7140(int*,Allocator*,Array_FUN_141602640*,int,int);
struct Array_FUN_141602640 {Element* data;int count,capacity;void FUN_141602640(int);};
void Array_FUN_141602640::FUN_141602640(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;FUN_1414d7140(&status,&DAT_14382a4d0,this,next,16);}int removed=count-n;Element* end=data+n;while(--removed>=0)end[removed].~Element();int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace f4m_141602640

// @f4 0x141602720
namespace f4m_141602720 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141602720(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace f4m_141602720

// @f4 0x141602780
namespace f4m_141602780 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void FUN_141602780(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        FUN_1414d7140(&res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    self->m_size = numElem;
}
}   // namespace f4m_141602780
