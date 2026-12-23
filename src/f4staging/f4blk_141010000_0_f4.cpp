// src/f4staging/f4blk_141010000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <float.h>

// @f4 0x141010ce0
namespace f4m_141010ce0 {
class NiRefObject {public:virtual ~NiRefObject();virtual void DeleteThis();
 // src: PC_PDB_2019 NiRefObject::m_uiRefCount at8.
 long m_uiRefCount;
 void DecRefCount(){unsigned int newRefCount=_InterlockedDecrement(&m_uiRefCount);if(newRefCount==0)DeleteThis();}
};
class BSNavmeshObstacleData:public NiRefObject {public:unsigned __int64 LastUpdateTime()const{return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this)+272);}};
template<class T>class NiPointer {T*pObject;public:NiPointer():pObject(0){}~NiPointer(){if(pObject)pObject->DecRefCount();}T*operator->()const{return pObject;}};
class BSNavmesh {public:bool GetObstacleForTriangle(unsigned short,NiPointer<BSNavmeshObstacleData>&)const;};
class AITimeStamp {public:float fTimeStamp;AITimeStamp():fTimeStamp(-FLT_MAX){}};
extern unsigned __int64 DAT_145b5b6d8;
extern float DAT_145ac7a08;
extern const float DAT_142c4b194;
class CombatCoverUtilities {protected:static AITimeStamp GetDynamicCoverUpdateTimeStamp(const BSNavmesh*,unsigned short);};
// src: PC_PDB_2019 0x141010ce0
AITimeStamp CombatCoverUtilities::GetDynamicCoverUpdateTimeStamp(const BSNavmesh*apNavmesh,unsigned short ausTriangle){
 AITimeStamp timestamp;
 NiPointer<BSNavmeshObstacleData> spObstacle;
 if(apNavmesh->GetObstacleForTriangle(ausTriangle,spObstacle)&&spObstacle->LastUpdateTime()!=0){
  unsigned __int64 elapsed=DAT_145b5b6d8-spObstacle->LastUpdateTime();
  timestamp.fTimeStamp=DAT_145ac7a08-static_cast<float>(elapsed)*DAT_142c4b194;
 }
 return timestamp;
}

}   // namespace f4m_141010ce0
