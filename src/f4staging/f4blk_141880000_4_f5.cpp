// src/f4staging/f4blk_141880000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141884780
namespace f4m_141884780 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  void *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};
class hknpWorld;
class hknpConstraintManager {
public:
  hknpWorld *m_world;
  hknpConstraint *m_constraintBuffer;
  const hknpConstraint &getConstraint(hknpConstraintId id) const { return m_constraintBuffer[id.value()]; }
};
class hknpBody {
public:
  char transform[64];
  unsigned m_flags;
  char motionAndShape[76];
};
class hknpBodyManager {
public:
  hknpWorld *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
};
class hknpWorld {
public:
  char referencedObject[16];
  hknpBodyManager m_bodyManager;
  char remainingBodyAndMotionState[0xf0];
  hkBool32 isBodyValid(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return id.value() != hknpBodyId::InvalidValue &&
           id.value() < static_cast<unsigned>(m_bodyManager.m_bodies.getCapacity()) &&
           (m_bodyManager.m_bodies[static_cast<int>(id.value())].m_flags & 3) != 0;
  }
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x130];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  const hknpConstraintManager &getConstraintManager() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_constraintManager;
  }
  const hknpConstraint &getConstraint(hknpConstraintId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return getConstraintManager().getConstraint(id);
  }
};
class hknpAction : public hkReferencedObject {
public:
  hkUlong m_userData;
  enum Result { RESULT_OK, RESULT_REMOVE };
};
class hknpArrayAction : public hknpAction {
public:
  hkArray<hknpBodyId> m_bodyIds;
};
class hknpEaseConstraintsAction : public hknpArrayAction {
public:
  float m_duration, m_timePassed;
  hkArray<hknpConstraintId> m_constraintIds;
  hkArray<float> m_originalLimits;
  virtual Result applyAction(hknpWorld *world, float deltaTime);
  void restoreConstraints(const hknpWorld &world, float duration);

protected:
  static int _partiallyRestoreConstraint(const hknpConstraint &constraint, float *originalLimitsPtr,
                                         float restorationWeight);
};

// src: PC_PDB_2019 0x141884780
hknpAction::Result hknpEaseConstraintsAction::applyAction(hknpWorld *world, float deltaTime) {
  int numBodies = m_bodyIds.getSize();
  for (int i = numBodies - 1; i >= 0; --i) {
    if (!world->isBodyValid(m_bodyIds[i])) {
      m_bodyIds.removeAt(i);
      --numBodies;
    }
  }
  if (numBodies < 2)
    return RESULT_REMOVE;
  if (m_duration <= 0.0f) {
    if (m_duration == 0.0f)
      return RESULT_REMOVE;
    return RESULT_OK;
  }
  const float restorationWeight = deltaTime / (m_duration - m_timePassed);
  m_timePassed += deltaTime;
  if (m_timePassed >= m_duration) {
    restoreConstraints(*world, 0.0f);
    return RESULT_REMOVE;
  }
  int limitIndex = 0;
  for (int i = 0; i < m_constraintIds.getSize(); ++i) {
    limitIndex += _partiallyRestoreConstraint(world->getConstraint(m_constraintIds[i]),
                                              &m_originalLimits[limitIndex], restorationWeight);
  }
  return RESULT_OK;
}
}   // namespace f4m_141884780
