// src/f4staging/f4blk_140320000_4_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <xmmintrin.h>

// @f4 0x140324b10
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140324b10 {
#define NIPOINT3_SPECIAL_MEMBERS

// The shared matrix declaration omits TransformVertices. Its first two arguments are references.
extern void FUN_141b92030(const NiMatrix3 &, const NiPoint3 &, unsigned, const NiPoint3 *,
                          NiPoint3 *);
struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};
static __forceinline NiMatrix3 Multiply(const NiMatrix3 &arRot, const NiMatrix3 &local) {
  NiMatrix3 rot;
  AxisValue a(_mm_load_ps(local.m_pEntry[0].m_pt));
  AxisValue x(*reinterpret_cast<const __m128 *>(arRot.m_pEntry[0].m_pt));
  AxisValue y(_mm_load_ps(arRot.m_pEntry[1].m_pt));
  AxisValue b(_mm_load_ps(local.m_pEntry[1].m_pt));
  AxisValue z(*reinterpret_cast<const __m128 *>(arRot.m_pEntry[2].m_pt));
  AxisValue ax = a.splat<0>() * x;
  __m128 row0 = (a.splat<1>() * y + ax) + a.splat<2>() * z;
  _mm_store_ps(rot.m_pEntry[0].m_pt, row0);
  __m128 row1 = (b.splat<1>() * y + b.splat<0>() * x) + b.splat<2>() * z;
  AxisValue c(_mm_load_ps(local.m_pEntry[2].m_pt));
  __m128 row2 = (c.splat<1>() * y + c.splat<0>() * x) + c.splat<2>() * z;
  _mm_store_ps(rot.m_pEntry[1].m_pt, row1);
  _mm_store_ps(rot.m_pEntry[2].m_pt, row2);
  return rot;
}
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiGeometry;
class NiNode;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
};
class NiAVObject : public NiObject {
public:
  BSFixedString m_kName;
  char sceneState[0x18];
  NiTransform m_kLocal;
};
class NiNode : public NiAVObject {
public:
  char parentState[0x128 - 0x70];
  NiAVObject **children;
  unsigned short capacity, freeIndex;
};
namespace BSGraphics {
class DynamicTriShape;
}
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x148 - 0x70];
  BSGraphics::DynamicTriShape *pRendererData;
  uint64_t uiVertexDesc;
  char registration[8];
  uint64_t GetVertexDesc() const;
  static unsigned CalculateVertexAttributeStreamExt(uint64_t, int);
};
class BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount;
  unsigned short VertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess {
public:
  char accessState[0x28];
  const unsigned char *vertices;
};
class Renderer {
public:
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *);
};
} // namespace BSGraphics
using BSGraphics::Renderer;
using BSGraphics::TriShapeDataAccess;
extern Renderer DAT_1461e0900;
extern BSFixedString DAT_1458d4f08;
const char *BSstristr(const char *, const char *);

// The renderer receives the shape and the wait flag after the receiver.
extern TriShapeDataAccess *FUN_141d0dd30(Renderer *, BSGraphics::DynamicTriShape *, bool);
namespace DirectX {
namespace PackedVector {
float XMConvertHalfToFloat(unsigned short);
}
} // namespace DirectX

struct Half4 {
  unsigned short x, y, z, w;
};
struct PackedPoint {
  union {
    __m128 packed;
    float coord[4];
  };
  static PackedPoint Full(const void *ptr) {
    PackedPoint p;
    p.packed = _mm_loadu_ps(static_cast<const float *>(ptr));
    return p;
  }
  static PackedPoint Half(const Half4 *h) {
    PackedPoint p;
    p.coord[0] = DirectX::PackedVector::XMConvertHalfToFloat(h->x);
    p.coord[1] = DirectX::PackedVector::XMConvertHalfToFloat(h->y);
    p.coord[2] = DirectX::PackedVector::XMConvertHalfToFloat(h->z);
    p.coord[3] = DirectX::PackedVector::XMConvertHalfToFloat(h->w);
    PackedPoint result;
    result.packed = _mm_load_ps(p.coord);
    return result;
  }
};
class TESBoundObject {
public:
  static void CalcBoundingBoxRecursive(NiAVObject *, NiPoint3 *, NiPoint3 *, bool &, bool &,
                                       const NiPoint3 &, const NiMatrix3 &, float, bool);
};
// src: PC_PDB_2019 0x140324b10
void TESBoundObject::CalcBoundingBoxRecursive(NiAVObject *apObject, NiPoint3 *apMin,
                                              NiPoint3 *apMax, bool &abHitTriBasedGeom,
                                              bool &abHitParticlesGeom, const NiPoint3 &arPos,
                                              const NiMatrix3 &arRot, float afScale,
                                              bool abAllowMarkers) {
  if (!apObject)
    return;
  NiNode *node = apObject->IsNode();
  if (node) {
    for (unsigned i = node->freeIndex; i;) {
      NiAVObject *child = node->children[--i];
      if (child) {
        NiMatrix3 rot = Multiply(arRot, child->m_kLocal.m_Rotate);
        __declspec(align(16)) NiPoint3A product;
        const NiPoint3 &t = child->m_kLocal.m_Translate;
        product.x =
            t.x * arRot.m_pEntry[0].v.x + t.y * arRot.m_pEntry[1].v.x + t.z * arRot.m_pEntry[2].v.x;
        product.y =
            t.x * arRot.m_pEntry[0].v.y + t.y * arRot.m_pEntry[1].v.y + t.z * arRot.m_pEntry[2].v.y;
        product.z =
            t.x * arRot.m_pEntry[0].v.z + t.y * arRot.m_pEntry[1].v.z + t.z * arRot.m_pEntry[2].v.z;

        __m128 scaled = _mm_mul_ps(_mm_load_ps(&product.x), _mm_set1_ps(afScale));
        float px = _mm_cvtss_f32(_mm_add_ss(scaled, _mm_load_ss(&arPos.x)));
        float py = arPos.y + _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0x55));
        float pz = arPos.z + _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0xaa));
        NiPoint3 pos(px, py, pz);
        CalcBoundingBoxRecursive(child, apMin, apMax, abHitTriBasedGeom, abHitParticlesGeom, pos,
                                 rot, afScale * child->m_kLocal.m_fScale, abAllowMarkers);
      }
    }
    return;
  }
  BSTriShape *shape;
  if (apObject->IsTriShape() && !apObject->IsDynamicTriShape() &&
      (shape = static_cast<BSTriShape *>(apObject))->VertexCount > 0u &&
      (abAllowMarkers || !BSstristr(shape->m_kName.QString(), DAT_1458d4f08.QString()))) {
    bool full = BSGeometry::CalculateVertexAttributeStreamExt(shape->GetVertexDesc(), 0) == 1;
    if (shape->pRendererData) {
      TriShapeDataAccess *access = FUN_141d0dd30(&DAT_1461e0900, shape->pRendererData, true);
      unsigned stride = static_cast<unsigned>(shape->uiVertexDesc << 2) & 0x3c;
      const unsigned char *v = access->vertices;
      const unsigned char *end = v + shape->VertexCount * stride;
      const Half4 *firstHalf = reinterpret_cast<const Half4 *>(v);
      const PackedPoint &first = full ? PackedPoint::Full(v) : PackedPoint::Half(firstHalf);
      __m128 low = first.packed, high = low;
      const unsigned char *current = v + stride;
      if (current != end) {
        const unsigned char *halfVertex = current;
        do {
          const PackedPoint &point =
              full ? PackedPoint::Full(current)
                   : PackedPoint::Half(reinterpret_cast<const Half4 *>(halfVertex));
          low = _mm_min_ps(low, point.packed);
          high = _mm_max_ps(high, point.packed);
          halfVertex += stride;
          current += stride;
        } while (halfVertex != end);
      }
      NiPoint3 ab[2];
      ab[0].x = _mm_cvtss_f32(low);
      ab[0].y = _mm_cvtss_f32(_mm_shuffle_ps(low, low, 0x55));
      ab[0].z = _mm_cvtss_f32(_mm_shuffle_ps(low, low, 0xaa));
      ab[1].x = _mm_cvtss_f32(high);
      ab[1].y = _mm_cvtss_f32(_mm_shuffle_ps(high, high, 0x55));
      ab[1].z = _mm_cvtss_f32(_mm_shuffle_ps(high, high, 0xaa));
      NiPoint3 transformed[2];
      FUN_141b92030(arRot, arPos, 2, ab, transformed);
      transformed[0].x *= afScale;
      transformed[0].y *= afScale;
      transformed[0].z *= afScale;
      transformed[1].x *= afScale;
      transformed[1].y *= afScale;
      transformed[1].z *= afScale;
      ab[0].x = transformed[0].x;
      ab[0].y = transformed[0].y;
      ab[0].z = transformed[0].z;
      ab[1].x = transformed[0].x;
      ab[1].y = transformed[0].y;
      ab[1].z = transformed[0].z;
      if (transformed[1].x < ab[0].x)
        ab[0].x = transformed[1].x;
      if (transformed[1].x > ab[1].x)
        ab[1].x = transformed[1].x;
      if (transformed[1].y < ab[0].y)
        ab[0].y = transformed[1].y;
      if (transformed[1].y > ab[1].y)
        ab[1].y = transformed[1].y;
      if (transformed[1].z < ab[0].z)
        ab[0].z = transformed[1].z;
      if (transformed[1].z > ab[1].z)
        ab[1].z = transformed[1].z;
      if (ab[0].x < apMin->x)
        apMin->x = ab[0].x;
      if (ab[1].x > apMax->x)
        apMax->x = ab[1].x;
      if (ab[0].y < apMin->y)
        apMin->y = ab[0].y;
      if (ab[1].y > apMax->y)
        apMax->y = ab[1].y;
      if (ab[0].z < apMin->z)
        apMin->z = ab[0].z;
      if (ab[1].z > apMax->z)
        apMax->z = ab[1].z;
      DAT_1461e0900.ReleaseTriShapeDataAccess(access);
    }
    abHitTriBasedGeom = true;
  } else if (apObject->IsParticlesGeom())
    abHitParticlesGeom = true;
}
}   // namespace f4m_140324b10
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
