// src/f4staging/f4blk_1401d0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1401df080
namespace f4m_1401df080 {
// FUN_1401df080: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to FUN_1401df940
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** FUN_1401d2d00(Grid* grid, uint32_t column, uint32_t row);
uint32_t FUN_1401df940(Visitor* visitor, Occupant* occupant);

uint32_t FUN_1401df080(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *FUN_1401d2d00(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = FUN_1401df940(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401df080

// @f4 0x1401df130
namespace f4m_1401df130 {
// FUN_1401df130: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to FUN_1401dfa20
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.

struct Occupant
{
    uint8_t unknown000[0x44];
    uint8_t kind;
};

struct Grid
{
    uint8_t unknown000[0x10];
    uint32_t dimension;
};

class Visitor;

Occupant** FUN_1401d2d00(Grid* grid, uint32_t column, uint32_t row);
uint32_t FUN_1401dfa20(Visitor* visitor, Occupant* occupant);

uint32_t FUN_1401df130(Grid* grid, Visitor* visitor, Occupant* start)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->dimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->dimension && result == 1; ++row)
        {
            Occupant* occupant = *FUN_1401d2d00(grid, column, row);
            if (occupant && occupant->kind == 8)
            {
                if (start)
                {
                    if (start != occupant)
                        continue;
                    start = 0;
                }
                result = FUN_1401dfa20(visitor, occupant);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401df130

// @f4 0x1401df1e0
namespace f4m_1401df1e0 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 FUN_1401df080(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 FUN_1401df940(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 FUN_1401df1e0(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* DAT_145aa4288;
TESObjectCELL_140cf5760* FUN_1400f5350(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::FUN_1401df1e0(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = FUN_1401df940(arFunc, cell);
    else
    {
        result = FUN_1401df080(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350(this);
            if (cell && cell->IsAttached())
                result = FUN_1401df940(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401df1e0

// @f4 0x1401df270
namespace f4m_1401df270 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult_140cf5760 { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda_140cf5760
{
    char data[8];
};

class TESObjectCELL_140cf5760
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == 8; }
};

class GridCellArray_140cf5760;
BSContainer::ForEachResult_140cf5760 FUN_1401df130(GridCellArray_140cf5760* apGrid, const LoadedCellLambda_140cf5760& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult_140cf5760 FUN_1401dfa20(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apCell);   // lambda operator()

class TES_140cf5760
{
public:
    BSContainer::ForEachResult_140cf5760 FUN_1401df270(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const;

    char pad00[0x18];
    GridCellArray_140cf5760* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL_140cf5760* pInteriorCell;
};

extern TES_140cf5760* DAT_145aa4288;
TESObjectCELL_140cf5760* FUN_1400f5350(const TES_140cf5760* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult_140cf5760 TES_140cf5760::FUN_1401df270(const LoadedCellLambda_140cf5760& arFunc, TESObjectCELL_140cf5760* apStartCell) const
{
    BSContainer::ForEachResult_140cf5760 result;
    TESObjectCELL_140cf5760* cell = DAT_145aa4288->pInteriorCell;
    if (cell)
        result = FUN_1401dfa20(arFunc, cell);
    else
    {
        result = FUN_1401df130(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = FUN_1400f5350(this);
            if (cell && cell->IsAttached())
                result = FUN_1401dfa20(arFunc, cell);
        }
    }
    return result;
}
}   // namespace f4m_1401df270

// @f4 0x1401df300
namespace f4m_1401df300 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1401ded50(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1401dee40(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1401df300(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1401ded50(list, key, 0, last);
            if (found != 0) {
                FUN_1401dee40(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1401dee40(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1401df300

// @f4 0x1401df380
namespace f4m_1401df380 {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* count);
bool FUN_141b10d50(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* FUN_1401df380(PointerEntryArray* array, uint32_t capacity)
{
    FUN_141b10fd0(array);
    FUN_141b10d00(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    FUN_141b10d50(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace f4m_1401df380

// @f4 0x1401df3e0
namespace f4m_1401df3e0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_1401df3e0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_1401df3e0

// @f4 0x1401df450
namespace f4m_1401df450 {
extern uint64_t DAT_145aa4288;
uint64_t FUN_1400f7a80(uint64_t);

uint64_t * FUN_1401df450(uint64_t *argument1,uint64_t argument2)

{
  int64_t value1;
  
  *argument1 = argument2;
  *(uint8_t *)(argument1 + 1) = 1;
  value1 = FUN_1400f7a80((uint64_t)(DAT_145aa4288));
  if (value1 != 0) {
    value1 = FUN_1400f7a80((uint64_t)(DAT_145aa4288));
    if ((*(uint8_t *)(value1 + 0x88) & 0x40) != 0) {
      *(uint8_t *)(argument1 + 1) = 0;
      return argument1;
    }
  }
  *(uint8_t *)(argument1 + 1) = 1;
  return argument1;
}
}   // namespace f4m_1401df450

// @f4 0x1401df570
namespace f4m_1401df570 {
struct SourceObject
{
    long refCount;
    uint8_t unknown00C[0xFC];
    uint8_t flagState;

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168(uint8_t flag);
};

struct TargetObject
{
    uint8_t unknown000;
    uint8_t unknown001[7];
    SourceObject* unknown008;
};

TargetObject* FUN_1401df570(TargetObject* object, SourceObject* source, uint8_t flag)
{
    object->unknown008 = source;
    if (source != NULL)
        _InterlockedIncrement(&source->refCount);
    object->unknown000 = source->flagState & 1;
    source->unknown168(flag);
    return object;
}
}   // namespace f4m_1401df570

// @f4 0x1401df5e0
namespace f4m_1401df5e0 {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_1401df5e0(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_1401df5e0

// @f4 0x1401df780
namespace f4m_1401df780 {
typedef uint64_t (*MemberCallback1401df780_17)(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1401df780_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface1401df780_37 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1401df780(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value131);
    const uint8_t value201 = *reinterpret_cast<const uint8_t*>(arg1);
    (*reinterpret_cast<const MemberCallback1401df780_17*>(value171 + 0x168))(value131, static_cast<uint32_t>(value201));
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value291 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
        const uint32_t atomicValue461 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
        if (!(atomicValue461 != 0)) {
            const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value291);
            reinterpret_cast<DispatchInterface1401df780_37*>(value291)->Invoke();
        }
    }
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value581 == 0)) {
        const uint32_t atomicValue671 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value581)->value));
        if (!(atomicValue671 != 0)) {
            const uint64_t value731 = *reinterpret_cast<const uint64_t*>(value581);
            reinterpret_cast<DispatchInterface1401df780_4c*>(value581)->Invoke();
        }
    }
}
}   // namespace f4m_1401df780

// @f4 0x1401df7f0
namespace f4m_1401df7f0 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_1401df7f0(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1401df7f0

// @f4 0x1401df830
namespace f4m_1401df830 {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x8];
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* FUN_1401df830(RefPointerSlot* self, RefObject* source)
{
    RefObject* previous = self->pointer;
    if (source != previous)
    {
        if (source != NULL)
            _InterlockedIncrement(&source->refCount);
        self->pointer = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace f4m_1401df830

// @f4 0x1401df870
namespace f4m_1401df870 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1401df870(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401df870

// @f4 0x1401df8b0
namespace f4m_1401df8b0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_1401df8b0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_1401df8b0

// @f4 0x1401df900
namespace f4m_1401df900 {
void *FUN_1401df900(void **self)
{
    return *self;
}
}   // namespace f4m_1401df900

// @f4 0x1401df910
namespace f4m_1401df910 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df910 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1401df910(Owner_1401df910* p) { return p->value; }
}   // namespace f4m_1401df910

// @f4 0x1401df920
namespace f4m_1401df920 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df920 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1401df920(Owner_1401df920* p) { return p->value; }
}   // namespace f4m_1401df920

// @f4 0x1401df930
namespace f4m_1401df930 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401df930 {
    uint64_t value;
};

// Reads the value through argument 1.
uint64_t FUN_1401df930(Owner_1401df930* p) { return p->value; }
}   // namespace f4m_1401df930

// @f4 0x1401df940
namespace f4m_1401df940 {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class NiCamera;

// src: PC_PDB_2019 (NiAVObject, reduced)
class NiAVObject
{
public:
    virtual ~NiAVObject();

    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    // vtable slots 1..44 are not used here
    virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30();
    virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40();
    virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void SetAppCulled(bool abAppCulled);   // 45

    char unk08[0x108 - 0x08];
    unsigned long long uiFlags;   // 108
};

// src: PC_PDB_2019 (NiNode, reduced: its child array)
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int uiIndex) const
    {
        if (uiIndex < usSize)
            return ppChildren[uiIndex];
        return 0;
    }

    char unk110[0x128 - 0x110];
    NiAVObject** ppChildren;   // 128
    unsigned short usMaxSize;  // 130
    unsigned short usSize;     // 132
};

// src: PC_PDB_2019 (BSCullingProcess, reduced)
class BSCullingProcess
{
public:
    char unk000[0x1f8];
    NiCamera* pCamera;   // 1f8
};

// src: PC_PDB_2019 (BSShaderUtil)
class BSShaderUtil
{
public:
    static void AccumulateScene(NiCamera* apCamera, NiAVObject* apScene, BSCullingProcess& arCuller, bool abFlag);
};

// src: PC_PDB_2019 (TESObjectCELL, reduced)
class TESObjectCELL
{
public:
    NiNode* Get3D() const;
};

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::AccumulateSceneFunctor, Shared/misc/LocalMap.cpp)
struct AccumulateSceneFunctor
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const;

    BSCullingProcess* pCuller;   // 00
    bool bIncludeNode2;          // 08
};

// src: PC_PDB_2019 0x1401df940
BSContainer::ForEachResult AccumulateSceneFunctor::operator()(TESObjectCELL& arCell) const
{
    unsigned int renderNodes[4] = { 2, 3, 6, 7 };
    for (unsigned int i = 0; i < 4; ++i) {
        unsigned int uiNode = renderNodes[i];
        if (uiNode == 2 && !bIncludeNode2)
            continue;
        NiNode* pRoot = arCell.Get3D();
        if (!pRoot)
            continue;
        NiAVObject* pChild = pRoot->GetAt(uiNode);
        if (!pChild)
            continue;
        bool bAppCulled = pChild->GetAppCulled();
        pChild->SetAppCulled(false);
        BSShaderUtil::AccumulateScene(pCuller->pCamera, pChild, *pCuller, false);
        pChild->SetAppCulled(bAppCulled);
    }
    return BSContainer::kContinue;
}
}
}   // namespace f4m_1401df940
