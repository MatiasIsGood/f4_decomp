// src/f4staging/f4blk_141690000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141693a80
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141693a80 {
// src: PC_PDB_2019 0x141693a80
// Reworked from F4Decomp packet nm_acebb7bf88ac441e81a5.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern const unsigned DAT_142dbe8c0[];
class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits,m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};
struct hknpBodyId : hkHandle<hkUint32,0x7fffffff,struct hknpBodyIdBaseDiscriminant> {
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(int id) : hkHandle(id) {}
};
struct hknpMaterialId : hkHandle<hkUint16,0xffff,struct hknpMaterialIdBaseDiscriminant> {
    __forceinline hknpMaterialId() {}
    explicit __forceinline hknpMaterialId(int id) : hkHandle(id) {}
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags,m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 aabb[16];
    hknpBodyId m_id;
    hkUint8 other[44];
};
struct hknpShapeKeyPath { unsigned m_key; int m_size; };
class hknpShapeKeyMask;
struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape,m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled,m_shapeScaleMode;
    hkVector4f m_shapeScale,m_shapeScaleOffset;
};
struct hknpQueryFilterData {
    __forceinline hknpQueryFilterData() : m_materialId(0xffff),m_collisionFilterInfo(0),m_userData(0) {}
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};
struct hknpCollisionQueryType { enum Enum { AABB_QUERY=5 }; };
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey,m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
        __forceinline BodyInfo() {}
        __forceinline void setFilterData(const hknpQueryFilterData& filter) {
            m_shapeMaterialId=filter.m_materialId;
            m_shapeCollisionFilterInfo=filter.m_collisionFilterInfo;
            m_shapeUserData=filter.m_userData;
        }
    };
    hkVector4f m_position,m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo,m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    __forceinline hknpCollisionResult(bool hasData) {
        m_position.setZero();
        m_normal.setZero();
        m_fraction=3.40282e+38f;
        m_queryBodyInfo.m_shapeKey=~0u;
        if (!hasData) {
            m_queryBodyInfo.setFilterData(hknpQueryFilterData());
            m_hitBodyInfo.setFilterData(hknpQueryFilterData());
        }
        m_queryType=hknpCollisionQueryType::AABB_QUERY;
        m_hitResult=0;
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset()=0;
    virtual void addHit(const hknpCollisionResult&)=0;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
static_assert(sizeof(hknpShape)==48 && sizeof(hknpBody)==144 && sizeof(hknpShapeQueryInfo)==96,"inputs");
static_assert(sizeof(hknpQueryFilterData)==16 && sizeof(hknpCollisionResult)==96 && sizeof(hknpCollisionQueryCollector)==32,"query");


class hknpExternMeshShapeGeometry : public hkReferencedObject {
public:
    virtual void unknown20()=0;
    virtual void unknown28()=0;
    virtual hkUint16 getShapeTag(unsigned) const=0;
};
class hknpCompositeShape : public hknpShape {
public:
    hkUint8 m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpExternMeshShapeData;
class hknpExternMeshShape : public hknpCompositeShape {
public:
    const hknpExternMeshShapeGeometry* m_geometry;
    const hknpExternMeshShapeData* m_boundingVolumeData;
};
class hknpShapeTagCodec : public hkReferencedObject {
    unsigned m_type;
public:
    virtual void unknown20()=0;
    virtual void decode(hkUint16,hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,
                        const hknpShape*,unsigned,const hknpShape*,hknpQueryFilterData&) const=0;
};
class hknpCollisionFilter : public hkReferencedObject {
    unsigned m_type;
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual void unknown20()=0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum,bool,const FilterInput&,const FilterInput&) const=0;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};
struct hknpAabbQuery : public hknpCollisionQuery { hkAabb m_aabb; };
class hknpCollisionQueryDispatcher;
class hknpTriangleShape;
struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape *m_queryTriangle,*m_targetTriangle;
    bool m_externallyAllocatedTriangles;
};
static_assert(sizeof(hknpCollisionFilter::FilterInput)==56 && sizeof(hknpAabbQuery)==64 && sizeof(hknpExternMeshShape)==112,"input sizes");

namespace hknpExternMeshShapeInternals {
struct BaseQuery { const hknpExternMeshShape* m_targetShape; };
template<class T> struct AabbOverlaps : BaseQuery {
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    T* m_collector;
    void processSimdTreeLeaves(const hkIntVector& leavesData,int numLeaves);
    __forceinline void emitHit(const hknpShapeQueryInfo& query,T* collector,const hknpBody* targetBody,const hknpQueryFilterData& data,unsigned key) {
        const hknpQueryFilterData& filter=m_query->m_filterData;
        hknpCollisionResult result(true);
        result.m_queryBodyInfo.m_bodyId=query.m_body ? query.m_body->m_id : hknpBodyId(0x7fffffff);
        result.m_queryBodyInfo.setFilterData(filter);
        result.m_hitBodyInfo.m_bodyId=targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff);
        result.m_hitBodyInfo.setFilterData(data);
        result.m_hitBodyInfo.m_shapeKey=key;
        collector->addHit(result);
    }
    __forceinline void emitHit(const hknpShapeQueryInfo& query,T* collector,const hknpBody* targetBody,unsigned key) {
        hknpCollisionResult result(false);
        result.m_queryBodyInfo.m_bodyId=query.m_body ? query.m_body->m_id : hknpBodyId(0x7fffffff);
        result.m_hitBodyInfo.m_bodyId=targetBody ? targetBody->m_id : hknpBodyId(0x7fffffff);
        result.m_hitBodyInfo.m_shapeKey=key;
        collector->addHit(result);
    }
    __forceinline void processSimdTreeLeaf(unsigned leafIndex) {
        const hknpShapeKeyPath& path=m_targetShapeInfo->m_shapeKeyPath;
        const unsigned bits=path.m_size+m_targetShape->m_numShapeKeyBits;
        const unsigned key=(((leafIndex+1) << (sizeof(unsigned)*8-(bits&255u)))-1)
                         | (path.m_key&DAT_142dbe8c0[path.m_size]);
        const hknpCollisionQueryType::Enum type=hknpCollisionQueryType::AABB_QUERY;
        if (m_queryContext->m_shapeTagCodec) {
            hknpQueryFilterData data=*m_targetShapeFilterData;
            hkUint16 tag=m_targetShape->m_geometry->getShapeTag(leafIndex);
            m_shapeTagCodec->decode(tag,type,m_targetShapeInfo->m_body,m_targetShapeInfo->m_rootShape,
                                      m_targetShape,key,0,data);
            if (m_query->m_filter) {
                hknpCollisionFilter::FilterInput inA;
                inA.m_filterData=m_query->m_filterData;
                inA.m_body=m_queryShapeInfo->m_body;
                inA.m_rootShape=m_queryShapeInfo->m_rootShape;
                inA.m_parentShape=m_queryShapeInfo->m_parentShape;
                inA.m_shapeKey=m_queryShapeInfo->m_shapeKeyPath.m_key;
                inA.m_shape=0;
                hknpCollisionFilter::FilterInput inB;
                inB.m_filterData=data;
                inB.m_body=m_targetShapeInfo->m_body;
                inB.m_rootShape=m_targetShapeInfo->m_rootShape;
                inB.m_parentShape=m_targetShape;
                inB.m_shapeKey=key;
                inB.m_shape=0;
                if (!m_query->m_filter->isCollisionEnabled(type,true,inA,inB)) return;
            }
            {
                emitHit(*m_queryShapeInfo,m_collector,m_targetShapeInfo->m_body,data,key);
            }
        } else {
            emitHit(*m_queryShapeInfo,m_collector,m_targetShapeInfo->m_body,key);
        }
    }
};
static_assert(sizeof(AabbOverlaps<hknpCollisionQueryCollector>)==64,"query state");

template<> void AabbOverlaps<hknpCollisionQueryCollector>::processSimdTreeLeaves(const hkIntVector& leavesData,int numLeaves)
{
    switch (numLeaves) {
        case 4: processSimdTreeLeaf(leavesData.getU32<3>());
        case 3: processSimdTreeLeaf(leavesData.getU32<2>());
        case 2: processSimdTreeLeaf(leavesData.getU32<1>());
        case 1: processSimdTreeLeaf(leavesData.getU32<0>());
    }
}
}
}   // namespace f4m_141693a80
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
