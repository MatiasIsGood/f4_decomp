// src/f4staging/f4blk_141ec0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141ec3030
namespace f4m_141ec3030 {
struct Elem_141ec3030
{
    char pad[0x10];
};

struct Array_141ec3030
{
    Elem_141ec3030* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void FUN_141ec3030(int newSize);
};

extern char DAT_14382a4d0;
void FUN_1414d7140(void* result, void* info, Array_141ec3030* self, int newCapacity, int elemSize);
void FUN_141ec2b50(Elem_141ec3030* e);

void Array_141ec3030::FUN_141ec3030(int newSize)
{
    int capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int grown = capacity * 2;
        int wanted = newSize;
        if (newSize < grown)
            wanted = grown;
        bool result;
        FUN_1414d7140(&result, &DAT_14382a4d0, this, wanted, 0x10);
    }
    int count = newSize - size;
    Elem_141ec3030* e = &data[size];
    for (int i = 0; i < count; ++i)
    {
        if (e)
            FUN_141ec2b50(e);
        ++e;
    }
    size = newSize;
}
}   // namespace f4m_141ec3030

// @f4 0x141ec30e0
namespace f4m_141ec30e0 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And28(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 40) = 0;
    return fields;
}
}   // namespace f4m_141ec30e0

// @f4 0x141ec3100
namespace f4m_141ec3100 {
// src: PC_PDB_2019 0x141ec3100
// void hclContactPointSet::apply(hclSimClothInstance*, float) const (Havok/Cloth/.../hclContactPointSetCpu.cpp):
// pushes every particle with a contact point back out of the contact plane and applies friction to its motion.

class hkMonitorStream;
// hkMonitorStream__m_instance
extern hkThreadLocalData<hkMonitorStream*> DAT_145b02f18;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    static hkMonitorStream& getInstance() { return *DAT_145b02f18.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerBegin(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: Havok (hclSimClothData)
class hclSimClothData : public hkReferencedObject
{
public:
    struct ParticleData
    {
        hkReal m_mass;          // 00
        hkReal m_invMass;       // 04
        hkReal m_radius;        // 08
        hkReal m_friction;      // 0C
    };

    hkStringPtr m_name;                                     // 10
    hkVector4f m_gravity;                                   // 20
    hkReal m_globalDampingPerSecond;                        // 30
    hkArray<ParticleData, hkContainerHeapAllocator> m_particleDatas;  // 38
};

// src: PC_PDB_2019 (hclSimClothInstance)
class hclSimClothInstance : public hkReferencedObject
{
public:
    const hclSimClothData* m_simClothData;                                  // 10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositions;      // 18
    hkArray<hkVector4f, hkContainerHeapAllocator> m_particlePositionsPrevious;  // 28
};

// src: PC_PDB_2019 (hclContactPointSet)
class hclContactPointSet
{
public:
    struct ContactPoint
    {
        hkVector4f m_position;  // 00
        hkVector4f m_normal;    // 10
        hkVector4f m_velocity;  // 20
    };

    void apply(hclSimClothInstance* simClothInstance, float timeStep) const;

    ContactPoint* m_contactPoints;          // 00
    unsigned short* m_particleIndices;      // 08
    hkBool* m_contactEnabled;               // 10
    hkBool* m_particlePinched;              // 18
    char* m_contactPinchPriority;           // 20
    int m_numContactPoints;                 // 28
};

void hclContactPointSet::apply(hclSimClothInstance* simClothInstance, float timeStep) const
{
    hkMonitorStream::getInstance().timerBegin("TtSolve Contacts");

    const ContactPoint* contactPoint = m_contactPoints;
    const unsigned short* particleIndex = m_particleIndices;
    const hclSimClothData* simClothData = simClothInstance->m_simClothData;

    for (int i = 0; i < m_numContactPoints; ++i, ++contactPoint, ++particleIndex)
    {
        hkMath::prefetch128(contactPoint + 4);

        const int particle = *particleIndex;

        hkVector4f contactPosition;
        contactPosition.setAddMul(contactPoint->m_position, contactPoint->m_velocity, hkSimdFloat32(0.0f));

        hkVector4f diff;
        diff.setSub(simClothInstance->m_particlePositions[particle], contactPosition);
        const hkSimdFloat32 distance = diff.dot<3>(contactPoint->m_normal) - hkSimdFloat32(simClothData->m_particleDatas[particle].m_radius);

        if (distance.isSignBitSet())
        {
            simClothInstance->m_particlePositions[particle].addMul(contactPoint->m_normal, -distance);

            const hkSimdFloat32 dt(timeStep);
            hkVector4f velocity;
            velocity.setSub(simClothInstance->m_particlePositions[particle], simClothInstance->m_particlePositionsPrevious[particle]);
            velocity.subMul(contactPoint->m_velocity, dt);

            const hkSimdFloat32 normalVelocity = contactPoint->m_normal.dot<3>(velocity);
            hkVector4f tangentVelocity;
            tangentVelocity.setAddMul(velocity, contactPoint->m_normal, -normalVelocity);
            tangentVelocity.mul(hkSimdFloat32(simClothInstance->m_simClothData->m_particleDatas[particle].m_friction));
            simClothInstance->m_particlePositionsPrevious[particle].add(tangentVelocity);
        }
    }

    hkMonitorStream::getInstance().timerBegin("Et");
}
}   // namespace f4m_141ec3100

// @f4 0x141ec3320
namespace f4m_141ec3320 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141ec3770(void* mem, void* arg);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct_141ec3320(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    void* mem = router->m_heap->blockAlloc(0x90);
    return mem ? FUN_141ec3770(mem, arg) : 0;
}
}   // namespace f4m_141ec3320

// @f4 0x141ec3370
namespace f4m_141ec3370 {
class hclShape;

class hclCollidable : public hkReferencedObject
{
public:
    void implicitSet(const hkTransformf& goal, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity, float timeStep);

    hkStringPtr m_name;                         // 10
    hkTransformf m_transform;                   // 20
    hkVector4f m_linearVelocity;                // 60
    hkVector4f m_angularVelocity;               // 70
    hkBool m_pinchDetectionEnabled;             // 80
    char m_pinchDetectionPriority;              // 81
    float m_pinchDetectionRadius;               // 84
    const hclShape* m_shape;                    // 88
};

// src: PC_PDB_2019 0x141ec3370
void hclCollidable::implicitSet(const hkTransformf& goal, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity, float timeStep)
{
    // Step the goal back by one time step to get the current transform.
    m_transform.getTranslation().setAddMul(goal.getTranslation(), linearVelocity, -timeStep);

    const hkReal angularSpeed = angularVelocity.length<3>().getReal();
    if (angularSpeed > 0.0f)
    {
        hkVector4f axis;
        axis.setMul(angularVelocity, 1.0f / angularSpeed);

        hkQuaternionf currentRot;
        currentRot.set(goal.getRotation());

        hkQuaternionf backwardRot;
        backwardRot.setAxisAngle(axis, -(angularSpeed * timeStep));

        hkQuaternionf goalRot;
        goalRot.setMul(backwardRot, currentRot);
        m_transform.getRotation().set(goalRot);
    }
    else
    {
        m_transform.setRotation(goal.getRotation());
    }

    m_linearVelocity = linearVelocity;
    m_angularVelocity = angularVelocity;
}
}   // namespace f4m_141ec3370

// @f4 0x141ec3520
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141ec3520 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class hclCollidable : public hkReferencedObject {
    hkStringPtr m_name;
    hkTransformf m_transform;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
public:
    void implicitSet(const hkTransformf& goal, const hkTransformf& transform, float timeStep, bool normalize);
};

// src: PC_PDB_2019 0x141ec3520
void hclCollidable::implicitSet(const hkTransformf& goal, const hkTransformf& transform, float timeStep, bool normalize)
{
    m_transform = transform;
    m_linearVelocity.setSub(goal.getTranslation(), transform.getTranslation());
    hkQuaternionf goalRot(goal.getRotation());
    hkQuaternionf currentRot(m_transform.getRotation());
    goalRot.normalize();
    currentRot.normalize();
    hkQuaternionf diff;
    diff.setMulInverse(goalRot, currentRot);
    const float angle = diff.getAngle();
    if (angle > 0.0f && diff.m_vec.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        diff.getAxis(m_angularVelocity);
        hkVector4f angularSpeed;
        angularSpeed.setAll(angle / timeStep);
        m_angularVelocity.mul(angularSpeed);
    } else {
        m_angularVelocity.setZero();
    }
    hkVector4f inverseTimeStep;
    inverseTimeStep.setAll(1.0f / timeStep);
    m_linearVelocity.mul(inverseTimeStep);
}
}   // namespace f4m_141ec3520
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141ec3770
namespace f4m_141ec3770 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m80;
    unsigned char m81;
    uint8_t pad82[0x2];
    int m84;
    void* m88;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    __m128 m20;
    __m128 m30;
    __m128 m40;
    __m128 m50;
    __m128 m60;
    __m128 m70;
    unsigned char m80;
    unsigned char m81;
    uint8_t pad82[0x2];
    int m84;
    void* m88;
};

extern unsigned char DAT_142e45bb8[];
void FUN_1414b0100(void*);
void FUN_1414b0210(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* FUN_141ec3770(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142e45bb8;
    FUN_1414b0100(&apArg1->m10);
    void* handle = apArg2->m88;
    apArg1->m88 = handle;
    HkAddReference(handle);
    apArg1->m20 = apArg2->m20;
    apArg1->m30 = apArg2->m30;
    apArg1->m40 = apArg2->m40;
    apArg1->m50 = apArg2->m50;
    apArg1->m60 = apArg2->m60;
    apArg1->m70 = apArg2->m70;
    FUN_1414b0210(&apArg1->m10, &apArg2->m10);
    apArg1->m80 = apArg2->m80;
    apArg1->m81 = apArg2->m81;
    apArg1->m84 = apArg2->m84;
    return apArg1;
}
}   // namespace f4m_141ec3770

// @f4 0x141ec3850
namespace f4m_141ec3850 {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};
extern void* DAT_142e9d278[];

Object* FUN_141ec3850(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 0xa;
	apThis->pVtable = DAT_142e9d278;
	return apThis;
}
}   // namespace f4m_141ec3850

// @f4 0x141ec3870
namespace f4m_141ec3870 {
struct Self141ec3870 {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self141ec3870* FUN_141ec3870(Self141ec3870* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace f4m_141ec3870

// @f4 0x141ec3880
namespace f4m_141ec3880 {
extern "C" void* DAT_142e86af8;

struct hclShape_141ec3880 {
    void* vftable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" hclShape_141ec3880* FUN_141ec3880(hclShape_141ec3880* self, uint32_t arg)
{
    void* vt = &DAT_142e86af8;
    self->unk08 = 0xffff0001U;
    self->vftable = vt;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk10 = arg;
    return self;
}
}   // namespace f4m_141ec3880

// @f4 0x141ec38a0
namespace f4m_141ec38a0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void FUN_141ec38a0(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141ec38a0

// @f4 0x141ec38b0
namespace f4m_141ec38b0 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *DAT_145b02960.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void FUN_141ec38b0(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace f4m_141ec38b0

// @f4 0x141ec3900
namespace f4m_141ec3900 {
extern const void* const DAT_142c4a7c0[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02960;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclPointContactPlanesShape; REASONED destroys the object and conditionally releases its storage.
void* DeletehclPointContactPlanesShape(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 32 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(DAT_145b02960));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace f4m_141ec3900

// @f4 0x141ec3970
namespace f4m_141ec3970 {
class hclPointContactPlanesShape;

hclPointContactPlanesShape* FUN_141ec3970(hclPointContactPlanesShape* self)
{
    return self;
}
}   // namespace f4m_141ec3970

// @f4 0x141ec3980
namespace f4m_141ec3980 {
struct Obj_141ec3980 {
    uint8_t unk00[0x18];
    const __m128* data;
};

void FUN_141ec3980(
    Obj_141ec3980* obj,
    const __m128* inMat,
    const __m128* offset,
    const uint16_t* idx,
    __m128* outMat,
    __m128* tmpMat,
    __m128* outVec)
{
    tmpMat[0] = obj->data[idx[0]];
    tmpMat[1] = obj->data[idx[1]];
    tmpMat[2] = obj->data[idx[2]];
    tmpMat[3] = obj->data[idx[3]];

    __m128 m0 = _mm_mul_ps(inMat[0], tmpMat[0]);
    __m128 m1 = _mm_mul_ps(inMat[1], tmpMat[1]);
    __m128 m2 = _mm_mul_ps(inMat[2], tmpMat[2]);
    __m128 m3 = _mm_mul_ps(inMat[3], tmpMat[3]);

    __m128 t0 = _mm_shuffle_ps(m0, m1, 0x44);
    __m128 t1 = _mm_shuffle_ps(m0, m1, 0xEE);
    __m128 t2 = _mm_shuffle_ps(m2, m3, 0x44);
    __m128 t3 = _mm_shuffle_ps(m2, m3, 0xEE);

    __m128 sum = _mm_add_ps(_mm_shuffle_ps(t0, t2, 0xDD), _mm_shuffle_ps(t0, t2, 0x88));
    sum = _mm_add_ps(_mm_shuffle_ps(t1, t3, 0x88), sum);
    *outVec = sum;

    __m128 w23 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[2], tmpMat[2], 0xFF), _mm_shuffle_ps(tmpMat[3], tmpMat[3], 0xFF));
    __m128 w01 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[0], tmpMat[0], 0xFF), _mm_shuffle_ps(tmpMat[1], tmpMat[1], 0xFF));
    __m128 w = _mm_movelh_ps(w01, w23);
    __m128 r = _mm_add_ps(w, sum);
    *outVec = r;
    r = _mm_add_ps(*offset, r);
    *outVec = r;

    outMat[0] = _mm_sub_ps(inMat[0], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x00), tmpMat[0]));
    outMat[1] = _mm_sub_ps(inMat[1], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x55), tmpMat[1]));
    outMat[2] = _mm_sub_ps(inMat[2], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xAA), tmpMat[2]));
    outMat[3] = _mm_sub_ps(inMat[3], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xFF), tmpMat[3]));
}
}   // namespace f4m_141ec3980

// @f4 0x141ec3ad0
namespace f4m_141ec3ad0 {
struct Obj_141ec3980 {
    uint8_t unk00[0x18];
    const __m128* data;
};

void FUN_141ec3ad0(
    Obj_141ec3980* obj,
    const __m128* inMat,
    const __m128* offset,
    const uint16_t* idx,
    __m128* outMat,
    __m128* tmpMat,
    __m128* outVec)
{
    tmpMat[0] = obj->data[idx[0]];
    tmpMat[1] = obj->data[idx[1]];
    tmpMat[2] = obj->data[idx[2]];
    tmpMat[3] = obj->data[idx[3]];

    __m128 m0 = _mm_mul_ps(inMat[0], tmpMat[0]);
    __m128 m1 = _mm_mul_ps(inMat[1], tmpMat[1]);
    __m128 m2 = _mm_mul_ps(inMat[2], tmpMat[2]);
    __m128 m3 = _mm_mul_ps(inMat[3], tmpMat[3]);

    __m128 t0 = _mm_shuffle_ps(m0, m1, 0x44);
    __m128 t1 = _mm_shuffle_ps(m0, m1, 0xEE);
    __m128 t2 = _mm_shuffle_ps(m2, m3, 0x44);
    __m128 t3 = _mm_shuffle_ps(m2, m3, 0xEE);

    __m128 sum = _mm_add_ps(_mm_shuffle_ps(t0, t2, 0xDD), _mm_shuffle_ps(t0, t2, 0x88));
    sum = _mm_add_ps(_mm_shuffle_ps(t1, t3, 0x88), sum);
    *outVec = sum;

    __m128 w23 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[2], tmpMat[2], 0xFF), _mm_shuffle_ps(tmpMat[3], tmpMat[3], 0xFF));
    __m128 w01 = _mm_unpacklo_ps(_mm_shuffle_ps(tmpMat[0], tmpMat[0], 0xFF), _mm_shuffle_ps(tmpMat[1], tmpMat[1], 0xFF));
    __m128 w = _mm_movelh_ps(w01, w23);
    __m128 r = _mm_add_ps(w, sum);
    *outVec = r;
    r = _mm_add_ps(*offset, r);
    *outVec = r;

    outMat[0] = _mm_sub_ps(inMat[0], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x00), tmpMat[0]));
    outMat[1] = _mm_sub_ps(inMat[1], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0x55), tmpMat[1]));
    outMat[2] = _mm_sub_ps(inMat[2], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xAA), tmpMat[2]));
    outMat[3] = _mm_sub_ps(inMat[3], _mm_mul_ps(_mm_shuffle_ps(outVec[0], outVec[0], 0xFF), tmpMat[3]));
}
}   // namespace f4m_141ec3ad0

// @f4 0x141ec3c80
namespace f4m_141ec3c80 {
struct Vector4Table_141ec3c80
{
    uint8_t unk00[0x18];
    __m128* values;
};

void FUN_141ec3c80(Vector4Table_141ec3c80* table, const __m128* lhs, const __m128* addend, uint16_t index, __m128* outDelta, __m128* outTranslation, __m128* outBlend)
{
    __m128 selected = table->values[index];
    *outTranslation = selected;

    __m128 product = _mm_mul_ps(*lhs, selected);
    __m128 swapped = _mm_unpackhi_ps(product, selected);
    product = _mm_shuffle_ps(product, swapped, 0xc4);

    __m128 half = _mm_shuffle_ps(product, product, 0x4e);
    half = _mm_add_ps(half, product);
    __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
    quarter = _mm_add_ps(quarter, half);
    quarter = _mm_add_ps(quarter, *addend);

    *outBlend = quarter;

    __m128 delta = _mm_sub_ps(*lhs, _mm_mul_ps(*outTranslation, quarter));
    *outDelta = delta;
}
}   // namespace f4m_141ec3c80

// @f4 0x141ec3ce0
namespace f4m_141ec3ce0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_141ec3ce0(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_141ec3ce0

// @f4 0x141ec3d00
namespace f4m_141ec3d00 {
extern "C" __m128 DAT_142e9d3b0;

extern "C" __m128 FUN_141ec3d00(__m128* self)
{
    __m128 xmm3 = DAT_142e9d3b0;
    __m128 xmm4 = *self;
    __m128 xmm2 = _mm_sub_ps(xmm4, xmm3);
    __m128i xmm0i = _mm_slli_epi32(_mm_castps_si128(xmm4), 1);
    xmm0i = _mm_srli_epi32(xmm0i, 1);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_add_ps(xmm2, xmm3);
    xmm2 = _mm_sub_ps(xmm2, xmm3);
    __m128 xmm0 = _mm_castsi128_ps(xmm0i);
    xmm3 = _mm_cmplt_ps(xmm3, xmm0);
    xmm0 = xmm4;
    xmm4 = _mm_and_ps(xmm4, xmm3);
    xmm0 = _mm_cmplt_ps(xmm0, xmm2);
    __m128 xmm1 = _mm_cvtepi32_ps(_mm_castps_si128(xmm0));
    xmm0 = xmm3;
    xmm1 = _mm_add_ps(xmm1, xmm2);
    xmm0 = _mm_andnot_ps(xmm0, xmm1);
    xmm0 = _mm_or_ps(xmm0, xmm4);
    return xmm0;
}
}   // namespace f4m_141ec3d00

// @f4 0x141ec3d50
namespace f4m_141ec3d50 {
struct Bool_141ec3d50 {
    char value;
    Bool_141ec3d50(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is at most 5.
Bool_141ec3d50 FUN_141ec3d50(uint32_t kind)
{
    return Bool_141ec3d50(kind <= 5);
}
}   // namespace f4m_141ec3d50

// @f4 0x141ec3d70
namespace f4m_141ec3d70 {
struct Bool_141ec3d70 {
    char value;
    Bool_141ec3d70(bool b) : value(b) {}
};

// Answers (as a one-byte boolean returned by value) whether the kind is 0 or 1.
Bool_141ec3d70 FUN_141ec3d70(uint32_t kind)
{
    return Bool_141ec3d70(kind <= 1);
}
}   // namespace f4m_141ec3d70
