#include "f4_common.h"
typedef uint64_t vfunc_t(...);

class BSFixedString;
class MemoryManager;
void ** AssignStringHandle(void **, char const *);
namespace InterfaceStrings { ::BSFixedString const & QHUDMenu(); }
void FUN_140ae2da0(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4);
class MemoryManager {
    friend void ::FUN_140ae2da0(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t * DAT_1458d0ac8;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
void FUN_140ae3520(uint8_t *, uint8_t *, uint32_t, uint8_t *);
uint64_t FUN_140ae3a40(uint8_t *);

uint8_t * FUN_141b41ed0(uint8_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_140ae2da0(uint8_t *a1,uint8_t a2,char *a3,uint32_t a4)
{
    uint8_t *self;
    uint8_t *this_00;
    uint64_t *v2;
    uint8_t *v3;
    bool v5;
    uint64_t *s28 [2];

    v5 = DAT_1458d0ac8 != (uint8_t *)0x0;
    MemoryContextScope ctx0(0x42);
    if (v5) {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x50, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v2 = (uint64_t *)FUN_140ae3a40(this_00);
        }
        else {
            v2 = (uint64_t *)0x0;
        }
        s28[0] = v2;
        FUN_141b41ed0((uint8_t *)(v2 + 3),a1);
        *(uint8_t *)((int64_t)v2 + 0x3c) = a2;
        ::AssignStringHandle((void **)((uint8_t **)(v2 + 5)), (char const *)(a3));
        *(uint32_t *)(v2 + 8) = a4;
        self = DAT_1458d0ac8;
        v3 = ((uint8_t *)&(::InterfaceStrings::QHUDMenu()));
        FUN_140ae3520(self,v3,0,(uint8_t *)s28) ;
        if (s28[0] != (uint64_t *)0x0) {
            (*(vfunc_t *)(*(vfunc_t **)*s28[0]))(s28[0],1);
        }
    }
    return;
}
