// src/f4staging/f4blk_142860000_2_o2_mnipoint3copy-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"

// @f4 0x142862000
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142862000 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct Vec4 {
  float x, y, z, w;
};
struct ClipVolume {
  NiPoint3 center, extent;
};
struct SourceResource {
  void *view;
  unsigned char descriptor[0x34];
  unsigned char minimumLod;
};
struct SourceTexture {
  unsigned char textureInfo[0x38];
  SourceResource *resource;
};
struct RendererShadowState {
  unsigned uiDirty, otherDirty[4], uiPSTextureDirty, uiPSTextureStateDirty;
  unsigned char bufferState[0x2a - 0x1c];
  bool UsesVertexIndexBuffer;
  unsigned char targetState[0xa8 - 0x2b];
  unsigned eDepthStencilDepthMode, eDepthStencilStencilMode,
      eDepthStencilExMode;
  unsigned char blendState[0xd0 - 0xb4];
  unsigned eAlphaBlendWriteMode;
  unsigned char textureState[0x360 - 0xd4];
  unsigned ePSTextureAddressMode[16], ePSTextureFilterMode[16];
  void *pPSTexture[16];
  unsigned uiPSTextureMinLodMode[16];
  unsigned char computeState[0x620 - 0x4a0];
  void *pVertexConstantBuffer[3], *pPixelConstantBuffer[3];
  unsigned char shaderState[0x6b0 - 0x650];
  NiPoint3A PosAdjust;
};
struct RenderThread {
  unsigned char rendererData[0x1b70];
  RendererShadowState state;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *base[7];
  BindBuffers VSSetConstantBuffers;
  void *drawAndMap[7];
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct ShaderLayout {
  unsigned char shaderData[0x58];
  unsigned char offset[48];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  Vec4 &at(unsigned char offset) {
    return *reinterpret_cast<Vec4 *>(data + offset);
  }
};
struct SceneData {
  unsigned char scene[0x2fc];
  float scale;
};
class BSShader {
protected:
  bool BeginTechnique(unsigned, unsigned, unsigned, unsigned);
public:
  virtual bool SetupTechnique(unsigned);
  unsigned char shaderData[0x110];
};
class BSDFPrePassShader : public BSShader {
  unsigned uiCurrentTechniqueID, uiCurrentDecl;

public:
  virtual bool SetupTechnique(unsigned auiCurrentPass);
};

extern __declspec(thread) RenderThread *DAT_146a8cb20;
extern __declspec(thread) DeviceContext *DAT_146a8cb18;
extern RenderThread *DAT_1461ddc68;
extern char DAT_1461e0900, DAT_14384fd30;
extern SceneData *DAT_146721b70;
extern ShaderLayout *DAT_146732e10, *DAT_146732e28;
extern Vec4 DAT_146722200[4], DAT_146722240[4], DAT_146721bb4;
extern ClipVolume DAT_146721d0c;
extern int DAT_146721bd4;
extern bool DAT_146723b80, DAT_1438c955c;
extern float DAT_1438c95a0, DAT_1438c95b8, DAT_1438c9570, DAT_1438c9588,
    DAT_146721bec, DAT_146721be8;
extern SourceTexture *DAT_146541fc0;
namespace BSDFPrePassShaderMacros {
  unsigned GetVertexShaderID(unsigned);
  unsigned GetPixelShaderID(unsigned);
}
extern unsigned FUN_1428de4f0(unsigned), FUN_1428de520(unsigned);
// Both shader layouts supply the same table of byte offsets.
// The renderer and the render target manager are only passed by address.
extern ConstantGroup *FUN_142803c80(void *, ShaderLayout *, int);
extern ConstantGroup *FUN_142803d20(void *, ShaderLayout *, int);
namespace BSGraphics { void CheckCurrentThread(); }
extern void FUN_141d31e50(void *, unsigned, int, bool);

__forceinline RendererShadowState &currentState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
inline void setIndexBuffer(bool enabled) {
  RendererShadowState &ia = currentState();
  if (enabled != ia.UsesVertexIndexBuffer) {
    ia.uiDirty |= 32;
    ia.UsesVertexIndexBuffer = enabled;
  }
}
inline void setWriteMode(unsigned mode) {
  RendererShadowState &state = currentState();
  if (state.eAlphaBlendWriteMode != mode) {
    state.eAlphaBlendWriteMode = mode;
    state.uiDirty |= 16;
  }
}
inline void setDepthEx(unsigned mode) {
  RendererShadowState &state = currentState();
  if (state.eDepthStencilExMode != mode) {
    state.eDepthStencilExMode = mode;
    state.uiDirty |= 4;
  }
}
inline void setResource(unsigned slot, SourceTexture *texture) {
  SourceResource *resource = texture ? texture->resource : 0;
  void *view = resource ? resource->view : 0;
  RendererShadowState &s = currentState();
  if (s.pPSTexture[slot] != view) {
    s.pPSTexture[slot] = view;
    s.uiPSTextureDirty |= 1u << slot;
    if (resource && s.uiPSTextureMinLodMode[slot] != resource->minimumLod) {
      s.uiPSTextureMinLodMode[slot] = resource->minimumLod;
      s.uiPSTextureStateDirty |= 1u << slot;
    }
  }
}
inline void setSampler(unsigned slot, unsigned address, unsigned filter) {
  RendererShadowState &s = currentState();
  if (s.ePSTextureAddressMode[slot] != address) {
    s.uiPSTextureStateDirty |= 1u << slot;
    s.ePSTextureAddressMode[slot] = address;
  }
  if (s.ePSTextureFilterMode[slot] != filter) {
    s.uiPSTextureStateDirty |= 1u << slot;
    s.ePSTextureFilterMode[slot] = filter;
  }
}
inline void setAddressMode(RendererShadowState &s, unsigned slot, unsigned address) {
  if (s.ePSTextureAddressMode[slot] != address) {
    s.ePSTextureAddressMode[slot] = address;
    s.uiPSTextureStateDirty |= 1u << slot;
  }
}
inline void setFilterMode(RendererShadowState &filterState, unsigned slot, unsigned filter) {
  if (filterState.ePSTextureFilterMode[slot] != filter) {
    filterState.ePSTextureFilterMode[slot] = filter;
    filterState.uiPSTextureStateDirty |= 1u << slot;
  }
}
inline void applyGroup(ConstantGroup *group, unsigned level, bool vertex) {
  BSGraphics::CheckCurrentThread();
  if (group->buffer)
    DAT_146a8cb18->methods->Unmap(DAT_146a8cb18, group->buffer, 0);
  BSGraphics::CheckCurrentThread();
  RendererShadowState &s = currentState();
  void *&bound =
      vertex ? s.pVertexConstantBuffer[level] : s.pPixelConstantBuffer[level];
  if (group->buffer != bound) {
    if (vertex)
      DAT_146a8cb18->methods->VSSetConstantBuffers(DAT_146a8cb18, level, 1,
                                                   &group->buffer);
    else
      DAT_146a8cb18->methods->PSSetConstantBuffers(DAT_146a8cb18, level, 1,
                                                   &group->buffer);
    bound = group->buffer;
  }
}

// src: PC_PDB_2019 0x142862000
bool BSDFPrePassShader::SetupTechnique(unsigned auiCurrentPass) {
  unsigned vs = BSDFPrePassShaderMacros::GetVertexShaderID(auiCurrentPass);
  unsigned hs = FUN_1428de4f0(auiCurrentPass);
  unsigned ds = FUN_1428de520(auiCurrentPass);
  unsigned ps = BSDFPrePassShaderMacros::GetPixelShaderID(auiCurrentPass);
  bool success = BeginTechnique(vs, hs, ds, ps);
  if (success) {
    uiCurrentTechniqueID = auiCurrentPass;
    uiCurrentDecl = auiCurrentPass & 255;
    bool procedural =
        (auiCurrentPass & (1u << 28)) && (auiCurrentPass & (1u << 27));
    setIndexBuffer(!procedural);
    ConstantGroup *pixel = FUN_142803c80(&DAT_1461e0900, DAT_146732e28, 0);
    if (auiCurrentPass & (1u << 15))
      setWriteMode(1);
    else
      setWriteMode(2);
    unsigned mask = 0x234806a4 | (procedural ? 0u : (1u << 28));
    if (!(auiCurrentPass & mask) && !DAT_146723b80) {
      RendererShadowState &s = currentState();
      if (s.eDepthStencilDepthMode != 1) {
        s.uiDirty |= 4;
        s.eDepthStencilDepthMode = 1;
      }
    }
    if (auiCurrentPass & (1u << 12)) {
      if (currentState().eDepthStencilDepthMode == 1)
        setDepthEx(13);
      else
        setDepthEx(12);
    }
    ConstantGroup *vertex = 0;
    if ((auiCurrentPass & (1u << 9)) && !(auiCurrentPass & (1u << 29))) {
      vertex = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 0);
      unsigned char slot = DAT_146732e10->offset[22];
      Vec4 &out = slot != 255 ? vertex->at(slot) : DAT_146722200[0];
      const NiPoint3 &pos = currentState().PosAdjust;
      out.x = DAT_146721bb4.x - pos.x;
      out.y = DAT_146721bb4.y - pos.y;
      out.z = DAT_146721bb4.z - 15.0f;
      out.w = DAT_146721bb4.w - 15.0f;
    }
    if (auiCurrentPass & (1u << 29)) {
      if (!vertex)
        vertex = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 0);
      const NiPoint3 &pos = currentState().PosAdjust;
      unsigned char slot = DAT_146732e10->offset[41];
      Vec4 *out = slot != 255 ? &vertex->at(slot) : DAT_146722200;
      ClipVolume adjustedClipVolume;
      const float x = DAT_146721d0c.center.x - pos.x;
      const float y = DAT_146721d0c.center.y - pos.y;
      const float z = DAT_146721d0c.center.z - pos.z;
      adjustedClipVolume.center = NiPoint3(x, y, z);
      adjustedClipVolume.extent = DAT_146721d0c.extent;
      memcpy_s(out, sizeof(NiPoint3), &adjustedClipVolume.center,
               sizeof(NiPoint3));
      memcpy_s(out + 1, sizeof(NiPoint3), &adjustedClipVolume.extent,
               sizeof(NiPoint3));
    }
    if (vertex)
      applyGroup(vertex, 0, true);
    if (auiCurrentPass & (1u << 5)) {
      for (unsigned slot = 0; slot < 16; ++slot) {
        setResource(slot, DAT_146541fc0);
        setAddressMode(currentState(), slot, 3);
        setFilterMode(currentState(), slot, 3);
      }
      setSampler(15, 3, 1);
    }
    unsigned char slot = DAT_146732e28->offset[18];
    if (slot != 255) {
      Vec4 &out = pixel->at(slot);
      out.x = DAT_1438c95a0;
      out.y = DAT_1438c95b8;
      const NiPoint3 &pos = currentState().PosAdjust;
      out.z = pos.x;
      out.w = pos.y;
    }
    if ((auiCurrentPass & (1u << 16)) && !(auiCurrentPass & (1u << 11)))
      FUN_141d31e50(&DAT_14384fd30, 4, DAT_146721bd4, false);
    if (DAT_146732e10->offset[21] != 255) {
      ConstantGroup *material = FUN_142803d20(&DAT_1461e0900, DAT_146732e10, 1);
      unsigned char offset = DAT_146732e10->offset[21];
      Vec4 &out = offset != 255 ? material->at(offset) : DAT_146722200[0];
      out.x = 0;
      out.y = 0;
      out.z = 1;
      out.w = 1;
      applyGroup(material, 1, true);
      DAT_1438c955c = true;
    }
    if ((auiCurrentPass & (1u << 23)) && !(auiCurrentPass & (1u << 10))) {
      unsigned char offset = DAT_146732e28->offset[16];
      Vec4 &out = offset != 255 ? pixel->at(offset) : DAT_146722240[0];
      out.x = DAT_1438c9570;
      out.y = DAT_1438c9588;
      out.z = DAT_146721bec;
      out.w = DAT_146721be8;
      FUN_141d31e50(&DAT_14384fd30, 4, DAT_146721bd4, false);
      setSampler(4, 0, 3);
    }
    slot = DAT_146732e28->offset[6];
    if (slot != 255) {
      Vec4 &out = pixel->at(slot);
      out.x = DAT_146721b70->scale;
      out.y = 0;
      out.z = 0;
      out.w = 0;
    }
    applyGroup(pixel, 0, false);
  }
  return success;
}
}   // namespace f4m_142862000
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
