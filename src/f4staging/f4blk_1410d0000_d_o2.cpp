// src/f4staging/f4blk_1410d0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1410dd050
namespace f4m_1410dd050 {
struct UnkStruct_1410dfad0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410dfad0* FUN_1410dfad0();

extern "C" uint32_t FUN_1410dd050()
{
    UnkStruct_1410dfad0* ptr = FUN_1410dfad0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x18;
    return val;
}
}   // namespace f4m_1410dd050

// @f4 0x1410dd070
namespace f4m_1410dd070 {
struct UnkStruct_1410dfad0 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410dfad0* FUN_1410dfad0();

extern "C" uint32_t FUN_1410dd070()
{
    UnkStruct_1410dfad0* ptr = FUN_1410dfad0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x18;
    return val;
}
}   // namespace f4m_1410dd070

// @f4 0x1410dd140
namespace f4m_1410dd140 {
void FUN_1410dd7c0(void* apThis);

void* FUN_1410dd140(void* apThis)
{
	FUN_1410dd7c0(apThis);
	return apThis;
}
}   // namespace f4m_1410dd140

// @f4 0x1410dd240
namespace f4m_1410dd240 {
void FUN_1410dd7c0(void* apThis);

void* FUN_1410dd240(void* apThis)
{
	FUN_1410dd7c0(apThis);
	return apThis;
}
}   // namespace f4m_1410dd240

// @f4 0x1410dd260
namespace f4m_1410dd260 {
// src: RTTI (complete, so member-function pointers to it are 8 bytes)
class CombatBehaviorEquipContext
{
};

// src: RTTI
template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function; // 0x00
};

// src: RTTI
template <class Func>
class CombatBehaviorExpression
{
public:
    Func func;
};

typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const> >
    Expression_1410dd260;

// src: RTTI
template <class Expression>
class CombatBehaviorTreeConditionalNode
{
public:
    CombatBehaviorTreeConditionalNode() {}
    virtual ~CombatBehaviorTreeConditionalNode() {}

    CombatBehaviorTreeConditionalNode* FUN_1410dd260(const Expression& expression, bool expected);

    uint8_t    unk08[0x20];
    Expression expression; // 0x28
    bool       expected;   // 0x30
};

typedef CombatBehaviorTreeConditionalNode<Expression_1410dd260> Node_1410dd260;

void FUN_1410cb900(Node_1410dd260* node); // base class constructor

// Constructor: builds the base, then stores the condition and the expected result.
template <>
Node_1410dd260* Node_1410dd260::FUN_1410dd260(const Expression_1410dd260& expression, bool expected)
{
    FUN_1410cb900(this);
    this->Node_1410dd260::CombatBehaviorTreeConditionalNode();
    this->expression = expression;
    this->expected = expected;
    return this;
}
}   // namespace f4m_1410dd260

// @f4 0x1410dd2b0
namespace f4m_1410dd2b0 {
extern void* DAT_142d676e8[];
void FUN_1410cb900(void* apThis);

void** FUN_1410dd2b0(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d676e8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410dd2b0

// @f4 0x1410dd2f0
namespace f4m_1410dd2f0 {
struct DispatchObject1410dd2f0 { const void* dispatch; };
extern const char DAT_142d67688[];
void FUN_1410cb900(DispatchObject1410dd2f0* self);

DispatchObject1410dd2f0* FUN_1410dd2f0(DispatchObject1410dd2f0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d67688;
    return self;
}
}   // namespace f4m_1410dd2f0

// @f4 0x1410dd320
namespace f4m_1410dd320 {
extern void* DAT_142d67b08[];
void FUN_1410cb900(void* apThis);

void** FUN_1410dd320(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d67b08;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410dd320

// @f4 0x1410dd360
namespace f4m_1410dd360 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d67628;

struct FUN_1410dd360_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" FUN_1410dd360_Struct* FUN_1410dd360(FUN_1410dd360_Struct* self, void** src, uint32_t* flags)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d67628;
    self->unk28 = *reinterpret_cast<uint64_t*>(src);
    self->unk30 = *flags;
    return self;
}
}   // namespace f4m_1410dd360

// @f4 0x1410dd3b0
namespace f4m_1410dd3b0 {
struct DispatchObject1410dd3b0 { const void* dispatch; };
extern const char DAT_142d67868[];
void FUN_1410cb900(DispatchObject1410dd3b0* self);

DispatchObject1410dd3b0* FUN_1410dd3b0(DispatchObject1410dd3b0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d67868;
    return self;
}
}   // namespace f4m_1410dd3b0

// @f4 0x1410dd3e0
namespace f4m_1410dd3e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d677a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd3e0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd3e0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d677a8;
    return this;
}
}   // namespace f4m_1410dd3e0

// @f4 0x1410dd410
namespace f4m_1410dd410 {
struct DispatchObject1410dd410 { const void* dispatch; };
extern const char DAT_142d67928[];
void FUN_1410cb900(DispatchObject1410dd410* self);

DispatchObject1410dd410* FUN_1410dd410(DispatchObject1410dd410* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d67928;
    return self;
}
}   // namespace f4m_1410dd410

// @f4 0x1410dd440
namespace f4m_1410dd440 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d679e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd440();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd440()
{
    FUN_1410cb900(this);
    vftable = DAT_142d679e8;
    return this;
}
}   // namespace f4m_1410dd440

// @f4 0x1410dd470
namespace f4m_1410dd470 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67aa8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd470();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd470()
{
    FUN_1410cb900(this);
    vftable = DAT_142d67aa8;
    return this;
}
}   // namespace f4m_1410dd470

// @f4 0x1410dd4a0
namespace f4m_1410dd4a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67bc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd4a0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd4a0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d67bc8;
    return this;
}
}   // namespace f4m_1410dd4a0

// @f4 0x1410dd4d0
namespace f4m_1410dd4d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67808[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd4d0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd4d0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d67808;
    return this;
}
}   // namespace f4m_1410dd4d0

// @f4 0x1410dd500
namespace f4m_1410dd500 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67748[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd500();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd500()
{
    FUN_1410cb900(this);
    vftable = DAT_142d67748;
    return this;
}
}   // namespace f4m_1410dd500

// @f4 0x1410dd530
namespace f4m_1410dd530 {
struct DispatchObject1410dd530 { const void* dispatch; };
extern const char DAT_142d678c8[];
void FUN_1410cb900(DispatchObject1410dd530* self);

DispatchObject1410dd530* FUN_1410dd530(DispatchObject1410dd530* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d678c8;
    return self;
}
}   // namespace f4m_1410dd530

// @f4 0x1410dd560
namespace f4m_1410dd560 {
struct DispatchObject1410dd560 { const void* dispatch; };
extern const char DAT_142d67988[];
void FUN_1410cb900(DispatchObject1410dd560* self);

DispatchObject1410dd560* FUN_1410dd560(DispatchObject1410dd560* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d67988;
    return self;
}
}   // namespace f4m_1410dd560

// @f4 0x1410dd590
namespace f4m_1410dd590 {
struct DispatchObject1410dd590 { const void* dispatch; };
extern const char DAT_142d67a48[];
void FUN_1410cb900(DispatchObject1410dd590* self);

DispatchObject1410dd590* FUN_1410dd590(DispatchObject1410dd590* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d67a48;
    return self;
}
}   // namespace f4m_1410dd590

// @f4 0x1410dd5c0
namespace f4m_1410dd5c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67b68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd5c0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd5c0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d67b68;
    return this;
}
}   // namespace f4m_1410dd5c0

// @f4 0x1410dd5f0
namespace f4m_1410dd5f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d675c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410dd5f0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410dd5f0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d675c8;
    return this;
}
}   // namespace f4m_1410dd5f0

// @f4 0x1410dd620
namespace f4m_1410dd620 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1410dd620 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d67da8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A?AW4COMBAT_WEAPON_TYPE@@PEBVCombatInventoryItem@@@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_1410dd620* ConstructCombatBehaviorTreeValueNodeT_1410dd620(CombatBehaviorTreeValueNodeT_1410dd620* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d67da8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1410dd620

// @f4 0x1410dd670
namespace f4m_1410dd670 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_1410dd670 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d67ce8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBA?AW4TYPE@CombatInventoryItem@@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_1410dd670* ConstructCombatBehaviorTreeValueNodeT_1410dd670(CombatBehaviorTreeValueNodeT_1410dd670* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d67ce8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1410dd670

// @f4 0x1410dd6c0
namespace f4m_1410dd6c0 {
class CombatBehaviorTreeNode;
void FUN_1410cb900(CombatBehaviorTreeNode* node);

// The base of the combat behavior tree nodes.  src: RTTI (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { FUN_1410cb900(this); }

    virtual void Unknown0();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

class __single_inheritance CombatBehaviorEquipContext;

// Logical not.  src: RTTI
struct OpNot {
};

// A member function of a context, called to get a value.  src: RTTI
template <class Context, class Function>
class CombatBehaviorMemberFunc {
public:
    Function function;
};

// An expression with one operand.  src: RTTI
template <class Operand, class Operator>
class CombatBehaviorUnaryExpression {
public:
    Operand operand;
};

// An expression a behavior tree node evaluates.  src: RTTI
template <class Expression>
class CombatBehaviorExpression {
public:
    Expression expression;
};

// A behavior tree node that takes its value from an expression.  src: RTTI
template <class Value, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeValueNodeT(const Expression& expression, void* unk28);

    virtual void Unknown0();

    void* unk28;
    Expression expression;
};

// src: RTTI (the vtable this constructor installs)
template <class Value, class Expression>
CombatBehaviorTreeValueNodeT<Value, Expression>::CombatBehaviorTreeValueNodeT(const Expression& expression, void* unk28)
    : unk28(unk28), expression(expression)
{
}

typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<
    CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot> >
    NotEquipContextCheck;

template CombatBehaviorTreeValueNodeT<unsigned int, NotEquipContextCheck>::CombatBehaviorTreeValueNodeT(
    const NotEquipContextCheck& expression, void* unk28);
}   // namespace f4m_1410dd6c0

// @f4 0x1410dd710
namespace f4m_1410dd710 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d67e08;

struct Node_1410dd710 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
};

extern "C" Node_1410dd710* FUN_1410dd710(Node_1410dd710* self, uint32_t* value, void* ptr)
{
    FUN_1410cb900(self);
    self->unk28 = ptr;
    self->vtable = &DAT_142d67e08;
    self->unk30 = *value;
    return self;
}
}   // namespace f4m_1410dd710

// @f4 0x1410dd760
namespace f4m_1410dd760 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
};

extern void* DAT_142d67d48[];
void FUN_1410cb900();

Object* FUN_1410dd760(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	FUN_1410cb900();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d67d48;
	apThis->u30 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1410dd760

// @f4 0x1410dd7c0
namespace f4m_1410dd7c0 {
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

// src: reasoned name. An object whose data block at +0x18 is described by a layout.
struct LayoutData18 {
    char unk00[0x18];
    char block[1];  // 18
};

DataLayout* FUN_1410dfad0();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData18* FUN_1410dd7c0(LayoutData18* object)
{
    DataLayout* layout = FUN_1410dfad0();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1410dd7c0

// @f4 0x1410dd840
namespace f4m_1410dd840 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410dd840: construct the array allocator and base, then return it.
void* FUN_1410dd840(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410dd840

// @f4 0x1410dd860
namespace f4m_1410dd860 {
void FUN_1410dd7c0(void*);

void* FUN_1410dd860(void* apArg1)
{
    FUN_1410dd7c0(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace f4m_1410dd860

// @f4 0x1410dd880
namespace f4m_1410dd880 {
// The allocator constructor.  src: traced callee
extern "C" void FUN_141b10fd0(void* pAllocator);

// The array base constructor.  src: traced callee
extern "C" void FUN_141b10d00(void* pBase);

// The second constructor argument.  src: reasoned name
struct ArrayInit {
    uint32_t m_uValue;   // +0x00
};

// The array object.  src: reasoned name
struct ArrayObject {
    BSTArrayHeapAllocator m_allocator;   // +0x00
    BSTArrayBase m_base;                 // +0x10
    uint8_t m_pad14[4];
    uint32_t m_uField18;                 // +0x18
    uint32_t m_pad1c;
    uint32_t m_uField20;                 // +0x20
};

// Constructs the array and stores the two counts.  src: reasoned name
ArrayObject* FUN_1410dd880(ArrayObject* self, uint32_t uField20,
                           ArrayInit field18)
{
    FUN_141b10fd0(&self->m_allocator);
    FUN_141b10d00(&self->m_base);

    self->m_uField20 = uField20;
    self->m_uField18 = field18.m_uValue;
    return self;
}
}   // namespace f4m_1410dd880

// @f4 0x1410dd8c0
namespace f4m_1410dd8c0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAction {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeAction (src: RTTI)
extern const void* const DAT_142d672c0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Action": constructor of CombatBehaviorTreeAction
CombatBehaviorTreeAction* ConstructCombatBehaviorTreeAction(CombatBehaviorTreeAction* tree)
{
    FUN_1410c9500(tree, "Action");
    tree->vtable = DAT_142d672c0;
    return tree;
}
}   // namespace f4m_1410dd8c0

// @f4 0x1410dd8f0
namespace f4m_1410dd8f0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeActionEquipmentSelector {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeActionEquipmentSelector (src: RTTI)
extern const void* const DAT_142d67348[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "ActionEquipmentSelector": constructor of CombatBehaviorTreeActionEquipmentSelector
CombatBehaviorTreeActionEquipmentSelector* ConstructCombatBehaviorTreeActionEquipmentSelector(CombatBehaviorTreeActionEquipmentSelector* tree)
{
    FUN_1410c9500(tree, "ActionEquipmentSelector");
    tree->vtable = DAT_142d67348;
    return tree;
}
}   // namespace f4m_1410dd8f0

// @f4 0x1410dd930
namespace f4m_1410dd930 {
struct DescriptorArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern DescriptorArray* FUN_1410dfad0(void* object);
// src: reasoned name; invokes field descriptors on their corresponding object storage.
void VisitObjectFieldDescriptors(void* object)
{
    DescriptorArray* descriptors = FUN_1410dfad0(object);
    if (descriptors->base.size) {
        for (unsigned int index = 0; index < descriptors->base.size; ++index) {
            void* descriptor = static_cast<void**>(descriptors->allocator.data)[index];
            unsigned int offset = *reinterpret_cast<unsigned int*>(static_cast<char*>(descriptor) + 0x10);
            void** vtable = *static_cast<void***>(descriptor);
            typedef void (*VisitField)(void*, void*);
            ((VisitField)vtable[4])(descriptor, static_cast<char*>(object) + offset);
        }
    }
}
}   // namespace f4m_1410dd930

// @f4 0x1410dd990
namespace f4m_1410dd990 {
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

PointerArray* FUN_1410dfad0(void* object);

void FUN_1410dd990(void* object) {
    PointerArray* children = FUN_1410dfad0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410dd990

// @f4 0x1410ddb60
namespace f4m_1410ddb60 {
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

PointerArray* FUN_1410dfad0(void* object);

void FUN_1410ddb60(void* object) {
    PointerArray* children = FUN_1410dfad0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410ddb60

// @f4 0x1410ddbc0
namespace f4m_1410ddbc0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1410ddbc0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1410ddbc0

// @f4 0x1410ddc00
namespace f4m_1410ddc00 {
class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
        return lCount;
    }
};

struct BehaviorSink {
    virtual ~BehaviorSink();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Apply(void* apTarget);
    void* pUnk08;
    unsigned int uiOffset;
};

struct SingletonArray_1410dfad0 {
    BehaviorSink** m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPad;
    unsigned int m_uiSize;
};

SingletonArray_1410dfad0* GetSingletonArray_1410dfad0();

class CombatBehaviorEquipContext {
public:
    ~CombatBehaviorEquipContext();

    unsigned int uiSlot;
    CombatInventoryItem* spItem;
    bool bEquipped;
};

// src: PC_PDB_2019 0x1410ddc00
CombatBehaviorEquipContext::~CombatBehaviorEquipContext()
{
    if (spItem) {
        spItem->DecRefCount();
    }
    SingletonArray_1410dfad0* pArray = GetSingletonArray_1410dfad0();
    if (pArray->m_uiSize != 0) {
        for (unsigned int i = 0; i < pArray->m_uiSize; i++) {
            BehaviorSink* pSink = pArray->m_pData[i];
            pSink->Apply(&reinterpret_cast<unsigned char*>(this)[pSink->uiOffset]);
        }
    }
}
}   // namespace f4m_1410ddc00

// @f4 0x1410ddcb0
namespace f4m_1410ddcb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void FUN_1410cb940(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1410ddcb0

// @f4 0x1410ddd10
namespace f4m_1410ddd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410ddd10(void* apArg1, int apArg2)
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
}   // namespace f4m_1410ddd10

// @f4 0x1410ddd70
namespace f4m_1410ddd70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorTreeCreateContextNode;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorEquipContext@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>* object, unsigned int flags)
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
}   // namespace f4m_1410ddd70

// @f4 0x1410dddd0
namespace f4m_1410dddd0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void FUN_1410cb940(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>* object, unsigned int flags)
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
}   // namespace f4m_1410dddd0

// @f4 0x1410dde30
namespace f4m_1410dde30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410dde30(void* apArg1, int apArg2)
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
}   // namespace f4m_1410dde30

// @f4 0x1410dde90
namespace f4m_1410dde90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorChildSelector@VValueChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>* object, unsigned int flags)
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
}   // namespace f4m_1410dde90

// @f4 0x1410ddef0
namespace f4m_1410ddef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorDynamicConditionalNode;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorDynamicConditionalNode@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>* object, unsigned int flags)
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
}   // namespace f4m_1410ddef0

// @f4 0x1410ddf50
namespace f4m_1410ddf50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>* object, unsigned int flags)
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
}   // namespace f4m_1410ddf50

// @f4 0x1410ddfb0
namespace f4m_1410ddfb0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipRangedWeapon@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>* object, unsigned int flags)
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
}   // namespace f4m_1410ddfb0
