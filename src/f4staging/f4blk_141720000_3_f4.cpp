// src/f4staging/f4blk_141720000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141723070
#pragma push_macro("g_vectorfConstants")
namespace f4m_141723070 {
// The Havok vector constant table used by this physics unit.
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

struct hkMassProperties {
    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;

    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkDiagonalizedMassProperties {
    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertia;
    hkQuaternionf m_majorAxisSpace;

    void unpack(hkMassProperties* properties) const;
};

struct hkCompressedMassProperties {
    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertia[4];
    hkUint16 m_majorAxisSpace[4];
    hkReal m_volume;
    hkReal m_mass;

    void unpack(hkMassProperties& properties) const;
};

struct hknpShapeMassProperties : hkReferencedObject {
    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties {
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
class hkcdGsk {
public:
    struct Cache;
};
template <typename T>
class hkBlockStream {
public:
    class Writer;
};
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpSolverInfo;

class hknpShape : public hkReferencedObject {
public:
    enum PropertyKey { MASS_PROPERTIES = 0xf100 };

    struct MassConfig {
        enum Quality { QUALITY_LOW };

        Quality m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;

        MassConfig()
        {
            m_massOrNegativeDensity = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = QUALITY_LOW;
        }
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& plane, int& minAngle) const;
    virtual int getFaceVertices(int face, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& point, const hkVector4f& direction, const hkcdGsk::Cache* cache,
                                  bool useB, hkUint32 key, hkVector4f& plane, int& minAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int capacity, hkUint32 previousKey, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint64* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& shapeInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* aabb) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& shapeInfo, hkArray<hkUint32>* keys,
                               hkAabb* aabb) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int lod) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& properties) const;

    hkUint8 m_shapeData[0x10];
    hkRefCountedProperties* m_properties;
};

struct hkMassElement {
    hkMassProperties m_properties;
    hkTransformf m_transform;

    hkMassElement() { m_transform.setIdentity(); }
};

class hkInertiaTensorComputer {
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& properties);
};

struct hknpBodyCinfo {
    const hknpShape* m_shape;
    hkUint8 m_bodyData[0x28];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_bodyOptions[0x10];
};

struct hknpMotionPropertiesId : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesId> {
    enum Preset { KEYFRAMED = 2 };

    explicit hknpMotionPropertiesId(int value) { m_value = static_cast<hkUint16>(value); }
};

struct hknpMotionCinfo {
    hknpMotionPropertiesId m_motionPropertiesId;
    hkBool m_enableDeactivation;
    hkReal m_inverseMass;
    hkReal m_massFactor;
    hkReal m_maxLinearAccelerationDistancePerStep;
    hkReal m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;

    void initializeAsKeyFramed(const hknpBodyCinfo* bodyCinfos, int numBodies);
};

static inline const hknpShapeMassProperties* getShapeMassProperties(const hknpShape* shape)
{
    return shape->m_properties
        ? static_cast<const hknpShapeMassProperties*>(shape->m_properties->accessProperty(hknpShape::MASS_PROPERTIES))
        : 0;
}

static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo stride");
static_assert(sizeof(hkMassElement) == 0x90, "hkMassElement stride");

// src: shared symbols, 0x141723070
void hknpMotionCinfo::initializeAsKeyFramed(const hknpBodyCinfo* bodyCinfos, int numBodies)
{
    const hkQuaternionf& orientation = bodyCinfos[0].m_orientation;
    hkTransformf bodyTransform;
    bodyTransform.getRotation().set(orientation);
    bodyTransform.getTranslation().setXYZ_W(bodyCinfos[0].m_position, hkVector4f::getZero());

    hkMassProperties properties;
    if (numBodies == 1) {
        const hknpShape* shape = bodyCinfos[0].m_shape;
        if (const hknpShapeMassProperties* stored = getShapeMassProperties(shape)) {
            stored->m_massProperties.unpack(properties);
        } else {
            const hknpShape::MassConfig config;
            hkDiagonalizedMassProperties diagonalized;
            shape->buildMassProperties(config, diagonalized);
            diagonalized.unpack(&properties);
        }
    } else {
        hkArray<hkMassElement> elements;
        elements.setSize(numBodies);
        for (int i = 0; i < numBodies; ++i) {
            const hknpShape* shape = bodyCinfos[i].m_shape;
            hkMassProperties& elementProperties = elements[i].m_properties;
            if (const hknpShapeMassProperties* stored = getShapeMassProperties(shape)) {
                stored->m_massProperties.unpack(elementProperties);
            } else {
                const hknpShape::MassConfig config;
                hkDiagonalizedMassProperties diagonalized;
                shape->buildMassProperties(config, diagonalized);
                diagonalized.unpack(&elementProperties);
            }
            hkTransformf bodyTransformOther;
            bodyTransformOther.set(bodyCinfos[i].m_orientation, bodyCinfos[i].m_position);
            elements[i].m_transform.setMulMulInverse(bodyTransformOther, bodyTransform);
        }
        hkInertiaTensorComputer::combineMassProperties(elements, properties);
    }

    m_centerOfMassWorld.setTransformedPos(bodyTransform, properties.m_centerOfMass);
    m_orientation = orientation;
    m_inverseInertiaLocal.setZero();
    m_inverseMass = 0.0f;
    m_motionPropertiesId = hknpMotionPropertiesId(hknpMotionPropertiesId::KEYFRAMED);
}
}   // namespace f4m_141723070
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141723660
#pragma push_macro("g_vectorfConstants")
namespace f4m_141723660 {
#define g_vectorfConstants DAT_143828450

struct hkMassProperties
{
    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* propertiesOut) const;

    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
    hkReal m_volume;
    hkReal m_mass;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& propertiesOut) const;

    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertiaTensor[4];
    hkInt16 m_majorAxisSpace[4];
    hkReal m_volume;
    hkReal m_mass;
};

struct hknpShapeMassProperties : hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

class hkcdVertex;
struct hkcdGsk
{
    struct Cache;
};
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};
struct hkGeometry;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
class hknpCollisionQueryCollector;

namespace hknpShapeType
{
enum Enum : int;
}

// src: PC_PDB_2019 0x1414d9650 (shape mass interface and adjacent virtuals)
class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig
    {
        enum Quality
        {
            QUALITY_LOW
        };

        Quality m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrDensity;
    };

    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual class hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& planeOut, int& vertexCountOut) const;
    virtual int getFaceVertices(int face, hkVector4f& planeOut, hkcdVertex* verticesOut) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& position, const hkcdGsk::Cache* cache,
                                  bool useCache, hkUint32 previousFace, hkVector4f& planeOut, int& vertexCountOut) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contactsOut) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int count, hkUint32 previousKey, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint32* keys, int count, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShape,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShape,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShape, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetShape, hkArray<hkUint32>* keysOut, hkAabb* aabbOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShape, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetShape, hknpCollisionQueryCollector* collector,
                               hkAabb* aabbOut) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int level) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& propertiesOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    const hkRefCountedProperties* m_properties;
};

// src: reasoned field layout for the body creation parameters
struct hknpBodyCinfo
{
    hkRefPtr<const hknpShape> m_shape;
    hkUint32 m_motionId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint32 m_collisionFilterInfo;
    hkUint32 m_flags;
    const char* m_name;
    hkUlong m_userData;
    hkReal m_collisionLookAheadDistance;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkVector4f m_centerOfMass;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& propertiesOut);
};

namespace
{
// src: PC_PDB_2019 0x141723660
void getCombinedMassProperties(const hknpBodyCinfo* bodyInfos, int numCinfos, const hkTransformf& refTransform,
                               hkMassProperties& massPropertiesOut)
{
    hkArray<hkMassElement> massElements;
    massElements.setSize(numCinfos);

    for (int i = 0; i < numCinfos; ++i)
    {
        const hknpShape* shape = bodyInfos[i].m_shape;
        hkMassElement& element = massElements[i];
        const hkUint16 massPropertiesKey = 0xf100;
        const hknpShapeMassProperties* shapeMassProperties = shape->m_properties
            ? static_cast<const hknpShapeMassProperties*>(shape->m_properties->accessProperty(massPropertiesKey))
            : 0;

        if (shapeMassProperties)
        {
            shapeMassProperties->m_massProperties.unpack(element.m_properties);
        }
        else
        {
            hkDiagonalizedMassProperties properties;
            hknpShape::MassConfig config;
            config.m_quality = hknpShape::MassConfig::QUALITY_LOW;
            config.m_massOrDensity = -1.0f;
            config.m_inertiaFactor = 1.5f;
            shape->buildMassProperties(config, properties);
            properties.unpack(&element.m_properties);
        }

        hkTransformf bodyTransform;
        bodyTransform.setRotation(bodyInfos[i].m_orientation);
        bodyTransform.setTranslation(bodyInfos[i].m_position);
        massElements[i].m_transform.setMulMulInverse(bodyTransform, refTransform);
    }

    hkInertiaTensorComputer::combineMassProperties(massElements, massPropertiesOut);
}
}
}   // namespace f4m_141723660
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141723ed0
namespace f4m_141723ed0 {
// src: PC_PDB_2019 0x141723ed0

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char DAT_14382a4d0[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0);
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;
    uint32_t m_memAndRef;
    uint32_t m_pad0C;
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem48 {
    uint8_t unk00[0x20];
    hkBaseObject* m_unk20;
    uint8_t unk28[0x08];
};

struct Elem16 {
    uint8_t b[16];
};

class hkbFootIkDriver : public hkReferencedObject {
public:
    virtual ~hkbFootIkDriver();
    hkPodArray<Elem48> m_unk10;           // +0x10
    uint8_t unk20[0x20];                  // +0x20
    hkPodArray<Elem16> m_unk40;           // +0x40
    hkPodArray<uint32_t> m_unk50;         // +0x50
};

hkbFootIkDriver::~hkbFootIkDriver() {
    for (int32_t i = 0; i < m_unk10.m_size; ++i) {
        delete m_unk10.m_data[i].m_unk20;
    }
}
}   // namespace f4m_141723ed0
