// src/f4staging/f4blk_140bb0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bb05d0
namespace f4m_140bb05d0 {
class Actor;
class TESAmmo;
class EnchantmentItem;
class ActorValueInfo;
class TESObjectWEAP;
class TESForm {
public:
  virtual ~TESForm();
  char pad[0x12];
  unsigned char formType;
};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *pEnchantment;
};
struct EnchTuple {
  EnchantmentItem *item;
  unsigned value;
};
struct TupleArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  EnchTuple *begin() const {
    return empty() ? 0 : static_cast<EnchTuple *>(data);
  }
  EnchTuple *end() const {
    return empty() ? 0 : static_cast<EnchTuple *>(data) + size;
  }
};
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  EnchantmentItem **begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  EnchantmentItem **end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
struct HolderPtr;
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
    void *other[6];
    PtrArray *(*enchantments)(TBO_InstanceData *);
  } *methods;
  long refs;
  char pad[0x5c];
  TESAmmo *ammo;
  char pad2[0x28];
  HolderPtr *ppHolder;
  char pad3[0x10];
  TupleArray *damageTypes;
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
struct Holder {
  char pad[0xe8];
  TESForm *form;
  TESForm *QForm() const { return form; }
};
struct HolderPtr {
  Holder *p;
  Holder *Get() const { return p; }
};
class TESObjectWEAP : public TESForm {
public:
  char pad1[0x1e0];
  TESAmmo *ammo;
  char pad2[0x28];
  HolderPtr *ppHolder;
  TBO_InstanceData *instance() {
    struct Methods {
      void *formMethods[87];
      TBO_InstanceData *(*get)(TESObjectWEAP *);
    };
    return (*reinterpret_cast<Methods **>(this))->get(this);
  }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    if (spInstanceData)
      spInstanceData->release();
  }
};
struct WeapArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct DmgEntry {
  unsigned key;
  float value;
};
struct DmgArray {
  void *heap;
  DmgEntry *buffer;
  unsigned allocSize;
  unsigned pad;
  unsigned size;
};
extern float FUN_140661c40(void *, const TESAmmo *, float);
extern unsigned FUN_140bb1c80(void *self, TESObjectWEAP *, unsigned);
struct ActorValue {
  char pad[0xa8];
  ActorValueInfo *info;
};
extern ActorValue &FUN_14006b1f0();
extern unsigned FUN_140af15e0(const ActorValueInfo &);
extern unsigned FUN_140af1660();
extern bool FUN_140560d00(int, Actor *, ...);
extern Actor *DAT_145aa4388;
extern const float DAT_142c4caf0;

struct EnchLambda {
  BGSObjectInstance &inst;
  float &mult;
  float &fdamage;
  DmgArray (&damages)[4];
  unsigned &idx;
};
struct EnchLambda2 {
  DmgArray (&damages)[4];
  unsigned &idx;
};
extern int FUN_140bb0a60(EnchLambda *, EnchantmentItem *, unsigned);
extern int FUN_140bb0bc0(EnchLambda2 *, EnchantmentItem *);

struct lambda_699499244ecfb084a60abfa49fb3b0d2 {
  WeapArray (&weapons)[4];
  unsigned &idx;
  unsigned &counter;
  DmgArray (&damages)[4];
  int operator()(TESForm *apObj) const;
};
// src: PC_PDB_2019 0x140bb05d0
int lambda_699499244ecfb084a60abfa49fb3b0d2::operator()(TESForm *apObj) const {
  if (apObj->formType == 0x2b) {
    TBO_InstanceData *data = static_cast<TESObjectWEAP *>(apObj)->instance();
    BGSObjectInstance weapInstance(apObj, data);
    float generalDamageMult = 1.0f;
    float fdamage = FUN_140661c40(
        &weapInstance,
        weapInstance.spInstanceData
            ? weapInstance.spInstanceData->ammo
            : static_cast<TESObjectWEAP *>(weapInstance.pObject)->ammo,
        1.0f);
    FUN_140bb1c80(&weapons[idx], static_cast<TESObjectWEAP *>(apObj), counter);
    float adamage = fdamage < 0.0f ? -fdamage : fdamage;
    if (adamage > DAT_142c4caf0) {
      unsigned pos = FUN_140af15e0(*FUN_14006b1f0().info);
      DmgArray &arr = damages[idx];
      unsigned found = ~0u;
      for (unsigned i = 0; i < arr.size && found == ~0u; ++i)
        if (pos == arr.buffer[i].key)
          found = i;
      if (counter++ != 0) {
        unsigned n = FUN_140af1660();
        damages[idx].buffer[n].value += fdamage;
      } else if (found != ~0u) {
        damages[idx].buffer[found].value += fdamage;
      }
    }
    FUN_140560d00(0x23, DAT_145aa4388, &weapInstance, 0, &generalDamageMult);
    TupleArray *damageList = data->damageTypes;
    EnchLambda forEachEnchantment = {weapInstance, generalDamageMult, fdamage,
                                     damages, idx};
    if (damageList) {
      for (EnchTuple &t : *damageList)
        if (!FUN_140bb0a60(&forEachEnchantment, t.item, t.value))
          break;
    }
    EnchLambda2 forEachEnchant2 = {damages, idx};
    TESEnchantableForm *ench = dynamic_cast<TESEnchantableForm *>(weapInstance.pObject);
    if (ench) {
      PtrArray *list = data->methods->enchantments(data);
      if (list) {
        for (EnchantmentItem *item : *list)
          if (FUN_140bb0bc0(&forEachEnchant2, item) != 1)
            break;
      }
      FUN_140bb0bc0(&forEachEnchant2, ench->pEnchantment);
    }
    TESObjectWEAP *weap = static_cast<TESObjectWEAP *>(apObj);
    Holder *h;
    if (data->ppHolder)
      h = data->ppHolder->Get();
    else if (weap->ppHolder)
      h = weap->ppHolder->Get();
    else
      h = 0;
    TESForm *f = h ? h->QForm() : 0;
    if (f) {
      TESEnchantableForm *e2 = dynamic_cast<TESEnchantableForm *>(f);
      if (e2)
        FUN_140bb0bc0(&forEachEnchant2, e2->pEnchantment);
    }
  }
  return 1;
}
}   // namespace f4m_140bb05d0

// @f4 0x140bb0bc0
namespace f4m_140bb0bc0 {
class TESForm;
class EffectItem;

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // 08
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }
    TESForm* pObject;                    // 00
    TBO_InstanceData* spInstanceData;    // 08
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : pPosition(0) {}
    T& operator*() const { return *pPosition; }
    BSTArrayIterator& operator++() { ++pPosition; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pPosition != arOther.pPosition; }
    T* pPosition;
};

template <class T>
class EffectArray {   // BSTArray<EffectItem*, BSTArrayHeapAllocator>
public:
    BSTArrayIterator<T> begin() const { BSTArrayIterator<T> kIt; if (uiSize) kIt.pPosition = pData; return kIt; }
    BSTArrayIterator<T> end() const { BSTArrayIterator<T> kIt; if (uiSize) kIt.pPosition = pData + uiSize; return kIt; }
    T* pData;           // 00
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;    // 10
};

class MagicItem {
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
    EffectArray<EffectItem*> listOfEffects;   // 98
};

struct EffectVisitor {
    uint32_t FUN_140bb0cd0(EffectItem* apEffect);   // per-effect visit
    BGSObjectInstance* pInstance;   // 00
    BGSObjectInstance* pNone;       // 08
    uint64_t uiData0;               // 10
    uint64_t uiData8;               // 18
};

class MagicItemVisitor {
public:
    uint32_t FUN_140bb0bc0(MagicItem* apItem);
    uint64_t uiData0;   // 00
    uint64_t uiData8;   // 08
};

// Visits every effect of a magic item with an object instance of the item.
uint32_t MagicItemVisitor::FUN_140bb0bc0(MagicItem* apItem) {
    BGSObjectInstance kInstance(reinterpret_cast<TESForm*>(apItem), 0);
    BGSObjectInstance kNone(0, 0);
    if (apItem) {
        EffectVisitor kVisitor = { &kInstance, &kNone, uiData0, uiData8 };
        for (EffectItem* pEffect : apItem->listOfEffects) {
            if (kVisitor.FUN_140bb0cd0(pEffect) != 1)
                break;
        }
    }
    return 1;
}
}   // namespace f4m_140bb0bc0
