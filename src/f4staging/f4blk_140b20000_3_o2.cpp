// src/f4staging/f4blk_140b20000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140b230d0
namespace f4m_140b230d0 {
extern "C" void* FUN_140154b60(void* self, uint32_t id);
extern "C" void FUN_140b2c3f0(void* self, void* arg);

extern "C" int FUN_140b230d0(void** self, void* arg)
{
    void* result = FUN_140154b60(arg, 0x41505041);
    void** slot = reinterpret_cast<void**>(self[0]);
    *slot = result;
    void* obj = self[0];
    void* ptr = *reinterpret_cast<void**>(obj);
    if (ptr != nullptr) {
        FUN_140b2c3f0(reinterpret_cast<uint8_t*>(ptr) + 8, self[1]);
    }
    return 1;
}
}   // namespace f4m_140b230d0

// @f4 0x140b23510
namespace f4m_140b23510 {
int BSsprintf(char* aBuffer, size_t aSize, const char* aFmt, ...) throw(); // Q14:

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BGSKeyword;

namespace Scaleform {
namespace GFx {

class Movie;

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const wchar_t* pStringW;
        void* pData;
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* pval, void* pdata) throw(); // Q14:
        bool PushBack(void* pdata, const Value& val) throw(); // Q14:
        bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj) throw(); // Q14:
    };

    Value() : pObjectInterface(NULL), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(NULL), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(NULL), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(NULL), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* ps) : pObjectInterface(NULL), Type(VT_String) { mValue.pString = ps; }

    ~Value() throw() { // Q14:
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const {
        return (((uint32_t)Type >> 6) & 1) != 0;
    }

    bool IsDisplayObject() const {
        return (Type & VTC_TypeMask) == VT_DisplayObject;
    }

    void ReleaseManagedValue() throw() { // Q14:
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = NULL;
    }

    void SetUndefined() throw() { // Q14:
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool SetMember(const char* name, const Value& val) throw() { // Q14:
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    bool PushBack(const Value& val) throw() { // Q14:
        return pObjectInterface->PushBack(mValue.pData, val);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    size_t DataAux;
};

} // namespace GFx
} // namespace Scaleform

namespace UIUtils {
void CreateManagedString(Scaleform::GFx::Movie& arMovie, Scaleform::GFx::Value* apValue, const char* apString) throw(); // Q14:
}

class BGSKeyword {
public:
    enum KeywordType {
        kNone = 0,
        kComponentTechLevel = 1,
        kAttachPoint = 2
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex) throw(); // Q14:
};

template <int T>
class BGSTypedKeywordValueArray {
public:
    bool HasKeyword(BGSKeyword* apKeyword) const throw(); // Q14:

    uint16_t* array;
    uint32_t size;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apCur) : cur(apCur) {}
    T& operator*() const { return *cur; }
    BSTArrayIterator& operator++() { ++cur; return *this; }
    bool operator!=(const BSTArrayIterator& arRhs) const { return cur != arRhs.cur; }

    T* cur;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() {
        if (size == 0) {
            return BSTArrayIterator<T>(NULL);
        }
        return BSTArrayIterator<T>(static_cast<T*>(this->data));
    }
    BSTArrayIterator<T> end() {
        return BSTArrayIterator<T>(size == 0 ? NULL : static_cast<T*>(this->data) + size);
    }
};

class TESFullName : public BaseFormComponent {
public:
    virtual uint32_t GetFullNameLength() const;
    virtual const char* GetFullName() const throw(); // Q14:

    const char* nameData;
};

class BGSConstructibleObject : public TESForm {
public:
    void* pickupSound;
    void* putdownSound;
    void* descriptionVtbl;
    void* descriptionData;
    void* conditions;
    void* unusedField;
    void* requiredItems;
    BGSKeyword* workbenchKeyword;
    TESForm* createdObject;
};

namespace BGSMod {
namespace Attachment {

class Mod : public TESForm, public TESFullName {
public:
    bool IsHidden() const { return ((iFormFlags >> 7) & 1) != 0; }

    void* descriptionVtbl;
    void* descriptionData;
    void* modelSwapFields[14];
    BGSTypedKeywordValueArray<4> filterKeywords;
    uint16_t attachPointIndex;
};

} // namespace Attachment
} // namespace BGSMod

static inline bool IsFormDeleted(const TESForm* apForm) {
    return ((apForm->iFormFlags >> 5) & 1) != 0;
}

class TESDataHandler {
public:
    template <class Func>
    void ForEachFormOfType(uint8_t aeType, Func& arFunc) {
        BSTArray<TESForm*>& forms = formArrays[aeType];
        for (BSTArrayIterator<TESForm*> it = forms.begin(), endIt = forms.end(); it != endIt; ++it) {
            TESForm* form = *it;
            if (form && form->cFormType == aeType && !IsFormDeleted(form)) {
                if (arFunc(form) == BSContainer::kStop) {
                    break;
                }
            }
        }
    }

    void* headerFields[13];
    BSTArray<TESForm*> formArrays[150];
};

extern TESDataHandler* DAT_1458cf080;

class ExamineMenu {
public:
    virtual ~ExamineMenu();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual const char* GetModRankName(uint8_t acRank) throw(); // Q14:
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual bool ShouldShowModSlot(const BGSKeyword* apKeyword) throw(); // Q14:

    void* menuFields[7];
    Scaleform::GFx::Movie* uiMovie;
    uint8_t extraState[0x5ed - 0x48];
    bool bShowingAllMods;
};

struct AttachSlotEntry {
    void* slotData;
    const BGSKeyword* keyword;
};

struct CheckConstructible {
    BGSMod::Attachment::Mod* mod;
    bool* showRank;
    inline BSContainer::ForEachResult operator()(TESForm* form) const {
        BGSConstructibleObject* cobj = static_cast<BGSConstructibleObject*>(form);
        if (cobj->createdObject == mod) {
            *showRank = (cobj->requiredItems != NULL);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140b23510
struct lambda_26b7e685bc4f0e64598357e284cdff9f {
    const AttachSlotEntry* slot;
    BGSKeyword* const* filterKeyword;
    ExamineMenu* const* menu;
    Scaleform::GFx::Value* entryObj;
    Scaleform::GFx::Value* entryList;
    bool* found;

    BSContainer::ForEachResult operator()(BGSMod::Attachment::Mod& arMod, uint8_t __formal, uint8_t acRank) const throw(); // Q14:
};

BSContainer::ForEachResult lambda_26b7e685bc4f0e64598357e284cdff9f::operator()(BGSMod::Attachment::Mod& arMod, uint8_t __formal, uint8_t acRank) const throw() {
    const char* name = NULL;
    if (BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, arMod.attachPointIndex) == slot->keyword &&
        !arMod.IsHidden() &&
        (name = arMod.GetFullName()) != NULL && *name != '\0' &&
        (!*filterKeyword || !arMod.filterKeywords.HasKeyword(*filterKeyword)))
    {
        bool showRank = true;
        CheckConstructible checker = { &arMod, &showRank };
        DAT_1458cf080->ForEachFormOfType(0x8f, checker);

        char str[260];
        memset(str, 0, sizeof(str));
        if (showRank && acRank > 1) {
            BSsprintf(str, sizeof(str), "%s %s", arMod.GetFullName(), (*menu)->GetModRankName(acRank));
        } else {
            strcpy_s(str, sizeof(str), arMod.GetFullName());
        }

        Scaleform::GFx::Value ptemp;
        UIUtils::CreateManagedString(*(*menu)->uiMovie, &ptemp, str);
        entryObj->SetMember("text", ptemp);
        entryObj->SetMember("noScroll", !(*menu)->bShowingAllMods);
        entryObj->SetMember("rank", static_cast<uint32_t>(acRank));
        ptemp.SetUndefined();
        entryObj->SetMember("filterFlag", (*menu)->ShouldShowModSlot(slot->keyword) ? 1 : 2);
        entryList->PushBack(*entryObj);
        *found = true;

        return BSContainer::kStop;
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_140b23510

// @f4 0x140b23960
namespace f4m_140b23960 {
class TESBoundObject;
class ExtraDataList;
class TBO_InstanceData;

class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;

  bool GetDelete() const { return ((iFormFlags >> 5) & 1) != 0; }
};

class TESBoundObject : public TESForm {};
class TESObjectREFR : public TESForm {};

class BGSKeyword : public TESForm {
public:
  enum KeywordType { KT_ATTACH_POINT = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

template <int N> class BGSTypedKeywordValue {
public:
  unsigned short usKeywordIndex;
};

template <int N> class BGSTypedKeywordValueArray {
public:
  BGSTypedKeywordValue<N> *pArray;
  unsigned int uiSize;
  bool HasKeyword(BGSKeyword *apKeyword) const;
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
  char baseData[0xb0 - 0x20];
  BGSTypedKeywordValueArray<4> FilterKeywords;
  BGSTypedKeywordValue<2> pAttachPoint;

  bool CanBeUsedOnForm(TESForm *apForm, const ExtraDataList &arExtra) const;
  static unsigned char CalculateRankForPlayerMadeMod(const TESBoundObject &arObject, const Mod &arMod);
};
} // namespace Attachment
} // namespace BGSMod

struct ConditionCheckParams {
  ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apForm);
  unsigned char data[0x68];
};

class TESConditionItem;
class TESCondition {
public:
  TESConditionItem *pHead;
  bool IsTrueForAllButFunction(ConditionCheckParams &aParamData, unsigned int aiFunction) const;
};

class BGSConstructibleObject : public TESForm {
public:
  char baseData[0x50 - 0x20];
  void *pRequiredItemA;
  TESCondition Conditions;
  TESForm *pCreatedItem;

  TESForm *GetCreatedItem() const { return pCreatedItem; }
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
  TESForm *pObjectArray[394];
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack();
    unsigned int uiRefCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    const ExtraDataList &GetExtra() const { return *spExtra; }
  };
  TBO_InstanceData *GetInstanceData(unsigned int auiStackID) const;
};

struct StackIndexArray {
  unsigned int uiCapacity;
  union {
    unsigned short *pData;
    unsigned short usLocal[4];
  };
  unsigned int uiSize;

  const unsigned short *data() const { return (uiCapacity & 0x80000000) ? usLocal : pData; }
  unsigned short operator[](unsigned int i) const { return data()[i]; }
};

struct InventoryUserUIInterfaceEntry {
  unsigned int hInvHandle;
  StackIndexArray usStackIndexA;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class A1, class A2, class A3> unsigned int Add(A1 aArg1, A2 aArg2, A3 aArg3);
};

struct WorkbenchMenuBase {
  struct ModChoiceData;
};

class ExamineMenu {
public:
  char baseData[0x2d0];
  BSTArray<WorkbenchMenuBase::ModChoiceData> ModChoiceArray;
  char data2e8[0x598 - 0x2e8];
  const BGSMod::Attachment::Mod *pNullMod;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern TESForm *DAT_145adc630;
extern TBO_InstanceData *DAT_145adc638;
extern TESObjectREFR *DAT_145aa4388;

// The captures of the lambda, in capture order.
struct ModChoiceCaptures {
  BGSKeyword *&rpAttachKeyword;
  TESBoundObject *&rpObject;
  BGSInventoryItem *&rpInvItem;
  InventoryUserUIInterfaceEntry &rEntry;
  BGSInventoryItem::Stack *&rpStack;
  ExamineMenu *pThis;
};

// src: PC_PDB_2019 0x140b23960
BSContainer::ForEachResult FUN_140b23960(ModChoiceCaptures *apCaptures, TESForm *apForm) {
  BGSConstructibleObject *precipe = !apForm->GetDelete() ? static_cast<BGSConstructibleObject *>(apForm) : nullptr;
  TESForm *pcreated = precipe ? precipe->GetCreatedItem() : nullptr;
  if (pcreated && pcreated->cFormType == 0x90) {
    BGSMod::Attachment::Mod *pmod = static_cast<BGSMod::Attachment::Mod *>(precipe->GetCreatedItem());
    if (pmod && BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::KT_ATTACH_POINT, pmod->pAttachPoint.usKeywordIndex) ==
                    apCaptures->rpAttachKeyword) {
      bool bpass = true;
      if (precipe->Conditions.pHead) {
        DAT_145adc630 = apCaptures->rpObject;
        DAT_145adc638 = apCaptures->rpInvItem->GetInstanceData(apCaptures->rEntry.usStackIndexA[0]);
        ConditionCheckParams params(DAT_145aa4388, DAT_145aa4388, nullptr);
        bpass = precipe->Conditions.IsTrueForAllButFunction(params, 0x11c0);
        DAT_145adc630 = nullptr;
        DAT_145adc638 = nullptr;
      }
      if (bpass && pmod->CanBeUsedOnForm(apCaptures->rpObject, apCaptures->rpStack->GetExtra())) {
        if (pmod->FilterKeywords.HasKeyword(
                static_cast<BGSKeyword *>(BGSDefaultObjectManager::QInstance().pObjectArray[351]))) {
          apCaptures->pThis->pNullMod = pmod;
        } else if (precipe->pRequiredItemA) {
          unsigned char crank = BGSMod::Attachment::Mod::CalculateRankForPlayerMadeMod(*apCaptures->rpObject, *pmod);
          do {
            apCaptures->pThis->ModChoiceArray.Add(precipe, pmod, crank);
          } while (--crank);
        } else {
          apCaptures->pThis->ModChoiceArray.Add(precipe, pmod, static_cast<unsigned char>(1));
        }
      }
    }
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_140b23960

// @f4 0x140b23d50
namespace f4m_140b23d50 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {

class Value {
public:
    struct ObjectInterface {
        bool SetMember(void* obj, const char* name, const Value& value, bool flag);
        bool PushBack(void* obj, const Value& value);
        void ObjectRelease(Value* value, void* p);
    };

    ObjectInterface* pInterface;  // +0x00
    unsigned int Flags;           // +0x08
    void* pObject;                // +0x10
    void* tail;                   // +0x18

    Value() : pInterface(0), Flags(0) {}
    Value(const char* text) : pInterface(0), Flags(6), pObject((void*)text) {}
};

} // namespace GFx
} // namespace Scaleform

class BGSKeyword {
    unsigned char pad[0x1a];
public:
    unsigned char formType;  // +0x1a
    const char* GetDisplayName() const;
};

struct GFxState {
    unsigned char pad[0x40];
    void* pfn;
};

extern "C" void FUN_1420ff480(void* self, void* value, void* a3, void* a4, int a5);

// The menu's keyword callback: captures the array to fill and the movie state.
struct ExamineKeywordFunctor140b23d50 {
    Scaleform::GFx::Value* pArray;   // +0x00
    void* pState;                    // +0x08

    int operator()(BGSKeyword* apObj);
};

// src: PC_PDB_2019 0x140b23d50
int ExamineKeywordFunctor140b23d50::operator()(BGSKeyword* apObj)
{
    if (apObj->formType == 4 && (pArray->Flags & 0x8f) == 9)
    {
    Scaleform::GFx::Value tmpObj;
    FUN_1420ff480(((GFxState*)pState)->pfn, &tmpObj, 0, 0, 0);

    Scaleform::GFx::Value arg(apObj->GetDisplayName());
    tmpObj.pInterface->SetMember(tmpObj.pObject, "text", arg, (tmpObj.Flags & 0x8f) == 0xa);
    if (((uint8_t)(arg.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)arg.pInterface)->ObjectRelease(&arg, arg.pObject);

    pArray->pInterface->PushBack(pArray->pObject, tmpObj);
    if (((uint8_t)(tmpObj.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)tmpObj.pInterface)->ObjectRelease(&tmpObj, tmpObj.pObject);

    }
    return 1;
}
}   // namespace f4m_140b23d50
