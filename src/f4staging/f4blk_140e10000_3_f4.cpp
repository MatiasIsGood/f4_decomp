// src/f4staging/f4blk_140e10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140e13090
namespace f4m_140e13090 {
class Actor;
class BGSDefaultObjectManager;
class BGSInventoryItem;
class BSReadWriteLock;
class EnchantmentItem;
class ExtraDataList;
class MagicItem;
class TBO_InstanceData;
class TESActorBase;
extern class TESActorBase *FUN_140d702a0(Actor const *self);
extern void FUN_140078140(MagicItem *self);
extern void FUN_141b10930(BSReadWriteLock *self);
extern bool FUN_1401a6c20(BGSInventoryItem const *self,
                          unsigned int auiStackID);
extern class TBO_InstanceData *FUN_14008a430(ExtraDataList const *self);
extern class EnchantmentItem *FUN_140098fd0(ExtraDataList const *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
class TESForm {
public:
  virtual ~TESForm();
};
class MagicItem : public TESForm {
public:
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  virtual void FormMethod74();
  virtual void FormMethod75();
  virtual void FormMethod76();
  virtual void FormMethod77();
  virtual void FormMethod78();
  virtual void FormMethod79();
  virtual void FormMethod80();
  virtual void FormMethod81();
  virtual void FormMethod82();
  virtual void FormMethod83();
  virtual void FormMethod84();
  virtual void FormMethod85();
  virtual void FormMethod86();
  virtual void FormMethod87();
  virtual void FormMethod88();
  virtual void FormMethod89();
  virtual void FormMethod90();
  virtual void FormMethod91();
  virtual void FormMethod92();
  virtual void FormMethod93();
  virtual void FormMethod94();
  virtual void FormMethod95();
  virtual void FormMethod96();
  virtual void FormMethod97();
  virtual void FormMethod98();
  virtual void FormMethod99();
  virtual void FormMethod100();
  virtual void FormMethod101();
  virtual void FormMethod102();
  virtual int GetSpellType() const;
  virtual void SetSpellType(int);
  virtual int GetCastingType() const;
  virtual void SetCastingType(int);
  virtual int GetDelivery() const;
};
class SpellItem : public MagicItem {};
class EnchantmentItem : public MagicItem {};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct SpellData {
  SpellItem **spells;
  void *leveledSpells;
  void *shouts;
  unsigned numSpells;
  SpellItem *GetSpell(unsigned i) const {
    return i < numSpells ? spells[i] : 0;
  }
};
class TESActorBase {
public:
  unsigned char components[0xf0];
  SpellData *spellData;
};
class TESRace {
public:
  unsigned char components[0x50];
  SpellData *spellData;
};
template <class T> struct ArrayIterator {
  T *ptr;
  ArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  ArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const ArrayIterator &r) const { return ptr != r.ptr; }
};
template <class T> struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArrayIterator<T> begin() const {
    if (!size)
      return ArrayIterator<T>(0);
    return ArrayIterator<T>(static_cast<T *>(data));
  }
  ArrayIterator<T> end() const {
    return ArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size);
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual void InstanceMethod1();
  virtual void InstanceMethod2();
  virtual void InstanceMethod3();
  virtual void InstanceMethod4();
  virtual void InstanceMethod5();
  virtual void InstanceMethod6();
  virtual ItemArray<EnchantmentItem *> *GetEnchantmentArray() const;
};
class BGSInventoryItem {
public:
  struct Stack {
    unsigned char stackData[24];
    ExtraDataList *extra;
    ExtraDataList *GetExtraData() const { return extra; }
  };
  TESForm *object;
  Stack *stackData;
};
class BSReadWriteLock {
  unsigned writerThread, lockCount;
};
struct BSReadLockGuard {
  BSReadWriteLock *lock;
  BSReadLockGuard(BSReadWriteLock &value) : lock(&value) {
    FUN_141b10930(lock);
  }
  ~BSReadLockGuard() {
    if (lock)
      FUN_141b10bf0(lock);
  }
};
class BGSInventoryList {
public:
  unsigned char header[0x58];
  ItemArray<BGSInventoryItem> data;
  void *inventoryState;
  BSReadWriteLock lock;
};
class BGSDefaultObjectManager {
public:
  char header[0x20];
  TESForm *objects[364];
};
class Actor {
  unsigned char referenceData[0xf8];
  BGSInventoryList *inventoryList;
  unsigned char actorData[0x318];
  TESRace *pRace;

public:
  void PreloadPermanentMagic();
};
inline bool IsPermanentSpell(SpellItem *spell) {
  unsigned type = spell->GetSpellType();
  return type == 1 || type == 4 || type == 10;
}

// src: PC_PDB_2019 0x140e13090
void Actor::PreloadPermanentMagic() {
  for (unsigned i = 0;; ++i) {
    SpellData *data = FUN_140d702a0(this)->spellData;
    SpellItem *spell = data ? data->GetSpell(i) : 0;
    if (!spell)
      break;
    if (IsPermanentSpell(spell))
      FUN_140078140(spell);
  }
  if (TESRace *race = pRace) {
    for (unsigned i = 0;; ++i) {
      SpellData *data = race->spellData;
      SpellItem *spell = data ? data->GetSpell(i) : 0;
      if (!spell)
        break;
      if (IsPermanentSpell(spell))
        FUN_140078140(spell);
    }
  }
  if (BGSInventoryList *inventory = inventoryList) {
    BSReadLockGuard guard(inventory->lock);
    for (BGSInventoryItem &item : inventory->data) {
      if (!FUN_1401a6c20(&item, 0))
        continue;
      const TBO_InstanceData *original =
          FUN_14008a430(item.stackData->GetExtraData());
      ExtraDataList *extra = item.stackData->GetExtraData();
      TESEnchantableForm *enchantable =
          dynamic_cast<TESEnchantableForm *>(item.object);
      if (!enchantable)
        continue;
      const TBO_InstanceData *instance = original;
      if (!instance && extra)
        instance = FUN_14008a430(extra);
      if (instance) {
        if (ItemArray<EnchantmentItem *> *array =
                instance->GetEnchantmentArray()) {
          for (EnchantmentItem *enchantment : *array) {
            if (enchantment && !enchantment->GetCastingType() &&
                !enchantment->GetDelivery())
              FUN_140078140(enchantment);
          }
        }
      }
      EnchantmentItem *enchantment = enchantable->formEnchanting;
      if (!enchantment && extra)
        enchantment = FUN_140098fd0(extra);
      if (enchantment && !enchantment->GetCastingType() &&
          !enchantment->GetDelivery())
        FUN_140078140(enchantment);
    }
  }
  if (TESForm *form = FUN_14006b2a0().objects[18]) {
    SpellItem *spell = dynamic_cast<SpellItem *>(form);
    if (spell && IsPermanentSpell(spell))
      FUN_140078140(spell);
  }
}
}   // namespace f4m_140e13090

// @f4 0x140e13e10
namespace f4m_140e13e10 {
class TESForm {
public:
    virtual ~TESForm();

    enum FormType { kSpell = 0x19 };
    unsigned int GetFormID() const { return formID; }
    unsigned char GetFormType() const { return formType; }

private:
    const void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

namespace MagicSystem {
enum SpellType { kPower = 2, kLesserPower = 3 };
}

class MagicItem : public TESForm {
public:
    MagicSystem::SpellType GetSpellType() const
    {
        typedef MagicSystem::SpellType (*Getter)(const MagicItem*);
        const Getter* methods = *reinterpret_cast<const Getter* const*>(this);
        return methods[0x338 / sizeof(void*)](this);
    }
    void Preload();
    void Unload(bool force);
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

private:
    NiPointer& operator=(const NiPointer&);
    T* object;
};

class TESObjectREFR;
struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90& result);

// The resolver fills the owning reference held by this wrapper.
struct SmartPtr_14000ac90 {
    explicit SmartPtr_14000ac90(const unsigned int* handle)
    {
        ResolveHandle_14000ac90(handle, *this);
    }

    NiPointer<TESObjectREFR> reference;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    const unsigned int* GetValue() const { return &value; }

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    const unsigned int* GetValue() const { return handle.GetValue(); }

private:
    Handle handle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

namespace TESObjectREFR_Events {
void SendEquip(const NiPointer<TESObjectREFR>& reference, unsigned int formID, unsigned short uniqueID,
               unsigned int ownerID, bool equipped);
}

class Actor : public TESObjectREFR {
public:
    void SetSelectedPower(TESForm* power);

private:
    char precedingSelectedPower[0x410 - sizeof(TESObjectREFR)];
    TESForm* selectedPower;
};

// src: PC_PDB_2019 0x140e13e10
void Actor::SetSelectedPower(TESForm* power)
{
    if (selectedPower && selectedPower != power) {
        unsigned int formID = selectedPower->GetFormID();
        SmartPtr_14000ac90 reference(GetHandle().GetValue());
        TESObjectREFR_Events::SendEquip(reference.reference, formID, 0, 0, false);
    }

    if (power && power != selectedPower) {
        if (power->GetFormType() != TESForm::kSpell)
            return;
        MagicItem* spell = static_cast<MagicItem*>(power);
        bool isPower = spell->GetSpellType() == MagicSystem::kPower || spell->GetSpellType() == MagicSystem::kLesserPower;
        spell->Preload();
        if (!isPower)
            return;
    }

    if (selectedPower && !power && selectedPower->GetFormType() == TESForm::kSpell)
        static_cast<MagicItem*>(selectedPower)->Unload(true);
    selectedPower = power;
    if (power) {
        unsigned int formID = power->GetFormID();
        SmartPtr_14000ac90 reference(GetHandle().GetValue());
        TESObjectREFR_Events::SendEquip(reference.reference, formID, 0, 0, true);
    }
}
}   // namespace f4m_140e13e10
