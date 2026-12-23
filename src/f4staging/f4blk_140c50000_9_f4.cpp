// src/f4staging/f4blk_140c50000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c59080
namespace f4m_140c59080 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_140c59080
{
    explicit ScopedMemoryContext_140c59080(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140c59080() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class Actor;
class MagicItem;
class EffectItem;

class ActiveEffect
{
public:
    ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ActiveEffect();

    char pad08[0x98 - 8];
};

// src: RTTI (class name)
class CureEffect : public ActiveEffect
{
public:
    CureEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
        : ActiveEffect(apCaster, apSpell, apEffect), eSpellType(1), eArchetypeID(-1) {}
    virtual ~CureEffect();

    static ActiveEffect* InstantiateCureDisease(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);

    int eSpellType;                 // 0x98
    int eArchetypeID;               // 0x9c
};

// src: PC_PDB_2019 0x140c59080
ActiveEffect* CureEffect::InstantiateCureDisease(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
    ScopedMemoryContext_140c59080 scope(0x5c);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0xa0, 0, false);
    return memory ? new (memory) CureEffect(apCaster, apSpell, apEffect) : 0;
}
}   // namespace f4m_140c59080

// @f4 0x140c59160
namespace f4m_140c59160 {
// Creates the active effect that cures paralysis.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class Actor;
class MagicItem;
class EffectItem;

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4e360
    ActiveEffect(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c4e550
    virtual ~ActiveEffect();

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
};

// src: PC_PDB_2019 (class name)
class CureEffect : public ActiveEffect {
public:
    CureEffect(Actor* target, MagicItem* item, EffectItem* effect, uint32_t cureType)
        : ActiveEffect(target, item, effect), unk98(0), cureType(cureType) {}

    // src: PC_PDB_2019 0x140c59080
    static ActiveEffect* InstantiateCureDisease(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59160
    static ActiveEffect* InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59320
    static ActiveEffect* InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect);

    uint32_t unk98;
    uint32_t cureType;  // src: reasoned name
};

// src: PC_PDB_2019 0x140c59160
ActiveEffect* CureEffect::InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect)
{
    ScopedMemoryContext context(0x5C);
    return new (MemoryManager::Instance().Allocate(sizeof(CureEffect), 0, false)) CureEffect(target, item, effect, 0x15);
}
}   // namespace f4m_140c59160

// @f4 0x140c59320
namespace f4m_140c59320 {
// Creates the active effect that cures poison.

// The thread's current memory context (allocations are filed under it).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the thread's allocations under one memory context for the life of the object.  src: reasoned name
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) { previous = DAT_146a8c9c0; DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class Actor;
class MagicItem;
class EffectItem;

// src: PC_PDB_2019 (class name)
class ActiveEffect {
public:
    // src: PC_PDB_2019 0x140c4e360
    ActiveEffect(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c4e550
    virtual ~ActiveEffect();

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
};

// src: PC_PDB_2019 (class name)
class CureEffect : public ActiveEffect {
public:
    CureEffect(Actor* target, MagicItem* item, EffectItem* effect, uint32_t value98, uint32_t cureType)
        : ActiveEffect(target, item, effect), unk98(value98), cureType(cureType) {}

    // src: PC_PDB_2019 0x140c59080
    static ActiveEffect* InstantiateCureDisease(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59160
    static ActiveEffect* InstantiateCureParalysis(Actor* target, MagicItem* item, EffectItem* effect);
    // src: PC_PDB_2019 0x140c59320
    static ActiveEffect* InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect);

    uint32_t unk98;
    uint32_t cureType;  // src: reasoned name
};

// src: PC_PDB_2019 0x140c59320
ActiveEffect* CureEffect::InstantiateCurePoison(Actor* target, MagicItem* item, EffectItem* effect)
{
    ScopedMemoryContext context(0x5C);
    return new (MemoryManager::Instance().Allocate(sizeof(CureEffect), 0, false)) CureEffect(target, item, effect, 5, 0xFFFFFFFF);
}
}   // namespace f4m_140c59320

// @f4 0x140c59c40
namespace f4m_140c59c40 {
class TESForm {
public:
  char header[0x1a];
  unsigned char cFormType;
};
class TBO_InstanceData;
class MagicItem;
class MagicTarget;
class TESObjectREFR;
class Actor;
class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() {
    return _InterlockedDecrement(&refCount);
  }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};

class DamageTypeForm : public TESForm {
public:
  char pad[0x28 - sizeof(TESForm)];
  MagicItem *spell;
};
class EffectSetting {
public:
  char pad[0x78];
  TESForm *damageType;
  TESForm *QDamageType() const { return damageType; }
};
class MagicCaster {
public:
  virtual void Unk_00();
  virtual void Unk_01();
  virtual void CastSpellImmediate(MagicItem *, bool, TESObjectREFR *, float,
                                  bool, float, Actor *);
};
class Actor {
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
  virtual void Unk_38();
  virtual void Unk_39();
  virtual void Unk_3A();
  virtual void Unk_3B();
  virtual void Unk_3C();
  virtual void Unk_3D();
  virtual void Unk_3E();
  virtual void Unk_3F();
  virtual void Unk_40();
  virtual void Unk_41();
  virtual void Unk_42();
  virtual void Unk_43();
  virtual void Unk_44();
  virtual void Unk_45();
  virtual void Unk_46();
  virtual void Unk_47();
  virtual void Unk_48();
  virtual void Unk_49();
  virtual void Unk_4A();
  virtual void Unk_4B();
  virtual void Unk_4C();
  virtual void Unk_4D();
  virtual void Unk_4E();
  virtual void Unk_4F();
  virtual void Unk_50();
  virtual void Unk_51();
  virtual void Unk_52();
  virtual void Unk_53();
  virtual void Unk_54();
  virtual void Unk_55();
  virtual void Unk_56();
  virtual void Unk_57();
  virtual void Unk_58();
  virtual void Unk_59();
  virtual void Unk_5A();
  virtual void Unk_5B();
  virtual void Unk_5C();
  virtual void Unk_5D();
  virtual void Unk_5E();
  virtual void Unk_5F();
  virtual void Unk_60();
  virtual void Unk_61();
  virtual void Unk_62();
  virtual void Unk_63();
  virtual void Unk_64();
  virtual void Unk_65();
  virtual void Unk_66();
  virtual void Unk_67();
  virtual void Unk_68();
  virtual void Unk_69();
  virtual void Unk_6A();
  virtual void Unk_6B();
  virtual void Unk_6C();
  virtual void Unk_6D();
  virtual void Unk_6E();
  virtual void Unk_6F();
  virtual void Unk_70();
  virtual void Unk_71();
  virtual void Unk_72();
  virtual void Unk_73();
  virtual void Unk_74();
  virtual void Unk_75();
  virtual void Unk_76();
  virtual void Unk_77();
  virtual void Unk_78();
  virtual void Unk_79();
  virtual void Unk_7A();
  virtual void Unk_7B();
  virtual MagicCaster *GetMagicCaster(int aSource);
};
class MagicTarget {
public:
  Actor *GetTargetAsActor();
};
extern bool FUN_140560d00(int arg0, Actor *arg1, ...);
extern const float DAT_142c48d60;

class ActiveEffect {
public:
  virtual void Unk_00();
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  EffectSetting *QEffectSetting() const;
  char pad[0x48 - 8];
  TESForm *spell;
  char pad2[0x80 - 0x50];
  float fMagnitude;
};
class DamageEffect : public ActiveEffect {
public:
  virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
  TESForm *GetDamageType() const {
    return (QEffectSetting() && QEffectSetting()->QDamageType() &&
            QEffectSetting()->QDamageType()->cFormType == 0xC)
               ? QEffectSetting()->QDamageType()
               : 0;
  }
};

// src: PC_PDB_2019 0x140c59c40
void DamageEffect::AdjustForPerks(Actor *apCaster, MagicTarget *apTarget) {
  ActiveEffect::AdjustForPerks(apCaster, apTarget);
  TESForm *damageType = GetDamageType();
  if (damageType) {
    Actor *apTargetActor = apTarget ? apTarget->GetTargetAsActor() : 0;
    BGSObjectInstance spellInstance(spell, 0);
    BGSObjectInstance targetInstance(apTargetActor ? (TESForm *)apTargetActor : 0, 0);
    BGSObjectInstance damageTypeInstance(damageType, 0);
    BGSObjectInstance casterInstance((TESForm *)apCaster, 0);
    float fmagnitude = fMagnitude;
    if (apCaster)
      FUN_140560d00(0x70, apCaster, &targetInstance, &spellInstance,
                    &damageTypeInstance, &fmagnitude);
    if (apTargetActor)
      FUN_140560d00(0x71, apTargetActor, &casterInstance, &spellInstance,
                    &damageTypeInstance, &fmagnitude);
    fMagnitude = fmagnitude;
    if (apCaster && ((DamageTypeForm *)damageType)->spell)
      apCaster->GetMagicCaster(3)->CastSpellImmediate(
          ((DamageTypeForm *)damageType)->spell, false, (TESObjectREFR *)apTargetActor,
          DAT_142c48d60, false, 0.0f, 0);
  }
}
}   // namespace f4m_140c59c40

// @f4 0x140c59e60
namespace f4m_140c59e60 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContext
{
	AllocContext(int32_t a_context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_context; }
	void Restore() { DAT_146a8c9c0 = saved; }

	int32_t saved;
};

class MemoryManager  // src: RTTI
{
public:
	void FUN_141b0f450(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

struct GameData
{
	uint8_t unk00[0xD8];
	void*   unkD8;  // D8
};

GameData* FUN_14006b1f0();

class __declspec(novtable) ActiveEffectBase
{
public:
	ActiveEffectBase(void* a_caster, void* a_target, void* a_effect, void* a_source) { FUN_140c8a890(a_caster, a_target, a_effect, a_source); }

	void FUN_140c8a890(void* a_caster, void* a_target, void* a_effect, void* a_source) throw();  // initialize

	virtual void Unk00();

	static void* operator new(size_t a_size)
	{
		if (DAT_1438cce00 != 2)
			DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
		return DAT_1438cc980.Allocate(a_size, 0, false);
	}
	static void operator delete(void* a_memory);

	uint8_t unk08[0xA0];
};

class DamageEffect : public ActiveEffectBase  // src: RTTI
{
public:
	DamageEffect(void* a_caster, void* a_target, void* a_effect, void* a_source) : ActiveEffectBase(a_caster, a_target, a_effect, a_source) {}

	virtual void Unk00();
};

DamageEffect* FUN_140c59e60(void* a_caster, void* a_target, void* a_effect)
{
	AllocContext context(0x5C);
	DamageEffect* effect = new DamageEffect(a_caster, a_target, a_effect, FUN_14006b1f0()->unkD8);
	context.Restore();
	return effect;
}
}   // namespace f4m_140c59e60
