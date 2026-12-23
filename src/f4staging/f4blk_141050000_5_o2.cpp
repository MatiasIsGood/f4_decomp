// src/f4staging/f4blk_141050000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>

// @f4 0x141055180
namespace f4m_141055180 {
struct Object2;

struct Object2Vtbl
{
    void* pad0[105];
    int (*vf105)(Object2*, void*);
};

struct Object2
{
    Object2Vtbl* vtbl;
};

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18;
    float m20;
    float m24;
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68;
    uint8_t pad6c[0x10c];
    void* m178;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
};

extern int DAT_1438cce04;
extern float DAT_145ac7a08;
extern "C" void* FUN_140023870(void*, void*);
extern "C" float FUN_14123d9d0(void*, void*);

void FUN_141055180(Object* apArg1, Object3* apArg2)
{
    int tmp;
    StackObj20 tmp2;
    Object2* obj = apArg1->m18;
    int result = obj->vtbl->vf105(obj, apArg2);
    if (result == 2)
    {
        void* value2 = apArg2->m178;
        tmp = apArg2->m68;
        tmp2.m10 = value2;
        int* sub = value2 != 0 ? &DAT_1438cce04 : &tmp;
        int value4 = *sub;
        tmp2.m0 = 0;
        tmp2.m18 = value4;
        void* value6;
        Object5* value8;
        if (value4 != 0)
        {
            FUN_140023870(&tmp2.m18, &tmp2);
            value8 = (Object5*)tmp2.m0;
            value6 = value8;
            tmp2.m8 = value8;
        }
        else
        {
            value6 = value2;
            value8 = 0;
            tmp2.m8 = value2;
        }
        float result3 = FUN_14123d9d0(value6, apArg1->m18);
        apArg1->m20 = DAT_145ac7a08;
        apArg1->m24 = result3;
        if (value8 != 0)
        {
            Object6* sub2 = (Object6*)&value8->m20;
            long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
            if (((result4 - 1) & 0x3ff) == 0)
            {
                sub2->vf1();
            }
        }
    }
}
}   // namespace f4m_141055180

// @f4 0x141055330
namespace f4m_141055330 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Object k20;
	Member28_Object k28;
};

void FUN_14108be40();
void FUN_14108bad0(unsigned __int64, unsigned __int64);
void FUN_140e8f060(void*, unsigned __int64);

void FUN_141055330(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108be40();
	FUN_14108bad0(auiArg1, apThis->u10);
	FUN_140e8f060(&apThis->k20, auiArg1);
	FUN_140e8f060(&apThis->k28, auiArg1);
}
}   // namespace f4m_141055330

// @f4 0x141055380
namespace f4m_141055380 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void FUN_14108b4b0(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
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
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        FUN_14108b4b0(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts an offensive spell.  src: PC_PDB_2019 CombatMagicCasterOffensive
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CastTimer;
    AITimer WaitTimer;
};

// Reads the magic item and both timers from a save game.  src: PC_PDB_2019 0x141055380
void CombatMagicCasterOffensive::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CastTimer.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141055380

// @f4 0x141055400
namespace f4m_141055400 {
extern uint32_t DAT_145ad80b4, DAT_145ad80b0;
extern const char DAT_142d5d0a8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterOffensive; caches the registered type ID.
uint32_t FUN_141055400() {
    if (!(DAT_145ad80b4 & 1)) {
        DAT_145ad80b4 |= 1;
        return DAT_145ad80b0 = FUN_14108a550(DAT_142d5d0a8);
    }
    return DAT_145ad80b0;
}
}   // namespace f4m_141055400

// @f4 0x141055460
namespace f4m_141055460 {
extern float DAT_143721d70; // the threshold

struct FUN_141055460_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 3 when the data's value (0x10) is below the threshold, else 2.
struct FUN_141055460_Owner
{
    int32_t FUN_141055460() const;

    uint8_t             unk00[0x10];
    FUN_141055460_Data* data; // 0x10
};

int32_t FUN_141055460_Owner::FUN_141055460() const
{
    return (DAT_143721d70 > data->value) + 2;
}
}   // namespace f4m_141055460

// @f4 0x141055480
namespace f4m_141055480 {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo;
class ActorValue {
public:
  ActorValueInfo *pABSORB_CHANCE, *pACTION_POINTS;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  float GetActorValuePercentage(const ActorValueInfo &) const;
  bool IsPointInAimCone(const NiPoint3 &, float) const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char targetState[0x20];
  bool bTargetDetected;
  bool CheckTargetEngaged() const;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  class CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  CombatState *GetState() const { return pCombatState; }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatUtilities {
public:
  static bool IsInAttackRange(Actor *, TESObjectREFR *, float);
};
class CombatMagicCaster {
protected:
  static bool CheckAlreadyCast(Actor *, const MagicItem *);
  static bool CheckTargetValid(const CombatController *, Actor *,
                               const CombatInventoryItemMagic *);
};
class CombatMagicCasterWard : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *,
                               const CombatInventoryItemMagic *) throw();
};
extern float DAT_143721f80, DAT_143721fb0, DAT_143721cf8, DAT_143721d10,
    DAT_145ad7864;
// src: PC_PDB_2019 0x141055480
bool CombatMagicCasterWard::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool equip = false;
  ActorRef spattacker(apCombatController->Attacker());
  ActorValue &values = BSTSingletonImplicit<ActorValue>::QInstance();
  float minimum = DAT_143721f80;
  if (spattacker.actor->GetActorValuePercentage(*values.pACTION_POINTS) >
          minimum &&
      !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem()) &&
      CheckTargetValid(apCombatController, spattacker.actor, apMagicItem)) {
    ActorRef sptarget(apCombatController->Target());
    if (CombatUtilities::IsInAttackRange(sptarget.actor, spattacker.actor,
                                         DAT_143721fb0)) {
      if (apMagicItem->fDuration > DAT_143721cf8)
        equip = apCombatController->GetState()->bTargetDetected;
      else if (apMagicItem->fDuration > DAT_143721d10)
        equip = apCombatController->GetState()->CheckTargetEngaged();
      else
        equip = sptarget.actor->IsPointInAimCone(spattacker.actor->location,
                                                 DAT_145ad7864);
    }
  }
  return equip;
}
}   // namespace f4m_141055480

// @f4 0x1410556a0
namespace f4m_1410556a0 {
// src: reasoned layout from this function: the caster's spell data (a float at +0x40)
struct WardCasterData {
    uint8_t unk00[0x40];
    float unk40;   // 40
};

// src: reasoned layout from this function: the target's data (a flag at +0x20)
struct WardTargetData {
    uint8_t unk00[0x20];
    bool unk20;    // 20
};

// src: reasoned layout from this function: the combat context (the target's data at +0x48)
struct WardContext {
    uint8_t unk00[0x48];
    WardTargetData* target;   // 48
};

// src: RTTI (.?AVCombatMagicCasterWard@@, a CombatMagicCaster); fields from this function
struct CombatMagicCasterWardView {
    uint8_t unk00[0x10];
    WardCasterData* data;   // 10
};

extern float DAT_143721cf8;   // the upper threshold
extern float DAT_143721d10;   // the lower threshold
bool FUN_141054cc0(CombatMagicCasterWardView* caster, WardContext* context);                 // first base check
bool FUN_141054e80(CombatMagicCasterWardView* caster, WardContext* context);                 // the blocking check
bool FUN_141054de0(CombatMagicCasterWardView* caster, WardContext* context);                 // second base check
bool FUN_14108d8d0(WardTargetData* target);                                                  // the target test
bool FUN_1410559c0(CombatMagicCasterWardView* caster, WardContext* context, uint32_t flags);  // a further check
bool FUN_141055d30(CombatMagicCasterWardView* caster, WardContext* context);                 // the last check

// src: RTTI (slot 6 of CombatMagicCasterWard's vtable); the function's name is not known. After the three base
// checks, answers by the caster's +0x40 value: above the upper threshold the target's flag, above the lower one the
// target test, otherwise either of the two further checks.
bool FUN_1410556a0(CombatMagicCasterWardView* caster, WardContext* context)
{
    if (!FUN_141054cc0(caster, context) || FUN_141054e80(caster, context) || !FUN_141054de0(caster, context)) {
        return false;
    }
    float value = caster->data->unk40;
    if (value > DAT_143721cf8) {
        return context->target->unk20;
    }
    if (value > DAT_143721d10) {
        return FUN_14108d8d0(context->target);
    }
    if (FUN_1410559c0(caster, context, 0) || FUN_141055d30(caster, context)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1410556a0

// @f4 0x1410558c0
namespace f4m_1410558c0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Object k20;
};

void FUN_14108be40();
void FUN_14108bad0(unsigned __int64, unsigned __int64);
void FUN_140e8f060(void*, unsigned __int64);

void FUN_1410558c0(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108be40();
	FUN_14108bad0(auiArg1, apThis->u10);
	FUN_140e8f060(&apThis->k20, auiArg1);
}
}   // namespace f4m_1410558c0

// @f4 0x141055900
namespace f4m_141055900 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void FUN_14108b4b0(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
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
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        FUN_14108b4b0(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts a ward.  src: PC_PDB_2019 CombatMagicCasterWard
class CombatMagicCasterWard : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CooldownTimer;
};

// Reads the magic item and the cooldown timer from a save game.  src: PC_PDB_2019 0x141055900
void CombatMagicCasterWard::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CooldownTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141055900

// @f4 0x141055980
namespace f4m_141055980 {
extern uint32_t DAT_145ad80bc, DAT_145ad80b8;
extern const char DAT_142d5d148[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterWard; caches the registered type ID.
uint32_t FUN_141055980() {
    if (!(DAT_145ad80bc & 1)) {
        DAT_145ad80bc |= 1;
        return DAT_145ad80b8 = FUN_14108a550(DAT_142d5d148);
    }
    return DAT_145ad80b8;
}
}   // namespace f4m_141055980

// @f4 0x141055e30
namespace f4m_141055e30 {
// addr: 0x141055e30
// src: public symbol PC_PDB_2019 0x141055e30
// CombatMagicCasterRestore::CombatMagicCasterRestore(CombatInventoryItemMagic*)

extern void* DAT_142c4cc38[];
extern void* DAT_142d5cfb8[];
extern void* DAT_142d5d168[];
extern volatile long DAT_145c08e70;

struct ActorValueInfo_141055e30;
struct EffectSetting_141055e30 { unsigned char pad[0xd8]; ActorValueInfo_141055e30* pPrimaryAV; };
struct EffectItem_141055e30 { unsigned char pad[0x10]; EffectSetting_141055e30* pSetting; };

struct Item_141055e30 {
    void** vftable;
    long m_uiRefCount;
    void* GetItem() throw() { return ((void* (*)(Item_141055e30*))vftable[0xb0 / 8])(this); }
};

struct MagicItem_141055e30 : Item_141055e30 {
    unsigned char pad2[0x38 - 0x10];
    EffectItem_141055e30* pEffect;
};

struct RefObj_141055e30 {
    void** vftable;
    long m_uiRefCount;
    __forceinline RefObj_141055e30() throw() : vftable(DAT_142c4cc38), m_uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
};

struct ItemPtr_141055e30 {
    Item_141055e30* m_pObject;
    __forceinline ItemPtr_141055e30(Item_141055e30* p) throw() : m_pObject(p) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    __forceinline Item_141055e30* operator->() const throw() { return m_pObject; }
};

struct Caster_141055e30 : RefObj_141055e30 {
    ItemPtr_141055e30 pItem;
    void* pData;
    __forceinline Caster_141055e30(Item_141055e30* apItem) throw() : pItem((vftable = DAT_142d5cfb8, apItem)) {
        pData = pItem->GetItem();
    }
};

struct TimeStamp_141055e30 { float fTime; __forceinline TimeStamp_141055e30(float f) throw() : fTime(f) {} };

struct CasterRestore_141055e30 : Caster_141055e30 {
    TimeStamp_141055e30 fCastStartTimeStamp;
    float fTotalMagnitude;
    ActorValueInfo_141055e30* pActorValue;
    CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw();
};

CasterRestore_141055e30::CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw() : Caster_141055e30(apMagicItem), fCastStartTimeStamp((vftable = DAT_142d5d168, -FLT_MAX))
{
    fTotalMagnitude = 0.0f;
    pActorValue = apMagicItem->pEffect->pSetting->pPrimaryAV;
}
}   // namespace f4m_141055e30

// @f4 0x141055ec0
namespace f4m_141055ec0 {
class CombatMagicCasterRestore;

unsigned int FUN_141055ec0(const CombatMagicCasterRestore*)
{
    return 0x1u;
}
}   // namespace f4m_141055ec0
