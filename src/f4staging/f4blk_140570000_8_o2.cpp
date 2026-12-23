// src/f4staging/f4blk_140570000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140578130
namespace f4m_140578130 {
struct ReferenceArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t size;
};

uint32_t FUN_140578130(const ReferenceArray* references, void* const& target, uint32_t first)
{
    const uint32_t missing = uint32_t(-1);
    uint32_t result = missing;
    const uint32_t count = references->size;
    for (uint32_t index = first; index < count && result == missing; ++index)
    {
        if (references->entries[index] == target)
        {
            result = index;
        }
    }
    return result;
}
}   // namespace f4m_140578130

// @f4 0x140578180
namespace f4m_140578180 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140578180(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140578180

// @f4 0x1405781d0
namespace f4m_1405781d0 {
int32_t FUN_1405781d0(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1405781d0

// @f4 0x140578220
namespace f4m_140578220 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140578220(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140578220

// @f4 0x140578270
namespace f4m_140578270 {
int32_t FUN_140578270(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_140578270

// @f4 0x1405782c0
namespace f4m_1405782c0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405782c0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405782c0

// @f4 0x140578310
namespace f4m_140578310 {
struct Arr_140578310
{
    void** elems;             // 0x00
    unsigned long long pad;   // 0x08
    unsigned int count;       // 0x10
};

// src: PDB 1.10.155
bool FUN_140578310(Arr_140578310* self, void** item)
{
    unsigned int count = self->count;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i)
    {
        if (self->elems[i] == *item)
            found = (int)i;
    }
    return found != -1;
}
}   // namespace f4m_140578310

// @f4 0x140578370
namespace f4m_140578370 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140578370(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140578370

// @f4 0x1405783d0
namespace f4m_1405783d0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1405783d0Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class TESQuest;
class TESQuestTarget;
struct ConditionCheckParams;

// A BSTArray of quest targets.  src: PC_PDB_2019 (BSTArray<TESQuestTarget*, BSScrapArrayAllocator>)
class Unknown1405783d0Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown1405783d0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<TESQuestTarget**>(pBuffer) + index) TESQuestTarget*(item);
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(pBuffer, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// A target of a quest objective.  src: PC_PDB_2019 (layout)
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apParams, bool abForce);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetA;
};

// Keeps a list of the targets that currently have references (TargetListUpdater, a functor in the game's code).
struct Unknown1405783d0Updater {
    void operator()(TESQuestTarget* apTarget) const
    {
        uint32_t index = pList->GetItemIndex(apTarget);
        apTarget->UpdateTargetArray(*pQuest, pParams, bForce);
        if (apTarget->TargetA.size) {
            if (index == (uint32_t)-1) {
                pList->Add(apTarget);
            }
        } else if (index != (uint32_t)-1) {
            pList->RemoveFast(index);
        }
    }

    Unknown1405783d0Array* pList;
    const TESQuest* pQuest;
    ConditionCheckParams* pParams;
    bool bForce;
};

// An objective of a quest.  src: PC_PDB_2019 (layout)
class BGSQuestObjective {
public:
    // BGSQuestObjective::VisitTargets<TargetListUpdater<TESQuestTarget*, BSScrapArrayAllocator>>.  src: PC_PDB_2019 0x1405783d0
    void FUN_1405783d0(Unknown1405783d0Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// Calls the functor on every target of the objective.
void BGSQuestObjective::FUN_1405783d0(Unknown1405783d0Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
    }
}
}   // namespace f4m_1405783d0

// @f4 0x140578520
namespace f4m_140578520 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];


// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140578520Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESQuest;
class TESQuestTarget;
struct ConditionCheckParams;

// A BSTArray of quest targets.  src: PC_PDB_2019 (BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>)
class Unknown140578520Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown140578520Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuestTarget*));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (static_cast<TESQuestTarget**>(data) + index) TESQuestTarget*(item);
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// A target of a quest objective.  src: PC_PDB_2019 (layout)
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& arQuest, ConditionCheckParams* apParams, bool abForce);

    uint8_t cFlags;
    void* objConditions;
    uint32_t uiTargetAlias;
    void* pKeyword;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetA;
};

// Keeps a list of the targets that currently have references (TargetListUpdater, a functor in the game's code).
struct Unknown140578520Updater {
    void operator()(TESQuestTarget* apTarget) const
    {
        uint32_t index = pList->GetItemIndex(apTarget);
        apTarget->UpdateTargetArray(*pQuest, pParams, bForce);
        if (apTarget->TargetA.size) {
            if (index == (uint32_t)-1) {
                pList->Add(apTarget);
            }
        } else if (index != (uint32_t)-1) {
            pList->RemoveFast(index);
        }
    }

    Unknown140578520Array* pList;
    const TESQuest* pQuest;
    ConditionCheckParams* pParams;
    bool bForce;
};

// An objective of a quest.  src: PC_PDB_2019 (layout)
class BGSQuestObjective {
public:
    // BGSQuestObjective::VisitTargets<TargetListUpdater<TESQuestTarget*, BSTArrayHeapAllocator>>.  src: PC_PDB_2019 0x140578520
    void FUN_140578520(Unknown140578520Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// Calls the functor on every target of the objective.
void BGSQuestObjective::FUN_140578520(Unknown140578520Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
    }
}
}   // namespace f4m_140578520

// @f4 0x140578670
namespace f4m_140578670 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140578670(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140578670

// @f4 0x1405786b0
namespace f4m_1405786b0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1405786B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1405786B0();
};

// Starts unlocked with empty lists.
LockedLists1405786B0::LockedLists1405786B0() : flag(false)
{
}
}   // namespace f4m_1405786b0

// @f4 0x140578720
namespace f4m_140578720 {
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

void* FUN_140578720(void* apArg1)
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
}   // namespace f4m_140578720

// @f4 0x1405787e0
namespace f4m_1405787e0 {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405787e0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkObjectiveState_EventPtrArray::FUN_1405787e0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405787e0

// @f4 0x140578820
namespace f4m_140578820 {
struct TESQuestTarget;  // TESQuestTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140578820();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestTargetPtrArray::FUN_140578820()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140578820

// @f4 0x140578880
namespace f4m_140578880 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_140578880();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_140578880()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140578880

// @f4 0x140578920
namespace f4m_140578920 {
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
void FUN_140578920(ObjectArena* arena)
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
}   // namespace f4m_140578920

// @f4 0x140578b40
namespace f4m_140578b40 {
class TESQuest {};
struct ConditionCheckParams {};
struct BGSKeyword {};
struct TESCondition {};
struct REF_DATA {};

namespace BSContainer {
enum ForEachResult {
    kContinue = 1,
    kStop = 0
};
}

class BSScrapArrayAllocator {};

class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& aQuest, ConditionCheckParams* apParams, bool aBool);

    unsigned char cFlags;
    unsigned char pad0[7];
    TESCondition objConditions;
    unsigned int uiTargetAlias;
    unsigned char pad1[4];
    BGSKeyword* pKeyword;
    unsigned char pad2[16];
    unsigned int refDataCount;
};

// A BSTArray with the scrap allocator: the allocator object leads, then the
// element buffer, its capacity, and the shared array base.
struct TargetArray {
    BSScrapArrayAllocator allocator;
    TESQuestTarget** data;
    uint32_t capacity;
    uint32_t reserved;
    BSTArrayBase base;
};

namespace {
template <class T, class Allocator>
struct TargetListUpdater {
    TargetArray* targets;
    const TESQuest& quest;
    ConditionCheckParams* params;
    bool flag;
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};
BSContainer::ForEachResult TargetListUpdater<TESQuestTarget*, BSScrapArrayAllocator>::operator()(
    TESQuestTarget* apTarget)  // src: PC_PDB_2019 0x140578b40
{

    uint32_t index = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < this->targets->base.size && index == 0xFFFFFFFFu; ++i) {
        if (this->targets->data[i] == apTarget)
            index = i;
    }

    apTarget->UpdateTargetArray(this->quest, this->params, this->flag);

    if (apTarget->refDataCount != 0) {
        if (index != 0xFFFFFFFFu)
            return BSContainer::kContinue;
        TargetArray* arr = this->targets;
        uint32_t newIndex = arr->base.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arr->allocator), arr->capacity, 8u);
        if (newIndex != 0xFFFFFFFFu) {
            TESQuestTarget** slot = arr->data + newIndex;
            if (slot) {
                *slot = apTarget;
                return BSContainer::kContinue;
            }
            return BSContainer::kContinue;
        }
        return BSContainer::kContinue;
    }
    if (index != 0xFFFFFFFFu) {
        TargetArray* arr = this->targets;
        uint32_t backCount = 1u;
        uint32_t remaining = arr->base.size - index - 1u;
        if (remaining < backCount)
            backCount = remaining;
        arr->base.MoveItems(arr->data, index, arr->base.size - backCount, backCount, 8u);
        --arr->base.size;
    }
    return BSContainer::kContinue;
}
}  // namespace
}   // namespace f4m_140578b40

// @f4 0x140578c60
namespace f4m_140578c60 {
// An item the visitor sorts: its count at +0x30.
struct C8C60Item {
    char unk00[0x30];   // 00
    uint32_t count;     // 30
};

// The list of items with a count.
struct C8C60List {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase items;                // 10
};

// What the visitor captures.
struct C8C60Capture {
    C8C60List* list;    // 00
    void* unk08;        // 08
    void* unk10;        // 10
    bool unk18;         // 18
};

void FUN_1405fb0b0(C8C60Item* item, void* unk1, void* unk2, bool unk3);  // updates the item

// src: reasoned name (a visitor keeping a list of counted items; the real name is not known yet).
// Updates the item, then keeps the list in step: an item with a count is added when missing, one without is
// removed (the last item takes its place). Always returns 1.
uint32_t FUN_140578c60(C8C60Capture* capture, C8C60Item* item)
{
    C8C60List* list = capture->list;
    const uint32_t size = list->items.size;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<C8C60Item**>(list->allocator.data)[i] == item) {
            index = i;
        }
    }
    FUN_1405fb0b0(item, capture->unk08, capture->unk10, capture->unk18);
    if (item->count) {
        if (index == 0xFFFFFFFF) {
            C8C60List* target = capture->list;
            const uint32_t slot = target->items.AddUninitialized(
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&target->allocator), target->allocator.capacity,
                sizeof(C8C60Item*));
            if (slot != 0xFFFFFFFF) {
                new (&static_cast<C8C60Item**>(target->allocator.data)[slot]) C8C60Item*(item);
            }
        }
    } else if (index != 0xFFFFFFFF) {
        C8C60List* target = capture->list;
        const uint32_t last = target->items.size;
        const uint32_t after = last - index - 1;
        const uint32_t moved = after < 1 ? after : 1;
        target->items.MoveItems(target->allocator.data, index, last - moved, moved, sizeof(C8C60Item*));
        --target->items.size;
    }
    return 1;
}
}   // namespace f4m_140578c60

// @f4 0x140578d80
namespace f4m_140578d80 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1405fad80(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_140578d80(void* object, uint32_t flags)
{
    FUN_1405fad80(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140578d80

// @f4 0x140578de0
namespace f4m_140578de0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140578de0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140578de0

// @f4 0x140578e40
namespace f4m_140578e40 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_140578e40(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_140578e40

// @f4 0x140578ea0
namespace f4m_140578ea0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140578ea0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140578ea0

// @f4 0x140578f00
namespace f4m_140578f00 {
struct BSTEventSinkObjectiveState_Event;  // BSTEventSink<ObjectiveState::Event>

// BSTArray<BSTEventSink<ObjectiveState::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectiveState_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkObjectiveState_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkObjectiveState_Event*));
}
}   // namespace f4m_140578f00

// @f4 0x140578f40
namespace f4m_140578f40 {
struct TESQuestTarget;  // TESQuestTarget
class ScrapHeap;

// BSTArray<TESQuestTarget*, BSScrapArrayAllocator>
struct TESQuestTargetPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTargetPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget*));
}
}   // namespace f4m_140578f40

// @f4 0x140578f80
namespace f4m_140578f80 {
struct TESQuestTarget;  // TESQuestTarget

// BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>
struct TESQuestTargetPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTargetPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget*));
}
}   // namespace f4m_140578f80

// @f4 0x140578fc0
namespace f4m_140578fc0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_140578fc0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140578fc0
