#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
uint8_t * FUN_14000da30(uint8_t *, uint32_t);
bool FUN_14001de60(uint8_t *, uint8_t *);

uint8_t FUN_140f3fa20(uint8_t *, uint8_t *);
void FUN_140f3fa40(uint8_t *);

uint8_t FUN_141b10d00(uint8_t *);

#include "BSSpinLock.h"
#include <new>

class AITimeStamp;
class BGSLoadGameBuffer;
class BSPathingLocation;
class BSPathingStreamRead;
class MemoryManager;
void FUN_140018370(uint8_t *self,uint8_t *a1,uint8_t *a2);
class AITimeStamp {
public:
    void LoadGame(::BGSLoadGameBuffer *);
};
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void *, unsigned int, unsigned int);
};
class BSPathingLocation {
public:
    void Read(::BSPathingStreamRead &);
};
class MemoryManager {
    friend void ::FUN_140018370(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
struct LockPart : BSSpinLock { LockPart() { owningThread = 0; lockCount = 0; } };
struct BasePart { uint32_t size; BasePart() { FUN_141b10d00((uint8_t *)this); } };
struct RefCounted { RefCounted() : refCount(0) {} int refCount; uint32_t pad04; };
struct SmallAlloc { SmallAlloc() : cap(0x80000000) {} uint32_t cap; char buf[0x1c]; };
struct Queue : RefCounted {
    SmallAlloc alloc;
    BasePart base;
    uint32_t pad2c;
    LockPart lock;
};
void FUN_140018370(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    uint8_t *this_00;
    uint8_t v1;
    uint8_t *v2;
    float home_8;
    int64_t s18 [2];

    FUN_140f3fa20((uint8_t *)s18,(uint8_t *)a1);
    ((::BSPathingLocation *)((uint8_t *)(self + 0x18)))->Read(*(::BSPathingStreamRead *)((uint8_t *)s18));
    (*(vfunc_t *)(*(vfunc_t **)(s18[0] + 0x68)))(s18,self + 0xa0);
    (*(vfunc_t *)(*(vfunc_t **)(s18[0] + 0x68)))(s18,self + 0xb8);
    if (*(int *)(self + 0xc0) - 1U <= 1) {
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        v2 = ((uint8_t *)(((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x38, 0, false)));
        v2 = v2 ? (uint8_t *)new (v2) Queue : 0;
        this_00 = *(uint8_t **)(self + 0xb0);
        if (v2 != this_00) {
            if (v2 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)v2);
            }
            *(uint8_t **)(self + 0xb0) = v2;
            if (this_00 != (uint8_t *)0x0) {
                if (_InterlockedDecrement((long *)&*(int *)this_00) == 0) {
                    FUN_14000da30(this_00,1);
                }
            }
        }
    }
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xc0), 4, 4);
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xc4), 4, 4);
    ((::AITimeStamp *)((uint8_t *)(self + 0xd8)))->LoadGame((::BGSLoadGameBuffer *)((uint8_t *)a1));
    ((::AITimeStamp *)((uint8_t *)(self + 0xdc)))->LoadGame((::BGSLoadGameBuffer *)((uint8_t *)a1));
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xe4), 0xc, 4);
    ((::AITimeStamp *)((uint8_t *)(self + 0xe0)))->LoadGame((::BGSLoadGameBuffer *)((uint8_t *)a1));
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xf1), 1, 1);
    v1 = (uint8_t)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)a1 + 8)))(a1));
    if (v1 < 0xe) {
        home_8 = -3.402823466e+38f;
        ((::AITimeStamp *)((uint8_t *)&home_8))->LoadGame((::BGSLoadGameBuffer *)((uint8_t *)a1));
    }
    FUN_14001de60 ((uint8_t *)a1, (uint8_t *)(self + 0x9c));
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xf2), 1, 1);
    ((::BGSLoadGameBuffer *)((uint8_t *)a1))->LoadDataEndian((void *)(self + 0xf3), 1, 1);
    FUN_140f3fa40((uint8_t *)s18);
    return;
}
