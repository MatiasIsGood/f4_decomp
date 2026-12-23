// src/f4staging/f4blk_141670000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <tmmintrin.h>
#include <nmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416730d0
namespace f4m_1416730d0 {
struct hknpCpuFeatures {
    unsigned int m_words[5];
    unsigned int m_flags;
};

extern "C" {
    extern const hknpCpuFeatures* DAT_145b07260;
    extern const union { float f[4]; __m128 q; } DAT_143828730;
    extern const __m128i DAT_142dcb7d0[16];
    extern const int DAT_142dcb9d0[16];
    extern const unsigned int DAT_142dbe8c0[32];
    extern const char DAT_142dbe540[];
}














static __forceinline void splitOverlap(hkVector4fComparison ov, const hkVector4fComparison& isInt, hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf) {
    ovInt.setAnd(isInt, ov);
    ovLeaf.setAndNot(ov, isInt);
}
static __forceinline void storeIntVec(unsigned int* dst, hkIntVector v) {
    v.storeNotAligned<4>(dst);
}

struct hkcdSimdTree {
    struct Node {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };
    void* m_alloc;
    const Node* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    __forceinline hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
    __forceinline explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

struct hknpBody {
    unsigned char m_fields[0x60];
    hknpBodyId m_id;
};

struct hknpMaterialGeom {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void u5();
    virtual unsigned short getMaterialId(unsigned int leafIdx);
};

struct hknpExternMeshShape {
    unsigned char m_header[0x12];
    unsigned char m_numShapeKeyBits;
    unsigned char m_fields[0x4d];
    hknpMaterialGeom* m_geometry;
};

struct hknpFilterInfo {
    void* m_unused;
    void* m_filter;
};

struct hknpCollisionFilterData {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpMaterialFilter {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual void filter(unsigned short matId, int queryType, const hknpBody* body, const void* rootShape, const void* leafShape, unsigned int shapeKey, void* unused, hknpCollisionFilterData* outData);
};

struct hknpFilterInput {
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_shapeKey;
    unsigned int m_pad1;
    void* m_extra;
    __forceinline hknpFilterInput() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpCollisionFilterObj {
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void u3();
    virtual void u4();
    virtual bool isCollisionEnabled(int queryType, bool flag, const hknpFilterInput* a, const hknpFilterInput* b);
};

struct hknpCollisionFilterContext {
    hknpCollisionFilterObj* m_filter;
    hknpCollisionFilterData m_filterData;
};

struct hknpQueryTarget {
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_leafShape;
    unsigned int m_key;
    int m_usedBits;
};

struct hknpCollisionResult {
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_pad0;
    hknpBodyId m_queryBodyId;
    unsigned short m_queryMatId;
    unsigned short m_pad1;
    unsigned int m_queryShapeKey;
    unsigned int m_queryFilterInfo;
    unsigned long long m_queryUserData;
    hknpBodyId m_hitBodyId;
    unsigned short m_hitMatId;
    unsigned short m_pad2;
    unsigned int m_hitShapeKey;
    unsigned int m_hitFilterInfo;
    unsigned long long m_hitUserData;
    unsigned long long m_queryType;

    __forceinline hknpCollisionResult() {
        m_fraction = 3.40282e38f;
        m_queryBodyId = hknpBodyId(0x7fffffffu);
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
        m_queryShapeKey = 0xffffffffu;
        m_queryMatId = 0xffff;
        m_queryFilterInfo = 0;
        m_queryUserData = 0;
        m_hitBodyId = hknpBodyId(0x7fffffffu);
        m_hitShapeKey = 0xffffffffu;
        m_hitMatId = 0xffff;
        m_hitFilterInfo = 0;
        m_hitUserData = 0;
        m_queryType = 5;
    }
};

class hknpCollisionQueryCollector {
public:
    virtual void u0();
    virtual void u1();
    virtual void u2();
    virtual void addHit(const hknpCollisionResult& result);
};

namespace hknpExternMeshShapeInternals {
    template <typename COLLECTOR>
    struct AabbOverlaps {
        const hknpExternMeshShape* m_shape;
        const hknpFilterInfo* m_filterInfo;
        const hknpCollisionFilterContext* m_collisionFilter;
        const hknpQueryTarget* m_queryTarget;
        const hknpQueryTarget* m_hitTarget;
        hknpMaterialFilter* m_materialFilter;
        const hknpCollisionFilterData* m_defaultFilterData;
        COLLECTOR* m_collector;

        static __forceinline unsigned int composeShapeKeySizeof(unsigned int baseKey, int usedBits, unsigned int leafIdx, unsigned char numBits) {
            unsigned int totalBits = (unsigned int)numBits + (unsigned int)usedBits;
            return (((leafIdx + 1u) << ((sizeof(unsigned int) * 8) - (totalBits & 0xffu))) - 1u) | (baseKey & DAT_142dbe8c0[usedBits]);
        }

        static __forceinline hknpBodyId getBodyId(const hknpBody* body) {
            return body ? body->m_id : hknpBodyId();
        }

        static __forceinline void addFilteredHit(const hknpBody* queryBody, const hknpBody* hitBody, const hknpCollisionFilterData& queryFilter, COLLECTOR* collector, unsigned int shapeKey, const hknpCollisionFilterData& hitFilter) {
            hknpCollisionResult res;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_queryMatId = queryFilter.m_materialId;
            res.m_queryFilterInfo = queryFilter.m_collisionFilterInfo;
            res.m_queryUserData = queryFilter.m_userData;
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitShapeKey = shapeKey;
            res.m_hitMatId = hitFilter.m_materialId;
            res.m_hitFilterInfo = hitFilter.m_collisionFilterInfo;
            res.m_hitUserData = hitFilter.m_userData;
            collector->addHit(res);
        }

        __forceinline void processLeaf(unsigned int leafIdx) {
            unsigned int shapeKey = composeShapeKeySizeof(m_hitTarget->m_key, m_hitTarget->m_usedBits, leafIdx, m_shape->m_numShapeKeyBits);

            if (m_filterInfo->m_filter != 0) {
                hknpCollisionFilterData fdata = *m_defaultFilterData;
                unsigned short matId = m_shape->m_geometry->getMaterialId(leafIdx);
                m_materialFilter->filter(matId, 5, m_hitTarget->m_body, m_hitTarget->m_rootShape, m_shape, shapeKey, 0, &fdata);

                if (m_collisionFilter->m_filter != 0) {
                    hknpFilterInput inA;
                    const hknpCollisionFilterContext* cf = m_collisionFilter;
                    inA.m_materialId = cf->m_filterData.m_materialId;
                    inA.m_collisionFilterInfo = cf->m_filterData.m_collisionFilterInfo;
                    inA.m_userData = cf->m_filterData.m_userData;
                    inA.m_body = m_queryTarget->m_body;
                    inA.m_rootShape = m_queryTarget->m_rootShape;
                    inA.m_leafShape = m_queryTarget->m_leafShape;
                    inA.m_shapeKey = m_queryTarget->m_key;
                    inA.m_extra = 0;

                    hknpFilterInput inB;
                    inB.m_materialId = fdata.m_materialId;
                    inB.m_collisionFilterInfo = fdata.m_collisionFilterInfo;
                    inB.m_userData = fdata.m_userData;
                    inB.m_body = m_hitTarget->m_body;
                    inB.m_rootShape = m_hitTarget->m_rootShape;
                    inB.m_leafShape = m_shape;
                    inB.m_shapeKey = shapeKey;
                    inB.m_extra = 0;

                    if (!m_collisionFilter->m_filter->isCollisionEnabled(5, true, &inA, &inB)) {
                        return;
                    }
                }

                addFilteredHit(m_queryTarget->m_body, m_hitTarget->m_body, m_collisionFilter->m_filterData, m_collector, shapeKey, fdata);
            } else {
                const hknpBody* hitBody = m_hitTarget->m_body;
                const hknpBody* queryBody = m_queryTarget->m_body;
                COLLECTOR* col = m_collector;
                hknpCollisionResult res;
                res.m_queryBodyId = getBodyId(queryBody);
                res.m_hitBodyId = getBodyId(hitBody);
                res.m_hitShapeKey = shapeKey;
                col->addHit(res);
            }
        }
    };
}

namespace hkcdSimdTreeUtils {
    struct TransposedAabb {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;

        __forceinline hkVector4fComparison overlaps(const hkcdSimdTree::Node& n) const {
            hkVector4fComparison oy, ox, oz;
            oy.setAnd(m_ly.lessEqual(n.m_hy), n.m_ly.lessEqual(m_hy));
            ox.setAnd(m_lx.lessEqual(n.m_hx), n.m_lx.lessEqual(m_hx));
            oz.setAnd(n.m_hz.greaterEqual(m_lz), n.m_lz.lessEqual(m_hz));
            oy.setAnd(oy, ox);
            oy.setAnd(oy, oz);
            return oy;
        }
    };

    // Compare helpers in the shape of the Havok 2014.1 SDK (Common/Base/Math/Vector/hkVectorSort.h).
    struct hkVectorSort {
        template <hkMathSortDir ORDER>
        static __forceinline hkVector4Comparison vectorCompareT(const hkIntVector& a, const hkIntVector& b) { return (ORDER == HK_SORT_ASCENDING) ? a.compareLessThanS32(b) : b.compareLessThanS32(a); }

        template <hkMathSortDir ORDER>
        static __forceinline hkVector4Comparison vectorCompareT(const hkVector4& a, const hkVector4& b) { return (ORDER == HK_SORT_ASCENDING) ? a.less(b) : b.less(a); }
    };

    struct CompactAndCount_SSE42 {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            int m = mask.getMask();
            int cnt = (int)_mm_popcnt_u32((unsigned int)m);
            valsOut.m_quad = _mm_shuffle_epi8(vals.m_quad, DAT_142dcb7d0[m]);
            return cnt;
        }
    };

    struct CompactAndCount_GenericSimd {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            __m128 kw = _mm_load_ps(DAT_143828730.f);
            int m = mask.getMask();
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(kw, mask.m_mask);

            hkIntVector yxwz_v; yxwz_v.m_quad = _mm_shuffle_epi32(vals.m_quad, 0xb1);
            hkVector4f yxwz_k; yxwz_k.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xb1);
            hkVector4f yyww; yyww.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xf5);
            hkVector4f xxzz; xxzz.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, 0xa0);
            hkVector4fComparison c1 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(yyww, xxzz);
            hkVector4f k1; k1.setSelect(c1, yxwz_k, keys);
            hkIntVector v1; v1.setSelect(c1, yxwz_v, vals);

            hkIntVector zwxy_v; zwxy_v.m_quad = _mm_shuffle_epi32(v1.m_quad, 0x4e);
            hkVector4f zwxy_k; zwxy_k.m_quad = _mm_shuffle_ps(k1.m_quad, k1.m_quad, 0x4e);
            hkVector4f zwzw; zwzw.m_quad = _mm_movehl_ps(k1.m_quad, k1.m_quad);
            hkVector4f xyxy; xyxy.m_quad = _mm_movelh_ps(k1.m_quad, k1.m_quad);
            hkVector4fComparison c2 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(zwzw, xyxy);
            hkVector4f k2; k2.setSelect(c2, zwxy_k, k1);
            hkIntVector v2; v2.setSelect(c2, zwxy_v, v1);

            hkIntVector xzyw_v; xzyw_v.m_quad = _mm_shuffle_epi32(v2.m_quad, 0xd8);
            hkVector4f xzzw; xzzw.m_quad = _mm_shuffle_ps(k2.m_quad, k2.m_quad, 0xe8);
            hkVector4f xyyw; xyyw.m_quad = _mm_shuffle_ps(k2.m_quad, k2.m_quad, 0xd4);
            hkVector4fComparison c3 = hkVectorSort::vectorCompareT<HK_SORT_DESCENDING>(xzzw, xyyw);
            valsOut.setSelect(c3, xzyw_v, v2);
            return DAT_142dcb9d0[m];
        }
    };

    template <typename QUERY>
    static __forceinline void emitLeaves(QUERY& query, const hkIntVector& leafIds, int nLeaf) {
        switch (nLeaf) {
            case 4: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xff)));
            case 3: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0xaa)));
            case 2: query.processLeaf((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(leafIds.m_quad, 0x55)));
            case 1: query.processLeaf((unsigned int)_mm_cvtsi128_si32(leafIds.m_quad));
            default: break;
        }
    }

    static __forceinline hkVector4fComparison nodeOverlaps(const TransposedAabb& aabb, const hkcdSimdTree::Node& n) {
        return aabb.overlaps(n);
    }

    template <typename COMPACT, typename QUERY>
    static __forceinline void traverseLoop(
        const hkcdSimdTree::Node* nodes,
        const TransposedAabb& aabb,
        QUERY& query,
        unsigned int* stack,
        unsigned int* top)
    {
        hkIntVector zero;
        zero.setZero();
        long long count = 1;
        do {
            if ((unsigned long long)count >= 2) {
                const unsigned int index0 = top[-2];
                const unsigned int index1 = top[-1];
                const hkcdSimdTree::Node& n0 = nodes[index0];
                const hkcdSimdTree::Node& n1 = nodes[index1];

                hkIntVector data0;
                data0.load<4>(n0.m_data);
                hkIntVector sh0;
                sh0.setShiftRight32<1>(data0);
                hkIntVector flag0;
                flag0.setShiftLeft32<31>(data0);
                hkVector4fComparison isInt0 = flag0.compareEqualS32(zero);
                hkVector4fComparison ov0 = nodeOverlaps(aabb, n0);
                hkVector4fComparison ovInt0, ovLeaf0;
                splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                hkIntVector intIds0;
                int nInt0 = COMPACT::compact(ovInt0, sh0, intIds0);
                storeIntVec(top - 2, intIds0);
                top = (top + nInt0) - 2;
                hkIntVector leafIds0;
                int nLeaf0 = COMPACT::compact(ovLeaf0, sh0, leafIds0);
                emitLeaves(query, leafIds0, nLeaf0);

                hkIntVector data1;
                data1.load<4>(n1.m_data);
                hkIntVector sh1;
                sh1.setShiftRight32<1>(data1);
                hkIntVector flag1;
                flag1.setShiftLeft32<31>(data1);
                hkVector4fComparison isInt1 = flag1.compareEqualS32(zero);
                hkVector4fComparison ov1 = nodeOverlaps(aabb, n1);
                hkVector4fComparison ovInt1, ovLeaf1;
                splitOverlap(ov1, isInt1, ovInt1, ovLeaf1);
                hkIntVector intIds1;
                int nInt1 = COMPACT::compact(ovInt1, sh1, intIds1);
                storeIntVec(top, intIds1);
                top += nInt1;
                hkIntVector leafIds1;
                int nLeaf1 = COMPACT::compact(ovLeaf1, sh1, leafIds1);
                emitLeaves(query, leafIds1, nLeaf1);
            } else {
                const hkcdSimdTree::Node& n0 = nodes[*--top];
                hkIntVector data0;
                data0.load<4>(n0.m_data);
                hkIntVector sh0;
                sh0.setShiftRight32<1>(data0);
                hkIntVector flag0;
                flag0.setShiftLeft32<31>(data0);
                hkVector4fComparison isInt0 = flag0.compareEqualS32(zero);
                hkVector4fComparison ov0 = nodeOverlaps(aabb, n0);
                hkVector4fComparison ovInt0, ovLeaf0;
                splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                hkIntVector intIds0;
                int nInt0 = COMPACT::compact(ovInt0, sh0, intIds0);
                storeIntVec(top, intIds0);
                top += nInt0;
                hkIntVector leafIds0;
                int nLeaf0 = COMPACT::compact(ovLeaf0, sh0, leafIds0);
                emitLeaves(query, leafIds0, nLeaf0);
            }
            count = top - stack;
        } while (count != 0);
    }

    template <int N, typename QUERY>
    void aabbOverlaps_Trampoline(
        const hkcdSimdTree* tree,
        const TransposedAabb& aabbT,
        QUERY& query,
        unsigned int root);

    // src: PC_PDB_2019 0x1416730d0
    template <>
    void aabbOverlaps_Trampoline<0, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >(
        const hkcdSimdTree* tree,
        const TransposedAabb& aabbT,
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
        unsigned int root)
    {
        unsigned int buffer[256];
        unsigned int* top = buffer;
        const hkcdSimdTree::Node* nodes = tree->m_nodes;
        buffer[255] = 0xcf213844u;
        *top++ = root;

        if ((DAT_145b07260->m_flags & 0x820040u) == 0x820040u) {
            traverseLoop<CompactAndCount_SSE42>(nodes, aabbT, query, buffer, top);
        } else {
            traverseLoop<CompactAndCount_GenericSimd>(nodes, aabbT, query, buffer, top);
        }

        if (buffer[255] != 0xcf213844u) {
            char assertBuf[0x200];
            hkErrStream ostr(assertBuf, 0x200);
            ostr << "Stack overflow";
            if (hkError::messageError((int)0xca3f6c0f, assertBuf, DAT_142dbe540, 0x2f3)) {
                __debugbreak();
            }
        }
    }
}
}   // namespace f4m_1416730d0
