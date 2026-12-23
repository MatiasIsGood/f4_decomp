// src/f4staging/f4blk_141100000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141107010
namespace f4m_141107010 {
// Each element is tested against two values carried by the caller's context.
int FUN_141107090(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_141107010(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_141107090(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141107010

// @f4 0x141107090
namespace f4m_141107090 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_141107090(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_141107090(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141107090

// @f4 0x141107160
namespace f4m_141107160 {
struct Item_141107160;
struct Key_141107160;

bool FUN_140885ea0(Item_141107160* item, const Key_141107160* key);

struct Array_141107160 : BSTArrayHeapAllocator, BSTArrayBase
{
    Item_141107160* FUN_141107160(const Key_141107160* key);
};

// Returns the first item that matches the key; null when none does.
Item_141107160* Array_141107160::FUN_141107160(const Key_141107160* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i)
    {
        if (FUN_140885ea0(static_cast<Item_141107160**>(data)[i], key))
        {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Item_141107160**>(data)[found] : NULL;
}
}   // namespace f4m_141107160

// @f4 0x141107290
namespace f4m_141107290 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* FUN_1410dfad0(void*);
uint32_t FUN_140d06dc0(void*);
void FUN_141b41ca0(void*);
void FUN_140d06d40(void*, void*);
bool FUN_140885ea0(void*, void*);
void FUN_141b41e60(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FUN_140885ea0(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void FUN_141107290(void* arg2);
};

void Context140886780::FUN_141107290(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)FUN_1410dfad0(arg1);
    uint32_t num = FUN_140d06dc0(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        FUN_141b41ca0(&local);
        FUN_140d06d40(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = FUN_140d06dc0(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        FUN_141b41e60(&local);
    } while (--count != 0);
}
}   // namespace f4m_141107290

// @f4 0x1411073f0
namespace f4m_1411073f0 {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* FUN_1410dfad0(Owner* owner);
void* FUN_141b41fe0(void* object);
void FUN_140d09b30(Stream* stream, void* value, int flag);
uint32_t FUN_140d09c10(Stream* stream);
void FUN_140d09c70(Stream* stream, uint32_t count);
void FUN_140d09d80(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void FUN_1411073f0(Owner* owner, Stream* stream)
{
    EntryList* list = FUN_1410dfad0(owner);
    FUN_140d09c70(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        FUN_140d09b30(stream, FUN_141b41fe0(&entry->field_08), 0);
        uint32_t mark = FUN_140d09c10(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        FUN_140d09d80(stream, stream->position - start, mark);
    }
}
}   // namespace f4m_1411073f0

// @f4 0x141107520
namespace f4m_141107520 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141107520(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141107520

// @f4 0x141107570
namespace f4m_141107570 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141107570(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141107570

// @f4 0x141107600
namespace f4m_141107600 {
struct Node_141107600
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_141107600* a_node, Node_141107600* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_141107600
{
    Node_141107600* node;
};

uint32_t FUN_141107600(NodeRef_141107600* a_this, Node_141107600* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_141107600

// @f4 0x141107670
namespace f4m_141107670 {
struct Condition
{
    uint16_t id;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*ConditionEvaluator)(const Condition* condition, const Condition* subject);
extern ConditionEvaluator** DAT_145a5cf50;

struct ConditionContext
{
    const Condition* subject;

    uint32_t FUN_141107670(const Condition* condition) const;
};

uint32_t ConditionContext::FUN_141107670(const Condition* condition) const
{
    if (!(condition->flags & 0x80))
    {
        const Condition* input = subject;
        const bool value = DAT_145a5cf50[condition->type][input->type](condition, input);
        const uint8_t expected = condition->flags & 1;
        if (static_cast<uint8_t>(value) == expected)
            return 0;
    }
    return 1;
}
}   // namespace f4m_141107670

// @f4 0x1411076e0
namespace f4m_1411076e0 {
struct Node_1411076e0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_1411076e0)(Node_1411076e0*, Node_1411076e0*);
extern PredFn_1411076e0** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_1411076e0(Node_1411076e0** a, Node_1411076e0* b) {
    if ((b->flags & 0x80) != 0) {
        Node_1411076e0* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1411076e0

// @f4 0x1411079c0
namespace f4m_1411079c0 {
class CombatAimController;
struct CombatAimControllerVTable {
    void* precedingMethods[10];
    bool (*HasTargetLOS)(CombatAimController*,float);
};
template<class T> class CombatFlagsT { public: T value; bool QFlag(unsigned int bit) const { return (static_cast<unsigned int>(value) >> bit)&1; } };
class CombatAimController {
public:
    virtual void UnknownVirtual0();
    virtual void UnknownVirtual1();
    virtual void UnknownVirtual2();
    virtual void UnknownVirtual3();
    virtual void UnknownVirtual4();
    virtual void UnknownVirtual5();
    virtual void UnknownVirtual6();
    virtual void UnknownVirtual7();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual9();
    virtual bool HasTargetLOS(float tolerance);
    unsigned char unknown08[44];
    CombatFlagsT<int> Flags;
};
class CombatState { public: unsigned char unknown00[39]; bool bTarget360LOS; };
class CombatController { public: unsigned char unknown00[72]; CombatState* pCombatState; unsigned char unknown50[96]; CombatAimController* pActiveAimController; };
class CombatBehaviorController { public: unsigned char unknown00[104]; CombatController* pCombatController; };
class CombatBehaviorThread { public: unsigned char unknown00[344]; CombatBehaviorController* pController; };
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern const float DAT_142c48d68;
class CombatBehaviorContextFindAttackLocation { public: static bool CheckTargetVisible(); };
// src: PC_PDB_2019 0x1411079c0
bool CombatBehaviorContextFindAttackLocation::CheckTargetVisible() {
    CombatController* controller=DAT_146a8c8f0->pController->pCombatController;
    bool visible=false;
    if(controller->pCombatState->bTarget360LOS) {
        CombatAimController* aim=controller->pActiveAimController;
        if(!aim || !aim->Flags.QFlag(5) || aim->HasTargetLOS(DAT_142c48d68)) visible=true;
    }
    return visible;
}

}   // namespace f4m_1411079c0

// @f4 0x141107fd0
namespace f4m_141107fd0 {
// A combat behavior thread: the behavior that is running on it can end itself through these two routines.
struct CombatBehaviorThread {
    void FUN_1410c7fd0(bool flag);
    void FUN_1410c7be0();
};

// The behavior thread the calling thread is running.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// A path being followed; its state is the number at 0x14.
class CombatPath {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Update();

    // Whether the path has failed (state 6).
    bool HasFailed() const { return state == 6; }
    // Whether the path is in one of its four active states.
    bool IsActive() const { return state >= 1 && state <= 4; }

    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
};

bool FUN_1411079c0();

// The current combat time.
extern float DAT_145ac7a08;
// How long to wait between checks.
extern float DAT_143722928;

// A timer on the combat clock.
struct CombatTimer {
    bool IsElapsed() const { return DAT_145ac7a08 - startTime >= duration; }
    void Start(float seconds)
    {
        startTime = DAT_145ac7a08;
        duration = seconds;
    }

    float startTime;
    float duration;
};

struct FollowPathBehavior {
    void FUN_141107fd0();

    CombatPath* path;
    uint64_t unk08;
    CombatTimer checkTimer;
};

// One step of the behavior: updates the path; a path in state 6 ends the behavior with the flag set, a path outside
// states 1 to 4 ends it plainly, and while the path is active a periodic check may end it too.
void FollowPathBehavior::FUN_141107fd0()
{
    path->Update();
    if (path->HasFailed()) {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        thread->FUN_1410c7fd0(true);
        thread->FUN_1410c7be0();
    } else if (!path->IsActive()) {
        DAT_146a8c8f0->FUN_1410c7be0();
    } else {
        if (checkTimer.IsElapsed()) {
            if (FUN_1411079c0()) {
                DAT_146a8c8f0->FUN_1410c7be0();
            }
            checkTimer.Start(DAT_143722928);
        }
    }
}
}   // namespace f4m_141107fd0
