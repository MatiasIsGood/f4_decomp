// src/f4staging/f4blk_140890000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140895090
namespace f4m_140895090 {
class ResultSource;
class ResultValue;

ResultValue* FUN_14108b190(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void FUN_140895090(ResultSource* source, ResultValue** out)
{
    *out = FUN_14108b190(source);
}
}   // namespace f4m_140895090

// @f4 0x1408950e0
namespace f4m_1408950e0 {
void FUN_1408957e0(void* apThis);

void* FUN_1408950e0(void* apThis)
{
	FUN_1408957e0(apThis);
	return apThis;
}
}   // namespace f4m_1408950e0

// @f4 0x140895100
namespace f4m_140895100 {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* DAT_146a8c8f0;
extern int DAT_145a5cad8;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_140897680();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_140895100(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_140897680;
    FUN_14087a350(context->manager->target, DAT_145a5cad8, &request);
    return object;
}
}   // namespace f4m_140895100

// @f4 0x140895210
namespace f4m_140895210 {
void FUN_1408957e0(void* apThis);

void* FUN_140895210(void* apThis)
{
	FUN_1408957e0(apThis);
	return apThis;
}
}   // namespace f4m_140895210

// @f4 0x140895230
namespace f4m_140895230 {
extern void* DAT_142d0de88[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 3 words copied into the object.
struct CopiedWords3 {
    void* words[3];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView_140895230 {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    bool flag;  // 40
};

void FUN_1410cb900(CombatBehaviorTreeConditionalNodeView_140895230* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 3 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView_140895230* FUN_140895230(CombatBehaviorTreeConditionalNodeView_140895230* object, const CopiedWords3* words, bool flag)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d0de88;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->copied2 = words->words[2];
    object->flag = flag;
    return object;
}
}   // namespace f4m_140895230

// @f4 0x140895290
namespace f4m_140895290 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d0dee8;

struct FUN_140895290_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

extern "C" FUN_140895290_Struct* FUN_140895290(FUN_140895290_Struct* self, void** src, uint8_t flag)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d0dee8;
    self->unk28 = *reinterpret_cast<uint64_t*>(src);
    self->unk30 = flag;
    return self;
}
}   // namespace f4m_140895290

// @f4 0x1408952e0
namespace f4m_1408952e0 {
extern void* DAT_142d0d648[];
void FUN_1410cb900(void* apThis);

void** FUN_1408952e0(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d0d648;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1408952e0

// @f4 0x140895320
namespace f4m_140895320 {
extern char DAT_142d0d5e8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895320(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d5e8;
    return object;
}
}   // namespace f4m_140895320

// @f4 0x140895350
namespace f4m_140895350 {
extern char DAT_142d0d708;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895350(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d708;
    return object;
}
}   // namespace f4m_140895350

// @f4 0x140895380
namespace f4m_140895380 {
extern char DAT_142d0d7c8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895380(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d7c8;
    return object;
}
}   // namespace f4m_140895380

// @f4 0x1408953b0
namespace f4m_1408953b0 {
extern char DAT_142d0da08;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408953b0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0da08;
    return object;
}
}   // namespace f4m_1408953b0

// @f4 0x1408953e0
namespace f4m_1408953e0 {
extern char DAT_142d0d888;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408953e0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d888;
    return object;
}
}   // namespace f4m_1408953e0

// @f4 0x140895410
namespace f4m_140895410 {
struct CombatBehaviorNode {
    const void* const* dispatch;
};

extern "C" {
    extern const void* const DAT_142d0db88[];
    void FUN_1410cb900(CombatBehaviorNode*);
}

CombatBehaviorNode* FUN_140895410(CombatBehaviorNode* node)
{
    FUN_1410cb900(node);
    node->dispatch = DAT_142d0db88;
    return node;
}
}   // namespace f4m_140895410

// @f4 0x140895440
namespace f4m_140895440 {
extern char DAT_142d0ddc8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895440(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0ddc8;
    return object;
}
}   // namespace f4m_140895440

// @f4 0x140895470
namespace f4m_140895470 {
extern char DAT_142d0dd08;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895470(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0dd08;
    return object;
}
}   // namespace f4m_140895470

// @f4 0x1408954a0
namespace f4m_1408954a0 {
extern char DAT_142d0dac8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408954a0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0dac8;
    return object;
}
}   // namespace f4m_1408954a0

// @f4 0x1408954d0
namespace f4m_1408954d0 {
extern char DAT_142d0d948;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408954d0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d948;
    return object;
}
}   // namespace f4m_1408954d0

// @f4 0x140895500
namespace f4m_140895500 {
extern char DAT_142d0dc48;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895500(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0dc48;
    return object;
}
}   // namespace f4m_140895500

// @f4 0x140895530
namespace f4m_140895530 {
extern char DAT_142d0d6a8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895530(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d6a8;
    return object;
}
}   // namespace f4m_140895530

// @f4 0x140895560
namespace f4m_140895560 {
extern char DAT_142d0d768;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895560(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d768;
    return object;
}
}   // namespace f4m_140895560

// @f4 0x140895590
namespace f4m_140895590 {
extern char DAT_142d0d9a8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895590(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d9a8;
    return object;
}
}   // namespace f4m_140895590

// @f4 0x1408955c0
namespace f4m_1408955c0 {
extern char DAT_142d0d828;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408955c0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d828;
    return object;
}
}   // namespace f4m_1408955c0

// @f4 0x1408955f0
namespace f4m_1408955f0 {
extern char DAT_142d0db28;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408955f0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0db28;
    return object;
}
}   // namespace f4m_1408955f0

// @f4 0x140895620
namespace f4m_140895620 {
extern char DAT_142d0dd68;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895620(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0dd68;
    return object;
}
}   // namespace f4m_140895620

// @f4 0x140895650
namespace f4m_140895650 {
extern char DAT_142d0dca8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895650(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0dca8;
    return object;
}
}   // namespace f4m_140895650

// @f4 0x140895680
namespace f4m_140895680 {
extern char DAT_142d0da68;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140895680(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0da68;
    return object;
}
}   // namespace f4m_140895680

// @f4 0x1408956b0
namespace f4m_1408956b0 {
extern char DAT_142d0d8e8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408956b0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0d8e8;
    return object;
}
}   // namespace f4m_1408956b0

// @f4 0x1408956e0
namespace f4m_1408956e0 {
extern char DAT_142d0dbe8;

struct VtableObject {
    void* vtable;
};

void FUN_1410cb900(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1408956e0(VtableObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d0dbe8;
    return object;
}
}   // namespace f4m_1408956e0

// @f4 0x140895710
namespace f4m_140895710 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_140895710 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d0de28[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGun@@P81@EBA?AW4ATTACK_TYPE@1@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_140895710* ConstructCombatBehaviorTreeValueNodeT_140895710(CombatBehaviorTreeValueNodeT_140895710* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d0de28;
    object->expression = expression;
    return object;
}
}   // namespace f4m_140895710

// @f4 0x140895760
namespace f4m_140895760 {
extern "C" {
    void FUN_1409b3c00(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_140895760(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    FUN_1409b3c00(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_140895760

// @f4 0x1408957e0
namespace f4m_1408957e0 {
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

// src: reasoned name. An object whose data block at +0x40 is described by a layout.
struct LayoutData40 {
    char unk00[0x40];
    char block[1];  // 40
};

DataLayout* FUN_140898ec0();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* FUN_1408957e0(LayoutData40* object)
{
    DataLayout* layout = FUN_140898ec0();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1408957e0

// @f4 0x140895860
namespace f4m_140895860 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140895860(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140895860

// @f4 0x140895910
namespace f4m_140895910 {
void FUN_140895100(char* part);  // sets up the part

// src: reasoned name (a constructor, written out). Sets up the part at +1 and returns the object.
char* FUN_140895910(char* object)
{
    FUN_140895100(object + 1);
    return object;
}
}   // namespace f4m_140895910

// @f4 0x140895930
namespace f4m_140895930 {
extern "C" {
    void FUN_140895100(char* base);
    extern float DAT_145c08da0;
    extern float DAT_145c08da4;
    extern float DAT_145c08da8;
}

struct Obj {
    char unk00;
    char unk01;
    __int64 unk08;
    float f10;
    float f14;
    float f18;
};

// FUN_140895930: constructs an object with a tagged virtual-base pointer.
Obj* FUN_140895930(Obj* self)
{
    FUN_140895100(reinterpret_cast<char*>(self) + 1);
    self->unk08 = 0;
    self->f10 = DAT_145c08da0;
    self->f14 = DAT_145c08da4;
    self->f18 = DAT_145c08da8;
    return self;
}
}   // namespace f4m_140895930

// @f4 0x1408959f0
namespace f4m_1408959f0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGun {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeGun (src: RTTI)
extern const void* const DAT_142d0d488[];
// tree name "Gun"
extern const char DAT_142c53014[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Gun": constructor of CombatBehaviorTreeGun
CombatBehaviorTreeGun* ConstructCombatBehaviorTreeGun(CombatBehaviorTreeGun* tree)
{
    FUN_1410c9500(tree, DAT_142c53014);
    tree->vtable = DAT_142d0d488;
    return tree;
}
}   // namespace f4m_1408959f0

// @f4 0x140895ae0
namespace f4m_140895ae0 {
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

PointerArray* FUN_140898ec0(void* object);

void FUN_140895ae0(void* object) {
    PointerArray* children = FUN_140898ec0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140895ae0

// @f4 0x140895b40
namespace f4m_140895b40 {
// The thread-local pointer at offset 0x8f0 holds the per-thread context used here.
extern __declspec(thread) void* DAT_146a8c8f0;
extern uint32_t DAT_145a5cad8;

uint64_t FUN_1409b3c00(void* out, void* context, uint64_t index);
uint64_t FUN_14087ecd0(void* object, uint32_t mode, uint64_t value);

struct LocalResult {
    uint64_t first;
    uint64_t second;
};

void FUN_140895b40(uint64_t count) {
    void* context = DAT_146a8c8f0;
    uint64_t index = count ? count - 1 : 0;
    void* holder = *reinterpret_cast<void**>(reinterpret_cast<char*>(context) + 0x158);
    void* object = *reinterpret_cast<void**>(reinterpret_cast<char*>(holder) + 0x68);
    LocalResult local;
    uint64_t value = FUN_1409b3c00(&local, context, index);
    FUN_14087ecd0(object, DAT_145a5cad8, value);
}
}   // namespace f4m_140895b40

// @f4 0x140895ba0
namespace f4m_140895ba0 {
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

PointerArray* FUN_140898ec0(void* object);

void FUN_140895ba0(void* object) {
    PointerArray* children = FUN_140898ec0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140895ba0

// @f4 0x140895dc0
namespace f4m_140895dc0 {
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

PointerArray* FUN_140898ec0(void* object);

void FUN_140895dc0(void* object) {
    PointerArray* children = FUN_140898ec0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_140895dc0

// @f4 0x140895e20
namespace f4m_140895e20 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140895e20(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140895e20

// @f4 0x140895e80
namespace f4m_140895e80 {
// addr: 0x140895e80
// src: PC_PDB_2019 0x140895e80
// src: public symbol name, PC_PDB_2019 0x140895e80
class NiRefObject_140895e80
{
public:
    virtual ~NiRefObject_140895e80();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount()
    {
        long n = _InterlockedDecrement(&m_uiRefCount);
        if (n == 0)
            DeleteThis();
    }
};

class CombatObject_140895e80
{
public:
    virtual ~CombatObject_140895e80();
    volatile long iRefCount;
};

struct BlackboardMember_140895e80
{
    struct VTable_140895e80
    {
        void* slots[4];
        void (*Destroy)(BlackboardMember_140895e80* self, void* apData); // +0x20
    };
    VTable_140895e80* vtbl;
    char pad08[8];
    unsigned int uiOffset; // +0x10
};

struct SingletonArray_140895e80
{
    BlackboardMember_140895e80** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

struct SingletonArray_140898ec0;
SingletonArray_140898ec0* GetSingletonArray_140898ec0() throw();

class CombatBehaviorContextGun_140895e80
{
public:
    void FUN_140895e80() throw();
    char pad00[0x10];
    NiRefObject_140895e80* spA;
    NiRefObject_140895e80* spB;
    char pad20[0x10];
    CombatObject_140895e80* spC;
    char pad38[8];
};

void CombatBehaviorContextGun_140895e80::FUN_140895e80() throw()
{
    CombatObject_140895e80* c = spC;
    if (c && _InterlockedDecrement(&c->iRefCount) == 0)
        delete c;
    NiRefObject_140895e80* b = spB;
    if (b)
        b->DecRefCount();
    NiRefObject_140895e80* a = spA;
    if (a)
        a->DecRefCount();
    SingletonArray_140895e80* pArray = reinterpret_cast<SingletonArray_140895e80*>(GetSingletonArray_140898ec0());
    if (pArray->uiSize)
    {
        for (unsigned int i = 0; i < pArray->uiSize; ++i)
        {
            BlackboardMember_140895e80* pMember = pArray->pData[i];
            pMember->vtbl->Destroy(pMember, (char*)this + pMember->uiOffset);
        }
    }
}
}   // namespace f4m_140895e80

// @f4 0x140895f20
namespace f4m_140895f20 {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* DAT_146a8c8f0;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* FUN_1409b3c00(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void FUN_14087ecd0(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t DAT_145a5cad8;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_140895f20(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = DAT_146a8c8f0;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145a5cad8, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_140895f20

// @f4 0x140895f80
namespace f4m_140895f80 {
extern "C" unsigned DAT_1467347b4;
extern "C" unsigned DAT_145a5cad8;

// src: PDB 1.10.155 (CombatPath refcounted object)
struct CombatPath;

struct CombatPathVTable
{
    char pad0[8];
    void (__fastcall* DeleteThis)(CombatPath* self);
};

struct CombatPath
{
    CombatPathVTable* vftable;
    volatile long m_uiRefCount;
    char pad10[0xF0];
};

// src: PDB 1.10.155 (CombatBehaviorGunReloadBehindCover)
struct CombatBehaviorGunReload
{
    char pad0;
};

struct CombatBehaviorGunReloadBehindCover : CombatBehaviorGunReload
{
    char pad1[7];
    CombatPath* spPath;
};

// src: PDB 1.10.155 (CombatBehaviorThread)
struct CombatBehaviorController
{
    char pad0[0x68];
    void* pCombatController;
};

struct CombatBehaviorThread
{
    char pad0[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern "C" void* __fastcall FUN_1409b3c00(void* result, CombatBehaviorThread* thread, CombatBehaviorGunReload* node);
extern "C" void __fastcall FUN_14087ecd0(void* controller, unsigned eventID, void* combatPtr);

// CombatBehaviorGunReloadBehindCover::~CombatBehaviorGunReloadBehindCover  // src: PDB 1.10.155
void __fastcall FUN_140895f80(CombatBehaviorGunReloadBehindCover* thisptr)
{
    CombatPath* path = thisptr->spPath;
    if (path != nullptr && _InterlockedDecrement(&path->m_uiRefCount) == 0)
        path->vftable->DeleteThis(path);

    CombatBehaviorThread* thread = DAT_146a8c8f0;

    CombatBehaviorGunReload* afterBase = (CombatBehaviorGunReload*)thisptr + 1;
    CombatBehaviorGunReload* node;
    if (afterBase != nullptr)
        node = afterBase - 1;
    else
        node = nullptr;

    void* controller = thread->pController->pCombatController;

    struct CombatPtr
    {
        void* pObject;
        void* pOwner;
    } combatPtrStorage;
    void* combatPtr = FUN_1409b3c00(&combatPtrStorage, thread, node);

    FUN_14087ecd0(controller, DAT_145a5cad8, combatPtr);
}
}   // namespace f4m_140895f80
