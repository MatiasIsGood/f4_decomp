// src/f4staging/f4blk_141290000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141297940
namespace f4m_141297940 {
class NiPoint2 {
public:
  float x, y;
};

class ThumbstickEvent {
public:
  virtual ~ThumbstickEvent();
  char inputData[0x1c];
  int handled;
  char userEvent[8];
  int idCode;
  bool disabled;
  float xValue;
  float yValue;
};

extern float DAT_143808390;
extern float DAT_1438082b8;
extern float DAT_1438082e8;

class IMenu {
public:
  virtual ~IMenu();
  void *menuData;
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  virtual void HandleEvent(const ThumbstickEvent *apEvent);
  bool inputEventHandlingEnabled;
};

class LoadingMenu : public IMenu, public BSInputEventUser {
public:
  char menuState[0x1a8 - 0x20];
  float fFrameTimeDelta;
  char viewState[0x210 - 0x1ac];
  unsigned __int64 LastAdvanceMovieTime;
  unsigned __int64 LastUserInteractTime;
  char modelState[0x274 - 0x220];
  bool AllowRotation;
  bool AutoRotate;
  bool AutoRotateInvert;
  bool HoloMode;
  bool bLoadScreenShown;
  bool LeftStickReady;
  bool RightStickReady;
  bool LeftStickWasPreviouslyActive;
  bool RightStickWasPreviouslyActive;

  virtual void HandleEvent(const ThumbstickEvent *apEvent);

protected:
  void RotateModel(float afDelta);
  void AdjustPan(const NiPoint2 &arDelta);
};

// src: PC_PDB_2019 0x141297940
void LoadingMenu::HandleEvent(const ThumbstickEvent *apEvent) {
  if (apEvent->idCode == 12 && AllowRotation) {
    if (!RightStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        RightStickReady = true;
      else
        RightStickWasPreviouslyActive = true;
      return;
    }
    float fX = apEvent->xValue;
    if (fabsf(fX) <= DAT_143808390)
      return;
    float fDelta = fX * fFrameTimeDelta * DAT_1438082b8;
    LastUserInteractTime = LastAdvanceMovieTime;
    RotateModel(-fDelta);
  } else if (apEvent->idCode == 11) {
    if (!LeftStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        LeftStickReady = true;
      else
        LeftStickWasPreviouslyActive = true;
      return;
    }
    float fX = fabsf(apEvent->xValue) >= DAT_143808390 ? apEvent->xValue : 0.0f;
    float fY = fabsf(apEvent->yValue) < DAT_143808390 ? 0.0f : apEvent->yValue;
    NiPoint2 delta;
    delta.x = fFrameTimeDelta * fX * DAT_1438082e8;
    delta.y = fFrameTimeDelta * fY * DAT_1438082e8;
    AdjustPan(delta);
    LastUserInteractTime = LastAdvanceMovieTime;
  } else {
    return;
  }
  const_cast<ThumbstickEvent *>(apEvent)->handled = 2;
  AutoRotate = false;
}
}   // namespace f4m_141297940
