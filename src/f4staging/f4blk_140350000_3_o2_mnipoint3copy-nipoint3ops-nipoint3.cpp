// src/f4staging/f4blk_140350000_3_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x1403539d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1403539d0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  operator __m128() const { return _mm_load_ps(&x); }
  NiPoint4 &operator=(__m128 v) {
    _mm_store_ps(&x, v);
    return *this;
  }
  void Set(float px, float py, float pz, float pw) {
    x = px;
    y = py;
    z = pz;
    w = pw;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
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
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
  NiPoint3 apply(const NiPoint3 &v) const {
    NiPoint3 result(
        v.x * m_pEntry[0].x + v.y * m_pEntry[1].x + v.z * m_pEntry[2].x,
        v.x * m_pEntry[0].y + v.y * m_pEntry[1].y + v.z * m_pEntry[2].y,
        v.x * m_pEntry[0].z + v.y * m_pEntry[1].z + v.z * m_pEntry[2].z);
    return result;
  }
  NiMatrix3 operator*(const NiMatrix3 &other) const {
    NiMatrix3 result;
    AxisValue xAxis(m_pEntry[0]);
    AxisValue yAxis(m_pEntry[1]);
    AxisValue zAxis(m_pEntry[2]);
    AxisValue first(other.m_pEntry[0]);
    AxisValue second(other.m_pEntry[1]);
    // Q14: the first row's x term is named so its splat comes first, as in
    // the matched sibling 0x140734560; rows two and three stay inline.
    AxisValue firstX = first.splat<0>() * xAxis;
    const __m128 v0 =
        (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis;
    const __m128 v1 =
        (second.splat<1>() * yAxis + second.splat<0>() * xAxis) +
        second.splat<2>() * zAxis;
    result.m_pEntry[0] = v0;
    result.m_pEntry[1] = v1;
    AxisValue third(other.m_pEntry[2]);
    result.m_pEntry[2] =
        (third.splat<1>() * yAxis + third.splat<0>() * xAxis) +
        third.splat<2>() * zAxis;
    return result;
  }
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  char objectAndParent[0x30];
  NiTransform m_kLocal, m_kWorld;
};
class NiNode : public NiAVObject {};
class NiQuaternion {
public:
  float w, x, y, z;
  void ToRotation(NiMatrix3 &) const;
};
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &other) const {
    return data == other.data;
  }
};
extern BSFixedString DAT_1458e3f18;
namespace BSConnectPoint {
class Parent {
public:
  long references;
  BSFixedString ParentName, Name;
  NiQuaternion Rot;
  NiPoint3 Pos;
  float fScale;
  NiNode *FindParent(NiNode *apRoot, const char *apSuffix,
                     NiNode *apAltSearchRoot) const;
};
} // namespace BSConnectPoint
template <class T> struct BSTSmartPointer {
  T *ptr;
  T *operator->() const { return ptr; }
};
// The lambda's captures, in capture order (all by reference).
struct Closure {
  NiNode *&root;
  bool &found;
  NiPoint3 &position;
  NiMatrix3 &rotation;
};
// src: PC_PDB_2019 0x1403539d0
// <lambda_29ed50abf55c93a13eeecc69e36f3717>::operator() (TESObjectWEAP.obj),
// written as a plain function over its closure (kit lambda route).
unsigned FUN_1403539d0(Closure *self,
                       const BSTSmartPointer<BSConnectPoint::Parent> &aspParent) {
  if (aspParent->Name == DAT_1458e3f18) {
    NiNode *node = aspParent->FindParent(self->root, 0, 0);
    if (node) {
      const NiTransform &world = node->m_kWorld;
      self->found = true;
      self->position =
          world.m_Rotate.apply(aspParent->Pos) + world.m_Translate;
      aspParent->Rot.ToRotation(self->rotation);
      self->rotation = world.m_Rotate * self->rotation;
    }
  }
  return !self->found;
}
}   // namespace f4m_1403539d0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
