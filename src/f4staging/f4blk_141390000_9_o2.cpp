// src/f4staging/f4blk_141390000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141399030
namespace f4m_141399030 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d955a8[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_141399030(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 4);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d955a8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
		kArray[3].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141399030

// @f4 0x141399120
namespace f4m_141399120 {
extern const void* const DAT_142d97318; // ??_7?$NativeLatentFunction0@VActor@@X@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction0<Actor, void, ...> (vtable ??_7?$NativeLatentFunction0@VActor@@X@BSScript@@6B@): a latent native member function of Actor.
class ActorLatentNativeFunction0_141399120
{
public:
    typedef void* Callback;

    ActorLatentNativeFunction0_141399120(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141395b30(BSScript::ActorLatentNativeFunction0_141399120* function, const char* name, const char* className,
                   BSScript::ActorLatentNativeFunction0_141399120::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction0<Actor, void, ...> vtable); void is script type 0
ActorLatentNativeFunction0_141399120::ActorLatentNativeFunction0_141399120(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141395b30(this, name, className, callback, extra);
    vtable = &DAT_142d97318;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141399120

// @f4 0x141399170
namespace f4m_141399170 {
extern const void* const DAT_142d974c8; // BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR*, float> vtable

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<Actor, bool, TESObjectREFR*, float>: a latent native member function of Actor.
class ActorLatentNativeFunction2
{
public:
    typedef void* Callback;

    ActorLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_141398bb0(BSScript::ActorLatentNativeFunction2* function, const char* name, const char* className,
                   BSScript::ActorLatentNativeFunction2::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<Actor, bool, TESObjectREFR*, float> vtable); bool is script type 5
ActorLatentNativeFunction2::ActorLatentNativeFunction2(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_141398bb0(this, name, className, callback, extra);
    vtable = &DAT_142d974c8;
    extra = TypeInfo(5); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_141399170

// @f4 0x1413992f0
namespace f4m_1413992f0 {
uint64_t FUN_141b41d70();

uint64_t FUN_1413992f0(uint64_t arg1, uint64_t arg2, float arg3)
{
    FUN_141b41d70();
    *reinterpret_cast<uint8_t*>(arg1 + 0xc) = 1;
    *reinterpret_cast<float*>(arg1 + 0x8) = arg3;
    return arg1;
}
}   // namespace f4m_1413992f0

// @f4 0x141399330
namespace f4m_141399330 {
struct BGSEquipSlot;  // BGSEquipSlot
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BGSEquipSlot*, BSScrapArrayAllocator>
struct BGSEquipSlotPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_141399330();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSEquipSlotPtrArrayScrap::FUN_141399330()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_141399330

// @f4 0x141399360
namespace f4m_141399360 {
void FUN_141b114b0(void* array);
void FUN_141b10fc0(void* base);

// src: REASONED; Releases the small array storage and base.
void FUN_141399360(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        FUN_141b114b0(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    FUN_141b10fc0(bytes + 0x18);
}
}   // namespace f4m_141399360

// @f4 0x1413993b0
namespace f4m_1413993b0 {
// GameScript::ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>
struct AttachAshPileFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93bc8[];  // ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(AttachAshPileFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AttachAshPileFunctor,13> (destructor: unregisters the type, then the base destructor)
void AttachAshPileFunctorFactory_Destruct(AttachAshPileFunctorFactory* factory)
{
    factory->vtable = DAT_142d93bc8;
    FUN_1412d4980(0xd);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_1413993b0

// @f4 0x1413993e0
namespace f4m_1413993e0 {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d94508[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToPackLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10> (destructor: unregisters the type, then the base destructor)
void MoveToPackLocFunctorFactory_Destruct(MoveToPackLocFunctorFactory* factory)
{
    factory->vtable = DAT_142d94508;
    FUN_1412d4980(0xa);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_1413993e0

// @f4 0x141399410
namespace f4m_141399410 {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93c88[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ResurrectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20> (destructor: unregisters the type, then the base destructor)
void ResurrectFunctorFactory_Destruct(ResurrectFunctorFactory* factory)
{
    factory->vtable = DAT_142d93c88;
    FUN_1412d4980(0x14);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_141399410

// @f4 0x141399880
namespace f4m_141399880 {
void FUN_1412d45e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141399880(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x20));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    FUN_1412d45e0(arg0);
}
}   // namespace f4m_141399880

// @f4 0x1413998b0
namespace f4m_1413998b0 {
// FUN_1413998b0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_1412d45e0).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1413998b0 {
public:
    virtual ~Shared_1413998b0();

    volatile long refCount;  // 08
};

struct Object_1413998b0 {
    void FUN_1412d45e0();  // the base destructor
    void FUN_1413998b0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1413998b0* shared;  // 18
};

void Object_1413998b0::FUN_1413998b0()
{
    Shared_1413998b0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_1412d45e0();
}
}   // namespace f4m_1413998b0

// @f4 0x1413998e0
namespace f4m_1413998e0 {
// FUN_1413998e0: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (FUN_1412d45e0).
// src: reasoned (the shape of a smart pointer member's release)

class Shared_1413998e0 {
public:
    virtual ~Shared_1413998e0();

    volatile long refCount;  // 08
};

struct Object_1413998e0 {
    void FUN_1412d45e0();  // the base destructor
    void FUN_1413998e0();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared_1413998e0* shared;  // 18
};

void Object_1413998e0::FUN_1413998e0()
{
    Shared_1413998e0* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    FUN_1412d45e0();
}
}   // namespace f4m_1413998e0

// @f4 0x141399970
namespace f4m_141399970 {
void FUN_14081edf0(void*, void*);

int FUN_141399970(void* apArg1, void* apArg2)
{
    FUN_14081edf0(apArg2, apArg1);
    return 1;
}
}   // namespace f4m_141399970

// @f4 0x141399990
namespace f4m_141399990 {
// GameScript::ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>
struct AttachAshPileFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93bc8[];  // ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(AttachAshPileFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<AttachAshPileFunctor,13>, virtual slot 0 (scalar deleting destructor)
AttachAshPileFunctorFactory* AttachAshPileFunctorFactory_ScalarDeletingDestructor(AttachAshPileFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142d93bc8;
    FUN_1412d4980(0xd);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_141399990

// @f4 0x141399a00
namespace f4m_141399a00 {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d94508[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(MoveToPackLocFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10>, virtual slot 0 (scalar deleting destructor)
MoveToPackLocFunctorFactory* MoveToPackLocFunctorFactory_ScalarDeletingDestructor(MoveToPackLocFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142d94508;
    FUN_1412d4980(0xa);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_141399a00

// @f4 0x141399a70
namespace f4m_141399a70 {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93c88[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(ResurrectFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20>, virtual slot 0 (scalar deleting destructor)
ResurrectFunctorFactory* ResurrectFunctorFactory_ScalarDeletingDestructor(ResurrectFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142d93c88;
    FUN_1412d4980(0x14);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_141399a70

// @f4 0x141399ae0
namespace f4m_141399ae0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399ae0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399ae0

// @f4 0x141399b40
namespace f4m_141399b40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399b40(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399b40

// @f4 0x141399ba0
namespace f4m_141399ba0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399ba0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399ba0

// @f4 0x141399c00
namespace f4m_141399c00 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399c00(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399c00

// @f4 0x141399c60
namespace f4m_141399c60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399c60(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399c60

// @f4 0x141399cc0
namespace f4m_141399cc0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399cc0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399cc0

// @f4 0x141399d20
namespace f4m_141399d20 {
// src: RTTI (?$NativeFunction0@VActor@@PEAVTESObjectARMO@@@BSScript, virtual slot 0 of its vtable).
// Deleting destructor of the script native-function wrapper that returns a TESObjectARMO* for an Actor:
// destroy the base function object, then remove it from the global function table.

extern "C" void FUN_14270dc70(void* function);
extern "C" void FUN_141b0f450(void* table, int* lockState);
extern "C" void FUN_141b0f2e0(void* table, void* function, bool recurse);
extern "C" char DAT_1438cc980;
extern "C" int DAT_1438cce00;

void* NativeFunction0_VActor_TESObjectARMO_Delete(void* function, unsigned int flags)
{
    FUN_14270dc70(function);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, function, false);
    }
    return function;
}
}   // namespace f4m_141399d20

// @f4 0x141399d80
namespace f4m_141399d80 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399d80(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399d80

// @f4 0x141399de0
namespace f4m_141399de0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399de0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399de0

// @f4 0x141399e40
namespace f4m_141399e40 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399e40(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399e40

// @f4 0x141399ea0
namespace f4m_141399ea0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399ea0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399ea0

// @f4 0x141399f00
namespace f4m_141399f00 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399f00(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399f00

// @f4 0x141399f60
namespace f4m_141399f60 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399f60(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399f60

// @f4 0x141399fc0
namespace f4m_141399fc0 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_141399fc0(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141399fc0
