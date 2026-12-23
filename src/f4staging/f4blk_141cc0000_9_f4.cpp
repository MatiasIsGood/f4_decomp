// src/f4staging/f4blk_141cc0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141cc9af0
namespace f4m_141cc9af0 {
class NiRTTI;
class NiCloningProcess;

class NiPoint2 {
public:
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
};

class NiPoint4 {
public:
  float x, y, z, w;
  void Set(float fX, float fY, float fZ, float fW) {
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
  }
  NiPoint4 &operator=(const NiPoint4 &kPoint) {
    Set(kPoint.x, kPoint.y, kPoint.z, kPoint.w);
    return *this;
  }
};

class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};

class NiPlane {
public:
  NiPlane();
  NiPoint3 m_kNormal;
  float m_fConstant;
};

class NiFrustumPlanes {
public:
  NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
  NiPlane m_akCullingPlanes[6];
  unsigned int m_uiActivePlanes;
  unsigned int m_uiBasePlaneStates;
  unsigned int m_Pad[2];
};

class NiObject {
public:
  virtual ~NiObject();
  virtual const NiRTTI *GetRTTI() const;
  unsigned int uiRefCount;
};

class BSOcclusionShape : public NiObject {
public:
  BSOcclusionShape();
  NiPoint3 kCenter;
  unsigned int pad_001c;
  NiMatrix3 kRotation;
  unsigned int kCullResult;
  bool bDirtyVertices;
  unsigned char pad_0055[0xb];
};

extern const NiPoint3 DAT_145c08da0;
extern const NiMatrix3 DAT_143848810;

class BSOcclusionPlane : public BSOcclusionShape {
public:
  BSOcclusionPlane();
  virtual ~BSOcclusionPlane();
  virtual const NiRTTI *GetRTTI() const;
  NiPoint2 kHalfExtents;
  NiFrustumPlanes kCachedPlanes;
  NiPoint3 kCachedVertices[4];
  bool bDisabledPlanes[4];
  bool bTwoSided;
  BSOcclusionPlane *pLinkedPlanes[4];
};

// src: PC_PDB_2019 0x141cc9af0
BSOcclusionPlane::BSOcclusionPlane() {
  kCenter.x = DAT_145c08da0.x;
  kCenter.y = DAT_145c08da0.y;
  kCenter.z = DAT_145c08da0.z;
  kHalfExtents = NiPoint2(50.0f, 50.0f);
  kRotation = DAT_143848810;
  kCullResult = 0;
  bTwoSided = true;
  for (unsigned int i = 0; i < 4; ++i)
    pLinkedPlanes[i] = 0;
}
}   // namespace f4m_141cc9af0

// @f4 0x141cc9c70
namespace f4m_141cc9c70 {
class NiPoint2
{
public:
    float x, y;
};

class __declspec(align(16)) NiPoint4
{
public:
    float x, y, z, w;
};

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), uiUnknown64(0x3f) {}
    NiPlane m_akPlanes[6]; // One plane per frustum face.
    unsigned int m_uiActivePlanes; // Name inferred from DisablePlane.
    unsigned int uiUnknown64; // meaning unknown
    unsigned __int64 uiUnknown68; // meaning unknown
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiObject : public NiRefObject
{
};

class BSOcclusionShape : public NiObject
{
public:
    BSOcclusionShape(const NiPoint3& arCenter, const NiMatrix3& arRotation);
    NiPoint3 kCenter; // Name inferred from the constructor parameter.
    NiMatrix3 kRotation; // Name inferred from the constructor parameter.
    unsigned int uiUnknown50; // meaning unknown
    bool bUnknown54; // meaning unknown
};

class BSOcclusionPlane : public BSOcclusionShape
{
public:
    BSOcclusionPlane(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation);
    NiPoint2 kHalfExtents;
    NiFrustumPlanes kCachedPlanes;
    NiPoint3 kCachedVertices[4];
    bool bDisabledPlanes[4];
    bool bTwoSided;
    BSOcclusionPlane* pLinkedPlanes[4];
};

// src: PC_PDB_2019 0x141cc9c70
BSOcclusionPlane::BSOcclusionPlane(const NiPoint3& arCenter, const NiPoint2& arHalfExtents, const NiMatrix3& arRotation)
    : BSOcclusionShape(arCenter, arRotation), kHalfExtents(arHalfExtents), bTwoSided(true)
{
    uiUnknown50 = 0;
    for (int i = 0; i < 4; ++i)
        pLinkedPlanes[i] = 0;
}
}   // namespace f4m_141cc9c70
