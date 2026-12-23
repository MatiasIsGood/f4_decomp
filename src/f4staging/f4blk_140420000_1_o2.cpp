// src/f4staging/f4blk_140420000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x140421060
namespace f4m_140421060 {
struct SubObj {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50;
    uint64_t unk58;
    uint64_t u60, u68, u70;
    BSSpinLock lock78;
};

struct PairArg {
    void* a;
    void* b;
};

extern "C" {
void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);
void FUN_14041d760(void* target, void* arg);
void* FUN_140154b60(void* obj, uint32_t tag);
void* FUN_1401a5f80();
void FUN_14041efe0(void* p, PairArg* pair);
}

template <class T>
struct BSAutoLock {
    T* lock;
    BSAutoLock(T* l) : lock(l) {
        FUN_141b10930(lock);
    }
    ~BSAutoLock() {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
};

struct Owner {
    uint64_t u00, u08, u10, u18, u20, u28, u30, u38;
    uint64_t u40, u48, u50, u58, u60, u68, u70, u78;
    uint64_t u80, u88, u90, u98, ua0, ua8, ub0, ub8;
    uint64_t uc0, uc8, ud0, ud8;
    void* objE0;
    uint64_t ue8, uf0;
    SubObj* subF8;

    void FUN_140421060(void* arg, bool skip);
};

void Owner::FUN_140421060(void* arg, bool skip) {
    SubObj* s = subF8;
    if (s) {
        BSAutoLock<BSSpinLock> lock(&s->lock78);
        FUN_14041d760(&s->unk58, arg);
    } else if (!skip && objE0) {
        void* p = FUN_140154b60(objE0, 0x544E4343u);
        if (p) {
            PairArg tmp;
            tmp.a = FUN_1401a5f80();
            tmp.b = arg;
            FUN_14041efe0(p, &tmp);
        }
    }
}
}   // namespace f4m_140421060

// @f4 0x140421120
namespace f4m_140421120 {
struct BGSKeyword;
struct BSScrapArrayKeyword;
struct BGSKeywordForm;

// AddUnique<BGSKeyword const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
void FUN_14004c8a0(BSScrapArrayKeyword* pArray, const BGSKeyword** ppKeyword);

struct BGSKeywordFormVtbl // src: PDB 1.10.155
{
    void* dtr_BaseFormComponent;
    void* GetFormComponentType;
    void* InitializeDataComponent;
    void* ClearDataComponent;
    void* InitComponent;
    void* CopyComponent;
    void* CopyComponent2;
    BGSKeyword* (*GetDefaultKeyword)(BGSKeywordForm* pForm);
};

struct BGSKeywordForm // src: PDB 1.10.155
{
    BGSKeywordFormVtbl* vtable;
    void* keywordFormBase;
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

struct CollectAllKeywordsFunctor // src: PDB 1.10.155
{
    BSScrapArrayKeyword* arOutKeywordA;
};

// BGSKeywordForm::ForEachKeyword<CollectAllKeywordsFunctor>  // src: PDB 1.10.155
void FUN_140421120(BGSKeywordForm* pForm, CollectAllKeywordsFunctor* pFunctor)
{
    const BGSKeyword* keyword;
    unsigned int i = 0;
    for (; i < pForm->uiNumKeywords; ++i)
    {
        keyword = pForm->pKeywordsA[i];
        if (keyword != nullptr)
            FUN_14004c8a0(pFunctor->arOutKeywordA, &keyword);
    }

    if (BGSKeyword* defaultKeyword = pForm->vtable->GetDefaultKeyword(pForm))
    {
        keyword = defaultKeyword;
        FUN_14004c8a0(pFunctor->arOutKeywordA, &keyword);
    }
}
}   // namespace f4m_140421120

// @f4 0x1404211a0
namespace f4m_1404211a0 {
// Release one slot owned by the holder.  The slot holds a pointer that the
// holder consumes (it is passed by address so it can be cleared).
extern "C" void FUN_14004c8a0(void* holder, void** slot);

// A container of pointers whose trailing block is obtained through its
// vtable (slot 7).  src: reasoned name -- destructor-like release helper.
struct ReleaseArray {
    virtual void* vt0() = 0;
    virtual void* vt1() = 0;
    virtual void* vt2() = 0;
    virtual void* vt3() = 0;
    virtual void* vt4() = 0;
    virtual void* vt5() = 0;
    virtual void* vt6() = 0;
    virtual void* tail() = 0;   // vtable + 0x38

    void* reserved;             // 0x8
    void** data;                // 0x10
    uint32_t size;              // 0x18
};

// FUN_1404211a0: release every element of the array, then its trailing block.
void FUN_1404211a0(ReleaseArray* self, void** holder)
{
    void* slot;
    for (uint32_t i = 0; i < self->size; ++i) {
        slot = self->data[i];
        if (slot)
            FUN_14004c8a0(*holder, &slot);
    }
    void* tail = self->tail();
    if (tail) {
        slot = tail;
        FUN_14004c8a0(*holder, &slot);
    }
}
}   // namespace f4m_1404211a0

// @f4 0x140421310
namespace f4m_140421310 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void FUN_14041be80(void* object, CallArgs* args);

void FUN_140421310(Object* object, void* source, uint8_t flag)
{
    CallArgs args;
    args.unknown000 = source;
    args.unknown008 = object;
    args.flagPtr = &flag;
    FUN_14041be80(&object->unknown018, &args);
}
}   // namespace f4m_140421310

// @f4 0x140421340
namespace f4m_140421340 {
// The stack state.  src: PC_PDB_2019
class InventoryStackState
{
public:
    char pad000[0x10];
};

// One inventory stack.  src: PC_PDB_2019
class Stack : public InventoryStackState
{
public:
    Stack* m_pNext;   // 0x10
};

// The inventory item.  src: PC_PDB_2019
class BGSInventoryItem
{
public:
    void* pObject;       // 0x00
    Stack* spStackData;  // 0x08
};

// The lambda's captures.  src: reasoned
struct Functor
{
    InventoryStackState const** m_ppState;   // 0x00
    int* m_pCounter;                         // 0x08
};

// Compares two stack states.  src: PC_PDB_2019
extern "C" bool FUN_1401a5900(InventoryStackState const* a1, InventoryStackState const* a2);

// Visits every stack.  src: PC_PDB_2019 0x140421340
int FUN_140421340(BGSInventoryItem const* self, Functor const* arFunctor)
{
    int result = 1;
    Stack* p = self->spStackData;
    while (p != NULL)
    {
        if (FUN_1401a5900(p, *arFunctor->m_ppState))
            result = 0;
        else
        {
            ++(*arFunctor->m_pCounter);
            result = 1;
        }
        p = p->m_pNext;
        if (result == 1)
            continue;
        break;
    }
    return result;
}
}   // namespace f4m_140421340

// @f4 0x1404214a0
namespace f4m_1404214a0 {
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
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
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
    };

    // BGSInventoryItem::ForEachStack<_lambda_7f190115afd2b238b8f037e066b1602c_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_1404214a0(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_7f190115afd2b238b8f037e066b1602c_: finds out whether no other stack has the same data as one stack (its type
// has no name in C++).
struct UniqueStack7f190115 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (self != &stack && stack.count != 0 && self->HaveEquivalentStackData(&stack)) {
            unique = false;
        }
        return unique ? BSContainer::kContinue : BSContainer::kStop;
    }

    const InventoryStackState*& self;
    bool& unique;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_1404214a0<UniqueStack7f190115>(UniqueStack7f190115& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1404214a0

// @f4 0x1404216e0
namespace f4m_1404216e0 {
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
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};

// src: RTTI
class ExtraDataList {
public:
    // src: modding community (Buffout 4 PDB)
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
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
    };

    // BGSInventoryItem::ForEachStack<_lambda_e49b2a423839891195d279590112f581_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_1404216e0(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_e49b2a423839891195d279590112f581_: finds the index of the stack whose original reference is one reference
// (its type has no name in C++).
struct FindRefStackE49b2a42 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        const BSPointerHandle<TESObjectREFR>& wanted = handle;
        if (stack.extra->GetOriginalReferenceHandle() == wanted) {
            found = index;
        } else {
            ++index;
        }
        return found == -1 ? BSContainer::kContinue : BSContainer::kStop;
    }

    const BSPointerHandle<TESObjectREFR>& handle;
    int32_t& found;
    int32_t& index;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_1404216e0<FindRefStackE49b2a42>(FindRefStackE49b2a42& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1404216e0

// @f4 0x140421870
namespace f4m_140421870 {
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
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* FUN_14008a430();
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Counts the items of an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct CountInventoryFunctor {
    // CountInventoryFunctor::IsPlayable  // src: modding community (Buffout 4 PDB)
    bool FUN_14042ba40(TESBoundObject* object, TBO_InstanceData* instance);

    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (!playableOnly || FUN_14042ba40(object, stack.extra->FUN_14008a430())) {
            if (!equippedOnly || (stack.flags & 7) != 0) {
                uint32_t n = stack.count;
                count += n < 1 ? 1 : n;
            }
        }
        return BSContainer::kContinue;
    }

    TESBoundObject* object;
    int32_t count;      // src: reasoned (+0x8)
    bool playableOnly;  // src: reasoned (+0xc)
    bool equippedOnly;  // src: reasoned (+0xd)
};

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<CountInventoryFunctor>(CountInventoryFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_140421870

// @f4 0x140421930
namespace f4m_140421930 {
// src: reasoned
struct SearchNode {
    uint64_t unknown00;
    uint64_t unknown08;
    SearchNode* next;
    void* form;
    uint32_t value;
};

// src: reasoned
struct SearchList {
    uint64_t unknown00;
    SearchNode* head;
};

// What the search is looking for, and what it found.  src: reasoned
struct SearchState {
    uint32_t id;
    uint32_t unknown04;
    void* found;
    void** source;
    uint32_t misses;
    uint32_t value;
};

uint32_t FUN_14008b800(void* form);

int FUN_140421930(SearchList* list, SearchState* state)
{
    int result = 1;
    SearchNode* node = list->head;
    do {
        if (!node)
            break;
        if (FUN_14008b800(node->form) == state->id) {
            state->found = *state->source;
            state->value = node->value;
            result = 0;
        } else {
            ++state->misses;
            state->found = 0;
            state->value = 0;
            result = 1;
        }
        node = node->next;
    } while (result == 1);
    return result;
}
}   // namespace f4m_140421930

// @f4 0x1404219a0
namespace f4m_1404219a0 {
struct Node_1404219a0 {
    char pad00[0x10];
    Node_1404219a0* next;       // 0x10
    char pad18[8];
    uint32_t amount;            // 0x20
    uint32_t flags;             // 0x24
};

struct Context_1404219a0 {
    void* target;               // 0x00
    void* arg1;                 // 0x08
    void* arg2;                 // 0x10
    char field18[8];            // 0x18
    uint32_t total;             // 0x20
    char pad24[4];
    uint8_t filtered;           // 0x28
};

bool FUN_1401a5980(Node_1404219a0* node, void* a, void* b) throw();
void FUN_14041a1f0(void* target, void* field) throw();

struct List_1404219a0 {
    char pad00[8];
    Node_1404219a0* head;       // 0x08
    int FUN_1404219a0(Context_1404219a0* context);
};

int List_1404219a0::FUN_1404219a0(Context_1404219a0* context)
{
    Node_1404219a0* node = head;
    bool done = false;
    while (!done)
    {
        if (!node)
            done = true;
        else
        {
            if (!context->filtered || (node->flags & 7))
            {
                if (FUN_1401a5980(node, context->arg2, context->arg1))
                {
                    context->total += node->amount;
                    if (context->target)
                        FUN_14041a1f0(context->target, context->field18);
                }
            }
            node = node->next;
        }
    }
    return 1;
}
}   // namespace f4m_1404219a0

// @f4 0x140421c00
namespace f4m_140421c00 {
// One 24-byte slot of the hash table's bucket array.
struct Entry_140421c00 {
    uint64_t m_key;             // +0x00
    uint64_t m_value;           // +0x08
    Entry_140421c00* m_next;    // +0x10
};

// Stand-in for the hash table head (Q5 flagged until include/ has the class).
struct Table_140421c00 {
    uint32_t unk00;             // +0x00
    uint32_t m_bucketCount;     // +0x04
    void* unk08;                // +0x08
    Entry_140421c00* m_end;     // +0x10

    bool FUN_140421c00(Entry_140421c00* buckets, uint32_t hash, const uint64_t* key, uint64_t* out);
};

// Looks up key in the bucket chain of the bucket array and copies the
// matched entry's value into out. Returns whether an entry was found.
bool Table_140421c00::FUN_140421c00(Entry_140421c00* buckets, uint32_t hash,
                                     const uint64_t* key, uint64_t* out)
{
    Entry_140421c00* found = 0;
    if (buckets != 0) {
        Entry_140421c00* e = &buckets[hash & (m_bucketCount - 1)];
        if (e != 0 && e->m_next != 0) {
            uint64_t k = *key;
            for (;;) {
                if (e->m_key == k) {
                    found = e;
                    break;
                }
                e = e->m_next;
                if (e != 0 && e != m_end)
                    continue;
                break;
            }
        }
    }
    bool ok = (found != 0);
    if (ok)
        *out = found->m_value;
    return ok;
}
}   // namespace f4m_140421c00

// @f4 0x140421c70
namespace f4m_140421c70 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_140421c70(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_140421c70

// @f4 0x140421d40
namespace f4m_140421d40 {
// AnimationSystemUtils::GetEventSourcePointersFromGraph<BSAnimationGraphEvent> // src: PDB 1.10.155

extern "C" void FUN_14041d820(void* pGraphManager, void* pFunctor);

bool FUN_140421d40(void** aspGraphManager, void* arpEventSourceA)
{
    void* pPtr = *aspGraphManager;
    if (pPtr != nullptr) {
        struct {
            void* rEventSourceA;
            bool bSuccessful;
        } functor;
        functor.rEventSourceA = arpEventSourceA;
        functor.bSuccessful = false;
        FUN_14041d820(pPtr, &functor);
        return functor.bSuccessful;
    }
    return false;
}
}   // namespace f4m_140421d40

// @f4 0x140421f00
namespace f4m_140421f00 {
struct SubMap_140421f00 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_140421f00* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_140421f00* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_140421d80(SubMap_140421f00* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_140421f00() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_140421f00 {
    void* lock;
    AutoWriteLock_140421f00(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_140421f00() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_140421f00 {
    uint32_t prev;
    AutoTag_140421f00(uint32_t v) {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = v;
    }
    ~AutoTag_140421f00() {
        DAT_146a8c9c0 = prev;
    }
};

struct Handler_140421f00 {
    uint64_t unk00[4];
    SubMap_140421f00* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler_140421f00::Dispatch(void* a2, void* a3) {
    AutoTag_140421f00 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_140421f00(), sizeof(SubMap_140421f00), 0, false);
        SubMap_140421f00* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock_140421f00 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_140421f00(), created, false);
        }
    }
    FUN_140421d80(subMap, a2, a3);
}
}   // namespace f4m_140421f00
