// src/f4staging/f4blk_140c00000_b_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <cmath>

// @f4 0x140c0b0d0
namespace f4m_140c0b0d0 {
class TESForm;
class ActorValueInfo;
class ExtraDataList;
template <class K, class V> struct BSTTuple {
  K key;
  V value;
};
template <class T> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const { return !size ? 0 : static_cast<T *>(data); }
  T *end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
extern char DAT_142c49db8[], DAT_142c496c8[];
extern bool FUN_141b10e10(BSTArrayBase *, void *, void *, unsigned, unsigned, unsigned) throw();
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned capacity;
  unsigned allocatorState;
  BSTArrayBase base;
  struct Functor {
    const void *vtable;
    BSScrapArray *allocator;
  };
  __forceinline void InsertSorted(const T &entry) {
    unsigned index = ~0u;
    if (!base.size)
      index = 0;
    else {
      int low = 0, high = base.size - 1;
      while (low <= high && index == ~0u) {
        unsigned mid = low + ((high - low) >> 1);
        if (entry.key <= data[mid].key) {
          if (data[mid].key > entry.key)
            high = mid - 1;
          else
            index = mid;
        } else
          low = mid + 1;
      }
      if (index == ~0u)
        index = low;
    }
    if (index != ~0u) {
      bool added;
      {
        Functor functor = {DAT_142c49db8, this};
        added = FUN_141b10e10(&base, &functor, data, capacity, index, sizeof(T));
        functor.vtable = DAT_142c496c8;
      }
      if (added) {
        T *dest = data + index;
        if (dest) {
          dest->key = entry.key;
          dest->value = entry.value;
        }
      }
    }
  }
  void AddDamage(unsigned key, const float &damage) {
    unsigned index = ~0u;
    for (unsigned i = 0; i < base.size && index == ~0u; ++i)
      if (key == data[i].key)
        index = i;
    if (index != ~0u)
      data[index].value += damage;
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
  char flags[0x24];
  ItemArray<BSTTuple<TESForm *, unsigned>> *pDamageTypesA;
  char attributes[0x1c];
  unsigned short usRating;
};
class TESForm {
public:
  struct Methods {
    void *slots[87];
    TBO_InstanceData *(*getData)(const TESForm *);
  } *methods;
  char formInfo[0x12];
  unsigned char formType;
};
class TESObjectARMO : public TESForm {
public:
  char armorInfo[0x284];
  unsigned short usRating;
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    char link[0x18];
    ExtraDataList *spExtra;
  };
  TESObjectARMO *pObject;
  Stack *spStackData;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
};
class ActorValue {
public:
  char beforeArmorPerks[0x38];
  ActorValueInfo *pARMOR_PERKS;
  char beforeDamageResistance[0x68];
  ActorValueInfo *pDAMAGE_RESISTANCE;
};
class Actor {
public:
  char referenceData[0x58];
  struct Owner {
    virtual ~Owner();
    virtual float get(ActorValueInfo *);
  } values;
};
extern Actor *DAT_145aa4388;
extern ActorValue &FUN_14006b1f0();
extern TBO_InstanceData *FUN_14008a430(const ExtraDataList *);
extern unsigned FUN_140af1660();

extern float FUN_14008b320(const ExtraDataList *);
extern float FUN_140665150(float, const TESObjectARMO *, const TBO_InstanceData *);
extern bool FUN_140560d00(int, Actor *, ...);
extern unsigned FUN_140af15e0(const ActorValueInfo &);
extern char DAT_142c49db8[], DAT_142c496c8[];

typedef BSTTuple<unsigned, float> Resistance;
typedef BSScrapArray<Resistance> ResistArray;
struct VisitResistance {
  float &rating;
  float &scale;
  ResistArray &resistances;
};
extern int FUN_140c12330(const VisitResistance *, TESForm *, unsigned);
struct ScrapFunctor {
  const void *table;
  void *allocator;
  ~ScrapFunctor() { table = DAT_142c496c8; }
};

namespace PipboyInventoryUtils {
// src: PC_PDB_2019 0x140c0b0d0
void FillResistTypeInfo(const BGSInventoryItem &arItem, const BGSInventoryItem::Stack *apStack,
                        ResistArray &aResistValuesPerType, float aScale) {
  TESObjectARMO *armor = arItem.pObject;
  if (!armor || armor->formType != 0x1d)
    return;
  TBO_InstanceData *data = apStack ? FUN_14008a430(apStack->spExtra) : 0;
  if (!data)
    data = armor->methods->getData(armor);
  BGSObjectInstance instance(armor, data);
  float farmorRating = -1;
  Actor *player = DAT_145aa4388;
  ActorValueInfo *perks = FUN_14006b1f0().pARMOR_PERKS;
  float multiplier = player->values.get(perks);
  if (multiplier == 0)
    multiplier = 1;
  if (!aResistValuesPerType.base.size && FUN_140af1660()) {
    unsigned key = 1;
    do {
      Resistance entry = {key, 0};
      aResistValuesPerType.InsertSorted(entry);
    } while (++key - 1 < FUN_140af1660());
  }
  ExtraDataList *extra = arItem.spStackData->spExtra;
  float health = FUN_14008b320(extra);
  float bonus = FUN_140665150(health > 1 ? health : 1, armor, FUN_14008a430(extra));
  float raw = ((data ? data->usRating : armor->usRating) + bonus) * multiplier;
  float rounded = static_cast<float>(static_cast<int>(raw));
  farmorRating = rounded - raw >= 0 ? rounded : rounded + 1;
  FUN_140560d00(0x55, DAT_145aa4388, &instance, &farmorRating);
  if ((farmorRating < 0 ? -farmorRating : farmorRating) > 0.0001f) {
    unsigned key = FUN_140af15e0(*FUN_14006b1f0().pDAMAGE_RESISTANCE);
    unsigned index = ~0u;
    for (unsigned i = 0; i < aResistValuesPerType.base.size && index == ~0u; ++i)
      if (key == aResistValuesPerType.data[i].key)
        index = i;
    if (index != ~0u)
      aResistValuesPerType.data[index].value += farmorRating * aScale;
  }
  if (data) {
    VisitResistance visit = {farmorRating, aScale, aResistValuesPerType};
    ItemArray<BSTTuple<TESForm *, unsigned>> *types = data->pDamageTypesA;
    if (types) {
      for (auto it = types->begin(), end = types->end(); it != end; ++it)
        if (!FUN_140c12330(&visit, it->key, it->value))
          break;
    }
  }
}
} // namespace PipboyInventoryUtils
}   // namespace f4m_140c0b0d0
