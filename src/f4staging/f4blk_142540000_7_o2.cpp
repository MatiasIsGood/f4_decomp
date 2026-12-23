// src/f4staging/f4blk_142540000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142547010
namespace f4m_142547010 {
extern int DAT_146594d90;
extern unsigned char DAT_146594d88[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c039d0();

void* FUN_142547010()
{
    if ((DAT_146594d90 & 1) == 0)
    {
        DAT_146594d90 = DAT_146594d90 | 1;
        FUN_141b41d40(DAT_146594d88, "Angle Gain");
        FUN_142936bcc(FUN_142c039d0);
    }
    return DAT_146594d88;
}
}   // namespace f4m_142547010

// @f4 0x142547070
namespace f4m_142547070 {
unsigned char FUN_142547070()
{
    return 3;
}
}   // namespace f4m_142547070

// @f4 0x142547080
namespace f4m_142547080 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142547080() { return 3; }
}   // namespace f4m_142547080

// @f4 0x1425473b0
namespace f4m_1425473b0 {
class MovementHandlerAgentAngleGain;

void FUN_1425473b0(MovementHandlerAgentAngleGain*)
{
}
}   // namespace f4m_1425473b0

// @f4 0x142547680
namespace f4m_142547680 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAngleGain;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentAngleGain, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142547680

// @f4 0x1425476d0
namespace f4m_1425476d0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentAngleGain;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentAngleGain, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_1425476d0

// @f4 0x142547720
namespace f4m_142547720 {
// Vtables stored into the object during construction.
extern void* DAT_1430346b0;
extern void* DAT_1430346f0;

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
CreatorObject* FUN_142547720(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430346b0;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_1430346f0;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142547720

// @f4 0x142547800
namespace f4m_142547800 {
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

	void* FUN_142547800(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142547800(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142547800

// @f4 0x142547850
namespace f4m_142547850 {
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

	void* FUN_142547850(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142547850(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142547850

// @f4 0x1425478a0
namespace f4m_1425478a0 {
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

	void* FUN_1425478a0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425478a0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425478a0

// @f4 0x1425478f0
namespace f4m_1425478f0 {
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

	void* FUN_1425478f0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_1425478f0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425478f0

// @f4 0x142547940
namespace f4m_142547940 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424e84c0(void*, int);

void* FUN_142547940(void* apArg1, int apArg2)
{
    FUN_1424e84c0(apArg1, apArg2);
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
}   // namespace f4m_142547940

// @f4 0x1425479a0
namespace f4m_1425479a0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6B@
extern const void* const DAT_143034598[];
// src: RTTI vtable ??_7MovementHandlerAgentAngleGain@@6BIMovementHandlerAgent@@@
extern const void* const DAT_143034610[];

// MovementHandlerAgentAngleGain (src: RTTI), 0x20 bytes
struct MovementHandlerAgentAngleGain {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void FUN_1424e8480(MovementHandlerAgentAngleGain* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentAngleGain)
MovementHandlerAgentAngleGain* CreateMovementHandlerAgentAngleGain()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentAngleGain* object = static_cast<MovementHandlerAgentAngleGain*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementHandlerAgentAngleGain), 0, false));
    if (object) {
        FUN_1424e8480(object);
        object->vtable = DAT_143034598;
        object->vtableIMovementHandlerAgent = DAT_143034610;
        return object;
    }
    return 0;
}
}   // namespace f4m_1425479a0

// @f4 0x142547a10
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142547a10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142547a10(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142547a10
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142547a30
namespace f4m_142547a30 {
extern void* DAT_143034738[];
extern void* DAT_1430347b0[];
void FUN_1424e8480(void* apThis);

void** FUN_142547a30(void** apThis)
{
	FUN_1424e8480(apThis);
	apThis[0] = DAT_143034738;
	apThis[3] = DAT_1430347b0;
	return apThis;
}
}   // namespace f4m_142547a30

// @f4 0x142547a70
namespace f4m_142547a70 {
extern int DAT_146594dc0;
extern unsigned char DAT_146594db8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c039f0();

void* FUN_142547a70()
{
    if ((DAT_146594dc0 & 1) == 0)
    {
        DAT_146594dc0 = DAT_146594dc0 | 1;
        FUN_141b41d40(DAT_146594db8, "Speed Pass Through");
        FUN_142936bcc(FUN_142c039f0);
    }
    return DAT_146594db8;
}
}   // namespace f4m_142547a70

// @f4 0x142547ad0
namespace f4m_142547ad0 {
extern int DAT_146594dc0;
extern unsigned char DAT_146594db8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c039f0();

void* FUN_142547ad0()
{
    if ((DAT_146594dc0 & 1) == 0)
    {
        DAT_146594dc0 = DAT_146594dc0 | 1;
        FUN_141b41d40(DAT_146594db8, "Speed Pass Through");
        FUN_142936bcc(FUN_142c039f0);
    }
    return DAT_146594db8;
}
}   // namespace f4m_142547ad0

// @f4 0x142547b30
namespace f4m_142547b30 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142547b30() { return 7; }
}   // namespace f4m_142547b30

// @f4 0x142547b40
namespace f4m_142547b40 {
// Returns a fixed byte-sized constant.
unsigned char FUN_142547b40() { return 7; }
}   // namespace f4m_142547b40

// @f4 0x142547b50
namespace f4m_142547b50 {
class MovementHandlerAgentSpeedPassThrough;

// src: RTTI (slot 2 of MovementHandlerAgentSpeedPassThrough's vtable); the function's name is not known. Copies the
// 32-bit value at +0x90 of the context's first record into +0x20 of its second record.
void FUN_142547b50(MovementHandlerAgentSpeedPassThrough* object, char** context)
{
    *reinterpret_cast<unsigned int*>(context[1] + 0x20) = *reinterpret_cast<unsigned int*>(context[0] + 0x90);
}
}   // namespace f4m_142547b50

// @f4 0x142547b70
namespace f4m_142547b70 {
class MovementHandlerAgentSpeedPassThrough;

void FUN_142547b70(MovementHandlerAgentSpeedPassThrough*)
{
}
}   // namespace f4m_142547b70

// @f4 0x142547b80
namespace f4m_142547b80 {
class BSFixedString;

// Name-to-creator map of the movement agent factory manager.
struct MovementAgentCreatorMap
{
    void FUN_140282840(const BSFixedString& name, const void* const& creator);
};

// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>.
struct MovementAgentFactoryManager
{
    const void* const* vtable;         // 00
    MovementAgentCreatorMap creators;  // 08
};

MovementAgentFactoryManager* FUN_140282470();

// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent>, ...> vtable.
extern const void* DAT_1430347f8[];
// AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, ...> vtable.
extern const void* DAT_143034818[];

// Registers the MovementHandlerAgentSpeedPassThrough creator under its name.
const void** AutoRegisterCreator_MovementHandlerAgentSpeedPassThrough(const void** self, const BSFixedString& name)  // src: RTTI
{
    *self = DAT_1430347f8;
    const void* creator = self;
    FUN_140282470()->creators.FUN_140282840(name, creator);
    *self = DAT_143034818;
    return self;
}
}   // namespace f4m_142547b80

// @f4 0x142547bd0
namespace f4m_142547bd0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentSpeedPassThrough;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentSpeedPassThrough, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_142547bd0

// @f4 0x142547c20
namespace f4m_142547c20 {
// Vtables stored into the object during construction.
extern void* DAT_1430347f8;
extern void* DAT_143034838;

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
CreatorObject* FUN_142547c20(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430347f8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143034838;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_142547c20

// @f4 0x142547d00
namespace f4m_142547d00 {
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
//   AutoRegisterCreator<MovementHandlerAgentSpeedPassThrough, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentSpeedPassThrough_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace f4m_142547d00

// @f4 0x142547d50
namespace f4m_142547d50 {
class MovementAgent;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

IBSTCreator<MovementAgent>* FUN_142547d50(IBSTCreator<MovementAgent>* creator, unsigned int flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_142547d50

// @f4 0x142547da0
namespace f4m_142547da0 {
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

	void* FUN_142547da0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142547da0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142547da0

// @f4 0x142547df0
namespace f4m_142547df0 {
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

	void* FUN_142547df0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_142547df0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142547df0

// @f4 0x142547e40
namespace f4m_142547e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424e84c0(void*, int);

void* FUN_142547e40(void* apArg1, int apArg2)
{
    FUN_1424e84c0(apArg1, apArg2);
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
}   // namespace f4m_142547e40

// @f4 0x142547ea0
namespace f4m_142547ea0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6B@
extern const void* const DAT_143034738[];
// src: RTTI vtable ??_7MovementHandlerAgentSpeedPassThrough@@6BIMovementHandlerAgent@@@
extern const void* const DAT_1430347b0[];

// MovementHandlerAgentSpeedPassThrough (src: RTTI), 0x20 bytes
struct MovementHandlerAgentSpeedPassThrough {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementHandlerAgent;
};

// base class constructor
void FUN_1424e8480(MovementHandlerAgentSpeedPassThrough* object);

// src: RTTI (allocates and constructs a MovementHandlerAgentSpeedPassThrough)
MovementHandlerAgentSpeedPassThrough* CreateMovementHandlerAgentSpeedPassThrough()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementHandlerAgentSpeedPassThrough* object = static_cast<MovementHandlerAgentSpeedPassThrough*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementHandlerAgentSpeedPassThrough), 0, false));
    if (object) {
        FUN_1424e8480(object);
        object->vtable = DAT_143034738;
        object->vtableIMovementHandlerAgent = DAT_1430347b0;
        return object;
    }
    return 0;
}
}   // namespace f4m_142547ea0

// @f4 0x142547f10
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142547f10 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_142547f10(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_142547f10
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142547f30
namespace f4m_142547f30 {
extern void* DAT_143034888[];
extern void* DAT_143034900[];
void FUN_1424e8480(void* apThis);

void** FUN_142547f30(void** apThis)
{
	FUN_1424e8480(apThis);
	apThis[0] = DAT_143034888;
	apThis[3] = DAT_143034900;
	return apThis;
}
}   // namespace f4m_142547f30

// @f4 0x142547f70
namespace f4m_142547f70 {
extern int DAT_146594df0;
extern unsigned char DAT_146594de8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03a10();

void* FUN_142547f70()
{
    if ((DAT_146594df0 & 1) == 0)
    {
        DAT_146594df0 = DAT_146594df0 | 1;
        FUN_141b41d40(DAT_146594de8, "Angle Pass Through");
        FUN_142936bcc(FUN_142c03a10);
    }
    return DAT_146594de8;
}
}   // namespace f4m_142547f70

// @f4 0x142547fd0
namespace f4m_142547fd0 {
extern int DAT_146594df0;
extern unsigned char DAT_146594de8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03a10();

void* FUN_142547fd0()
{
    if ((DAT_146594df0 & 1) == 0)
    {
        DAT_146594df0 = DAT_146594df0 | 1;
        FUN_141b41d40(DAT_146594de8, "Angle Pass Through");
        FUN_142936bcc(FUN_142c03a10);
    }
    return DAT_146594de8;
}
}   // namespace f4m_142547fd0
