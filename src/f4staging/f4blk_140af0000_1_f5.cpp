// src/f4staging/f4blk_140af0000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x140af1350
namespace f4m_140af1350 {
class TESForm;
class TBO_InstanceData;
class Actor;
class BGSInventoryInterface;
class BGSInventoryItem;
class BGSObjectInstance;

extern const BGSInventoryItem *FUN_1401a3650(const BGSInventoryInterface *self, const unsigned int &arHandleID);
extern float FUN_140af2dd0(const BGSInventoryItem &arItem, unsigned int aStackID);
extern int FUN_1401a7550(const BGSInventoryItem *self, unsigned int auiStackID, bool abScale);
extern bool FUN_1401a6c20(const BGSInventoryItem *self, unsigned int auiStackID);
extern float FUN_140d97160(const Actor *self, const BGSInventoryItem &arItem, unsigned int auiStackID);
extern void FUN_1402f7b50(BGSObjectInstance *, TESForm *, TBO_InstanceData *);

extern BGSInventoryInterface *DAT_1458d4980;
extern Actor *DAT_145aa4388;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class TESForm {
public:
  virtual void v0();
  char pad8[0x1a - 8];
  unsigned char cFormType;
};

class TESBoundObject : public TESForm {
public:
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual unsigned v71();
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *obj, TBO_InstanceData *data) { FUN_1402f7b50(this, obj, data); }
  ~BGSObjectInstance() {
    TBO_InstanceData *previous = spInstanceData;
    if (previous && _InterlockedDecrement(&previous->refCount) == 0)
      delete previous;
  }
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
};

class InventoryUserUIInterfaceEntry {
public:
  unsigned int handleID;
  unsigned int pad4;
  unsigned int capacity;
  unsigned int size;
  unsigned short *data;
  unsigned int GetStackID() const { return *((capacity & 0x80000000u) ? (const unsigned short *)&data : data); }
};

namespace InventoryUserUIUtils {
class TheBestFunctor {
public:
  void StoreBest(const InventoryUserUIInterfaceEntry *&arStoredInfo, const InventoryUserUIInterfaceEntry &arNewEntry);
};
}

// src: PC_PDB_2019 0x140af1350
void InventoryUserUIUtils::TheBestFunctor::StoreBest(const InventoryUserUIInterfaceEntry *&arStoredInfo, const InventoryUserUIInterfaceEntry &arNewEntry) {
  float storedDamage = FLT_MIN;
  float newDamage = FLT_MIN;
  int storedValue = 0;
  int newValue = 0;
  if (arStoredInfo) {
    const BGSInventoryItem *item = FUN_1401a3650(DAT_1458d4980, arStoredInfo->handleID);
    if (item) {
      unsigned int stackID = arStoredInfo->GetStackID();
      TESBoundObject *object = item->object;
      switch ((int)object->cFormType) {
      case 0x1d: {
        BGSObjectInstance instance(object, 0);
        object->v71();
        FUN_1401a6c20(item, stackID);
        float rating = FUN_140d97160(DAT_145aa4388, *item, 0xFFFFFFFF);
        int whole = (int)rating;
        storedDamage = (float)(whole + (rating - (float)whole >= 0.5f));
        storedValue = FUN_1401a7550(item, stackID, false);
        break;
      }
      case 0x2b:
        storedDamage = FUN_140af2dd0(*item, stackID);
        storedValue = FUN_1401a7550(item, stackID, false);
        break;
      case 0x2c:
        storedDamage = FUN_140af2dd0(*item, stackID);
        storedValue = FUN_1401a7550(item, stackID, false);
        break;
      }
    }
  }
  {
    const BGSInventoryItem *item = FUN_1401a3650(DAT_1458d4980, arNewEntry.handleID);
    if (item) {
      unsigned int stackID = arNewEntry.GetStackID();
      TESBoundObject *object = item->object;
      switch ((int)object->cFormType) {
      case 0x1d: {
        BGSObjectInstance instance(object, 0);
        object->v71();
        FUN_1401a6c20(item, stackID);
        float rating = FUN_140d97160(DAT_145aa4388, *item, 0xFFFFFFFF);
        int whole = (int)rating;
        newDamage = (float)(whole + (rating - (float)whole >= 0.5f));
        newValue = FUN_1401a7550(item, stackID, false);
        break;
      }
      case 0x2b:
        newDamage = FUN_140af2dd0(*item, stackID);
        newValue = FUN_1401a7550(item, stackID, false);
        break;
      case 0x2c:
        newDamage = FUN_140af2dd0(*item, stackID);
        newValue = FUN_1401a7550(item, stackID, false);
        break;
      }
    }
  }
  if (!arStoredInfo || storedDamage < newDamage || (storedDamage == newDamage && storedValue < newValue))
    arStoredInfo = &arNewEntry;
}
}   // namespace f4m_140af1350

// @f4 0x140af17c0
namespace f4m_140af17c0 {
// src: PC_PDB_2019 0x140af17c0 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types)

// src: PC_PDB_2019 0x141b42900 (class BSFixedStringCS and QString); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value;

        // src: PDB 1.10.155 (class Movie)
        class Movie
        {
        };

        // src: PDB 1.10.155 (class MovieImpl: the movie the script values belong to)
        class MovieImpl : public Movie
        {
        };

        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                virtual ~ObjectInterface();

                bool SetMember(void*, const char*, const Value&, bool);
                bool PushBack(void*, const Value&);
                void ObjectRelease(Value*, void*);

                MovieImpl* GetMovieImpl() const { return pMovieRoot; }

            protected:
                MovieImpl* pMovieRoot;
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Int = 3,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(long aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = aiValue; }
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsInt() const { return GetType() == VT_Int; }
            bool IsUInt() const { return GetType() == VT_UInt; }
            bool IsNumber() const { return GetType() == VT_Number; }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            long GetInt() const { return mValue.IValue; }
            unsigned long GetUInt() const { return mValue.UIValue; }
            double GetNumber() const { return mValue.NValue; }

            Movie* GetMovie() const { return pObjectInterface->GetMovieImpl(); }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool PushBack(const Value& arValue)
            {
                return pObjectInterface->PushBack(mValue.pData, arValue);
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                const char* pString;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// Scaleform::GFx::Movie::CreateObject (src: PDB 1.10.155): the shared map has no name at this address.
void FUN_1420ff480(Scaleform::GFx::Movie* apMovie, Scaleform::GFx::Value* apValue, const char* apClassName, const Scaleform::GFx::Value* apArgs, unsigned int auiArgCount);

// src: PC_PDB_2019 0x140c0b750 (GetComparisonDiff); src: PDB 1.10.155 (the enumerators of COMPARISON_DIFF)
namespace PipboyInventoryUtils
{
    enum COMPARISON_DIFF
    {
        CD_WORSE_3 = -3,
        CD_WORSE_2 = -2,
        CD_WORSE_1 = -1,
        CD_EQUAL = 0,
        CD_BETTER_1 = 1,
        CD_BETTER_2 = 2,
        CD_BETTER_3 = 3
    };

    COMPARISON_DIFF GetComparisonDiff(float, float);
}

namespace IUUIIUtils
{
    void AddItemCardInfoEntry(Scaleform::GFx::Value& arArray, Scaleform::GFx::Value& aNewEntry, const BSFixedStringCS& aTextID, Scaleform::GFx::Value& aValue, float aDifference, float aTotalDamage, float aCompareDamage);
}

// src: PC_PDB_2019 0x140af17c0
void IUUIIUtils::AddItemCardInfoEntry(Scaleform::GFx::Value& arArray, Scaleform::GFx::Value& aNewEntry, const BSFixedStringCS& aTextID, Scaleform::GFx::Value& aValue, float aDifference, float aTotalDamage, float aCompareDamage)
{
    FUN_1420ff480(arArray.GetMovie(), &aNewEntry, 0, 0, 0);
    aNewEntry.SetMember("text", aTextID.QString());
    aNewEntry.SetMember("value", aValue);
    aNewEntry.SetMember("difference", aDifference);

    if (aValue.IsNumber())
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::GetComparisonDiff(aTotalDamage != FLT_MAX ? aTotalDamage : static_cast<float>(aValue.GetNumber()),
                                                                                                  aTotalDamage != FLT_MAX ? aCompareDamage : static_cast<float>(aValue.GetNumber() - aDifference))));
    else if (aValue.IsInt())
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::GetComparisonDiff(aTotalDamage != FLT_MAX ? aTotalDamage : static_cast<float>(aValue.GetInt()),
                                                                                                  aTotalDamage != FLT_MAX ? aCompareDamage : aValue.GetInt() - aDifference)));
    else if (aValue.IsUInt())
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::GetComparisonDiff(aTotalDamage != FLT_MAX ? aTotalDamage : static_cast<float>(aValue.GetUInt()),
                                                                                                  aTotalDamage != FLT_MAX ? aCompareDamage : aValue.GetUInt() - aDifference)));
    else
        aNewEntry.SetMember("diffRating", static_cast<long>(PipboyInventoryUtils::CD_EQUAL));

    arArray.PushBack(aNewEntry);
}
}   // namespace f4m_140af17c0
