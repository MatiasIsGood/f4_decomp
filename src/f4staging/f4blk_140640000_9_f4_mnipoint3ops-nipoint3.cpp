// src/f4staging/f4blk_140640000_9_f4_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiTransform.h"
#include "NiRefObject.h"

// @f4 0x140649be0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140649be0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
class NiAVObject : public NiRefObject
{
  public:
    char sceneData[0x60];
    NiTransform m_kWorld;
};
class NiCamera : public NiAVObject
{
};
template <class T> class NiPointer
{
  public:
    T* m_pObject;
    NiPointer(T* v)
    {
        if (v)
            v->IncRefCount();
        m_pObject = v;
    }
    NiPointer(const NiPointer& v)
    {
        T* o = v.m_pObject;
        if (o)
            o->IncRefCount();
        m_pObject = o;
    }
    operator T*() const { return m_pObject; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
    XMMATRIX& operator=(const XMMATRIX& m)
    {
        r[0] = m.r[0];
        r[1] = m.r[1];
        r[2] = m.r[2];
        r[3] = m.r[3];
        return *this;
    }
};

static __forceinline __m128 TransformRow(__m128 row, const XMMATRIX& matrix)
{
    __m128 x = _mm_shuffle_ps(row, row, 0);
    __m128 y = _mm_shuffle_ps(row, row, 0x55);
    __m128 z = _mm_shuffle_ps(row, row, 0xaa);
    __m128 w = _mm_shuffle_ps(row, row, 0xff);
    x = _mm_mul_ps(x, matrix.r[0]);
    y = _mm_mul_ps(y, matrix.r[1]);
    z = _mm_mul_ps(z, matrix.r[2]);
    w = _mm_mul_ps(w, matrix.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    return _mm_add_ps(x, y);
}
// @f4-second-body 0x14064bb00
XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& M1, const XMMATRIX& M2)
{
    __m128 row0 = TransformRow(M1.r[0], M2);
    __m128 row1 = TransformRow(M1.r[1], M2);
    __m128 row2 = TransformRow(M1.r[2], M2);
    __m128 row3 = TransformRow(M1.r[3], M2);
    __m128 low01 = _mm_shuffle_ps(row0, row1, 0x44);
    __m128 high01 = _mm_shuffle_ps(row0, row1, 0xee);
    __m128 low23 = _mm_shuffle_ps(row2, row3, 0x44);
    __m128 high23 = _mm_shuffle_ps(row2, row3, 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(low01, low23, 0x88);
    result.r[1] = _mm_shuffle_ps(low01, low23, 0xdd);
    result.r[2] = _mm_shuffle_ps(high01, high23, 0x88);
    result.r[3] = _mm_shuffle_ps(high01, high23, 0xdd);
    return result;
}
}
using DirectX::XMMATRIX;
extern const __m128 DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0;
extern XMMATRIX DAT_146732b30;
static inline XMMATRIX Translation(float x, float y, float z)
{
    XMMATRIX m;
    m.r[0] = DAT_142c5aeb0;
    m.r[1] = DAT_142c5aec0;
    m.r[2] = DAT_142c5aed0;
    m.r[3] = _mm_set_ps(1.f, z, y, x);
    return m;
}
struct CameraState
{
    char state[0x7a0];
    XMMATRIX viewProj;
};
struct GraphicsContext
{
    char state[0x1b70];
    CameraState cameraState;
};
extern __declspec(thread) GraphicsContext* DAT_146a8cb20;
extern GraphicsContext* DAT_1461ddc68;
struct SceneGraph
{
    char graph[0x140];
    NiCamera* camera;
};
extern SceneGraph* DAT_145aa4358;
class BSParticleShaderCubeEmitter
{
  public:
    char emitterData[0xed0];
    XMMATRIX kOcclusionWorldViewProj;
};
class NiPlane
{
  public:
    NiPlane();
    NiPoint3 normal;
    float constant;
    NiPlane& operator=(const NiPlane& other)
    {
        normal.x = other.normal.x;
        normal.y = other.normal.y;
        normal.z = other.normal.z;
        constant = other.constant;
        return *this;
    }
};
class NiFrustumPlanes
{
  public:
    NiPlane m_akCullingPlanes[6];
    unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
};
class NiCullingProcess
{
  public:
    char cullState[0x11f];
    bool useCustomPlanes;
};
class BSCullingProcess : public NiCullingProcess
{
};
class NiAccumulator : public NiRefObject
{
};
class BSShaderAccumulator : public NiAccumulator
{
};
class BSCuller;
namespace CullingJob
{
struct SubGroup;
}
template <class T, class A, unsigned N> class BSTObjectArena
{
  public:
    void *head, **next, *tail, *freePages;
    T *pEnd, *pBegin;
    unsigned size;
    BSTObjectArena() : head(0), next(&head), tail(0), freePages(0), pEnd(0), pBegin(0), size(0) {}
    ~BSTObjectArena();
};
class BSCullingGroup
{
  public:
    struct CullerArenaAlloc
    {
    };
    __m128 pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller* pCurP2;
    void* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis, bCallFadeNodeOnVisible, bIgnorePrecull;
    BSCullingGroup()
        : pCurN(0), pCurP1(0), pCurP2(0), pCompoundFrustum(0), pCamera(0), bUseExistingVis(false),
          bCallFadeNodeOnVisible(false), bIgnorePrecull(false)
    {
    }
};
class Precipitation
{
    struct OcclusionMapData
    {
        XMMATRIX kProjection;
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        int iOcclusionMap;
        BSCullingProcess* pCullingProcess;
    };
    char precipitationState[16];
    OcclusionMapData kOcclusionData;
    void ComputeProjection(NiPointer<NiCamera>) const;
    void RenderOcclusionMapImpl(BSParticleShaderCubeEmitter*);
};
class SceneRoot
{
  public:
    char sceneState[0x18];
    NiAVObject* root;
};
class World
{
  public:
    char worldState[0x128];
    SceneRoot* scene;
};
extern World* DAT_146721b70;
extern char DAT_1461e0900[], DAT_146541ef0[], DAT_14384fd30[];
extern void FUN_141d0b390(void* self);
extern void FUN_141d0b770(void* self, float r, float g, float b, float a);
extern void FUN_141d215c0(void* self, class NiCamera const* apCamera, bool aAddJitter, float aDepthNear,
                          float aDepthFar);
extern void FUN_141d329d0(void* self, int aRenderTarget);
extern void FUN_141d318b0(void* self, int aIndex, int aRenderTarget, int aMode);
extern void FUN_141d31940(void* self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern void FUN_141d31b20(void* self);
extern void FUN_141ccdf70(BSCullingProcess* self, class NiAccumulator* apAccumulator);
extern bool FUN_142809e30();
extern void FUN_14064b980(BSCullingGroup* self, class NiCamera const* apCamera);
extern void FUN_141bab550(NiFrustumPlanes* self, class NiCamera const& kCam);
extern void FUN_14064b7d0(NiCullingProcess* self, class NiFrustumPlanes const& arPlanes);
extern void FUN_141ccc7e0(BSCullingGroup* self, class NiFrustumPlanes const& apPlanes);
extern void FUN_14280a3c0(class BSCullingGroup& arCullingGroup);
extern void FUN_141ccce70(BSCullingGroup* self, bool abFirstStageOnly);
extern void FUN_141ccd520(BSCullingGroup const* self, class BSShaderAccumulator* apAccumulator);
extern void FUN_141ccd6b0(BSCullingGroup* self, bool abCleanP1, bool abCleanP2);
extern void FUN_14281ade0(class NiCamera* apCamera, class NiAVObject* apScene,
                          class BSCullingProcess& aCuller, bool abFadeNodeOnVisible);
extern void FUN_14281b340(class NiCamera* apCamera, class BSShaderAccumulator* apAccumulator,
                          bool abAddTemporalAAJitter);
extern void FUN_141d32a40(void* self, int aRenderTarget);
extern void FUN_141d0b800(void* self);
extern void FUN_141d0b3b0(void* self);

// src: PC_PDB_2019 0x140649be0
void Precipitation::RenderOcclusionMapImpl(BSParticleShaderCubeEmitter* apEmitter)
{
    ComputeProjection(kOcclusionData.spCamera);
    FUN_141d0b390(DAT_1461e0900);
    FUN_141d0b770(DAT_1461e0900, 1.f, 1.f, 1.f, 1.f);
    FUN_141d215c0(DAT_146541ef0, kOcclusionData.spCamera, false, 0.f, 1.f);
    NiPointer<NiCamera> mainCamera(DAT_145aa4358->camera);
    const NiCamera* camera = kOcclusionData.spCamera;
    const NiPoint3 eye = mainCamera.m_pObject->m_kWorld.m_Translate;
    const NiPoint3 origin = camera->m_kWorld.m_Translate;
    const NiPoint3 delta = eye - origin;
    XMMATRIX worldToView = Translation(delta.x, delta.y, delta.z);
    CameraState& state = DAT_146a8cb20 ? DAT_146a8cb20->cameraState : DAT_1461ddc68->cameraState;
    XMMATRIX occlusionWorldViewProj = DirectX::XMMatrixMultiplyTranspose(worldToView, state.viewProj);
    if (apEmitter)
        apEmitter->kOcclusionWorldViewProj = occlusionWorldViewProj;
    DAT_146732b30 = occlusionWorldViewProj;
    FUN_141d329d0(DAT_14384fd30, 86);
    FUN_141d318b0(DAT_14384fd30, 0, 86, 0);
    FUN_141d31940(DAT_14384fd30, 8, 0, 0, false);
    FUN_141d31b20(DAT_14384fd30);
    FUN_141ccdf70(kOcclusionData.pCullingProcess, kOcclusionData.spAccumulator.m_pObject);
    NiAVObject* scene = DAT_146721b70->scene->root;
    if (FUN_142809e30())
    {
        BSCullingGroup kcullgroup;
        FUN_14064b980(&kcullgroup, kOcclusionData.spCamera);
        NiFrustumPlanes ktempplanes;
        FUN_141bab550(&ktempplanes, *kOcclusionData.spCamera);
        ktempplanes.m_akCullingPlanes[0] = ktempplanes.m_akCullingPlanes[1];
        FUN_14064b7d0(kOcclusionData.pCullingProcess, ktempplanes);
        kOcclusionData.pCullingProcess->useCustomPlanes = true;
        FUN_141ccc7e0(&kcullgroup, ktempplanes);
        FUN_14280a3c0(kcullgroup);
        FUN_141ccce70(&kcullgroup, false);
        FUN_141ccd520(&kcullgroup, kOcclusionData.spAccumulator.m_pObject);
        FUN_141ccd6b0(&kcullgroup, true, true);
    }
    else
        FUN_14281ade0(kOcclusionData.spCamera, scene, *kOcclusionData.pCullingProcess, false);
    FUN_14281b340(kOcclusionData.spCamera, kOcclusionData.spAccumulator.m_pObject, false);
    FUN_141ccdf70(kOcclusionData.pCullingProcess, 0);
    FUN_141d32a40(DAT_14384fd30, 86);
    FUN_141d0b800(DAT_1461e0900);
    FUN_141d0b3b0(DAT_1461e0900);
}
}   // namespace f4m_140649be0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
