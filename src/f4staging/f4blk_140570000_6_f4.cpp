// src/f4staging/f4blk_140570000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140576330
namespace f4m_140576330 {
class BGSBaseAlias;
class BGSQuestInstanceText;
class MemoryManager;
class TESQuest;
uint32_t FUN_140576330(uint8_t *self,uint8_t *a1);
class BGSQuestInstanceText {
public:
    void AddAlias(BGSBaseAlias const *, TESQuest const *);
};
class MemoryManager {
    friend uint32_t FUN_140576330(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint64_t FUN_1405747c0(uint8_t *, uint32_t);

inline bool bit_8(uint32_t f) { return (f >> 8) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t FUN_140576330(uint8_t *self,uint8_t *a1)
{
    uint8_t *this_00;
    uint64_t v2;

    if ((a1 != (uint8_t *)0x0) && (bit_8(*(uint32_t *)(a1 + 0x1c)))) {
        MemoryContextScope ctx0(0x6c);
        if (*(int64_t *)(self + 0x10) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x40, 0, false)));
            v2 = 0;
            *(uint64_t *)(self + 0x10) = (this_00 != (uint8_t *)0x0 ? FUN_1405747c0(this_00,*(uint32_t *)(self + 8)) : v2);
        }
        ((BGSQuestInstanceText *)(*(uint8_t **)(self + 0x10)))->AddAlias((BGSBaseAlias const *)(a1), (TESQuest const *)(*(uint8_t **)self));
    }
    return 1;
}
}   // namespace f4m_140576330

// @f4 0x140576400
namespace f4m_140576400 {
class BGSQuestInstanceText;
class MemoryManager;
class TESGlobal;
uint32_t FUN_140576400(uint8_t *self,uint8_t *a1);
class BGSQuestInstanceText {
public:
    void AddGlobal(TESGlobal const *);
};
class MemoryManager {
    friend uint32_t FUN_140576400(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint64_t FUN_1405747c0(uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t FUN_140576400(uint8_t *self,uint8_t *a1)
{
    uint8_t *this_00;
    uint64_t v2;

    if (a1 != (uint8_t *)0x0) {
        MemoryContextScope ctx0(0x6c);
        if (*(int64_t *)(self + 0x10) == 0) {
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x40, 0, false)));
            v2 = 0;
            *(uint64_t *)(self + 0x10) = (this_00 != (uint8_t *)0x0 ? FUN_1405747c0(this_00,*(uint32_t *)(self + 8)) : v2);
        }
        ((BGSQuestInstanceText *)(*(uint8_t **)(self + 0x10)))->AddGlobal((TESGlobal const *)(a1));
    }
    return 1;
}
}   // namespace f4m_140576400
