// src/f4staging/f4blk_1411d0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x1411d8010
namespace f4m_1411d8010 {
// A reference-counted object released through its deleting destructor.
struct RefCounted1411d8010 {
    virtual ~RefCounted1411d8010();

    long refCount;
};

// A pointer together with the reference that keeps it alive.
struct Handle1411d8010 {
    void* pointer;
    RefCounted1411d8010* reference;

    ~Handle1411d8010()
    {
        RefCounted1411d8010* held = reference;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
};

Handle1411d8010 FUN_1402f7bf0(void* source);

// One slot of the per-thread table: an offset from the table base.
struct Slot1411d8010 {
    uint64_t unk00;
    uint32_t offset;
};

// A table of slots with inline storage when the top bit of the size is set.
struct SlotTable1411d8010 {
    char* base;
    uint64_t unk08;
    uint32_t sizeFlags;
    uint32_t unk14;
    union {
        Slot1411d8010* heap;
        Slot1411d8010 local[1];
    } slots;

    Slot1411d8010* Slots() { return (sizeFlags & 0x80000000) ? slots.local : slots.heap; }

    // The address the slot at index points to.
    void* SlotData(uint32_t index) { return base + Slots()[index].offset; }
};

// The per-thread context: the slot table and the current slot index.
struct ThreadContext1411d8010 {
    char pad000[0x128];
    SlotTable1411d8010* table;
    uint64_t index;
};

extern __declspec(thread) ThreadContext1411d8010* DAT_146a8c8f0;

// What the getter hands back: an object whose +0x10 member gives the handle.
struct Source1411d8010 {
    char pad00[0x10];
    char handleSource[8];
};

typedef Source1411d8010** (*Getter1411d8010)(void* slotData);

struct Header1411d8010 {
    uint32_t unk00;
    char pad04[0x18 - 4];
    uint32_t extraSize;
};

// A record written at the reserved place.
struct Record1411d8010 {
    char pad00[0x20];
    void* handlePointer;

    void FUN_14115e800(Source1411d8010* source);
};

struct Buffer1411d8010;

// Where a reserved record lives: the buffer and the offset inside it.
struct Placement1411d8010 {
    Buffer1411d8010* buffer;
    uint32_t offset;
};

// A growable byte buffer: data, capacity and the used size.
struct Buffer1411d8010 {
    Header1411d8010* FUN_141164350();
    void FUN_14086c050(uint32_t size);
    Placement1411d8010 FUN_1411d8010(Getter1411d8010* getter);

    char* data;
    uint32_t capacity;
    uint32_t used;
};

// Reserves room for a record (header plus extra bytes, 4-byte aligned) and fills it from the current thread's slot.
Placement1411d8010 Buffer1411d8010::FUN_1411d8010(Getter1411d8010* getter)
{
    uint32_t size = ((((FUN_141164350()->extraSize + 3) & ~3u) + 0x28) & ~3u) + used;
    FUN_14086c050(size);
    Placement1411d8010 placement;
    uint32_t offset = used;
    placement.buffer = this;
    placement.offset = offset;
    used = size;
    Record1411d8010* record = (Record1411d8010*)(data + offset);
    if (record) {
        ThreadContext1411d8010* context = DAT_146a8c8f0;
        SlotTable1411d8010* table = context->table;
        uint64_t index = context->index;
        Source1411d8010* source = *(*getter)(table->SlotData((uint32_t)index));
        record->FUN_14115e800(source);
        Handle1411d8010 handle = FUN_1402f7bf0(source->handleSource);
        record->handlePointer = handle.pointer;
    }
    return placement;
}
}   // namespace f4m_1411d8010

// @f4 0x1411d8120
namespace f4m_1411d8120 {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void FUN_14086c050(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* FUN_1411d8120(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_1411d8120

// @f4 0x1411d8170
namespace f4m_1411d8170 {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d797c8;

extern void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool flag);
extern void FUN_141b0f450(void* heap, void* state);
extern void FUN_1410cb900(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* FUN_1411d8170(uint64_t* source)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node* node = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (node != 0) {
        FUN_1410cb900(node);
        node->vtable = &DAT_142d797c8;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace f4m_1411d8170

// @f4 0x1411d81f0
namespace f4m_1411d81f0 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state) throw();
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* FUN_1410cb900(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorUsePotion;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::Create();
}   // namespace f4m_1411d81f0

// @f4 0x1411d8260
namespace f4m_1411d8260 {
struct Buffer
{
    uint64_t data;
    uint8_t unknown008[4];
    uint32_t used;
};

struct AllocationInfo
{
    uint8_t unknown000[0x18];
    uint32_t blockSize;
};

const AllocationInfo* FUN_141164350();

void FUN_14115ebd0(uint64_t destination);

void FUN_1411d8260(Buffer* object)
{
    const AllocationInfo* info = FUN_141164350();
    uint32_t block = (info->blockSize + 3) & 0xfffffffc;
    block += 0x28;
    uint64_t destination = object->data + (object->used - block);
    FUN_14115ebd0(destination);
    uint32_t shrink = (block + 3) & 0xfffffffc;
    object->used -= shrink;
}
}   // namespace f4m_1411d8260

// @f4 0x1411d8320
namespace f4m_1411d8320 {
struct UnkStruct_141164350 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141164350* FUN_141164350();

extern "C" uint32_t FUN_1411d8320()
{
    UnkStruct_141164350* ptr = FUN_141164350();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x28;
    return val;
}
}   // namespace f4m_1411d8320

// @f4 0x1411d8340
namespace f4m_1411d8340 {
struct UnkStruct_141164350 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_141164350* FUN_141164350();

extern "C" uint32_t FUN_1411d8340()
{
    UnkStruct_141164350* ptr = FUN_141164350();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x28;
    return val;
}
}   // namespace f4m_1411d8340

// @f4 0x1411d8380
namespace f4m_1411d8380 {
extern void* DAT_142d797c8[];
void FUN_1410cb900(void* apThis);

void** FUN_1411d8380(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d797c8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1411d8380

// @f4 0x1411d83c0
namespace f4m_1411d83c0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d79768;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1411d83c0(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d79768;
    return object;
}
}   // namespace f4m_1411d83c0

// @f4 0x1411d83f0
namespace f4m_1411d83f0 {
struct DispatchObject1411d83f0 { const void* dispatch; };
extern const char DAT_142d79888[];
void FUN_1410cb900(DispatchObject1411d83f0* self);

DispatchObject1411d83f0* FUN_1411d83f0(DispatchObject1411d83f0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d79888;
    return self;
}
}   // namespace f4m_1411d83f0

// @f4 0x1411d8420
namespace f4m_1411d8420 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d79828[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411d8420();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411d8420()
{
    FUN_1410cb900(this);
    vftable = DAT_142d79828;
    return this;
}
}   // namespace f4m_1411d8420

// @f4 0x1411d8450
namespace f4m_1411d8450 {
void FUN_14115e7d0(void* apThis);

void* FUN_1411d8450(void* apThis)
{
	FUN_14115e7d0(apThis);
	return apThis;
}
}   // namespace f4m_1411d8450

// @f4 0x1411d8470
namespace f4m_1411d8470 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUsePotion {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeUsePotion (src: RTTI)
extern const void* const DAT_142d796c0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "UsePotion": constructor of CombatBehaviorTreeUsePotion
CombatBehaviorTreeUsePotion* ConstructCombatBehaviorTreeUsePotion(CombatBehaviorTreeUsePotion* tree)
{
    FUN_1410c9500(tree, "UsePotion");
    tree->vtable = DAT_142d796c0;
    return tree;
}
}   // namespace f4m_1411d8470

// @f4 0x1411d8500
namespace f4m_1411d8500 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextUsePotion;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextUsePotion@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1411d8500

// @f4 0x1411d8560
namespace f4m_1411d8560 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct CombatBehaviorTreeNode
{
    CombatBehaviorTreeNode* FUN_1411d8560(uint32_t deleteFlags);
};

void FUN_1410cb940(CombatBehaviorTreeNode* node);

CombatBehaviorTreeNode* CombatBehaviorTreeNode::FUN_1411d8560(uint32_t deleteFlags)
{
    FUN_1410cb940(this);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1411d8560

// @f4 0x1411d85c0
namespace f4m_1411d85c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411d85c0(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411d85c0

// @f4 0x1411d8620
namespace f4m_1411d8620 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411d8620(void* apArg1, int apArg2)
{
    FUN_1410cb940(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411d8620

// @f4 0x1411d8680
namespace f4m_1411d8680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14115ebd0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1411d8680(void* apArg1, int apArg2)
{
    FUN_14115ebd0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1411d8680

// @f4 0x1411d86e0
namespace f4m_1411d86e0 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1411d86e0 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_141163340(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1411d86e0 {
    void FUN_1411d86e0(BehaviorThread1411d86e0* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1411d86e0::FUN_1411d86e0(BehaviorThread1411d86e0* thread)
{
    FUN_141163340(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1411d86e0

// @f4 0x1411d86f0
namespace f4m_1411d86f0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorUsePotion;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411d86f0

// @f4 0x1411d8720
namespace f4m_1411d8720 {
// The key of an entry: an index and its padding to eight bytes.  src: reasoned name
struct EntryKey {
    uint32_t index;  // 0x00
    uint32_t pad;    // 0x04
};

// A chain node: the owning object and its key.  src: reasoned name
struct ChainNode {
    void* owner;     // 0x00
    EntryKey key;    // 0x08
};

// The insertion slot returned by the lookup step.  src: reasoned name
struct Insertion {
    void* table;     // 0x00
    EntryKey key;    // 0x08
};

// The growable table that owns the chain.  src: reasoned name
struct ChainTable {
    void* data;                    // 0x000
    unsigned char unknown08[4];    // 0x008
    uint32_t size;                 // 0x00c
    unsigned char unknown10[0x108];// 0x010
    uint32_t field118;             // 0x118
    unsigned char unknown11c[0x0c];// 0x11c
    ChainNode node;                // 0x128
    unsigned char unknown138[0x10];// 0x138
    uint32_t field148;             // 0x148
};

extern "C" void FUN_1411d8010(ChainTable* table, Insertion* insertion, const void* key);
extern "C" void FUN_14086c050(ChainTable* table, uint32_t size);
extern "C" void FUN_1410c7c40(ChainTable* table, uint32_t value);

// Appends the table's current chain node to its storage and restarts the chain.
// src: reasoned name
void AppendChainNode(const void* key, ChainTable* table)
{
    Insertion insertion;
    FUN_1411d8010(table, &insertion, (const char*)key + 0x28);
    uint32_t newSize = table->size + 0x10;
    FUN_14086c050(table, newSize);
    uint32_t* pSize = &table->size;
    uint32_t oldSize = *pSize;
    *pSize = newSize;
    void** pp = &table->data;
    char* slot = (char*)*pp;
    ChainNode* out = (ChainNode*)(slot + oldSize);
    out->owner = table->node.owner;
    out->key = table->node.key;
    table->node.owner = table;
    insertion.key.index = table->field118 - 1;
    table->node.key = insertion.key;
    if (table->field148 != 1)
        FUN_1410c7c40(table, 0);
}
}   // namespace f4m_1411d8720

// @f4 0x1411d88a0
namespace f4m_1411d88a0 {
struct Index_1411d88a0
{
    Index_1411d88a0() {}
    explicit Index_1411d88a0(uint32_t v) : value(v) {}
    uint32_t value;
    uint32_t extra;
};

struct Frame_1411d88a0
{
    Frame_1411d88a0() {}
    Frame_1411d88a0(void* o, uint32_t i) : owner(o), index(i) {}
    void* owner;
    Index_1411d88a0 index;
};

struct Stack_1411d88a0
{
    char* data;                 // 0x00
    uint32_t capacity;          // 0x08
    uint32_t top;               // 0x0C

    void* Allocate(uint32_t size)
    {
        uint32_t newTop = top + size;
        FUN_14086c050(this, newTop);
        char* result = data + top;
        top = newTop;
        return result;
    }
    static void FUN_14086c050(Stack_1411d88a0* stack, uint32_t size);
};

struct Ctx_1411d88a0
{
    Stack_1411d88a0 stack;      // 0x000
    char pad10[0x118 - 0x10];
    uint32_t count;             // 0x118
    char pad11c[0x128 - 0x11c];
    Frame_1411d88a0 current;    // 0x128
    char pad138[0x148 - 0x138];
    int state;                  // 0x148
};

void FUN_1410c7c40(Ctx_1411d88a0* ctx, int arg);

void FUN_1411d88a0(void* node, Ctx_1411d88a0* ctx)
{
    Frame_1411d88a0* saved = (Frame_1411d88a0*)ctx->stack.Allocate(sizeof(Frame_1411d88a0));
    *saved = ctx->current;
    ctx->current = Frame_1411d88a0(ctx, ctx->count - 1);
    if (ctx->state != 1)
        FUN_1410c7c40(ctx, 0);
}
}   // namespace f4m_1411d88a0

// @f4 0x1411d8920
namespace f4m_1411d8920 {
// The context a node replaces while it runs.
struct BehaviorContextRef
{
    void* context;
    void* owner;
};

// Type information of a behavior context.
struct BehaviorContextType
{
    uint8_t pad00[0x18];
    uint32_t size;  // 0x18
};

struct UsePotionContext;

BehaviorContextType* FUN_141164350();
void FUN_14115ebd0(UsePotionContext* context);

// Behavior tree execution stack: frames live at base + offset, growing upwards.
struct BehaviorTreeStack
{
    uint8_t* base;
    uint32_t unk08;
    volatile uint32_t top;  // 0x0c
    uint8_t pad10[0x118];
    BehaviorContextRef currentContext;  // 0x128

    // Removes the most recently pushed value of type T and returns it.
    template <class T>
    T Pop()
    {
        uint32_t offset = top;
        offset += (uint32_t)-(int32_t)sizeof(T);
        T* slot = (T*)(base + offset);
        T value = *slot;
        top = offset;
        return value;
    }

    // Drops size bytes (rounded up to four) from the top.
    void Discard(uint32_t size)
    {
        top -= (size + 3) & ~3u;
    }
};

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>.
struct CreateUsePotionContextNode
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void FUN_1411d8920(BehaviorTreeStack* stack);
};

// Leaves the node: pops the saved context reference, destroys the context it created, and restores the saved one.
// Real name: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Exit  // src: PDB 1.10.155
void CreateUsePotionContextNode::FUN_1411d8920(BehaviorTreeStack* stack)
{
    BehaviorContextRef saved = stack->Pop<BehaviorContextRef>();
    uint32_t size = ((FUN_141164350()->size + 3) & ~3u) + 0x28;
    FUN_14115ebd0((UsePotionContext*)(stack->base + (stack->top - size)));
    stack->Discard(size);
    stack->currentContext = saved;
}
}   // namespace f4m_1411d8920

// @f4 0x1411d89a0
namespace f4m_1411d89a0 {
// CombatBehaviorUsePotion, virtual function slot 3 of its
// CombatBehaviorTreeNodeObjectBase part (RTTI): adjusts the child counter
// at +0x0C of the node it is given, by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void FUN_1411d89a0(void* node);
};

void CombatBehaviorTreeNodeObjectBase::FUN_1411d89a0(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace f4m_1411d89a0

// @f4 0x1411d89b0
namespace f4m_1411d89b0 {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* FUN_1411d89b0(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace f4m_1411d89b0

// @f4 0x1411d89e0
namespace f4m_1411d89e0 {
extern int DAT_145ada4e8;
extern unsigned char DAT_145ada4e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed780();

void* FUN_1411d89e0()
{
    if ((DAT_145ada4e8 & 1) == 0)
    {
        DAT_145ada4e8 = DAT_145ada4e8 | 1;
        FUN_141b41d40(DAT_145ada4e0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed780);
    }
    return DAT_145ada4e0;
}
}   // namespace f4m_1411d89e0

// @f4 0x1411d8ae0
namespace f4m_1411d8ae0 {
extern int DAT_145ada4e8;
extern unsigned char DAT_145ada4e0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bed780();

void* FUN_1411d8ae0()
{
    if ((DAT_145ada4e8 & 1) == 0)
    {
        DAT_145ada4e8 = DAT_145ada4e8 | 1;
        FUN_141b41d40(DAT_145ada4e0, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bed780);
    }
    return DAT_145ada4e0;
}
}   // namespace f4m_1411d8ae0

// @f4 0x1411d8c40
namespace f4m_1411d8c40 {
void FUN_14086c050(void*, int);

void FUN_1411d8c40(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    FUN_14086c050(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace f4m_1411d8c40

// @f4 0x1411d8c70
namespace f4m_1411d8c70 {
extern "C" void FUN_14115f890(void* self, void* arg);
extern "C" void FUN_140d09aa0(void* self, void* arg, uint32_t flags);

extern "C" void FUN_1411d8c70(void* self, void* param2, void* param3)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(param2);
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint64_t*>(obj)) + *reinterpret_cast<uint32_t*>(obj + 0x120);
    FUN_14115f890(base, param3);
    void* field = *reinterpret_cast<void**>(base + 0x20);
    FUN_140d09aa0(param3, field, 0);
}
}   // namespace f4m_1411d8c70

// @f4 0x1411d8cb0
namespace f4m_1411d8cb0 {
// Does nothing (an empty override or callback).
void FUN_1411d8cb0()
{
}
}   // namespace f4m_1411d8cb0

// @f4 0x1411d8cc0
namespace f4m_1411d8cc0 {
struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// Makes the current node's parent the running thread's current node.
void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent.
void FUN_1411d8cc0(void* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1411d8cc0

// @f4 0x1411d8cf0
namespace f4m_1411d8cf0 {
extern __declspec(thread) void* volatile DAT_146a8c8f0;
void CreateContextNode_UsePotion_SyncThreadSlot() { DAT_146a8c8f0 = DAT_146a8c8f0; }
}   // namespace f4m_1411d8cf0

// @f4 0x1411d8d20
namespace f4m_1411d8d20 {
bool FUN_1411d8d20(void *, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x20) == 1;
}
}   // namespace f4m_1411d8d20

// @f4 0x1411d8d30
namespace f4m_1411d8d30 {
class CombatBehaviorUsePotion;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool FUN_1410bf220(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool FUN_1411d8d30(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>* node, CombatBehaviorThread* thread)
{
    return FUN_1410bf220(thread);
}
}   // namespace f4m_1411d8d30

// @f4 0x1411d8d40
namespace f4m_1411d8d40 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1411d8d40(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1411d8d40

// @f4 0x1411d8d60
namespace f4m_1411d8d60 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1411d8d60(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1411d8d60

// @f4 0x1411d8da0
namespace f4m_1411d8da0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1411d8da0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1411d8da0

// @f4 0x1411d8db0
namespace f4m_1411d8db0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1411d8db0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1411d8db0

// @f4 0x1411d8e00
namespace f4m_1411d8e00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1411d8e00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1411d8e00

// @f4 0x1411d8e50
namespace f4m_1411d8e50 {
class ObjectRefHandle
{
public:
    ObjectRefHandle(const ObjectRefHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESObjectREFR
{
public:
    ObjectRefHandle FUN_140d89690();
};

struct CombatPathParams
{
    uint32_t flags;
    uint32_t unk04;
};

extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d08e58[];
extern long DAT_145c08e70;

struct PathTarget
{
    ObjectRefHandle target;
    uint32_t unk04;
    void* unk08;

    void Init()
    {
        target.handle = 0;
        unk04 = 0;
        unk08 = 0;
    }
};

struct FloatPair
{
    float first;
    float second;

    void Init()
    {
        first = -3.402823466e+38f;
        second = -3.402823466e+38f;
    }
};

class CombatPath
{
public:
    const void* const* vtable;
    long refCount;
    uint32_t unk0C;
    PathTarget target;
    FloatPair unk20;
    FloatPair unk28;
    void* unk30;
    uint32_t flags;

    CombatPath* FUN_1411d8e50(TESObjectREFR* ref, CombatPathParams params);
};

// Constructs the path for ref (NiRefObject base, then the CombatPath fields).
CombatPath* CombatPath::FUN_1411d8e50(TESObjectREFR* ref, CombatPathParams params)
{
    vtable = DAT_142c4cc38;
    refCount = 0;
    _InterlockedIncrement(&DAT_145c08e70);
    vtable = DAT_142d08e58;
    target.Init();
    unk20.Init();
    unk30 = 0;
    unk28.Init();
    flags = params.flags & 0xFFF8;
    target.target = ref->FUN_140d89690();
    return this;
}
}   // namespace f4m_1411d8e50

// @f4 0x1411d8f80
namespace f4m_1411d8f80 {
class CombatPath;

// Told about a combat path's progress; the listeners of a path form a list (names assumed).
class CombatPathListener
{
public:
    virtual ~CombatPathListener();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void HandlePathUpdate(CombatPath* apPath);   // slot 7

    void* pUnknown08;
    CombatPathListener* pNext;   // 0x10
};

// src: PC_PDB_2019 (CombatPath: its state at 0x14, the previous state at 0x18, the listeners at 0x30; state values
// named from their use)
class CombatPath
{
public:
    enum STATE
    {
        STATE_NONE = 0,
        STATE_MOVING_FIRST = 1,
        STATE_WAITING = 4,
        STATE_RETRY = 6,
        STATE_PATHING = 7,
        STATE_FAILED = 9,
    };

    virtual ~CombatPath();
    virtual void Unknown008();
    virtual void Unknown010();
    virtual void Unknown018();
    virtual void Unknown020();
    virtual void Unknown028();
    virtual void Unknown030();
    virtual void Unknown038();
    virtual void Unknown040();
    virtual void Unknown048();
    virtual void Unknown050();
    virtual void Unknown058();
    virtual void Unknown060();
    virtual void Unknown068();
    virtual void Unknown070();
    virtual void Unknown078();
    virtual void Unknown080();
    virtual void Unknown088();
    virtual void Unknown090();
    virtual void Unknown098();
    virtual void Unknown0a0();
    virtual void Unknown0a8();
    virtual void UpdateMovement();   // slot 22 (+0xb0, name assumed)

    virtual void Update();

protected:
    void UpdatePathState();
    void StopMoving(float afTime);
    void SetState(STATE aeState);
    void RetryPath();

    bool IsMoving() const { return eState >= 1 && eState <= 4; }

    // Lets every listener know the path was updated.
    void NotifyListeners()
    {
        CombatPathListener* pListener = pListeners;
        while (pListener)
        {
            CombatPathListener* pNext = pListener->pNext;
            pListener->HandlePathUpdate(this);
            pListener = pNext;
        }
    }

    char cPathData08[0x14 - 0x8];
    STATE eState;                       // 0x14
    STATE ePreviousState;               // 0x18
    char cPathData1c[0x30 - 0x1c];
    CombatPathListener* pListeners;     // 0x30
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    CombatPath::STATE UpdatePath(const CombatPath* apPath);
};

extern CombatPathManager* DAT_145a5c770;   // the combat path manager
extern const float DAT_142c4b1f0;          // the time to stop over

// Moves the path on by its state.
// src: PC_PDB_2019 0x1411d8f80
void CombatPath::Update()
{
    const STATE eCurrentState = eState;
    ePreviousState = eCurrentState;
    if (IsMoving() & (eCurrentState != STATE_WAITING))
    {
        UpdatePathState();
        if (IsMoving())
        {
            UpdateMovement();
            NotifyListeners();
        }
        else
        {
            StopMoving(DAT_142c4b1f0);
        }
    }
    else if (eCurrentState == STATE_WAITING)
    {
        NotifyListeners();
    }
    else if (eCurrentState == STATE_PATHING)
    {
        const STATE eNewState = DAT_145a5c770->UpdatePath(this);
        if (eNewState == STATE_RETRY)
            RetryPath();
        else
            SetState(eNewState);
    }
    else if (eCurrentState == STATE_FAILED)
    {
        RetryPath();
    }
}
}   // namespace f4m_1411d8f80
