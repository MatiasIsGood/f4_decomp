// src/f4staging/f4blk_142850000_2_f5_mnipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <emmintrin.h>
#include <DirectXMath.h>
#include <intrin.h>
#include <string.h>
#include <math.h>

// @f4 0x1428529b0
#pragma push_macro("ClearComputeTexture")
#pragma push_macro("GET_SHADOW_STATE")
#pragma push_macro("IS_UNCOLORED")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma push_macro("SET_CACHED_STATE")
#pragma push_macro("SetBlend")
#pragma push_macro("SetCull")
#pragma push_macro("SetDepth")
#pragma push_macro("SetStencil")
#pragma push_macro("SetWrite")
namespace f4m_1428529b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NDEBUG

class BSGeometry;
class BSShaderAccumulator;
class BSShaderProperty;
class BSRenderPass;
class BSCullingGroup;
class BSLight;
class BSShadowLight;
class ImageSpaceEffectParam;

class NiColor {
public:
    float r, g, b;
};

class NiBound {
public:
    NiPoint3 center;
    float radius;
};

struct NiRefObjectVTable {
    void* deletingDestructor;
    void (*deleteThis)(NiRefObject*);
};

// The derived classes have not yet been fully declared; their typed method tables
// describe the virtual slots used here.
template <class Table>
static inline const Table& GetMethodTable(const NiRefObject& object)
{
    const Table* table;
    memcpy(&table, &object, sizeof(table));
    return *table;
}

class NiAVObject;
struct NiAVObjectVTable : NiRefObjectVTable {
    void* objectMethods[43];
    void (*setAppCulled)(NiAVObject*, bool);
};

class NiAVObject : public NiRefObject {
public:
    void SetWorldRotate(const NiMatrix3&);
    void SetAppCulled(bool culled) {
        GetMethodTable<NiAVObjectVTable>(*this).setAppCulled(this, culled);
    }

    unsigned char objectData[0x20];
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
};

class NiLight : public NiAVObject {
public:
    unsigned char lightObjectData[0x48];
    unsigned int flags;
    unsigned char lightingData[0x20];
    NiColor diffuse;
    float radius;
};

class NiCamera : public NiAVObject {
public:
    unsigned char cameraData[0xa0];
    float frustumLeft, frustumRight, frustumTop, frustumBottom, frustumNear, frustumFar;
};

struct RenderPassArray {
    BSRenderPass* first;
};

struct BSShaderPropertyVTable {
    void* methods[43];
    RenderPassArray* (*getRenderPasses)(BSShaderProperty*, BSGeometry*, unsigned int, BSShaderAccumulator*);
};

class BSShaderProperty {
public:
    const BSShaderPropertyVTable* vtable;

    RenderPassArray* GetRenderPasses(BSGeometry* geometry, unsigned int flags, BSShaderAccumulator* accumulator) {
        return vtable->getRenderPasses(this, geometry, flags, accumulator);
    }
};

class BSGeometry : public NiAVObject {
public:
    unsigned char geometryData[0x78];
    BSShaderProperty* shaderProperty;
};

class BSShader;
struct BSShaderVTable : NiRefObjectVTable {
    void* techniqueMethods[6];
    void (*restoreGeometry)(BSShader*, BSRenderPass*);
};

class BSShader : public NiRefObject {
public:
    void RestoreGeometry(BSRenderPass* pass) {
        GetMethodTable<BSShaderVTable>(*this).restoreGeometry(this, pass);
    }
};

class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometry(BSLight*, unsigned int, bool);

    unsigned char shaderData[0x110];
    BSGeometry* fullscreenGeometry;
    BSGeometry* debugSphere;
};

class BSShaderManager {
public:
    static BSShader* GetShader(int type);
};

struct RenderPassFlags {
    unsigned char group;
    bool noBatch;
};

class BSRenderPass {
public:
    BSRenderPass(BSShader*, BSShaderProperty*, BSGeometry*, unsigned int, unsigned char, BSLight**);
    ~BSRenderPass();

    unsigned char bindings[0x48];
    unsigned int technique;
    unsigned char sortGroup;
    RenderPassFlags flags;
    unsigned char lod;
    unsigned char lightCount;
    unsigned char lightData[0xf];
};

static_assert(sizeof(BSRenderPass) == 0x60, "Render pass storage");
static_assert(offsetof(BSRenderPass, technique) == 0x48, "Render technique");

class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass*, unsigned int, bool);
    static void EndPass();
    static void Draw(BSRenderPass*);
};

class BSShaderAccumulator {
public:
    void RenderGeometryGroup(unsigned int, bool);
    bool QPassesWithinRange(int, unsigned int, unsigned int);
};

class BSCullingGroup {
public:
    void Add(NiAVObject*, const NiBound&, unsigned int);
    void Cleanup(bool, bool);
};

class BSPortalGraphEntry {
public:
    bool GetHasSharedVisibleRoom(BSPortalGraphEntry*) const;
};

struct PortalObject {
    unsigned char sceneData[0x150];
    BSPortalGraphEntry* portalEntry;

    BSPortalGraphEntry* GetPortalEntry() const { return portalEntry; }
};

struct ShadowLightMap {
    unsigned char mapData[0x40];
    NiCamera* camera;
    BSShaderAccumulator* accumulator;
    unsigned char passData[4];
    int renderTarget;
    unsigned char cullingData[0x88];
    PortalObject* portalObject;

    BSShaderAccumulator* GetAccumulator() const { return accumulator; }
};

class BSLight : public NiRefObject {
public:
    unsigned char sceneData[8];
    unsigned int renderIndex;
    unsigned char visibilityData[0x9c];
    NiLight* light;
    unsigned char boundsData[0x88];
    BSGeometry* volume;
    unsigned char volumeData[8];
    void* projectedTexture;
    unsigned char localLightData[0x18];
    bool feature9;
    bool feature11;
    bool feature14;
    bool feature15;
    bool skipShadow;
    bool drawStencil;
    unsigned char featurePadding[2];
    unsigned int lightKind;
    void* lensFlare;
};

struct BSShadowLightVTable : NiRefObjectVTable {
    void* lightMethods[3];
    bool (*isSpot)(BSShadowLight*);
    void* shadowKind;
    bool (*isParabolic)(BSShadowLight*);
    bool (*isDualParabolic)(BSShadowLight*);
    void (*accumulate)(BSShadowLight*, BSCullingGroup*);
    void (*renderShadowMaps)(BSShadowLight*, unsigned int);
    void* mapMethods[3];
    bool (*updateCameras)(BSShadowLight*, const NiCamera*);
    void (*resetShadowDistances)(BSShadowLight*);
};

class BSShadowLight : public BSLight {
public:
    bool QIsGodrayEmitter() const;
    float QGodrayIntensity() const;
    bool IsSpot() { return ShadowMethods().isSpot(this); }
    bool IsParabolic() { return ShadowMethods().isParabolic(this); }
    bool IsDualParabolic() { return ShadowMethods().isDualParabolic(this); }
    bool UpdateCameras(const NiCamera* camera) { return ShadowMethods().updateCameras(this, camera); }
    void Accumulate(BSCullingGroup* group) { ShadowMethods().accumulate(this, group); }
    void RenderShadowMaps(unsigned int mask) { ShadowMethods().renderShadowMaps(this, mask); }

    unsigned char shadowMapCountData[8];
    ShadowLightMap* shadowMaps;
    unsigned char shadowData[0x34];
    bool drawVolumetricScattering;

protected:
    const BSShadowLightVTable& ShadowMethods() const {
        return GetMethodTable<BSShadowLightVTable>(*this);
    }
};

class BSShadowDirectionalLight : public BSShadowLight {
public:
    void AccumulateFromLists(BSCullingGroup&);
    void ResetShadowDistances() { ShadowMethods().resetShadowDistances(this); }
};

class BSShadowFrustumLight : public BSShadowLight {
public:
    void UpdateCameraFocused(const NiPoint3&, const NiPoint3&, const NiCamera*);

    unsigned char focusedShadowData[0x30];
    NiAVObject* focusVolume;
};

class ShadowSceneNode {
public:
    BSLight* GetAmbientLight(unsigned int) const;
    void UpdateQueuedLight(BSLight*);

    unsigned char sceneData[0x148];
    unsigned int pointLightCount;
    unsigned int shadowLightCount;
    unsigned int ambientLightCount;
    unsigned char pointListData[0x14];
    uint16_t pointListSize;
    unsigned char shadowListData[0x16];
    uint16_t shadowListSize;
    unsigned char ambientListData[0x16];
    uint16_t ambientListSize;
    unsigned char sunData[0x6e];
    BSShadowDirectionalLight* sun;
};

struct LightingOverride {
    unsigned char lightingData[0x210];
    BSLight* light;
};

class BSImagespaceShaderLensFlare {
public:
    static void QueueLight(BSLight*);
};

namespace BSGraphics {
class StructuredBuffer;
enum SetRenderTargetMode { kClearTarget = 0, kKeepTarget = 3 };
enum ClearDepthStencilTarget { kClearStencil = 2 };
enum TextureFilterMode { kPointFilter = 0 };
enum AlphaBlendMode { kBlendOff = 0, kBlendFocusedLighting = 3, kBlendAdditive = 5 };
enum AlphaBlendWriteMode { kWriteNone = 0, kWriteColor = 1, kWriteSecondary = 2 };
enum DepthStencilDepthMode { kDepthDefault = 3, kDepthReadOnly = 5 };
enum DepthStencilExtraMode { kStencilOff = 0, kStencilVolumeFront = 1, kStencilVolumeBack = 2,
    kStencilRegionFront = 3, kStencilRegionBack = 4, kStencilRegionLighting = 5, kStencilGlobalLighting = 6,
    kStencilResolve = 11, kStencilClear = 14 };
enum RasterStateCullMode { kCullNone = 0, kCullBack = 1, kCullFront = 2 };

class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
    void SetCurrentViewportForceToRenderTargetDimensions();
    void SetCSTextureDepthStencil(unsigned int, int);
    void SetCSTextureRenderTarget(unsigned int, int, bool);
    void SetCSUnorderedAccessTarget(unsigned int, int);
};

class State {
public:
    void SetCameraData(const NiCamera*, bool, float, float);
};

class Renderer {
public:
    void SetComputeConstants(unsigned char*, unsigned int);
    void UpdateStructuredBuffer(StructuredBuffer*, const void*, unsigned int, unsigned int);
    void CSSetStructuredBufferUAV(unsigned int, StructuredBuffer*);
    void CSSetStructuredBufferSR(unsigned int, StructuredBuffer*);
    void Flush();
    void SetClearColor(float, float, float, float);
    void SetClearColor(const NiColor& color, float alpha) { SetClearColor(color.r, color.g, color.b, alpha); }
    void SetClearStencil(unsigned int);
    void ClearDepthStencil(ClearDepthStencilTarget);
    void AlphaBlendStateSetMode(AlphaBlendMode);
    void AlphaBlendStateSetWriteMode(AlphaBlendWriteMode);
    void DepthStencilStateSetDepthMode(DepthStencilDepthMode);
    void DepthStencilStateSetExMode(DepthStencilExtraMode);
    void RasterStateSetCullMode(RasterStateCullMode);
};

struct RendererShadowState {
    unsigned int dirty;
    unsigned char bindings[0x18];
    unsigned int computeTexturesDirty;
    unsigned char inputState[0x88];
    DepthStencilDepthMode depth;
    unsigned char depthState[4];
    DepthStencilExtraMode stencil;
    unsigned char stencilState[8];
    RasterStateCullMode cull;
    unsigned char rasterState[8];
    AlphaBlendMode blend;
    unsigned char blendState[4];
    AlphaBlendWriteMode write;
    unsigned char graphicsResources[0x44c];
    void* computeTextures[4];
    unsigned char cameraData[0x1e0];
    DirectX::XMMATRIX viewProjection;
};

struct RenderContext {
    unsigned char rendererData[0x1b70];
    RendererShadowState state;
};
static_assert(offsetof(RenderContext, state) == 0x1b70, "Render context shadow state");
static_assert(offsetof(RendererShadowState, viewProjection) == 0x720, "Shadow state camera matrix");

}

class BSComputeShader : public NiRefObject {
public:
    virtual void Run(unsigned int technique, unsigned int x, unsigned int y, unsigned int z);
};

#pragma pack(push, 4)
class ImageSpaceTexture {
public:
    ImageSpaceTexture() : owned(false), texture(nullptr), renderTarget(-1), depthTarget(-1), cubeTarget(-1),
        arraySlice(0), mipLevel(0), useSRGB(false) {}
    ~ImageSpaceTexture();
    void SetTextureDepthBuffer(int);

    bool owned;
    unsigned char ownershipData[7];
    void* texture;
    int renderTarget;
    int depthTarget;
    int cubeTarget;
    unsigned int arraySlice;
    unsigned int mipLevel;
    bool useSRGB;
};
#pragma pack(pop)

class ImageSpaceEffect {
public:
    void SetTexture(int, ImageSpaceTexture*, BSGraphics::TextureFilterMode);

    unsigned char effectData[0x128];
};

struct ImageSpaceShaderPrefix {
    unsigned char shaderData[0x118];
};

class ImageSpaceVLSEffect : public ImageSpaceShaderPrefix, public ImageSpaceEffect {
public:
    BSShadowLight* scatteringLight;
};

struct ImageSpaceEffectTable {
    ImageSpaceEffect* effects[0xb0];
};

class ImageSpaceManager {
public:
    enum ImageSpaceEffectEnum { kVolumetricLight = 0xac };
    void RenderEffect(ImageSpaceEffectEnum, int, ImageSpaceEffectParam*);

    unsigned char managerData[0x18];
    ImageSpaceEffectTable* effects;
};

class ImageSpaceEffectVLS {
public:
    static bool SetEnabled(bool);
};

class ImageSpaceEffectVLSLight {
public:
    static void SetNewFrame();
};

namespace NVGodrays {
struct MediumSettings;
bool IsEnabled();
void BeginAccumulation(NiCamera*, unsigned int, unsigned int, MediumSettings*);
void SetupDepthPass();
void RenderVolume(BSShadowLight*, int);
void EndAccumulation();
}

namespace BSDFLightShaderCommonFeatures {
unsigned int ConvertFilterSettingToFeature(unsigned int);
}

namespace SettingHandlerMap {
void SettingUpdated(const Setting&);
}

extern SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting;
extern void FUN_14282ead0(BSShaderAccumulator*, unsigned int, char);
extern bool FUN_141ccb850();
extern void FUN_1427d7000(BSShaderAccumulator*);
extern BSLight* FUN_1428117e0(ShadowSceneNode*, unsigned int);
extern BSShadowLight* FUN_142811800(ShadowSceneNode*, uint32_t);

extern NiCamera* DAT_146723238;
extern NiCamera* DAT_146723240;
extern NiCamera* DAT_146721ae0;
extern NVGodrays::MediumSettings DAT_1467239e0;
extern BSShaderAccumulator* DAT_146723350;
extern ShadowSceneNode* DAT_1467231b0;
extern BSShadowFrustumLight** DAT_1467231c0;
extern BSGeometry* DAT_146721d28;
extern LightingOverride* DAT_146721b70;
extern NiAVObject* DAT_146723200;
extern BSCullingGroup DAT_1467233c0;
extern BSCullingGroup DAT_146723810;
extern BSShader* DAT_1467331f8;
extern PortalObject* DAT_1467232d0;
extern ImageSpaceManager* DAT_1467220e8;
extern BSGraphics::State DAT_146541ef0;
extern BSGraphics::Renderer DAT_1461e0900;
extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::RenderContext* DAT_1461ddc68;
extern __declspec(thread) BSGraphics::RenderContext* DAT_146a8cb20;
extern BSGraphics::StructuredBuffer* DAT_146723c00[2];
extern BSGraphics::StructuredBuffer* DAT_146723c10;
extern BSGraphics::StructuredBuffer* DAT_146723c18;
extern BSComputeShader* DAT_146723c28;
extern unsigned int DAT_146723c20[2];
extern uint32_t DAT_146732690;
extern unsigned int DAT_146732698;
extern unsigned int DAT_14673269c;
extern unsigned int DAT_14384fd50;
extern unsigned int DAT_14384fd54;
extern unsigned int DAT_1467231d0;
extern unsigned int DAT_1438caf98;
extern unsigned int DAT_1438caf9c;
extern unsigned int DAT_1438c99a8;
extern unsigned int DAT_146721c1c;
extern bool DAT_14672327c, DAT_146721f57, DAT_1467232cd, DAT_146732694;
extern bool DAT_146721bc7, DAT_146721bd0, DAT_14672327e, DAT_146721f58;
extern bool DAT_1438c938c, DAT_1467232cc, DAT_1438c9388;
extern float DAT_143850cb8, DAT_143850cbc, DAT_1438c937c, DAT_1467231bc;
extern NiColor DAT_146722010;
extern float DAT_1467232c8;
extern float DAT_145c0a048, DAT_145c0a04c, DAT_145c0a050, DAT_1467333e4;
extern NiMatrix3 DAT_143848810;
extern NiTransform DAT_146721c30;

namespace {
using namespace BSGraphics;

template <class T> inline T min(T a, T b) { return b < a ? b : a; }
template <class T> inline T max(T a, T b) { return a < b ? b : a; }

struct TiledLight {
    __m128 positionAndRadius;
    __m128 color;
    __m128 directionAndType;
};

struct TiledConstants {
    float nearPlane, farPlane, tilePitch, padding;
    float left, right, top, bottom;
    float lightCount, depthScale, tilesX, tilesY;
    float invWidth, invHeight, tileWidth, tileHeight;
    DirectX::XMMATRIX sunViewProjection;
};

static_assert(sizeof(TiledLight) == 0x30, "Tiled light stride");
static_assert(sizeof(TiledConstants) == 0x80, "Tiled compute constants");

struct RetainedObjects {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Clear() {
        if (allocator.data) {
            NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(allocator.data);
            const uint32_t count = array.size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~NiPointer<NiRefObject>();
            array.size = 0;
        }
    }
};

#define GET_SHADOW_STATE(output) RendererShadowState* output; if (RenderContext* context = DAT_146a8cb20) output = &context->state; else output = &DAT_1461ddc68->state

// These shadow-state setters update the cached value and its dirty group together.
#define SET_CACHED_STATE(field, value, mask) do { GET_SHADOW_STATE(state); if (state->field != (value)) { state->field = (value); state->dirty |= (mask); } } while (false)
#define SetDepth(value) SET_CACHED_STATE(depth, value, 4)
#define SetStencil(value) SET_CACHED_STATE(stencil, value, 4)
#define SetCull(value) SET_CACHED_STATE(cull, value, 8)
#define SetBlend(value) SET_CACHED_STATE(blend, value, 0x10)
#define SetWrite(value) SET_CACHED_STATE(write, value, 0x10)
#define ClearComputeTexture(slot) do { GET_SHADOW_STATE(state); if (state->computeTextures[slot]) { state->computeTexturesDirty |= 1u << (slot); state->computeTextures[slot] = nullptr; } } while (false)

inline void GetColumn(const NiMatrix3& matrix, int column, NiPoint3& result) {
    result.x = matrix.m_pEntry[column].v.x;
    result.y = matrix.m_pEntry[column].v.y;
    result.z = matrix.m_pEntry[column].v.z;
}

inline DirectX::XMMATRIX LoadTransform(const NiTransform& transform) {
    using namespace DirectX;
    const float* values = &transform.m_Rotate.m_pEntry[0].v.x;
    XMVECTOR rowX = _mm_load_ps(values);
    XMVECTOR rowY = _mm_load_ps(values + 4);
    XMVECTOR rowZ = _mm_load_ps(values + 8);
    const XMVECTOR translation = _mm_load_ps(values + 12);
    const XMVECTOR scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    rowX = _mm_mul_ps(rowX, scale);
    rowY = _mm_mul_ps(rowY, scale);
    rowZ = _mm_mul_ps(rowZ, scale);
    __m128i position;
    _mm_store_si128(&position, _mm_or_si128(_mm_castps_si128(_mm_and_ps(translation, g_XMMask3)), g_XMIdentityR3));
    return XMMATRIX(rowX, rowY, rowZ, _mm_castsi128_ps(position));
}

inline void DrawPass(BSRenderPass& pass) {
    BSBatchRenderer::RenderPassImmediately(&pass, pass.technique, false);
}

#define IS_UNCOLORED(color) ((color).r == DAT_145c0a048 && (color).g == DAT_145c0a04c && (color).b == DAT_145c0a050)


const unsigned int stencilTechnique = 0x100;
const unsigned int ambientTechnique = 0x20000;
}

extern TiledLight DAT_146723c30[2][625];
extern RetainedObjects DAT_146723980, DAT_146723998, DAT_1467239b0;

namespace DrawWorld {
// src: PC_PDB_2019 0x1428529b0
void DeferredLightsImpl() {
    using namespace BSGraphics;
    const bool enableTiledLighting = DAT_14672327c;
    if (NVGodrays::IsEnabled() && !DAT_146721f57) {
        DAT_1467232cd = true;
        NVGodrays::BeginAccumulation(DAT_146723238, 1, 1, &DAT_1467239e0);
        NVGodrays::SetupDepthPass();
        DAT_146723350->RenderGeometryGroup(0x16, false);
        FUN_14282ead0(DAT_146723350, 0x16, false);
    } else {
        DAT_1467232cd = false;
    }
    ImageSpaceEffectVLS::SetEnabled(false);
    ImageSpaceEffectVLSLight::SetNewFrame();

    bool tiledAmbient = false;
    const bool hasFocusedShadows = DAT_1467231d0 > 0;
    if (enableTiledLighting) {
        DAT_146541ef0.SetCameraData(DAT_146723238, true, 0.0f, 1.0f);
        const float width = static_cast<float>(static_cast<unsigned int>(DAT_14384fd50 * DAT_143850cb8));
        const float height = static_cast<float>(static_cast<unsigned int>(DAT_14384fd54 * DAT_143850cbc));
        const unsigned int tileWidth = static_cast<int>(ceilf(width * 0.125f));
        unsigned int tilesX, tilesY;
        if (bComputeShaderDeferredTiledLighting.uValue.b) {
            bComputeShaderDeferredTiledLighting.uValue.b = true;
            SettingHandlerMap::SettingUpdated(bComputeShaderDeferredTiledLighting);
            DAT_146732698 = tilesX = tileWidth;
            DAT_14673269c = tilesY = static_cast<int>(ceilf(height * 0.125f));
        } else {
            tilesY = DAT_14673269c;
            tilesX = DAT_146732698;
        }
        if (tilesX && tilesY) {
            tiledAmbient = !hasFocusedShadows && !DAT_146721d28 && DAT_1467231b0->ambientLightCount == 0;
            // The general tiled technique does not consume the sun matrix.
            TiledConstants constants;
            const NiCamera& camera = *DAT_146723238;
            constants.nearPlane = camera.frustumNear;
            constants.farPlane = camera.frustumFar;
            constants.padding = 0.0f;
            constants.tilePitch = static_cast<float>(tileWidth);
            constants.left = camera.frustumLeft;
            constants.right = camera.frustumRight;
            constants.top = camera.frustumTop;
            constants.bottom = camera.frustumBottom;
            constants.lightCount = static_cast<float>(DAT_146723c20[DAT_146732690]);
            constants.depthScale = 1.0f;
            constants.tilesX = static_cast<float>(tilesX);
            constants.tilesY = static_cast<float>(tilesY);
            constants.invWidth = 1.0f / width;
            constants.invHeight = 1.0f / height;
            constants.tileWidth = (camera.frustumRight - camera.frustumLeft) / constants.tilesX;
            constants.tileHeight = (camera.frustumTop - camera.frustumBottom) / constants.tilesY;
            if (tiledAmbient) {
                using namespace DirectX;
                const XMMATRIX sunTransform = LoadTransform(DAT_146721c30);
                GET_SHADOW_STATE(state);
                const XMMATRIX viewProjection = XMMatrixTranspose(state->viewProjection);
                constants.sunViewProjection = XMMatrixMultiplyTranspose(viewProjection, sunTransform);
            }
            DAT_1461e0900.SetComputeConstants(reinterpret_cast<unsigned char*>(&constants), sizeof(constants));
            DAT_1461e0900.UpdateStructuredBuffer(DAT_146723c00[DAT_146732690], DAT_146723c30[DAT_146732690],
                sizeof(TiledLight), DAT_146723c20[DAT_146732690]);
            DAT_14384fd30.SetCurrentRenderTarget(0, -1, kKeepTarget);
            DAT_14384fd30.SetCurrentRenderTarget(1, -1, kKeepTarget);
            DAT_14384fd30.SetCurrentRenderTarget(2, -1, kKeepTarget);
            DAT_14384fd30.SetCurrentRenderTarget(3, -1, kKeepTarget);
            DAT_14384fd30.SetCurrentRenderTarget(4, -1, kKeepTarget);
            DAT_14384fd30.SetCurrentRenderTarget(5, -1, kKeepTarget);
            DAT_14384fd30.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
            DAT_1461e0900.Flush();
            DAT_14384fd30.SetCSTextureDepthStencil(0, 1);
            DAT_1461e0900.CSSetStructuredBufferUAV(5, DAT_146723c18);
            DAT_146723c28->Run(0, DAT_146732698, DAT_14673269c, 1);
            DAT_1461e0900.CSSetStructuredBufferUAV(5, nullptr);
            DAT_1461e0900.CSSetStructuredBufferSR(5, DAT_146723c18);
            DAT_1461e0900.CSSetStructuredBufferSR(6, DAT_146723c00[DAT_146732690]);
            DAT_1461e0900.CSSetStructuredBufferUAV(7, DAT_146723c10);
            const float lightCount = static_cast<float>(DAT_146723c20[DAT_146732690]);
            const unsigned int lightBins = min(max(static_cast<unsigned int>(ceilf(sqrtf(lightCount))), 10u), 25u);
            DAT_146723c28->Run(lightBins - 7, DAT_146732698, DAT_14673269c, 1);
            DAT_1461e0900.CSSetStructuredBufferUAV(7, nullptr);
            DAT_1461e0900.CSSetStructuredBufferSR(7, DAT_146723c10);
            DAT_14384fd30.SetCSTextureRenderTarget(1, 0x1a, false);
            DAT_14384fd30.SetCSTextureRenderTarget(2, 0x1b, false);
            DAT_14384fd30.SetCSTextureRenderTarget(3, 0x1d, false);
            DAT_14384fd30.SetCSTextureRenderTarget(4, 0x1e, false);
            DAT_14384fd30.SetCSUnorderedAccessTarget(0, 0x23);
            DAT_14384fd30.SetCSUnorderedAccessTarget(1, 0x24);
            DAT_146723c28->Run(tiledAmbient ? 2u : 1u, DAT_146732698, DAT_14673269c, 1);
            ClearComputeTexture(0);
            ClearComputeTexture(1);
            ClearComputeTexture(2);
            ClearComputeTexture(3);
            DAT_1461e0900.CSSetStructuredBufferSR(5, nullptr);
            DAT_1461e0900.CSSetStructuredBufferSR(7, nullptr);
            DAT_1461e0900.CSSetStructuredBufferSR(6, nullptr);
            DAT_14384fd30.SetCSUnorderedAccessTarget(0, -1);
            DAT_14384fd30.SetCSUnorderedAccessTarget(1, -1);
            DAT_1461e0900.Flush();
            DAT_146732690 ^= 1;
        }
    } else {
        DAT_146723c20[DAT_146732690] = 0;
    }
    DAT_146732694 = tiledAmbient;

    DAT_146723200->SetAppCulled(true);
    DAT_1461e0900.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    SetWrite(kWriteSecondary);
    DAT_14384fd30.SetCurrentRenderTarget(0, 0x21, kClearTarget);
    if (DAT_146721bc7)
        DAT_14384fd30.SetCurrentRenderTarget(1, 0x22, kClearTarget);
    else
        DAT_14384fd30.SetCurrentRenderTarget(1, -1, kKeepTarget);
    DAT_14384fd30.SetCurrentRenderTarget(2, -1, kKeepTarget);
    DAT_14384fd30.SetCurrentRenderTarget(3, -1, kKeepTarget);
    DAT_14384fd30.SetCurrentRenderTarget(4, -1, kKeepTarget);
    DAT_14384fd30.SetCurrentRenderTarget(5, -1, kKeepTarget);
    DAT_14384fd30.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
    DAT_14384fd30.SetCurrentViewportDefault();

    if (DAT_146721bd0 && DAT_14672327e) {
        SetStencil(kStencilClear);
        SetWrite(kWriteNone);
        BSRenderPass clear(DAT_1467331f8, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry,
            stencilTechnique, 0, nullptr);
        DrawPass(clear);
        BSBatchRenderer::EndPass();
        SetWrite(kWriteColor);
        SetStencil(kStencilOff);
    } else {
        DAT_1461e0900.SetClearStencil(0);
        DAT_1461e0900.Flush();
        DAT_1461e0900.ClearDepthStencil(kClearStencil);
    }

    DAT_146541ef0.SetCameraData(DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
    DAT_1461e0900.Flush();
    float clearColor[3];
    clearColor[0] = powf(DAT_146722010.r, 2.2f);
    clearColor[1] = powf(DAT_146722010.g, 2.2f);
    clearColor[2] = powf(DAT_146722010.b, 2.2f);
    DAT_1461e0900.SetClearColor(clearColor[0], clearColor[1], clearColor[2], 1.0f);
    SetWrite(kWriteColor);

    bool drawSun = true;
    if (DAT_146721f58)
        drawSun = false;
    BSShadowDirectionalLight* sun = DAT_1467231b0->sun;
    BSLight* sunLight = sun;
    if (DAT_1438c938c) {
        if (!FUN_141ccb850()) {
            sun->UpdateCameras(DAT_146723240);
            sun->AccumulateFromLists(DAT_1467233c0);
        }
        SetBlend(kBlendOff);
        DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
        DAT_1461e0900.Flush();
        DAT_14384fd30.SetCurrentRenderTarget(1, -1, kKeepTarget);
        sun->RenderShadowMaps(7);
        if (DAT_1467232cd && sun->QIsGodrayEmitter() &&
            sun->QGodrayIntensity() > 0.01f && DAT_1467232c8 > 0.01f) {
            NVGodrays::RenderVolume(sun, -1);
            DAT_1467232cc = true;
        }
    } else {
        sun->ResetShadowDistances();
    }

    // Directional light, including stencil-bounded overrides and focused shadows.
    if (drawSun) {
        DAT_146541ef0.SetCameraData(DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
        DAT_146721ae0 = DAT_146723238;
        DAT_14384fd30.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
        if (DAT_146721bc7)
            DAT_14384fd30.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
        DAT_14384fd30.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
        DAT_14384fd30.SetCurrentViewportDefault();
        FUN_1427d7000(DAT_146723350);

        unsigned int technique = 0x201;
        if (DAT_1438c938c) {
            technique = BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(DAT_1438caf98) | 0x202;
            if (DAT_1438c99a8 == 3)
                technique |= 0x8000000;
        }
        if (!tiledAmbient && !hasFocusedShadows && (!DAT_1438c938c || DAT_1467231d0 == 0) &&
            DAT_1467231b0->ambientLightCount == 0)
            technique |= ambientTechnique;

        if (DAT_146721d28 && !DAT_1438c938c && DAT_146721b70->light) {
            BSLight* overrideLight = DAT_146721b70->light;
            BSRenderPass region(DAT_1467331f8, nullptr, DAT_146721d28, technique | 0x2000000, 1, &overrideLight);
            region.technique |= stencilTechnique;
            region.flags.noBatch = false;
            SetStencil(kStencilRegionFront);
            SetCull(kCullNone);
            SetBlend(kBlendOff);
            SetWrite(kWriteNone);
            DrawPass(region);

            SetStencil(kStencilRegionBack);
            SetCull(kCullFront);
            SetBlend(kBlendAdditive);
            if (!IS_UNCOLORED(overrideLight->light->diffuse) || (technique & ambientTechnique)) {
                SetWrite(kWriteColor);
                region.technique &= ~stencilTechnique;
            }
            DrawPass(region);
            BSBatchRenderer::EndPass();
            SetCull(kCullBack);
            SetWrite(kWriteColor);
            if (!IS_UNCOLORED(sunLight->light->diffuse) || (technique & ambientTechnique)) {
                SetStencil(kStencilRegionLighting);
                SetBlend(kBlendAdditive);
                BSRenderPass outside(DAT_1467331f8, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry,
                    technique, 1, &sunLight);
                outside.flags.noBatch = false;
                DrawPass(outside);
                BSBatchRenderer::EndPass();
            }
            SetStencil(kStencilOff);
        } else if (!IS_UNCOLORED(sunLight->light->diffuse) || (technique & ambientTechnique)) {
            if (DAT_1467333e4 > 0.0f && DAT_1438c938c)
                technique |= 0x1000000;
            SetStencil(kStencilGlobalLighting);
            SetBlend(kBlendAdditive);
            BSRenderPass fullScreen(DAT_1467331f8, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry,
                technique, 1, &sunLight);
            fullScreen.flags.noBatch = false;
            DrawPass(fullScreen);
            BSBatchRenderer::EndPass();
            SetStencil(kStencilOff);
            SetBlend(kBlendOff);
        }

        if (DAT_1438c938c && DAT_1467231d0) {
            const NiMatrix3& rotate = sun->shadowMaps->camera->local.m_Rotate;
            NiPoint3 lightDir, lightUp;
            GetColumn(rotate, 0, lightDir);
            GetColumn(rotate, 1, lightUp);
            for (unsigned int i = 0; i < DAT_1467231d0; ++i) {
                if (DAT_146721bc7)
                    DAT_14384fd30.SetCurrentRenderTarget(1, -1, kKeepTarget);
                DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();
                DAT_1467231c0[i]->UpdateCameraFocused(lightDir, lightUp, DAT_146723238);
                DAT_1467231c0[i]->Accumulate(nullptr);
                if (DAT_1467231c0[i]->shadowMaps->GetAccumulator()->QPassesWithinRange(1, 0, 0xffffffff)) {
                    DAT_1467231c0[i]->RenderShadowMaps(0xff);
                    DAT_146541ef0.SetCameraData(DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
                    DAT_146721ae0 = DAT_146723238;
                    DAT_14384fd30.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
                    DAT_14384fd30.SetCurrentViewportDefault();
                    if (DAT_146721bc7)
                        DAT_14384fd30.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
                    DAT_14384fd30.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
                    FUN_1427d7000(DAT_146723350);
                    const unsigned int focusedTechnique =
                        BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(DAT_1438caf98) | 0x50202;
                    BSLight* lights[2] = { sunLight, DAT_1467231c0[i] };
                    BSGeometry* volume = DAT_1467231c0[i]->volume;
                    if (volume)
                        volume->IncRefCount();
                    BSRenderPass focused(DAT_1467331f8, nullptr, volume, focusedTechnique, 2, lights);
                    if (volume)
                        volume->DecRefCount();
                    focused.technique |= stencilTechnique;
                    focused.flags.group = 0;
                    focused.flags.noBatch = false;

                    SetStencil(kStencilVolumeFront);
                    SetCull(kCullNone);
                    SetWrite(kWriteNone);
                    SetBlend(kBlendOff);
                    DAT_1461e0900.Flush();
                    DrawPass(focused);
                    focused.technique &= ~stencilTechnique;
                    SetStencil(kStencilVolumeBack);
                    SetCull(kCullFront);
                    SetWrite(kWriteColor);
                    SetBlend(kBlendFocusedLighting);
                    DAT_1461e0900.Flush();
                    DrawPass(focused);
                    BSBatchRenderer::EndPass();
                    SetStencil(kStencilOff);
                    SetCull(kCullBack);
                    SetWrite(kWriteColor);
                }
                NiAVObject* volume = DAT_1467231c0[i]->focusVolume;
                DAT_1467233c0.Add(volume, volume->worldBound, 0);
            }
            SetStencil(kStencilOff);
            SetCull(kCullBack);
            SetWrite(kWriteColor);
        }
    }

    if (DAT_146721bd0 && DAT_14672327e) {
        DAT_14384fd30.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
        if (DAT_146721bc7)
            DAT_14384fd30.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
        DAT_14384fd30.SetCurrentViewportDefault();
        SetDepth(kDepthReadOnly);
        SetStencil(kStencilResolve);
        SetBlend(kBlendAdditive);
        BSRenderPass resolve(DAT_1467331f8, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry, 0x4000000, 0, nullptr);
        resolve.flags.noBatch = false;
        DrawPass(resolve);
        BSBatchRenderer::EndPass();
        SetDepth(kDepthDefault);
        SetStencil(kStencilOff);
        SetBlend(kBlendOff);
    }

    // Ambient volumes and the screen-space ambient pass share the lighting targets.
    if (hasFocusedShadows || (DAT_1438c938c && DAT_1467231d0 > 0) || DAT_1467231b0->ambientLightCount > 0) {
        DAT_14384fd30.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
        if (DAT_146721bc7)
            DAT_14384fd30.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
        DAT_14384fd30.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
        DAT_14384fd30.SetCurrentViewportDefault();
        if (DAT_1467231b0->ambientLightCount > 0) {
            for (unsigned int i = 0; i < DAT_1467231b0->ambientListSize; ++i) {
                BSLight* light = DAT_1467231b0->GetAmbientLight(i);
                if (light->renderIndex == 0xff || (DAT_14672327c && light->renderIndex == 0xfe))
                    continue;
                BSGeometry* volume = light->volume;
                if (volume)
                    volume->IncRefCount();
                BSRenderPass ambient(DAT_1467331f8, nullptr, volume, ambientTechnique, 1, &light);
                if (volume)
                    volume->DecRefCount();
                ambient.technique |= stencilTechnique;
                ambient.flags.noBatch = false;
                SetStencil(kStencilRegionFront);
                SetCull(kCullNone);
                SetWrite(kWriteNone);
                SetBlend(kBlendOff);
                DrawPass(ambient);
                ambient.technique &= ~stencilTechnique;
                SetStencil(kStencilRegionBack);
                SetCull(kCullFront);
                SetWrite(kWriteColor);
                SetBlend(kBlendAdditive);
                DrawPass(ambient);
            }
            SetStencil(kStencilOff);
            SetCull(kCullBack);
            SetWrite(kWriteColor);

            if (DAT_146721d28 && !DAT_1438c938c && DAT_146721b70->light) {
                BSLight* overrideLight = DAT_146721b70->light;
                BSRenderPass regionAmbient(DAT_1467331f8, nullptr, DAT_146721d28,
                    ambientTechnique | 0x2000000, 1, &overrideLight);
                regionAmbient.technique |= stencilTechnique;
                regionAmbient.flags.noBatch = false;
                SetStencil(kStencilRegionFront);
                SetCull(kCullNone);
                SetWrite(kWriteNone);
                SetBlend(kBlendOff);
                DrawPass(regionAmbient);
                regionAmbient.technique &= ~stencilTechnique;
                SetStencil(kStencilRegionBack);
                SetCull(kCullFront);
                SetWrite(kWriteColor);
                SetBlend(kBlendAdditive);
                DrawPass(regionAmbient);
                BSBatchRenderer::EndPass();
            }

            SetStencil(kStencilRegionLighting);
            SetBlend(kBlendAdditive);
            BSRenderPass rest(DAT_1467331f8, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry, ambientTechnique, 0, nullptr);
            rest.flags.noBatch = false;
            DrawPass(rest);
            BSBatchRenderer::EndPass();
        } else if (!tiledAmbient) {
            SetStencil(kStencilGlobalLighting);
            SetBlend(kBlendAdditive);
            BSRenderPass global(DAT_1467331f8, nullptr, static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->fullscreenGeometry, ambientTechnique, 0, nullptr);
            global.flags.noBatch = false;
            DrawPass(global);
            BSBatchRenderer::EndPass();
        }
    }
    SetStencil(kStencilOff);

    // Stencilled light volumes break up the immediate point-light batch.
    if (DAT_1467231b0->pointLightCount > 0) {
        BSDFLightShader* shader = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5));
        bool newBatch = true;
        for (unsigned int i = 0; i < DAT_1467231b0->pointListSize; ++i) {
            BSLight* light = FUN_1428117e0(DAT_1467231b0, i);
            if (light->renderIndex == 0xff || (DAT_14672327c && light->renderIndex == 0xfe))
                continue;
            bool useStencil = light->drawStencil;
            unsigned int technique = 4;
            if (light->lightKind == 6)
                technique = 0x400;
            if (light->feature11)
                technique |= 0x800;
            else if (light->feature9)
                technique |= 0x200;
            if (light->feature14)
                technique |= 0x4000;
            if (light->feature15)
                technique |= 0x8000;
            if (light->projectedTexture)
                technique |= 0x1000;
            BSGeometry* volume = light->volume;
            if (volume)
                volume->IncRefCount();
            BSRenderPass point(DAT_1467331f8, nullptr, volume, technique, 1, &light);
            if (volume)
                volume->DecRefCount();
            point.flags.noBatch = false;
            if (useStencil) {
                BSBatchRenderer::EndPass();
                point.technique |= stencilTechnique;
                SetStencil(kStencilVolumeFront);
                SetCull(kCullNone);
                SetWrite(kWriteNone);
                SetBlend(kBlendOff);
                DAT_1461e0900.Flush();
                DrawPass(point);
                point.technique &= ~stencilTechnique;
                SetStencil(kStencilVolumeBack);
                SetCull(kCullFront);
                SetWrite(kWriteColor);
                SetBlend(kBlendAdditive);
                DAT_1461e0900.Flush();
                DrawPass(point);
                BSBatchRenderer::EndPass();
                newBatch = true;
            } else {
                shader->SetupPointLightGeometry(light, point.technique, newBatch);
                BSBatchRenderer::Draw(&point);
                newBatch = false;
            }
            if (DAT_146721c1c == 0x20) {
                SetBlend(kBlendAdditive);
                BSGeometry* sphere = static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->debugSphere;
                sphere->world.m_Translate = light->light->world.m_Translate;
                sphere->world.m_fScale = light->light->radius;
                sphere->world.m_Rotate = DAT_143848810;
                BSRenderPass* debug = sphere->shaderProperty->GetRenderPasses(sphere, 0xff, DAT_146723350)->first;
                DrawPass(*debug);
            }
            if (light->lensFlare)
                BSImagespaceShaderLensFlare::QueueLight(light);
        }
        BSBatchRenderer::EndPass();
        SetCull(kCullBack);
        SetDepth(kDepthDefault);
        SetStencil(kStencilOff);
        SetBlend(kBlendOff);
        static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->RestoreGeometry(nullptr);
    }

    // Recheck queued shadow lights against the current camera and portal visibility.
    if (DAT_1467231b0->shadowLightCount) {
        for (unsigned int i = 0; i < DAT_1467231b0->shadowListSize; ++i) {
            BSLight* light = FUN_142811800(DAT_1467231b0, i);
            BSShadowLight* shadow = static_cast<BSShadowLight*>(light);
            if ((light->light->flags & 1) || light->skipShadow || !shadow->UpdateCameras(DAT_146723238))
                continue;
            PortalObject* portal = shadow->shadowMaps->portalObject;
            if (!portal || !portal->portalEntry || !DAT_1467232d0->GetPortalEntry()->GetHasSharedVisibleRoom(portal->portalEntry))
                continue;
            DAT_1467231b0->UpdateQueuedLight(shadow);
            if (light->renderIndex == 0xff || (light->light->flags & 1))
                continue;
            shadow->Accumulate(&DAT_1467233c0);

            if (shadow->shadowMaps->renderTarget != -1) {
                unsigned int technique = shadow->IsDualParabolic() ? 8 : (shadow->IsParabolic() ? 0x10 : 0x20);
                technique |= BSDFLightShaderCommonFeatures::ConvertFilterSettingToFeature(DAT_1438caf9c);
                if (light->feature11)
                    technique |= 0x800;
                else if (light->feature9)
                    technique |= 0x200;
                if (light->feature14)
                    technique |= 0x4000;
                if (light->feature15)
                    technique |= 0x8000;
                if (light->projectedTexture)
                    technique |= 0x1000;
                BSGeometry* volume = shadow->volume;
                if (volume) {
                    volume->IncRefCount();
                    volume->DecRefCount();
                }
                const bool useStencil = light->drawStencil;
                {
                    BSRenderPass shadowed(DAT_1467331f8, nullptr, volume, technique, 1, &light);
                    shadowed.flags.group = 0;
                    shadowed.flags.noBatch = false;
                    DAT_1461e0900.AlphaBlendStateSetMode(kBlendOff);
                    DAT_14384fd30.SetCurrentRenderTarget(1, -1, kKeepTarget);
                    shadow->RenderShadowMaps(0xff);
                    if (DAT_1467232cd && shadow->QIsGodrayEmitter() && shadow->IsSpot() &&
                        shadow->QGodrayIntensity() > 0.01f && DAT_1467232c8 > 0.01f) {
                        NVGodrays::RenderVolume(shadow, -1);
                        DAT_1467232cc = true;
                    }
                    DAT_146541ef0.SetCameraData(DAT_146723238, true, DAT_1467231bc, DAT_1438c937c);
                    DAT_146721ae0 = DAT_146723238;
                    DAT_1461e0900.DepthStencilStateSetDepthMode(kDepthReadOnly);
                    DAT_14384fd30.SetCurrentRenderTarget(0, 0x21, kKeepTarget);
                    if (DAT_146721bc7)
                        DAT_14384fd30.SetCurrentRenderTarget(1, 0x22, kKeepTarget);
                    DAT_14384fd30.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
                    DAT_14384fd30.SetCurrentViewportDefault();
                    DAT_1461e0900.Flush();

                    if (useStencil) {
                        shadowed.technique |= stencilTechnique;
                        DAT_1461e0900.DepthStencilStateSetExMode(kStencilVolumeFront);
                        DAT_1461e0900.RasterStateSetCullMode(kCullNone);
                        DAT_1461e0900.AlphaBlendStateSetWriteMode(kWriteNone);
                        DAT_1461e0900.AlphaBlendStateSetMode(kBlendOff);
                        DAT_1461e0900.Flush();
                        DrawPass(shadowed);
                        shadowed.technique &= ~stencilTechnique;
                        DAT_1461e0900.DepthStencilStateSetExMode(kStencilVolumeBack);
                        DAT_1461e0900.AlphaBlendStateSetWriteMode(kWriteColor);
                        DAT_1461e0900.Flush();
                    }
                    DAT_1461e0900.RasterStateSetCullMode(kCullFront);
                    DAT_1461e0900.AlphaBlendStateSetMode(kBlendAdditive);
                    DrawPass(shadowed);
                    BSBatchRenderer::EndPass();
                    DAT_1461e0900.DepthStencilStateSetExMode(kStencilOff);

                    if (DAT_146721c1c == 0x20) {
                        volume->world.m_Translate = light->light->world.m_Translate;
                        if (shadow->IsSpot()) {
                            volume->world.m_fScale = 1.0f;
                            volume->SetWorldRotate(light->light->world.m_Rotate);
                        } else {
                            volume->world.m_fScale = light->light->radius;
                            volume->SetWorldRotate(DAT_143848810);
                        }
                        DrawPass(*(volume->shaderProperty->GetRenderPasses(volume, 0xff, DAT_146723350)->first));
                    }
                }
                if (shadow->drawVolumetricScattering && shadow->IsSpot()) {
                    DAT_14384fd30.SetCurrentRenderTarget(0, -1, kKeepTarget);
                    DAT_14384fd30.SetCurrentRenderTarget(1, -1, kKeepTarget);
                    DAT_14384fd30.SetCurrentRenderTarget(2, -1, kKeepTarget);
                    DAT_14384fd30.SetCurrentRenderTarget(3, -1, kKeepTarget);
                    DAT_14384fd30.SetCurrentRenderTarget(4, -1, kKeepTarget);
                    DAT_1461e0900.DepthStencilStateSetDepthMode(kDepthReadOnly);
                    DAT_14384fd30.SetCurrentDepthStencilTarget(1, kKeepTarget, 0, false);
                    DAT_1461e0900.Flush();
                    {
                        ImageSpaceEffect* slice = DAT_1467220e8->effects->effects[0xaa];
                        static_cast<ImageSpaceVLSEffect*>(slice)->scatteringLight = shadow;
                        ImageSpaceTexture stencilTexture;
                        stencilTexture.SetTextureDepthBuffer(1);
                        slice->SetTexture(1, &stencilTexture, kPointFilter);
                    }
                    static_cast<ImageSpaceVLSEffect*>(DAT_1467220e8->effects->effects[0xab])->scatteringLight = shadow;
                    static_cast<ImageSpaceVLSEffect*>(DAT_1467220e8->effects->effects[0xac])->scatteringLight = shadow;
                    DAT_1467220e8->RenderEffect(ImageSpaceManager::kVolumetricLight, 0, nullptr);
                    static_cast<ImageSpaceVLSEffect*>(DAT_1467220e8->effects->effects[0xad])->scatteringLight = shadow;
                    static_cast<ImageSpaceVLSEffect*>(DAT_1467220e8->effects->effects[0xaf])->scatteringLight = shadow;
                    ImageSpaceEffectVLS::SetEnabled(true);
                }
            }
            if (light->lensFlare)
                BSImagespaceShaderLensFlare::QueueLight(light);
        }
        static_cast<BSDFLightShader*>(BSShaderManager::GetShader(5))->RestoreGeometry(nullptr);
    }

    SetBlend(kBlendOff);
    NVGodrays::EndAccumulation();
    DAT_1467233c0.Cleanup(true, true);
    DAT_146723810.Cleanup(true, true);
    DAT_146723980.Clear();
    DAT_146723998.Clear();
    DAT_1467239b0.Clear();
    if (DAT_1438c9388)
        DAT_146723200->SetAppCulled(false);
}
}

#undef IS_UNCOLORED
#undef ClearComputeTexture
#undef SetWrite
#undef SetBlend
#undef SetCull
#undef SetStencil
#undef SetDepth
#undef SET_CACHED_STATE
#undef GET_SHADOW_STATE
}   // namespace f4m_1428529b0
#pragma pop_macro("ClearComputeTexture")
#pragma pop_macro("GET_SHADOW_STATE")
#pragma pop_macro("IS_UNCOLORED")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma pop_macro("SET_CACHED_STATE")
#pragma pop_macro("SetBlend")
#pragma pop_macro("SetCull")
#pragma pop_macro("SetDepth")
#pragma pop_macro("SetStencil")
#pragma pop_macro("SetWrite")
