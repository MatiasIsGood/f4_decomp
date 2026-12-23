// src/f4staging/f4blk_140fe0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fe83b0
namespace f4m_140fe83b0 {
extern "C" void FUN_140d72190(void* a, void* b);
extern "C" void FUN_140d7d980(void* self);

extern "C" void FUN_140fe83b0(void** self, void** a, void* b)
{
    void* obj = *self;
    if (obj != nullptr && *a != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void(*Fn)(void*, void*, uint8_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x650 / 8]);
        fn(obj, b, 1);
        FUN_140d72190(*self, *a);
        FUN_140d7d980(*self);
    }
}
}   // namespace f4m_140fe83b0

// @f4 0x140fe8410
namespace f4m_140fe8410 {
struct Arg1;
struct Type1_0;
struct Object;
class Type3_0;
struct Localm18;

struct Arg1
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xd0];
	float fd0;
	float fd4;
	float fd8;
};

struct Object
{
	Type3_0* p0;
};

class Type3_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202(void*, unsigned char);
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
};

extern unsigned __int64 DAT_1458cd038;
unsigned char FUN_140769830(unsigned __int64, Type3_0*, Type1_0*, float, void*);
void FUN_140d72190(Type3_0*, Type1_0*);
void FUN_140d7d980(Type3_0*);

void FUN_140fe8410(Object* apThis, Arg1* apArg1, float afArg2)
{
	Localm18 kLocalm18;
	unsigned char r0 = FUN_140769830(DAT_1458cd038, apThis->p0, apArg1->p0, afArg2, &kLocalm18);
	if (!(unsigned char)r0)
	{
	Type1_0* v0 = apArg1->p0;
	kLocalm18.f0 = apArg1->p0->fd0;
	float v1 = v0->fd4;
	kLocalm18.f4 = v1;
	float v2 = v0->fd8;
	kLocalm18.f8 = v2;
	}
	Type3_0* v3 = apThis->p0;
	if (v3)
	{
	if (apArg1->p0)
	{
	v3->V202(&kLocalm18, 1);
	FUN_140d72190(apThis->p0, apArg1->p0);
	FUN_140d7d980(apThis->p0);
	}
	}
}
}   // namespace f4m_140fe8410

// @f4 0x140fe8680
namespace f4m_140fe8680 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_140fe8680;
struct Object2_140fe8680;

struct Object_140fe8680
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2_140fe8680
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2_140fe8680* DAT_1458e2a30;
extern int DAT_1437b3168;
void FUN_140436010(void*);
void FUN_140436040(void*);

void FUN_140fe8680(Object_140fe8680* apArg1)
{
    if (apArg1->m8 == DAT_1437b3168)
    {
        if ((*(unsigned char*)&apArg1->m8) != 0)
        {
            if (DAT_1458e2a30 != 0)
            {
                FUN_140436010(&DAT_1458e2a30->m10);
                return;
            }
            FUN_140436010(DAT_1458e2a30);
            return;
        }
        if (DAT_1458e2a30 != 0)
        {
            FUN_140436040(&DAT_1458e2a30->m10);
            return;
        }
        FUN_140436040(DAT_1458e2a30);
        return;
    }
}
}   // namespace f4m_140fe8680

// @f4 0x140fe86e0
namespace f4m_140fe86e0 {
struct Object_140fe86e0;
struct Object2_140fe86e0;
struct Object3_140fe86e0;
struct Object4_140fe86e0;

struct Object_140fe86e0
{
    Object2_140fe86e0* m0; // +0x0
};

struct Object2_140fe86e0
{
    int m0; // +0x0
    int m4; // +0x4
    uint8_t pad8[0x11a];
    unsigned char m122; // +0x122
};

struct Object3_140fe86e0
{
    Object4_140fe86e0* m0; // +0x0
};

struct Object4_140fe86e0
{
    void* m0; // +0x0
};


void* FUN_1402bfcd0(void*, void*);

bool FUN_140fe86e0(Object3_140fe86e0* apArg1, Object_140fe86e0* apArg2)
{
    if (((apArg2->m0->m4 != 0xb && apArg2->m0->m4 != 5) && (apArg2->m0->m122 & 1) == 0) && (void*)apArg2->m0 != (void*)apArg1->m0->m0)
    {
        void* value4 = apArg2->m0;
        Object4_140fe86e0* value5 = apArg1->m0;
        void* value6 = apArg1->m0->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            void* value2 = apArg1->m0;
            void* value3 = apArg1->m0->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m0);
            value4 = value;
            value5 = (Object4_140fe86e0*)value2;
            value6 = value3;
        }
        value5->m0 = value4;
        FUN_1402bfcd0(value6, value5);
    }
    return (apArg1->m0->m0 == 0);
}
}   // namespace f4m_140fe86e0

// @f4 0x140fe8990
namespace f4m_140fe8990 {
struct PhysicsWorld;
struct PhysicsSystem;
struct CollisionObject;
class ProjectileLaunchData;
struct PhysicsSystemData;
class Projectile;
template <class T> class NiPointer;

extern __declspec(thread) int32_t DAT_146a8c9c0;
extern uint32_t DAT_145b02960;
extern unsigned char DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern unsigned char DAT_14382a4d0;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern void FUN_141b0f450(void* manager, int32_t* state);
extern void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);
extern void* FUN_140125080(size_t size);
extern Projectile* FUN_140fa20c0(void* storage, const ProjectileLaunchData* setup);
extern Projectile* FUN_140fa4350(void* storage, const ProjectileLaunchData* setup);
extern Projectile* FUN_140fc3220(void* storage, const ProjectileLaunchData* setup);
extern NiPointer<Projectile>* FUN_1403587b0(NiPointer<Projectile>* pointer, Projectile* projectile);
extern PhysicsSystemData* FUN_14005de80(void* storage);
extern PhysicsSystem* FUN_141d83b60(void* storage, PhysicsSystemData* data);
extern CollisionObject* FUN_141d7eff0(void* storage, uint32_t flags, PhysicsSystem* system);
extern uint32_t FUN_140fd2290(Projectile* projectile);
extern void FUN_140fce860(Projectile* projectile, CollisionObject* collision);
extern void FUN_140fd08f0(Projectile* projectile, void* launchPosition);
extern const void* FUN_140fce280(Projectile* projectile);
extern PhysicsWorld* FUN_1403b49a0(void* worldOwner);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t category) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = category;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

static inline void* Allocate(size_t size, uint32_t alignment, bool aligned) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, alignment, aligned);
}

struct ReferenceHandle {
    const uintptr_t* dispatch;
    volatile long references;
    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(ReferenceHandle*);
            reinterpret_cast<Destroy>(dispatch[1])(this);
        }
    }
};

struct HavokReference {
    const uintptr_t* dispatch;
    union {
        volatile long sizeAndCount;
        struct {
            uint16_t count;
            uint16_t allocationSize;
        } parts;
    };

    void Retain() {
        if (parts.allocationSize != 0) {
            long previous;
            long replacement;
            do {
                previous = sizeAndCount;
                replacement = (previous & ~0xffff) | ((static_cast<uint32_t>(previous) + 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&sizeAndCount, replacement, previous) != previous);
        }
    }

    void Release() {
        if (parts.allocationSize != 0) {
            long previous;
            long replacement;
            do {
                previous = sizeAndCount;
                replacement = (previous & ~0xffff) | ((static_cast<uint32_t>(previous) - 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&sizeAndCount, replacement, previous) != previous);
            if (static_cast<uint16_t>(replacement) == 0) {
                typedef void (*Destroy)(HavokReference*);
                reinterpret_cast<Destroy>(dispatch[3])(this);
            }
        }
    }
};

class Projectile {
public:
    const uintptr_t* dispatch;

    template<class T>
    T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }

    ReferenceHandle& Handle() { return Field<ReferenceHandle>(0x20); }
    void* LaunchPosition() { return &Field<float>(0xd0); }
    float& LaunchLimit() { return Field<float>(0x220); }
    uint32_t& SimulationState() { return Field<uint32_t>(0x228); }
    uint64_t& RuntimeFlags() { return Field<uint64_t>(0x260); }

    void AttachToWorld(void* worldOwner) {
        typedef void (*Attach)(Projectile*, void*);
        reinterpret_cast<Attach>(dispatch[0x5f8 / sizeof(uintptr_t)])(this, worldOwner);
    }

    uint32_t CollisionLayer() {
        typedef uint32_t (*Layer)(Projectile*);
        return reinterpret_cast<Layer>(dispatch[0x700 / sizeof(uintptr_t)])(this);
    }

    HavokReference* CollisionShape() {
        typedef HavokReference* (*Shape)(Projectile*);
        return reinterpret_cast<Shape>(dispatch[0x708 / sizeof(uintptr_t)])(this);
    }
};

template <class T>
class NiPointer {
public:
    T* object;

    void Clear() {
        T* previous = object;
        if (previous) {
            object = 0;
            previous->Handle().Release();
        }
    }
    void Reset(T* replacement) {
        if (object != replacement) {
            T* previous = object;
            if (replacement)
                _InterlockedIncrement(&replacement->Handle().references);
            object = replacement;
            if (previous)
                previous->Handle().Release();
        }
    }
};

struct HavokArrayStorage {
    void* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

extern void FUN_1414d7200(void* allocator, HavokArrayStorage* array, uint32_t elementSize);
extern void FUN_1414db1e0(void* body);
extern void FUN_1414b0880(void* material);

template<class T>
struct HavokArray {
    HavokArrayStorage storage;

    T* EndSlot() {
        if (storage.count == static_cast<int32_t>(storage.capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(&DAT_14382a4d0, &storage, sizeof(T));
        return static_cast<T*>(storage.entries) + storage.count;
    }

    T& operator[](int32_t index) { return static_cast<T*>(storage.entries)[index]; }
};

struct __declspec(align(16)) PhysicsMaterial {
    unsigned char properties[0x50];
};

struct MotionId {
    uint32_t value;
    explicit MotionId(uint32_t v) { value = v; }
    MotionId& operator=(const MotionId& other) { value = other.value; return *this; }
    static const MotionId Invalid() { return MotionId(0x7fffffff); }
};

struct __declspec(align(16)) PhysicsBodyInfo {
    HavokReference* shape;
    uint32_t bodyId;
    MotionId motionId;
    uint8_t qualityId;
    uint8_t flags;
    uint16_t materialId;
    uint32_t collisionFilter;
    unsigned char settings[0x48];
};

struct PhysicsSystemData : HavokReference {
    HavokArray<PhysicsMaterial> materials;
    HavokArrayStorage motionProperties;
    HavokArrayStorage motions;
    HavokArray<PhysicsBodyInfo> bodies;
    HavokArrayStorage constraints;
    HavokArray<HavokReference*> referencedObjects;
};

struct HavokHeap {
    const uintptr_t* dispatch;

    void* Allocate(uint32_t size) {
        typedef void* (*AllocateBlock)(HavokHeap*, uint32_t);
        return reinterpret_cast<AllocateBlock>(dispatch[1])(this, size);
    }
};

struct HavokMemoryRouter {
    HavokHeap& Heap() {
        return **reinterpret_cast<HavokHeap**>(reinterpret_cast<char*>(this) + 0x58);
    }
};

struct WorldState {
    void* CurrentWorldOwner() {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0xb8);
    }
};

extern WorldState* DAT_145aa4388;

struct CollisionObject {
    const uintptr_t* dispatch;

    void Attach(void* worldOwner) {
        typedef void (*AttachToWorld)(CollisionObject*, PhysicsWorld*);
        if (worldOwner && FUN_1403b49a0(worldOwner)) {
            const uintptr_t* methods = dispatch;
            PhysicsWorld* world = FUN_1403b49a0(worldOwner);
            reinterpret_cast<AttachToWorld>(methods[0x170 / sizeof(uintptr_t)])(this, world);
        }
    }
};

class BGSProjectile {
public:
    enum BGSProjectileFlags {
        kMissile = 0x10000,
        kBeam = 0x40000,
        kArrow = 0x400000
    };
};

namespace VATSUtils {
void CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags aeMotionType, ProjectileLaunchData& arLaunchData,
                                NiPointer<Projectile>& aspProjectile);
}

// src: PC_PDB_2019 0x140fe8990
void VATSUtils::CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags aeMotionType,
                                           ProjectileLaunchData& arLaunchData, NiPointer<Projectile>& aspProjectile) {

    AllocationContext projectileContext;
    projectileContext.Enter(0x6a);
    aspProjectile.Reset(0);

    void* worldOwner = DAT_145aa4388->CurrentWorldOwner();
    if (worldOwner) {
        switch (aeMotionType) {
        case BGSProjectile::kMissile: {
            void* storage = Allocate(0x2c0, 16, true);
            aspProjectile.Reset(storage ? FUN_140fc3220(storage, &arLaunchData) : 0);
            break;
        }
        case BGSProjectile::kBeam: {
            void* storage = Allocate(0x380, 16, true);
            Projectile* projectile = storage ? FUN_140fa4350(storage, &arLaunchData) : 0;
            FUN_1403587b0(&aspProjectile, projectile);
            aspProjectile.object->RuntimeFlags() |= 1;
            break;
        }
        case BGSProjectile::kArrow: {
            void* storage = FUN_140125080(0x2d0);
            FUN_1403587b0(&aspProjectile, storage ? FUN_140fa20c0(storage, &arLaunchData) : 0);
            break;
        }
        }
    }

    if (aspProjectile.object) {
        aspProjectile.object->AttachToWorld(worldOwner);
        aspProjectile.object->SimulationState() = 0;
        aspProjectile.object->RuntimeFlags() |= 0x20000;
        aspProjectile.object->RuntimeFlags() |= 0x100000;
        aspProjectile.object->RuntimeFlags() |= 0x200000;
        HavokReference* shape = aspProjectile.object->CollisionShape();

        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(DAT_145b02960));
        void* dataStorage = router->Heap().Allocate(0x78);
        PhysicsSystemData* data = dataStorage ? FUN_14005de80(dataStorage) : 0;
        PhysicsBodyInfo* bodySlot = data->bodies.EndSlot();
        if (bodySlot)
            FUN_1414db1e0(bodySlot);
        PhysicsBodyInfo& body = data->bodies[data->bodies.storage.count++];
        Projectile* projectile = aspProjectile.object;
        const uint32_t layer = projectile->CollisionLayer();
        body.collisionFilter = (layer << 16) | FUN_140fd2290(projectile);
        body.motionId = MotionId::Invalid();
        body.shape = shape;
        body.materialId = static_cast<uint16_t>(data->materials.storage.count);

        PhysicsMaterial* materialSlot = data->materials.EndSlot();
        if (materialSlot)
            FUN_1414b0880(materialSlot);
        ++data->materials.storage.count;

        if (shape)
            shape->Retain();
        HavokReference** shapeSlot = data->referencedObjects.EndSlot();
        if (shapeSlot) {
            if (shape)
                shape->Retain();
            *shapeSlot = shape;
        }
        ++data->referencedObjects.storage.count;
        if (shape)
            shape->Release();

        void* systemStorage = Allocate(0x28, 0, false);
        PhysicsSystem* system = systemStorage ? FUN_141d83b60(systemStorage, data) : 0;
        data->Release();

        AllocationContext collisionContext;
        collisionContext.Enter(0x41);
        void* collisionStorage = Allocate(0x30, 0, false);
        CollisionObject* collision = collisionStorage ? FUN_141d7eff0(collisionStorage, 0, system) : 0;
        FUN_140fce860(aspProjectile.object, collision);
        collision->Attach(worldOwner);
        collisionContext.Leave();

        FUN_140fd08f0(aspProjectile.object, aspProjectile.object->LaunchPosition());
        const void* projectileBase = FUN_140fce280(aspProjectile.object);
        const float limit = *reinterpret_cast<const float*>(static_cast<const char*>(projectileBase) + 0xcc);
        float clamped = 10000.0f;
        if (!(limit > clamped))
            clamped = limit >= 0.0f ? limit : 0.0f;
        aspProjectile.object->LaunchLimit() = clamped;
    }

    projectileContext.Leave();
}
}   // namespace f4m_140fe8990
