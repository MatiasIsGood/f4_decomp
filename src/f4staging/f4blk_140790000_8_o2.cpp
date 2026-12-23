// src/f4staging/f4blk_140790000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140798010
namespace f4m_140798010 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x14C.
float FUN_140798010(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x14C);
}
}   // namespace f4m_140798010

// @f4 0x140798020
namespace f4m_140798020 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x148.
float FUN_140798020(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x148);
}
}   // namespace f4m_140798020

// @f4 0x140798030
namespace f4m_140798030 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x144.
float FUN_140798030(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x144);
}
}   // namespace f4m_140798030

// @f4 0x140798040
namespace f4m_140798040 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x140.
float FUN_140798040(void* object)
{
    return *reinterpret_cast<float*>(static_cast<char*>(object) + 0x140);
}
}   // namespace f4m_140798040

// @f4 0x140798050
namespace f4m_140798050 {
void FUN_140798050(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x14c) = value;
}
}   // namespace f4m_140798050

// @f4 0x140798060
namespace f4m_140798060 {
void FUN_140798060(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x148) = value;
}
}   // namespace f4m_140798060

// @f4 0x140798070
namespace f4m_140798070 {
void FUN_140798070(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x144) = value;
}
}   // namespace f4m_140798070

// @f4 0x140798080
namespace f4m_140798080 {
void FUN_140798080(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x140) = value;
}
}   // namespace f4m_140798080

// @f4 0x140798090
namespace f4m_140798090 {
// Constructs the base request.  src: reasoned name
extern "C" void* FUN_14077b570(void* aSelf);

// The PathingRequestRotate virtual table.  src: symbol map
extern "C" char DAT_142d01158[];

// The object being constructed.  src: reasoned name
struct Self
{
    void* m_pVtbl;              // 0x00
    char pad008[0xd0];
    unsigned int m_uFlagsD8;    // 0xD8
};

// Constructs the rotate pathing request.  src: reasoned name
Self* FUN_140798090(Self* self)
{
    FUN_14077b570(self);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = DAT_142d01158;
    self->m_uFlagsD8 |= 0x200;
    return self;
}
}   // namespace f4m_140798090

// @f4 0x1407980d0
namespace f4m_1407980d0 {
extern "C" void FUN_14077b570(void* self, void* arg);
extern "C" void FUN_1425035e0(void* self, void* arg);
extern "C" void* DAT_142d01158;

extern "C" void* FUN_1407980d0(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_14077b570(self, arg);
    *reinterpret_cast<void**>(p) = &DAT_142d01158;
    FUN_1425035e0(p + 0x48, arg);
    return self;
}
}   // namespace f4m_1407980d0

// @f4 0x140798110
namespace f4m_140798110 {
extern char DAT_142d01158;

struct VtableObject {
    void* vtable;
};

void FUN_14077b5c0(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_140798110(VtableObject* object)
{
    FUN_14077b5c0(object);
    object->vtable = &DAT_142d01158;
    return object;
}
}   // namespace f4m_140798110

// @f4 0x140798140
namespace f4m_140798140 {
extern int DAT_145a07608;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140798140()
{
    if (DAT_145a07608 == 0)
    {
        FUN_141b10470(&DAT_145a07608, "PathingRequestRotate", 0, 0);
    }
    return DAT_145a07608;
}
}   // namespace f4m_140798140

// @f4 0x140798180
namespace f4m_140798180 {
extern int DAT_145a07608;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140798180()
{
    if (DAT_145a07608 == 0)
    {
        FUN_141b10470(&DAT_145a07608, "PathingRequestRotate", 0, 0);
    }
    return DAT_145a07608;
}
}   // namespace f4m_140798180

// @f4 0x1407981c0
namespace f4m_1407981c0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestRotate, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        FUN_14028a410()->creators.FUN_14028ab10(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_1407981c0

// @f4 0x140798210
namespace f4m_140798210 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140798210

// @f4 0x140798260
namespace f4m_140798260 {
extern const uint8_t DAT_142d011c0;
extern const uint8_t DAT_142d01200;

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

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140798260(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d011c0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d01200;
    return factory;
}
}   // namespace f4m_140798260

// @f4 0x140798380
namespace f4m_140798380 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140798380(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140798380

// @f4 0x1407983d0
namespace f4m_1407983d0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407983d0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407983d0

// @f4 0x140798420
namespace f4m_140798420 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140798420(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140798420

// @f4 0x140798470
namespace f4m_140798470 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestRotate_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140798470

// @f4 0x1407984c0
namespace f4m_1407984c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077b5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1407984c0(void* apArg1, int apArg2)
{
    FUN_14077b5a0(apArg1, apArg2);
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
}   // namespace f4m_1407984c0

// @f4 0x140798520
namespace f4m_140798520 {
// src: PC_PDB_2019 0x140798520 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142d01158[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
uint8_t* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);
void FUN_14077b570(uint8_t*);
void FUN_141b0f450(uint8_t*, uint8_t*);

uint8_t* FUN_140798520(uint8_t* self)
{
    uint8_t* r0;
    if ((*(uint32_t*)DAT_1438cce00 != 2)) {
        FUN_141b0f450(DAT_1438cc980, DAT_1438cce00);
    }
    r0 = FUN_141b0efd0(DAT_1438cc980, (uint64_t)0x140, 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        FUN_14077b570(r0);
        *(uint64_t*)(r0) = (uint64_t)DAT_142d01158;
        *(uint32_t*)(r0 + 0xd8) = (((uint32_t*)(r0 + 0xd8))[0] | 0x200);
        return r0;
    } else {
        return 0;
    }
}
}   // namespace f4m_140798520

// @f4 0x140798590
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140798590 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140798590(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140798590
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407985b0
namespace f4m_1407985b0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt18Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[6] |= 0x200;
    } else {
        fields[6] &= ~0x200;
    }
}
}   // namespace f4m_1407985b0

// @f4 0x1407985d0
namespace f4m_1407985d0 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAtD8Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[54] |= 0x200;
    } else {
        fields[54] &= ~0x200;
    }
}
}   // namespace f4m_1407985d0

// @f4 0x1407985f0
namespace f4m_1407985f0 {
struct Object
{
	void** pVtable;
	char pad08[0x180];
	unsigned __int64 uiValue;
};
extern void* DAT_142d01238[];
void FUN_14078e5e0(Object* apThis);

Object* FUN_1407985f0(Object* apThis)
{
	FUN_14078e5e0(apThis);
	apThis->pVtable = DAT_142d01238;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_1407985f0

// @f4 0x140798630
namespace f4m_140798630 {
extern "C" void FUN_14078e650(void* self);
extern "C" void* DAT_142d01238;

extern "C" void* FUN_140798630(void* self, void* other)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* q = reinterpret_cast<uint8_t*>(other);
    FUN_14078e650(self);
    *reinterpret_cast<void**>(p) = &DAT_142d01238;
    *reinterpret_cast<void**>(p + 0x188) = *reinterpret_cast<void**>(q + 0x188);
    return self;
}
}   // namespace f4m_140798630

// @f4 0x140798680
namespace f4m_140798680 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* FUN_140798680(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140798680

// @f4 0x1407986b0
namespace f4m_1407986b0 {
// Copies the request's members to another request of the same kind: as any pathing request, then the value at +0x188.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (PathingRequest)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    void FUN_1424c22b0(PathingRequest& destination) const;   // the pathing request's own CopyMembers
};

// src: RTTI (PathingRequestSafeStraightLine); the value is named by its offset
class PathingRequestSafeStraightLine : public PathingRequest
{
public:
    void FUN_1407986b0(PathingRequestSafeStraightLine& destination) const;

    unsigned char unknown008[0x180];
    uint64_t unknown188;   // 188
};

void PathingRequestSafeStraightLine::FUN_1407986b0(PathingRequestSafeStraightLine& destination) const
{
    PathingRequest::FUN_1424c22b0(destination);
    destination.unknown188 = unknown188;
}
}   // namespace f4m_1407986b0

// @f4 0x1407986f0
namespace f4m_1407986f0 {
extern int DAT_145a07618;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1407986f0()
{
    if (DAT_145a07618 == 0)
    {
        FUN_141b10470(&DAT_145a07618, "PathingRequestSafeStraightLine", 0, 0);
    }
    return DAT_145a07618;
}
}   // namespace f4m_1407986f0

// @f4 0x140798730
namespace f4m_140798730 {
extern int DAT_145a07618;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140798730()
{
    if (DAT_145a07618 == 0)
    {
        FUN_141b10470(&DAT_145a07618, "PathingRequestSafeStraightLine", 0, 0);
    }
    return DAT_145a07618;
}
}   // namespace f4m_140798730

// @f4 0x140798770
namespace f4m_140798770 {
void FUN_14077b680();

void FUN_140798770(void)
{
    FUN_14077b680();
    return;
}
}   // namespace f4m_140798770

// @f4 0x140798780
namespace f4m_140798780 {
void FUN_14077b690();

void FUN_140798780(void)
{
    FUN_14077b690();
    return;
}
}   // namespace f4m_140798780

// @f4 0x140798790
namespace f4m_140798790 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestSafeStraightLine;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        FUN_14028a410()->creators.FUN_14028ab10(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_140798790

// @f4 0x1407987e0
namespace f4m_1407987e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestSafeStraightLine;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_1407987e0

// @f4 0x140798830
namespace f4m_140798830 {
extern const uint8_t DAT_142d012a0;
extern const uint8_t DAT_142d012e0;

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

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140798830(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d012a0;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d012e0;
    return factory;
}
}   // namespace f4m_140798830

// @f4 0x140798940
namespace f4m_140798940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140798940(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140798940

// @f4 0x140798990
namespace f4m_140798990 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140798990(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140798990

// @f4 0x1407989e0
namespace f4m_1407989e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407989e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1407989e0

// @f4 0x140798a30
namespace f4m_140798a30 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestSafeStraightLine_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140798a30

// @f4 0x140798a80
namespace f4m_140798a80 {
extern "C" void FUN_1424891c0(void* self);
extern "C" void FUN_14077b5a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14078edd0_Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" void* FUN_140798a80(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1424891c0(p + 0x148);

    FUN_14078edd0_Ref* ref = *reinterpret_cast<FUN_14078edd0_Ref**>(p + 0x140);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(FUN_14078edd0_Ref*, int);
            ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(ref->vtable);
            fn(ref, 1);
        }
    }

    FUN_14077b5a0(self);

    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }

    return self;
}
}   // namespace f4m_140798a80

// @f4 0x140798b10
namespace f4m_140798b10 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x180];
	unsigned __int64 u188;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d01238[];
void FUN_141b0f450(void*, void*);
void FUN_14078e5e0(Result1*);

Result1* FUN_140798b10()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x190, 0, false));
	if (r1)
	{
	FUN_14078e5e0(r1);
	r1->u188 = 0;
	r1->pVtable = DAT_142d01238;
	return r1;
	}
	return r1;
}
}   // namespace f4m_140798b10

// @f4 0x140798b80
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140798b80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140798b80(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140798b80
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140798ba0
namespace f4m_140798ba0 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* FUN_140798ba0(Obj* self) { return self->m_value; }
}   // namespace f4m_140798ba0

// @f4 0x140798bb0
namespace f4m_140798bb0 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void FUN_140798bb0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_140798bb0

// @f4 0x140798bc0
namespace f4m_140798bc0 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint8_t DAT_13f798bed[];
extern void FUN_14077b570(void);

uint64_t * FUN_140798bc0(uint64_t * __restrict self)
{
  FUN_14077b570();
  *(uint64_t *)self = (uint64_t)&DAT_13f798bed[0x142d01328u - 0x13f798bed];
  uint8_t *bytes;
  bytes = (uint8_t *)self;
  bytes[0x83] = bytes[0x83] & 0xfe;
  bytes[131] = bytes[0x83] | 2;
  *(uint32_t *)(bytes + 0x8c) = 0x7f7fffff;
  ((uint32_t *)bytes)[0x36] |= 0x200u;
  return self;
}
}   // namespace f4m_140798bc0

// @f4 0x140798c10
namespace f4m_140798c10 {
extern int DAT_145a07628;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140798c10()
{
    if (DAT_145a07628 == 0)
    {
        FUN_141b10470(&DAT_145a07628, "PathingRequestStopMoving", 0, 0);
    }
    return DAT_145a07628;
}
}   // namespace f4m_140798c10

// @f4 0x140798c50
namespace f4m_140798c50 {
extern int DAT_145a07628;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140798c50()
{
    if (DAT_145a07628 == 0)
    {
        FUN_141b10470(&DAT_145a07628, "PathingRequestStopMoving", 0, 0);
    }
    return DAT_145a07628;
}
}   // namespace f4m_140798c50

// @f4 0x140798c90
namespace f4m_140798c90 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestStopMoving;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        FUN_14028a410()->creators.FUN_14028ab10(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestStopMoving, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestStopMoving, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_140798c90

// @f4 0x140798ce0
namespace f4m_140798ce0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestStopMoving;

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
    bool FUN_14028ab10(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_14028a410();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140798ce0

// @f4 0x140798d30
namespace f4m_140798d30 {
extern const uint8_t DAT_142d01390;
extern const uint8_t DAT_142d013d0;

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

FactoryInstance* FUN_14028a410();
void FUN_141b107a0(uint32_t* result, uint32_t id, int flags);
bool FUN_140288f90(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void FUN_14028a6d0(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* FUN_140798d30(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d01390;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d013d0;
    return factory;
}
}   // namespace f4m_140798d30

// @f4 0x140798e50
namespace f4m_140798e50 {
class BSPathingRequest;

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
//   AutoRegisterCreator<PathingRequestStopMoving, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_PathingRequestStopMoving_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140798e50

// @f4 0x140798ea0
namespace f4m_140798ea0 {
extern const unsigned char DAT_142c69d18[];  // IBSTCreator<BSPathingRequest> vftable
extern unsigned char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;           // MemoryManager init fence

extern void FUN_141b0f450(void *cbuffer, void *initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'  // src: PDB 1.10.155
void *FUN_140798ea0(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = DAT_142c69d18;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_140798ea0

// @f4 0x140798ef0
namespace f4m_140798ef0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140798ef0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140798ef0

// @f4 0x140798f40
namespace f4m_140798f40 {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestStopMoving_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140798f40

// @f4 0x140798f90
namespace f4m_140798f90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077b5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140798f90(void* apArg1, int apArg2)
{
    FUN_14077b5a0(apArg1, apArg2);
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
}   // namespace f4m_140798f90
