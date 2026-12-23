// src/f4staging/f4blk_142530000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <type_traits>

// @f4 0x142539020
namespace f4m_142539020 {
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

	void* FUN_142539020(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::FUN_142539020(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142539020

// @f4 0x142539070
namespace f4m_142539070 {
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
//   BSTDerivedCreator<MovementMessageJump, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageJump_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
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
}   // namespace f4m_142539070

// @f4 0x1425390c0
namespace f4m_1425390c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// MovementMessageJump (src: RTTI)
struct MovementMessageJump {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableIPathFollowerAction;
};

// src: RTTI vtable ??_7MovementMessageJump@@6B@
extern const void* const DAT_143033218[];
// src: RTTI vtable ??_7MovementMessageJump@@6BIPathFollowerAction@@@
extern const void* const DAT_143033258[];
void FUN_142503aa0(void* object);
void FUN_1425540c0(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementMessageJump vtable)
MovementMessageJump* MovementMessageJump_ScalarDeletingDestructor(MovementMessageJump* object, uint32_t flags)
{
    object->vtable = DAT_143033218;
    object->vtableIPathFollowerAction = DAT_143033258;
    FUN_142503aa0(&object->vtableIPathFollowerAction);
    FUN_1425540c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1425390c0

// @f4 0x142539140
namespace f4m_142539140 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
};

class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    MovementMessageJump() : jumpState(0) {}
    virtual ~MovementMessageJump();
    unsigned jumpState;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142539140
MovementMessage* BSTDerivedCreator<MovementMessageJump, MovementMessage>::Create() const
{
    return new MovementMessageJump;
}
}   // namespace f4m_142539140

// @f4 0x1425391b0
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425391b0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void FUN_1425391b0(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1425391b0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x1425391d0
namespace f4m_1425391d0 {
struct DispatchObject1425391d0 { const void* dispatch; };
extern const char DAT_143033358[];
void FUN_1424ef0d0(DispatchObject1425391d0* self);

void FUN_1425391d0(DispatchObject1425391d0* self)
{
    self->dispatch = DAT_143033358;
    FUN_1424ef0d0(self);
}
}   // namespace f4m_1425391d0

// @f4 0x1425391f0
namespace f4m_1425391f0 {
struct DispatchObject1425391f0 { const void* dispatch; };
extern const char DAT_143033388[];
void FUN_1424ef0d0(DispatchObject1425391f0* self);

void FUN_1425391f0(DispatchObject1425391f0* self)
{
    self->dispatch = DAT_143033388;
    FUN_1424ef0d0(self);
}
}   // namespace f4m_1425391f0

// @f4 0x142539210
namespace f4m_142539210 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class MovementArbiter_FUN_14253a2b0
{
public:
    MovementArbiter_FUN_14253a2b0() throw();
    virtual void Dummy0();

    char pad08[0x18 - 0x8];
};

class __declspec(novtable) MovementArbiter : public MovementArbiter_FUN_14253a2b0
{
public:
    MovementArbiter() throw() {}
    virtual void Dummy1();
};

class __declspec(novtable) IMovementQueryDeltas
{
public:
    virtual void Dummy2();
};

class __declspec(novtable) IMovementDeltaStore
{
public:
    virtual void Dummy3();
};

struct DeltaState_FUN_142539d90
{
    DeltaState_FUN_142539d90() throw();

    char pad00[0x60];
};

struct Vec3_142539210
{
    Vec3_142539210() throw() : x(DAT_145c08da0), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

class MovementPostUpdateArbiter : public MovementArbiter, public IMovementQueryDeltas, public IMovementDeltaStore
{
public:
    MovementPostUpdateArbiter() throw();
    virtual void Dummy4();

    char pad28[0x30 - 0x28];
    DeltaState_FUN_142539d90 deltas;    // 0x30
    Vec3_142539210 vec;                 // 0x90
    uint8_t flag;                       // 0x9c
    char pad9d[3];
    uint64_t extra;                     // 0xa0
};

MovementPostUpdateArbiter::MovementPostUpdateArbiter() throw()
{
    flag = 0;
    extra = 0;
}
}   // namespace f4m_142539210

// @f4 0x1425392a0
namespace f4m_1425392a0 {
// Target vftable and the subobject vtables used during teardown.  src: RTTI / vtable layout
extern "C" {
extern char DAT_1430333a8[];
extern char DAT_143033440[];
extern char DAT_143033470[];
extern char DAT_143033358[];
extern char DAT_143033388[];
extern char DAT_146594b18[];
extern char DAT_146594b20[];
void FUN_1424ef0d0(void* obj);
void FUN_14253a2f0(void* obj);
}

struct VTable {
    void* slots[4];
    void (*invoke)(void* self, void* arg);
};

struct Polymorphic {
    VTable* vtable;
};

struct Arbiter {
    VTable* vtable;                 // 0x00
    char reserved0[0x10];           // 0x08
    Polymorphic query;              // 0x18
    Polymorphic store;              // 0x20
    char reserved1[0x78];           // 0x28
    Polymorphic* observer;          // 0xa0
};

// MovementPostUpdateArbiter teardown: release the observer, destroy the two interface subobjects, then the base.
// src: RTTI (??_R0?AVMovementPostUpdateArbiter@@@8) and the vtable it owns
void MovementPostUpdateArbiter_teardown(Arbiter* self) {
    self->vtable = (VTable*)DAT_1430333a8;
    self->query.vtable = (VTable*)DAT_143033440;
    self->store.vtable = (VTable*)DAT_143033470;

    if (self->observer) {
        Polymorphic* observer = self->observer;
        observer->vtable->invoke(observer, DAT_146594b18);
        observer = self->observer;
        observer->vtable->invoke(observer, DAT_146594b20);
        self->observer = NULL;
    }

    self->store.vtable = (VTable*)DAT_143033388;
    FUN_1424ef0d0(&self->store);
    self->query.vtable = (VTable*)DAT_143033358;
    FUN_1424ef0d0(&self->query);

    FUN_14253a2f0(self);
}
}   // namespace f4m_1425392a0

// @f4 0x142539350
namespace f4m_142539350 {
extern int DAT_146594b30;
extern unsigned char DAT_146594b28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03280();

void* FUN_142539350()
{
    if ((DAT_146594b30 & 1) == 0)
    {
        DAT_146594b30 = DAT_146594b30 | 1;
        FUN_141b41d40(DAT_146594b28, "Post Update Arbiter");
        FUN_142936bcc(FUN_142c03280);
    }
    return DAT_146594b28;
}
}   // namespace f4m_142539350

// @f4 0x1425393b0
namespace f4m_1425393b0 {
extern int DAT_146594b30;
extern unsigned char DAT_146594b28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03280();

void* FUN_1425393b0()
{
    if ((DAT_146594b30 & 1) == 0)
    {
        DAT_146594b30 = DAT_146594b30 | 1;
        FUN_141b41d40(DAT_146594b28, "Post Update Arbiter");
        FUN_142936bcc(FUN_142c03280);
    }
    return DAT_146594b28;
}
}   // namespace f4m_1425393b0

// @f4 0x142539410
namespace f4m_142539410 {
extern int DAT_146594b30;
extern unsigned char DAT_146594b28[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142c03280();

void* FUN_142539410()
{
    if ((DAT_146594b30 & 1) == 0)
    {
        DAT_146594b30 = DAT_146594b30 | 1;
        FUN_141b41d40(DAT_146594b28, "Post Update Arbiter");
        FUN_142936bcc(FUN_142c03280);
    }
    return DAT_146594b28;
}
}   // namespace f4m_142539410

// @f4 0x142539470
namespace f4m_142539470 {
// Virtual slot 3: the arbiter's stage index.
unsigned char FUN_142539470()
{
    return 3;
}
}   // namespace f4m_142539470

// @f4 0x142539480
namespace f4m_142539480 {
// Returns a small constant stage index.
unsigned char FUN_142539480()
{
    return 3;
}
}   // namespace f4m_142539480

// @f4 0x142539490
namespace f4m_142539490 {
class MovementPostUpdateArbiter;

extern const void* DAT_146594b18;  // an interface id
extern const void* DAT_146594b20;  // an interface id

struct Registry_142539490 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPostUpdateArbiter's vtable); the function's name is not known. Keeps the registry at +0xA0 and asks it
// for its two interfaces, stored at +0x18 and +0x20.
void FUN_142539490(MovementPostUpdateArbiter* object, Registry_142539490* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142539490**>(bytes + 0xA0) = registry;
    registry->Find(&DAT_146594b18, bytes + 0x18);
    (*reinterpret_cast<Registry_142539490**>(bytes + 0xA0))->Find(&DAT_146594b20, bytes + 0x20);
}
}   // namespace f4m_142539490

// @f4 0x1425394e0
namespace f4m_1425394e0 {
class MovementPostUpdateArbiter;

extern const void* DAT_146594b18;  // an interface id
extern const void* DAT_146594b20;  // an interface id

struct Registry_1425394e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementPostUpdateArbiter's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0xA0 and forgets the registry.
void FUN_1425394e0(MovementPostUpdateArbiter* object)
{
    Registry_1425394e0*& registry = *reinterpret_cast<Registry_1425394e0**>(reinterpret_cast<char*>(object) + 0xA0);
    if (registry) {
        registry->Remove(&DAT_146594b18);
        registry->Remove(&DAT_146594b20);
        registry = 0;
    }
}
}   // namespace f4m_1425394e0

// @f4 0x142539530
namespace f4m_142539530 {
// Polymorphic helper held by the arbiter; the two calls below are virtual slots 3 and 4.
struct PostUpdateHelper {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void collect(void* out) = 0;
    virtual void finish(void* out) = 0;
};

struct MovementPostUpdateArbiter {
    char reserved0[0x10];
    PostUpdateHelper* helper;
    char reserved1[0x58];
    char collected[0xC];
    char finished[0x4];
};

void FUN_142539530(MovementPostUpdateArbiter* self) {
    self->helper->collect(&self->collected);
    return self->helper->finish(&self->finished);
}
}   // namespace f4m_142539530

// @f4 0x142539570
namespace f4m_142539570 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x18];
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    int m50; // +0x50
    uint8_t pad54[0xc];
    int m60; // +0x60
    uint8_t pad64[0xc];
    unsigned char m70; // +0x70
    uint8_t pad71[0xb];
    unsigned char m7c; // +0x7c
    uint8_t pad7d[0xb];
    int m88; // +0x88
    uint8_t pad8c[0x10];
    unsigned char m9c; // +0x9c
};

struct Object2
{
    uint8_t pad0[0xf0];
    __m128 mf0; // +0xf0
    __m128 m100; // +0x100
    int m110; // +0x110
    uint8_t pad114[0xc];
    int m120; // +0x120
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
    virtual void vf4(void*);
};

void FUN_142539570(Object* apArg1, Object2* apArg2)
{
    apArg1->m9c = 0;
    _mm_store_ps((float*)&apArg1->m30, _mm_load_ps((const float*)&apArg2->mf0));
    _mm_store_ps((float*)&apArg1->m40, _mm_load_ps((const float*)&apArg2->m100));
    apArg1->m50 = apArg2->m110;
    apArg1->m60 = apArg2->m120;
    apArg1->m10->vf3(&apArg1->m70);
    apArg1->m10->vf4(&apArg1->m7c);
    apArg1->m88 = apArg2->m120;
}
}   // namespace f4m_142539570

// @f4 0x1425395f0
namespace f4m_1425395f0 {
struct Point3
{
    float x;
    float y;
    float z;

    void CopyFrom(const Point3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct MovementSource
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void GetPosition(Point3& position);
    virtual void GetRotation(Point3& rotation);
};

extern Point3 DAT_145c08da0;

struct MovementPostUpdateArbiter
{
    void* dispatch;
    void* owner;
    MovementSource* source;
    std::aligned_storage<0x18, 8>::type arbitrationState;
    Point3 pendingPosition;
    float pendingPositionWeight;
    Point3 pendingRotation;
    float pendingRotationWeight;
    float positionBlend;
    std::aligned_storage<0xc, 4>::type positionBlendState;
    float rotationBlend;
    std::aligned_storage<0xc, 4>::type rotationBlendState;
    Point3 position;
    Point3 rotation;
    uint32_t updateId;
    std::aligned_storage<0x10, 4>::type updateState;
    bool pendingUpdate;

    void FUN_1425395f0(const uint32_t& id);
};

void MovementPostUpdateArbiter::FUN_1425395f0(const uint32_t& id)
{
    pendingPosition.CopyFrom(DAT_145c08da0);
    pendingRotation.CopyFrom(DAT_145c08da0);
    positionBlend = 0.0f;
    rotationBlend = 0.0f;
    pendingUpdate = false;
    source->GetPosition(position);
    source->GetRotation(rotation);
    updateId = id;
}
}   // namespace f4m_1425395f0

// @f4 0x1425396a0
namespace f4m_1425396a0 {
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	float f34;
	float f38;
	char pad3c[0x4];
	float f40;
	float f44;
	float f48;
	char pad4c[0x4];
	float f50;
	char pad54[0x1c];
	float f70;
	float f74;
	float f78;
	float f7c;
	float f80;
	float f84;
	float f88;
	char pad8c[0x4];
	float f90;
	float f94;
	float f98;
	unsigned char u9c;
};

class Arg1
{

public:
	virtual void V0();
	virtual unsigned __int64 V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual unsigned __int64 V10(unsigned int);
};



void FUN_1425396a0(Object* apThis, Arg1* apArg1)
{
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f70);
	apArg1->V1(apThis->f74);
	apArg1->V1(apThis->f78);
	apArg1->V1(apThis->f7c);
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f88);
	unsigned __int64 r14 = apArg1->V10(apThis->u9c);
	unsigned __int64 v0;
	v0 = r14;
	if (apThis->u9c)
	{
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f94);
	unsigned __int64 r17 = apArg1->V1(apThis->f98);
	v0 = r17;
	}
}
}   // namespace f4m_1425396a0

// @f4 0x1425397e0
namespace f4m_1425397e0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) { x = other.x; y = other.y; z = other.z; return *this; }
};
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void Read(float&);
    virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Slot5();
    virtual void Slot6(); virtual void Slot7(); virtual void Slot8(); virtual void Slot9();
    virtual void ReadFlag(bool&);
    void ReadPoint(NiPoint3& p) { Read(p.x); Read(p.y); Read(p.z); }
};
struct __declspec(align(16)) MovementVector { NiPoint3 value; };
class MovementPostUpdateArbiter {
public:
    virtual void LoadGame(BSPathingStreamRead&);
    char movementInterfaces[40];
    struct StateData {
        MovementVector delta, angle;
        float time;
        char stateInfo[28];
        NiPoint3 previousDelta;
        float previousTime;
        NiPoint3 previousAngle;
    } State;
    NiPoint3 LastDeltaRequested;
    bool bLastDeltaRequestedStored;
};
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x1425397e0
void MovementPostUpdateArbiter::LoadGame(BSPathingStreamRead& arStream) {
    arStream.ReadPoint(State.delta.value);
    arStream.Read(State.time);
    arStream.ReadPoint(State.angle.value);
    arStream.ReadPoint(State.previousDelta);
    arStream.Read(State.previousTime);
    arStream.ReadPoint(State.previousAngle);
    LastDeltaRequested = DAT_145c08da0;
    arStream.ReadFlag(bLastDeltaRequestedStored);
    if (bLastDeltaRequestedStored) arStream.ReadPoint(LastDeltaRequested);
}
}   // namespace f4m_1425397e0

// @f4 0x142539950
namespace f4m_142539950 {
struct Obj {
    char m_pad[0x38];
    float m_value;
};

float FUN_142539950(Obj* self) { return self->m_value; }
}   // namespace f4m_142539950

// @f4 0x142539960
namespace f4m_142539960 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_142539960(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_142539960

// @f4 0x142539970
namespace f4m_142539970 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_142539970(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_142539970

// @f4 0x142539c30
namespace f4m_142539c30 {
// src: REASONED copies three fields and sets the accompanying marker.
void CopyThreeDwordsAndSetMarkerAt7C(uint8_t* fields, const uint32_t* source) {
    *reinterpret_cast<uint32_t*>(fields + 112) = source[0];
    *reinterpret_cast<uint32_t*>(fields + 116) = source[1];
    *reinterpret_cast<uint32_t*>(fields + 120) = source[2];
    fields[124] = 1;
}
}   // namespace f4m_142539c30

// @f4 0x142539c50
namespace f4m_142539c50 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPostUpdateArbiter;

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
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementArbiter>* creator = this;
        FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPostUpdateArbiter, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >(key)
{
}
}   // namespace f4m_142539c50

// @f4 0x142539ca0
namespace f4m_142539ca0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementArbiter;
class MovementPostUpdateArbiter;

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
    bool FUN_1424e9820(BSFixedString& key, IBSTCreator<MovementArbiter>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140f2f950();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter >, BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementArbiter>* creator = this;
    FUN_140f2f950()->creators.FUN_1424e9820(key, creator);
}
}   // namespace f4m_142539ca0

// @f4 0x142539cf0
namespace f4m_142539cf0 {
// Vtables stored into the object during construction.
extern void* DAT_1430334a8;
extern void* DAT_1430334e8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* FUN_140f2f950(CreatorObject* object);
void FUN_1424e9820(void* subobject, void* manager, CreatorObject** owner);
void FUN_14253a3d0(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* FUN_142539cf0(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430334a8;
    CreatorObject* self = object;
    FactoryBase* base = FUN_140f2f950(object);
    FUN_1424e9820(&base->field_08, manager, &self);
    object->vtable = &DAT_1430334e8;
    FUN_14253a3d0(flag, manager);
    return object;
}
}   // namespace f4m_142539cf0

// @f4 0x142539d90
namespace f4m_142539d90 {
struct Object;

struct Object
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    uint8_t padc[0x4];
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    uint8_t pad24[0xc];
    int m30; // +0x30
    uint8_t pad34[0xc];
    float m40; // +0x40
    float m44; // +0x44
    float m48; // +0x48
    float m4c; // +0x4c
    float m50; // +0x50
    float m54; // +0x54
    int m58; // +0x58
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

Object* FUN_142539d90(Object* apArg1)
{
    apArg1->m0 = DAT_145c08da0;
    apArg1->m4 = DAT_145c08da4;
    apArg1->m8 = DAT_145c08da8;
    apArg1->m10 = DAT_145c08da0;
    apArg1->m14 = DAT_145c08da4;
    (&apArg1->m18)[0] = DAT_145c08da8;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    apArg1->m40 = DAT_145c08da0;
    apArg1->m44 = DAT_145c08da4;
    apArg1->m48 = DAT_145c08da8;
    apArg1->m4c = DAT_145c08da0;
    apArg1->m50 = DAT_145c08da4;
    apArg1->m54 = DAT_145c08da8;
    (&apArg1->m58)[0] = 0;
    apArg1->m0 = DAT_145c08da0;
    apArg1->m4 = DAT_145c08da4;
    apArg1->m8 = DAT_145c08da8;
    apArg1->m10 = DAT_145c08da0;
    apArg1->m14 = DAT_145c08da4;
    (&apArg1->m18)[0] = DAT_145c08da8;
    apArg1->m20 = 0;
    apArg1->m30 = 0;
    return apArg1;
}
}   // namespace f4m_142539d90

// @f4 0x142539e90
namespace f4m_142539e90 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302ed88[];
}

void FUN_142539e90(void* self)
{
    *(void**)self = DAT_14302ed88;
}
}   // namespace f4m_142539e90

// @f4 0x142539ea0
namespace f4m_142539ea0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302ed88[];
}

void FUN_142539ea0(void* self)
{
    *(void**)self = DAT_14302ed88;
}
}   // namespace f4m_142539ea0

// @f4 0x142539eb0
namespace f4m_142539eb0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302ed88[];
}

void FUN_142539eb0(void* self)
{
    *(void**)self = DAT_14302ed88;
}
}   // namespace f4m_142539eb0

// @f4 0x142539ec0
namespace f4m_142539ec0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302ed88[];
}

void FUN_142539ec0(void* self)
{
    *(void**)self = DAT_14302ed88;
}
}   // namespace f4m_142539ec0

// @f4 0x142539ef0
namespace f4m_142539ef0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142539ef0(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_142539ef0(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142539ef0

// @f4 0x142539f40
namespace f4m_142539f40 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142539f40(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_142539f40(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142539f40

// @f4 0x142539f90
namespace f4m_142539f90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_142539f90(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::FUN_142539f90(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142539f90

// @f4 0x142539fe0
namespace f4m_142539fe0 {
class MovementArbiter;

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
//   BSTDerivedCreator<MovementPostUpdateArbiter, MovementArbiter>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementArbiter>* BSTDerivedCreator_MovementPostUpdateArbiter_MovementArbiter_ScalarDeletingDestructor(IBSTCreator<MovementArbiter>* object, uint32_t flags)
{
    object->IBSTCreator<MovementArbiter>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142539fe0
