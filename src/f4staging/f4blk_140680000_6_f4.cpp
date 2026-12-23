// src/f4staging/f4blk_140680000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSFixedString.h"

// @f4 0x140686040
namespace f4m_140686040 {
class BSGeometry;
class BSShaderProperty;
class BSTriShape;
class NiCamera;
class NiExtraData;
class NiNode;
class NiRTTI;
class NiSwitchNode;
class NiTriStrips;
class BSMultiBoundNode;
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual class BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    static const NiRTTI ms_RTTI;
};
class NiObjectNET : public NiObject
{
public:
    enum CopyType;
protected:
    NiObjectNET();
public:
    virtual ~NiObjectNET();
    NiExtraData* GetExtraData(const BSFixedString& kKey) const;
    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;
    BSFixedString m_kName;
    NiPointer<class NiTimeController> m_spControllers;
    class NiExtraDataContainer* pExtra;
};
class NiExtraData : public NiObject
{
public:
    unsigned char unknown010[0x8];
};
class NiBound
{
public:
    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();
public:
    virtual ~NiAVObject();
    bool GetAppCulled() const { return (m_uFlags & APP_CULLED_MASK) != 0; }
    bool GetSelectiveUpdate() const { return ((m_uFlags >> 1) & 1) != 0; }
    const NiPoint3& GetWorldTranslate() const { return m_kWorld.m_Translate; }
    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK = 1;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK = 2;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<class NiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};
template <class T>
class NiTObjectArray
{
public:
    unsigned char unknown000[0x8];
    T* m_pBase;
    unsigned char unknown010[0x2];
    unsigned short m_usSize;
    unsigned char unknown014[0x4];
};
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);
    unsigned int GetChildCount() const { return m_kChildren.m_usSize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_kChildren.m_pBase[uiIndex].m_pObject; }
    static const NiRTTI ms_RTTI;
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class BSGeometry : public NiAVObject
{
public:
    BSShaderProperty* QShaderProperty() const;
    NiBound kModelBound;
    NiPointer<class NiProperty> spProperties[2];
    NiPointer<class BSSkinInstance> spSkinInstance;
    void* pRendererData;
    unsigned __int64 uiVertexDesc;
    unsigned char ucType;
    bool Registered;
    unsigned char unknown15a[0x6];
};
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_COUNT = 2
};
class BSFaceGenAnimationData : public NiExtraData
{
public:
    bool Update(float afTime, bool abProceduralBlinking);
    void ResetCurrentMorphs(float afTime);
    bool GetChangedLastUpdate() const { return bChangedLastUpdate; }
    bool GetMustUpdate() const { return bMustUpdate; }
    bool GetDead() const { return bDead; }
    void SetMustUpdate(bool abMustUpdate) { bMustUpdate = abMustUpdate; }
    void SetSex(SEX aeSex) { eSex = aeSex; }
    unsigned char unknown018[0x2c0];
    bool bChangedLastUpdate;
    bool bMustUpdate;
    unsigned char unknown2da;
    bool bDead;
    SEX eSex;
    unsigned char unknown2e0[0x8];
};
class NiUpdateData
{
public:
    bool GetFlag(unsigned int aFlags) const { return (Flags & aFlags) != 0; }
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};
class BSTimer
{
public:
    float QDeltaSeconds() const { return fDelta; }
    __int64 iHighPrecisionInitTime;
    float fClamp;
    float fClampRemainder;
    float fDelta;
    float fRealTimeDelta;
    unsigned __int64 uiLastTime;
    unsigned __int64 uiFirstTime;
    unsigned __int64 uiDisabledLastTime;
    unsigned __int64 uiDisabledFirstTime;
    unsigned int uiDisableCounter;
    bool bUseGlobalTimeMultiplierTarget;
    unsigned char unknown03d[0x3];
};
extern BSTimer DAT_145b5b6c0;
enum MEM_CONTEXT
{
    MC_FG_ANIM = 0x50
};
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }
    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }
private:
    MEM_CONTEXT iOldMemContext;
};
class BSFaceGenNiNode : public NiNode
{
public:
    enum eFaceNodeFlags
    {
        FNF_FORCE_BASE_MORPH = 0x1,
        FNF_FIXED_NORMALS = 0x2,
        FNF_ANIMATION_UPDATE = 0x4,
        FNF_ROTATED_LAST_UPDATE = 0x8,
        FNF_APPLY_ROTATION_TO_PARENT = 0x10,
        FNF_PLAYER_CHARACTER = 0x20,
        FNF_IN_DIALOGUE = 0x40,
        FNF_DISABLE_MORPH_UPDATES = 0x80,
        FNF_FORCE_MORPH_UPDATES = 0x100,
        FNF_HAS_CURR_HEAD_TARGET = 0x400,
        FNF_ACTOR_IS_IN_RANGE = 0x800,
        FNF_IN_DIALOGUE_WITH_PLAYER = 0x1000,
        FNF_FEMALE = 0x2000
    };
private:
    void UpdateMorphing(class NiUpdateData& UpdateData);
public:
    void UpdateAllChildrenMorphData(bool abChanged);
    void ApplyFacialMorphs(struct FaceGenUpdateData& arData);
    bool GetFlag(unsigned short ausMask) const { return (usFlags & ausMask) != 0; }
    bool GetForceBaseMorphs() const { return ((usFlags >> 0) & 1) != 0; }
    bool GetAnimationUpdate() const { return ((usFlags >> 2) & 1) != 0; }
    bool GetDisableMorphUpdates() const { return ((usFlags >> 7) & 1) != 0; }
    bool GetForceMorphUpdates() const { return ((usFlags >> 8) & 1) != 0; }
    SEX GetSex() const { return GetFlag(FNF_FEMALE) ? SEX_FEMALE : SEX_MALE; }
    void SetFlag(eFaceNodeFlags aeFlag, bool abValue)
    {
        if (abValue)
            usFlags |= aeFlag;
        else
            usFlags &= ~aeFlag;
    }
    static const NiRTTI ms_RTTI;
    NiMatrix3 BaseRotation;
    NiPointer<BSFaceGenAnimationData> spAnimationData;
    float fLastTime;
    unsigned short usFlags;
    unsigned char unknown17e[0x2];
    unsigned char unknown180[0x10];
};
class BSFadeNode : public NiNode
{
public:
    bool IsVisible() const;
    unsigned char unknown140[0x80];
};
class NiProperty : public NiObjectNET
{
};
class NiShadeProperty : public NiProperty
{
};
class BSShaderProperty : public NiShadeProperty
{
public:
    BSFadeNode* QFadeNode() const { return pFadeNode; }
    unsigned char unknown028[0x20];
    BSFadeNode* pFadeNode;
    unsigned char unknown050[0x20];
};
inline BSShaderProperty* BSGeometry::QShaderProperty() const { return static_cast<BSShaderProperty*>(spProperties[1].m_pObject); }

// src: PC_PDB_2019 0x140686040
void BSFaceGenNiNode::UpdateMorphing(NiUpdateData& UpdateData)
{
    AutoMemContext memContext(MC_FG_ANIM, false, __FILE__, __LINE__);
    if (GetAppCulled())
        return;
    if (!spAnimationData)
        return;
    if (!UpdateData.GetFlag(1) && !spAnimationData->GetMustUpdate())
        return;
    fLastTime = UpdateData.fTime;
    bool bChanged;
    if (GetAnimationUpdate())
    {
        spAnimationData->SetMustUpdate(false);
        spAnimationData->SetSex(GetSex());
        bChanged = spAnimationData->Update(DAT_145b5b6c0.QDeltaSeconds(), true);
    }
    else
    {
        bChanged = spAnimationData->GetChangedLastUpdate();
    }
    bool bForceMorphUpdates = GetForceMorphUpdates();
    if (!bChanged && !bForceMorphUpdates)
        return;
    BSFadeNode* pFadeNode = 0;
    unsigned short usChildCount = GetChildCount();
    if (usChildCount != 0)
    {
        NiAVObject* pkChild = 0;
        unsigned int uiIndex = 0;
        while (!pkChild && uiIndex < usChildCount)
            pkChild = GetAt(uiIndex++);

        // Q14: A single conditional keeps all three missing links on the same null path.
        BSGeometry* pkGeometry;
        BSShaderProperty* pkShaderProperty;
        pFadeNode = pkChild && (pkGeometry = pkChild->IsGeometry()) &&
                    (pkShaderProperty = pkGeometry->QShaderProperty())
            ? pkShaderProperty->QFadeNode() : nullptr;
    }
    if (pFadeNode && pFadeNode->IsVisible() && GetSelectiveUpdate())
    {
        if (bForceMorphUpdates || spAnimationData->GetDead() ||
            (usFlags & (FNF_PLAYER_CHARACTER | FNF_ACTOR_IS_IN_RANGE | FNF_IN_DIALOGUE_WITH_PLAYER)))
            UpdateAllChildrenMorphData(bChanged);
    }
    else if (bForceMorphUpdates)
    {
        UpdateAllChildrenMorphData(bChanged);
    }
}
}   // namespace f4m_140686040
