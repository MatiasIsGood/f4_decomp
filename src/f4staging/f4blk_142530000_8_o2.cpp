// src/f4staging/f4blk_142530000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142538050
namespace f4m_142538050 {
// src: reasoned (a serialisation stream)
class Stream_142538050
{
public:
    virtual void ReadPointer(void* value); // slot 0
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void ReadUInt32(uint32_t* value); // slot 12
    virtual void Unk13();
    virtual void Unk14();
    virtual void ReadFloat(float* value);     // slot 15
};

void FUN_142537250(void* message, Stream_142538050* stream); // loads the base message

// src: RTTI
class MovementMessagePlayIdle
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Load(Stream_142538050* stream); // slot 4

    uint64_t unk08;
    uint8_t  base[0x90];  // 0x10
    void*    idle;        // 0xA0
    float    unkA8;       // 0xA8
    uint32_t unkAC;
    uint32_t unkB0;       // 0xB0
};

// Virtual slot 4: reads the message from the stream.
void MovementMessagePlayIdle::Load(Stream_142538050* stream)
{
    unkB0 = 0;
    stream->ReadUInt32(&unkB0);
    FUN_142537250(base, stream);
    stream->ReadFloat(&unkA8);
    stream->ReadPointer(&idle);
}
}   // namespace f4m_142538050

// @f4 0x1425380b0
namespace f4m_1425380b0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePlayIdle;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage > {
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
class AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_1425380b0

// @f4 0x142538100
namespace f4m_142538100 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessagePlayIdle;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_142538100

// @f4 0x142538150
namespace f4m_142538150 {
extern const uint8_t DAT_143033098;
extern const uint8_t DAT_1430330d8;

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
Factory* FUN_142538150(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143033098;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_1430330d8;
    return factory;
}
}   // namespace f4m_142538150

// @f4 0x142538260
namespace f4m_142538260 {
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

	void* FUN_142538260(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142538260(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538260

// @f4 0x1425382b0
namespace f4m_1425382b0 {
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

	void* FUN_1425382b0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_1425382b0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425382b0

// @f4 0x142538300
namespace f4m_142538300 {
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

	void* FUN_142538300(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142538300(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538300

// @f4 0x142538350
namespace f4m_142538350 {
class MovementMessage;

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
//   BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessagePlayIdle_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_142538350

// @f4 0x1425383a0
namespace f4m_1425383a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x8f];
    unsigned char ma0; // +0xa0
    uint8_t pada1[0x7];
    Object2* ma8; // +0xa8
};

struct Object2
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual int vf3(int);
};

extern int DAT_1438cce00;
extern unsigned char DAT_143033038[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, Object*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);
void* FUN_142536d40(void*);
void* FUN_1425540c0(Object*);

Object* FUN_1425383a0(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->ma8;
    apArg1->m0 = DAT_143033038;
    if (value != 0)
    {
        int result = value->vf3(apArg2);
        if (result == 0)
        {
            value->vf0(1);
        }
    }
    FUN_141b41e60(&apArg1->ma0);
    FUN_142536d40(&apArg1->m10);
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
}   // namespace f4m_1425383a0

// @f4 0x142538450
namespace f4m_142538450 {
struct Result1;

struct Member10_Result1
{
	char data[0x90];
};

struct Membera0_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Result1 k10;
	Membera0_Result1 ka0;
	unsigned __int64 ua8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_143033038[];
void FUN_141b0f450(void*, void*);
void FUN_142536d20(void*);
void FUN_141b41ca0(void*);

Result1* FUN_142538450()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0xb8, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = DAT_143033038;
	FUN_142536d20(&r1->k10);
	FUN_141b41ca0(&r1->ka0);
	r1->ua8 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_142538450

// @f4 0x1425384e0
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425384e0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_1425384e0(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1425384e0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142538500
namespace f4m_142538500 {
extern void* DAT_143033118[];

void** FUN_142538500(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_143033118;
	return apThis;
}
}   // namespace f4m_142538500

// @f4 0x142538520
namespace f4m_142538520 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned char u10;
};

extern void* DAT_143033118[];

Object* FUN_142538520(Object* apThis, unsigned char auiArg1)
{
	apThis->u8 = 0;
	apThis->u10 = (unsigned char)auiArg1;
	apThis->pVtable = DAT_143033118;
	return apThis;
}
}   // namespace f4m_142538520

// @f4 0x142538540
namespace f4m_142538540 {
struct DispatchObject142538540 { const void* dispatch; };
extern const char DAT_143033118[];
void FUN_1425540c0(DispatchObject142538540* self);

void FUN_142538540(DispatchObject142538540* self)
{
    self->dispatch = DAT_143033118;
    FUN_1425540c0(self);
}
}   // namespace f4m_142538540

// @f4 0x142538560
namespace f4m_142538560 {
extern int DAT_146594ac8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_142538560()
{
    if (DAT_146594ac8 == 0)
    {
        FUN_141b10470(&DAT_146594ac8, "MovementMessageSetStaticPath", 0, 0);
    }
    return DAT_146594ac8;
}
}   // namespace f4m_142538560

// @f4 0x1425385a0
namespace f4m_1425385a0 {
extern int DAT_146594ac8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1425385a0()
{
    if (DAT_146594ac8 == 0)
    {
        FUN_141b10470(&DAT_146594ac8, "MovementMessageSetStaticPath", 0, 0);
    }
    return DAT_146594ac8;
}
}   // namespace f4m_1425385a0

// @f4 0x1425385e0
namespace f4m_1425385e0 {
// The first argument: a byte flag sits at offset 0x10.
class FlagHolder
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char flag;
};

// The second argument: a virtual object with the setter in slot 10 (0x50).
class VirtualTarget
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10(unsigned char value);
};

// src: reasoned name (forwards the holder's flag to the target's virtual setter).
void FUN_1425385e0(FlagHolder* self, VirtualTarget* target)
{
    target->Slot10(self->flag);
}
}   // namespace f4m_1425385e0

// @f4 0x142538600
namespace f4m_142538600 {
class MovementMessageSetStaticPath;

struct Receiver_142538600 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Receive(void* path);
};

// src: RTTI (slot 4 of MovementMessageSetStaticPath's vtable); the function's name is not known. Hands the message's
// path (at +0x10) to the receiver it is given (the receiver's eleventh virtual function).
void FUN_142538600(MovementMessageSetStaticPath* object, Receiver_142538600* receiver)
{
    receiver->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace f4m_142538600

// @f4 0x142538620
namespace f4m_142538620 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageSetStaticPath;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage > {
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
class AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_142538620

// @f4 0x142538670
namespace f4m_142538670 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageSetStaticPath;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_142538670

// @f4 0x1425386c0
namespace f4m_1425386c0 {
extern const uint8_t DAT_143033178;
extern const uint8_t DAT_1430331b8;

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
Factory* FUN_1425386c0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_143033178;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_1430331b8;
    return factory;
}
}   // namespace f4m_1425386c0

// @f4 0x1425387d0
namespace f4m_1425387d0 {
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

	void* FUN_1425387d0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_1425387d0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425387d0

// @f4 0x142538820
namespace f4m_142538820 {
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

	void* FUN_142538820(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142538820(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538820

// @f4 0x142538870
namespace f4m_142538870 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

class MovementMessage;

// Creator interface for objects of type T.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Auto-registered creator of a movement message type.
class MovementMessageCreator : public IBSTCreator<MovementMessage>
{
public:
    MovementMessageCreator* FUN_142538870(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
MovementMessageCreator* MovementMessageCreator::FUN_142538870(uint32_t flags)
{
    this->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_142538870

// @f4 0x1425388c0
namespace f4m_1425388c0 {
class MovementMessage;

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
//   BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageSetStaticPath_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1425388c0

// @f4 0x142538910
namespace f4m_142538910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1425540c0(void* object);

// src: RTTI (MovementMessageSetStaticPath, vtable slot 0 is its scalar deleting destructor)
class MovementMessageSetStaticPath
{
public:
	virtual ~MovementMessageSetStaticPath() { FUN_1425540c0(this); }

	void* FUN_142538910(unsigned int flags);
};

void* MovementMessageSetStaticPath::FUN_142538910(unsigned int flags)
{
	this->MovementMessageSetStaticPath::~MovementMessageSetStaticPath();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538910

// @f4 0x142538970
namespace f4m_142538970 {
struct MovementMessageSetStaticPath {
    void* vtable;
    uint32_t field08;
    uint8_t pad0C[12];
};

extern uint8_t DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern char DAT_143033118;

void FUN_141b0f450(void* heap, int32_t* guard);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

MovementMessageSetStaticPath* FUN_142538970()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    MovementMessageSetStaticPath* message =
        (MovementMessageSetStaticPath*)FUN_141b0efd0(&DAT_1438cc980, 0x18, 0, 0);
    if (message != nullptr) {
        message->field08 = 0;
        message->vtable = &DAT_143033118;
        return message;
    }
    return nullptr;
}
}   // namespace f4m_142538970

// @f4 0x1425389d0
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425389d0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_1425389d0(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1425389d0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x1425389f0
namespace f4m_1425389f0 {
// src: RTTI (MovementMessage subclasses; the word at +08 is a reference count)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;   // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

// src: RTTI
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// src: RTTI
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction();
};

// src: RTTI
class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    MovementMessageJump();
    explicit MovementMessageJump(float height);

    float height;   // 18
};

MovementMessageJump::MovementMessageJump() : height(0)
{
}
}   // namespace f4m_1425389f0

// @f4 0x142538a20
namespace f4m_142538a20 {
// src: RTTI (MovementMessage subclasses; the word at +08 is a reference count)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;   // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

// src: RTTI
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// src: RTTI
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction();
};

// src: RTTI
class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    MovementMessageJump();
    explicit MovementMessageJump(float height);

    float height;   // 18
};

MovementMessageJump::MovementMessageJump(float height) : height(height)
{
}
}   // namespace f4m_142538a20

// @f4 0x142538a50
namespace f4m_142538a50 {
// src: RTTI. MovementMessageJump is a MovementMessage with an IPathFollowerAction
// base; the constructor stores the movement message vftables and the jump's float
// and byte parameters. The plain-data Base sets the shared field8 first; the
// vtable class (MovementMessage) then gets its vptr, and the derived constructor
// layers the second base and the jump fields on top.
//   ??_7MovementMessageJump@@6BMovementMessage@@@  (MovementMessage base vftable)
//   ??_7MovementMessageJump@@6BIPathFollowerAction@@@  (IPathFollowerAction base vftable)
class Base
{
public:
    int field8;  // 0x08
    Base()
    {
        field8 = 0;
    }
};

class MovementMessage : public Base
{
public:
    int pad0C;  // 0x0C
    virtual void Placeholder();
    MovementMessage();
};

MovementMessage::MovementMessage() : Base()
{
}

class IPathFollowerAction
{
public:
    virtual void Placeholder();
};

class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    float jumpHeight;      // 0x18
    unsigned char flags;   // 0x1C

    MovementMessageJump(float jumpHeight, unsigned char flags);
};

MovementMessageJump::MovementMessageJump(float jumpHeight, unsigned char flags)
    : MovementMessage()
{
    this->jumpHeight = jumpHeight;
    this->flags = flags;
}
}   // namespace f4m_142538a50

// @f4 0x142538a80
namespace f4m_142538a80 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};
extern void* DAT_143033218[];
extern void* DAT_143033258[];
void FUN_142503aa0(void* apThis);
void FUN_1425540c0(Object* apThis);

void FUN_142538a80(Object* apThis)
{
	apThis->pVtable = DAT_143033218;
	apThis->pVtable10 = DAT_143033258;
	FUN_142503aa0(&apThis->pVtable10);
	FUN_1425540c0(apThis);
}
}   // namespace f4m_142538a80

// @f4 0x142538ac0
namespace f4m_142538ac0 {
extern uint32_t DAT_146594af0;
extern uint32_t DAT_146594af4;

uint32_t FUN_141b10470(uint32_t* id, const char* name, uint32_t flags, void* context);

uint32_t FUN_142538ac0()
{
    uint32_t initializationFlags = DAT_146594af4;
    if ((initializationFlags & 1) == 0)
    {
        DAT_146594af4 = initializationFlags | 1;
        DAT_146594af0 = FUN_141b10470(&DAT_146594af0, "MovementMessageJump", 0, 0);
        return DAT_146594af0;
    }
    return DAT_146594af0;
}
}   // namespace f4m_142538ac0

// @f4 0x142538b10
namespace f4m_142538b10 {
extern uint32_t DAT_146594af0;
extern uint32_t DAT_146594af4;

uint32_t FUN_141b10470(void*, const char*, int, int);

uint32_t FUN_142538b10()
{
    if ((DAT_146594af4 & 1) == 0) {
        DAT_146594af4 |= 1;
        DAT_146594af0 = FUN_141b10470(&DAT_146594af0, "MovementMessageJump", 0, 0);
    }
    return DAT_146594af0;
}
}   // namespace f4m_142538b10

// @f4 0x142538b60
namespace f4m_142538b60 {
// Virtual interface so Slot1 sits at vtable+8 and Slot10 at +0x50 (Q5 flagged).
class V142538b60 {
public:
    virtual void Slot0();
    virtual void Slot1(float);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10(uint32_t);
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls142538b60 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float f18;
    uint8_t f1c;

    void FUN_142538b60(V142538b60* p2);
};

void Cls142538b60::FUN_142538b60(V142538b60* p2)
{
    p2->Slot1(f18);
    p2->Slot10((uint32_t)f1c);
}
}   // namespace f4m_142538b60

// @f4 0x142538ba0
namespace f4m_142538ba0 {
// The object whose virtual slots are driven here.  src: reasoned name
struct Target {
    virtual void s0();
    virtual void s1(void* data);
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10(void* data);   // +0x50
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual uint32_t s19();         // +0x98
};

// The owner whose two state blocks are registered.  src: reasoned name
struct Owner {
    char pad00[0x18];
    char state18;      // +0x18
    char pad19[3];
    char state1c;      // +0x1c
};

// Registers the owner's state blocks with the target.  src: reasoned name
void FUN_142538ba0(Owner* self, Target* target)
{
    target->s1((char*)self + 0x18);

    if (target->s19() >= 0x13)
        target->s10((char*)self + 0x1c);
}
}   // namespace f4m_142538ba0

// @f4 0x142538bf0
namespace f4m_142538bf0 {
struct Obj {
    char m_pad[1];
};
Obj* FUN_142538bf0(Obj* self) { return self ? (Obj*)((char*)self + 0x10) : 0; }
}   // namespace f4m_142538bf0

// @f4 0x142538c10
namespace f4m_142538c10 {
// The object reached through the message's path data; its second virtual
// returns the current float value.  src: reasoned name
struct IMovementValue {
    virtual void Unused0();
    virtual float GetValue();        // slot 1, offset 0x08
};

// The holder at message+0x20, with the value source at +0x100.
// src: reasoned name
struct MovementPathData {
    unsigned char pad00[0x100];
    IMovementValue* source;          // 0x100
};

// The message object this virtual is called on.  src: reasoned name
struct MovementMessageJumpData {
    unsigned char pad00[0x20];
    MovementPathData* pathData;      // 0x20
    void* field28;                   // 0x28
    void* actor;                     // 0x30
};

extern "C" float FUN_1424cbc30(void* apActor, float aValue);

// Returns the jump's current value through the result pointer.
// src: reasoned name (MovementMessageJump virtual, vtable slot 10)
bool FUN_142538c10(void* self, MovementMessageJumpData* msg, float* result)
{
    (void)self;

    IMovementValue* valueSource = *(IMovementValue**)((char*)msg->pathData + 0x100);
    float value = valueSource->GetValue();
    *result = FUN_1424cbc30(msg->actor, value);
    return true;
}
}   // namespace f4m_142538c10

// @f4 0x142538dc0
namespace f4m_142538dc0 {
// BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, BSTSingletonImplicit>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage,64> >  // src: PDB 1.10.155
struct Creator
{
    const void* vftable;     // +0
};

extern const unsigned char DAT_1430332a0[];  // AutoRegisterFactory vftable  // src: PDB 1.10.155
extern const unsigned char DAT_1430332c0[];  // AutoRegisterCreator vftable  // src: PDB 1.10.155

extern "C" FactoryManager* FUN_140f2f870();  // QInstance  // src: PDB 1.10.155
extern "C" void FUN_140f3bc90(void* table, unsigned int* id, Creator** outCreator);  // SetAtImpl  // src: PDB 1.10.155

// AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator  // src: PDB 1.10.155
Creator* FUN_142538dc0(Creator* thisObj, unsigned int* arIdentifier)
{
    thisObj->vftable = DAT_1430332a0;
    Creator* registeredCreator = thisObj;
    FactoryManager* instance = FUN_140f2f870();
    FUN_140f3bc90(&instance->factories, arIdentifier, &registeredCreator);
    thisObj->vftable = DAT_1430332c0;
    return thisObj;
}
}   // namespace f4m_142538dc0

// @f4 0x142538e10
namespace f4m_142538e10 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageJump;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    FUN_140f2f870()->creators.FUN_140f3bc90(key, creator);
}
}   // namespace f4m_142538e10

// @f4 0x142538e60
namespace f4m_142538e60 {
extern const uint8_t DAT_1430332a0;
extern const uint8_t DAT_1430332e0;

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
Factory* FUN_142538e60(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_1430332a0;
    FactoryManager* manager = &FUN_140f2f870()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140f3b270(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_140f3ba80(manager);
    }
    factory->vtable = &DAT_1430332e0;
    return factory;
}
}   // namespace f4m_142538e60

// @f4 0x142538f80
namespace f4m_142538f80 {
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

	void* FUN_142538f80(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142538f80(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538f80

// @f4 0x142538fd0
namespace f4m_142538fd0 {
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

	void* FUN_142538fd0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142538fd0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538fd0
