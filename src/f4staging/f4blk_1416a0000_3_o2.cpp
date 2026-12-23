// src/f4staging/f4blk_1416a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1416a38f0
namespace f4m_1416a38f0 {
struct LocalBuffer_1416a38f0 {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_14169a0a0(LocalBuffer_1416a38f0* buffer);
void FUN_1416a3850(void* object, LocalBuffer_1416a38f0* buffer);

void FUN_1416a38f0(void* object)
{
    LocalBuffer_1416a38f0 buffer;
    FUN_14169a0a0(&buffer);
    FUN_1416a3850(object, &buffer);
}
}   // namespace f4m_1416a38f0

// @f4 0x1416a3920
namespace f4m_1416a3920 {
struct LocalBuffer_1416a38f0;

struct LocalBuffer_1416a3920 {
    uint64_t unk00;
    uint64_t unk08;
};

void FUN_14169a0d0(LocalBuffer_1416a3920* buffer);
void FUN_1416a3850(void*,LocalBuffer_1416a38f0*);

void FUN_1416a3920(void* object)
{
    LocalBuffer_1416a3920 buffer;
    FUN_14169a0d0(&buffer);
    FUN_1416a3850(object, (LocalBuffer_1416a38f0*)&buffer);
}
}   // namespace f4m_1416a3920

// @f4 0x1416a3a50
namespace f4m_1416a3a50 {
uint8_t FUN_14169cec0(void*);
uint8_t FUN_1416a3950(void*, float);

bool FUN_1416a3a50(void* object)
{
    if (FUN_1416a3950(object, 0.000011f) != 0) {
        if (FUN_14169cec0(object) != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1416a3a50

// @f4 0x1416a3c70
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_1416a3c70 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // Adds one reference.  src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    HK_FORCE_INLINE hkVector4f() {}
    HK_FORCE_INLINE void set(float x, float y, float z, float w = 0.0f) { m_quad = _mm_setr_ps(x, y, z, w); }
    __m128 m_quad;
};
// hkVector4f zero constant (g_vectorfConstants[HK_QUADREAL_0])  // src: reasoned (four zeros)
extern const hkVector4f DAT_143828470;

// Havok's string and memory helpers.  src: modding community (Buffout 4 PDB)
namespace hkString {
    // Fills size bytes, 16 at a time, with one 16-byte value.  src: reasoned
    template <int size>
    HK_FORCE_INLINE void memSet16(void* dst, const void* value)
    {
        const __m128 v = _mm_load_ps(static_cast<const float*>(value));
        __m128* d = static_cast<__m128*>(dst);
        for (int i = size / 16 - 1; i >= 0; i--) {
            _mm_store_ps((float*)(d++), v);
        }
    }
}

// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};
// Havok's enum stored in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    HK_FORCE_INLINE void operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    STORAGE m_storage;
};
// An axis-aligned box.  src: modding community (Buffout 4 PDB)
class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

class hknpBody;
class hknpMotion;
class hknpConstraint;
class hkBlockStreamAllocator;
class hknpMaterialLibrary : public hkReferencedObject {
};
class hknpMotionPropertiesLibrary : public hkReferencedObject {
};
class hknpBodyQualityLibrary : public hkReferencedObject {
};
class hknpBroadPhaseConfig : public hkReferencedObject {
};
class hknpCollisionFilter : public hkReferencedObject {
};
class hknpShapeTagCodec : public hkReferencedObject {
};
// The contact solvers.  src: PC_PDB_2019 (struct name)
struct hknpContactSolverType {
    // src: reasoned
    enum Enum { DEFAULT = 0 };
};

// The settings a physics world is made from.  src: PC_PDB_2019 (class name, field names and types of 0x1416a3c70)
class hknpWorldCinfo {
public:
    // src: modding community (Havok headers)
    enum SimulationType { SIMULATION_TYPE_SINGLE_THREADED = 0, SIMULATION_TYPE_MULTI_THREADED = 1 };
    // src: modding community (Havok headers)
    enum LeavingBroadPhaseBehavior {
        ON_LEAVING_BROAD_PHASE_DO_NOTHING = 0,
        ON_LEAVING_BROAD_PHASE_REMOVE_BODY = 1,
        ON_LEAVING_BROAD_PHASE_FREEZE_BODY = 2
    };
    // Preset solver iteration and stiffness settings.  src: modding community (Havok headers)
    enum SolverType {
        SOLVER_TYPE_INVALID = 0,
        SOLVER_TYPE_2ITERS_SOFT = 1,
        SOLVER_TYPE_2ITERS_MEDIUM = 2,
        SOLVER_TYPE_2ITERS_HARD = 3,
        SOLVER_TYPE_4ITERS_SOFT = 4,
        SOLVER_TYPE_4ITERS_MEDIUM = 5,
        SOLVER_TYPE_4ITERS_HARD = 6,
        SOLVER_TYPE_8ITERS_SOFT = 7,
        SOLVER_TYPE_8ITERS_MEDIUM = 8,
        SOLVER_TYPE_8ITERS_HARD = 9
    };

    hknpWorldCinfo();

    // src: PC_PDB_2019 (bound name)
    void setSolverType(SolverType type);
    // src: PC_PDB_2019 (bound name)
    void setBroadPhaseSize(float side);

    int m_bodyBufferCapacity;                                               // +00
    hknpBody* m_userBodyBuffer;                                             // +08
    int m_motionBufferCapacity;                                             // +10
    hknpMotion* m_userMotionBuffer;                                         // +18
    int m_constraintBufferCapacity;                                         // +20
    hknpConstraint* m_userConstraintBuffer;                                 // +28
    hkBlockStreamAllocator* m_persistentStreamAllocator;                    // +30
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;                        // +38
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;        // +40
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;                      // +48
    hkEnum<SimulationType, unsigned char> m_simulationType;                 // +50
    int m_numSplitterCells;                                                 // +54
    hkVector4f m_gravity;                                                   // +60
    hkBool m_enableContactCaching;                                          // +70
    hkBool m_mergeEventsBeforeDispatch;                                     // +71
    hkEnum<LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;  // +72
    hkAabb m_broadPhaseAabb;                                                // +80
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;                      // +A0
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;                        // +A8
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;                            // +B0
    float m_collisionTolerance;                                             // +B8
    float m_relativeCollisionAccuracy;                                      // +BC
    hkBool m_enableWeldingForDefaultObjects;                                // +C0
    hkBool m_enableWeldingForCriticalObjects;                               // +C1
    float m_solverTau;                                                      // +C4
    float m_solverDamp;                                                     // +C8
    int m_solverIterations;                                                 // +CC
    int m_solverMicrosteps;                                                 // +D0
    float m_defaultSolverTimestep;                                          // +D4
    float m_maxApproachSpeedForHighQualitySolver;                           // +D8
    hkBool m_enableDeactivation;                                            // +DC
    hkBool m_deleteCachesOnDeactivation;                                    // +DD
    int m_largeIslandSize;                                                  // +E0
    hkBool m_enableSolverDynamicScheduling;                                 // +E4
    hknpContactSolverType::Enum m_contactSolverType;                        // +E8
    float m_unitScale;                                                      // +EC
    hkBool m_applyUnitScaleToStaticConstants;                               // +F0
};

// Clears the whole object, then sets the default world settings.
// src: PC_PDB_2019 0x1416a3c70
hknpWorldCinfo::hknpWorldCinfo()
{
    hkString::memSet16<sizeof(hknpWorldCinfo)>(this, &DAT_143828470);

    m_simulationType = SIMULATION_TYPE_MULTI_THREADED;
    m_numSplitterCells = 16;
    m_solverMicrosteps = 1;
    m_defaultSolverTimestep = 1.0f / 30.0f;
    m_unitScale = 1.0f;
    m_applyUnitScaleToStaticConstants = true;
    m_relativeCollisionAccuracy = 0.005f;
    m_bodyBufferCapacity = 4096;
    m_userBodyBuffer = 0;
    m_motionBufferCapacity = 4096;
    m_userMotionBuffer = 0;
    m_constraintBufferCapacity = 512;
    m_userConstraintBuffer = 0;
    m_materialLibrary = 0;
    m_motionPropertiesLibrary = 0;
    m_qualityLibrary = 0;
    m_enableContactCaching = true;
    m_enableWeldingForDefaultObjects = false;
    m_enableWeldingForCriticalObjects = false;
    m_enableSolverDynamicScheduling = false;
    m_contactSolverType = hknpContactSolverType::DEFAULT;
    m_collisionFilter = 0;
    m_shapeTagCodec = 0;
    m_persistentStreamAllocator = 0;
    m_largeIslandSize = 100;
    m_mergeEventsBeforeDispatch = true;
    m_maxApproachSpeedForHighQualitySolver = 1.0f;
    m_enableDeactivation = true;
    m_deleteCachesOnDeactivation = false;
    m_broadPhaseConfig = 0;
    m_leavingBroadPhaseBehavior = ON_LEAVING_BROAD_PHASE_FREEZE_BODY;
    m_collisionTolerance = 0.05f;
    m_gravity.set(0.0f, -9.81f, 0.0f);
    setSolverType(SOLVER_TYPE_4ITERS_MEDIUM);
    setBroadPhaseSize(2000.0f);
}
}   // namespace f4m_1416a3c70
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1416a3f50
namespace f4m_1416a3f50 {
struct PhysicsResource;

struct ResourceReference
{
    PhysicsResource* object;
    ResourceReference() : object(0) {}
};

struct BufferConfiguration
{
    uint32_t capacity;
    void* storage;
};

struct PhysicsConfiguration
{
    BufferConfiguration bodyBuffer;
    BufferConfiguration motionBuffer;
    BufferConfiguration constraintBuffer;
    void* bufferAllocator;
    ResourceReference collisionFilter;
    ResourceReference collisionDispatcher;
    ResourceReference simulationAllocator;
    bool useSleeping;
    uint32_t cellCount;
    __m128 gravity;
    bool enableContactCache;
    bool enableIslandSimulation;
    uint8_t simulationMode;
    __m128 broadPhaseMinimum;
    __m128 broadPhaseMaximum;
    ResourceReference broadPhase;
    ResourceReference shapeManager;
    ResourceReference materialLibrary;

    PhysicsConfiguration* FUN_1416a3f50(const PhysicsConfiguration& source);
};

void FUN_1416a3c70(PhysicsConfiguration* configuration);
void FUN_1416a4190(PhysicsConfiguration* configuration, const PhysicsConfiguration& source);

PhysicsConfiguration* PhysicsConfiguration::FUN_1416a3f50(const PhysicsConfiguration& source)
{
    collisionFilter = ResourceReference();
    collisionDispatcher = ResourceReference();
    simulationAllocator = ResourceReference();
    broadPhase = ResourceReference();
    shapeManager = ResourceReference();
    materialLibrary = ResourceReference();
    FUN_1416a3c70(this);
    FUN_1416a4190(this, source);
    return this;
}
}   // namespace f4m_1416a3f50

// @f4 0x1416a3fb0
namespace f4m_1416a3fb0 {
void* FUN_1416a3fb0(void* value)
{
    return value;
}
}   // namespace f4m_1416a3fb0

// @f4 0x1416a3fc0
namespace f4m_1416a3fc0 {
struct Ref_FUN_1416a3fc0 {
 virtual void Delete(unsigned); virtual void slot1(); virtual void slot2(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};
inline void Reset(Ref_FUN_1416a3fc0*& ptr) { if(ptr)ptr->Drop();ptr=0; }
struct Object_FUN_1416a3fc0 { char first[0x38]; Ref_FUN_1416a3fc0* p38; Ref_FUN_1416a3fc0* p40; Ref_FUN_1416a3fc0* p48; char middle[0x50]; Ref_FUN_1416a3fc0* pa0; Ref_FUN_1416a3fc0* pa8; Ref_FUN_1416a3fc0* pb0; void FUN_1416a3fc0(); };
void Object_FUN_1416a3fc0::FUN_1416a3fc0() { Reset(pb0);Reset(pa8);Reset(pa0);Reset(p48);Reset(p40);Reset(p38); }
}   // namespace f4m_1416a3fc0
