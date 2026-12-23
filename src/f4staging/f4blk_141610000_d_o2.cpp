// src/f4staging/f4blk_141610000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14161d2d0
namespace f4m_14161d2d0 {
class BShkNonTransformController
{
public:
    virtual ~BShkNonTransformController();
};

template <class T>
class BSTArray_14161d2d0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t QSize() const { return size; }
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

class BShkbAnimationGraph
{
public:
    void KillNonTransControllers();

    char pad000[0x2b8];
    BSTArray_14161d2d0<BShkNonTransformController*> NonTransControllerA;  // 0x2b8
};

// src: PC_PDB_2019 0x14161d2d0
void BShkbAnimationGraph::KillNonTransControllers()
{
    for (uint32_t i = 0; i < NonTransControllerA.QSize(); ++i)
    {
        BShkNonTransformController* controller = NonTransControllerA[i];
        if (controller)
            delete controller;
    }
    NonTransControllerA.Clear();
}
}   // namespace f4m_14161d2d0

// @f4 0x14161d350
namespace f4m_14161d350 {
extern void FUN_141704940(uint64_t, uint64_t, uint64_t, uint64_t);

short FUN_14161d350(int64_t argument1, uint16_t argument2)
{
  if (argument2 != 0) {
    FUN_141704940((uint64_t)((int64_t)*(short *)(**(int64_t **)(argument1 + 0x1f8) + 0x34) +
                  **(int64_t **)(argument1 + 0x1f8)), (uint64_t)(argument1 + 0x2a0), (uint64_t)(argument2), (uint64_t)(argument1 + 0x360));
  }
  return argument2;
}
}   // namespace f4m_14161d350

// @f4 0x14161d3a0
namespace f4m_14161d3a0 {
struct hkbGeneratorOutput {
    void* m_tracks;
    bool m_deleteTracks;
};

struct NonTransformControllerVTable {
    void* pad00[2];
    void (*Sync)(void* controller, hkbGeneratorOutput& arOutput);
};

struct NonTransformController {
    NonTransformControllerVTable* vtable;
};

struct BShkbAnimationGraph {
    uint8_t pad00[0x2b8];
    BSTArrayHeapAllocator NonTransControllerA_allocator;
    BSTArrayBase NonTransControllerA_base;
    uint8_t pad2c8[0xf6];
    bool bDirtyNonTransTargets;
    uint8_t pad3c3[0x1ad];

    void SyncNonTransControllers(hkbGeneratorOutput& arOutput);
};

void FUN_14161d430(BShkbAnimationGraph* graph);

// src: PC_PDB_2019 0x14161d3a0
void BShkbAnimationGraph::SyncNonTransControllers(hkbGeneratorOutput& arOutput)
{
    if (bDirtyNonTransTargets)
        FUN_14161d430(this);

    NonTransformController** begin = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data);
    NonTransformController** end = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data) + NonTransControllerA_base.size;
    for (NonTransformController** it = begin; it != end; ++it) {
        NonTransformController* controller = *it;
        if (controller)
            controller->vtable->Sync(controller, arOutput);
    }
}
}   // namespace f4m_14161d3a0

// @f4 0x14161d430
namespace f4m_14161d430 {
uint64_t FUN_14162a9a0(int64_t *a1, int64_t *a2);
int64_t * FUN_1416339e0(int64_t *a1, int64_t *a2, int64_t a3);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14161d430(int64_t a1)
{
    int64_t l2 = *(int64_t *)(a1 + 0x240);
    int64_t l3 = *(int64_t *)(l2 + 0x20);
    if (l3 != 0) {
        HkAddReference((void *)l3);
    }
    int64_t *pl4 = *(int64_t **)(l2 + 0x20);
    if (pl4 != (int64_t *)0x0) {
        uint64_t u5 = *(uint64_t *)(a1 + 0x388);
        HkAddReference((void *)pl4);
        int64_t *h8 = pl4;
        int64_t *s28[4];
        FUN_1416339e0((int64_t *)s28, (int64_t *)&h8, u5);
        FUN_14162a9a0((int64_t *)(a1 + 0x2b8), (int64_t *)s28);
        *(uint8_t *)(a1 + 0x3c2) = 0;
        if (s28[0] != (int64_t *)0x0) {
            HkReferencedObject* o = (HkReferencedObject*)s28[0];
            if (((o->m8 >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&o->m8;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
                if ((newVal & 0xffff) == 0)
                {
                    ((HkReferencedObject*)s28[0])->vf3();
                }
            }
        }
        HkRemoveReference((void *)pl4);
    }
}
}   // namespace f4m_14161d430
