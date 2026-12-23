// src/f4staging/f4blk_140680000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14068aae0
namespace f4m_14068aae0 {
namespace BSGraphics {
class Texture;
class Renderer;

enum SetRenderTargetMode {
    kClear = 0,
    kPreserve = 3,
};

class RenderTargetManager {
public:
    void AcquireRenderTarget(int target);
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    void SetCurrentViewportForceToRenderTargetDimensions();
};
}  // namespace BSGraphics

class NiTexture {
public:
    uint8_t textureState[0x38];
    BSGraphics::Texture* rendererTexture;
};

namespace BSTextureArray {
class StaticTexture : public NiTexture {};
}  // namespace BSTextureArray

class BSGeometry;
class BSLight;
class BSShaderProperty;

class BSShader {
public:
    uint8_t shaderState[0x120];
    BSGeometry* fullscreenGeometry;
};

class BSShaderManager {
public:
    static BSShader* GetShader(int shaderID);
};

class BSRenderPass {
public:
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry,
                 unsigned int technique, unsigned char lightCount, BSLight** lights);
    ~BSRenderPass();

    char* commandBuffer;
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    uint8_t geometryState[0x10];
    BSLight** lights;
    BSRenderPass* next;
    uint8_t passState[8];
    unsigned int technique;
    uint8_t geometryType;
    uint8_t passFlags;
    uint8_t lodMode;
    uint8_t renderFlags;
    uint8_t lightCount;
};

class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass* pass, unsigned int technique, bool alphaTest);
    static void EndPass();
};

extern BSGraphics::RenderTargetManager DAT_14384fd30;
extern BSGraphics::Renderer DAT_1461e0900;
void FUN_141d0b390(BSGraphics::Renderer* renderer);
void FUN_141d0b3b0(BSGraphics::Renderer* renderer);

namespace BSFaceGenUtils {
namespace {
const int kMaxTintLayers = 128;
const int kFaceCustomizationGeometryShader = 11;
const int kFaceTargetFirst = 16;
const int kFaceTargetSecond = 17;
const int kFaceTargetThird = 18;
const int kNoRenderTarget = -1;

struct TintColor {
    float red;
    float green;
    float blue;
    float alpha;
};

struct TintTextureSlices {
    uint32_t indices[4];
};

inline BSGraphics::Texture* GetRendererTexture(const NiTexture* texture) {
    if (texture) {
        return texture->rendererTexture;
    }
    return nullptr;
}
}  // namespace

struct FaceTextureEntry {
    uint8_t resourceState[0x20];
    NiTexture* texture;
};

class FaceGenData {
public:
    uint32_t refCount;
    BSTextureArray::StaticTexture* textureArrays[4];
    FaceTextureEntry* detailTexture;
    uint32_t tintLayerCount;
    uint32_t layerGenerations[kMaxTintLayers];
    uint32_t updateGeneration;
};

extern BSShader* DAT_146732c38;
extern BSGraphics::Texture* DAT_146732c40;
extern BSGraphics::Texture* DAT_146732c48;
extern BSGraphics::Texture* DAT_146732c50;
extern BSGraphics::Texture* DAT_146732c58;
extern BSGraphics::Texture* DAT_146732c60;
extern uint32_t DAT_146732c68;
extern uint32_t* DAT_146732c70;
extern TintColor* DAT_146732c78;
extern float* DAT_146732c80;
extern TintTextureSlices* DAT_146732c88;

// src: PC_PDB_2019 0x14068aae0
void RenderFaceCustomizationTextures(const FaceGenData& face, void* tintBuffer) {
    uint8_t* cursor = static_cast<uint8_t*>(tintBuffer);
    DAT_146732c70 = reinterpret_cast<uint32_t*>(cursor);
    cursor += kMaxTintLayers * sizeof(uint32_t);
    DAT_146732c78 = reinterpret_cast<TintColor*>(cursor);
    cursor += kMaxTintLayers * sizeof(TintColor);
    DAT_146732c80 = reinterpret_cast<float*>(cursor);
    cursor += kMaxTintLayers * sizeof(float);
    DAT_146732c88 = reinterpret_cast<TintTextureSlices*>(cursor);

    DAT_146732c40 = GetRendererTexture(face.textureArrays[0]);
    DAT_146732c48 = GetRendererTexture(face.textureArrays[1]);
    DAT_146732c50 = GetRendererTexture(face.textureArrays[2]);
    DAT_146732c58 = GetRendererTexture(face.textureArrays[3]);
    DAT_146732c68 = face.tintLayerCount;
    if (face.detailTexture && face.detailTexture->texture) {
        DAT_146732c60 = face.detailTexture->texture->rendererTexture;
    } else {
        DAT_146732c60 = nullptr;
    }

    DAT_14384fd30.AcquireRenderTarget(kFaceTargetFirst);
    DAT_14384fd30.AcquireRenderTarget(kFaceTargetSecond);
    DAT_14384fd30.AcquireRenderTarget(kFaceTargetThird);

    FUN_141d0b390(&DAT_1461e0900);
    DAT_14384fd30.SetCurrentRenderTarget(0, kFaceTargetFirst, BSGraphics::kClear);
    DAT_14384fd30.SetCurrentRenderTarget(1, kFaceTargetSecond, BSGraphics::kClear);
    DAT_14384fd30.SetCurrentRenderTarget(2, kFaceTargetThird, BSGraphics::kClear);
    DAT_14384fd30.SetCurrentDepthStencilTarget(0, BSGraphics::kPreserve, 0, false);
    DAT_14384fd30.SetCurrentViewportForceToRenderTargetDimensions();

    BSGeometry* geometry = BSShaderManager::GetShader(kFaceCustomizationGeometryShader)->fullscreenGeometry;
    BSRenderPass pass(DAT_146732c38, nullptr, geometry, 0, 0, nullptr);
    pass.lodMode = 0;
    BSBatchRenderer::RenderPassImmediately(&pass, pass.technique, false);
    BSBatchRenderer::EndPass();

    DAT_14384fd30.SetCurrentRenderTarget(0, kNoRenderTarget, BSGraphics::kPreserve);
    DAT_14384fd30.SetCurrentRenderTarget(1, kNoRenderTarget, BSGraphics::kPreserve);
    DAT_14384fd30.SetCurrentRenderTarget(2, kNoRenderTarget, BSGraphics::kPreserve);
    FUN_141d0b3b0(&DAT_1461e0900);
}
}  // namespace BSFaceGenUtils
}   // namespace f4m_14068aae0
