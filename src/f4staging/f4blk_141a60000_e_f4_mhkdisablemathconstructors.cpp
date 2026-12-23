// src/f4staging/f4blk_141a60000_e_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a6e960
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a6e960 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
// src: Havok SDK (hkLocalFrame.h)
class hkLocalFrame : public hkReferencedObject
{
};

// src: Havok SDK (hknpTypes.h)
struct hknpBodyId
{
    hknpBodyId() {}
    hkUint32 m_serialAndIndex;
};

struct hknpMotionId
{
    hknpMotionId() {}
    hkUint32 m_value;
};

// src: Havok SDK (hknpBody.h)
struct hknpBody
{
    enum FlagsEnum
    {
        DONT_COLLIDE = 1 << 8,
    };
};

// src: Havok SDK (hknpBodyCinfo.h)
struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hkUint8 m_qualityId;
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint32 m_flags;
    hkReal m_collisionLookAheadDistance;
    hkStringPtr m_name;
    hkUint64 m_userData;
    hkVector4 m_position;
    hkQuaternion m_orientation;
    hkUint8 m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

// src: Havok SDK (hknpMotionCinfo.h)
struct hknpMotionCinfo
{
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo* bodyCinfos, int numBodyCinfos);

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    hkReal m_inverseMass;
    hkReal m_massFactor;
    hkReal m_maxLinearAccelerationDistancePerStep;
    hkReal m_maxRotationToPreventTunneling;
    hkVector4 m_inverseInertiaLocal;
    hkVector4 m_centerOfMassWorld;
    hkQuaternion m_orientation;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
};

// src: Havok SDK (hknpThreadSafetyCheck.h)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// src: Havok SDK (hknpWorld.h)
class hknpWorld
{
public:
    enum AdditionMode
    {
        ADD_BODY_NOW = 0,
        ADD_BODY_IN_NEXT_STEP = 1,
        DO_NOT_ADD_BODY = 2,
    };

    enum AdditionFlagsEnum
    {
        NO_ADDITION_FLAGS = 0,
    };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    hknpMotionId createMotion(const hknpMotionCinfo& motionCinfo);
    hknpBodyId createBody(const hknpBodyCinfo& bodyCinfo, AdditionMode additionMode, AdditionFlags additionFlags);

    // Creates a motion for the body and then the body, under the write check.
    __forceinline hknpBodyId createRigidBody(const hknpBodyCinfo& bodyCinfo, const hknpMotionCinfo& motionCinfo,
                                      AdditionMode additionMode, AdditionFlags additionFlags)
    {
        WriteCheck check(this);
        hknpBodyCinfo cinfo = bodyCinfo;
        cinfo.m_motionId = createMotion(motionCinfo);
        return createBody(cinfo, additionMode, additionFlags);
    }

    struct WriteCheck
    {
        WriteCheck(hknpWorld* world) : m_check(&world->m_threadSafetyCheck)
        {
            m_check->acquireWriteAccess();
            m_check->acquireReadAccess();
            m_check->releaseReadAccess();
        }
        ~WriteCheck() { m_check->releaseWriteAccess(); }

        hknpThreadSafetyCheck* m_check;
    };

    hkUint8 m_data[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: Havok SDK (hknpCharacterProxy.h)
class hknpCharacterProxy : public hkReferencedObject
{
protected:
    void addCharacterProperty();

public:
    hkArray<void*> m_listeners;
    const hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    hknpWorld* m_world;
    hkTransform m_transform;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
    void addPhantom();
};

// Adds the keyframed body that represents the character in the world.
// src: PC_PDB_2019 0x141a6e960
void hknpCharacterProxyInternals::addPhantom()
{
    hknpBodyCinfo binfo;
    binfo.m_collisionFilterInfo = m_collisionFilterInfo;
    binfo.m_flags |= hknpBody::DONT_COLLIDE;
    binfo.m_position = m_transform.getTranslation();
    binfo.m_shape = m_shape;
    binfo.m_orientation.set(m_transform.getRotation());

    hknpMotionCinfo minfo;
    minfo.initializeAsKeyFramed(&binfo, 1);

    m_bodyId = m_world->createRigidBody(binfo, minfo, hknpWorld::DO_NOT_ADD_BODY, hknpWorld::AdditionFlags(0));
    addCharacterProperty();
}
}   // namespace f4m_141a6e960
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
