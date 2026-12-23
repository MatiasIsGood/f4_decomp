// src/f4staging/f4blk_142870000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14287c400
namespace f4m_14287c400 {
struct BSGeometry;
struct BSShaderAccumulator;
struct BSSkyShader;
struct BSSkyShaderProperty;
struct NiTexture;
struct BSLight;

struct BSRenderPass {
  char passData[0x4c];
  unsigned char group;
};

extern BSSkyShader *DAT_1467329c0;
extern NiTexture *DAT_146541fe0;

struct RenderPassArray {
  BSRenderPass *head;
  void FUN_1427bba60();
  BSRenderPass *FUN_1427bbb70(BSSkyShader *, BSSkyShaderProperty *,
                              BSGeometry *, unsigned technique,
                              unsigned char lightCount = 0, BSLight *first = 0,
                              BSLight *second = 0, BSLight *third = 0,
                              BSLight *fourth = 0);
};

struct BSSkyShaderProperty {
  char shadeProperty[0x28];
  float alpha;
  int lastRenderPassState;
  unsigned __int64 flags;
  RenderPassArray renderPasses;
  char materialState[0x40];
  NiTexture *baseTexture;
  NiTexture *blendTexture;
  char skyState[0x10];
  float blend;
  unsigned short textureFlags;
  bool useDefaultTexture;
  unsigned char textureIndex;
  int skyObject;
  RenderPassArray *GetRenderPasses(BSGeometry *, unsigned,
                                   BSShaderAccumulator *);
};

// src: Sky shader property vtable and shader property render-pass interface.
RenderPassArray *BSSkyShaderProperty::GetRenderPasses(BSGeometry *geometry,
                                                      unsigned renderMode,
                                                      BSShaderAccumulator *) {
  RenderPassArray *result = 0;
  if (lastRenderPassState == 0x7fffffff) {
    renderPasses.FUN_1427bba60();
    BSRenderPass *pass;
    switch (skyObject) {
    case 1:
      pass = renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 8);
      pass->group = 23;
      break;
    case 3:
      if (blend > 0.0f) {
        useDefaultTexture = baseTexture == DAT_146541fe0;
        if (!useDefaultTexture && blendTexture != DAT_146541fe0)
          pass = renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 6);
        else
          pass = renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 7);
      } else {
        pass = renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 5);
      }
      pass->group = 19;
      break;
    case 5:
      renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 3);
      break;
    case 7:
      renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 2);
      break;
    default: {
      const bool usesSharedTechnique = skyObject == 2 || skyObject == 4;
      if (usesSharedTechnique) {
        renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 1);
      } else {
        renderPasses.FUN_1427bbb70(DAT_1467329c0, this, geometry, 4);
      }
      break;
    }
    }
    lastRenderPassState = 1;
  }
  if (renderMode < 13 || renderMode > 17)
    result = &renderPasses;
  return result;
}
}   // namespace f4m_14287c400
