// src/f4staging/f4blk_141f90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141f9b100
namespace f4m_141f9b100 {
class hknpMotion
{
public:
    void getAngularVelocity(hkVector4f& angularVelocityOut) const;

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    unsigned int m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
};

class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorType
    {
        HK_RIGID_BODY,
        HK_KEYFRAMED_RIGID_BODY,
        HK_NO_GRAVITY_RIGID_BODY
    };

    enum hkpAccumulatorContext
    {
        ACCUMULATOR_CONTEXT_BUILD_JACOBIANS,
        ACCUMULATOR_CONTEXT_SOLVER
    };

    unsigned char m_type;
    unsigned char m_context;
    unsigned short m_pad02;
    unsigned int m_deactivationClass;
    float m_gravityFactor;
    unsigned int m_pad0c;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel;
    hkVector4f m_invMasses;
    hkVector4f m_scratch0;
    hkVector4f m_scratch1;
    hkVector4f m_scratch2;
    hkVector4f m_scratch3;
};

class hknpVehicleInstance
{
protected:
    void buildAccumulator(hknpMotion const& motion, hkTransformf const& transform, hkpVelocityAccumulator& accumulatorOut);
};

// src: PC_PDB_2019 0x141f9b100
void hknpVehicleInstance::buildAccumulator(hknpMotion const& motion, hkTransformf const& transform, hkpVelocityAccumulator& accumulatorOut)
{
    accumulatorOut.m_type = hkpVelocityAccumulator::HK_RIGID_BODY;
    accumulatorOut.m_context = hkpVelocityAccumulator::ACCUMULATOR_CONTEXT_BUILD_JACOBIANS;

    hkMatrix3f invRot;
    invRot._setTranspose(transform.getRotation());
    accumulatorOut.m_scratch0 = invRot.getColumn<0>();
    accumulatorOut.m_scratch1 = invRot.getColumn<1>();
    accumulatorOut.m_scratch2 = invRot.getColumn<2>();

    accumulatorOut.m_invMasses.load<4>(motion.m_inverseInertia);
    accumulatorOut.m_linearVel = motion.m_linearVelocity;
    accumulatorOut.m_scratch3 = motion.m_centerOfMassAndMassFactor;

    motion.getAngularVelocity(accumulatorOut.m_angularVel);

    accumulatorOut.m_gravityFactor = 1.0f;
    accumulatorOut.m_deactivationClass = 0;
}
}   // namespace f4m_141f9b100

// @f4 0x141f9b190
namespace f4m_141f9b190 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check (stand-in name)
struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId { int m_serialAndIndex; };
struct hknpMotionId { int m_value; };

struct hknpBody
{
    char pad00[0x68];
    hknpMotionId m_motionId;    // 0x68
    char pad6c[0x90 - 0x6c];
};

struct hknpMotion
{
    char pad[0x80];
};

class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[id.m_serialAndIndex];
    }

    const hknpMotion& getMotion(hknpMotionId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_motions[id.m_value];
    }

    char pad0[0x20];
    hknpBody* m_bodies;                         // 0x20 (m_bodyManager.m_bodies)
    char pad28[0xe0 - 0x28];
    hknpMotion* m_motions;                      // 0xe0 (m_motionManager.m_motions)
    char padE8[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x141f9b190
const hknpMotion* FUN_141f9b190(const hknpWorld* world, hknpBodyId bodyId)
{
//@@BODY
    const hknpBody& body = world->getBody(bodyId);
    return &world->getMotion(body.m_motionId);
}
}   // namespace f4m_141f9b190

// @f4 0x141f9b230
namespace f4m_141f9b230 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_141f9b230 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_141f9b230(int count)
{
    hkLifoAllocator_141f9b230* stack = (hkLifoAllocator_141f9b230*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 64);
}
}   // namespace f4m_141f9b230

// @f4 0x141f9b280
namespace f4m_141f9b280 {
struct hkLifoAllocator_141f9b280;
void FUN_141507190(hkLifoAllocator_141f9b280* self, void* p, int numBytes);

struct hkLifoAllocator_141f9b280 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        FUN_141507190(this, p, rounded);
    }
};

struct hkLifoAllocator_141f9b280;
void FUN_141507190(hkLifoAllocator_141f9b280* self, void* p, int numBytes);  // src: reasoned

extern DWORD DAT_145b02960;  // src: reasoned

struct hkbGeneratorOutput_141f9b280 { char d[64]; };

// src: PC_PDB_2019 0x141f9b280
void FUN_141f9b280(hkbGeneratorOutput_141f9b280* ptr, int n) {
    int bytes = (n * 64 + 127) & ~127;
    hkLifoAllocator_141f9b280* stack = (hkLifoAllocator_141f9b280*)TlsGetValue(DAT_145b02960);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141f9b280

// @f4 0x141f9b3f0
namespace f4m_141f9b3f0 {
namespace hknpVehicleWheelCollide
{
// src: PC_PDB_2019 0x141f9b3f0
struct CollisionDetectionWheelOutput
{
    float m_values[16];
};
}

template <class T> class hkLocalArray;

// src: PC_PDB_2019 0x141f9b3f0
class hkLifoAllocator
{
    template <class T> friend class hkLocalArray;

public:
    char m_reserved[0x10];
    int m_slabSize;     // +0x10
    char* m_cursor;     // +0x18
    char* m_slabEnd;    // +0x20

protected:
    void* allocateFromNewSlab(int size);
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02960;

// src: PC_PDB_2019 0x141f9b3f0
template <class T>
class hkLocalArray
{
public:
    hkLocalArray(int capacity);

    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacity;         // +0x0c
    T* m_localMemory;       // +0x10
    int m_initialCapacity;  // +0x18
};

// src: PC_PDB_2019 0x141f9b3f0
hkLocalArray<hknpVehicleWheelCollide::CollisionDetectionWheelOutput>::hkLocalArray(int capacity)
{
    m_capacity = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;

    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
        int size = (capacity * (int)sizeof(T) + 0x7f) & ~0x7f;
        char* cursor = allocator->m_cursor;
        char* next = cursor + size;
        if (size > allocator->m_slabSize || next > allocator->m_slabEnd)
            cursor = (char*)allocator->allocateFromNewSlab(size);
        else
            allocator->m_cursor = next;
        memory = cursor;
    }

    m_data = (T*)memory;
    m_localMemory = (T*)memory;
    m_capacity = capacity | 0x80000000;
}
}   // namespace f4m_141f9b3f0

// @f4 0x141f9b550
namespace f4m_141f9b550 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9b550)

struct hkMemoryAllocator_141f9b550 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f9b550 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f9b550 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f9b550*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f9b550<Elem_141f9b550>;
}   // namespace f4m_141f9b550

// @f4 0x141f9b5c0
namespace f4m_141f9b5c0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141f9b5c0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f9b5c0

// @f4 0x141f9b620
namespace f4m_141f9b620 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_141f9b620(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f9b620

// @f4 0x141f9b680
namespace f4m_141f9b680 {
// src: placeholder name for hkLocalArray destructor FUN_141f9b680 (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int DAT_145b02960;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub DAT_14382a4d0;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub_141f9b680 {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub_141f9b680();
};
hkLocalArrayStub_141f9b680::~hkLocalArrayStub_141f9b680()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 6) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(DAT_145b02960))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(DAT_14382a4d0).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 6));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_141f9b680

// @f4 0x141f9b740
namespace f4m_141f9b740 {
class Allocator_141f9b740 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint32_t DAT_14382a4d0;

struct ValueBuffer_141f9b740 {
    void* unk00;
    void* data;
    uint32_t unk10;
    int32_t count;
};

void FUN_141f9b740(ValueBuffer_141f9b740* buffer)
{
    int32_t count = buffer->count;
    buffer->unk10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_141f9b740* allocator = reinterpret_cast<Allocator_141f9b740*>(&DAT_14382a4d0);
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141f9b740

// @f4 0x141f9b7b0
namespace f4m_141f9b7b0 {
extern unsigned char DAT_14382a4d0[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkInplaceArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    uint8_t pad10[0x90 - sizeof(T*) - 2 * sizeof(int)];

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hknpVehicleBrake
{

struct WheelBreakingOutput
{
    hkInplaceArray<float> m_brakingTorque;
    hkInplaceArray<bool> m_isFixed;
    float m_wheelsTimeSinceMaxPedalInput;

    ~WheelBreakingOutput();
};

// src: PC_PDB_2019 0x141f9b7b0
WheelBreakingOutput::~WheelBreakingOutput()
{
    m_isFixed.clearAndDeallocate();
    m_brakingTorque.clearAndDeallocate();
}

}
}   // namespace f4m_141f9b7b0

// @f4 0x141f9b8e0
namespace f4m_141f9b8e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f9b8e0)

struct hkMemoryAllocator_141f9b8e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_141f9b8e0 {
    uint64_t f[8];
};

template <typename T>
struct hkArrayBase_141f9b8e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_141f9b8e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_141f9b8e0<Elem_141f9b8e0>;
}   // namespace f4m_141f9b8e0

// @f4 0x141f9b940
namespace f4m_141f9b940 {
struct HashSlot_141f94f20;
struct HashTable_141f94f20;

struct HashSlot_141f9b940
{
    uint32_t value;
};

struct HashTable_141f9b940
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void FUN_1414d7140(HashSlot_141f94f20*,void*,HashTable_141f94f20*,int,int);

HashSlot_141f9b940* FUN_141f9b940(HashTable_141f9b940* table, HashSlot_141f9b940* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_141f94f20*)slot, key, (HashTable_141f94f20*)table, capacity, 0xC0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141f9b940

// @f4 0x141f9b990
namespace f4m_141f9b990 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f9b990 {
    uint8_t unk00[192];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f9b990
template <>
void hkArrayBase<Elem_141f9b990>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f9b990)));
    }
    m_size = n;
}
}   // namespace f4m_141f9b990

// @f4 0x141f9b9f0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f9b9f0 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyId {
    unsigned int m_value;
};

struct hknpManifoldCollisionCache;

struct hkPackedUnitVector3 {
    unsigned short m_values[3];
};







struct hknpMotionPropertiesId {
    unsigned short m_value;
};

struct hknpSolverIdDiscriminant {};



class hknpMotion { public:
    hknpMotion& operator=(hknpMotion const& other) { hkString::memCpy16NonEmpty(this,&other,sizeof(hknpMotion)/16); return *this; }
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkHandle<unsigned int, 2147483647u, hknpSolverIdDiscriminant> m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

struct hknpMotionId {unsigned value;};
class hknpThreadSafetyCheck {public:void acquireReadAccess();void releaseReadAccess();void acquireWriteAccess();void releaseWriteAccess();};
struct ReadAccess { hknpThreadSafetyCheck& check; ReadAccess(hknpThreadSafetyCheck& c):check(c){check.acquireReadAccess();} ~ReadAccess(){check.releaseReadAccess();} };
struct WriteAccess {hknpThreadSafetyCheck& check; WriteAccess(hknpThreadSafetyCheck& c):check(c){check.acquireWriteAccess();} ~WriteAccess(){check.releaseWriteAccess();}};
struct hknpBody { unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; hknpMotionId motionId; unsigned field6c; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; };
class hknpWorld { public:  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; hknpBody* bodies;  unsigned __int64 field028; unsigned __int64 field030; unsigned __int64 field038; unsigned __int64 field040; unsigned __int64 field048; unsigned __int64 field050; unsigned __int64 field058; unsigned __int64 field060; unsigned __int64 field068; unsigned __int64 field070; unsigned __int64 field078; unsigned __int64 field080; unsigned __int64 field088; unsigned __int64 field090; unsigned __int64 field098; unsigned __int64 field0a0; unsigned __int64 field0a8; unsigned __int64 field0b0; unsigned __int64 field0b8; unsigned __int64 field0c0; unsigned __int64 field0c8; unsigned __int64 field0d0; unsigned __int64 field0d8; hknpMotion* motions; unsigned __int64 field0e8; unsigned __int64 field0f0; unsigned __int64 field0f8; unsigned __int64 field100; unsigned __int64 field108; unsigned __int64 field110; unsigned __int64 field118; unsigned __int64 field120; unsigned __int64 field128; unsigned __int64 field130; unsigned __int64 field138; unsigned __int64 field140; unsigned __int64 field148; unsigned __int64 field150; unsigned __int64 field158; unsigned __int64 field160; unsigned __int64 field168; unsigned __int64 field170; unsigned __int64 field178; unsigned __int64 field180; unsigned __int64 field188; unsigned __int64 field190; unsigned __int64 field198; unsigned __int64 field1a0; unsigned __int64 field1a8; unsigned __int64 field1b0; unsigned __int64 field1b8; unsigned __int64 field1c0; unsigned __int64 field1c8; unsigned __int64 field1d0; unsigned __int64 field1d8; unsigned __int64 field1e0; unsigned __int64 field1e8; unsigned __int64 field1f0; unsigned __int64 field1f8; unsigned __int64 field200; unsigned __int64 field208; unsigned __int64 field210; unsigned __int64 field218; unsigned __int64 field220; unsigned __int64 field228; unsigned __int64 field230; unsigned __int64 field238; unsigned __int64 field240; unsigned __int64 field248; unsigned __int64 field250; unsigned __int64 field258; unsigned __int64 field260; unsigned __int64 field268; unsigned __int64 field270; unsigned __int64 field278; unsigned __int64 field280; unsigned __int64 field288; unsigned __int64 field290; unsigned __int64 field298; unsigned __int64 field2a0; unsigned __int64 field2a8; unsigned __int64 field2b0; unsigned __int64 field2b8; unsigned __int64 field2c0; unsigned __int64 field2c8; unsigned __int64 field2d0; unsigned __int64 field2d8; unsigned __int64 field2e0; unsigned __int64 field2e8; unsigned __int64 field2f0; unsigned __int64 field2f8; unsigned __int64 field300; unsigned __int64 field308; unsigned __int64 field310; unsigned __int64 field318; unsigned __int64 field320; unsigned __int64 field328; unsigned __int64 field330; unsigned __int64 field338; unsigned __int64 field340; unsigned __int64 field348; unsigned __int64 field350; unsigned __int64 field358; unsigned __int64 field360; unsigned __int64 field368; unsigned __int64 field370; unsigned __int64 field378; unsigned __int64 field380; unsigned __int64 field388; unsigned __int64 field390; unsigned __int64 field398; unsigned __int64 field3a0; unsigned __int64 field3a8; unsigned __int64 field3b0; unsigned __int64 field3b8; unsigned __int64 field3c0; unsigned __int64 field3c8; unsigned __int64 field3d0; unsigned __int64 field3d8; unsigned __int64 field3e0; unsigned __int64 field3e8; unsigned __int64 field3f0; unsigned __int64 field3f8; unsigned __int64 field400; unsigned __int64 field408; unsigned __int64 field410; unsigned __int64 field418; unsigned __int64 field420; unsigned __int64 field428; unsigned __int64 field430; unsigned __int64 field438; unsigned __int64 field440; unsigned __int64 field448; unsigned __int64 field450; unsigned __int64 field458; unsigned __int64 field460; unsigned __int64 field468; unsigned __int64 field470; unsigned __int64 field478; unsigned __int64 field480; unsigned __int64 field488; unsigned __int64 field490; unsigned __int64 field498; unsigned __int64 field4a0; unsigned __int64 field4a8; unsigned __int64 field4b0; unsigned __int64 field4b8; unsigned __int64 field4c0; unsigned __int64 field4c8; unsigned __int64 field4d0; unsigned __int64 field4d8; unsigned __int64 field4e0; unsigned __int64 field4e8; unsigned __int64 field4f0; unsigned __int64 field4f8; unsigned __int64 field500; unsigned __int64 field508; unsigned __int64 field510; unsigned __int64 field518; unsigned __int64 field520; unsigned __int64 field528; unsigned __int64 field530; unsigned __int64 field538; unsigned __int64 field540; unsigned __int64 field548; unsigned __int64 field550; unsigned __int64 field558; unsigned __int64 field560; unsigned __int64 field568; unsigned __int64 field570; unsigned __int64 field578; unsigned __int64 field580; unsigned __int64 field588; unsigned __int64 field590; unsigned __int64 field598; unsigned __int64 field5a0; unsigned __int64 field5a8; unsigned __int64 field5b0; unsigned __int64 field5b8; unsigned __int64 field5c0; unsigned __int64 field5c8; unsigned __int64 field5d0; unsigned __int64 field5d8; unsigned __int64 field5e0; unsigned __int64 field5e8; unsigned __int64 field5f0; unsigned __int64 field5f8; unsigned __int64 field600; unsigned __int64 field608; unsigned __int64 field610; unsigned __int64 field618; unsigned __int64 field620; unsigned __int64 field628; unsigned __int64 field630; unsigned __int64 field638; unsigned __int64 field640; unsigned __int64 field648; unsigned __int64 field650; unsigned __int64 field658; unsigned __int64 field660; unsigned __int64 field668; unsigned __int64 field670; unsigned __int64 field678; unsigned __int64 field680; unsigned __int64 field688; mutable hknpThreadSafetyCheck threadSafety; hknpMotion& accessMotion(hknpMotionId id) { WriteAccess access(threadSafety); return motions[static_cast<int>(id.value)]; } const hknpBody& getBody(hknpBodyId id) const { ReadAccess access(threadSafety); return bodies[static_cast<int>(id.m_value)]; } };

struct hknpVehicleInstance:hkReferencedObject {unsigned __int64 field10;hknpBodyId chassisId;unsigned field1c;hknpWorld* world; hknpMotion& accessChassisMotion();};
// src: PC_PDB_2019 0x141f9b9f0
hknpMotion& hknpVehicleInstance::accessChassisMotion() {return world->accessMotion(world->getBody(chassisId).motionId);}
}   // namespace f4m_141f9b9f0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f9baa0
namespace f4m_141f9baa0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f9baa0)

struct hkMemoryAllocator_141f9baa0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141f9baa0 {
    uint64_t f[8];
};

template <typename T>
struct hkArray_141f9baa0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f9baa0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f9baa0<Elem_141f9baa0>;
}   // namespace f4m_141f9baa0

// @f4 0x141f9bc30
namespace f4m_141f9bc30 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4d0;
struct Alloc_141f9bc30 {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};
struct Elem_141f9bc30 {
    uint8_t unk00[192];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f9bc30
template <>
void hkArray<Elem_141f9bc30, Alloc_141f9bc30>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f9bc30::get(), this, newCap, static_cast<int>(sizeof(Elem_141f9bc30)));
    }
    m_size = n;
}
}   // namespace f4m_141f9bc30

// @f4 0x141f9be40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f9be40 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpConvexShape;
class hknpVehicleInstance;

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpVehicleData
{
    struct WheelComponentParams
    {
        float m_radius;         // 0x00
        float m_mass;           // 0x04
        float m_width;          // 0x08
        float m_friction;       // 0x0c
        float m_viscosityFriction;
        float m_maxFriction;
        float m_slipAngle;
        float m_forceFeedbackMultiplier;
        float m_maxContactBodyAcceleration;
        hkInt8 m_axle;
    };

    char m_pad00[0x20];
    hkUint8 m_numWheels;                                                    // 0x20
    char m_pad21[0x90 - 0x21];
    hkArray<WheelComponentParams, hkContainerHeapAllocator> m_wheelParams;   // 0x90
};

class hknpUnaryAction
{
public:
    char m_pad00[0x18];
    hknpBodyId m_body;          // 0x18
};

class hknpVehicleInstance : public hknpUnaryAction
{
public:
    char m_pad1c[0x28 - 0x1c];
    hknpVehicleData* m_data;    // 0x28
};

class hknpVehicleLinearCastWheelCollide
{
public:
    struct WheelState
    {
        hkVector4f m_aabb[2];           // 0x00
        const hknpConvexShape* m_shape; // 0x20
        hkVector4f m_transform[4];      // 0x30
        hkVector4f m_to;                // 0x70
    };

    virtual ~hknpVehicleLinearCastWheelCollide();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void init(const hknpVehicleInstance* vehicle);

    hknpConvexShape* createWheelShape(float width, float radius);
    void updateWheelState(const hknpVehicleInstance* vehicle, hkUint8 wheelIndex);

    char m_pad08[0x18 - 8];
    hkArray<WheelState, hkContainerHeapAllocator> m_wheelStates;    // 0x18
    float m_maxExtraPenetration;                                    // 0x28
    float m_startPointTolerance;                                    // 0x2c
    hknpBodyId m_chassisBody;                                       // 0x30
};

// src: PC_PDB_2019 0x141f9be40
void hknpVehicleLinearCastWheelCollide::init(const hknpVehicleInstance* vehicle)
{
    const int numWheels = vehicle->m_data->m_numWheels;

    if (m_wheelStates.getSize() == 0)
    {
        m_wheelStates.setSize(numWheels);
        for (hkUint8 i = 0; i < numWheels; ++i)
        {
            const hknpVehicleData::WheelComponentParams& params = vehicle->m_data->m_wheelParams[i];
            m_wheelStates[i].m_shape = createWheelShape(params.m_width, params.m_radius);
        }
    }

    for (hkUint8 i = 0; i < numWheels; ++i)
    {
        updateWheelState(vehicle, i);
    }

    m_chassisBody = vehicle->m_body;
}
}   // namespace f4m_141f9be40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f9bf40
namespace f4m_141f9bf40 {
class hkVector4f {
public:
    void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }

    __m128 m_quad;
};

class hknpConvexShape;

hknpConvexShape* FUN_141f9cc80(float halfWidth, float radius, int numVertices, const hkVector4f& axis);

class hknpVehicleLinearCastWheelCollide {
public:
    hknpConvexShape* createWheelShape(float width, float radius);
};

// src: PC_PDB_2019 0x141f9bf40 (the cylinder helper lives in an anonymous namespace and keeps its placeholder)
hknpConvexShape* hknpVehicleLinearCastWheelCollide::createWheelShape(float width, float radius) {
    hkVector4f up;
    up.set(0.0f, 0.0f, 1.0f, 0.0f);
    return FUN_141f9cc80(width * 0.5f, radius, 32, up);
}
}   // namespace f4m_141f9bf40

// @f4 0x141f9bf80
namespace f4m_141f9bf80 {
class hknpShape:public hkReferencedObject {};
class hknpVehicleData {public:unsigned __int64 field00,field08,field10,field18;hkUint8 m_numWheels;};
class hknpVehicleInstance {public:unsigned __int64 field00,field08,field10,field18,field20;hknpVehicleData* m_data;};
class hknpVehicleLinearCastWheelCollide {public:struct WheelState {unsigned __int64 field00,field08,field10,field18;hknpShape* m_shape;unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78;};unsigned __int64 field00,field08,field10;hkArray<WheelState,hkContainerHeapAllocator> m_wheelStates;void setWheelShapes(hknpVehicleInstance const*,hkArray<hknpShape*,hkContainerHeapAllocator> const&);};
// src: PC_PDB_2019 0x141f9bf80
void hknpVehicleLinearCastWheelCollide::setWheelShapes(hknpVehicleInstance const* vehicle,hkArray<hknpShape*,hkContainerHeapAllocator> const& shapes){int numWheels=vehicle->m_data->m_numWheels;m_wheelStates.setSize(numWheels);for(hkUint8 i=0;i<numWheels;++i){m_wheelStates[i].m_shape=shapes[i];shapes[i]->addReference();}}
}   // namespace f4m_141f9bf80
