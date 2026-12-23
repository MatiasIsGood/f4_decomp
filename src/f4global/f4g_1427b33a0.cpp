#include "f4_common.h"

class MemoryManager;
namespace Umbra {
class GateStateVector;
class Tome;
}
namespace BSPrecomputedVisibility { namespace DoorStateData { bool IsDoorIDOpen(unsigned int); }}
namespace BSPrecomputedVisibility { namespace DoorStateData { void ClearData(); }}
void FUN_1427b33a0(uint8_t *a1);
namespace Umbra {
class GateStateVector {
public:
    void setState(int, bool);
};
class Tome {
public:
    int getGateCount() const;
};
}
class MemoryManager {
    friend void ::FUN_1427b33a0(uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_14671ec32;
extern uint32_t DAT_14671ec38;
extern uint8_t * DAT_14671ec40;

uint64_t FUN_1428a40f0(uint8_t *);
uint32_t FUN_1428a4130(uint8_t *, uint32_t);
uint64_t FUN_1428a7790(uint8_t *, uint8_t *, uint64_t, uint64_t);

void FUN_1427b33a0(uint8_t *a1)
{
    bool v1;
    uint32_t v2;
    uint32_t v3;
    uint64_t _Var4;
    uint8_t *v5;
    uint8_t *v6;
    char v7;

    v7 = DAT_14671ec32;
    v2 = ((::Umbra::Tome *)(a1))->getGateCount();
    if (v2 != DAT_14671ec38) {
        ::BSPrecomputedVisibility::DoorStateData::ClearData();
        DAT_14671ec38 = v2;
        v7 = '\x01';
    }
    if (DAT_14671ec38 != 0) {
        v2 = 0;
        if (DAT_14671ec40 == (uint8_t *)0x0) {
            _Var4 = FUN_1428a40f0(a1);
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v5 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(_Var4, 0x20, true)));
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            v6 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(8, 0, false)));
            if (v6 != (uint8_t *)0x0) {
                DAT_14671ec40 = (uint8_t *)FUN_1428a7790(v6,v5,_Var4,0);
            }
            else {
                DAT_14671ec40 = (uint8_t *)0x0;
            }
        }
        if (v7 != '\0') {
            if (DAT_14671ec38 != 0) {
                do {
                    v3 = FUN_1428a4130(a1,v2);
                    v1 = ::BSPrecomputedVisibility::DoorStateData::IsDoorIDOpen(v3);
                    ((::Umbra::GateStateVector *)(DAT_14671ec40))->setState(v2, v1);
                    v2 = v2 + 1;
                } while (v2 < DAT_14671ec38);
            }
            DAT_14671ec32 = '\0';
        }
    }
    return;
}
