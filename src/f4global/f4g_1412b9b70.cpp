#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BGSLocation;
class BSFixedString;
class MemoryManager;
enum UI_MESSAGE_TYPE {};
namespace InterfaceStrings { ::BSFixedString const & QLoadingMenu(); }
void SendLoadingMenuMessage(::UI_MESSAGE_TYPE aeType, ::BSFixedString const & arAction, ::BGSLocation * apLocation, bool abInterior);
class MemoryManager {
    friend void ::SendLoadingMenuMessage(::UI_MESSAGE_TYPE aeType, ::BSFixedString const & arAction, ::BGSLocation * apLocation, bool abInterior);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_142d8d4c8;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d0ac8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_1412babf0(uint8_t *, uint8_t *, uint32_t, uint8_t *);

uint8_t FUN_141b41ca0(uint8_t *);
uint8_t * FUN_141b41ed0(uint8_t *, uint8_t *);

uint8_t FUN_1420502b0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x1412b9b70
void SendLoadingMenuMessage(::UI_MESSAGE_TYPE aeType, ::BSFixedString const & arAction, ::BGSLocation * apLocation, bool abInterior)
{
    uint32_t a1 = (uint32_t)aeType;
    uint8_t * a2 = (uint8_t *)&arAction;
    uint8_t * a3 = (uint8_t *)apLocation;
    uint8_t *self;
    uint8_t *this_00;
    uint8_t *v2;
    bool v4;
    uint8_t *s28 [2];

    v4 = DAT_1458d0ac8 != (uint8_t *)0x0;
    MemoryContextScope ctx0(0x42);
    if (v4) {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x30, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            FUN_1420502b0(this_00);
            *(uint8_t ***)this_00 = (uint8_t **)(&DAT_142d8d4c8);
            FUN_141b41ca0((uint8_t *)(this_00 + 0x18));
        }
        else {
            this_00 = (uint8_t *)0x0;
        }
        s28[0] = this_00;
        FUN_141b41ed0((uint8_t *)(this_00 + 0x18),a2);
        *(uint8_t **)(this_00 + 0x20) = a3;
        this_00[0x28] = (uint8_t)abInterior;
        self = DAT_1458d0ac8;
        v2 = ((uint8_t *)&(::InterfaceStrings::QLoadingMenu()));
        FUN_1412babf0 (self,v2,a1, (uint8_t *)s28);
        if (s28[0] != (uint8_t *)0x0) {
            (*(vfunc_t *)**(uint64_t **)s28[0])(s28[0],1);
        }
    }
    return;
}
