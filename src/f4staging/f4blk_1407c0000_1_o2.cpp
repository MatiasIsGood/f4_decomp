// src/f4staging/f4blk_1407c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x1407c1f60
namespace f4m_1407c1f60 {
extern uint64_t DAT_145a544e0;
extern uint64_t DAT_145a544e8;
extern uint64_t DAT_145a544f0;
extern uint64_t DAT_145a544f8;

uint64_t FUN_1407c1f60(int size)
{
    switch (size)
    {
    case 4:
        return DAT_145a544e0;
    case 8:
        return DAT_145a544e8;
    case 0x10:
        return DAT_145a544f0;
    case 0x20:
        return DAT_145a544f8;
    default:
        return 0;
    }
}
}   // namespace f4m_1407c1f60

// @f4 0x1407c1fa0
namespace f4m_1407c1fa0 {
extern uint64_t DAT_145a54500;
extern uint64_t DAT_145a54508;
extern uint64_t DAT_145a54510;
extern uint64_t DAT_145a54518;

uint64_t FUN_1407c1fa0(int size)
{
    switch (size)
    {
    case 4:
        return DAT_145a54500;
    case 8:
        return DAT_145a54508;
    case 0x10:
        return DAT_145a54510;
    case 0x20:
        return DAT_145a54518;
    default:
        return 0;
    }
}
}   // namespace f4m_1407c1fa0

// @f4 0x1407c1fe0
namespace f4m_1407c1fe0 {
extern const float DAT_142c86928;
extern const float DAT_142c4b1a0;

struct CellObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

struct CellGrid
{
    CellObject* FUN_1407c62c0(const NiPoint3& point, uint32_t mode);
};

struct CellObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);

struct CellTracker
{
    uint64_t unk00;
    uint64_t unk08;
    CellGrid* grid;
    uint32_t unk18;
    uint32_t mode;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    CellObjectArray objects;
    BSSpinLock lock;

    void FUN_1407c1fe0(const int32_t& cellX, const int32_t& cellY);
};

void CellTracker::FUN_1407c1fe0(const int32_t& cellX, const int32_t& cellY)
{
    float half = DAT_142c4b1a0 * DAT_142c86928;
    NiPoint3 point;
    point.x = static_cast<float>(cellX << 12) + half;
    point.y = static_cast<float>(cellY << 12) + half;
    point.z = 0.0f;
    if (!grid)
        return;
    CellObject* object = grid->FUN_1407c62c0(point, mode);
    if (!object)
        return;
    BSSpinLock* spinLock = &lock;
    FUN_1400244d0(spinLock, 0);
    bool found = false;
    for (uint32_t i = 0; i < objects.size; ++i)
    {
        if (static_cast<CellObject**>(objects.data)[i] == object)
            found = true;
    }
    if (!found)
    {
        CellObjectArray& array = objects;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array);
        uint32_t index = array.AddUninitialized(functor, array.capacity, sizeof(CellObject*));
        if (index != 0xFFFFFFFF)
            new (static_cast<CellObject**>(array.data) + index) CellObject*(object);
        object->flags |= 0x1000;
    }
    spinLock->Unlock();
}
}   // namespace f4m_1407c1fe0
