// src/f4staging/f4blk_142860000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <string.h>

// @f4 0x14286dc90
namespace f4m_14286dc90 {
class BSIStream;
extern SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &);
}

extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *);

public:
  void *Allocate(unsigned __int64, unsigned, bool);
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};

class BSComputeShader {
public:
  BSComputeShader(const char *);
  unsigned int LoadTechniquesFromStream(BSIStream *);
  static void *operator new(unsigned __int64 size) {
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
  }
  static void operator delete(void *) {}
  char data[0x50];
};

namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
  StructuredBuffer *CreateStructuredBuffer(unsigned int, unsigned int, bool,
                                           bool, const void *, bool, bool);
};
} // namespace BSGraphics

extern BSGraphics::Renderer DAT_1461e0900;
extern unsigned int DAT_14384fd50;
extern unsigned int DAT_14384fd54;
extern float DAT_143850cb8;
extern float DAT_143850cbc;
extern unsigned int DAT_146732698;
extern unsigned int DAT_14673269c;
extern unsigned int DAT_146732690;
extern BSComputeShader *DAT_146723c28;
extern BSGraphics::StructuredBuffer *DAT_146723c00;
extern BSGraphics::StructuredBuffer *DAT_146723c08;
extern BSGraphics::StructuredBuffer *DAT_146723c10;
extern BSGraphics::StructuredBuffer *DAT_146723c18;
extern void *DAT_146723c20;
extern char DAT_146723c30[60000];

namespace BSDFTiledLighting {
void InitSDM(BSIStream *apStream);
}

// src: PC_PDB_2019 0x14286dc90
void BSDFTiledLighting::InitSDM(BSIStream *apStream) {
  unsigned int uiWidth = (unsigned int)(DAT_14384fd50 * DAT_143850cb8);
  unsigned int uiHeight = (unsigned int)(DAT_14384fd54 * DAT_143850cbc);
  if (bComputeShaderDeferredTiledLighting.uValue.b) {
    bComputeShaderDeferredTiledLighting.uValue.b = true;
    SettingHandlerMap::SettingUpdated(bComputeShaderDeferredTiledLighting);
    DAT_146732698 = (uiWidth + 7) >> 3;
    DAT_14673269c = (uiHeight + 7) >> 3;
  }
  DAT_146723c28 = new BSComputeShader("DFTiledLighting");
  DAT_146723c28->LoadTechniquesFromStream(apStream);
  if (bComputeShaderDeferredTiledLighting.uValue.b) {
    unsigned int uiTileCount = DAT_146732698 * DAT_14673269c;
    DAT_146723c00 = DAT_1461e0900.CreateStructuredBuffer(0x30, 625, false, false, 0, false, true);
    DAT_146723c08 = DAT_1461e0900.CreateStructuredBuffer(0x30, 625, false, false, 0, false, true);
    DAT_146723c10 = DAT_1461e0900.CreateStructuredBuffer(0x200, uiTileCount, true, false, 0, false, false);
    DAT_146723c18 = DAT_1461e0900.CreateStructuredBuffer(8, uiTileCount, true, false, 0, false, false);
    DAT_146723c20 = 0;
    memset(DAT_146723c30, 0, sizeof(DAT_146723c30));
    DAT_146732690 = 0;
  }
}
}   // namespace f4m_14286dc90
