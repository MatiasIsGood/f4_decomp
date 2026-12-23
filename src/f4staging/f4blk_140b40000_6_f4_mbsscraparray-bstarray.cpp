// src/f4staging/f4blk_140b40000_6_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>

// @f4 0x140b46840
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b46840 {
// src: PC_PDB_2019 0x140b46840
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class DynamicMemoryManagementPol;

template <class T, int N, class P>
class BSStringT {
public:
  BSStringT(const T* apString) : pString(0), sLen(0), sSize(0) { Set(apString, 0); }
  ~BSStringT() {}
  BSStringT& operator=(BSStringT&& aOther) {
    T* pOld = pString;
    pString = aOther.pString;
    sLen = aOther.sLen;
    sSize = aOther.sSize;
    if (pOld)
      MemoryManager::Instance().Deallocate(pOld, false);
    return *this;
  }
  bool Set(const T* apString, uint64_t aLength);
  __forceinline void Assign(const T* apString) { *this = BSStringT(apString); }
  T* QBuffer() const { return pString; }
  const T* QString() const { const T* p = QBuffer(); return p ? p : ""; }
  bool operator==(const T* apRight) const {
    const T* apLeft = pString ? pString : "";
    if (apRight) {
      if (_stricmp(apLeft, apRight) != 0)
        return false;
    } else if (pString) {
      return false;
    }
    return true;
  }

  T* pString;
  uint16_t sLen;
  uint16_t sSize;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  ~BSTArray();
};

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_TypeMask = 0x8F
  };

  class ObjectInterface {
  public:
    bool GetMember(void* apData, const char* apName, Value* apValue, bool abIsDisplayObject) const;
    void ObjectRelease(Value* apValue, void* apData);
  };

  union ValueUnion {
    int IValue;
    double NValue;
    bool BValue;
    const char* pString;
    const char** pStringManaged;
    void* pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }

  bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
  void ReleaseManagedValue() {
    pObjectInterface->ObjectRelease(this, mValue.pData);
    pObjectInterface = 0;
  }
  ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
  bool IsBool() const { return GetType() == VT_Boolean; }
  bool IsString() const { return GetType() == VT_String; }
  bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
  bool GetBool() const { return mValue.BValue; }
  int GetInt() const { return mValue.IValue; }
  double GetNumber() const { return mValue.NValue; }
  const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
  __forceinline void SetBoolean(bool abValue) {
    if (IsManagedValue())
      ReleaseManagedValue();
    mValue.BValue = abValue;
    Type = VT_Boolean;
  }
  bool GetMember(const char* apName, Value* apValue) const {
    return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
  }

  ObjectInterface* pObjectInterface;  // 0x00
  uint32_t Type;                      // 0x08
  ValueUnion mValue;                  // 0x10
  uint64_t DataAux;                   // 0x18
};

namespace FunctionHandler {
struct Params {
  Value* pRetVal;
  Movie* pMovie;
  Value* pThis;
  Value* pArgsWithThisRef;
  Value* pArgs;
  unsigned int ArgCount;
  void* pUserData;
};
}
}
}

struct VirtualKeyboardInfo {
  VirtualKeyboardInfo()
      : pStartingText(0), pDoneCallback(0), pCancelCallback(0), pUserParam(0), uiMaxChars(0x40), uiUnk24(0),
        bUnk28(false), bUnk29(false) {}

  const char* pStartingText;               // 0x00
  void (*pDoneCallback)(void*, const char*);  // 0x08
  void* pCancelCallback;                   // 0x10
  void* pUserParam;                        // 0x18
  uint32_t uiMaxChars;                     // 0x20
  uint32_t uiUnk24;                        // 0x24
  bool bUnk28;                             // 0x28
  bool bUnk29;                             // 0x29
};

class BSVirtualKeyboardDevice {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void Start(const VirtualKeyboardInfo* apInfo);
};

class BSInputDeviceManager {
public:
  BSVirtualKeyboardDevice* QVkeyboard();
};

class ControlMap {
public:
  void SetTextEntryMode(bool abEnable);
};

extern ControlMap* DAT_1459da210;
extern BSInputDeviceManager* DAT_145a5f668;
extern BSString DAT_145a677a8;
extern BSString DAT_145a67818;

extern SettingT<INISettingCollection> sCClubOKSoundFile;
extern SettingT<INISettingCollection> sCClubCancelSoundFile;
extern SettingT<INISettingCollection> sCClubFocusSoundFile;
extern SettingT<INISettingCollection> sCClubTabLeftSoundFile;
extern SettingT<INISettingCollection> sCClubTabRightSoundFile;
extern SettingT<INISettingCollection> sCClubPopupSoundFile;

namespace UIUtils {
void PlayMenuSound(const char* apName);
}

namespace CreationClub {
void InitCreationClubMenu(Scaleform::GFx::Value& a, Scaleform::GFx::Value& b, Scaleform::GFx::Value& c);
void ConfirmCloseCC();
bool AttemptToCloseCreationClub();
bool AttemptLogin(const char* apName, const char* apPassword, bool abSave);
void PopulateEULA(bool abShow);
void AcceptLegalDocument(int aiDocument);
void CreateQuickAccount(Scaleform::GFx::Value& arValue, bool abA, bool abB);
void GetCreationDetails(const BSString& arId);
void OpenStoreDialog();
void PurchaseMod(BSString& arId);
void LoadThumbnail(Scaleform::GFx::Value& arValue);
void OnDisplayImage(Scaleform::GFx::Value& arValue);
void UnregisterImage(Scaleform::GFx::Value& arValue);
void QueueBundleDownload(Scaleform::GFx::Value& arValue);
void QueueCreationDownload(Scaleform::GFx::Value& arValue);
void VirtualKeyboardDone(void* apUser, const char* apText);
}

class CreationClubMenu {
public:
  virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
};

void CreationClubMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params) {
  switch (static_cast<int>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
      CreationClub::InitCreationClubMenu(params.pArgs[0], params.pArgs[1], params.pArgs[2]);
      break;
    case 1:
      CreationClub::ConfirmCloseCC();
      break;
    case 2:
      params.pRetVal->SetBoolean(CreationClub::AttemptToCloseCreationClub());
      break;
    case 3: {
      DAT_1459da210->SetTextEntryMode(true);
      uint32_t uiArgCount = params.ArgCount;
      VirtualKeyboardInfo info;
      if (uiArgCount >= 1 && params.pArgs[0].IsString())
        info.pStartingText = params.pArgs[0].GetString();
      if (uiArgCount >= 2 && params.pArgs[1].IsBool())
        info.bUnk29 = params.pArgs[1].GetBool();
      info.uiMaxChars = 0x40;
      info.pDoneCallback = &CreationClub::VirtualKeyboardDone;
      info.uiUnk24 = 0x15e;
      DAT_145a5f668->QVkeyboard()->Start(&info);
      break;
    }
    case 4:
      DAT_1459da210->SetTextEntryMode(false);
      break;
    case 7:
      CreationClub::AttemptLogin(params.pArgs[0].GetString(), params.pArgs[1].GetString(), false);
      break;
    case 8:
      CreationClub::PopulateEULA(false);
      break;
    case 9:
      CreationClub::AcceptLegalDocument(params.pArgs[0].GetInt());
      break;
    case 10:
      CreationClub::CreateQuickAccount(params.pArgs[0], params.pArgs[1].GetBool(), params.pArgs[2].GetBool());
      break;
    case 11:
      DAT_145a67818.Assign(params.pArgs[0].GetString());
      CreationClub::GetCreationDetails(DAT_145a67818);
      break;
    case 12:
      CreationClub::OpenStoreDialog();
      break;
    case 13:
      if (DAT_145a67818 == DAT_145a677a8.QString()) {
        BSTArray<BSString, BSScrapArrayAllocator> kButtonText;
        if (static_cast<int>(params.pArgs[0].GetNumber()) >= 0)
          CreationClub::PurchaseMod(DAT_145a67818);
      }
      break;
    case 14:
      UIUtils::PlayMenuSound(sCClubCancelSoundFile.uValue.str);
      break;
    case 15:
      UIUtils::PlayMenuSound(sCClubOKSoundFile.uValue.str);
      break;
    case 16:
      UIUtils::PlayMenuSound(sCClubFocusSoundFile.uValue.str);
      break;
    case 17:
      UIUtils::PlayMenuSound(sCClubTabLeftSoundFile.uValue.str);
      break;
    case 18:
      UIUtils::PlayMenuSound(sCClubTabRightSoundFile.uValue.str);
      break;
    case 19:
      UIUtils::PlayMenuSound(sCClubPopupSoundFile.uValue.str);
      break;
    case 20:
      CreationClub::LoadThumbnail(*params.pArgs);
      break;
    case 22:
      CreationClub::OnDisplayImage(*params.pArgs);
      break;
    case 21:
      CreationClub::UnregisterImage(*params.pArgs);
      break;
    case 23: {
      Scaleform::GFx::Value isBundle;
      params.pArgs[0].GetMember("IsBundle", &isBundle);
      if (isBundle.GetBool())
        CreationClub::QueueBundleDownload(*params.pArgs);
      else
        CreationClub::QueueCreationDownload(*params.pArgs);
      break;
    }
  }
}
}   // namespace f4m_140b46840
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
