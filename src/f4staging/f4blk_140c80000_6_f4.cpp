// src/f4staging/f4blk_140c80000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c865a0
namespace f4m_140c865a0 {
typedef uint64_t vfunc_t(...);

class ActiveEffect;
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class MemoryManager;
void FUN_140c865a0(uint8_t *self,uint8_t *a1);
class ActiveEffect {
public:
    virtual void LoadGame(BGSLoadFormBuffer *);
};
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class MemoryManager {
    friend void FUN_140c865a0(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
bool FUN_14001de60(uint8_t *, uint8_t *);

uint64_t FUN_140c878c0(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t DecRef(int64_t *p)
{
    uint32_t count = _InterlockedDecrement((long *)(p + 1));
    if (count == 0) (*(vfunc_t *)(*(vfunc_t **)(*p + 8)))(p);
    return count;
}

void FUN_140c865a0(uint8_t *self,uint8_t *a1)
{
    int64_t *v2;
    uint8_t *this_00;
    int64_t *v3;
    char home_8;

    MemoryContextScope ctx0(0x5c);
    ((ActiveEffect *)((uint8_t *)self))->ActiveEffect::LoadGame((BGSLoadFormBuffer *)(a1));
    ((BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xc0), 1, 1);
    ((BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xc1), 1, 1);
    ((BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xc2), 1, 1);
    ((BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0x98), 0xc, 4);
    ((BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xa4), 0xc, 4);
    FUN_14001de60 ((uint8_t *)a1, (uint8_t *)(self + 0xb0));
    home_8 = '\0';
    ((BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)((uint8_t *)&home_8), 1, 1);
    if (home_8 != '\0') {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0xa0, 0, false)));
        if (this_00 != (uint8_t *)0x0) {
            v3 = (int64_t *)FUN_140c878c0(this_00);
        }
        else {
            v3 = (int64_t *)0x0;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*v3 + 0x188)))(v3,a1);
        v3[6] = (int64_t)(self + 0x10);
        v2 = *(int64_t **)(self + 0xb8);
        if (v2 != v3) {
            _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            *(int64_t **)(self + 0xb8) = v3;
            if (v2 != (int64_t *)0x0) {
                DecRef(v2);
            }
        }
        return;
    }
    return;
}
}   // namespace f4m_140c865a0
