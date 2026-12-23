// src/f4staging/f4blk_140bc0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include <string.h>

// @f4 0x140bcd3f0
namespace f4m_140bcd3f0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs,
                    unsigned __int64 nargs, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    enum ValueType {
        VT_Undefined = 0,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };
    union ValueUnion {
        double NValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    void SetNumber(double num) { Type = VT_Number; mValue.NValue = num; }
    void SetString(const char* str) { Type = VT_String; mValue.pString = str; }
    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs,
                                        (Type & VTC_TypeMask) == VT_DisplayObject);
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

extern Scaleform::GFx::Value DAT_145a68e60;

namespace HackingGame {
void SetHighlight(int auiIndexMain, char const* apSelectionMain, int auiIndexRunover, char const* apSelectionRunover);
}

// src: PC_PDB_2019 0x140bcd3f0
void HackingGame::SetHighlight(int auiIndexMain, char const* apSelectionMain, int auiIndexRunover, char const* apSelectionRunover)
{
    Scaleform::GFx::Value params[4];
    params[0].SetNumber(auiIndexMain);
    params[1].SetString(apSelectionMain);
    params[2].SetNumber(auiIndexRunover);
    params[3].SetString(apSelectionRunover);
    DAT_145a68e60.Invoke("ShowHackingHighlight", 0, params, 4);
}
}   // namespace f4m_140bcd3f0

// @f4 0x140bcd500
namespace f4m_140bcd500 {
class TESObjectWEAP;

template <int A, int B> class BSUntypedPointerHandle {
public:
  uint32_t uiHandle;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle() { this->uiHandle = 0; }
  BSPointerHandle(const BSPointerHandle &o) { this->uiHandle = o.uiHandle; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR {
public:
  ObjectRefHandle GetHandle();
};
extern void FUN_14047ffe0(TESObjectREFR *self);

class Actor {
public:
  void RewardExperience(float afAmount, bool abDirect, TESObjectREFR *apActionTarget, TESObjectWEAP *apKillWeapon);
};
class PlayerCharacter;
extern PlayerCharacter *DAT_145aa4388;
class PlayerCharacter : public Actor {
public:
  static PlayerCharacter *GetSingleton() { return DAT_145aa4388; }
  void LockOutOfTerminal(ObjectRefHandle ahTerminal);
};

enum LOCK_LEVEL { LOCK_LEVEL_VERY_EASY = 0, LOCK_LEVEL_EASY = 1, LOCK_LEVEL_AVERAGE = 2, LOCK_LEVEL_HARD = 3 };
enum DifficultyLevel { DIFFICULTY_VERY_EASY = 0, DIFFICULTY_EASY = 1, DIFFICULTY_NORMAL = 2, DIFFICULTY_HARD = 3, DIFFICULTY_VERY_HARD = 4 };

class BGSTerminal {
public:
  LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR *apRef);
};

namespace GamePlayFormulas {
enum ExperienceActivity { EXPERIENCE_HACK_COMPUTER = 1 };
float GetExperienceReward(ExperienceActivity aeActivity, DifficultyLevel aeDifficulty, float afXPBase);
}
namespace UIUtils {
void PlayMenuSound(const char *apSoundNameA);
}
namespace TerminalHacked {
void NotifyOfTerminalHacked(ObjectRefHandle ahTerminal);
}
namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax);
}

class TerminalMenu {
public:
  enum Mode { MODE_HACKING_SUCCESS = 3 };
  void SetResponseText(const char *apText, unsigned int auiHowLongMS);
  void PushResponseLog(const char *apText, bool abPushResponseText);
  void SetMode(Mode aeNewMode);
  void SetDisplayText(const char *apText);
};

class BSFixedString {
public:
  const char *pData;
  BSFixedString(const char *);
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  const char *pData;
  const char *QString() const;
};
class TutorialEvent {
public:
  BSFixedString name;
  void *data;
  TutorialEvent(const BSFixedString &n) : name(n), data(0) {}
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};
struct ScriptEventSourceHolder {
  char sources[0x120];
  BSTEventSource<TutorialEvent> tutorial;
};
extern ScriptEventSourceHolder *DAT_1458d0898;

class BGSStoryEventManager;
extern BGSStoryEventManager &FUN_14038ad70();
extern unsigned int FUN_1407ed840(BGSStoryEventManager *self, unsigned int auiIndex, const void *apEvent);
struct BGSHackTerminal;
extern void FUN_1407e7f80(BGSHackTerminal *self, TESObjectREFR *apTerminal, unsigned int auiSuccess);
struct BGSHackTerminal {
  uint32_t hTerminal;
  unsigned int uiSuccess;
  BGSHackTerminal(TESObjectREFR *apTerminal, unsigned int auiSuccess) { FUN_1407e7f80(this, apTerminal, auiSuccess); }
};
extern unsigned int DAT_14374ab64;

extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...);
extern void FUN_1420b9c80(void *self, void *val, void *pobj);
extern bool FUN_1420b1d20(void *self, void *pdata, void *presult, const char *name, void *pargs,
                          unsigned __int64 nargs, bool isdobj);

class Value {
public:
  enum ValueType { VT_Undefined = 0, VT_Boolean = 2, VT_DisplayObject = 10, VTC_ManagedBit = 0x40, VTC_TypeMask = 0x8f };
  union ValueUnion {
    bool BValue;
    void *pData;
  };
  void *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
  Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }
  bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
  bool Invoke(const char *name, const Value *args, unsigned __int64 n) {
    return FUN_1420b1d20(pObjectInterface, mValue.pData, 0, name, const_cast<Value *>(args), n, IsDisplayObject());
  }
};

struct BSString {
  char *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  unsigned int QLength() const {
    return static_cast<unsigned int>(sLen == 0xffff ? strlen(pString) : sLen);
  }
  const char *c_str() const { return pString ? pString : ""; }
};

extern const void *DAT_142c4a948[];
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  __forceinline void Add(const T &arItem) {
    struct AllocatorFunctor {
      const void *const *table;
      BSTArrayHeapAllocator *allocator;
    } functor = {DAT_142c4a948, this};
    unsigned int index =
        AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, sizeof(T));
    if (index != ~0u)
      new (&static_cast<T *>(data)[index]) T(arItem);
  }
};

namespace HackingGame {
struct GameWord {
  BSFixedStringCS Text;
  unsigned int uiPosition;
  bool bRemoved;
};
void SetHighlight(int auiIndexMain, const char *apSelectionMain, int auiIndexRunover, const char *apSelectionRunover);
unsigned int CommonPositions(const char *apString1, const char *apString2);
inline unsigned int GetColNum(unsigned int auiIndex) {
  return auiIndex < 384 ? static_cast<unsigned int>(static_cast<float>(auiIndex) * 0.0026041667f * 2.0f) : 0xffffffff;
}
inline unsigned int GetRowNum(unsigned int auiIndex) {
  return auiIndex < 384 ? static_cast<unsigned int>(static_cast<float>(auiIndex % 192) * 0.0052083335f * 16.0f)
                        : 0xffffffff;
}
inline unsigned int ConvertCharIndex(unsigned int auiIndex) {
  return auiIndex + 7 + GetRowNum(auiIndex) * 28 - GetColNum(auiIndex) * 172;
}
void MakeSelection();
} // namespace HackingGame
extern void FUN_140bcbb70();

extern BSTArray<HackingGame::GameWord> DAT_145a68e98;
extern BSTArray<unsigned int> DAT_145a68eb0;
extern BSTArray<unsigned int> DAT_145a68ec8;
extern BSString DAT_145a68ee0;
extern unsigned int DAT_145a68d50, DAT_145a68d54;
extern unsigned int DAT_14378290c, DAT_143782938, DAT_14378293c;
extern unsigned int DAT_143782940;
extern unsigned char DAT_145a68d46;
extern PlayerCharacter *DAT_145aa4388;
extern TerminalMenu *DAT_145a68c30;
extern BGSTerminal *DAT_145a68c38;
extern TESObjectREFR *DAT_145a68e40;
extern Value DAT_145a68e60;
extern Setting DAT_143731aa8, DAT_143731ad8, DAT_143731af0, DAT_143731ac0, DAT_143731b38, DAT_143731b20, DAT_143731b08;

// src: PC_PDB_2019 0x140bcd500
void HackingGame::MakeSelection() {
  if (DAT_143782938 < DAT_145a68e98.size) {
    --DAT_143782940;
    if (DAT_143782938 == DAT_14378290c) {
      DAT_145a68c30->SetResponseText(DAT_143731aa8.uValue.str, 5000);
      DifficultyLevel edifficulty = DIFFICULTY_EASY;
      switch (DAT_145a68c38->GetHackDifficultyLockLevel(DAT_145a68e40)) {
      case LOCK_LEVEL_VERY_EASY:
        edifficulty = DIFFICULTY_EASY;
        break;
      case LOCK_LEVEL_EASY:
        edifficulty = DIFFICULTY_NORMAL;
        break;
      case LOCK_LEVEL_AVERAGE:
        edifficulty = DIFFICULTY_HARD;
        break;
      case LOCK_LEVEL_HARD:
        edifficulty = DIFFICULTY_VERY_HARD;
        break;
      }
      PlayerCharacter::GetSingleton()->RewardExperience(
          GamePlayFormulas::GetExperienceReward(GamePlayFormulas::EXPERIENCE_HACK_COMPUTER, edifficulty, -1.0f), false,
          0, 0);
      UIUtils::PlayMenuSound("UITerminalPasswordGood");
      FUN_14047ffe0(DAT_145a68e40);
      SetHighlight(-1, 0, -1, 0);
      DAT_145a68c30->SetMode(TerminalMenu::MODE_HACKING_SUCCESS);
      BGSHackTerminal hackevent(DAT_145a68e40, 1);
      FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab64, &hackevent);
      TerminalHacked::NotifyOfTerminalHacked(DAT_145a68e40->GetHandle());
    } else {
      char pcmessageA[260];
      if (DAT_143782940) {
        const char *panswer = DAT_145a68e98[DAT_14378290c].Text.QString();
        FUN_1400431d0(pcmessageA, sizeof(pcmessageA), DAT_143731ad8.uValue.str,
                      CommonPositions(DAT_145a68e98[DAT_143782938].Text.QString(), panswer));
        DAT_145a68eb0.Add(DAT_143782938);
      } else {
        strcpy_s(pcmessageA, sizeof(pcmessageA), DAT_143731af0.uValue.str);
        PlayerCharacter::GetSingleton()->LockOutOfTerminal(DAT_145a68e40->GetHandle());
        DAT_1458d0898->tutorial.Notify(TutorialEvent(BSFixedString("TerminalLockout")));
        DAT_145a68d46 |= 4;
      }
      UIUtils::PlayMenuSound("UITerminalPasswordBad");
      DAT_145a68c30->PushResponseLog(DAT_143731ac0.uValue.str, true);
      DAT_145a68c30->PushResponseLog(pcmessageA, false);
      DAT_145a68e60.Invoke("RemoveGuessBlock", 0, 0);
      BGSHackTerminal hackevent(DAT_145a68e40, 0);
      FUN_1407ed840(&FUN_14038ad70(), DAT_14374ab64, &hackevent);
    }
  } else if (DAT_14378293c < 384) {
    if (!(DAT_145a68d46 & 8) && BSRandom::UnsignedInt(4) == 0) {
      FUN_140bcbb70();
      DAT_145a68c30->PushResponseLog(DAT_143731b38.uValue.str, true);
      DAT_145a68d46 |= 8;
      Value param(true);
      DAT_145a68e60.Invoke("ShowHackingGuesses", &param, 1);
      UIUtils::PlayMenuSound("UITerminalPasswordHelpAttempts");
    } else {
      unsigned int uiword;
      do {
        uiword = BSRandom::UnsignedInt(DAT_145a68e98.size);
      } while (uiword == DAT_14378290c || DAT_145a68e98[uiword].bRemoved);
      DAT_145a68e98[uiword].bRemoved = true;
      for (unsigned int i = 0; i < DAT_145a68d54; ++i) {
        unsigned __int64 uiindex = ConvertCharIndex(DAT_145a68e98[uiword].uiPosition + i);
        if (DAT_145a68ee0.pString && uiindex < DAT_145a68ee0.QLength())
          DAT_145a68ee0.pString[uiindex] = '.';
      }
      DAT_145a68c30->SetDisplayText(DAT_145a68ee0.c_str());
      DAT_145a68e60.Invoke("FinishAnimatingText", 0, 0);
      DAT_145a68c30->PushResponseLog(DAT_143731b20.uValue.str, true);
      UIUtils::PlayMenuSound("UITerminalPasswordHelpDud");
    }
    DAT_145a68ec8.Add(DAT_145a68d50);
    DAT_14378293c = 0xffffffff;
  } else {
    DAT_145a68c30->PushResponseLog(DAT_143731b08.uValue.str, true);
  }
}
}   // namespace f4m_140bcd500
