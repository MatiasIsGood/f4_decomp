// src/f4staging/f4blk_1414b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1414b3820
namespace f4m_1414b3820 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b3820
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b3820
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b3820
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpBodyId m_motionId;     // 0x68
	char m_unknown06c[0x24];
};

// src: PC_PDB_2019 0x1414b3820
class hknpMotion
{
	public:
		char m_unknown000[0x40];
		hkVector4f m_linearVelocity;   // 0x40
		char m_unknown050[0x30];
};

// src: PC_PDB_2019 0x1414b3820
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b3820
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b3820
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b3820
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b3820
		void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b3820
void hknpWorld::setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f velocityChange;
		velocityChange.setSub(linearVelocity, motion.m_linearVelocity);
		velocityChange.setAbs(velocityChange);

		if ( !velocityChange.lessEqual(hkVector4f::getConstant<HK_QUADREAL_EPS>()).allAreSet(hkVector4ComparisonMask::MASK_XYZ) )
		{
			if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
				activateBody(bodyId);

			motion.m_linearVelocity.setXYZ_0(linearVelocity);
			hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
			m_signals.m_bodyChanged.fire(this, bodyId);
		}
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b3820

// @f4 0x1414b3b40
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414b3b40 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
};
class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
class hknpBody {
public:
  hkTransformf m_transform;
  enum Flags {
    STATIC = 1,
    DYNAMIC = 2,
    ACTIVE = 8,
    ACTIVE_OR_STATIC = STATIC | ACTIVE
  };
  hkFlags<Flags, unsigned> m_flags;
  bool testFlags(Flags mask) const {
    const Flags selected = static_cast<Flags>(m_flags.get() & mask);
    return (static_cast<unsigned char>(selected) &
            static_cast<unsigned char>(selected)) != 0;
  }
  char collisionState[0x24];
  int m_motionId;
  char motionState[0x24];
};
static __forceinline void addQuaternionAxisTerm(hkVector4f &result,
                                                hkVector4f axis,
                                                const hkVector4f &direction) {
  result.addMul(axis, axis.dot<3>(direction));
}
class hknpMotion {
public:
  hkVector4f m_centerOfMass;
  hkQuaternionf m_orientation;
  char massProperties[32];
  hkVector4f m_linearVelocity, m_angularVelocity;
  char motionState[32];
  void setAngularVelocity(const hkVector4f &angularVelocity) {
    const hkQuaternionf &orientation = m_orientation;
    const hkVector4f &imag = orientation.getImag();
    hkVector4f result, cross;
    hkSimdFloat32 real = imag.getComponent<3>();
    result.setMul(angularVelocity,
                  real * real -
                      hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    addQuaternionAxisTerm(result, imag, angularVelocity);
    cross.setCross(angularVelocity, imag);
    result.addMul(cross, real);
    m_angularVelocity.setAdd(result, result);
  }
  hkVector4f getAngularVelocity() const {
    hkVector4f velocity;
    velocity._setRotatedDir(m_orientation, m_angularVelocity);
    return velocity;
  }
};
class hknpWorld {
public:
  char worldState[0x20];
  hknpBody *m_bodies;
  char bodyManager[0xb8];
  hknpMotion *m_motions;
  char motionManager[0x450];
  char m_bodyVelocityChanged[0x158];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  void activateBody(hknpBodyId);
  void setBodyVelocity(hknpBodyId, const hkVector4f &, const hkVector4f &);
};
extern void FUN_1414b7050(hknpWorld *, hknpBodyId, const hknpMotion &);
extern void FUN_1414b8940(void *, hknpWorld *, hknpBodyId);

// src: PC_PDB_2019 0x1414b3b40
void hknpWorld::setBodyVelocity(hknpBodyId bodyId,
                                const hkVector4f &linearVelocity,
                                const hkVector4f &angularVelocity) {
  m_threadSafetyCheck.acquireWriteAccess();
  m_threadSafetyCheck.acquireReadAccess();
  m_threadSafetyCheck.releaseReadAccess();
  m_threadSafetyCheck.acquireReadAccess();
  const hknpBody &body = m_bodies[static_cast<int>(bodyId.value())];
  m_threadSafetyCheck.releaseReadAccess();
  if (body.m_flags.get() & hknpBody::DYNAMIC) {
    int motionId = body.m_motionId;
    m_threadSafetyCheck.acquireWriteAccess();
    hknpMotion &motion = m_motions[motionId];
    m_threadSafetyCheck.releaseWriteAccess();
    const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    if (!linearVelocity.allEqual<3>(motion.m_linearVelocity, epsilon) ||
        !angularVelocity.allEqual<3>(motion.getAngularVelocity(), epsilon)) {
      if (!body.testFlags(hknpBody::ACTIVE_OR_STATIC))
        activateBody(bodyId);
      motion.m_linearVelocity.setXYZ_0(linearVelocity);
      motion.setAngularVelocity(angularVelocity);
      FUN_1414b7050(this, bodyId, motion);
      FUN_1414b8940(m_bodyVelocityChanged, this, bodyId);
    }
  }
  m_threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b3b40
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414b3d70
namespace f4m_1414b3d70 {
struct hknpBodyId
{
    int value;
};

struct hknpThreadSafetyCheck
{
    unsigned char data;
};

struct hknpBody
{
    uint8_t pad0[0x40];
    int flags;
    uint8_t pad44[0x24];
    int motionId;
};

struct hknpMotion
{
    unsigned char data;
};

struct hknpWorld
{
    unsigned char pad0[0x20];
    hknpBody* bodies;
    unsigned char pad28[0xb8];
    hknpMotion* motions;
    unsigned char pade8[0x450];
    unsigned char signal;
    unsigned char pad539[0x157];
    hknpThreadSafetyCheck threadSafetyCheck;
};

extern "C" void FUN_1414b2500(hknpThreadSafetyCheck* check);
extern "C" void FUN_1414b2640(hknpThreadSafetyCheck* check);
extern "C" void FUN_1414b2700(hknpThreadSafetyCheck* check);
extern "C" void FUN_1414b28c0(hknpThreadSafetyCheck* check);
extern "C" void FUN_1414c08d0(hknpWorld* world, hknpBodyId bodyId);
extern "C" void FUN_1414b7050(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);
extern "C" void FUN_1414b8940(void* signal, hknpWorld* world, hknpBodyId bodyId);
extern "C" void FUN_14174ef80(hknpMotion* motion, const void* velocity, const void* position);

void FUN_1414b3d70(hknpWorld* world, hknpBodyId bodyId, const void* velocity, const void* position)
{
    hknpThreadSafetyCheck* check = &world->threadSafetyCheck;
    FUN_1414b2700(check);
    FUN_1414b2500(check);
    FUN_1414b2640(check);
    FUN_1414b2500(check);
    __int64 index = bodyId.value;
    hknpBody* body = (hknpBody*)((__int64)world->bodies + ((index + index * 8) << 4));
    FUN_1414b2640(check);
    int flags = (&body->flags)[0];
    if ((flags & 2) != 0)
    {
        uint32_t activateFlags = flags & 9;
        if (0 == activateFlags)
        {
            FUN_1414c08d0(world, bodyId);
        }
        __int64 motionIndex = body->motionId;
        FUN_1414b2700(check);
        hknpMotion* motion = (hknpMotion*)((__int64)world->motions + (motionIndex << 7));
        FUN_1414b28c0(check);
        FUN_14174ef80(motion, velocity, position);
        FUN_1414b7050(world, bodyId, *motion);
        FUN_1414b8940(&world->signal, world, bodyId);
    }
    FUN_1414b28c0(check);
}
}   // namespace f4m_1414b3d70

// @f4 0x1414b3e60
namespace f4m_1414b3e60 {
struct Tag {};
struct Object;
struct Object2;
struct Object3;

struct hknpBodyId
{
    int value;
};

struct Object
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0xb8];
    void* me0;
    uint8_t pade8[0x450];
    uint8_t m538;
    uint8_t pad539[0x157];
    unsigned char m690;
};

struct Object2
{
    uint8_t pad0[0x40];
    int32_t m40;
    uint8_t pad44[0x24];
    int m68;
};

struct Object3
{
    uint8_t pad0[0x20];
    double m20;
    uint8_t pad28[0x18];
    __m128 m40;
};

void* FUN_1414b2500(void*);
void* FUN_1414b2640(void*);
void* FUN_1414b2700(void*);
void* FUN_1414b28c0(void*);
void* FUN_1414b7050(Object*, hknpBodyId, const Object3&);
void* FUN_1414b8940(void*, Object*, hknpBodyId);
void* FUN_1414c08d0(Object*, hknpBodyId);

void FUN_1414b3e60(Object* apArg1, hknpBodyId bodyId, const void* apArg3, Tag)
{
    unsigned char* check = &apArg1->m690;
    FUN_1414b2700(check);
    FUN_1414b2500(check);
    FUN_1414b2640(check);
    FUN_1414b2500(check);
    Object2* value5 = (Object2*)((uint8_t*)apArg1->m20 + (int64_t)bodyId.value * 144);
    FUN_1414b2640(check);
    if (((&value5->m40)[0] & 2) != 0)
    {
        if (0 == (value5->m40 & 9u))
        {
            FUN_1414c08d0(apArg1, bodyId);
        }
        auto t1 = (&value5->m68)[0];
        FUN_1414b2700(check);
        __int64 value8 = (__int64)t1;
        auto t3 = (uint8_t*)apArg1->me0;
        Object3* value10 = (Object3*)(t3 + (value8 << 7));
        FUN_1414b28c0(check);
        __m128i xmm0 = _mm_castpd_si128(_mm_load_sd(&value10->m20));
        __m128i xmm1 = _mm_setzero_si128();
        xmm1 = _mm_unpacklo_epi16(xmm1, xmm0);
        __m128 result = _mm_castsi128_ps(xmm1);
        result = _mm_shuffle_ps(result, result, 0xff);
        result = _mm_mul_ps(result, *(__m128*)apArg3);
        result = _mm_add_ps(result, value10->m40);
        value10->m40 = result;
        FUN_1414b7050(apArg1, bodyId, *value10);
        FUN_1414b8940(&apArg1->m538, apArg1, bodyId);
    }
    FUN_1414b28c0(check);
}
}   // namespace f4m_1414b3e60

// @f4 0x1414b3f60
namespace f4m_1414b3f60 {
// Havok physics world body commands (Dynamics/World).

class hknpWorld;

// src: PC_PDB_2019 0x1414b3f60
struct hknpBodyId
{
	int m_value;
};

// src: PC_PDB_2019 0x1414b3f60
enum hknpBodyFlag
{
	BODY_FLAG_KINEMATIC = 0x1,
	BODY_FLAG_ACTIVE = 0x2,
	BODY_FLAG_STATIC = 0x8
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpBody
{
	char m_unknown000[0x40];
	unsigned int m_flags;      // 0x40
	char m_unknown044[0x24];
	hknpBodyId m_motionId;     // 0x68
	char m_unknown06c[0x24];
};

// src: reasoned: fields at the offsets the body commands read
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
		char m_unknown028[0x18];
		hkVector4f m_linearVelocity;              // 0x40
		hkVector4f m_angularVelocity;             // 0x50
		char m_unknown060[0x20];
};

// src: PC_PDB_2019 0x1414b3f60
class hknpThreadSafetyCheck
{
	public:
		void acquireReadAccess();
		void releaseReadAccess();
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PC_PDB_2019 0x1414b3f60
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		void fire(ARG1 arg1, ARG2 arg2);

		char m_unknown000[0x10];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpWorldSignals
{
	char m_unknown000[0x88];
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;   // 0x88
	char m_unknown098[0x50];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpBodyManager
{
	char m_unknown000[0x10];
	hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;   // 0x10
	char m_unknown020[0xa8];
};

// src: PC_PDB_2019 0x1414b3f60
struct hknpMotionManager
{
	char m_unknown000[0x8];
	hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;   // 0x8
	char m_unknown018[0x30];
};

// src: PC_PDB_2019 0x1414b7050
void hknpWorld_updateBodyAabbOfAcceleratedMotion(hknpWorld* world, hknpBodyId bodyId, const hknpMotion& motion);

// src: PC_PDB_2019 0x1414b3f60
class hknpWorld
{
	public:
		void activateBody(hknpBodyId bodyId);

		// src: PC_PDB_2019 0x1414b3f60
		void applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& angularImpulse);

		char m_unknown000[0x10];
		hknpBodyManager m_bodyManager;             // 0x10
		hknpMotionManager m_motionManager;         // 0xd8
		char m_unknown120[0x390];
		hknpWorldSignals m_signals;                // 0x4b0
		char m_unknown598[0xf8];
		hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 0x1414b3f60
void hknpWorld::applyBodyAngularImpulse(hknpBodyId bodyId, const hkVector4f& angularImpulse)
{
	hknpThreadSafetyCheck& threadSafetyCheck = m_threadSafetyCheck;

	threadSafetyCheck.acquireWriteAccess();
	threadSafetyCheck.acquireReadAccess();
	threadSafetyCheck.releaseReadAccess();
	threadSafetyCheck.acquireReadAccess();
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];
	threadSafetyCheck.releaseReadAccess();

	if ( (body.m_flags & BODY_FLAG_ACTIVE) != 0 )
	{
		if ( 0 == (body.m_flags & (BODY_FLAG_KINEMATIC | BODY_FLAG_STATIC)) )
			activateBody(bodyId);

		hknpBodyId motionId = body.m_motionId;
		threadSafetyCheck.acquireWriteAccess();
		hknpMotion& motion = m_motionManager.m_motions[motionId.m_value];
		threadSafetyCheck.releaseWriteAccess();

		hkVector4f inverseInertia;
		inverseInertia.load<4>(motion.m_inverseInertia);

		// The impulse turns into a world-space angular velocity change.
		hkVector4f angularVelocityChange;
		angularVelocityChange._setRotatedInverseDir(motion.m_orientation, angularImpulse);
		angularVelocityChange.mul(inverseInertia);
		motion.m_angularVelocity.add(angularVelocityChange);

		hknpWorld_updateBodyAabbOfAcceleratedMotion(this, bodyId, motion);
		m_signals.m_bodyChanged.fire(this, bodyId);
	}

	threadSafetyCheck.releaseWriteAccess();
}
}   // namespace f4m_1414b3f60
