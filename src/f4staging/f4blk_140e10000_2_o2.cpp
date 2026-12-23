// src/f4staging/f4blk_140e10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"

// @f4 0x140e12040
namespace f4m_140e12040 {
class BSReadWriteLock;
class BGSInventoryItem;
class TESBoundObject;
extern void FUN_141b10930(BSReadWriteLock *) throw();
extern void FUN_141b10bf0(BSReadWriteLock *) throw();
extern BGSInventoryItem &FUN_1401a5f80() throw();
extern void FUN_141b11be0(void *) throw();
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern const void *DAT_142c52e70[];
struct SmallArrayFunctor {
  const void *const *vtable;
  void *allocator;
};

class BSReadWriteLock {
public:
  void LockForRead() { FUN_141b10930(this); }
  void UnlockRead() { FUN_141b10bf0(this); }
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
  ~BSAutoReadLock() {
    if (lock)
      lock->UnlockRead();
  }
  BSReadWriteLock *lock;
};

struct SmallAllocator16 {
  SmallAllocator16() {
    capacity = 0;
    local = 1;
  }
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[16];
  };
  void *GetData() { return local ? static_cast<void *>(buffer) : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
  SmallUIntArray() { FUN_141b10d00(this); }
  ~SmallUIntArray() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  void Push(const unsigned &item) {
    SmallArrayFunctor functor;
    functor.vtable = DAT_142c52e70;
    functor.allocator = static_cast<SmallAllocator16 *>(this);
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        4);
    if (index != 0xffffffff) {
      unsigned *slot = static_cast<unsigned *>(GetData()) + index;
      if (slot)
        *slot = item;
    }
  }
};

class BGSInventoryItem {
public:
  TESBoundObject *object;
  void *stack;
};
class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArrayHeapAllocator items;
  BSTArrayBase itemsBase;
  char pad6c[0x78 - 0x6c];
  BSReadWriteLock lock;
  struct Iterator {
    BGSInventoryItem *p;
    Iterator(BGSInventoryItem *item) : p(item) {}
    BGSInventoryItem &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &o) const { return p != o.p; }
  };
  Iterator begin() const {
    return !itemsBase.size ? 0 : static_cast<BGSInventoryItem *>(items.data);
  }
  Iterator end() const {
    return !itemsBase.size
               ? 0
               : static_cast<BGSInventoryItem *>(items.data) + itemsBase.size;
  }
};

struct RemoveItemData {
  RemoveItemData(TESBoundObject *object, int count)
      : object(object), count(count), reason(0), pOtherContainer(0),
        pDropLoc(0), pRotate(0) {}
  SmallUIntArray stackData;
  TESBoundObject *object;
  int count;
  unsigned reason;
  void *pOtherContainer;
  void *pDropLoc;
  void *pRotate;
};

class TESForm;
struct FormMethods {
  void *methods[48];
  bool (*IsMagicItem)(const TESForm *);
};
class TESForm {
public:
  const FormMethods *methods;
  char data[0x1a - 8];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
struct EffectItem {
  char effectData[16];
  TESForm *baseEffect;
};
class IngredientItem : public MagicItem {
public:
  char magicData[0x98 - 0x20];
  EffectItem **effects;
  char allocation[8];
  unsigned effectCount;
  char ingredientData[0x180 - 0xac];
  unsigned short knownEffects;
  void SetIngredientEffectLearned(unsigned) throw();
  unsigned AddIngredientUse(unsigned short) throw();
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct BGSObjectInstance {
  TESForm *object;
  TBO_InstanceData *instance;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instance;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
struct IsQuestObjectFunctor {
  TESBoundObject *pObj;
  unsigned uiStackID;
  bool bResult;
  int FUN_1401ab280(const BGSInventoryItem &) throw();
};
struct ItemVisitor {
  BGSInventoryItem *scratch;
  IsQuestObjectFunctor *functor;
};
class TESContainer {
public:
  void FUN_140e181f0(ItemVisitor &) throw();
};
class Actor;
class TESObjectREFR;
struct ObjectRefHandle {
  unsigned value;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle &other) : value(other.value) {}
};
struct ReferenceMethods {
  void *referenceMethods[109];
  void (*RemoveItem)(TESObjectREFR *, ObjectRefHandle *, RemoveItemData &);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char referenceData[0xf8 - 8];
  BGSInventoryList *pInventoryList;
  char extra[16];
  TESContainer *FUN_1404011f0() const throw();
  void FUN_140402290(MagicItem *, TESObjectREFR *, TESBoundObject *) throw();
};
class MagicTarget {
public:
  void *targetData;
  void StartSpell(MagicItem *) throw();
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
  void Eat(TESBoundObject *, unsigned) throw();
};
class PlayerCharacter : public Actor {
public:
  class ScopedInventoryChangeMessageContext {
    bool SuppressMessages, SuppressAudio;

  public:
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
extern PlayerCharacter *DAT_1459d6fd0;
extern const char *DAT_14372f668;
extern unsigned short DAT_1436cfe10;
extern float DAT_1436cfe20;
struct InterfaceManager {
  char menuData[0x1e0];
  unsigned menuCount;
};
extern InterfaceManager *DAT_1458d0898;
extern float FUN_140075c40() throw();
extern const char *FUN_1401599b0(const TESForm *) throw();
extern int FUN_1400431d0(char *, size_t, const char *, ...) throw();
extern void FUN_140ae1e90(const char *, const char *, bool, bool) throw();
extern bool FUN_140560d00(int, Actor *, ...) throw();

static inline void DescribeEffect(char (&text)[260], IngredientItem *food,
                                  unsigned i) {
  TESForm *effect = food->effects[i]->baseEffect;
  const char *format = DAT_14372f668;
  FUN_1400431d0(text, sizeof(text), format, FUN_1401599b0(effect),
                FUN_1401599b0(food));
  FUN_140ae1e90(text, "UIAlchemyLearnEffect", true, true);
}
// src: PC_PDB_2019 0x140e12040
void Actor::Eat(TESBoundObject *apFood, unsigned auiStackID) throw() {
  bool canEat = apFood != 0;
  if (canEat) {
    IsQuestObjectFunctor checkFoodForQuestObjectAlias = {apFood, auiStackID,
                                                         false};
    BGSInventoryList *list = pInventoryList;
    if (list) {
      BSAutoReadLock guard(&list->lock);
      for (BGSInventoryItem &item : *list)
        if (checkFoodForQuestObjectAlias.FUN_1401ab280(item) != 1)
          break;
    } else if (TESContainer *container = FUN_1404011f0()) {
      ItemVisitor callback = {&FUN_1401a5f80(), &checkFoodForQuestObjectAlias};
      container->FUN_140e181f0(callback);
    }
    canEat = !checkFoodForQuestObjectAlias.bResult;
  }
  if (canEat) {
    float skillUse = 0;
    if (this == DAT_1459d6fd0 && apFood->formType == 0x21) {
      IngredientItem *food = static_cast<IngredientItem *>(apFood);
      char effectDescription[260];
      float feffectsToLearn = 1.0f;
      BGSObjectInstance instance(food, 0);
      FUN_140560d00(0x48, this, &instance, &feffectsToLearn);
      int n = static_cast<int>(feffectsToLearn);
      float rounded = static_cast<float>(n + (feffectsToLearn - n >= 0.5f));
      unsigned count = static_cast<unsigned>(rounded > 0.0f ? rounded : 0.0f);
      count = food->effectCount < count ? food->effectCount : count;
      unsigned short known = food->knownEffects;
      for (unsigned i = 0; i < count; ++i) {
        if (!(food->knownEffects & (1u << i))) {
          food->SetIngredientEffectLearned(i);
          DescribeEffect(effectDescription, food, i);
        }
      }
      unsigned learned = food->AddIngredientUse(DAT_1436cfe10);
      if (learned != ~0u)
        DescribeEffect(effectDescription, food, learned);
      if (food->knownEffects > known)
        skillUse = -1.0f;
    }
    if (apFood->methods->IsMagicItem(apFood)) {
      MagicItem *magic = static_cast<MagicItem *>(apFood);
      float saved = FUN_140075c40();
      DAT_1436cfe20 = skillUse;
      FUN_140402290(magic, 0, 0);
      {
        PlayerCharacter::ScopedInventoryChangeMessageContext
            scopedMessageContext(this == DAT_1459d6fd0, false);
        RemoveItemData data(apFood, 1);
        if (auiStackID != ~0u)
          data.stackData.Push(auiStackID);
        ObjectRefHandle removed;
        methods->RemoveItem(this, &removed, data);
      }
      if (this == DAT_1459d6fd0 && DAT_1458d0898->menuCount > 0)
        StartSpell(magic);
      DAT_1436cfe20 = saved;
    }
  }
}
}   // namespace f4m_140e12040

// @f4 0x140e12500
namespace f4m_140e12500 {
// FUN_140e12500: Actor, virtual function slot 281: runs the visitor callback FUN_140e16230 over
// the actor's items for the given target and value; false when there is no target.

struct ItemVisitContext;

bool FUN_140e16230(ItemVisitContext* a_context, void* a_item);

struct ItemVisitContext
{
    void* target;
    void* actor;
    void* found;
    bool (*callback)(ItemVisitContext* a_context, void* a_item);
    unsigned int value;
    bool done;
};

class VisitingActor
{
public:
    bool FUN_140e12500(void* a_target, unsigned int a_value);
    void FUN_140402270(ItemVisitContext* a_context);
};

bool VisitingActor::FUN_140e12500(void* a_target, unsigned int a_value)
{
    if (a_target) {
        ItemVisitContext context;
        context.target = a_target;
        context.actor = this;
        context.found = 0;
        context.done = false;
        context.callback = FUN_140e16230;
        context.value = a_value;
        FUN_140402270(&context);
        return true;
    }
    return false;
}
}   // namespace f4m_140e12500

// @f4 0x140e12550
namespace f4m_140e12550 {
// Does nothing (an empty override or callback).
void FUN_140e12550()
{
}
}   // namespace f4m_140e12550

// @f4 0x140e12560
namespace f4m_140e12560 {
// Actor::CanCastWornEnchantment: a constant-effect enchantment that binds an item cannot be cast while one of its
// bound-item effects is already active on the actor.

class Actor;
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace MagicSystem
{
    enum CastingType
    {
        kConstantEffect = 0,
        kFireAndForget = 1,
        kConcentration = 2,
        kScroll = 3
    };
}

class EffectItem;

namespace MagicSystem
{
    bool CheckBoundItemEffects(const EffectItem* apEffectA, const EffectItem* apEffectB);
}

class EffectSetting
{
public:
    enum EffectFlag
    {
        kBoundItem = 0x40000
    };
};

class MagicItem
{
public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual MagicSystem::CastingType GetCastingType() const;   // slot 105 (+0x348)

    bool HasEffect(EffectSetting::EffectFlag aeFlag) const;

    unsigned int QEffectCount() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0xa8); }
    EffectItem* QEffect(unsigned int i) const { return (*reinterpret_cast<EffectItem* const* const*>(reinterpret_cast<const char*>(this) + 0x98))[i]; }
};

class EnchantmentItem : public MagicItem
{
};



class ActiveEffect
{
public:

    MagicItem* QSpell() const { return *reinterpret_cast<MagicItem* const*>(reinterpret_cast<const char*>(this) + 0x48); }
    EffectItem* QEffect() const { return *reinterpret_cast<EffectItem* const*>(reinterpret_cast<const char*>(this) + 0x50); }
    unsigned int QFlags() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x84); }
    bool QBoundItem() const { return ((QFlags() >> 8) & 1) != 0; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& r) const { return p != r.p; }
    };
    iterator ibegin() { return iterator(begin()); }
    iterator iend() { return iterator(end()); }
};

class ActiveEffectList
{
public:
    BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> DataA;   // 00
    unsigned char ucIterating;                                               // 18

    template <class F>
    void ForEach(F& arFunctor)
    {
        ++ucIterating;
        typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::iterator It;
        for (It it = DataA.ibegin(), itEnd = DataA.iend(); it != itEnd; ++it)
        {
            if (arFunctor(*it) != BSContainer::kContinue)
                break;
        }
        --ucIterating;
    }
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList();   // slot 7 (+0x38)

    template <class F>
    void ForEachActiveEffect(F& arFunctor)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
            pList->ForEach(arFunctor);
    }
};

class Actor
{
public:
    bool CanCastWornEnchantment(EnchantmentItem* apEnchantment);

    MagicTarget& QMagicTarget() { return *reinterpret_cast<MagicTarget*>(reinterpret_cast<char*>(this) + 0x110); }
};

// Stops at the first active bound-item effect that conflicts with the effect to equip.
struct CanCastWornEnchantmentVisitor
{
    explicit CanCastWornEnchantmentVisitor(EffectItem* apToEquip) : pToEquip(apToEquip), bCanCast(true) {}

    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        ActiveEffect* pEffect = arspEffect.get();
        bCanCast = !(pEffect && pEffect->QBoundItem() && MagicSystem::CheckBoundItemEffects(pToEquip, pEffect->QEffect()));
        return bCanCast ? BSContainer::kContinue : BSContainer::kStop;
    }

    EffectItem* pToEquip;
    bool bCanCast;
};

// src: PC_PDB_2019 0x140e12560
bool Actor::CanCastWornEnchantment(EnchantmentItem* apEnchantment)
{
    bool bCanCast = true;
    if (apEnchantment && apEnchantment->GetCastingType() == MagicSystem::kConstantEffect
        && apEnchantment->HasEffect(EffectSetting::kBoundItem))
    {
        for (unsigned int i = 0; i < apEnchantment->QEffectCount() && bCanCast; ++i)
        {
            EffectItem* pItem = apEnchantment->QEffect(i);
            if (pItem)
            {
                CanCastWornEnchantmentVisitor kVisitor(pItem);
                QMagicTarget().ForEachActiveEffect(kVisitor);
                bCanCast = kVisitor.bCanCast;
            }
        }
    }
    return bCanCast;
}
}   // namespace f4m_140e12560

// @f4 0x140e126d0
namespace f4m_140e126d0 {
struct Local8;
struct Localm18;

struct Local8
{
	unsigned char u0;
};

struct Localm18
{
	void* p0;
	unsigned __int64 u8;
};

unsigned __int64 FUN_14008a430(unsigned __int64);
void FUN_140e186e0(unsigned __int64, unsigned __int64, unsigned __int64, void*);

unsigned int FUN_140e126d0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	Local8 kLocal8;
	kLocal8.u0 = 1;
	unsigned __int64 v0;
	if (auiArg2)
	{
	unsigned __int64 r0 = FUN_14008a430(auiArg2);
	v0 = r0;
	}
	else
	{
	v0 = 0;
	}
	kLocalm18.p0 = &kLocal8;
	kLocalm18.u8 = auiArg0;
	FUN_140e186e0(auiArg1, auiArg2, v0, &kLocalm18);
	return kLocal8.u0;
}
}   // namespace f4m_140e126d0

// @f4 0x140e12740
namespace f4m_140e12740 {
struct Form_140e12740
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

struct Pair_140e12740
{
    Form_140e12740* form;  // 0x00
    void*           extra; // 0x08
};

struct Object_140e12740;

// What the callback receives.
struct Context_140e12740
{
    Object_140e12740* object;
    Pair_140e12740*   pair;
};

void FUN_140e18610(Form_140e12740* form, void* value, void* extra, Context_140e12740* context);

struct Object_140e12740
{
    void FUN_140e12740(Pair_140e12740* pair, void* value);
};

// Only forms of type 0x1d or 0x2b are passed on.
void Object_140e12740::FUN_140e12740(Pair_140e12740* pair, void* value)
{
    uint32_t type = pair->form->formType;
    if (type == 0x1d || type == 0x2b)
    {
        Context_140e12740 context = { this, pair };
        FUN_140e18610(pair->form, value, pair->extra, &context);
    }
}
}   // namespace f4m_140e12740

// @f4 0x140e12790
namespace f4m_140e12790 {
class TESForm;
class ActorValueInfo;
class ExtraDataList;
class BGSEquipSlot;
class BGSInventoryItem;
class EnchantmentItem;
class MagicItem;

namespace MagicSystem {
enum CastingSource { kLeftHand, kRightHand, kOther, kInstant };
}

class TESForm {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void Unk07();
  virtual void Unk08();
  virtual void Unk09();
  virtual void Unk0A();
  virtual void Unk0B();
  virtual void Unk0C();
  virtual void Unk0D();
  virtual void Unk0E();
  virtual void Unk0F();
  virtual void Unk10();
  virtual void Unk11();
  virtual void Unk12();
  virtual void Unk13();
  virtual void Unk14();
  virtual void Unk15();
  virtual void Unk16();
  virtual void Unk17();
  virtual void Unk18();
  virtual void Unk19();
  virtual void Unk1A();
  virtual void Unk1B();
  virtual void Unk1C();
  virtual void Unk1D();
  virtual void Unk1E();
  virtual void Unk1F();
  virtual void Unk20();
  virtual void Unk21();
  virtual void Unk22();
  virtual void Unk23();
  virtual void Unk24();
  virtual void Unk25();
  virtual void Unk26();
  virtual void Unk27();
  virtual void Unk28();
  virtual void Unk29();
  virtual void Unk2A();
  virtual void Unk2B();
  virtual void Unk2C();
  virtual void Unk2D();
  virtual bool IsBoundObject() const;
  char formData[0x20 - 8];
};

struct MagicItemMethods {
  void *methods[105];
  int (*GetCastingType)(const MagicItem *);
};
class MagicItem {
public:
  const MagicItemMethods *methods;
};
class EnchantmentItem : public MagicItem {};

class ExtraDataList {
public:
  float GetCurrentCharge() const throw();
  bool HasExtra(unsigned char) const throw();
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(const BGSObjectInstance &) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};

class BGSEquipIndex {
public:
  unsigned index;
};

class BGSEquipType {
public:
  static unsigned GetEquipSlotIndex(const BGSObjectInstance &,
                                    const BGSEquipSlot *) throw();
};

class TESEnchantableForm {
public:
  static EnchantmentItem *GetFormEnchanting(TESForm *,
                                            const ExtraDataList *) throw();
  static unsigned short GetFormBaseCharge(TESForm *,
                                          const ExtraDataList *) throw();
};

namespace MagicUtilities {
const ActorValueInfo *GetAssociatedResource(const MagicItem *,
                                            MagicSystem::CastingSource) throw();
}

class BGSInventoryItem {
public:
  static BGSInventoryItem &GetScratchItem() throw();
};

class BSReadWriteLock {
public:
  void LockForRead() throw();
  void UnlockRead() throw();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *lock) : lock(lock) { lock->LockForRead(); }
  ~BSAutoReadLock() {
    if (lock)
      lock->UnlockRead();
  }
  BSReadWriteLock *lock;
};

class FindEquippedExtraFunctor {
public:
  FindEquippedExtraFunctor(const BGSObjectInstance &arObject,
                           unsigned auiSlotIndex)
      : object(arObject), uiSlotIndex(auiSlotIndex), pExtra(0) {}
  BGSObjectInstance object;
  unsigned uiSlotIndex;
  ExtraDataList *pExtra;
};

extern int FUN_140e17f80(const void *self,
                         FindEquippedExtraFunctor &functor) throw();

class BGSInventoryList {
public:
  char pad00[0x58];
  BSTArrayHeapAllocator items;
  BSTArrayBase itemsBase;
  char pad6c[0x78 - 0x6c];
  BSReadWriteLock lock;
};

struct ItemVisitor {
  BGSInventoryItem *scratch;
  FindEquippedExtraFunctor *functor;
};

class TESContainer {
public:
  void FUN_140e18280(ItemVisitor &) throw();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &);
  virtual float GetPermanentActorValue(const ActorValueInfo &);
  virtual float GetBaseActorValue(const ActorValueInfo &);
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(int, const ActorValueInfo &, float);
  virtual float GetModifier(int, const ActorValueInfo &);
  virtual void RestoreActorValue(const ActorValueInfo &, float);
  virtual void SetActorValue(const ActorValueInfo &, float);
};

class TESObjectREFRBases : public TESForm {
public:
  char baseData[0x58 - 0x20];
};

class TESObjectREFR : public TESObjectREFRBases, public ActorValueOwner {
public:
  char refrData[0xf8 - 0x60];
  BGSInventoryList *inventoryList;
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex) const throw();
  TESContainer *FUN_1404011f0() const throw();
};

class Actor : public TESObjectREFR {
public:
  void DeleteModifiers(const ActorValueInfo &) throw();
  void SetSelectedSpell(MagicSystem::CastingSource, MagicItem *) throw();
  void RefreshEquippedActorValueCharge(const BGSObjectInstance &,
                                       BGSEquipIndex);
};

class PlayerCharacter : public Actor {
public:
  void ResetInsufficientChargeMessage(unsigned char) throw();
};

extern PlayerCharacter *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;

// src: PC_PDB_2019 0x140e12790
void Actor::RefreshEquippedActorValueCharge(const BGSObjectInstance &arObject,
                                            BGSEquipIndex aEquipIndex) {
  if (!arObject.object)
    return;
  if (this == DAT_1459d6fd0)
    DAT_145aa4388->ResetInsufficientChargeMessage(2);
  ExtraDataList *pExtra = 0;
  if (arObject.object->IsBoundObject()) {
    FindEquippedExtraFunctor visitor(
        arObject,
        BGSEquipType::GetEquipSlotIndex(arObject, GetEquipSlot(aEquipIndex)));
    BGSInventoryList *list = inventoryList;
    if (list) {
      BSAutoReadLock guard(&list->lock);
      FUN_140e17f80(&list->items, visitor);
    } else if (TESContainer *container = FUN_1404011f0()) {
      ItemVisitor callback = {&BGSInventoryItem::GetScratchItem(), &visitor};
      container->FUN_140e18280(callback);
    }
    pExtra = visitor.pExtra;
  }
  EnchantmentItem *pEnchantment =
      TESEnchantableForm::GetFormEnchanting(arObject.object, pExtra);
  if (pEnchantment && pEnchantment->methods->GetCastingType(pEnchantment)) {
    const ActorValueInfo *pResource = MagicUtilities::GetAssociatedResource(
        pEnchantment, MagicSystem::kRightHand);
    if (pResource) {
      DeleteModifiers(*pResource);
      float fCharge;
      if (!pExtra || (fCharge = pExtra->GetCurrentCharge(),
                      !pExtra->HasExtra(0x28)))
        fCharge = TESEnchantableForm::GetFormBaseCharge(arObject.object, pExtra);
      SetActorValue(*pResource, fCharge);
    }
    SetSelectedSpell(MagicSystem::kRightHand, pEnchantment);
  }
}
}   // namespace f4m_140e12790

// @f4 0x140e12980
namespace f4m_140e12980 {
// Actor::CastPermanentMagic  // src: PC_PDB_2019 0x140e12980

struct MagicCaster;
struct MagicItem;
struct Actor;

struct ActorVTable {
    char pad[0x3e0];
    MagicCaster* (*GetMagicCaster)(Actor* self, int type);
};

struct MagicCaster {};
struct MagicItem {};
struct SpellItem : MagicItem {};
struct TESBoundObject : TESForm {};
struct ExtraAliasInstanceArray {};
struct EnchantmentArray {};

struct SpellData {
    MagicItem** pSpellsA;
    char pad[0x10];
    unsigned int uiNumSpells;
};

struct TESActorBase {
    char pad[0xf0];
    SpellData* pSpellData;
};

struct TESRace {
    char pad[0x50];
    SpellData* pSpellData;
};

struct BGSSaveLoadGame {
    char pad[0x360];
    unsigned int iGlobalFlags;
};

struct BGSDefaultObjectManager {
    char pad[0xb0];
    TESForm* objectArray;
};

struct CastPermanentMagicFunctor {
    MagicCaster* rCaster;
    void* pDesiredTarget;
    void* pSuccessCallback;
    unsigned char ucSingleInclusion;
    unsigned char ucSingleExclusion;
    unsigned char ucFlags;
};

struct CastAliasSpellVisitor {
    void* vftable;
    void* spellFunc;
    void** source;
};

struct InstanceDataVTable {
    char pad[0x38];
    EnchantmentArray* (*getEnchantments)(void* self);
};

struct InstanceData {
    InstanceDataVTable* vftable;
};

struct BSPointerHandleRef {
    BSPointerHandleRef() {}
    unsigned int iBits;
};

struct ActorCPMEvent {
    BSPointerHandleRef hevtSrc;
};

struct SmallSpellArray {
    unsigned int flags;
    char pad0[4];
    void* buffer;
    unsigned int count;

    MagicItem** begin() const
    {
        if (!count)
            return nullptr;
        return (flags & 0x80000000) ? (MagicItem**)&buffer : (MagicItem**)buffer;
    }

    MagicItem** end() const
    {
        if (!count)
            return nullptr;
        MagicItem** base = (flags & 0x80000000) ? (MagicItem**)&buffer : (MagicItem**)buffer;
        return base + count;
    }
};

struct Actor {
    ActorVTable* vftable;
    char pad0[0xf8];
    void* extraList;
    char pad1[8];
    char magicTargetBase[8];
    char pad2[0x160];
    char eventSource[8];
    char pad3[0x130];
    SmallSpellArray addedSpells;
    char pad5[0x4c];
    TESRace* pRace;
    char pad6[0x70];

    void CastPermanentMagic(bool abActorBase, bool abEvery);
    BSPointerHandleRef FUN_140411410();
};

extern const unsigned char DAT_142d41848[];
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cec50[];
extern Actor* DAT_1459d6fd0;                 // TESObjectREFR::pPlayerRefr
extern BGSSaveLoadGame* DAT_145a73360;       // BGSSaveLoadGame::pSaveLoadGame

extern int FUN_140c68c20(CastPermanentMagicFunctor* self, MagicItem* spell);
extern TESActorBase* FUN_140d702a0(Actor* self);
extern ExtraAliasInstanceArray* FUN_1400985c0(void* extraList);
extern void FUN_1400bf330(ExtraAliasInstanceArray* array, CastAliasSpellVisitor* visitor);
extern InstanceData* FUN_14008a430(void* extraList);
extern TESBoundObject* FUN_14040bc80(Actor* self);
extern void FUN_140c6b2c0(void* magicTarget, TESBoundObject* source, bool dispel);
extern void FUN_140e17640(EnchantmentArray* array, CastAliasSpellVisitor* visitor);
extern BGSDefaultObjectManager* FUN_14006b2a0();
extern void* FUN_142936c62(void* object, int offset, const void* from, const void* to, int isReference);
extern void FUN_140c63250(MagicCaster* caster, MagicItem* spell, bool ability);
extern void FUN_140e1a4b0(void* eventSource, ActorCPMEvent* event);

void Actor::CastPermanentMagic(bool abActorBase, bool abEvery)
{
    CastPermanentMagicFunctor castPermanentMagic;
    CastAliasSpellVisitor visitor;
    MagicCaster* pcaster = vftable->GetMagicCaster(this, 3);

    if (pcaster != nullptr)
    {
        castPermanentMagic.rCaster = pcaster;
        castPermanentMagic.pDesiredTarget = this;
        castPermanentMagic.pSuccessCallback = nullptr;
        castPermanentMagic.ucSingleInclusion = 0xFF;
        castPermanentMagic.ucSingleExclusion = 0x0A;
        castPermanentMagic.ucFlags = static_cast<unsigned char>((castPermanentMagic.ucFlags & 0xF9) | 1);

        if (abActorBase)
        {
            TESActorBase* actorBase = FUN_140d702a0(this);
            if (actorBase != nullptr && actorBase->pSpellData != nullptr)
            {
                unsigned int spellCount = actorBase->pSpellData->uiNumSpells;
                for (unsigned int i = 0; i < spellCount; ++i)
                {
                    if (FUN_140c68c20(&castPermanentMagic, actorBase->pSpellData->pSpellsA[i]) != 1)
                        i = spellCount;
                }
            }
        }

        TESRace* race = this->pRace;
        if (race != nullptr && race->pSpellData != nullptr)
        {
            unsigned int raceSpellCount = race->pSpellData->uiNumSpells;
            for (unsigned int i = 0; i < raceSpellCount; ++i)
            {
                if (FUN_140c68c20(&castPermanentMagic, race->pSpellData->pSpellsA[i]) != 1)
                    i = raceSpellCount;
            }
        }

        ExtraAliasInstanceArray* aliases = FUN_1400985c0(this->extraList);
        if (aliases != nullptr)
        {
            visitor.vftable = (void*)DAT_142d41848;
            visitor.spellFunc = &castPermanentMagic;
            FUN_1400bf330(aliases, &visitor);
        }

        MagicItem** begin = this->addedSpells.begin();
        MagicItem** end = this->addedSpells.end();
        for (; begin != end; ++begin)
        {
            if (FUN_140c68c20(&castPermanentMagic, *begin) != 1)
                break;
        }

        unsigned int globalFlags = DAT_145a73360->iGlobalFlags;
        unsigned char shiftedFlags = static_cast<unsigned char>(globalFlags >> 1);
        if (this != DAT_1459d6fd0 && (shiftedFlags & 1) == 0)
        {
            InstanceData* instanceData = FUN_14008a430(this->extraList);
            if (instanceData != nullptr)
            {
                EnchantmentArray* enchantments = instanceData->vftable->getEnchantments(instanceData);
                if (enchantments != nullptr)
                {
                    TESBoundObject* psource = FUN_14040bc80(this);
                    FUN_140c6b2c0(this->magicTargetBase, psource, true);

                    visitor.spellFunc = (void**)&pcaster;
                    visitor.source = (void**)&psource;
                    visitor.vftable = (void*)this;
                    FUN_140e17640(enchantments, &visitor);
                }
            }
        }
    }

    if (abEvery)
    {
        BGSDefaultObjectManager* objectManager = FUN_14006b2a0();
        TESForm* form = objectManager->objectArray;
        if (form != nullptr && pcaster != nullptr)
        {
            void* spell = FUN_142936c62(form, 0, DAT_1436cb140, DAT_1436cec50, 0);
            if (spell != nullptr)
                FUN_140c63250(pcaster, (MagicItem*)spell, true);
        }
    }

    ActorCPMEvent abEverya;
    abEverya.hevtSrc = FUN_140411410();
    FUN_140e1a4b0(this->eventSource, &abEverya);
}
}   // namespace f4m_140e12980
