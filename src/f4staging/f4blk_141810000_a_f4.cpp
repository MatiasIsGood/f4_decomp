// src/f4staging/f4blk_141810000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14181a170
namespace f4m_14181a170 {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int u);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

extern const char DAT_142dcb290[];
extern const char DAT_142dcb200[];

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkgpConvexHullImpl
{
public:
    char pad000[0x140];
    hkTransformf m_inertiaSpace;        // 0x140
    hkVector4f m_inertiaDiagonal;       // 0x180
    char pad190[0x1e8 - 0x190];
    unsigned int m_numVertices;         // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_a;
    int m_b;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    void getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const;

    hkgpConvexHullImpl* m_data;     // 0x10
};

// src: PC_PDB_2019 0x14181a170
void hkgpConvexHull::getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (!impl->m_hasMassProperties)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No mass properties available (" << impl->m_numVertices << DAT_142dcb290;
        if (hkError::messageError(0x79f9d887, assertBuf, DAT_142dcb200, 0x16e))
            __debugbreak();
    }
    inertiaSpace = m_data->m_inertiaSpace;
    inertiaDiagonal.m_quad = m_data->m_inertiaDiagonal.m_quad;
}
}   // namespace f4m_14181a170

// @f4 0x14181a530
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14181a530 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct PositionAsTransform {};
  template <class Transform>
  void buildBevelPlanes(float maxCosAngle,
                        hkArray<hkVector4f> &bevelPlanes) const;
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
};
extern const char DAT_142dcb290[];
extern const char DAT_142dcb200[];
class hkgpConvexHull : public hkReferencedObject {
  hkgpConvexHullImpl *m_data;

public:
  void getLocalInertia(hkTransformf &, hkVector4f &) const;
  hkSimdFloat32 getWidth(const hkVector4f &) const;
  void getMajorPlanes(hkVector4f planes[]) const;
};
// src: PC_PDB_2019 0x14181a530
void hkgpConvexHull::getMajorPlanes(hkVector4f planes[]) const {
  const hkgpConvexHullImpl *impl = m_data;
  if (!impl->m_hasMassProperties) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No mass properties available (" << impl->m_uid << DAT_142dcb290;
    if (hkError::messageError(0x79f9d887, text, DAT_142dcb200, 366))
      __debugbreak();
  }
  hkTransformf local;
  {
    hkVector4f inertia;
    getLocalInertia(local, inertia);
  }
  int indices[3] = {0, 1, 2};
  hkSimdFloat32 widths[3];
  widths[0] = getWidth(local.getColumn<0>());
  widths[1] = getWidth(local.getColumn<1>());
  widths[2] = getWidth(local.getColumn<2>());
  for (int i = 0; i < 2; ++i) {
    int j = i + 1;
    if (widths[i].isLess(widths[j])) {
      hkMath::swap(widths[i], widths[j]);
      hkMath::swap(indices[i], indices[j]);
      i = -1;
    }
  }
  for (int i = 0; i < 3; ++i) {
    planes[i] = local.getColumn(indices[i]);
    planes[i].normalizeIfNotZero<3>();
    planes[i].setPlaneConstant(local.getTranslation());
  }
}
}   // namespace f4m_14181a530
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
