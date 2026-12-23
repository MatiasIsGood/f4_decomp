// src/f4staging/f4blk_141750000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14175f1b0
#pragma push_macro("g_vectorfConstants")
namespace f4m_14175f1b0 {
#define g_vectorfConstants DAT_143828450
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId:hkHandle<unsigned,0x7fffffff,hknpMotionIdBaseDiscriminant>{};
struct hknpSolverIdDiscriminant;
struct MotionPropertiesIdTag; struct hknpMotionPropertiesId:hkHandle<unsigned short,0xffff,MotionPropertiesIdTag>{hknpMotionPropertiesId(){} explicit hknpMotionPropertiesId(unsigned short v):hkHandle(v){}};
struct hknpMotion {
 hknpMotionId m_nextFreeId;unsigned field04;unsigned __int64 field08;
 hkQuaternionf m_orientation;unsigned __int64 field20;unsigned field28;
 hkHandle<unsigned,0x7fffffff,hknpSolverIdDiscriminant> m_solverId;
 unsigned __int64 field30;hknpMotionPropertiesId m_motionPropertiesId;unsigned short field3a,field3c;
 unsigned char m_cellIndex,m_spaceSplitterWeight;
 hkVector4f m_linearVelocity,m_angularVelocity,m_previousStepLinearVelocity,m_previousStepAngularVelocity;
};
class hknpBodyManager;
class hknpMotionManager {public:
 hknpBodyManager* m_bodyManager;hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
 hkBool m_motionBufferIsUserOwned;hknpMotionId m_firstFreeMotionId,m_firstMarkedMotionId;
 unsigned m_numAllocatedMotions,m_numMarkedMotions,m_peakMotionIndex;
 hknpMotionId allocateMotion();
};
extern const char DAT_142dc4328[];
extern const char DAT_142dc4340[];
// src: PC_PDB_2019 0x14175f1b0
hknpMotionId hknpMotionManager::allocateMotion(){
 if(m_firstFreeMotionId.isValid()) {
  hknpMotionId id=m_firstFreeMotionId;
  m_motions[int(id.value())].m_spaceSplitterWeight=1;
  m_firstFreeMotionId=m_motions[int(id.value())].m_nextFreeId;
  m_peakMotionIndex=hkMath::max2(m_peakMotionIndex,id.value());
  ++m_numAllocatedMotions;
  return id;
 }
 char buffer[512];
 { hkErrStream stream(buffer,sizeof(buffer));
 stream<<DAT_142dc4328;
 if(hkError::messageError(0x606609a5,buffer,DAT_142dc4340,0x11b)) __debugbreak();
 }
 hknpMotionId invalid; invalid.m_value=0x7fffffff; return invalid;
}
}   // namespace f4m_14175f1b0
#pragma pop_macro("g_vectorfConstants")
