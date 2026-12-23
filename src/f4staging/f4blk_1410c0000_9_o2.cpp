// src/f4staging/f4blk_1410c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1410c9020
namespace f4m_1410c9020 {
// FUN_1410c9020: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c9020 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

struct SmallArray_1410c9020 {
    void FUN_1410c9020(bool a_freeMemory);

    SmallArrayAllocator_1410c9020 allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray_1410c9020::FUN_1410c9020(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1410c9020

// @f4 0x1410c9060
namespace f4m_1410c9060 {
// FUN_1410c9060: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1410c9060 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
};

struct SmallArray_1410c9060 {
    void FUN_1410c9060(bool a_freeMemory);

    SmallArrayAllocator_1410c9060 allocator;  // 00
    BSTArrayBase              base;       // 108
};

void SmallArray_1410c9060::FUN_1410c9060(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1410c9060

// @f4 0x1410c9160
namespace f4m_1410c9160 {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8_1410c9160(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x28)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace f4m_1410c9160

// @f4 0x1410c9230
namespace f4m_1410c9230 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize8_1410c9230(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x28);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x8);
    entries->size -= count;
}
}   // namespace f4m_1410c9230

// @f4 0x1410c9390
namespace f4m_1410c9390 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c9390(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c9390

// @f4 0x1410c93e0
namespace f4m_1410c93e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c93e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410c93e0

// @f4 0x1410c9430
namespace f4m_1410c9430 {
struct Node_1410c9430
{
    Node_1410c9430* first; 
    uint64_t unk08;        
    Node_1410c9430* next;  
};

struct NodeHolder_1410c9430
{
    Node_1410c9430* head; 
};

struct ItemArray_1410c9430 : BSTArrayHeapAllocator, BSTArrayBase
{
};

ItemArray_1410c9430* FUN_1410c9430(ItemArray_1410c9430* array, NodeHolder_1410c9430* const& holder)
{
    Node_1410c9430* node = holder->head;
    while (node->next != 0)
        node = node->next;

    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Node_1410c9430*));
    if (index != UINT32_MAX)
    {
        Node_1410c9430** slot = static_cast<Node_1410c9430**>(array->data) + index;
        if (slot)
            *slot = node;
    }
    return array;
}
}   // namespace f4m_1410c9430

// @f4 0x1410c94c0
namespace f4m_1410c94c0 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

void FUN_1410cba70(unsigned __int64);

Object* FUN_1410c94c0(Object* apThis)
{
	FUN_1410cba70(apThis->p0->u0);
	return apThis;
}
}   // namespace f4m_1410c94c0

// @f4 0x1410c94f0
namespace f4m_1410c94f0 {
// src: REASONED reads the value at the referenced address.
uintptr_t ReadIndirectValue(const uintptr_t* const* reference) {
    return **reference;
}
}   // namespace f4m_1410c94f0

// @f4 0x1410c9500
namespace f4m_1410c9500 {
extern "C" void* DAT_142d66390;
extern "C" void FUN_141b41d40(void* self);
extern "C" void* FUN_1408a95c0();
extern "C" void FUN_1410c9f80(void* self, void* obj);

struct CombatBehaviorTree_1410c9500 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" CombatBehaviorTree_1410c9500* FUN_1410c9500(CombatBehaviorTree_1410c9500* self)
{
    self->vtable = &DAT_142d66390;
    FUN_141b41d40(&self->unk08);
    self->unk10 = nullptr;
    void* obj = FUN_1408a95c0();
    FUN_1410c9f80(obj, self);
    return self;
}
}   // namespace f4m_1410c9500

// @f4 0x1410c9550
namespace f4m_1410c9550 {
extern "C" void* DAT_142d66390;
extern "C" void FUN_141b41e60(void* self);

struct CombatBehaviorTree_1410c9550 {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void FUN_1410c9550(CombatBehaviorTree_1410c9550* self)
{
    self->vtable = &DAT_142d66390;
    void* p = self->unk10;
    if (p != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
    }
    FUN_141b41e60(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace f4m_1410c9550

// @f4 0x1410c9590
namespace f4m_1410c9590 {
// Always true (a trivial override).
bool FUN_1410c9590()
{
    return true;
}
}   // namespace f4m_1410c9590

// @f4 0x1410c95a0
namespace f4m_1410c95a0 {
uint64_t FUN_141b41d40(uint64_t);
void FUN_141b41fc0(uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);
void FUN_1410c9c20(uint64_t, uint64_t);

uint64_t FUN_1410c95a0(uint64_t argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  value1 = FUN_141b41d40((uint64_t)(auStackX_8));
  FUN_141b41fc0((uint64_t)(argument3 + 8),(uint64_t)(value1));
  FUN_141b41e60((uint64_t)(auStackX_8));
  FUN_1410c9c20((uint64_t)(argument1),(uint64_t)(argument3));
  return argument1;
}
}   // namespace f4m_1410c95a0

// @f4 0x1410c96b0
namespace f4m_1410c96b0 {
// src: RTTI (CombatBehaviorTree, CombatBehaviorTreeNode and CombatBehaviorTreeRootNode vtables)

class CombatBehaviorTreeRootNode;

// Interned, reference-counted string; the pointer names the shared string block.
class BSFixedString
{
public:
    void Set(const char* value);
    const char* c_str() const;

    void* data;  // 0x00
};

// One node of a combat behavior tree.
class CombatBehaviorTreeNode
{
public:
    void* vtable;                       // 0x00
    BSFixedString name;                 // 0x08
    CombatBehaviorTreeNode* parent;     // 0x10
    CombatBehaviorTreeNode** children;  // 0x18
    uint32_t childCount;                // 0x20
    uint32_t unk24;                     // 0x24
};

// The single root node of a behavior tree; it owns the tree's top-level node.
class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode
{
};

// A named combat behavior tree: a root node plus the tree's debug name.
class CombatBehaviorTree
{
public:
    void* vtable;                      // 0x00
    BSFixedString name;                // 0x08
    CombatBehaviorTreeRootNode* root;  // 0x10

    void FUN_1410c96b0(CombatBehaviorTreeNode* child);
};

extern "C" int32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;
extern "C" char DAT_142d662d8;

extern "C" void FUN_141b0f450(void* manager, int32_t* state);
extern "C" void* FUN_141b0efd0(void* manager, size_t size, uint32_t flags, uint32_t align);
extern "C" void FUN_1410cb900(CombatBehaviorTreeNode* node);
extern "C" void FUN_1410cb9e0(CombatBehaviorTreeNode* node, CombatBehaviorTreeNode* child);
extern "C" BSFixedString* FUN_141b41d40(BSFixedString* string, const char* value);
extern "C" BSFixedString* FUN_141b41fc0(BSFixedString* first, BSFixedString* second);
extern "C" void FUN_141b41e60(BSFixedString* string);
extern "C" const char* FUN_141b41fe0(const BSFixedString* string);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Take a block from the shared memory manager, starting it on first use.
inline void* AllocateNode(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, 0);
}

// A new root node with the root vtable, or null when the heap is out of memory.
inline CombatBehaviorTreeRootNode* CreateRootNode()
{
    CombatBehaviorTreeRootNode* node = (CombatBehaviorTreeRootNode*)AllocateNode(sizeof(CombatBehaviorTreeRootNode));
    if (node)
    {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d662d8;
    }
    else
        node = 0;
    return node;
}

inline void BSFixedString::Set(const char* value)
{
    BSFixedString storage;
    BSFixedString* temp = FUN_141b41d40(&storage, value);
    FUN_141b41fc0(this, temp);
    FUN_141b41e60(&storage);
}

inline const char* BSFixedString::c_str() const
{
    return FUN_141b41fe0(this);
}

// Build the root node of this tree and hang the tree's top-level node under it.
void CombatBehaviorTree::FUN_1410c96b0(CombatBehaviorTreeNode* child)
{
    this->root = CreateRootNode();

    char buffer[0x104];
    FormatTextBuffer(buffer, 0x104, "Root - %s", this->name.c_str());
    this->root->name.Set(buffer);

    FUN_1410cb9e0(this->root, child);
}
}   // namespace f4m_1410c96b0

// @f4 0x1410c9930
namespace f4m_1410c9930 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c9930(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c9930

// @f4 0x1410c99b0
namespace f4m_1410c99b0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c99b0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c99b0

// @f4 0x1410c9a40
namespace f4m_1410c9a40 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1410c9a40(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1410c9a40

// @f4 0x1410c9a60
namespace f4m_1410c9a60 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_1410c9a60(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1410c9a60

// @f4 0x1410c9ab0
namespace f4m_1410c9ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c9ab0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410c9ab0

// @f4 0x1410c9b00
namespace f4m_1410c9b00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c9b00(ManagedObject* const& object)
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
}   // namespace f4m_1410c9b00

// @f4 0x1410c9b90
namespace f4m_1410c9b90 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410c9b90: construct the array allocator and base, then return it.
void* FUN_1410c9b90(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410c9b90

// @f4 0x1410c9bb0
namespace f4m_1410c9bb0 {
extern "C" void* DAT_142d66338;
extern "C" void FUN_1410cb900(void* self);
extern "C" void FUN_141b41d70(void* self, void* src);

struct CombatBehaviorTreeLinkNode_1410c9bb0 {
    void* vtable;
    uint8_t unk08[0x20];
    uint8_t unk28[0x20];
};

extern "C" CombatBehaviorTreeLinkNode_1410c9bb0* FUN_1410c9bb0(CombatBehaviorTreeLinkNode_1410c9bb0* self, void* src)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d66338;
    FUN_141b41d70(&self->unk28, src);
    return self;
}
}   // namespace f4m_1410c9bb0

// @f4 0x1410c9bf0
namespace f4m_1410c9bf0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d662d8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1410c9bf0(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d662d8;
    return object;
}
}   // namespace f4m_1410c9bf0

// @f4 0x1410c9c20
namespace f4m_1410c9c20 {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};

void FUN_141b10fd0();
void FUN_141b10d00(void*);

Object* FUN_1410c9c20(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_141b10fd0();
	FUN_141b10d00(&apThis->k10);
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r2 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r2 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r2)];
	if (!v1)
	{
	return apThis;
	}
	v1->u0 = auiArg1;
	return apThis;
	}
	return apThis;
}
}   // namespace f4m_1410c9c20

// @f4 0x1410c9cb0
namespace f4m_1410c9cb0 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);
void FUN_1410cb940(Object* obj);

void FUN_1410c9cb0(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_1410cb940(obj);
}
}   // namespace f4m_1410c9cb0

// @f4 0x1410c9cf0
namespace f4m_1410c9cf0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_1410cb940(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1410c9cf0(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 40);
    FUN_1410cb940(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1410c9cf0

// @f4 0x1410c9d60
namespace f4m_1410c9d60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorTreeRootNode;

void FUN_1410cb940(CombatBehaviorTreeRootNode* object);  // CombatBehaviorTreeRootNode's destructor

// src: RTTI (slot 0 of CombatBehaviorTreeRootNode's vtable, .?AVCombatBehaviorTreeRootNode@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeRootNode* object, unsigned int flags)
{
    FUN_1410cb940(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410c9d60

// @f4 0x1410c9dc0
namespace f4m_1410c9dc0 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(CombatBehaviorTreeNode* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CombatBehaviorTreeNodePtrArray::Add(CombatBehaviorTreeNode* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(CombatBehaviorTreeNode*));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatBehaviorTreeNode**>(data)[index]) CombatBehaviorTreeNode*(item);
    }
    return index;
}
}   // namespace f4m_1410c9dc0

// @f4 0x1410c9e20
namespace f4m_1410c9e20 {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorTreeNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatBehaviorTreeNode*));
}
}   // namespace f4m_1410c9e20

// @f4 0x1410c9ee0
namespace f4m_1410c9ee0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410c9ee0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410c9ee0

// @f4 0x1410c9f30
namespace f4m_1410c9f30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1410c9f30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1410c9f30

// @f4 0x1410c9f80
namespace f4m_1410c9f80 {
struct BSFixedString {
    const char* data;
};

struct CombatBehaviorTree {
    void* vtbl;
    BSFixedString name;
};

struct CombatBehaviorTreeMapEntry {
    BSFixedString key;
    CombatBehaviorTree* value;
    CombatBehaviorTreeMapEntry* next;
};

struct CombatBehaviorTreeMap {
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    CombatBehaviorTreeMapEntry* sentinel;
    void* allocator;
    CombatBehaviorTreeMapEntry* entries;
};

struct CombatBehaviorTreeManager {
    uint64_t pad00;
    CombatBehaviorTreeMap trees;

    void RegisterTree(CombatBehaviorTree* tree);
};

extern "C" void FUN_141b10830(uint32_t* outHash, const char* data, uint32_t seed);
extern "C" bool FUN_1410ca8f0(CombatBehaviorTreeMap* map,
                              CombatBehaviorTreeMapEntry* entries,
                              uint32_t hash,
                              const BSFixedString* key,
                              CombatBehaviorTree* const* value,
                              bool* outInserted);
extern "C" void FUN_1410cb480(CombatBehaviorTreeMap* map);

inline uint32_t ComputeHash(const BSFixedString& key) {
    uint32_t hash;
    FUN_141b10830(&hash, key.data, 0);
    return hash;
}

// src: reasoned
void CombatBehaviorTreeManager::RegisterTree(CombatBehaviorTree* tree) {
    BSFixedString* key = &tree->name;
    CombatBehaviorTreeMap* map = &trees;

    bool found = false;
    uint32_t hash = ComputeHash(*key);
    CombatBehaviorTreeMapEntry* entry =
        map->entries ? &map->entries[hash & (map->size - 1)] : nullptr;
    if (entry && entry->next) {
        do {
            if (entry->key.data == key->data) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != map->sentinel);
    }

    if (!found) {
        bool outInserted;
        uint32_t insertHash = ComputeHash(*key);
        while (!FUN_1410ca8f0(map, map->entries, insertHash, key, &tree, &outInserted)) {
            FUN_1410cb480(map);
        }
    }
}
}   // namespace f4m_1410c9f80
