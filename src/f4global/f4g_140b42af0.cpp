#include "f4_common.h"

class BGSChargenUtils;
class MemoryManager;
class TESObjectREFR;
namespace LooksMenuUtils { void PreCacheCharGenData(); }
class BGSChargenUtils {
public:
    enum EditMode {};
public:
    void Initialize(::TESObjectREFR *, ::BGSChargenUtils::EditMode);
    void PreLoadAllPresetTextures();
};
class MemoryManager {
    friend void ::LooksMenuUtils::PreCacheCharGenData();
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_145a67400;
extern uint8_t * DAT_145a67418;
extern uint8_t * DAT_145a67420;
extern uint32_t DAT_145a67430;
extern uint8_t * DAT_145aa4388;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint64_t FUN_140caaf70(uint8_t *, uint8_t *, bool);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140b42af0
void LooksMenuUtils::PreCacheCharGenData()
{
    uint8_t *v2;
    uint8_t *self;
    uint8_t *v3;
    uint8_t *v4;

    MemoryContextScope ctx0(0x42);
    v3 = DAT_145a67420;
    if (v3 != (uint8_t *)0x0) goto LAB_140b42bdd;
    v3 = (uint8_t *)0x0;
    if (DAT_145a67400 != (uint8_t *)0x0) {
        v2 = v3;
        if (DAT_145a67400[0x1a] == (uint8_t)0x41) {
            v2 = DAT_145a67400;
        }
        v4 = DAT_145a67400;
        if (v2 == (uint8_t *)0x0) goto LAB_140b42b57;
    }
    else {
LAB_140b42b57:
        v4 = DAT_145aa4388;
    }
    if (DAT_1438cce00 != 2) {
        ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
    }
    self = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x548, 0, false)));
    if (self != (uint8_t *)0x0) {
        if (v4[0x1a] == (uint8_t)0x41) {
            v3 = v4;
        }
        v3 = (uint8_t *)FUN_140caaf70(self,v3,true);
    }
    DAT_145a67420 = v3;
    ((::BGSChargenUtils *)(v3))->Initialize((::TESObjectREFR *)(DAT_145a67418), (::BGSChargenUtils::EditMode)(DAT_145a67430));
    v3 = DAT_145a67420;
LAB_140b42bdd:
    ((::BGSChargenUtils *)(v3))->PreLoadAllPresetTextures();
    return;
}
