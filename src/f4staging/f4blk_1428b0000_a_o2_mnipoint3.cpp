// src/f4staging/f4blk_1428b0000_a_o2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <string.h>

// @f4 0x1428ba230
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1428ba230 {
#define NIPOINT3_SPECIAL_MEMBERS

struct ShaderVector {
  float x, y, z, w;
};
namespace BSGraphics {
class ConstantGroup {
public:
  void *buffer;
  float *data;
};
class VertexShader {
public:
  char shaderData[0x58];
  unsigned char offsets[32];
};
class PixelShader {
public:
  char shaderData[0x58];
  unsigned char offsets[16];
};
enum ConstantGroupLevel { Technique, Material };
class Renderer {
public:
  ConstantGroup *GetShaderConstantGroup(VertexShader *, ConstantGroupLevel);
  ConstantGroup *GetShaderConstantGroup(PixelShader *, ConstantGroupLevel);
  void ClearPixelShader();
};
void CheckCurrentThread();
} // namespace BSGraphics
using BSGraphics::ConstantGroup;
using BSGraphics::PixelShader;
using BSGraphics::VertexShader;
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[7];
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct RenderState {
  unsigned uiDirty;
  char depthState[0x26];
  bool UsesVertexIndexBuffer;
  char blendState[0xc0 - 0x2b];
  unsigned eRasterStateDepthBiasMode;
  unsigned eRasterStateScissorMode, eAlphaBlendMode, eAlphaBlendAlphaToCoverage, eAlphaBlendWriteMode;
  char shaderState[0x620 - 0xd4];
  void *pVertexConstantBuffer[3];
  void *pPixelConstantBuffer[3];
  char cameraState[0x6b0 - 0x650];
  NiPoint3 PosAdjust;
};
struct RendererData {
  char rendererData[0x1b70];
  RenderState state;
};
extern RendererData *DAT_1461ddc68;
extern __declspec(thread) RendererData *DAT_146a8cb20;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern VertexShader *DAT_146732e10;
extern PixelShader *DAT_146732e28;
extern ShaderVector DAT_146722200, DAT_146722240;
extern BSGraphics::Renderer DAT_1461e0900;
namespace BSUtilityShaderMacros {
unsigned GetVertexShaderID(unsigned);
unsigned GetPixelShaderID(unsigned);
} // namespace BSUtilityShaderMacros
class BSShader : public NiRefObject {
protected:
  char shaderTables[0x108];
  bool BeginTechnique(unsigned, unsigned, unsigned, unsigned);
};
class BSUtilityShader : public BSShader {
public:
  unsigned uiCurrentTechniqueID, uiCurrentDecl;
  virtual bool SetupTechnique(unsigned auiCurrentPass);
};
struct ShadowLight {
  char lightData[0x190];
  unsigned numSplits;
  char shadowData[0xbc];
  float distances[4];
};
struct ShadowScene {
  char scene[0x208];
  ShadowLight *sun;
};
extern ShadowScene *DAT_146721b70;

extern float DAT_1438cbc78, DAT_1438cbc7c;
inline NiPoint3 operator-(const NiPoint3 &lhs, const NiPoint3 &rhs) {
  NiPoint3 result;
  result.x = lhs.x - rhs.x;
  result.y = lhs.y - rhs.y;
  result.z = lhs.z - rhs.z;
  return result;
}
struct ClipVolume {
  NiPoint3 center, extents;
};
extern ClipVolume DAT_146721d0c;
inline RenderState &currentState() { return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state; }
template <class T> inline void changeState(T RenderState::*field, T value, unsigned dirty) {
  RenderState &state = currentState();
  if (value != state.*field) {
    state.uiDirty |= dirty;
    state.*field = value;
  }
}
inline ShaderVector &constant(ConstantGroup *group, unsigned char offset, ShaderVector &fallback) {
  return offset != 255 ? *reinterpret_cast<ShaderVector *>(group->data + offset) : fallback;
}
inline void unmap(ConstantGroup *group) {
  if (group->buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group->buffer, 0);
}
inline void bindVertex(RenderState &state, ConstantGroup *group, unsigned level) {
  if (group->buffer != state.pVertexConstantBuffer[level]) {
    DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, level, 1, &group->buffer);
    state.pVertexConstantBuffer[level] = group->buffer;
  }
}
inline void bindPixel(RenderState &state, ConstantGroup *group, unsigned level) {
  if (group->buffer != state.pPixelConstantBuffer[level]) {
    DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, level, 1, &group->buffer);
    state.pPixelConstantBuffer[level] = group->buffer;
  }
}
// src: PC_PDB_2019 0x1428ba230
bool BSUtilityShader::SetupTechnique(unsigned auiCurrentPass) {
  unsigned vs = BSUtilityShaderMacros::GetVertexShaderID(auiCurrentPass);
  unsigned ps = BSUtilityShaderMacros::GetPixelShaderID(auiCurrentPass);
  bool success = BeginTechnique(vs, 0, 0, ps);
  if (success) {
    ConstantGroup *vertex = DAT_1461e0900.GetShaderConstantGroup(DAT_146732e10, BSGraphics::Technique);
    ConstantGroup *pixel = DAT_1461e0900.GetShaderConstantGroup(DAT_146732e28, BSGraphics::Technique);
    uiCurrentTechniqueID = auiCurrentPass;
    uiCurrentDecl = auiCurrentPass & 127;
    bool vertexID = (auiCurrentPass & (1 << 21)) && (auiCurrentPass & (1 << 23));
    changeState(&RenderState::UsesVertexIndexBuffer, !vertexID, 0x20);
    if (auiCurrentPass & (1 << 18)) {
      ShadowLight *light = DAT_146721b70->sun;
      float fsplitdistances[4] = {0.0f, 0.0f, 0.0f, 0.0f};
      unsigned count = light->numSplits > 4 ? 4 : light->numSplits;
      for (unsigned i = 0; i < count; ++i)
        fsplitdistances[i] = light->distances[i];
      ShaderVector &splits = constant(pixel, DAT_146732e28->offsets[8], DAT_146722240);
      splits.x = fsplitdistances[0];
      splits.y = fsplitdistances[1];
      splits.z = fsplitdistances[2];
      splits.w = fsplitdistances[3];
    }
    if (auiCurrentPass & 0x1c000) {
      changeState(&RenderState::eAlphaBlendMode, 0u, 16);
      if (auiCurrentPass & (1 << 16)) {
        ShaderVector &shadow = constant(vertex, DAT_146732e10->offsets[20], DAT_146722200);
        shadow.x = 1.0f / DAT_1438cbc78;
        shadow.y = DAT_1438cbc7c;
      }
    }
    if ((auiCurrentPass & (1 << 13)) || (auiCurrentPass & (1 << 14))) {
      changeState(&RenderState::eRasterStateDepthBiasMode, 8u, 8);
      changeState(&RenderState::eAlphaBlendWriteMode, 0u, 16);
      if (!(auiCurrentPass & 0x10000080) && !(auiCurrentPass & (1 << 16)))
        DAT_1461e0900.ClearPixelShader();
    }
    if ((auiCurrentPass & (1 << 8)) && DAT_146732e10->offsets[29] != 255) {
      unsigned char offset = DAT_146732e10->offsets[29];
      const NiPoint3 &adjustment = currentState().PosAdjust;
      float *dest = vertex->data + offset;
      const NiPoint3 center = DAT_146721d0c.center - adjustment;
      ClipVolume adjustedClipVolume;
      adjustedClipVolume.center.z = center.z;
      adjustedClipVolume.center.y = center.y;
      adjustedClipVolume.center.x = center.x;
      adjustedClipVolume.extents = DAT_146721d0c.extents;
      memcpy_s(dest, sizeof(NiPoint3), &adjustedClipVolume.center, sizeof(NiPoint3));
      memcpy_s(dest + 4, sizeof(NiPoint3), &adjustedClipVolume.extents, sizeof(NiPoint3));
    }
    BSGraphics::CheckCurrentThread();
    unmap(vertex);
    unmap(pixel);
    BSGraphics::CheckCurrentThread();
    RenderState &state = currentState();
    bindVertex(state, vertex, 0);
    bindPixel(state, pixel, 0);
    if (DAT_146732e10->offsets[17] != 255) {
      ConstantGroup *material = DAT_1461e0900.GetShaderConstantGroup(DAT_146732e10, BSGraphics::Material);
      ShaderVector &uv = constant(material, DAT_146732e10->offsets[17], DAT_146722200);
      uv.x = 0;
      uv.y = 0;
      uv.z = 1;
      uv.w = 1;
      BSGraphics::CheckCurrentThread();
      unmap(material);
      BSGraphics::CheckCurrentThread();
      bindVertex(currentState(), material, 1);
    }
  }
  return success;
}
}   // namespace f4m_1428ba230
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
