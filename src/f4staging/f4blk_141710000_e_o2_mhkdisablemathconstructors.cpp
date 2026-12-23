// src/f4staging/f4blk_141710000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14171ec60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14171ec60 {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaSkeleton;
class hkaFootPlacementIkSolver : public hkReferencedObject {
public:
    struct Setup {
        const hkaSkeleton* m_skeleton;
        short m_hipIndex, m_kneeIndex, m_ankleIndex;
        hkVector4f m_kneeAxisLS, m_footEndLS, m_worldUpDirectionWS, m_modelUpDirectionMS;
        float m_originalGroundHeightMS, m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS, m_minAnkleHeightMS, m_cosineMaxKneeAngle, m_cosineMinKneeAngle;
        float m_raycastDistanceUp, m_raycastDistanceDown;
        bool m_useFootLocking;
    };
    Setup m_setup;
    float m_currentWeight, m_previousGroundHeightWS;
    hkVector4f m_previousGroundNormalWS;
    float m_previousVerticalDisplacement;
    hkBool m_isFootLocked;
    hkVector4f m_lockedFootPositionInWS;
    float m_footLockUnlockFactor;
    hkBool m_firstTime;
    hkVector4f m_footUnlockingOffset;
    hkaFootPlacementIkSolver(const Setup& setup);
    virtual ~hkaFootPlacementIkSolver();
};
// src: PC_PDB_2019 0x14171ec60
hkaFootPlacementIkSolver::hkaFootPlacementIkSolver(const Setup& setup)
    : m_setup(setup), m_currentWeight(0), m_previousGroundHeightWS(0),
      m_previousGroundNormalWS(setup.m_worldUpDirectionWS), m_previousVerticalDisplacement(0), m_isFootLocked(false),
      m_lockedFootPositionInWS(hkVector4f::getZero()), m_footLockUnlockFactor(0), m_firstTime(true),
      m_footUnlockingOffset(hkVector4f::getZero())
{}
}   // namespace f4m_14171ec60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
