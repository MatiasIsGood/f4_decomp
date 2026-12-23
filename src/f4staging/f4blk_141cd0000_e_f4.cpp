// src/f4staging/f4blk_141cd0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x141cde2d0
namespace f4m_141cde2d0 {
// The game's pooled string; the shared header lacks its constructor and destructor.
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;   // 0x0
};

extern float DAT_14384e900;   // BSSceneGraph::fNoLODFarDistanceMin value
extern float DAT_14384e918;   // BSSceneGraph::fNoLODFarDistanceMax value
extern float DAT_14384e930;   // BSSceneGraph::fNoLODFarDistancePct value
extern float DAT_14384e948;   // BSSceneGraph::fNearDistance value

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4() { m128 = _mm_setzero_ps(); }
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
    union
    {
        struct
        {
            float x, y, z, w;
        };
        __m128 m128;
    };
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

class NiTransform
{
public:
    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3C
};

class NiBound
{
public:
    NiPoint3 m_kCenter;   // 0x00
    float m_fRadius;      // 0x0C
};

template <class T>
class NiRect
{
public:
    NiRect(T left = T(0), T right = T(0), T top = T(0), T bottom = T(0))
    {
        m_left = left;
        m_right = right;
        m_top = top;
        m_bottom = bottom;
    }
    T m_left, m_right, m_top, m_bottom;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0)
    {
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;
class NiAVObject;
class NiVisibleArray;

// Bit flags owned by an engine object.
template <class T, class TOwner>
class NiTFlags
{
public:
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    T m_uFlags;
};

class NiObjectNET : public NiRefObject
{
public:
    BSFixedString m_kName;    // 0x10
    void* m_spControllers;    // 0x18
    void* m_pExtra;           // 0x20
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;              // 0x28
    NiTransform m_kLocal;            // 0x30
    NiTransform m_kWorld;            // 0x70
    NiBound m_kWorldBound;           // 0xB0
    NiTransform m_kPreviousWorld;    // 0xC0
    void* m_spCollisionObject;       // 0x100
    NiTFlags<uint64_t, NiAVObject> m_uFlags;   // 0x108
    uint64_t m_uiUserData;           // 0x110
    float m_fFadeAmount;             // 0x118
};

class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int auiChildArraySize);
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    void* m_kChildrenVtbl;        // 0x120
    void* m_kChildrenBase;        // 0x128
    uint16_t m_usMaxSize;         // 0x130
    uint16_t m_usSize;            // 0x132
    uint16_t m_usESize;           // 0x134
    uint16_t m_usGrowBy;          // 0x136
    uint32_t m_uiDirtyState;      // 0x138
    float m_fMeshLODFadeAmount;   // 0x13C
};

class NiFrustum
{
public:
    float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
    bool m_bOrtho;
};

class NiCamera : public NiAVObject
{
public:
    NiCamera();

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;      // 0x160
    float m_fMinNearPlaneDist;     // 0x17C
    float m_fMaxFarNearRatio;      // 0x180
    NiRect<float> m_kPort;         // 0x184
    float m_fLODAdjust;            // 0x194
};

class BSCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray* apVisArray);
    unsigned char m_data[0x1A0];
};

void FUN_141b97820(NiObjectNET* apObject, const BSFixedString& arName);   // NiObjectNET::SetName

class BSSceneGraph : public NiNode
{
public:
    BSSceneGraph(const char* apSceneGraphName, bool abMenuSceneGraph, NiCamera* apCamera);
    void SetCameraScene();

    NiPointer<NiCamera> spCamera;   // 0x140
    NiVisibleArray* pVisArray;      // 0x148
    BSCullingProcess* pCuller;      // 0x150
    bool bMenuSceneGraph;           // 0x158
    float fCurrentFOV;              // 0x15C
};

// src: PC_PDB_2019 0x141cde2d0
BSSceneGraph::BSSceneGraph(const char* apSceneGraphName, bool abMenuSceneGraph, NiCamera* apCamera)
    : NiNode(0), bMenuSceneGraph(abMenuSceneGraph)
{
    pCuller = new (MemoryManager::Instance().Allocate(sizeof(BSCullingProcess), 0, false)) BSCullingProcess(0);
    pVisArray = 0;

    char message[512];
    BSsprintf(message, 512, "%sRoot Node", apSceneGraphName);
    FUN_141b97820(this, BSFixedString(message));

    NiNode* pCameraNode = new (MemoryManager::Instance().Allocate(sizeof(NiNode), 16, true)) NiNode(0);
    BSsprintf(message, 512, "%sRoot CameraNode", apSceneGraphName);
    FUN_141b97820(pCameraNode, BSFixedString(message));
    AttachChild(pCameraNode, true);

    if (apCamera)
    {
        spCamera = apCamera;
    }
    else
    {
        spCamera = new (MemoryManager::Instance().Allocate(sizeof(NiCamera), 16, true)) NiCamera;
        BSsprintf(message, 512, "%sRoot Camera", apSceneGraphName);
        FUN_141b97820(spCamera, BSFixedString(message));

        spCamera->m_kPort = NiRect<float>(0.0f, 1.0f, 1.0f, 0.0f);

        NiMatrix3 kRotate;
        kRotate.m_pEntry[0].x = 0.0f;
        kRotate.m_pEntry[0].y = 1.0f;
        kRotate.m_pEntry[0].z = 0.0f;
        kRotate.m_pEntry[1].x = 0.0f;
        kRotate.m_pEntry[1].y = 0.0f;
        kRotate.m_pEntry[1].z = 1.0f;
        kRotate.m_pEntry[2].x = 1.0f;
        kRotate.m_pEntry[2].y = 0.0f;
        kRotate.m_pEntry[2].z = 0.0f;
        spCamera->m_kLocal.m_Rotate = kRotate;

        spCamera->m_fMinNearPlaneDist = 1.0f;
        float fFar;
        if (bMenuSceneGraph)
            fFar = 20480.0f;
        else
            fFar = (DAT_14384e918 - DAT_14384e900) * DAT_14384e930 + DAT_14384e900;
        spCamera->m_fMaxFarNearRatio = fFar / DAT_14384e948;
    }

    SetCameraScene();
    m_uFlags.SetBit(true, 0x800);
    m_kWorldBound.m_fRadius = 1.0f;
    m_uFlags.SetBit(true, 0x2000);
}
}   // namespace f4m_141cde2d0
