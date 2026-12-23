// src/f4staging/f4blk_140b20000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140b266d0
namespace f4m_140b266d0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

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
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool PushBack(void* data, const Value& value);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char* const* pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 0x01) != 0; }

    void SetUndefined() { ChangeType(VT_Undefined); }
    void SetUInt(unsigned int value)
    {
        ChangeType(VT_UInt);
        mValue.UIValue = value;
    }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    bool operator==(const Value& other) const;
    void SetString(const char* text)
    {
        ChangeType(VT_String);
        mValue.pString = text;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

}  // namespace GFx
}  // namespace Scaleform

// Scaleform::GFx::Movie::CreateObject
void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
    const Scaleform::GFx::Value* args, unsigned int argCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESForm;
class TESBoundObject;
class TESContainer;
class BGSInventoryItem;

class TESFullName {
public:
    static const char* GetFullName(const TESForm* form);
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int i;
    float f;
};

unsigned int FindIndexForForm(const TESForm* form, BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* pairs);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

class BGSConstructibleObject {
public:
    static bool RequiredItemArrayHasItem(RequiredItemArray* requiredItems, unsigned int index,
        const BSScrapArray<BSTTuple<TESBoundObject*, unsigned int>>* items, unsigned int* unaccountedFor);
};

class FavoritesManager {
public:
    bool IsComponentFavorite(const TESBoundObject* component) const;
};

extern FavoritesManager* DAT_145a5fc90;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint64_t state;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();
};

// Adds up how many of one form the inventory holds.
struct CountFormFunctor {
    TESForm** form;
    unsigned int* total;
};

struct ContainerItemFunctor {
    BGSInventoryItem* scratchItem;
    CountFormFunctor* functor;
};

class BGSInventoryList {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> dataA;
    uint64_t unk70;
    mutable BSReadWriteLock rwLock;
};

class TESObjectREFR {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(TESObjectREFR* ref);   // TESObjectREFR::HasContainer
void FUN_140b2a9f0(BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* items, CountFormFunctor& functor);
void FUN_140b2b7a0(TESContainer* container, ContainerItemFunctor& functor);

struct ModChoiceData {
    void* pMod;
    const void* pRecipe;
    RequiredItemArray* pRequiredItems;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

class ExamineMenu {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::GFx::Movie* pMovie;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESObjectREFR* pContainerRef;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
    uint32_t uiCurrentModChoice;
};

// A value that clears itself when it goes out of scope.
class ScopedValue : public Scaleform::GFx::Value {
public:
    ~ScopedValue() { SetUndefined(); }
};

// The closure ExamineMenu passes when it lists a recipe's required components.
class RequiredComponentFunctor {
public:
    int FUN_140b266d0(TESForm* apForm, unsigned int auiCount);

    ExamineMenu* menu;
    const BSScrapArray<BSTTuple<TESBoundObject*, unsigned int>>* items;
    unsigned int* satisfiedCount;
    Scaleform::GFx::Value* components;
    bool* hasComponents;
};

int RequiredComponentFunctor::FUN_140b266d0(TESForm* apForm, unsigned int auiCount)
{
    Scaleform::GFx::Value itemInfo;
    FUN_1420ff480(menu->pMovie, &itemInfo, 0, 0, 0);

    ScopedValue name;
    ScopedValue requiredCount;
    ScopedValue accountedFor;
    name.SetString(TESFullName::GetFullName(apForm));
    requiredCount.SetUInt(auiCount);

    if (strlen(name.GetString()) != 0) {
        itemInfo.SetMember("text", name);
        itemInfo.SetMember("requiredCount", requiredCount);
        itemInfo.SetMember("taggedForSearch", DAT_145a5fc90->IsComponentFavorite(reinterpret_cast<TESBoundObject*>(apForm)));

        unsigned int index = BGSTypedFormValuePair::FindIndexForForm(apForm, menu->ModChoiceArray[menu->uiCurrentModChoice].pRequiredItems);
        unsigned int uiunaccountedFor = 0;
        BGSConstructibleObject::RequiredItemArrayHasItem(menu->ModChoiceArray[menu->uiCurrentModChoice].pRequiredItems, index, items, &uiunaccountedFor);

        unsigned int uitotal = 0;
        CountFormFunctor functor = { &apForm, &uitotal };
        TESObjectREFR* ref = menu->pContainerRef;
        BGSInventoryList* inventory = ref->pInventoryList;
        if (inventory) {
            BSAutoReadLock lock(inventory->rwLock);
            FUN_140b2a9f0(&inventory->dataA, functor);
        } else {
            TESContainer* container = FUN_1404011f0(ref);
            if (container) {
                ContainerItemFunctor itemFunctor = { &BGSInventoryItem::GetScratchItem(), &functor };
                FUN_140b2b7a0(container, itemFunctor);
            }
        }

        accountedFor.SetUInt(uitotal);
        itemInfo.SetMember("accountedFor", accountedFor);
        if (requiredCount == accountedFor)
            ++*satisfiedCount;
        components->PushBack(itemInfo);
    }
    *hasComponents = true;
    return 1;
}
}   // namespace f4m_140b266d0

// @f4 0x140b26e90
namespace f4m_140b26e90 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();

  Movie *pMovieRoot;
};

bool FUN_1420a8060(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
void FUN_1420b9c30(ObjectInterface *self, Value *value, void *data);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);
bool FUN_1420c2970(ObjectInterface *self, void *data, const Value &value);
bool FUN_1420d05e0(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);
void FUN_1420ff480(Movie *movie, Value *value, const char *className,
                   const Value *args, uint32_t argCount);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(bool value) : pObjectInterface(0), Type(VT_Boolean) {
    mValue.BValue = value;
  }
  Value(int32_t value) : pObjectInterface(0), Type(VT_Int) {
    mValue.IValue = value;
  }
  Value(const char *value) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  Value &operator=(const Value &rhs) {
    if (this != &rhs) {
      if (IsManagedValue())
        ReleaseManagedValue();
      Type = rhs.Type;
      mValue = rhs.mValue;
      DataAux = rhs.DataAux;
      if (rhs.IsManagedValue())
        AcquireManagedValue(rhs);
    }
    return *this;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  int32_t GetInt() const { return mValue.IValue; }
  void AcquireManagedValue(const Value &rhs) {
    pObjectInterface = rhs.pObjectInterface;
    FUN_1420b9c30(pObjectInterface, this, mValue.pData);
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetMember(const char *name, const Value &value) {
    return FUN_1420d05e0(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool PushBack(const Value &value) {
    return FUN_1420c2970(pObjectInterface, mValue.pData, value);
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

class TESForm;
class BGSInventoryInterface;

class BGSInventoryItem {
public:
  TESForm *object;
};

class BaseFormComponent {
public:
  virtual void Unk_00();
};

struct BGSTypedKeywordValueArray {
  void *array;
  uint32_t size;
};

class BGSAttachParentArray : public BaseFormComponent {
public:
  BGSTypedKeywordValueArray parents;
};

extern BGSInventoryItem const *FUN_1401a3650(BGSInventoryInterface const *self,
                                             unsigned int const &arHandleID);
extern char const *FUN_1401a6510(BGSInventoryItem const *self,
                                 unsigned int auiStackID);
extern BaseFormComponent *FUN_140154b60(TESForm *self,
                                        unsigned int auiComponentType);
extern BGSInventoryInterface *DAT_1458d4980;

struct StackIDArray {
  uint32_t capacity;
  uint32_t pad;
  union {
    uint16_t *heap;
    uint16_t local[4];
  };
  uint32_t size;

  uint16_t *data() { return (capacity & 0x80000000) ? local : heap; }
  uint16_t &operator[](uint32_t i) { return data()[i]; }
};

struct InventoryEntry {
  uint32_t handleID;
  StackIDArray stackIDs;
};

class ExamineMenu {
public:
  virtual void Unk_00();
  virtual void Unk_01();
  virtual void Unk_02();
  virtual void Unk_03();
  virtual void Unk_04();
  virtual void Unk_05();
  virtual void Unk_06();
  virtual void Unk_07();
  virtual void Unk_08();
  virtual void Unk_09();
  virtual void Unk_0A();
  virtual void Unk_0B();
  virtual void Unk_0C();
  virtual void Unk_0D();
  virtual void Unk_0E();
  virtual void Unk_0F();
  virtual void Unk_10();
  virtual void Unk_11();
  virtual void Unk_12();
  virtual void Unk_13();
  virtual void Unk_14();
  virtual void Unk_15();
  virtual void Unk_16();
  virtual void Unk_17();
  virtual void Unk_18();
  virtual void Unk_19();
  virtual void Unk_1A();
  virtual void Unk_1B();
  virtual void Unk_1C();
  virtual void Unk_1D();
  virtual void Unk_1E();
  virtual void Unk_1F();
  virtual void Unk_20();
  virtual void Unk_21();
  virtual void Unk_22();
  virtual void Unk_23();
  virtual void Unk_24();
  virtual void Unk_25();
  virtual void Unk_26();
  virtual void Unk_27();
  virtual void Unk_28();
  virtual void Unk_29();
  virtual void Unk_2A();
  virtual void Unk_2B();
  virtual void Unk_2C();
  virtual void Unk_2D();
  virtual void Unk_2E();
  virtual void Unk_2F();
  virtual void Unk_30();
  virtual void Unk_31();
  virtual void Unk_32();
  virtual void Unk_33();
  virtual void Unk_34();
  virtual void Unk_35();
  virtual void Unk_36();
  virtual void Unk_37();
  virtual void FillItemData(const uint32_t &index, const InventoryEntry &entry,
                            Value &out);
  uint8_t unk08[0x18];
  Value itemNameObj;
  Scaleform::GFx::Movie *movie;
  uint8_t unk48[0x3a8];
  uint32_t curHandleID;
  uint32_t curStackID;
  uint8_t unk3f8[0x90];
  Value selectedObj;
  uint8_t unk4a8[0x145];
  bool flagX;
};

struct SlotVisitor {
  bool *shown;
  BGSInventoryItem **item;
  const InventoryEntry *entry;
  void *ref;
};
extern void FUN_140b2c350(BGSTypedKeywordValueArray *array, SlotVisitor *visitor);

struct EntryLambda {
  ExamineMenu *menu;
  int32_t &selectedIndex;
  int32_t &counter;
  Value &entryObj;
  uint32_t &listIndex;
  void *ref;
  Value &list;
  int operator()(const InventoryEntry &arEntry) const;
};

// src: PC_PDB_2019 0x140b26e90
int EntryLambda::operator()(const InventoryEntry &arEntry) const {
  const BGSInventoryItem *apItem = FUN_1401a3650(DAT_1458d4980, arEntry.handleID);
  if (apItem) {
    InventoryEntry &e = const_cast<InventoryEntry &>(arEntry);
    if (arEntry.handleID == menu->curHandleID) {
      int32_t idx = -1;
      for (uint32_t i = 0; i < e.stackIDs.size && idx == -1; ++i) {
        if (e.stackIDs[i] == menu->curStackID)
          idx = i;
      }
      if (idx != -1) {
        selectedIndex = counter;
        menu->selectedObj.SetMember("selectedIndex", Value(selectedIndex));
        Value name(FUN_1401a6510(apItem, e.stackIDs[0]));
        menu->itemNameObj.SetMember("itemName", name);
      }
    }
    Scaleform::GFx::FUN_1420ff480(menu->movie, &entryObj, 0, 0, 0);
    {
      uint32_t id = listIndex;
      menu->FillItemData(id, arEntry, entryObj);
    }
    entryObj.SetMember("enabled", Value(true));
    TESForm *form = apItem->object;
    BGSAttachParentArray *comp =
        static_cast<BGSAttachParentArray *>(FUN_140154b60(form, 'APPA'));
    bool shouldShowASlot = !comp || comp->parents.size == 0;
    if (comp && !shouldShowASlot) {
      bool shown = false;
      SlotVisitor visitor = {&shown, const_cast<BGSInventoryItem **>(&apItem),
                             &arEntry, ref};
      FUN_140b2c350(&comp->parents, &visitor);
      shouldShowASlot = !shown;
    }
    if (!menu->flagX && shouldShowASlot)
      entryObj.SetMember("filterFlag", Value(0));
    if (menu->flagX) {
      Value filterFlagVal(0);
      entryObj.GetMember("filterFlag", &filterFlagVal);
      filterFlagVal = Value(filterFlagVal.GetInt() & ~1);
      entryObj.SetMember("filterFlag", filterFlagVal);
    }
    list.PushBack(entryObj);
  }
  ++counter;
  return 1;
}
}   // namespace f4m_140b26e90
