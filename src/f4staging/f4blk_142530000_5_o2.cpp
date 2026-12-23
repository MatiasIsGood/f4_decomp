// src/f4staging/f4blk_142530000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x142535140
namespace f4m_142535140 {
// src: REASONED copies the selected field to the output and reports success.
bool CopyDwordAt48ToOutput0(const void*, const uint32_t* fields, uint32_t* output) {
    output[0] = fields[18];
    return true;
}
}   // namespace f4m_142535140

// @f4 0x142535150
namespace f4m_142535150 {
struct Counted_142535150 {
    void* vtable;
    volatile long refCount;
};

// Copies a reference-counted pointer into the target and adds a reference to the object it points to; returns the target.
Counted_142535150** FUN_142535150(Counted_142535150** target, Counted_142535150* const* source)
{
    *target = *source;
    if (*source) {
        _InterlockedIncrement(&(*source)->refCount);
    }
    return target;
}
}   // namespace f4m_142535150

// @f4 0x142535170
namespace f4m_142535170 {
class MovementMessage;
class MovementMessageActivateDoor;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The key-to-creator map; its layout is not known yet.
struct CreatorMap_142535170
{
    uint64_t unk00;
};

// src: RTTI
template <class Base, uint32_t Size>
class BSTSmartPointerPathingFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_142535170 creators; // 0x08
};

typedef BSTSmartPointerPathingFactoryManager<MovementMessage, 64> MessageFactory_142535170;

MessageFactory_142535170* FUN_140f2f870(); // the movement message factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given key.
    AutoRegisterFactory(const BSFixedString& key)
    {
        AutoRegisterFactory* self = this;
        FUN_140f3bc90(&FUN_140f2f870()->creators, key, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, MessageFactory_142535170> DoorRegisterFactory_142535170;

void FUN_140f3bc90(CreatorMap_142535170* creators, const BSFixedString& key, DoorRegisterFactory_142535170** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public DoorRegisterFactory_142535170
{
public:
    AutoRegisterCreator(const BSFixedString& key);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the activate-door message creator.
template <>
AutoRegisterCreator<MovementMessageActivateDoor, MessageFactory_142535170>::AutoRegisterCreator(const BSFixedString& key) :
    DoorRegisterFactory_142535170(key)
{
}
}   // namespace f4m_142535170

// @f4 0x1425351c0
namespace f4m_1425351c0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActivateDoor;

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
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_1425351c0

// @f4 0x142535210
namespace f4m_142535210 {
extern const uint8_t DAT_143032cb0;
extern const uint8_t DAT_143032cf0;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_142535210(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143032cb0;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_143032cf0;
    return factory;
}
}   // namespace f4m_142535210

// @f4 0x142535380
namespace f4m_142535380 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142535380(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142535380(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535380

// @f4 0x1425353d0
namespace f4m_1425353d0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1425353d0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_1425353d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425353d0

// @f4 0x142535420
namespace f4m_142535420 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142535420(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142535420(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535420

// @f4 0x142535470
namespace f4m_142535470 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d484d8[];

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);

struct ActivateDoorMessageCreator
{
    const void* dispatch;

    ActivateDoorMessageCreator* FUN_142535470(uint32_t deleteFlags);
};

ActivateDoorMessageCreator* ActivateDoorMessageCreator::FUN_142535470(uint32_t deleteFlags)
{
    dispatch = DAT_142d484d8;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_142535470

// @f4 0x1425354c0
namespace f4m_1425354c0 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void FUN_141b0f2e0(void*,bool);};extern Allocator DAT_1438cc980;
extern void* DAT_143032c28[];extern void* DAT_143032c68[];extern void* DAT_143032ba8[];
struct Ref{virtual void DeleteThis(unsigned);long count;};
struct Part{void* vtable;void FUN_142503aa0();};
struct Object{void* vtable;void* field08;Ref* ref;Part part;void FUN_1425540c0();Object* FUN_1425354c0(unsigned);};
Object* Object::FUN_1425354c0(unsigned flags){vtable=DAT_143032c28;part.vtable=DAT_143032c68;part.FUN_142503aa0();Ref* p=ref;vtable=DAT_143032ba8;if(p && !_InterlockedDecrement(&p->count))p->DeleteThis(1);FUN_1425540c0();if(flags&1){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);DAT_1438cc980.FUN_141b0f2e0(this,false);}return this;}
}   // namespace f4m_1425354c0

// @f4 0x142535560
namespace f4m_142535560 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_143032ba8[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_1425540c0(void*);

void* FUN_142535560(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_143032ba8;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_1425540c0(apArg1);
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
}   // namespace f4m_142535560

// @f4 0x1425355e0
namespace f4m_1425355e0 {
extern "C" void FUN_1425540c0(void* self);
extern "C" void FUN_141b0f450(void* lock, void* flag);
extern "C" void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

// The movement message vtable.
// src: RTTI (?7MovementMessageDoor)
extern "C" void* DAT_143032ba8[];
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// A reference counted object whose DeleteThis is the first virtual.
// src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);  // slot 0
    volatile long refCount;                   // +0x08
};

// The movement message door object.
// src: reasoned name
struct MovementMessageDoor {
    void* vtable;            // +0x00
    char pad8[8];
    RefCounted* payload;     // +0x10
};

// Destroys the door message, releasing its payload and freeing the memory.
// src: reasoned name
void* DeleteMovementMessageDoor(MovementMessageDoor* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = DAT_143032ba8;
    RefCounted* payload = self->payload;
    if (payload != NULL) {
        if (_InterlockedDecrement(&payload->refCount) == 0)
            payload->DeleteThis(1);
    }
    FUN_1425540c0(self);
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_1425355e0

// @f4 0x142535670
namespace f4m_142535670 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct Header_142535670
{
    Header_142535670() throw() : unk08(0) {}
    uint32_t unk08;
};

struct Tail_142535670
{
    Tail_142535670() throw() : unk10(0) {}
    uint64_t unk10;
};

class __declspec(novtable) MovementMessage : public Header_142535670
{
public:
    virtual void v0() {}
};

class __declspec(novtable) MovementMessageDoor : public MovementMessage
{
public:
    MovementMessageDoor() throw() : unk10(0) {}
    virtual void v1() {}
    uint64_t unk10;
};

class __declspec(novtable) IPathFollowerAction
{
public:
    virtual void a0() {}
};

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
    MovementMessageActivateDoor() throw() {}
    virtual void v0() {}
    virtual void v1() {}
    virtual void a0() {}
};

class Creator_142535670
{
public:
    MovementMessage* FUN_142535670();
};

MovementMessage* Creator_142535670::FUN_142535670()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x20, 0, false);
    MovementMessageActivateDoor* object = memory ? new (memory) MovementMessageActivateDoor() : 0;
    return object;
}
}   // namespace f4m_142535670

// @f4 0x1425356e0
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425356e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_1425356e0(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1425356e0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142535700
namespace f4m_142535700 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_142535700(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace f4m_142535700

// @f4 0x142535720
namespace f4m_142535720 {
// src: PC_PDB_2019 0x142535720

// Stand-in for the base class (not in include/).
class MovementMessage {
public:
    MovementMessage() { m_field08 = 0; }

    int m_field08;
    int m_pad0C;
};

// Location is a BSPathingLocation member at +0x10 (its constructor is FUN_142488da0).
void FUN_142488da0(void *self);

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class MovementMessageWarpToLocation : public MovementMessage {
public:
    MovementMessageWarpToLocation();
    virtual void Unk0() {}

    unsigned char Location[0x30];
    float EulerAngles[3];
};

MovementMessageWarpToLocation::MovementMessageWarpToLocation()
{
    FUN_142488da0(Location);
    EulerAngles[0] = DAT_145c08da0;
    EulerAngles[1] = DAT_145c08da4;
    EulerAngles[2] = DAT_145c08da8;
}
}   // namespace f4m_142535720

// @f4 0x142535780
namespace f4m_142535780 {
struct Header_142535780
{
    Header_142535780() throw() : unk08(0) {}
    uint32_t unk08;
    uint32_t pad0c;
};

class Member_FUN_142488de0
{
public:
    Member_FUN_142488de0() throw();
    char pad[0x30];
};

struct Vec3_142535780 { float x, y, z; };

// src: RTTI (class name)
class MovementMessageWarpToLocation : public Header_142535780
{
public:
    MovementMessageWarpToLocation(void* unused, const Vec3_142535780* pos) throw();
    virtual void v0();

    Member_FUN_142488de0 member;    // 0x10
    float x;                        // 0x40
    float y;
    float z;
};

MovementMessageWarpToLocation::MovementMessageWarpToLocation(void* unused, const Vec3_142535780* pos) throw()
{
    x = pos->x;
    y = pos->y;
    z = pos->z;
}
}   // namespace f4m_142535780

// @f4 0x1425357d0
namespace f4m_1425357d0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_143032d58[];
void FUN_1424891c0(void* apThis);
void FUN_1425540c0(Object* apThis);

void FUN_1425357d0(Object* apThis)
{
	apThis->pVtable = DAT_143032d58;
	FUN_1424891c0(&apThis->k10);
	FUN_1425540c0(apThis);
}
}   // namespace f4m_1425357d0

// @f4 0x142535800
namespace f4m_142535800 {
extern uint32_t DAT_146594a78;
void FUN_141b10470(uint32_t* typeId, const char* name, uint32_t flags, uint32_t version);

uint32_t FUN_142535800()
{
    uint32_t typeId = DAT_146594a78;
    if (typeId == 0) {
        FUN_141b10470(&DAT_146594a78, "MovementMessageWarpToLocation", 0, 0);
        typeId = DAT_146594a78;
    }
    return typeId;
}
}   // namespace f4m_142535800

// @f4 0x142535840
namespace f4m_142535840 {
extern int DAT_146594a78;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142535840()
{
    if (DAT_146594a78 == 0)
    {
        FUN_141b10470(&DAT_146594a78, "MovementMessageWarpToLocation", 0, 0);
    }
    return DAT_146594a78;
}
}   // namespace f4m_142535840

// @f4 0x142535880
namespace f4m_142535880 {
uint64_t FUN_14248b260(uint64_t);
class DispatchInterface142535880_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142535880_32 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};
class DispatchInterface142535880_4a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(float) = 0;
};

uint64_t FUN_142535880(uint64_t arg1, uint64_t arg2)
{
    FUN_14248b260((arg1 + 16));
    const float value3 = *reinterpret_cast<const float*>(arg1 + 0x40);
    reinterpret_cast<DispatchInterface142535880_24*>(arg2)->Invoke(value3);
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x44);
    reinterpret_cast<DispatchInterface142535880_32*>(arg2)->Invoke(value6);
    const float value9 = *reinterpret_cast<const float*>(arg1 + 0x48);
    return reinterpret_cast<DispatchInterface142535880_4a*>(arg2)->Invoke(value9);
}
}   // namespace f4m_142535880

// @f4 0x1425358e0
namespace f4m_1425358e0 {
uint64_t FUN_14248b130(uint64_t);
class DispatchInterface1425358e0_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425358e0_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1425358e0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_1425358e0(uint64_t arg1, uint64_t arg2)
{
    FUN_14248b130((arg1 + 16));
    reinterpret_cast<DispatchInterface1425358e0_23*>(arg2)->Invoke(arg1 + 0x40);
    reinterpret_cast<DispatchInterface1425358e0_30*>(arg2)->Invoke(arg1 + 0x44);
    return reinterpret_cast<DispatchInterface1425358e0_47*>(arg2)->Invoke(arg1 + 0x48);
}
}   // namespace f4m_1425358e0

// @f4 0x142535940
namespace f4m_142535940 {
class MovementMessageWarpToLocation;

void FUN_142535940(MovementMessageWarpToLocation*)
{
}
}   // namespace f4m_142535940

// @f4 0x142535950
namespace f4m_142535950 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageWarpToLocation;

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
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_142535950

// @f4 0x1425359a0
namespace f4m_1425359a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageWarpToLocation;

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
    bool FUN_140f3bc90(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f870();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_1425359a0

// @f4 0x1425359f0
namespace f4m_1425359f0 {
extern const uint8_t DAT_143032db8;
extern const uint8_t DAT_143032df8;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* FUN_140f2f870();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140f3b270(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_140f3ba80(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_1425359f0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143032db8;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_143032df8;
    return factory;
}
}   // namespace f4m_1425359f0

// @f4 0x142535b00
namespace f4m_142535b00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142535b00(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142535b00(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535b00

// @f4 0x142535b50
namespace f4m_142535b50 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142535b50(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142535b50(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535b50

// @f4 0x142535ba0
namespace f4m_142535ba0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142535ba0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142535ba0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535ba0

// @f4 0x142535bf0
namespace f4m_142535bf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142535bf0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142535bf0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142535bf0

// @f4 0x142535c40
namespace f4m_142535c40 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_143032d58[];
void FUN_1424891c0(void* ptr);
void FUN_1425540c0(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142535c40(void** self, uint32_t flags) {
    self[0] = DAT_143032d58;
    FUN_1424891c0(reinterpret_cast<uint8_t*>(self) + 16);
    FUN_1425540c0(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142535c40

// @f4 0x142535cb0
namespace f4m_142535cb0 {
struct MsgWarp {
    void* vtable;
    uint32_t a;
    uint8_t pad_c[4];
    uint8_t sub[0x30];
    float x;
    float y;
    float z;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_143032d58[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_142488da0(void*);
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, size_t, int, bool);

void* FUN_142535cb0()
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    MsgWarp* obj = (MsgWarp*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    if (obj)
    {
        obj->a = 0;
        ((void**)obj)[0] = (void*)DAT_143032d58;
        FUN_142488da0(obj->sub);
        obj->x = DAT_145c08da0;
        obj->y = DAT_145c08da4;
        obj->z = DAT_145c08da8;
        return obj;
    }
    return obj;
}
}   // namespace f4m_142535cb0

// @f4 0x142535d40
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_142535d40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_142535d40(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_142535d40
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142535d60
namespace f4m_142535d60 {
extern "C" void FUN_141b10d00(BSTArrayBase*);
extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator*);

class MovementMessageWarpToLocation;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};
 
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple();
    ~MovementMessageWarpToMultiple();

private:
    BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> LocationsA;
};

// src: PC_PDB_2019 0x142535d60
MovementMessageWarpToMultiple::MovementMessageWarpToMultiple() {}
}   // namespace f4m_142535d60

// @f4 0x142535db0
namespace f4m_142535db0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* DAT_143032e38[];
void FUN_142536240(void* apThis);
void FUN_1425540c0(Object* apThis);

void FUN_142535db0(Object* apThis)
{
	apThis->pVtable = DAT_143032e38;
	FUN_142536240(&apThis->k10);
	FUN_1425540c0(apThis);
}
}   // namespace f4m_142535db0

// @f4 0x142535de0
namespace f4m_142535de0 {
extern int DAT_146594a88;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142535de0()
{
    if (DAT_146594a88 == 0)
    {
        FUN_141b10470(&DAT_146594a88, "MovementMessageWarpToMultiple", 0, 0);
    }
    return DAT_146594a88;
}
}   // namespace f4m_142535de0

// @f4 0x142535e20
namespace f4m_142535e20 {
extern int DAT_146594a88;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142535e20()
{
    if (DAT_146594a88 == 0)
    {
        FUN_141b10470(&DAT_146594a88, "MovementMessageWarpToMultiple", 0, 0);
    }
    return DAT_146594a88;
}
}   // namespace f4m_142535e20

// @f4 0x142535e70
namespace f4m_142535e70 {
// src: RTTI (MovementMessageWarpToMultiple, virtual slot 3) and a reasoned name: writes the number of warp targets to
// the stream, then lets each 0x50-byte target write itself through the same slot.

class MessageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

class WarpTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    char unk08[0x50 - 0x08];
};

// src: RTTI (MovementMessage)
class MovementMessage
{
public:
    virtual ~MovementMessage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    void* unk08;   // 08
};

// src: RTTI (MovementMessageWarpToMultiple)
class MovementMessageWarpToMultiple : public MovementMessage
{
public:
    void Write(MessageStream& stream);

    BSTArrayHeapAllocator targets;   // 10: WarpTarget block
    BSTArrayBase targetCount;        // 20
};

void MovementMessageWarpToMultiple::Write(MessageStream& stream)
{
    uint32_t count = targetCount.size;
    stream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        WarpTarget& target = ((WarpTarget*)targets.data)[i];
        target.Write(stream);
    }
}
}   // namespace f4m_142535e70

// @f4 0x142535ee0
namespace f4m_142535ee0 {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void FUN_142536660(unsigned __int64, void*);
void FUN_142535ee0(Obj* self, unsigned __int64 a) { FUN_142536660(a, self->m_arr); }
}   // namespace f4m_142535ee0

// @f4 0x142535f00
namespace f4m_142535f00 {
class MovementMessageWarpToMultiple;

void FUN_142535f00(MovementMessageWarpToMultiple*)
{
}
}   // namespace f4m_142535f00

// @f4 0x142535f10
namespace f4m_142535f10 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall FUN_142535780(void* a1, void* a2, void* a3);

struct Functor_142535f10 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall FUN_142535f10(void* pThis, void* a2, void* a3) {
    Functor_142535f10 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = FUN_141b10d80(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x50);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != static_cast<uint32_t>(-1)) {
        uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x50;
        if (elem) {
            FUN_142535780(elem, a2, a3);
        }
    }
    return idx;
}
}   // namespace f4m_142535f10

// @f4 0x142535fa0
namespace f4m_142535fa0 {
void FUN_142535780(void* entry, void* arg1, void* arg2);

struct Entry50_142535fa0
{
    uint8_t unk00[0x50];
};

struct Owner50_142535fa0
{
    Entry50_142535fa0* entries;
};

void FUN_142535fa0(Owner50_142535fa0* owner, uint32_t index, uint32_t count, void* arg1, void* arg2)
{
    Entry50_142535fa0* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry)
            FUN_142535780(entry, arg1, arg2);
        ++entry;
    }
}
}   // namespace f4m_142535fa0
