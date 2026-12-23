// src/f4staging/f4blk_141840000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x14184b140
namespace f4m_14184b140 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_14184b140 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_14184b140 {
    uint8_t unk00[4];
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

// src: PC_PDB_2019 0x14184b140
template <>
void hkArray<Elem_14184b140, Alloc_14184b140>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14184b140::get(), this, newCap, static_cast<int>(sizeof(Elem_14184b140)));
    }
    m_size = n;
}
}   // namespace f4m_14184b140

// @f4 0x14184b1a0
namespace f4m_14184b1a0 {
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

    // Copies tcopy into n elements (the POD path assigns).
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

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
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
    // src: PC_PDB_2019 0x14184b1a0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<bool, hkContainerHeapAllocator>::setSize(int n, bool const& fill);
}   // namespace f4m_14184b1a0

// @f4 0x14184b230
namespace f4m_14184b230 {
struct hkcdSimdTree {
    struct IParallelBuild;

    struct BuildContext {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;
        int m_numLevelToUnfold;
        int m_log2ClusterSize;
        int m_singlePassThreshold;
        bool m_refitOnly;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    };
};

namespace hkcdSimdTreeUtils {
struct Build {
    struct Range {
        int m_origin;
        int m_size;
        int m_root;
    };

    static void splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                           int minItems, Range* __restrict lRange, Range* __restrict rRange);
};

// src: PC_PDB_2019 0x14184b230
void Build::splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                       int minItems, Range* __restrict lRange, Range* __restrict rRange)
{
    const int size = range.m_size;
    const int origin = range.m_origin;
    hkVector4f* set0 = context.m_points.begin() + origin;
    const hkVector4f* const setBase = set0;
    hkVector4f* set1 = set0 + size - 1;

    for (; set0 <= set1; ++set0) {
        if (!(*set0->getComponentAddress(axis) < axisValue)) {
            break;
        }
    }
    for (; set1 > set0; --set1) {
        if (*set1->getComponentAddress(axis) < axisValue) {
            break;
        }
    }
    while (set0 < set1) {
        hkVector4f* const __restrict left = set0;
        hkVector4f* const __restrict right = set1;
        const hkVector4f point = *left;
        *left = *right;
        *right = point;
        do {
            ++set0;
        } while (set0 < set1 && *set0->getComponentAddress(axis) < axisValue);
        do {
            --set1;
        } while (set1 > set0 && !(*set1->getComponentAddress(axis) < axisValue));
    }

    const int leftSize = static_cast<int>(set0 - setBase);
    lRange->m_origin = origin;
    lRange->m_size = leftSize;
    rRange->m_origin = origin + leftSize;
    rRange->m_size = size - leftSize;
    if (lRange->m_size < minItems || rRange->m_size < minItems) {
        lRange->m_size = size >> 1;
        rRange->m_origin = origin + lRange->m_size;
        rRange->m_size = size - lRange->m_size;
    }
}
} // namespace hkcdSimdTreeUtils
}   // namespace f4m_14184b230

// @f4 0x14184b420
namespace f4m_14184b420 {
// Havok hkcdSimdTree build: split a point range into (up to) four sub ranges.

namespace hkcdSimdTree
{
    struct IParallelBuild;

    struct BuildContext
    {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;     // 0x08
        int m_numLevelToUnfold;         // 0x10
        int m_log2ClusterSize;          // 0x14
        int m_singlePassThreshold;      // 0x18
        bool m_refitOnly;               // 0x1c
        // 0x20 hkArray<hkVector4f, hkContainerHeapAllocator> m_points (not used here)
    };
}

namespace hkcdSimdTreeUtils
{
    struct Build
    {
        struct Range
        {
            int m_origin;
            int m_size;
            int m_root;
        };

        static int splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass);
        static void splitRangeInFourSinglePass(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges);
        static void splitRangeInTwo(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRangeA, Range* __restrict subRangeB);
    };
}

// src: PC_PDB_2019 0x14184b420
int hkcdSimdTreeUtils::Build::splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass)
{
    int numSubRanges = 2;
    if (singlePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
    {
        splitRangeInFourSinglePass(context, range, subRanges);
        numSubRanges = 4;
    }
    else
    {
        splitRangeInTwo(context, range, subRanges, subRanges + 1);
        while (numSubRanges < 4)
        {
            int maxIndex = 0;
            int maxSize = subRanges[0].m_size;
            for (int i = 1; i < numSubRanges; i++)
            {
                if (subRanges[i].m_size > maxSize)
                {
                    maxSize = subRanges[i].m_size;
                    maxIndex = i;
                }
            }
            if (subRanges[maxIndex].m_size <= minRangeSize)
                break;
            splitRangeInTwo(context, subRanges[maxIndex], subRanges + maxIndex, subRanges + numSubRanges++);
        }
    }

    // Split ranges of two points to fill the remaining slots.
    for (int i = numSubRanges; i < 4; i++)
    {
        int index = -1;
        for (int j = 0; j < i; j++)
        {
            if (subRanges[j].m_size == 2)
            {
                index = j;
                break;
            }
        }
        if (index == -1)
            break;

        subRanges[i] = subRanges[index];
        numSubRanges++;
        subRanges[i].m_origin++;
        subRanges[i].m_size = 1;
        subRanges[index].m_size = 1;
    }

    return numSubRanges;
}
}   // namespace f4m_14184b420

// @f4 0x14184be40
namespace f4m_14184be40 {
struct CallbackTarget_14184be40
{
    virtual void unk00() = 0;
    virtual void unk08(void* buffer, int32_t count) = 0;
};

struct WorkBuffer_14184be40
{
    uint8_t data[0x100];                  
    int32_t count;                        
    CallbackTarget_14184be40* target;     
};

void FUN_14184bf40(void* arg0, void* arg1, WorkBuffer_14184be40* buffer);

void FUN_14184be40(void* arg0, void* arg1, CallbackTarget_14184be40* target)
{
    WorkBuffer_14184be40 buffer;
    buffer.target = target;
    buffer.count = 0;
    FUN_14184bf40(arg0, arg1, &buffer);
    int32_t count = buffer.count;
    if (count > 0)
        buffer.target->unk08(&buffer, count);
}
}   // namespace f4m_14184be40

// @f4 0x14184be90
namespace f4m_14184be90 {
struct Handler_14184be90 {
    virtual void unk00() = 0;
    virtual void unk08(void* data, int32_t count) = 0;
};

struct Context_14184be90 {
    uint8_t buffer[0x100];         
    int32_t count;                 
    Handler_14184be90* handler;    
};

extern "C" void FUN_14184bfa0(void* first, void* second, void* buffer, void* fourth, uint32_t value);

void FUN_14184be90(void* first, void* second, Handler_14184be90* handler, void* fourth, uint32_t value)
{
    Context_14184be90 context;
    context.handler = handler;
    context.count = 0;
    FUN_14184bfa0(first, second, context.buffer, fourth, value);
    int32_t count = context.count;
    if (count > 0)
        context.handler->unk08(context.buffer, count);
}
}   // namespace f4m_14184be90

// @f4 0x14184bef0
namespace f4m_14184bef0 {
struct Object;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

extern Object* DAT_145b07260;
void FUN_141861c30(void*, void*, void*, void*, int);
void FUN_14186a240(void*, void*, void*, void*, int);

void FUN_14184bef0(void* apArg1, void* apArg2, void* apArg3, void* apArg4, int apArg5)
{
    if ((DAT_145b07260->m14 & 0x820040) == 0x820040)
    {
        FUN_14186a240(apArg1, apArg2, apArg3, apArg4, apArg5);
        return;
    }
    FUN_141861c30(apArg1, apArg2, apArg3, apArg4, apArg5);
}
}   // namespace f4m_14184bef0

// @f4 0x14184bf30
namespace f4m_14184bf30 {
void FUN_14184f5a0();

void FUN_14184bf30(void)
{
    FUN_14184f5a0();
    return;
}
}   // namespace f4m_14184bf30

// @f4 0x14184bf40
namespace f4m_14184bf40 {
struct hkVector4f
{
    __m128 v;
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdSimdTreeUtils
{
struct LeafCollectorQuery
{
    unsigned int m_leaves[256];
    int m_numLeaves;
    unsigned int pad108;
    void* m_collector;
};
}

struct hkcdSimdTree
{
    unsigned char pad00[8];
    unsigned char m_nodes[16];

    struct TransposedAabb
    {
        __m128 m_x0;
        __m128 m_x1;
        __m128 m_y0;
        __m128 m_y1;
        __m128 m_z0;
        __m128 m_z1;
    };

    void aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const;
};

void FUN_14184bf30(const hkcdSimdTree* tree, const hkcdSimdTree::TransposedAabb& aabbT, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root);

// src: PC_PDB_2019 0x14184bf40
void hkcdSimdTree::aabbOverlaps(const hkAabb& aabb, hkcdSimdTreeUtils::LeafCollectorQuery& query, unsigned int root) const
{
    TransposedAabb aabbT;
    __m128 min = aabb.m_min.v;
    __m128 max = aabb.m_max.v;

    aabbT.m_x0 = _mm_shuffle_ps(min, min, 0x00);
    aabbT.m_y0 = _mm_shuffle_ps(min, min, 0x55);
    aabbT.m_z0 = _mm_shuffle_ps(min, min, 0xaa);

    aabbT.m_x1 = _mm_shuffle_ps(max, max, 0x00);
    aabbT.m_y1 = _mm_shuffle_ps(max, max, 0x55);
    aabbT.m_z1 = _mm_shuffle_ps(max, max, 0xaa);

    FUN_14184bf30(this, aabbT, query, root);
}
}   // namespace f4m_14184bf40
