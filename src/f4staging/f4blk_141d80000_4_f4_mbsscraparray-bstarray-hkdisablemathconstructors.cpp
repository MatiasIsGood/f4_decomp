// src/f4staging/f4blk_141d80000_4_f4_mbsscraparray-bstarray-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141d84090
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141d84090 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(uint32_t auiReserve) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    InitialReserve(functor, auiReserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  uint32_t QSize() const { return size; }
  T &operator[](uint32_t auiIndex) { return static_cast<T *>(data)[auiIndex]; }
  const T &operator[](uint32_t auiIndex) const { return static_cast<const T *>(data)[auiIndex]; }
  int GetItemIndex(const T &arItem, uint32_t auiStartIndex = 0) const {
    int iIndex = -1;
    const uint32_t uiSize = size;
    for (uint32_t i = auiStartIndex; i < uiSize && iIndex == -1; ++i) {
      if ((*this)[i] == arItem)
        iIndex = i;
    }
    return iIndex;
  }
  void AddUnique(const T &arItem) {
    if (GetItemIndex(arItem) == -1)
      Add(arItem);
  }
  uint32_t Add(const T &arItem) {
    uint32_t uiIndex;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      uiIndex = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (uiIndex != 0xffffffff)
      new (&static_cast<T *>(data)[uiIndex]) T(arItem);
    return uiIndex;
  }
};

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
  hknpBodyId() {}
  explicit hknpBodyId(int id) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(id) {}
};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {
  hknpMotionId() {}
  explicit hknpMotionId(int id)
      : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>(id) {}
};
struct hknpBodyQualityId : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdDiscriminant> {
  hknpBodyQualityId() {}
};
struct hknpMaterialId : hkHandle<hkUint16, 0xffff, struct hknpMaterialIdDiscriminant> {
  hknpMaterialId() {}
  explicit hknpMaterialId(int id) : hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant>(id) {}
};
struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {
  enum Preset { STATIC, DYNAMIC, KEYFRAMED, FROZEN, DEBRIS };
  hknpMotionPropertiesId() {}
  explicit hknpMotionPropertiesId(int id)
      : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdDiscriminant>(id) {}
};

class hkLocalFrame : public hkReferencedObject {};
class hknpShape : public hkReferencedObject {};
class hkpConstraintData;

struct hknpBodyCinfo {
  hknpBodyCinfo();
  hknpBodyCinfo &operator=(const hknpBodyCinfo &);
  const hknpShape *m_shape;
  hknpBodyId m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkUint32 m_flags;
  hkReal m_collisionLookAheadDistance;
  hkStringPtr m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkQuaternionf m_orientation;
  hkUint8 m_spuFlags;
  hkRefPtr<hkLocalFrame> m_localFrame;
};

struct hknpMotionCinfo {
  hknpMotionCinfo();
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  hkReal m_inverseMass;
  hkReal m_massFactor;
  hkReal m_maxLinearAccelerationDistancePerStep;
  hkReal m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal;
  hkVector4f m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity;
  hkVector4f m_angularVelocity;
};

class __declspec(align(16)) hknpMotionProperties {
public:
  hknpMotionProperties() : m_isExclusive(0) { setPreset(hknpMotionPropertiesId::DYNAMIC); }
  void setPreset(hknpMotionPropertiesId::Preset preset, float gravityHint = 9.81f,
                 float unitScaleHint = 1.0f);
  hkUint32 m_isExclusive;
  hkUint32 m_flags;
  hkReal m_gravityFactor;
  hkReal m_timeFactor;
  hkReal m_maxLinearSpeed;
  hkReal m_maxAngularSpeed;
  char m_deactivationState[0x40 - 24];
};

class __declspec(align(16)) hknpMaterial {
public:
  hknpMaterial();
  hknpMaterial &operator=(const hknpMaterial &);
  char m_materialState[0x50];
};

class hknpConstraintCinfo {
public:
  hknpConstraintCinfo() : m_constraintData(0), m_flags(0) {}
  hknpConstraintCinfo &operator=(const hknpConstraintCinfo &);
  hkpConstraintData *m_constraintData;
  hknpBodyId m_bodyA;
  hknpBodyId m_bodyB;
  hkUint8 m_flags;
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData();
  hkArray<hknpMaterial> m_materials;
  hkArray<hknpMotionProperties> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<hknpConstraintCinfo> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  hkStringPtr m_name;
};
class hknpPhysicsSystem : public hkReferencedObject {};

class NiObject : public NiRefObject {
public:
  void *operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }

protected:
  NiObject();
};

class bhkPhysicsSystem : public NiObject {
public:
  bhkPhysicsSystem(hknpPhysicsSystemData &arData) : spSystemData(&arData), ActivateOnAdd(false) {}
  virtual ~bhkPhysicsSystem();
  virtual bhkPhysicsSystem *CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA);

  hkRefPtr<hknpPhysicsSystemData> spSystemData;
  hkRefPtr<hknpPhysicsSystem> spSystemInstance;
  bool ActivateOnAdd;
};

// src: PC_PDB_2019 0x141d84090
bhkPhysicsSystem *
bhkPhysicsSystem::CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA) {
  bhkPhysicsSystem *psystem = 0;
  if (arBodyIdxA.QSize() != 0) {

    hknpPhysicsSystemData *pdata = new hknpPhysicsSystemData();
    hkArray<hknpBodyCinfo> &bodies = pdata->m_bodyCinfos;
    bodies.setSize(arBodyIdxA.QSize());
    for (uint32_t i = 0; i < arBodyIdxA.QSize(); ++i)
      bodies[i] = spSystemData->m_bodyCinfos[arBodyIdxA[i]];

    {
      BSScrapArray<hknpMotionId> oldMotionIdA(pdata->m_bodyCinfos.getSize());
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        if (pdata->m_bodyCinfos[i].m_motionId.isValid())
          oldMotionIdA.AddUnique(pdata->m_bodyCinfos[i].m_motionId);
      }
      for (uint32_t i = 0; i < oldMotionIdA.QSize(); ++i) {
        hknpMotionCinfo &motion = pdata->m_motionCinfos.expandOne();
        motion = spSystemData->m_motionCinfos[oldMotionIdA[i].value()];
      }
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        hknpBodyCinfo &body = pdata->m_bodyCinfos[i];
        hknpMotionId newId(oldMotionIdA.GetItemIndex(body.m_motionId));
        if (body.m_motionId.isValid())
          body.m_motionId = newId;
      }
    }

    {
      hkArray<hknpMotionCinfo> &motions = pdata->m_motionCinfos;
      BSScrapArray<hknpMotionPropertiesId> oldMotionPropIdA(motions.getSize());
      for (int i = 0; i < motions.getSize(); ++i) {
        if (motions[i].m_motionPropertiesId.isValid())
          oldMotionPropIdA.AddUnique(motions[i].m_motionPropertiesId);
      }
      for (uint32_t i = 0; i < oldMotionPropIdA.QSize(); ++i) {
        hknpMotionProperties &properties = pdata->m_motionProperties.expandOne();
        properties = spSystemData->m_motionProperties[oldMotionPropIdA[i].value()];
      }
      for (int i = 0; i < motions.getSize(); ++i) {
        const hknpMotionPropertiesId &id = motions[i].m_motionPropertiesId;
        hknpMotionPropertiesId newId(oldMotionPropIdA.GetItemIndex(id));
        if (id.isValid())
          motions[i].m_motionPropertiesId = newId;
      }
    }

    {
      BSScrapArray<hknpMaterialId> oldMaterialIdA(pdata->m_bodyCinfos.getSize());
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        if (pdata->m_bodyCinfos[i].m_materialId.isValid())
          oldMaterialIdA.AddUnique(pdata->m_bodyCinfos[i].m_materialId);
      }
      for (uint32_t i = 0; i < oldMaterialIdA.QSize(); ++i) {
        hknpMaterial &material = pdata->m_materials.expandOne();
        material = spSystemData->m_materials[oldMaterialIdA[i].value()];
      }
      for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i) {
        hknpBodyCinfo &body = pdata->m_bodyCinfos[i];
        hknpMaterialId newId(oldMaterialIdA.GetItemIndex(body.m_materialId));
        if (body.m_materialId.isValid())
          body.m_materialId = newId;
      }
    }

    for (int i = 0; i < spSystemData->m_constraintCinfos.getSize(); ++i) {
      int iBodyA =
          spSystemData->m_constraintCinfos[i].m_bodyA.isValid()
              ? arBodyIdxA.GetItemIndex(spSystemData->m_constraintCinfos[i].m_bodyA.value())
              : -1;
      int iBodyB =
          spSystemData->m_constraintCinfos[i].m_bodyB.isValid()
              ? arBodyIdxA.GetItemIndex(spSystemData->m_constraintCinfos[i].m_bodyB.value())
              : -1;
      if (iBodyA != -1 && iBodyB != -1) {
        hknpConstraintCinfo &newConstraint = pdata->m_constraintCinfos.expandOne();
        newConstraint = spSystemData->m_constraintCinfos[i];
        newConstraint.m_bodyA = hknpBodyId(iBodyA);
        newConstraint.m_bodyB = hknpBodyId(iBodyB);
      }
    }

    for (int i = 0; i < pdata->m_bodyCinfos.getSize(); ++i)
      pdata->m_referencedObjects.pushBack(pdata->m_bodyCinfos[i].m_shape);

    psystem = new bhkPhysicsSystem(*pdata);
    pdata->removeReference();
  }
  return psystem;
}
}   // namespace f4m_141d84090
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
