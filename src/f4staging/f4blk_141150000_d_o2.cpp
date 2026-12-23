// src/f4staging/f4blk_141150000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14115d000
namespace f4m_14115d000 {
void FUN_14115d260(void* apThis);

void* FUN_14115d000(void* apThis)
{
	FUN_14115d260(apThis);
	return apThis;
}
}   // namespace f4m_14115d000

// @f4 0x14115d020
namespace f4m_14115d020 {
void FUN_14115d350(void* apThis);

void* FUN_14115d020(void* apThis)
{
	FUN_14115d350(apThis);
	return apThis;
}
}   // namespace f4m_14115d020

// @f4 0x14115d040
namespace f4m_14115d040 {
void FUN_14115d450(void* apThis);

void* FUN_14115d040(void* apThis)
{
	FUN_14115d450(apThis);
	return apThis;
}
}   // namespace f4m_14115d040

// @f4 0x14115d170
namespace f4m_14115d170 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70c28;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_14115d170(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d70c28;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_14115d170

// @f4 0x14115d260
namespace f4m_14115d260 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70aa8;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_14115d260(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d70aa8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_14115d260

// @f4 0x14115d450
namespace f4m_14115d450 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator DAT_1438cc980;
extern int DAT_1438cce00;
extern char DAT_142d70bc8;

void FUN_141b0f450(Allocator* allocator, int* guard);
void* FUN_141b0efd0(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void FUN_1410cb900(Node* node);
FixedString* FUN_141b41d40(FixedString* string, const char* text);
void FUN_141b41fc0(FixedString* target, FixedString* source);
void FUN_141b41e60(FixedString* string);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
void FUN_1410c95a0(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* FUN_14115d450(void* result, const char* name, void** value, Owner* owner)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Node* memory = static_cast<Node*>(FUN_141b0efd0(&DAT_1438cc980, 0x38, 0, false));
    Node* node;
    if (memory) {
        FUN_1410cb900(memory);
        memory->vtable = &DAT_142d70bc8;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    FUN_141b41fc0(&owner->field_08, FUN_141b41d40(&string, name));
    FUN_141b41e60(&string);
    char buffer[0x104];
    FUN_1400431d0(buffer, 0x104, "ValueNode - %s", name);
    FUN_1410c95a0(result, buffer, node);
    return result;
}
}   // namespace f4m_14115d450

// @f4 0x14115d540
namespace f4m_14115d540 {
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
Cursor* FUN_14115d540(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    FUN_14086c050(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace f4m_14115d540

// @f4 0x14115d590
namespace f4m_14115d590 {
struct Elem8_14115d590 { uint64_t unk00_64; };

struct Iter_14115d590 {
    void* arr;
    uint32_t off;
    Iter_14115d590(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr_14115d590 {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void FUN_14086c050(uint32_t newSize);
    Iter_14115d590 FUN_14115d590();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter_14115d590 Arr_14115d590::FUN_14115d590() {
    uint32_t newSize = sizeBytes + 8;
    FUN_14086c050(newSize);
    uint32_t oldSize = sizeBytes;
    Iter_14115d590 it(this, oldSize);
    sizeBytes = newSize;
    Elem8_14115d590* p = reinterpret_cast<Elem8_14115d590*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace f4m_14115d590

// @f4 0x14115d690
namespace f4m_14115d690 {
struct Pair {
    void* first;
    uint64_t second;
};

// FUN_14115d690: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* FUN_14115d690(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace f4m_14115d690

// @f4 0x14115d6b0
namespace f4m_14115d6b0 {
// A saved pair of 64-bit values copied around by the engine.  src: reasoned name
// (the two-word payload and the "return the destination" convention identify it).
struct SavedPair {
    uint64_t first;
    uint64_t second;

    SavedPair(uint64_t initialFirst) : first(initialFirst) {}
};

// Copies the saved pair into the destination object and returns that object.
SavedPair* CopySavedPair(SavedPair* self, uint64_t value) {
    SavedPair saved(value);
    self->first = saved.first;
    self->second = saved.second;
    return self;
}
}   // namespace f4m_14115d6b0

// @f4 0x14115d6f0
namespace f4m_14115d6f0 {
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

class CombatBehaviorAttackLow;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::Create();
}   // namespace f4m_14115d6f0

// @f4 0x14115d760
namespace f4m_14115d760 {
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

class CombatBehaviorPursueTarget;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::Create();
}   // namespace f4m_14115d760

// @f4 0x14115d7e0
namespace f4m_14115d7e0 {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void FUN_14115d7e0(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace f4m_14115d7e0

// @f4 0x14115da00
namespace f4m_14115da00 {
struct DispatchObject14115da00 { const void* dispatch; };
extern const char DAT_142d70988[];
void FUN_1410cb900(DispatchObject14115da00* self);

DispatchObject14115da00* FUN_14115da00(DispatchObject14115da00* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d70988;
    return self;
}
}   // namespace f4m_14115da00

// @f4 0x14115da30
namespace f4m_14115da30 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70a48[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14115da30();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14115da30()
{
    FUN_1410cb900(this);
    vftable = DAT_142d70a48;
    return this;
}
}   // namespace f4m_14115da30

// @f4 0x14115da60
namespace f4m_14115da60 {
struct DispatchObject14115da60 { const void* dispatch; };
extern const char DAT_142d70928[];
void FUN_1410cb900(DispatchObject14115da60* self);

DispatchObject14115da60* FUN_14115da60(DispatchObject14115da60* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d70928;
    return self;
}
}   // namespace f4m_14115da60

// @f4 0x14115da90
namespace f4m_14115da90 {
struct DispatchObject14115da90 { const void* dispatch; };
extern const char DAT_142d709e8[];
void FUN_1410cb900(DispatchObject14115da90* self);

DispatchObject14115da90* FUN_14115da90(DispatchObject14115da90* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d709e8;
    return self;
}
}   // namespace f4m_14115da90

// @f4 0x14115dac0
namespace f4m_14115dac0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

extern void* DAT_142d70b68[];
void FUN_1410cb900();

Object* FUN_14115dac0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	FUN_1410cb900();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d70b68;
	apThis->u30 = apArg1->u0;
	apThis->u38 = apArg1->u8;
	apThis->u40 = apArg1->u10;
	apThis->u48 = apArg1->u18;
	return apThis;
}
}   // namespace f4m_14115dac0

// @f4 0x14115db20
namespace f4m_14115db20 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115db20 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70c28[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatGroup@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115db20* ConstructCombatBehaviorTreeValueNodeT_14115db20(CombatBehaviorTreeValueNodeT_14115db20* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d70c28;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115db20

// @f4 0x14115db70
namespace f4m_14115db70 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115db70 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70aa8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115db70* ConstructCombatBehaviorTreeValueNodeT_14115db70(CombatBehaviorTreeValueNodeT_14115db70* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d70aa8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115db70

// @f4 0x14115dbc0
namespace f4m_14115dbc0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_14115dbc0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70b08[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc1@VCombatController@@P81@EBA_NPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115dbc0* ConstructCombatBehaviorTreeValueNodeT_14115dbc0(CombatBehaviorTreeValueNodeT_14115dbc0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d70b08;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115dbc0

// @f4 0x14115dc10
namespace f4m_14115dc10 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115dc10 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70bc8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115dc10* ConstructCombatBehaviorTreeValueNodeT_14115dc10(CombatBehaviorTreeValueNodeT_14115dc10* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d70bc8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_14115dc10

// @f4 0x14115dca0
namespace f4m_14115dca0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeLowCombat {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeLowCombat (src: RTTI)
extern const void* const DAT_142d70890[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "LowCombat": constructor of CombatBehaviorTreeLowCombat
CombatBehaviorTreeLowCombat* ConstructCombatBehaviorTreeLowCombat(CombatBehaviorTreeLowCombat* tree)
{
    FUN_1410c9500(tree, "LowCombat");
    tree->vtable = DAT_142d70890;
    return tree;
}
}   // namespace f4m_14115dca0

// @f4 0x14115ddc0
namespace f4m_14115ddc0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttackLow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>* object, unsigned int flags)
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
}   // namespace f4m_14115ddc0

// @f4 0x14115de20
namespace f4m_14115de20 {
struct MemoryManager;
struct CombatPursueTargetNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1410cb940(CombatPursueTargetNode* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct CombatPursueTargetNode
{
    CombatPursueTargetNode* FUN_14115de20(uint32_t flags);
};

CombatPursueTargetNode* CombatPursueTargetNode::FUN_14115de20(uint32_t flags)
{
    FUN_1410cb940(this);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14115de20

// @f4 0x14115de80
namespace f4m_14115de80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttackLow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* object, unsigned int flags)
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
}   // namespace f4m_14115de80

// @f4 0x14115dee0
namespace f4m_14115dee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPursueTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* object, unsigned int flags)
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
}   // namespace f4m_14115dee0

// @f4 0x14115df40
namespace f4m_14115df40 {
struct CombatObject;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1410cb940(CombatObject* object);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

CombatObject* FUN_14115df40(CombatObject* object, uint32_t flags)
{
    FUN_1410cb940(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14115df40

// @f4 0x14115dfa0
namespace f4m_14115dfa0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatGroup;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatGroup@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_14115dfa0
