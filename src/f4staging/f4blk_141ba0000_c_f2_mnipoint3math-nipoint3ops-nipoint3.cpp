// src/f4staging/f4blk_141ba0000_c_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x141bac740
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bac740 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class NiRTTI;
class NiNode;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiAlphaProperty;
class NiCullingProcess;
class NiTimeController;
class NiExtraData;
class PerformOpFunc;
class BSFixedString;

// Four-float row of the engine's rotation matrix; copies go through Set.
class NiPoint4
{
public:
    void Set(float fX, float fY, float fZ, float fW) { x = fX; y = fY; z = fZ; w = fW; }
    NiPoint4& operator=(const NiPoint4& pt) { Set(pt.x, pt.y, pt.z, pt.w); return *this; }

    float x;
    float y;
    float z;
    float w;
};

// Rotation matrix: three NiPoint4 rows (w unused).
class NiMatrix3
{
public:
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2)
    {
        m_pEntry[0].Set(col0.x, col0.y, col0.z, 0.0f);
        m_pEntry[1].Set(col1.x, col1.y, col1.z, 0.0f);
        m_pEntry[2].Set(col2.x, col2.y, col2.z, 0.0f);
    }

    NiMatrix3 TransposeTimes(const NiMatrix3& mat) const;

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiUpdateData
{
public:
    NiUpdateData() : m_fTime(0.0f), m_pkCamera(0), m_uiFlags(0), m_uiRenderObjects(0), m_uiFadeNodeDepth(0) {}

    float m_fTime;
    class NiCamera* m_pkCamera;
    unsigned int m_uiFlags;
    unsigned int m_uiRenderObjects;
    unsigned int m_uiFadeNodeDepth;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void* IsSwitchNode();
    virtual void* IsFadeNode();
    virtual void* IsMultiBoundNode();
    virtual void* IsGeometry();
    virtual void* IsTriStrips();
    virtual void* IsTriShape();
    virtual void* IsDynamicTriShape();
    virtual void* IsSegmentedTriShape();
    virtual void* IsSubIndexTriShape();
    virtual void* IsNiGeometry();
    virtual void* IsNiTriBasedGeom();
    virtual void* IsNiTriShape();
    virtual void* IsParticlesGeom();
    virtual void* IsParticleSystem();
    virtual void* IsLinesGeom();
    virtual void* IsLight();
    virtual void* IsBhkNiCollisionObject();
    virtual void* IsBhkBlendCollisionObject();
    virtual void* IsBhkRigidBody();
    virtual void* IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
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

class NiObjectNET : public NiObject
{
public:
    BSFixedString* m_pName;
    NiTimeController* m_spControllers;
    NiExtraData* m_ppkExtra;
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers(NiUpdateData& kData);
    virtual void PerformOp(PerformOpFunc& kOperation);
    virtual void AttachProperty(NiAlphaProperty* pkProperty);
    virtual void SetMaterialNeedsUpdate(bool bNeedsUpdate);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool bFlag);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& kData, unsigned int uiFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& kData, unsigned int uiFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& kData, unsigned int uiFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* pkData);

    const NiMatrix3& GetWorldRotate() const { return m_kWorld.m_Rotate; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiNode : public NiAVObject
{
};

class NiCamera : public NiAVObject
{
public:
    bool LookAtWorldPoint(const NiPoint3& kWorldPt, const NiPoint3& kWorldUp);
};

// src: PC_PDB_2019 0x141bac740
// src: Gamebryo 2.6 NiCamera.cpp (NiCamera::LookAtWorldPoint)
bool NiCamera::LookAtWorldPoint(const NiPoint3& kWorldPt, const NiPoint3& kWorldUp)
{
    NiPoint3 kDir = m_kWorld.m_Translate - kWorldPt;
    if (kDir.x * kDir.x + kDir.y * kDir.y + kDir.z * kDir.z < 1e-10f)
        return false;
    kDir.Unitize();

    NiPoint3 kRight(kWorldUp.y * kDir.z - kWorldUp.z * kDir.y,
                    kWorldUp.z * kDir.x - kWorldUp.x * kDir.z,
                    kWorldUp.x * kDir.y - kWorldUp.y * kDir.x);
    kRight.Unitize();
    if (kRight.x * kRight.x + kRight.y * kRight.y + kRight.z * kRight.z < 0.5f)
        return false;

    NiPoint3 kUp(kDir.y * kRight.z - kDir.z * kRight.y,
                 kDir.z * kRight.x - kDir.x * kRight.z,
                 kDir.x * kRight.y - kDir.y * kRight.x);
    kUp.Unitize();
    if (kUp.x * kUp.x + kUp.y * kUp.y + kUp.z * kUp.z < 0.5f)
        return false;

    NiMatrix3 kRot(-kDir, kUp, kRight);

    NiNode* pkParent = m_pkParent;
    if (pkParent)
        kRot = pkParent->GetWorldRotate().TransposeTimes(kRot);

    m_kLocal.m_Rotate = kRot;

    NiUpdateData UpdateData;
    UpdateWorldData(&UpdateData);
    UpdateWorldBound();
    return true;
}
}   // namespace f4m_141bac740
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
