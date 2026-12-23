// src/f4staging/f4blk_1412c0000_1_f5_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint4.h"
#include "Actor.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x1412c1830
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1412c1830 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline void Store(NiPoint3 &out, __m128 v) {
  _mm_store_ss(&out.x, v);
  _mm_store_ss(&out.y, _mm_shuffle_ps(v, v, 0x55));
  _mm_store_ss(&out.z, _mm_shuffle_ps(v, v, 0xaa));
}
class NiAVObject : public NiRefObject {
public:
};
class NiPick {
public:
  struct Record {
    NiAVObject *m_spObject;
    NiPoint3 intersect, normal;
    float m_fDistance;
    NiPoint2 texCoord;
  };
  NiPick(unsigned, unsigned);
  ~NiPick();
  bool PickObjects(const NiPoint3 &, const NiPoint3 &, bool);
  unsigned m_ePickType, m_eSortType, m_eIntersectType, m_eCoordinateType;
  bool m_bFrontOnly, m_bObserveAppCullFlag;
  NiAVObject *m_spRoot;
  void *arrayVtable;
  Record **records;
  unsigned short sizes[4];
  unsigned valid;
  unsigned capacity;
  void *intersectionPolicy;
  bool texture, normals, colors, smooth;
  void SetRoot(NiAVObject *p) {
    NiAVObject *old = m_spRoot;
    if (old != p) {
      p->IncRefCount();
      m_spRoot = p;
      if (old) {
        old->DecRefCount();
      }
    }
  }
};
class PlayerCamera {
public:
  char cameraState[0x168];
  float worldFOV;
  float GetAdjusted1stPersonFOV() const;
};
class BSSceneGraph {
public:
  char sceneInfo[0x15c];
  float fov;
};
class NiCamera {
public:
  bool WindowPointToRay(long, long, NiPoint3 &, NiPoint3 &, float, float) const;
};
class BSShaderUtil {
public:
  static void SetCameraFOV(BSSceneGraph *, float, bool, NiCamera *, bool);
};
struct Cursor {
  char state[0x24];
  long x, y;
  char visibility[0x24];
  unsigned count;
};
class PlayerCharacter : public Actor {};
extern NiAVObject *DAT_145adc650;
extern PlayerCharacter *DAT_145aa4388;
extern BSSceneGraph *DAT_145aa4358;
extern PlayerCamera *DAT_1458ceb28;
extern Cursor *DAT_145a67210;
extern unsigned DAT_146541f74, DAT_146541f70;
extern bool DAT_145adc648;
extern NiPoint2 DAT_14380ac00;
extern float DAT_145adc640, DAT_145adc644;
extern NiPoint2 DAT_145adc698;
struct ViewMatrix {
  __m128 row[4];
};
extern ViewMatrix DAT_146721fd0;
static inline __m128 ViewTransform(__m128 v) {
  __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), DAT_146721fd0.row[0]);
  __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), DAT_146721fd0.row[1]);
  __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), DAT_146721fd0.row[2]);
  __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), DAT_146721fd0.row[3]);
  return _mm_add_ps(_mm_add_ps(w, z), _mm_add_ps(y, x));
}
namespace UIUtils {
// src: PC_PDB_2019 0x1412c1830
bool PickScreen(NiCamera *pCamera, bool pickFirstPersonSceneGraph,
                float aScreenThickness, float aRefractStrength) {
  NiAVObject *root = DAT_145adc650;
  DAT_145adc648 = false;
  DAT_14380ac00.x = FLT_MIN;
  DAT_14380ac00.y = FLT_MIN;
  DAT_145adc640 = 0;
  DAT_145adc644 = 0;
  if (!root || !(DAT_145a67210->count > 0))
    return false;
  float fov = DAT_145aa4358->fov;
  BSShaderUtil::SetCameraFOV(DAT_145aa4358,
                             pickFirstPersonSceneGraph
                                 ? DAT_1458ceb28->GetAdjusted1stPersonFOV()
                                 : DAT_1458ceb28->worldFOV,
                             false, 0, true);
  NiPoint3 cursorDir, cameraPoint;
  pCamera->WindowPointToRay(DAT_145a67210->x, DAT_145a67210->y, cameraPoint,
                            cursorDir, static_cast<float>(DAT_146541f70),
                            static_cast<float>(DAT_146541f74));
  if (pickFirstPersonSceneGraph) {
    cameraPoint -= DAT_145aa4388->data.Location;
  }
  {
    NiPick ktemppick(0, 8);
    ktemppick.m_eIntersectType = 1;
    ktemppick.m_eCoordinateType = 0;
    ktemppick.m_eSortType = 0;
    ktemppick.texture = ktemppick.normals = true;
    ktemppick.colors = ktemppick.smooth = false;
    ktemppick.SetRoot(root);
    ktemppick.PickObjects(cameraPoint, cursorDir, false);
    if (ktemppick.valid > 0) {
      DAT_145adc648 = true;
      NiPoint2 UV = ktemppick.records[0]->texCoord;
      DAT_14380ac00.x = UV.x;
      DAT_14380ac00.y = UV.y;
      DAT_145adc698.x = UV.x;
      DAT_145adc698.y = UV.y;
      if (aScreenThickness != 0 && aRefractStrength != 0) {
        const NiPoint3 &hitPoint = ktemppick.records[0]->intersect;
        NiPoint4::NiPoint4Struct point = {hitPoint.x, hitPoint.y, hitPoint.z, 1.0f};
        __m128 xmvect4 = _mm_loadu_ps(&point.x);
        const NiPoint3 &hitNormal = ktemppick.records[0]->normal;
        NiPoint4::NiPoint4Struct normal = {hitNormal.x, hitNormal.y, hitNormal.z, 0.0f};
        __m128 xmNormal = _mm_loadu_ps(&normal.x);
        NiPoint3 eyevect, vs_normal;
        xmvect4 = ViewTransform(xmvect4);
        xmNormal = ViewTransform(xmNormal);
        Store(vs_normal, xmNormal);
        Store(eyevect, _mm_sub_ps(_mm_setzero_ps(), xmvect4));
        eyevect.Unitize();
        NiPoint3 doubled = vs_normal * 2.0f;
        NiPoint3 back = -eyevect;
        float inverse = 1.0f / eyevect.Dot(vs_normal);
        NiPoint3 refracted = (back * inverse + doubled) * aScreenThickness;
        NiPoint2 delta;
        delta.x = refracted.x;
        delta.y = -refracted.y;
        DAT_145adc640 = delta.x * aRefractStrength;
        DAT_145adc644 = delta.y * aRefractStrength;
      }
    }
    BSShaderUtil::SetCameraFOV(DAT_145aa4358, fov, false, 0, true);
  }
  return DAT_145adc648;
}
} // namespace UIUtils
}   // namespace f4m_1412c1830
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
