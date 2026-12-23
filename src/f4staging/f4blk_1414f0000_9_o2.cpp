// src/f4staging/f4blk_1414f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414f9010
namespace f4m_1414f9010 {
class hkcdVertex : public hkVector4f {};

template <typename T>
class hkRelArray
{
public:
    T* begin()
    {
        return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset);
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
protected:
    hkUint64 uiUnknown10;   // meaning unknown
    hkUint64 uiUnknown18;   // meaning unknown
    hkUint64 uiUnknown20;   // meaning unknown
    hkUint64 uiUnknown28;   // meaning unknown
};

class hknpConvexShape : public hknpShape
{
protected:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    hkRelArray<hkVector4f> m_planes;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    void _setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c);
};

// src: PC_PDB_2019 0x1414f9010
void hknpTriangleShape::_setVertices(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c)
{
    hkVector4f* __restrict verts = m_vertices.begin();
    hkVector4f* planes = m_planes.begin();

    hkVector4f normal;
    hkVector4UtilImpl<hkFloat32>::setNormalOfTriangle(normal, a, b, c);
    const hkSimdFloat32 invNormalLen = normal.lengthInverse<3>();

    hkVector4f plane;
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    plane.mul(invNormalLen);

    verts[0] = a;
    verts[1] = b;
    verts[2] = c;
    verts[3] = a;
    verts[0].setInt24W(0);
    verts[1].setInt24W(1);
    verts[2].setInt24W(2);
    verts[3].setInt24W(0);

    planes[0] = plane;
    planes[1].setNeg<4>(plane);
    planes[2] = plane;
    planes[3] = plane;
}
}   // namespace f4m_1414f9010

// @f4 0x1414f9170
namespace f4m_1414f9170 {
struct IntArray_1414f9170 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

extern uint32_t DAT_14382a4d0;

void FUN_1414d7200(void* lockBase, IntArray_1414f9170* array, uint32_t allocatorTag);

void FUN_1414f9170(void* arg1, void* arg2, int32_t value, IntArray_1414f9170* array)
{
    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1414f9170

// @f4 0x1414f91c0
namespace f4m_1414f91c0 {
// src: Havok handle types and collision layout
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(int value)
        : hkHandle(value)
    {}
};

struct hknpMaterialId : hkHandle<hkUint16, 0xffff, hknpMaterialId>
{
    __forceinline explicit hknpMaterialId(int value)
        : hkHandle(value)
    {}
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionId>
{};

struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, hknpBodyQualityId>
{};

class hknpShape;

// src: reasoned bounds and key layout
struct hkAabb16
{
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key2;
};

// src: PC_PDB_2019 body layout
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: initial fraction used in an AABB hit
extern const hkReal DAT_142cbf224;

// src: collision result passed to the hit collector
struct hknpCollisionQueryType
{
    enum Enum
    {
        AABB_QUERY = 5
    };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline BodyInfo()
            : m_materialId(hknpMaterialId::InvalidValue),
              m_shapeKey(0xffffffff),
              m_collisionFilterInfo(0),
              m_userData(0)
        {}

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    __forceinline hknpCollisionResult()
        : m_position(_mm_setzero_ps()),
          m_normal(_mm_setzero_ps()),
          m_fraction(DAT_142cbf224),
          m_hitFlags(0)
    {}

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkEnum<hknpCollisionQueryType::Enum, hkUint32> m_queryType;
    hkUint32 m_hitFlags;
};

// src: PC_PDB_2019 collector layout and virtual hit dispatch
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& result) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x1414f91c0
struct hknpAabbQueryUtil
{
    static void addHit(const hknpBody* __restrict queryBody,
                       const hknpBody* __restrict targetBody,
                       unsigned int targetShapeKey,
                       hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x1414f91c0
void hknpAabbQueryUtil::addHit(const hknpBody* __restrict queryBody,
                             const hknpBody* __restrict targetBody,
                             unsigned int targetShapeKey,
                             hknpCollisionQueryCollector* collector)
{
    // Q14: The result has an explicitly aligned stack allocation.
    __declspec(align(16)) hknpCollisionResult result;
    result.m_queryType = hknpCollisionQueryType::AABB_QUERY;
    result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id
                                              : hknpBodyId(hknpBodyId::InvalidValue);
    result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    collector->addHit(result);
}
}   // namespace f4m_1414f91c0

// @f4 0x1414f9270
namespace f4m_1414f9270 {
struct IntArray_1414f9170;

struct IntArray_f9270_1414f9270 {
    int32_t* data;      
    uint32_t unk08;     
    uint32_t unk0c;     
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,IntArray_1414f9170*,uint32_t);

void FUN_1414f9270(void* arg1, void* arg2, void* arg3, int32_t value, void* arg5, IntArray_f9270_1414f9270* array)
{
    if (array->unk08 == (array->unk0c & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (IntArray_1414f9170*)array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace f4m_1414f9270

// @f4 0x1414f93b0
namespace f4m_1414f93b0 {
struct hknpMinMaxQuadTree;

struct MinMaxLevel_1414f93b0
{
    uint8_t pad[0x10];
    uint16_t m_xRes;    // 0x10
    uint16_t m_yRes;    // 0x12
};

struct hknpMinMaxQuadTree
{
    MinMaxLevel_1414f93b0* m_coarseTreeData;   // hkArray data
    int m_size;
    int m_capacityAndFlags;
    uint32_t pad;
    float m_offset[4];
    float m_multiplier;
    float m_invMultiplier;

    void updateRegion(int minX, int minY, int maxX, int maxY, float* newMinOut, float* newMaxOut);
    void buildTree(float* newMinOut, float* newMaxOut);
};

// src: PC_PDB_2019 0x1414f93b0
void hknpMinMaxQuadTree::buildTree(float* newMinOut, float* newMaxOut)
{
    updateRegion(0, 0, m_coarseTreeData[0].m_xRes - 1, m_coarseTreeData[0].m_yRes - 1, newMinOut, newMaxOut);
}
}   // namespace f4m_1414f93b0
