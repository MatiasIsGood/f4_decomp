// src/f4staging/f4blk_140310000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140311570
namespace f4m_140311570 {
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct ScopedMemoryContext {
  unsigned previous;
  explicit ScopedMemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
};

class NiAVObject;
class NiTexture;

struct Slot {
  void *p;
  unsigned __int64 n;
  Slot() : p(0), n(3) {}
};

struct Scale3 {
  float x, y, z;
  Scale3() : x(1.0f), y(1.0f), z(1.0f) {}
};

class BSEffectShaderData {
public:
  long uiRefCount;
  void *p08, *p10, *p18;
  Slot slot;
  void *p30, *p38, *p40;
  unsigned u48;
  Scale3 fillScale;
  float f58, f5c;
  Scale3 rimScale;
  float f6c;
  unsigned u70, u74, u78, u7c, u80;

  BSEffectShaderData()
      : uiRefCount(0), p08(0), p10(0), p18(0), p30(0), p38(0), p40(0), u48(0),
        f58(0.0f), f5c(0.0f), f6c(0.0f), u70(6), u74(7), u78(1), u7c(0), u80(0) {}
  static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
};

class TESEffectShader {
public:
  BSEffectShaderData *CreateEffectShaderData(NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex);
  void ResetEffectShaderData(BSEffectShaderData &arData, NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex);
};

// src: PC_PDB_2019 0x140311570
BSEffectShaderData *TESEffectShader::CreateEffectShaderData(NiAVObject *apObject, NiTexture *apTex, NiTexture *apBlockOutTex, NiTexture *apPaletteTex) {
  ScopedMemoryContext scope(0x5c);
  BSEffectShaderData *pData = new BSEffectShaderData();
  pData->IncRefCount();
  ResetEffectShaderData(*pData, apObject, apTex, apBlockOutTex, apPaletteTex);
  return pData;
}
}   // namespace f4m_140311570
