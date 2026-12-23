// src/f4staging/f4blk_1410d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdint.h>
#include <float.h>
#include <intrin.h>

// @f4 0x1410d5000
namespace f4m_1410d5000 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatAcquireSearchDebugData;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatAcquireSearchDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1410d5000

// @f4 0x1410d5050
namespace f4m_1410d5050 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>>: a BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>.
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace f4m_1410d5050

// @f4 0x1410d50c0
namespace f4m_1410d50c0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
class BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray* BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215FloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 8  /* sizeof(BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>) */);
    return this;
}
}   // namespace f4m_1410d50c0

// @f4 0x1410d5130
namespace f4m_1410d5130 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void FUN_141b10fd0(BSTArrayHeapAllocator* self);
void FUN_141b10d00(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* FUN_1410d5130(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_1410d5130

// @f4 0x1410d5150
namespace f4m_1410d5150 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410d5150: construct the array allocator and base, then return it.
void* FUN_1410d5150(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410d5150

// @f4 0x1410d51b0
namespace f4m_1410d51b0 {
void FUN_1410d5680(void* apThis);

void* FUN_1410d51b0(void* apThis)
{
	FUN_1410d5680(apThis);
	return apThis;
}
}   // namespace f4m_1410d51b0

// @f4 0x1410d5290
namespace f4m_1410d5290 {
void FUN_1410d5680(void* apThis);

void* FUN_1410d5290(void* apThis)
{
	FUN_1410d5680(apThis);
	return apThis;
}
}   // namespace f4m_1410d5290

// @f4 0x1410d52b0
namespace f4m_1410d52b0 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d67128;

struct FUN_1410d52b0_Struct {
    void* vtable;
    uint64_t unk08[4];
    uint64_t unk28;
    uint8_t unk30;
};

extern "C" FUN_1410d52b0_Struct* FUN_1410d52b0(FUN_1410d52b0_Struct* self, uint64_t* src, uint8_t flag)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d67128;
    self->unk28 = *src;
    self->unk30 = flag;
    return self;
}
}   // namespace f4m_1410d52b0

// @f4 0x1410d5300
namespace f4m_1410d5300 {
// `vftable` of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
extern const unsigned char DAT_142d670c8[];

struct CombatBehaviorTreeNode;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    const unsigned char* __vftable;        // 0x00
    BSFixedString Name;                    // 0x08
    CombatBehaviorTreeNode* pParent;       // 0x10
    CombatBehaviorTreeNode** pChildArray;  // 0x18
    uint32_t uiChildCount;                 // 0x20
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void FUN_1410cb900(CombatBehaviorTreeNode* pThis);

class CombatBehaviorContextAcquireObject;

// CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const>  // src: PDB 1.10.155
struct CombatBehaviorMemberFunc
{
    bool (*Function)(CombatBehaviorContextAcquireObject* pThis);
};

// CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> >  // src: PDB 1.10.155
struct CombatBehaviorExpression
{
    CombatBehaviorMemberFunc Value;
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject,bool (__cdecl CombatBehaviorContextAcquireObject::*)(void)const> > >  // src: PDB 1.10.155
struct CombatBehaviorTreeConditionalNode : CombatBehaviorTreeNode
{
    CombatBehaviorExpression Condition;  // 0x28
    bool bFail;                          // 0x30
};

// CombatBehaviorTreeConditionalNode<...>::CombatBehaviorTreeConditionalNode<...>  // src: PDB 1.10.155
CombatBehaviorTreeConditionalNode* FUN_1410d5300(CombatBehaviorTreeConditionalNode* pThis, const CombatBehaviorExpression* arCondition, bool abFail)
{
    FUN_1410cb900(pThis);
    pThis->__vftable = DAT_142d670c8;
    pThis->Condition.Value = arCondition->Value;
    pThis->bFail = abFail;
    return pThis;
}
}   // namespace f4m_1410d5300

// @f4 0x1410d5350
namespace f4m_1410d5350 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_1410cb900(ConstructedObject* object);

extern const char DAT_142d66be8;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_1410d5350(ConstructedObject* object)
{
    FUN_1410cb900(object);
    object->vtable = &DAT_142d66be8;
    return object;
}
}   // namespace f4m_1410d5350

// @f4 0x1410d5380
namespace f4m_1410d5380 {
extern void* DAT_142d66f48[];
void FUN_1410cb900(void* apThis);

void** FUN_1410d5380(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d66f48;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410d5380

// @f4 0x1410d53c0
namespace f4m_1410d53c0 {
extern void* DAT_142d66e88[];
void FUN_1410cb900(void* apThis);

void** FUN_1410d53c0(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d66e88;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410d53c0

// @f4 0x1410d5400
namespace f4m_1410d5400 {
extern void* DAT_142d66dc8[];
void FUN_1410cb900(void* apThis);

void** FUN_1410d5400(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d66dc8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_1410d5400

// @f4 0x1410d5440
namespace f4m_1410d5440 {
// CombatBehaviorTreeNodeObject1<T, float>: a behavior tree node object holding one float argument.  src: RTTI CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>
struct CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float {
    const void* const* vtable;
    uint8_t node[0x20];
    float arg1;
};

// vtable of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (src: RTTI)
extern const void* const DAT_142d66b88[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float> (base node, own vtable, the float argument)
CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* ConstructCombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float(CombatBehaviorTreeNodeObject1_CombatBehaviorRepeat_float* object, const float& arg1)
{
    FUN_1410cb900(object);
    object->vtable = DAT_142d66b88;
    object->arg1 = arg1;
    return object;
}
}   // namespace f4m_1410d5440

// @f4 0x1410d5480
namespace f4m_1410d5480 {
struct StringEntry;
struct BehaviorNode;

struct FixedString
{
    StringEntry* entry;
};

struct AcquireResourceNode
{
    const void* dispatch;
    FixedString nodeName;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    FixedString resourceName;
    uint32_t priority;
    uint32_t flags;
};

extern const char DAT_142d66d08;

void FUN_1410cb900(AcquireResourceNode* node);
void FUN_141b41d70(FixedString* destination, const FixedString* source);

AcquireResourceNode* FUN_1410d5480(AcquireResourceNode* node, const FixedString* resourceName,
                                   const uint32_t* priority, const uint32_t* flags)
{
    FUN_1410cb900(node);
    node->dispatch = &DAT_142d66d08;
    FUN_141b41d70(&node->resourceName, resourceName);
    node->priority = *priority;
    node->flags = *flags;
    return node;
}
}   // namespace f4m_1410d5480

// @f4 0x1410d54e0
namespace f4m_1410d54e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66ca8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410d54e0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410d54e0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d66ca8;
    return this;
}
}   // namespace f4m_1410d54e0

// @f4 0x1410d5510
namespace f4m_1410d5510 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d67008[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410d5510();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410d5510()
{
    FUN_1410cb900(this);
    vftable = DAT_142d67008;
    return this;
}
}   // namespace f4m_1410d5510

// @f4 0x1410d5540
namespace f4m_1410d5540 {
struct DispatchObject1410d5540 { const void* dispatch; };
extern const char DAT_142d66ee8[];
void FUN_1410cb900(DispatchObject1410d5540* self);

DispatchObject1410d5540* FUN_1410d5540(DispatchObject1410d5540* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d66ee8;
    return self;
}
}   // namespace f4m_1410d5540

// @f4 0x1410d5570
namespace f4m_1410d5570 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66e28[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410d5570();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410d5570()
{
    FUN_1410cb900(this);
    vftable = DAT_142d66e28;
    return this;
}
}   // namespace f4m_1410d5570

// @f4 0x1410d55a0
namespace f4m_1410d55a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66c48[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410d55a0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410d55a0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d66c48;
    return this;
}
}   // namespace f4m_1410d55a0

// @f4 0x1410d55d0
namespace f4m_1410d55d0 {
struct DispatchObject1410d55d0 { const void* dispatch; };
extern const char DAT_142d66d68[];
void FUN_1410cb900(DispatchObject1410d55d0* self);

DispatchObject1410d55d0* FUN_1410d55d0(DispatchObject1410d55d0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d66d68;
    return self;
}
}   // namespace f4m_1410d55d0

// @f4 0x1410d5600
namespace f4m_1410d5600 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d66fa8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410d5600();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410d5600()
{
    FUN_1410cb900(this);
    vftable = DAT_142d66fa8;
    return this;
}
}   // namespace f4m_1410d5600

// @f4 0x1410d5630
namespace f4m_1410d5630 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1410d5630 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d67068[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextAcquireObject@@P81@EAA_NXZ@@_NUOpEquals@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_1410d5630* ConstructCombatBehaviorTreeValueNodeT_1410d5630(CombatBehaviorTreeValueNodeT_1410d5630* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d67068;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1410d5630

// @f4 0x1410d5680
namespace f4m_1410d5680 {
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

// src: reasoned name. An object whose data block at +0x68 is described by a layout.
struct LayoutData40 {
    char unk00[0x68];
    char block[1];  // 68
};

DataLayout* FUN_1410d8d10();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* FUN_1410d5680(LayoutData40* object)
{
    DataLayout* layout = FUN_1410d8d10();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_1410d5680

// @f4 0x1410d5700
namespace f4m_1410d5700 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1410d5700: construct the array allocator and base, then return it.
void* FUN_1410d5700(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1410d5700

// @f4 0x1410d5740
namespace f4m_1410d5740 {
struct Member_FUN_1402f7bf0
{
    void FUN_1402f7bf0(const Member_FUN_1402f7bf0* other) throw();
    char pad[0x10];
};

struct Item_1410d5740
{
    uint32_t v00;
    uint32_t pad04;
    Member_FUN_1402f7bf0 member;    // 0x08
    uint32_t v18;
    uint32_t v1c;
    uint32_t v20;
    uint32_t v24;
    uint32_t v28;
};

Item_1410d5740* FUN_1410d5740(Item_1410d5740* self, const Item_1410d5740* other)
{
    self->v00 = other->v00;
    self->member.FUN_1402f7bf0(&other->member);
    self->v18 = other->v18;
    self->v1c = other->v1c;
    self->v20 = other->v20;
    self->v24 = other->v24;
    self->v28 = other->v28;
    return self;
}
}   // namespace f4m_1410d5740

// @f4 0x1410d5790
namespace f4m_1410d5790 {
uint64_t FUN_1402f7bf0(uint64_t, uint64_t);

uint64_t FUN_1410d5790(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4, uint64_t arg5, float arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>((arg1 + 8) - 0x8) = value1;
    FUN_1402f7bf0((arg1 + 8), arg3);
    *reinterpret_cast<float*>(arg1 + 0x18) = arg4;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value9;
    *reinterpret_cast<float*>(arg1 + 0x28) = arg6;
    return arg1;
}
}   // namespace f4m_1410d5790

// @f4 0x1410d57f0
namespace f4m_1410d57f0 {
// src: PC_PDB_2019 0x1410d57f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class TBO_InstanceData;
class TESForm;

struct BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f
{
    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f() : unk00(0) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0x4];
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    ~BGSObjectInstance();

    uint8_t data[0x10];
};

struct NiPoint3
{
    NiPoint3(const NiPoint3& a) : unk00(a.unk00), unk04(a.unk04), unk08(a.unk08) {}

    float unk00;
    float unk04;
    float unk08;
};

extern NiPoint3 DAT_145c08da0;

class CombatAcquireObject
{
public:
    CombatAcquireObject();

    BSPointerHandle_TESObjectREFR_BSUntypedPointerHa_606f hRef;   // 00 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
    BGSObjectInstance Object;   // 08
    float fRadius;   // 18
    NiPoint3 Location;   // 1C NiPoint3
    float fAngle;   // 28
};

CombatAcquireObject::CombatAcquireObject()
    : hRef(), Object(0, 0), fRadius(-1.0f), Location(DAT_145c08da0), fAngle(-340282346638528859811704183484516925440.0f)
{
}
}   // namespace f4m_1410d57f0

// @f4 0x1410d5850
namespace f4m_1410d5850 {
struct Object;
struct Arg1;

struct Member18_Object
{
	char data[0x10];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
};

struct Member8_Arg1
{
	char data[0x10];
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Arg1 k8;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
};

void FUN_1402f7bf0(void*, void*);

Object* FUN_1410d5850(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = apArg1->u0;
	FUN_1402f7bf0(&apThis->k18, &apArg1->k8);
	apThis->u28 = apArg1->u18;
	apThis->u2c = apArg1->u1c;
	apThis->u30 = apArg1->u20;
	apThis->u34 = apArg1->u24;
	apThis->u38 = apArg1->u28;
	return apThis;
}
}   // namespace f4m_1410d5850

// @f4 0x1410d58b0
namespace f4m_1410d58b0 {
struct TESForm;  // src: PDB 1.10.155

// src: PDB 1.10.155 - NiPoint3
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }
};

// src: PDB 1.10.155 - NiPointer<T>
template <typename T>
struct NiPointer
{
    T* m_pObject;

    NiPointer() : m_pObject(nullptr) {}
};

struct CombatPath;
struct CombatAimController;

// src: PDB 1.10.155 - BGSObjectInstance
struct BGSObjectInstance
{
    TESForm* pObject;
    void* spInstanceData;
};

// src: PDB 1.10.155 - BGSObjectInstance::BGSObjectInstance
extern "C" void FUN_1402f7b50(BGSObjectInstance* apThis, void* apObject, void* apInstanceData);

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO  // src: PDB 1.10.155

// src: PDB 1.10.155 - BSUntypedPointerHandle<21,5>
struct BSUntypedPointerHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155 - BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
struct BSPointerHandle : BSUntypedPointerHandle
{
};

// src: PDB 1.10.155 - CombatAcquireObject
struct CombatAcquireObject
{
    BSPointerHandle hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// src: PDB 1.10.155 - CombatBehaviorAccessors
struct CombatBehaviorAccessors
{
};

// src: PDB 1.10.155 - CombatBehavior
struct CombatBehavior : CombatBehaviorAccessors
{
};

// src: PDB 1.10.155 - CombatBehaviorAction
struct CombatBehaviorAction : CombatBehavior
{
};

// src: PDB 1.10.155 - CombatBehaviorAcquireFurniture
struct CombatBehaviorAcquireFurniture : CombatBehaviorAction
{
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    CombatAcquireObject Furniture;

    CombatBehaviorAcquireFurniture();
};

// CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture  // src: PDB 1.10.155
CombatBehaviorAcquireFurniture::CombatBehaviorAcquireFurniture()
{
    Furniture.hRef.iBits = 0;
    FUN_1402f7b50(&Furniture.Object, nullptr, nullptr);
    Furniture.fRadius = -1.0f;
    Furniture.Location = DAT_145c08da0;
    Furniture.fAngle = -FLT_MAX;
}
}   // namespace f4m_1410d58b0

// @f4 0x1410d5920
namespace f4m_1410d5920 {
class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    T* m_pObject;
};

class BSPointerHandle_1410d5920
{
public:
    BSPointerHandle_1410d5920(const BSPointerHandle_1410d5920& aRhs) : uiHandle(aRhs.uiHandle) {}
    uint32_t uiHandle;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);
    void* pObject;
    void* spInstanceData;
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    float x, y, z;
};

class CombatAcquireObject
{
public:
    BSPointerHandle_1410d5920 hRef;     // 0x00
    BGSObjectInstance Object;           // 0x08
    float fRadius;                      // 0x18
    NiPoint3 Location;                  // 0x1c
    float fAngle;                       // 0x28
};

class AITimer
{
public:
    AITimer() : fTimer(-FLT_MAX), fTargetTime(-FLT_MAX) {}
    float fTimer;
    float fTargetTime;
};

class CombatBehaviorContextAcquireObject;

template <class T>
class CombatBehaviorContextAction {};

class CombatBehaviorAcquireItem : public CombatBehaviorContextAction<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorAcquireItem(const CombatAcquireObject& arItem);

    NiPointer<CombatPath> spPath;   // 0x00
    CombatAcquireObject Item;       // 0x08
    AITimer PickupTimer;            // 0x38
    AITimer WaitTimer;              // 0x40
};

// src: PC_PDB_2019 0x1410d5920
CombatBehaviorAcquireItem::CombatBehaviorAcquireItem(const CombatAcquireObject& arItem)
    : Item(arItem)
{
}
}   // namespace f4m_1410d5920

// @f4 0x1410d59a0
namespace f4m_1410d59a0 {
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
};

struct Bounds {
    void* head;
    uint32_t count;
    Sub sub;
    float scale;
    float origin[3];
    float limit0;
    uint32_t unk34;
    float limit1;
    float limit2;
    float limit3;
    float limit4;
};

extern float DAT_145c08da0, DAT_145c08da4, DAT_145c08da8;
void FUN_1402f7b50(Sub* sub, uint32_t a, uint32_t b);

Bounds* FUN_1410d59a0(Bounds* self)
{
    self->head = 0;
    self->count = 0;
    FUN_1402f7b50(&self->sub, 0, 0);
    self->scale = -1.0f;
    self->origin[0] = DAT_145c08da0;
    self->origin[1] = DAT_145c08da4;
    self->origin[2] = DAT_145c08da8;
    self->limit0 = -3.402823466e+38f;
    self->limit1 = -3.402823466e+38f;
    self->limit2 = -3.402823466e+38f;
    self->limit3 = -3.402823466e+38f;
    self->limit4 = -3.402823466e+38f;
    return self;
}
}   // namespace f4m_1410d59a0

// @f4 0x1410d5a20
namespace f4m_1410d5a20 {
// src: PC_PDB_2019 0x1410d5a20
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatBehaviorContextBase {};
template <class T, class B> class CombatBehaviorStaticBlackboardBase {};
template <class B> class CombatStaticBlackboard
{
public:
    CombatStaticBlackboard();
};
template <class T> class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    CombatBehaviorContextAcquireObject();
    unsigned int uiState;              // +0x00
    BGSObjectInstance kCurrentObject;  // +0x08
    float fCurrentDistance;            // +0x18
    NiPoint3 kCurrentLocation;         // +0x1c
    float fCurrentScore;               // +0x28
    unsigned int pad2c;
    unsigned int uiCount;              // +0x30
    BGSObjectInstance kBestObject;     // +0x38
    float fBestDistance;               // +0x48
    NiPoint3 kBestLocation;            // +0x4c
    float fBestScore;                  // +0x58
    unsigned int pad5c;
    void* pTimer;                      // +0x60
};

CombatBehaviorContextAcquireObject::CombatBehaviorContextAcquireObject()
    : uiState(0), kCurrentObject(0, 0), fCurrentDistance(-1.0f), kCurrentLocation(DAT_145c08da0), fCurrentScore(-3.402823466e+38f),
      uiCount(0), kBestObject(0, 0), fBestDistance(-1.0f), kBestLocation(DAT_145c08da0), fBestScore(-3.402823466e+38f), pTimer(0)
{
}
}   // namespace f4m_1410d5a20

// @f4 0x1410d5ae0
namespace f4m_1410d5ae0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
};
void FUN_141b10fd0(Object* apThis);
void FUN_141b10d00(void* apThis);

Object* FUN_1410d5ae0(Object* apThis)
{
	FUN_141b10fd0(apThis);
	FUN_141b10d00(&apThis->k10);
	apThis->u18 = 0;
	return apThis;
}
}   // namespace f4m_1410d5ae0

// @f4 0x1410d5b30
namespace f4m_1410d5b30 {
class CombatBehaviorTree;
void FUN_1410c9500(CombatBehaviorTree* tree, const char* name);

// The base of the combat behavior trees.  src: RTTI (base class of the tree built here; name reasoned)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatBehaviorTree {
public:
    CombatBehaviorTree(const char* name) { FUN_1410c9500(this, name); }

    virtual void Unknown0();
};

// The behavior tree for acquiring an object.  src: RTTI
class CombatBehaviorTreeAcquireObject : public CombatBehaviorTree {
public:
    CombatBehaviorTreeAcquireObject();

    virtual void Unknown0();
};

// src: RTTI (the vtable this constructor installs), STRING "AcquireObject"
CombatBehaviorTreeAcquireObject::CombatBehaviorTreeAcquireObject() : CombatBehaviorTree("AcquireObject")
{
}
}   // namespace f4m_1410d5b30

// @f4 0x1410d5b80
namespace f4m_1410d5b80 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_1402f7b50(void*, int, int);

struct Data {
    int field0;
    uint8_t pad4[0x14];
    float field18;
    float field1c;
    float field20;
    float field24;
    uint32_t field28;
    uint8_t pad2c[0x4];
    uint32_t field30;
    uint8_t pad34[0x4];
    float field38;
    uint8_t pad3c[0xc];
    float field48;
    float field4c;
    float field50;
    float field54;
    uint32_t field58;
};

Data* FUN_1410d5b80(Data* data)
{
    data->field0 = 0;
    FUN_1402f7b50((void*)((uint8_t*)data + 8), 0, 0);
    data->field18 = -1.0f;
    data->field1c = DAT_145c08da0;
    data->field20 = DAT_145c08da4;
    (&data->field24)[0] = DAT_145c08da8;
    data->field28 = 0xff7fffffu;
    data->field30 = 0;
    FUN_1402f7b50((void*)((uint8_t*)data + 0x38), 0, 0);
    data->field48 = -1.0f;
    data->field4c = DAT_145c08da0;
    data->field50 = DAT_145c08da4;
    (&data->field54)[0] = DAT_145c08da8;
    data->field58 = 0xff7fffffu;
    return data;
}
}   // namespace f4m_1410d5b80

// @f4 0x1410d5c30
namespace f4m_1410d5c30 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    unsigned char m38; // +0x38
    uint8_t pad39[0xf];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    uint8_t pad5c[0x4];
    float m60; // +0x60
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
};

void FUN_1402f7bf0(void*, void*);

void* FUN_1410d5c30(Object2* apArg1, Object* apArg2, Object3* apArg3, float apArg4)
{
    apArg1->m0 = apArg2->m0;
    FUN_1402f7bf0(&apArg1->m8, &apArg2->m8);
    apArg1->m18 = apArg2->m18;
    apArg1->m1c = apArg2->m1c;
    apArg1->m20 = apArg2->m20;
    apArg1->m24 = apArg2->m24;
    apArg1->m28 = apArg2->m28;
    apArg1->m30 = apArg3->m0;
    FUN_1402f7bf0(&apArg1->m38, &apArg3->m8);
    apArg1->m48 = apArg3->m18;
    apArg1->m4c = apArg3->m1c;
    apArg1->m50 = apArg3->m20;
    apArg1->m54 = apArg3->m24;
    apArg1->m58 = apArg3->m28;
    (&apArg1->m60)[0] = apArg4;
    return apArg1;
}
}   // namespace f4m_1410d5c30

// @f4 0x1410d5cd0
namespace f4m_1410d5cd0 {
class TESForm;
class TBO_InstanceData;

class NiPoint3
{
public:
	NiPoint3() {}
	NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
	NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

	float x;
	float y;
	float z;
};

// A shared NiPoint3 constant (no symbol yet).
extern const NiPoint3 g_145c08da0;

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

class CombatAcquireObject
{
public:
	CombatAcquireObject() :
		iType(0),
		ObjectInstance(0, 0),
		fRadius(-1.0f),
		Location(g_145c08da0),
		fPriority(-FLT_MAX)
	{
	}

	unsigned int iType;
	BGSObjectInstance ObjectInstance;
	float fRadius;
	NiPoint3 Location;
	float fPriority;
};

class CombatBehaviorFindObject
{
public:
	class ObjectData
	{
	public:
		ObjectData();

		CombatAcquireObject Object;
		CombatAcquireObject SecondaryObject;
		float fScore;
	};
};

// src: PC_PDB_2019 0x1410d5cd0
CombatBehaviorFindObject::ObjectData::ObjectData()
{
}
}   // namespace f4m_1410d5cd0

// @f4 0x1410d5db0
namespace f4m_1410d5db0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1410d5db0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1410d5db0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1410d5db0

// @f4 0x1410d5de0
namespace f4m_1410d5de0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1410d5de0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1410d5de0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1410d5de0

// @f4 0x1410d5e10
namespace f4m_1410d5e10 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* first;
    uint8_t body[0x28];
    RefCounted* second;
    uint8_t tail[0x30];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);

static inline void Release(RefCounted* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DtorFn)(RefCounted*, int);
            ((DtorFn)obj->vtable[0])(obj, 1);
        }
    }
}

void FUN_1410d5e10(EntryArray* arr)
{
    if (arr->data) {
        if (arr->size) {
            Entry* e = (Entry*)((uint8_t*)arr->data + 0x10);
            uint64_t count = arr->size;
            do {
                Release(e->second);
                Release(e->first);
                e = (Entry*)((uint8_t*)e + 0x68);
                --count;
            } while (count != 0);
        }
        arr->Deallocate();
        arr->size = 0;
    }
    FUN_141b10fc0((uint8_t*)arr + 0x10);
    FUN_141b11250(arr);
}
}   // namespace f4m_1410d5e10

// @f4 0x1410d5ea0
namespace f4m_1410d5ea0 {
struct RefCounted {
    void** vtable;
    long refCount;
};

struct Entry {
    RefCounted* a;
    uint8_t pad8[0x28];
    RefCounted* b;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear();
};

void FUN_141b10fc0(void* obj);
void FUN_141b11250(void* obj);

static inline void Release(RefCounted* p)
{
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            ((void (*)(RefCounted*, int))p->vtable[0])(p, 1);
        }
    }
}

void EntryArray::Clear()
{
    if (data) {
        if (size) {
            Entry* e = (Entry*)((uint8_t*)data + 0x10);
            uint64_t n = size;
            do {
                Release(e->b);
                Release(e->a);
                e = (Entry*)((uint8_t*)e + 0x68);
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0((uint8_t*)this + 0x10);
    FUN_141b11250(this);
}
}   // namespace f4m_1410d5ea0

// @f4 0x1410d5f50
namespace f4m_1410d5f50 {
// Describes one member of an object: handler with the member's offset at 0x10.
class MemberHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Apply(void* member);  // slot 4

    void* unk08;
    uint32_t offset;  // 0x10
};

// BSTArray<MemberHandler*, BSTArrayHeapAllocator>.
struct MemberHandlerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    MemberHandler** items() const { return static_cast<MemberHandler**>(data); }
};

MemberHandlerArray* FUN_1410d8d10(char* object);

// Runs every member handler of the object's type on its member.
void FUN_1410d5f50(char* object)
{
    MemberHandlerArray* handlers = FUN_1410d8d10(object);
    if (handlers->size) {
        for (uint32_t i = 0; i < handlers->size; ++i) {
            MemberHandler* handler = handlers->items()[i];
            handler->Apply(object + handler->offset);
        }
    }
}
}   // namespace f4m_1410d5f50

// @f4 0x1410d5fb0
namespace f4m_1410d5fb0 {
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

PointerArray* FUN_1410d8d10(void* object);

void FUN_1410d5fb0(void* object) {
    PointerArray* children = FUN_1410d8d10(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_1410d5fb0
