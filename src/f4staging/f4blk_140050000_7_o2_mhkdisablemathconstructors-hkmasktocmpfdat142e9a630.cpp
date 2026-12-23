// src/f4staging/f4blk_140050000_7_o2_mhkdisablemathconstructors-hkmasktocmpfdat142e9a630.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142e9a630
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C" __declspec(align(16)) const int HK_MASKTOCMP_F[64];

// @f4 0x140057570
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_140057570 {
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142e9a630

#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId {
  hkUint32 m_value;
};
struct hknpMaterialId {
  unsigned short m_value;
};
class hknpSurfaceVelocity : public hkReferencedObject {
public:
  enum Space { WORLD, LOCAL };
  unsigned char m_space;
};
class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity {
public:
  enum ProjectMethod { SIMPLE };
  hknpLinearSurfaceVelocity(const hkVector4f &, Space, ProjectMethod);
  char m_projectionData[0x30 - sizeof(hknpSurfaceVelocity)];
  hkVector4f m_velocity;
};
class hknpMaterial {
public:
  hknpMaterial(const hknpMaterial &);
  hkStringPtr m_name;
  char m_contactProperties[0x28];
  hknpSurfaceVelocity *m_surfaceVelocity;
  char m_collisionProperties[0x18];
};
class hknpMaterialLibrary {
public:
  char m_signals[0x28];
  hknpMaterial *m_entries;
  hknpMaterialId addEntry(const hknpMaterial &);
};
class hknpBody {
public:
  char m_transformAndShape[0x70];
  hknpMaterialId m_materialId;
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
};
class ReadAccess {
public:
  hknpThreadSafetyCheck *check;
  explicit ReadAccess(hknpThreadSafetyCheck &c) : check(&c) { check->acquireReadAccess(); }
  ~ReadAccess() { check->releaseReadAccess(); }
};
class WriteAccess {
public:
  hknpThreadSafetyCheck *check;
  explicit WriteAccess(hknpThreadSafetyCheck &c) : check(&c) { check->acquireWriteAccess(); }
  ~WriteAccess() { check->releaseWriteAccess(); }
};
class hknpWorld {
public:
  enum RebuildCachesMode { KEEP_CACHES };
  void setBodyMaterial(hknpBodyId, hknpMaterialId, RebuildCachesMode);
  char m_worldData[0x5c8];
  hknpMaterialLibrary *m_materialLibrary;
  char m_simulationData[0xc0];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline hknpMaterialLibrary *getMaterialLibrary() {
    ReadAccess guard(m_threadSafetyCheck);
    return m_materialLibrary;
  }
  __forceinline hknpMaterialLibrary *accessMaterialLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    {
      ReadAccess read(m_threadSafetyCheck);
    }
    return m_materialLibrary;
  }
};
class hknpBSWorld : public hknpWorld {};
class bhkNPCollisionObject {
public:
  const hknpBody *GetBody() const;
  hknpBodyId GetBodyId() const;
};
extern hknpBSWorld *FUN_141d7f880(const bhkNPCollisionObject *);
namespace BGSConveyorBelt {
class ConveyorBelt {
public:
  char m_owner[0x10];
  hkRefPtr<hknpLinearSurfaceVelocity> spSurfVel;
  BSFixedString Target;
  hkVector4f LinVelLS;
  bool On, Reverse;
  void SetSurfaceVelocity(hknpBSWorld &, const bhkNPCollisionObject &, hknpSurfaceVelocity *);
};
}

enum ConveyorResult { kReady, kNoWorld = 3, kAlreadySet };
struct ConveyorVisitor {
  BGSConveyorBelt::ConveyorBelt *belt;
  ConveyorResult &result;
};

// src: PC_PDB_2019 0x140057570
unsigned FUN_140057570(const ConveyorVisitor *self, bhkNPCollisionObject *apColObj) throw() {
  hknpBSWorld *world = FUN_141d7f880(apColObj);
  if (world) {
    bool same;
    if (!self->belt->spSurfVel) {
      self->belt->spSurfVel.setAndDontIncrementRefCount(
          new hknpLinearSurfaceVelocity(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                        hknpSurfaceVelocity::LOCAL, hknpLinearSurfaceVelocity::SIMPLE));
      self->belt->spSurfVel->m_space = hknpSurfaceVelocity::WORLD;
      const hkVector4f &sign = self->belt->Reverse ? hkVector4f::getConstant<HK_QUADREAL_MINUS1>()
                                                   : hkVector4f::getConstant<HK_QUADREAL_1>();
      hkVector4f velocity = sign;
      velocity.mul(self->belt->LinVelLS);
      self->belt->spSurfVel->m_velocity = velocity;
    }
    hknpMaterialLibrary *materials = world->getMaterialLibrary();
    const hknpMaterial &material = materials->m_entries[apColObj->GetBody()->m_materialId.m_value];
    same = material.m_surfaceVelocity == self->belt->spSurfVel.val();
    if (!same) {
      hknpMaterial newMat(material);
      newMat.m_surfaceVelocity = self->belt->spSurfVel.val();
      hknpMaterialId newMatId = world->accessMaterialLibrary()->addEntry(newMat);
      world->setBodyMaterial(apColObj->GetBodyId(), newMatId, hknpWorld::KEEP_CACHES);
    }
    if (self->belt->On)
      self->belt->SetSurfaceVelocity(*world, *apColObj, self->belt->spSurfVel.val());
    else
      self->belt->SetSurfaceVelocity(*world, *apColObj, 0);
    self->result = same ? kAlreadySet : kReady;
    return 0;
  }
  self->result = kNoWorld;
  return 0;
}
}   // namespace f4m_140057570
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
