// src/f4staging/f4blk_140af0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140af2dd0
namespace f4m_140af2dd0 {
class TESForm {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESAmmo;

struct RefCounted {
  virtual ~RefCounted() throw();
  mutable long refs;
};
class TBO_InstanceData : public RefCounted {};

class TESObjectWEAP : public TESBoundObject {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char weapData[0x68 - 0x10];
    TESAmmo *pAmmo;
  };
  char weapPad[0x198 - 0x1b];
  InstanceData weaponData; // +0x198: the base form's own instance data
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arOther) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arOther) throw() : BGSObjectInstance(arOther) {}
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData) throw() : BGSObjectInstance(apObject, apInstanceData) {}
};

class ExtraDataList {
public:
  float GetHealthPerc() const throw();
};

class BGSInventoryItem {
public:
  class Stack : public RefCounted {
  public:
    Stack *pNextStack;
    ExtraDataList *pExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackData;
  TBO_InstanceData *GetInstanceData(unsigned int auiStackID) const throw();
  const Stack *GetStackAt(unsigned int auiIndex) const throw();
};

class CombatFormulas {
public:
  static float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, const TESAmmo *apAmmo,
                                      float aCondition) throw();
};

namespace nsInventoryUserUIInterface {
float GetInventoryDisplayDamageHelper(const BGSInventoryItem &arItem, unsigned int aStackID);
}

// src: PC_PDB_2019 0x140af2dd0
float nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(const BGSInventoryItem &arItem, unsigned int aStackID) {
  TESBoundObject *pObject = arItem.pObject;
  BGSObjectInstance objInst(pObject, arItem.GetInstanceData(aStackID));
  BGSObjectInstanceT<TESObjectWEAP> weapInst(arItem.pObject->formType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(objInst) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
  const TESAmmo *pAmmo = arItem.pObject->formType == 0x2c ? reinterpret_cast<TESAmmo *>(objInst.pObject) : 0;
  float fCondition = arItem.GetStackAt(aStackID) ? arItem.GetStackAt(aStackID)->pExtra->GetHealthPerc() : 1.0f;
  if (weapInst.pObject && !pAmmo) {
    if (weapInst.pInstanceData)
      pAmmo = static_cast<TESObjectWEAP::InstanceData *>(weapInst.pInstanceData)->pAmmo;
    else
      pAmmo = static_cast<TESObjectWEAP *>(weapInst.pObject)->weaponData.pAmmo;
  }
  return CombatFormulas::GetWeaponDisplayDamage(weapInst, pAmmo, fCondition);
}
}   // namespace f4m_140af2dd0
