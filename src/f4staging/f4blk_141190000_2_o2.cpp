// src/f4staging/f4blk_141190000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x141192080
namespace f4m_141192080 {
struct ConditionTarget
{
    uint16_t unk00;
    uint8_t kind;
};

struct ConditionEntry
{
    uint16_t unk00;
    uint8_t kind;
    uint8_t flags;
    uint32_t unk04;
    uint64_t unk08;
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
};

typedef bool (*ConditionTest)(const ConditionEntry* entry, const ConditionTarget* target);

extern ConditionTest** DAT_145a5cf50;

struct ConditionList
{
    uint32_t capacity;
    uint32_t unk04;
    union
    {
        ConditionEntry* heap;
        ConditionEntry local[2];
    };
    uint32_t size;

    ConditionEntry* GetData() { return (capacity & 0x80000000) ? local : heap; }
    ConditionEntry* begin() { return size == 0 ? 0 : GetData(); }
    ConditionEntry* end() { return size == 0 ? 0 : GetData() + size; }

    int FUN_141192080(const ConditionTarget* const* target);
};

int ConditionList::FUN_141192080(const ConditionTarget* const* target)
{
    int result = 1;
    for (ConditionEntry& entry : *this)
    {
        if (!(entry.flags & 0x80))
        {
            const ConditionTarget* current = *target;
            uint32_t passed = DAT_145a5cf50[entry.kind][current->kind](&entry, current);
            if (static_cast<uint8_t>(passed) == static_cast<uint8_t>(entry.flags & 1))
            {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_141192080

// @f4 0x141192340
namespace f4m_141192340 {
struct UnkStruct_140886900 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140886900* FUN_141195790();

extern "C" uint32_t FUN_141192340()
{
    UnkStruct_140886900* ptr = FUN_141195790();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace f4m_141192340

// @f4 0x141192360
namespace f4m_141192360 {
struct UnkStruct_140886900 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140886900* FUN_141195790();

extern "C" uint32_t FUN_141192360()
{
    UnkStruct_140886900* ptr = FUN_141195790();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 8;
    return val;
}
}   // namespace f4m_141192360

// @f4 0x1411923c0
namespace f4m_1411923c0 {
extern "C" uint32_t FUN_141190fa0(void* self, void* a, uint32_t b, uint32_t c);
extern "C" void FUN_141191160(void* self, void* a, uint32_t b, uint32_t c);

struct Cls_1411923c0 {
    uint8_t unk00[0x58];
    uint32_t unk58;
};

extern "C" void FUN_1411923c0(Cls_1411923c0* self, void* a)
{
    uint32_t esi = self->unk58;
    if (esi <= 1) {
        return;
    }
    uint32_t esi2 = esi - 1;
    if (esi2 == 0) {
        return;
    }
    uint32_t edi = FUN_141190fa0(self, a, 0, esi2);
    if (edi != 0) {
        FUN_141191160(self, a, 0, edi - 1);
    }
    if (edi < self->unk58 - 1) {
        FUN_141191160(self, a, edi + 1, esi2);
    }
}
}   // namespace f4m_1411923c0

// @f4 0x141192480
namespace f4m_141192480 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* FUN_141192480();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_141192480()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_141192480

// @f4 0x1411924b0
namespace f4m_1411924b0 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* FUN_1411924b0(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x68);
    return self;
}
}   // namespace f4m_1411924b0

// @f4 0x141192510
namespace f4m_141192510 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x58.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x54];
    Member member;

    Holder* FUN_141192510();
};

void FUN_141b10d00(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::FUN_141192510()
{
    count = 2147483648;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_141192510

// @f4 0x141192540
namespace f4m_141192540 {
extern "C" {
    void FUN_141b10d00(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
    uint32_t unk_field_9;
};

void* FUN_141192540(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    FUN_141b10d00((uint8_t*)self + 0x68);
    return self;
}
}   // namespace f4m_141192540

// @f4 0x1411925a0
namespace f4m_1411925a0 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
};

void FUN_1410c5060(Object*, float);

Object* FUN_1411925a0(Object* apThis)
{
	FUN_1410c5060(apThis, 0.25f);
	apThis->u8 = 0xff7fffff;
	apThis->uc = 0xff7fffff;
	return apThis;
}
}   // namespace f4m_1411925a0

// @f4 0x1411925d0
namespace f4m_1411925d0 {
void FUN_141192a40(void* apThis);

void* FUN_1411925d0(void* apThis)
{
	FUN_141192a40(apThis);
	return apThis;
}
}   // namespace f4m_1411925d0

// @f4 0x141192620
namespace f4m_141192620 {
void FUN_141192a40(void* apThis);

void* FUN_141192620(void* apThis)
{
	FUN_141192a40(apThis);
	return apThis;
}
}   // namespace f4m_141192620

// @f4 0x141192640
namespace f4m_141192640 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned char u30;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern void* DAT_142d74ba8[];
void FUN_1410cb900();

Object* FUN_141192640(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d74ba8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141192640

// @f4 0x141192690
namespace f4m_141192690 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d745a8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141192690();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141192690()
{
    FUN_1410cb900(this);
    vftable = DAT_142d745a8;
    return this;
}
}   // namespace f4m_141192690

// @f4 0x1411926c0
namespace f4m_1411926c0 {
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
extern void* DAT_142d74ae8[];

Object* FUN_1411926c0(Object* apThis, Source* apOther)
{
	FUN_1410cb900(apThis, apOther);
	apThis->pVtable = DAT_142d74ae8;
	apThis->u28 = apOther->u0;
	apThis->u30 = apOther->u8;
	return apThis;
}
}   // namespace f4m_1411926c0

// @f4 0x141192700
namespace f4m_141192700 {
uint64_t FUN_1410cb900();
uint64_t FUN_141b41d70(uint64_t, uint64_t);

extern unsigned char DAT_142d74968[];

uint64_t FUN_141192700(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    FUN_1410cb900();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d74968);
    FUN_141b41d70(arg1 + 0x28, arg2);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value4;
    return arg1;
}
}   // namespace f4m_141192700

// @f4 0x141192750
namespace f4m_141192750 {
struct DispatchObject141192750 { const void* dispatch; };
extern const char DAT_142d74a28[];
void FUN_1410cb900(DispatchObject141192750* self);

DispatchObject141192750* FUN_141192750(DispatchObject141192750* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d74a28;
    return self;
}
}   // namespace f4m_141192750

// @f4 0x141192780
namespace f4m_141192780 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74728[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141192780();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141192780()
{
    FUN_1410cb900(this);
    vftable = DAT_142d74728;
    return this;
}
}   // namespace f4m_141192780

// @f4 0x1411927b0
namespace f4m_1411927b0 {
struct DispatchObject1411927b0 { const void* dispatch; };
extern const char DAT_142d748a8[];
void FUN_1410cb900(DispatchObject1411927b0* self);

DispatchObject1411927b0* FUN_1411927b0(DispatchObject1411927b0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d748a8;
    return self;
}
}   // namespace f4m_1411927b0

// @f4 0x1411927e0
namespace f4m_1411927e0 {
struct DispatchObject1411927e0 { const void* dispatch; };
extern const char DAT_142d74668[];
void FUN_1410cb900(DispatchObject1411927e0* self);

DispatchObject1411927e0* FUN_1411927e0(DispatchObject1411927e0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d74668;
    return self;
}
}   // namespace f4m_1411927e0

// @f4 0x141192810
namespace f4m_141192810 {
struct DispatchObject141192810 { const void* dispatch; };
extern const char DAT_142d747e8[];
void FUN_1410cb900(DispatchObject141192810* self);

DispatchObject141192810* FUN_141192810(DispatchObject141192810* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d747e8;
    return self;
}
}   // namespace f4m_141192810

// @f4 0x141192840
namespace f4m_141192840 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d749c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141192840();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141192840()
{
    FUN_1410cb900(this);
    vftable = DAT_142d749c8;
    return this;
}
}   // namespace f4m_141192840

// @f4 0x141192870
namespace f4m_141192870 {
struct DispatchObject141192870 { const void* dispatch; };
extern const char DAT_142d74a88[];
void FUN_1410cb900(DispatchObject141192870* self);

DispatchObject141192870* FUN_141192870(DispatchObject141192870* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d74a88;
    return self;
}
}   // namespace f4m_141192870

// @f4 0x1411928a0
namespace f4m_1411928a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d746c8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411928a0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411928a0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d746c8;
    return this;
}
}   // namespace f4m_1411928a0

// @f4 0x1411928d0
namespace f4m_1411928d0 {
struct DispatchObject1411928d0 { const void* dispatch; };
extern const char DAT_142d74848[];
void FUN_1410cb900(DispatchObject1411928d0* self);

DispatchObject1411928d0* FUN_1411928d0(DispatchObject1411928d0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d74848;
    return self;
}
}   // namespace f4m_1411928d0

// @f4 0x141192900
namespace f4m_141192900 {
struct DispatchObject141192900 { const void* dispatch; };
extern const char DAT_142d74908[];
void FUN_1410cb900(DispatchObject141192900* self);

DispatchObject141192900* FUN_141192900(DispatchObject141192900* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d74908;
    return self;
}
}   // namespace f4m_141192900

// @f4 0x141192930
namespace f4m_141192930 {
struct DispatchObject141192930 { const void* dispatch; };
extern const char DAT_142d74608[];
void FUN_1410cb900(DispatchObject141192930* self);

DispatchObject141192930* FUN_141192930(DispatchObject141192930* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d74608;
    return self;
}
}   // namespace f4m_141192930

// @f4 0x141192960
namespace f4m_141192960 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d74788[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141192960();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141192960()
{
    FUN_1410cb900(this);
    vftable = DAT_142d74788;
    return this;
}
}   // namespace f4m_141192960

// @f4 0x141192990
namespace f4m_141192990 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_141192990 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d74b48[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA_NXZ@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_141192990* ConstructCombatBehaviorTreeValueNodeT_141192990(CombatBehaviorTreeValueNodeT_141192990* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d74b48;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141192990

// @f4 0x1411929e0
namespace f4m_1411929e0 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_1411929e0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d74c08[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@MV?$CombatBehaviorExpression@V?$CombatBehaviorFunc2@P6AMPEAVActor@@0@ZVCombatBehaviorAttacker@CombatBehaviorTree@@VCombatBehaviorTarget@3@@@@@@@6B@
CombatBehaviorTreeValueNodeT_1411929e0* ConstructCombatBehaviorTreeValueNodeT_1411929e0(CombatBehaviorTreeValueNodeT_1411929e0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d74c08;
    object->expression = expression;
    return object;
}
}   // namespace f4m_1411929e0

// @f4 0x141192a40
namespace f4m_141192a40 {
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

// src: reasoned name. An object whose data block at +0x8 is described by a layout.
struct LayoutData8 {
    char unk00[0x8];
    char block[1];  // 8
};

DataLayout* FUN_141195790();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData8* FUN_141192a40(LayoutData8* object)
{
    DataLayout* layout = FUN_141195790();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_141192a40

// @f4 0x141192ac0
namespace f4m_141192ac0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};

extern void* DAT_142d74508[];
void FUN_141001360();
unsigned __int64 FUN_141195790();
void FUN_1411908f0(unsigned __int64, Object*, unsigned int);

Object* FUN_141192ac0(Object* apThis)
{
	FUN_141001360();
	apThis->pVtable = DAT_142d74508;
	apThis->u10 = 0;
	unsigned __int64 r1 = FUN_141195790();
	FUN_1411908f0(r1, apThis, 8);
	return apThis;
}
}   // namespace f4m_141192ac0

// @f4 0x141192b00
namespace f4m_141192b00 {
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
RecordArray* FUN_141192b00(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141192b00

// @f4 0x141192c00
namespace f4m_141192c00 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeRangedMovement {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeRangedMovement (src: RTTI)
extern const void* const DAT_142d74320[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "RangedMovement": constructor of CombatBehaviorTreeRangedMovement
CombatBehaviorTreeRangedMovement* ConstructCombatBehaviorTreeRangedMovement(CombatBehaviorTreeRangedMovement* tree)
{
    FUN_1410c9500(tree, "RangedMovement");
    tree->vtable = DAT_142d74320;
    return tree;
}
}   // namespace f4m_141192c00

// @f4 0x141192c30
namespace f4m_141192c30 {
// FUN_141192c30: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141192c30 {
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
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141192c30 {
    void FUN_141192c30();

    SmallArrayAllocator_141192c30 allocator;  // 00
    BSTArrayBase              base;       // 58
};

void SmallArray_141192c30::FUN_141192c30()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141192c30

// @f4 0x141192c70
namespace f4m_141192c70 {
// The count and storage core of a small-array allocator with an inline buffer.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        NiPoint3 InternalBuffer[8];
        void* pExternal;
    } Buffer;
};

// A small array: the allocator followed by the element count.  src: PDB 1.10.155
struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    BSTArrayBase Base;
};

void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore* pCore);
void FUN_141b10fc0(BSTArrayBase* pBase);

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >::~BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<96> >  // src: PDB 1.10.155
void FUN_141192c70(BSTSmallArrayExtendedBuffer* pThis)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer)
        pBuffer = pThis->Core.Buffer.InternalBuffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        FUN_141b11be0(&pThis->Core);
        pThis->Base.size = 0;
    }
    FUN_141b10fc0(&pThis->Base);
}
}   // namespace f4m_141192c70

// @f4 0x141192cd0
namespace f4m_141192cd0 {
extern void FUN_141b11be0(void*);
extern void FUN_141b10fc0(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls141192cd0 {
public:
    uint32_t f00;           // +0x00 tag bits
    char pad1[4];           // Q4 debt (0x04-0x07)
    void* f08;              // +0x08 link
    char pad2[0x48];        // Q4 debt (0x10-0x57)
    uint32_t f58;           // +0x58

    void FUN_141192cd0();
};

void Cls141192cd0::FUN_141192cd0()
{
    void* p = (f00 & 0x80000000u) ? (void*)&f08 : f08;
    if (p) {
        FUN_141b11be0(this);
        f58 = 0;
    }
    FUN_141b10fc0(&f58);
}
}   // namespace f4m_141192cd0

// @f4 0x141192d10
namespace f4m_141192d10 {
// FUN_141192d10: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141192d10 {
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
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141192d10 {
    void FUN_141192d10();

    SmallArrayAllocator_141192d10 allocator;  // 00
    BSTArrayBase              base;       // 68
};

void SmallArray_141192d10::FUN_141192d10()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141192d10

// @f4 0x141192d50
namespace f4m_141192d50 {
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

PointerArray* FUN_141195790(void* object);

void FUN_141192d50(void* object) {
    PointerArray* children = FUN_141195790(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141192d50

// @f4 0x141192db0
namespace f4m_141192db0 {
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

PointerArray* FUN_141195790(void* object);

void FUN_141192db0(void* object) {
    PointerArray* children = FUN_141195790(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141192db0

// @f4 0x141192e40
namespace f4m_141192e40 {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);
void FUN_1410cb940(Object* obj);

void FUN_141192e40(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    FUN_1410cb940(obj);
}
}   // namespace f4m_141192e40

// @f4 0x141192f40
namespace f4m_141192f40 {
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

PointerArray* FUN_141195790(void* object);

void FUN_141192f40(void* object) {
    PointerArray* children = FUN_141195790(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141192f40

// @f4 0x141192fb0
namespace f4m_141192fb0 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141192fb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_141192fb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141192fb0
