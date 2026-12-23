// src/f4staging/f4blk_140a60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140a69020
namespace f4m_140a69020 {
extern unsigned char DAT_145a65120[];
extern void* DAT_145a64c40;
void* FUN_140a6be80(void*, void*);

void FUN_140a69020(void* apArg1)
{
    if (DAT_145a64c40 == 0)
    {
        DAT_145a64c40 = FUN_140a6be80(DAT_145a65120, apArg1);
    }
}
}   // namespace f4m_140a69020

// @f4 0x140a69050
namespace f4m_140a69050 {
extern unsigned char DAT_145a64cc0[];
extern void* DAT_145a64bf0;
void* FUN_140a6b6f0(void*, void*);

void FUN_140a69050(void* apArg1)
{
    if (DAT_145a64bf0 == 0)
    {
        DAT_145a64bf0 = FUN_140a6b6f0(DAT_145a64cc0, apArg1);
    }
}
}   // namespace f4m_140a69050

// @f4 0x140a69080
namespace f4m_140a69080 {
extern void* DAT_145a64c20;
extern char DAT_145a64f60;

void* FUN_140a6b7a0(void* owner, void* arg);

void FUN_140a69080(void* arg)
{
    if (DAT_145a64c20 == NULL) {
        DAT_145a64c20 = FUN_140a6b7a0(&DAT_145a64f60, arg);
    }
}
}   // namespace f4m_140a69080

// @f4 0x140a690b0
namespace f4m_140a690b0 {
extern unsigned char DAT_145a64e10[];
extern void* DAT_145a64c08;
void* FUN_140a6b850(void*, void*);

void FUN_140a690b0(void* apArg1)
{
    if (DAT_145a64c08 == 0)
    {
        DAT_145a64c08 = FUN_140a6b850(DAT_145a64e10, apArg1);
    }
}
}   // namespace f4m_140a690b0

// @f4 0x140a690e0
namespace f4m_140a690e0 {
extern unsigned char DAT_145a64da0[];
extern void* DAT_145a64c00;
void* FUN_140a6b900(void*, void*);

void FUN_140a690e0(void* apArg1)
{
    if (DAT_145a64c00 == 0)
    {
        DAT_145a64c00 = FUN_140a6b900(DAT_145a64da0, apArg1);
    }
}
}   // namespace f4m_140a690e0

// @f4 0x140a69110
namespace f4m_140a69110 {
extern unsigned char DAT_145a64d30[];
extern void* DAT_145a64bf8;
void* FUN_140a6b9b0(void*, void*);

void FUN_140a69110(void* apArg1)
{
    if (DAT_145a64bf8 == 0)
    {
        DAT_145a64bf8 = FUN_140a6b9b0(DAT_145a64d30, apArg1);
    }
}
}   // namespace f4m_140a69110

// @f4 0x140a69140
namespace f4m_140a69140 {
extern unsigned char DAT_145a64e80[];
extern void* DAT_145a64c10;
void* FUN_140a6ba60(void*, void*);

void FUN_140a69140(void* apArg1)
{
    if (DAT_145a64c10 == 0)
    {
        DAT_145a64c10 = FUN_140a6ba60(DAT_145a64e80, apArg1);
    }
}
}   // namespace f4m_140a69140

// @f4 0x140a69170
namespace f4m_140a69170 {
extern unsigned char DAT_145a64ef0[];
extern void* DAT_145a64c18;
void* FUN_140a6bb10(void*, void*);

void FUN_140a69170(void* apArg1)
{
    if (DAT_145a64c18 == 0)
    {
        DAT_145a64c18 = FUN_140a6bb10(DAT_145a64ef0, apArg1);
    }
}
}   // namespace f4m_140a69170

// @f4 0x140a691a0
namespace f4m_140a691a0 {
extern unsigned char DAT_145a64c50[];
extern void* DAT_145a64be8;
void* FUN_140a6bbc0(void*, void*);

void FUN_140a691a0(void* apArg1)
{
    if (DAT_145a64be8 == 0)
    {
        DAT_145a64be8 = FUN_140a6bbc0(DAT_145a64c50, apArg1);
    }
}
}   // namespace f4m_140a691a0

// @f4 0x140a691d0
namespace f4m_140a691d0 {
extern unsigned char DAT_145a650b0[];
extern void* DAT_145a64c38;
void* FUN_140a6bc70(void*, void*);

void FUN_140a691d0(void* apArg1)
{
    if (DAT_145a64c38 == 0)
    {
        DAT_145a64c38 = FUN_140a6bc70(DAT_145a650b0, apArg1);
    }
}
}   // namespace f4m_140a691d0

// @f4 0x140a69200
namespace f4m_140a69200 {
extern unsigned char DAT_145a65040[];
extern void* DAT_145a64c30;
void* FUN_140a6bd20(void*, void*);

void FUN_140a69200(void* apArg1)
{
    if (DAT_145a64c30 == 0)
    {
        DAT_145a64c30 = FUN_140a6bd20(DAT_145a65040, apArg1);
    }
}
}   // namespace f4m_140a69200

// @f4 0x140a69230
namespace f4m_140a69230 {
extern unsigned char DAT_145a64fd0[];
extern void* DAT_145a64c28;
void* FUN_140a6bdd0(void*, void*);

void FUN_140a69230(void* apArg1)
{
    if (DAT_145a64c28 == 0)
    {
        DAT_145a64c28 = FUN_140a6bdd0(DAT_145a64fd0, apArg1);
    }
}
}   // namespace f4m_140a69230

// @f4 0x140a69260
namespace f4m_140a69260 {
extern unsigned char DAT_145a65120[];
extern void* DAT_145a64c40;
void* FUN_140a6be80(void*, void*);

void FUN_140a69260(void* apArg1)
{
    if (DAT_145a64c40 == 0)
    {
        DAT_145a64c40 = FUN_140a6be80(DAT_145a65120, apArg1);
    }
}
}   // namespace f4m_140a69260

// @f4 0x140a69290
namespace f4m_140a69290 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69290(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69290

// @f4 0x140a692f0
namespace f4m_140a692f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a692f0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a692f0

// @f4 0x140a69350
namespace f4m_140a69350 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69350(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69350

// @f4 0x140a693b0
namespace f4m_140a693b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a693b0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a693b0

// @f4 0x140a69410
namespace f4m_140a69410 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69410(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69410

// @f4 0x140a69470
namespace f4m_140a69470 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69470(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69470

// @f4 0x140a694d0
namespace f4m_140a694d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a694d0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a694d0

// @f4 0x140a69530
namespace f4m_140a69530 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69530(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69530

// @f4 0x140a69590
namespace f4m_140a69590 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69590(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69590

// @f4 0x140a695f0
namespace f4m_140a695f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a695f0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a695f0

// @f4 0x140a69650
namespace f4m_140a69650 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69650(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69650

// @f4 0x140a696b0
namespace f4m_140a696b0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a696b0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a696b0

// @f4 0x140a69710
namespace f4m_140a69710 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69710(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69710

// @f4 0x140a69770
namespace f4m_140a69770 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69770(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69770

// @f4 0x140a697d0
namespace f4m_140a697d0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a697d0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a697d0

// @f4 0x140a69830
namespace f4m_140a69830 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69830(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69830

// @f4 0x140a69890
namespace f4m_140a69890 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69890(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69890

// @f4 0x140a698f0
namespace f4m_140a698f0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a698f0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a698f0

// @f4 0x140a69950
namespace f4m_140a69950 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a69950(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a69950

// @f4 0x140a699b0
namespace f4m_140a699b0 {
struct SearchArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

bool FUN_140a699b0(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_140a699b0

// @f4 0x140a69a10
namespace f4m_140a69a10 {
struct BSTEventSinkHUDTutorialTextEvent;  // BSTEventSink<HUDTutorialTextEvent>

// BSTArray<BSTEventSink<HUDTutorialTextEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDTutorialTextEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDTutorialTextEvent>*, BSTEventSink<HUDTutorialTextEvent>*>: tells whether two items are the same.
struct BSTEventSinkHUDTutorialTextEventEqualFunctor {
    bool operator()(const BSTEventSinkHUDTutorialTextEvent* a, const BSTEventSinkHUDTutorialTextEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDTutorialTextEventPtrArray& array, BSTEventSinkHUDTutorialTextEvent*& key, BSTEventSinkHUDTutorialTextEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkHUDTutorialTextEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a69a10

// @f4 0x140a69a70
namespace f4m_140a69a70 {
// A BSTArray of pointers: the heap block, then the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Whether the array holds the given pointer.
bool FUN_140a69a70(PointerArray* array, void* const& item)
{
    uint32_t index = 0xFFFFFFFF;
    uint32_t count = array->size;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->data)[i] == item) {
            index = i;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_140a69a70

// @f4 0x140a69ad0
namespace f4m_140a69ad0 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingExperienceEvent>*, BSTEventSink<ShowingExperienceEvent>*>: tells whether two items are the same.
struct BSTEventSinkShowingExperienceEventEqualFunctor {
    bool operator()(const BSTEventSinkShowingExperienceEvent* a, const BSTEventSinkShowingExperienceEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingExperienceEventPtrArray& array, BSTEventSinkShowingExperienceEvent*& key, BSTEventSinkShowingExperienceEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkShowingExperienceEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a69ad0

// @f4 0x140a69b30
namespace f4m_140a69b30 {
struct BSTEventSinkShowingExperienceEvent;  // BSTEventSink<ShowingExperienceEvent>

// BSTArray<BSTEventSink<ShowingExperienceEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingExperienceEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingExperienceEventPtrArray& array, BSTEventSinkShowingExperienceEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingExperienceEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140a69b30

// @f4 0x140a69b90
namespace f4m_140a69b90 {
struct Manager140a69b90 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69b90 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69b90* DAT_145a64c20;
extern Source140a69b90* DAT_1458cec18;
extern char DAT_145a64f60[];
Manager140a69b90* FUN_140a6b7a0(void* storage, void* source);
void FUN_140a712f0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a69b90(void* item)
{
    Manager140a69b90* manager = DAT_145a64c20;
    if (manager == NULL)
    {
        manager = FUN_140a6b7a0(DAT_145a64f60, DAT_1458cec18->data);
        DAT_145a64c20 = manager;
    }
    FUN_140a712f0(manager->items, item);
}
}   // namespace f4m_140a69b90

// @f4 0x140a69be0
namespace f4m_140a69be0 {
struct Event;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    void* dispatch;
    void* owner;
    EventSource source;
};

extern EventRegistry* DAT_145a61110;
extern EventRegistry* DAT_1458cec18;
extern EventRegistry DAT_145a61120;

EventRegistry* FUN_140a2f380(EventRegistry* storage, EventSource* parent);
void FUN_140a715f0(EventSource* source, Event* sink);

void FUN_140a69be0(Event* sink)
{
    EventRegistry* registry = DAT_145a61110;
    if (!registry)
    {
        registry = FUN_140a2f380(&DAT_145a61120, &DAT_1458cec18->source);
        DAT_145a61110 = registry;
    }

    return FUN_140a715f0(&registry->source, sink);
}
}   // namespace f4m_140a69be0

// @f4 0x140a69c30
namespace f4m_140a69c30 {
struct Manager140a69c30 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69c30 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69c30* DAT_145a64c38;
extern Source140a69c30* DAT_1458cec18;
extern char DAT_145a650b0[];
Manager140a69c30* FUN_140a6bc70(void* storage, void* source);
void FUN_140a718f0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a69c30(void* item)
{
    Manager140a69c30* manager = DAT_145a64c38;
    if (manager == NULL)
    {
        manager = FUN_140a6bc70(DAT_145a650b0, DAT_1458cec18->data);
        DAT_145a64c38 = manager;
    }
    FUN_140a718f0(manager->items, item);
}
}   // namespace f4m_140a69c30

// @f4 0x140a69c80
namespace f4m_140a69c80 {
struct Manager140a69c80 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69c80 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69c80* DAT_145a64c30;
extern Source140a69c80* DAT_1458cec18;
extern char DAT_145a65040[];
Manager140a69c80* FUN_140a6bd20(void* storage, void* source);
void FUN_140a71bf0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a69c80(void* item)
{
    Manager140a69c80* manager = DAT_145a64c30;
    if (manager == NULL)
    {
        manager = FUN_140a6bd20(DAT_145a65040, DAT_1458cec18->data);
        DAT_145a64c30 = manager;
    }
    FUN_140a71bf0(manager->items, item);
}
}   // namespace f4m_140a69c80

// @f4 0x140a69cd0
namespace f4m_140a69cd0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b80;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61d10;
Owner* FUN_140a41530(Pool* pool, Part* part);
void FUN_140a71ef0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a69cd0(Item* item)
{
    if (!DAT_145a61b80)
        DAT_145a61b80 = FUN_140a41530(&DAT_145a61d10, &DAT_1458cec18->part);
    FUN_140a71ef0(&DAT_145a61b80->part, item);
}
}   // namespace f4m_140a69cd0

// @f4 0x140a69d20
namespace f4m_140a69d20 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64c28;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a64fd0;
Owner* FUN_140a6bdd0(Pool* pool, Part* part);
void FUN_140a721f0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a69d20(Item* item)
{
    if (!DAT_145a64c28)
        DAT_145a64c28 = FUN_140a6bdd0(&DAT_145a64fd0, &DAT_1458cec18->part);
    FUN_140a721f0(&DAT_145a64c28->part, item);
}
}   // namespace f4m_140a69d20

// @f4 0x140a69d70
namespace f4m_140a69d70 {
struct Manager140a69d70 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69d70 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69d70* DAT_145a64c40;
extern Source140a69d70* DAT_1458cec18;
extern char DAT_145a65120[];
Manager140a69d70* FUN_140a6be80(void* storage, void* source);
void FUN_140a724f0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a69d70(void* item)
{
    Manager140a69d70* manager = DAT_145a64c40;
    if (manager == NULL)
    {
        manager = FUN_140a6be80(DAT_145a65120, DAT_1458cec18->data);
        DAT_145a64c40 = manager;
    }
    FUN_140a724f0(manager->items, item);
}
}   // namespace f4m_140a69d70

// @f4 0x140a69f00
namespace f4m_140a69f00 {
// The engine's global event source and the sinks registered with it. The
// shared headers do not model the event classes yet, so they stay opaque here.
struct BSTEventSinkBase;
struct BSTEventSourceBase;

extern BSTEventSourceBase* DAT_145a61b88;
extern char DAT_145a61d80;
extern char* DAT_1458cec18;

extern BSTEventSourceBase* FUN_140a411c0(void* storage, char* owner);
extern void FUN_140a73df0(char* source, BSTEventSinkBase* sink);

// Registers a sink with the global event source, creating the source from its
// static buffer on first use.
void FUN_140a69f00(BSTEventSinkBase* sink) {
    BSTEventSourceBase* source = DAT_145a61b88;
    if (!source) {
        source = FUN_140a411c0(&DAT_145a61d80, DAT_1458cec18 + 0x10);
        DAT_145a61b88 = source;
    }
    return FUN_140a73df0((char*)source + 0x10, sink);
}
}   // namespace f4m_140a69f00

// @f4 0x140a69fa0
namespace f4m_140a69fa0 {
struct Manager140a69fa0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a69fa0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a69fa0* DAT_145a64c10;
extern Source140a69fa0* DAT_1458cec18;
extern char DAT_145a64e80[];
Manager140a69fa0* FUN_140a6ba60(void* storage, void* source);
void FUN_140a74150(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a69fa0(void* item)
{
    Manager140a69fa0* manager = DAT_145a64c10;
    if (manager == NULL)
    {
        manager = FUN_140a6ba60(DAT_145a64e80, DAT_1458cec18->data);
        DAT_145a64c10 = manager;
    }
    FUN_140a74150(manager->items, item);
}
}   // namespace f4m_140a69fa0
