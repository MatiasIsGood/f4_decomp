// src/f4staging/f4blk_140790000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>

// @f4 0x140791070
namespace f4m_140791070 {
uint64_t FUN_142488da0(uint64_t);
uint64_t FUN_14076c130(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1424893d0(uint64_t, uint64_t, uint64_t);
class DispatchInterface140791070_77 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cff6b0[];
extern uint64_t DAT_1458cd038;

uint64_t FUN_140791070(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    FUN_142488da0((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff6b0);
    const uint64_t value3 = DAT_1458cd038;
    outputValue1 = 0;
    FUN_14076c130(value3, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_1424893d0(arg1 + 0x8, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140791070_77*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace f4m_140791070

// @f4 0x140791110
namespace f4m_140791110 {
uint64_t FUN_142488da0(uint64_t);
uint64_t FUN_14076c220(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1424893d0(uint64_t, uint64_t, uint64_t);
class DispatchInterface140791110_7a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_142cff6b0[];
extern uint64_t DAT_1458cd038;

uint64_t FUN_140791110(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    FUN_142488da0((arg1 + 8));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cff6b0);
    const uint64_t value3 = DAT_1458cd038;
    outputValue1 = 0;
    FUN_14076c220(value3, arg2, arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    FUN_1424893d0(arg1 + 0x8, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value7 = outputValue1;
    if (value7 == 0) {
        return arg1;
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        return arg1;
    }
    reinterpret_cast<DispatchInterface140791110_7a*>(value7)->Invoke(1);
    return arg1;
}
}   // namespace f4m_140791110

// @f4 0x1407911b0
namespace f4m_1407911b0 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
void FUN_1424890c0(void* apThis);
extern void* DAT_142cff6b0[];

Object* FUN_1407911b0(Object* apThis)
{
	FUN_1424890c0(&apThis->k8);
	apThis->pVtable = DAT_142cff6b0;
	return apThis;
}
}   // namespace f4m_1407911b0

// @f4 0x1407911e0
namespace f4m_1407911e0 {
// Slot names reasoned from the game copies of Trait<float>, Trait<unsigned char> and Trait<bool>::Read (0x140024da0, 0x140791dd0, 0x140285a80).
class BSPathingStreamRead {
public:
	virtual bool UnknownVirtual00(); // UnknownVirtualXX: slots this function does not use
	virtual bool ReadFloat(float& aValue);
	virtual bool UnknownVirtual10();
	virtual bool UnknownVirtual18();
	virtual bool UnknownVirtual20();
	virtual bool UnknownVirtual28();
	virtual bool UnknownVirtual30();
	virtual bool UnknownVirtual38();
	virtual bool ReadUChar(unsigned char& aValue);
	virtual bool UnknownVirtual48();
	virtual bool ReadBool(bool& aValue);
};

namespace BSPathingStream {
	template <class T> struct Trait;
	template <> struct Trait<float> { static bool Read(BSPathingStreamRead& aStream, float& aValue) { return aStream.ReadFloat(aValue); } };
	template <> struct Trait<unsigned char> { static bool Read(BSPathingStreamRead& aStream, unsigned char& aValue) { return aStream.ReadUChar(aValue); } };
	template <> struct Trait<bool> { static bool Read(BSPathingStreamRead& aStream, bool& aValue) { return aStream.ReadBool(aValue); } };
}

namespace BSPathingStream {
	template <> struct Trait<NiPoint3> { static bool Read(BSPathingStreamRead& aStream, NiPoint3& aValue) { Trait<float>::Read(aStream, aValue.x); Trait<float>::Read(aStream, aValue.y); Trait<float>::Read(aStream, aValue.z); return true; } };
}
class BSPathingLocation {
public:
	// 0x30 bytes; PathingCoverLocation keeps it at +0x08, after its vtable pointer
	unsigned long long uiUnknown00; // meaning unknown
	unsigned long long uiUnknown08; // meaning unknown
	unsigned long long uiUnknown10; // meaning unknown
	unsigned long long uiUnknown18; // meaning unknown
	unsigned long long uiUnknown20; // meaning unknown
	unsigned long long uiUnknown28; // meaning unknown
	void Read(BSPathingStreamRead& aStream);
};

class PathingCoverLocation : public BSPathingLocation {
public:
	NiPoint3 LeftVertex;
	NiPoint3 RightVertex;
	NiPoint3 EdgeDirection;
	unsigned char cCoverHeight;
	bool bStandCover;
	bool bHigherThanCrouch;
	bool bLeftEdgeOpen;
	bool bRightEdgeOpen;
	unsigned char cEdge;
	unsigned char cState;

	virtual void Read(BSPathingStreamRead& aStream);
};

// src: PC_PDB_2019 0x1407911e0
void PathingCoverLocation::Read(BSPathingStreamRead& aStream)
{
	BSPathingLocation::Read(aStream);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, LeftVertex);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, RightVertex);
	BSPathingStream::Trait<NiPoint3>::Read(aStream, EdgeDirection);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cCoverHeight);
	BSPathingStream::Trait<bool>::Read(aStream, bStandCover);
	BSPathingStream::Trait<bool>::Read(aStream, bHigherThanCrouch);
	BSPathingStream::Trait<bool>::Read(aStream, bLeftEdgeOpen);
	BSPathingStream::Trait<bool>::Read(aStream, bRightEdgeOpen);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cEdge);
	BSPathingStream::Trait<unsigned char>::Read(aStream, cState);
}
}   // namespace f4m_1407911e0

// @f4 0x1407912f0
namespace f4m_1407912f0 {
struct Object;
class Arg1;

struct Member8_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	unsigned char u5c;
	unsigned char u5d;
	unsigned char u5e;
	unsigned char u5f;
	unsigned char u60;
	unsigned char u61;
	unsigned char u62;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(unsigned int);
	virtual void V9();
	virtual void V10(unsigned int);
};

void FUN_14248b260(void*);

void FUN_1407912f0(Object* apThis, Arg1* apArg1)
{
	FUN_14248b260(&apThis->k8);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V8(apThis->u5c);
	apArg1->V10(apThis->u5d);
	apArg1->V10(apThis->u5e);
	apArg1->V10(apThis->u5f);
	apArg1->V10(apThis->u60);
	apArg1->V8(apThis->u61);
	apArg1->V8(apThis->u62);
}
}   // namespace f4m_1407912f0

// @f4 0x140791400
namespace f4m_140791400 {
struct FilterParams_140791400
{
    uint8_t unk00[0x5c];
    uint8_t value;          
    uint8_t atLeastMin;     
    uint8_t aboveMax;       
    uint8_t flag5f;          
    uint8_t flag60;          
    uint8_t flag61;          
    uint8_t flag62;          
};

void FUN_140791400(FilterParams_140791400* params, uint16_t value, uint16_t minValue, uint16_t maxValue,
                   uint8_t flag5f, uint8_t flag60, uint8_t flag61)
{
    params->value = (uint8_t)value;
    params->flag62 = 0;
    params->atLeastMin = value >= minValue;
    params->aboveMax = value > maxValue;
    params->flag5f = flag5f;
    params->flag60 = flag60;
    params->flag61 = flag61;
}
}   // namespace f4m_140791400

// @f4 0x140791440
namespace f4m_140791440 {
// src: FNV PathingLocation assignment reference; target base adjustment+8 and expanded vector/flag offsets.
struct Header {void* field0;};struct PathingBase{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void FUN_1424891f0(const PathingBase*);};
struct Point{float x,y,z;};
struct PathingValue:Header,PathingBase{Point a,b,c;unsigned char f5c,f5d,f5e,f5f,f60,f61,f62;PathingValue& FUN_140791440(const PathingValue*);};
PathingValue& PathingValue::FUN_140791440(const PathingValue* source){PathingBase::FUN_1424891f0(static_cast<const PathingBase*>(source));a=source->a;b=source->b;c=source->c;f5c=source->f5c;f5d=source->f5d;f5e=source->f5e;f5f=source->f5f;f60=source->f60;f61=source->f61;f62=source->f62;return *this;}
}   // namespace f4m_140791440

// @f4 0x1407914e0
namespace f4m_1407914e0 {
struct Point3 {
  float x, y, z;
};

static float DistanceSquared(const Point3 &a, const Point3 &p) {
  float dx = a.x - p.x;
  float dy = a.y - p.y;
  float dz = a.z - p.z;
  return dy * dy + dx * dx + dz * dz;
}

struct Pair {
  char pad[0x38];
  Point3 first;
  Point3 second;
  bool FUN_1407914e0(const Point3 *point) const;
};

bool Pair::FUN_1407914e0(const Point3 *point) const {
  return DistanceSquared(first, *point) < DistanceSquared(second, *point);
}
}   // namespace f4m_1407914e0

// @f4 0x140791570
namespace f4m_140791570 {
extern "C" bool FUN_1424898f0(void* self, void** out, void* out2);

struct Cls_140791570 {
    uint8_t unk00[8];
    uint8_t unk08[0x59];
    uint8_t unk61;
};

struct RefCounted_140791570 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" uint32_t FUN_140791570(Cls_140791570* self)
{
    uint32_t result = 0;
    void* ptr = nullptr;
    uint16_t word = 0;
    if (FUN_1424898f0(self->unk08, &ptr, &word)) {
        uint8_t edi = self->unk61;
        uint32_t ebx = word;
        void** vtbl = *reinterpret_cast<void***>(ptr);
        int32_t eax = reinterpret_cast<uint32_t(*)(void*)>(vtbl[1])(ptr);
        result = ((eax << 16) + ebx * 4) + edi;
    }
    void* rcx = ptr;
    if (rcx != nullptr) {
        RefCounted_140791570* rc = reinterpret_cast<RefCounted_140791570*>(rcx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    return result;
}
}   // namespace f4m_140791570

// @f4 0x1407917b0
namespace f4m_1407917b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407917b0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407917b0

// @f4 0x140791830
namespace f4m_140791830 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140791830(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140791830

// @f4 0x1407918c0
namespace f4m_1407918c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407918c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1407918c0

// @f4 0x140791910
namespace f4m_140791910 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140791910(ManagedObject* const& object)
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
}   // namespace f4m_140791910

// @f4 0x140791990
namespace f4m_140791990 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140791990(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140791990

// @f4 0x1407919b0
namespace f4m_1407919b0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1407919b0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1407919b0

// @f4 0x140791a00
namespace f4m_140791a00 {
extern const unsigned char DAT_142d00800[]; // AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142d00820[]; // AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`vftable'  // src: PDB 1.10.155

void* FUN_14028a410();                                  // BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance  // src: PDB 1.10.155
void FUN_14028ab10(void* table, void* key, void** value); // BSTScatterTableBase<...>::SetAtImpl  // src: PDB 1.10.155

// AutoRegisterCreator<PathingRequestCover,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator  // src: PDB 1.10.155
void* FUN_140791a00(void* thisPtr, unsigned int* arIdentifier)
{
    *reinterpret_cast<const void**>(thisPtr) = DAT_142d00800;

    void* self = thisPtr;
    void* manager = FUN_14028a410();
    FUN_14028ab10(reinterpret_cast<char*>(manager) + 8, arIdentifier, &self);

    *reinterpret_cast<const void**>(thisPtr) = DAT_142d00820;
    return thisPtr;
}
}   // namespace f4m_140791a00

// @f4 0x140791a50
namespace f4m_140791a50 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestCover;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestCover, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    FUN_14028a410()->creators.FUN_14028ab10(key, creator);
}
}   // namespace f4m_140791a50

// @f4 0x140791aa0
namespace f4m_140791aa0 {
extern const uint8_t DAT_142d00800;
extern const uint8_t DAT_142d00840;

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
Factory* FUN_140791aa0(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d00800;
    FactoryManager* manager = &FUN_14028a410()->manager;
    FUN_141b107a0(&hash, key, 0);
    uint32_t bucket = hash;
    while (!FUN_140288f90(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        FUN_14028a6d0(manager);
    }
    factory->vtable = &DAT_142d00840;
    return factory;
}
}   // namespace f4m_140791aa0

// @f4 0x140791bc0
namespace f4m_140791bc0 {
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
void* FUN_140791bc0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140791bc0

// @f4 0x140791c10
namespace f4m_140791c10 {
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
void* FUN_140791c10(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140791c10

// @f4 0x140791c60
namespace f4m_140791c60 {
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
void* FUN_140791c60(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_140791c60

// @f4 0x140791cb0
namespace f4m_140791cb0 {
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
//   BSTDerivedCreator<PathingRequestCover, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestCover_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace f4m_140791cb0

// @f4 0x140791d00
namespace f4m_140791d00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14077b5a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140791d00(void* apArg1, int apArg2)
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
}   // namespace f4m_140791d00

// @f4 0x140791d60
namespace f4m_140791d60 {
class MemoryManager;
class PathingRequestCover;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestCover* FUN_140790d60(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestCover, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestCover* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestCover* BSTDerivedCreator<PathingRequestCover, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x180;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_140790d60(storage);
    }
    return nullptr;
}
}   // namespace f4m_140791d60

// @f4 0x140791db0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140791db0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void FUN_140791db0(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140791db0
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140791dd0
namespace f4m_140791dd0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void FUN_140791dd0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140791dd0

// @f4 0x140791de0
namespace f4m_140791de0 {
struct Object;

struct Object
{
	float f0;
	float f4;
	char pad08[0x10];
	unsigned int u18;
};



void FUN_140791de0(Object* apThis, float afArg1, float afArg2)
{
	apThis->u18 = apThis->u18 & 0xfffffffd;
	apThis->u18 = apThis->u18 | 1;
	apThis->f0 = afArg1;
	apThis->f4 = afArg2;
}
}   // namespace f4m_140791de0

// @f4 0x140791e00
namespace f4m_140791e00 {
void FUN_140791e00(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x150) = value;
}
}   // namespace f4m_140791e00

// @f4 0x140791e10
namespace f4m_140791e10 {
// src: REASONED copies the observed fields in order.
void CopyDword0To164And4To168And8To16C(uint32_t* dest, const uint32_t* src) {
    dest[89] = src[0];
    dest[90] = src[1];
    dest[91] = src[2];
}
}   // namespace f4m_140791e10

// @f4 0x140791e30
namespace f4m_140791e30 {
struct Obj {
    char m_pad[0x15e];
    unsigned char m_value;
};

void FUN_140791e30(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e30

// @f4 0x140791e40
namespace f4m_140791e40 {
struct Obj {
    char m_pad[0x15d];
    unsigned char m_value;
};

void FUN_140791e40(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e40

// @f4 0x140791e50
namespace f4m_140791e50 {
struct Obj {
    char m_pad[0x161];
    unsigned char m_value;
};

void FUN_140791e50(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e50

// @f4 0x140791e60
namespace f4m_140791e60 {
void FUN_140791e60(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x14c) = value;
}
}   // namespace f4m_140791e60

// @f4 0x140791e70
namespace f4m_140791e70 {
void FUN_140791e70(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x154) = value;
}
}   // namespace f4m_140791e70

// @f4 0x140791e80
namespace f4m_140791e80 {
struct Obj {
    char m_pad[0x158];
    int m_value;
};

void FUN_140791e80(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140791e80

// @f4 0x140791e90
namespace f4m_140791e90 {
struct Obj {
    char m_pad[0x160];
    unsigned char m_value;
};

void FUN_140791e90(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791e90

// @f4 0x140791ea0
namespace f4m_140791ea0 {
struct Obj {
    char m_pad[0x15f];
    unsigned char m_value;
};

void FUN_140791ea0(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140791ea0

// @f4 0x140791eb0
namespace f4m_140791eb0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To140And4To144And8To148(uint32_t* dest, const uint32_t* src) {
    dest[80] = src[0];
    dest[81] = src[1];
    dest[82] = src[2];
}
}   // namespace f4m_140791eb0

// @f4 0x140791ed0
namespace f4m_140791ed0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void FUN_140791ed0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s8();
    return;
}
}   // namespace f4m_140791ed0

// @f4 0x140791ee0
namespace f4m_140791ee0 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int uiValue;
};
extern void* DAT_142d00878[];
void FUN_14077b570(Object* apThis);

Object* FUN_140791ee0(Object* apThis)
{
	FUN_14077b570(apThis);
	apThis->pVtable = DAT_142d00878;
	apThis->uiValue = 0x43000000;
	return apThis;
}
}   // namespace f4m_140791ee0

// @f4 0x140791f20
namespace f4m_140791f20 {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
};

void FUN_14077b5c0(Object* apThis, Source* apOther);
extern void* DAT_142d00878[];

Object* FUN_140791f20(Object* apThis, Source* apOther)
{
	FUN_14077b5c0(apThis, apOther);
	apThis->pVtable = DAT_142d00878;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace f4m_140791f20

// @f4 0x140791f60
namespace f4m_140791f60 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* FUN_140791f60(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_140791f60

// @f4 0x140791f90
namespace f4m_140791f90 {
// Copies the request's members to another request of the same kind: as any pathing request, then the value at +0x140.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (PathingRequest)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    void FUN_1424c22b0(PathingRequest& destination) const;   // the pathing request's own CopyMembers
};

// src: RTTI (PathingRequestFlee); the value is named by its offset
class PathingRequestFlee : public PathingRequest
{
public:
    void FUN_140791f90(PathingRequestFlee& destination) const;

    unsigned char unknown008[0x138];
    float unknown140;   // 140
};

void PathingRequestFlee::FUN_140791f90(PathingRequestFlee& destination) const
{
    PathingRequest::FUN_1424c22b0(destination);
    destination.unknown140 = unknown140;
}
}   // namespace f4m_140791f90

// @f4 0x140791fd0
namespace f4m_140791fd0 {
extern int DAT_145a07550;
void FUN_141b10470(void*, const char*, int, int);

int FUN_140791fd0()
{
    if (DAT_145a07550 == 0)
    {
        FUN_141b10470(&DAT_145a07550, "PathingRequestFlee", 0, 0);
    }
    return DAT_145a07550;
}
}   // namespace f4m_140791fd0
