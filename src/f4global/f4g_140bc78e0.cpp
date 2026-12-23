#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "BSScaleformExternalTexture.h"
#include "BSTArray_inst.h"
#include "Scaleform_GFx_Value.h"
#include "TESObjectREFR.h"
#include <stdlib.h>

template <class T> class NiPointer;
template <> class NiPointer<TESObjectREFR> {
public:
  TESObjectREFR *m_pObject;
  TESObjectREFR *get() const { return m_pObject; }
  operator bool() const { return m_pObject != 0; }
};
class TESBoundObject : public TESForm {};
class TESFurniture : public TESBoundObject {};
class BGSTerminal : public TESFurniture {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

class BGSNote : public TESForm {
public:
  char noteComponents[0xf0 - sizeof(TESForm)];
  BSFixedString ProgramFile;
  unsigned __int64 uiNoteFormID;
  enum NoteType : char { Sound = 1, Program = 2, Terminal = 3 };
  NoteType cType;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xa40 - sizeof(Actor)];
  BGSNote *pCurrHolotape;
};
class TerminalRunResultsCallback {
public:
  char eventCallback[16];
  unsigned uiMode;
  unsigned __int64 uiTimeout;
};
class GameMenuBase {
public:
  virtual ~GameMenuBase();
  char menuState[0xe0 - sizeof(void *)];
};
class NiAVObject;
class TerminalMenu : public GameMenuBase {
public:
  enum Mode { Hacking = 1, Login = 2, Browse = 3, PlayHolotape = 6 };
  Scaleform::GFx::Value gfxMenuElements[6];
  struct ListItem;
  BSTArray<ListItem, BSTArrayHeapAllocator> MenuItemList;
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> CulledObjectsA;
  BSTArray<BGSTerminal *, BSTArrayHeapAllocator> HistoryA;
  char LastSelectionMap[48];
  // The event callback is a single pointer and its timeout identifies the concrete callback type.
  TerminalRunResultsCallback *spTerminalRunResultsCallback;
  BSScaleformExternalTexture DisplayImage;
  char hCharScrollLoop[8];
  Mode eMode;
  unsigned __int64 uiSoundMark, uiResponseTextTimeout, uiLoginTextTimeout;
  bool bAutoEjectHolotapeOnExit, CancelPressRegistered, AutoLoadHolotape;
  virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
};
class BGSListForm;
class BGSLocalizedString;
class TESContainer;

extern void FUN_1412be320(char const *apSoundNameA);
extern void FUN_140bcce20(unsigned __int64 auiTime);
extern bool FUN_140bca390(TerminalMenu *self);
extern void FUN_140bca1e0(TerminalMenu *self, char const *apText, unsigned int auiHowLongMS);
extern void FUN_140bc87c0(TerminalMenu *self, TerminalMenu::Mode aeNewMode);
extern BGSNote *FUN_140bcb820(RefHandle &arhHolotapeOriginalRef, unsigned int &aruiCurrentHolotapeBaseID,
                              unsigned short &arusCurrentHolotapeRefID);
extern BGSTerminal *FUN_14056eb10(BGSNote const *self);
extern BGSTerminal *FUN_140bcb530();
extern int FUN_1404b07c0(BGSListForm const *self, TESForm const *apForm);
extern void FUN_1401e14d0(int aeType, BSFixedString const &astrID, char const *apDisplayName, int aiValue,
                          bool abShowIfZero);
extern void FUN_1401e13e0(BSFixedString const &astrID);
extern BSFixedString const &FUN_14056ea90(BGSNote const *self);
extern char const *FUN_140053f30(char const *apString1, char const *apString2);
extern void FUN_140b83210(BSFixedString const &astrHolotapePath);
extern void FUN_140eb9a30(PlayerCharacter *self, BGSNote *apHolotape);
extern void FUN_1401b2e60(BGSLocalizedString *self, char const *apData);
extern void FUN_140bd3170(TerminalRunResultsCallback *self);
extern bool FUN_140eb99d0(PlayerCharacter const *self, BGSNote *apHolotape);
extern bool FUN_1401b3030(BGSLocalizedString const *self, char const *apOtherString);
extern void FUN_140bc9aa0(TerminalMenu *self);
extern TESContainer *FUN_140315260(const TESFurniture *self);
extern bool FUN_140bd26f0();
extern void FUN_14204f6a0(BSFixedString const &arMenuName, int aeType, BSFixedString const &arFixedString);
extern void FUN_141b41d40(BSFixedString *, const char *);
extern unsigned __int64 DAT_145b5b6d8;
extern const char *DAT_143731bb8, *DAT_143731b70, *DAT_143731b58;
extern BGSTerminal *DAT_145a68c38, *DAT_145a68d48;
extern BGSListForm *DAT_1459da5f0;
extern BSFixedString DAT_1458df480, DAT_145a68f68, DAT_145a68f78;
extern BGSLocalizedString DAT_145a68e18;
extern PlayerCharacter *DAT_145aa4388;
extern NiPointer<TESObjectREFR> DAT_145a68e40;
extern bool DAT_145a68d45;
extern unsigned DAT_145a68f70;
extern void FUN_142bd11b0(), FUN_142bd11a0();
// The tail call forwards the entire 64-bit timestamp, although the base method declares a 32-bit time.
extern void FUN_14210eed0(GameMenuBase *, float, unsigned __int64);

static __forceinline BGSNote *currentHolotape() {
  RefHandle handle;
  unsigned baseID;
  unsigned short refID;
  return FUN_140bcb820(handle, baseID, refID);
}

static __forceinline BGSTerminal *GetBaseObject(const TESObjectREFR *ref) {
  return static_cast<BGSTerminal *>(ref->data.pObjectReference);
}

static __forceinline BGSTerminal *topLevel() {
  BGSTerminal *top = 0;
  if (DAT_145a68e40)
    top = GetBaseObject(DAT_145a68e40.get());
  else if (DAT_145a68d48)
    top = DAT_145a68d48;
  else if (BGSNote *tape = DAT_145aa4388->pCurrHolotape)
    top = FUN_14056eb10(tape);
  return top;
}

// src: PC_PDB_2019 0x140bc78e0
void TerminalMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime) {
  if (uiSoundMark && DAT_145b5b6d8 > uiSoundMark) {
    FUN_1412be320("UITerminalHardDriveA");
    FUN_1412be320("UITerminalHardDriveB");
    uiSoundMark = 0;
  }
  if (eMode == Hacking)
    FUN_140bcce20(auiTime);
  else if (eMode == Login) {
    if (!uiResponseTextTimeout && !FUN_140bca390(this)) {
      if (uiLoginTextTimeout && DAT_145b5b6d8 > uiLoginTextTimeout) {
        FUN_140bca1e0(this, DAT_143731bb8, 5000);
        uiLoginTextTimeout = DAT_145b5b6d8 + 2000;
      } else if (!uiLoginTextTimeout)
        uiLoginTextTimeout = DAT_145b5b6d8 + 100;
    } else if (uiLoginTextTimeout && DAT_145b5b6d8 > uiLoginTextTimeout)
      FUN_140bc87c0(this, Browse);
  } else if (uiResponseTextTimeout && DAT_145b5b6d8 >= uiResponseTextTimeout &&
             (AutoLoadHolotape || !FUN_140bca390(this))) {
    FUN_140bca1e0(this, 0, 5000);
    if (eMode == PlayHolotape) {
      BGSNote *note = currentHolotape();
      if (note)
        switch (note->cType) {
        case BGSNote::Sound:
          FUN_140eb9a30(DAT_145aa4388, note);
          FUN_1401b2e60(&DAT_145a68e18, DAT_143731b70);
          FUN_140bc87c0(this, Browse);
          break;
        case BGSNote::Program: {
          if (DAT_1459da5f0 && FUN_1404b07c0(DAT_1459da5f0, note) >= 0) {
            FUN_1401e14d0(7, DAT_1458df480, DAT_1458df480.QString(), 1, true);
            FUN_1401e13e0(DAT_1458df480);
          }
          const BSFixedString &program = FUN_14056ea90(note);
          if (program.pData != BSFixedString::QEmptyString().pData &&
              FUN_140053f30(program.QString(), ".swf")) {
            FUN_140b83210(program);
            DAT_145a68c38 = FUN_140bcb530();
          }
          break;
        }
        case BGSNote::Terminal:
          DAT_145a68c38 = FUN_14056eb10(note);
          if (!DAT_145a68c38)
            DAT_145a68c38 = FUN_140bcb530();
          FUN_140bc87c0(this, Browse);
        }
    }
  }
  if (spTerminalRunResultsCallback->uiTimeout && DAT_145b5b6d8 >= spTerminalRunResultsCallback->uiTimeout)
    FUN_140bd3170(spTerminalRunResultsCallback);
  if (eMode == Browse && DAT_145a68c38 == topLevel()) {
    BGSNote *note = currentHolotape();
    if (note && !FUN_140eb99d0(DAT_145aa4388, note) && FUN_1401b3030(&DAT_145a68e18, DAT_143731b70)) {
      FUN_1401b2e60(&DAT_145a68e18, DAT_143731b58);
      FUN_140bc9aa0(this);
    }
  }
  bool showButton = DAT_145a68e40 && FUN_140315260(GetBaseObject(DAT_145a68e40.get())) && eMode == Browse &&
                    FUN_140bd26f0() && !FUN_140bca390(this);
  if (showButton ^ DAT_145a68d45) {
    if (!(DAT_145a68f70 & 1)) {
      DAT_145a68f70 |= 1;
      FUN_141b41d40(&DAT_145a68f68, "TerminalMenuButtons");
      atexit(FUN_142bd11b0);
    }
    if (!(DAT_145a68f70 & 2)) {
      DAT_145a68f70 |= 2;
      FUN_141b41d40(&DAT_145a68f78, "ToggleHolotapeButtonState");
      atexit(FUN_142bd11a0);
    }
    FUN_14204f6a0(DAT_145a68f68, 6, DAT_145a68f78);
  }
  FUN_14210eed0(this, afTimeDelta, auiTime);
}
