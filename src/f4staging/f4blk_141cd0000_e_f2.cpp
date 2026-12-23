// src/f4staging/f4blk_141cd0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <math.h>

// @f4 0x141cde800
namespace f4m_141cde800 {
// src: PC_PDB_2019 0x141cde800 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

extern SettingT<INISettingCollection> bAutoViewDistance;
extern SettingT<INISettingCollection> iAutoViewLowFrameRate;
extern SettingT<INISettingCollection> iAutoViewHiFrameRate;
extern SettingT<INISettingCollection> iAutoViewMinDistance;

// The function-local static fcurrentDist of this function, written out as the compiler generates it (guard bit,
// construction), because the checker binds only placeholders (src: PDB 1.10.155).
extern unsigned int DAT_14609a0b4;          // its guard bit

// src: PDB 1.10.155 (NiAbs and its parameter), as the game's copy of it (0x1400dab70) is
inline float NiAbs(float fValue)
{
    return fabsf(fValue);
}

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)
class BSDynamicTriShape;
class BSFadeNode;
class BSFixedString;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiBound;
class BSCullingProcess;
class NiCamera;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiFrustum;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiObjectNET;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class NiVisibleArray;
class PerformOpFunc;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNPCollisionObject;
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known

// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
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
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    unsigned char unknown010[0x18];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    unsigned char unknown028[0xf8];
};

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x1c)
class NiFrustum
{
public:
    NiFrustum(float fLeft, float fRight, float fTop, float fBottom, float fNear, float fFar, bool bOrtho);
    NiFrustum(bool bOrtho);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: PDB 1.10.155 (the class template, from its instance NiRect<float> (the parameter names are ours), the constructor, parameter names, members at their offsets, the size, 0x10)
template <class T0>
class NiRect
{
public:
    NiRect(T0 left, T0 right, T0 top, T0 bottom);

    T0 m_left;
    T0 m_right;
    T0 m_top;
    T0 m_bottom;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, the members used, at their offsets, static members, the size, 0x1a0, gaps named by their offset)

class NiCamera : public NiAVObject
{
public:
    NiCamera();

    void SetViewFrustum(const NiFrustum& kFrustum);
    const NiFrustum& GetViewFrustum() const;

    virtual ~NiCamera();

    static const NiRTTI ms_RTTI;

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRect<float> m_kPort;
    float m_fLODAdjust;
    unsigned char unknown198[0x8];
};

// src: PDB 1.10.155 (member, IncRefCount and DecRefCount through NiRefObject, the conversion and the dereference)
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

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending slot order), parameter names, static members, the size, 0x140, gaps named by their offset)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData& arData);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x20];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 67 to 69 (overload groups in descending slot order), parameter names, members at their offsets, static members, the size, 0x160)
class BSSceneGraph : public NiNode
{
public:
    BSSceneGraph(const char* apSceneGraphName, bool abMenuSceneGraph, NiCamera* apCamera);

    virtual ~BSSceneGraph();
    virtual float GetFarDistance();
    virtual float GetNearDistance();
    virtual void SetViewDistanceBasedOnFrameRate(float afTime);

    static const NiRTTI ms_RTTI;
    static SettingT<INISettingCollection> fNoLODFarDistanceMin;
    static SettingT<INISettingCollection> fNoLODFarDistanceMax;
    static SettingT<INISettingCollection> fNoLODFarDistancePct;
    static SettingT<INISettingCollection> fNearDistance;
    static SettingT<INISettingCollection> fNear1stPersonDistance;
    static SettingT<INISettingCollection> fDefaultWorldFOV;
    static SettingT<INISettingCollection> fDefault1stPersonFOV;
    static SettingT<INISettingCollection> fPipboy1stPersonFOV;
    static const float fLODFarDistance;

    NiPointer<NiCamera> spCamera;
    NiVisibleArray* pVisArray;
    BSCullingProcess* pCuller;
    bool bMenuSceneGraph;
    float fCurrentFOV;
};

// src: PC_PDB_2019 0x141cde800 (function name, parameter and the locals)
void BSSceneGraph::SetViewDistanceBasedOnFrameRate(float afTime)
{
    if (!bAutoViewDistance.uValue.b)
        return;

    static float DAT_14609a0b0;                 // fcurrentDist
    if ((DAT_14609a0b4 & 1) == 0)
    {
        DAT_14609a0b4 |= 1;
        DAT_14609a0b0 = GetFarDistance();
    }

    if (afTime <= 1.0f / iAutoViewLowFrameRate.uValue.i)
    {
        if (afTime >= 1.0f / iAutoViewHiFrameRate.uValue.i)
            return;
    }

    float fFarDistance = GetFarDistance();   // Q14: the far distance, kept for the bytes (the PDB lists no such local); 408 B with it, 457 B with the call spelled out in both branches
    float fTargetDistance = static_cast<float>(iAutoViewMinDistance.uValue.i);   // Q14: the target distance, kept for the bytes (the PDB lists no such local); 408 B with it, 475 B as a repeated conditional expression
    if ((1.0f / afTime - iAutoViewLowFrameRate.uValue.i) / iAutoViewHiFrameRate.uValue.i > 1.0f)
        fTargetDistance = fFarDistance;
    else if ((1.0f / afTime - iAutoViewLowFrameRate.uValue.i) / iAutoViewHiFrameRate.uValue.i > 0.0f)
        fTargetDistance = (fFarDistance - iAutoViewMinDistance.uValue.i) *
            ((1.0f / afTime - iAutoViewLowFrameRate.uValue.i) / iAutoViewHiFrameRate.uValue.i) +
            iAutoViewMinDistance.uValue.i;

    if (NiAbs(fTargetDistance - DAT_14609a0b0) > 10.0f)
    {
        DAT_14609a0b0 += (fTargetDistance - DAT_14609a0b0) * afTime;

        NiFrustum frustum = spCamera->m_kViewFrustum;
        frustum.m_fFar = DAT_14609a0b0;
        spCamera->SetViewFrustum(frustum);
    }
}
}   // namespace f4m_141cde800
