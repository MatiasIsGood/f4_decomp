// src/f4staging/f4blk_140a20000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140a21260
namespace f4m_140a21260 {
extern "C" float __cdecl fmodf(float, float);

namespace Scaleform {
namespace GFx {
class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
};
} // namespace GFx
} // namespace Scaleform

class BSGFxObject : public Scaleform::GFx::Value {
  char handler[24];
};
class BSGFxDisplayObject : public BSGFxObject {
  BSGFxDisplayObject *pParentDisplayObject;
  unsigned __int64 InitialState;

public:
  virtual ~BSGFxDisplayObject() throw();
};
class BSGFxDisplayObjectScopedUpdate {
  __declspec(align(16)) char displayInfo[464];

public:
  BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &) throw();
  ~BSGFxDisplayObjectScopedUpdate() throw();
  void SetVisible(bool) throw();
};
extern void FUN_14210ddb0(BSGFxDisplayObjectScopedUpdate *self,
                          float y) throw();

class BSGFxShaderFXTarget : public BSGFxDisplayObject {
public:
  virtual void Unk08() throw();
  char shaderState[96];
};

extern float DAT_145a60b50;
extern const float DAT_14375fcc0;

__forceinline float WrapValue(float afValue, float afMin, float afMax) throw() {
  if (afMin <= afMax) {
    if (afValue > afMax)
      afValue = fmodf(afValue - afMin, afMax - afMin) + afMin;
    else if (afValue < afMin)
      afValue = fmodf(afValue - afMin, afMax - afMin) + afMax;
  }
  return afValue;
}

__forceinline float Remap(float afValue, float afInMin, float afInMax, float afOutMin,
                   float afOutMax) throw() {
  return (afValue - afInMin) / (afInMax - afInMin) * (afOutMax - afOutMin) +
         afOutMin;
}

class HUDCompassMarkerBase : public BSGFxShaderFXTarget {
public:
  virtual bool ShouldShowMarker() const throw();
  virtual float GetMarkerHeading() const throw();
  virtual bool ClampToCompassEdge() const throw();
  virtual bool HideBeyondCompassEdge() const throw();
  bool bShowHUDWarningColor;

  void UpdateCompassMarkerDisplay(float afCompassRadius,
                                  float afCompassDirection,
                                  float afCompassViewAngle);
};

// src: PC_PDB_2019 0x140a21260
void HUDCompassMarkerBase::UpdateCompassMarkerDisplay(
    float afCompassRadius, float afCompassDirection,
    float afCompassViewAngle) {
  bool bVisible = false;
  float fY = 0.0f;
  if (ShouldShowMarker()) {
    float fAngle = afCompassDirection - GetMarkerHeading();
    fAngle = WrapValue(fAngle, -DAT_145a60b50, DAT_145a60b50);
    float fAbsAngle = fAngle < 0.0f ? -fAngle : fAngle;
    if (fAbsAngle < afCompassViewAngle) {
      fY = Remap(fAngle, -afCompassViewAngle, afCompassViewAngle,
                 afCompassRadius, -afCompassRadius);
      bVisible = true;
    } else if (ClampToCompassEdge()) {
      fY = fAngle > 0.0f ? -afCompassRadius : afCompassRadius;
      bVisible = true;
    } else if (!HideBeyondCompassEdge() &&
               fAbsAngle < afCompassViewAngle * DAT_14375fcc0) {
      fY = Remap(fAngle, -afCompassViewAngle, afCompassViewAngle,
                 afCompassRadius, -afCompassRadius);
      bVisible = true;
    }
  }
  BSGFxDisplayObjectScopedUpdate displayInfo(*this);
  displayInfo.SetVisible(bVisible);
  if (bVisible)
    FUN_14210ddb0(&displayInfo, fY);
}
}   // namespace f4m_140a21260
