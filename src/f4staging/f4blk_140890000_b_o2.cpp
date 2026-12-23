// src/f4staging/f4blk_140890000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x14089b050
namespace f4m_14089b050 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* FUN_14089c270(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus a 0x20-byte header.
uint32_t FUN_14089b050(SizedSource* source)
{
    return ((FUN_14089c270(source)->size + 3) & ~3u) + 0x20;
}
}   // namespace f4m_14089b050

// @f4 0x14089b070
namespace f4m_14089b070 {
struct UnkStruct_14089c270 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14089c270* FUN_14089c270();

extern "C" uint32_t FUN_14089b070()
{
    UnkStruct_14089c270* ptr = FUN_14089c270();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace f4m_14089b070

// @f4 0x14089b0c0
namespace f4m_14089b0c0 {
void FUN_14089b270(void* apThis);

void* FUN_14089b0c0(void* apThis)
{
	FUN_14089b270(apThis);
	return apThis;
}
}   // namespace f4m_14089b0c0

// @f4 0x14089b130
namespace f4m_14089b130 {
void FUN_14089b270(void* apThis);

void* FUN_14089b130(void* apThis)
{
	FUN_14089b270(apThis);
	return apThis;
}
}   // namespace f4m_14089b130

// @f4 0x14089b150
namespace f4m_14089b150 {
extern void* DAT_142d0e258[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 2 words copied into the object.
struct CopiedWords2 {
    void* words[2];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_14089b150 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    bool flag;  // 38
};

void FUN_1410cb900(CombatBehaviorTreeConditionalNodeView_14089b150* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 2 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_14089b150* FUN_14089b150(CombatBehaviorTreeConditionalNodeView_14089b150* object, const CopiedWords2* words, bool flag)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d0e258;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->flag = flag;
    return object;
}
}   // namespace f4m_14089b150

// @f4 0x14089b1a0
namespace f4m_14089b1a0 {
extern void* DAT_142d0e138[];
void FUN_1410cb900(void* apThis);

void** FUN_14089b1a0(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d0e138;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_14089b1a0

// @f4 0x14089b1e0
namespace f4m_14089b1e0 {
extern char DAT_142d0e0d8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14089b1e0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0e0d8;
    return object;
}
}   // namespace f4m_14089b1e0

// @f4 0x14089b210
namespace f4m_14089b210 {
extern char DAT_142d0e1f8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14089b210(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0e1f8;
    return object;
}
}   // namespace f4m_14089b210

// @f4 0x14089b240
namespace f4m_14089b240 {
extern char DAT_142d0e198;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_14089b240(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0e198;
    return object;
}
}   // namespace f4m_14089b240

// @f4 0x14089b270
namespace f4m_14089b270 {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x20 is described by a layout.
struct LayoutData20 {
    char unk00[0x20];
    char block[1];  // 20
};

DataLayout* FUN_14089c270();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* FUN_14089b270(LayoutData20* object)
{
    DataLayout* layout = FUN_14089c270();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_14089b270

// @f4 0x14089b2f0
namespace f4m_14089b2f0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_14089b2f0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14089b2f0

// @f4 0x14089b310
namespace f4m_14089b310 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeThrow {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeThrow (src: RTTI)
extern const void* const DAT_142d0e070[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Throw": constructor of CombatBehaviorTreeThrow
CombatBehaviorTreeThrow* ConstructCombatBehaviorTreeThrow(CombatBehaviorTreeThrow* tree)
{
    FUN_1410c9500(tree, "Throw");
    tree->vtable = DAT_142d0e070;
    return tree;
}
}   // namespace f4m_14089b310

// @f4 0x14089b350
namespace f4m_14089b350 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14089c270(void* object);

void FUN_14089b350(void* object) {
    PointerArray* children = FUN_14089c270(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14089b350

// @f4 0x14089b3b0
namespace f4m_14089b3b0 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14089c270(void* object);

void FUN_14089b3b0(void* object) {
    PointerArray* children = FUN_14089c270(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14089b3b0

// @f4 0x14089b460
namespace f4m_14089b460 {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* FUN_14089c270(void* object);

void FUN_14089b460(void* object) {
    PointerArray* children = FUN_14089c270(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14089b460

// @f4 0x14089b4c0
namespace f4m_14089b4c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_14089b4c0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_14089b4c0

// @f4 0x14089b5a0
namespace f4m_14089b5a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14089b5a0(void* apArg1, int apArg2)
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
}   // namespace f4m_14089b5a0

// @f4 0x14089b600
namespace f4m_14089b600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14089b600(void* apArg1, int apArg2)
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
}   // namespace f4m_14089b600

// @f4 0x14089b660
namespace f4m_14089b660 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14089b660(void* apArg1, int apArg2)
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
}   // namespace f4m_14089b660

// @f4 0x14089b6c0
namespace f4m_14089b6c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14089b6c0(void* apArg1, int apArg2)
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
}   // namespace f4m_14089b6c0

// @f4 0x14089b720
namespace f4m_14089b720 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14089b720(void* apArg1, int apArg2)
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
}   // namespace f4m_14089b720

// @f4 0x14089b780
namespace f4m_14089b780 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14089b500(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14089b780(void* apArg1, int apArg2)
{
    FUN_14089b500(apArg1, apArg2);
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
}   // namespace f4m_14089b780

// @f4 0x14089b7e0
namespace f4m_14089b7e0 {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* DAT_146a8c8f0;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void FUN_14089b7e0();
    void FUN_14089bc90();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::FUN_14089b7e0()
{
    ThreadState* state = DAT_146a8c8f0;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    FUN_14089bc90();
}
}   // namespace f4m_14089b7e0

// @f4 0x14089b850
namespace f4m_14089b850 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread14089b850 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_14089b7e0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode14089b850 {
    void FUN_14089b850(BehaviorThread14089b850* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode14089b850::FUN_14089b850(BehaviorThread14089b850* thread)
{
    FUN_14089b7e0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_14089b850

// @f4 0x14089b860
namespace f4m_14089b860 {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void FUN_14089b860()
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_14089b860

// @f4 0x14089b890
namespace f4m_14089b890 {
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void FUN_142936d38(void*, int, int);
void FUN_14089b890(Obj* self, int a) { FUN_142936d38(self->m_arr, 0, a); }
}   // namespace f4m_14089b890

// @f4 0x14089b8a0
namespace f4m_14089b8a0 {
// Does nothing (an empty override or callback).
void FUN_14089b8a0()
{
}
}   // namespace f4m_14089b8a0

// @f4 0x14089b8b0
namespace f4m_14089b8b0 {
// Does nothing (an empty override or callback).
void FUN_14089b8b0()
{
}
}   // namespace f4m_14089b8b0

// @f4 0x14089b8c0
namespace f4m_14089b8c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    RecordEntry* Entries()
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint32_t index;
};

extern __declspec(thread) RecordCursor* DAT_146a8c8f0;

struct TraversalState
{
    uint8_t traversalData[0x148];
    uint32_t skipChildren;
};

void FUN_1410c7be0(TraversalState* traversal);
void FUN_1410c7c40(TraversalState* traversal, uint32_t childIndex);

struct TraversalVisitor
{
    uint8_t visitorData[0x28];
    bool (*ShouldVisitChild)();
    void (*VisitRecord)(void* record);
    bool skipChildren;

    void FUN_14089b8c0(TraversalState* traversal);
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBe in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBe)
void TraversalVisitor::FUN_14089b8c0(TraversalState* traversal)
{
    RecordCursor* cursor = DAT_146a8c8f0;
    RecordStorage* storage = cursor->storage;
    VisitRecord(storage->data + storage->Entries()[cursor->index].offset);
    if (ShouldVisitChild())
        return FUN_1410c7c40(traversal, 0);

    if (skipChildren)
        traversal->skipChildren = 1;
    return FUN_1410c7be0(traversal);
}
}   // namespace f4m_14089b8c0

// @f4 0x14089b960
namespace f4m_14089b960 {
struct Source_14089b960
{
    uint64_t unk00;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
};

struct Local_14089b960
{
    uint64_t header;                    
    union {
        uint64_t whole;                 
        uint32_t half;                  
    } payload;                          
};

struct Context_14089b960
{
    uint8_t* buffer;                    
    uint32_t unk08;                     
    uint32_t index;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
    uint64_t unk28;                     
    uint64_t unk30;                     
    uint64_t unk38;                     
    uint64_t unk40;                     
    uint64_t unk48;                     
    uint64_t unk50;                     
    uint64_t unk58;                     
    uint64_t unk60;                     
    uint64_t unk68;                     
    uint64_t unk70;                     
    uint64_t unk78;                     
    uint64_t unk80;                     
    uint64_t unk88;                     
    uint64_t unk90;                     
    uint64_t unk98;                     
    uint64_t unka0;                     
    uint64_t unka8;                     
    uint64_t unkb0;                     
    uint64_t unkb8;                     
    uint64_t unkc0;                     
    uint64_t unkc8;                     
    uint64_t unkd0;                     
    uint64_t unkd8;                     
    uint64_t unke0;                     
    uint64_t unke8;                     
    uint64_t unkf0;                     
    uint64_t unkf8;                     
    uint64_t unk100;                    
    uint64_t unk108;                    
    uint64_t unk110;                    
    uint32_t unk118;                    
    uint32_t unk11c;                    
    uint32_t unk120;                    
    uint32_t unk124;                    
    Context_14089b960* self;            
    uint64_t unk130;                    
    uint64_t unk138;                    
    uint64_t unk140;                    
    uint32_t unk148;                    
};

void FUN_14089ac80(Context_14089b960* context, Local_14089b960* local, uint64_t* data);
void FUN_14086c050(Context_14089b960* context, uint32_t newIndex);
void FUN_1410c7c40(Context_14089b960* context, uint32_t flags);

void FUN_14089b960(Source_14089b960* source, Context_14089b960* context)
{
    Context_14089b960* ctx = context;
    Local_14089b960 local;
    FUN_14089ac80(ctx, &local, &source->unk28);

    uint32_t newIndex = ctx->index + 0x10;
    FUN_14086c050(ctx, newIndex);

    uint32_t* indexSlot = &ctx->index;
    uint32_t oldIndex = *indexSlot;
    *indexSlot = newIndex;
    void** slot = (void**)((&ctx->buffer)[0] + oldIndex);
    slot[0] = ctx->self;
    slot[1] = (void*)ctx->unk130;

    uint32_t tailValue = ctx->unk118;
    ctx->self = ctx;
    --tailValue;
    local.payload.half = tailValue;
    ctx->unk130 = local.payload.whole;

    if (ctx->unk148 != 1)
        FUN_1410c7c40(ctx, 0);
}
}   // namespace f4m_14089b960

// @f4 0x14089bb10
namespace f4m_14089bb10 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_14086c050(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        FUN_14086c050(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void FUN_1410c7c40(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextThrow behaviors run in.  src: RTTI
class CombatBehaviorContextThrow {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextThrow* context = object.Get<CombatBehaviorContextThrow>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->FUN_1410c7c40(0);
        }
    }
}
}   // namespace f4m_14089bb10

// @f4 0x14089bba0
namespace f4m_14089bba0 {
class CombatBehaviorContextBase;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// One entry of the thread's node frame stack.
struct CombatBehaviorStackFrame
{
    const CombatBehaviorTreeNode* pNode;   // 0x00
    uint32_t uiIndex;                      // 0x08
};

struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
};

// Byte stack the behaviour thread pushes its frames and contexts onto.
class CombatBehaviorStack
{
public:
    uint8_t* pBuffer;        // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;         // 0x0C
};

class CombatBehaviorThread
{
public:
    // Reference to an object living on a thread's stack.
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint64_t uiStackIndex;           // 0x08
    };

    CombatBehaviorStack Stack;           // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;            // 0x120
    ObjectPtr ContextPtr;                // 0x128
};

class CombatBehaviorContextThrow
{
public:
    ~CombatBehaviorContextThrow();
};

template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase
{
};

template <class Blackboard>
class CombatStaticBlackboardMemberArray
{
public:
    void* pMemberAllocator;      // 0x00
    void* pMemberData;           // 0x08
    uint32_t uiMemberCapacity;   // 0x10
    uint32_t uiMemberCount;      // 0x14
    uint32_t uiMemberSize;       // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase> > ThrowBlackboardMembers;

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual ~CombatBehaviorTreeCreateContextNodeBase();
    virtual void Enter(CombatBehaviorThread* apThread) const;
    virtual void Execute(CombatBehaviorThread* apThread) const;
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// Pops the saved context pointer, destroys the throw context below it and releases its stack space.
// src: PC_PDB_2019 0x14089bba0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Exit(CombatBehaviorThread* apThread) const
{
    uint8_t* pFrame = apThread->Stack.pBuffer + (apThread->Stack.uiSize - static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr)));
    CombatBehaviorThread::ObjectPtr savedContext = *reinterpret_cast<CombatBehaviorThread::ObjectPtr*>(pFrame);
    apThread->Stack.uiSize -= static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));

    uint32_t uiContextSize = ((BSTSingletonImplicit<ThrowBlackboardMembers>::QInstance().uiMemberSize + 3) & ~3u) + 0x20;
    reinterpret_cast<CombatBehaviorContextThrow*>(apThread->Stack.pBuffer + (apThread->Stack.uiSize - uiContextSize))->~CombatBehaviorContextThrow();

    uint32_t* pStackSize = &apThread->Stack.uiSize;
    *pStackSize -= (uiContextSize + 3) & ~3u;

    apThread->ContextPtr = savedContext;
}
}   // namespace f4m_14089bba0

// @f4 0x14089bc20
namespace f4m_14089bc20 {
extern unsigned DAT_1467347b4;  // _tls_index // src: PDB 1.10.155

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

// src: PDB 1.10.155
union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    __int64 timerIndex;
    char pad138[0x20];
};

// The per-thread combat state pointer slot.
extern __declspec(thread) unsigned int DAT_146a8c8f0;

// src: PDB 1.10.155 (CombatProjectileAimController::StopFiring)
struct CombatProjectileAimController;
extern void __fastcall FUN_140ff2e70(CombatProjectileAimController* controller);

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
};

// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Exit)
void __fastcall FUN_14089bc20(void* self, CombatBehaviorThread* apThread)
{
    ThreadCombatState* state = *(ThreadCombatState**)(unsigned long long*)&DAT_146a8c8f0;
    CombatTimerArray* timers = state->timerArray;
    __int64 timerIndex = state->timerIndex;

    CombatTimerEntry* entries;
    if (timers->flags & 0x80000000u)
        entries = timers->storage.inlineEntries;
    else
        entries = timers->storage.external;

    unsigned targetOffset = entries[(unsigned int)timerIndex].offset;
    unsigned long long address = targetOffset;
    address += *(unsigned long long*)timers;
    CombatProjectileAimController*& controller = *(CombatProjectileAimController**)address;
    if (controller)
        FUN_140ff2e70(controller);

    apThread->Stack.uiSize -= 4;
}
}   // namespace f4m_14089bc20

// @f4 0x14089bc90
namespace f4m_14089bc90 {
struct ScrapStackEntry_14089bc90
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_14089bc90
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_14089bc90* heap;
        ScrapStackEntry_14089bc90 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_14089bc90* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_14089bc90& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack_14089bc90
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_14089bc90 entries; // 010
};

__declspec(thread) extern ScrapStack_14089bc90* DAT_146a8c8f0;

void FUN_1410c7fd0(ScrapStack_14089bc90* stack, bool flag);
void FUN_1410c7be0(ScrapStack_14089bc90* stack);
void FUN_1410c7e40(ScrapStack_14089bc90* stack);

void FUN_14089bc90(void* address)
{
    ScrapStack_14089bc90* stack = DAT_146a8c8f0;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        FUN_1410c7fd0(stack, true);
        FUN_1410c7be0(stack);
    }
    else
    {
        FUN_1410c7e40(stack);
    }
}
}   // namespace f4m_14089bc90

// @f4 0x14089bd00
namespace f4m_14089bd00 {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FUN_140885ea0(Entry* entry, void* key);

Entry* FUN_14089bd00(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FUN_140885ea0(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace f4m_14089bd00

// @f4 0x14089bdc0
namespace f4m_14089bdc0 {
extern int DAT_145a5cc78;
extern unsigned char DAT_145a5cc70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5690();

void* FUN_14089bdc0()
{
    if ((DAT_145a5cc78 & 1) == 0)
    {
        DAT_145a5cc78 = DAT_145a5cc78 | 1;
        FUN_141b41d40(DAT_145a5cc70, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc5690);
    }
    return DAT_145a5cc70;
}
}   // namespace f4m_14089bdc0

// @f4 0x14089be20
namespace f4m_14089be20 {
extern int DAT_145a5cc68;
extern unsigned char DAT_145a5cc60[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc56a0();

void* FUN_14089be20()
{
    if ((DAT_145a5cc68 & 1) == 0)
    {
        DAT_145a5cc68 = DAT_145a5cc68 | 1;
        FUN_141b41d40(DAT_145a5cc60, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(FUN_142bc56a0);
    }
    return DAT_145a5cc60;
}
}   // namespace f4m_14089be20

// @f4 0x14089bf20
namespace f4m_14089bf20 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_14089c270();

int FUN_14089bf20()
{
    Object* obj = FUN_14089c270();
    return obj->field;
}
}   // namespace f4m_14089bf20

// @f4 0x14089bf40
namespace f4m_14089bf40 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* FUN_14089c270(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t FUN_14089bf40(SizedSource* source)
{
    return (FUN_14089c270(source)->size + 3) & ~3u;
}
}   // namespace f4m_14089bf40

// @f4 0x14089bf60
namespace f4m_14089bf60 {
extern int DAT_145a5cc78;
extern unsigned char DAT_145a5cc70[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc5690();

void* FUN_14089bf60()
{
    if ((DAT_145a5cc78 & 1) == 0)
    {
        DAT_145a5cc78 = DAT_145a5cc78 | 1;
        FUN_141b41d40(DAT_145a5cc70, "CombatBehaviorTreeConditionalNode");
        FUN_142936bcc(FUN_142bc5690);
    }
    return DAT_145a5cc70;
}
}   // namespace f4m_14089bf60

// @f4 0x14089bfc0
namespace f4m_14089bfc0 {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorThrow), virtual slot 9:
// returns the lazily built name shared by the behaviour-tree node objects.
extern BSFixedString DAT_145a5cc60;
extern uint32_t DAT_145a5cc68;

void FUN_141b41d40(BSFixedString* text, const char* chars);
void FUN_142936bcc(void (*release)());
void DAT_142bc56a0();

BSFixedString* FUN_14089bfc0()
{
    if ((DAT_145a5cc68 & 1) == 0)
    {
        DAT_145a5cc68 |= 1;
        FUN_141b41d40(&DAT_145a5cc60, "CombatBehaviorTreeNodeObject");
        FUN_142936bcc(DAT_142bc56a0);
    }
    return &DAT_145a5cc60;
}
}   // namespace f4m_14089bfc0
