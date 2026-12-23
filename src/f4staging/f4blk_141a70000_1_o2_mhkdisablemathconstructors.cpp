// src/f4staging/f4blk_141a70000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a71bb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a71bb0 {
// The game's Havok is built with HK_DISABLE_MATH_CONSTRUCTORS (no user copy constructor on hkVector4f).
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 (hknpThreadSafetyCheck: read access is taken around world lookups)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Holds read access to a physics world for its scope (as in the verified calcAerodynamics 0x141f957f0).
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

struct hknpContactJacobian;

// src: reasoned (the contact solver type the world holds at 0x310)
namespace hknpContactSolverType
{
enum Enum
{
    TYPE_0
};
}

namespace hknpContactJacobianUtil
{
// src: PC_PDB_2019 0x141894690
void disableContacts(hknpContactSolverType::Enum type, hknpContactJacobian* jac);
}

// src: reasoned (no map name: the number of contact points a jacobian holds)
int FUN_141894630(int type, hknpContactJacobian* jac);

struct hknpBodyIdBaseDiscriminant;

// The handle of a physics body (as in the verified 0x141a6bd10).
struct hknpBodyId : public hkHandle<hkUint32, 0x7FFFFFFF, hknpBodyIdBaseDiscriminant>
{
};

// One physics body (0x90 bytes); only the members used here.
struct hknpBody
{
    unsigned char m_transform[0x40];   // 0x00 hkTransformf
    hkUint32 m_flags;                  // 0x40
    unsigned char unk44[0x4c];
};

// The physics world (layout from the 2019 PC symbols; only the members used here).
class hknpWorld
{
public:
    // src: reasoned (Havok's read-checked body accessor)
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    unsigned char unk000[0x20];
    hkArray<hknpBody> m_bodies;                          // 0x20 (body manager)
    unsigned char unk030[0x2e0];
    hknpContactSolverType::Enum m_contactSolverType;     // 0x310
    unsigned char unk314[0x37c];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (hkcdManifold4, 128 bytes)
struct hkcdManifold4
{
    int m_numPoints;              // 0x00
    float m_minimumDistance;      // 0x04
    hkVector4f m_normal;          // 0x10
    hkVector4f m_weldNormal;      // 0x20
    float m_distances[4];         // 0x30
    hkVector4f m_positions[4];    // 0x40
};

// src: reasoned (only the members used here)
struct hknpManifoldCache
{
    unsigned char unk00[0x24];
    hkUint32 m_flags;             // 0x24
    hkUint8* m_jacobianBase;      // 0x28
    hkUint16 m_jacobianOffset;    // 0x30
};

// src: PC_PDB_2019 (hknpEvent: an hkCommand header)
struct hknpEvent
{
    unsigned char m_header[6];
};

// src: reasoned (a two-body event: the body ids at 0x8, then the shape keys)
struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];      // 0x08
};

// src: reasoned (only the members used here)
struct hknpManifoldProcessedEvent : public hknpBinaryBodyEvent
{
    hkUint32 m_shapeKeys[2];               // 0x10
    unsigned char unk18[8];
    hknpManifoldCache* m_manifoldCache;    // 0x20
    unsigned char unk28[8];
    int m_numContactPoints;                // 0x30

    // src: PC_PDB_2019 0x141739b30
    void getManifold(const hknpWorld& world, hkcdManifold4& manifold) const;
    hknpContactJacobian* getJacobian() const
    {
        return reinterpret_cast<hknpContactJacobian*>(m_manifoldCache->m_jacobianBase + m_manifoldCache->m_jacobianOffset);
    }
};

class hknpSolverData;
class hknpSimulationThreadContext;

// src: PC_PDB_2019 (hknpEventHandlerInput, 40 bytes)
struct hknpEventHandlerInput
{
    hknpWorld* m_world;                                       // 0x00
    hknpSolverData* m_solverData;                             // 0x08
    void* m_commandWriter;                                    // 0x10 hkBlockStream<hkCommand>::Writer*
    hknpSimulationThreadContext* m_simulationThreadContext;   // 0x18
    unsigned int m_bodiesAreReversed;                         // 0x20
};

// src: reasoned (Havok's contact point: the position, then the separating normal with the distance in w)
struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};

class hknpShape;
class hknpCharacterRigidBodyListener;

// src: PC_PDB_2019 (hknpCharacterRigidBody, 128 bytes)
class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    // src: reasoned names (the contact type byte: 0 for the manifold point, 1 for the added vertical point)
    enum ContactType
    {
        CONTACT_TYPE_MANIFOLD = 0,
        CONTACT_TYPE_VERTICAL = 1
    };

    // src: PC_PDB_2019 (hknpCharacterRigidBody::ContactPointInfo, 64 bytes)
    struct ContactPointInfo
    {
        // src: reasoned (the game stores the sticky factor, both shape keys as invalid and the manifold type before
        // anything else is filled in: a default constructor)
        ContactPointInfo()
            : m_stickyFactor(1.0f), m_characterShapeKey(0xFFFFFFFF), m_otherBodyShapeKey(0xFFFFFFFF),
              m_contactType(CONTACT_TYPE_MANIFOLD)
        {
        }

        hkContactPoint m_contactPoint;               // 0x00
        hknpBodyId m_otherBodyId;                    // 0x20
        float m_stickyFactor;                        // 0x24
        unsigned int m_characterShapeKey;            // 0x28
        unsigned int m_otherBodyShapeKey;            // 0x2c
        hkEnum<ContactType, unsigned char> m_contactType;   // 0x30
    };

    virtual void onCollisionDetected(const hknpEventHandlerInput& input, const hknpEvent& eventBase);

    hknpBodyId m_bodyId;                                      // 0x10
    const hknpShape* m_shape;                                 // 0x18
    hknpWorld* m_world;                                       // 0x20
    hkRefPtr<hknpCharacterRigidBodyListener> m_listener;      // 0x28
    hkVector4f m_up;                                          // 0x30
    float m_maxSlopeCosine;                                   // 0x40
    float m_maxSpeedForSimplexSolver;                         // 0x44
    float m_supportDistance;                                  // 0x48
    float m_hardSupportDistance;                              // 0x4c
    hkVector4f m_acceleration;                                // 0x50
    float m_maxForce;                                         // 0x60
    hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;   // 0x68
};

// src: reasoned (the listener's first own virtual, slot 4: returns zero to reject the contact)
class hknpCharacterRigidBodyListener : public hkReferencedObject
{
public:
    virtual hkBool32 onContactPointAdded(hknpCharacterRigidBody* characterRB,
                                         const hknpCharacterRigidBody::ContactPointInfo& contactInfo);
};

// src: PC_PDB_2019 0x141a71bb0
void hknpCharacterRigidBody::onCollisionDetected(const hknpEventHandlerInput& input, const hknpEvent& eventBase)
{
    const hknpManifoldProcessedEvent& event = static_cast<const hknpManifoldProcessedEvent&>(eventBase);
    const hknpManifoldCache* cache = event.m_manifoldCache;
    if (!(cache->m_jacobianOffset + cache->m_jacobianBase))
        return;
    int numContacts = event.m_numContactPoints;
    if (numContacts == -1)
        numContacts = FUN_141894630(0, event.getJacobian());
    if (!numContacts)
        return;
    if (event.m_manifoldCache->m_flags & 0x200000)
        return;

    hkcdManifold4 manifold;
    event.getManifold(*input.m_world, manifold);

    float minDistance = manifold.m_distances[0];
    int minIndex = 0;
    for (int i = 1; i < manifold.m_numPoints; i++)
    {
        if (!(manifold.m_distances[i] >= minDistance))
        {
            minDistance = manifold.m_distances[i];
            minIndex = i;
        }
    }

    hkSimdFloat32 distance;
    distance.setFromFloat(minDistance);
    ContactPointInfo contactInfo;
    const hknpBodyId bodyId = event.m_bodyIds[1 - input.m_bodiesAreReversed];
    contactInfo.m_otherBodyId = bodyId;
    hkVector4f position = manifold.m_positions[minIndex];
    hkVector4f normal = manifold.m_normal;
    contactInfo.m_characterShapeKey = event.m_shapeKeys[input.m_bodiesAreReversed];
    contactInfo.m_otherBodyShapeKey = event.m_shapeKeys[1 - input.m_bodiesAreReversed];
    if (input.m_bodiesAreReversed)
    {
        position.addMul(normal, distance);
        normal.setNeg<3>(normal);
    }
    hknpWorld* world = m_world;
    contactInfo.m_contactPoint.m_position = position;
    contactInfo.m_contactPoint.m_separatingNormal.setXYZ_W(normal, distance);
    const hknpBody& body = world->getBody(bodyId);
    if (!(body.m_flags & 5))
        contactInfo.m_stickyFactor = 0.0f;

    if (m_listener && !m_listener->onContactPointAdded(this, contactInfo))
    {
        if (event.m_manifoldCache)
        {
            hknpWorld* inWorld = input.m_world;
            hknpContactJacobian* jac = event.getJacobian();
            hknpContactSolverType::Enum type;
            {
                hknpReadAccessScope readAccess(inWorld->m_threadSafetyCheck);
                type = inWorld->m_contactSolverType;
            }
            hknpContactJacobianUtil::disableContacts(type, jac);
        }
        return;
    }
    m_manifold.pushBack(contactInfo);

    const hkSimdFloat32 cosAngle = m_up.dot<3>(normal);
    if (cosAngle.getReal() > 1.192092896e-07f && !(cosAngle.getReal() >= m_maxSlopeCosine))
    {
        hkVector4f d;
        d.setAll(distance);
        d.setMin(d, hkVector4f::getConstant<HK_QUADREAL_0>());
        contactInfo.m_contactType = CONTACT_TYPE_VERTICAL;
        contactInfo.m_stickyFactor = 0.0f;
        contactInfo.m_contactPoint.m_position = position;
        hkVector4f horizontal;
        horizontal.setSubMul(normal, m_up, cosAngle);
        horizontal.normalize<3>();
        contactInfo.m_contactPoint.m_separatingNormal.setXYZ_W(horizontal, d);
        if (!m_listener || m_listener->onContactPointAdded(this, contactInfo))
            m_manifold.pushBack(contactInfo);
    }
}
}   // namespace f4m_141a71bb0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
