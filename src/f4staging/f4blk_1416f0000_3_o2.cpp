// src/f4staging/f4blk_1416f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x1416f3010
namespace f4m_1416f3010 {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_1416f2760(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
        }
        if (result) {
            FUN_1416f2760(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_1416f2760(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1416f3010

// @f4 0x1416f3220
namespace f4m_1416f3220 {
uint64_t FUN_1418a4de0(uint64_t);
uint64_t FUN_1418a4790(uint64_t);

extern unsigned char DAT_142dc17f8[];
extern unsigned char DAT_142dc1818[];
extern uint64_t DAT_145a58600;

uint64_t FUN_1416f3220(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = reinterpret_cast<uintptr_t>(DAT_142dc17f8);
    *reinterpret_cast<uint64_t*>((arg1 + 8)) = reinterpret_cast<uintptr_t>(DAT_142dc1818);
    DAT_145a58600 = 0;
    FUN_1418a4de0((arg1 + 8));
    return FUN_1418a4790(arg1);
}
}   // namespace f4m_1416f3220

// @f4 0x1416f32f0
namespace f4m_1416f32f0 {
class DispatchInterface1416f32f0_41 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface1416f32f0_27 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DAT_145a58600;
extern uint64_t DAT_145b072d0;
extern uint64_t DAT_145b072d8;
extern uint64_t DAT_145b03598;

void FUN_1416f32f0()
{
    const uint64_t value1 = DAT_145a58600;
    DAT_145b072d0 = static_cast<uint64_t>(0);
    DAT_145b072d8 = static_cast<uint64_t>(0);
    if (value1 == 0) {
        const uint64_t value4 = DAT_145b03598;
        if (value4 == 0) {
            return;
        }
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
        const uint64_t callResult1 = reinterpret_cast<DispatchInterface1416f32f0_41*>(value4)->Invoke(0);
        DAT_145b03598 = static_cast<uint64_t>(0);
        return;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1416f32f0_27*>(value1)->Invoke(0);
    DAT_145a58600 = static_cast<uint64_t>(0);
    const uint64_t value7 = DAT_145b03598;
    if (value7 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface1416f32f0_41*>(value7)->Invoke(0);
    DAT_145b03598 = static_cast<uint64_t>(0);
    return;
}
}   // namespace f4m_1416f32f0

// @f4 0x1416f3d50
namespace f4m_1416f3d50 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, uint32_t*) throw();

struct Entry_1416f3d50
{
    char pad00[0x40];
    uint8_t pending;            // 0x40
    uint8_t started;            // 0x41
    char pad42[0x48 - 0x42];

    bool IsActive() const { return pending > 0 || started; }
};

struct ManagedArray
{
    Entry_1416f3d50* entries;   // 0x00
    char pad08[0x10 - 0x08];
    uint32_t count;             // 0x10
    char pad14[0x28 - 0x14];
    BSSpinLock* lock;           // 0x28
};

void DestroyManagedArray(ManagedArray* array);

struct Owner_1416f3d50
{
    char pad00[0x3a0];
    ManagedArray* array;        // 0x3a0
};

struct Processor_1416f3d50
{
    void FUN_141710dc0(Entry_1416f3d50* entry) throw();
};
extern Processor_1416f3d50* DAT_145b03590;

struct AutoLock_1416f3d50
{
    BSSpinLock* lock;
    AutoLock_1416f3d50(BSSpinLock* l) throw() : lock(l) { lock->Lock(); }
    ~AutoLock_1416f3d50() throw() { if (lock) lock->Unlock(); }
};

uint32_t FUN_1416f5450(Owner_1416f3d50* owner, ManagedArray* array, uint32_t index) throw();

struct Manager_1416f3d50
{
    void FUN_1416f3d50(Owner_1416f3d50* owner);
};

void Manager_1416f3d50::FUN_1416f3d50(Owner_1416f3d50* owner)
{
    if (owner->array)
    {
        AutoLock_1416f3d50 guard(owner->array->lock);
        for (uint32_t i = 0; i < owner->array->count; )
        {
            if (owner->array->entries[i].IsActive())
            {
                for (uint32_t j = 1; j < owner->array->entries[i].pending; ++j)
                    DAT_145b03590->FUN_141710dc0(&owner->array->entries[i]);
                owner->array->entries[i].started = 1;
                if (!(FUN_1416f5450(owner, owner->array, i) & 2))
                    ++i;
            }
        }
    }
    ManagedArray* array = owner->array;
    if (array)
    {
        DestroyManagedArray(array);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(array, false);
    }
    owner->array = 0;
}
}   // namespace f4m_1416f3d50
