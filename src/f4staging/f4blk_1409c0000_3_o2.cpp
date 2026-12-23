// src/f4staging/f4blk_1409c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x1409c3110
namespace f4m_1409c3110 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d108c8[];
extern const void* const DAT_142d108e8[];

struct FixedString1409c3110 {
    const char* data;
};

struct FactoryManager1409c3110 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1409c3110* FUN_140282470();
// Register a creator under a name.
void FUN_140282840(void* factories, const FixedString1409c3110& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1409c3110 {
    const void* const* vftable;

    AutoRegisterCreator1409c3110* FUN_1409c3110(const FixedString1409c3110& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1409c3110* AutoRegisterCreator1409c3110::FUN_1409c3110(const FixedString1409c3110& name)
{
    vftable = DAT_142d108c8;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, name, self);
    vftable = DAT_142d108e8;
    return this;
}
}   // namespace f4m_1409c3110

// @f4 0x1409c3160
namespace f4m_1409c3160 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d10948[];
extern const void* const DAT_142d10968[];

struct FixedString1409c3160 {
    const char* data;
};

struct FactoryManager1409c3160 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1409c3160* FUN_140282470();
// Register a creator under a name.
void FUN_140282840(void* factories, const FixedString1409c3160& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1409c3160 {
    const void* const* vftable;

    AutoRegisterCreator1409c3160* FUN_1409c3160(const FixedString1409c3160& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1409c3160* AutoRegisterCreator1409c3160::FUN_1409c3160(const FixedString1409c3160& name)
{
    vftable = DAT_142d10948;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, name, self);
    vftable = DAT_142d10968;
    return this;
}
}   // namespace f4m_1409c3160

// @f4 0x1409c31b0
namespace f4m_1409c31b0 {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *DAT_142d108c8;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *FUN_140282470();
void FUN_140282840(void *manager, void *creator, RegisterObject **registered);

void *FUN_1409c31b0(RegisterObject *self, void *creator)
{
    self->vtable = &DAT_142d108c8;

    RegisterObject *registered = self;
    FUN_140282840(&FUN_140282470()->unk008, creator, &registered);

    return self;
}
}   // namespace f4m_1409c31b0

// @f4 0x1409c3200
namespace f4m_1409c3200 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d10948[];

struct Key1409c3200 {
    const void* data;
};

struct FactoryManager1409c3200 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1409c3200* FUN_140282470();
// Register a creator under a key.
void FUN_140282840(void* factories, const Key1409c3200& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1409c3200 {
    const void* const* vftable;

    AutoRegisterFactory1409c3200* FUN_1409c3200(const Key1409c3200& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1409c3200* AutoRegisterFactory1409c3200::FUN_1409c3200(const Key1409c3200& key)
{
    vftable = DAT_142d10948;
    void* self = this;
    FUN_140282840(FUN_140282470()->factories, key, self);
    return this;
}
}   // namespace f4m_1409c3200

// @f4 0x1409c3250
namespace f4m_1409c3250 {
// Vtables stored into the object during construction.
extern void* DAT_142d108c8;
extern void* DAT_142d10908;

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
CreatorObject* FUN_1409c3250(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d108c8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142d10908;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_1409c3250

// @f4 0x1409c32c0
namespace f4m_1409c32c0 {
// Vtables stored into the object during construction.
extern void* DAT_142d10948;
extern void* DAT_142d10988;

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
CreatorObject* FUN_1409c32c0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_142d10948;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_142d10988;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_1409c32c0

// @f4 0x1409c3360
namespace f4m_1409c3360 {
extern char DAT_142d10788;

struct VtableObject {
    void* vtable;
};

void FUN_1424e6cc0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1409c3360(VtableObject* object)
{
    FUN_1424e6cc0(object);
    object->vtable = &DAT_142d10788;
    return object;
}
}   // namespace f4m_1409c3360

// @f4 0x1409c3390
namespace f4m_1409c3390 {
extern char DAT_142d10818;

struct VtableObject {
    void* vtable;
};

void FUN_1424e6cc0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1409c3390(VtableObject* object)
{
    FUN_1424e6cc0(object);
    object->vtable = &DAT_142d10818;
    return object;
}
}   // namespace f4m_1409c3390

// @f4 0x1409c3460
namespace f4m_1409c3460 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409c3460(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1409c3460(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c3460

// @f4 0x1409c34b0
namespace f4m_1409c34b0 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementPlannerAgentKeepOffsetLoadScrapper, BSTCreateFactoryManager, BSFixedString, MovementAgent, 0EA> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPlannerAgentKeepOffsetLoadScrapper_BSTCreateFactoryManager_BSFixedString_MovementAgent_0EA_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1409c34b0

// @f4 0x1409c3500
namespace f4m_1409c3500 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409c3500(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1409c3500(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c3500

// @f4 0x1409c3550
namespace f4m_1409c3550 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409c3550(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1409c3550(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c3550

// @f4 0x1409c35a0
namespace f4m_1409c35a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409c35a0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1409c35a0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c35a0

// @f4 0x1409c35f0
namespace f4m_1409c35f0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* DAT_142c69048[];  // IBSTCreator<MovementAgent> vtable (src: RTTI)

void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

// Creator interface for movement agents (src: RTTI IBSTCreator<MovementAgent>).
struct MovementAgentCreator {
    const void* const* vtable;

    MovementAgentCreator* FUN_1409c35f0(uint32_t flags);
};

// Deleting destructor: restores the interface vtable and frees the object when bit 0 is set.
MovementAgentCreator* MovementAgentCreator::FUN_1409c35f0(uint32_t flags)
{
    vtable = DAT_142c69048;
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1409c35f0

// @f4 0x1409c3640
namespace f4m_1409c3640 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409c3640(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1409c3640(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c3640

// @f4 0x1409c3690
namespace f4m_1409c3690 {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent> (first argument in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPlannerAgentKeepOffsetLoadScrapper_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409c3690

// @f4 0x1409c36e0
namespace f4m_1409c36e0 {
extern const void* const DAT_142d10788[];
void FUN_1424e6d00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentHorseControlsLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentHorseControlsLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d10788;
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409c36e0

// @f4 0x1409c3740
namespace f4m_1409c3740 {
extern const void* const DAT_142d10818[];
void FUN_1424e6d00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentKeepOffsetLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentKeepOffsetLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d10818;
    FUN_1424e6d00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409c3740

// @f4 0x1409c37a0
namespace f4m_1409c37a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct MovementPlannerAgentScrapper
{
    const void* vtable;
    void* owner;
    unsigned int flags;
};

// Base scrapper constructor.
void FUN_1424e6cc0(MovementPlannerAgentScrapper* scrapper) throw();

// MovementPlannerAgentHorseControlsLoadScrapper vtable.
extern const void* DAT_142d10788[];

MovementPlannerAgentScrapper* FUN_1409c37a0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    MovementPlannerAgentScrapper* scrapper = static_cast<MovementPlannerAgentScrapper*>(
        DAT_1438cc980.Allocate(sizeof(MovementPlannerAgentScrapper), 0, false));
    if (scrapper)
    {
        FUN_1424e6cc0(scrapper);
        scrapper->vtable = DAT_142d10788;
        return scrapper;
    }
    return 0;
}
}   // namespace f4m_1409c37a0

// @f4 0x1409c3810
namespace f4m_1409c3810 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void FUN_1424e6cc0(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_142d10818;

struct MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810 {
    void* vtable;
};

extern "C" MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810* FUN_1409c3810()
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810* obj =
        static_cast<MovementPlannerAgentKeepOffsetLoadScrapper_1409c3810*>(
            FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0));
    if (obj != nullptr) {
        FUN_1424e6cc0(obj);
        obj->vtable = &DAT_142d10818;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_1409c3810

// @f4 0x1409c3880
namespace f4m_1409c3880 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409c3880(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409c3880(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409c3880

// @f4 0x1409c38a0
namespace f4m_1409c38a0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409c38a0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409c38a0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409c38a0

// @f4 0x1409c38c0
namespace f4m_1409c38c0 {
// Returns the constant byte value.
uint8_t FUN_1409c38c0()
{
    return 0x89;
}
}   // namespace f4m_1409c38c0

// @f4 0x1409c38d0
namespace f4m_1409c38d0 {
namespace {

// src: RTTI
class MovementPlannerAgentKeepOffsetLoadScrapper
{
public:
    virtual unsigned char FUN_1409c38d0();
};

unsigned char MovementPlannerAgentKeepOffsetLoadScrapper::FUN_1409c38d0()
{
    return 0x8A;
}

}
}   // namespace f4m_1409c38d0

// @f4 0x1409c38e0
namespace f4m_1409c38e0 {
extern int DAT_145a5e388;
extern unsigned char DAT_145a5e380[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc61a0();

void* FUN_1409c38e0()
{
    if ((DAT_145a5e388 & 1) == 0)
    {
        DAT_145a5e388 = DAT_145a5e388 | 1;
        FUN_141b41d40(DAT_145a5e380, "Planner Horse Controls");
        FUN_142936bcc(FUN_142bc61a0);
    }
    return DAT_145a5e380;
}
}   // namespace f4m_1409c38e0

// @f4 0x1409c3940
namespace f4m_1409c3940 {
extern int DAT_145a5e398;
extern unsigned char DAT_145a5e390[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc61b0();

void* FUN_1409c3940()
{
    if ((DAT_145a5e398 & 1) == 0)
    {
        DAT_145a5e398 = DAT_145a5e398 | 1;
        FUN_141b41d40(DAT_145a5e390, "Planner Keep Offset");
        FUN_142936bcc(FUN_142bc61b0);
    }
    return DAT_145a5e390;
}
}   // namespace f4m_1409c3940

// @f4 0x1409c39a0
namespace f4m_1409c39a0 {
// Returns the null value.
int32_t FUN_1409c39a0()
{
    return 0;
}
}   // namespace f4m_1409c39a0

// @f4 0x1409c39b0
namespace f4m_1409c39b0 {
// Returns the null value.
int32_t FUN_1409c39b0()
{
    return 0;
}
}   // namespace f4m_1409c39b0

// @f4 0x1409c39c0
namespace f4m_1409c39c0 {
// Does nothing (an empty override or callback).
void FUN_1409c39c0()
{
}
}   // namespace f4m_1409c39c0

// @f4 0x1409c39d0
namespace f4m_1409c39d0 {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* value);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void* value);
};

namespace
{

struct MovementPlannerAgentKeepOffsetLoadScrapper
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void LoadGame(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x1409c39d0
void MovementPlannerAgentKeepOffsetLoadScrapper::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t scrapActorFormID;
    uint32_t scrapOffsetParams[8];

    arStream.vf12(&scrapActorFormID);
    arStream.Read(&scrapOffsetParams[0]);
    arStream.Read(&scrapOffsetParams[1]);
    arStream.Read(&scrapOffsetParams[2]);
    arStream.Read(&scrapOffsetParams[3]);
    arStream.Read(&scrapOffsetParams[4]);
    arStream.Read(&scrapOffsetParams[5]);
    arStream.Read(&scrapOffsetParams[6]);
    arStream.Read(&scrapOffsetParams[7]);
}

}
}   // namespace f4m_1409c39d0

// @f4 0x1409c3a80
namespace f4m_1409c3a80 {
extern int DAT_145a5e388;
extern unsigned char DAT_145a5e380[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bc61a0();

void* FUN_1409c3a80()
{
    if ((DAT_145a5e388 & 1) == 0)
    {
        DAT_145a5e388 = DAT_145a5e388 | 1;
        FUN_141b41d40(DAT_145a5e380, "Planner Horse Controls");
        FUN_142936bcc(FUN_142bc61a0);
    }
    return DAT_145a5e380;
}
}   // namespace f4m_1409c3a80

// @f4 0x1409c3ae0
namespace f4m_1409c3ae0 {
struct NodeName
{
    uint64_t storage;
};

extern NodeName DAT_145a5e390;
extern uint32_t DAT_145a5e398; // initialisation flags of the function-local name object

void FUN_141b41d40(NodeName* name, const char* text);
int FUN_142936bcc(void (*function)());
void DAT_142bc61b0();

NodeName* FUN_1409c3ae0()
{
    if (!(DAT_145a5e398 & 1))
    {
        DAT_145a5e398 |= 1;
        FUN_141b41d40(&DAT_145a5e390, "Planner Keep Offset");
        FUN_142936bcc(DAT_142bc61b0);
    }
    return &DAT_145a5e390;
}
}   // namespace f4m_1409c3ae0

// @f4 0x1409c3bb0
namespace f4m_1409c3bb0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409c3bb0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c3bb0

// @f4 0x1409c3c00
namespace f4m_1409c3c00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c3c00(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409c3c00

// @f4 0x1409c3c50
namespace f4m_1409c3c50 {
// src: PC_PDB_2019 0x1409c3c50 (class layout from the same build)
extern char DAT_142d10ad8[];   // MovementParametersFixed's vtable

class MovementParametersFixed
{
public:
    MovementParametersFixed();

    void* vtable;                    // 00 (IMovementParameters)
    uint32_t unk08;                  // 08 (IMovementParameters)
    uint32_t pad0C;                  // 0C
    NiPoint3 MaxRotationSpeedMult;   // 10
    float fMaxSpeed;                 // 1C
    float fAcceleration;             // 20
    float fDeceleration;             // 24
    float fAngleAcceleration;        // 28
    uint32_t hActor;                 // 2C
};

MovementParametersFixed::MovementParametersFixed()
{
    unk08 = 0;
    ((void**)this)[0] = (void*)DAT_142d10ad8;
    MaxRotationSpeedMult.x = -1.0f;
    MaxRotationSpeedMult.y = -1.0f;
    MaxRotationSpeedMult.z = -1.0f;
    fMaxSpeed = -1.0f;
    fAcceleration = -1.0f;
    fDeceleration = -1.0f;
    fAngleAcceleration = -1.0f;
    hActor = 0;
}
}   // namespace f4m_1409c3c50

// @f4 0x1409c3ca0
namespace f4m_1409c3ca0 {
// The destructor of IMovementParameters: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMovementParameters {
public:
    virtual ~IMovementParameters();
};

IMovementParameters::~IMovementParameters()
{
}
}   // namespace f4m_1409c3ca0

// @f4 0x1409c3cc0
namespace f4m_1409c3cc0 {
struct Position
{
    float x;
    float y;
    float z;
};

struct MovementLimits
{
    float speed;
    float acceleration;
    float turnSpeed;
    float tolerance;
};

struct MovementParameters
{
    const void* const* vtable;
    uint32_t references;
};

struct MovementParametersFixed : MovementParameters
{
    Position destination;
    MovementLimits limits;
    uint32_t movementFlags;
};

extern const void* const DAT_142d10ad8[];

MovementParametersFixed* FUN_1409c3cc0(MovementParametersFixed* parameters,
                                      const uint32_t& flags, float speed, float acceleration,
                                      float turnSpeed, const Position& destination, float tolerance)
{
    parameters->references = 0;
    parameters->vtable = DAT_142d10ad8;
    parameters->destination = destination;
    parameters->limits.speed = speed;
    parameters->limits.acceleration = acceleration;
    parameters->limits.turnSpeed = turnSpeed;
    parameters->limits.tolerance = tolerance;
    parameters->movementFlags = flags;
    return parameters;
}
}   // namespace f4m_1409c3cc0

// @f4 0x1409c3d20
namespace f4m_1409c3d20 {
// Looks the form up by its id and stores it in the out pointer.  src: reasoned name
extern "C" void FUN_140023870(uint32_t* key, void** object);

// Measures the target sub-object at the given parameter.  src: reasoned name
extern "C" float FUN_1424cbbc0(void* target, float parameter);

// The value reported when the form is missing.  src: reasoned name
extern "C" const float DAT_142c48d60;

// The reference header every form carries at +0x20: the deleting virtual and the
// reference count.  src: reasoned name (shared release code)
struct FormHandleHeader {
    virtual void Unknown00();
    virtual void DeleteThis();
    long handleAndCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&handleAndCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    FormHandleHeader header;  // +0x20
    char pad30[0x128 - 0x30];
    char target;              // +0x128
};

// The holder: the lookup key and the parameter handed to the measurement.
struct Holder {
    char pad1c[0x1c];
    float parameter;  // +0x1c
    char pad20[0x2c - 0x20];
    uint32_t key;     // +0x2c
};

// Measures the found form and drops the temporary reference.
float FUN_1409c3d20(Holder* self)
{
    FormRef* resolved = 0;
    FUN_140023870(&self->key, (void**)&resolved);

    FormRef* form = resolved;

    if (form != 0) {
        float value = FUN_1424cbbc0(&form->target, self->parameter);
        form->header.Release();
        return value;
    }

    return DAT_142c48d60;
}
}   // namespace f4m_1409c3d20

// @f4 0x1409c3db0
namespace f4m_1409c3db0 {
extern float DAT_142c49180;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_1409c3db0()
{
    return DAT_142c49180;
}
}   // namespace f4m_1409c3db0

// @f4 0x1409c3dc0
namespace f4m_1409c3dc0 {
extern float DAT_142c49180;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float FUN_1409c3dc0()
{
    return DAT_142c49180;
}
}   // namespace f4m_1409c3dc0

// @f4 0x1409c3dd0
namespace f4m_1409c3dd0 {
// src: REASONED copies the observed fields in order.
void CopyDword10To0And14To4And18To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[4];
    dest[1] = src[5];
    dest[2] = src[6];
}
}   // namespace f4m_1409c3dd0

// @f4 0x1409c3df0
namespace f4m_1409c3df0 {
extern "C" void FUN_140023870(void* self, void** out);
extern "C" float FUN_1424cbdc0(void* self, float a);
extern "C" float DAT_142c48d60;

struct Cls_1409c3df0 {
    uint8_t unk00[0x28];
    float unk28;
    uint8_t unk2c[0x4];
};

struct RefCounted_1409c3df0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" float FUN_1409c3df0(Cls_1409c3df0* self)
{
    void* result = nullptr;
    FUN_140023870(&self->unk2c, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        float r = FUN_1424cbdc0(reinterpret_cast<uint8_t*>(ptr) + 0x128, self->unk28);
        RefCounted_1409c3df0* rc = reinterpret_cast<RefCounted_1409c3df0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return DAT_142c48d60;
}
}   // namespace f4m_1409c3df0

// @f4 0x1409c3e90
namespace f4m_1409c3e90 {
extern int DAT_145a5e400;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1409c3e90()
{
    if (DAT_145a5e400 == 0)
    {
        FUN_141b10470(&DAT_145a5e400, "MovementParametersFixed", 0, 0);
    }
    return DAT_145a5e400;
}
}   // namespace f4m_1409c3e90

// @f4 0x1409c3ed0
namespace f4m_1409c3ed0 {
// The fixed movement parameters written out to a stream.  src: RTTI
struct MovementParametersFixed {
    char pad00[0x10];
    float f10;   // +0x10
    float f14;   // +0x14
    float f18;   // +0x18
    float f1c;   // +0x1c
    float f20;   // +0x20
    float f24;   // +0x24
    float f28;   // +0x28
};

// The stream the parameters are written to.  src: reasoned name
class MovementWriter {
public:
    virtual void Unused();
    virtual void Write(float value);
};

// Writes the movement parameters in their on-disk order.  src: reasoned name
void FUN_1409c3ed0(MovementParametersFixed* self, MovementWriter* writer)
{
    writer->Write(self->f1c);
    writer->Write(self->f20);
    writer->Write(self->f24);
    writer->Write(self->f10);
    writer->Write(self->f14);
    writer->Write(self->f18);
    writer->Write(self->f28);
}
}   // namespace f4m_1409c3ed0
