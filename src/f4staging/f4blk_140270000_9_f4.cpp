// src/f4staging/f4blk_140270000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

// @f4 0x140279bd0
namespace f4m_140279bd0 {
namespace NVFlex {
namespace timer {
class CPU;
}
template <class T> class Timer {
  const char *name;
  double enterTime;
  bool myTimerOff;

public:
  Timer(const char *);
  ~Timer();
};
struct CollisionObjectInfo {
  unsigned ng, ns, g0, s0, idx, bodyId;
  bool keepInCache, isStatic;
};
class PinnedArrayAllocator {
public:
  void *data;
  unsigned capacity;
};
} // namespace NVFlex
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
struct FlexCollisionSphere {
  float mRadius;
};
struct FlexCollisionCapsule {
  float mRadius, mHalfHeight;
};
struct FlexCollisionPlane {
  float mPlane[4];
};
class FlexTriangleMesh;
class FlexSDF;
struct FlexCollisionTriangleMesh {
  FlexTriangleMesh *mMesh;
  float mScale;
};
struct FlexCollisionSDF {
  FlexSDF *mField;
  float mScale;
};
union FlexCollisionGeometry {
  FlexCollisionSphere mSphere;
  FlexCollisionCapsule mCapsule;
  FlexCollisionPlane mPlane;
  FlexCollisionTriangleMesh mTriMesh;
  FlexCollisionSDF mSDF;
};
class hknpShape {
public:
  struct Methods {
    void *preceding[12];
    int (*getNumberOfFaces)(const hknpShape *);
    void (*getFaceInfo)(const hknpShape *, int, hkVector4f &, float &);
  } *methods;
  char shapeState[12];
  float m_convexRadius;
};
extern bool FUN_14025c9c0(void *, unsigned);
class hkGeometryUtility {
public:
  static void expandPlanes(hkArray<hkVector4f> &, float);
};
namespace NVFlex {
// src: PC_PDB_2019 0x140279bd0
void convertConvex(
    const hknpShape &shape, float scale, bool bodyIsInCache,
    CollisionObjectInfo &objectInfo,
    BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
    BSTArray<int, PinnedArrayAllocator> &flags) {
  Timer<timer::CPU> t("NVFlex::convertConvex");
  unsigned gindex = objectInfo.g0 + objectInfo.ng,
           sindex = objectInfo.s0 + objectInfo.ns++;
  if (!bodyIsInCache) {
    int faces = shape.methods->getNumberOfFaces(&shape);
    objectInfo.ng += faces;
    FUN_14025c9c0(&geometries, geometries.size + faces);
    {
      BSTArrayAllocatorFunctor<PinnedArrayAllocator> alloc(&flags);
      flags.AddUninitialized(alloc, flags.capacity, sizeof(int));
    }
    hkArray<hkVector4f> planeEquations(faces);
    for (int i = 0; i < faces; ++i) {
      float minAngle;
      shape.methods->getFaceInfo(&shape, i, planeEquations[i], minAngle);
    }
    hkGeometryUtility::expandPlanes(planeEquations, shape.m_convexRadius);
    for (int i = 0; i < faces; ++i) {
      FlexCollisionGeometry g;
      const hkVector4f &plane = planeEquations[i];
      for (int k = 0; k < 4; ++k) {
        if (k == 3)
          g.mPlane.mPlane[3] = scale * plane(3) * 69.99125f;
        else
          g.mPlane.mPlane[k] = plane(k);
      }
      geometries[gindex++] = g;
    }
    flags[sindex] = 2;
  }
}
} // namespace NVFlex
}   // namespace f4m_140279bd0

// @f4 0x140279e10
namespace f4m_140279e10 {
namespace NVFlex {
namespace timer {
class CPU;
}
template <class T> class Timer {
    const char *name;
    double enterTime;
    bool myTimerOff;

  public:
    Timer(const char *);
    ~Timer();
};
struct CollisionObjectInfo {
    unsigned ng, ns, g0, s0, idx, bodyId;
    bool keepInCache, isStatic;
};
class PinnedArrayAllocator {
  public:
    void *data;
    unsigned capacity;
};
} // namespace NVFlex
struct FlexCollisionSphere {
    float mRadius;
};
struct FlexCollisionCapsule {
    float mRadius, mHalfHeight;
};
struct FlexCollisionPlane {
    float mPlane[4];
};
class FlexTriangleMesh;
class FlexSDF;
struct FlexCollisionTriangleMesh {
    FlexTriangleMesh *mMesh;
    float mScale;
};
struct FlexCollisionSDF {
    FlexSDF *mField;
    float mScale;
};
union FlexCollisionGeometry {
    FlexCollisionSphere mSphere;
    FlexCollisionCapsule mCapsule;
    FlexCollisionPlane mPlane;
    FlexCollisionTriangleMesh mTriMesh;
    FlexCollisionSDF mSDF;
};
template <class T> struct hkRelArray {
    unsigned short m_size, m_offset;
    const T *begin() const {
        return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
    }
};
class hknpConvexShape {
  public:
    char shapeHeader[0x14];
    float m_convexRadius;
    char shapeProperties[0x18];
    hkRelArray<hkVector4f> m_vertices;
};
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
};
struct hkGeometry : hkReferencedObject {
    struct Triangle {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
// SetSize receives the pinned geometry array as its object before the new count.
extern bool FUN_14025c9c0(BSTArray<FlexCollisionGeometry, NVFlex::PinnedArrayAllocator> *geometries,
                          unsigned aiNewSize);
class hkGeometryUtility {
  public:
    static void createConvexGeometry(const hkStridedVertices &, hkGeometry &, hkArray<hkVector4f> &);
    static void expandPlanes(hkArray<hkVector4f> &, float);
};
namespace NVFlex {
// src: PC_PDB_2019 0x140279e10
void convertVerticesConvex(const hknpConvexShape &s, float scale, bool bodyIsInCache,
                           CollisionObjectInfo &objectInfo,
                           BSTArray<FlexCollisionGeometry, PinnedArrayAllocator> &geometries,
                           BSTArray<int, PinnedArrayAllocator> &flags) {
    Timer<timer::CPU> t("NVFlex::convertVerticesConvex");
    unsigned sindex = objectInfo.s0 + objectInfo.ns++;
    unsigned gindex = objectInfo.g0 + objectInfo.ng;
    if (!bodyIsInCache) {
        hkStridedVertices vertData;
        vertData.m_vertices = reinterpret_cast<const float *>(s.m_vertices.begin());
        vertData.m_numVertices = s.m_vertices.m_size;
        hkArray<hkVector4f> planeEquations;
        vertData.m_striding = sizeof(hkVector4f);
        hkGeometry outGeom;
        hkGeometryUtility::createConvexGeometry(vertData, outGeom, planeEquations);
        hkGeometryUtility::expandPlanes(planeEquations, s.m_convexRadius);
        int faces = planeEquations.getSize();
        objectInfo.ng += faces;
        FUN_14025c9c0(&geometries, geometries.size + faces);
        {
            BSTArrayAllocatorFunctor<PinnedArrayAllocator> alloc(&flags);
            flags.AddUninitialized(alloc, flags.capacity, sizeof(int));
        }
        for (int i = 0; i < faces; ++i) {
            FlexCollisionGeometry g;
            const hkVector4f *planes = planeEquations.begin();
            for (int j = 0; j < 4; ++j) {
                if (j != 3)
                    g.mPlane.mPlane[j] = planes[i](j);
                else
                    g.mPlane.mPlane[j] = scale * planes[i](j) * 69.99125f;
            }
            static_cast<FlexCollisionGeometry *>(geometries.data)[gindex++] = g;
        }
        static_cast<int *>(flags.data)[sindex] = 2;
    }
}
} // namespace NVFlex
}   // namespace f4m_140279e10
