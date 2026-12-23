// src/f4staging/f4blk_142870000_7_o2_mnipoint3a-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <intrin.h>

// @f4 0x1428770a0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1428770a0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
extern "C" float powf(float, float);
extern const __m128 DAT_142c49380;
extern const __m128i DAT_142c48f50;
struct ShaderMatrix {
  __m128 row[4];
  void storeTransposed(__m128 *dst) const {
    __m128 loXY = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 hiXY = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 loZW = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 hiZW = _mm_shuffle_ps(row[2], row[3], 0xee);
    ShaderMatrix m;
    m.row[0] = _mm_shuffle_ps(loXY, loZW, 0x88);
    m.row[1] = _mm_shuffle_ps(loXY, loZW, 0xdd);
    m.row[2] = _mm_shuffle_ps(hiXY, hiZW, 0x88);
    _mm_store_ps(dst[0].m128_f32, m.row[0]);
    m.row[3] = _mm_shuffle_ps(hiXY, hiZW, 0xdd);
    _mm_store_ps(dst[1].m128_f32, m.row[1]);
    _mm_store_ps(dst[2].m128_f32, m.row[2]);
    _mm_store_ps(dst[3].m128_f32, m.row[3]);
  }
};

class NiColor {
public:
  float r, g, b;
  NiColor Linearize() const {
    return NiColor(powf(r, 2.2f), powf(g, 2.2f), powf(b, 2.2f));
  }
  NiColor() {}
  NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
  NiColor operator*(float scale) const {
    NiColor result = *this;
    result *= scale;
    return result;
  }
  NiColor &operator*=(float scale) {
    r *= scale;
    g *= scale;
    b *= scale;
    return *this;
  }
};

static inline ShaderMatrix AsMatrix(const NiTransform &world) {
  const NiPoint4 *row = world.m_Rotate.m_pEntry;
  __m128 posScale = _mm_load_ps(&world.m_Translate.x);
  __m128 scale = _mm_shuffle_ps(posScale, posScale, 0xff);
  ShaderMatrix result;
  result.row[3] = _mm_castsi128_ps(_mm_or_si128(
      _mm_castps_si128(_mm_and_ps(posScale, DAT_142c49380)), DAT_142c48f50));
  result.row[0] = _mm_mul_ps(_mm_load_ps(&row[0].v.x), scale);
  result.row[1] = _mm_mul_ps(_mm_load_ps(&row[1].v.x), scale);
  result.row[2] = _mm_mul_ps(_mm_load_ps(&row[2].v.x), scale);
  return result;
}
struct BSGeometry;
struct GeometryMethods {
  void *inherited[62];
  void *(*QueryGeometry)(BSGeometry *);
};
struct BSGeometry {
  GeometryMethods *methods;
  char scene[0x70 - 8];
  NiTransform world;
};
struct RendererTexture {
  void *resource;
  char streamState[0x3c - 8];
  unsigned char minLod;
};
struct NiTexture {
  char textureState[0x38];
  RendererTexture *rendererTexture;
};
struct Material {
  char state[0x48];
  NiTexture *diffuse;
  char properties[0x70 - 0x50];
  unsigned addressMode;
};
struct BSShaderProperty {
  char propertyState[0x58];
  Material *material;
};
class BSRenderPass {
public:
  char renderState[0x10];
  BSShaderProperty *pShaderProperty;
  BSGeometry *pGeometry;
};
class BSShader {
public:
  virtual void SetupGeometry(BSRenderPass *);
  char shaderState[0x118 - 8];
};
class BSDFCompositeShader : public BSShader {
public:
  unsigned uiCurrentTechniqueID, uiCurrentDecl;
  void *spScreenTriShape;
  virtual void SetupGeometry(BSRenderPass *);
};
struct RendererShadowState {
  unsigned uiDirty;
  char dirtyBits[0x14 - 4];
  unsigned uiPSTextureDirty, uiPSTextureStateDirty;
  char renderTargets[0xa8 - 0x1c];
  unsigned depthMode;
  char rasterSetup[0xc0 - 0xac];
  unsigned depthBias;
  char stateModes[0x360 - 0xc4];
  unsigned ePSTextureAddressMode[16], ePSTextureFilterMode[16];
  void *pPSTexture[16];
  unsigned uiPSTextureMinLodMode[16];
  void SetMinLod(unsigned stage, unsigned mode) {
    if (uiPSTextureMinLodMode[stage] != mode) {
      uiPSTextureMinLodMode[stage] = mode;
      uiPSTextureStateDirty |= 1 << stage;
    }
  }
  char otherStages[0x630 - 0x4a0];
  void *vertexConstants, *otherBuffers[2], *pixelConstants;
  char cameraState[0x720 - 0x650];
  ShaderMatrix view;
};
struct NiDirectionalLight {
  char lightData[0x12c];
  NiColor m_kDiff;
  char lightState[0x144 - 0x138];
  float m_fDimmer;
  char directionState[0x170 - 0x148];
  NiPoint3 m_kWorldDir;
};
struct BSLight {
  char state[0xb8];
  NiDirectionalLight *spLight;
};
struct ShadowSceneNode {
  char sceneData[0x1f8];
  BSLight *sun;
};
extern ShadowSceneNode *DAT_146721b70;
extern float DAT_146722d2c, DAT_1438c9d78;
extern float DAT_146722200[], DAT_146722240[];

struct NiAlphaProperty {
  char state[0x28];
  unsigned short flags;
  unsigned char threshold;
};
// The pass is the only argument to the alpha property lookup.
extern NiAlphaProperty *FUN_14287d570(const BSRenderPass *);
extern unsigned FUN_1428de770(unsigned, unsigned);
struct RenderTargetManager;
extern RenderTargetManager DAT_14384fd30;
// Both dimension queries receive the render target manager as their object.
extern unsigned FUN_141d31570(RenderTargetManager *);
extern unsigned FUN_141d315e0(RenderTargetManager *);
struct Renderer {
  char deviceData[0x1b70];
  RendererShadowState state;
};
struct ShaderLayout {
  unsigned char slots[0x80];
};
struct ConstantGroup {
  void *buffer;
  float *data;
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindConstants)(DeviceContext *, unsigned, unsigned,
                              void *const *);
struct DeviceContextMethods {
  void *baseMethods[7];
  BindConstants VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindConstants PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceContextMethods *methods;
};
extern Renderer *DAT_1461ddc68;
extern __declspec(thread) Renderer *DAT_146a8cb20;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern ShaderLayout *DAT_146732e10, *DAT_146732e28;
extern void FUN_141d1ebb0();
// Both stages pass the context, layout and 32-bit group level.
// The returned reference is used as a pointer to the buffer and its mapped data.
extern ConstantGroup *FUN_141d099e0(Renderer *, ShaderLayout *, unsigned);
extern ConstantGroup *FUN_141d09a70(Renderer *, ShaderLayout *, unsigned);
static inline RendererShadowState &currentState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void mapGroup(ConstantGroup *group) {
  if (group->buffer) {
    MappedResource mapped;
    DAT_146a8cb18->methods->Map(DAT_146a8cb18, group->buffer, 0, 4, 0, &mapped);
    group->data = static_cast<float *>(mapped.data);
  }
}

static inline float *pixelConstant(ConstantGroup *group, unsigned slot) {
  unsigned char offset = DAT_146732e28->slots[0x58 + slot];
  return offset != 255 ? group->data + offset : DAT_146722240;
}
static __forceinline void SetTexture(RendererTexture *texture,
                                     unsigned addressMode) {
  void *view = texture ? texture->resource : 0;
  RendererShadowState &resources = currentState();
  if (resources.pPSTexture[9] != view) {
    resources.uiPSTextureDirty |= 1 << 9;
    resources.pPSTexture[9] = view;
    if (texture)
      resources.SetMinLod(9, texture->minLod);
  }
  RendererShadowState &samplers = currentState();
  if (samplers.ePSTextureAddressMode[9] != addressMode) {
    samplers.uiPSTextureStateDirty |= 1 << 9;
    samplers.ePSTextureAddressMode[9] = addressMode;
  }
}
// src: PC_PDB_2019 0x1428770a0
void BSDFCompositeShader::SetupGeometry(BSRenderPass *apCurrentPass) {
  ShaderLayout *layout = DAT_146732e10;
  FUN_141d1ebb0();
  ConstantGroup *vertex = FUN_141d099e0(DAT_146a8cb20, layout, 2);
  mapGroup(vertex);
  layout = DAT_146732e28;
  FUN_141d1ebb0();
  ConstantGroup *pixel = FUN_141d09a70(DAT_146a8cb20, layout, 2);
  mapGroup(pixel);

  unsigned char offset = DAT_146732e28->slots[0x58];
  if (offset != 255) {
    float *p = pixel->data + offset;
    p[0] = 1.0f / FUN_141d31570(&DAT_14384fd30);
    p[1] = 1.0f / FUN_141d315e0(&DAT_14384fd30);
    p[2] = (float)FUN_141d31570(&DAT_14384fd30);
    p[3] = (float)FUN_141d315e0(&DAT_14384fd30);
  }
  if (uiCurrentTechniqueID & 16) {
    if (!apCurrentPass->pGeometry->methods->QueryGeometry(
            apCurrentPass->pGeometry)) {
      offset = DAT_146732e10->slots[0x68];
      float *rows = offset != 255 ? vertex->data + offset : DAT_146722200;
      ShaderMatrix matrix = AsMatrix(apCurrentPass->pGeometry->world);
      matrix.storeTransposed(reinterpret_cast<__m128 *>(rows));
    }
    if (uiCurrentTechniqueID & 1) {
      float *p = pixelConstant(pixel, 4);
      Material *material = apCurrentPass->pShaderProperty->material;
      RendererTexture *texture =
          material->diffuse ? material->diffuse->rendererTexture : 0;
      SetTexture(texture, material->addressMode);
      NiAlphaProperty *alpha = FUN_14287d570(apCurrentPass);
      if (alpha) {
        if (alpha->flags & 1)
          *p = 254.0f / 255.0f;
        else {
          float value = alpha->threshold * (1.0f / 255.0f) + 0.00392152928f;
          if (alpha->threshold == 4)
            value += 1.0f / 255.0f;
          *p = value;
        }
      }
    }
    RendererShadowState &raster = currentState();
    if (raster.depthBias != 0) {
      raster.depthBias = 0;
      raster.uiDirty |= 8;
    }
    RendererShadowState &depth = currentState();
    if (depth.depthMode != 1) {
      depth.uiDirty |= 4;
      depth.depthMode = 1;
    }
  } else {
    offset = DAT_146732e10->slots[0x6a];
    if (offset != 255) {
      float *p = vertex->data + offset;
      p[0] = 1;
      p[1] = 1;
      p[2] = 0;
      p[3] = 0;
    }
  }
  if ((uiCurrentTechniqueID & 64) && DAT_146732e28->slots[0x5a] != 255) {
    NiDirectionalLight *light = DAT_146721b70->sun->spLight;
    FUN_1428de770(2, 0);
    float *direction = pixelConstant(pixel, 2);
    __declspec(align(16)) NiPoint3A vect(-light->m_kWorldDir);
    __m128 v = _mm_load_ps(&vect.x);
    ShaderMatrix &view = currentState().view;
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), view.row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), view.row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), view.row[2]);
    __declspec(align(16)) NiPoint3A xy(_mm_add_ps(y, x));
    __m128 result = _mm_add_ps(z, _mm_load_ps(&xy.x));
    _mm_store_ss(direction, result);
    _mm_store_ss(direction + 1, _mm_shuffle_ps(result, result, 0x55));
    _mm_store_ss(direction + 2, _mm_shuffle_ps(result, result, 0xaa));
    direction[3] = DAT_146722d2c;
    FUN_1428de770(3, 0);
    float *color = pixelConstant(pixel, 3);
    float dimmer = light->m_fDimmer;
    NiColor kcolor = light->m_kDiff.Linearize() * dimmer;
    color[0] = kcolor.r;
    color[1] = kcolor.g;
    color[2] = kcolor.b;
    color[3] = DAT_1438c9d78;
  }
  FUN_141d1ebb0();
  if (vertex->buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, vertex->buffer, 0);
  if (pixel->buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, pixel->buffer, 0);
  FUN_141d1ebb0();
  RendererShadowState &bindings = currentState();
  if (vertex->buffer != bindings.vertexConstants) {
    DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &vertex->buffer);
    bindings.vertexConstants = vertex->buffer;
  }
  if (pixel->buffer != bindings.pixelConstants) {
    DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &pixel->buffer);
    bindings.pixelConstants = pixel->buffer;
  }
}
}   // namespace f4m_1428770a0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
