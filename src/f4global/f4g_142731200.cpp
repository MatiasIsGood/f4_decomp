#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

class MemoryManager;
class ScatterTable14275b6a0;
void DestroyAllocatedStringPairs(void *, void *);
void FUN_142731200(uint8_t *self);
class MemoryManager {
    friend void ::FUN_142731200(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class ScatterTable14275b6a0 {
public:
    void Clear();
};

extern uint8_t DAT_14307d5a0;
extern uint8_t DAT_14307d678;
extern uint8_t DAT_14307d6d8;
extern uint8_t DAT_14307d8d8;
extern uint8_t DAT_14307d938;
extern uint8_t DAT_14307da10;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_1401ec390(uint8_t *);
void FUN_1412e9f50(uint8_t *, bool);
void FUN_14137e5a0(uint8_t *);

void FUN_141b10fc0(uint8_t *);
void FUN_141b111f0(uint8_t *);
void FUN_141b11250(uint8_t *);
void FUN_141b4a410(uint8_t *);
uint8_t FUN_1426e2160(uint8_t *);
uint8_t FUN_1426fcfb0(uint8_t *);
uint8_t FUN_1426fcfd0(uint8_t *);
void FUN_1426fcff0(uint8_t *);
void FUN_142703a20(uint8_t *);
void FUN_14270ed60(uint8_t *);
void FUN_14270fa30(uint8_t *);
void FUN_142753050(uint8_t *, vfunc_t *, bool);
void FUN_142753250(uint8_t *, vfunc_t *, bool);
void FUN_142753460(uint8_t *, vfunc_t *, bool);
void FUN_142753740(uint8_t *, vfunc_t *, bool);
void FUN_142753850(uint8_t *, vfunc_t *, bool);
void FUN_142753970(uint8_t *, vfunc_t *, bool);
void FUN_142753a90(uint8_t *, vfunc_t *, bool);
void FUN_142753bb0(uint8_t *, vfunc_t *, bool);
void FUN_14275abe0(uint8_t *);
void FUN_14275aef0(uint8_t *);
void FUN_14275b0c0(uint8_t *);

void FUN_14275c900(uint8_t *);
void FUN_14275cca0(uint8_t *);
void FUN_142762c70(uint8_t *, bool);
void FUN_142762e00(uint8_t *, bool);
void FUN_142762ed0(uint8_t *, bool);
void FUN_142763070(uint8_t *, bool);
void FUN_142763120(uint8_t *, bool);
void FUN_142763ea0(uint8_t *, uint32_t, uint32_t);
uint64_t FUN_142767c50(...);
void FUN_142767bb0(uint64_t *, uint8_t *);
void FUN_142767bd0(uint64_t *, uint8_t *);
void FUN_142767bf0(uint64_t *, uint8_t *);
void FUN_142767c10(uint64_t *, uint8_t *);
void FUN_142767c20(uint64_t *, uint8_t *);
void FUN_142767c30(uint64_t *, uint8_t *);
void FUN_142767c40(uint64_t *, uint8_t *);
extern void (*const DAT_14307d970)(uint8_t *);

struct HeapArray {
    uint8_t *data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    void Destroy()
    {
        if (data != 0) {
            FUN_142763ea0((uint8_t *)this, 0, size);
            FUN_141b111f0((uint8_t *)this);
            size = 0;
        }
        FUN_141b10fc0((uint8_t *)&size);
        FUN_141b11250((uint8_t *)this);
    }
};
struct QueueTail {
    const void *vtable;
    uint8_t pad[0x1c80 - 8];
    uint64_t last;
    void Destroy()
    {
        last = 0;
        vtable = &DAT_14307d678;
    }
};

void FUN_142731200(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *this_01;
    uint8_t *this_02;

    *(uint8_t ***)self = (uint8_t **)(&DAT_14307d6d8);
    *(uint8_t ***)(self + 0x10) = (uint8_t **)(&DAT_14307d8d8);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&DAT_14307d938);
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&DAT_14307da10);
    if (self[0x82bd] != (uint8_t)0x0) {
        DAT_14307d970(self + 0x18);
        *(uint64_t *)(*(int64_t *)(self + 0x98) + 8) = 0;
        *(uint64_t *)(*(int64_t *)(self + 0x98) + 0x10) = 0;
        *(uint64_t *)(self + 0xd0) = 0;
        self[0x82bd] = (uint8_t)0x0;
    }
    FUN_14270ed60((uint8_t *)(self + 0xc038));
    FUN_14270fa30((uint8_t *)(self + 0xc028));
    v1 = *(uint8_t **)(self + 0xc018);
    if (v1 != (uint8_t *)0x0) {
        ::DestroyAllocatedStringPairs((void *)(self + 0xc018), (void *)(v1));
    }
    this_01 = *(uint8_t **)(self + 0xc010);
    if (this_01 != (uint8_t *)0x0) {
        FUN_14137e5a0 (this_01);
        if (DAT_1438cce00 != 2) {
            ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_01), false);
    }
    FUN_14275cca0((uint8_t *)(self + 0xbff8));
    FUN_142753970 ((uint8_t *)(self + 0xbfc0),(vfunc_t *)FUN_142767c30,true);
    FUN_142762c70((uint8_t *)(self + 0xbf98),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbfa8));
    FUN_141b11250((uint8_t *)(self + 0xbf98));
    FUN_142753740 ((uint8_t *)(self + 49000),(vfunc_t *)FUN_142767c10,true);
    FUN_142753bb0 ((uint8_t *)(self + 0xbf38),FUN_142767c50,true);
    ((::ScatterTable14275b6a0 *)((uint8_t *)(self + 0xbf08)))->Clear();
    FUN_142753a90 ((uint8_t *)(self + 0xbed8),(vfunc_t *)FUN_142767c40,true);
    FUN_1412e9f50((uint8_t *)(self + 0xbeb0),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbec0));
    FUN_141b11250((uint8_t *)(self + 0xbeb0));
    FUN_142762ed0((uint8_t *)(self + 0xbe90),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbea0));
    FUN_141b11250((uint8_t *)(self + 0xbe90));
    FUN_142763070((uint8_t *)(self + 0xbe68),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbe78));
    FUN_141b11250((uint8_t *)(self + 0xbe68));
    FUN_1412e9f50((uint8_t *)(self + 0xbe40),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbe50));
    FUN_141b11250((uint8_t *)(self + 0xbe40));
    FUN_142753850 ((uint8_t *)(self + 0xbe08),(vfunc_t *)FUN_142767c20,true);
    this_02 = *(uint8_t **)(self + 0xbde8);
    if (this_02 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_02) == 0) {
            FUN_142703a20(this_02);
            if (DAT_1438cce00 != 2) {
                ::MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((::MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_02), false);
        }
    }
    FUN_142763120((uint8_t *)(self + 0xbdd0),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbde0));
    FUN_141b11250((uint8_t *)(self + 0xbdd0));
    FUN_142753050 ((uint8_t *)(self + 0xbd98),(vfunc_t *)FUN_142767bb0,true);
    FUN_142753050 ((uint8_t *)(self + 0xbd68),(vfunc_t *)FUN_142767bb0,true);
    FUN_142762e00((uint8_t *)(self + 0xbd18),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbd28));
    FUN_141b11250((uint8_t *)(self + 0xbd18));
    FUN_142762e00((uint8_t *)(self + 0xbd00),true);
    FUN_141b10fc0((uint8_t *)(self + 0xbd10));
    FUN_141b11250((uint8_t *)(self + 0xbd00));
    ((QueueTail *)(self + 0xa000))->Destroy();
    ((QueueTail *)(self + 0x8300))->Destroy();
    if (*(int64_t *)(self + 0x82a0) != 0) {
        FUN_141b111f0((uint8_t *)(self + 0x82a0));
        *(uint32_t *)(self + 0x82b0) = 0;
    }
    FUN_141b10fc0((uint8_t *)(self + 0x82b0));
    FUN_141b11250((uint8_t *)(self + 0x82a0));
    ((HeapArray *)(self + 0x8288))->Destroy();
    FUN_14275aef0 ((uint8_t *)(self + 0x8260));
    *(uint8_t ***)(self + 0x248) = (uint8_t **)(&DAT_14307d5a0);
    FUN_14275abe0 ((uint8_t *)(self + 0x228));
    FUN_141b4a410 ((uint8_t *)(self + 0x200));
    FUN_1401ec390 ((uint8_t *)(self + 0x1d0));
    FUN_142753460 ((uint8_t *)(self + 0x1a0),(vfunc_t *)FUN_142767bf0,true);
    FUN_142753250 ((uint8_t *)(self + 0x170),(vfunc_t *)FUN_142767bd0,true);
    FUN_14275c900((uint8_t *)(self + 200));
    FUN_14275b0c0((uint8_t *)(self + 0x28));
    FUN_1426fcfd0(self + 0x20);
    FUN_1426fcfb0(self + 0x18);
    FUN_1426e2160(self + 0x10);
    FUN_1426fcff0((uint8_t *)self);
    return;
}
