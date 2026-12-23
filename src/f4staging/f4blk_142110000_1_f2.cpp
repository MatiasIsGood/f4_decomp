// src/f4staging/f4blk_142110000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>

// @f4 0x142111210
namespace f4m_142111210 {
namespace Scaleform {
template <class T> struct Rect {
  T Left, Top, Right, Bottom;
};
namespace GFx {
struct Viewport {
  int BufferWidth, BufferHeight;
  int Left, Top, Width, Height;
  int ScissorLeft, ScissorTop, ScissorWidth, ScissorHeight;
  unsigned Flags;
  float Scale, AspectRatio;
  Viewport(int bw, int bh, int left, int top, int w, int h)
      : BufferWidth(bw), BufferHeight(bh), Left(left), Top(top), Width(w),
        Height(h) {
    // Q14: assignment order chosen to match the game's store order
    Flags = 0;
    ScissorHeight = 0;
    ScissorWidth = 0;
    ScissorTop = 0;
    ScissorLeft = 0;
    AspectRatio = 1.0f;
    Scale = 1.0f;
  }
};
class Movie {
public:
  virtual void Slot00();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Slot09();
  virtual void Slot10();
  virtual void Slot11();
  virtual void SetViewport(const Viewport &viewDesc);
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void SetSafeRect(const Rect<float> &rect);
};
} // namespace GFx
} // namespace Scaleform

struct NiRect {
  float left, right, top, bottom;
};

extern unsigned DAT_146541f68, DAT_146541f6c;
extern unsigned char DAT_146541f91;
extern NiRect DAT_1438c50f8;
extern SettingT<INISettingCollection> DAT_143866bd8, DAT_143866bf0, DAT_143866c08,
    DAT_143866c20, DAT_143866c38, DAT_143866c50;

static const float fTolerance = 0.0001f;
static __forceinline float SafeZone(float fAspect,
                                    const SettingT<INISettingCollection> &narrow,
                                    const SettingT<INISettingCollection> &wide,
                                    const SettingT<INISettingCollection> &ratio16x10) {
  if (fAspect > 1.3333334f) {
    if (fTolerance >= fabsf(1.6f - fAspect))
      return ratio16x10.uValue.f;
    return wide.uValue.f;
  }
  return narrow.uValue.f;
}

class BSScaleformManager {
public:
  void InitMovieViewport(Scaleform::GFx::Movie &arMovie, float afDynamicWidthRatio,
                         float afDynamicHeightRatio);
};

// src: PC_PDB_2019 0x142111210
void BSScaleformManager::InitMovieViewport(Scaleform::GFx::Movie &arMovie,
                                           float afDynamicWidthRatio,
                                           float afDynamicHeightRatio) {
  unsigned uiHeight = DAT_146541f6c;
  float fWidth = (float)DAT_146541f68;
  int iWidth = (int)(fWidth * afDynamicWidthRatio);
  float fHeight = (float)uiHeight;
  int iHeight = (int)(fHeight * afDynamicHeightRatio);
  unsigned uiTop = 0;
  if (DAT_146541f91) {
    iHeight = (int)((DAT_1438c50f8.top - DAT_1438c50f8.bottom) * (float)iHeight);
    uiTop = (uiHeight - iHeight) >> 1;
  }
  float fRight = (float)iWidth;
  float fBottom = (float)iHeight;
  float fAspect = fWidth / fHeight;
  float fLeft = SafeZone(fAspect, DAT_143866bd8, DAT_143866c08, DAT_143866c38);
  float fTop = SafeZone(fAspect, DAT_143866bf0, DAT_143866c20, DAT_143866c50);
  Scaleform::Rect<float> safeRect = {fLeft, fTop, fRight - fLeft,
                                     fBottom - fTop};
  arMovie.SetSafeRect(safeRect);
  Scaleform::GFx::Viewport viewDesc(iWidth, iHeight, 0, uiTop, iWidth, iHeight);
  arMovie.SetViewport(viewDesc);
}
}   // namespace f4m_142111210
