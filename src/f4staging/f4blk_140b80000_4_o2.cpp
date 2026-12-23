// src/f4staging/f4blk_140b80000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x140b840e0
namespace f4m_140b840e0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b840e0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b840e0

// @f4 0x140b84100
namespace f4m_140b84100 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b84100(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b84100

// @f4 0x140b84190
namespace f4m_140b84190 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b848e0(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PipboyHolotapeMenu creator with the UI, creating the UI on first use.  src: STRING "PipboyHolotapeMenu"
Registration* FUN_140b84190(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "PipboyHolotapeMenu", FUN_140b848e0, argument);
    return registration;
}
}   // namespace f4m_140b84190

// @f4 0x140b841f0
namespace f4m_140b841f0 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140b84960(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TerminalHolotapeMenu creator with the UI, creating the UI on first use.  src: STRING "TerminalHolotapeMenu"
Registration* FUN_140b841f0(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "TerminalHolotapeMenu", FUN_140b84960, argument);
    return registration;
}
}   // namespace f4m_140b841f0

// @f4 0x140b84250
namespace f4m_140b84250 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b41d70(NiObject* object1, NiObject* object2);

NiObject* FUN_140b84250(NiObject* object1, NiObject* object2)
{
    FUN_141b41d70(object1, object2);
    FUN_141b41d70(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8),
                   reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object2) + 8));
    return object1;
}
}   // namespace f4m_140b84250

// @f4 0x140b84280
namespace f4m_140b84280 {
// FUN_140b84280: runs FUN_141b41ca0 on itself and FUN_141b41ca0 on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part_140b84280 {
    uint64_t unk00;  // 00

    void FUN_141b41ca0();
};

struct Object_140b84280 {
    uint64_t unk00;  // 00
    Part_140b84280 part;  // 08

    void FUN_141b41ca0();
    Object_140b84280* FUN_140b84280();
};

Object_140b84280* Object_140b84280::FUN_140b84280()
{
    FUN_141b41ca0();
    part.FUN_141b41ca0();
    return this;
}
}   // namespace f4m_140b84280

// @f4 0x140b842a0
namespace f4m_140b842a0 {
// PipboyHolotapeMenu construction.  // src: PDB 1.10.155
extern const unsigned char DAT_142d21c88[];
extern const unsigned char DAT_142d21d48[];
extern const unsigned char DAT_142d21d98[];
extern unsigned char DAT_143780f58[];
extern unsigned char DAT_143780f68[];
extern void* DAT_1458d0898;
extern void* DAT_1459d9dd0;

struct PipboyHolotapeMenu {  // src: PDB 1.10.155
    const unsigned char* primaryVftable;     // 0x000
    unsigned char pad0[8];                   // 0x008
    const unsigned char* inputEventVftable;  // 0x010
    unsigned char pad1[0xc8];                // 0x018
    const unsigned char* eventSinkVftable;   // 0x0e0
    unsigned char pad2[0x20];                // 0x0e8
    bool bWasPipboyActive;                   // 0x108

    PipboyHolotapeMenu(const void* arMessage);  // src: PDB 1.10.155
};

void FUN_140b822a0(PipboyHolotapeMenu* p, const void* arMessage);
const void* FUN_14204bd30();
bool FUN_142042160(void* ui, const void* menuName);
const void* FUN_140a50080();
void FUN_140ae1ff0(const void* mode);
void FUN_140c8de10(int category);
void FUN_140c1f7b0(void* manager, PipboyHolotapeMenu* menu, const void* renderArea, const void* powerArmorArea);

PipboyHolotapeMenu::PipboyHolotapeMenu(const void* arMessage)
{
    FUN_140b822a0(this, arMessage);
    primaryVftable = DAT_142d21c88;
    bWasPipboyActive = false;
    inputEventVftable = DAT_142d21d48;
    eventSinkVftable = DAT_142d21d98;

    void* uiInstance = DAT_1458d0898;
    const void* menuName = FUN_14204bd30();
    if (FUN_142042160(uiInstance, menuName))
        bWasPipboyActive = true;

    FUN_140ae1ff0(FUN_140a50080());
    FUN_140c8de10(0);
    FUN_140c1f7b0(DAT_1459d9dd0, this, DAT_143780f58, DAT_143780f68);
}
}   // namespace f4m_140b842a0

// @f4 0x140b84340
namespace f4m_140b84340 {
struct Object;

struct Member48_Object
{
	char data[0x98];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x28];
	unsigned __int64 u40;
	Member48_Object k48;
	void** pVtablee0;
};

extern void* DAT_142d21db8[];
extern void* DAT_142d21e78[];
extern void* DAT_142d21ec8[];
void FUN_140b822a0();
unsigned __int64 FUN_14204c570();
void FUN_141b41ed0(void*, unsigned __int64);
void FUN_140c8de10(unsigned int);
void FUN_140bcba60(unsigned __int64);

Object* FUN_140b84340(Object* apThis)
{
	FUN_140b822a0();
	apThis->pVtable = DAT_142d21db8;
	apThis->pVtable10 = DAT_142d21e78;
	apThis->pVtablee0 = DAT_142d21ec8;
	unsigned __int64 r1 = FUN_14204c570();
	unsigned __int64 v0 = r1;
	FUN_141b41ed0(&apThis->k48, v0);
	FUN_140c8de10(0);
	FUN_140bcba60(apThis->u40);
	return apThis;
}
}   // namespace f4m_140b84340

// @f4 0x140b843a0
namespace f4m_140b843a0 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);

void FUN_140b843a0(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    FUN_141b111f0((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 2));
  FUN_141b11250((uint64_t)(argument1));
  return;
}
}   // namespace f4m_140b843a0

// @f4 0x140b84440
namespace f4m_140b84440 {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void FUN_141b41e60(Object* obj);

void FUN_140b84440(Object* obj)
{
    FUN_141b41e60(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    FUN_141b41e60(obj);
}
}   // namespace f4m_140b84440

// @f4 0x140b84460
namespace f4m_140b84460 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
};

extern void* DAT_142d21c88[];
extern void* DAT_142d21d48[];
extern void* DAT_142d21d98[];
unsigned __int64 FUN_140c8de50(unsigned int);
unsigned __int64 FUN_140a50080();
void FUN_140ae2030(unsigned __int64);
void FUN_140b824f0(Object*);

void FUN_140b84460(Object* apThis)
{
	apThis->pVtable = DAT_142d21c88;
	apThis->pVtable10 = DAT_142d21d48;
	apThis->pVtablee0 = DAT_142d21d98;
	unsigned __int64 r0 = FUN_140c8de50(0);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_140a50080();
	FUN_140ae2030(r1);
	FUN_140b824f0(apThis);
}
}   // namespace f4m_140b84460

// @f4 0x140b844b0
namespace f4m_140b844b0 {
void FUN_140b824f0(char*);
void FUN_140c8de50(uint32_t);
extern char DAT_142d21db8[];
extern char DAT_142d21e78[];
extern char DAT_142d21ec8[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140b844b0(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = DAT_142d21db8;
    *reinterpret_cast<char**>((arg0 + 0x10)) = DAT_142d21e78;
    *reinterpret_cast<char**>((arg0 + 0xE0)) = DAT_142d21ec8;
    FUN_140c8de50(0);
    FUN_140b824f0(arg0);
}
}   // namespace f4m_140b844b0

// @f4 0x140b84518
namespace f4m_140b84518 {
struct HolotapeMenuPrimaryBase_140b84518 {
    virtual ~HolotapeMenuPrimaryBase_140b84518();
    char pad[0xd8];
};

struct HolotapeMenuSecondaryBase_140b84518 {
    virtual ~HolotapeMenuSecondaryBase_140b84518();
};

class HolotapeMenu : public HolotapeMenuPrimaryBase_140b84518, public HolotapeMenuSecondaryBase_140b84518 {
public:
    // src: RTTI 0x140b84518
    virtual ~HolotapeMenu();
};


template <class T>
void InstantiateVtable_140b84518() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b84518<HolotapeMenu>();
}   // namespace f4m_140b84518

// @f4 0x140b84530
namespace f4m_140b84530 {
struct ThunkPrimaryBase_140b84530 {
    virtual ~ThunkPrimaryBase_140b84530();
    virtual void FUN_140b84680();
    char pad[0xd8];
};

struct ThunkSecondaryBase_140b84530 {
    virtual void FUN_140b84680();
};

class PipboyHolotapeMenu : public ThunkPrimaryBase_140b84530, public ThunkSecondaryBase_140b84530 {
public:
    // src: RTTI 0x140b84530
    virtual void FUN_140b84680();
};

template <class T>
void InstantiateVtable_140b84530() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b84530<PipboyHolotapeMenu>();
}   // namespace f4m_140b84530

// @f4 0x140b84548
namespace f4m_140b84548 {
struct TerminalHolotapeMenuPrimaryBase_140b84548 {
    virtual ~TerminalHolotapeMenuPrimaryBase_140b84548();
    char pad[0xd8];
};

struct TerminalHolotapeMenuSecondaryBase_140b84548 {
    virtual ~TerminalHolotapeMenuSecondaryBase_140b84548();
};

class TerminalHolotapeMenu : public TerminalHolotapeMenuPrimaryBase_140b84548, public TerminalHolotapeMenuSecondaryBase_140b84548 {
public:
    // src: RTTI 0x140b84548
    virtual ~TerminalHolotapeMenu();
};


template <class T>
void InstantiateVtable_140b84548() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140b84548<TerminalHolotapeMenu>();
}   // namespace f4m_140b84548

// @f4 0x140b84560
namespace f4m_140b84560 {
extern "C" void FUN_140b843a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142d21970;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145a67e60;

struct HolotapeDataManager_140b84560 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" HolotapeDataManager_140b84560* FUN_140b84560(HolotapeDataManager_140b84560* self, int flags)
{
    self->vtable = &DAT_142d21970;
    FUN_140b843a0(&self->unk10);
    DAT_145a67e60 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140b84560

// @f4 0x140b845d0
namespace f4m_140b845d0 {
extern "C" void FUN_140b824f0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140b845d0(unsigned int flag);
};

void *ObjectStub::FUN_140b845d0(unsigned int flag)
{
    FUN_140b824f0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140b845d0

// @f4 0x140b84610
namespace f4m_140b84610 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140b84610(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 8);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140b84610

// @f4 0x140b84680
namespace f4m_140b84680 {
struct Object;
class Type_146577eb0;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* DAT_146577eb0;
extern void* DAT_142d21c88[];
extern void* DAT_142d21d48[];
extern void* DAT_142d21d98[];
unsigned __int64 FUN_140c8de50(unsigned int);
unsigned __int64 FUN_140a50080();
void FUN_140ae2030(unsigned __int64);
void FUN_140b824f0(Object*);

Object* FUN_140b84680(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142d21c88;
	apThis->pVtable10 = DAT_142d21d48;
	apThis->pVtablee0 = DAT_142d21d98;
	unsigned __int64 r0 = FUN_140c8de50(0);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_140a50080();
	FUN_140ae2030(r1);
	FUN_140b824f0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_140b84680

// @f4 0x140b84700
namespace f4m_140b84700 {
struct Object;
class Type_146577eb0;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0xc8];
	void** pVtablee0;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* DAT_146577eb0;
extern void* DAT_142d21db8[];
extern void* DAT_142d21e78[];
extern void* DAT_142d21ec8[];
void FUN_140c8de50(unsigned int);
void FUN_140b824f0(Object*);

Object* FUN_140b84700(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142d21db8;
	apThis->pVtable10 = DAT_142d21e78;
	apThis->pVtablee0 = DAT_142d21ec8;
	FUN_140c8de50(0);
	FUN_140b824f0(apThis);
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_140b84700

// @f4 0x140b84770
namespace f4m_140b84770 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b84770Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pair of strings.
struct Unknown140b84770Item {
    BSFixedString unk00;
    BSFixedString unk08;
};

static const uint32_t kUnknown140b84770ItemSize = 16;

// A BSTArray of string pairs on the heap allocator.
class Unknown140b84770Array {
public:
    Unknown140b84770Item* Data() const { return static_cast<Unknown140b84770Item*>(allocator.data); }

    uint32_t Push(const Unknown140b84770Item& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the item and returns its index, or -1 when the array could not grow.
uint32_t Unknown140b84770Array::Push(const Unknown140b84770Item& item)
{
    Unknown140b84770Functor functor;
    functor.vtable = DAT_142c4a948;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, kUnknown140b84770ItemSize);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (&Data()[index]) Unknown140b84770Item(item);
    }
    return index;
}
}   // namespace f4m_140b84770

// @f4 0x140b84820
namespace f4m_140b84820 {
struct HolotapeSaveData;  // HolotapeSaveData

// BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>
struct HolotapeSaveDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HolotapeSaveDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(HolotapeSaveData) */);
}
}   // namespace f4m_140b84820

// @f4 0x140b84860
namespace f4m_140b84860 {
void FUN_141b41e60(uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_140b84860(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140b84860

// @f4 0x140b848e0
namespace f4m_140b848e0 {
struct Object;
struct ObjectDefinition;
struct Allocator;

struct AllocatorDispatch
{
    void (*otherOperations[10])();
    Object* (*allocate)(Allocator* allocator, size_t bytes, uint32_t alignment);
};

struct Allocator
{
    const AllocatorDispatch* dispatch;
};

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern Allocator* DAT_146577eb0;

Object* FUN_140b842a0(Object* object, const ObjectDefinition* definition);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave() { DAT_146a8c9c0 = previous; }
};

Object* FUN_140b848e0(const ObjectDefinition* definition)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    Allocator* allocator = DAT_146577eb0;
    Object* object = allocator->dispatch->allocate(allocator, 0x110, 0);
    if (object)
    {
        Object* initialized = FUN_140b842a0(object, definition);
        scope.Leave();
        return initialized;
    }

    scope.Leave();
    return 0;
}
}   // namespace f4m_140b848e0

// @f4 0x140b84a70
namespace f4m_140b84a70 {
extern "C" void* FUN_14204bd30();
extern "C" void FUN_14204fb60(void* self, int mode, uint8_t flag);
extern "C" void* FUN_14204bcd0();
extern "C" void FUN_14204cb90(void* self, void* arg, int mode);
extern "C" void* DAT_1458d0ac8;

struct FUN_140b84a70_Struct {
    uint8_t unk00[0x108];
    uint8_t unk108;
};

extern "C" void FUN_140b84a70(FUN_140b84a70_Struct* self)
{
    if (self->unk108 == 0) {
        void* obj = FUN_14204bd30();
        FUN_14204fb60(obj, 1, 1);
    }
    void* global = DAT_1458d0ac8;
    void* result = FUN_14204bcd0();
    FUN_14204cb90(global, result, 3);
}
}   // namespace f4m_140b84a70

// @f4 0x140b84ac0
namespace f4m_140b84ac0 {
char* FUN_14204c510();
void FUN_14204cb90(char*, char*, uint32_t);
void FUN_1412be320(const char*);
void FUN_140bcbac0(char*);
extern char* DAT_1458d0ac8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140b84ac0(char* arg0)
{
    char* value1 = DAT_1458d0ac8;
    char* result2 = FUN_14204c510();
    FUN_14204cb90(value1, result2, 3);
    FUN_1412be320("UITerminalHolotapeProgramQuit");
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x40));
    FUN_140bcbac0(value5);
}
}   // namespace f4m_140b84ac0

// @f4 0x140b84b10
namespace f4m_140b84b10 {
class HolotapeMenu;

// src: RTTI (slot 21 of HolotapeMenu's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140b84b10(HolotapeMenu* object)
{
}
}   // namespace f4m_140b84b10

// @f4 0x140b84c90
namespace f4m_140b84c90 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140b84c90(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140b84c90

// @f4 0x140b84ce0
namespace f4m_140b84ce0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b84ce0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140b84ce0

// @f4 0x140b84d30
namespace f4m_140b84d30 {
extern char DAT_142d22040;

struct VtableObject {
    void* vtable;
};

void FUN_140b9ff90(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140b84d30(VtableObject* object)
{
    FUN_140b9ff90(object);
    object->vtable = &DAT_142d22040;
    return object;
}
}   // namespace f4m_140b84d30
