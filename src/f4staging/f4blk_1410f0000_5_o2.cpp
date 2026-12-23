// src/f4staging/f4blk_1410f0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1410f51c0
namespace f4m_1410f51c0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* FUN_1410f6ed0();

extern "C" uint32_t FUN_1410f51c0()
{
    UnkStruct_140879730* ptr = FUN_1410f6ed0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_1410f51c0

// @f4 0x1410f51e0
namespace f4m_1410f51e0 {
struct UnkStruct_140879730 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_140879730* FUN_1410f6ed0();

extern "C" uint32_t FUN_1410f51e0()
{
    UnkStruct_140879730* ptr = FUN_1410f6ed0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace f4m_1410f51e0

// @f4 0x1410f52c0
namespace f4m_1410f52c0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned char u40;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* DAT_142d698b8[];
void FUN_1410cb900();

Object* FUN_1410f52c0(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d698b8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = apArg1->u10;
	apThis->u40 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_1410f52c0

// @f4 0x1410f5320
namespace f4m_1410f5320 {
extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d69438;

struct FUN_1410f5320_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" FUN_1410f5320_Struct* FUN_1410f5320(FUN_1410f5320_Struct* self, uint64_t* src, uint32_t* value)
{
    FUN_1410cb900(self);
    self->vtable = &DAT_142d69438;
    self->unk28 = *src;
    self->unk30 = *value;
    return self;
}
}   // namespace f4m_1410f5320

// @f4 0x1410f5370
namespace f4m_1410f5370 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d693d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f5370();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f5370()
{
    FUN_1410cb900(this);
    vftable = DAT_142d693d8;
    return this;
}
}   // namespace f4m_1410f5370

// @f4 0x1410f53a0
namespace f4m_1410f53a0 {
struct DispatchObject1410f53a0 { const void* dispatch; };
extern const char DAT_142d695b8[];
void FUN_1410cb900(DispatchObject1410f53a0* self);

DispatchObject1410f53a0* FUN_1410f53a0(DispatchObject1410f53a0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d695b8;
    return self;
}
}   // namespace f4m_1410f53a0

// @f4 0x1410f53d0
namespace f4m_1410f53d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69678[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f53d0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f53d0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69678;
    return this;
}
}   // namespace f4m_1410f53d0

// @f4 0x1410f5400
namespace f4m_1410f5400 {
struct DispatchObject1410f5400 { const void* dispatch; };
extern const char DAT_142d694f8[];
void FUN_1410cb900(DispatchObject1410f5400* self);

DispatchObject1410f5400* FUN_1410f5400(DispatchObject1410f5400* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d694f8;
    return self;
}
}   // namespace f4m_1410f5400

// @f4 0x1410f5430
namespace f4m_1410f5430 {
struct DispatchObject1410f5430 { const void* dispatch; };
extern const char DAT_142d69738[];
void FUN_1410cb900(DispatchObject1410f5430* self);

DispatchObject1410f5430* FUN_1410f5430(DispatchObject1410f5430* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d69738;
    return self;
}
}   // namespace f4m_1410f5430

// @f4 0x1410f5460
namespace f4m_1410f5460 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d697f8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f5460();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f5460()
{
    FUN_1410cb900(this);
    vftable = DAT_142d697f8;
    return this;
}
}   // namespace f4m_1410f5460

// @f4 0x1410f5490
namespace f4m_1410f5490 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69558[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f5490();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f5490()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69558;
    return this;
}
}   // namespace f4m_1410f5490

// @f4 0x1410f54c0
namespace f4m_1410f54c0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69618[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f54c0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f54c0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69618;
    return this;
}
}   // namespace f4m_1410f54c0

// @f4 0x1410f54f0
namespace f4m_1410f54f0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69498[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f54f0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f54f0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69498;
    return this;
}
}   // namespace f4m_1410f54f0

// @f4 0x1410f5520
namespace f4m_1410f5520 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d696d8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f5520();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f5520()
{
    FUN_1410cb900(this);
    vftable = DAT_142d696d8;
    return this;
}
}   // namespace f4m_1410f5520

// @f4 0x1410f5550
namespace f4m_1410f5550 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d69798[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1410f5550();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1410f5550()
{
    FUN_1410cb900(this);
    vftable = DAT_142d69798;
    return this;
}
}   // namespace f4m_1410f5550

// @f4 0x1410f5580
namespace f4m_1410f5580 {
struct BehaviorNode;
struct ContextBlock {};
struct StringEntry;

typedef bool (ContextBlock::*ContextPredicate)() const;

struct BehaviorValueNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    uint64_t value;
    ContextPredicate predicate;
};

extern const char DAT_142d69858;

void FUN_1410cb900(BehaviorValueNode* node);

BehaviorValueNode* FUN_1410f5580(BehaviorValueNode* node, const ContextPredicate* predicate, uint64_t value)
{
    FUN_1410cb900(node);
    node->value = value;
    node->dispatch = &DAT_142d69858;
    node->predicate = *predicate;
    return node;
}
}   // namespace f4m_1410f5580

// @f4 0x1410f55d0
namespace f4m_1410f55d0 {
// Stand-ins for the array halves; their default constructors are FUN_141b10fd0 and FUN_141b10d00
// (constructors listed in BSTArray.h, not declared there yet).
class ArrayAllocator_FUN_141b10fd0
{
public:
    ArrayAllocator_FUN_141b10fd0();

    void* data;
    uint32_t capacity;
};

class ArrayBase_FUN_141b10d00
{
public:
    ArrayBase_FUN_141b10d00();

    uint32_t size;
};

class Array_1410f55d0
{
public:
    Array_1410f55d0();

    ArrayAllocator_FUN_141b10fd0 allocator;   // 0x00
    ArrayBase_FUN_141b10d00 base;             // 0x10
};

Array_1410f55d0::Array_1410f55d0()
{
}
}   // namespace f4m_1410f55d0

// @f4 0x1410f5660
namespace f4m_1410f5660 {
void FUN_1411649e0(void* apThis);

void* FUN_1410f5660(void* apThis)
{
	FUN_1411649e0(apThis);
	return apThis;
}
}   // namespace f4m_1410f5660

// @f4 0x1410f5680
namespace f4m_1410f5680 {
void FUN_141164950(void* apThis);

void* FUN_1410f5680(void* apThis)
{
	FUN_141164950(apThis);
	return apThis;
}
}   // namespace f4m_1410f5680

// @f4 0x1410f56a0
namespace f4m_1410f56a0 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBlock {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeBlock (src: RTTI)
extern const void* const DAT_142d69308[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Block": constructor of CombatBehaviorTreeBlock
CombatBehaviorTreeBlock* ConstructCombatBehaviorTreeBlock(CombatBehaviorTreeBlock* tree)
{
    FUN_1410c9500(tree, "Block");
    tree->vtable = DAT_142d69308;
    return tree;
}
}   // namespace f4m_1410f56a0

// @f4 0x1410f57c0
namespace f4m_1410f57c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_1410f57c0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_1410f57c0

// @f4 0x1410f5820
namespace f4m_1410f5820 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410f5820(void* apArg1, int apArg2)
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
}   // namespace f4m_1410f5820

// @f4 0x1410f5880
namespace f4m_1410f5880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410f5880(void* apArg1, int apArg2)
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
}   // namespace f4m_1410f5880

// @f4 0x1410f58e0
namespace f4m_1410f58e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorTreeCreateContextNode;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object, unsigned int flags)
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
}   // namespace f4m_1410f58e0

// @f4 0x1410f5940
namespace f4m_1410f5940 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBash@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object, unsigned int flags)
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
}   // namespace f4m_1410f5940

// @f4 0x1410f59a0
namespace f4m_1410f59a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object, unsigned int flags)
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
}   // namespace f4m_1410f59a0

// @f4 0x1410f5a00
namespace f4m_1410f5a00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object, unsigned int flags)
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
}   // namespace f4m_1410f5a00

// @f4 0x1410f5a60
namespace f4m_1410f5a60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410f5a60

// @f4 0x1410f5ac0
namespace f4m_1410f5ac0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object, unsigned int flags)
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
}   // namespace f4m_1410f5ac0

// @f4 0x1410f5b20
namespace f4m_1410f5b20 {
// FUN_1410f5b20: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class CombatBashNode
{
public:
    virtual CombatBashNode* FUN_1410f5b20(unsigned int a_flags);

    void FUN_1410cb940();
};

CombatBashNode* CombatBashNode::FUN_1410f5b20(unsigned int a_flags)
{
    FUN_1410cb940();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1410f5b20

// @f4 0x1410f5b80
namespace f4m_1410f5b80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object, unsigned int flags)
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
}   // namespace f4m_1410f5b80

// @f4 0x1410f5be0
namespace f4m_1410f5be0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object, unsigned int flags)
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
}   // namespace f4m_1410f5be0

// @f4 0x1410f5c40
namespace f4m_1410f5c40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object, unsigned int flags)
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
}   // namespace f4m_1410f5c40

// @f4 0x1410f5ca0
namespace f4m_1410f5ca0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void FUN_1410cb940(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object, unsigned int flags)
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
}   // namespace f4m_1410f5ca0

// @f4 0x1410f5d00
namespace f4m_1410f5d00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void FUN_1410cb940(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextBlock@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_1410f5d00

// @f4 0x1410f5d60
namespace f4m_1410f5d60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141164d70(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1410f5d60(void* apArg1, int apArg2)
{
    FUN_141164d70(apArg1, apArg2);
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
}   // namespace f4m_1410f5d60

// @f4 0x1410f5dc0
namespace f4m_1410f5dc0 {
struct CombatBehaviorThreadState {
    uint8_t pad000[0x148];
    int32_t status;
    uint32_t pad14c;
    uint32_t flags;
    uint32_t pad154;
    uint64_t pad158;
    CombatBehaviorThreadState* parent;

    bool IsAborting() const { return ((flags >> 3) & 1) != 0; }
};

extern __declspec(thread) CombatBehaviorThreadState* DAT_146a8c8f0;

class CombatBehaviorContextMelee;

template <class T>
class CombatBehaviorContext {
public:
    void Fail();
};

// src: PC_PDB_2019 0x1410f5dc0
void FUN_1410f5dc0(CombatBehaviorContext<CombatBehaviorContextMelee>* context) {
    CombatBehaviorThreadState* thread = DAT_146a8c8f0;
    if (thread->status == 2 && thread->IsAborting()) {
        CombatBehaviorThreadState* parent = thread->parent;
        if (!parent || parent->status != 2) {
            thread->status = 0;
            thread->flags &= ~8u;
        }
    }
    context->Fail();
}
}   // namespace f4m_1410f5dc0

// @f4 0x1410f5e30
namespace f4m_1410f5e30 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread1410f5e30 {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void FUN_1410f5dc0(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode1410f5e30 {
    void FUN_1410f5e30(BehaviorThread1410f5e30* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode1410f5e30::FUN_1410f5e30(BehaviorThread1410f5e30* thread)
{
    FUN_1410f5dc0(thread->stack + thread->frameOffset);
}
}   // namespace f4m_1410f5e30

// @f4 0x1410f5e40
namespace f4m_1410f5e40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410f5e40

// @f4 0x1410f5e70
namespace f4m_1410f5e70 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410f5e70

// @f4 0x1410f5ea0
namespace f4m_1410f5ea0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410f5ea0

// @f4 0x1410f5ed0
namespace f4m_1410f5ed0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410f5ed0

// @f4 0x1410f5f00
namespace f4m_1410f5f00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

void FUN_1410c7be0(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node)
{
    FUN_1410c7be0(DAT_146a8c8f0);
}
}   // namespace f4m_1410f5f00

// @f4 0x1410f5f30
namespace f4m_1410f5f30 {
class Actor;
namespace CombatBehaviorTree {
// Picks the attacking actor of a behavior.  src: RTTI
class CombatBehaviorAttacker {
public:
    Actor* FUN_1410c97a0();
};
// Picks the target actor of a behavior.  src: RTTI
class CombatBehaviorTarget {
public:
    Actor* FUN_1410c9860();
};
}

struct CombatBehaviorContext;
void FUN_1410c7be0(CombatBehaviorContext* context);
void FUN_1410c7c40(CombatBehaviorContext* context, uint32_t child);

// A node that runs its child when a predicate of a two-actor value holds.
struct ConditionalNode {
    void FUN_1410f5f30(CombatBehaviorContext* context);

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    bool (*predicate)(float value);
    float (*value)(Actor* attacker, Actor* target);
    CombatBehaviorTree::CombatBehaviorAttacker attacker;
    CombatBehaviorTree::CombatBehaviorTarget target;
    uint8_t unk3A;
    uint8_t unk3B;
    uint32_t unk3C;
    bool failIsFinal;
};

inline uint32_t& NodeStatus(CombatBehaviorContext* context) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(context) + 0x148);
}

// Runs the child when the predicate holds; otherwise finishes, marking failure when configured to.
void ConditionalNode::FUN_1410f5f30(CombatBehaviorContext* context) {
    if (predicate(value(attacker.FUN_1410c97a0(), target.FUN_1410c9860()))) {
        FUN_1410c7c40(context, 0);
        return;
    }
    if (failIsFinal) {
        NodeStatus(context) = 1;
    }
    FUN_1410c7be0(context);
}
}   // namespace f4m_1410f5f30

// @f4 0x1410f5fb0
namespace f4m_1410f5fb0 {
// Context block built on the context's stack buffer.  src: RTTI (CombatBehaviorContextBlock)
struct ContextBlock {
    void FUN_1410f1860();
};

struct StackRef;

// Growable byte stack holding context blocks.
struct StackBuffer {
    uint8_t* data;       // 0x00
    uint32_t capacity;   // 0x08
    uint32_t size;       // 0x0C

    void FUN_14086c050(uint32_t required);   // Reserve
    inline StackRef Allocate(uint32_t bytes);
};

// Reference into a stack buffer by offset.
struct StackRef {
    StackBuffer* buffer;   // 0x00
    uint32_t offset;       // 0x08

    StackRef() {}
    StackRef(StackBuffer* b, uint32_t o) : buffer(b), offset(o) {}
    void* Get() const { return buffer ? buffer->data + offset : 0; }
};

inline StackRef StackBuffer::Allocate(uint32_t bytes)
{
    uint32_t required = size + bytes;
    FUN_14086c050(required);
    uint32_t start = size;
    size = required;
    return StackRef(this, start);
}

struct CombatBehaviorExpression {
    void* function;   // 0x00
};

struct BehaviorTreeNode;

// Behavior tree execution context.
struct BehaviorTreeContext {
    StackBuffer stack;            // 0x000
    void* unk010;         // 0x010
    void* unk018;         // 0x018
    void* unk020;         // 0x020
    void* unk028;         // 0x028
    void* unk030;         // 0x030
    void* unk038;         // 0x038
    void* unk040;         // 0x040
    void* unk048;         // 0x048
    void* unk050;         // 0x050
    void* unk058;         // 0x058
    void* unk060;         // 0x060
    void* unk068;         // 0x068
    void* unk070;         // 0x070
    void* unk078;         // 0x078
    void* unk080;         // 0x080
    void* unk088;         // 0x088
    void* unk090;         // 0x090
    void* unk098;         // 0x098
    void* unk0A0;         // 0x0A0
    void* unk0A8;         // 0x0A8
    void* unk0B0;         // 0x0B0
    void* unk0B8;         // 0x0B8
    void* unk0C0;         // 0x0C0
    void* unk0C8;         // 0x0C8
    void* unk0D0;         // 0x0D0
    void* unk0D8;         // 0x0D8
    void* unk0E0;         // 0x0E0
    void* unk0E8;         // 0x0E8
    void* unk0F0;         // 0x0F0
    void* unk0F8;         // 0x0F8
    void* unk100;         // 0x100
    void* unk108;         // 0x108
    void* unk110;         // 0x110
    uint32_t frameCount;          // 0x118
    uint32_t unk11C;              // 0x11C
    void* unk120;                 // 0x120
    StackRef frame;               // 0x128
    BehaviorTreeNode* node;       // 0x138
    BehaviorTreeNode* unk140;     // 0x140
    uint32_t state;               // 0x148
    uint32_t unk14C;              // 0x14C

    StackRef FUN_1410f4a00(const CombatBehaviorExpression& expression, const int32_t& value);
    void FUN_1410c7c40(uint32_t child);
};

// Behavior tree node creating a context block from an expression and a value.
struct CreateContextNode {
    const void* const* vtable;              // 0x00
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
    void* unk18;                            // 0x18
    void* unk20;                            // 0x20
    CombatBehaviorExpression expression;    // 0x28
    int32_t attackType;                     // 0x30

    void FUN_1410f5fb0(BehaviorTreeContext& context);
};

// Creates the node's context block, saves the current frame on the context stack and enters the block.
void CreateContextNode::FUN_1410f5fb0(BehaviorTreeContext& context)
{
    StackRef block = context.FUN_1410f4a00(expression, attackType);
    StackRef slot = context.stack.Allocate(sizeof(StackRef));
    StackRef* saved = static_cast<StackRef*>(slot.Get());
    *saved = context.frame;
    BehaviorTreeNode* current = context.node;
    context.frame = StackRef(&context.stack, context.frameCount - 1);
    static_cast<ContextBlock*>(block.Get())->FUN_1410f1860();
    if (current == context.node && context.state != 1)
        context.FUN_1410c7c40(0);
}
}   // namespace f4m_1410f5fb0
