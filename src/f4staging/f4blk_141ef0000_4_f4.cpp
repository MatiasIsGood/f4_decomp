// src/f4staging/f4blk_141ef0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ef4040
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ef4040 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define g_vectorfConstants DAT_143828450

class hkbCharacter;
class hkLocalFrameGroup;
class hkLocalFrame;

class hkLocalFrameCollector : public hkReferencedObject {
public:
};

class hkLocalFrame : public hkReferencedObject {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  __forceinline void getNearby(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const throw() {
    getNearbyFrames(target, maxDistance, collector);
  }
};

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline void setRigidBody(hkReferencedObject *rb) throw() {
    if (rb) rb->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = rb;
  }
  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *name) throw();
  virtual ~hkbClosestLocalFrameCollector() throw();
  void setMinimumDistance(float minDistance) throw();
  void setRigidBody(hkReferencedObject *rigidBody) throw();

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkbRagdollInterface;

class hkbCharacter : public hkReferencedObject {
public:
  virtual void getNearbyRigidBodies(const hkVector4f &position, float maxDistance, class hkbPhysicsInterface *physicsInterface, hkArray<hkReferencedObject *> &bodies, unsigned int collisionFilterInfo, bool a, bool b);
  __forceinline void getNearbyBodies(const hkVector4f &position, float maxDistance, class hkbPhysicsInterface *physicsInterface, hkArray<hkReferencedObject *> &bodies, unsigned int collisionFilterInfo, bool a, bool b) throw() {
    getNearbyRigidBodies(position, maxDistance, physicsInterface, bodies, collisionFilterInfo, a, b);
  }
  char m_pad[0x48 - 0x10];
  hkbRagdollInterface *m_ragdollInterface;
};

class hkbPhysicsLock {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void lock();
  virtual void unlock();
  __forceinline void lockSafe() throw() { lock(); }
  __forceinline void unlockSafe() throw() { unlock(); }
};

class hkbPhysicsInterface : public hkReferencedObject {
public:
  hkbPhysicsLock m_lock;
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
  virtual void getRigidBodyTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const;
  virtual void v15();
  virtual const hkLocalFrame *getRigidBodyLocalFrame(hkReferencedObject *rigidBody) const;
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void getCharacterOfRigidBody(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute);
  __forceinline void getTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const throw() { getRigidBodyTransform(rigidBody, transformOut); }
  __forceinline const hkLocalFrame *getFrame(hkReferencedObject *rigidBody) const throw() { return getRigidBodyLocalFrame(rigidBody); }
  __forceinline void getCharacter(hkbCharacter *&out, hkReferencedObject *rigidBody, int attribute) throw() {
    getCharacterOfRigidBody(out, rigidBody, attribute);
  }
};

class hkbContext {
public:
  hkbCharacter *m_character;
  hkbPhysicsInterface *getPhysicsInterface() const throw();
};

class hkbRagdollUtils {
public:
  static void getRigidBodiesInRagdoll(hkbPhysicsInterface *physicsInterface, const hkbRagdollInterface *ragdollInterface, unsigned int collisionFilterInfo, hkArray<hkReferencedObject *> &rigidBodies, bool onlyIncludeBodiesInWorld) throw();
};

extern int FUN_1416549e0(const char *src) throw();

class hkbSenseHandleModifier {
public:
  char m_pad0[0x58];
  hkbHandle m_handle;
  char m_pad1[48];
  hkbHandle *m_handleIn;
  size_t m_localFrameName;
  char m_pad2[16];
  float m_distanceOut;
  unsigned int m_collisionFilterInfo;
  char m_pad3[4];
  signed char m_sensingMode;

  const char *name() const { return reinterpret_cast<const char *>(m_localFrameName & ~size_t(1)); }

private:
  void senseInRigidBodies(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context);
};

// src: PC_PDB_2019 0x141ef4040
void hkbSenseHandleModifier::senseInRigidBodies(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context) {
  hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
  if (physicsInterface) {
    hkArray<hkReferencedObject *> rigidBodies;
    switch (m_sensingMode) {
    case 3:
      if (context.m_character) {
        const hkbRagdollInterface *ragdoll = context.m_character->m_ragdollInterface;
        if (ragdoll)
          hkbRagdollUtils::getRigidBodiesInRagdoll(physicsInterface, ragdoll, m_collisionFilterInfo, rigidBodies, true);
      }
      break;
    case 4:
      if (m_handleIn && m_handleIn->m_character) {
        const hkbRagdollInterface *ragdoll = m_handleIn->m_character->m_ragdollInterface;
        if (ragdoll)
          hkbRagdollUtils::getRigidBodiesInRagdoll(physicsInterface, ragdoll, m_collisionFilterInfo, rigidBodies, true);
      }
      break;
    case 5:
      if (m_handleIn) {
        hkReferencedObject *rb = m_handleIn->m_rigidBody;
        if (rb)
          rigidBodies.pushBack(rb);
      }
      break;
    default:
      context.m_character->getNearbyBodies(sensorPosWS, maxDistance, physicsInterface, rigidBodies, m_collisionFilterInfo, m_sensingMode == 1, m_sensingMode == 2);
      break;
    }
    if (name() && FUN_1416549e0(name()) > 0) {
      hkbClosestLocalFrameCollector collector(name());
      collector.setMinimumDistance(minDistance);
      for (int i = 0; i < rigidBodies.getSize(); i++) {
        hkReferencedObject *rb = rigidBodies[i];
        if (rb) {
          hkQsTransformf transform;
          physicsInterface->getTransform(rb, transform);
          const hkLocalFrame *localFrame = physicsInterface->getFrame(rb);
          hkVector4f localPos;
          localPos.setTransformedInversePos(transform, sensorPosWS);
          if (localFrame) {
            collector.setRigidBody(rb);
            localFrame->getNearby(localPos, maxDistance, collector);
          }
        }
      }
      if (collector.m_handle.m_frame) {
        m_handle = collector.m_handle;
        m_distanceOut = collector.m_closestDist;
      }
    } else {
      float best = 3.40282e38f;
      hkReferencedObject *nearest = 0;
      for (int i = 0; i < rigidBodies.getSize(); i++) {
        hkReferencedObject *rb = rigidBodies[i];
        if (rb) {
          hkQsTransformf transform;
          physicsInterface->getTransform(rb, transform);
          float distance = sensorPosWS.distanceTo(transform.m_translation).getReal();
          if (distance >= maxDistance || distance >= best)
            continue;
          best = distance;
          nearest = rb;
        }
      }
      if (nearest) {
        m_handle.setRigidBody(nearest);
        m_distanceOut = best;
      }
    }
    if (m_handle.m_rigidBody) {
      physicsInterface->m_lock.lockSafe();
      hkbCharacter *character;
      physicsInterface->getCharacter(character, m_handle.m_rigidBody, 0x1400);
      physicsInterface->m_lock.unlockSafe();
      m_handle.m_character = character;
    }
  }
}
}   // namespace f4m_141ef4040
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ef4500
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ef4500 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0

struct CharacterTracks {
  char header[20];
  short worldFromModelOffset;
  const hkVector4f &position() const {
    return *reinterpret_cast<const hkVector4f *>(
        reinterpret_cast<const char *>(this) + worldFromModelOffset);
  }
};
struct hkbGeneratorOutput {
  CharacterTracks *tracks;
};
class hkbCharacter : public hkReferencedObject {
public:
  virtual void characterOperation();
  virtual void getNearbyCharacters(float range, hkArray<hkbCharacter *> &out);
  char characterState[32];
  hkbGeneratorOutput *output;
};
struct hkbContext {
  hkbCharacter *m_character;
};
class hkbHandle : public hkReferencedObject {
public:
  void *m_frame;
  hkRefPtr<hkReferencedObject> m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;
  void set(const hkbHandle &other) {
    m_frame = other.m_frame;
    m_rigidBody = other.m_rigidBody;
    m_character = other.m_character;
    m_animationBoneIndex = other.m_animationBoneIndex;
  }
};
class hkbClosestLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *);
  virtual ~hkbClosestLocalFrameCollector();
  char collectorState[8];
  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  void *m_group;
  void setMinimumDistance(float);
};
class hkbSenseHandleModifier {
public:
  char modifierState[88];
  hkbHandle m_handle;
  char ranges[48];
  hkbHandle *m_handleIn;
  size_t m_localFrameName;
  char configuration[16];
  float m_distanceOut;
  char boneIndices[8];
  signed char m_sensingMode;
  const char *name() const {
    return reinterpret_cast<const char *>(m_localFrameName & ~size_t(1));
  }

private:
  friend void FUN_141ef4500(hkbSenseHandleModifier *, const hkVector4f &, float,
                            float, const hkbContext &);
  void senseInSkeleton(const hkVector4f &, float, hkbCharacter &,
                       hkbClosestLocalFrameCollector &);
};
extern int FUN_1416549e0(const char *);

void FUN_141ef4500(hkbSenseHandleModifier *modifier, const hkVector4f &sensor,
                   float minDistance, float maxDistance,
                   const hkbContext &ctx) {
  hkArray<hkbCharacter *> characters;
  switch (modifier->m_sensingMode) {
  case 6:
    ctx.m_character->getNearbyCharacters(maxDistance, characters);
    break;
  case 7: {
    hkbCharacter *character = ctx.m_character;
    characters.pushBack(character);
    break;
  }
  case 8:
    if (modifier->m_handleIn && modifier->m_handleIn->m_character)
      characters.pushBack(modifier->m_handleIn->m_character);
    break;
  }
  if (modifier->name() && FUN_1416549e0(modifier->name()) > 0) {
    hkbClosestLocalFrameCollector collector(modifier->name());
    collector.setMinimumDistance(minDistance);
    for (int i = 0; i < characters.getSize(); ++i)
      modifier->senseInSkeleton(sensor, maxDistance, *characters[i], collector);
    if (collector.m_handle.m_frame) {
      hkbHandle &out = modifier->m_handle;
      const hkbHandle &src = collector.m_handle;
      out.m_frame = src.m_frame;
      out.m_rigidBody = src.m_rigidBody;
      out.m_character = src.m_character;
      out.m_animationBoneIndex = src.m_animationBoneIndex;
      modifier->m_distanceOut = collector.m_closestDist;
    }
  } else {
    float best = 3.40282e38f;
    hkbCharacter *nearest = 0;
    for (int i = 0; i < characters.getSize(); ++i) {
      hkbCharacter *c = characters[i];
      float distance =
          sensor.distanceTo(c->output->tracks->position()).getReal();
      if (distance >= best)
        continue;
      best = distance;
      nearest = c;
    }
    modifier->m_distanceOut = best;
    modifier->m_handle.m_character = nearest;
  }
}
}   // namespace f4m_141ef4500
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ef48a0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141ef48a0 {
#define g_vectorfConstants DAT_143828450

class hkbCharacter;
class hkLocalFrameGroup;
class hkLocalFrame;

class hkLocalFrameCollector : public hkReferencedObject {
public:
};

class hkLocalFrame : public hkReferencedObject {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void getNearbyFrames(const hkVector4f &target, float maxDistance, hkLocalFrameCollector &collector) const;
  virtual const char *getName() const;
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual const hkLocalFrameGroup *getGroup() const;
};

class hkbHandle : public hkReferencedObject {
public:
  const hkLocalFrame *m_frame;
  hkReferencedObject *m_rigidBody;
  hkbCharacter *m_character;
  short m_animationBoneIndex;

  __forceinline void operator=(const hkbHandle &handle) throw() {
    m_frame = handle.m_frame;
    if (handle.m_rigidBody) handle.m_rigidBody->addReference();
    if (m_rigidBody) m_rigidBody->removeReference();
    (&m_rigidBody)[0] = handle.m_rigidBody;
    m_character = handle.m_character;
    m_animationBoneIndex = handle.m_animationBoneIndex;
  }
};

class hkbClosestLocalFrameCollector : public hkLocalFrameCollector {
public:
  hkbClosestLocalFrameCollector(const char *name);
  virtual ~hkbClosestLocalFrameCollector();
  void setMinimumDistance(float minDistance);
  void setGroup(const hkLocalFrameGroup *group);
  void setRigidBody(hkReferencedObject *rigidBody);

  hkbHandle m_handle;
  float m_closestDist;
  hkbHandle m_defaultHandle;
  float m_minDistance;
  const char *m_localFrameName;
  const hkLocalFrameGroup *m_group;
};

class hkaSkeleton : public hkReferencedObject {
public:
  char m_pad[0x28 - 0x10];
  hkArray<char> m_bones;
};

class hkbRagdollInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual hkReferencedObject *getRigidBodyOfBone(int index) const;
  virtual void v8();
  virtual void v9();
  virtual const hkaSkeleton *getSkeleton() const;
};

class hkbCharacter {
public:
  char m_pad[0x48];
  hkbRagdollInterface *m_ragdollInterface;
};

class hkbPhysicsInterface {
public:
  virtual void v0();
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
  virtual void getRigidBodyTransform(hkReferencedObject *rigidBody, hkQsTransformf &transformOut) const;
  virtual void v15();
  virtual const hkLocalFrame *getRigidBodyLocalFrame(hkReferencedObject *rigidBody) const;
};

class hkbContext {
public:
  hkbPhysicsInterface *getPhysicsInterface() const;
};

class hkbSenseHandleModifier {
public:
  char m_pad0[88];
  hkbHandle m_handle;
  char m_pad1[48];
  hkbHandle *m_handleIn;
  size_t m_localFrameName;
  char m_pad2[16];
  float m_distanceOut;

private:
  void senseInGroup(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context);
  void senseInSkeleton(const hkVector4f &sensorPosWS, float maxDistance, hkbCharacter &c, hkbClosestLocalFrameCollector &collector);
  static __forceinline void senseInRigidBody(hkbPhysicsInterface *physicsInterface, const hkVector4f &sensorPosWS, float maxDistance, hkReferencedObject *rb, hkbClosestLocalFrameCollector &collector) {
    hkQsTransformf transform;
    physicsInterface->getRigidBodyTransform(rb, transform);
    const hkLocalFrame *localFrame = physicsInterface->getRigidBodyLocalFrame(rb);
    hkVector4f localPos;
    localPos.setTransformedInversePos(transform, sensorPosWS);
    if (localFrame) {
      collector.setRigidBody(rb);
      localFrame->getNearbyFrames(localPos, maxDistance, collector);
    }
  }
};

// src: PC_PDB_2019 0x141ef48a0
void hkbSenseHandleModifier::senseInGroup(const hkVector4f &sensorPosWS, float minDistance, float maxDistance, const hkbContext &context) {
  if (m_handleIn && m_handleIn->m_frame && m_handleIn->m_frame->getGroup()) {
    hkbClosestLocalFrameCollector collector(reinterpret_cast<const char *>(m_localFrameName & ~size_t(1)));
    collector.setMinimumDistance(minDistance);
    collector.setGroup(m_handleIn->m_frame->getGroup());
    hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
    if (physicsInterface && m_handleIn->m_rigidBody) {
      if (m_handleIn->m_character == 0) {
        senseInRigidBody(physicsInterface, sensorPosWS, maxDistance, m_handleIn->m_rigidBody, collector);
      } else {
        hkbRagdollInterface *ragdoll = m_handleIn->m_character->m_ragdollInterface;
        for (int i = 0; i < (hkInt16)ragdoll->getSkeleton()->m_bones.getSize(); i++) {
          hkReferencedObject *rb = ragdoll->getRigidBodyOfBone(i);
          if (rb) {
            senseInRigidBody(physicsInterface, sensorPosWS, maxDistance, rb, collector);
          }
        }
      }
    } else {
      senseInSkeleton(sensorPosWS, maxDistance, *m_handleIn->m_character, collector);
    }
    if (collector.m_handle.m_frame) {
      m_handle = collector.m_handle;
      m_distanceOut = collector.m_closestDist;
    }
  }
}
}   // namespace f4m_141ef48a0
#pragma pop_macro("g_vectorfConstants")
