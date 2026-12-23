// src/f4staging/f4blk_141ae0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141ae5ba0
namespace f4m_141ae5ba0 {
class MemoryManager {friend MemoryManager& GetMemoryManager();protected:static void UpdateInitState(char*,unsigned int*);public:void* Allocate(size_t,unsigned int,bool);};
extern char DAT_1438cc980[];extern unsigned int DAT_1438cce00;
inline MemoryManager& GetMemoryManager(){if(DAT_1438cce00!=2)MemoryManager::UpdateInitState(DAT_1438cc980,&DAT_1438cce00);return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);}
struct BSSoundInfo {
 BSSoundInfo* pNext;unsigned __int64 uiDuration;float fFrequency,fVolume;unsigned int iID,uiSoundType,uiPlaybackPositionMS;bool bIsPlaying,bIsPaused;
 BSSoundInfo():pNext(0),uiDuration(0),fFrequency(0),fVolume(0),iID(0),uiSoundType(0),uiPlaybackPositionMS(0),bIsPlaying(false),bIsPaused(false){}
 static void* operator new(size_t size){return GetMemoryManager().Allocate(size,0,false);}
};
namespace {
struct FreeSoundInfoStack {BSSoundInfo* pTop;BSSoundInfo* Pop();};
// src: PC_PDB_2019 0x141ae5ba0
BSSoundInfo* FreeSoundInfoStack::Pop(){
 BSSoundInfo* node=pTop;
 if(node){pTop=node->pNext;node->pNext=0;}else node=new BSSoundInfo;return node;
}
}

}   // namespace f4m_141ae5ba0
