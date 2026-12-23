// src/f4staging/f4blk_1414b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414bfd30
namespace f4m_1414bfd30 {
class hknpWorld;
class hknpSpaceSplitter;
class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpMotionCinfo {
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
};
class hknpMotion {
    hkUint8 m_motionData[128];
};
class hknpMotionManager {
public:
    class hknpBodyManager *m_bodyManager;
    hkArray<hknpMotion> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    int deleteMarkedMotions();
    hknpMotionId allocateMotion();
    void initializeMotion(hknpMotion *__restrict motion, const hknpMotionCinfo &info, const hknpSpaceSplitter &splitter) const;
};
struct hknpDeactivationState {
    unsigned m_referencePosition, m_referenceOrientation;
    short m_accumVelocityDiff;
    unsigned char m_frameCounter, m_numDeactivationChecks, m_velocityScaleSquared[2];
    void initDeactivationState(int random, bool enableDeactivation);
};
class hknpDeactivationManager {
public:
    hknpWorld *m_world;
    hkArray<hknpDeactivationState> m_deactivationStates;
};
struct hknpWorldSignals {
    char bodySignals[64];
    void *m_motionBufferFull, *m_motionBufferChanged, *m_motionCreated;
};
extern void FUN_1414d3890(void *, hknpWorld *, hknpMotionManager *);
extern void FUN_1414d3bf0(void *, hknpWorld *, const hknpMotionCinfo *, hknpMotionId);
class hknpWorld : public hkReferencedObject {
public:
    char m_bodyManager[200];
    hknpMotionManager m_motionManager;
    char managerState[368-216-sizeof(hknpMotionManager)];
    hknpSpaceSplitter *m_spaceSplitter;
    char solverState[1184-376];
    hknpDeactivationManager *m_deactivationManager;
    char deactivationOptions[8];
    hknpWorldSignals m_signals;
    char worldState[1680-1200-sizeof(hknpWorldSignals)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    hknpMotion &accessMotion(hknpMotionId id) {
        m_threadSafetyCheck.acquireWriteAccess();
        hknpMotion &motion = m_motionManager.m_motions[id.m_value];
        m_threadSafetyCheck.releaseWriteAccess();
        return motion;
    }
    hknpMotionId createMotion(const hknpMotionCinfo &motionCinfo);
};

struct WorldReadAccess {
    hknpThreadSafetyCheck &check;
    explicit WorldReadAccess(hknpThreadSafetyCheck &owner) : check(owner) { check.acquireReadAccess(); }
    ~WorldReadAccess() { check.releaseReadAccess(); }
};

// src: PC_PDB_2019 0x1414bfd30
hknpMotionId hknpWorld::createMotion(const hknpMotionCinfo &motionCinfo) {
    m_threadSafetyCheck.acquireWriteAccess();
    { WorldReadAccess read(m_threadSafetyCheck); }
    if (m_motionManager.m_firstFreeMotionId.m_value == hknpMotionId::InvalidValue &&
        !m_motionManager.deleteMarkedMotions()) {
        FUN_1414d3890(&m_signals.m_motionBufferFull, this, &m_motionManager);
        m_motionManager.deleteMarkedMotions();
    }

    hknpMotionId id = m_motionManager.allocateMotion();
    hknpMotion *motion = &accessMotion(id);
    m_motionManager.initializeMotion(motion, motionCinfo, *m_spaceSplitter);

    int count = id.m_value + 1;
    hkArray<hknpDeactivationState> &states = m_deactivationManager->m_deactivationStates;
    if (count > states.getSize())
        states.setSize(count);
    m_deactivationManager->m_deactivationStates[id.m_value].initDeactivationState(id.m_value, motionCinfo.m_enableDeactivation);
    FUN_1414d3bf0(&m_signals.m_motionCreated, this, &motionCinfo, id);
    m_threadSafetyCheck.releaseWriteAccess();
    return id;
}
}   // namespace f4m_1414bfd30
