// src/f4staging/f4blk_140f30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140f3a020
namespace f4m_140f3a020 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3a020(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3a020

// @f4 0x140f3a0a0
namespace f4m_140f3a0a0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3a0a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3a0a0

// @f4 0x140f3a130
namespace f4m_140f3a130 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f3a130(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3a130

// @f4 0x140f3a150
namespace f4m_140f3a150 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f3a150(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f3a150

// @f4 0x140f3a1a0
namespace f4m_140f3a1a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3a1a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f3a1a0

// @f4 0x140f3a1f0
namespace f4m_140f3a1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3a1f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f3a1f0

// @f4 0x140f3a260
namespace f4m_140f3a260 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140f3a260 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_140f3a260(Source140f3a260* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140f3a260

// @f4 0x140f3a280
namespace f4m_140f3a280 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d48170[];
extern const void* const DAT_142d48190[];

struct FixedString140f3a280 {
    const char* data;
};

struct FactoryManager140f3a280 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager140f3a280* FUN_140282470();
// Register a creator under a name.
void FUN_140282840(void* factories, const FixedString140f3a280& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator140f3a280 {
    const void* const* vftable;

    AutoRegisterCreator140f3a280* FUN_140f3a280(const FixedString140f3a280& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140f3a280* AutoRegisterCreator140f3a280::FUN_140f3a280(const FixedString140f3a280& name)
{
    vftable = DAT_142d48170;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, name, self);
    vftable = DAT_142d48190;
    return this;
}
}   // namespace f4m_140f3a280

// @f4 0x140f3a2d0
namespace f4m_140f3a2d0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentSprintActionTrigger;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_140f3a2d0

// @f4 0x140f3a320
namespace f4m_140f3a320 {
// Vtables stored into the object during construction.
extern void* DAT_142d48170;
extern void* DAT_142d481b0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_140f3a320(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d48170;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142d481b0;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_140f3a320

// @f4 0x140f3a420
namespace f4m_140f3a420 {
struct MovementAgentCreator
{
    const void* vtable;
};
struct MemoryManager;

extern const void* const DAT_142c69048[];
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

MovementAgentCreator* FUN_140f3a420(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->vtable = DAT_142c69048;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_140f3a420

// @f4 0x140f3a470
namespace f4m_140f3a470 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3a470

// @f4 0x140f3a4c0
namespace f4m_140f3a4c0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentSprintActionTrigger@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentSprintActionTrigger@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger> : public AutoRegisterCreator<MovementHandlerAgentSprintActionTrigger, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3a4c0

// @f4 0x140f3a510
namespace f4m_140f3a510 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentSprintActionTrigger@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3a510

// @f4 0x140f3a560
namespace f4m_140f3a560 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementSetSprinting, vtable slot 0 is its scalar deleting destructor)
class IMovementSetSprinting
{
public:
	virtual ~IMovementSetSprinting() { FUN_1424ef0d0(this); }

	void* FUN_140f3a560(unsigned int flags);
};

void* IMovementSetSprinting::FUN_140f3a560(unsigned int flags)
{
	this->IMovementSetSprinting::~IMovementSetSprinting();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3a560

// @f4 0x140f3a5c0
namespace f4m_140f3a5c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// MovementHandlerAgentSprintActionTrigger (src: RTTI)
struct MovementHandlerAgentSprintActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    const void* const* vtable20;
};

// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6B@
extern const void* const DAT_142d47ff8[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d48070[];
// src: RTTI vtable ??_7IMovementSetSprinting@@6B@
extern const void* const DAT_142d47fc8[];
void FUN_1424ef0d0(void* object);
void FUN_1424e84c0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementHandlerAgentSprintActionTrigger vtable)
MovementHandlerAgentSprintActionTrigger* MovementHandlerAgentSprintActionTrigger_ScalarDeletingDestructor(MovementHandlerAgentSprintActionTrigger* object, uint32_t flags)
{
    object->vtable = DAT_142d47ff8;
    object->vtableIMovementHandlerAgent = DAT_142d48070;
    object->vtable20 = DAT_142d47fc8;
    FUN_1424ef0d0(&object->vtable20);
    FUN_1424e84c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f3a5c0

// @f4 0x140f3a650
namespace f4m_140f3a650 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6B@
extern const void* const DAT_142d47ff8[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementHandlerAgent@@@
extern const void* const DAT_142d48070[];
// src: RTTI vtable ??_7MovementHandlerAgentSprintActionTrigger@@6BIMovementSetSprinting@@@
extern const void* const DAT_142d48098[];

// MovementHandlerAgentSprintActionTrigger (src: RTTI), 0x40 bytes
struct MovementHandlerAgentSprintActionTrigger {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
    const void* const* vtableIMovementSetSprinting;
    uint64_t field28;
    uint64_t field30;
    uint32_t field38;
    uint16_t field3c;
    char unknown3e[0x02];
};

// base class constructor
void FUN_1424e8480(MovementHandlerAgentSprintActionTrigger* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentSprintActionTrigger)
MovementHandlerAgentSprintActionTrigger* CreateMovementHandlerAgentSprintActionTrigger()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentSprintActionTrigger* object = static_cast<MovementHandlerAgentSprintActionTrigger*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementHandlerAgentSprintActionTrigger), 0, false));
    if (object) {
        FUN_1424e8480(object);
        object->vtable = DAT_142d47ff8;
        object->vtableIMovementHandlerAgent = DAT_142d48070;
        object->vtableIMovementSetSprinting = DAT_142d48098;
        object->field28 = 0;
        object->field30 = 0;
        object->field38 = 0;
        object->field3c = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140f3a650

// @f4 0x140f3a6e0
namespace f4m_140f3a6e0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementHandlerAgentSprintActionTrigger;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentSprintActionTrigger, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3a6e0

// @f4 0x140f3a700
namespace f4m_140f3a700 {
// Target at 0x140f3a700: thin wrapper around a virtual call at vtable slot 0x80.
struct TargetVtbl {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot0a() {}
    virtual void slot0b() {}
    virtual void slot0c() {}
    virtual void slot0d() {}
    virtual void slot0e() {}
    virtual void slot0f() {}
    virtual void invoke(void* a, float* b, void* c, void* d) {}
};

void FUN_140f3a700(TargetVtbl* self, void* a, void* b, void* c)
{
    float zero = 0.0f;
    self->invoke(a, &zero, b, c);
}
}   // namespace f4m_140f3a700

// @f4 0x140f3a740
namespace f4m_140f3a740 {
struct TargetStruct
{
    uint8_t unk00[0x1c];
    uint8_t unk1c;
    uint8_t unk1d;
};

extern "C" bool FUN_140f3a740(TargetStruct* self)
{
    if (self->unk1c != 0)
    {
        if (self->unk1d == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140f3a740

// @f4 0x140f3a760
namespace f4m_140f3a760 {
struct TargetStruct
{
    uint8_t unk00[0x3c];
    uint8_t unk3c;
    uint8_t unk3d;
};

extern "C" bool FUN_140f3a760(TargetStruct* self)
{
    if (self->unk3c != 0)
    {
        if (self->unk3d == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140f3a760

// @f4 0x140f3a780
namespace f4m_140f3a780 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_140f3a780(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f3a780

// @f4 0x140f3a7a0
namespace f4m_140f3a7a0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_140f3a7a0(void **item);
};

bool HolderStub::FUN_140f3a7a0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f3a7a0

// @f4 0x140f3a7e0
namespace f4m_140f3a7e0 {
// FUN_140f3a7e0: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3a7e0 { int value; };
Self140f3a7e0* FUN_140f3a7e0(Self140f3a7e0* self, Self140f3a7e0* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3a7e0

// @f4 0x140f3a7f0
namespace f4m_140f3a7f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3a7f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3a7f0

// @f4 0x140f3a840
namespace f4m_140f3a840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3a840(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f3a840

// @f4 0x140f3a890
namespace f4m_140f3a890 {
// MovementHandlerAgentStairsHelper: primary vtable at +0, IMovementHandlerAgent interface vtable at +0x18.  src: RTTI
struct MovementHandlerAgentStairsHelper {
    const void* const* vtable;
    uint8_t unk08[0x10];
    const void* const* interfaceVtable;
    void* unk20;
};

// vtables of MovementHandlerAgentStairsHelper and of its IMovementHandlerAgent subobject (src: RTTI)
extern const void* const DAT_142d48308[];
extern const void* const DAT_142d48380[];
// base-class constructor
void FUN_1424e8480(MovementHandlerAgentStairsHelper* object);

// src: RTTI: constructor of MovementHandlerAgentStairsHelper
MovementHandlerAgentStairsHelper* ConstructMovementHandlerAgentStairsHelper(MovementHandlerAgentStairsHelper* object)
{
    FUN_1424e8480(object);
    object->vtable = DAT_142d48308;
    object->interfaceVtable = DAT_142d48380;
    object->unk20 = nullptr;
    return object;
}
}   // namespace f4m_140f3a890

// @f4 0x140f3a8f0
namespace f4m_140f3a8f0 {
extern int DAT_145ad3af8;
extern unsigned char DAT_145ad3af0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be54a0();

void* FUN_140f3a8f0()
{
    if ((DAT_145ad3af8 & 1) == 0)
    {
        DAT_145ad3af8 = DAT_145ad3af8 | 1;
        FUN_141b41d40(DAT_145ad3af0, "Stairs Helper");
        FUN_142936bcc(FUN_142be54a0);
    }
    return DAT_145ad3af0;
}
}   // namespace f4m_140f3a8f0

// @f4 0x140f3a950
namespace f4m_140f3a950 {
extern int DAT_145ad3af8;
extern unsigned char DAT_145ad3af0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142be54a0();

void* FUN_140f3a950()
{
    if ((DAT_145ad3af8 & 1) == 0)
    {
        DAT_145ad3af8 = DAT_145ad3af8 | 1;
        FUN_141b41d40(DAT_145ad3af0, "Stairs Helper");
        FUN_142936bcc(FUN_142be54a0);
    }
    return DAT_145ad3af0;
}
}   // namespace f4m_140f3a950

// @f4 0x140f3a9b0
namespace f4m_140f3a9b0 {
uint8_t FUN_140f3a9b0()
{
    return 0x87;
}
}   // namespace f4m_140f3a9b0

// @f4 0x140f3a9c0
namespace f4m_140f3a9c0 {
uint8_t FUN_140f3a9c0()
{
    return 0x87;
}
}   // namespace f4m_140f3a9c0

// @f4 0x140f3a9d0
namespace f4m_140f3a9d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_140f3a9d0(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_140f3a9d0

// @f4 0x140f3a9e0
namespace f4m_140f3a9e0 {
struct Self140f3a9e0 {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    void* value;
};

// src: reasoned - field accessor at offset 0x28
void FUN_140f3a9e0(Self140f3a9e0* self)
{
    self->value = nullptr;
}
}   // namespace f4m_140f3a9e0

// @f4 0x140f3a9f0
namespace f4m_140f3a9f0 {
extern "C" void* FUN_140152c90(uint32_t id);

struct Cls_140f3a9f0 {
    uint8_t unk00[0x10];
    void* obj10;
    uint8_t unk18[0x8];
    void* result20;
};

extern "C" void FUN_140f3a9f0(Cls_140f3a9f0* self)
{
    void* obj = self->obj10;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef uint32_t(__fastcall* Fn)(void*);
    uint32_t id = reinterpret_cast<Fn>(vtable[1])(obj);
    void* result = FUN_140152c90(id);
    if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x41) {
        self->result20 = result;
    } else {
        self->result20 = nullptr;
    }
}
}   // namespace f4m_140f3a9f0

// @f4 0x140f3aa40
namespace f4m_140f3aa40 {
extern char DAT_146594988;
extern char DAT_146594990;
extern float DAT_1437995e8;
extern float DAT_142c4b1b8;

class Interface_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual bool Query();               // +0x10
};

class Interface2_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual void SetFlag(bool flag);    // +0x10
};

class Owner_140f3aa40
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void* GetInterface(const char* id);   // +0x18
};

struct Data_140f3aa40
{
    char pad00[0x90];
    float f90;                          // 0x90
    char pad94[0xb4 - 0x94];
    float fb4;                          // 0xb4
};

struct Actor_140f3aa40
{
    char pad00[0x41c];
    uint32_t id;                        // 0x41c
};

struct Target_140f3aa40
{
    char pad00;
};

Actor_140f3aa40* FUN_140d73a00(Target_140f3aa40* target);
bool FUN_141d8f650(uint32_t id);

class MovementHandlerAgentStairsHelper
{
public:
    virtual void v00();
    virtual void v01();
    virtual void FUN_140f3aa40(Data_140f3aa40** data);

    bool IsActive()
    {
        if (target)
        {
            Actor_140f3aa40* actor = FUN_140d73a00(target);
            if (actor && FUN_141d8f650(actor->id))
                return true;
        }
        return false;
    }

    Target_140f3aa40* target;           // 0x08
    Owner_140f3aa40* owner;             // 0x10
};

void MovementHandlerAgentStairsHelper::FUN_140f3aa40(Data_140f3aa40** data)
{
    bool active = IsActive();
    if (owner)
    {
        Interface2_140f3aa40* a = (Interface2_140f3aa40*)owner->GetInterface(&DAT_146594988);
        if (a)
            a->SetFlag(!active);
    }
    if (active)
    {
        float limit = DAT_1437995e8;
        float v = (*data)->f90;
        if (v >= DAT_142c4b1b8 && !(v >= limit))
            (*data)->f90 = limit;
        if (owner)
        {
            Interface_140f3aa40* b = (Interface_140f3aa40*)owner->GetInterface(&DAT_146594990);
            if (b && b->Query())
            {
                if (limit > (*data)->fb4)
                    (*data)->fb4 = limit;
            }
        }
    }
}
}   // namespace f4m_140f3aa40

// @f4 0x140f3ab30
namespace f4m_140f3ab30 {
class MovementHandlerAgentStairsHelper;

// src: RTTI (slot 3 of MovementHandlerAgentStairsHelper's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140f3ab30(MovementHandlerAgentStairsHelper* object)
{
}
}   // namespace f4m_140f3ab30

// @f4 0x140f3ab40
namespace f4m_140f3ab40 {
// FUN_140f3ab40: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3ab40 { int value; };
Self140f3ab40* FUN_140f3ab40(Self140f3ab40* self, Self140f3ab40* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3ab40

// @f4 0x140f3ab50
namespace f4m_140f3ab50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3ab50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3ab50

// @f4 0x140f3abd0
namespace f4m_140f3abd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f3abd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3abd0

// @f4 0x140f3ac60
namespace f4m_140f3ac60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f3ac60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3ac60

// @f4 0x140f3ac80
namespace f4m_140f3ac80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f3ac80(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f3ac80

// @f4 0x140f3acd0
namespace f4m_140f3acd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3acd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f3acd0

// @f4 0x140f3ad20
namespace f4m_140f3ad20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f3ad20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140f3ad20

// @f4 0x140f3ad80
namespace f4m_140f3ad80 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStairsHelper;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        FUN_140282470()->creators.FUN_140282840(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f3ad80

// @f4 0x140f3add0
namespace f4m_140f3add0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStairsHelper;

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
    bool FUN_140282840(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140282470();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_140f3add0

// @f4 0x140f3ae20
namespace f4m_140f3ae20 {
// Vtables stored into the object during construction.
extern void* DAT_142d483e8;
extern void* DAT_142d48428;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140282470(CreatorObject* object);
void FUN_140282840(void* subobject, void* manager, CreatorObject** owner);
void FUN_1424e6dc0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_140f3ae20(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d483e8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142d48428;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_140f3ae20

// @f4 0x140f3aef0
namespace f4m_140f3aef0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentStairsHelper@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3aef0

// @f4 0x140f3af40
namespace f4m_140f3af40 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3af40

// @f4 0x140f3af90
namespace f4m_140f3af90 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentStairsHelper@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentStairsHelper@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper> : public AutoRegisterCreator<MovementHandlerAgentStairsHelper, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3af90

// @f4 0x140f3afe0
namespace f4m_140f3afe0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStairsHelper;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentStairsHelper@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentStairsHelper, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3afe0
