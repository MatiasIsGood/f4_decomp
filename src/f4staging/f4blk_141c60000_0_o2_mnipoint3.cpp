// src/f4staging/f4blk_141c60000_0_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"

// @f4 0x141c60ab0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141c60ab0 {
#define NIPOINT3_SPECIAL_MEMBERS

class NiRTTI;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiCloningProcess;
class NiStream;
class NiNode;
class NiPSysData;
class NiParticleSystem;
class NiColorA;
class NiQuaternion;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;

template<class T> class NiPointer
{
public:
    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    virtual void LoadBinary(NiStream& arStream);
    virtual void LinkObject(NiStream& arStream);
    virtual bool RegisterStreamables(NiStream& arStream);
    virtual void SaveBinary(NiStream& arStream);
    virtual bool IsEqual(NiObject* apObject);
    virtual void ProcessClone(NiCloningProcess& arCloning);
    virtual void PostLinkObject(NiStream& arStream);
    virtual void UnknownVirtual110();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    NiPoint4 m_pEntry[3];
};

class NiTransform { public: NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
class __declspec(align(16)) NiBound { public: NiPoint3 m_kCenter; float m_fRadius; };

class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

class NiParticleInfo
{
public:
    NiPoint3 velocity;  // name is a guess: passed on as the linear velocity
    float uiUnknown0C;  // meaning unknown
    float uiUnknown10;  // meaning unknown
    float uiUnknown14;  // meaning unknown
    unsigned short uiUnknown18; // meaning unknown
    unsigned short uiUnknown1A; // meaning unknown
    unsigned short uiUnknown1C;   // meaning unknown
    unsigned short uiUnknown1E;   // meaning unknown
};

class NiParticlesData : public NiObject
{
public:
    bool uiUnknown10; // meaning unknown
    unsigned short uiUnknown12; // meaning unknown
    unsigned short uiUnknown14; // meaning unknown
    NiBound uiUnknown18; // meaning unknown
    NiQuaternion* uiUnknown30; // meaning unknown
    void* uiUnknown38; // meaning unknown
    void* uiUnknown40; // meaning unknown
    void* uiUnknown48; // meaning unknown
    void* uiUnknown50; // meaning unknown
    float* uiUnknown58; // meaning unknown
    NiPoint3* rotationAxes; // name is a guess: scaled by m_pfRotationSpeeds into the angular velocity
    NiColorA* uiUnknown68; // meaning unknown
    unsigned char* uiUnknown70; // meaning unknown
    unsigned int uiUnknown78; // meaning unknown
    float uiUnknown7C; // meaning unknown
    float uiUnknown80; // meaning unknown
    float uiUnknown84; // meaning unknown
    float uiUnknown88; // meaning unknown
    unsigned short uiUnknown8C; // meaning unknown
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles, m_usAddedParticlesBase;
};

class NiMeshPSysData : public NiPSysData
{
public:
    NiPointer<NiNode> m_spParticleMeshes;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float, NiPSysData*, NiPoint3*, NiPoint3*, NiColorA*);
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysRotationModifier : public NiPSysModifier {};

class NiPSysMeshUpdateModifier : public NiPSysModifier
{
public:
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
    NiTObjectArray<NiPointer<NiAVObject> > m_kMeshes;
};

class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier
{
public:
    class ICollisionObjectHandler
    {
    public:
        virtual void UnknownVirtual00();
        virtual void UnknownVirtual08(NiAVObject*, const NiPoint3&, const NiPoint3&);
    };
    ICollisionObjectHandler* pCollisionObjectHandler;
    NiPointer<NiPSysRotationModifier> spRotationModifier;
    virtual void Initialize(NiPSysData*, unsigned short, NiPoint3*);
};

extern NiMatrix3 DAT_143848810;
extern NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x141c60ab0
void BSPSysHavokUpdateModifier::Initialize(NiPSysData* apData, unsigned short ausNewParticle, NiPoint3* apVerts)
{
    NiPSysMeshUpdateModifier::Initialize(apData, ausNewParticle, apVerts);
    NiAVObject* mesh = static_cast<NiMeshPSysData*>(apData)->m_spParticleMeshes.m_pObject->m_kChildren.m_pBase[ausNewParticle].m_pObject;
    const NiPoint3& velocity = apData->m_pkParticleInfo[ausNewParticle].velocity;
    mesh->m_kLocal.m_Translate = apVerts[ausNewParticle];
    mesh->m_kLocal.m_Rotate = DAT_143848810;
    NiPoint3 linearVelocity;
    linearVelocity.x = velocity.x;
    linearVelocity.y = velocity.y;
    linearVelocity.z = velocity.z;
    if (spRotationModifier.m_pObject)
        spRotationModifier.m_pObject->Initialize(apData, ausNewParticle, apVerts);
    NiPoint3 angularVelocity;
    if (apData->rotationAxes && apData->m_pfRotationSpeeds)
    {
        const NiPoint3& axis = apData->rotationAxes[ausNewParticle];
        float speed = apData->m_pfRotationSpeeds[ausNewParticle];
        angularVelocity = NiPoint3(speed * axis.x, speed * axis.y, speed * axis.z);
    }
    else
    {
        angularVelocity.x = DAT_145c08da0.x;
        angularVelocity.y = DAT_145c08da0.y;
        angularVelocity.z = DAT_145c08da0.z;
    }
    if (pCollisionObjectHandler)
        pCollisionObjectHandler->UnknownVirtual08(mesh, linearVelocity, angularVelocity);
}
}   // namespace f4m_141c60ab0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
