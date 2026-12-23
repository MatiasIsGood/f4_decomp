// src/f4staging/f4blk_142530000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14253f100
namespace f4m_14253f100 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
};
extern void* DAT_143033a18[];
void FUN_1424fee40(Object* apThis);
extern void* DAT_143033a98[];

Object* FUN_14253f100(Object* apThis)
{
	FUN_1424fee40(apThis);
	apThis->pVtable = DAT_143033a18;
	apThis->pVtable18 = DAT_143033a98;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_14253f100

// @f4 0x14253f140
namespace f4m_14253f140 {
extern "C" void FUN_14249c4f0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" void FUN_1424fee80(void* self);
extern "C" void* DAT_143033a18;
extern "C" void* DAT_143033a98;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14253f140 {
    void* vtbl0;
    uint8_t unk08[0x10];
    void* vtbl18;
    uint8_t unk20[8];
    void* unk28;
    void* unk30;
};

struct RefCounted_14253f140 {
    volatile long refCount;
};

struct RefCounted2_14253f140 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14253f140(Cls_14253f140* self)
{
    void* rdi = self->unk30;
    self->vtbl0 = &DAT_143033a18;
    self->vtbl18 = &DAT_143033a98;
    if (rdi != nullptr) {
        RefCounted_14253f140* rc = static_cast<RefCounted_14253f140*>(rdi);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_14249c4f0(rdi);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
        }
    }
    void* p = self->unk28;
    if (p != nullptr) {
        RefCounted2_14253f140* rc2 = static_cast<RefCounted2_14253f140*>(p);
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
        }
    }
    FUN_1424fee80(self);
}
}   // namespace f4m_14253f140

// @f4 0x14253f1f0
namespace f4m_14253f1f0 {
class MovementPathManagerAgentLoadedAreaMonitor;

struct Source_14253f1f0 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerAgentLoadedAreaMonitor's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x20.
void FUN_14253f1f0(MovementPathManagerAgentLoadedAreaMonitor* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x20) = (*reinterpret_cast<Source_14253f1f0**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_14253f1f0

// @f4 0x14253f220
namespace f4m_14253f220 {
extern int DAT_146594cb0;
extern unsigned char DAT_146594ca8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03430();

void* FUN_14253f220()
{
    if ((DAT_146594cb0 & 1) == 0)
    {
        DAT_146594cb0 = DAT_146594cb0 | 1;
        FUN_141b41d40(DAT_146594ca8, "Loaded Area Monitor");
        FUN_142936bcc(FUN_142c03430);
    }
    return DAT_146594ca8;
}
}   // namespace f4m_14253f220

// @f4 0x14253f280
namespace f4m_14253f280 {
extern int DAT_146594cb0;
extern unsigned char DAT_146594ca8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03430();

void* FUN_14253f280()
{
    if ((DAT_146594cb0 & 1) == 0)
    {
        DAT_146594cb0 = DAT_146594cb0 | 1;
        FUN_141b41d40(DAT_146594ca8, "Loaded Area Monitor");
        FUN_142936bcc(FUN_142c03430);
    }
    return DAT_146594ca8;
}
}   // namespace f4m_14253f280

// @f4 0x14253f2e0
namespace f4m_14253f2e0 {
// Virtual slot 2: the loaded-area monitor's stage index.
unsigned char FUN_14253f2e0()
{
    return 0x11;
}
}   // namespace f4m_14253f2e0

// @f4 0x14253f2f0
namespace f4m_14253f2f0 {
// Returns a small constant stage index.
unsigned char FUN_14253f2f0()
{
    return 0x11;
}
}   // namespace f4m_14253f2f0

// @f4 0x14253f300
namespace f4m_14253f300 {
extern "C" void FUN_14000d7d0(void* self, void* ptr);

struct RefCounted_14253f300 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Cls_14253f300 {
    uint8_t unk00[0x10];
    RefCounted_14253f300* ptr10;
    uint8_t unk18[0x8];
};

extern "C" void FUN_14253f300(Cls_14253f300* self, RefCounted_14253f300** src, void* arg)
{
    RefCounted_14253f300* incoming = *src;
    RefCounted_14253f300* current = self->ptr10;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        self->ptr10 = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release(1);
            }
        }
    }
    FUN_14000d7d0(&self->unk18, arg);
}
}   // namespace f4m_14253f300

// @f4 0x14253f6b0
namespace f4m_14253f6b0 {
struct Object;
class Type1_10;
struct Type2_18;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Type2_18* p18;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type2_18
{
	volatile long u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_14249c4f0(Type2_18*);
void FUN_141b0f450(void*, void*);

void FUN_14253f6b0(Object* apThis)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	apThis->p10 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	Type2_18* v1 = apThis->p18;
	if (v1)
	{
	apThis->p18 = 0;
	if (!_InterlockedDecrement(&v1->u0))
	{
	FUN_14249c4f0(v1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(v1, false);
	}
	}
}
}   // namespace f4m_14253f6b0

// @f4 0x14253f750
namespace f4m_14253f750 {
// Saves or loads the monitor's two stored values through the stream (virtual function slot 11).

class SaveStream
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Serialize12(void* a_value);
	virtual void Serialize13(void* a_value);
};

class MovementPathManagerAgentLoadedAreaMonitor  // src: RTTI
{
public:
	void FUN_14253f750(SaveStream* a_stream);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
};

void MovementPathManagerAgentLoadedAreaMonitor::FUN_14253f750(SaveStream* a_stream)
{
	a_stream->Serialize12(&unk28);
	a_stream->Serialize13(&unk30);
}
}   // namespace f4m_14253f750

// @f4 0x14253f790
namespace f4m_14253f790 {
// A pathing stream (load); slot 13 reads a float, slot 14 reads a value, slot 19 is the stream version.
struct PathingStream14253f790 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void ReadFloat(float* value);       // 13
    virtual void ReadValue(void* value);        // 14
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual uint32_t GetVersion();              // 19
};

// Stand-in for MovementPathManagerAgentLoadedAreaMonitor.
struct LoadedAreaMonitor14253f790 {
    char pad00[0x28];
    float radius;     // 28
    char pad2c[4];
    char area[8];     // 30

    void FUN_14253f790(PathingStream14253f790* stream);
};

// src: RTTI - MovementPathManagerAgentLoadedAreaMonitor, virtual function slot 12: load (the radius exists from
// stream version 11).
void LoadedAreaMonitor14253f790::FUN_14253f790(PathingStream14253f790* stream)
{
    if (stream->GetVersion() >= 11)
    {
        stream->ReadFloat(&radius);
    }
    stream->ReadValue(area);
}
}   // namespace f4m_14253f790

// @f4 0x14253f7e0
namespace f4m_14253f7e0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentLoadedAreaMonitor;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent > {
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
class AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14253f7e0

// @f4 0x14253f830
namespace f4m_14253f830 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentLoadedAreaMonitor;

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
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    FUN_140282470()->creators.FUN_140282840(key, creator);
}
}   // namespace f4m_14253f830

// @f4 0x14253f880
namespace f4m_14253f880 {
// Vtables stored into the object during construction.
extern void* DAT_143033af8;
extern void* DAT_143033b38;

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
CreatorObject* FUN_14253f880(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_143033af8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140282470(object);
    FUN_140282840(&base->field_08, manager, &self);
    object->vtable = &DAT_143033b38;
    FUN_1424e6dc0(flag, manager);
    return object;
}
}   // namespace f4m_14253f880

// @f4 0x14253f950
namespace f4m_14253f950 {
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
//   AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPathManagerAgentLoadedAreaMonitor_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace f4m_14253f950

// @f4 0x14253f9a0
namespace f4m_14253f9a0 {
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

	void* FUN_14253f9a0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14253f9a0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253f9a0

// @f4 0x14253f9f0
namespace f4m_14253f9f0 {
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

	void* FUN_14253f9f0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::FUN_14253f9f0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14253f9f0

// @f4 0x14253fa40
namespace f4m_14253fa40 {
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
//   BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPathManagerAgentLoadedAreaMonitor_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_14253fa40

// @f4 0x14253fa90
namespace f4m_14253fa90 {
struct MemoryManager14253fa90;
struct LoadedAreaMonitor14253fa90;

extern MemoryManager14253fa90 DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_14253f140(LoadedAreaMonitor14253fa90* monitor);
void FUN_141b0f450(MemoryManager14253fa90* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager14253fa90* manager, void* memory, bool aligned);

// Destroys the monitor and, when asked to, frees its memory.
LoadedAreaMonitor14253fa90* FUN_14253fa90(LoadedAreaMonitor14253fa90* monitor, uint32_t flags)
{
    FUN_14253f140(monitor);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, monitor, false);
    }
    return monitor;
}
}   // namespace f4m_14253fa90

// @f4 0x14253faf0
namespace f4m_14253faf0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementPathManagerAgentLoadedAreaMonitor@@6B@
extern const void* const DAT_143033a18[];
// src: RTTI vtable ??_7MovementPathManagerAgentLoadedAreaMonitor@@6BIMovementPathManagerAgent@@@
extern const void* const DAT_143033a98[];

// MovementPathManagerAgentLoadedAreaMonitor (src: RTTI), 0x38 bytes
struct MovementPathManagerAgentLoadedAreaMonitor {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPathManagerAgent;
    uint32_t field20;
    char unknown24[0x04];
    uint64_t field28;
    uint64_t field30;
};

// base class constructor
void FUN_1424fee40(MovementPathManagerAgentLoadedAreaMonitor* object);

// src: RTTI (allocates and constructs a MovementPathManagerAgentLoadedAreaMonitor)
MovementPathManagerAgentLoadedAreaMonitor* CreateMovementPathManagerAgentLoadedAreaMonitor()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    MovementPathManagerAgentLoadedAreaMonitor* object = static_cast<MovementPathManagerAgentLoadedAreaMonitor*>(FUN_141b0efd0(DAT_1438cc980, sizeof(MovementPathManagerAgentLoadedAreaMonitor), 0, false));
    if (object) {
        FUN_1424fee40(object);
        object->vtable = DAT_143033a18;
        object->vtableIMovementPathManagerAgent = DAT_143033a98;
        object->field20 = 0;
        object->field28 = 0;
        object->field30 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_14253faf0

// @f4 0x14253fb70
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14253fb70 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void FUN_14253fb70(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14253fb70
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14253fca0
namespace f4m_14253fca0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct MovementAgentPathFollowerFlight;
struct Object2_14253fca0;
struct Object3_14253fca0;

struct MovementAgentPathFollowerFlight
{
    ~MovementAgentPathFollowerFlight();
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x8];
    Object3_14253fca0* m58; // +0x58
    Object2_14253fca0* m60; // +0x60
    uint8_t pad68[0x10];
    unsigned char m78; // +0x78
};

struct Object2_14253fca0
{
    int m0; // +0x0
};

struct Object3_14253fca0
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d485b0[];
extern unsigned char DAT_143030290[];
extern unsigned char DAT_143033b80[];
extern unsigned char DAT_143033b98[];
extern unsigned char DAT_143033c10[];
extern unsigned char DAT_143033c30[];
extern unsigned char DAT_143033c50[];
extern unsigned char DAT_143033c78[];
extern unsigned char DAT_143033cb8[];
extern unsigned char DAT_143033ce8[];
extern unsigned char DAT_143033dd8[];
extern unsigned char DAT_1438cc980[];
void* FUN_140edc770(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_14249c4f0(void*);
void FUN_1424e6d00(void*);
void* FUN_1424ef0d0(void*);
void* FUN_1424ef0f0(void*);
void* FUN_142503ad0(void*);
void* FUN_14253fee0(void*);

// src: PC_PDB_2019 0x14253fca0
MovementAgentPathFollowerFlight::~MovementAgentPathFollowerFlight()
{
    this->m0 = DAT_143033b98;
    this->m18 = DAT_143033c10;
    this->m20 = DAT_143033c30;
    this->m28 = DAT_143033c50;
    this->m30 = DAT_143033c78;
    this->m38 = DAT_143033cb8;
    this->m48 = DAT_143033dd8;
    this->m40 = DAT_143033ce8;
    FUN_14253fee0(this);
    FUN_140edc770(&this->m78);
    void* value7 = this->m60;
    if (this->m60 != 0)
    {
        void* value3 = this->m60;
        if (_InterlockedDecrement((long*)&this->m60->m0) == 0)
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
    if (this->m58 != 0)
    {
        Object3_14253fca0* value8 = this->m58;
        if (_InterlockedDecrement((long*)&this->m58->m8) == 0)
        {
            value8->vf0(1);
        }
    }
    this->m48 = DAT_143033b80;
    FUN_1424ef0d0(&this->m48);
    FUN_142503ad0(&this->m40);
    FUN_1424ef0f0(&this->m38);
    FUN_1424ef0f0(&this->m30);
    FUN_1424ef0f0(&this->m28);
    this->m20 = DAT_142d485b0;
    FUN_1424ef0d0(&this->m20);
    this->m18 = DAT_143030290;
    FUN_1424ef0d0(&this->m18);
    FUN_1424e6d00(this);
}
}   // namespace f4m_14253fca0

// @f4 0x14253fe10
namespace f4m_14253fe10 {
extern uint64_t DAT_146594840;
extern uint64_t DAT_146594c50;
extern uint64_t DAT_146594628;

struct TypedObject_14253fe10 {
    uint64_t typeId;
};

struct ObjectWithDataA_14253fe10 {
    uint8_t unk00[0x30];
};

void* FUN_14253fe10(void* object, const TypedObject_14253fe10* type)
{
    if (type->typeId == DAT_146594840) {
        if (object == 0)
            return 0;
        return (uint8_t*)object + 0x30;
    }
    if (type->typeId == DAT_146594c50) {
        if (object == 0)
            return 0;
        return (uint8_t*)object + 0x28;
    }
    if (type->typeId == DAT_146594628) {
        if (object == 0)
            return 0;
        return (uint8_t*)object + 0x38;
    }
    return 0;
}
}   // namespace f4m_14253fe10

// @f4 0x14253fe60
namespace f4m_14253fe60 {
// src: reasoned layout from this function: the blackboard the agent's values are bound from (slot 1 binds a key)
class FlightAgentBlackboard {
public:
    virtual void v00();
    virtual void Bind(const void* key, void* value);
};

// src: RTTI (.?AVMovementAgentPathFollowerFlight@@); fields from this function
struct MovementAgentPathFollowerFlightView {
    uint8_t unk00[0x18];
    uint8_t unk18[8];                    // 18
    uint8_t unk20[0x20];                 // 20
    uint8_t unk40[8];                    // 40
    uint8_t unk48[0x68];                 // 48
    FlightAgentBlackboard* blackboard;   // B0
};

extern uint8_t DAT_1465948e0;   // the key bound to +0x40
extern uint8_t DAT_146594cd0;   // the key bound to +0x48
extern uint8_t DAT_146594888;   // the key bound to +0x18
extern uint8_t DAT_146594890;   // the key bound to +0x20

// src: RTTI (slot 4 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Keeps the
// blackboard and binds the agent's four values to their keys.
void FUN_14253fe60(MovementAgentPathFollowerFlightView* agent, FlightAgentBlackboard* blackboard)
{
    agent->blackboard = blackboard;
    blackboard->Bind(&DAT_1465948e0, agent->unk40);
    agent->blackboard->Bind(&DAT_146594cd0, agent->unk48);
    agent->blackboard->Bind(&DAT_146594888, agent->unk18);
    agent->blackboard->Bind(&DAT_146594890, agent->unk20);
}
}   // namespace f4m_14253fe60

// @f4 0x14253fee0
namespace f4m_14253fee0 {
// src: reasoned layout from this function: the blackboard the agent's values are bound to (slot 4 unbinds a key)
class FlightAgentBindings {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Unbind(const void* key);
};

// src: RTTI (.?AVMovementAgentPathFollowerFlight@@); fields from this function
struct MovementAgentPathFollowerFlightUnbindView {
    uint8_t unk00[0xb0];
    FlightAgentBindings* blackboard;   // B0
};

extern uint8_t DAT_1465948e0;   // the key bound to +0x40
extern uint8_t DAT_146594cd0;   // the key bound to +0x48
extern uint8_t DAT_146594888;   // the key bound to +0x18
extern uint8_t DAT_146594890;   // the key bound to +0x20

// src: RTTI (slot 10 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Unbinds the
// agent's four keys from its blackboard and forgets the blackboard.
void FUN_14253fee0(MovementAgentPathFollowerFlightUnbindView* agent)
{
    if (agent->blackboard) {
        agent->blackboard->Unbind(&DAT_1465948e0);
        agent->blackboard->Unbind(&DAT_146594cd0);
        agent->blackboard->Unbind(&DAT_146594888);
        agent->blackboard->Unbind(&DAT_146594890);
        agent->blackboard = 0;
    }
}
}   // namespace f4m_14253fee0

// @f4 0x14253ff60
namespace f4m_14253ff60 {
class MovementAgentPathFollowerFlight;

struct Source_14253ff60 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementAgentPathFollowerFlight's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0xA8.
void FUN_14253ff60(MovementAgentPathFollowerFlight* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xA8) = (*reinterpret_cast<Source_14253ff60**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_14253ff60

// @f4 0x14253ff90
namespace f4m_14253ff90 {
extern int DAT_146594cf0;
extern unsigned char DAT_146594ce8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03620();

void* FUN_14253ff90()
{
    if ((DAT_146594cf0 & 1) == 0)
    {
        DAT_146594cf0 = DAT_146594cf0 | 1;
        FUN_141b41d40(DAT_146594ce8, "Path Follower Flight");
        FUN_142936bcc(FUN_142c03620);
    }
    return DAT_146594ce8;
}
}   // namespace f4m_14253ff90

// @f4 0x14253fff0
namespace f4m_14253fff0 {
extern int DAT_146594cf0;
extern unsigned char DAT_146594ce8[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03620();

void* FUN_14253fff0()
{
    if ((DAT_146594cf0 & 1) == 0)
    {
        DAT_146594cf0 = DAT_146594cf0 | 1;
        FUN_141b41d40(DAT_146594ce8, "Path Follower Flight");
        FUN_142936bcc(FUN_142c03620);
    }
    return DAT_146594ce8;
}
}   // namespace f4m_14253fff0
