// src/f4staging/f4blk_141840000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141844290
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141844290 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkcdFourAabb
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    // Reasoned name for reducing the four stored boxes to their enclosing box.
    void getAabb(hkAabb &bounds) const {
        bounds.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        bounds.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    }
};

struct hkcdSimdTree {
    struct Node : hkcdFourAabb {
        unsigned int m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {
// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres
struct GetLeafAabbFromSpheres {
    const hkVector4f *m_spheres;

    // The functor interface is reconstructed from the leaf branch.
    void operator()(unsigned int index, hkAabb *bounds) const {
        const hkVector4f &sphere = m_spheres[index];
        bounds->m_max.setBroadcast<3>(sphere);
        bounds->m_min.setSub(sphere, bounds->m_max);
        bounds->m_max.add(sphere);
    }
};

// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::IRefit
struct IRefit {
    virtual ~IRefit();

  protected:
    // The generic signature is also mapped for the GetClusterAabb instantiations.
    template <int I, class GetLeafAabb>
    static void _getAabb(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                         hkcdSimdTree::Node *__restrict node, hkAabb *__restrict bounds) {
        unsigned int data = node->m_data[I];
        if (data) {
            if (data & 1)
                getLeafAabb(data >> 1, bounds);
            else {
                const hkcdSimdTree::Node *child = nodes + (data >> 1);
                child->getAabb(*bounds);
            }
        } else {
            bounds->setEmpty();
        }
    }

    template <class GetLeafAabb>
    static void _refitNode(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                           hkcdSimdTree::Node *__restrict node);
};

// src: PC_PDB_2019 0x141844290
template <>
void IRefit::_refitNode<GetLeafAabbFromSpheres>(const GetLeafAabbFromSpheres &getLeafAabb,
                                                const hkcdSimdTree::Node *nodes,
                                                hkcdSimdTree::Node *__restrict node) {
    hkAabb aabb0, aabb1, aabb2, aabb3;
    _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
    _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
    _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
    _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0xee);
        aabb0.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0xee);
        aabb0.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    node->m_lx = aabb0.m_min;
    node->m_hx = aabb0.m_max;
    node->m_ly = aabb1.m_min;
    node->m_hy = aabb1.m_max;
    node->m_lz = aabb2.m_min;
    node->m_hz = aabb2.m_max;
}
} // namespace Build
} // namespace hkcdSimdTreeUtils

static_assert(sizeof(hkAabb) == 32, "shared box layout");
static_assert(sizeof(hkcdFourAabb) == 96, "four-box layout");
static_assert(sizeof(hkcdSimdTree::Node) == 112, "tree node layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::IRefit) == 8, "refit interface layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres) == 8,
              "sphere functor layout");
}   // namespace f4m_141844290
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141844c40
namespace f4m_141844c40 {
// src: PC_PDB_2019 0x141844c40

extern char DAT_14382a4d0[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class BoolArray {
public:
    bool* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_141844c40(BoolArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(DAT_14382a4d0);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(bool)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141844c40

// @f4 0x141844cb0
namespace f4m_141844cb0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141844cb0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141844cb0

// @f4 0x141844d50
namespace f4m_141844d50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_141844d50(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141844d50

// @f4 0x141844e00
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141844e00 {
// src: PC_PDB_2019 0x141844e00
#define IREFIT_OP_INLINE
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants DAT_143828450
#define g_vectordConstants DAT_1438287f0

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::operator()(hkUint32, hkAabb* __restrict) const;
}   // namespace f4m_141844e00
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141844f80
namespace f4m_141844f80 {
struct hkVector4f
{
    __m128 m_quad;
    int getInt24W() const { return ((const int*)&m_quad)[3] & 0xc0ffffff; }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
    void includeAabb(const hkAabb& a)
    {
        m_min.m_quad = _mm_min_ps(m_min.m_quad, a.m_min.m_quad);
        m_max.m_quad = _mm_max_ps(m_max.m_quad, a.m_max.m_quad);
    }
};

class hkcdSimdTreeICustomRefit
{
public:
    virtual void Slot0();
    virtual void getLeafAabb(unsigned int leaf, hkAabb& aabb) const = 0;
};

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromICustomRefit
{
    void operator()(unsigned int leaf, hkAabb& aabb) const { m_refit->getLeafAabb(leaf, aabb); }
    const hkcdSimdTreeICustomRefit* m_refit;
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        // src: PC_PDB_2019 0x141844f80
        void operator()(unsigned int cluster, hkAabb* __restrict aabb) const;

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const unsigned int m_clusterSizeMask;
    };
};

template<class GetLeafAabb>
void IRefit::GetClusterAabb<GetLeafAabb>::operator()(unsigned int cluster, hkAabb* __restrict aabb) const
{
    int clusterSize = (cluster & m_clusterSizeMask) + 1;
    int clusterOrigin = (int)(cluster >> m_log2ClusterSize);
    m_getLeafAabb(m_points[clusterOrigin].getInt24W(), *aabb);
    for (long long i = 1; i < clusterSize; i++)
    {
        hkAabb tmp_aabb;
        m_getLeafAabb(m_points[clusterOrigin + i].getInt24W(), tmp_aabb);
        aabb->includeAabb(tmp_aabb);
    }
}

template struct IRefit::GetClusterAabb<GetLeafAabbFromICustomRefit>;

}}
}   // namespace f4m_141844f80
