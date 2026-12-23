// src/f4staging/f4blk_141760000_0_o2_mhkvolatile.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141760e00
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
namespace f4m_141760e00 {
#define HKVOLATILE_SPECIAL_MEMBERS

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
struct hknpImmediateConstraintIdDiscriminant;
class hkpConstraintAtom {
public:
  enum SolvingMethod { METHOD_STABILIZED, METHOD_OLD };
};
class hkpSolverResults;
class hkpConstraintRuntime;
class hkpConstraintData : public hkReferencedObject {
public:
  struct ConstraintInfo {
    int m_maxSizeOfSchema, m_sizeOfSchemas, m_numSolverResults,
        m_numSolverElemTemps;
    hkpConstraintAtom *m_atoms;
    unsigned m_sizeOfAllAtoms, m_extraSchemaSize;
    ConstraintInfo() : m_extraSchemaSize(0) {}
  };
  struct RuntimeInfo {
    int m_sizeOfExternalRuntime, m_numSolverResults;
  };
  enum { BREAKABLE = 12, MALLEABLE = 13 };
  virtual int getType() const;
  virtual void getConstraintInfo(ConstraintInfo &) const;
  virtual hkBool isValid() const;
  virtual void setMaximumLinearImpulse(float);
  virtual void setMaximumAngularImpulse(float);
  virtual void setBreachImpulse(float);
  virtual float getMaximumLinearImpulse() const;
  virtual float getMaximumAngularImpulse() const;
  virtual float getBreachImpulse() const;
  virtual void setBodyToNotify(int);
  virtual hkUint8 getNotifiedBodyIndex() const;
  virtual void setSolvingMethod(hkpConstraintAtom::SolvingMethod);
  virtual hkResult setInertiaStabilizationFactor(float);
  virtual hkResult getInertiaStabilizationFactor(float &) const;
  virtual void getRuntimeInfo(hkBool, RuntimeInfo &) const;
  virtual hkpSolverResults *getSolverResults(hkpConstraintRuntime *) const;
  virtual void addInstance(hkpConstraintRuntime *, int) const;
  virtual void buildJacobian(const class hkpConstraintQueryIn &,
                             class hkpConstraintQueryOut &);
  virtual hkBool isBuildJacobianCallbackRequired() const;
  virtual void buildJacobianCallback(const hkpConstraintQueryIn &,
                                     const hkpConstraintQueryOut &);
};
class hkpWrappedConstraintData : public hkpConstraintData {
public:
  virtual const hkpConstraintData *getWrappedConstraintData() const;
};
class hknpConstraintCinfo;
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkRefPtr<hkpConstraintData> m_data;
  hknpConstraintId m_id;
  typedef hkHandle<hkUint16, 0xffff, hknpImmediateConstraintIdDiscriminant>
      ImmediateId;
  ImmediateId m_immediateId;
  enum FlagsEnum { WANT_RUNTIME = 1, IS_IMMEDIATE = 2, IS_BREAKABLE = 0x80 };
  typedef hkFlags<FlagsEnum, hkUint8> Flags;
  Flags m_flags;
  hkUint8 m_type;
  hkpConstraintAtom *m_atoms;
  hkUint16 m_sizeOfAtoms, m_sizeOfSchemas;
  hkUint8 m_numSolverResults, m_numSolverElemTemps;
  hkUint16 m_runtimeSize;
  void *m_runtime;
  __forceinline void _initPermanent(hknpBodyId bodyA, hknpBodyId bodyB,
                                    hkpConstraintData *data,
                                    hknpConstraintId id, Flags flags) {
    m_data = data;
    m_bodyIdA = bodyA;
    m_bodyIdB = bodyB;
    hkpConstraintData::ConstraintInfo info;
    data->getConstraintInfo(info);
    m_atoms = info.m_atoms;
    if (data->getType() == hkpConstraintData::BREAKABLE ||
        data->getType() == hkpConstraintData::MALLEABLE)
      m_type =
          static_cast<hkUint8>(static_cast<hkpWrappedConstraintData *>(data)
                                   ->getWrappedConstraintData()
                                   ->getType());
    else
      m_type = static_cast<hkUint8>(data->getType());
    m_sizeOfAtoms = static_cast<hkUint16>(info.m_sizeOfAllAtoms);
    m_sizeOfSchemas =
        static_cast<hkUint16>(info.m_sizeOfSchemas + info.m_extraSchemaSize);
    m_numSolverElemTemps = static_cast<hkUint8>(info.m_numSolverElemTemps);
    m_id = id;
    m_immediateId = ImmediateId::invalid();
    m_flags = flags;
    m_flags.clear(IS_IMMEDIATE);
    if (data->getType() == hkpConstraintData::BREAKABLE)
      m_flags.orWith(IS_BREAKABLE | WANT_RUNTIME);
    hkpConstraintData::RuntimeInfo runtime;
    data->getRuntimeInfo(m_flags.get(WANT_RUNTIME), runtime);
    m_numSolverResults = static_cast<hkUint8>(runtime.m_numSolverResults);
    m_runtime = 0;
    unsigned runtimeSize = runtime.m_sizeOfExternalRuntime;
    if (runtimeSize) {
      m_runtime = hkMemoryRouter::getInstance().heap().blockAlloc(runtimeSize);
      hkString::memSet4(m_runtime, 0, runtimeSize / 4);
    }
    m_runtimeSize = static_cast<hkUint16>(runtimeSize);
  }
  void init(const hknpConstraintCinfo &, hknpConstraintId);
};
class hknpConstraintCinfo {
public:
  hkRefPtr<hkpConstraintData> m_constraintData;
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hknpConstraint::Flags m_flags;
};

// src: shared symbol map 0x141760e00
void hknpConstraint::init(const hknpConstraintCinfo &cinfo,
                          hknpConstraintId id) {
  _initPermanent(cinfo.m_bodyIdA, cinfo.m_bodyIdB, cinfo.m_constraintData, id,
                 cinfo.m_flags);
}
}   // namespace f4m_141760e00
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
