// src/f4staging/f4blk_142820000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiTransform.h"

// @f4 0x1428201f0
namespace f4m_1428201f0 {
// src: Project scene object declarations. Unnamed virtuals preserve the inherited slot order.
class NiObject : public NiRefObject
{
public:
    virtual const struct NiRTTI* GetRTTI() const;
    virtual void UnresolvedSlot03();
    virtual void UnresolvedSlot04();
    virtual void UnresolvedSlot05();
    virtual void UnresolvedSlot06();
    virtual void UnresolvedSlot07();
    virtual void UnresolvedSlot08();
    virtual void UnresolvedSlot09();
    virtual void UnresolvedSlot10();
    virtual void UnresolvedSlot11();
    virtual void UnresolvedSlot12();
    virtual void UnresolvedSlot13();
    virtual void UnresolvedSlot14();
    virtual void UnresolvedSlot15();
    virtual void UnresolvedSlot16();
    virtual void UnresolvedSlot17();
    virtual void UnresolvedSlot18();
    virtual void UnresolvedSlot19();
    virtual void UnresolvedSlot20();
    virtual void UnresolvedSlot21();
    virtual void UnresolvedSlot22();
    virtual void UnresolvedSlot23();
    virtual void UnresolvedSlot24();
    virtual void UnresolvedSlot25();
    virtual void UnresolvedSlot26();
    virtual void UnresolvedSlot27();
    virtual void UnresolvedSlot28();
    virtual void UnresolvedSlot29();
    virtual void UnresolvedSlot30();
    virtual void UnresolvedSlot31();
    virtual void UnresolvedSlot32();
    virtual void UnresolvedSlot33();
};

class NiTimeController;
class NiExtraData;
class NiNode;
class NiCollisionObject;
class NiCamera;
class NiVisibleArray;
class BSCullingProcess;

// src: Project scene object declarations for the named object base.
class NiObjectNET : public NiObject
{
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
    uint16_t m_usExtraDataSize;
    uint16_t m_usMaxSize;
};

// src: Inferred update parameters for NiAVObject::Update.
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), pUpdateContext(0), uiFlags(0) {}

    float fTime;
    NiCamera* pCamera;
    void* pUpdateContext;
    unsigned int uiFlags;
};

// src: Project bounds declaration for NiAVObject.
class NiBound
{
    NiPoint3 m_kCenter;
    float m_fRadius;
};

// src: Project scene object declarations and PC_PDB_2019 NiCamera base.
class NiAVObject : public NiObjectNET
{
public:
    void Update(NiUpdateData& updateData);
    virtual void UnresolvedSlot34();
    virtual void UnresolvedSlot35();
    virtual void UnresolvedSlot36();
    virtual void UnresolvedSlot37();
    virtual void UnresolvedSlot38();
    virtual void UnresolvedSlot39();
    virtual void UnresolvedSlot40();
    virtual void UnresolvedSlot41();
    virtual void UnresolvedSlot42();
    virtual void UnresolvedSlot43();
    virtual void UnresolvedSlot44();
    virtual void UnresolvedSlot45();
    virtual void UnresolvedSlot46();

private:
    NiNode* m_pkParent;
    NiCollisionObject* m_spCollisionObject;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    NiBound m_kWorldBound;
    uint64_t m_uiFlags;
};

// src: PC_PDB_2019 BSSceneGraph base and project child array layout.
class NiNode : public NiAVObject
{
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void UnresolvedSlot48();
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detached);
    virtual void UnresolvedSlot50();
    virtual void DetachChildAt(unsigned int index, NiPointer<NiAVObject>& detached);
    virtual void UnresolvedSlot52();
    virtual void SetAt(unsigned int index, NiAVObject* child, NiPointer<NiAVObject>& previous);
    virtual void UnresolvedSlot54();

private:
    // src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject>> symbols.
    class ChildArray
    {
    public:
        virtual ~ChildArray();

        NiPointer<NiAVObject>* m_pBase;
        uint16_t m_usMaxSize;
        uint16_t m_usSize;
        uint16_t m_usEffectiveSize;
        uint16_t m_usGrowBy;
    } m_kChildren;
};

// src: PC_PDB_2019 BSSceneGraph fields.
class BSSceneGraph : public NiNode
{
public:
    virtual void UnresolvedSlot55();
    virtual void UnresolvedSlot56();
    virtual void UnresolvedSlot57();
    virtual void UnresolvedSlot58();
    virtual void UnresolvedSlot59();
    virtual void UnresolvedSlot60();
    virtual void UnresolvedSlot61();
    virtual void UnresolvedSlot62();
    virtual void UnresolvedSlot63();
    virtual void UnresolvedSlot64();
    virtual void UnresolvedSlot65();
    virtual void UnresolvedSlot66();
    virtual float GetFarDistance();  // src: PC_PDB_2019 SceneGraph override
    virtual float GetNearDistance(); // src: reasoned counterpart to GetFarDistance

    NiPointer<NiCamera> spCamera;
    NiVisibleArray* pVisArray;
    BSCullingProcess* pCuller;
    bool bMenuSceneGraph;
    float fCurrentFOV;
};

// src: Gamebryo frustum and camera viewport conventions.
class NiFrustum
{
public:
    explicit NiFrustum(bool orthographic);

    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

// src: Project viewport rectangle declaration.
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

// src: PC_PDB_2019 NiCamera fields.
class NiCamera : public NiAVObject
{
public:
    void SetViewFrustum(const NiFrustum& frustum);
    void SetViewPort(const NiRect<float>& viewport) { m_kPort = viewport; }

    float m_aafWorldToCam[4][4];
    NiFrustum m_kViewFrustum;
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    NiRect<float> m_kPort;
    float m_fLODAdjust;
};

static_assert(sizeof(NiAVObject) == 288, "NiAVObject layout");
static_assert(sizeof(NiNode) == 320, "NiNode layout");
static_assert(sizeof(NiFrustum) == 28, "NiFrustum layout");
static_assert(sizeof(NiCamera) == 416, "NiCamera layout");
static_assert(sizeof(BSSceneGraph) == 352, "BSSceneGraph layout");

// src: PC_PDB_2019 BSShaderUtil.
class BSShaderUtil
{
public:
    static void SetCameraFOV(BSSceneGraph* apSceneGraph, float afFOV, bool abForce,
                             NiCamera* apCamera, bool abSetLODMult);
};

extern const float DAT_1438c7bc8; // src: PC_PDB_2019 DEG_TO_RAD
extern const float DAT_1438c7bd8; // Reference FOV for LOD adjustment.
extern unsigned int DAT_14384fd30; // src: reasoned screen width
extern unsigned int DAT_14384fd34; // src: reasoned screen height
extern int DAT_146722d78; // src: PC_PDB_2019 frustum counter
extern int DAT_146722d7c; // src: PC_PDB_2019 frustum counter

// src: PC_PDB_2019 0x1428201f0
void BSShaderUtil::SetCameraFOV(BSSceneGraph* apSceneGraph, float afFOV, bool abForce,
                               NiCamera* apCamera, bool abSetLODMult)
{
    NiCamera* camera = apCamera;
    if (!apCamera)
    {
        camera = apSceneGraph->spCamera;
        // A cached projection can still need its LOD multiplier refreshed.
        if (!abForce && afFOV == apSceneGraph->fCurrentFOV)
        {
            if (abSetLODMult)
                camera->m_fLODAdjust = afFOV / DAT_1438c7bd8;
            return;
        }
        apSceneGraph->fCurrentFOV = afFOV;
    }

    const float halfAngle = afFOV * DAT_1438c7bc8 * 0.5f;
    NiFrustum fr(false);
    fr.m_fFar = apSceneGraph->GetFarDistance();
    fr.m_fNear = apSceneGraph->GetNearDistance();

    const NiRect<float> viewport = { 0.0f, 1.0f, 1.0f, 0.0f };

    camera->m_fMaxFarNearRatio = fr.m_fFar / fr.m_fNear;

    camera->SetViewPort(viewport);
    const NiRect<float>* __restrict port = &camera->m_kPort;
    const NiRect<float>& view = *port;
    float scale;
    const float screenWidth = static_cast<float>(DAT_14384fd30);
    const float screenHeight = static_cast<float>(DAT_14384fd34);
    const float viewportHeight = view.m_top - view.m_bottom;
    float height;
    float width;

    // Q14: Both cameras use the same pixel extents. Keeping the explicit and
    // scene camera paths separate preserves the order of the viewport calculations.
    if (apCamera)
    {
        height = viewportHeight * screenHeight;
        width = screenWidth * (view.m_right - view.m_left);
    }
    else
    {
        height = viewportHeight * screenHeight;
        width = screenWidth * (view.m_right - view.m_left);
    }

    const float heightOverWidth = height / width;
    if (apSceneGraph->bMenuSceneGraph && !apCamera)
        scale = 1.0f;
    else
        scale = 0.5625f / heightOverWidth;

    // Q14: Preserve the multiplication order for the vertical extent.
    const float tangent = tanf(halfAngle);
    const float horizontal = tangent * scale;
    fr.m_fLeft = -horizontal;
    fr.m_fRight = horizontal;
    const float vertical = scale * (tangent * heightOverWidth);
    fr.m_fBottom = -vertical;
    fr.m_fTop = vertical;

    if (1.0f > fr.m_fLeft && fr.m_fLeft > -1.0f)
        ++DAT_146722d78;
    else
        ++DAT_146722d7c;

    camera->SetViewFrustum(fr);
    NiUpdateData UpdateData;
    camera->Update(UpdateData);

    if (abSetLODMult)
        camera->m_fLODAdjust = afFOV / DAT_1438c7bd8;
}
}   // namespace f4m_1428201f0
