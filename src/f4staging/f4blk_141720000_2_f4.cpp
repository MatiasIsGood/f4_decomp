// src/f4staging/f4blk_141720000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141722600
#pragma push_macro("g_vectorfConstants")
namespace f4m_141722600 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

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

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* properties) const;

    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertia;
    hkQuaternionf m_inertiaOrientation;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& properties) const;

    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertia[4];
    hkInt16 m_inertiaOrientation[4];
    hkReal m_mass;
    hkReal m_volume;
};

struct hkMassElement
{
    hkMassElement() { m_transform.setIdentity(); }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& properties);
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hknpShapeMassProperties : hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
};

struct hknpShapeType
{
    enum Enum : int;
};
class hkcdVertex;
class hknpShapeSignals;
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

class hkcdGsk
{
public:
    struct Cache;
};

template <typename T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct MassConfig
    {
        enum Quality
        {
            QUALITY_LOW
        };

        MassConfig()
        {
            m_massOrNegativeDensity = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = QUALITY_LOW;
        }

        Quality m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;
    };
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool, hkUint32,
                                  hkVector4f&, int&) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, hkReal, int,
                                          hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&,
                                const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<hkUint32>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*,
                               hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;

    __forceinline hkResult getMassProperties(hkMassProperties& properties) const
    {
        const hkReferencedObject* stored = m_properties ? m_properties->accessProperty(0xf100) : nullptr;
        if (!stored) {
            return HK_FAILURE;
        }
        static_cast<const hknpShapeMassProperties*>(stored)->m_massProperties.unpack(properties);
        return HK_SUCCESS;
    }

    hkUint8 m_shapeSettings[16];
    const hkRefCountedProperties* m_properties;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hkUint8 m_bodySettings[40];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_attachmentSettings[16];
};

struct hknpMotionCinfo
{
    void initialize(const hknpBodyCinfo* bodyCinfos, int numBodies);
    void setOrientationAndInertiaLocal(const hkQuaternionf& orientation, const hkMatrix3f& inertiaTensor);

    hkUint16 m_motionPropertiesId;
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
};

static_assert(sizeof(hkMassProperties) == 0x50, "hkMassProperties layout");
static_assert(sizeof(hkMassElement) == 0x90, "hkMassElement layout");
static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo layout");

// src: shared symbol map
void hknpMotionCinfo::initialize(const hknpBodyCinfo* bodyCinfos, int numBodies)
{
    const hkQuaternionf& orientation = bodyCinfos[0].m_orientation;
    hkTransformf referenceTransform;
    referenceTransform.setRotation(orientation);
    const hkVector4f position = bodyCinfos[0].m_position;

    hkMassProperties massProperties;
    referenceTransform.getTranslation().setXYZ_W(position, hkVector4f::getZero());
    if (numBodies == 1) {
        const hknpShape* shape = bodyCinfos[0].m_shape;
        if (shape->getMassProperties(massProperties) != HK_SUCCESS) {
            const hknpShape::MassConfig config;
            hkDiagonalizedMassProperties diagonalized;
            shape->buildMassProperties(config, diagonalized);
            diagonalized.unpack(&massProperties);
        }
    } else {
        hkArray<hkMassElement> massElements;
        massElements.setSize(numBodies);
        for (int i = 0; i < numBodies; ++i) {
            hkMassElement& element = massElements[i];
            const hknpShape* shape = bodyCinfos[i].m_shape;
            if (shape->getMassProperties(element.m_properties) != HK_SUCCESS) {
                const hknpShape::MassConfig config;
                hkDiagonalizedMassProperties diagonalized;
                shape->buildMassProperties(config, diagonalized);
                diagonalized.unpack(&element.m_properties);
            }
            hkTransformf bodyTransform;
            bodyTransform.setRotation(bodyCinfos[i].m_orientation);
            bodyTransform.setTranslation(bodyCinfos[i].m_position);
            massElements[i].m_transform.setMulMulInverse(bodyTransform, referenceTransform);
        }
        hkInertiaTensorComputer::combineMassProperties(massElements, massProperties);
    }
    m_inverseMass = 1.0f / massProperties.m_mass;
    m_massFactor = 1.0f;
    setOrientationAndInertiaLocal(orientation, massProperties.m_inertiaTensor);
    m_centerOfMassWorld.setTransformedPos(referenceTransform, massProperties.m_centerOfMass);
}
}   // namespace f4m_141722600
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141722940
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141722940 {
// The Havok vector constants and SSE reciprocal coefficient used in this unit.
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo
#undef g_vectorfConstants

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;

    hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkDiagonalizedMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_inertiaOrientation;

    void unpack(hkMassProperties* propertiesOut) const;
};

struct hkCompressedMassProperties
{
    hkInt16 m_centerOfMass[4];
    hkInt16 m_inertiaTensor[4];
    hkInt16 m_inertiaOrientation[4];
    float m_mass;
    float m_volume;

    void unpack(hkMassProperties& propertiesOut) const;
};

struct hknpShapeMassProperties : hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;

    hkMassElement() { m_transform.setIdentity(); }
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& propertiesOut);
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

class hknpShapeSignals;
class hkcdVertex;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpSolverInfo;

struct hknpShapeType
{
    enum Enum : int;
};

namespace hkcdGsk
{
struct Cache;
}

template <class T>
class hkBlockStream
{
public:
    class Writer;
};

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
        float m_inertiaFactor;
        float m_massOrDensity;

        MassConfig(Quality quality, float massOrDensity, float inertiaFactor)
        {
            m_massOrDensity = massOrDensity;
            m_inertiaFactor = inertiaFactor;
            m_quality = quality;
        }
    };

    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& planeOut, int& angleOut) const;
    virtual int getFaceVertices(int face, hkVector4f& planeOut, hkcdVertex verticesOut[]) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& position, const hkcdGsk::Cache* cache,
                                  bool useCache, unsigned int previousFace, hkVector4f& planeOut, int& angleOut) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contactsOut) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, float maxDistance, int vertexOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& writer) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int* keysOut, int capacity, unsigned int previousKey,
                             const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const unsigned int* keys, int count, hknpShapeCollector* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filter, const hknpShapeQueryInfo& shapeInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filter, const hknpShapeQueryInfo& shapeInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filter,
                               const hknpShapeQueryInfo& targetInfo, hkArray<unsigned int>* keysOut, hkAabb* aabbOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryInfo, const hknpQueryFilterData& filter,
                               const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* aabbOut) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int lod) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& propertiesOut) const;

    __forceinline hkResult getMassProperties(hkMassProperties& propertiesOut) const
    {
        if (m_properties)
        {
            const hknpShapeMassProperties* properties =
                static_cast<const hknpShapeMassProperties*>(m_properties->accessProperty(MASS_PROPERTIES_KEY));
            if (properties)
            {
                properties->m_massProperties.unpack(propertiesOut);
                return HK_SUCCESS;
            }
        }
        return HK_FAILURE;
    }

private:
    enum { MASS_PROPERTIES_KEY = 0xf100 };

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    char m_bodySettings[0x28];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    char m_creationSettings[0x10];
};

struct hknpMotionCinfo
{
    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;

    void initializeWithMass(const hknpBodyCinfo* bodyCinfos, int numBodies, float mass);
    void setOrientationAndInertiaLocal(const hkQuaternionf& orientation, const hkMatrix3f& inertia);
};

static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo layout");
static_assert(sizeof(hkMassProperties) == 0x50, "hkMassProperties layout");
static_assert(sizeof(hkMassElement) == 0x90, "hkMassElement layout");

static __forceinline void getOrBuildMassProperties(const hknpShape* shape, hkMassProperties& propertiesOut)
{
    if (shape->getMassProperties(propertiesOut) != HK_SUCCESS)
    {
        const hknpShape::MassConfig config(hknpShape::MassConfig::QUALITY_LOW, -1.0f, 1.5f);
        hkDiagonalizedMassProperties diagonalized;
        shape->buildMassProperties(config, diagonalized);
        diagonalized.unpack(&propertiesOut);
    }
}

// src: PC_PDB_2019 0x141722940
void hknpMotionCinfo::initializeWithMass(const hknpBodyCinfo* bodyCinfos, int numBodies, float mass)
{
    const hkQuaternionf& orientation = bodyCinfos[0].m_orientation;
    hkTransformf firstBodyTransform;
    firstBodyTransform.setRotation(orientation);
    hkMassProperties properties;
    firstBodyTransform.setTranslation(bodyCinfos[0].m_position);
    firstBodyTransform.getTranslation().setW(hkVector4f::getConstant<HK_QUADREAL_0>());

    if (numBodies == 1)
    {
        getOrBuildMassProperties(bodyCinfos[0].m_shape, properties);
    }
    else
    {
        hkArray<hkMassElement> elements;
        elements.setSize(numBodies);
        for (int i = 0; i < numBodies; ++i)
        {
            const hknpShape* shape = bodyCinfos[i].m_shape;
            hkMassProperties& elementProperties = elements[i].m_properties;
            getOrBuildMassProperties(shape, elementProperties);
            hkTransformf bodyTransform;
            bodyTransform.set(bodyCinfos[i].m_orientation, bodyCinfos[i].m_position);
            elements[i].m_transform.setMulMulInverse(bodyTransform, firstBodyTransform);
        }
        hkInertiaTensorComputer::combineMassProperties(elements, properties);
    }

    m_inverseMass = 1.0f / mass;
    hkSimdFloat32 massFactor = hkSimdFloat32::fromFloat(mass);
    massFactor.div(hkSimdFloat32::fromFloat(properties.m_mass));
    m_massFactor = massFactor.getReal();
    properties.m_inertiaTensor.mul(massFactor);
    setOrientationAndInertiaLocal(orientation, properties.m_inertiaTensor);
    m_centerOfMassWorld.setTransformedPos(firstBodyTransform, properties.m_centerOfMass);
}
}   // namespace f4m_141722940
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141722cd0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141722cd0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

struct hkMassProperties
{
    inline hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* properties) const;

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& properties) const;

    __declspec(align(16)) hkUint8 m_packed[32];
};

struct hknpShapeMassProperties : public hkReferencedObject
{
    hkCompressedMassProperties m_massProperties;
};

struct hkMassElement
{
    inline hkMassElement()
    {
        m_transform.setIdentity();
    }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& properties);
};

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hknpShapeType
{
    enum Enum { INVALID };
};

class hknpShapeSignals;
class hkcdVertex;
namespace hkcdGsk { struct Cache; }
template <class T>
class hkBlockStream
{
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

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;

    struct MassConfig
    {
        enum Quality { QUALITY_LOW };

        inline MassConfig()
        {
            m_massOrDensity = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = QUALITY_LOW;
        }

        Quality m_quality;
        float m_inertiaFactor;
        float m_massOrDensity;
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*, bool, hkUint32,
                                  hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const hknpPointQuery&, const hknpQueryFilterData&,
                                const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*,
                               hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<hkUint32>*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& properties) const;

    inline hkResult getMassProperties(hkMassProperties& properties) const
    {
        const hkReferencedObject* property = m_properties ? m_properties->accessProperty(MASS_PROPERTIES) : 0;
        if (property) {
            static_cast<const hknpShapeMassProperties*>(property)->m_massProperties.unpack(properties);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

private:
    enum { MASS_PROPERTIES = 0xf100 };

    hkUint8 m_shapeData[16];
    hkRefCountedProperties* m_properties;
};

struct hknpBodyCinfo
{
    const hknpShape* m_shape;
    hkUint8 m_bodyData[40];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkUint8 m_attachmentData[16];
};

struct hknpMotionCinfo
{
    void initializeWithDensity(const hknpBodyCinfo* bodyCinfos, int numBodies, float density);
    void setOrientationAndInertiaLocal(const hkQuaternionf& orientation, const hkMatrix3f& inertiaTensor);

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

static_assert(sizeof(hkMassProperties) == 0x50, "mass properties layout");
static_assert(sizeof(hkDiagonalizedMassProperties) == 0x40, "diagonalized mass properties layout");
static_assert(sizeof(hkMassElement) == 0x90, "mass element layout");
static_assert(sizeof(hknpBodyCinfo) == 0x60, "body configuration stride");

// src: shared executable symbol map, 0x141722cd0
void hknpMotionCinfo::initializeWithDensity(const hknpBodyCinfo* bodyCinfos, int numBodies, float density)
{
    const hkQuaternionf& firstOrientation = bodyCinfos[0].m_orientation;
    hkTransformf worldFromFirstBody;
    worldFromFirstBody.setRotation(firstOrientation);
    hkVector4f firstPosition;
    firstPosition.setXYZ_W(bodyCinfos[0].m_position, hkVector4f::getConstant<HK_QUADREAL_0>());
    hkMassProperties massProperties;
    worldFromFirstBody.setTranslation(firstPosition);

    if (numBodies == 1) {
        const hknpShape* shape = bodyCinfos[0].m_shape;
        if (shape->getMassProperties(massProperties) != HK_SUCCESS) {
            hknpShape::MassConfig config;
            hkDiagonalizedMassProperties diagonalized;
            shape->buildMassProperties(config, diagonalized);
            diagonalized.unpack(&massProperties);
        }
    } else {
        hkArray<hkMassElement> elements;
        elements.setSize(numBodies);
        for (int i = 0; i < numBodies; ++i) {
            const hknpShape* shape = bodyCinfos[i].m_shape;
            hkMassProperties& bodyMassProperties = elements[i].m_properties;
            if (shape->getMassProperties(bodyMassProperties) != HK_SUCCESS) {
                hknpShape::MassConfig config;
                hkDiagonalizedMassProperties diagonalized;
                shape->buildMassProperties(config, diagonalized);
                diagonalized.unpack(&bodyMassProperties);
            }
            hkTransformf worldFromBody;
            worldFromBody.setRotation(bodyCinfos[i].m_orientation);
            worldFromBody.setTranslation(bodyCinfos[i].m_position);
            elements[i].m_transform.setMulMulInverse(worldFromBody, worldFromFirstBody);
        }
        hkInertiaTensorComputer::combineMassProperties(elements, massProperties);
    }

    const float mass = massProperties.m_volume * density;
    m_inverseMass = 1.0f / mass;
    hkSimdFloat32 massFactor = hkSimdFloat32::fromFloat(mass);
    massFactor.div(hkSimdFloat32::fromFloat(massProperties.m_mass));
    m_massFactor = massFactor.getReal();
    massProperties.m_inertiaTensor.mul(massFactor);
    setOrientationAndInertiaLocal(firstOrientation, massProperties.m_inertiaTensor);
    m_centerOfMassWorld.setTransformedPos(worldFromFirstBody, massProperties.m_centerOfMass);
}
}   // namespace f4m_141722cd0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
