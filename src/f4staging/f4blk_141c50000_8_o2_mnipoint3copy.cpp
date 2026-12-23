// src/f4staging/f4blk_141c50000_8_o2_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141c580a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_141c580a0 {
// src: fnv_decomp niparticlesystem.cpp:209 + PC_PDB_2019 0x141c580a0
// src: Gamebryo 2.6 CoreLibs/NiMain/NiBound.inl:46, CoreLibs/NiMain/NiRTTI.h:90-102
// src: CommonLibF4 (names) RE/NetImmerse/NiObject.h, RE/NetImmerse/NiTimeController.h
#define NIPOINT3COPY_SPECIAL_MEMBERS

class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiBlendInterpolator;
class NiCloningProcess;
class NiControllerManager;
class NiFixedString;
class NiGeometry;
class NiInterpolator;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticles;
class NiParticleSystem;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

template<class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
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
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    virtual void LoadBinary(NiStream& kStream);
    virtual void LinkObject(NiStream& kStream);
    virtual bool RegisterStreamables(NiStream& kStream);
    virtual void SaveBinary(NiStream& kStream);
    virtual bool IsEqual(NiObject* pkObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream& kStream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* pkGroup);
    virtual NiControllerManager* IsNiControllerManager();

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->m_pkBaseRTTI)
        {
            if (pkTmp == pkRTTI)
                return true;
        }
        return false;
    }

    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        return IsKindOf(pkRTTI) ? (NiObject*)this : 0;
    }

    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return 0;
        return pkObject->DynamicCast(pkRTTI);
    }
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;

    inline void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }
};

class NiParticlesData : public NiObject
{
public:
    virtual void SetActiveVertexCount(unsigned short usActive);
    virtual unsigned short GetActiveVertexCount();
    virtual void RemoveParticle(unsigned short usParticle);
    virtual void CalculateNormals();

    unsigned char m_pad10[0x80];
};

class NiPSysData : public NiParticlesData
{
public:
    virtual unsigned short AddParticle();
    virtual void ResolveAddedParticles();

    unsigned char m_pad90[0x10];
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* pkPos, NiPoint3* pkVel, void* pkColor);
    virtual void Initialize(NiPSysData* pkData, unsigned short usNewParticle, NiPoint3* pkPos);
    virtual void HandleReset();
};

class NiTimeController : public NiObject
{
public:
    virtual void Start(float fTime);
    virtual void Stop();
    virtual void Update(NiUpdateData& kUpdateData);
    virtual void SetTarget(NiObjectNET* pkTarget);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float fTime);
    virtual void OnPreDisplay();
    virtual bool IsStreamable() const;
    virtual bool TargetIsRequiredType() const;

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiPointer<NiTimeController> m_spNext;
};

class NiInterpController : public NiTimeController
{
public:
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char* GetInterpolatorID(unsigned short usIndex) const;
    virtual unsigned short GetInterpolatorIndex(const char* pcID) const;
    virtual unsigned short GetInterpolatorIndexFx(const NiFixedString& kID) const;
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator(NiInterpolator* pkInterpolator, unsigned short usIndex);
    virtual void ResetTimeExtrema();
    virtual const char* GetCtlrID() const;
    virtual NiInterpolator* CreatePoseInterpolator(unsigned short usIndex);
    virtual void SynchronizePoseInterpolator(NiInterpolator* pkInterp, unsigned short usIndex);
    virtual NiBlendInterpolator* CreateBlendInterpolator(unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations, float fWeightThreshold, unsigned char ucArraySize);
    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, unsigned short usIndex) const;
};

class NiSingleInterpController : public NiInterpController
{
public:
    virtual bool TargetIsRequired(NiObjectNET* pkObject) const;
};

class NiPSysModifierCtlr : public NiSingleInterpController
{
public:
    virtual void HandleReset();
};

template<class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class T>
class NiTPointerList
{
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;

    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    const T& GetNext(NiTListItem<T>*& kPos) const
    {
        const T& kElement = kPos->m_element;
        kPos = kPos->m_pkNext;
        return kElement;
    }
};

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO
extern const NiRTTI DAT_145c0bef8;    // NiPSysModifierCtlr::ms_RTTI

class NiObjectNET : public NiObject
{
public:
    unsigned char m_pad10[0x08];
    NiPointer<NiTimeController> m_spControllers;  // +0x18
    unsigned char m_pad20[0x08];
};

class NiAVObject : public NiObjectNET
{
public:
    unsigned char m_pad28[0xF8];
};

class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;                          // +0x120
    unsigned char m_pad130[0x30];
};

class NiParticles : public BSGeometry
{
public:
    NiPointer<NiParticlesData> m_spModelData;     // +0x160
    unsigned char m_pad168[0x08];
};

class NiParticleSystem : public NiParticles
{
protected:
    void PerformSystemReset();

public:
    NiTPointerList<NiPointer<NiPSysModifier> > m_kModifierList; // +0x170
    unsigned char m_pad188[0x10];
    float m_fLastTime;                            // +0x198
};

void NiParticleSystem::PerformSystemReset()
{
    NiPSysData* pkData = static_cast<NiPSysData*>(m_spModelData.m_pObject);
    pkData->SetActiveVertexCount(0);
    pkData->m_usNumAddedParticles = 0;
    pkData->m_usAddedParticlesBase = 0;
    m_fLastTime = -3.402823466e+38f;
    kModelBound.SetCenterAndRadius(DAT_145c08da0, 0.0f);

    NiTListItem<NiPointer<NiPSysModifier> >* kPos = m_kModifierList.GetHeadPos();
    while (kPos)
    {
        NiPSysModifier* pkMod = m_kModifierList.GetNext(kPos);
        pkMod->HandleReset();
    }

    for (NiTimeController* pkCtlr = m_spControllers; pkCtlr; pkCtlr = pkCtlr->m_spNext)
    {
        NiPSysModifierCtlr* pkModCtlr = (NiPSysModifierCtlr*)NiObject::DynamicCast(&DAT_145c0bef8, pkCtlr);
        if (pkModCtlr)
        {
            pkModCtlr->HandleReset();
        }
    }
}
}   // namespace f4m_141c580a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
