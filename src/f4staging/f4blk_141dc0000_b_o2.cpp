// src/f4staging/f4blk_141dc0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141dcb000
namespace f4m_141dcb000 {
template <class T, class A> class BSTArray;
template <class T> class NiPointer;
class bhkNPCollisionObject;

class bhkWorld;
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
  hkVector4f getCenterOfMassLocal() const {
    hkVector4f center;
    const hkRotationf &rot = m_transform.getRotation();
    hkSimdFloat32 x = rot.getColumn<0>().getComponent<3>();
    hkSimdFloat32 y = rot.getColumn<1>().getComponent<3>();
    hkSimdFloat32 z = rot.getColumn<2>().getComponent<3>();
    center.set(x, y, z, z);
    return center;
  }
};
struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkUint16 m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const {
    return m_motions[int(id.value())];
  }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1240];
  class hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_motionManager.getMotion(id);
  }
};
class hknpBSWorld : public hknpWorld {};
class bhkPhysicsSystem {
public:
  const hknpBSWorld *getWorld() const;
};
class hknpCharacterRigidBody {
public:
  char characterData[0x20];
  hknpBSWorld *m_world;
};
class bhkCharacterRigidBody {
public:
  char rigidBodyState[16];
  hknpCharacterRigidBody *spCharRigidObject;
  void SetPosition(const hkVector4f &);
  void SetLinearVelocity(const hkVector4f &, float);
};
struct GameStepInfo {
  float m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};
class bhkCharacterController : public NiRefObject {
public:
  virtual class NiRTTI const *GetRTTI() const;
  virtual class NiNode const *IsNode() const;
  virtual class NiNode *IsNode();
  virtual class NiSwitchNode *IsSwitchNode();
  virtual class BSFadeNode *IsFadeNode();
  virtual class BSMultiBoundNode *IsMultiBoundNode();
  virtual class BSGeometry *IsGeometry();
  virtual class NiTriStrips *IsTriStrips();
  virtual class BSTriShape *IsTriShape();
  virtual class BSDynamicTriShape *IsDynamicTriShape();
  virtual class BSSegmentedTriShape *IsSegmentedTriShape();
  virtual class BSSubIndexTriShape *IsSubIndexTriShape();
  virtual class NiGeometry *IsNiGeometry();
  virtual class NiTriBasedGeom *IsNiTriBasedGeom();
  virtual class NiTriShape *IsNiTriShape();
  virtual class NiParticles *IsParticlesGeom();
  virtual class NiParticleSystem *IsParticleSystem();
  virtual class BSLines *IsLinesGeom();
  virtual class NiLight *IsLight();
  virtual class bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual class bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual class bhkRigidBody *IsBhkRigidBody() const;
  virtual class bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual class bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual class NiObject *CreateClone(class NiCloningProcess &);
  virtual void LoadBinary(class NiStream &);
  virtual void LinkObject(class NiStream &);
  virtual bool RegisterStreamables(class NiStream &);
  virtual void SaveBinary(class NiStream &);
  virtual bool IsEqual(class NiObject *);
  virtual void ProcessClone(class NiCloningProcess &);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(class NiStream &);
  virtual class NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(class NiObjectGroup *);
  virtual class NiObjectGroup *GetGroup() const;
  virtual class NiControllerManager *IsNiControllerManager();
  virtual void unresolvedSlot39();
  virtual void SetSceneGraphObject(class NiAVObject *);
  virtual void UpdateWorldData(class NiUpdateData &);
  virtual void unresolvedSlot42();
  virtual void Convert(unsigned int, void *);
  virtual void LockMotionImpl();
  virtual void CreateInstance(class bhkWorld &);
  virtual void AddToWorld(class bhkWorld &);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(class CFilter);
  virtual float GetKeepDistanceImpl() const;
  virtual void InitPhysicsSystemImpl(class bhkCharacterControllerCinfo const &);
  virtual void GetPositionImpl(class hkVector4f &, bool) const;
  virtual void SetPositionImpl(class hkVector4f const &, bool, bool);
  virtual void GetPredictedPositionImpl(class hkVector4f &, bool) const;
  virtual void ClearPreviousStepCachedDataImpl();
  virtual void GetTransformImpl(class hkTransformf &) const;
  virtual void SetTransformImpl(class hkTransformf const &);
  virtual void GetLinearVelocityImpl(class hkVector4f &) const;
  virtual void SetLinearVelocityImpl(class hkVector4f const &);
  virtual bool CheckPenetrationImpl();
  virtual bool IntegrateStepImpl(
      BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> *);
  virtual void FinishMoveImpl(struct MoveData const &);
  virtual void CheckSupportImpl();
  virtual void SetWorldImpl(class bhkWorld *);
  virtual class bhkWorld *GetWorldImpl() const;
  virtual struct hknpBodyId GetBodyIdImpl() const;
  virtual struct hknpBody const *GetBodyImpl() const;
  char collisionState[0x20 - sizeof(NiRefObject)];
  bhkPhysicsSystem *pPhysicsSystem;
  char eventState[0x150 - 0x28];
  GameStepInfo StepInfo;
  char velocities[0x1a0 - 0x160];
  hkVector4f RotCenter;
  char controllerState[0x300 - 0x1b0];
  unsigned iFlags;
  bool IsWarping() const { return (iFlags >> 17) & 1; }
  char characterState[0x450 - 0x304];
  const hknpBody *GetBody() const { return GetBodyImpl(); }
};
class bhkCharRigidBodyController : public bhkCharacterController {
  char listenerData[16];
  bhkCharacterRigidBody CharRigidBody;
  virtual void SetPositionImpl(const hkVector4f &, bool, bool);
};
extern float DAT_146542c2c;
extern const hkSimdFloat32 DAT_142c68f60;
extern float DAT_143851f08;
// src: PC_PDB_2019 0x141dcb000
void bhkCharRigidBodyController::SetPositionImpl(const hkVector4f &arPos,
                                                 bool abApplyCenterOffset,
                                                 bool abForceWarp) {
  hkVector4f cntr = hkVector4f::getZero();
  if (abApplyCenterOffset)
    cntr.setRotatedDir(GetBody()->m_transform.getRotation(), RotCenter);
  hkVector4f hkp;
  hkp.setAdd(arPos, cntr);
  hkVector4f newLinVel = hkVector4f::getZero();
  if (!hkp.allEqual<3>(GetBody()->m_transform.getTranslation(),
                       DAT_142c68f60)) {
    float delta = DAT_146542c2c;
    bhkWorld *world = GetWorldImpl();
    if (!abForceWarp && delta > 0.0f && world && !IsWarping()) {
      hkVector4f newCenterOfMassPosition = GetBody()->getCenterOfMassLocal();
      newCenterOfMassPosition.setRotatedDir(
          GetBody()->m_transform.getRotation(), newCenterOfMassPosition);
      newCenterOfMassPosition.add(hkp);
      hknpMotionId id = GetBody()->m_motionId;
      const hknpMotion &motion = pPhysicsSystem->getWorld()->getMotion(id);
      newLinVel.setSub(newCenterOfMassPosition,
                       motion.m_centerOfMassAndMassFactor);
      newLinVel.mul(hkSimdFloat32(1.0f / delta));
    } else {
      CharRigidBody.SetPosition(hkp);
    }
  }
  if (CharRigidBody.spCharRigidObject &&
      CharRigidBody.spCharRigidObject->m_world)
    CharRigidBody.SetLinearVelocity(newLinVel, StepInfo.m_deltaTime > 0.0f
                                                   ? StepInfo.m_deltaTime
                                                   : DAT_143851f08);
}
}   // namespace f4m_141dcb000

// @f4 0x141dcb3a0
namespace f4m_141dcb3a0 {
extern float DAT_146542c24;
extern "C" float* FUN_1414b3570(void*, int);

struct ResultVec {
    __m128 v;
};

// Stand-in for the motion object returned by the controller; field at +0x60 is used.
struct Motion {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
};

// bhkCharRigidBodyController, virtual slot 53. Vtable slots 0..65 are declared
// so the indirect calls land at their original offsets.
class bhkCharRigidBodyController {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void v24() = 0;
    virtual void v25() = 0;
    virtual void v26() = 0;
    virtual void v27() = 0;
    virtual void v28() = 0;
    virtual void v29() = 0;
    virtual void v30() = 0;
    virtual void v31() = 0;
    virtual void v32() = 0;
    virtual void v33() = 0;
    virtual void v34() = 0;
    virtual void v35() = 0;
    virtual void v36() = 0;
    virtual void v37() = 0;
    virtual void v38() = 0;
    virtual void v39() = 0;
    virtual void v40() = 0;
    virtual void v41() = 0;
    virtual void v42() = 0;
    virtual void v43() = 0;
    virtual void v44() = 0;
    virtual void v45() = 0;
    virtual void v46() = 0;
    virtual void v47() = 0;
    virtual void v48() = 0;
    virtual void v49() = 0;
    virtual void v50() = 0;
    virtual void v51() = 0;
    virtual void v52() = 0;
    virtual void v53() = 0;
    virtual void v54() = 0;
    virtual void v55() = 0;
    virtual void v56() = 0;
    virtual void v57() = 0;
    virtual void v58() = 0;
    virtual void v59() = 0;
    virtual void v60() = 0;
    virtual void v61() = 0;
    virtual void v62() = 0;
    virtual void v63() = 0;
    virtual Motion* v64() = 0;
    virtual void v65(int* out) = 0;

    void FUN_141dcb3a0(ResultVec* out);
};

void bhkCharRigidBodyController::FUN_141dcb3a0(ResultVec* out) {
    v51();
    if (v64()) {
        v64();
        int state;
        float scale = DAT_146542c24;
        v65(&state);
        Motion* motion = v64();
        float* src = FUN_1414b3570(motion->f60, state);
        out->v = _mm_add_ps(_mm_mul_ps(_mm_set1_ps(scale), *(__m128*)src), out->v);
    }
}
}   // namespace f4m_141dcb3a0

// @f4 0x141dcb440
namespace f4m_141dcb440 {
struct Transform_141dcb440 {
    __m128 rows[4];
};

struct bhkCharRigidBodyController_141dcb440 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void Unused64();
    virtual void Unused65();
    virtual const Transform_141dcb440* GetTransform();
};

// src: RTTI (slot 55 of bhkCharRigidBodyController's vtable); the function's name is not known. Copies the transform
// its virtual function 66 returns into the output.
void FUN_141dcb440(bhkCharRigidBodyController_141dcb440* object, Transform_141dcb440* out)
{
    *out = *object->GetTransform();
}
}   // namespace f4m_141dcb440

// @f4 0x141dcb480
namespace f4m_141dcb480 {
struct Guarded;
extern __declspec(thread) char DAT_146a8d539;

Guarded* FUN_141d7f860(void* self);
void FUN_141d6d890(Guarded* g);
void FUN_141d6d8b0(Guarded* g);
void FUN_141d6d8f0(Guarded* g);
void FUN_141d80350(void* self, void* arg);

struct bhkCharRigidBodyController {
    void FUN_141dcb480(void* arg);
};

void bhkCharRigidBodyController::FUN_141dcb480(void* arg)
{
    Guarded* guard = FUN_141d7f860(this);
    int mode = 1;
    if (DAT_146a8d539 == 0) {
        if (guard) {
            FUN_141d6d890(guard);
        }
    } else {
        guard = 0;
        mode = 2;
    }
    FUN_141d80350(this, arg);
    if (guard) {
        if (mode == 0) {
            FUN_141d6d8f0(guard);
        } else {
            FUN_141d6d8b0(guard);
        }
    }
}
}   // namespace f4m_141dcb480

// @f4 0x141dcb520
namespace f4m_141dcb520 {
struct Vec4_141dcb520
{
    __m128 v;
};

extern Vec4_141dcb520 DAT_143828470;

Vec4_141dcb520* FUN_141dcd7b0(void* container);

class bhkCharRigidBodyController
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void FUN_141dcb520_slot41(int* result);       // 0x208
    void FUN_141dcb520(Vec4_141dcb520* out);

    char pad08[0x460 - 8];
    char container[0x10];               // 0x460
};

void bhkCharRigidBodyController::FUN_141dcb520(Vec4_141dcb520* out)
{
    int value;
    FUN_141dcb520_slot41(&value);
    if (value != 0x7fffffff)
        out->v = FUN_141dcd7b0(container)->v;
    else
        out->v = DAT_143828470.v;
}
}   // namespace f4m_141dcb520

// @f4 0x141dcb580
namespace f4m_141dcb580 {
extern float DAT_143851f08;

struct SubObject;

void FUN_141e1e9b0(SubObject* subObject, void* source, float value);

class ObjectBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void* unknown200();
};

struct SubObject
{
    uint8_t unknown000;
};

struct GameObject : ObjectBase
{
    uint8_t unknown008[0x150];
    float unknown158;
    uint8_t unknown15c[0x304];
    SubObject unknown460;
};

void FUN_141dcb580(GameObject* object, void* source)
{
    if (object->unknown200())
    {
        float value = object->unknown158 > 0.0f ? object->unknown158 : DAT_143851f08;
        FUN_141e1e9b0(&object->unknown460, source, value);
    }
}
}   // namespace f4m_141dcb580

// @f4 0x141dcb5e0
namespace f4m_141dcb5e0 {
struct bhkCharRigidBodyController_141dcb5e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Apply(void* member);
};

// src: RTTI (slot 60 of bhkCharRigidBodyController's vtable); the function's name is not known. Applies the member at
// +0x160 through the controller's virtual function 58 and answers false.
bool FUN_141dcb5e0(bhkCharRigidBodyController_141dcb5e0* object)
{
    object->Apply(reinterpret_cast<char*>(object) + 0x160);
    return false;
}
}   // namespace f4m_141dcb5e0

// @f4 0x141dcb610
namespace f4m_141dcb610 {
struct bhkCharRigidBodyController_141dcb610 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Unused58();
    virtual void Unused59();
    virtual void Unused60();
    virtual void Unused61();
    virtual void Unused62();
    virtual void Unused63();
    virtual void* GetWorld();
};

void FUN_141d722a0(void* world, void* controller);

// src: RTTI (slot 61 of bhkCharRigidBodyController's vtable); the function's name is not known. Hands the controller
// to FUN_141d722a0 for the world its virtual function 64 returns, when there is one.
void FUN_141dcb610(bhkCharRigidBodyController_141dcb610* object)
{
    void* world = object->GetWorld();
    if (world) {
        FUN_141d722a0(world, object);
    }
}
}   // namespace f4m_141dcb610

// @f4 0x141dcb650
namespace f4m_141dcb650 {
struct Body_141dcb650 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void GetState(void* position, void* velocity);
};

class bhkCharRigidBodyController;

// src: RTTI (slot 62 of bhkCharRigidBodyController's vtable); the function's name is not known. Clears flag 0x400
// (+0x300), refreshes the position (+0x150) and velocity (+0x270) from the rigid body (+0x470), and keeps +0x280 at
// +0x1E0.
void FUN_141dcb650(bhkCharRigidBodyController* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x300) &= ~0x400u;
    (*reinterpret_cast<Body_141dcb650**>(bytes + 0x470))->GetState(bytes + 0x150, bytes + 0x270);
    *reinterpret_cast<__m128*>(bytes + 0x1E0) = *reinterpret_cast<__m128*>(bytes + 0x280);
}
}   // namespace f4m_141dcb650

// @f4 0x141dcba60
namespace f4m_141dcba60 {
struct Controller_141dcba60
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual void unk198() = 0;
    virtual void unk1a0() = 0;
    virtual void unk1a8() = 0;
    virtual void unk1b0() = 0;
    virtual void unk1b8() = 0;
    virtual void unk1c0() = 0;
    virtual void unk1c8() = 0;
    virtual void unk1d0() = 0;
    virtual void unk1d8() = 0;
    virtual void unk1e0() = 0;
    virtual void unk1e8() = 0;
    virtual void unk1f0() = 0;
    virtual void unk1f8() = 0;
    virtual void unk200() = 0;
    virtual void unk208() = 0;
    virtual void unk210() = 0;
    virtual void unk218() = 0;
    virtual void unk220() = 0;
    virtual void unk228(void* array) = 0;
};

struct CollectedObject_141dcba60
{
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint32_t unk40;      
    uint32_t layer;      
};

struct ScrapAllocator_141dcba60
{
    void* unk00;                            
    CollectedObject_141dcba60** data;       
    uint32_t capacity;                      
};

struct LocalArray_141dcba60
{
    ScrapAllocator_141dcba60 allocator;     
    BSTArrayBase base;                      
};

struct Functor_141dcba60
{
    void* vtable;                           
    ScrapAllocator_141dcba60* allocator;    
};

extern uint8_t DAT_142c49db8;

void FUN_141b10d00(BSTArrayBase* array);
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);
void FUN_141b10fc0(BSTArrayBase* array);
void FUN_141b114b0(ScrapAllocator_141dcba60* allocator);
bool FUN_141d9dd30(uint32_t layer);

// src: PC_PDB_2019 0x141dcba60
bool FUN_141dcba60(Controller_141dcba60* controller)
{
    bool found = false;
    LocalArray_141dcba60 array;
    array.allocator.unk00 = 0;
    array.allocator.data = 0;
    array.allocator.capacity = 0;
    FUN_141b10d00(&array.base);
    Functor_141dcba60 functor;
    functor.vtable = &DAT_142c49db8;
    functor.allocator = &array.allocator;
    FUN_141b10d50(&array.base, *(const BSTArrayBase::IAllocatorFunctor*)&functor, 20, 8);
    controller->unk228(&array);
    for (uint32_t index = 0; index < array.base.size; ++index)
    {
        if (found)
            break;
        CollectedObject_141dcba60* object = array.allocator.data[index];
        found = FUN_141d9dd30(object->layer & 0x7f);
    }
    if (array.allocator.data)
    {
        FUN_141b114b0(&array.allocator);
        array.base.size = 0;
    }
    FUN_141b10fc0(&array.base);
    return found;
}
}   // namespace f4m_141dcba60

// @f4 0x141dcbe20
namespace f4m_141dcbe20 {
struct hknpBodyId {
    hknpBodyId();
    unsigned int m_serialAndIndex;
};

struct hknpCollisionFlags {
    hknpCollisionFlags(int aFlags) : m_storage(aFlags) {}
    int m_storage;
};

struct hknpEventType {
    enum Enum { CONTACT_IMPULSE = 3 };
};

struct hknpEventHandlerInput;
struct hknpEvent;

template <class P0, class P1> class hkSignal2 {
public:
    struct Slot;
    template <class OBJECT, class METHOD> Slot* subscribe(OBJECT* object, METHOD method, const char* name);
    template <class OBJECT, class METHOD> hkBool unsubscribe(OBJECT* object, METHOD method);
};

struct hknpEventSignal : public hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> {};

class hknpWorld {
public:
    enum RebuildCachesMode { REBUILD_COLLISION_CACHES = 0 };
    hknpEventSignal& getEventSignal(hknpEventType::Enum eventType, hknpBodyId id);
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags enabledFlags, RebuildCachesMode cacheBehavior);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags disabledFlags, RebuildCachesMode cacheBehavior);
};

class bhkNonSupportContactEvent;
template <class Event> class BSTEventSink;

template <class Event> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* pSink);
    void UnregisterSink(BSTEventSink<Event>* pSink);

    BSSpinLock kLock;
    BSTArrayHeapAllocator SinksAllocator;
    BSTArrayBase Sinks;
    char pendingData[0x50 - 0x20];
};

struct hknpBody {
    char transform[0x40];
    unsigned int m_flags;
};

class bhkWorld {
public:
    char data[0x60];
    hknpWorld* pWorld;
};

class bhkCharacterController {
public:
    virtual ~bhkCharacterController();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bhkWorld* GetbhkWorld() const;
    virtual hknpBodyId GetBodyId() const;
    hknpBodyId BodyId() const { return GetBodyId(); }
    virtual hknpBody* GetBody() const;

    char controllerData[0x88 - 8];
    BSTEventSource<bhkNonSupportContactEvent> NonSupportContactEventSource;
    char controllerTail[0x450 - 0xd8];
};

class hknpCharacterRigidBodyListener {
public:
    virtual ~hknpCharacterRigidBodyListener();
    char listenerData[8];
};

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener {
public:
    void OnContactImpulseEvent(const hknpEventHandlerInput& arInput, const hknpEvent& arEvent);
private:
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>& arSink, bool abReceiveEvent);
};

// src: PC_PDB_2019 0x141dcbe20
void bhkCharRigidBodyController::SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>& arSink, bool abReceiveEvent)
{
    hknpBody* pBody = GetBody();
    bhkWorld* pWorld = GetbhkWorld();
    if (pBody && pWorld) {
        if (abReceiveEvent) {
            NonSupportContactEventSource.RegisterSink(&arSink);
            if ((~(pBody->m_flags >> 7)) & 1) {
                hknpWorld* pHavokWorld = pWorld->pWorld;
                pHavokWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, BodyId()).subscribe(this, &bhkCharRigidBodyController::OnContactImpulseEvent, "NonSupportContact");
                pHavokWorld->enableBodyFlags(BodyId(), 0x80, hknpWorld::REBUILD_COLLISION_CACHES);
            }
        } else {
            NonSupportContactEventSource.UnregisterSink(&arSink);
            if (NonSupportContactEventSource.Sinks.size == 0 && (pBody->m_flags & 0x80)) {
                hknpWorld* pHavokWorld = pWorld->pWorld;
                pHavokWorld->getEventSignal(hknpEventType::CONTACT_IMPULSE, BodyId()).unsubscribe(this, &bhkCharRigidBodyController::OnContactImpulseEvent);
                pHavokWorld->disableBodyFlags(BodyId(), 0x80, hknpWorld::REBUILD_COLLISION_CACHES);
            }
        }
    }
}
}   // namespace f4m_141dcbe20

// @f4 0x141dcbfe0
namespace f4m_141dcbfe0 {
class bhkCharRigidBodyController;

// src: RTTI (slot 54 of bhkCharRigidBodyController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141dcbfe0(bhkCharRigidBodyController* object)
{
}
}   // namespace f4m_141dcbfe0

// @f4 0x141dcbff0
namespace f4m_141dcbff0 {
class bhkCharRigidBodyController;

// src: RTTI (slot 70 of bhkCharRigidBodyController's vtable); the function's name is not known. Returns the flag byte at
// +0xA8 of the controller's rigid body (+0x470), or 0 without one.
uint8_t FUN_141dcbff0(bhkCharRigidBodyController* object)
{
    const char* body = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(object) + 0x470);
    if (body) {
        return body[0xA8];
    }
    return 0;
}
}   // namespace f4m_141dcbff0
