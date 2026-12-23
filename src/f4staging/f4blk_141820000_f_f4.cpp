// src/f4staging/f4blk_141820000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14182fb50
namespace f4m_14182fb50 {
extern hkContainerTempAllocator::Allocator DAT_14382a4c8;
struct GeometryTempAllocator {
    hkMemoryAllocator &get(const void *) const { return DAT_14382a4c8; }
};
struct hkGeometry;
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
    hkStridedVertices(const hkVector4f *p, int n)
        : m_vertices(reinterpret_cast<const float *>(p)), m_numVertices(n), m_striding(sizeof(*p)) {}
};
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
            m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
        BuildConfig();
    };
    enum Inputs { ORIGINAL };
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkStridedVertices &, const BuildConfig &);
    void generateGeometry(Inputs, hkGeometry &, int, bool) const;
    void *m_data, *m_userData, *m_userObject;
};
class hkGeometryProcessing {
public:
    static void octahedronToNormal(const hkVector4f &, hkVector4f &);
};
class hkGeometryUtils {
public:
    static void createSphere(const hkVector4f &, float, int, hkGeometry *, int);
};
// src: PC_PDB_2019 0x14182fb50
void hkGeometryUtils::createSphere(const hkVector4f &center, float radius, int numSteps, hkGeometry *geomOut, int material) {
    hkArray<hkVector4f, GeometryTempAllocator> vertices;
    vertices.reserve(numSteps * numSteps);
    const hkSimdFloat32 scaledRadius = hkSimdFloat32::fromFloat(radius);
    const float step = 1.0f / (numSteps - 1);
    for (int i = 0; i < numSteps; ++i) {
        for (int j = 0; j < numSteps; ++j) {
            hkVector4f uv;
            uv.set(i * step, j * step, 0.0f, 0.0f);
            hkVector4f &normal = vertices.expandOne();
            hkGeometryProcessing::octahedronToNormal(uv, normal);
            normal.mul(scaledRadius);
            normal.add(center);
        }
    }
    hkgpConvexHull hull;
    hull.build(hkStridedVertices(vertices.begin(), vertices.getSize()), hkgpConvexHull::BuildConfig());
    hull.generateGeometry(hkgpConvexHull::ORIGINAL, *geomOut, material, true);
}
}   // namespace f4m_14182fb50

// @f4 0x14182fe70
namespace f4m_14182fe70 {
class hkGeometryUtils {
public:
  struct IVertices {
    virtual ~IVertices();
    virtual int getNumVertices() const = 0;
    virtual void getVertex(int index, hkVector4f &out) const = 0;
    virtual bool isWeldingAllowed(int a, int b) const = 0;
  };
};
namespace weldVerticesVirtualNs {
struct VertexRef {
  hkSimdFloat32 x;
  int index;
};
} // namespace weldVerticesVirtualNs
namespace hkAlgorithm {
template <class T> class less {};
template <class T, class C> void quickSortRecursive(T *, int, int, C);
template <class T, class C> inline void quickSort(T *items, int n, C cmp) {
  if (n > 1)
    quickSortRecursive(items, 0, n - 1, cmp);
}
} // namespace hkAlgorithm
int FUN_14182fe70(const hkGeometryUtils::IVertices *vertices,
                  hkArray<int> &remap, float threshold) {
  using weldVerticesVirtualNs::VertexRef;
  hkSimdFloat32 tolerance;
  tolerance.setFromFloat(threshold);
  hkSimdFloat32 squared = tolerance * tolerance;
  int count = vertices->getNumVertices();
  hkArray<VertexRef> refs(count);
  int unique = 0;
  remap.setSize(count);
  VertexRef *entries = refs.begin();
  for (int i = 0; i < count; ++i) {
    hkVector4f point;
    vertices->getVertex(i, point);
    entries[i].x = point.getComponent<0>();
    entries[i].index = i;
  }
  hkAlgorithm::quickSort(refs.begin(), count, hkAlgorithm::less<VertexRef>());

  for (int i = 0; i < count; ++i) {
    VertexRef &base = refs[i];
    if (base.index < 0)
      continue;
    remap[base.index] = base.index;
    hkVector4f point;
    vertices->getVertex(base.index, point);
    for (int j = i + 1; j < count; ++j) {
      VertexRef &other = refs[j];
      if (other.index < 0)
        continue;
      if ((other.x - base.x).isGreater(tolerance))
        break;
      hkVector4f q;
      vertices->getVertex(other.index, q);
      if (point.distanceToSquared(q).isLessEqual(squared) &&
          vertices->isWeldingAllowed(other.index, base.index)) {
        remap[other.index] = base.index;
        other.index = -1;
      }
    }
    base.index = -1;
    ++unique;
  }
  return unique;
}
}   // namespace f4m_14182fe70
