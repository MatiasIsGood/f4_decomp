// src/f4staging/f4blk_141560000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14156f960
namespace f4m_14156f960 {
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
  void *m_properties;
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
};
class hknpCompositeShape : public hknpShape {
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant>
    hknpShapeInstanceId;
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  hkUint16 m_shapeTag, m_destructionTag;
  hkUint8 m_padding[30];
  bool isFree() const { return m_padding[4] != 0; }
};
struct InstanceArray {
  struct Element {
    hknpShapeInstance m_pod;
  };
  hkArray<Element> m_elements;
  int m_firstFree;
  const hknpShapeInstance &operator[](hknpShapeInstanceId index) const {
    return m_elements[index.value()].m_pod;
  }
  int getSize() const { return m_elements.getSize(); }
};
class hknpCompoundShape : public hknpCompositeShape {
public:
  InstanceArray m_instances;
  const hknpShapeInstance &getInstance(hknpShapeInstanceId id) const {
    return m_instances[id];
  }
  void getAllInstanceIds(hkArray<hknpShapeInstanceId> &ids) const {
    const int count = m_instances.getSize();
    ids.reserve(count);
    for (int i = 0; i < count; ++i) {
      hknpShapeInstanceId id(i);
      if (!m_instances[id].isFree())
        ids.pushBackUnchecked(id);
    }
  }
  hkAabb m_aabb;
  hkBool m_isMutable;
  void *m_mutationSignals[3];
};
struct hknpStaticCompoundShapeData : hkReferencedObject {
  struct AabbTree {
    hkArray<hkUint64> m_nodes;
  } m_aabbTree;
};
class hknpStaticCompoundShape : public hknpCompoundShape {
public:
  hknpStaticCompoundShapeData *m_boundingVolumeData;
};
struct hknpShapeKeyMask : hkBaseObject {
  virtual bool commitChanges() = 0;
};
struct hknpCompoundShapeKeyMask : hknpShapeKeyMask {};
struct hknpCompoundShapeInternalsKeyMask : hknpCompoundShapeKeyMask {
  const hknpCompoundShape *m_shape;
  hkArray<hknpShapeKeyMask *> m_instanceMasks;
  hkArray<unsigned> m_filter;
};
class hknpStaticCompoundShapeKeyMask
    : public hknpCompoundShapeInternalsKeyMask {
public:
  hknpStaticCompoundShapeKeyMask(const hknpStaticCompoundShape *);
  virtual bool commitChanges();
};
// src: PC_PDB_2019 0x14156f960
hknpStaticCompoundShapeKeyMask::hknpStaticCompoundShapeKeyMask(
    const hknpStaticCompoundShape *shape) {
  m_shape = shape;
  m_filter.setSize(
      (shape->m_boundingVolumeData->m_aabbTree.m_nodes.getSize() + 31) / 32,
      ~0u);
  hkArray<hknpShapeInstanceId> ids;
  shape->getAllInstanceIds(ids);
  int maxId = 0;
  for (int i = 0; i < ids.getSize(); ++i)
    maxId = hkMath::max2(maxId, int(ids[i].value()));
  m_instanceMasks.setSize(maxId + 1, 0);
  for (int i = 0; i < ids.getSize(); ++i) {
    const hknpShapeInstanceId id = ids[i];
    const hknpShapeInstance &instance = shape->getInstance(id);
    const hknpShape *subShape = instance.m_shape;
    if (subShape->m_dispatchType == 2)
      m_instanceMasks[id.value()] = instance.m_shape->createShapeKeyMask();
  }
  commitChanges();
}
}   // namespace f4m_14156f960
