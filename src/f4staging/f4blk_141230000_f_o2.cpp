// src/f4staging/f4blk_141230000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14123f090
namespace f4m_14123f090 {
extern float DAT_143724278;
extern float DAT_1437242a8;
extern float DAT_143724290;
extern float DAT_143724260;

float FUN_1410b6a90(void* self);
float FUN_14123ba50(float a, float b, float c, float d, float e);

float FUN_14123f090(void* self)
{
    float a = FUN_1410b6a90(self);
    return FUN_14123ba50(a, DAT_143724290 * DAT_143724290, DAT_1437242a8 * DAT_1437242a8, DAT_143724260, DAT_143724278);
}
}   // namespace f4m_14123f090

// @f4 0x14123f0e0
namespace f4m_14123f0e0 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143722e68;
extern float DAT_143722e80;

// src: reasoned name (passes the float at offset 0x44 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143722e68 and DAT_143722e80, on to FUN_14123ba30).
float FUN_14123f0e0(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x44), DAT_143722e68, DAT_143722e80);
}
}   // namespace f4m_14123f0e0

// @f4 0x14123f110
namespace f4m_14123f110 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143723060;
extern float DAT_143723078;

// src: reasoned name (passes the float at offset 0x48 of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143723060 and DAT_143723078, on to FUN_14123ba30).
float FUN_14123f110(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x48), DAT_143723060, DAT_143723078);
}
}   // namespace f4m_14123f110

// @f4 0x14123f140
namespace f4m_14123f140 {
char* FUN_140dfcb30(void* object);
float FUN_14123ba30(float value, float low, float high);
extern float DAT_143723198;
extern float DAT_1437231b0;

// src: reasoned name (passes the float at offset 0x4C of the object FUN_140dfcb30 returns, with the two global limits
// DAT_143723198 and DAT_1437231b0, on to FUN_14123ba30).
float FUN_14123f140(void* object)
{
    return FUN_14123ba30(*reinterpret_cast<float*>(FUN_140dfcb30(object) + 0x4C), DAT_143723198, DAT_1437231b0);
}
}   // namespace f4m_14123f140

// @f4 0x14123f170
namespace f4m_14123f170 {
float MapRangeClamped(float value, float inMin, float inMax, float outMin, float outMax);

extern const float DAT_143723ac8;
extern const float DAT_143723ae0;
extern const float DAT_143723af8;
extern const float DAT_143723b10;

struct Object_14123f170;
float FUN_1410b6a90(Object_14123f170* object); // squared distance

struct Object_14123f170
{
    float FUN_14123f170();
};

float Object_14123f170::FUN_14123f170()
{
    float value = FUN_1410b6a90(this);
    return MapRangeClamped(value, DAT_143723ac8 * DAT_143723ac8, DAT_143723ae0 * DAT_143723ae0, DAT_143723af8, DAT_143723b10);
}
}   // namespace f4m_14123f170

// @f4 0x14123f200
namespace f4m_14123f200 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123f200(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123f200

// @f4 0x14123f280
namespace f4m_14123f280 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123f280(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123f280

// @f4 0x14123f310
namespace f4m_14123f310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14123f310(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123f310

// @f4 0x14123f330
namespace f4m_14123f330 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14123f330(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123f330

// @f4 0x14123f380
namespace f4m_14123f380 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123f380(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123f380

// @f4 0x14123f3d0
namespace f4m_14123f3d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123f3d0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123f3d0

// @f4 0x14123f4d0
namespace f4m_14123f4d0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123f4d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123f4d0

// @f4 0x14123f520
namespace f4m_14123f520 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123f520(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123f520

// @f4 0x14123f610
namespace f4m_14123f610 {
float LerpByFactor(float value, float from, float to);
float FUN_14123f570(void* actor);
float FUN_14123ba50(float value, float fromLow, float fromHigh, float toLow, float toHigh);

extern float DAT_14371e290;
extern float DAT_14371e2a8;
extern float DAT_14371e2c0;
extern float DAT_14371e2d8;
extern float DAT_145ac7a08;

struct TimeStamp {
    float seconds;
};

struct CombatState {
    uint8_t unk00[0x58];
    TimeStamp lastHit;
};

struct CombatProcess {
    uint8_t unk00[0x48];
    CombatState* state;
};

struct CombatActor {
    float FUN_14123f610();

    uint8_t unk000[0x328];
    CombatProcess* process;
};

// The actor's aggression, raised while recently hit.
float CombatActor::FUN_14123f610() {
    float base = LerpByFactor(FUN_14123f570(this), DAT_14371e290, DAT_14371e2a8);
    if (process) {
        TimeStamp hit = process->state->lastHit;
        float elapsed = DAT_145ac7a08 - hit.seconds;
        float limit = DAT_14371e2c0;
        if (elapsed >= limit) {
            elapsed = limit;
        }
        return FUN_14123ba50(elapsed, 0.0f, limit, 0.0f, DAT_14371e2d8 * base) + base;
    }
    return base;
}
}   // namespace f4m_14123f610

// @f4 0x14123f760
namespace f4m_14123f760 {
extern float DAT_14371d918;
extern float DAT_14371d930;

float LerpByFactor(float, float, float);
float FUN_14123f570();

float FUN_14123f760()
{
    return LerpByFactor(FUN_14123f570(), DAT_14371d918, DAT_14371d930);
}
}   // namespace f4m_14123f760

// @f4 0x14123f790
namespace f4m_14123f790 {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class IMovementState {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual float GetCurrentSpeed() const;
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrAndMagicTarget[0x128];
  IMovementState movementState;
  char actorState[0x418 - 0x130];
  TESRace *pRace;
};

extern const float DAT_142c7f024;

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x98];
    RangedData *pRangedData;
    char effects[0x28];
    float fSpeed;
    char range[0xc];
    float fAttackDelaySec;
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = DAT_142c7f024;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  float Speed(const InstanceData *data) const {
    return data ? data->fSpeed : WeaponData.fSpeed;
  }
  float AttackDelay(const InstanceData *data) const {
    return data ? data->fAttackDelaySec : WeaponData.fAttackDelaySec;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Speed() const {
    T *weapon = object; return weapon->Speed(data);
  }
  float AttackDelay() const {
    T *weapon = object; return weapon->AttackDelay(data);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float FUN_14123f570(Actor &);
extern float FUN_14123ba30(float, float, float);
extern float FUN_141b12e50(float, float);
extern float FUN_1412402a0(Actor *, const Weapon &);
extern float FUN_14123ba50(float, float, float, float, float);
extern unsigned FUN_140661790(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMax;

static inline float CrippledTime(const Actor &arActor) {
  if (arActor.pRace->HasFlag(19)) {
    unsigned injuries = FUN_140661790(arActor);
    if (injuries > 1)
      return FUN_141b12e50(
          fCombatRangedGunFireWaitCrippledMultipleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledMultipleTimeMax.uValue.f);
    if (injuries)
      return FUN_141b12e50(
          fCombatRangedGunFireWaitCrippledSingleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledSingleTimeMax.uValue.f);
  }
  return 0.0f;
}

class CombatAIFormulas {
public:
  static float CalcRangedGunFireWaitTime(Actor *, const Weapon &);
};

// src: PC_PDB_2019 0x14123f790
float CombatAIFormulas::CalcRangedGunFireWaitTime(Actor *apActor,
                                                  const Weapon &arWeapon) {
  TESObjectWEAP *weapon = arWeapon.object;
  const TESObjectWEAP::InstanceData *data = arWeapon.data;
  float time = weapon->AttackDelay(data) / weapon->Speed(data) -
               weapon->ChargeTime(data) / weapon->Speed(data);
  time = time > 0.0f ? time : 0.0f;
  float offensive = FUN_14123f570(*apActor);
  float maxWait =
      FUN_14123ba30(offensive, fCombatRangedGunFireWaitTimeMax.uValue.f,
                    fCombatRangedGunFireWaitTimeMin.uValue.f);
  time += FUN_141b12e50(0.0f, FUN_141b12e50(0.0f, maxWait));
  float recoil = FUN_1412402a0(apActor, arWeapon);
  time += FUN_14123ba50(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMax.uValue.f);
  time += CrippledTime(*apActor);
  float speedMult = 0.0f;
  float speed = apActor->movementState.GetCurrentSpeed();
  if (speed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
    float multMin = fCombatRangedGunFireWaitMovementSpeedMultMin.uValue.f;
    speedMult = FUN_141b12e50(
        multMin,
        FUN_14123ba50(speed, fCombatRangedGunMovementSpeedMin.uValue.f,
                      fCombatRangedGunMovementSpeedMax.uValue.f, multMin,
                      fCombatRangedGunFireWaitMovementSpeedMultMax.uValue.f));
  }
  return (speedMult + 1.0f) * time;
}
}   // namespace f4m_14123f790

// @f4 0x14123f980
namespace f4m_14123f980 {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class IMovementState {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual float GetCurrentSpeed() const;
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char refrAndMagicTarget[0x128];
  IMovementState movementState;
  char actorState[0x418 - 0x130];
  TESRace *pRace;
};

extern const float DAT_142c7f024;

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x98];
    RangedData *pRangedData;
    char effects[0x28];
    float fSpeed;
    char range[0xc];
    float fAttackDelaySec;
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = DAT_142c7f024;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  float Speed(const InstanceData *data) const {
    return data ? data->fSpeed : WeaponData.fSpeed;
  }
  float AttackDelay(const InstanceData *data) const {
    return data ? data->fAttackDelaySec : WeaponData.fAttackDelaySec;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Speed() const {
    T *weapon = object; return weapon->Speed(data);
  }
  float AttackDelay() const {
    T *weapon = object; return weapon->AttackDelay(data);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float FUN_14123f570(Actor &);
extern float FUN_14123ba30(float, float, float);
extern float FUN_141b12e50(float, float);
extern float FUN_1412402a0(Actor *, const Weapon &);
extern float FUN_14123ba50(float, float, float, float, float);
extern unsigned FUN_140661790(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunFireWaitMovementSpeedMultMax;

static inline float CrippledTime(const Actor &arActor) {
  if (arActor.pRace->HasFlag(19)) {
    unsigned injuries = FUN_140661790(arActor);
    if (injuries > 1)
      return FUN_141b12e50(
          fCombatRangedGunFireWaitCrippledMultipleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledMultipleTimeMax.uValue.f);
    if (injuries)
      return FUN_141b12e50(
          fCombatRangedGunFireWaitCrippledSingleTimeMin.uValue.f,
          fCombatRangedGunFireWaitCrippledSingleTimeMax.uValue.f);
  }
  return 0.0f;
}

class CombatAIFormulas {
public:
  static float CalcRangedGunSuppressionFireWaitTime(Actor *, const Weapon &);
};

// src: PC_PDB_2019 0x14123f980
float CombatAIFormulas::CalcRangedGunSuppressionFireWaitTime(Actor *apActor,
                                                  const Weapon &arWeapon) {
  TESObjectWEAP *weapon = arWeapon.object;
  const TESObjectWEAP::InstanceData *data = arWeapon.data;
  float time = weapon->AttackDelay(data) / weapon->Speed(data) -
               weapon->ChargeTime(data) / weapon->Speed(data);
  time = time > 0.0f ? time : 0.0f;
  float offensive = FUN_14123f570(*apActor);
  float maxWait =
      FUN_14123ba30(offensive, fCombatRangedGunSuppressionFireWaitTimeMax.uValue.f,
                    fCombatRangedGunSuppressionFireWaitTimeMin.uValue.f);
  time += FUN_141b12e50(0.0f, FUN_141b12e50(0.0f, maxWait));
  float recoil = FUN_1412402a0(apActor, arWeapon);
  time += FUN_14123ba50(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunSuppressionFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunSuppressionFireWaitRecoilTimeMax.uValue.f);
  time += CrippledTime(*apActor);
  float speedMult = 0.0f;
  float speed = apActor->movementState.GetCurrentSpeed();
  if (speed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
    float multMin = fCombatRangedGunFireWaitMovementSpeedMultMin.uValue.f;
    speedMult = FUN_141b12e50(
        multMin,
        FUN_14123ba50(speed, fCombatRangedGunMovementSpeedMin.uValue.f,
                      fCombatRangedGunMovementSpeedMax.uValue.f, multMin,
                      fCombatRangedGunFireWaitMovementSpeedMultMax.uValue.f));
  }
  return (speedMult + 1.0f) * time;
}
}   // namespace f4m_14123f980

// @f4 0x14123fb70
namespace f4m_14123fb70 {
class BSHandleRefObject : public NiRefObject
{
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

// Layout not modelled (48 bytes).
struct OBJ_REFR
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;         // +0xB8
    OBJ_REFR data;                      // +0xC0
    LOADED_REF_DATA* pLoadedData;       // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;              // meaning unknown
    unsigned short usRefScale;          // +0x108
    unsigned char eModelState;          // +0x10A
    bool bPredestroyed;                 // +0x10B
    uint32_t uiUnknown10C;              // meaning unknown
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};
class ActorState
{
public:
    virtual ~ActorState();
    uint64_t uiUnknown08;   // meaning unknown
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation; class AIProcess; class ActorMover; class BGSKeyword; class TESPackage; class CombatController;
class TESFaction; class BGSDialogueBranch; class ActorMagicCaster; class MagicItem; class CastPowerItem; class TESRace;
template <class T, class Owner> struct NiTFlags
{
    T flags;   // name is a guess
};
struct AITimeStamp { float fTimeStamp; };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    float fUpdateTargetTimer;                 // +0x2D4
    NiPoint3 EditorLocCoord;                  // +0x2D8
    NiPoint3 EditorLocRot;                    // +0x2E4
    TESForm* pEditorLocForm;                  // +0x2F0
    BGSLocation* pEditorLocation;             // +0x2F8
    AIProcess* pCurrentProcess;               // +0x300
    ActorMover* pActorMover;                  // +0x308
    BGSKeyword* pSpeakingAnimArchType;        // +0x310
    uint64_t uiUnknown318;                    // meaning unknown
    TESPackage* pInitialPackage;              // +0x320
    CombatController* pCombatController;      // +0x328
    TESFaction* pVendorFaction;               // +0x330
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360,
        uiUnknown368;                         // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;      // +0x370
    uint32_t uiUnknown378;                    // meaning unknown
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;   // +0x37C
    BSPointerHandle<Actor> hCurrentCombatTarget;          // +0x380
    BSPointerHandle<Actor> hMyKiller;                     // +0x384
    float fCheckMyDeadBodyTimer;              // +0x388
    float fVoiceTimer;                        // +0x38C
    float fVoiceLengthTotal;                  // +0x390
    float fUnderWaterTimer;                   // +0x394
    int iThiefCrimeStamp;                     // +0x398
    int iActionValue;                         // +0x39C
    float fTimeronAction;                     // +0x3A0
    AITimeStamp fCalculateVendorFactionTimer; // +0x3A4
    unsigned int iIntimidateBribeDayStamp;    // +0x3A8
    float fEquippedWeight;                    // +0x3AC
    uint64_t uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;   // meaning unknown
    ActorMagicCaster* pMagicCastersA[4];      // +0x3C8
    MagicItem* pSelectedSpell[4];             // +0x3E8
    CastPowerItem* pCastPowerItems;           // +0x408
    TESForm* pSelectedPower;                  // +0x410
    TESRace* pRace;                           // +0x418
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESSpellList : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSSkinForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
};

class BGSAttackDataForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSPreloadable : public BaseFormComponent
{
};

class TESModel : public BaseFormComponent
{
public:
    const char* cModel;         // 0x08 a BSFixedString in the game
    void* pTexturesA;           // 0x10
    void* pMaterialsA;          // 0x18
    uint32_t* pAddonsA;         // 0x20
    uint8_t uiNumTextures;      // 0x28
    uint8_t uiNumTexturesSRGB;  // 0x29
    uint8_t uiNumAddons;        // 0x2A
    uint8_t NumMaterials;       // 0x2B
    uint8_t cFlags;             // 0x2C
};

// Race record data; only the flags word is named (name is a guess).
struct RACE_DATA
{
    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint32_t uiFlags;      // +0x58 guess
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm, public BGSAttackDataForm,
                public BGSPropertySheet, public BGSPreloadable
{
public:
    TESModel pSkeletonModel[2];          // +0xC0
    TESModel pSkeletonChargenModel[2];   // +0x120
    RACE_DATA Data;                      // +0x180
};

class TESObject : public TESForm
{
};

// BoundData, ObjectTemplate, PreviewTransform and SoundTagComponent in the pdb; not used here.
class TESBoundObject : public TESObject
{
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown8;  // meaning unknown
};

// Projectile record data; only the flags word is named (name is a guess).
class BGSProjectileData
{
public:
    uint32_t uiFlags;  // +0x00
};

class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable,
                      public BGSDestructibleObjectForm
{
public:
    BGSProjectileData Data;  // +0xC0
};

class TESAmmo;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long uiRefCount;  // name is a guess
};

class TESObjectWEAP :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSEquipType,
    public BGSPreloadable,
    public BGSMessageIcon,
    public BGSPickupPutdownSounds,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    // Type name from the SetupBowData symbol. SetFireSeconds writes the fire time.
    struct RangedData
    {
        BGSProjectile* pOverrideProjectile;  // +0x00 name is a guess (GetProjectile reads it first)
        float fFireSeconds;                  // +0x08
    };

    struct InstanceData : TBO_InstanceData
    {
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint64_t uiUnknown58;  // meaning unknown
        uint64_t uiUnknown60;  // meaning unknown
        TESAmmo* pAmmo;               // +0x68 name is a guess (passed to GetProjectile as the ammo)
        uint64_t uiUnknown70;  // meaning unknown
        uint64_t uiUnknown78;  // meaning unknown
        uint64_t uiUnknown80;  // meaning unknown
        uint64_t uiUnknown88;  // meaning unknown
        uint64_t uiUnknown90;  // meaning unknown
        RangedData* pRangedData;      // +0x98 name is a guess
        uint64_t uiUnknownA0;  // meaning unknown
        uint64_t uiUnknownA8;  // meaning unknown
        uint64_t uiUnknownB0;  // meaning unknown
        uint64_t uiUnknownB8;  // meaning unknown
        uint64_t uiUnknownC0;  // meaning unknown
        uint64_t uiUnknownC8;  // meaning unknown
        float fMaxRange;              // +0xD0 name is a guess: scaled into the burst distance limits
        uint32_t uiUnknownD4;  // meaning unknown
        uint64_t uiUnknownD8;  // meaning unknown
        uint64_t uiUnknownE0;  // meaning unknown
        uint64_t uiUnknownE8;  // meaning unknown
        uint64_t uiUnknownF0;  // meaning unknown
        uint64_t uiUnknownF8;  // meaning unknown
        uint64_t uiUnknown100; // meaning unknown
        uint64_t uiUnknown108; // meaning unknown
        unsigned int uiFlags;         // +0x110 name is a guess
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    InstanceData weaponData;  // +0x198
};

class BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;                                  // +00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;  // +08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const TESObjectREFR* apOtherRef);  // parameter names are guesses
};

class CombatFormulas
{
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& arActor);  // parameter name is a guess
};

namespace BSRandom
{
    float Float(float afMin, float afMax);
}

float MapRangeClamped(float afValue, float afInMin, float afInMax, float afOutMin, float afOutMax);

class CombatAIFormulas
{
public:
    static float CalcRangedGunRecoil(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    static float Interpolate(float afValue, float afInMin, float afInMid, float afInMax, float afOutMin,
                             float afOutMid, float afOutMax);  // parameter names are guesses
    static float CalcRangedGunBurstFireTime(Actor* apActor, Actor* apTarget,
                                            const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeContinuous;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult;
extern const float DAT_142c7f024;  // default fire time (0.0) when the weapon has no ranged data

// src: PC_PDB_2019 0x14123fb70
float CombatAIFormulas::CalcRangedGunBurstFireTime(Actor* apActor, Actor* apTarget,
                                                   const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    typedef TESObjectWEAP::InstanceData InstanceData;

    float fRecoil = CalcRangedGunRecoil(apActor, arWeapon);
    InstanceData* pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    TESAmmo* pAmmo = pData ? pData->pAmmo : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.pAmmo;
    BGSProjectile* pProjectile = static_cast<TESObjectWEAP*>(arWeapon.pObject)->GetProjectile(pAmmo, pData);

    float fFireTime;
    float fCrippledMult = 0.0f;
    if (fRecoil > 0.0f && !(pProjectile && (bool)((pProjectile->Data.uiFlags >> 12) & 1)))
    {
        fFireTime = Interpolate(fRecoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
            fCombatRangedGunAutomaticRecoilMid.uValue.f, fCombatRangedGunAutomaticRecoilMax.uValue.f,
            fCombatRangedGunBurstFireTimeMax.uValue.f, fCombatRangedGunBurstFireTimeMid.uValue.f,
            fCombatRangedGunBurstFireTimeMin.uValue.f);
    }
    else
    {
        fFireTime = fCombatRangedGunBurstFireTimeContinuous.uValue.f;
    }

    pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    const bool bChargeFire = pData ? ((pData->uiFlags >> 9) & 1) != 0
        : ((static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.uiFlags >> 9) & 1) != 0;
    float fChargeTime;
    if (bChargeFire)
    {
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arWeapon.pObject);
        float fFireSeconds = DAT_142c7f024;
        TESObjectWEAP::RangedData* pRangedData = (pData && pData->pRangedData) ? pData->pRangedData
            : pWeapon->weaponData.pRangedData;
        if (pRangedData)
            fFireSeconds = pRangedData->fFireSeconds;
        fChargeTime = fCombatRangedGunChargeFireTimeMult.uValue.f * fFireSeconds;
    }
    else
    {
        fChargeTime = 0.0f;
    }
    fFireTime += fChargeTime;

    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(apActor, apTarget);
    pData = static_cast<InstanceData*>(arWeapon.spInstanceData.pPtr);
    float fMinDistance = (pData ? pData->fMaxRange
        : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.fMaxRange)
        * fCombatRangedGunBurstFireTimeMinDistanceMult.uValue.f;
    fMinDistance = fMinDistance > fCombatRangedGunBurstFireTimeMinDistance.uValue.f ? fMinDistance
        : fCombatRangedGunBurstFireTimeMinDistance.uValue.f;
    float fMaxDistance = (pData ? pData->fMaxRange
        : static_cast<TESObjectWEAP*>(arWeapon.pObject)->weaponData.fMaxRange)
        * fCombatRangedGunBurstFireTimeMaxDistanceMult.uValue.f;
    if (fMaxDistance >= fCombatRangedGunBurstFireTimeMaxDistance.uValue.f)
        fMaxDistance = fCombatRangedGunBurstFireTimeMaxDistance.uValue.f;
    float fDistanceMult = MapRangeClamped(fDistanceSquared, fMinDistance * fMinDistance,
        fMaxDistance * fMaxDistance, fCombatRangedGunBurstFireTimeDistanceMult.uValue.f,
        -fCombatRangedGunBurstFireTimeDistanceMult.uValue.f);

    const bool bCanBeCrippled = ((apActor->pRace->Data.uiFlags >> 19) & 1) != 0;  // name is a guess
    if (bCanBeCrippled)
    {
        unsigned int uiCrippled = CombatFormulas::GetNumCrippledAttackConditions(*apActor);
        if (uiCrippled > 1)
            fCrippledMult = BSRandom::Float(fCombatRangedGunBurstFireCrippledMultipleMultMin.uValue.f,
                fCombatRangedGunBurstFireCrippledMultipleMultMax.uValue.f);
        else if (uiCrippled != 0)
            fCrippledMult = BSRandom::Float(fCombatRangedGunBurstFireCrippledSingleMultMin.uValue.f,
                fCombatRangedGunBurstFireCrippledSingleMultMax.uValue.f);
    }

    float fVariance = BSRandom::Float(-fCombatRangedGunBurstFireTimeVarianceMult.uValue.f,
        fCombatRangedGunBurstFireTimeVarianceMult.uValue.f);
    return (fDistanceMult + 1.0f + fVariance + fCrippledMult) * fFireTime;
}
}   // namespace f4m_14123fb70

// @f4 0x14123fdf0
namespace f4m_14123fdf0 {
class TESRace {
public:
  char raceComponents[0x1d8];
  unsigned flags;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};

class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x418];
  TESRace *pRace;
};

extern const float DAT_142c7f024;
class TESAmmo;
class BGSProjectile {
public:
  char formData[0xc0];
  unsigned flags;
  bool IsContinuous() const { return ((flags >> 12) & 1) != 0; }
};

class TESObjectWEAP {
public:
  struct RangedData {
    char projectileSettings[8];
    float chargeTime;
  };
  struct InstanceData {
    char audioAndImpact[0x68];
    TESAmmo *pAmmo;
    char equipAndAim[0x28];
    RangedData *pRangedData;
    char effectsAndSpeed[0x30];
    float fMinRange;
    char handling[0x3c];
    unsigned uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  RangedData *GetRangedData(const InstanceData *data) const {
    if (data && data->pRangedData)
      return data->pRangedData;
    return WeaponData.pRangedData;
  }
  float ChargeTime(const InstanceData *data) const {
    float result = DAT_142c7f024;
    RangedData *ranged = GetRangedData(data);
    if (ranged)
      result = ranged->chargeTime;
    return result;
  }
  char formComponents[0x198];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  typename T::InstanceData *data;
  float ChargeTime() const {
    T *weapon = object;
    return weapon->ChargeTime(data);
  }
  float Range() const {
    return data ? data->fMinRange : object->WeaponData.fMinRange;
  }
  bool HasFlag(unsigned bit) const {
    return data ? data->HasFlag(bit) : object->WeaponData.HasFlag(bit);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern float FUN_1412402a0(Actor *, const Weapon &);
extern BGSProjectile *FUN_14034c870(const TESObjectWEAP *, const TESAmmo *,
                                    const TESObjectWEAP::InstanceData *);
extern float FUN_14123bad0(float, float, float, float, float, float, float);
extern float FUN_141b12e50(float, float);
extern float FUN_1410b6a90(const TESObjectREFR *, const TESObjectREFR *);
extern float FUN_14123ba50(float, float, float, float, float);
extern unsigned FUN_140661790(const Actor &);
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMid;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeContinuousMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeContinuousMax;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireTimeMinDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireTimeMaxDistanceMult;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeDistanceMult;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledMultipleMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledMultipleMultMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledSingleMultMin;
extern SettingT<GameSettingCollection>
    fCombatRangedGunBurstFireCrippledSingleMultMax;
extern SettingT<GameSettingCollection>
    fCombatRangedGunSuppressionBurstFireTimeVarianceMult;

class CombatAIFormulas {
public:
  static float CalcRangedGunSuppressionBurstFireTime(Actor *, Actor *,
                                                     const Weapon &);
};

// src: PC_PDB_2019 0x14123fdf0
float CombatAIFormulas::CalcRangedGunSuppressionBurstFireTime(
    Actor *apActor, Actor *apTarget, const Weapon &arWeapon) {
  float recoil = FUN_1412402a0(apActor, arWeapon);
  const TESAmmo *ammo =
      arWeapon.data ? arWeapon.data->pAmmo : arWeapon.object->WeaponData.pAmmo;
  BGSProjectile *projectile =
      FUN_14034c870(arWeapon.object, ammo, arWeapon.data);
  float time;
  if (recoil > 0.0f && (!projectile || !projectile->IsContinuous()))
    time = FUN_14123bad0(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                         fCombatRangedGunAutomaticRecoilMid.uValue.f,
                         fCombatRangedGunAutomaticRecoilMax.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMax.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMid.uValue.f,
                         fCombatRangedGunSuppressionBurstFireTimeMin.uValue.f);
  else
    time = FUN_141b12e50(
        fCombatRangedGunSuppressionBurstFireTimeContinuousMin.uValue.f,
        fCombatRangedGunSuppressionBurstFireTimeContinuousMax.uValue.f);

  float charge =
      arWeapon.HasFlag(9)
          ? fCombatRangedGunChargeFireTimeMult.uValue.f * arWeapon.ChargeTime()
          : 0.0f;
  time += charge;
  float distance = FUN_1410b6a90(apActor, apTarget);
  float nearRange =
      arWeapon.Range() * fCombatRangedGunBurstFireTimeMinDistanceMult.uValue.f;
  nearRange = nearRange > fCombatRangedGunBurstFireTimeMinDistance.uValue.f
                  ? nearRange
                  : fCombatRangedGunBurstFireTimeMinDistance.uValue.f;
  float farRange =
      arWeapon.Range() * fCombatRangedGunBurstFireTimeMaxDistanceMult.uValue.f;
  farRange = farRange >= fCombatRangedGunBurstFireTimeMaxDistance.uValue.f
                 ? fCombatRangedGunBurstFireTimeMaxDistance.uValue.f
                 : farRange;
  float distanceMult = FUN_14123ba50(
      distance, nearRange * nearRange, farRange * farRange,
      fCombatRangedGunSuppressionBurstFireTimeDistanceMult.uValue.f,
      -fCombatRangedGunSuppressionBurstFireTimeDistanceMult.uValue.f);
  float injuryMult = 0.0f;
  if (apActor->pRace->HasFlag(19)) {
    unsigned injuries = FUN_140661790(*apActor);
    if (injuries > 1)
      injuryMult = FUN_141b12e50(
          fCombatRangedGunBurstFireCrippledMultipleMultMin.uValue.f,
          fCombatRangedGunBurstFireCrippledMultipleMultMax.uValue.f);
    else if (injuries)
      injuryMult = FUN_141b12e50(
          fCombatRangedGunBurstFireCrippledSingleMultMin.uValue.f,
          fCombatRangedGunBurstFireCrippledSingleMultMax.uValue.f);
  }
  float variance = FUN_141b12e50(
      -fCombatRangedGunSuppressionBurstFireTimeVarianceMult.uValue.f,
      fCombatRangedGunSuppressionBurstFireTimeVarianceMult.uValue.f);
  return (1.0f + distanceMult + variance + injuryMult) * time;
}
}   // namespace f4m_14123fdf0
