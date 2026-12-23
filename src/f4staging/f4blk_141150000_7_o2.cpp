// src/f4staging/f4blk_141150000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141157000
namespace f4m_141157000 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned char u38;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* DAT_142d70628[];
void FUN_1410cb900();

Object* FUN_141157000(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d70628;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141157000

// @f4 0x141157050
namespace f4m_141157050 {
// The unary "not" expression over a two-actor function (two pointer-sized words).
struct NotExpression {
    const void* function;
    const void* arguments;
};

// A behaviour-tree node that runs its children while its expression holds.
struct ConditionalNode {
    const void* const* vtable;
    void* name;
    void* unk10;
    void* unk18;
    uint32_t unk20;
    NotExpression expression;
    bool flag;

    ConditionalNode* FUN_141157050(const NotExpression& condition, bool value);
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorUnaryExpression<...,OpNot>>> vtable.  src: RTTI
extern const void* DAT_142d705c8[];

ConditionalNode* FUN_1410cb900(ConditionalNode* node);

// Builds the node: base node construction, then its own vtable, expression and flag.
ConditionalNode* ConditionalNode::FUN_141157050(const NotExpression& condition, bool value)
{
    FUN_1410cb900(this);
    vtable = DAT_142d705c8;
    expression = condition;
    flag = value;
    return this;
}
}   // namespace f4m_141157050

// @f4 0x1411570a0
namespace f4m_1411570a0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

struct Source
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void FUN_1410cb900(Object* apThis, Source* apOther);
extern void* DAT_142d70308[];

Object* FUN_1411570a0(Object* apThis, Source* apOther)
{
	FUN_1410cb900(apThis, apOther);
	apThis->pVtable = DAT_142d70308;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411570a0

// @f4 0x1411570e0
namespace f4m_1411570e0 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d703c8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorLand_float(CombatBehaviorTreeNodeObject1_CombatBehaviorLand_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d703c8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1411570e0

// @f4 0x141157120
namespace f4m_141157120 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d70488[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float(CombatBehaviorTreeNodeObject1_CombatBehaviorLandNearby_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d70488;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_141157120

// @f4 0x141157160
namespace f4m_141157160 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d702a8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS(CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_CombatBehaviorRepeatFLAGS* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d702a8;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_141157160

// @f4 0x1411571a0
namespace f4m_1411571a0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d6fe88;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1411571a0(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d6fe88;
    return object;
}
}   // namespace f4m_1411571a0

// @f4 0x1411571d0
namespace f4m_1411571d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d700c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411571d0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411571d0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d700c8;
    return this;
}
}   // namespace f4m_1411571d0

// @f4 0x141157200
namespace f4m_141157200 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70248[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141157200();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141157200()
{
    FUN_1410cb900(this);
    vftable = DAT_142d70248;
    return this;
}
}   // namespace f4m_141157200

// @f4 0x141157230
namespace f4m_141157230 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6ff48[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141157230();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141157230()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6ff48;
    return this;
}
}   // namespace f4m_141157230

// @f4 0x141157260
namespace f4m_141157260 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70008[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141157260();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141157260()
{
    FUN_1410cb900(this);
    vftable = DAT_142d70008;
    return this;
}
}   // namespace f4m_141157260

// @f4 0x141157290
namespace f4m_141157290 {
struct DispatchObject141157290 { const void* dispatch; };
extern const char DAT_142d704e8[];
void FUN_1410cb900(DispatchObject141157290* self);

DispatchObject141157290* FUN_141157290(DispatchObject141157290* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d704e8;
    return self;
}
}   // namespace f4m_141157290

// @f4 0x1411572c0
namespace f4m_1411572c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6fdc8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411572c0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411572c0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6fdc8;
    return this;
}
}   // namespace f4m_1411572c0

// @f4 0x1411572f0
namespace f4m_1411572f0 {
struct DispatchObject1411572f0 { const void* dispatch; };
extern const char DAT_142d6fd08[];
void FUN_1410cb900(DispatchObject1411572f0* self);

DispatchObject1411572f0* FUN_1411572f0(DispatchObject1411572f0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6fd08;
    return self;
}
}   // namespace f4m_1411572f0

// @f4 0x141157320
namespace f4m_141157320 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70188[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141157320();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141157320()
{
    FUN_1410cb900(this);
    vftable = DAT_142d70188;
    return this;
}
}   // namespace f4m_141157320

// @f4 0x141157350
namespace f4m_141157350 {
extern "C" {
void FUN_1410cb900(void* self);
extern const unsigned char DAT_142d6fc48[];
}

// CombatBehaviorTreeNodeObject<CombatBehaviorTakeoff>  // src: PDB 1.10.155
struct CombatBehaviorTakeoffNode
{
    const unsigned char* vftable; // __vftable

    CombatBehaviorTakeoffNode* FUN_141157350(); // src: PDB 1.10.155
};

CombatBehaviorTakeoffNode* CombatBehaviorTakeoffNode::FUN_141157350()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6fc48;
    return this;
}
}   // namespace f4m_141157350

// @f4 0x141157380
namespace f4m_141157380 {
struct DispatchObject141157380 { const void* dispatch; };
extern const char DAT_142d6fe28[];
void FUN_1410cb900(DispatchObject141157380* self);

DispatchObject141157380* FUN_141157380(DispatchObject141157380* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6fe28;
    return self;
}
}   // namespace f4m_141157380

// @f4 0x1411573b0
namespace f4m_1411573b0 {
struct DispatchObject1411573b0 { const void* dispatch; };
extern const char DAT_142d70068[];
void FUN_1410cb900(DispatchObject1411573b0* self);

DispatchObject1411573b0* FUN_1411573b0(DispatchObject1411573b0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d70068;
    return self;
}
}   // namespace f4m_1411573b0

// @f4 0x1411573e0
namespace f4m_1411573e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d701e8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411573e0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411573e0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d701e8;
    return this;
}
}   // namespace f4m_1411573e0

// @f4 0x141157410
namespace f4m_141157410 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6fee8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141157410();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141157410()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6fee8;
    return this;
}
}   // namespace f4m_141157410

// @f4 0x141157440
namespace f4m_141157440 {
struct DispatchObject141157440 { const void* dispatch; };
extern const char DAT_142d6ffa8[];
void FUN_1410cb900(DispatchObject141157440* self);

DispatchObject141157440* FUN_141157440(DispatchObject141157440* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6ffa8;
    return self;
}
}   // namespace f4m_141157440

// @f4 0x141157470
namespace f4m_141157470 {
struct DispatchObject141157470 { const void* dispatch; };
extern const char DAT_142d70368[];
void FUN_1410cb900(DispatchObject141157470* self);

DispatchObject141157470* FUN_141157470(DispatchObject141157470* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d70368;
    return self;
}
}   // namespace f4m_141157470

// @f4 0x1411574a0
namespace f4m_1411574a0 {
struct DispatchObject1411574a0 { const void* dispatch; };
extern const char DAT_142d70428[];
void FUN_1410cb900(DispatchObject1411574a0* self);

DispatchObject1411574a0* FUN_1411574a0(DispatchObject1411574a0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d70428;
    return self;
}
}   // namespace f4m_1411574a0

// @f4 0x1411574d0
namespace f4m_1411574d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d6fd68[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411574d0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411574d0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d6fd68;
    return this;
}
}   // namespace f4m_1411574d0

// @f4 0x141157500
namespace f4m_141157500 {
extern const void* DAT_142d6fca8[];

// Stands in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant> (class name from its RTTI vtable).
struct CombatBehaviorTreeNodeObjectBaseOrbitDistant
{
    const void* const* vtable;

    CombatBehaviorTreeNodeObjectBaseOrbitDistant* FUN_141157500();
};

void FUN_1410cb900(void* node);

CombatBehaviorTreeNodeObjectBaseOrbitDistant* CombatBehaviorTreeNodeObjectBaseOrbitDistant::FUN_141157500()
{
    FUN_1410cb900(this);
    vtable = DAT_142d6fca8;
    return this;
}
}   // namespace f4m_141157500

// @f4 0x141157530
namespace f4m_141157530 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70128[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141157530();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141157530()
{
    FUN_1410cb900(this);
    vftable = DAT_142d70128;
    return this;
}
}   // namespace f4m_141157530

// @f4 0x141157560
namespace f4m_141157560 {
struct DispatchObject141157560 { const void* dispatch; };
extern const char DAT_142d6fbe8[];
void FUN_1410cb900(DispatchObject141157560* self);

DispatchObject141157560* FUN_141157560(DispatchObject141157560* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d6fbe8;
    return self;
}
}   // namespace f4m_141157560

// @f4 0x141157590
namespace f4m_141157590 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_141157590 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70688[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpEquals@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_141157590* ConstructCombatBehaviorTreeValueNodeT_141157590(CombatBehaviorTreeValueNodeT_141157590* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d70688;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141157590

// @f4 0x1411575e0
namespace f4m_1411575e0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1411575e0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d70568[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_1411575e0* ConstructCombatBehaviorTreeValueNodeT_1411575e0(CombatBehaviorTreeValueNodeT_1411575e0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d70568;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1411575e0

// @f4 0x141157630
namespace f4m_141157630 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_141157630 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d706e8[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_141157630* ConstructCombatBehaviorTreeValueNodeT_141157630(CombatBehaviorTreeValueNodeT_141157630* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d706e8;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141157630

// @f4 0x141157830
namespace f4m_141157830 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFlight {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeFlight (src: RTTI)
extern const void* const DAT_142d6f970[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Flight": constructor of CombatBehaviorTreeFlight
CombatBehaviorTreeFlight* ConstructCombatBehaviorTreeFlight(CombatBehaviorTreeFlight* tree)
{
    FUN_1410c9500(tree, "Flight");
    tree->vtable = DAT_142d6f970;
    return tree;
}
}   // namespace f4m_141157830

// @f4 0x1411578c0
namespace f4m_1411578c0 {
struct Object;

struct Member408_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x404];
	Member408_Object k408;
};

extern unsigned __int64 DAT_1458cee98;
void FUN_141b10d00(void*);
void FUN_141156890(unsigned __int64, Object*);

Object* FUN_1411578c0(Object* apThis)
{
	apThis->u0 = 0x80000000;
	FUN_141b10d00(&apThis->k408);
	FUN_141156890(DAT_1458cee98, apThis);
	return apThis;
}
}   // namespace f4m_1411578c0

// @f4 0x141157900
namespace f4m_141157900 {
struct InitializedOwner141157900 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void FUN_141b10d00(void* child);

InitializedOwner141157900* FUN_141157900(InitializedOwner141157900* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    FUN_141b10d00(&self->childStorage);
    return self;
}
}   // namespace f4m_141157900

// @f4 0x141157970
namespace f4m_141157970 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_1424891c0(void* p);

struct _141157970_Elem {
    uint8_t pad0[0x10];
    void* name;
    uint8_t tail[0x38];
};

struct _141157970_Arr {
    uint64_t pad0;
    _141157970_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _141157970_Arr::Clear() {
    _141157970_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_1424891c0(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_141157970

// @f4 0x1411579d0
namespace f4m_1411579d0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_1411579d0(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_1411579d0

// @f4 0x141157a10
namespace f4m_141157a10 {
extern "C" void __fastcall FUN_141b114b0(void* arr);
extern "C" void __fastcall FUN_141b10fc0(void* base);

extern "C" void __fastcall FUN_1424891c0(void* p);

struct _141157a10_Elem {
    uint8_t pad0[0x10];
    void* name;
    uint8_t tail[0x38];
};

struct _141157a10_Arr {
    uint64_t pad0;
    _141157a10_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _141157a10_Arr::Clear() {
    _141157a10_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            FUN_1424891c0(&p[i].name);
        }
        FUN_141b114b0(this);
        size = 0;
    }
    FUN_141b10fc0(&size);
}
}   // namespace f4m_141157a10

// @f4 0x141157a80
namespace f4m_141157a80 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void FUN_141b11be0(Object* object);
void FUN_141b10fc0(uint32_t* value);

void FUN_141157a80(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        FUN_141b11be0(object);
        object->value = 0;
    }
    FUN_141b10fc0(&object->value);
}
}   // namespace f4m_141157a80

// @f4 0x141157d10
namespace f4m_141157d10 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Three reference-counted pointers; FUN_141157d10 releases them last to first.
struct PointerSet57d10
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08
	NiPointer<NiRefObject> m_third;  // 10

	void FUN_141157d10();
};

void PointerSet57d10::FUN_141157d10()
{
	m_third.Release();
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141157d10

// @f4 0x141157d70
namespace f4m_141157d70 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

extern int DAT_145ad9784;

// Two reference-counted pointers; FUN_141157d70 releases both, the second first, then counts one instance down.
struct PointerPair57d70
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_141157d70();
};

void PointerPair57d70::FUN_141157d70()
{
	m_second.Release();
	m_first.Release();
	--DAT_145ad9784;
}
}   // namespace f4m_141157d70

// @f4 0x141157dc0
namespace f4m_141157dc0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

extern int DAT_145ad9780;

// Two reference-counted pointers; FUN_141157dc0 releases both, the second first, then counts one instance down.
struct PointerPair57dc0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_141157dc0();
};

void PointerPair57dc0::FUN_141157dc0()
{
	m_second.Release();
	m_first.Release();
	--DAT_145ad9780;
}
}   // namespace f4m_141157dc0

// @f4 0x141157e10
namespace f4m_141157e10 {
extern unsigned DAT_145ad9788;  // CombatBehaviorTrackedFlightAction<CombatBehaviorLand>::uiActiveCount  // src: PDB 1.10.155

// src: PDB 1.10.155
struct NiRefObject {
    virtual void dtr_NiRefObject();  // vtable slot 0
    virtual void DeleteThis();       // vtable slot 1
    volatile long m_uiRefCount;      // offset 8
};

// src: PDB 1.10.155
struct CombatBehaviorLand {
    NiRefObject* spPath;                    // offset 0: NiPointer<CombatPath>
    NiRefObject* spDisableActionController; // offset 8: NiPointer<CombatDisableActionController>
    float fDistance;                        // offset 0x10

    // CombatBehaviorLand::~CombatBehaviorLand  // src: PDB 1.10.155
    void FUN_141157e10();
};

void CombatBehaviorLand::FUN_141157e10()
{
    NiRefObject* object;
    long remaining;

    object = spDisableActionController;
    if (object != nullptr)
    {
        remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }

    object = spPath;
    if (object != nullptr)
    {
        remaining = _InterlockedDecrement(&object->m_uiRefCount);
        if (remaining == 0)
            object->DeleteThis();
    }

    --DAT_145ad9788;
}
}   // namespace f4m_141157e10

// @f4 0x141157e60
namespace f4m_141157e60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

extern int DAT_145ad9788;

// Two reference-counted pointers; FUN_141157e60 releases both, the second first, then counts one instance down.
struct PointerPair57e60
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_141157e60();
};

void PointerPair57e60::FUN_141157e60()
{
	m_second.Release();
	m_first.Release();
	--DAT_145ad9788;
}
}   // namespace f4m_141157e60

// @f4 0x141157ef0
namespace f4m_141157ef0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; FUN_141157ef0 releases both, the second first.
struct PointerPair57ef0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08

	void FUN_141157ef0();
};

void PointerPair57ef0::FUN_141157ef0()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141157ef0

// @f4 0x141157f50
namespace f4m_141157f50 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void FUN_14108a530(Owner* object);

void FUN_141157f50(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    FUN_14108a530(object);
}
}   // namespace f4m_141157f50

// @f4 0x141157f80
namespace f4m_141157f80 {
// The object's first sub-object is a string-like value: the top flag bit says
// the value is stored inline at offset 8, otherwise offset 8 holds a pointer
// to it.  A no-op base sub-object sits at 0x408.
struct Object
{
    uint32_t flags;              // 0x00
    unsigned char pad04[4];
    void* value;                 // 0x08 (or inline storage)
    unsigned char pad10[0x3F8];
    uint32_t state;              // 0x408
};

extern "C" void FUN_141b11be0(Object* self);
extern "C" void FUN_141b10fc0(uint32_t* state);

// Releases the stored value, marks the object unused and runs the final
// no-op base destructor.
extern "C" void FUN_141157f80(Object* self)
{
    void* stored = (self->flags & 0x80000000) ? (void*)&self->value : self->value;
    if (stored)
    {
        FUN_141b11be0(self);
        self->state = 0;
    }
    FUN_141b10fc0(&self->state);
}
}   // namespace f4m_141157f80

// @f4 0x141157fd0
namespace f4m_141157fd0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141157fd0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141157fd0
