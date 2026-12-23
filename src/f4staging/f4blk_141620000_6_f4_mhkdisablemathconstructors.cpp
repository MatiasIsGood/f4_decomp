// src/f4staging/f4blk_141620000_6_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141626c80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141626c80 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId {
  int value;
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbCharacter;
class hkbContext {
public:
  hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *);
  ~hkbContext();
  hkbPhysicsInterface *getPhysicsInterface() const;
  void *contextData[12];
};
class hkaSkeleton;
class hkbRagdollInterface : public hkReferencedObject {
public:
  virtual bool isInWorld() const = 0;
  virtual hkbRagdollInterface *clone() const = 0;
  virtual void scaleBy(float) = 0;
  virtual hkReferencedObject *getRigidBodyOfBone(int) const = 0;
  virtual hkReferencedObject *getConstraintOfBone(int) const = 0;
  virtual void updateConstraints() = 0;
  virtual const hkaSkeleton *getSkeleton() const = 0;
  virtual void setSkeleton(hkaSkeleton *) = 0;
  virtual void getPoseWorldSpace(hkQsTransformf *) const = 0;
  virtual void setPoseWorldSpace(const hkQsTransformf *) = 0;
  virtual void addToWorld(hkbPhysicsInterface *) const = 0;
  virtual void removeFromWorld() const = 0;
  virtual bool isRigidBodyDisabled(hkReferencedObject *) const = 0;
  virtual void setRigidBodyDisabled(hkReferencedObject *, bool) = 0;
  virtual bool isAnyRigidBodyDisabled() const = 0;
  virtual bool isBoneDisabled(int) const = 0;
  virtual hkResult addRagdollToWorld(hkbPhysicsInterface *) = 0;
};
class hknpRagdoll {
public:
  char systemData[0x20];
  hkArray<hknpBodyId> m_bodyIds;
};
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
  char interfaceData[8];
  hknpRagdoll *m_ragdoll;

  void setAddedToWorld(bool);
};
class hkbCharacter {
public:
  char characterData[0x48];
  hkbRagdollInterface *m_ragdollInterface;
  char behaviorState[0x88];
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
  };
  struct Tracks {
    int masterHeader[4];
    TrackHeader headers[3];
  };
  Tracks *m_tracks;
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  hkTransformf m_transform;
  char bodyState[0x50];
};
class ScopedReadAccess {
  hknpThreadSafetyCheck *check;

public:
  ScopedReadAccess(hknpThreadSafetyCheck &checker) : check(&checker) {
    check->acquireReadAccess();
  }
  ~ScopedReadAccess() { check->releaseReadAccess(); }
};
class hknpWorld {
public:
  char worldHeader[0x20];
  hknpBody *m_bodies;
  char worldData[0x690 - 0x28];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  void getBodyVelocity(hknpBodyId, hkVector4f &, hkVector4f &) const;
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ScopedReadAccess reader(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[id.value];

    return body;
  }
  __forceinline const hkTransformf &getBodyTransform(hknpBodyId id) {
    ScopedReadAccess reader(m_threadSafetyCheck);
    const hkTransformf &transform = getBody(id).m_transform;

    return transform;
  }
};
namespace hknpActivationBehavior {
enum Enum { ACTIVATE = 1 };
}
class hknpBSWorld : public hknpWorld {
public:
  void setBodyTransform(hknpBodyId, const hkTransformf &,
                        hknpActivationBehavior::Enum);
  void setBodyVelocity(hknpBodyId, const hkVector4f &, const hkVector4f &);
};

class bhkWorld {
public:
  char headerData[0x30];
  hkbPhysicsInterface *spBehaviorInterface;
  char worldLockData[0x28];
  hknpBSWorld *spWorldNP;
  bool IsBodyAdded(hknpBodyId) const;
};
namespace BSRagdollUtils {
hkbnpRagdollInterface *GetNPRagdollInterface(hkbRagdollInterface *);
}
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d890(hknpBSWorld const *self);
extern void FUN_141d6d8f0(hknpBSWorld const *self);
extern void FUN_141d6d8b0(hknpBSWorld const *self);

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!DAT_146a8d539) {
      world = owner ? owner->spWorldNP : 0;
      if (world)
        FUN_141d6d890(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};

class BSIRagdollDriver {
public:
  virtual ~BSIRagdollDriver();
  virtual bool HasRagdollImpl() const = 0;
  virtual bool GetWroteTransformToCharacterImpl() const = 0;
  virtual bool AddRagdollToPhysicsWorldImpl() = 0;
  virtual bool RemoveRagdollFromPhysicsWorldImpl() = 0;
  virtual void SetPhysicsWorldImpl(bhkWorld *) = 0;
  virtual void ResetRagdollImpl() = 0;
  virtual void InitRagdollImpl() = 0;
};
class BShkbAnimationGraph : public BSIRagdollDriver {
  bool AddRagdollToPhysicsWorldImpl();
  void InitRagdollImpl();
  void ResetGeneratingInternals();
  char eventSources[0x1c0];
  hkbCharacter CharacterInstance;
  char animationData[0x390 - 0x2a0];
  hkbGeneratorOutput *pOutput;
  char generationState[0x20];
  bhkWorld *pPhysicsWorld;
};
struct BodyState {
  hkTransformf transform;
  hkVector4f linearVelocity, angularVelocity;
};

// src: PC_PDB_2019 0x141626c80
bool BShkbAnimationGraph::AddRagdollToPhysicsWorldImpl() {
  hkbnpRagdollInterface *ragdoll = BSRagdollUtils::GetNPRagdollInterface(
      CharacterInstance.m_ragdollInterface);
  if (pPhysicsWorld && ragdoll) {
    ResetGeneratingInternals();
    pOutput->m_tracks->headers[2].m_numData = 0;
    pOutput->m_tracks->headers[2].m_onFraction = 1.0f;
    hknpBSWorld *world = pPhysicsWorld->spWorldNP;
    WorldLock lock(pPhysicsWorld);
    if (!ragdoll->isInWorld()) {
      const hkArray<hknpBodyId> &bodies = ragdoll->m_ragdoll->m_bodyIds;
      int count = bodies.getSize();
      BodyState *saved = hkAllocateStack<BodyState>(count);
      bool added = false;
      int index = 0;
      BodyState *nextState = saved;
      for (const hknpBodyId *it = bodies.begin(), *end = bodies.end();
           it != end; ++it) {
        hknpBodyId id = *it;
        world->getBodyVelocity(id, saved[index].linearVelocity,
                               saved[index].angularVelocity);
        const hkTransformf &trans = world->getBodyTransform(id);
        nextState->transform.setRotation(trans.getRotation());
        nextState->transform.setTranslation(trans.getTranslation());
        ++nextState;
        ++index;
        added = added || pPhysicsWorld->IsBodyAdded(id);
      }
      InitRagdollImpl();
      index = 0;
      for (const hknpBodyId *it = bodies.begin(), *end = bodies.end();
           it != end; ++it) {
        hknpBodyId id = *it;
        const BodyState &state = saved[index];
        world->setBodyVelocity(id, state.linearVelocity, state.angularVelocity);
        world->setBodyTransform(id, state.transform,
                                hknpActivationBehavior::ACTIVATE);
        ++index;
      }
      if (!added) {
        hkbContext context(
            &CharacterInstance,
            pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0, 0);
        hkbRagdollInterface *iface = CharacterInstance.m_ragdollInterface;
        hkbPhysicsInterface *physics = context.getPhysicsInterface();
        iface->addRagdollToWorld(physics);
      } else
        ragdoll->setAddedToWorld(true);
      hkDeallocateStack(saved, count);
    }
  }
  return ragdoll && ragdoll->isInWorld();
}
}   // namespace f4m_141626c80
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
