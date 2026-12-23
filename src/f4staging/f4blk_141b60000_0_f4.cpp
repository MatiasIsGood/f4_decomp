// src/f4staging/f4blk_141b60000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141b60c80
namespace f4m_141b60c80 {
class BSFixedString;
class BSTaskJobber;
class MemoryManager;
class BSTaskJobber {
public:
    bool Initialize(BSFixedString const & arName0, BSFixedString const & arName1, unsigned char aPrioritiy, unsigned int aNumThreads, bool abFavorSecondaryIfAvailable);
};
class MemoryManager {
    friend class BSTaskJobber;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_141b50290(uint8_t *, uint8_t *, uint8_t, uint32_t, uint32_t, uint32_t, bool, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x141b60c80
bool BSTaskJobber::Initialize(BSFixedString const & arName0, BSFixedString const & arName1, unsigned char aPrioritiy, unsigned int aNumThreads, bool abFavorSecondaryIfAvailable)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&arName0;
    uint8_t * a2 = (uint8_t *)&arName1;
    uint8_t *v2;
    uint64_t v3;
    uint64_t v4;
    bool v6;

    v6 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(4);
    if (v6) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
    v4 = 0;
    v3 = v4;
    *(uint64_t *)(self + 8) = (v2 != (uint8_t *)0x0 ? FUN_141b50290(v2,a1,aPrioritiy,aNumThreads,*(uint32_t *)(self + 0x38),0,false,(uint8_t *)0x0 ,abFavorSecondaryIfAvailable) : v3);
    if (DAT_1438cce00 != 2) {
        MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    v2 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
    *(uint64_t *)(self + 0x10) = (v2 != (uint8_t *)0x0 ? FUN_141b50290(v2,a2,aPrioritiy,aNumThreads,*(uint32_t *)(self + 0x38),0,false,(uint8_t *)0x0 ,abFavorSecondaryIfAvailable) : v4);
    return true;
}
}   // namespace f4m_141b60c80
