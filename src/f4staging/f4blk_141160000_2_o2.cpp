// src/f4staging/f4blk_141160000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141162080
namespace f4m_141162080 {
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

class CombatBehaviorCastConcentrationSpell;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>::Create();
}   // namespace f4m_141162080

// @f4 0x141162170
namespace f4m_141162170 {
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

class CombatBehaviorCastImmediateSpell;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorCastImmediateSpell>::Create();
}   // namespace f4m_141162170

// @f4 0x1411621e0
namespace f4m_1411621e0 {
// src: PC_PDB_2019 0x1411621e0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d71158[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_1410cb900(uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

uint8_t* FUN_1411621e0(uint8_t* a0)
{
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    uint8_t* r0 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)(0 + 0x30), 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_1410cb900(r0);
        *(uint64_t*)(r0) = (uint64_t)DAT_142d71158;
        *(uint8_t*)(r0 + 0x28) = (uint8_t)*(uint8_t*)(a0);
        return r0;
    } else {
        return r0;
    }
}
}   // namespace f4m_1411621e0

// @f4 0x141162260
namespace f4m_141162260 {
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

class CombatBehaviorPrepareDualCast;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPrepareDualCast>::Create();
}   // namespace f4m_141162260

// @f4 0x1411622f0
namespace f4m_1411622f0 {
struct Header
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t size;
};

struct Info
{
    uint8_t unknown000[0x18];
    uint32_t length;
};

Info* FUN_141164350();

void FUN_14115ebd0(void* buffer);

void FUN_1411622f0(Header* object)
{
    Info* info = FUN_141164350();
    uint32_t blockSize = (info->length + 3) & 0xfffffffc;
    blockSize += 0x20;
    void* buffer = object->base + (object->size - blockSize);
    FUN_14115ebd0(buffer);
    object->size -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace f4m_1411622f0

// @f4 0x141162340
namespace f4m_141162340 {
// Each element is tested against two values carried by the caller's context.
int FUN_1411623c0(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_141162340(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1411623c0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141162340

// @f4 0x1411623c0
namespace f4m_1411623c0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_1411623c0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1411623c0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1411623c0

// @f4 0x1411625b0
namespace f4m_1411625b0 {
struct UnkStruct_14089c270 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14089c270* FUN_141164350();

extern "C" uint32_t FUN_1411625b0()
{
    UnkStruct_14089c270* ptr = FUN_141164350();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace f4m_1411625b0

// @f4 0x1411625d0
namespace f4m_1411625d0 {
struct UnkStruct_14089c270 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_14089c270* FUN_141164350();

extern "C" uint32_t FUN_1411625d0()
{
    UnkStruct_14089c270* ptr = FUN_141164350();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace f4m_1411625d0

// @f4 0x141162610
namespace f4m_141162610 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b010(void* apThis);

void FUN_141162610(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b010(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_141162610

// @f4 0x141162660
namespace f4m_141162660 {
void FUN_141162a10(void* apThis);

void* FUN_141162660(void* apThis)
{
	FUN_141162a10(apThis);
	return apThis;
}
}   // namespace f4m_141162660

// @f4 0x1411626f0
namespace f4m_1411626f0 {
void FUN_141162a10(void* apThis);

void* FUN_1411626f0(void* apThis)
{
	FUN_141162a10(apThis);
	return apThis;
}
}   // namespace f4m_1411626f0

// @f4 0x141162710
namespace f4m_141162710 {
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

extern void* DAT_142d713f8[];
void FUN_1410cb900();

Object* FUN_141162710(Object* apThis, Arg1* apArg1, unsigned char auiArg2)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d713f8;
	apThis->u28 = apArg1->u0;
	apThis->u30 = apArg1->u8;
	apThis->u38 = (unsigned char)((unsigned char)auiArg2);
	return apThis;
}
}   // namespace f4m_141162710

// @f4 0x141162760
namespace f4m_141162760 {
extern void* DAT_142d70fd8[];
void FUN_1410cb900(void* apThis);

void** FUN_141162760(void** apThis, void* const* apFunc)
{
	FUN_1410cb900(apThis);
	*apThis = DAT_142d70fd8;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace f4m_141162760

// @f4 0x1411627a0
namespace f4m_1411627a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d70f78[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411627a0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411627a0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d70f78;
    return this;
}
}   // namespace f4m_1411627a0

// @f4 0x1411627d0
namespace f4m_1411627d0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* DAT_142d71278[];
void FUN_1410cb900();

Object* FUN_1411627d0(Object* apThis, Arg1* apArg1)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d71278;
	apThis->u28 = (unsigned char)apArg1->u0;
	return apThis;
}
}   // namespace f4m_1411627d0

// @f4 0x141162810
namespace f4m_141162810 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned char u28;
};

struct Arg1
{
	unsigned char u0;
};

extern void* DAT_142d71158[];
void FUN_1410cb900();

Object* FUN_141162810(Object* apThis, Arg1* apArg1)
{
	FUN_1410cb900();
	apThis->pVtable = DAT_142d71158;
	apThis->u28 = (unsigned char)apArg1->u0;
	return apThis;
}
}   // namespace f4m_141162810

// @f4 0x141162850
namespace f4m_141162850 {
struct DispatchObject141162850 { const void* dispatch; };
extern const char DAT_142d712d8[];
void FUN_1410cb900(DispatchObject141162850* self);

DispatchObject141162850* FUN_141162850(DispatchObject141162850* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d712d8;
    return self;
}
}   // namespace f4m_141162850

// @f4 0x141162880
namespace f4m_141162880 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d711b8[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141162880();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141162880()
{
    FUN_1410cb900(this);
    vftable = DAT_142d711b8;
    return this;
}
}   // namespace f4m_141162880

// @f4 0x1411628b0
namespace f4m_1411628b0 {
struct DispatchObject1411628b0 { const void* dispatch; };
extern const char DAT_142d71098[];
void FUN_1410cb900(DispatchObject1411628b0* self);

DispatchObject1411628b0* FUN_1411628b0(DispatchObject1411628b0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d71098;
    return self;
}
}   // namespace f4m_1411628b0

// @f4 0x1411628e0
namespace f4m_1411628e0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71218[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_1411628e0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_1411628e0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d71218;
    return this;
}
}   // namespace f4m_1411628e0

// @f4 0x141162910
namespace f4m_141162910 {
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>::`vftable`  // src: PDB 1.10.155
extern const unsigned char DAT_142d710f8[];

// CombatBehaviorCastImmediateSpell  // src: PDB 1.10.155
class CombatBehaviorCastImmediateSpell;

// CombatBehaviorTreeNode  // src: PDB 1.10.155
class CombatBehaviorTreeNode
{
public:
    const void* __vftable;  // 0x00
};

// CombatBehaviorTreeNode::CombatBehaviorTreeNode  // src: PDB 1.10.155
void FUN_1410cb900(CombatBehaviorTreeNode* this_);

// CombatBehaviorTreeNodeObjectBase<T>  // src: PDB 1.10.155
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode
{
public:
    CombatBehaviorTreeNodeObjectBase();
};

template <class T>
CombatBehaviorTreeNodeObjectBase<T>::CombatBehaviorTreeNodeObjectBase()
{
    FUN_1410cb900(this);
    this->__vftable = DAT_142d710f8;
}

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorCastImmediateSpell>;
}   // namespace f4m_141162910

// @f4 0x141162940
namespace f4m_141162940 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71038[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_141162940();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_141162940()
{
    FUN_1410cb900(this);
    vftable = DAT_142d71038;
    return this;
}
}   // namespace f4m_141162940

// @f4 0x141162970
namespace f4m_141162970 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_141162970 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const DAT_142d71338[];
// CombatBehaviorTreeNode base constructor
void FUN_1410cb900(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBA?AW4CastingType@MagicSystem@@XZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_141162970* ConstructCombatBehaviorTreeValueNodeT_141162970(CombatBehaviorTreeValueNodeT_141162970* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    FUN_1410cb900(object);
    object->value = value;
    object->vtable = DAT_142d71338;
    object->expression = expression;
    return object;
}
}   // namespace f4m_141162970

// @f4 0x1411629c0
namespace f4m_1411629c0 {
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

extern void* DAT_142d71398[];
void FUN_1410cb900();

Object* FUN_1411629c0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	FUN_1410cb900();
	apThis->u28 = auiArg2;
	apThis->pVtable = DAT_142d71398;
	apThis->u30 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_1411629c0

// @f4 0x141162a10
namespace f4m_141162a10 {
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

DataLayout* FUN_141164350();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* FUN_141162a10(LayoutData20* object)
{
    DataLayout* layout = FUN_141164350();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_141162a10

// @f4 0x141162a90
namespace f4m_141162a90 {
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
RecordArray* FUN_141162a90(RecordArray* self)
{
    FUN_141b10fd0(&self->allocator);
    FUN_141b10d00(&self->count);
    return self;
}
}   // namespace f4m_141162a90

// @f4 0x141162b00
namespace f4m_141162b00 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMagic {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMagic (src: RTTI)
extern const void* const DAT_142d70dc8[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Magic": constructor of CombatBehaviorTreeMagic
CombatBehaviorTreeMagic* ConstructCombatBehaviorTreeMagic(CombatBehaviorTreeMagic* tree)
{
    FUN_1410c9500(tree, "Magic");
    tree->vtable = DAT_142d70dc8;
    return tree;
}
}   // namespace f4m_141162b00

// @f4 0x141162b40
namespace f4m_141162b40 {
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

PointerArray* FUN_141164350(void* object);

void FUN_141162b40(void* object) {
    PointerArray* children = FUN_141164350(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141162b40

// @f4 0x141162ba0
namespace f4m_141162ba0 {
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

PointerArray* FUN_141164350(void* object);

void FUN_141162ba0(void* object) {
    PointerArray* children = FUN_141164350(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_141162ba0

// @f4 0x141162cd0
namespace f4m_141162cd0 {
struct FUN_141162cd0_Owner;

struct FUN_141162cd0_Member {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Visit(void* target);

    uint64_t reserved;
    uint32_t offset;
};

struct FUN_141162cd0_List {
    FUN_141162cd0_Member** data;
    uint64_t capacity;
    uint32_t size;
};

FUN_141162cd0_List* FUN_141164350(FUN_141162cd0_Owner* owner);

// Visits every registered member of the owner with the address of its field inside the owner.
void FUN_141162cd0(FUN_141162cd0_Owner* owner)
{
    FUN_141162cd0_List* list = FUN_141164350(owner);
    if (list->size) {
        for (uint32_t i = 0; i < list->size; ++i) {
            FUN_141162cd0_Member* member = list->data[i];
            member->Visit((char*)owner + member->offset);
        }
    }
}
}   // namespace f4m_141162cd0

// @f4 0x141162d30
namespace f4m_141162d30 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_141162d30(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_141162d30

// @f4 0x141162da0
namespace f4m_141162da0 {
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();
    volatile long references;
};

struct ObjectPointer
{
    RefCountedObject* object;

    ObjectPointer& FUN_141162da0(RefCountedObject* replacement);
};

ObjectPointer& ObjectPointer::FUN_141162da0(RefCountedObject* replacement)
{
    RefCountedObject* previous = object;
    if (previous != replacement)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        object = replacement;
        if (previous && !_InterlockedDecrement(&previous->references))
            previous->DeleteThis();
    }
    return *this;
}
}   // namespace f4m_141162da0

// @f4 0x141162e00
namespace f4m_141162e00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void FUN_1410cb940(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextMagic@@P81@EBAMXZ@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextMagic, float (CombatBehaviorContextMagic::*)() const>>>>>* object, unsigned int flags)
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
}   // namespace f4m_141162e00

// @f4 0x141162e60
namespace f4m_141162e60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextMagic@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextMagic, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace f4m_141162e60

// @f4 0x141162ec0
namespace f4m_141162ec0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorContextMagic;

template <class T> class CombatBehaviorTreeCreateContextNode;

void FUN_1410cb940(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextMagic@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextMagic>* object, unsigned int flags)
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
}   // namespace f4m_141162ec0

// @f4 0x141162f20
namespace f4m_141162f20 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void FUN_1410cb940(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastConcentrationSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastConcentrationSpell, bool>* object, unsigned int flags)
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
}   // namespace f4m_141162f20

// @f4 0x141162f80
namespace f4m_141162f80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastImmediateSpell;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

void FUN_1410cb940(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorCastImmediateSpell@@_N@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorCastImmediateSpell, bool>* object, unsigned int flags)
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
}   // namespace f4m_141162f80

// @f4 0x141162fe0
namespace f4m_141162fe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatBehaviorCastConcentrationSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void FUN_1410cb940(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorCastConcentrationSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorCastConcentrationSpell>* object, unsigned int flags)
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
}   // namespace f4m_141162fe0
