// src/f4staging/f4blk_140e10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140e13370
namespace f4m_140e13370 {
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
extern void FUN_140078340(MagicItem *self, bool);
extern void FUN_141b10930(BSReadWriteLock *self);
extern bool FUN_1401a6c20(BGSInventoryItem const *self, unsigned int auiStackID);
extern class TBO_InstanceData *FUN_14008a430(ExtraDataList const *self);
extern class EnchantmentItem *FUN_140098fd0(ExtraDataList const *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern class BGSDefaultObjectManager &FUN_14006b2a0();
class TESWaterForm;
class NiAVObject;
class BGSVoiceType;
class BGSSoundDescriptorForm;
class BSFixedString;
template <class T> class NiPointer;
template <class T> class BSStringT;
enum COMMAND_REFUSAL_TYPE : int;
class TESObject : public TESForm {
public:
  virtual bool IsBoundAnimObject();
  virtual TESWaterForm *GetWaterType() const;
  virtual bool IsAutoCalc() const;
  virtual void SetAutoCalc(bool);
  virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
  virtual void UnClone3D(TESObjectREFR *a_requester);
  virtual bool IsMarker();
  virtual bool IsOcclusionMarker();
  virtual bool ReplaceModel();
  virtual unsigned IncRef();
  virtual unsigned DecRef();
  virtual NiAVObject *LoadGraphics(TESObjectREFR *a_ref);
};
class TESBoundObject : public TESObject {
public:
  virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *) const;
  virtual const TBO_InstanceData *GetBaseInstanceData() const;
  virtual bool GetAttachedMarkersVisible(NiAVObject *) const;
  virtual void SetAttachedMarkersVisible(NiAVObject *, bool) const;
  virtual bool QSupportsCountPerInstance() const;
  virtual void SetObjectVoiceType(BGSVoiceType *);
  virtual BGSVoiceType *GetObjectVoiceType() const;
  virtual BGSSoundDescriptorForm *GetSoundForTag(const BSFixedString &a_tag) const;
  virtual void Clone3D(TESObjectREFR *a_requester, NiPointer<NiAVObject> &a_obj3D);
  virtual bool ReplaceModel(const char *a_filename);
  virtual bool GetActivateText(TESObjectREFR *a_itemActivated, BSStringT<char> &a_resultString);
  virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor *a_actor, bool a_owned, TESObjectREFR *,
                                                float a_moralityMult) const;
  virtual void HandleRemoveItemFromContainer(TESObjectREFR *);
  virtual void OnRemove3D(NiAVObject *);
  virtual void OnCheckModels();
  virtual void OnCopyReference();
  virtual void OnFinishScale();
};
class MagicItem : public TESBoundObject {
public:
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
  SpellItem *GetSpell(unsigned i) const { return i < numSpells ? spells[i] : 0; }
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
  ArrayIterator<T> end() const { return ArrayIterator<T>(!size ? 0 : static_cast<T *>(data) + size); }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  virtual class BGSKeywordForm *GetKeywordData() const;
  virtual void DeleteKeywordData();
  virtual void CreateKeywordData();
  virtual class BGSBlockBashData *GetBlockBashData() const;
  virtual void DeleteBlockBashData();
  virtual void CreateBlockBashData();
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
  BSReadLockGuard(BSReadWriteLock &value) : lock(&value) { FUN_141b10930(lock); }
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
  BGSInventoryList *pInventoryList;
  unsigned char actorData[0x2e8];
  MagicItem *pSelectedSpell[4];
  void *pCastPowerItems, *pSelectedPower;
  TESRace *pRace;

public:
  void UnloadPermanentMagic() throw();
};
inline bool IsPermanentSpell(SpellItem *spell) {
  unsigned type = spell->GetSpellType();
  return type == 1 || type == 4 || type == 10;
}

// src: PC_PDB_2019 0x140e13370
void Actor::UnloadPermanentMagic() throw() {
  for (unsigned i = 0;; ++i) {
    SpellData *data = FUN_140d702a0(this)->spellData;
    SpellItem *spell = data ? data->GetSpell(i) : 0;
    if (!spell)
      break;
    if (IsPermanentSpell(spell))
      FUN_140078340(spell, true);
  }
  for (unsigned i = 0; i < 4; ++i) {
    if (pSelectedSpell[i])
      FUN_140078340(pSelectedSpell[i], true);
  }
  if (TESRace *race = pRace) {
    for (unsigned i = 0;; ++i) {
      SpellData *data = race->spellData;
      SpellItem *spell = data ? data->GetSpell(i) : 0;
      if (!spell)
        break;
      if (IsPermanentSpell(spell))
        FUN_140078340(spell, true);
    }
  }
  if (BGSInventoryList *inventory = pInventoryList) {
    BSReadLockGuard guard(inventory->lock);
    for (BGSInventoryItem &item : inventory->data) {
      if (!FUN_1401a6c20(&item, 0))
        continue;
      const TBO_InstanceData *original = FUN_14008a430(item.stackData->GetExtraData());
      ExtraDataList *extra = item.stackData->GetExtraData();
      TESEnchantableForm *enchantable = dynamic_cast<TESEnchantableForm *>(item.object);
      if (!enchantable)
        continue;
      const TBO_InstanceData *instance = original;
      if (!instance && extra)
        instance = FUN_14008a430(extra);
      if (instance) {
        if (ItemArray<EnchantmentItem *> *array = instance->GetEnchantmentArray()) {
          for (EnchantmentItem *enchantment : *array) {
            if (enchantment && !enchantment->GetCastingType() && !enchantment->GetDelivery())
              FUN_140078340(enchantment, true);
          }
        }
      }
      EnchantmentItem *enchantment = enchantable->formEnchanting;
      if (!enchantment && extra)
        enchantment = FUN_140098fd0(extra);
      if (enchantment && !enchantment->GetCastingType() && !enchantment->GetDelivery())
        FUN_140078340(enchantment, true);
    }
  }
  if (TESForm *form = FUN_14006b2a0().objects[18]) {
    SpellItem *spell = dynamic_cast<SpellItem *>(form);
    if (spell && IsPermanentSpell(spell))
      FUN_140078340(spell, false);
  }
}
}   // namespace f4m_140e13370

// @f4 0x140e13670
namespace f4m_140e13670 {
extern "C" void FUN_140c63910(void* self, uint8_t flag);

extern "C" void FUN_140e13670(void* self, uint8_t flag)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x3C8;
    uint64_t count = 4;
    do {
        void* obj = *reinterpret_cast<void**>(p);
        if (obj != nullptr) {
            FUN_140c63910(obj, flag);
        }
        p += 8;
    } while (--count);
}
}   // namespace f4m_140e13670

// @f4 0x140e136c0
namespace f4m_140e136c0 {
class MagicItem;

namespace MagicSystem {
enum CannotCastReason {
    kOK = 0,
};
}  // namespace MagicSystem

class MagicCaster {
public:
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Function4();
    virtual void Function5();
    virtual void Function6();
    virtual void Function7();
    virtual void Function8();
    virtual void Function9();
    virtual void Function10();
    virtual bool CheckCast(MagicItem* apSpell, bool abDualCast, float* apEffectStrength,
                           MagicSystem::CannotCastReason* apReason, bool abUseBaseValueForCost);
};

class ActorMagicCaster : public MagicCaster {};

class Actor {
public:
    virtual bool CheckCast(MagicItem* apSpell, bool abDualCast, MagicSystem::CannotCastReason* apReason);

    uint8_t unk008[0x3c0];
    ActorMagicCaster* pMagicCastersA[4];
};

// src: PC_PDB_2019 0x140e136c0
// Asks each of the actor's magic casters in turn whether the spell can be cast; stops at the first one that can cast it.
bool Actor::CheckCast(MagicItem* apSpell, bool abDualCast, MagicSystem::CannotCastReason* apReason) {
    bool bResult = false;
    bool bContinue = true;
    for (uint32_t i = 0; i < 4 && bContinue; ++i) {
        ActorMagicCaster* pCaster = pMagicCastersA[i];
        if (pCaster) {
            bResult = pCaster->CheckCast(apSpell, abDualCast, nullptr, apReason, false);
        }
        bContinue = !bResult;
    }
    return bResult;
}
}   // namespace f4m_140e136c0

// @f4 0x140e13750
namespace f4m_140e13750 {
struct Owner_140e13750;

class Slot_140e13750
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual uint32_t GetIndex();     // 0xb0
    char pad[0x28 - 8];
    Owner_140e13750* owner;           // 0x28
};

struct Holder_140e13750
{
    char pad[0x3c8];
    Slot_140e13750* slots[4];         // 0x3c8
};

bool FUN_140e13750(Holder_140e13750* self, Owner_140e13750* target)
{
    uint8_t mask = 0;
    bool keepGoing = true;
    for (uint32_t i = 0; i < 4 && keepGoing; ++i) {
        Slot_140e13750* slot = self->slots[i];
        if (slot) {
            uint32_t index = slot->GetIndex();
            Owner_140e13750* o = slot->owner;
            if (o && (!target || o == target))
                mask |= (uint8_t)(1 << index);
        }
        keepGoing = mask == 0;
    }
    return mask != 0;
}
}   // namespace f4m_140e13750

// @f4 0x140e137f0
namespace f4m_140e137f0 {
namespace MagicSystem
{
    enum CastingSource
    {
        kLeftHand = 0,
        kRightHand = 1,
        kOther = 2,
        kInstant = 3
    };
}

class MagicItem;
// The casting interface whose current source this function reads.
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual MagicSystem::CastingSource GetCastingSource(); // slot 22 (+0xb0)

    char pad_0008[0x20];
    MagicItem* pCurrentSpell; // 0x28
};

class ActorMagicCaster : public MagicCaster
{
};

// The actor's magic casters occupy the array at +0x3c8.
class Actor
{
public:
    char pad_0000[0x3c8];
    ActorMagicCaster* pMagicCastersA[4];
    unsigned char WhoIsCasting();
};

// src: PC_PDB_2019 0x140e137f0
unsigned char Actor::WhoIsCasting()
{
    unsigned char ucResult = 0;
    ActorMagicCaster** ppCaster = this->pMagicCastersA;
    unsigned int uiIndex = 0;
    unsigned int& riIndex = uiIndex; // Q14: increments via the reference alias
    for (; uiIndex < 4; ++ppCaster)
    {
        ActorMagicCaster* pCaster = *ppCaster;
        if (!pCaster)
        {
            ++riIndex;
            continue;
        }
        MagicSystem::CastingSource eSource = pCaster->GetCastingSource();
        if (pCaster->pCurrentSpell)
        {
            ucResult |= (unsigned char)(1 << eSource);
        }
        ++riIndex;
    }
    return ucResult;
}
}   // namespace f4m_140e137f0

// @f4 0x140e13870
namespace f4m_140e13870 {
// The actor's state sub-object (its virtual table starts at +0x128).  src: reasoned name
class ActorState {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();

    virtual bool Check();   // slot 0x1f
};

// The actor.  src: PC_PDB_2019 0x140e13870
class Actor {
public:
    // Whether the actor should regain action points.  src: PC_PDB_2019 0x140e13870
    bool ShouldRestoreActionPoints();
    bool IsOnMount() const;

    uint8_t m_pad000[0x128];
    ActorState m_state;   // +0x128
};

// The player character and the game's actor-settings object.  src: reasoned name
extern "C" void* DAT_1459d6fd0;
extern "C" unsigned char* DAT_1458ceb28;

bool Actor::ShouldRestoreActionPoints()
{
    if (!((ActorState*)((char*)this + 0x128))->Check() || IsOnMount())
    {
        if (this != DAT_1459d6fd0 || DAT_1458ceb28[0x1a5] == 0)
            return true;
    }

    return false;
}
}   // namespace f4m_140e13870

// @f4 0x140e138d0
namespace f4m_140e138d0 {
struct Widget {
    void** vtable;
};

struct Target_FUN_140e3c4e0;

struct Owner_FUN_140e138d0 {
    void** vtable;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* unk2F8;
    Target_FUN_140e3c4e0* target;
    void* unk308;
    void* unk310;
    void* unk318;
    void* unk320;
    void* unk328;
    void* unk330;
    void* unk338;
    void* unk340;
    void* unk348;
    void* unk350;
    void* unk358;
    void* unk360;
    void* unk368;
    void* unk370;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    Widget* widget;
};

bool FUN_140e13a30(Owner_FUN_140e138d0* self);
void FUN_140e3c4e0(Target_FUN_140e3c4e0* target, uint8_t value);
bool FUN_140c63050(void* a, Widget* b, void* c, int d);

bool FUN_140e138d0(Owner_FUN_140e138d0* self, void* arg)
{
    if (FUN_140e13a30(self)) {
        if (self->target) {
            if (self->widget) {
                if (!((bool (*)(Widget*))self->widget->vtable[0x398 / 8])(self->widget))
                    FUN_140e3c4e0(self->target, 1);
            }
        }
        Widget* widget = self->widget;
        void* a = ((void* (*)(Owner_FUN_140e138d0*, int))self->vtable[0x3e0 / 8])(self, 0);
        bool result = FUN_140c63050(a, widget, arg, 0);
        if (self->target) {
            if (self->widget) {
                if (!((bool (*)(Widget*))self->widget->vtable[0x398 / 8])(self->widget))
                    FUN_140e3c4e0(self->target, result);
            }
        }
        return result;
    }
    return false;
}
}   // namespace f4m_140e138d0

// @f4 0x140e139b0
namespace f4m_140e139b0 {
extern "C" void FUN_140e3c4e0(void* obj, bool flag);

struct Vtbl_140e139b0 {
    uint8_t unk00[0x398];
    bool (__fastcall* fn398)(void*);
};

struct Cls_140e139b0 {
    uint8_t unk00[0x300];
    void* ptr300;
    uint8_t unk308[0xe0];
    void* ptr3e8;
};

extern "C" void FUN_140e139b0(Cls_140e139b0* self, bool flag)
{
    if (self->ptr300 == nullptr)
        return;
    void* p = self->ptr3e8;
    if (p == nullptr)
        return;
    Vtbl_140e139b0* vtbl = *reinterpret_cast<Vtbl_140e139b0**>(p);
    if (vtbl->fn398(p))
        return;
    FUN_140e3c4e0(self->ptr300, flag);
}
}   // namespace f4m_140e139b0

// @f4 0x140e13a10
namespace f4m_140e13a10 {
bool FUN_140e3c4c0(void* apObject);

bool FUN_140e13a10(char* apThis)
{
	void* pObject = *reinterpret_cast<void**>(apThis + 0x300);
	if (pObject)
		return FUN_140e3c4c0(pObject);
	return false;
}
}   // namespace f4m_140e13a10

// @f4 0x140e13ba0
namespace f4m_140e13ba0 {
class SpellItem;
class TESBoundObject;
class Actor;
class MagicCaster;

// The virtual functions this function calls, at their offsets in each class's vtable.
struct SpellItemVtbl {
    char pad_000[0x338];
    int (*GetSpellType)(const SpellItem* self);   // MagicItem
};

struct MagicCasterVtbl {
    char pad_000[0x10];
    void (*CastSpellImmediate)(MagicCaster* self, SpellItem* apSpell, bool abNoHitEffectArt, Actor* apTarget,
                               float afEffectivenessMult, bool abHostileEffectivenessOnly, float afMagnitudeOverride,
                               Actor* apBlameActor);
};

struct ActorVtbl {
    char pad_000[0x3e0];
    MagicCaster* (*GetMagicCaster)(Actor* self, int aeSource);
};

class SpellItem {
public:
    SpellItemVtbl* vtbl;
};

class MagicCaster {
public:
    MagicCasterVtbl* vtbl;
};

class Actor {
public:
    ActorVtbl* vtbl;

    bool AddSpell(SpellItem* apSpell);
    void ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource);
};

extern float DAT_142c48d60;   // the default effectiveness

// src: PC_PDB_2019 0x140e13ba0
void Actor::ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource)
{
    if (apSpell)
    {
        int eType = apSpell->vtbl->GetSpellType(apSpell);
        if (eType == 1 || eType == 4 || eType == 10)
        {
            AddSpell(apSpell);
            return;
        }
        MagicCaster* pCaster = vtbl->GetMagicCaster(this, 3);
        pCaster->vtbl->CastSpellImmediate(pCaster, apSpell, false, this, DAT_142c48d60, false, 0.0f, 0);
    }
}
}   // namespace f4m_140e13ba0

// @f4 0x140e13c50
namespace f4m_140e13c50 {
struct Object;
class Elem1_3e8;

struct Object
{
	char pad00[0x3e8];
	Elem1_3e8* a3e8[1];
};

class Elem1_3e8
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual unsigned int V103();
};



unsigned char FUN_140e13c50(Object* apThis, unsigned int auiArg1)
{
	Elem1_3e8* v0 = apThis->a3e8[(int)((unsigned int)auiArg1)];
	if (v0)
	{
	unsigned int r0 = v0->V103();
	if ((unsigned int)r0 != 6)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140e13c50

// @f4 0x140e13c90
namespace f4m_140e13c90 {
extern "C" void FUN_140e13e10(void* self, void* a);
extern "C" void* FUN_14013f4c0(void* self);
extern "C" void FUN_140e15c90(void* self, int a, void* b);

struct Cls_140e13c90 {
    uint8_t unk00[0x3e8];
    void* unk3e8[1];
};

extern "C" void FUN_140e13c90(Cls_140e13c90* self, int index, void* ptr)
{
    int idx = index;
    if (idx == 2) {
        FUN_140e13e10(self, ptr);
        return;
    }
    void* obj;
    if (ptr != nullptr) {
        obj = ptr;
    } else {
        obj = self->unk3e8[idx];
    }
    void* r = FUN_14013f4c0(obj);
    if (r != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(r);
        void* r2 = reinterpret_cast<void*(*)(void*, int)>(vtbl[7])(r, 0);
        if (r2 != nullptr) {
            if ((*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(r2) + 0x38) & 1) != 0) {
                FUN_140e15c90(self, 0, ptr);
                FUN_140e15c90(self, 1, ptr);
                return;
            }
        }
    }
    FUN_140e15c90(self, idx, ptr);
}
}   // namespace f4m_140e13c90

// @f4 0x140e13d30
namespace f4m_140e13d30 {
// The object whose slots are searched.
struct Self
{
    unsigned char pad3e8[0x3e8];
    void* slots[4];        // 0x3e8
    unsigned char pad408[8];
    void* current;         // 0x410
};

// The current holder, with a type byte.
struct Holder
{
    unsigned char pad1a[0x1a];
    unsigned char type;    // 0x1a
};

extern "C" void FUN_140d7e860(Self* self, void* item);
extern "C" void FUN_140c663b0(void* object);
extern "C" void FUN_140078340(void* item, bool release);

// Removes the item from the active slots and clears the current holder.
extern "C" void FUN_140e13d30(Self* self, void* item)
{
    if (item == 0)
        return;

    bool found = false;
    for (uint32_t i = 0; i < 4; ++i)
    {
        if (self->slots[i] == item)
        {
            found = true;
            self->slots[i] = 0;
            FUN_140d7e860(self, item);

            void** vtable = *(void***)self;
            void* result = reinterpret_cast<void*(__fastcall*)(Self*, uint32_t)>(
                vtable[0x3e0 / 8])(self, i);
            if (result != 0)
                FUN_140c663b0(result);
        }
    }

    Holder* current = (Holder*)self->current;
    if (current == 0 || current->type != 0x19)
        current = 0;

    if ((void*)current == item)
    {
        self->current = 0;
        FUN_140078340(item, true);
    }
    else if (found)
    {
        FUN_140078340(item, true);
    }
}
}   // namespace f4m_140e13d30

// @f4 0x140e13f80
namespace f4m_140e13f80 {
struct FUN_140e13f80_Form
{
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
};

// Reasoned: the form at 0x410 when it is of type 0x19, else NULL.
struct FUN_140e13f80_Owner
{
    FUN_140e13f80_Form* FUN_140e13f80() const;

    uint8_t             unk000[0x410];
    FUN_140e13f80_Form* form; // 0x410
};

FUN_140e13f80_Form* FUN_140e13f80_Owner::FUN_140e13f80() const
{
    FUN_140e13f80_Form* f = form;
    if (f && f->formType == 0x19)
        return f;
    return NULL;
}
}   // namespace f4m_140e13f80

// @f4 0x140e13fa0
namespace f4m_140e13fa0 {
extern "C" float FUN_140c73c40();
extern "C" float DAT_142c4b7a8;

struct Cls_140e13fa0 {
    uint8_t unk00[0x58];
    void* vtable58;
};

struct Obj_140e13fa0 {
    uint8_t unk00[0x16f];
    uint8_t flags16f;
};

extern "C" int FUN_140e13fa0(Cls_140e13fa0* self, Obj_140e13fa0* obj)
{
    Obj_140e13fa0* rbx = *reinterpret_cast<Obj_140e13fa0**>(reinterpret_cast<uint8_t*>(obj) + 0x20);
    if (rbx != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(&self->vtable58);
        float result = reinterpret_cast<float(*)(void*, Obj_140e13fa0*)>(vtbl[1])(&self->vtable58, rbx);
        if (rbx->flags16f & 1) {
            return result >= DAT_142c4b7a8;
        }
        return result >= FUN_140c73c40();
    }
    return 0;
}
}   // namespace f4m_140e13fa0
