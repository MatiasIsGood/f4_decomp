// src/f4staging/f4blk_141dc0000_9_o2_mhkmasktocmpfdat142e44090.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e44090
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C" __declspec(align(16)) const int DAT_142e44090[16 * 4];

// @f4 0x141dc9c30
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141dc9c30 {
#define HK_MASKTOCMP_F DAT_142e44090
   // the float comparison mask table

extern unsigned int DAT_146543de8;   // a material id compared with the character shape material  // src: reasoned

class bhkCharacterController;
class hknpShape;
class hknpBSWorld;
class hknpWorld;

// src: reasoned (hk2014 hknpBodyId)
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

// src: reasoned (hk2014 hkContactPoint)
class hkContactPoint
{
public:
    hkVector4f m_position;           // 00
    hkVector4f m_separatingNormal;   // 10
};

// src: reasoned (hk2014 hknpBody, the fields read here)
struct hknpBody
{
    hkUint8 m_transform[0x40];       // 00
    hkUint32 m_flags;                // 40
    hkUint32 m_collisionFilterInfo;  // 44
    hkUint8 m_unk48[0x18];
    hknpBodyId m_id;                 // 60
    hkUint8 m_unk64[0x2c];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned (the fields read here)
class hknpBSWorld
{
public:
    hkUint8 m_unk00[0x20];
    hkArray<hknpBody> m_bodies;                   // 20
    hkUint8 m_unk30[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;    // 690
};

class bhkWorld
{
public:
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController& arController);

    hkUint8 m_unk00[0x60];
    hknpBSWorld* m_pWorld;   // 60  src: reasoned
};

class hknpCharacterRigidBodyListener;

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    enum ContactType
    {
    };

    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;                             // 00
        hknpBodyId m_otherBodyId;                                  // 20
        float m_stickyFactor;                                      // 24
        unsigned int m_characterShapeKey;                          // 28
        unsigned int m_otherBodyShapeKey;                          // 2c
        hkEnum<ContactType, unsigned char> m_contactType;          // 30
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;      // 31
    };

    hknpBodyId m_bodyId;                                // 10
    const hknpShape* m_shape;                           // 18
    hknpWorld* m_world;                                 // 20
    hknpCharacterRigidBodyListener* m_listener;         // 28
    hkVector4f m_up;                                    // 30
    float m_maxSlopeCosine;                             // 40
    float m_maxSpeedForSimplexSolver;                   // 44
    float m_supportDistance;                            // 48
    float m_hardSupportDistance;                        // 4c
    hkVector4f m_acceleration;                          // 50
    float m_maxForce;                                   // 60
    hkArray<ContactPointInfo> m_manifold;               // 68
};

// src: reasoned (the game's character rigid body keeps the step and dynamic-body contacts of the frame)
class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    hkArray<ContactPointInfo> m_stepContacts;           // 80
    hkArray<ContactPointInfo> m_dynamicContacts;        // 90
};

// src: reasoned (the proxy contact handed to IsStep)
class hknpCharacterProxy
{
public:
    struct Contact
    {
        hkVector4f m_position;       // 00
        hkVector4f m_normal;         // 10
        float m_unk20;               // 20
        float m_distance;            // 24
        hknpBodyId m_bodyId;         // 28
        hkUint32 m_shapeKey;         // 2c
        hkUint32 m_characterShapeKey;      // 30
        hkUint32 m_collisionFilterInfo;    // 34
    };
};

// src: reasoned (listener told about each step contact)
class bhkCharacterStepListener
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void OnStepContact(const hknpCharacterProxy::Contact& arContact);   // 18
};

class hknpCharacterRigidBodyListener
{
public:
    virtual ~hknpCharacterRigidBodyListener();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody* apCharacterRB, hknpCharacterRigidBody::ContactPointInfo& arContactInOut);
    hkUint8 m_unk08[0x8];
};

class bhkCharacterController
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual bhkWorld* GetbhkWorld() const;   // 200  src: reasoned

    hknpShape* GetShape() const;

protected:
    static bhkCharacterController* GetCharController(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsStep(const hknpCharacterProxy::Contact& arContact);

public:
    hkUint8 m_unk08[0x260];
    bhkCharacterStepListener* pStepListener;   // 268  src: reasoned
    hkUint8 m_unk270[0x90];
    hkUint32 uiFlags;                          // 300  src: reasoned
    hkUint8 m_unk304[0x114];
    float fStepNormalLimit;                    // 418  src: reasoned
    hkUint8 m_unk41c[0x34];
};

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiShapeKey);
}

class bhkCharRigidBodyController : public bhkCharacterController, public hknpCharacterRigidBodyListener
{
public:
    virtual unsigned int filterContactPoint(hknpCharacterRigidBody* apCharacterRB, hknpCharacterRigidBody::ContactPointInfo& arContactInOut);
};

// src: PC_PDB_2019 0x141dc9c30
unsigned int bhkCharRigidBodyController::filterContactPoint(hknpCharacterRigidBody* apCharacterRB, hknpCharacterRigidBody::ContactPointInfo& arContactInOut)
{
    bool bAccept = true;
    hknpBSWorld* pWorld = GetbhkWorld()->m_pWorld;
    const int iBodyIndex = arContactInOut.m_otherBodyId.m_serialAndIndex;
    pWorld->m_threadSafetyCheck.acquireReadAccess();
    const hknpBody& rOtherBody = pWorld->m_bodies[iBodyIndex];
    pWorld->m_threadSafetyCheck.releaseReadAccess();

    hknpBSCharacterRigidBody* pCharRB = static_cast<hknpBSCharacterRigidBody*>(apCharacterRB);
    const bool bOtherIsCharacter = (rOtherBody.m_collisionFilterInfo & 0x7f) == 30;
    const bool bSkipContactFilter = (uiFlags >> 17) & 1;
    if (!bSkipContactFilter && GetbhkWorld()->IsCharacterRegisteredForNextUpdate(*this))
    {
        const bool bIgnoreCharacters = (uiFlags >> 27) & 1;
        if (bIgnoreCharacters)
        {
            if (bOtherIsCharacter || (rOtherBody.m_collisionFilterInfo & 0x7f) == 33)
                bAccept = false;
        }
        else if (bOtherIsCharacter)
        {
            bhkCharacterController* pOther = GetCharController(pWorld, rOtherBody.m_id);
            if (pOther)
            {
                const bool bOtherIgnoresCharacters = (pOther->uiFlags >> 27) & 1;
                if (bOtherIgnoresCharacters)
                    bAccept = false;
            }
        }

        if (bAccept)
        {
            if (!(rOtherBody.m_flags & 5))
            {
                bAccept = false;
                if (arContactInOut.m_otherBodyId.m_serialAndIndex != 0x7fffffff)
                    pCharRB->m_dynamicContacts.pushBack(arContactInOut);
            }
            else if (fStepNormalLimit > arContactInOut.m_contactPoint.m_separatingNormal(2))
            {
                hknpCharacterProxy::Contact proxyContact;
                proxyContact.m_position = arContactInOut.m_contactPoint.m_position;
                proxyContact.m_normal = arContactInOut.m_contactPoint.m_separatingNormal;
                proxyContact.m_bodyId = arContactInOut.m_otherBodyId;
                proxyContact.m_characterShapeKey = arContactInOut.m_characterShapeKey;
                proxyContact.m_distance = arContactInOut.m_contactPoint.m_separatingNormal(3);
                proxyContact.m_shapeKey = arContactInOut.m_otherBodyShapeKey;
                proxyContact.m_collisionFilterInfo = rOtherBody.m_collisionFilterInfo;
                if (IsStep(proxyContact))
                {
                    pCharRB->m_stepContacts.pushBack(arContactInOut);
                    pStepListener->OnStepContact(proxyContact);
                    bAccept = false;
                }
            }
        }
    }

    if (bAccept)
    {
        const unsigned int uiShapeKey = arContactInOut.m_characterShapeKey;
        if (uiShapeKey != 0xffffffff && apCharacterRB && apCharacterRB->m_world)
        {
            const unsigned int uiCharacterMaterial = DAT_146543de8;
            if (bhkUtilFunctions::GetMaterialForShape(GetShape(), uiShapeKey) == uiCharacterMaterial
                && (rOtherBody.m_collisionFilterInfo & 0x7f) != 30)
                bAccept = false;
        }
    }
    return bAccept;
}
}   // namespace f4m_141dc9c30
#pragma pop_macro("HK_MASKTOCMP_F")
