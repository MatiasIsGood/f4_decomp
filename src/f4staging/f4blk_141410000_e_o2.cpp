// src/f4staging/f4blk_141410000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14141e070
namespace f4m_14141e070 {
struct BSReadWriteLock_14141e070
{
    void FUN_141b10930() throw(); // locks for reading
    void FUN_141b10bf0() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker_14141e070
{
    ReadLocker_14141e070(BSReadWriteLock_14141e070* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~ReadLocker_14141e070()
    {
        if (lock)
        {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock_14141e070* lock;
};

struct Pair_14141e070
{
    void*    key;   // 0x00
    uint32_t value; // 0x08
    uint32_t unk0C;
};

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray_14141e070
{
    Pair_14141e070* Data() { return (capacity & 0x80000000) ? reinterpret_cast<Pair_14141e070*>(&heap) : heap; }
    Pair_14141e070* begin() { return size == 0 ? NULL : Data(); }
    Pair_14141e070* end() { return size == 0 ? NULL : Data() + size; }

    uint32_t        capacity; // 0x00
    uint32_t        unk04;
    Pair_14141e070* heap;     // 0x08
    uint64_t        unk10;
    uint32_t        size;     // 0x18
};

struct Extra_14141e070
{
    uint8_t              unk00[0x18];
    SmallArray_14141e070 pairs; // 0x18
};

struct ExtraList_14141e070
{
    Extra_14141e070* FUN_140080680(uint8_t type) throw(); // finds extra data by type
};

struct Visitor_14141e070
{
    uint32_t FUN_14142cf10(uint32_t* value) throw(); // 1 to continue
};

struct Owner_14141e070
{
    void FUN_14141e070(Visitor_14141e070* visitor, void* key);

    uint64_t                  unk00;
    ExtraList_14141e070       extra; // 0x08
    uint8_t                   unk09[0x17];
    BSReadWriteLock_14141e070 lock;  // 0x20
};

// Visits the value of every pair with the key in the 0x51 extra data, until the visitor stops.
void Owner_14141e070::FUN_14141e070(Visitor_14141e070* visitor, void* key)
{
    Extra_14141e070* data;
    {
        ReadLocker_14141e070 locker(&lock);
        data = extra.FUN_140080680(0x51);
    }
    if (data)
    {
        for (Pair_14141e070* it = data->pairs.begin(), *last = data->pairs.end(); it != last; ++it)
        {
            if (it->key == key)
            {
                uint32_t value = it->value;
                if (visitor->FUN_14142cf10(&value) != 1)
                {
                    return;
                }
            }
        }
    }
}
}   // namespace f4m_14141e070

// @f4 0x14141e3e0
namespace f4m_14141e3e0 {
class SlotHandler;

// src: reasoned name. One filled slot: its owner key at +0x100 and a flag byte at +0x114.
struct SlotData {
    char unk000[0x100];
    void* owner;        // 100
    char unk108[0xc];
    uint8_t flags;      // 114  0x20: the slot wants the handler
};

// src: reasoned name. Called for each matching slot.
class SlotHandler {
public:
    void FUN_140db9ce0(SlotData* slot);
};

// src: reasoned name. An object with 26 slot pointers at +0x58.
class SlotOwner {
public:
    void FUN_14141e3e0(void* owner, SlotHandler** const& handler);

    char unk00[0x58];
    SlotData* slots[26];  // 58
};

// Hands each slot that belongs to owner and has flag 0x20 set to the handler.
void SlotOwner::FUN_14141e3e0(void* owner, SlotHandler** const& handler)
{
    for (int i = 0; i < 26; ++i) {
        SlotData* slot = slots[i];
        if (slot && slot->owner == owner && (slot->flags & 0x20)) {
            (*handler)->FUN_140db9ce0(slot);
        }
    }
}
}   // namespace f4m_14141e3e0

// @f4 0x14141e450
namespace f4m_14141e450 {
extern const void* const DAT_142db0e20[];
struct LinkParentFunctor_14141e450 { const void* const* vtable; void* c; void* a; void* b; };
void FUN_14008e440(void* list, LinkParentFunctor_14141e450* functor);
struct LinkOwner_14141e450 { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner_14141e450::LinkParents(void* a, void* b, void* c) { LinkParentFunctor_14141e450 f; f.vtable = DAT_142db0e20; f.a = a; f.c = c; f.b = b; FUN_14008e440(list, &f); }
}   // namespace f4m_14141e450

// @f4 0x14141e490
namespace f4m_14141e490 {
extern const void* const DAT_142db0dd8[];
struct LinkParentFunctor_14141e490 { const void* const* vtable; void* c; void* a; void* b; };
void FUN_14008e440(void* list, LinkParentFunctor_14141e490* functor);
struct LinkOwner_14141e490 { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner_14141e490::LinkParents(void* a, void* b, void* c) { LinkParentFunctor_14141e490 f; f.vtable = DAT_142db0dd8; f.a = a; f.c = c; f.b = b; FUN_14008e440(list, &f); }
}   // namespace f4m_14141e490

// @f4 0x14141e4d0
namespace f4m_14141e4d0 {
extern const void* const DAT_142db0df0[];
struct LinkParentFunctor_14141e4d0 { const void* const* vtable; void* c; void* a; void* b; };
void FUN_14008e440(void* list, LinkParentFunctor_14141e4d0* functor);
struct LinkOwner_14141e4d0 { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner_14141e4d0::LinkParents(void* a, void* b, void* c) { LinkParentFunctor_14141e4d0 f; f.vtable = DAT_142db0df0; f.a = a; f.c = c; f.b = b; FUN_14008e440(list, &f); }
}   // namespace f4m_14141e4d0

// @f4 0x14141e510
namespace f4m_14141e510 {
extern const void* const DAT_142db0e38[];
struct LinkParentFunctor_14141e510 { const void* const* vtable; void* c; void* a; void* b; };
void FUN_14008e440(void* list, LinkParentFunctor_14141e510* functor);
struct LinkOwner_14141e510 { char pad[0x100]; void* list; void LinkParents(void* a, void* b, void* c); };
void LinkOwner_14141e510::LinkParents(void* a, void* b, void* c) { LinkParentFunctor_14141e510 f; f.vtable = DAT_142db0e38; f.a = a; f.c = c; f.b = b; FUN_14008e440(list, &f); }
}   // namespace f4m_14141e510

// @f4 0x14141e550
namespace f4m_14141e550 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetUniqueID  // src: modding community (Buffout 4 PDB)
    void FUN_140097c20(uint16_t& uniqueID, uint32_t& baseID);
    // ExtraDataList::GetOwner  // src: modding community (Buffout 4 PDB)
    TESForm* FUN_14008afa0();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// A form, as far as this file reads it.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kNPC_ = 0x2d
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
        bool IsFlag8() const { return (flags & 8) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_0ec14f2510d2a54b14afd6d30c75838c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_14141e550(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_0ec14f2510d2a54b14afd6d30c75838c_: finds the stack with one unique id and reads its owner when that is an
// actor base (its type has no name in C++).
struct UniqueIDOwner0ec14f25 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        uint16_t id = 0;
        uint32_t baseID = 0;
        stack.extra->FUN_140097c20(id, baseID);
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (id == uniqueID) {
            TESForm*** slot = found;
            result = BSContainer::kStop;
            TESForm* owner = stack.extra->FUN_14008afa0();
            if (owner && owner->formType == kNPC_) {
                **slot = owner;
            }
        }
        return result;
    }

    uint16_t uniqueID;
    TESForm***& found;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_14141e550<UniqueIDOwner0ec14f25>(UniqueIDOwner0ec14f25& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_14141e550

// @f4 0x14141e5f0
namespace f4m_14141e5f0 {
struct Cell_14141e950
{
    uint8_t value;                      
};

struct Target_14141e950
{
    uint16_t id;                        
    uint8_t unk02[6];                   
    Cell_14141e950*** result;           
};

struct Node_14141e950
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    Node_14141e950* next;               
    void* object;                       
};

struct Container_14141e950
{
    uint64_t unk00;                     
    Node_14141e950* head;               
};

void FUN_140097c20(void* object, uint16_t* found, uint32_t* extra);
uint32_t FUN_1400989a0(void* object, Cell_14141e950*** result);

uint32_t FUN_14141e950(Container_14141e950* container, Target_14141e950* target)
{
    Node_14141e950* node = container->head;
    uint32_t status = 1;
    while (node != 0)
    {
        uint16_t found;
        uint32_t extra;
        void* object = node->object;
        uint32_t* extraPtr = &extra;
        uint16_t* foundPtr = &found;
        *foundPtr = 0;
        *extraPtr = 0;
        FUN_140097c20(object, foundPtr, extraPtr);
        uint16_t id = target->id;
        status = 1;
        if (found == id)
        {
            Cell_14141e950*** result = target->result;
            status = 0;
            Cell_14141e950** cell = *result;
            (*cell)->value = FUN_1400989a0(node->object, result);
        }
        node = node->next;
        if (status == 1)
            continue;
        break;
    }
    return status;
}
}   // namespace f4m_14141e5f0

// @f4 0x14141e680
namespace f4m_14141e680 {
struct ExtraDataList;
struct Form;
struct StackOutput;
struct ScriptContext;

struct InventoryStack
{
    void** dispatch;
    uint64_t stackState;
    InventoryStack* next;
    ExtraDataList* extraData;
};

struct InventoryEntry
{
    Form* item;
    InventoryStack* firstStack;
};

void FUN_140097c20(ExtraDataList* list, uint16_t* uniqueID, uint32_t* baseID);
void FUN_141408480(StackOutput* output, ScriptContext* context, InventoryStack* stack);

struct StackVisitor
{
    uint16_t wantedID;
    StackOutput* output;
    ScriptContext* context;

    uint32_t Visit(InventoryStack* stack) const
    {
        uint16_t uniqueID = 0;
        uint32_t baseID = 0;
        FUN_140097c20(stack->extraData, &uniqueID, &baseID);
        uint32_t outcome = 1;
        if (uniqueID == wantedID)
        {
            outcome = 0;
            FUN_141408480(output, context, stack);
        }
        return outcome;
    }
};

uint32_t FUN_14141e680(const InventoryEntry* entry, const StackVisitor& visitor)
{
    uint32_t outcome = 1;
    for (InventoryStack* stack = entry->firstStack; outcome == 1 && stack; stack = stack->next)
        outcome = visitor.Visit(stack);
    return outcome;
}
}   // namespace f4m_14141e680

// @f4 0x14141e700
namespace f4m_14141e700 {
struct Item_FUN_14141e700;

struct Node_FUN_14141e700 {
    void* unk00;
    void* unk08;
    Node_FUN_14141e700* next;
    Item_FUN_14141e700* item;
};

struct List_FUN_14141e700 {
    void* unk00;
    Node_FUN_14141e700* head;
};

struct Ctx_FUN_14141e700 {
    uint16_t id;
    uint16_t flags;
    uint32_t extra;
    int32_t* counter;
    uint8_t* found;
};

void FUN_140097c20(Item_FUN_14141e700* item, uint16_t* outId, uint32_t* outExtra);
uint32_t FUN_14141e700(List_FUN_14141e700* self, Ctx_FUN_14141e700* ctx) {
    uint32_t keepGoing = 1;
    uint32_t zero = 0;
    Node_FUN_14141e700* node = self->head;
    while (node) {
        Item_FUN_14141e700* item = node->item;
        uint16_t id = 0;
        uint32_t extra = 0;
        FUN_140097c20(item, &id, &extra);
        if (id == ctx->id) {
            *ctx->found = 1;
        } else {
            ++*ctx->counter;
        }
        node = node->next;
        keepGoing = (*ctx->found == zero);
        if (keepGoing == 1) {
            continue;
        }
        break;
    }
    return keepGoing;
}
}   // namespace f4m_14141e700

// @f4 0x14141e780
namespace f4m_14141e780 {
struct Target_14141e950 { uint16_t id; uint8_t unk02[6]; void**** result; };
struct Node_14141e950 { uint64_t unk00; uint64_t unk08; Node_14141e950* next; void* object; };
struct Container_14141e950 { uint64_t unk00; Node_14141e950* head; };
void FUN_140097c20(void* object, uint16_t* found, uint32_t* extra);
void* ResolveType41FormFromExtraData(const void* object);
static inline void StoreResult_14141e780(void* object, void**** result)
{
    void*** cell = *result;
    **cell = ResolveType41FormFromExtraData(object);
}
uint32_t FUN_14141e780(Container_14141e950* container, Target_14141e950* target)
{
    Node_14141e950* node = container->head;
    uint32_t status = 1;
    while (node != 0)
    {
        uint16_t found; uint32_t extra; void* object = node->object;
        uint32_t* extraPtr = &extra; uint16_t* foundPtr = &found;
        *foundPtr = 0; *extraPtr = 0;
        FUN_140097c20(object, foundPtr, extraPtr);
        uint16_t id = target->id; status = 1;
        if (found == id)
        {
            status = 0;
            StoreResult_14141e780(node->object, target->result);
        }
        node = node->next;
        if (status == 1) continue;
        break;
    }
    return status;
}
}   // namespace f4m_14141e780

// @f4 0x14141e810
namespace f4m_14141e810 {
struct ExtraDataList;

struct Form
{
    void** dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
};

struct InventoryStack
{
    void** dispatch;
    uint64_t stackState;
    InventoryStack* next;
    ExtraDataList* extraData;
};

struct InventoryEntry
{
    Form* item;
    InventoryStack* firstStack;
};

struct OwnerLookup
{
    Form** faction;
};

void FUN_140097c20(ExtraDataList* list, uint16_t* uniqueId, uint32_t* baseId);
Form* FUN_14008afa0(ExtraDataList* list);

struct StackVisitor
{
    uint16_t wantedId;
    OwnerLookup** lookup;

    uint32_t Visit(InventoryStack* stack) const
    {
        uint16_t uniqueId = 0;
        uint32_t baseId = 0;
        FUN_140097c20(stack->extraData, &uniqueId, &baseId);
        uint32_t outcome = 1;
        if (uniqueId == wantedId)
        {
            OwnerLookup* output = *lookup;
            outcome = 0;
            Form* owner = FUN_14008afa0(stack->extraData);
            if (owner && owner->formType == 0x0e)
                *output->faction = owner;
        }
        return outcome;
    }
};

uint32_t FUN_14141e810(const InventoryEntry* entry, const StackVisitor& visitor)
{
    uint32_t outcome = 1;
    for (InventoryStack* stack = entry->firstStack; outcome == 1 && stack; stack = stack->next)
        outcome = visitor.Visit(stack);
    return outcome;
}
}   // namespace f4m_14141e810

// @f4 0x14141e8b0
namespace f4m_14141e8b0 {
class TESBoundObject {};
class TESActorBase : public TESBoundObject {};

class ExtraDataList {
public:
    void GetUniqueID(unsigned short&, unsigned int&) const;
    TESActorBase* GetLevCreaOriginalBase() const;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

// Stands in for the lambda in the PDB; capture names inferred from use.
struct FindOriginalBaseByUniqueID {
    unsigned short uniqueID;
    TESBoundObject**& result;
    TESBoundObject*& fallback;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const
    {
        unsigned short stackID = 0;
        unsigned int ownerID = 0;
        stack.spExtra.pPtr->GetUniqueID(stackID, ownerID);
        BSContainer::ForEachResult visitResult = BSContainer::kContinue;
        if (stackID == uniqueID) {
            visitResult = BSContainer::kStop;
            TESBoundObject*& base = fallback;
            TESBoundObject**& output = result;
            *output = stack.spExtra.pPtr->GetLevCreaOriginalBase();
            if (!*output)
                *output = base;
        }
        return visitResult;
    }
};

// src: PC_PDB_2019 0x14141e8b0
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<FindOriginalBaseByUniqueID>(
    const FindOriginalBaseByUniqueID& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.pPtr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.pPtr;
    }
    return result;
}
}   // namespace f4m_14141e8b0

// @f4 0x14141e950
namespace f4m_14141e950 {
struct Cell_14141e950
{
    uint8_t value;                      
};

struct Target_14141e950
{
    uint16_t id;                        
    uint8_t unk02[6];                   
    Cell_14141e950*** result;           
};

struct Node_14141e950
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    Node_14141e950* next;               
    void* object;                       
};

struct Container_14141e950
{
    uint64_t unk00;                     
    Node_14141e950* head;               
};

void FUN_140097c20(void* object, uint16_t* found, uint32_t* extra);
uint32_t FUN_14008b0d0(void* object, Cell_14141e950*** result);

uint32_t FUN_14141e950(Container_14141e950* container, Target_14141e950* target)
{
    Node_14141e950* node = container->head;
    uint32_t status = 1;
    while (node != 0)
    {
        uint16_t found;
        uint32_t extra;
        void* object = node->object;
        uint32_t* extraPtr = &extra;
        uint16_t* foundPtr = &found;
        *foundPtr = 0;
        *extraPtr = 0;
        FUN_140097c20(object, foundPtr, extraPtr);
        uint16_t id = target->id;
        status = 1;
        if (found == id)
        {
            Cell_14141e950*** result = target->result;
            status = 0;
            Cell_14141e950** cell = *result;
            (*cell)->value = FUN_14008b0d0(node->object, result);
        }
        node = node->next;
        if (status == 1)
            continue;
        break;
    }
    return status;
}
}   // namespace f4m_14141e950

// @f4 0x14141ea10
namespace f4m_14141ea10 {
void FUN_141420460(char*, uint16_t, char*);
void FUN_140089b00(char*, char*);
void FUN_1403f71a0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14141ea10(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        FUN_140089b00(value5, value4);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            FUN_1403f71a0(value8);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    FUN_141420460(value3, value2, arg1);
}
}   // namespace f4m_14141ea10

// @f4 0x14141ead0
namespace f4m_14141ead0 {
struct Reference14141ead0 {
    char pad000[0x100];
    void* extraList;  // 100
};

// The functor's arguments: a value and a pointer to the object to refresh.
struct Arguments14141ead0 {
    void* value;          // 00
    void** target;        // 08
};

// Store the value in the extra list (with update).
void FUN_1400899e0(void* extraList, void* value, bool update);
// Refresh the object.
void FUN_1403f71a0(void* object);
// Report the missing reference on the VM stack.
void FUN_1414205e0(void* vm, uint16_t stackId, Arguments14141ead0* arguments);

struct Functor14141ead0 {
    Reference14141ead0* reference;  // 00
    void* vm;                       // 08
    uint16_t stackId;               // 10

    void FUN_14141ead0(Arguments14141ead0* arguments);
};

// Apply the value to the reference and refresh the target, or report the missing reference.
void Functor14141ead0::FUN_14141ead0(Arguments14141ead0* arguments)
{
    if (reference != NULL)
    {
        FUN_1400899e0(reference->extraList, arguments->value, true);
        void* object = *arguments->target;
        if (object != NULL)
        {
            FUN_1403f71a0(object);
        }
        return;
    }
    FUN_1414205e0(vm, stackId, arguments);
}
}   // namespace f4m_14141ead0

// @f4 0x14141eb30
namespace f4m_14141eb30 {
void FUN_141420660(char*, uint16_t, char*);
void FUN_1400983b0(char*, uint32_t, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14141eb30(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        uint8_t value4 = *reinterpret_cast<uint8_t*>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        FUN_1400983b0(value5, 0x20, value4);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            char* value9 = *reinterpret_cast<char**>(value8);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value8))[13](value8, 0x80000000);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    FUN_141420660(value3, value2, arg1);
}
}   // namespace f4m_14141eb30

// @f4 0x14141eb90
namespace f4m_14141eb90 {
void FUN_1414206e0(char*, uint16_t, char*);
void FUN_1400899e0(char*, char*, uint32_t);
void FUN_1403f71a0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14141eb90(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = *reinterpret_cast<char**>((value1 + 0x100));
        FUN_1400899e0(value5, value4, 0);
        char* value7 = *reinterpret_cast<char**>((arg1 + 0x8));
        char* value8 = *reinterpret_cast<char**>(value7);
        if (value8 != 0) {
            FUN_1403f71a0(value8);
        }
        return;
    }
    uint16_t value2 = *reinterpret_cast<uint16_t*>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    FUN_1414206e0(value3, value2, arg1);
}
}   // namespace f4m_14141eb90

// @f4 0x14141ecb0
namespace f4m_14141ecb0 {
// A lazily formatted script error message: the captured text and the cached string.  src: RTTI
struct CachedErrorMessage14141ecb0 {
    const void* const* vtable;
    const char* capture;
    void* message;
};

struct ScriptErrorSink14141ecb0;
typedef void (*ReportErrorFn14141ecb0)(ScriptErrorSink14141ecb0* sink, CachedErrorMessage14141ecb0* error,
                                       uint32_t severity, uint32_t stackId);

struct ScriptErrorSink14141ecb0 {
    void** vtable;
};

extern const void* const DAT_142d8dce0[];
void FUN_14270a120(CachedErrorMessage14141ecb0* error);
void FUN_14270a140(CachedErrorMessage14141ecb0* error);
void FUN_141b41ca0(void** str);
void FUN_141b41e60(void** str);

// src: reasoned name (wraps a plain-text message in a cached script error and reports it through virtual slot 60)
void ReportScriptErrorText14141ecb0(ScriptErrorSink14141ecb0* sink, const char* text, uint32_t severity,
                                    uint32_t stackId)
{
    CachedErrorMessage14141ecb0 error;
    FUN_14270a120(&error);
    error.vtable = DAT_142d8dce0;
    error.capture = text;
    FUN_141b41ca0(&error.message);
    reinterpret_cast<ReportErrorFn14141ecb0>(sink->vtable[60])(sink, &error, severity, stackId);
    FUN_141b41e60(&error.message);
    FUN_14270a140(&error);
}
}   // namespace f4m_14141ecb0

// @f4 0x14141ed40
namespace f4m_14141ed40 {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char DAT_142d8dce0;
void FUN_14270a120(MessageObject* object);
void FUN_141b41ca0(StringHandle* handle);
void FUN_141b41e60(StringHandle* handle);
void FUN_14270a140(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void FUN_14141ed40(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = text;
    FUN_141b41ca0(&message.name);
    target->Report(&message, flags);
    FUN_141b41e60(&message.name);
    FUN_14270a140(&message);
}
}   // namespace f4m_14141ed40
