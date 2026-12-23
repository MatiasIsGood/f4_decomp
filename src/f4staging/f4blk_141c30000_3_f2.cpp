// src/f4staging/f4blk_141c30000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <math.h>

// @f4 0x141c330e0
namespace f4m_141c330e0 {
// src: fnv_decomp (CC0) src/gamebryo2.2/corelibs/nianimation/niblendquaternioninterpolator.cpp:269
// src: CommonLibF4 (names) RE/NetImmerse/NiObject.h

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
class NiCloningProcess;
class NiColorA;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiObjectNET;
class NiParticles;
class NiParticleSystem;
class NiPoint3;
class NiQuatTransform;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;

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
};

class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ);

    void SetValues(float fW, float fX, float fY, float fZ)
    {
        m_fW = fW;
        m_fX = fX;
        m_fY = fY;
        m_fZ = fZ;
    }

    static float Dot(const NiQuaternion& p, const NiQuaternion& q)
    {
        return p.m_fX * q.m_fX + p.m_fW * q.m_fW + p.m_fY * q.m_fY + p.m_fZ * q.m_fZ;
    }

    NiQuaternion operator-() const;
    NiQuaternion operator*(float fScalar) const
    {
        return NiQuaternion(m_fW * fScalar, m_fX * fScalar, m_fY * fScalar, m_fZ * fScalar);
    }

    float GetW() const { return m_fW; }
    float GetX() const { return m_fX; }
    float GetY() const { return m_fY; }
    float GetZ() const { return m_fZ; }

    void Normalize()
    {
        float fLength = m_fW * m_fW + m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / sqrtf(fLength);
        m_fW *= fInvLength;
        m_fX *= fInvLength;
        m_fY *= fInvLength;
        m_fZ *= fInvLength;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern const float DAT_142e1ee7c;        // NiInterpolator::INVALID_TIME (-FLT_MAX)
extern const NiQuaternion DAT_145c0aa48; // NiBlendQuaternionInterpolator::INVALID_QUATERNION

class NiInterpolator : public NiObject
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue);
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);

    float m_fLastTime;
};

class NiBlendInterpolator : public NiInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        NiInterpolator* m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    bool GetUpdateTimeForItem(float& fTime, unsigned char ucIndex)
    {
        InterpArrayItem& kItem = m_pkInterpArray[ucIndex];
        if (!kItem.m_spInterpolator || kItem.m_fNormalizedWeight == 0.0f)
            return false;
        if (m_uFlags & 1)
            fTime = kItem.m_fUpdateTime;
        if (fTime == DAT_142e1ee7c)
            return false;
        return true;
    }

    unsigned char m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

class NiBlendQuaternionInterpolator : public NiBlendInterpolator
{
protected:
    bool BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue);

    NiQuaternion m_kQuaternionValue;
};

bool NiBlendQuaternionInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuaternion& kValue)
{
    m_kQuaternionValue.SetValues(0.0f, 0.0f, 0.0f, 0.0f);
    bool bValidValue = false;
    float fTotalValueWeight = 0.0f;

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
        if (pkInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f)
        {
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, uc))
                continue;

            NiQuaternion kQuat;
            bool bSuccess = pkInterpolator->Update(fUpdateTime, pkInterpTarget, kQuat);
            if (bSuccess)
            {
                if (fTotalValueWeight > 0.0f)
                {
                    float fCos = NiQuaternion::Dot(m_kQuaternionValue, kQuat);
                    if (fCos < 0.0f)
                        kQuat = -kQuat;
                }

                kQuat = kQuat * m_pkInterpArray[uc].m_fNormalizedWeight;
                m_kQuaternionValue = m_kQuaternionValue * fTotalValueWeight;
                float fW = m_kQuaternionValue.GetW() + kQuat.GetW();
                float fX = m_kQuaternionValue.GetX() + kQuat.GetX();
                float fY = m_kQuaternionValue.GetY() + kQuat.GetY();
                float fZ = m_kQuaternionValue.GetZ() + kQuat.GetZ();
                m_kQuaternionValue.SetValues(fW, fX, fY, fZ);
                m_kQuaternionValue.Normalize();

                bValidValue = true;
                fTotalValueWeight += m_pkInterpArray[uc].m_fNormalizedWeight;
            }
        }
    }

    if (!bValidValue)
    {
        m_kQuaternionValue = DAT_145c0aa48;
        kValue = m_kQuaternionValue;
        return false;
    }

    kValue = m_kQuaternionValue;
    return true;
}
}   // namespace f4m_141c330e0
