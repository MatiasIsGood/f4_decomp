// src/f4staging/f4blk_142480000_6_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

// @f4 0x1424865c0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1424865c0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSGraphics {
class Renderer;
struct Texture {
  void *pSRView;
  char details[0x34];
  unsigned char uiMinLOD;
};
}

class BSTriShape {
public:
  char geometry[0x148];
  void *pRendererData;
  char vertexData[0x10];
  unsigned TriangleCount;
};

using BSGraphics::Renderer;
using BSGraphics::Texture;

struct DirtyMask {
  unsigned bits;
  void set(unsigned slot) { bits |= 1u << slot; }
};
struct RendererShadowState {
  unsigned uiDirty;
  char flags[0x10];
  unsigned uiPSTextureDirty;
  DirtyMask uiPSTextureStateDirty;
  char state[0xa8 - 0x1c];
  unsigned eDepthStencilDepthMode;
  char blend[0xc8 - 0xac];
  unsigned eAlphaBlendMode;
  char targets[0x360 - 0xcc];
  unsigned ePSTextureAddressMode[16];
  unsigned ePSTextureFilterMode[16];
  void *pPSTexture[16];
  unsigned uiPSTextureMinLodMode[16];
  void setMode(unsigned value) {
    if (eDepthStencilDepthMode != value) {
      uiDirty |= 4;
      eDepthStencilDepthMode = value;
    }
  }
};
struct RenderThread {
  char context[0x1b70];
  RendererShadowState state;
};
extern __declspec(thread) RenderThread *DAT_146a8cb20;
extern RenderThread *DAT_1461ddc68;
static inline RendererShadowState &currentState() {
  return DAT_146a8cb20 ? DAT_146a8cb20->state : DAT_1461ddc68->state;
}
static inline void bindTexture(unsigned slot, Texture *value) {
  void *pSRView = value ? value->pSRView : 0;
  RendererShadowState &pipeline = currentState();
  if (pipeline.pPSTexture[slot] != pSRView) {
    pipeline.uiPSTextureDirty |= 1u << slot;
    pipeline.pPSTexture[slot] = pSRView;
    if (value && pipeline.uiPSTextureMinLodMode[slot] != value->uiMinLOD) {
      pipeline.uiPSTextureMinLodMode[slot] = value->uiMinLOD;
      pipeline.uiPSTextureStateDirty.set(slot);
    }
  }
}
extern void FUN_142485990();
extern void *DAT_146593bf0, *DAT_146593bf8;
extern Renderer DAT_1461e0900;
extern void FUN_141d10400(Renderer *, void *, void *, void *, void *);
extern void FUN_141d0bfb0(Renderer *, void *, unsigned, unsigned);
struct BINKTEXTURESET {
  unsigned pixel_size, width, height, texture_count;
  int lin_texture;
  unsigned pitch, total_textures;
  unsigned textures_across, textures_down, remnant_width, remnant_height;
  unsigned remnant_input_width, remnant_input_height, maximum_texture_size;
  Texture **d3d_textures;
  BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator> ShapesA;
  Texture *texture;

  void drawGeometry(unsigned index) {
    BSTriShape *shape = static_cast<NiPointer<BSTriShape> *>(ShapesA.QBuffer())[index];
    FUN_141d0bfb0(&DAT_1461e0900, shape->pRendererData, 0, shape->TriangleCount);
  }

  void drawTile(Texture **&cursor, unsigned &index) {
    bindTexture(0, *cursor);
    ++cursor;
    drawGeometry(index++);
  }
};

// @f4-second-body 0x142486500
static void FUN_142486500() {
  RendererShadowState &blend = currentState();
  if (blend.eAlphaBlendMode) {
    blend.uiDirty |= 16;
    blend.eAlphaBlendMode = 0;
  }
  RendererShadowState &filter = currentState();
  if (filter.ePSTextureFilterMode[0] != 2) {
    filter.uiPSTextureStateDirty.set(0);
    filter.ePSTextureFilterMode[0] = 2;
  }
  RendererShadowState &address = currentState();
  if (address.ePSTextureAddressMode[0]) {
    address.uiPSTextureStateDirty.set(0);
    address.ePSTextureAddressMode[0] = 0;
  }
}

// src: PC_PDB_2019 0x1424865c0
void Blit_RAD_3D_image_pow2(BINKTEXTURESET *rad_image) {
  FUN_142486500();
  currentState().setMode(0);
  Texture **texture = rad_image->d3d_textures;
  if (!DAT_146593bf0)
    FUN_142485990();
  FUN_141d10400(&DAT_1461e0900, DAT_146593bf0, 0, 0, DAT_146593bf8);
  unsigned index = 0;
  for (unsigned row = 0; row < rad_image->textures_down; ++row) {
    for (unsigned col = 0; col < rad_image->textures_across; ++col) {
      rad_image->drawTile(texture, index);
    }
    if (rad_image->remnant_width) {
      rad_image->drawTile(texture, index);
    }
  }
  if (rad_image->remnant_height) {
    for (unsigned col = 0; col < rad_image->textures_across; ++col) {
      rad_image->drawTile(texture, index);
    }
    if (rad_image->remnant_width) {
      bindTexture(0, *texture);
      rad_image->drawGeometry(index);
    }
  }
  currentState().setMode(2);
  bindTexture(0, 0);
}
}   // namespace f4m_1424865c0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
