// src/f4staging/f4blk_141660000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <tmmintrin.h>
#include <nmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14166cfe0
namespace f4m_14166cfe0 {
extern "C" {
    extern const __m128i DAT_142dcb7d0[16];
    extern const unsigned int DAT_142dbe8c0[32];
}







static __forceinline void decodeNodeData(const hkUint32* data, const hkIntVector& zero, hkIntVector& sh, hkVector4fComparison& isInt) {
    hkIntVector raw;
    raw.load<4>(data);
    sh.setShiftRight32<1>(raw);
    hkIntVector flag;
    flag.setShiftLeft32<31>(raw);
    isInt = flag.compareEqualS32(zero);
}
static __forceinline void splitOverlap(hkVector4fComparison ov, const hkVector4fComparison& isInt, hkVector4fComparison& ovInt, hkVector4fComparison& ovLeaf) {
    ovInt.setAnd(ov, isInt);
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
    struct TransposedAabb {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;

        __forceinline hkVector4fComparison overlaps(const hkcdSimdTree::Node& n) const {
            hkVector4fComparison oy, ox, oz;
            oy.setAnd(m_ly.lessEqual(n.m_hy), m_hy.greaterEqual(n.m_ly));
            ox.setAnd(m_lx.lessEqual(n.m_hx), n.m_lx.lessEqual(m_hx));
            oz.setAnd(m_lz.lessEqual(n.m_hz), n.m_lz.lessEqual(m_hz));
            oy.setAnd(oy, ox);
            oy.setAnd(oy, oz);
            return oy;
        }
    };
    void* m_alloc;
    const Node* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

struct hknpBodyId {
    unsigned int m_serialAndIndex;
    __forceinline hknpBodyId() {}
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
    unsigned short m_materialId;
    unsigned short m_pad0;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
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
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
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

        static __forceinline hknpBodyId getBodyId(const hknpBody* body) {
            return body ? body->m_id : hknpBodyId(0x7fffffffu);
        }

        static __forceinline unsigned int composeShapeKeySizeof(unsigned int baseKey, int usedBits, unsigned int leafIdx, unsigned char numBits) {
            unsigned int totalBits = (unsigned int)numBits + (unsigned int)usedBits;
            return (((leafIdx + 1u) << ((sizeof(unsigned int) * 8) - (totalBits & 0xffu))) - 1u) | (baseKey & DAT_142dbe8c0[usedBits]);
        }

        __forceinline void emitFilteredHit(
            const hknpQueryTarget* hitTgt,
            const hknpCollisionFilterContext* cf2,
            COLLECTOR* col,
            const hknpCollisionFilterData& fdata,
            unsigned int shapeKey)
        {
            hknpCollisionResult res;
            const hknpBody* hitBody = hitTgt->m_body;
            res.m_fraction = 3.40282e38f;
            const hknpBody* queryBody = m_queryTarget->m_body;
            res.m_queryShapeKey = 0xffffffffu;
            res.m_queryType = 5;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_queryMatId = cf2->m_materialId;
            res.m_queryFilterInfo = cf2->m_collisionFilterInfo;
            res.m_queryUserData = cf2->m_userData;
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitMatId = fdata.m_materialId;
            res.m_hitFilterInfo = fdata.m_collisionFilterInfo;
            res.m_hitUserData = fdata.m_userData;
            res.m_hitShapeKey = shapeKey;
            col->addHit(res);
        }

        static __forceinline void emitUnfilteredBody(
            COLLECTOR* col,
            const hknpBody* hitBody,
            const hknpQueryTarget* qTgt,
            unsigned int shapeKey)
        {
            hknpCollisionResult res;
            const hknpBody* queryBody = qTgt->m_body;
            res.m_fraction = 3.40282e38f;
            res.m_queryShapeKey = 0xffffffffu;
            res.m_queryMatId = 0xffff;
            res.m_queryFilterInfo = 0;
            res.m_queryUserData = 0;
            res.m_hitMatId = 0xffff;
            res.m_hitFilterInfo = 0;
            res.m_hitUserData = 0;
            res.m_queryType = 5;
            res.m_queryBodyId = getBodyId(queryBody);
            res.m_hitBodyId = getBodyId(hitBody);
            res.m_hitShapeKey = shapeKey;
            col->addHit(res);
        }

        __forceinline void processLeaf(unsigned int leafIdx) {            unsigned int shapeKey = composeShapeKeySizeof(m_hitTarget->m_key, m_hitTarget->m_usedBits, leafIdx, m_shape->m_numShapeKeyBits);

            if (m_filterInfo->m_filter != 0) {
                hknpCollisionFilterData fdata = *m_defaultFilterData;
                unsigned short matId = m_shape->m_geometry->getMaterialId(leafIdx);
                m_materialFilter->filter(matId, 5, m_hitTarget->m_body, m_hitTarget->m_rootShape, m_shape, shapeKey, 0, &fdata);

                if (m_collisionFilter->m_filter != 0) {
                    hknpFilterInput inA;
                    const hknpCollisionFilterContext* cf = m_collisionFilter;
                    inA.m_materialId = cf->m_materialId;
                    inA.m_collisionFilterInfo = cf->m_collisionFilterInfo;
                    inA.m_userData = cf->m_userData;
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

                emitFilteredHit(m_hitTarget, m_collisionFilter, m_collector, fdata, shapeKey);
            } else {
                emitUnfilteredBody(m_collector, m_hitTarget->m_body, m_queryTarget, shapeKey);
            }
        }
    };
}

namespace hkcdSimdTreeUtils {
    struct CompactAndCount_SSE42 {
        static __forceinline int compact(const hkVector4fComparison& mask, const hkIntVector& vals, hkIntVector& valsOut) {
            int m = mask.getMask();
            int cnt = (int)_mm_popcnt_u32((unsigned int)m);
            valsOut.m_quad = _mm_shuffle_epi8(vals.m_quad, DAT_142dcb7d0[m]);
            return cnt;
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

    template <typename COMPACT, int UNROLL2, int B1, int B2, typename QUERY>
    void aabbOverlaps_Internal(
        const hkcdSimdTree::TransposedAabb& aabb,
        const hkcdSimdTree::Node* nodes,
        QUERY& query,
        const unsigned int* stack,
        unsigned int* __restrict top);

    // src: PC_PDB_2019 0x14166cfe0
    template <>
    void aabbOverlaps_Internal<CompactAndCount_SSE42, 1, 0, 0, hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >(
        const hkcdSimdTree::TransposedAabb& aabb,
        const hkcdSimdTree::Node* nodes,
        hknpExternMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>& query,
        const unsigned int* stack,
        unsigned int* __restrict top)
    {
        long long count = top - stack;
        if (count != 0) {
            do {
                hkIntVector zero;
                zero.setZero();
                if ((unsigned long long)count >= 2) {
                    const hkcdSimdTree::Node& n0 = nodes[top[-2]];
                    const hkcdSimdTree::Node& n1 = nodes[top[-1]];

                    hkIntVector sh0;
                    hkVector4fComparison isInt0;
                    decodeNodeData(n0.m_data, zero, sh0, isInt0);
                    hkVector4fComparison ov0 = aabb.overlaps(n0);
                    hkVector4fComparison ovInt0, ovLeaf0;
                    splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                    hkIntVector intIds0;
                    int nInt0 = CompactAndCount_SSE42::compact(ovInt0, sh0, intIds0);
                    storeIntVec(top - 2, intIds0);
                    top = (top + nInt0) - 2;
                    hkIntVector leafIds0;
                    int nLeaf0 = CompactAndCount_SSE42::compact(ovLeaf0, sh0, leafIds0);
                    emitLeaves(query, leafIds0, nLeaf0);

                    hkIntVector sh1;
                    hkVector4fComparison isInt1;
                    decodeNodeData(n1.m_data, zero, sh1, isInt1);
                    hkVector4fComparison ov1 = aabb.overlaps(n1);
                    hkVector4fComparison ovInt1, ovLeaf1;
                    splitOverlap(ov1, isInt1, ovInt1, ovLeaf1);
                    hkIntVector intIds1;
                    int nInt1 = CompactAndCount_SSE42::compact(ovInt1, sh1, intIds1);
                    storeIntVec(top, intIds1);
                    top += nInt1;
                    hkIntVector leafIds1;
                    int nLeaf1 = CompactAndCount_SSE42::compact(ovLeaf1, sh1, leafIds1);
                    emitLeaves(query, leafIds1, nLeaf1);
                } else {
                    const hkcdSimdTree::Node& n0 = nodes[*--top];
                    hkIntVector sh0;
                    hkVector4fComparison isInt0;
                    decodeNodeData(n0.m_data, zero, sh0, isInt0);
                    hkVector4fComparison ov0 = aabb.overlaps(n0);
                    hkVector4fComparison ovInt0, ovLeaf0;
                    splitOverlap(ov0, isInt0, ovInt0, ovLeaf0);
                    hkIntVector intIds0;
                    int nInt0 = CompactAndCount_SSE42::compact(ovInt0, sh0, intIds0);
                    storeIntVec(top, intIds0);
                    top += nInt0;
                    hkIntVector leafIds0;
                    int nLeaf0 = CompactAndCount_SSE42::compact(ovLeaf0, sh0, leafIds0);
                    emitLeaves(query, leafIds0, nLeaf0);
                }
                count = top - stack;
            } while (count != 0);
        }
    }
}
}   // namespace f4m_14166cfe0
