// src/f4staging/f4blk_1407f0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1407fb190
namespace f4m_1407fb190 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct SavedContext
{
    uint32_t value;
};

struct VisitedObject
{
    uint8_t unk000[0xf4];
    uint16_t flags;

    bool IsFlagged() const { return (flags >> 15) & 1; }
    void FUN_1405d6d10(void* target);
};

struct ObjectVisitor
{
    void* target;

    int FUN_1407fb190(VisitedObject* object);
};

int ObjectVisitor::FUN_1407fb190(VisitedObject* object)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x72;
    if (object && object->IsFlagged())
        object->FUN_1405d6d10(target);
    DAT_146a8c9c0 = saved.value;
    return 1;
}
}   // namespace f4m_1407fb190

// @f4 0x1407fb200
namespace f4m_1407fb200 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_1407fb200: notify the optional object, then report success.
int FUN_1407fb200(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_1407fb200

// @f4 0x1407fb230
namespace f4m_1407fb230 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1407fb230(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1407fb230

// @f4 0x1407fb280
namespace f4m_1407fb280 {
extern "C" void FUN_1407fada0(void* a, void* b);

extern "C" int FUN_1407fb280(void** self, void** a2, uint8_t* out)
{
    uint8_t* obj = static_cast<uint8_t*>(*a2);
    uint8_t flag = static_cast<uint8_t>((~obj[0xF4]) & 1);
    *out = flag;
    if (flag != 0) {
        FUN_1407fada0(*self, *a2);
        uint8_t* p = static_cast<uint8_t*>(self[1]);
        *p = 1;
    }
    return 1;
}
}   // namespace f4m_1407fb280

// @f4 0x1407fb2d0
namespace f4m_1407fb2d0 {
namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class TESQuest
{
public:
    bool IsSafeToFreeInfos();
    void FreeAllChildData(bool abForce);
    void ClearAliases();

    uint64_t unk00[0x1e];
    uint32_t unkF0;
    uint16_t usFlags;

    bool IsRunning() const { return (usFlags & 1) != 0; }
    bool IsStopping() const { return ((static_cast<uint16_t>(usFlags >> 14)) & 1) != 0; }
};

struct FreeQuestInfosFunctor
{
    BSContainer::ForEachResult operator()(TESQuest* const& apQuest, bool& abRemove) const;
};

// src: PC_PDB_2019 0x1407fb2d0
BSContainer::ForEachResult FreeQuestInfosFunctor::operator()(TESQuest* const& apQuest, bool& abRemove) const
{
    abRemove = apQuest->IsSafeToFreeInfos();
    if (abRemove)
    {
        apQuest->FreeAllChildData(false);
        if (!apQuest->IsRunning())
        {
            apQuest->ClearAliases();
        }
    }
    else
    {
        abRemove = apQuest->IsRunning() && !apQuest->IsStopping();
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_1407fb2d0

// @f4 0x1407fb3a0
namespace f4m_1407fb3a0 {
struct Actor {
    uint8_t unk00[0xf4];
    uint16_t actorFlags;
};

void FUN_1405da060(Actor* actor);
bool FUN_1405df6f0(Actor* actor);
void FUN_1405de630(Actor* actor, bool flag);
void FUN_1405daa60(Actor* actor);

struct ActorQueue;
void FUN_1407f76f0(ActorQueue* queue, Actor** actor);

struct ActorManager {
    bool FUN_1407faf20(Actor* actor);

    uint8_t unk00[0x88];
    ActorQueue* queue;
};

struct ActorReleaseVisitor {
    uint32_t FUN_1407fb3a0(Actor** actor, bool* released);

    ActorManager* manager;
};

// Releases an actor the manager no longer tracks.
uint32_t ActorReleaseVisitor::FUN_1407fb3a0(Actor** actor, bool* released) {
    *released = !manager->FUN_1407faf20(*actor);
    if (*released) {
        (*actor)->actorFlags &= 0xff7f;
        FUN_1405da060(*actor);
        if (FUN_1405df6f0(*actor)) {
            FUN_1405de630(*actor, false);
            FUN_1405daa60(*actor);
        } else {
            FUN_1407f76f0(reinterpret_cast<ActorQueue*>(reinterpret_cast<uint8_t*>(manager) + 0x88), actor);
        }
    }
    return 1;
}
}   // namespace f4m_1407fb3a0

// @f4 0x1407fb460
namespace f4m_1407fb460 {
struct TESQuest_1407fb460
{
    uint8_t pad00[0x14];
    uint32_t formID;
    uint8_t pad18[0xDC];
    uint16_t flags;
    uint8_t padF6[0x1DA];
    void* ptr2d0;
};

struct BGSStoryTeller_1407fb460
{
    uint8_t pad00[0x58];
    uint64_t questArray;
};

struct Lambda_1407fb460
{
    BGSStoryTeller_1407fb460* storyTeller;
    uint8_t* flag;
};

void FUN_1407fada0(BGSStoryTeller_1407fb460* storyTeller, TESQuest_1407fb460* quest);
void FUN_140436ed0(uint32_t id);
void FUN_1405d6ef0(TESQuest_1407fb460* quest);
bool FUN_1407faf20(BGSStoryTeller_1407fb460* storyTeller, const TESQuest_1407fb460& quest);
void FUN_1405d7a20(TESQuest_1407fb460* quest);
void FUN_1407f76f0(uint64_t* array, TESQuest_1407fb460** quest);
void FUN_1404370b0(uint32_t id, bool start, bool value);

// src: PC_PDB_2019 0x1407fb460
int32_t FUN_1407fb460(Lambda_1407fb460* lambda, TESQuest_1407fb460** questSlot, uint8_t* result)
{
    TESQuest_1407fb460* quest = *questSlot;
    uint8_t remove = (uint8_t)~quest->flags & 1;
    *result = remove;
    if (remove != 0)
    {
        FUN_1407fada0(lambda->storyTeller, *questSlot);
    }
    else
    {
        TESQuest_1407fb460* current = *questSlot;
        uint8_t started = (uint8_t)(current->flags >> 7) & 1;
        if (started == 0 && current->ptr2d0 == 0)
        {
            FUN_140436ed0(current->formID);
            (*questSlot)->flags |= 0x80;
            FUN_1405d6ef0(*questSlot);
        }
        TESQuest_1407fb460* check = *questSlot;
        uint8_t started2 = (uint8_t)(check->flags >> 7) & 1;
        uint32_t waiting;
        if (started2 != 0 && !FUN_1407faf20(lambda->storyTeller, **questSlot))
        {
            waiting = 1;
        }
        else
        {
            waiting = 0;
        }
        uint8_t waitingByte = (uint8_t)waiting;
        *result = waitingByte;
        if (waitingByte != 0)
        {
            (*questSlot)->flags &= 0xff7f;
            *lambda->flag = 1;
            FUN_1405d7a20(*questSlot);
            FUN_1407f76f0(&lambda->storyTeller->questArray, questSlot);
            FUN_1404370b0((*questSlot)->formID, true, false);
        }
    }
    return 1;
}
}   // namespace f4m_1407fb460

// @f4 0x1407fb570
namespace f4m_1407fb570 {
struct SaveBuffer
{
    uint8_t pad0[0x8];
    uint8_t* data;
    uint32_t capacity;
    volatile uint32_t position;
};

struct BufferHolder
{
    SaveBuffer* buffer;
};

struct FormId
{
    uint32_t formId;
};

struct ItemData
{
    uint8_t* values;
    uint8_t pad8[0x8];
    uint32_t count;
};

struct ItemList
{
    ItemData* items;
};

struct Lambda
{
    BufferHolder* holder;
    int FUN_1407fb570(FormId* formId, ItemList* itemList);
};

void FUN_140d09a20(void*, uint32_t, uint32_t);
extern "C" void FUN_140d09c70(void*, uint32_t);
extern "C" void FUN_140d0a110(void*, uint32_t);

int Lambda::FUN_1407fb570(FormId* formId, ItemList* itemList)
{
    FUN_140d09a20(this->holder->buffer, formId->formId, 0);
    ItemData* itemData = itemList->items;
    uint32_t count = itemData ? itemData->count : 0;
    FUN_140d09c70(this->holder->buffer, count);
    if (count != 0)
    {
        uint64_t remaining = count;
        uint64_t offset = 0;
        do
        {
            SaveBuffer* secondBuffer;
            ItemData* source = itemList->items;
            uint8_t* values = source->values;
            SaveBuffer* buffer = this->holder->buffer;
            uint32_t first = *(uint32_t*)((uint8_t*)values + offset);
            uint32_t newPosition = buffer->position + 4;
            if (newPosition > buffer->capacity)
                FUN_140d0a110(buffer, newPosition);
            *(uint32_t*)((uint8_t*)buffer->data + buffer->position) = first;
            buffer->position = newPosition;
            secondBuffer = this->holder->buffer;
            uint32_t second = *(uint32_t*)((uint8_t*)values + offset + 4);
            uint32_t newPosition2 = secondBuffer->position + 4;
            if (newPosition2 > secondBuffer->capacity)
                FUN_140d0a110(secondBuffer, newPosition2);
            offset += 8;
            *(uint32_t*)((uint8_t*)secondBuffer->data + secondBuffer->position) = second;
            secondBuffer->position = newPosition2;
            --remaining;
        } while (remaining != 0);
    }
    return 1;
}
}   // namespace f4m_1407fb570

// @f4 0x1407fb670
namespace f4m_1407fb670 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer, f4decomp_symbols.json (BGSLoadGameBuffer methods)
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();

    bool LoadFormID(uint32_t& auiFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The base of every form.  src: RTTI, f4decomp_symbols.json (TESForm::GetFormByNumericID)
class TESForm {
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// A quest.  src: RTTI
class TESQuest : public TESForm {
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1407fb670Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool FUN_141b10f40(BSTArrayBase* base, Unknown1407fb670Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<TESQuest*> on the heap allocator.
struct Unknown1407fb670Array {
    void Add(TESQuest* apQuest)
    {
        Unknown1407fb670Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<TESQuest**>(allocator.data) + index) TESQuest*(apQuest);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Reads a count and that many quest ids, and adds the quests that exist to arTarget.  src: PC_PDB_2019 0x1407fb670
void FUN_1407fb670(BGSLoadGameBuffer* apLoadGameBuffer, Unknown1407fb670Array& arTarget)
{
    uint32_t uicount = 0;
    apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
    if (uicount) {
        if (arTarget.base.size + uicount > arTarget.allocator.capacity) {
            Unknown1407fb670Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &arTarget.allocator;
            FUN_141b10f40(&arTarget.base, functor, arTarget.allocator.capacity, arTarget.base.size + uicount, 8);
        }
        for (uint32_t i = 0; i < uicount; ++i) {
            uint32_t uiformID = 0;
            apLoadGameBuffer->LoadFormID(uiformID);
            TESQuest* quest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(uiformID));
            if (quest) {
                arTarget.Add(quest);
            }
        }
    }
}
}   // namespace f4m_1407fb670

// @f4 0x1407fb7f0
namespace f4m_1407fb7f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fb7f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fb7f0

// @f4 0x1407fb870
namespace f4m_1407fb870 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407fb870(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407fb870

// @f4 0x1407fb900
namespace f4m_1407fb900 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1407fb900 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1407fb900 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1407fb900* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry1407fb900* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1407fb900(void* context, Entry1407fb900** item)
{
    EntryManager1407fb900* manager = DAT_1438ccfd0;
    Entry1407fb900* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1407fb900

// @f4 0x1407fb950
namespace f4m_1407fb950 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407fb950(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407fb950

// @f4 0x1407fb9d0
namespace f4m_1407fb9d0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1407fb9d0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1407fb9d0

// @f4 0x1407fb9f0
namespace f4m_1407fb9f0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407fb9f0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407fb9f0

// @f4 0x1407fba40
namespace f4m_1407fba40 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1407fba40(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1407fba40

// @f4 0x1407fbaf0
namespace f4m_1407fbaf0 {
struct TESQuest;  // TESQuest
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(TESQuestPtrArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, sizeof(TESQuest*));
    }
}
}   // namespace f4m_1407fbaf0

// @f4 0x1407fbb30
namespace f4m_1407fbb30 {
struct HeapItem_1407fbb30;
typedef int (*Compare_1407fbb30)(HeapItem_1407fbb30** left, HeapItem_1407fbb30** right);

struct HeapArray_1407fbb30
{
    HeapItem_1407fbb30** data;      // 0x00
};

void FUN_1407fbb30(HeapArray_1407fbb30* self, uint32_t hole, uint32_t count, Compare_1407fbb30 compare)
{
    HeapItem_1407fbb30* value = self->data[hole];
    uint32_t child = hole * 2 + 1;
    while (child < count)
    {
        uint32_t right = child + 1;
        if (right < count && compare(&self->data[child], &self->data[right]) < 0)
            child = right;
        if (compare(&self->data[child], &value) < 0)
            break;
        self->data[hole] = self->data[child];
        hole = child;
        child = hole * 2 + 1;
    }
    self->data[hole] = value;
}
}   // namespace f4m_1407fbb30

// @f4 0x1407fbbf0
namespace f4m_1407fbbf0 {
extern "C" {
void __fastcall FUN_1407fada0(void* teller, void* quest);
}

struct CtxPair {
    void* p00;
    void* p08;
};
struct RemovableArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    __forceinline uint64_t* Data() const { return static_cast<uint64_t*>(data); }
    __forceinline uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) { count = remain; }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) { return 0; }
        return Data() + idx;
    }
    __forceinline uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) { size = 0; return 0; }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) { return 0; }
        return Data() + idx;
    }
    // src: PC_PDB_2019 0x1407fbbf0
    void ForEachRemovable(CtxPair* ctx, bool fastRemove);
};

struct LocalEndIter {
    uint64_t* ptr;
    __forceinline LocalEndIter(const RemovableArr* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    __forceinline ~LocalEndIter() {}
};

void RemovableArr::ForEachRemovable(CtxPair* ctx, bool fastRemove) {
    uint64_t* it;
    if (size == 0) { it = 0; } else { it = Data(); }
    int result = 1;
    while (it != LocalEndIter(this).ptr && result == 1) {
        uint8_t* q = reinterpret_cast<uint8_t*>(*it);
        bool removeItem = ((q[0xf4] & 1) == 0);
        if (removeItem) {
            FUN_1407fada0(ctx->p00, q);
            *static_cast<uint8_t*>(ctx->p08) = 1;
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1407fbbf0

// @f4 0x1407fbd50
namespace f4m_1407fbd50 {
struct TESQuestData
{
    char pad[0xF4];
    union
    {
        unsigned char bFlags;
        unsigned short usFlags;  // src: PDB 1.10.155
    };
};

struct TESQuest
{
    TESQuestData data;

    bool IsSafeToFreeInfos();              // src: PDB 1.10.155
    void FreeAllChildData(bool aUnused);   // src: PDB 1.10.155
    void ClearAliases();                   // src: PDB 1.10.155
};

struct QuestArray
{
    BSTArrayHeapAllocator allocator;
    bool empty() const { return base.size == 0; }
    TESQuest** data() const { return (TESQuest**)allocator.data; }
    BSTArrayBase base;
};

struct IterState
{
    volatile unsigned int marker;
};

// BSTArray<TESQuest*,BSTArrayHeapAllocator>::ConditionalRemove<lambda_a33c8ffa58ff54e33633b4a41d50f124>  // src: PC_PDB_2019 0x1407fbd50
void FUN_1407fbd50(QuestArray* apArray, const void* apFunctor, bool abRemoveFast)
{
    unsigned int iterFlags = 0;
    IterState state;
    state.marker = 0;
    TESQuest** pCursor;
    if (apArray->base.size == 0)
        pCursor = nullptr;
    else
        pCursor = (TESQuest**)apArray->allocator.data;

    for (;;)
    {
        iterFlags |= 1u;
        unsigned int n = apArray->base.size;
        TESQuest** pEnd = n == 0 ? nullptr : (TESQuest**)apArray->allocator.data + n;
        bool bNotAtEnd = pCursor != pEnd;
        if ((iterFlags & 1u) != 0)
            iterFlags &= ~1u;
        if (!bNotAtEnd)
            break;

        if (pCursor[0]->IsSafeToFreeInfos())
        {
            pCursor[0]->FreeAllChildData(false);
            if ((pCursor[0]->data.bFlags & 1) != 0)
                goto erase;
            pCursor[0]->ClearAliases();
        }
        else
        {
            if ((pCursor[0]->data.bFlags & 1) == 0)
                goto next;
            if (((unsigned char)(pCursor[0]->data.usFlags >> 14) & 1) != 0)
                goto next;
        }

    erase:
        {
            unsigned int index = (unsigned int)(pCursor - (TESQuest**)apArray->allocator.data);
            bool bSetCursor;
            if (abRemoveFast)
            {
                unsigned int size = apArray->base.size;
                unsigned int toRemove = 1;
                unsigned int remaining = size - index - 1;
                if (remaining < toRemove)
                    toRemove = remaining;
                apArray->base.MoveItems(apArray->allocator.data, index, size - toRemove, toRemove, 8);
                bSetCursor = (--apArray->base.size != 0);
                if (!bSetCursor)
                {
                    pCursor = nullptr;
                    continue;
                }
            }
            else
            {
                unsigned int size = apArray->base.size;
                if (size == 1)
                {
                    if (apArray->allocator.data != nullptr)
                    {
                        apArray->base.size = 0;
                        pCursor = nullptr;
                        continue;
                    }
                }
                else
                {
                    apArray->base.MoveItems(apArray->allocator.data, index, index + 1, size - index - 1, 8);
                    --apArray->base.size;
                }
                bSetCursor = (apArray->base.size != 0);
                if (!bSetCursor)
                {
                    pCursor = nullptr;
                    continue;
                }
            }
            pCursor = (TESQuest**)apArray->allocator.data + index;
            continue;
        }

    next:
        ++pCursor;
    }
}
}   // namespace f4m_1407fbd50

// @f4 0x1407fbee0
namespace f4m_1407fbee0 {
extern "C" int FUN_1407fb460(void* ctx, uint64_t* item, bool* removeFlag);

struct UInt64Array_1407fbee0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint64_t* Data() const { return static_cast<uint64_t*>(data); }

    uint64_t* RemoveFastAt(uint32_t idx) {
        uint32_t remain = size - idx - 1;
        uint32_t count = 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(uint64_t));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    uint64_t* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(uint64_t));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct UInt64EndIter_1407fbee0 {
    uint64_t* ptr;
    UInt64EndIter_1407fbee0(const UInt64Array_1407fbee0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~UInt64EndIter_1407fbee0() {}
};

// Iterates 64-bit array items with a callback and erases items flagged for removal.
// src: reasoned name
void UInt64Array_1407fbee0::ForEachRemovable(void* ctx, bool fastRemove) {
    bool removeItem = false;
    uint64_t* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != UInt64EndIter_1407fbee0(this).ptr && result == 1) {
        removeItem = false;
        result = FUN_1407fb460(ctx, it, &removeItem);
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1407fbee0
