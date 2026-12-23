// src/f4staging/f4blk_141160000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14116a020
namespace f4m_14116a020 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* FUN_14108b190(void* apThis);

void FUN_14116a020(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = FUN_14108b190(apThis);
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
}   // namespace f4m_14116a020

// @f4 0x14116a0b0
namespace f4m_14116a0b0 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d71660;
extern char DAT_142d716a0;
extern unsigned int DAT_145ad9a60;
extern unsigned int DAT_145ad9a64;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_14116a0b0(Registrant* object)
{
    if ((DAT_145ad9a64 & 1) == 0) {
        DAT_145ad9a64 |= 1;
        DAT_145ad9a60 = FUN_14108a550("CombatMeleeDebugData");
    }
    unsigned int handle;
    unsigned int id = DAT_145ad9a60;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d71660;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d716a0;
    return object;
}
}   // namespace f4m_14116a0b0

// @f4 0x14116a1a0
namespace f4m_14116a1a0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeDebugData;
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

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_14116a1a0

// @f4 0x14116a1f0
namespace f4m_14116a1f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatMeleeDebugData;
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
AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_14116a1f0

// @f4 0x14116a240
namespace f4m_14116a240 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<CombatAttackData*,float>>: a BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>.
class BSTTupleCombatAttackDataFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatAttackDataFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatAttackDataFloatScrapArray* BSTTupleCombatAttackDataFloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
    return this;
}
}   // namespace f4m_14116a240

// @f4 0x14116a2b0
namespace f4m_14116a2b0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<CombatAttackData*,float>, BSScrapArrayAllocator>
class BSTTupleCombatAttackDataFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatAttackDataFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatAttackDataFloatScrapBSTArray* BSTTupleCombatAttackDataFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, 16  /* sizeof(BSTTuple<CombatAttackData*,float>) */);
    return this;
}
}   // namespace f4m_14116a2b0

// @f4 0x14116a320
namespace f4m_14116a320 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14116a320: construct the array allocator and base, then return it.
void* FUN_14116a320(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14116a320

// @f4 0x14116a340
namespace f4m_14116a340 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14116a340: construct the array allocator and base, then return it.
void* FUN_14116a340(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14116a340

// @f4 0x14116a3a0
namespace f4m_14116a3a0 {
void FUN_14116a660(void* apThis);

void* FUN_14116a3a0(void* apThis)
{
	FUN_14116a660(apThis);
	return apThis;
}
}   // namespace f4m_14116a3a0

// @f4 0x14116a3c0
namespace f4m_14116a3c0 {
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
extern int DAT_145ad6270;

void FUN_1409b3c00(Request* request, Context* context, char* item);
void FUN_14116be90();
void FUN_14087a350(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* FUN_14116a3c0(char* object)
{
    Context* context = DAT_146a8c8f0;
    Request request;
    FUN_1409b3c00(&request, context, object ? object - 1 : 0);
    request.callback = FUN_14116be90;
    FUN_14087a350(context->manager->target, DAT_145ad6270, &request);
    return object;
}
}   // namespace f4m_14116a3c0

// @f4 0x14116a440
namespace f4m_14116a440 {
void FUN_14116a660(void* apThis);

void* FUN_14116a440(void* apThis)
{
	FUN_14116a660(apThis);
	return apThis;
}
}   // namespace f4m_14116a440

// @f4 0x14116a460
namespace f4m_14116a460 {
// The vftable of the melee context-node specialization (src: RTTI).
extern "C" char DAT_142d71858[];

// Base constructor of CombatBehaviorTreeNode (src: RTTI); it ignores the two context arguments.
void FUN_1410cb900(void* self, void* source, void* context);

// CombatBehaviorTreeCreateContextNode2<...> layout (src: RTTI).
struct ContextNode {
    void* vtable;                    // +0x00
    unsigned char inherited[0x20];   // +0x08
    uint64_t sourceValue;            // +0x28
    uint32_t contextValue;           // +0x30
};

// Constructor of the melee context-node: install its vftable and copy the two context fields.
ContextNode* FUN_14116a460(ContextNode* self, void* source, void* context) {
    FUN_1410cb900(self, source, context);
    self->vtable = DAT_142d71858;
    self->sourceValue = *(uint64_t*)source;
    self->contextValue = *(uint32_t*)context;
    return self;
}
}   // namespace f4m_14116a460

// @f4 0x14116a4b0
namespace f4m_14116a4b0 {
struct DispatchObject14116a4b0 { const void* dispatch; };
extern const char DAT_142d717f8[];
void FUN_1410cb900(DispatchObject14116a4b0* self);

DispatchObject14116a4b0* FUN_14116a4b0(DispatchObject14116a4b0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d717f8;
    return self;
}
}   // namespace f4m_14116a4b0

// @f4 0x14116a4e0
namespace f4m_14116a4e0 {
struct DispatchObject14116a4e0 { const void* dispatch; };
extern const char DAT_142d719d8[];
void FUN_1410cb900(DispatchObject14116a4e0* self);

DispatchObject14116a4e0* FUN_14116a4e0(DispatchObject14116a4e0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d719d8;
    return self;
}
}   // namespace f4m_14116a4e0

// @f4 0x14116a510
namespace f4m_14116a510 {
struct DispatchObject14116a510 { const void* dispatch; };
extern const char DAT_142d71a98[];
void FUN_1410cb900(DispatchObject14116a510* self);

DispatchObject14116a510* FUN_14116a510(DispatchObject14116a510* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d71a98;
    return self;
}
}   // namespace f4m_14116a510

// @f4 0x14116a540
namespace f4m_14116a540 {
// Constructor of CombatBehaviorTreeNodeObject<CombatBehaviorSpecialAttack>: runs the base constructor, installs the
// derived vtable in the object and returns the object.

extern "C" void FUN_1410cb900(void* self);
extern "C" void* DAT_142d71918;

void* FUN_14116a540(void* self)
{
    FUN_1410cb900(self);
    *static_cast<void**>(self) = &DAT_142d71918;
    return self;
}
}   // namespace f4m_14116a540

// @f4 0x14116a570
namespace f4m_14116a570 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71978[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14116a570();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14116a570()
{
    FUN_1410cb900(this);
    vftable = DAT_142d71978;
    return this;
}
}   // namespace f4m_14116a570

// @f4 0x14116a5a0
namespace f4m_14116a5a0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142d71a38[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14116a5a0();
};
// Base class constructor.
void FUN_1410cb900(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14116a5a0()
{
    FUN_1410cb900(this);
    vftable = DAT_142d71a38;
    return this;
}
}   // namespace f4m_14116a5a0

// @f4 0x14116a5d0
namespace f4m_14116a5d0 {
struct DispatchObject14116a5d0 { const void* dispatch; };
extern const char DAT_142d718b8[];
void FUN_1410cb900(DispatchObject14116a5d0* self);

DispatchObject14116a5d0* FUN_14116a5d0(DispatchObject14116a5d0* self)
{
    FUN_1410cb900(self);
    self->dispatch = DAT_142d718b8;
    return self;
}
}   // namespace f4m_14116a5d0

// @f4 0x14116a600
namespace f4m_14116a600 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int uiValue;
};
extern void* DAT_142d71738[];
void FUN_141001360(Object* apThis);

Object* FUN_14116a600(Object* apThis)
{
	FUN_141001360(apThis);
	apThis->pVtable = DAT_142d71738;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_14116a600

// @f4 0x14116a630
namespace f4m_14116a630 {
extern "C" {
    void FUN_1409b3c00(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_14116a630(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;
    
    FUN_1409b3c00(self);
    
    self->unk_field_2 = arg_r9;
    
    return self;
}
}   // namespace f4m_14116a630

// @f4 0x14116a660
namespace f4m_14116a660 {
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

// src: reasoned name. An object whose data block at +0x70 is described by a layout.
struct LayoutData40 {
    char unk00[0x70];
    char block[1];  // 70
};

DataLayout* FUN_1410f6ed0();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* FUN_14116a660(LayoutData40* object)
{
    DataLayout* layout = FUN_1410f6ed0();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace f4m_14116a660

// @f4 0x14116a6e0
namespace f4m_14116a6e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int u10;
};

extern void* DAT_142d71788[];
void FUN_141001360();
unsigned __int64 FUN_1410f6ed0();
void FUN_141169200(unsigned __int64, Object*, unsigned int);

Object* FUN_14116a6e0(Object* apThis)
{
	FUN_141001360();
	apThis->pVtable = DAT_142d71788;
	apThis->u10 = 0;
	unsigned __int64 r1 = FUN_1410f6ed0();
	FUN_141169200(r1, apThis, 0x70);
	return apThis;
}
}   // namespace f4m_14116a6e0

// @f4 0x14116a730
namespace f4m_14116a730 {
void FUN_141b41ca0(void* apThis);

void* FUN_14116a730(void* apThis)
{
	FUN_141b41ca0(apThis);
	return apThis;
}
}   // namespace f4m_14116a730

// @f4 0x14116a750
namespace f4m_14116a750 {
// src: reasoned layout from this function: the initialized object (a part at +1, a pointer at +8, two floats)
struct LowestFloatsObject {
    uint8_t unk00;
    uint8_t part[7];   // 01
    void* unk08;       // 08
    float first;       // 10
    float second;      // 14
};

void FUN_14116a3c0(void* part);   // initializes the +1 part

// src: the function's name is not known. Initializes the object: the +1 part, a null pointer and two floats at
// -FLT_MAX. Returns it.
LowestFloatsObject* FUN_14116a750(LowestFloatsObject* object)
{
    FUN_14116a3c0(object->part);
    object->unk08 = 0;
    object->first = -3.402823466e+38f;
    object->second = -3.402823466e+38f;
    return object;
}
}   // namespace f4m_14116a750

// @f4 0x14116a780
namespace f4m_14116a780 {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeMelee {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeMelee (src: RTTI)
extern const void* const DAT_142d716c0[];

// CombatBehaviorTree base constructor (tree name).
void FUN_1410c9500(void* tree, const char* name);

// src: RTTI + STRING "Melee": constructor of CombatBehaviorTreeMelee
CombatBehaviorTreeMelee* ConstructCombatBehaviorTreeMelee(CombatBehaviorTreeMelee* tree)
{
    FUN_1410c9500(tree, "Melee");
    tree->vtable = DAT_142d716c0;
    return tree;
}
}   // namespace f4m_14116a780

// @f4 0x14116a7b0
namespace f4m_14116a7b0 {
// src: RTTI (CombatMeleeDebugData : NiRefObject). Constructor: the NiRefObject part counts the new object, then the
// melee debug data clears its counter (+0x34) and constructs its empty array (+0x38: allocator FUN_141b10fd0, base
// FUN_141b10d00).

extern volatile long DAT_145c08e70;   // NiRefObject live object count

void FUN_141b10fd0(BSTArrayHeapAllocator* allocator) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void FUN_141b10d00(BSTArrayBase* base) throw();                 // BSTArrayBase::BSTArrayBase

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t m_uiRefCount;   // 08
};

struct EntryArray14116a7b0
{
    EntryArray14116a7b0()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

struct Counter14116a7b0
{
    Counter14116a7b0() : value(0) {}

    uint32_t value;
};

// src: RTTI (CombatMeleeDebugData)
class CombatMeleeDebugData : public NiRefObject
{
public:
    CombatMeleeDebugData();
    virtual ~CombatMeleeDebugData();

    char unk10[0x34 - 0x10];
    Counter14116a7b0 count;       // 34
    EntryArray14116a7b0 entries;  // 38
};

CombatMeleeDebugData::CombatMeleeDebugData()
{
}
}   // namespace f4m_14116a7b0

// @f4 0x14116a800
namespace f4m_14116a800 {
// The constructor of CombatStaticBlackboardMemberBase: builds the base part, sets its own vtable and clears the 32-bit value at +0x10.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141001360, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base_14116a800 {
public:
    Base_14116a800() { FUN_141001360(); }
    virtual ~Base_14116a800();

    void FUN_141001360();  // the base part's constructor body

    uint64_t unk08;  // 08
};

// src: RTTI
class CombatStaticBlackboardMemberBase : public Base_14116a800 {
public:
    CombatStaticBlackboardMemberBase();
    virtual ~CombatStaticBlackboardMemberBase();

    uint32_t value;  // 10
};

CombatStaticBlackboardMemberBase::CombatStaticBlackboardMemberBase() : value(0)
{
}
}   // namespace f4m_14116a800

// @f4 0x14116a860
namespace f4m_14116a860 {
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

    void FUN_14116a860();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14116a860()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14116a860

// @f4 0x14116a890
namespace f4m_14116a890 {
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

    void FUN_14116a890();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14116a890()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14116a890

// @f4 0x14116a8c0
namespace f4m_14116a8c0 {
struct FixedString
{
    const char* value;
};

struct NamedEntry
{
    FixedString name;
    uint8_t entryData[0x30];
};

struct NamedEntryArray
{
    NamedEntry* entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t size;
};

void FUN_141b41e60(FixedString* name);
void FUN_141b111f0(NamedEntryArray* array);
void FUN_141b10fc0(uint32_t* size);
void FUN_141b11250(NamedEntryArray* array);

void FUN_14116a8c0(NamedEntryArray* array)
{
    NamedEntry* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->size;
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_141b41e60(&entry->name);
                ++entry;
            } while (--remaining);
        }
        FUN_141b111f0(array);
        array->size = 0;
    }
    FUN_141b10fc0(&array->size);
    FUN_141b11250(array);
}
}   // namespace f4m_14116a8c0

// @f4 0x14116a930
namespace f4m_14116a930 {
struct CombatAttackData;  // CombatAttackData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatAttackData, BSTArrayHeapAllocator>
struct CombatAttackDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14116a930();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatAttackDataArray::FUN_14116a930()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14116a930

// @f4 0x14116a9a0
namespace f4m_14116a9a0 {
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

PointerArray* FUN_1410f6ed0(void* object);

void FUN_14116a9a0(void* object) {
    PointerArray* children = FUN_1410f6ed0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14116a9a0

// @f4 0x14116aa00
namespace f4m_14116aa00 {
struct CombatState_14116aa00
{
    char pad00[0x68];
    void* dispatcher;               // 0x68
};

struct BehaviorContext_14116aa00
{
    char pad000[0x158];
    CombatState_14116aa00* state;   // 0x158
};

extern __declspec(thread) BehaviorContext_14116aa00* DAT_146a8c8f0;
extern uint32_t DAT_145ad6270;      // the event id

// The waiter's tag byte and its event sink (the sink sits at +1, so converting back subtracts 1).
struct WaiterTag_14116aa00
{
    char tag;
};

class EventSink_14116aa00
{
public:
    char sinkData;
};

class EventWaiter_14116aa00 : public WaiterTag_14116aa00, public EventSink_14116aa00
{
};

// A two-pointer handle (non-trivial, so it is returned through a hidden pointer).
class EventHandle_14116aa00
{
public:
    EventHandle_14116aa00(const EventHandle_14116aa00& other) : data(other.data), extra(other.extra) {}

    void* data;
    void* extra;
};

EventHandle_14116aa00 FUN_1409b3c00(BehaviorContext_14116aa00* context, EventWaiter_14116aa00* waiter);
void FUN_14087ecd0(void* dispatcher, uint32_t eventID, const EventHandle_14116aa00& handle);

// Registers the sink's waiter for the event with the thread's combat dispatcher.
void FUN_14116aa00(EventSink_14116aa00* sink)
{
    BehaviorContext_14116aa00* context = DAT_146a8c8f0;
    EventWaiter_14116aa00* waiter = static_cast<EventWaiter_14116aa00*>(sink);
    void* dispatcher = context->state->dispatcher;
    FUN_14087ecd0(dispatcher, DAT_145ad6270, FUN_1409b3c00(context, waiter));
}
}   // namespace f4m_14116aa00

// @f4 0x14116aa60
namespace f4m_14116aa60 {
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

PointerArray* FUN_1410f6ed0(void* object);

void FUN_14116aa60(void* object) {
    PointerArray* children = FUN_1410f6ed0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14116aa60

// @f4 0x14116ab50
namespace f4m_14116ab50 {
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

PointerArray* FUN_1410f6ed0(void* object);

void FUN_14116ab50(void* object) {
    PointerArray* children = FUN_1410f6ed0(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace f4m_14116ab50

// @f4 0x14116abf0
namespace f4m_14116abf0 {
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

extern uint32_t DAT_145ad6270;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_14116abf0(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = DAT_146a8c8f0;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145ad6270, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_14116abf0

// @f4 0x14116ac50
namespace f4m_14116ac50 {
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

extern uint32_t DAT_145ad6270;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void FUN_14116ac50(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = DAT_146a8c8f0;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    FUN_14087ecd0(handler, DAT_145ad6270, FUN_1409b3c00(&handle, state, object));
}
}   // namespace f4m_14116ac50

// @f4 0x14116acc0
namespace f4m_14116acc0 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

struct AttackData {
    BSFixedString name;
    uint64_t other[6];
};

class AttackDataArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            if (size) {
                size_t count = size;
                AttackData* e = static_cast<AttackData*>(data);
                for (size_t i = 0; i < count; ++i) {
                    e[i].~AttackData();
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

struct Holder {
    uint8_t base[0x38];
    AttackDataArray entries;
};

void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_14108a530(void*);

void FUN_14116acc0(Holder* self)
{
    self->entries.Clear();
    FUN_141b10fc0(&self->entries.size);
    FUN_141b11250(&self->entries);
    FUN_14108a530(self);
}
}   // namespace f4m_14116acc0

// @f4 0x14116ad50
namespace f4m_14116ad50 {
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
RefCell42a* FUN_14116ad50(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_14116ad50

// @f4 0x14116ae90
namespace f4m_14116ae90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatMeleeDebugData@@@@)
template <>
class AutoRegisterCombatObject<CombatMeleeDebugData> : public AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatMeleeDebugData>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatMeleeDebugData>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatMeleeDebugData>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116ae90

// @f4 0x14116aee0
namespace f4m_14116aee0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatMeleeDebugData@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatMeleeDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116aee0

// @f4 0x14116af30
namespace f4m_14116af30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116af30

// @f4 0x14116af80
namespace f4m_14116af80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMeleeDebugData;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatMeleeDebugData@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatMeleeDebugData, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14116af80

// @f4 0x14116afd0
namespace f4m_14116afd0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410cb940(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14116afd0(void* apArg1, int apArg2)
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
}   // namespace f4m_14116afd0
