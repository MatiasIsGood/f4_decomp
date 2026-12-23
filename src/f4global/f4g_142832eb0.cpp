#include <xmmintrin.h>
#include "NiTransform.h"
#include "NiPointer_NiTexture.h"

namespace DirectX {
struct XMMATRIX {
  __m128 r[4];
  XMMATRIX &operator=(const XMMATRIX &rhs) {
    r[0] = rhs.r[0];
    r[1] = rhs.r[1];
    r[2] = rhs.r[2];
    r[3] = rhs.r[3];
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
} // namespace DirectX

class BSGeometry {
public:
  char sceneAndLocal[0x70];
  NiTransform m_kWorld;
};

namespace BSGraphics {
struct Texture {
  void *resourceView;
  char surfaceData[0x3c - 8];
  unsigned char minLOD;
};
struct DeviceContext;
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
class ConstantGroup {
public:
  void *buffer;
  float *data;
};
class PixelShader {
public:
  char shaderData[0x58];
  unsigned char constantOffsets[32];
};
class VertexShader {
public:
  char shaderData[0x68];
  unsigned char constantOffsets[32];
};
struct ContextState {
  char pipelineState[0x14];
  unsigned uiTextureDirty, uiSamplerDirty;
  char shaderState[0x360 - 0x1c];
  unsigned addressMode[16], filterMode[16];
  void *textures[16];
  unsigned minLOD[16];
  char constantStates[0x630 - 0x4a0];
  void *vertexConstants;
  void *otherBuffers[2];
  void *pixelConstants;
  char cameraState[0x6b0 - 0x650];
  __m128 origin;
  char cameraMatrices[0x7a0 - 0x6c0];
  DirectX::XMMATRIX viewProjection;
};
enum ConstantGroupLevel { GEOMETRY = 2 };
class Context {
public:
  char deviceData[0x1b70];
  ContextState state;
  ConstantGroup &GetConstantBuffer(PixelShader *, ConstantGroupLevel);
  ConstantGroup &GetConstantBuffer(VertexShader *, ConstantGroupLevel);
};
void CheckCurrentThread();
} // namespace BSGraphics
class NiTexture {
public:
  char textureData[0x38];
  BSGraphics::Texture *pRendererTexture;
};
class BSBloodSplatterShaderProperty {
public:
  char propertyState[0x28];
  float fAlpha;
  char materialData[0x70 - 0x2c];
  NiPointer<NiTexture> spTexture[3];
  unsigned eTextureClampMode;
  float *pfFadeAlpha;
};
class BSRenderPass {
public:
  void *pCommandBuffer;
  void *pShader;
  BSBloodSplatterShaderProperty *pShaderProperty;
  BSGeometry *pGeometry;
};
class BSBloodSplatterShader {
public:
  virtual void SetupGeometry(BSRenderPass *apCurrentPass);
  char shaderState[0x118 - 8];
  unsigned uiCurrentTechniqueID;
};
using namespace BSGraphics;
extern const __m128 DAT_142c48f60;
extern Context *DAT_1461ddc68;
extern __declspec(thread) Context *DAT_146a8cb20;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern PixelShader *DAT_146732e28;
extern VertexShader *DAT_146732e10;
extern float DAT_146722240, DAT_146722200[];
extern float DAT_1438c82f8, DAT_1438c82f4, DAT_1467230a8, DAT_1467230ac;
struct ShaderVector {
  float x, y, z, w;
};
extern ShaderVector DAT_1467230c0;

static inline ContextState &currentState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void mapGroup(ConstantGroup &group) {
  if (group.buffer) {
    MappedResource mapped;
    DAT_146a8cb18->methods->Map(DAT_146a8cb18, group.buffer, 0, 4, 0, &mapped);
    group.data = static_cast<float *>(mapped.data);
  }
}
static inline float *vertexConstant(ConstantGroup &group, unsigned index) {
  unsigned char offset = DAT_146732e10->constantOffsets[index];
  return offset != 255 ? group.data + offset : DAT_146722200;
}
static inline void bindTexture(unsigned stage, NiTexture *source) {
  Texture *texture = source ? source->pRendererTexture : 0;
  void *view = texture ? texture->resourceView : 0;
  ContextState &state = currentState();
  if (state.textures[stage] != view) {
    state.uiTextureDirty |= 1u << stage;
    state.textures[stage] = view;
    if (texture && state.minLOD[stage] != texture->minLOD) {
      state.minLOD[stage] = texture->minLOD;
      state.uiSamplerDirty |= 1u << stage;
    }
  }
}
static inline void setTextureMode(unsigned stage) {
  ContextState &state = currentState();
  if (state.addressMode[stage] != 0) {
    state.uiSamplerDirty |= 1u << stage;
    state.addressMode[stage] = 0;
  }
  if (state.filterMode[stage] != 1) {
    state.uiSamplerDirty |= 1u << stage;
    state.filterMode[stage] = 1;
  }
}

// src: PC_PDB_2019 0x142832eb0
void BSBloodSplatterShader::SetupGeometry(BSRenderPass *apCurrentPass) {
  PixelShader *ps = DAT_146732e28;
  CheckCurrentThread();
  ConstantGroup &pixel = DAT_146a8cb20->GetConstantBuffer(ps, GEOMETRY);
  mapGroup(pixel);
  VertexShader *vs = DAT_146732e10;
  CheckCurrentThread();
  ConstantGroup &vertex = DAT_146a8cb20->GetConstantBuffer(vs, GEOMETRY);
  mapGroup(vertex);
  DirectX::XMMATRIX kobjmat;
  const NiTransform &world = apCurrentPass->pGeometry->m_kWorld;
  __m128 packed = _mm_load_ps(&world.m_Translate.x);
  unsigned technique = uiCurrentTechniqueID;
  const __m128 &origin = currentState().origin;
  __m128 scale = _mm_shuffle_ps(packed, packed, 0xff);
  const __m128 one = DAT_142c48f60;
  __m128 pos = _mm_sub_ps(packed, origin);
  pos = _mm_shuffle_ps(pos, pos, 0x27);
  pos = _mm_move_ss(pos, one);
  __m128 x = _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt);
  __m128 y = _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt);
  kobjmat.r[0] = _mm_mul_ps(x, scale);
  kobjmat.r[1] = _mm_mul_ps(y, scale);
  kobjmat.r[3] = _mm_shuffle_ps(pos, pos, 0x27);
  __m128 z = _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt);
  kobjmat.r[2] = _mm_mul_ps(z, scale);
  DirectX::XMMATRIX *transform =
      reinterpret_cast<DirectX::XMMATRIX *>(vertexConstant(vertex, 0));
  *transform = DirectX::XMMatrixMultiplyTranspose(
      kobjmat, currentState().viewProjection);
  ShaderVector *color =
      reinterpret_cast<ShaderVector *>(vertexConstant(vertex, 1));
  unsigned char offset = DAT_146732e28->constantOffsets[0];
  float *alpha = offset != 255 ? pixel.data + offset : &DAT_146722240;
  BSBloodSplatterShaderProperty *property = apCurrentPass->pShaderProperty;
  float fade = *property->pfFadeAlpha * property->fAlpha * DAT_1438c82f8;
  if (technique == 1) {
    fade *= DAT_1467230a8 * DAT_1438c82f4;
    *vertexConstant(vertex, 2) = DAT_1467230ac;
  }
  *alpha = fade;
  *color = DAT_1467230c0;
  CheckCurrentThread();
  if (vertex.buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, vertex.buffer, 0);
  if (pixel.buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, pixel.buffer, 0);
  CheckCurrentThread();
  ContextState &bindings = currentState();
  if (vertex.buffer != bindings.vertexConstants) {
    DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &vertex.buffer);
    bindings.vertexConstants = vertex.buffer;
  }
  if (pixel.buffer != bindings.pixelConstants) {
    DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, 2, 1,
                                                 &pixel.buffer);
    bindings.pixelConstants = pixel.buffer;
  }
  if (technique == 1) {
    bindTexture(2, property->spTexture[2].m_pObject);
    setTextureMode(2);
  } else {
    bindTexture(0, property->spTexture[0].m_pObject);
    setTextureMode(0);
    bindTexture(1, property->spTexture[1].m_pObject);
    setTextureMode(1);
  }
}
