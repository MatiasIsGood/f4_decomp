// src/f4staging/f4blk_141d60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"

// @f4 0x141d6d0c0
namespace f4m_141d6d0c0 {
// Sets a physics body's linear velocity through the Havok world, then, unless the new velocity is zero within
// epsilon, defers the body's activation until it is no longer pending.
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl,
// hkSseVector4Comparison.inl, hkSseMathFuncs.inl, hkMathHeaderConstantDefinitions.h), SSE2 code paths; the constant
// table keeps its placeholder (g_vectorfConstants, src: PDB 1.10.155). From the PDB (src: PDB 1.10.155):
// hknpBSWorld with setBodyLinearVelocity and deferActivationForPendingBody (in a comment), hknpWorld's
// setBodyLinearVelocity (in a comment), hknpBodyId. The world types are private stand-ins.

typedef uint32_t hkUint32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef hkUint32 hkBool32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef __m128 hkQuadFloat32;        // src: Havok 2014.1.0 SDK (SSE)

// src: Havok 2014.1.0 SDK, hkMathHeaderConstantDefinitions.h (the entries used here, at their positions)
enum hkVectorConstant
{
    HK_QUADREAL_BEGIN,
    HK_QUADREAL_MINUS1,
    HK_QUADREAL_0,
    HK_QUADREAL_EPS = 35
};

extern const hkQuadFloat32 DAT_143828450[];   // g_vectorfConstants (src: PDB 1.10.155)

// src: Havok 2014.1.0 SDK
struct hkVector4ComparisonMask
{
    enum Mask
    {
        MASK_XYZ = 7
    };
};

// src: Havok 2014.1.0 SDK, hkSseVector4Comparison.inl
class hkVector4fComparison
{
public:
    template <int M>
    hkBool32 allAreSet() const { return (_mm_movemask_ps(m_mask) & M) == M; }

    __m128 m_mask;
};

// src: Havok 2014.1.0 SDK, hkSimdFloat32.h
class hkSimdFloat32
{
public:
    template <int vectorConstant>
    static const hkSimdFloat32 getConstant() { return *(const hkSimdFloat32*)(DAT_143828450 + vectorConstant); }

    hkQuadFloat32 m_real;
};

// src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl, hkSseMathFuncs.inl
class hkVector4f
{
public:
    template <int vectorConstant>
    static const hkVector4f& getConstant() { return *(const hkVector4f*)(DAT_143828450 + vectorConstant); }

    static const hkVector4f& getZero() { return getConstant<HK_QUADREAL_0>(); }

    void setSub(const hkVector4f& v0, const hkVector4f& v1) { m_quad = _mm_sub_ps(v0.m_quad, v1.m_quad); }

    void setAbs(const hkVector4f& v)
    {
        m_quad = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v.m_quad), 1), 1));
    }

    void setAll(const hkSimdFloat32& a) { m_quad = a.m_real; }

    const hkVector4fComparison lessEqual(const hkVector4f& a) const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return c;
    }

    template <int N>
    hkBool32 allEqual(const hkVector4f& v, const hkSimdFloat32& epsilon) const;

    hkQuadFloat32 m_quad;
};

template <>
inline hkBool32 hkVector4f::allEqual<3>(const hkVector4f& v, const hkSimdFloat32& epsilon) const
{
    // non-euclidean, manhattan based
    hkVector4f t;
    t.setSub(*this, v);
    t.setAbs(t);
    hkVector4f epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}

// src: PDB 1.10.155
struct hknpBodyId
{
    uint32_t m_value;
};

// src: PDB 1.10.155
class hknpWorld
{
public:
    void FUN_1414b3820(hknpBodyId bodyId, const hkVector4f& linearVelocity);   // hknpWorld::setBodyLinearVelocity
};

// src: PDB 1.10.155
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);
    void FUN_141d6d9a0(hknpBodyId bodyId);   // deferActivationForPendingBody
};

void hknpBSWorld::setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity)
{
    hknpWorld::FUN_1414b3820(bodyId, linearVelocity);
    if (!linearVelocity.allEqual<3>(hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        FUN_141d6d9a0(bodyId);
}
}   // namespace f4m_141d6d0c0

// @f4 0x141d6d120
namespace f4m_141d6d120 {
struct TransformController;
struct BodyId { int32_t index; };
extern const __m128 DAT_143828470;
extern const __m128 DAT_143828680;

void FUN_1414b3940(TransformController* controller, BodyId body, const __m128& scale);
void FUN_141d6d9a0(TransformController* controller, BodyId body);

struct TransformController
{
    void FUN_141d6d120(BodyId body, const __m128& scale);
};

void TransformController::FUN_141d6d120(BodyId body, const __m128& scale)
{
    FUN_1414b3940(this, body, scale);
    const __m128 difference = _mm_sub_ps(scale, DAT_143828470);
    const __m128i bits = _mm_castps_si128(difference);
    const __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
    const int matchingAxes = _mm_movemask_ps(_mm_cmple_ps(absolute, DAT_143828680)) & 7;
    if (matchingAxes != 7)
        FUN_141d6d9a0(this, body);
}
}   // namespace f4m_141d6d120

// @f4 0x141d6d180
namespace f4m_141d6d180 {
// A 4-byte value passed by value.
struct Value141d6d180 {
    int value;
};
void FUN_1414b3e60(void* object);
void FUN_141d6d9a0(void* object, Value141d6d180 value);

void FUN_141d6d180(void* object, Value141d6d180 value)
{
    FUN_1414b3e60(object);
    FUN_141d6d9a0(object, value);
}
}   // namespace f4m_141d6d180

// @f4 0x141d6d1b0
namespace f4m_141d6d1b0 {
// A 4-byte value passed by value.
struct Value141d6d1b0 {
    int value;
};
void FUN_1414b3f60(void* object);
void FUN_141d6d9a0(void* object, Value141d6d1b0 value);

void FUN_141d6d1b0(void* object, Value141d6d1b0 value)
{
    FUN_1414b3f60(object);
    FUN_141d6d9a0(object, value);
}
}   // namespace f4m_141d6d1b0

// @f4 0x141d6d1e0
namespace f4m_141d6d1e0 {
// A 4-byte value passed by value.
struct Value141d6d1e0 {
    int value;
};
void FUN_1414b40e0(void* object);
void FUN_141d6d9a0(void* object, Value141d6d1e0 value);

void FUN_141d6d1e0(void* object, Value141d6d1e0 value)
{
    FUN_1414b40e0(object);
    FUN_141d6d9a0(object, value);
}
}   // namespace f4m_141d6d1e0

// @f4 0x141d6d210
namespace f4m_141d6d210 {
extern __declspec(thread) char DAT_146a8d538;
extern const __m128 DAT_143828470;
extern const __m128 DAT_143828680;

struct hknpBodyId
{
public:
    int m_value;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

class hknpWorld
{
public:
    void computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime, hkVector4f& angularVelocity, hkVector4f& linearVelocity) const;
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hkVector4f m_angularVelocity;
    hkVector4f m_linearVelocity;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

static __forceinline bool isNearlyZero(const hkVector4f& v)
{
    __m128 diff = _mm_sub_ps(v.m_quad, DAT_143828470);
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    __m128 cmp = _mm_cmple_ps(diff, DAT_143828680);
    return (_mm_movemask_ps(cmp) & 7) == 7;
}

// src: PC_PDB_2019 0x141d6d210
void hknpBSWorld::applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime)
{
    hkVector4f angularVelocity;
    hkVector4f linearVelocity;
    computeHardKeyFrame(bodyId, targetPosition, targetOrientation, deltaTime, angularVelocity, linearVelocity);

    if (!DAT_146a8d538)
    {
        setBodyVelocity(bodyId, angularVelocity, linearVelocity);
    }
    else
    {
        hknpApiCommand command;
        __m128 av = angularVelocity.m_quad;
        __m128 lv = linearVelocity.m_quad;
        command.m_type = 0x0100;
        command.m_flags = 0x0009;
        command.m_size = 0x30;
        command.m_bodyId = bodyId;
        _mm_store_ps((float*)&command.m_angularVelocity, av);
        _mm_store_ps((float*)&command.m_linearVelocity, lv);
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!isNearlyZero(angularVelocity) || !isNearlyZero(linearVelocity))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace f4m_141d6d210

// @f4 0x141d6d460
namespace f4m_141d6d460 {
// FUN_141d6d460: a sort entry point: passes the range and the (empty) comparison object on to FUN_1414b4b10. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d460 {
};

void FUN_1414b4b10(void* a_first, void* a_last, Less_141d6d460 a_pred);

void FUN_141d6d460(void* a_first, void* a_last, Less_141d6d460 a_pred)
{
    FUN_1414b4b10(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d460

// @f4 0x141d6d480
namespace f4m_141d6d480 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

template <class T, unsigned int INVALID, class D>
struct hkHandle
{
    unsigned int value() const { return m_value; }
    T m_value;
};
struct hknpMotionIdBaseDiscriminant;
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> {};

template <class T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpMotion
{
public:
    char data[0x80];
};

class hknpWorld
{
public:
    char pad00[0xe0];
    hkArray<hknpMotion> m_motions;          // 0xe0
    char pad0f0[0x690 - 0xf0];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

};

class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x141d6d480
hknpMotion& hknpBSWorld::accessMotion(hknpMotionId motionId)
{
    hknpMotionId id = motionId;
    WriteAccessGuard writeCheck(m_threadSafetyCheck);
    {
        ReadAccessGuard readCheck(m_threadSafetyCheck);
    }
    return m_motions[id.value()];
}
}   // namespace f4m_141d6d480

// @f4 0x141d6d4f0
namespace f4m_141d6d4f0 {
void FUN_1414bfd30(void*, void*);

void* FUN_141d6d4f0(void* apArg1, void* apArg2)
{
    FUN_1414bfd30(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141d6d4f0

// @f4 0x141d6d510
namespace f4m_141d6d510 {
// FUN_141d6d510: a sort entry point: passes the range and the (empty) comparison object on to FUN_1414b56f0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d510 {
};

void FUN_1414b56f0(void* a_first, void* a_last, Less_141d6d510 a_pred);

void FUN_141d6d510(void* a_first, void* a_last, Less_141d6d510 a_pred)
{
    FUN_1414b56f0(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d510

// @f4 0x141d6d590
namespace f4m_141d6d590 {
extern __declspec(thread) char DAT_146a8d538;

struct hknpBodyId
{
    int m_value;
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMass(hknpBodyId bodyId, float mass);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    float m_mass;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d590
void hknpBSWorld::setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    if (!DAT_146a8d538)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        setBodyMass(bodyId, 0.0f);
        m_threadSafetyCheck.releaseWriteAccess();
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0012;
    command.m_size = 0x10;
    command.m_bodyId = bodyId;
    command.m_mass = 0.0f;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace f4m_141d6d590

// @f4 0x141d6d630
namespace f4m_141d6d630 {
// FUN_141d6d630: a sort entry point: passes the range and the (empty) comparison object on to FUN_1414b5250. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d630 {
};

void FUN_1414b5250(void* a_first, void* a_last, Less_141d6d630 a_pred);

void FUN_141d6d630(void* a_first, void* a_last, Less_141d6d630 a_pred)
{
    FUN_1414b5250(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d630

// @f4 0x141d6d650
namespace f4m_141d6d650 {
extern __declspec(thread) bool DAT_146a8d538;
struct hknpBodyId : hkHandle<unsigned int, 2147483647, struct hknpBodyIdBaseDiscriminant> {};
struct hknpShapeType {
    enum Enum : int;
};
template <class T> class hkSignal1 {
public:
    void fire(T);
};
class hknpShapeSignals {
public:
    hkSignal1<unsigned char> uiUnknown00; // meaning unknown
};
class hkRefCountedProperties;
struct hknpCollisionDispatchType {
    enum Enum : int;
};
class hknpShape : public hkReferencedObject {
public:
    virtual void deleteThisReferencedObject() const;
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    enum FlagsEnum : int;
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};
class hkcdVertex;
template <class T> class hkRelArray {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned short uiUnknown02; // meaning unknown
};
class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpDecoratorShape : public hknpShape {
public:
    __declspec(align(16)) const hknpConvexShape* uiUnknown30; // meaning unknown
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    hkVector4f m_scale;
    hkVector4f m_translation;
};
class hknpScaledConvexShape : public hknpScaledConvexShapeBase {};
class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};
class hknpBSWorld {
public:
    void setScaledConvexShapeScale(hknpBodyId, hknpScaledConvexShape*, hkVector4f const&, hknpShape::ScaleMode);
};
class hknpApiCommand {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned char uiUnknown02; // meaning unknown
    unsigned char uiUnknown03; // meaning unknown
    unsigned short uiUnknown04; // meaning unknown
    hknpBodyId uiUnknown08; // meaning unknown
};
namespace DeferredPhysicsWorld {
    void AddCommand(hknpApiCommand const&, hknpBSWorld*);
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f uiUnknown10; // meaning unknown
        hknpScaledConvexShape* uiUnknown20; // meaning unknown
        hknpShape::ScaleMode uiUnknown28; // meaning unknown
    };
}

// src: PC_PDB_2019 0x141d6d650
void hknpBSWorld::setScaledConvexShapeScale(hknpBodyId aBodyId, hknpScaledConvexShape* apScaledConvexShape,
    hkVector4f const& arScale, hknpShape::ScaleMode aMode)
{
    if (!DAT_146a8d538) {
        const hknpConvexShape* child = apScaledConvexShape->uiUnknown30;
        apScaledConvexShape->m_scale = arScale;
        apScaledConvexShape->m_convexRadius = child->m_convexRadius;
        const hkRelArray<hkcdVertex>& vertices = child->m_vertices;
        int count = vertices.uiUnknown00;
        const hkcdVertex* data = reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(&vertices) + vertices.uiUnknown02);
        hknpShapeUtil::calcScalingParameters(child->getType(), data, count, aMode,
            &apScaledConvexShape->m_scale, &apScaledConvexShape->m_convexRadius, &apScaledConvexShape->m_translation);
        hkVector4f first;
        first.setBroadcast<0>(apScaledConvexShape->m_scale);
        const bool uniformScale = first.equal(apScaledConvexShape->m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
        apScaledConvexShape->m_scale.setInt24W(uniformScale);
        if (apScaledConvexShape->getMutationSignals())
            apScaledConvexShape->getMutationSignals()->uiUnknown00.fire(3);
    } else {
        DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand command;
        command.uiUnknown00 = sizeof(command);
        command.uiUnknown02 = 0;
        command.uiUnknown03 = 1;
        command.uiUnknown04 = 44;
        command.uiUnknown08 = aBodyId;
        command.uiUnknown10 = arScale;
        if (apScaledConvexShape)
            apScaledConvexShape->addReference();
        command.uiUnknown20 = apScaledConvexShape;
        command.uiUnknown28 = aMode;
        DeferredPhysicsWorld::AddCommand(command, this);
        if (command.uiUnknown20 && command.uiUnknown20->getMemorySizeAndFlags() != 0) {
            long* word = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(command.uiUnknown20) + 8);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | (((oldVal & 0xffff) - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
                command.uiUnknown20->deleteThisReferencedObject();
        }
    }
}
}   // namespace f4m_141d6d650

// @f4 0x141d6d830
namespace f4m_141d6d830 {
struct Arg5
{
    uint32_t value;
};

uint32_t FUN_1414beea0(void* a, void* b, void* c, void* d, Arg5 e);

uint32_t FUN_141d6d830(void* a, void* b, void* c, void* d, Arg5 e)
{
    return FUN_1414beea0(a, b, c, d, e);
}
}   // namespace f4m_141d6d830

// @f4 0x141d6d850
namespace f4m_141d6d850 {
void FUN_1414bf2d0();

void FUN_141d6d850(void)
{
    FUN_1414bf2d0();
    return;
}
}   // namespace f4m_141d6d850

// @f4 0x141d6d860
namespace f4m_141d6d860 {
// FUN_141d6d860: a sort entry point: passes the range and the (empty) comparison object on to FUN_1414b61b0. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_141d6d860 {
};

void FUN_1414b61b0(void* a_first, void* a_last, Less_141d6d860 a_pred);

void FUN_141d6d860(void* a_first, void* a_last, Less_141d6d860 a_pred)
{
    FUN_1414b61b0(a_first, a_last, a_pred);
}
}   // namespace f4m_141d6d860

// @f4 0x141d6d880
namespace f4m_141d6d880 {
void FUN_1414c1c10();

void FUN_141d6d880(void)
{
    FUN_1414c1c10();
    return;
}
}   // namespace f4m_141d6d880

// @f4 0x141d6d890
namespace f4m_141d6d890 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void FUN_141b109b0(void*);

void FUN_141d6d890(Object* apArg1)
{
    FUN_141b109b0(&apArg1->m6d8);
}
}   // namespace f4m_141d6d890

// @f4 0x141d6d8b0
namespace f4m_141d6d8b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void FUN_141b10c00(void*);

void FUN_141d6d8b0(Object* apArg1)
{
    FUN_141b10c00(&apArg1->m6d8);
}
}   // namespace f4m_141d6d8b0

// @f4 0x141d6d8d0
namespace f4m_141d6d8d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void FUN_141b10930(void*);

void FUN_141d6d8d0(Object* apArg1)
{
    FUN_141b10930(&apArg1->m6d8);
}
}   // namespace f4m_141d6d8d0

// @f4 0x141d6d8f0
namespace f4m_141d6d8f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
};

void FUN_141b10bf0(void*);

void FUN_141d6d8f0(Object* apArg1)
{
    FUN_141b10bf0(&apArg1->m6d8);
}
}   // namespace f4m_141d6d8f0

// @f4 0x141d6d910
namespace f4m_141d6d910 {
class hknpWorld;
class hknpSolverData;
class hknpConstraintCinfo;

struct hknpBodyId
{
    uint32_t value;
};

struct hknpConstraintId
{
    uint32_t value;
};

template <class EventArgument>
struct WorldSignal2
{
    uintptr_t taggedSlots;
};

struct ConstraintAddedSignal
{
    uintptr_t taggedSlots;
};

class hknpBSWorld
{
public:
    void FUN_141d6d910();
    void FUN_141d6db40(hknpWorld* world, hknpSolverData* solverData);
    void FUN_141d6dc20(hknpWorld* world, hknpBodyId body);
    void FUN_141d6dfb0(hknpWorld* world, const hknpConstraintCinfo* info, hknpConstraintId constraint);
    void FUN_141d6e000(hknpWorld* world, hknpConstraintId constraint);

private:
    enum SignalOffset
    {
        BodyAdded = 0x4d8,
        ConstraintAdded = 0x550,
        ConstraintRemoved = 0x558,
        PostCollide = 0x580
    };

    template <class SignalType>
    SignalType* SignalAt(SignalOffset offset)
    {
        return reinterpret_cast<SignalType*>(reinterpret_cast<char*>(this) + offset);
    }
};

typedef void (hknpBSWorld::*PostCollideHandler)(hknpWorld*, hknpSolverData*);
typedef void (hknpBSWorld::*BodyAddedHandler)(hknpWorld*, hknpBodyId);
typedef void (hknpBSWorld::*ConstraintAddedHandler)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);
typedef void (hknpBSWorld::*ConstraintRemovedHandler)(hknpWorld*, hknpConstraintId);

void FUN_141d76320(WorldSignal2<hknpSolverData*>* signal, hknpBSWorld* receiver, PostCollideHandler handler, const char* name);
void FUN_141d764d0(WorldSignal2<hknpBodyId>* signal, hknpBSWorld* receiver, BodyAddedHandler handler, const char* name);
void FUN_141d763b0(ConstraintAddedSignal* signal, hknpBSWorld* receiver, ConstraintAddedHandler handler, const char* name);
void FUN_141d76440(WorldSignal2<hknpConstraintId>* signal, hknpBSWorld* receiver, ConstraintRemovedHandler handler, const char* name);

void hknpBSWorld::FUN_141d6d910()
{
    FUN_141d76320(SignalAt<WorldSignal2<hknpSolverData*> >(PostCollide), this, &hknpBSWorld::FUN_141d6db40,
                  "hknpBSWorld::activatePendingBodiesPostCollide");
    FUN_141d764d0(SignalAt<WorldSignal2<hknpBodyId> >(BodyAdded), this, &hknpBSWorld::FUN_141d6dc20,
                  "hknpBSWorld::addBodyManageConstrainedActivation");
    FUN_141d763b0(SignalAt<ConstraintAddedSignal>(ConstraintAdded), this, &hknpBSWorld::FUN_141d6dfb0,
                  "hknpBSWorld::addConstraintBodyMapEntry");
    FUN_141d76440(SignalAt<WorldSignal2<hknpConstraintId> >(ConstraintRemoved), this, &hknpBSWorld::FUN_141d6e000,
                  "hknpBSWorld::removeConstraintBodyMapEntry");
}
}   // namespace f4m_141d6d910

// @f4 0x141d6d9a0
namespace f4m_141d6d9a0 {
// Private stand-ins for Havok types the shared headers do not define yet.
struct hknpBodyId {
    int value;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();   // 0x1414b2500
    void releaseReadAccess();   // 0x1414b2640
};

struct hknpBody {
    char pad0[0x40];
    uint32_t flags;             // 0x40
    char pad1[0x28];
    int motionId;               // 0x6c
    char pad2[0x20];
};

struct BodyIdSet {
    char pad0[0x20];
    void* entries;              // 0x20
};

class hknpBSWorld {
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);   // src: PC_PDB_2019 0x141d6d9a0

    int isBodyValid(int index);

    char pad0[0x20];
    hknpBody* bodies;           // 0x20
    char pad1[0x4];
    uint32_t bodyCapacityAndFlags;   // 0x2c
    char pad2[0x660];
    hknpThreadSafetyCheck threadSafetyCheck;   // 0x690
    char pad3[0x57];
    BodyIdSet activateBodyPostCollideSet;      // 0x6e8
    BSSpinLock activateBodyPostCollideLock;    // 0x710
};

struct BSCRC32Dummy;
void FUN_141b107a0(uint32_t& crc, uint32_t data, uint32_t seed) throw();   // Q14
bool FUN_140639a70(BodyIdSet* set, void* entries, uint32_t hash, const hknpBodyId& key, const hknpBodyId& value, void* functor) throw();   // Q14: nothrow so no unwind frame
void FUN_14063a720(BodyIdSet* set) throw();   // Q14

__forceinline int hknpBSWorld::isBodyValid(int index)
{
    threadSafetyCheck.acquireReadAccess();
    int valid = (index != 0x7fffffff && (uint32_t)index < (bodyCapacityAndFlags & 0x3fffffff) && (bodies[index].flags & 3)) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    return valid;
}

void hknpBSWorld::deferActivationForPendingBody(hknpBodyId aBodyId)
{
    const int index = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    int hasMotion = (isBodyValid(index) && bodies[index].motionId + 1 != 0) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    if (hasMotion)
        return;

    const int64_t bodyIndex = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    const hknpBody& body = bodies[bodyIndex];
    threadSafetyCheck.releaseReadAccess();
    const uint8_t bodyFlag = (uint8_t)(body.flags >> 18) & 1;
    if (!bodyFlag)
        return;

    BSAutoLock<BSSpinLock> lock(activateBodyPostCollideLock);
    BodyIdSet* set = &activateBodyPostCollideSet;
    uint32_t crc;
    FUN_141b107a0(crc, aBodyId.value, 0);
    uint32_t hash = crc;
    char functor[1];
    while (!FUN_140639a70(set, set->entries, hash, aBodyId, aBodyId, functor))
        FUN_14063a720(set);
}
}   // namespace f4m_141d6d9a0

// @f4 0x141d6db40
namespace f4m_141d6db40 {
// src: PC_PDB_2019 0x141d6db40
// hknpBSWorld::activatePendingBodiesPostCollide
//
// Activates the bodies the collide step left pending: the set of pending body ids is
// walked while the post-collide lock is held (the guard takes it and releases it), and
// the set is emptied afterwards.

class hknpWorld;
class hknpSolverData;

struct hknpBodyId {
    unsigned int m_value;
};

// The set walker and the scatter table's trivial element destructor, both compiled out of
// line in this build.
extern "C" void FUN_141d74bc0(const void* table, const void* shim);
extern "C" void FUN_14063a6a0(const hknpBodyId& key, const hknpBodyId& value);

// One slot of the pending-body set: the id is both the key and the value of the set, and
// the chain link is null while the slot is unused.
struct BodyIdSetEntry {
    hknpBodyId m_id;      // 0x00
    void* m_next;         // 0x08
};

// The storage of BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy>.
class BodyIdSetTable {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        const Functor* pFunctor = &functor;
        FUN_141d74bc0(this, &pFunctor);
    }

    unsigned int m_size;          // 0x00
    unsigned int m_capacity;      // 0x04  slot count, a power of two
    unsigned int m_freeCount;     // 0x08  filled back up by a clear
    unsigned int m_probeLimit;    // 0x0c  restored to the capacity by a clear
    void* m_chainEnd;             // 0x10
    unsigned char m_pad18[8];     // 0x18
    BodyIdSetEntry* m_entries;    // 0x20  slot array
};

// A BSTSet<hknpBodyId, ...>: the hash policy object, then the scatter table.
class BodyIdSet {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        m_table.ForEach(functor);
    }

    unsigned __int64 m_hashSeed;  // 0x00
    BodyIdSetTable m_table;       // 0x08
};

// The part of the world the block world is built on. Only its size matters here; the
// per-body work happens in the out-of-line walker.
class hknpWorld {
public:
    unsigned char m_fields[0x6D0];
};

// The functor the walker hands every pending body id to; it carries the world whose
// bodies are activated.
struct ActivatePendingBody {
    hknpWorld* m_world;
};

class hknpBSWorld : public hknpWorld {
public:
    void activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData);

private:
    void* m_userData;                        // 0x6D0
    unsigned char m_worldLock[8];            // 0x6D8  BSReadWriteLock
    BodyIdSet ActivateBodyPostCollideSet;    // 0x6E0
    BSSpinLock ActivateBodyPostCollideLock;  // 0x710
};

void hknpBSWorld::activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData)
{
    BSAutoLock<BSSpinLock> lock(ActivateBodyPostCollideLock);
    ActivatePendingBody visitor = { this };
    ActivateBodyPostCollideSet.ForEach(visitor);

    BodyIdSetTable& table = ActivateBodyPostCollideSet.m_table;
    if (table.m_entries) {
        unsigned int remaining = table.m_capacity;
        BodyIdSetEntry* slot = table.m_entries;
        while (remaining != 0) {
            --remaining;
            if (slot->m_next) {
                FUN_14063a6a0(slot->m_id, slot->m_id);
                slot->m_next = 0;
            }
            ++slot;
        }
    } else {
        table.m_capacity = 0;
    }
    table.m_freeCount = table.m_capacity;
    table.m_probeLimit = table.m_capacity;
}
}   // namespace f4m_141d6db40

// @f4 0x141d6dfb0
namespace f4m_141d6dfb0 {
struct Pair_141d6dfb0
{
    uint8_t  unk00[8];
    uint32_t a; // 0x08
    uint32_t b; // 0x0c
};

void FUN_141d7da20(void* links, uint32_t from, uint32_t to);

// An 8-byte value passed by value (unused here).
struct Arg_141d6dfb0
{
    void* value;
};

struct Object_141d6dfb0
{
    void FUN_141d6dfb0(Arg_141d6dfb0 unused, const Pair_141d6dfb0* pair);

    uint8_t unk000[0x718];
    uint8_t links[8]; // 0x718
};

// Links the pair both ways.
void Object_141d6dfb0::FUN_141d6dfb0(Arg_141d6dfb0 unused, const Pair_141d6dfb0* pair)
{
    FUN_141d7da20(links, pair->a, pair->b);
    FUN_141d7da20(links, pair->b, pair->a);
}
}   // namespace f4m_141d6dfb0
