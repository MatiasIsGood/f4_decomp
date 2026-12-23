#include "BSTArray.h"
#include "f4_common.h"

#include "Scaleform_GFx_Value.h"
#include "BSReadWriteLock.h"
#include "TESObjectREFR.h"

using Scaleform::GFx::Value;
typedef Value::ObjectInterface ObjectInterface;
bool FUN_1420a8060(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
bool FUN_1420c74f0(ObjectInterface *self, void *data, unsigned int idx,
                   int count);
bool FUN_1420b1d20(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, unsigned __int64 nargs,
                   bool isDisplayObject);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);

bool FUN_1420d05e0(ObjectInterface *, void *, const char *, const Value &,
                   bool);
bool FUN_1420c2970(ObjectInterface *, void *, const Value &);
bool FUN_1420a5b50(ObjectInterface *, void *, unsigned, Value *);
class MenuValue : public Value {
public:
  MenuValue() { pObjectInterface = 0; Type = VT_Undefined; }
  MenuValue(int n) {
    pObjectInterface = 0;
    Type = VT_Int;
    mValue.IValue = n;
  }
  MenuValue(const char *s) {
    pObjectInterface = 0;
    Type = VT_String;
    mValue.pString = s;
  }
  void SetInt(int n) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Int;
    mValue.IValue = n;
  }
  bool SetMember(const char *name, const Value &val) {
    return FUN_1420d05e0(pObjectInterface, mValue.pData, name, val,
                         IsDisplayObject());
  }
  bool GetElement(unsigned i, Value *val) {
    return FUN_1420a5b50(pObjectInterface, mValue.pData, i, val);
  }
  bool PushBack(const Value &val) {
    return FUN_1420c2970(pObjectInterface, mValue.pData, val);
  }
  ~MenuValue() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool RemoveElements(unsigned int index, int count) {
    return FUN_1420c74f0(pObjectInterface, mValue.pData, index, count);
  }
  bool Invoke(const char *name, Value *presult, const Value *pargs,
              unsigned __int64 nargs) {
    return FUN_1420b1d20(pObjectInterface, mValue.pData, presult, name, pargs,
                         nargs, IsDisplayObject());
  }

};

struct ReadLock {
  BSReadWriteLock *lock;
  explicit ReadLock(BSReadWriteLock *p) : lock(p) { lock->LockForRead(); }
  ~ReadLock() {
    if (lock)
      lock->UnlockRead();
  }
};
class BGSConstructibleObject;
struct Mod;
struct ModChoiceData {
  Mod *mod;
  const BGSConstructibleObject *recipe;
  void *requiredItems;
  BSTArrayHeapAllocator requiredPerksAllocator;
  BSTArrayBase requiredPerksCount;
  unsigned requiredPerksPadding;
  unsigned char rank, index;
};
class BGSInventoryItem {
public:
  void *object;
  void *stack;
};
template <class T> struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
  struct Iterator {
    T *current;
    Iterator(T *p) : current(p) {}
    T &operator*() const { return *current; }
    Iterator &operator++() { ++current; return *this; }
    bool operator!=(const Iterator &rhs) const { return current != rhs.current; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() const { return empty() ? 0 : static_cast<T *>(data); }
  Iterator end() const { return empty() ? 0 : static_cast<T *>(data) + size; }
};
class BGSInventoryList {
public:
  char prefix[0x58];
  EntryArray<BGSInventoryItem> items;
  char listState[8];
  BSReadWriteLock rwLock;
};
class TESContainer;
extern TESContainer *FUN_1404011f0(const TESObjectREFR *);
extern BGSInventoryItem &FUN_1401a5f80();
// Object creation passes a null class name, argument vector and count.
extern void FUN_1420ff480(void *, Value *, const char *, const Value *,
                          unsigned);

struct TESFullName {
  virtual void NameSlot0();
  virtual void NameSlot1();
  virtual void NameSlot2();
  virtual void NameSlot3();
  virtual void NameSlot4();
  virtual void NameSlot5();
  virtual void NameSlot6();
  virtual void NameSlot7();
  virtual const char *GetFullName() const;
};
struct Mod {
  char form[0x20];
  TESFullName fullName;
};
class ExamineMenu;
struct ModChoiceVisitor {
  ExamineMenu *menu;
  Value *entryList;
  void **extra;
  int *selected;
  int *index;
  bool *found;
};
struct ContainerVisitor {
  BGSInventoryItem *scratch;
  const ModChoiceVisitor *visitor;
};
struct CurrentModVisitor {
  ExamineMenu *menu;
  Mod **mod;
  unsigned char *rank;
};
struct RankVisitor {
  bool *stop;
  const CurrentModVisitor *current;
};
struct ModDataVisitor {
  const RankVisitor *rank;
};
struct AddModVisitor {
  Mod **mod;
  unsigned char *rank;
  Value *entry;
  ExamineMenu *menu;
  bool *found;
};
extern int FUN_140b23ea0(const ModChoiceVisitor *, ModChoiceData *);
extern int FUN_140b24630(const ModChoiceVisitor *, BGSInventoryItem *);
extern void FUN_140b2b560(TESContainer *, const ContainerVisitor &);
extern void FUN_140b2ce60(void *, const ModDataVisitor &);
extern void FUN_140b2af50(EntryArray<ModChoiceData> *,
                          const AddModVisitor &);

class ExamineMenu {
public:
  virtual void MenuSlot0();
  virtual void MenuSlot1();
  virtual void MenuSlot2();
  virtual void MenuSlot3();
  virtual void MenuSlot4();
  virtual void MenuSlot5();
  virtual void MenuSlot6();
  virtual void MenuSlot7();
  virtual void MenuSlot8();
  virtual void MenuSlot9();
  virtual void MenuSlot10();
  virtual void MenuSlot11();
  virtual void MenuSlot12();
  virtual void MenuSlot13();
  virtual void MenuSlot14();
  virtual void MenuSlot15();
  virtual void MenuSlot16();
  virtual void MenuSlot17();
  virtual void MenuSlot18();
  virtual void MenuSlot19();
  virtual void MenuSlot20();
  virtual void MenuSlot21();
  virtual void MenuSlot22();
  virtual void MenuSlot23();
  virtual void MenuSlot24();
  virtual void MenuSlot25();
  virtual void MenuSlot26();
  virtual void MenuSlot27();
  virtual void MenuSlot28();
  virtual void MenuSlot29();
  virtual void *GetSelectedItem();
  virtual void MenuSlot31();
  virtual void BuildModChoices(void *);
  virtual void MenuSlot33();
  virtual void MenuSlot34();
  virtual void MenuSlot35();
  virtual void MenuSlot36();
  virtual void MenuSlot37();
  virtual void *GetModExtraData();
  virtual void MenuSlot39();
  virtual void MenuSlot40();
  virtual void MenuSlot41();
  virtual void MenuSlot42();
  virtual void MenuSlot43();
  virtual void MenuSlot44();
  virtual void MenuSlot45();
  virtual void MenuSlot46();
  virtual void MenuSlot47();
  virtual void MenuSlot48();
  virtual void MenuSlot49();
  virtual void MenuSlot50();
  virtual void MenuSlot51();
  virtual void MenuSlot52();
  virtual void MenuSlot53();
  virtual void MenuSlot54();
  virtual void MenuSlot55();
  virtual void MenuSlot56();
  virtual void MenuSlot57();
  virtual void MenuSlot58();
  virtual void MenuSlot59();
  virtual void MenuSlot60();
  virtual void MenuSlot61();
  virtual void MenuSlot62();
  virtual void MenuSlot63();
  virtual void MenuSlot64();
  virtual void MenuSlot65();
  virtual bool ShouldSelectMod();
  virtual void MenuSlot67();
  virtual bool CanShowMod(Mod *, unsigned char);

protected:
  virtual void UpdateModChoiceList();

public:
  char menuBase[0x18];
  MenuValue MenuObj;
  void *pUIMovie;
  char menuState[0xe0 - 0x48];
  TESObjectREFR *spSharedContainerRef;
  char workbenchState[0x2d0 - 0xe8];
  EntryArray<ModChoiceData> ModChoiceArray;
  int uiModChoiceIndex;
  char examineState[0x4e8 - 0x2ec];
  MenuValue ModChoiceList;
  char precedingHighlight[0x558 - 0x508];
  bool bQueueItemHighlight;
  char precedingNullMod[0x598 - 0x559];
  Mod *pNullMod;
};

// src: PC_PDB_2019 0x140b203e0
void ExamineMenu::UpdateModChoiceList() {
  if (!GetSelectedItem())
    return;
  MenuValue gfxselectedIndex(-1);
  MenuValue entryList;
  ModChoiceList.GetMember("entryList", &entryList);
  entryList.RemoveElements(0, -1);
  BuildModChoices(GetSelectedItem());
  if (ModChoiceArray.size > 0) {
    int iselectedIndex = -1;
    int iindex = 0;
    void *pmodextra = GetModExtraData();
    bool modFound = false;
    {
      ModChoiceVisitor visit = {
          this, &entryList, &pmodextra, &iselectedIndex, &iindex, &modFound};
      for (ModChoiceData &it : ModChoiceArray)
        if (FUN_140b23ea0(&visit, &it) != 1)
          break;
    }
    {
      ModChoiceVisitor visit = {
          this, &entryList, &pmodextra, &iselectedIndex, &iindex, &modFound};
      if (BGSInventoryList *list = spSharedContainerRef->pInventoryList) {
        ReadLock read(&list->rwLock);
        for (BGSInventoryItem &it : list->items)
          if (FUN_140b24630(&visit, &it) != 1)
            break;
      } else if (TESContainer *container =
                     FUN_1404011f0(spSharedContainerRef)) {
        ContainerVisitor item = {&FUN_1401a5f80(), &visit};
        FUN_140b2b560(container, item);
      }
    }
    if (iselectedIndex == -1) {
      Mod *pmod = 0;
      unsigned char ccurrModRank = 0;
      if (pmodextra) {
        CurrentModVisitor current = {this, &pmod, &ccurrModRank};
        bool stop = false;
        RankVisitor rank = {&stop, &current};
        ModDataVisitor scan = {&rank};
        FUN_140b2ce60(pmodextra, scan);
      }
      if (pmod && pmod != pNullMod) {
        MenuValue tmpObj;
        FUN_1420ff480(pUIMovie, &tmpObj, 0, 0, 0);
        tmpObj.SetMember("text", MenuValue(pmod->fullName.GetFullName()));
        {
          AddModVisitor add = {&pmod, &ccurrModRank, &tmpObj, this, &modFound};
          FUN_140b2af50(&ModChoiceArray, add);
        }
        if (CanShowMod(pmod, ccurrModRank))
          entryList.PushBack(tmpObj);
        iselectedIndex = iindex;
      } else
        iselectedIndex = 0;
    }
    if (ShouldSelectMod())
      gfxselectedIndex.SetInt(iselectedIndex);
    MenuValue selectedObj;
    MenuValue tmpVal;
    if (entryList.GetElement(iselectedIndex, &selectedObj) && modFound)
      selectedObj.SetMember("equipState", MenuValue(1));
  }
  ModChoiceList.SetMember("entryList", entryList);
  uiModChoiceIndex = gfxselectedIndex.mValue.IValue;
  ModChoiceList.Invoke("RefreshList", 0, 0, 0);
  ModChoiceList.SetMember("selectedIndex", gfxselectedIndex);
  bQueueItemHighlight = true;
  MenuObj.Invoke("UpdateButtons", 0, 0, 0);
}
