// src/f4staging/f4blk_141280000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <float.h>
#include <math.h>

// @f4 0x14128cf00
namespace f4m_14128cf00 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
extern NiPoint3 DAT_145c08da0;
class NiPoint2 {
public:
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
};
class NiMatrix3 {
public:
  float row[3][4];
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  NiQuaternion() {}
  void FromRotation(const NiMatrix3 &);
};
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};
class NiAVObject {
public:
  char sceneData[0x30];
  NiMatrix3 rotate;
  NiPoint3 translate;
  void Update(NiUpdateData &);
};
class NiBound {
public:
  NiPoint3 m_kCenter;
  union {
    float m_fRadius;
    int m_iRadiusAsInt;
  };
  NiBound() : m_kCenter(DAT_145c08da0), m_iRadiusAsInt(0) {}
};
struct RotationPositionInfo {
  NiPoint3 position;
  NiQuaternion rotation;
};
struct LoadedInventoryModel {
  void *spItemBase;
  void *pModelObj;
  NiAVObject *spModel;
  float PanMinima[2], PanMaxima[2];
  float fInitialDistance;
  char interpolationData[0x5c];
  NiAVObject *pLightOffsetNode;
};
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *, NiBound &);
}
namespace Interface3D {
class Renderer {
public:
  static Renderer *GetByName(const BSFixedString &);
  void GetWorldPointFromScreenPoint(NiPoint3 &, NiPoint2 &, float, bool);
};
} // namespace Interface3D
extern unsigned FUN_140ae6400(Interface3D::Renderer *);
extern unsigned FUN_140ae63e0(Interface3D::Renderer *);
extern float DAT_143807bd0, DAT_143807bb8, DAT_143807ff0;
class Inventory3DManager {
  char baseData[0x10];
  bool bUseBoundForScale : 1, bStartedZoomThisFrame : 1,
      bUseStoredModelPosition : 1, bRotating : 1,
      bModelPositionInScreenCoords : 1;
  NiPoint3 ModelPosition;
  char modelData[0x34];
  NiPoint3 StoredPostion;
  NiMatrix3 InitialRotation;
  NiQuaternion StoredRotation;
  char inputData[0x20];
  BSFixedString str3DRendererName;

protected:
  void StartItemInterpolation(LoadedInventoryModel &, RotationPositionInfo,
                              RotationPositionInfo);
  void UpdateModelTransform(LoadedInventoryModel &, float);
};

// src: PC_PDB_2019 0x14128cf00
void Inventory3DManager::UpdateModelTransform(LoadedInventoryModel &arModel,
                                              float) {
  RotationPositionInfo start, finish;
  if (bUseStoredModelPosition) {
    start.position = StoredPostion;
    bUseStoredModelPosition = false;
    finish.position = start.position;
    start.rotation = StoredRotation;
    finish.rotation = start.rotation;
  } else {
    NiUpdateData updateData;
    arModel.spModel->Update(updateData);
    float distance = arModel.fInitialDistance;
    if (distance == FLT_MAX) {
      distance = arModel.spModel->translate.Length();
      arModel.fInitialDistance = distance;
    }
    NiBound bound;
    NiPoint3 offset = DAT_145c08da0;
    if (bUseBoundForScale) {
      nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
      offset = arModel.spModel->translate - bound.m_kCenter;
    }
    if (!bUseBoundForScale && !bModelPositionInScreenCoords) {
      NiPoint3 previous = arModel.spModel->translate;
      NiPoint3 offsetPosition(0, DAT_143807bb8, -DAT_143807bd0);
      NiPoint3 position = offsetPosition + ModelPosition;
      arModel.spModel->translate = position;
      arModel.pLightOffsetNode->translate = position;
      arModel.spModel->Update(updateData);
      finish.position = start.position = previous + ModelPosition;
    } else {
      Interface3D::Renderer *renderer =
          Interface3D::Renderer::GetByName(str3DRendererName);
      if (renderer) {
        NiPoint2 screenPoint(ModelPosition.x * FUN_140ae63e0(renderer),
                             ModelPosition.y * FUN_140ae6400(renderer));
        NiPoint3 worldLoc;
        if (bUseBoundForScale) {
          renderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint,
              bound.m_fRadius * ModelPosition.z * DAT_143807ff0, false);
          finish.position = start.position = worldLoc + offset;
        } else {
          renderer->GetWorldPointFromScreenPoint(
              worldLoc, screenPoint, distance * ModelPosition.z, false);
          nsInventory3DManager::CalcWorldBound(arModel.spModel, bound);
          worldLoc.x += arModel.spModel->translate.x;
          worldLoc.z += arModel.spModel->translate.z;
          finish.position = start.position = worldLoc;
        }
      }
    }
    finish.rotation.FromRotation(arModel.spModel->rotate);
    start.rotation = finish.rotation;
  }
  StartItemInterpolation(arModel, start, finish);
}
}   // namespace f4m_14128cf00
