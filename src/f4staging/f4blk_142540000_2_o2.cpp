// src/f4staging/f4blk_142540000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x142542140
namespace f4m_142542140 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142542140 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_142542140(Source142542140* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142542140

// @f4 0x142542170
namespace f4m_142542170 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerFlight;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent > {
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
class AutoRegisterCreator<MovementAgentPathFollowerFlight, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentPathFollowerFlight, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142542170

// @f4 0x1425421c0
namespace f4m_1425421c0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentPathFollowerFlight;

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
AutoRegisterFactory<BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_1425421c0

// @f4 0x142542210
namespace f4m_142542210 {
// Vtables stored into the object during construction.
extern void* DAT_143033f30;
extern void* DAT_143033f70;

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
CreatorObject* FUN_142542210(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143033f30;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143033f70;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142542210

// @f4 0x142542380
namespace f4m_142542380 {
struct MovementAgentPathFollowerFlightPrimaryBase_142542380 {
    virtual ~MovementAgentPathFollowerFlightPrimaryBase_142542380();
    char pad[0x10];
};

struct MovementAgentPathFollowerFlightSecondaryBase_142542380 {
    virtual ~MovementAgentPathFollowerFlightSecondaryBase_142542380();
};

class MovementAgentPathFollowerFlight : public MovementAgentPathFollowerFlightPrimaryBase_142542380, public MovementAgentPathFollowerFlightSecondaryBase_142542380 {
public:
    // src: RTTI 0x142542380
    virtual ~MovementAgentPathFollowerFlight();
};


template <class T>
void InstantiateVtable_142542380() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142542380<MovementAgentPathFollowerFlight>();
}   // namespace f4m_142542380

// @f4 0x14254238c
namespace f4m_14254238c {
struct MovementAgentPathFollowerFlightPrimaryBase_14254238c {
    virtual ~MovementAgentPathFollowerFlightPrimaryBase_14254238c();
    char pad[0x18];
};

struct MovementAgentPathFollowerFlightSecondaryBase_14254238c {
    virtual ~MovementAgentPathFollowerFlightSecondaryBase_14254238c();
};

class MovementAgentPathFollowerFlight : public MovementAgentPathFollowerFlightPrimaryBase_14254238c, public MovementAgentPathFollowerFlightSecondaryBase_14254238c {
public:
    // src: RTTI 0x14254238c
    virtual ~MovementAgentPathFollowerFlight();
};


template <class T>
void InstantiateVtable_14254238c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_14254238c<MovementAgentPathFollowerFlight>();
}   // namespace f4m_14254238c

// @f4 0x142542398
namespace f4m_142542398 {
struct MovementAgentPathFollowerFlightPrimaryBase_142542398 {
    virtual ~MovementAgentPathFollowerFlightPrimaryBase_142542398();
    char pad[0x20];
};

struct MovementAgentPathFollowerFlightSecondaryBase_142542398 {
    virtual ~MovementAgentPathFollowerFlightSecondaryBase_142542398();
};

class MovementAgentPathFollowerFlight : public MovementAgentPathFollowerFlightPrimaryBase_142542398, public MovementAgentPathFollowerFlightSecondaryBase_142542398 {
public:
    // src: RTTI 0x142542398
    virtual ~MovementAgentPathFollowerFlight();
};


template <class T>
void InstantiateVtable_142542398() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_142542398<MovementAgentPathFollowerFlight>();
}   // namespace f4m_142542398

// @f4 0x1425423a4
namespace f4m_1425423a4 {
struct MovementAgentPathFollowerFlightPrimaryBase_1425423a4 {
    virtual ~MovementAgentPathFollowerFlightPrimaryBase_1425423a4();
    char pad[0x28];
};

struct MovementAgentPathFollowerFlightSecondaryBase_1425423a4 {
    virtual ~MovementAgentPathFollowerFlightSecondaryBase_1425423a4();
};

class MovementAgentPathFollowerFlight : public MovementAgentPathFollowerFlightPrimaryBase_1425423a4, public MovementAgentPathFollowerFlightSecondaryBase_1425423a4 {
public:
    // src: RTTI 0x1425423a4
    virtual ~MovementAgentPathFollowerFlight();
};


template <class T>
void InstantiateVtable_1425423a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1425423a4<MovementAgentPathFollowerFlight>();
}   // namespace f4m_1425423a4

// @f4 0x1425423b0
namespace f4m_1425423b0 {
struct MovementAgentPathFollowerFlightPrimaryBase_1425423b0 {
    virtual ~MovementAgentPathFollowerFlightPrimaryBase_1425423b0();
    char pad[0x30];
};

struct MovementAgentPathFollowerFlightSecondaryBase_1425423b0 {
    virtual ~MovementAgentPathFollowerFlightSecondaryBase_1425423b0();
};

class MovementAgentPathFollowerFlight : public MovementAgentPathFollowerFlightPrimaryBase_1425423b0, public MovementAgentPathFollowerFlightSecondaryBase_1425423b0 {
public:
    // src: RTTI 0x1425423b0
    virtual ~MovementAgentPathFollowerFlight();
};


template <class T>
void InstantiateVtable_1425423b0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1425423b0<MovementAgentPathFollowerFlight>();
}   // namespace f4m_1425423b0

// @f4 0x1425423bc
namespace f4m_1425423bc {
struct MovementAgentPathFollowerFlightPrimaryBase_1425423bc {
    virtual ~MovementAgentPathFollowerFlightPrimaryBase_1425423bc();
    char pad[0x38];
};

struct MovementAgentPathFollowerFlightSecondaryBase_1425423bc {
    virtual ~MovementAgentPathFollowerFlightSecondaryBase_1425423bc();
};

class MovementAgentPathFollowerFlight : public MovementAgentPathFollowerFlightPrimaryBase_1425423bc, public MovementAgentPathFollowerFlightSecondaryBase_1425423bc {
public:
    // src: RTTI 0x1425423bc
    virtual ~MovementAgentPathFollowerFlight();
};


template <class T>
void InstantiateVtable_1425423bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1425423bc<MovementAgentPathFollowerFlight>();
}   // namespace f4m_1425423bc

// @f4 0x1425423c8
namespace f4m_1425423c8 {
struct MovementAgentPathFollowerFlightPrimaryBase_1425423c8 {
    virtual ~MovementAgentPathFollowerFlightPrimaryBase_1425423c8();
    char pad[0x40];
};

struct MovementAgentPathFollowerFlightSecondaryBase_1425423c8 {
    virtual ~MovementAgentPathFollowerFlightSecondaryBase_1425423c8();
};

class MovementAgentPathFollowerFlight : public MovementAgentPathFollowerFlightPrimaryBase_1425423c8, public MovementAgentPathFollowerFlightSecondaryBase_1425423c8 {
public:
    // src: RTTI 0x1425423c8
    virtual ~MovementAgentPathFollowerFlight();
};


template <class T>
void InstantiateVtable_1425423c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_1425423c8<MovementAgentPathFollowerFlight>();
}   // namespace f4m_1425423c8

// @f4 0x1425423e0
namespace f4m_1425423e0 {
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

	void* FUN_1425423e0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425423e0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425423e0

// @f4 0x142542430
namespace f4m_142542430 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, allocation, false);
}

extern const void* DAT_142c69048[];

struct MovementAgentCreator
{
    const void* dispatch;
    MovementAgentCreator* FUN_142542430(uint32_t flags);
};

MovementAgentCreator* MovementAgentCreator::FUN_142542430(uint32_t flags)
{
    dispatch = DAT_142c69048;
    if (flags & 1)
        FreeAllocation(this);
    return this;
}
}   // namespace f4m_142542430

// @f4 0x142542480
namespace f4m_142542480 {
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

	void* FUN_142542480(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142542480(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142542480

// @f4 0x1425424d0
namespace f4m_1425424d0 {
class MovementAgent;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// The deleting destructor releases the creator when the delete flag is set.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1425424d0(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<MovementAgent>;
}   // namespace f4m_1425424d0

// @f4 0x142542520
namespace f4m_142542520 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementQueryFlight, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryFlight
{
public:
	virtual ~IMovementQueryFlight() { FUN_1424ef0d0(this); }

	void* FUN_142542520(unsigned int flags);
};

void* IMovementQueryFlight::FUN_142542520(unsigned int flags)
{
	this->IMovementQueryFlight::~IMovementQueryFlight();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142542520

// @f4 0x142542580
namespace f4m_142542580 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14253fca0(void*, int);

void* FUN_142542580(void* apArg1, int apArg2)
{
    FUN_14253fca0(apArg1, apArg2);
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
}   // namespace f4m_142542580

// @f4 0x1425425f0
namespace f4m_1425425f0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentPathFollowerFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* FUN_14253fb90(void* memory);  // MovementAgentPathFollowerFlight's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentPathFollowerFlight on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentPathFollowerFlight, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xe0, 0, false);
    if (memory) {
        return FUN_14253fb90(memory);
    }
    return 0;
}
}   // namespace f4m_1425425f0

// @f4 0x142542640
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142542640 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142542640(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142542640
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142542660
namespace f4m_142542660 {
extern char DAT_146594cd0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_142542660() const;
};

const void* BGSProcedureRangeExecState::FUN_142542660() const
{
    return &DAT_146594cd0;
}
}   // namespace f4m_142542660

// @f4 0x142542670
namespace f4m_142542670 {
struct Record_142542670
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_142542670(const Record_142542670* record)
{
    return record->unk10;
}
}   // namespace f4m_142542670

// @f4 0x142542680
namespace f4m_142542680 {
// One 0x0c-byte entry of the array.
struct ArrayEntry
{
    unsigned int m_a;  // 0x00
    unsigned int m_b;  // 0x04
    unsigned int m_c;  // 0x08
};

// The array header: the entry block lives behind the first pointer.
struct EntryArray
{
    ArrayEntry* m_entries;  // 0x00
};

// Returns the entry at the given index.
ArrayEntry* FUN_142542680(EntryArray* self, unsigned int index)
{
    return &self->m_entries[index];
}
}   // namespace f4m_142542680

// @f4 0x142542690
namespace f4m_142542690 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_142542690(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142542690

// @f4 0x1425426b0
namespace f4m_1425426b0 {
class MovementAgent {
public:
    MovementAgent() throw();
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void Plan() = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

// BSSpinLock constructed out of line (FUN_141b10910).
struct BSSpinLock_FUN_141b10910 : BSSpinLock
{
    BSSpinLock_FUN_141b10910() throw();
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing { // src: named vtables
public:
    MovementAgentPathFollowerVirtual() throw();
    virtual void Update();
    virtual void Plan();
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();

private:
    BSSpinLock_FUN_141b10910 lock;
    uint32_t field40;
    void* field48;
    void* field50;
    void* field58;
};

MovementAgentPathFollowerVirtual::MovementAgentPathFollowerVirtual() throw()
{
    field40 = 0;
    field48 = 0;
    field50 = 0;
    field58 = 0;
}
}   // namespace f4m_1425426b0

// @f4 0x142542720
namespace f4m_142542720 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    uint8_t pad38[0x10];
    Object4* m48; // +0x48
    Object3* m50; // +0x50
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*);
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_143030748[];
extern unsigned char DAT_143033fc8[];
extern unsigned char DAT_143034040[];
extern unsigned char DAT_143034068[];
extern unsigned char DAT_1430340a8[];
extern unsigned char DAT_143034198[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1465948d8[];
extern unsigned char DAT_1465948e0[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_14249c4f0(void*);
void FUN_1424e6d00(void*);
void* FUN_1424ef0d0(void*);
void* FUN_1424ef0f0(void*);
void* FUN_142503ad0(void*);

void FUN_142542720(Object* apArg1)
{
    apArg1->m0 = DAT_143033fc8;
    apArg1->m18 = DAT_143034040;
    apArg1->m20 = DAT_143034068;
    apArg1->m28 = DAT_1430340a8;
    apArg1->m30 = DAT_143034198;
    if (apArg1->m58 != 0)
    {
        apArg1->m58->vf4(DAT_1465948e0);
        apArg1->m58->vf4(DAT_1465948d8);
        apArg1->m58 = 0;
    }
    void* value7 = apArg1->m50;
    if (apArg1->m50 != 0)
    {
        void* value3 = apArg1->m50;
        if (_InterlockedDecrement((long*)&apArg1->m50->m0) == 0)
        {
            FUN_14249c4f0(value3);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, value3, 0);
        }
        value7 = value3;
    }
    if (apArg1->m48 != 0)
    {
        Object4* value8 = apArg1->m48;
        if (_InterlockedDecrement((long*)&apArg1->m48->m8) == 0)
        {
            value8->vf0(1);
        }
    }
    apArg1->m30 = DAT_143030748;
    FUN_1424ef0d0(&apArg1->m30);
    FUN_142503ad0(&apArg1->m28);
    FUN_1424ef0f0(&apArg1->m20);
    FUN_1424ef0f0(&apArg1->m18);
    FUN_1424e6d00(apArg1);
}
}   // namespace f4m_142542720

// @f4 0x142542860
namespace f4m_142542860 {
class MovementAgentPathFollowerVirtual;

extern void* DAT_146594840;  // an interface id
extern void* DAT_146594c50;  // an interface id

// src: RTTI (slot 3 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x20 for DAT_146594840, +0x18 for DAT_146594c50, otherwise null.
void* FUN_142542860(MovementAgentPathFollowerVirtual* object, void* const* id)
{
    void* key = *id;
    if (key == DAT_146594840) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    if (key == DAT_146594c50) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    return 0;
}
}   // namespace f4m_142542860

// @f4 0x1425428a0
namespace f4m_1425428a0 {
class MovementAgentPathFollowerVirtual;

void FUN_1425428a0(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_1425428a0

// @f4 0x1425428b0
namespace f4m_1425428b0 {
class MovementAgentPathFollowerVirtual;

void FUN_1425428b0(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_1425428b0

// @f4 0x1425428c0
namespace f4m_1425428c0 {
class MovementAgentPathFollowerVirtual;

extern const void* DAT_1465948e0;  // an interface id
extern const void* DAT_1465948d8;  // an interface id

struct Registry_1425428c0 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Keeps the
// registry at +0x58 and asks it for its two interfaces, stored at +0x28 and +0x30.
void FUN_1425428c0(MovementAgentPathFollowerVirtual* object, Registry_1425428c0* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_1425428c0**>(bytes + 0x58) = registry;
    registry->Find(&DAT_1465948e0, bytes + 0x28);
    (*reinterpret_cast<Registry_1425428c0**>(bytes + 0x58))->Find(&DAT_1465948d8, bytes + 0x30);
}
}   // namespace f4m_1425428c0

// @f4 0x142542910
namespace f4m_142542910 {
class MovementAgentPathFollowerVirtual;

extern const void* DAT_1465948e0;  // an interface id
extern const void* DAT_1465948d8;  // an interface id

struct Registry_142542910 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Withdraws its
// two interfaces from the registry kept at +0x58 and forgets the registry.
void FUN_142542910(MovementAgentPathFollowerVirtual* object)
{
    Registry_142542910*& registry = *reinterpret_cast<Registry_142542910**>(reinterpret_cast<char*>(object) + 0x58);
    if (registry) {
        registry->Remove(&DAT_1465948e0);
        registry->Remove(&DAT_1465948d8);
        registry = 0;
    }
}
}   // namespace f4m_142542910

// @f4 0x142542960
namespace f4m_142542960 {
extern int DAT_146594d20;
extern unsigned char DAT_146594d18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03640();

void* FUN_142542960()
{
    if ((DAT_146594d20 & 1) == 0)
    {
        DAT_146594d20 = DAT_146594d20 | 1;
        FUN_141b41d40(DAT_146594d18, "Virtual Path Follower");
        FUN_142936bcc(FUN_142c03640);
    }
    return DAT_146594d18;
}
}   // namespace f4m_142542960

// @f4 0x1425429c0
namespace f4m_1425429c0 {
extern int DAT_146594d20;
extern unsigned char DAT_146594d18[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03640();

void* FUN_1425429c0()
{
    if ((DAT_146594d20 & 1) == 0)
    {
        DAT_146594d20 = DAT_146594d20 | 1;
        FUN_141b41d40(DAT_146594d18, "Virtual Path Follower");
        FUN_142936bcc(FUN_142c03640);
    }
    return DAT_146594d18;
}
}   // namespace f4m_1425429c0

// @f4 0x142542a20
namespace f4m_142542a20 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142542a20() { return 14; }
}   // namespace f4m_142542a20

// @f4 0x142542a30
namespace f4m_142542a30 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142542a30() { return 14; }
}   // namespace f4m_142542a30

// @f4 0x142542a40
namespace f4m_142542a40 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void FUN_142542a40(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_142542a40

// @f4 0x142542a60
namespace f4m_142542a60 {
struct BSTArray_142542a60
{
    void* vftable; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

void FUN_142542a60(BSTArray_142542a60* self)
{
    BSTArray_142542a60* other = (BSTArray_142542a60*)((uint8_t*)self - 0x20);
    ((void (**)(BSTArray_142542a60*))other->vftable)[1](other);
}
}   // namespace f4m_142542a60

// @f4 0x142542a80
namespace f4m_142542a80 {
class MovementAgentPathFollowerVirtual;

void FUN_142542a80(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_142542a80

// @f4 0x142542a90
namespace f4m_142542a90 {
struct MovementPlannerUpdateDataLargeDelta
{
    float fTimeDelta;
};

class MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementPlannerAgent {
public:
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData) = 0;
};

class __declspec(novtable) IMovementPathManagerAgent {
public:
    virtual void UpdatePath() = 0;
};

class __declspec(novtable) IMovementQueryPathFollowing {
public:
    virtual void QueryFollowing() = 0;
};

class __declspec(novtable) IMovementSetPathFollowing {
public:
    virtual void SetFollowing() = 0;
};

class MovementAgentPathFollowerVirtual : public MovementAgent, public IMovementPlannerAgent,
    public IMovementPathManagerAgent, public IMovementQueryPathFollowing, public IMovementSetPathFollowing {
public:
    enum PATH_FOLLOWER_STATE { STATE_IDLE = 0, STATE_FOLLOWING = 1 };
    enum PROCESS_STATE_RESULT { RESULT_NONE = -1 };

    virtual void Update();
    virtual void UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData);
    virtual void UpdatePath();
    virtual void QueryFollowing();
    virtual void SetFollowing();

private:
    PROCESS_STATE_RESULT ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta& arUpdateData);

    BSSpinLock lock;
    uint32_t eState;
    void* spRequest;
    void* spPath;
    void* pRegisterInterface;
};

// src: PC_PDB_2019 0x142542a90
void MovementAgentPathFollowerVirtual::UpdateLargeDelta(const MovementPlannerUpdateDataLargeDelta& arUpdateData)
{
    int result = -1;
    do
    {
        switch (eState)
        {
        case 0:
        case 2:
        case 3:
            return;
        case 1:
            result = ProcessFollowingVirtualPath(arUpdateData);
            break;
        }
    } while (result == 1);
}
}   // namespace f4m_142542a90

// @f4 0x142542ae0
namespace f4m_142542ae0 {
struct BSPathingRequest;
struct BSPathingSolution;
struct IMovementParameters;

template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BSReadWriteLock
{
    uint32_t writerThread;
    uint32_t lock;
};

struct LockHolder { BSReadWriteLock* p; };

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);
extern "C" void FUN_141b10c00(BSReadWriteLock* lock);
extern "C" void FUN_14000d7d0(BSTSmartPointer<BSPathingSolution>* dst, const BSTSmartPointer<BSPathingSolution>* src);

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct IMovementState
{
    void** __vftable;
};

struct BSPathingRequest
{
    void** __vftable;
    long uiRefCount;
    char pad0c[0xf4];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
};

struct IMovementParameters
{
    void** __vftable;
    long uiRefCount;
};

struct MovementAgent : BSIntrusiveRefCounted
{
    virtual ~MovementAgent();
    IMovementState* pMovementState;
};

struct IPipelineStageInterface
{
    virtual ~IPipelineStageInterface();
};

struct IMovementPlannerAgent : IPipelineStageInterface
{
    virtual void GetPlannerAgentType();
    virtual void UpdateSmallDelta();
    virtual void UpdateLargeDelta();
};

struct IMovementPathManagerAgent : IPipelineStageInterface
{
    virtual void GetPathManagerAgentType();
    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>* aspRequest, const BSTSmartPointer<BSPathingSolution>* aspSolution);
    virtual void PathManagerUpdate();
    virtual void ClearPath();
    virtual void AddRestrictionsForRepath();
    virtual void UpdateRestrictions();
};

struct IMovementInterface
{
    virtual ~IMovementInterface();
};

struct IMovementQueryPathFollowing : IMovementInterface
{
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
};

struct IMovementSetPathFollowing : IMovementInterface
{
    virtual void StopMoving();
};

struct MovementAgentPathFollowerVirtual : MovementAgent, IMovementPlannerAgent, IMovementPathManagerAgent, IMovementQueryPathFollowing, IMovementSetPathFollowing
{
    BSReadWriteLock Lock;
    uint32_t eState;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spPath;
    void* pRegisterInterface;

    virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest>* aspRequest, const BSTSmartPointer<BSPathingSolution>* aspSolution) override;
};

// src: PC_PDB_2019 0x142542ae0
void MovementAgentPathFollowerVirtual::SetNewPath(
    const BSTSmartPointer<BSPathingRequest>* aspRequest,
    const BSTSmartPointer<BSPathingSolution>* aspSolution)
{
    LockHolder lh;
    lh.p = &Lock;
    FUN_141b109b0(lh.p);

    if (aspSolution->pPtr != spPath.pPtr)
    {
        BSPathingRequest* newRequest = aspRequest->pPtr;
        BSPathingRequest* oldRequest = spRequest.pPtr;
        if (newRequest != oldRequest)
        {
            if (newRequest != nullptr)
                _InterlockedIncrement(&newRequest->uiRefCount);
            spRequest.pPtr = newRequest;
            if (oldRequest != nullptr && _InterlockedDecrement(&oldRequest->uiRefCount) == 0)
                ((void (__fastcall*)(BSPathingRequest*, __int64))oldRequest->__vftable[0])(oldRequest, 1);
        }
        FUN_14000d7d0(&spPath, aspSolution);

        if (spRequest.pPtr->spDefaultParameters.pPtr == nullptr)
        {
            IMovementState* controller = ((MovementAgent*)this)->pMovementState;
            BSTSmartPointer<IMovementParameters> spmovementParameters;
            spmovementParameters.pPtr = nullptr;
            ((void (__fastcall*)(IMovementState*, BSTSmartPointer<IMovementParameters>*))controller->__vftable[0x90 / 8])(
                controller, &spmovementParameters);

            BSPathingRequest* request = spRequest.pPtr;
            uintptr_t newParams = (uintptr_t)spmovementParameters.pPtr;
            IMovementParameters* oldParams = request->spDefaultParameters.pPtr;
            if (newParams != (uintptr_t)oldParams)
            {
                IMovementParameters* newPtr = (IMovementParameters*)newParams;
                if (newPtr != nullptr)
                    _InterlockedIncrement(&newPtr->uiRefCount);
                request->spDefaultParameters.pPtr = newPtr;
                if (oldParams != nullptr && _InterlockedDecrement(&oldParams->uiRefCount) == 0)
                    ((void (__fastcall*)(IMovementParameters*, __int64))oldParams->__vftable[0])(oldParams, 1);
                newParams = (uintptr_t)spmovementParameters.pPtr;
            }
            IMovementParameters* newPtr = (IMovementParameters*)newParams;
            if (newPtr != nullptr && _InterlockedDecrement(&newPtr->uiRefCount) == 0)
                ((void (__fastcall*)(IMovementParameters*, __int64))newPtr->__vftable[0])(newPtr, 1);
        }
        eState = 1;
    }

    if (lh.p != nullptr)
        FUN_141b10c00(lh.p);
}
}   // namespace f4m_142542ae0

// @f4 0x142542c00
namespace f4m_142542c00 {
void FUN_141b10930(void* lock);
void FUN_141b10bf0(void* lock);

struct ScopedLock_142542c00
{
    ScopedLock_142542c00(void* lock) : held(lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedLock_142542c00()
    {
        if (held != 0)
            FUN_141b10bf0(held);
    }

    void* held;
};

struct Owner_142542c00
{
    char pad00[0x18];
    void* lock;
    uint32_t unk20;
    uint32_t unk24;
};

void FUN_142542c00(Owner_142542c00* self, uint32_t* result, uint32_t* out)
{
    ScopedLock_142542c00 guard(&self->lock);

    *out = 0;
    if (self->unk20 == 3)
        *out = 4;
}
}   // namespace f4m_142542c00

// @f4 0x142542c60
namespace f4m_142542c60 {
class MovementAgentPathFollowerVirtual;

void FUN_142542c60(MovementAgentPathFollowerVirtual*)
{
}
}   // namespace f4m_142542c60

// @f4 0x142542c70
namespace f4m_142542c70 {
struct BSReadWriteLock
{
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_142542c70
{
    explicit BSAutoWriteLock_142542c70(BSReadWriteLock* l) throw() : lock(l) { lock->LockForWrite(); }
    ~BSAutoWriteLock_142542c70() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
protected:
    static void UpdateInitState(char*, unsigned int*) throw();
    friend struct SmartPtrSolution;
};
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class BSPathingRequest
{
public:
    virtual void* Delete(uint32_t) throw();
    volatile long refCount;
};

class BSPathingSolution
{
public:
    ~BSPathingSolution() throw();
    volatile long refCount;
};

// BSTSmartPointer<BSPathingRequest>
struct SmartPtrRequest
{
    BSPathingRequest* p;
    void Reset() throw()
    {
        BSPathingRequest* o = p;
        if (o)
        {
            p = 0;
            if (_InterlockedDecrement(&o->refCount) == 0)
                o->Delete(1);
        }
    }
};

// BSTSmartPointer<BSPathingSolution>
struct SmartPtrSolution
{
    BSPathingSolution* p;
    void Reset() throw()
    {
        BSPathingSolution* o = p;
        if (o)
        {
            p = 0;
            if (_InterlockedDecrement(&o->refCount) == 0)
            {
                o->~BSPathingSolution();
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
                DAT_1438cc980.Deallocate(o, false);
            }
        }
    }
};

class MovementAgentPathFollowerVirtual
{
public:
    enum PATH_FOLLOWER_STATE { STATE_IDLE = 0, STATE_A = 1, STATE_B = 2, STATE_C = 3 };
    virtual void ClearPath();

    char pad08[0x10];
    BSReadWriteLock Lock;           // 0x18
    PATH_FOLLOWER_STATE eState;     // 0x20
    char pad24[4];
    SmartPtrRequest spRequest;      // 0x28
    SmartPtrSolution spPath;        // 0x30
};

// src: PC_PDB_2019 0x142542c70
void MovementAgentPathFollowerVirtual::ClearPath()
{
    BSAutoWriteLock_142542c70 guard(&Lock);
    spRequest.Reset();
    spPath.Reset();
    switch (eState)
    {
    case STATE_IDLE:
        return;
    case STATE_A:
        eState = STATE_C;
        break;
    case STATE_B:
        eState = STATE_IDLE;
        break;
    }
}
}   // namespace f4m_142542c70

// @f4 0x142542d50
namespace f4m_142542d50 {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 1 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read
// lock at +0x10, answers whether the state at +0x18 is 0 or 2.
bool FUN_142542d50(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    uint32_t state = *reinterpret_cast<uint32_t*>(bytes + 0x18);
    return state == 0 || state == 2;
}
}   // namespace f4m_142542d50

// @f4 0x142542da0
namespace f4m_142542da0 {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 2 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read lock at +0x10,
// answers whether the state at +0x18 is 3.
bool FUN_142542da0(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    return *reinterpret_cast<uint32_t*>(bytes + 0x18) == 3;
}
}   // namespace f4m_142542da0

// @f4 0x142542df0
namespace f4m_142542df0 {
float FUN_142542df0()
{
    return 0.0f;
}
}   // namespace f4m_142542df0

// @f4 0x142542e00
namespace f4m_142542e00 {
class MovementAgentPathFollowerVirtual;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void FUN_141b10930(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void FUN_141b10bf0(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 4 of MovementAgentPathFollowerVirtual's vtable); the function's name is not known. Under the read lock at +0x10,
// answers whether the state at +0x18 is 1.
bool FUN_142542e00(MovementAgentPathFollowerVirtual* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x10));
    return *reinterpret_cast<uint32_t*>(bytes + 0x18) == 1;
}
}   // namespace f4m_142542e00

// @f4 0x142542e50
namespace f4m_142542e50 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_142542e50(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_142542e50

// @f4 0x142542e60
namespace f4m_142542e60 {
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

void FUN_141b10930(BSSpinLock* lock);  // BSReadWriteLock::LockForRead  // src: PDB 1.10.155
void FUN_141b10bf0(BSSpinLock* lock);  // BSReadWriteLock::UnlockRead  // src: PDB 1.10.155

// BSPathingRequest as this unit uses it: vftable, then the intrusive reference count.  // src: PDB 1.10.155
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    long refCount;  // +0x08
};

// The members of MovementAgentPathFollowerVirtual this function touches.  // src: PDB 1.10.155
struct MovementAgentPathFollowerVirtual {
    char pad0[0x10];
    BSSpinLock Lock;                // +0x10
    char pad18[0x8];                // eState
    BSPathingRequest* spRequest;    // +0x20
};

// Takes the lock for reading and keeps its address for the matching unlock.
struct ReadLockScope {
    BSSpinLock* lock;
    ReadLockScope(BSSpinLock* l) : lock(l) { FUN_141b10930(l); }
};

// MovementAgentPathFollowerVirtual::GetCurrentRequest  // src: PDB 1.10.155
// Copies the current pathing request into the caller's smart pointer under a read lock and
// reports whether one is set.
bool FUN_142542e60(MovementAgentPathFollowerVirtual* thisPtr, BSPathingRequest** arspRetRequest)
{
    ReadLockScope guard(&thisPtr->Lock);
    BSPathingRequest* pRequest = thisPtr->spRequest;
    BSPathingRequest* pPrevious = *arspRetRequest;
    if (pRequest != pPrevious) {
        if (pRequest != nullptr) {
            _InterlockedIncrement(&pRequest->refCount);
        }
        *arspRetRequest = pRequest;
        if (pPrevious != nullptr && _InterlockedDecrement(&pPrevious->refCount) == 0) {
            delete pPrevious;
        }
    }
    bool bHasRequest = thisPtr->spRequest != nullptr;
    if (guard.lock != nullptr) {
        FUN_141b10bf0(guard.lock);
    }
    return bHasRequest;
}
}   // namespace f4m_142542e60

// @f4 0x142542ef0
namespace f4m_142542ef0 {
struct BSReadWriteLock
{
	void FUN_141b10930() throw();  // lock for read
	void FUN_141b10bf0() throw();  // unlock read

	uint32_t writerThread;  // 00
	uint32_t lockCount;     // 04
};

struct BSAutoReadLock
{
	explicit BSAutoReadLock(BSReadWriteLock* a_lock) : lock(a_lock) { lock->FUN_141b10930(); }
	~BSAutoReadLock()
	{
		if (lock)
			lock->FUN_141b10bf0();
	}

	BSReadWriteLock* lock;
};

struct SharedHandle
{
	void* ptr;  // 00
};

struct HandleOut
{
	void FUN_14000d7d0(const SharedHandle* a_source) throw();  // assign
};

class LockedHandleOwner
{
public:
	bool FUN_142542ef0(HandleOut& a_out);

	uint8_t         unk00[0x10];
	BSReadWriteLock lock;    // 10
	uint8_t         unk18[0x10];
	SharedHandle    handle;  // 28
};

bool LockedHandleOwner::FUN_142542ef0(HandleOut& a_out)
{
	BSAutoReadLock guard(&lock);
	a_out.FUN_14000d7d0(&handle);
	return handle.ptr != 0;
}
}   // namespace f4m_142542ef0

// @f4 0x142542f50
namespace f4m_142542f50 {
class MovementAgentPathFollowerVirtual;

bool FUN_142542f50(const MovementAgentPathFollowerVirtual*)
{
    return false;
}
}   // namespace f4m_142542f50

// @f4 0x142542f60
namespace f4m_142542f60 {
class MovementAgentPathFollowerVirtual;

bool FUN_142542f60(const MovementAgentPathFollowerVirtual*)
{
    return false;
}
}   // namespace f4m_142542f60
