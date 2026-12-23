// src/f4staging/f4blk_141640000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14164dac0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14164dac0 {
#define g_vectorfConstants DAT_143828450

struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
struct __declspec(align(16)) hknpShape : hkReferencedObject {
  enum ScaleMode { Surface, Vertices };
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  hkUint8 m_padding[8];
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int,
                           GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int,
                            struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(class hknpCollisionQueryContext *,
                           const class hknpRayCastQuery &,
                           const class hknpQueryFilterData &,
                           const class hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *,
                              const class hknpPointQuery &,
                              const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *,
                             const class hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
  virtual int selectLevelOfDetail(const class hknpSolverInfo &,
                                  const hknpCdBody &, int) const;
  virtual void buildMassProperties(const MassConfig &,
                                   struct hkDiagonalizedMassProperties &) const;
  virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &,
                                        struct hkGeometry *) const;
  virtual void checkConsistency() const;
};

struct hknpShape::MassConfig {
  int m_quality;
  float m_inertiaFactor, m_massOrNegativeDensity;
};
struct hkDiagonalizedMassProperties {
  float m_volume, m_mass;
  hkVector4f m_centerOfMass, m_inertiaTensor;
  hkQuaternionf m_majorAxisSpace;
};
class hkCompressedMassProperties {
  unsigned short m_centerOfMass[4], m_inertia[4], m_majorAxisSpace[4];
  float m_mass, m_volume;

public:
  void pack(const hkDiagonalizedMassProperties &);
};
class hknpShapeMassProperties : public hkReferencedObject {
public:
  hkCompressedMassProperties m_compressedMassProperties;
};
class hkRefCountedProperties {
  struct Entry {
    hkReferencedObject *m_object;
    unsigned short m_key;
  };
  hkArray<Entry> m_entries;

public:
  enum ReferenceCountHandling { INCREMENT_REFERENCE_COUNT };
  hkRefCountedProperties();
  hkReferencedObject *accessProperty(unsigned short) const;

protected:
  friend class hknpConvexShape;
  void addPropertyInternal(unsigned short, hkReferencedObject *,
                           ReferenceCountHandling);

public:
  void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)n);
  }
  void operator delete(void *p) {
    hkMemoryRouter::getInstance().heap().blockFree(
        p, sizeof(hkRefCountedProperties));
  }
};
class hkcdVertex : public hkVector4f {};
template <class T> struct hkRelArray {
  unsigned short m_size, m_offset;
  T *begin() {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset);
  }
};
class hknpConvexShape : public hknpShape {
  hkRelArray<hkcdVertex> m_vertices;
  hknpConvexShape(int vertexCount, float radius, unsigned baseSize) {
    m_properties = 0;
    m_flags = 1;
    m_dispatchType = 1;
    m_numShapeKeyBits = 0;
    m_convexRadius = radius;
    m_userData = 0;
    m_vertices.m_size = static_cast<unsigned short>(vertexCount);
    m_vertices.m_offset = static_cast<unsigned short>(
        ((baseSize + 15) & ~15) - offsetof(hknpConvexShape, m_vertices));
  }

public:
  hknpShapeMassProperties *getMassProperties() const {
    if (!m_properties)
      return 0;
    return static_cast<hknpShapeMassProperties *>(
        m_properties->accessProperty(0xf100));
  }
  struct BuildConfig {
    float m_simplificationTolerance;
    hkBool m_shrinkByRadius;
    float m_featurePreservationFactor;
    hkBool m_buildFaces, m_buildMassProperties;
    MassConfig m_massConfig;
    hkTransformf *m_extraTransform;
    unsigned m_sizeOfBaseClass, m_maxNumVertices;
    hkBool m_checkForDegenerateFaces, m_verbose;
  };
  static hknpConvexShape *
  createFromIndexedVertices(const hkVector4f *__restrict,
                            const unsigned short *__restrict, int, float,
                            const BuildConfig &);
};
// src: PC_PDB_2019 0x14164dac0
hknpConvexShape *hknpConvexShape::createFromIndexedVertices(
    const hkVector4f *__restrict vertexBuffer,
    const unsigned short *__restrict indexBuffer, int numVertices, float radius,
    const BuildConfig &config0) {
  if (config0.m_buildFaces)
    return 0;
  BuildConfig config = config0;
  config.m_sizeOfBaseClass = sizeof(hknpConvexShape);
  int count = (numVertices + 3) & ~3;
  int vertexBytes = ((count >> 2) * 64 + 15) & ~15;
  int size = (int(config.m_sizeOfBaseClass) + vertexBytes + 15) & ~15;
  void *storage = hkMemoryRouter::getInstance().heap().blockAlloc(size);
  hknpConvexShape *shape =
      new (storage) hknpConvexShape(count, radius, config.m_sizeOfBaseClass);
  shape->setMemorySizeAndFlags(size);
  hkVector4f *vertices = shape->m_vertices.begin();
  for (int i = 0; i < numVertices; i++) {
    hkVector4f v;
    __m128 loaded = _mm_load_ps(&vertexBuffer[indexBuffer[i]](0));
    *reinterpret_cast<__m128i *>(&v) = _mm_castps_si128(loaded);
    v.setInt24W(i);
    vertices[i] = v;
  }
  hkVector4f v;
  __m128 loaded = _mm_load_ps(&vertexBuffer[indexBuffer[numVertices - 1]](0));
  *reinterpret_cast<__m128i *>(&v) = _mm_castps_si128(loaded);
  v.setInt24W(numVertices - 1);
  for (int i = numVertices; i < count; i++)
    vertices[i] = v;
  if (config.m_buildMassProperties) {
    hkDiagonalizedMassProperties mass;
    shape->buildMassProperties(config.m_massConfig, mass);
    hknpShapeMassProperties *old = shape->getMassProperties();
    hknpShapeMassProperties *property = old ? old : new hknpShapeMassProperties;
    property->m_compressedMassProperties.pack(mass);
    if (!shape->m_properties)
      shape->m_properties = new hkRefCountedProperties;
    shape->m_properties->addPropertyInternal(
        0xf100, property, hkRefCountedProperties::INCREMENT_REFERENCE_COUNT);
    if (!old)
      property->removeReference();
  }
  return shape;
}
}   // namespace f4m_14164dac0
#pragma pop_macro("g_vectorfConstants")
