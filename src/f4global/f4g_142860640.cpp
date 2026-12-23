#include "f4_common.h"

class MemoryManager;
namespace BSMTAManager { void InitSDM(); }
class MemoryManager {
    friend void ::BSMTAManager::InitSDM();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142c4a948;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint64_t DAT_146723a48;
extern uint8_t DAT_146723a58;
extern uint8_t DAT_146723a68;
extern uint32_t DAT_146723a70;
extern uint8_t DAT_146723a78;
extern uint8_t DAT_146723a80;
extern uint32_t DAT_146723a88;
extern uint8_t DAT_146723a90;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

bool FUN_141b10f40(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);
uint64_t FUN_141b50290(uint8_t *, uint8_t *, uint8_t, uint32_t, uint32_t, uint32_t, bool, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x142860640
void BSMTAManager::InitSDM()
{
    uint8_t *self;
    bool v3;
    struct { uint8_t **f0; uint64_t *f1; } m_s18;

    v3 = DAT_1438cce00 != 2;
    MemoryContextScope ctx0(0x1e);
    if (v3) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
    if (self != (uint8_t *)0x0) {
        DAT_146723a48 = FUN_141b50290(self,(uint8_t *)&DAT_146723a58,'\x01',3,3,1,false,(uint8_t *)0x0,false);
    }
    else {
        DAT_146723a48 = 0;
    }
    m_s18.f0 = (uint8_t **)(&DAT_142c4a948);
    m_s18.f1 = (uint64_t *)(&DAT_146723a68);
    FUN_141b10f40((uint8_t *)&DAT_146723a78,(uint8_t *)&m_s18.f0,DAT_146723a70,0x1000, 0x38);
    m_s18.f1 = (uint64_t *)(&DAT_146723a80);
    m_s18.f0 = (uint8_t **)(&DAT_142c4a948);
    FUN_141b10f40((uint8_t *)&DAT_146723a90,(uint8_t *)&m_s18.f0,DAT_146723a88,0x200,8);
    return;
}
