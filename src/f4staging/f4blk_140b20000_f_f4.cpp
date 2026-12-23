// src/f4staging/f4blk_140b20000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "Scaleform_GFx_Value.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <string.h>

// @f4 0x140b2f010
namespace f4m_140b2f010 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        class ArrVisitor {
        public:
            virtual ~ArrVisitor();
            virtual void Visit(unsigned int index, const Value& value) = 0;
        };

        void ObjectAddRef(Value* value, void* object);
    };

    enum ValueType { VTC_ManagedBit = 0x40 };
    union ValueUnion {
        void* pData;
    };

    Value(const Value& other)
        : pObjectInterface(0), Type(other.Type), mValue(other.mValue), DataAux(other.DataAux)
    {
        if (other.IsManagedValue()) {
            pObjectInterface = other.pObjectInterface;
            pObjectInterface->ObjectAddRef(this, mValue.pData);
        }
    }

private:
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};

}
}

namespace {
using Scaleform::GFx::Value;

class RemoveUsedCountFunc : public Value::ObjectInterface::ArrVisitor {
public:
    RemoveUsedCountFunc(Value& arCategoryObject, Value& aEntryList, unsigned int auiFormID,
                        unsigned int auiCurrentlyProvided, int aiFilter);
    virtual ~RemoveUsedCountFunc();
    virtual void Visit(unsigned int index, const Value& value);

private:
    Value categoryObject;
    Value entryList;
    unsigned int formID;
    unsigned int currentlyProvided;
    int filter;
};

// src: PC_PDB_2019 0x140b2f010
RemoveUsedCountFunc::RemoveUsedCountFunc(Value& arCategoryObject, Value& aEntryList,
                                         unsigned int auiFormID, unsigned int auiCurrentlyProvided,
                                         int aiFilter)
    : categoryObject(arCategoryObject), entryList(aEntryList), formID(auiFormID),
      currentlyProvided(auiCurrentlyProvided), filter(aiFilter)
{
}
}
}   // namespace f4m_140b2f010

// @f4 0x140b2f4b0
namespace f4m_140b2f4b0 {
void FUN_140b2f310(void*);
void FUN_1420f16d0(void*);

struct BSGFxShaderFXTarget
{
    uint8_t pad[0xb0];
    ~BSGFxShaderFXTarget()
    {
        FUN_1420f16d0(this);
    }
};

struct FXExamineSubMenu : BSGFxShaderFXTarget
{
    BSGFxShaderFXTarget m_b0;
};

struct ShowingFeaturedItemVaultBoyEventSource
{
    uint8_t pad[0x18];
    ~ShowingFeaturedItemVaultBoyEventSource()
    {
        FUN_140b2f310(this);
    }
};

struct FXExamineMenu : BSGFxShaderFXTarget
{
    FXExamineSubMenu InventoryBase_mc;
    BSGFxShaderFXTarget PerkPanel0_mc;
    BSGFxShaderFXTarget PerkPanel1_mc;
    BSGFxShaderFXTarget FeaturedItemVaultboy_mc;
    BSGFxShaderFXTarget ItemName_tf;
    BSGFxShaderFXTarget LegendaryItemDescription_tf;
    BSGFxShaderFXTarget InventoryBracketBase_mc;
    BSGFxShaderFXTarget ModSlotBracketBase_mc;
    BSGFxShaderFXTarget ModBracketBase_mc;
    BSGFxShaderFXTarget ItemCardList_mc;
    BSGFxShaderFXTarget CurrentModsBase_mc;
    uint8_t timers[0x28];
    ShowingFeaturedItemVaultBoyEventSource ShowingFeaturedItemVaultBoy;

    ~FXExamineMenu();
};

FXExamineMenu::~FXExamineMenu()
{
}
}   // namespace f4m_140b2f4b0

// @f4 0x140b2f8f0
namespace f4m_140b2f8f0 {
extern const char DAT_142d1a3c0[]; // filterFlag
using Scaleform::GFx::Movie;
using Scaleform::GFx::Value;

class BGSInventoryItem {
public:
  struct Stack {
    char referenceData[16];
    Stack *spNextStack;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    unsigned count;
  };
  TESForm *object;
  Stack *spStackData;

  struct SumCount {
    unsigned &count;
    bool operator()(const Stack &s) const {
      count += s.count;
      return true;
    }
  };
  template <class F> void ForEachStack(const F &f) const {
    bool keepGoing = true;
    for (const Stack *stack = spStackData; keepGoing && stack; stack = stack->spNextStack)
      keepGoing = f(*stack);
  }
  void sumCount(unsigned &count) const {
    SumCount sum = {count};
    ForEachStack(sum);
  }
};
class TESObjectMISC : public TESForm {
public:
  char componentsAndModel[0x138];
  void *componentData;
};
extern const BGSInventoryItem::Stack *FUN_1401a7c70(BGSInventoryItem const *, unsigned);
extern bool FUN_1400989a0(ExtraDataList const *);
extern unsigned FUN_140154f60(void *, TESForm const *);
extern void FUN_1420db0e0(void *, void *, void *, unsigned, int);
extern bool FUN_1420a8060(void *, void *, const char *, Value *, bool);
extern void FUN_1420b9c80(void *, Value *, void *);
extern bool FUN_1420d05e0(void *, void *, const char *, const Value &, bool);
extern bool FUN_1420cfb60(void *, void *, unsigned, const Value &);
// This call passes a class name, an argument array and its size after the output value.
extern void FUN_1420ff480(Movie *, Value *, const char *, const Value *, unsigned);
extern const char *FUN_1401a6510(BGSInventoryItem const *, unsigned);
extern void FUN_1420ff050(Movie *, Value *);
extern bool FUN_1420c2970(void *, void *, const Value &);
extern const void *DAT_142d1c630[];
extern const void *DAT_142d1c0c0[];
static inline bool isManaged(const Value &v) {
  return ((static_cast<unsigned>(v.Type) >> 6) & 1) != 0;
}
static inline void release(Value &v) {
  if (isManaged(v)) {
    FUN_1420b9c80(v.pObjectInterface, &v, v.mValue.pData);
    v.pObjectInterface = 0;
  }
}
static inline void setUInt(Value &v, unsigned n) {
  release(v);
  v.Type = Value::VT_UInt;
  v.mValue.UIValue = n;
}
static inline bool isDisplay(const Value &v) {
  return (v.Type & Value::VTC_TypeMask) == Value::VT_DisplayObject;
}
static inline bool setMember(Value &v, const char *name, const Value &member) {
  return FUN_1420d05e0(v.pObjectInterface, v.mValue.pData, name, member, isDisplay(v));
}
static inline bool getMember(Value &v, const char *name, Value &member) {
  return FUN_1420a8060(v.pObjectInterface, v.mValue.pData, name, &member, isDisplay(v));
}
struct ScopedValue : Value {
  ScopedValue() {
    pObjectInterface = 0;
    Type = VT_Undefined;
  }
  ScopedValue(unsigned n) {
    pObjectInterface = 0;
    Type = VT_UInt;
    mValue.UIValue = n;
  }
  ~ScopedValue() {
    release(*this);
    Type = VT_Undefined;
  }
};
struct ArrayVisitor {
  const void **vtable;
  ~ArrayVisitor() { vtable = DAT_142d1c0c0; }
};
struct FindFormFunc : ArrayVisitor {
  ScopedValue result;
  TESForm *form;
  bool found;
  FindFormFunc(const BGSInventoryItem &item) : found(false) {
    vtable = DAT_142d1c630;
    form = item.object;
  }
};
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
class MiscItemFinder {
public:
  BSTArray<void *, BSScrapArrayAllocator> outItems;
  TESForm *component;
  Value *outArray;
  Movie *movie;
  unsigned total, accountedFor;
  BSContainer::ForEachResult operator()(BGSInventoryItem const &arItem);
};
}
// src: PC_PDB_2019 0x140b2f8f0
BSContainer::ForEachResult MiscItemFinder::operator()(BGSInventoryItem const &arItem) {
  if (!arItem.object || FUN_1400989a0(FUN_1401a7c70(&arItem, 0)->extra.pPtr))
    return BSContainer::Continue;
  unsigned count = 0;
  TESObjectMISC *misc = arItem.object && arItem.object->cFormType == 35
                            ? static_cast<TESObjectMISC *>(arItem.object)
                            : 0;
  TESForm *ingredient = component && component->cFormType == 8 ? component : 0;
  if (misc && ingredient) {
    unsigned amount = FUN_140154f60(misc->componentData, ingredient);
    if (amount) {
      arItem.sumCount(count);
      count *= amount;
    }
  } else if (arItem.object == component) {
    arItem.sumCount(count);
  }
  if (count) {
    ScopedValue obj;
    FindFormFunc find(arItem);
    FUN_1420db0e0(outArray->pObjectInterface, outArray->mValue.pData, &find, 0, -1);
    if (find.found) {
      ScopedValue tmpVal, tmpArray;
      getMember(find.result, DAT_142d1a3c0, tmpVal);
      setUInt(tmpVal, tmpVal.mValue.UIValue | (1u << total));
      setMember(find.result, DAT_142d1a3c0, tmpVal);
      getMember(find.result, "componentCountA", tmpArray);
      setUInt(tmpVal, count);
      FUN_1420cfb60(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
      setMember(find.result, "usedCount", tmpVal);
      accountedFor += tmpVal.mValue.UIValue;
    } else {
      FUN_1420ff480(movie, &obj, 0, 0, 0);
      ScopedValue tmpVal, tmpArray;
      setUInt(tmpVal, arItem.object->GetFormID());
      setMember(obj, "formID", tmpVal);
      const char *name = FUN_1401a6510(&arItem, 0);
      release(tmpVal);
      tmpVal.Type = Value::VT_String;
      tmpVal.mValue.pString = name;
      setMember(obj, "text", tmpVal);
      setUInt(tmpVal, FUN_1401a7c70(&arItem, 0)->count);
      setMember(obj, "invCount", tmpVal);
      accountedFor += count;
      setMember(obj, "usedCount", ScopedValue(count));
      setUInt(tmpVal, 1u << total);
      setMember(obj, DAT_142d1a3c0, tmpVal);
      setUInt(tmpVal, count);
      if (getMember(obj, "componentCountA", tmpArray)) {
        FUN_1420cfb60(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
      } else {
        FUN_1420ff050(movie, &tmpArray);
        FUN_1420cfb60(tmpArray.pObjectInterface, tmpArray.mValue.pData, total, tmpVal);
        setMember(obj, "componentCountA", tmpArray);
      }
      if (strlen(FUN_1401a6510(&arItem, 0)))
        FUN_1420c2970(outArray->pObjectInterface, outArray->mValue.pData, obj);
    }
  }
  return BSContainer::Continue;
}
}   // namespace f4m_140b2f8f0
