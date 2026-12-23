// src/f4staging/f4blk_140bd0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>

// @f4 0x140bd9c40
namespace f4m_140bd9c40 {
class BSFixedString {
public:
  const char *pString;
  BSFixedString(const char *) throw();
  bool operator==(const BSFixedString &arRHS) const throw() { return pString == arRHS.pString; }
};

namespace UserEvents {
const BSFixedString &QClick() throw();
const BSFixedString &QNextTarget() throw();
const BSFixedString &QPrevTarget() throw();
const BSFixedString &QZoomIn() throw();
const BSFixedString &QNextPart() throw();
const BSFixedString &QPrevPart() throw();
const BSFixedString &QPick() throw();
const BSFixedString &QAccept() throw();
const BSFixedString &QActivate() throw();
const BSFixedString &QApplyCritical() throw();
} // namespace UserEvents

extern unsigned DAT_145a66d78;
extern BSFixedString DAT_145a66d70;
extern void FUN_142bcb9e0() throw();
static inline const BSFixedString &QCancel() throw() {
  if (!(DAT_145a66d78 & 1)) {
    DAT_145a66d78 |= 1;
    new (&DAT_145a66d70) BSFixedString("Cancel");
    atexit(FUN_142bcb9e0);
  }
  return DAT_145a66d70;
}

class InputEvent {
public:
  virtual ~InputEvent() throw();
  virtual bool HasIDCode() const throw();
  virtual const BSFixedString &QUserEvent() const throw();
  int eDeviceType;
  int pad0c;
  int eEventType;
  int pad14;
  InputEvent *pNext;
  char pad20[8];
};

class ButtonEvent : public InputEvent {
public:
  BSFixedString strUserEvent;
  int iIDCode;
  int pad34;
  float fValue;
  float fHeldDownSecs;
  bool IsDown() const throw() { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
  bool IsUp() const throw() { return fValue == 0.0f && fHeldDownSecs >= 0.0f; }
};

class VATS {
public:
  void QuitVATSPlayback(bool abForceQuit, bool abFinishCommandPlayback, bool abForceQuitNow) throw();
};
extern VATS *DAT_1458e2a30;

struct CursorState {
  char pad[0x28];
  int iCursorPosY;
};
extern CursorState *DAT_145a67210;
extern unsigned int DAT_146541f6c;

struct MenuStateInfo {
  int eKind;
  char pad[20];
};
extern MenuStateInfo DAT_142d273c0[];

class MenuBase {
public:
  virtual void v0() throw();
  char pad[0xa8];
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser() throw();
  virtual bool ShouldHandleEvent(const InputEvent *apEvent) throw();
  virtual void HandleEvent(const ButtonEvent *apEvent) throw();
  char pad8[0x8];
};

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {};
namespace VATSMenuPrivate {
enum MenuStateIndex { STATE_3 = 3, STATE_4 = 4, STATE_5 = 5 };
class VatsMenuObj : public MenuBase, public BSInputEventUser {
public:
  char pad0c0[0x220 - 0xc0];
  PointerArray TargetsA;
  char pad238[0x1230 - 0x238];
  unsigned int uiHeadingTargetIndex;
  unsigned int uiSelectedPartIndex;
  int eStateIndex;
  char pad123c[0x15cd - 0x123c];
  bool bCancelHeld;

  virtual void HandleEvent(const ButtonEvent *apEvent) throw();
  void CancelTargetSelect() throw();
  void QueueAction() throw();
  void SetMenuState(MenuStateIndex aeState) throw();
  void ExecuteCritical() throw();
  void StartPlayback() throw();
  void CycleBodyPart(bool aDirection) throw();
  void CycleTarget(bool abDirection) throw();

private:
  bool MousePickTarget() throw();
};

// src: PC_PDB_2019 0x140bd9c40
void VatsMenuObj::HandleEvent(const ButtonEvent *apEvent) throw() {
  if (DAT_142d273c0[eStateIndex].eKind == 1)
    return;
  if (!(apEvent->IsDown() || apEvent->IsUp()))
    return;
  const BSFixedString &userEvent = apEvent->QUserEvent();
  bool bDown = apEvent->IsDown();
  if (userEvent == QCancel()) {
    if (bCancelHeld) {
      if (eStateIndex == 5)
        DAT_1458e2a30->QuitVATSPlayback(true, false, false);
      else if ((unsigned)(eStateIndex - 3) <= 1)
        CancelTargetSelect();
    }
    bCancelHeld = bDown;
  } else if (apEvent->IsUp() && userEvent == UserEvents::QClick() && (unsigned)(eStateIndex - 3) <= 1) {
    if (!MousePickTarget()) {
      float fRatio = (float)DAT_145a67210->iCursorPosY / (float)DAT_146541f6c;
      if (fRatio < 0.9f)
        QueueAction();
    }
  } else if (bDown) {
    if (userEvent == UserEvents::QNextTarget() || userEvent == UserEvents::QPrevTarget()) {
      if (uiHeadingTargetIndex != (unsigned)-1)
        CycleTarget(userEvent == UserEvents::QNextTarget());
    } else if (userEvent == UserEvents::QZoomIn()) {
      if (TargetsA.size != 0 && (unsigned)(eStateIndex - 3) <= 1)
        SetMenuState((MenuStateIndex)((eStateIndex == 3) + 3));
    } else if (userEvent == UserEvents::QNextPart() || userEvent == UserEvents::QPrevPart()) {
      CycleBodyPart(userEvent == UserEvents::QNextPart());
    } else if (userEvent == UserEvents::QPick()) {
      if ((unsigned)(eStateIndex - 3) <= 1) {
        QueueAction();
        SetMenuState(STATE_3);
      }
    } else if (userEvent == UserEvents::QAccept() || apEvent->strUserEvent == UserEvents::QActivate()) {
      StartPlayback();
    } else if (userEvent == UserEvents::QApplyCritical()) {
      ExecuteCritical();
    }
  }
}
} // namespace VATSMenuPrivate
}   // namespace f4m_140bd9c40

// @f4 0x140bd9f90
namespace f4m_140bd9f90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
    uint8_t pad8[0x1c];
    int m24; // +0x24
    uint8_t pad28[0x10];
    float m38; // +0x38
    float m3c; // +0x3c
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x1470];
    unsigned char m1470; // +0x1470
    uint8_t pad1471[0xf];
    unsigned char m1480; // +0x1480
    uint8_t pad1481[0x7];
    float m1488; // +0x1488
    uint8_t pad148c[0x90];
    unsigned char m151c; // +0x151c
};

extern float DAT_143782e08;
extern int DAT_145a591e8;
extern int DAT_145a68ff8;
extern void* DAT_145a591e0;
extern void* DAT_145a68ff0;
void* FUN_140be7680(void*, float, float);
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142bc3aa0();
void FUN_142bd12c0();

void FUN_140bd9f90(Object3* apArg1, Object* apArg2)
{
    if ((DAT_145a68ff8 & 1) == 0)
    {
        DAT_145a68ff8 = DAT_145a68ff8 | 1;
        FUN_141b41d40(&DAT_145a68ff0, "ChangePart");
        FUN_142936bcc(FUN_142bd12c0);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 == (void*)DAT_145a68ff0)
    {
        FUN_140be7680(&apArg1->m1470, apArg2->m38, apArg2->m3c);
        apArg2->m24 = 2;
        return;
    }
    if ((DAT_145a591e8 & 1) == 0)
    {
        DAT_145a591e8 = DAT_145a591e8 | 1;
        FUN_141b41d40(&DAT_145a591e0, "Look");
        FUN_142936bcc(FUN_142bc3aa0);
    }
    Object2* result7 = (Object2*)apArg2->vf2();
    if ((void*)result7->m0 == (void*)DAT_145a591e0)
    {
        FUN_140be7680(&apArg1->m1480, apArg2->m38, apArg2->m3c);
        apArg1->m151c = (DAT_143782e08 <= apArg1->m1488);
        apArg2->m24 = 1;
    }
}
}   // namespace f4m_140bd9f90
