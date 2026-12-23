// src/f4staging/f4blk_140bc0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bc0bf0
namespace f4m_140bc0bf0 {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
class Movie;
bool FUN_1420b1d20(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, unsigned __int64 argCount,
                   bool isDisplayObject) throw();
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data) throw();
bool FUN_1420c74f0(ObjectInterface *self, void *data, unsigned int idx, int count) throw();

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    bool BValue;
    void *pData;
  };

  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  ~Value() throw() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<unsigned int>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  __forceinline void SetBoolean(bool b) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              unsigned __int64 argCount) {
    return FUN_1420b1d20(pObjectInterface, mValue.pData, result, name, args,
                         argCount, IsDisplayObject());
  }
  bool RemoveElements(unsigned int idx, int count) {
    return FUN_1420c74f0(pObjectInterface, mValue.pData, idx, count);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};

template <class T> class Ptr {
public:
  T *pObject;
  operator T *() const { return pObject; }
  T &operator*() const { return *pObject; }
};
} // namespace GFx
} // namespace Scaleform

class BSFixedString {
public:
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
  const char *pString;
};

class InputEvent {
public:
  void *vtable;
  int eDeviceType;
  int pad0c;
  int eEventType;
  int pad14;
  InputEvent *pNext;
};

class ButtonEvent : public InputEvent {
public:
  unsigned char idData[0x30 - 0x20];
  int iIDCode;
  int pad34;
  float fValue;
  float fHeldDownSecs;
};

class BSInputDeviceManager;
class ControlMap;
extern bool FUN_141b2bf40(BSInputDeviceManager const *self) throw();
extern bool FUN_141b27d50(ControlMap *self, BSFixedString const &aEventID, int aeDevice, int aiButtonID) throw();

class ControlsRemappedEvent {
public:
  ControlsRemappedEvent(bool abValue) : bValue(abValue), bEngaged(true) {}
  ~ControlsRemappedEvent() throw() { bEngaged = false; }
  bool bValue;
  bool bEngaged;
};

class BSTEventSource_ControlsRemappedEvent;
extern void FUN_140bc08f0(BSTEventSource_ControlsRemappedEvent *self, ControlsRemappedEvent const &arEvent) throw();

extern BSInputDeviceManager *DAT_145a5f668;
extern ControlMap *DAT_1459da210;
extern char *DAT_1458cec18;
extern char *DAT_145a65870;
extern char DAT_145a65960[];
extern char *FUN_140a8c400(void *self, void *apKillSDMEventSource) throw();

__forceinline BSTEventSource_ControlsRemappedEvent *GetControlsRemappedEventSource() {
  if (!DAT_145a65870)
    DAT_145a65870 = FUN_140a8c400(DAT_145a65960, DAT_1458cec18 + 16);
  return (BSTEventSource_ControlsRemappedEvent *)(DAT_145a65870 + 16);
}

namespace nsStartMenu_InputMapping {
void DoSendInputMappings(Scaleform::GFx::Movie &arMovie, Scaleform::GFx::Value &arEntryList) throw();

class BSInputEventReceiver {
public:
  virtual void PerformInputProcessing(const InputEvent *apQueueHead);
  unsigned int uiCurrInputTimeCount;
};

class RemapHandler : public BSInputEventReceiver {
public:
  Scaleform::GFx::Ptr<Scaleform::GFx::Movie> spMoviePtr;
  const char *strRemapEventName;
  Scaleform::GFx::Value EntryList;
  Scaleform::GFx::Value MenuObj;

  virtual void PerformInputProcessing(const InputEvent *apQueueHead);
  void StopRemapMode() throw();
};

// src: PC_PDB_2019 0x140bc0bf0
void RemapHandler::PerformInputProcessing(const InputEvent *apQueueHead) {
  const InputEvent *pEvent = apQueueHead;
  while (spMoviePtr && pEvent) {
    if (pEvent->eEventType == 0) {
      const ButtonEvent *pButton = static_cast<const ButtonEvent *>(pEvent);
      if (((FUN_141b2bf40(DAT_145a5f668) && pButton->eDeviceType == 2) ||
           (!FUN_141b2bf40(DAT_145a5f668) && (unsigned int)pButton->eDeviceType <= 1)) &&
          pButton->fValue == 0.0f && pButton->fHeldDownSecs >= 0.0f) {
        BSFixedString remapEventName(strRemapEventName);
        bool bRemapped = false;
        if (FUN_141b27d50(DAT_1459da210, remapEventName, pButton->eDeviceType, pButton->iIDCode)) {
          bRemapped = true;
          EntryList.RemoveElements(0, -1);
          DoSendInputMappings(*spMoviePtr, EntryList);
          FUN_140bc08f0(GetControlsRemappedEventSource(), ControlsRemappedEvent(true));
        }
        Scaleform::GFx::Value successParam(bRemapped);
        MenuObj.Invoke("onFinishRemapMode", 0, &successParam, 1);
        StopRemapMode();
      }
    }
    pEvent = pEvent->pNext;
  }
}
} // namespace nsStartMenu_InputMapping
}   // namespace f4m_140bc0bf0
