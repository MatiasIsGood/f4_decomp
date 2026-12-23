// src/f4staging/f4blk_140840000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140842090
namespace f4m_140842090 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140842090(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140842090

// @f4 0x1408420e0
namespace f4m_1408420e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1408420e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1408420e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1408420e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1408420e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1408420e0(void* context, Entry1408420e0** item)
{
    EntryManager1408420e0* manager = DAT_1458cd0a0;
    Entry1408420e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1408420e0

// @f4 0x140842150
namespace f4m_140842150 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140842150(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140842150

// @f4 0x1408421b0
namespace f4m_1408421b0 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t FUN_1408421b0(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_1408421b0

// @f4 0x1408421f0
namespace f4m_1408421f0 {
// The destructor of AimModel::Component: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace AimModel {
// src: RTTI
class Component {
public:
    virtual ~Component();
};
}

AimModel::Component::~Component()
{
}
}   // namespace f4m_1408421f0

// @f4 0x140842210
namespace f4m_140842210 {
// Does nothing (an empty override or callback).
void FUN_140842210()
{
}
}   // namespace f4m_140842210

// @f4 0x140842220
namespace f4m_140842220 {
// Does nothing (an empty override or callback).
void FUN_140842220()
{
}
}   // namespace f4m_140842220

// @f4 0x140842230
namespace f4m_140842230 {
struct Object;

#pragma pack(push, 1)
struct Object
{
	char pad00[0x40];
	unsigned __int64 u40;
	unsigned __int64 u48;
	unsigned int u50;
	unsigned __int64 u54;
	unsigned __int64 u5c;
	unsigned int u64;
	unsigned __int64 u68;
	unsigned __int64 u70;
	unsigned __int64 u78;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned __int64 u90;
	unsigned int u98;
};
#pragma pack(pop)

extern unsigned __int64 DAT_145c08fd8;
void FUN_1402e4e50(Object*, unsigned __int64);

Object* FUN_140842230(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_1402e4e50(apThis, auiArg2);
	apThis->u40 = DAT_145c08fd8;
	unsigned __int64 v0 = DAT_145c08fd8;
	apThis->u50 = 0x3f800000;
	apThis->u48 = v0;
	apThis->u54 = DAT_145c08fd8;
	unsigned __int64 v1 = DAT_145c08fd8;
	apThis->u64 = 0x3f800000;
	apThis->u5c = v1;
	apThis->u68 = DAT_145c08fd8;
	apThis->u70 = DAT_145c08fd8;
	apThis->u78 = DAT_145c08fd8;
	unsigned __int64 v2 = DAT_145c08fd8;
	apThis->u88 = auiArg1;
	apThis->u80 = v2;
	apThis->u90 = 0;
	apThis->u98 = 0;
	return apThis;
}
}   // namespace f4m_140842230

// @f4 0x1408422e0
namespace f4m_1408422e0 {
// Does nothing (an empty override or callback).
void FUN_1408422e0()
{
}
}   // namespace f4m_1408422e0

// @f4 0x1408429a0
namespace f4m_1408429a0 {
enum GunState { Sighted = 6, FireSighted = 8 };
struct ActorAimState {
  char actorState[0x134];
  unsigned stanceFlags : 14;
  unsigned gunState : 4;
  unsigned interactingFlags : 14;
  unsigned gunStateValue() const { return gunState; }
};
extern unsigned FUN_140661790(const ActorAimState *);
extern float FUN_141b12e50(float low, float high);

extern float DAT_143728eb0, DAT_143728e98, DAT_143728ee0, DAT_143728ec8,
    DAT_143728f10, DAT_143728ef8;
extern float DAT_14374d9fc, DAT_14374da40, DAT_14374da70;

struct AimOffset {
  float yaw, pitch;
};
struct AimModel {
  float minConeDegrees, maxConeDegrees;
  float coneIncrease;
  float coneDecreasePerSec;
  unsigned coneDecreaseDelayMs;
  float coneSneakMultiplier, diminishSpringForce, diminishSightsMultiplier;
  float recoilMaxDeg, recoilMinDeg, hipFireMultiplier;
  unsigned runawayShots;
  float arcDeg, rotationDeg;
  float coneSightMultiplier, baseStability;
  char recoilSpring[0x14], diminishSpring[0x14];
  AimOffset targetRecoilHead;
  AimOffset currentRecoilHead, previousRecoil, preShotAim;
  ActorAimState *actor;
  float cone, sinceShot;
  unsigned shots;
  void FUN_1408429a0();
};

void AimModel::FUN_1408429a0() {
  sinceShot = 0.0f;
  unsigned crippledLimbs = FUN_140661790(actor);
  float arc = (crippledLimbs > 1 ? DAT_143728eb0
               : crippledLimbs   ? DAT_143728e98
                                 : 1.0f) *
              arcDeg;
  float low = (crippledLimbs > 1 ? DAT_143728ee0
               : crippledLimbs   ? DAT_143728ec8
                                 : 1.0f) *
              recoilMinDeg;
  float high = (crippledLimbs > 1 ? DAT_143728f10
                : crippledLimbs   ? DAT_143728ef8
                                  : 1.0f) *
               recoilMaxDeg;
  // Choose an angle within the model arc, then rotate it into the aim frame.
  float angle =
      FUN_141b12e50(-0.5f * DAT_14374d9fc * arc, 0.5f * DAT_14374d9fc * arc) +
      rotationDeg * DAT_14374d9fc;
  AimOffset impulse = {sinf(angle), cosf(angle)};
  float ratio = 1.0f - (high > 0 ? low / high : 1.0f);
  float t = runawayShots ? float(shots) / float(runawayShots) : 1.0f;
  float ramp = powf(t, DAT_14374da40);
  ramp = ramp > 1.0f ? 1.0f : ramp >= 0.0f ? ramp : 0.0f;
  float amount = low + ratio * high * ramp;

  if (actor->gunStateValue() != Sighted &&
      actor->gunStateValue() != FireSighted)
    amount *= hipFireMultiplier;
  AimOffset offset = targetRecoilHead;
  float radians = amount * DAT_14374d9fc;
  impulse.yaw *= radians;
  impulse.pitch *= radians;
  offset.yaw += impulse.yaw;
  offset.pitch += impulse.pitch;
  float limit = DAT_14374da70 * DAT_14374d9fc;
  offset.yaw = offset.yaw > limit   ? limit
               : offset.yaw >= 0.0f ? offset.yaw
                                    : 0.0f;
  targetRecoilHead = offset;
  float spread = coneIncrease + cone;
  cone = spread > 1.0f ? 1.0f : spread;
  ++shots;
}
}   // namespace f4m_1408429a0

// @f4 0x140842c40
namespace f4m_140842c40 {
enum GunState { Sighted = 6, FireSighted = 8 };
struct ActorAimState;
struct AimFlagTable {
  void (*baseMethods[267])();
  bool (*isSet)(ActorAimState *, unsigned char);
};
struct ActorAimState {
  AimFlagTable *methods;
  char actorState[0x12c];
  unsigned stanceFlags : 14;
  unsigned gunState : 4;
  unsigned interactingFlags : 14;
  char processState[0x1c8];
  void *process;
  unsigned gunStateValue() const { return gunState; }
};
extern unsigned FUN_140661790(const ActorAimState *);

struct AimOffset {
  float yaw, pitch;
};
struct AimModel {
  float minConeDegrees, maxConeDegrees;
  float coneIncrease;
  float coneDecreasePerSec;
  unsigned coneDecreaseDelayMs;
  float coneSneakMultiplier, diminishSpringForce, diminishSightsMultiplier;
  float recoilMaxDeg, recoilMinDeg, hipFireMultiplier;
  unsigned runawayShots;
  float arcDeg, rotationDeg;
  float coneSightMultiplier, baseStability;
  char recoilSpring[0x14], diminishSpring[0x14];
  AimOffset targetRecoilHead;
  AimOffset currentRecoilHead, previousRecoil, preShotAim;
  ActorAimState *actor;
  float cone, sinceShot;
  unsigned shots;
  void FUN_140842c40(float &maximum, float &minimum) const;
};

extern ActorAimState *DAT_1459d6fd0;
struct CameraState {
  char data[0x20];
  unsigned id;
};
struct Camera {
  char cameraData[0x28];
  CameraState *state;
};
struct ViewSettings {
  char settings[0xe01];
  unsigned char flags;
};
extern Camera *DAT_1458ceb28;
extern ViewSettings *DAT_145aa4388;
extern float DAT_14374db48, DAT_14374dad0, DAT_143728e80, DAT_143728e68;
extern bool DAT_14374dab8;
extern float DAT_143728e20, DAT_143728e08, DAT_143728e50, DAT_143728e38;
extern float DAT_143728f28, DAT_14374db00, DAT_14374db30, DAT_14374dae8,
    DAT_14374db18;
extern float DAT_14374db78, DAT_14374db60;
struct AimConditions {
  char conditions[0x178];
  void *keyword;
};
extern AimConditions *FUN_14006b1f0();
extern bool FUN_1406616d0(ActorAimState *, void *);
extern float FUN_140661300(ActorAimState *);
struct ConeAdjustment {
  const AimModel *model;
  float *multiplier;
};
extern void FUN_140843920(void *, const ConeAdjustment &);

inline float toRadians(float degrees) {
  return degrees * 0.017453292519943295f;
}
void AimModel::FUN_140842c40(float &maximum, float &minimum) const {
  float stance = ((actor->stanceFlags >> 11) == 1) ? coneSneakMultiplier : 1.0f;
  unsigned limbs = FUN_140661790(actor);
  float sights = 1.0f;
  if (actor->gunStateValue() == Sighted ||
      actor->gunStateValue() == FireSighted) {
    if (actor == DAT_1459d6fd0) {
      sights = coneSightMultiplier;
      CameraState *state = DAT_1458ceb28->state;
      if (state && state->id >= 8 && !(DAT_145aa4388->flags & 4))
        sights = sights > DAT_14374db48 ? sights : DAT_14374db48;
    } else {
      sights = DAT_14374dad0;
    }
    sights *= limbs > 1 ? DAT_143728e80 : limbs ? DAT_143728e68 : 1.0f;
  }
  float maxFactor = 1.0f, minFactor = 1.0f;
  if (actor != DAT_1459d6fd0 || DAT_14374dab8) {
    maxFactor *= limbs > 1 ? DAT_143728e20 : limbs ? DAT_143728e08 : 1.0f;
    minFactor *= limbs > 1 ? DAT_143728e50 : limbs ? DAT_143728e38 : 1.0f;
    bool affected = FUN_1406616d0(actor, FUN_14006b1f0()->keyword);
    maxFactor += affected ? DAT_143728f28 : 0.0f;
    minFactor += affected ? DAT_143728f28 : 0.0f;
  }
  float maxOffset = 0.0f, minOffset = 0.0f;
  if (actor != DAT_1459d6fd0) {
    float t = FUN_140661300(actor);
    minOffset = DAT_14374dae8 + (DAT_14374db00 - DAT_14374dae8) * t;
    maxOffset = DAT_14374db18 + (DAT_14374db30 - DAT_14374db18) * t;
  }
  float multiplier = 1.0f;
  void *process = actor->process;
  if (process && actor->methods->isSet(actor, 0x86)) {
    ConeAdjustment args = {this, &multiplier};
    FUN_140843920(process, args);
  }
  float scale = 0.5f * stance * sights * multiplier;
  float hi = scale * maxFactor * maxConeDegrees + maxOffset;
  if (hi >= DAT_14374db78)
    hi = DAT_14374db78;
  maximum = toRadians(hi);
  float lo = scale * minFactor * minConeDegrees + minOffset;
  if (lo >= DAT_14374db60)
    lo = DAT_14374db60;
  minimum = toRadians(lo);
}
}   // namespace f4m_140842c40

// @f4 0x140842f40
namespace f4m_140842f40 {
struct Blend_140842f40
{
    float FUN_140842f40();
    void  FUN_140842c40(float* to, float* from); // the two end values

    uint8_t unk00[0x90];
    float   amount; // 0x90
};

// Interpolates between the two end values by the amount.
float Blend_140842f40::FUN_140842f40()
{
    float to = 0.0f;
    float from = 0.0f;
    FUN_140842c40(&to, &from);
    return (to - from) * amount + from;
}
}   // namespace f4m_140842f40
