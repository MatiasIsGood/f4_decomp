// src/f4staging/f4blk_1401e0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x1401e8120
namespace f4m_1401e8120 {
struct EntryObject_1401e8120
{
    long refCount;
};

struct RefCounted_1401e8120
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    long refCount;
};

extern "C" {
extern BSTArrayHeapAllocator DAT_1458df4e0;
extern uint32_t DAT_1458df4f0;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern RefCounted_1401e8120* DAT_1458df5b8;
extern RefCounted_1401e8120* DAT_1458df5b0;
void FUN_1401e7e60(EntryObject_1401e8120* object);
void FUN_141b0f450(uint64_t* allocator, int* lockState);
void FUN_141b0f2e0(uint64_t* allocator, EntryObject_1401e8120* object, int flags);
void FUN_141b111f0(void* allocator);
}

void FUN_1401e8120()
{
    EntryObject_1401e8120** entries = (EntryObject_1401e8120**)DAT_1458df4e0.data;
    if (entries != nullptr)
    {
        uint32_t count = DAT_1458df4f0;
        if (count != 0)
        {
            EntryObject_1401e8120** entry = entries;
            uint64_t remaining = count;
            do
            {
                EntryObject_1401e8120* object = *entry;
                if (object != nullptr)
                {
                    long count0 = _InterlockedDecrement(&object->refCount);
                    if (count0 == 0)
                    {
                        FUN_1401e7e60(object);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
                    }
                }
                ++entry;
            } while (--remaining != 0);
        }
        FUN_141b111f0(&DAT_1458df4e0);
        DAT_1458df4f0 = 0;
    }

    RefCounted_1401e8120* first = DAT_1458df5b8;
    if (first != nullptr)
    {
        DAT_1458df5b8 = nullptr;
        if (_InterlockedDecrement(&first->refCount) == 0)
        {
            first->unk08();
        }
    }

    RefCounted_1401e8120* second = DAT_1458df5b0;
    if (second != nullptr)
    {
        DAT_1458df5b0 = nullptr;
        if (_InterlockedDecrement(&second->refCount) == 0)
        {
            return second->unk08();
        }
    }
}
}   // namespace f4m_1401e8120

// @f4 0x1401e8220
namespace f4m_1401e8220 {
extern uint8_t DAT_1458df4c0;
extern uint8_t DAT_1458df4c1;
extern uint8_t DAT_1458df4c3;
extern uint32_t DAT_1458df4d8;
extern void* DAT_1467220e8;
extern float DAT_142c48d60;

void FUN_1428340f0(float a, float b, float c);
void FUN_142834180();

void FUN_1401e8220(uint8_t enable, uint8_t mode)
{
    DAT_1458df4c0 = 1;
    DAT_1458df4c3 = mode;

    if (DAT_1458df4d8 > 0) {
        void* p = DAT_1467220e8;
        void* q = *(void**)((char*)p + 0x18);
        void* r = *(void**)((char*)q + 0x60);
        *(uint8_t*)((char*)r + 8) = 1;
    }

    if (enable != DAT_1458df4c1) {
        if (enable) {
            float one = DAT_142c48d60;
            FUN_1428340f0(one, one, one);
        } else {
            FUN_142834180();
        }
        DAT_1458df4c1 = enable;
    }
}
}   // namespace f4m_1401e8220

// @f4 0x1401e82a0
namespace f4m_1401e82a0 {
// src: PC_PDB_2019 0x1401e8650
class VatsEffectControl
{
public:
    static void ClearTargets();  // src: PC_PDB_2019 0x1401e8650
    static void Disable(bool abClearTargets);
};

struct Flag_1401e82a0
{
    uint64_t unk00;
    uint8_t enabled;
};

struct Data_1401e82a0
{
    char unk00[0x60];
    Flag_1401e82a0* pFlag;

    Flag_1401e82a0* GetFlag() const
    {
        return pFlag;
    }
};

struct Manager_1401e82a0
{
    char unk00[0x18];
    Data_1401e82a0* pData;
};

extern uint8_t DAT_1458df4c0;
extern void* DAT_1467220e8;

static Flag_1401e82a0* GetFlag_1401e82a0()
{
    Manager_1401e82a0* manager = (*reinterpret_cast<Manager_1401e82a0**>(&DAT_1467220e8));
    return manager ? manager->pData->GetFlag() : 0;
}

// src: PC_PDB_2019 0x1401e82a0
void VatsEffectControl::Disable(bool abClearTargets)
{
    if (abClearTargets) {
        ClearTargets();
    }
    DAT_1458df4c0 = 0;
    Flag_1401e82a0* flag = GetFlag_1401e82a0();
    if (flag) {
        flag->enabled = 0;
    }
}
}   // namespace f4m_1401e82a0

// @f4 0x1401e82e0
namespace f4m_1401e82e0 {
extern const float DAT_1436db9c0;
extern const float DAT_1436db9d8;
extern const float DAT_1436db9f0;
extern const float DAT_1436db900;
extern const float DAT_1436db918;
extern const float DAT_1436db948;
extern const float DAT_1436db930;
extern const float DAT_1436db978;
extern const float DAT_1436db960;
extern const float DAT_1436db9a8;
extern const float DAT_1436db990;

extern float DAT_1458df540;
extern float DAT_1458df548;
extern float DAT_1458df54c;
extern float DAT_1458df550;
extern float DAT_1458df554;
extern float DAT_1458df558;
extern float DAT_1458df55c;
extern float DAT_1458df560;
extern float DAT_1458df564;
extern float DAT_1458df568;
extern float DAT_1458df56c;
extern float DAT_1458df570;
extern float DAT_1458df574;
extern float DAT_1458df578;
extern float DAT_1458df57c;

extern float DAT_1438c8330;
extern float DAT_1438c8334;
extern float DAT_1467230d0;

void FUN_1401e2570(void* self);

void FUN_1401e82e0()
{
    DAT_1458df554 = DAT_1436db9c0;
    DAT_1458df578 = DAT_1436db9d8;
    DAT_1458df57c = DAT_1436db9f0;
    DAT_1458df558 = DAT_1436db900;
    DAT_1458df55c = DAT_1436db918;
    DAT_1458df570 = DAT_1436db930;
    DAT_1458df574 = DAT_1436db948;
    DAT_1458df560 = DAT_1436db960;
    DAT_1458df564 = DAT_1436db978;
    DAT_1458df568 = DAT_1436db990;
    DAT_1458df56c = DAT_1436db9a8;
    FUN_1401e2570(&DAT_1458df540);
    DAT_1438c8334 = DAT_1458df54c;
    DAT_1467230d0 = DAT_1458df548;
    DAT_1438c8330 = DAT_1458df550;
}
}   // namespace f4m_1401e82e0

// @f4 0x1401e83e0
namespace f4m_1401e83e0 {
struct Target {
    long refCount;
    char pad[0x2c];
    int count;
};
struct PtrArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct Inner { char pad[8]; char dirty; };
struct Mid { char pad[0x60]; Inner* inner; };
struct Mgr { char pad[0x18]; Mid* mid; };

extern BSSpinLock DAT_1458df5c0;
extern PtrArray DAT_1458df4c8;
extern char DAT_1458df4c0;
extern Mgr* DAT_1467220e8;
extern float DAT_1436db8d0;
extern float DAT_1436db8e8;
extern float DAT_1458df584;
extern float DAT_1458df588;
extern uint32_t DAT_1458df4d0;

void FUN_1401e83e0(Target** target) {
    DAT_1458df5c0.Lock();
    if (*target && (*target)->count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DAT_1458df4c8.allocator);
        uint32_t idx = DAT_1458df4c8.base.AddUninitialized(functor, DAT_1458df4c8.allocator.capacity, 8);
        if (idx != 0xFFFFFFFF) {
            Target** slot = (Target**)DAT_1458df4c8.allocator.data + idx;
            if (slot) {
                *slot = *target;
                if (*target)
                    _InterlockedIncrement(&(*target)->refCount);
            }
        }
        if (DAT_1458df4c0)
            DAT_1467220e8->mid->inner->dirty = 1;
        DAT_1458df584 = DAT_1436db8d0;
        DAT_1458df588 = DAT_1436db8e8;
    }
    DAT_1458df5c0.Unlock();
}
}   // namespace f4m_1401e83e0

// @f4 0x1401e85a0
namespace f4m_1401e85a0 {
struct SmartPointer_1401e85a0 {
    void* ptr;     
};

extern BSSpinLock DAT_1458df5c0;
extern SmartPointer_1401e85a0* DAT_1458df4c8;
extern uint32_t DAT_1458df4d8;

void FUN_1401ed660(void* array, uint32_t index, uint32_t count);

void FUN_1401e85a0(SmartPointer_1401e85a0* value)
{
    DAT_1458df5c0.Lock(0);

    uint32_t size = DAT_1458df4d8;
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < size && found == UINT32_MAX; ++i)
    {
        if (DAT_1458df4c8[i].ptr == value->ptr)
            found = i;
    }

    if (found != UINT32_MAX)
        FUN_1401ed660(&DAT_1458df4c8, found, 1);

    DAT_1458df5c0.Unlock();
}
}   // namespace f4m_1401e85a0

// @f4 0x1401e8650
namespace f4m_1401e8650 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
};

extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458df4c8[];
extern unsigned char DAT_1458df4d8[];
extern unsigned char DAT_1458df510[];
extern unsigned char DAT_1458df520[];
extern unsigned char DAT_1458df5c0[];
extern unsigned char DAT_1458df5c4[];
void FUN_1400244d0(__int64, int);
void FUN_1401e7e60(__int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
void FUN_141b111f0(__int64);

void FUN_1401e8650(void)
{
    unsigned int value;
    __int64 count;
    __int64 ptr;
    unsigned int value2;
    __int64 count2;
    __int64 ptr2;
    int value4;
    FUN_1400244d0((__int64)DAT_1458df5c0, 0);
    __int64 cursor = *(__int64*)DAT_1458df4c8;
    if (cursor != 0) {
        value = *(int*)DAT_1458df4d8;
        if (value != 0) {
            count = value;
            do {
                ptr = *(__int64*)cursor;
                if (ptr != 0) {
                    value4 = _InterlockedDecrement((long*)ptr);
                    if (value4 == 0) {
                        FUN_1401e7e60(ptr);
                        if (*(int*)DAT_1438cce00 != 2) {
                            FUN_141b0f450((__int64)DAT_1438cc980, (__int64)DAT_1438cce00);
                        }
                        FUN_141b0f2e0((__int64)DAT_1438cc980, ptr, 0);
                    }
                }
                cursor = cursor + 8;
                count = count - 1;
            } while (count != 0);
        }
        FUN_141b111f0((__int64)DAT_1458df4c8);
        *(int*)DAT_1458df4d8 = 0;
    }
    __int64 cursor2 = *(__int64*)DAT_1458df510;
    if (cursor2 != 0) {
        value2 = *(int*)DAT_1458df520;
        if (value2 != 0) {
            count2 = value2;
            do {
                ptr2 = *(__int64*)cursor2;
                if (ptr2 != 0) {
                    if (_InterlockedDecrement((long*)((char*)ptr2 + 8)) == 0) {
                        ((VObject*)ptr2)->Unk_01();
                    }
                }
                cursor2 = cursor2 + 8;
                count2 = count2 - 1;
            } while (count2 != 0);
        }
        FUN_141b111f0((__int64)DAT_1458df510);
        *(int*)DAT_1458df520 = 0;
    }
    unsigned int value3 = *(int*)DAT_1458df5c4;
    if (value3 + -1 == 0) {
        *(int*)DAT_1458df5c0 = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)(__int64)DAT_1458df5c4, (long)0, (long)(int)value3);
        return;
    }
    _InterlockedDecrement((long*)(__int64)DAT_1458df5c4);
}
}   // namespace f4m_1401e8650

// @f4 0x1401e8780
namespace f4m_1401e8780 {
uint64_t FUN_1401ebb20(uint64_t, uint64_t);

uint64_t FUN_1401e8780(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = FUN_1401ebb20(arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_1401e8780

// @f4 0x1401e87b0
namespace f4m_1401e87b0 {
struct RefObject_1401e87b0
{
    virtual void Unk00();
    virtual void Release();

    long refCount;   
};

extern RefObject_1401e87b0* DAT_1458df5b0;

void FUN_1401e87b0(RefObject_1401e87b0* object)
{
    RefObject_1401e87b0* previous = DAT_1458df5b0;
    if (previous == object)
        return;

    if (object != 0)
        _InterlockedIncrement(&object->refCount);

    DAT_1458df5b0 = object;

    if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
        previous->Release();
}
}   // namespace f4m_1401e87b0
