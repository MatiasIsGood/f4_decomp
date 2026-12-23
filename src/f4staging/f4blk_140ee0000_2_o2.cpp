// src/f4staging/f4blk_140ee0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x140ee2000
namespace f4m_140ee2000 {
struct Entry
{
    uint64_t value0;
    uint64_t value1;
};

struct EntryArray
{
    Entry* entries;
};

void FUN_140ee2000(EntryArray* object, uint32_t index, uint32_t count)
{
    Entry* entry = &object->entries[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t zero = 0;
        do
        {
            if (entry != nullptr)
            {
                entry->value0 = zero;
                entry->value1 = zero;
            }
            ++entry;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_140ee2000

// @f4 0x140ee2030
namespace f4m_140ee2030 {
void FUN_140ee2030(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1) = value1;
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        *reinterpret_cast<uint64_t*>(arg1 + 0x4) = value3;
    }
}
}   // namespace f4m_140ee2030

// @f4 0x140ee2050
namespace f4m_140ee2050 {
void FUN_140ee2050(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140ee2050

// @f4 0x140ee2070
namespace f4m_140ee2070 {
void FUN_140ee2070(uint64_t *argument1,uint64_t argument2,uint64_t *argument3,uint32_t *argument4)



{

  if (argument1 != (uint64_t *)0x0) {

    *argument1 = *argument3;

    *(uint32_t *)(argument1 + 1) = *argument4;

    *(uint32_t *)((int64_t)argument1 + 0xc) = argument4[1];

    *(uint32_t *)(argument1 + 2) = argument4[2];

    *(uint32_t *)((int64_t)argument1 + 0x14) = argument4[3];

    argument1[3] = argument2;

  }

  return;

}
}   // namespace f4m_140ee2070

// @f4 0x140ee20a0
namespace f4m_140ee20a0 {
struct SourceData
{
    uint16_t values[4];
};

struct DestinationData
{
    uint64_t unknown000;
    uint16_t values[4];
    uint64_t handle;
};

void FUN_140ee20a0(DestinationData* object, uint64_t handle, const uint64_t* source, const SourceData* extra)
{
    if (object == nullptr)
        return;

    object->unknown000 = *source;
    object->values[0] = extra->values[0];
    object->values[1] = extra->values[1];
    object->values[2] = extra->values[2];
    object->values[3] = extra->values[3];
    object->handle = handle;
}
}   // namespace f4m_140ee20a0

// @f4 0x140ee20e0
namespace f4m_140ee20e0 {
struct FUN_140ee20e0_Pair
{
    FUN_140ee20e0_Pair(const FUN_140ee20e0_Pair& o) : a(o.a), b(o.b) {}
    uint32_t a;
    uint32_t b;
};

// Reasoned: an entry (key, pair, owner) constructed in place.
struct FUN_140ee20e0_Entry
{
    FUN_140ee20e0_Entry(void* o, const uint64_t& k, const FUN_140ee20e0_Pair& p) : key(k), pair(p), owner(o) {}

    uint64_t           key;   // 0x00
    FUN_140ee20e0_Pair pair;  // 0x08
    void*              owner; // 0x10
};

void FUN_140ee20e0(FUN_140ee20e0_Entry* entry, void* owner, const uint64_t* key, const FUN_140ee20e0_Pair* pair)
{
    new (entry) FUN_140ee20e0_Entry(owner, *key, *pair);
}
}   // namespace f4m_140ee20e0

// @f4 0x140ee2100
namespace f4m_140ee2100 {
struct RefCounted {
    long refCount;
};

struct Entry_140ee2100 {
    uint32_t type;
    RefCounted* object;
    void* data;
};

void FUN_140ee2100(Entry_140ee2100* entry, void* data, const uint32_t* type, RefCounted** object) {
    if (!entry)
        return;

    entry->type = *type;
    entry->object = *object;

    if (*object)
        _InterlockedIncrement(&(*object)->refCount);

    entry->data = data;
}
}   // namespace f4m_140ee2100

// @f4 0x140ee2130
namespace f4m_140ee2130 {
struct RefCounted_140ee2130 {
    long refCount;
};

struct Entry_140ee2130 {
    uint32_t type;
    RefCounted_140ee2130* object;
    void* data;
};

void FUN_140ee2130(Entry_140ee2130* entry, void* data, const uint32_t* type, RefCounted_140ee2130** object) {
    if (!entry)
        return;

    entry->type = *type;
    entry->object = *object;

    if (*object)
        _InterlockedIncrement(&(*object)->refCount);

    entry->data = data;
}
}   // namespace f4m_140ee2130

// @f4 0x140ee2160
namespace f4m_140ee2160 {
extern uint8_t DAT_145ac8bc0;
void* FUN_141248a50(void*);

void* FUN_140ee2160(void) {
    return FUN_141248a50(&DAT_145ac8bc0);
}
}   // namespace f4m_140ee2160

// @f4 0x140ee2170
namespace f4m_140ee2170 {
extern uint8_t DAT_145ac8b40;
void* FUN_1409de1f0(void*);

void* FUN_140ee2170(void) {
    return FUN_1409de1f0(&DAT_145ac8b40);
}
}   // namespace f4m_140ee2170

// @f4 0x140ee2180
namespace f4m_140ee2180 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ee2180(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ee2180

// @f4 0x140ee21c0
namespace f4m_140ee21c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ee21c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ee21c0

// @f4 0x140ee2200
namespace f4m_140ee2200 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ee2200(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ee2200

// @f4 0x140ee2240
namespace f4m_140ee2240 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ee2240(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ee2240

// @f4 0x140ee2280
namespace f4m_140ee2280 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ee2280(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ee2280

// @f4 0x140ee22c0
namespace f4m_140ee22c0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ee22c0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ee22c0

// @f4 0x140ee2310
namespace f4m_140ee2310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ee2310(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ee2310

// @f4 0x140ee2350
namespace f4m_140ee2350 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Obj_140ee2350 {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
};

extern "C" void FUN_140ee2350(void* self, Obj_140ee2350* obj)
{
    obj->unk0c = 0;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, obj, false);
}
}   // namespace f4m_140ee2350

// @f4 0x140ee2420
namespace f4m_140ee2420 {
// Does nothing (an empty override or callback).
void FUN_140ee2420()
{
}
}   // namespace f4m_140ee2420

// @f4 0x140ee2430
namespace f4m_140ee2430 {
// Does nothing (an empty override or callback).
void FUN_140ee2430()
{
}
}   // namespace f4m_140ee2430

// @f4 0x140ee2440
namespace f4m_140ee2440 {
// Does nothing (an empty override or callback).
void FUN_140ee2440()
{
}
}   // namespace f4m_140ee2440

// @f4 0x140ee2450
namespace f4m_140ee2450 {
// Does nothing (an empty override or callback).
void FUN_140ee2450()
{
}
}   // namespace f4m_140ee2450

// @f4 0x140ee2460
namespace f4m_140ee2460 {
// Does nothing (an empty override or callback).
void FUN_140ee2460()
{
}
}   // namespace f4m_140ee2460

// @f4 0x140ee2470
namespace f4m_140ee2470 {
// Does nothing (an empty override or callback).
void FUN_140ee2470()
{
}
}   // namespace f4m_140ee2470

// @f4 0x140ee2480
namespace f4m_140ee2480 {
// Does nothing (an empty override or callback).
void FUN_140ee2480()
{
}
}   // namespace f4m_140ee2480

// @f4 0x140ee2490
namespace f4m_140ee2490 {
// Does nothing (an empty override or callback).
void FUN_140ee2490()
{
}
}   // namespace f4m_140ee2490

// @f4 0x140ee24a0
namespace f4m_140ee24a0 {
// Does nothing (an empty override or callback).
void FUN_140ee24a0()
{
}
}   // namespace f4m_140ee24a0

// @f4 0x140ee24b0
namespace f4m_140ee24b0 {
// Does nothing (an empty override or callback).
void FUN_140ee24b0()
{
}
}   // namespace f4m_140ee24b0

// @f4 0x140ee24c0
namespace f4m_140ee24c0 {
// Does nothing (an empty override or callback).
void FUN_140ee24c0()
{
}
}   // namespace f4m_140ee24c0

// @f4 0x140ee24d0
namespace f4m_140ee24d0 {
// Does nothing (an empty override or callback).
void FUN_140ee24d0()
{
}
}   // namespace f4m_140ee24d0

// @f4 0x140ee24e0
namespace f4m_140ee24e0 {
// Does nothing (an empty override or callback).
void FUN_140ee24e0()
{
}
}   // namespace f4m_140ee24e0

// @f4 0x140ee24f0
namespace f4m_140ee24f0 {
// Does nothing (an empty override or callback).
void FUN_140ee24f0()
{
}
}   // namespace f4m_140ee24f0

// @f4 0x140ee2500
namespace f4m_140ee2500 {
// Does nothing (an empty override or callback).
void FUN_140ee2500()
{
}
}   // namespace f4m_140ee2500

// @f4 0x140ee2510
namespace f4m_140ee2510 {
// Does nothing (an empty override or callback).
void FUN_140ee2510()
{
}
}   // namespace f4m_140ee2510

// @f4 0x140ee2520
namespace f4m_140ee2520 {
// Does nothing (an empty override or callback).
void FUN_140ee2520()
{
}
}   // namespace f4m_140ee2520

// @f4 0x140ee2530
namespace f4m_140ee2530 {
// Does nothing (an empty override or callback).
void FUN_140ee2530()
{
}
}   // namespace f4m_140ee2530

// @f4 0x140ee2540
namespace f4m_140ee2540 {
// Does nothing (an empty override or callback).
void FUN_140ee2540()
{
}
}   // namespace f4m_140ee2540

// @f4 0x140ee2550
namespace f4m_140ee2550 {
// Does nothing (an empty override or callback).
void FUN_140ee2550()
{
}
}   // namespace f4m_140ee2550

// @f4 0x140ee2560
namespace f4m_140ee2560 {
// Does nothing (an empty override or callback).
void FUN_140ee2560()
{
}
}   // namespace f4m_140ee2560

// @f4 0x140ee2570
namespace f4m_140ee2570 {
// Does nothing (an empty override or callback).
void FUN_140ee2570()
{
}
}   // namespace f4m_140ee2570

// @f4 0x140ee2580
namespace f4m_140ee2580 {
// Does nothing (an empty override or callback).
void FUN_140ee2580()
{
}
}   // namespace f4m_140ee2580

// @f4 0x140ee2590
namespace f4m_140ee2590 {
// Does nothing (an empty override or callback).
void FUN_140ee2590()
{
}
}   // namespace f4m_140ee2590

// @f4 0x140ee25a0
namespace f4m_140ee25a0 {
// Does nothing (an empty override or callback).
void FUN_140ee25a0()
{
}
}   // namespace f4m_140ee25a0

// @f4 0x140ee25b0
namespace f4m_140ee25b0 {
// Does nothing (an empty override or callback).
void FUN_140ee25b0()
{
}
}   // namespace f4m_140ee25b0

// @f4 0x140ee25c0
namespace f4m_140ee25c0 {
// Does nothing (an empty override or callback).
void FUN_140ee25c0()
{
}
}   // namespace f4m_140ee25c0

// @f4 0x140ee25d0
namespace f4m_140ee25d0 {
// Does nothing (an empty override or callback).
void FUN_140ee25d0()
{
}
}   // namespace f4m_140ee25d0

// @f4 0x140ee25e0
namespace f4m_140ee25e0 {
// Does nothing (an empty override or callback).
void FUN_140ee25e0()
{
}
}   // namespace f4m_140ee25e0

// @f4 0x140ee25f0
namespace f4m_140ee25f0 {
// Does nothing (an empty override or callback).
void FUN_140ee25f0()
{
}
}   // namespace f4m_140ee25f0

// @f4 0x140ee2600
namespace f4m_140ee2600 {
// Does nothing (an empty override or callback).
void FUN_140ee2600()
{
}
}   // namespace f4m_140ee2600

// @f4 0x140ee2610
namespace f4m_140ee2610 {
// Does nothing (an empty override or callback).
void FUN_140ee2610()
{
}
}   // namespace f4m_140ee2610

// @f4 0x140ee2620
namespace f4m_140ee2620 {
// Does nothing (an empty override or callback).
void FUN_140ee2620()
{
}
}   // namespace f4m_140ee2620

// @f4 0x140ee2630
namespace f4m_140ee2630 {
// Does nothing (an empty override or callback).
void FUN_140ee2630()
{
}
}   // namespace f4m_140ee2630

// @f4 0x140ee2640
namespace f4m_140ee2640 {
// Does nothing (an empty override or callback).
void FUN_140ee2640()
{
}
}   // namespace f4m_140ee2640

// @f4 0x140ee2650
namespace f4m_140ee2650 {
// Does nothing (an empty override or callback).
void FUN_140ee2650()
{
}
}   // namespace f4m_140ee2650

// @f4 0x140ee2660
namespace f4m_140ee2660 {
// Does nothing (an empty override or callback).
void FUN_140ee2660()
{
}
}   // namespace f4m_140ee2660

// @f4 0x140ee2670
namespace f4m_140ee2670 {
// Does nothing (an empty override or callback).
void FUN_140ee2670()
{
}
}   // namespace f4m_140ee2670

// @f4 0x140ee2680
namespace f4m_140ee2680 {
// Does nothing (an empty override or callback).
void FUN_140ee2680()
{
}
}   // namespace f4m_140ee2680

// @f4 0x140ee2690
namespace f4m_140ee2690 {
// Does nothing (an empty override or callback).
void FUN_140ee2690()
{
}
}   // namespace f4m_140ee2690

// @f4 0x140ee26a0
namespace f4m_140ee26a0 {
// Does nothing (an empty override or callback).
void FUN_140ee26a0()
{
}
}   // namespace f4m_140ee26a0

// @f4 0x140ee26b0
namespace f4m_140ee26b0 {
// Does nothing (an empty override or callback).
void FUN_140ee26b0()
{
}
}   // namespace f4m_140ee26b0

// @f4 0x140ee26c0
namespace f4m_140ee26c0 {
// Does nothing (an empty override or callback).
void FUN_140ee26c0()
{
}
}   // namespace f4m_140ee26c0

// @f4 0x140ee26d0
namespace f4m_140ee26d0 {
// Does nothing (an empty override or callback).
void FUN_140ee26d0()
{
}
}   // namespace f4m_140ee26d0

// @f4 0x140ee26e0
namespace f4m_140ee26e0 {
// Does nothing (an empty override or callback).
void FUN_140ee26e0()
{
}
}   // namespace f4m_140ee26e0

// @f4 0x140ee26f0
namespace f4m_140ee26f0 {
struct FUN_140ee26f0_RefObject {
    virtual void Unknown00();
    virtual void Destroy();
    volatile long refCount;
};

struct FUN_140ee26f0_Entry {
    FUN_140ee26f0_RefObject* object;
    void* extra;
};

struct FUN_140ee26f0_Array {
    FUN_140ee26f0_Entry* data;
};

// Releases the reference held by each entry in the given range.
void FUN_140ee26f0(FUN_140ee26f0_Array* array, uint32_t start, uint32_t count)
{
    FUN_140ee26f0_Entry* entry = array->data + start;
    for (uint32_t i = 0; i < count; ++i) {
        FUN_140ee26f0_RefObject* object = entry->object;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->Destroy();
        }
        ++entry;
    }
}
}   // namespace f4m_140ee26f0

// @f4 0x140ee2760
namespace f4m_140ee2760 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_140ee2760 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_140ee2760(hkRefPtrArray_140ee2760* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_140ee2760

// @f4 0x140ee2860
namespace f4m_140ee2860 {
class PlayerCharacter;

// src: RTTI (slot 246 of PlayerCharacter's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ee2860(PlayerCharacter* object)
{
}
}   // namespace f4m_140ee2860

// @f4 0x140ee2870
namespace f4m_140ee2870 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140ee2870(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140ee2870

// @f4 0x140ee28a0
namespace f4m_140ee28a0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140ee28a0(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140ee28a0

// @f4 0x140ee28d0
namespace f4m_140ee28d0 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140ee28d0(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140ee28d0

// @f4 0x140ee2900
namespace f4m_140ee2900 {
struct Entry_1427647a0 {
    char data[0x20];
};
struct Range_1427647a0 {
    Entry_1427647a0* first;
    Entry_1427647a0* last;
};
struct Object_1427647a0 {
    char pad00[4];
    uint32_t count;             // 04
    char pad08[0x18];
    Entry_1427647a0* entries;   // 20
};

// The empty range at the end of the entries (both null when there are none).
Range_1427647a0* FUN_140ee2900(Object_1427647a0* object, Range_1427647a0* range)
{
    Entry_1427647a0* entries = object->entries;
    if (entries) {
        Entry_1427647a0* end = entries + object->count;
        range->first = end;
        range->last = end;
        return range;
    }
    range->first = 0;
    range->last = 0;
    return range;
}
}   // namespace f4m_140ee2900

// @f4 0x140ee2930
namespace f4m_140ee2930 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140ee2930(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140ee2930

// @f4 0x140ee2960
namespace f4m_140ee2960 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140ee2960(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140ee2960

// @f4 0x140ee2990
namespace f4m_140ee2990 {
struct TargetObject {
    uint32_t unk_field_1;
    uint32_t field_0x04;
    uint64_t unk_field_2;
    void* field_0x10;
    uint64_t unk_field_3;
    void* field_0x20;
};

extern "C" void* FUN_140ee2990(TargetObject* this_ptr, void** out_ptr_pair) {
    void* base_ptr = this_ptr->field_0x20;

    if (base_ptr != nullptr) {
        uint32_t index = this_ptr->field_0x04;
        
        
        void* calculated_ptr = (void*)((uint8_t*)base_ptr + (uintptr_t)index * 24);
        
        out_ptr_pair[0] = calculated_ptr;
        out_ptr_pair[1] = calculated_ptr;
        return out_ptr_pair;
    }

    out_ptr_pair[0] = nullptr;
    out_ptr_pair[1] = nullptr;
    return out_ptr_pair;
}
}   // namespace f4m_140ee2990

// @f4 0x140ee29c0
namespace f4m_140ee29c0 {
struct Arr { uint8_t unknown0[4]; uint32_t index; uint8_t unknown8[0x18]; void* data; };
struct Out { void* a; void* b; };
// Resolves the indexed 24-byte record into both out slots (null when no data).
Out* FUN_140ee29c0(Arr* arr, Out* out)
{
    void* data = arr->data;
    if (data) {
        void* p = (char*)data + (size_t)arr->index * 24;
        out->a = p;
        out->b = p;
    } else {
        out->a = 0;
        out->b = 0;
    }
    return out;
}
}   // namespace f4m_140ee29c0

// @f4 0x140ee29f0
namespace f4m_140ee29f0 {
struct Object_140ee29f0
{
    void FUN_140ee29f0();

    uint8_t unk00[0x394];
    uint32_t flags; // 0x394
};

// Sets flag 0x100.
void Object_140ee29f0::FUN_140ee29f0()
{
    flags |= 0x100;
}
}   // namespace f4m_140ee29f0

// @f4 0x140ee2a00
namespace f4m_140ee2a00 {
#pragma pack(push, 4)
// A packed record: a 32-bit id followed by a 64-bit value.
struct Record140ee2a00 {
    uint32_t id;     // 00
    uint64_t value;  // 04
};
#pragma pack(pop)

// Visitor: copy the record's id and value out when there is a record.
void FUN_140ee2a00(void* context, Record140ee2a00* const* record, uint32_t* id, uint64_t* value)
{
    if (*record != NULL)
    {
        *id = (*record)->id;
        *value = (*record)->value;
    }
}
}   // namespace f4m_140ee2a00

// @f4 0x140ee2a20
namespace f4m_140ee2a20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140ee2d30(void*);

void FUN_140ee2a20(Object* apArg1)
{
    FUN_140ee2d30(&apArg1->m8);
}
}   // namespace f4m_140ee2a20

// @f4 0x140ee2a30
namespace f4m_140ee2a30 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140ee2dd0(void*);

void FUN_140ee2a30(Object* apArg1)
{
    FUN_140ee2dd0(&apArg1->m8);
}
}   // namespace f4m_140ee2a30

// @f4 0x140ee2a40
namespace f4m_140ee2a40 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140ee2e70(void*);

void FUN_140ee2a40(Object* apArg1)
{
    FUN_140ee2e70(&apArg1->m8);
}
}   // namespace f4m_140ee2a40

// @f4 0x140ee2a50
namespace f4m_140ee2a50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140ee2f10(void*);

void FUN_140ee2a50(Object* apArg1)
{
    FUN_140ee2f10(&apArg1->m8);
}
}   // namespace f4m_140ee2a50

// @f4 0x140ee2a60
namespace f4m_140ee2a60 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140ee2a60(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140ee2a60(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140ee2a60

// @f4 0x140ee2ac0
namespace f4m_140ee2ac0 {
// src: reasoned name unknown; kept as the placeholder.

struct Entry140ee2ac0
{
    uint64_t key;              // 00
    uint64_t value;            // 08
    Entry140ee2ac0* next;      // 10
};

struct Table140ee2ac0
{
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    uint64_t unk08;            // 08
    Entry140ee2ac0* sentinel;  // 10

    Entry140ee2ac0* FUN_140ee2ac0(Entry140ee2ac0* entries, uint32_t hash, const uint64_t* key);
};

// Looks up the entry whose key equals *key in the bucket chain selected by hash.
Entry140ee2ac0* Table140ee2ac0::FUN_140ee2ac0(Entry140ee2ac0* entries, uint32_t hash, const uint64_t* key)
{
    Entry140ee2ac0* result = nullptr;
    if (entries) {
        Entry140ee2ac0* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140ee2ac0

// @f4 0x140ee2b70
namespace f4m_140ee2b70 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140ee2b70(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140ee2b70(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140ee2b70

// @f4 0x140ee2bd0
namespace f4m_140ee2bd0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140ee2bd0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140ee2bd0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140ee2bd0

// @f4 0x140ee2c30
namespace f4m_140ee2c30 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140ee2c30(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140ee2c30(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140ee2c30

// @f4 0x140ee2c90
namespace f4m_140ee2c90 {
struct Cls_140ee2c90 {
    void** vtable;
    uint8_t unk08[8];
    void** buckets;
};

extern "C" bool FUN_140ee2c90(Cls_140ee2c90* self, uint32_t key, uint8_t* out)
{
    uint32_t hash = reinterpret_cast<uint32_t(*)(Cls_140ee2c90*)>(self->vtable[1])(self);
    void* node = self->buckets[hash];
    if (node != nullptr) {
        do {
            uint32_t nodeKey = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(node) + 8);
            if (reinterpret_cast<bool(*)(Cls_140ee2c90*, uint32_t, uint32_t)>(self->vtable[2])(self, key, nodeKey)) {
                *out = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(node) + 0xc);
                return true;
            }
            node = *reinterpret_cast<void**>(node);
        } while (node != nullptr);
    }
    return false;
}
}   // namespace f4m_140ee2c90

// @f4 0x140ee2d30
namespace f4m_140ee2d30 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_140ee2d30(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140ee2d30

// @f4 0x140ee2dd0
namespace f4m_140ee2dd0 {
struct TESFaction;

struct CrimeGoldStruct {
  int iViolent;
  int iNonViolent;
  int iTotalNonViolentAccumulated;
  int iTotalViolentAccumulated;
};

struct ScatterEntry {
  const TESFaction* Key;
  CrimeGoldStruct Value;
  ScatterEntry* pNext;
};

struct ScatterTable {
  char gap0;
  uint32_t uiSize;
  uint32_t uiFree;
  uint32_t uiLastFree;
  ScatterEntry* pTerminator;
  char gap18[8];
  ScatterEntry* pTable;
};

void FUN_141b10830(uint32_t* outHash, uint64_t data, uint32_t seed);

bool FUN_140ee2dd0(ScatterTable* table, const TESFaction* const* aKey, CrimeGoldStruct* aValue)
{
  uint32_t hash;
  FUN_141b10830(&hash, (uint64_t)*aKey, 0);

  ScatterEntry* pTable = table->pTable;
  ScatterEntry* found = nullptr;
  if (pTable != nullptr)
  {
    ScatterEntry* entry = &pTable[hash & (table->uiSize - 1)];
    if (entry != nullptr && entry->pNext != nullptr)
    {
      do
      {
        if (entry->Key == *aKey)
        {
          found = entry;
          break;
        }
        entry = entry->pNext;
      } while (entry != nullptr && entry != table->pTerminator);
    }
  }

  const bool result = found != nullptr;
  if (result)
    *aValue = found->Value;
  return result;
}
}   // namespace f4m_140ee2dd0

// @f4 0x140ee2e70
namespace f4m_140ee2e70 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140ee2e70
{
    uint64_t key;
    uint64_t value;
    HashEntry_140ee2e70* next;
};

struct HashMap_140ee2e70
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140ee2e70* sentinel;
    uint64_t unk18;
    HashEntry_140ee2e70* entries;
};

bool FUN_140ee2e70(HashMap_140ee2e70* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140ee2e70* found = nullptr;
    if (map->entries) {
        HashEntry_140ee2e70* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140ee2e70

// @f4 0x140ee2f10
namespace f4m_140ee2f10 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140ee2f10
{
    uint64_t key;
    uint64_t value;
    HashEntry_140ee2f10* next;
};

struct HashMap_140ee2f10
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140ee2f10* sentinel;
    uint64_t unk18;
    HashEntry_140ee2f10* entries;
};

bool FUN_140ee2f10(HashMap_140ee2f10* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140ee2f10* found = nullptr;
    if (map->entries) {
        HashEntry_140ee2f10* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140ee2f10

// @f4 0x140ee2ff0
namespace f4m_140ee2ff0 {
// src: reasoned - read qword at offset 0xc78
long long FUN_140ee2ff0(void* self)
{
    return *(long long*)((char*)self + 0xc78);
}
}   // namespace f4m_140ee2ff0
