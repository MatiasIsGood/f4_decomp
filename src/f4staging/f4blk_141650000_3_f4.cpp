// src/f4staging/f4blk_141650000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141653df0
namespace f4m_141653df0 {
struct hkDiagonalizedMassProperties {
    hkReal m_volume;
    hkReal m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties {
    void pack(const hkDiagonalizedMassProperties& massProperties);

    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertiaTensor;
    hkPackedUnitVector<4> m_majorAxisSpace;
    hkReal m_volume;
    hkReal m_mass;
};

struct hknpShapeMassProperties : hkReferencedObject {
    virtual ~hknpShapeMassProperties();
    virtual const hkClass* getClassType() const;

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

    using hkReferencedObject::operator delete;

    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties
{
public:
    hkRefCountedProperties();
    hkReferencedObject* accessProperty(hkUint16 key) const;

    enum ReferenceCountHandling { ADD_REFERENCE };

    void addProperty(hkUint16 key, hkReferencedObject* object)
    {
        addPropertyInternal(key, object, ADD_REFERENCE);
    }

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

protected:
    void addPropertyInternal(hkUint16 key, hkReferencedObject* object, ReferenceCountHandling handling);

private:
    struct Entry;
    hkArray<Entry> m_entries;
};

struct hknpShapeType { enum Enum : int; };
struct hknpCollisionDispatchType { enum Enum : unsigned char; };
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
struct hkGeometry;
class hkcdGsk { public: struct Cache; };
class hkcdVertex;
template <typename T> class hkBlockStream { public: class Writer; };

class hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int face, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int face, hkVector4f& plane, hkcdVertex* vertices) const;
    virtual int getSupportingFace(const hkVector4f& direction, const hkVector4f& surfaceNormal,
                                  const hkcdGsk::Cache* cache, bool useCache, hkUint32 flags,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexId,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* keys, int capacity, hkUint32 previousKey, const GetShapeKeysConfig& config) const;
    virtual int getLeafShapes(const hkUint32* keys, int keyCount, hknpShapeCollector* collectors) const;
    virtual void castRayImpl(hknpCollisionQueryContext* context, const hknpRayCastQuery& query,
                             const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                             hknpCollisionQueryCollector* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& shapeInfo,
                                hknpCollisionQueryCollector* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* aabb) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData,
                               const hknpShapeQueryInfo& targetInfo, hkArray<hkUint32>* keys, hkAabb* aabb) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo& solverInfo, const hknpCdBody& body, int detail) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;

    void setMassProperties(const MassConfig& config);

private:
    enum FlagsEnum : unsigned short;
    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

// src: PC_PDB_2019 0x141653df0
void hknpShape::setMassProperties(const MassConfig& config)
{
    hkDiagonalizedMassProperties massProperties;
    buildMassProperties(config, massProperties);

    const hkUint16 massPropertiesKey = 0xf100;
    hknpShapeMassProperties* existing;
    if (!m_properties) {
        existing = nullptr;
    } else {
        existing = static_cast<hknpShapeMassProperties*>(m_properties->accessProperty(massPropertiesKey));
    }
    hknpShapeMassProperties* property = existing ? existing : new hknpShapeMassProperties;
    property->m_massProperties.pack(massProperties);

    if (!m_properties) {
        m_properties = new hkRefCountedProperties;
    }
    m_properties->addProperty(massPropertiesKey, property);
    if (!existing) {
        property->removeReference();
    }
}
}   // namespace f4m_141653df0

// @f4 0x141653f20
namespace f4m_141653f20 {
struct hkDiagonalizedMassProperties {
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties {
    void pack(const hkDiagonalizedMassProperties& massProperties);

    hkPackedVector3 m_centerOfMass;
    hkPackedVector3 m_inertiaTensor;
    hkPackedUnitVector<4> m_majorAxisSpace;
    float m_volume;
    float m_mass;
};

struct hknpShapeMassProperties : hkReferencedObject {
    virtual ~hknpShapeMassProperties();
    virtual const hkClass* getClassType() const;

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

    using hkReferencedObject::operator delete;

    hkCompressedMassProperties m_massProperties;
};

class hkRefCountedProperties {
public:
    hkRefCountedProperties();
    hkReferencedObject* accessProperty(unsigned short key) const;

    enum ReferenceCountHandling { ADD_REFERENCE };

    void addProperty(unsigned short key, hkReferencedObject* object)
    {
        addPropertyInternal(key, object, ADD_REFERENCE);
    }

    static void* operator new(hk_size_t size) throw()
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->heap().blockAlloc(static_cast<int>(size));
    }

protected:
    void addPropertyInternal(unsigned short key, hkReferencedObject* object, ReferenceCountHandling handling);

private:
    struct Entry;
    hkArray<Entry> m_entries;
};

class hknpShape : public hkReferencedObject {
public:
    void setMassProperties(const hkDiagonalizedMassProperties& massProperties);

private:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x141653f20
void hknpShape::setMassProperties(const hkDiagonalizedMassProperties& massProperties)
{
    const unsigned short massPropertiesKey = 0xf100;
    hknpShapeMassProperties* existing;
    if (!m_properties) {
        existing = 0;
    } else {
        existing = static_cast<hknpShapeMassProperties*>(m_properties->accessProperty(massPropertiesKey));
    }
    hknpShapeMassProperties* property = existing ? existing : new hknpShapeMassProperties;
    property->m_massProperties.pack(massProperties);

    if (!m_properties) {
        m_properties = new hkRefCountedProperties;
    }
    m_properties->addProperty(massPropertiesKey, property);
    if (!existing) {
        property->removeReference();
    }
}
}   // namespace f4m_141653f20
