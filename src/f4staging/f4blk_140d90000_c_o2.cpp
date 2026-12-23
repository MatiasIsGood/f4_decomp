// src/f4staging/f4blk_140d90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140d9c1c0
namespace f4m_140d9c1c0 {
struct Object;
struct Local8;
struct Localm38;
struct Result1;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Local8
{
	unsigned int u0;
};

struct Localm38
{
	char pad00[0x8];
	float f8;
};

struct Result1
{
	char pad00[0xa8];
	float fa8;
};

unsigned __int64 FUN_140e72d50(unsigned __int64);
Result1* FUN_140ca5ac0(Object*, void*, unsigned int, unsigned int);
void FUN_14081a1c0(unsigned __int64, void*);

unsigned char FUN_140d9c1c0(Object* apThis, float afArg1)
{
	Localm38 kLocalm38;
	Local8 kLocal8;
	unsigned __int64 v0 = apThis->u300;
	if (v0)
	{
	unsigned __int64 r0 = FUN_140e72d50(v0);
	Result1* v2;
	v2 = (Result1*)r0;
	if (r0)
	{
	kLocal8.u0 = 0x13;
	Result1* r1 = FUN_140ca5ac0(apThis, &kLocal8, 0, 0);
	if (r1)
	{
	float v1 = r1->fa8;
	FUN_14081a1c0(r0, &kLocalm38);
	return afArg1 >= (v1 - kLocalm38.f8);
	}
	v2 = (Result1*)r1;
	}
	return 1;
	}
	return 1;
}
}   // namespace f4m_140d9c1c0

// @f4 0x140d9c270
namespace f4m_140d9c270 {
// FUN_140d9c270: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner_140d9c270 {
    uint64_t unk00;  // 00

    void FUN_140e738e0();
};

struct Object_140d9c270 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner_140d9c270* inner;  // 300

    void FUN_140d9c270();
};

void Object_140d9c270::FUN_140d9c270()
{
    inner->FUN_140e738e0();
}
}   // namespace f4m_140d9c270

// @f4 0x140d9c290
namespace f4m_140d9c290 {
// Actor::GetShowHealthBar (0x140d9c290): whether to show the floating health bar over a damaged actor in view.

class NiAVObject;
class NiCamera;

bool NodeInFrustum(NiAVObject* apObject, NiCamera* apCamera);

class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

template <class T>
struct BSTSingletonImplicit
{
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValue, reduced)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char cPad000[0xd8];
    ActorValueInfo* pHealth;   // d8
};

// src: PC_PDB_2019 (TESActorBase, reduced: its ActorValueOwner)
class TESActorBase
{
public:
    char cPad000[0x130];
    ActorValueOwner kActorValueOwner;   // 130
};

class AIProcess
{
public:
    char cPad00[0xdf];
    unsigned char cProcessLevel;    // df
};

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void VSlot001();
    virtual void VSlot002();
    virtual void VSlot003();
    virtual void VSlot004();
    virtual void VSlot005();
    virtual void VSlot006();
    virtual void VSlot007();
    virtual void VSlot008();
    virtual void VSlot009();
    virtual void VSlot010();
    virtual void VSlot011();
    virtual void VSlot012();
    virtual void VSlot013();
    virtual void VSlot014();
    virtual void VSlot015();
    virtual void VSlot016();
    virtual void VSlot017();
    virtual void VSlot018();
    virtual void VSlot019();
    virtual void VSlot020();
    virtual void VSlot021();
    virtual void VSlot022();
    virtual void VSlot023();
    virtual void VSlot024();
    virtual void VSlot025();
    virtual void VSlot026();
    virtual void VSlot027();
    virtual void VSlot028();
    virtual void VSlot029();
    virtual void VSlot030();
    virtual void VSlot031();
    virtual void VSlot032();
    virtual void VSlot033();
    virtual void VSlot034();
    virtual void VSlot035();
    virtual void VSlot036();
    virtual void VSlot037();
    virtual void VSlot038();
    virtual void VSlot039();
    virtual void VSlot040();
    virtual void VSlot041();
    virtual void VSlot042();
    virtual void VSlot043();
    virtual void VSlot044();
    virtual void VSlot045();
    virtual void VSlot046();
    virtual void VSlot047();
    virtual void VSlot048();
    virtual void VSlot049();
    virtual void VSlot050();
    virtual void VSlot051();
    virtual void VSlot052();
    virtual void VSlot053();
    virtual void VSlot054();
    virtual void VSlot055();
    virtual void VSlot056();
    virtual void VSlot057();
    virtual void VSlot058();
    virtual void VSlot059();
    virtual void VSlot060();
    virtual void VSlot061();
    virtual void VSlot062();
    virtual void VSlot063();
    virtual void VSlot064();
    virtual void VSlot065();
    virtual void VSlot066();
    virtual void VSlot067();
    virtual void VSlot068();
    virtual void VSlot069();
    virtual void VSlot070();
    virtual void VSlot071();
    virtual void VSlot072();
    virtual void VSlot073();
    virtual void VSlot074();
    virtual void VSlot075();
    virtual void VSlot076();
    virtual void VSlot077();
    virtual void VSlot078();
    virtual void VSlot079();
    virtual void VSlot080();
    virtual void VSlot081();
    virtual void VSlot082();
    virtual void VSlot083();
    virtual void VSlot084();
    virtual void VSlot085();
    virtual void VSlot086();
    virtual void VSlot087();
    virtual void VSlot088();
    virtual void VSlot089();
    virtual void VSlot090();
    virtual void VSlot091();
    virtual void VSlot092();
    virtual void VSlot093();
    virtual void VSlot094();
    virtual void VSlot095();
    virtual void VSlot096();
    virtual void VSlot097();
    virtual void VSlot098();
    virtual void VSlot099();
    virtual void VSlot100();
    virtual void VSlot101();
    virtual void VSlot102();
    virtual void VSlot103();
    virtual void VSlot104();
    virtual void VSlot105();
    virtual void VSlot106();
    virtual void VSlot107();
    virtual void VSlot108();
    virtual void VSlot109();
    virtual void VSlot110();
    virtual void VSlot111();
    virtual void VSlot112();
    virtual void VSlot113();
    virtual void VSlot114();
    virtual void VSlot115();
    virtual void VSlot116();
    virtual void VSlot117();
    virtual void VSlot118();
    virtual void VSlot119();
    virtual void VSlot120();
    virtual void VSlot121();
    virtual void VSlot122();
    virtual void VSlot123();
    virtual void VSlot124();
    virtual void VSlot125();
    virtual void VSlot126();
    virtual void VSlot127();
    virtual void VSlot128();
    virtual void VSlot129();
    virtual void VSlot130();
    virtual void VSlot131();
    virtual void VSlot132();
    virtual void VSlot133();
    virtual void VSlot134();
    virtual void VSlot135();
    virtual void VSlot136();
    virtual void VSlot137();
    virtual void VSlot138();
    virtual void VSlot139();
    virtual NiAVObject* Get3D() const;          // 460
    virtual void VSlot141();
    virtual void VSlot142();
    virtual void VSlot143();
    virtual void VSlot144();
    virtual void VSlot145();
    virtual void VSlot146();
    virtual void VSlot147();
    virtual void VSlot148();
    virtual void VSlot149();
    virtual void VSlot150();
    virtual void VSlot151();
    virtual void VSlot152();
    virtual void VSlot153();
    virtual void VSlot154();
    virtual void VSlot155();
    virtual void VSlot156();
    virtual void VSlot157();
    virtual void VSlot158();
    virtual void VSlot159();
    virtual void VSlot160();
    virtual void VSlot161();
    virtual void VSlot162();
    virtual void VSlot163();
    virtual void VSlot164();
    virtual void VSlot165();
    virtual void VSlot166();
    virtual void VSlot167();
    virtual void VSlot168();
    virtual void VSlot169();
    virtual void VSlot170();
    virtual void VSlot171();
    virtual void VSlot172();
    virtual void VSlot173();
    virtual void VSlot174();
    virtual void VSlot175();
    virtual void VSlot176();
    virtual void VSlot177();
    virtual void VSlot178();
    virtual void VSlot179();
    virtual void VSlot180();
    virtual void VSlot181();
    virtual void VSlot182();
    virtual void VSlot183();
    virtual void VSlot184();
    virtual void VSlot185();
    virtual void VSlot186();
    virtual void VSlot187();
    virtual void VSlot188();
    virtual void VSlot189();
    virtual void VSlot190();
    virtual void VSlot191();
    virtual bool IsDead(bool abNotEssential) const;    // 600

    float GetHealth() const;
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abIgnoreWorldspace, bool abUseBounds, bool abSkipDisabled) const;

    char cPad008[0xd0 - 0x08];
    NiPoint3 kPosition;             // d0
    char cPadDC[0xe0 - 0xdc];
    TESActorBase* pObjectReference; // e0
};

class Actor : public TESObjectREFR
{
public:
    bool GetShowHealthBar();
    float CalculateViewDelta(const NiPoint3& arPoint) const;
    int GetProcessLevel() const { return currentProcess ? currentProcess->cProcessLevel : -1; }

    char cPadE8[0x300 - 0xe8];
    AIProcess* currentProcess;      // 300
};

class PlayerCamera
{
public:
    char cPad000[0x140];
    NiCamera* pCamera;   // 140
};

extern Actor* DAT_1459d6fd0;
extern bool DAT_143795ba0;               // whether health bars show
extern PlayerCamera* DAT_145aa4358;
extern Actor* DAT_145aa4388;            // the player
extern const float DAT_145ac670c;       // DEG_180

// src: PC_PDB_2019 0x140d9c290
bool Actor::GetShowHealthBar()
{
    bool bShow = false;
    if (this == DAT_1459d6fd0)
        return false;
    if (DAT_143795ba0)
    {
        ActorValueOwner& rBaseValues = pObjectReference->kActorValueOwner;
        const ActorValueInfo& rHealth = *ActorValue::QInstance().pHealth;
        if (!(GetHealth() >= rBaseValues.GetActorValue(rHealth)))
        {
            if (!IsDead(false) && GetProcessLevel() == 0)
            {
                NiCamera* pCamera = DAT_145aa4358->pCamera;
                if (NodeInFrustum(Get3D(), pCamera) && !(GetDistanceSqFromReference(DAT_145aa4388, false, false, true) > 490000.0f))
                {
                    Actor* pPlayer = DAT_145aa4388;
                    const float fConeAngle = DAT_145ac670c;
                    if (pPlayer->CalculateViewDelta(kPosition) < fConeAngle * 0.5f)
                        bShow = true;
                }
            }
            return bShow;
        }
    }
    return false;
}
}   // namespace f4m_140d9c290

// @f4 0x140d9c3f0
namespace f4m_140d9c3f0 {
// FUN_140d9c3f0: passes the call on to the object held at +0x300.
// src: reasoned (name unknown)
struct Inner_140d9c3f0 {
    uint64_t unk00;  // 00

    void FUN_140e47bf0();
};

struct Object_140d9c3f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Inner_140d9c3f0* inner;  // 300

    void FUN_140d9c3f0();
};

void Object_140d9c3f0::FUN_140d9c3f0()
{
    inner->FUN_140e47bf0();
}
}   // namespace f4m_140d9c3f0

// @f4 0x140d9c410
namespace f4m_140d9c410 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};

struct hknpBody {
  char pad00[0x44];
  unsigned m_collisionFilterInfo;
  char pad48[0x90 - 0x48];
};

class hknpWorld {
public:
  char pad000[0x20];
  hknpBody *m_bodies;
  char pad028[0x690 - 0x28];
  mutable hknpThreadSafetyCheck m_check;

  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    __forceinline ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    __forceinline ~ReadAccess() { check.releaseReadAccess(); }
  };
  __forceinline const hknpBody &getBody(const hknpBodyId &aId) const {
    ReadAccess access(m_check);
    return m_bodies[(int)aId.value()];
  }
  void getBodyAabb(hknpBodyId bodyId, hkAabb &aabbOut) const;
};

class bhkWorld {
public:
  char pad00[0x60];
  hknpWorld *spWorldNP;
};

class hknpCharacterContext;
extern int FUN_1416a60d0(const hknpCharacterContext *self);
class hknpCharacterContext {
public:
  int getState() const { return FUN_1416a60d0(this); }
};

class bhkCharacterController;
struct bhkCharacterControllerVirtuals {
  void *slots0[64];
  void *(*GetCharacterProxy)(bhkCharacterController *);
};

class bhkCharacterController {
public:
  bhkCharacterControllerVirtuals *pVirtuals;
  char pad008[0x2a0 - 0x8];
  hknpCharacterContext context;
  char pad2a1[0x320 - 0x2a1];
  float fWaterHeight;
  void *GetCharacterProxy() { return pVirtuals->GetCharacterProxy(this); }
};

class AIProcess {
public:
  bhkCharacterController *GetCharController();
};

class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};

class Actor;
extern unsigned DAT_1438cce04;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = DAT_1438cce04) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};

class TaskQueueInterface {
public:
  void QueueUpdateActorInWater(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, bool abAdd);
};
extern TaskQueueInterface *DAT_145ac64f0;
extern float DAT_145ac66f4;

class TESObjectREFR {
public:
  void *vtable;
  char pad008[0xb8 - 0x8];
  TESObjectCELL *parentCell;
  char padc0[0xd0 - 0xc0];
  NiPoint3 location;
  char paddc[0x300 - 0xdc];
  float GetRelevantWaterHeight() const;
};
extern bool FUN_140410bc0(TESObjectREFR *self, hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);

class Actor : public TESObjectREFR {
public:
  AIProcess *pCurrentProcess;
  bool GetMoving() const;
  float GetHeight() const;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
  bool ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime);
};

static __forceinline float HavokToWorld(float v) { return DAT_145ac66f4 * v; }
// src: PC_PDB_2019 0x140d9c410
bool Actor::ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime) {
  bool bInWater = false;
  if (parentCell) {
    bhkWorld *pWorld = parentCell->GetHavokWorld();
    if (pWorld) {
      hknpWorld *pWorldNP = pWorld->spWorldNP;
      if (pWorldNP) {
        const hknpBody &body = pWorldNP->getBody(aBodyId);
        unsigned layer = body.m_collisionFilterInfo & 0x7f;
        if (layer == 30) {
          if (pCurrentProcess) {
            bhkCharacterController *pController = pCurrentProcess->GetCharController();
            if (pController && pController->GetCharacterProxy()) {
              if (pController->context.getState() == 5)
                pController->fWaterHeight = HavokToWorld(GetRelevantWaterHeight());
              hkAabb aabb;
              pWorldNP->getBodyAabb(aBodyId, aabb);
              bInWater = afWaterHeight > aabb.m_min(2);
              bool bSubmerged = false;
              if (bInWater && GetMoving())
                bSubmerged = HavokToWorld(GetHeight() + location.z) > afWaterHeight;
              TaskQueueInterface *pQueue = DAT_145ac64f0;
              pQueue->QueueUpdateActorInWater(GetActorHandle(), bSubmerged);
            }
          }
        } else if (layer == 32 || layer == 8) {
          bInWater = FUN_140410bc0(this, aBodyId, afWaterHeight, afDeltaTime);
        }
      }
    }
  }
  return bInWater;
}
}   // namespace f4m_140d9c410

// @f4 0x140d9cab0
namespace f4m_140d9cab0 {
namespace BGSBodyPartDefs {
    enum LIMB_ENUM {
        kNone = -1,
        kTorso = 0,
        kFirstLimb = 1,
        kCount = 26
    };
}

using BGSBodyPartDefs::LIMB_ENUM;

class NiNode;

class NiAVObject {
public:
    unsigned char unmodeledObjectState[0x28];
    NiNode* parent;
};

class NiNode : public NiAVObject {};

class BGSBodyPart {
public:
    enum Flag { kSeverable = 1, kExplodable = 8 };

    unsigned char unmodeledPartData[0x114];
    unsigned char flags;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(LIMB_ENUM limb) const;
};

class AIProcess {
public:
    enum Level : unsigned char { kHigh, kMiddleHigh };

    NiNode* GetDamageNode(LIMB_ENUM limb) const;

    unsigned char unmodeledProcessState[0xdf];
    Level level;
};

// Unmodeled virtual methods before Get3D.
template <unsigned Index>
class ReferenceSlot;

template <unsigned Count>
class ReferenceSlots : public ReferenceSlots<Count - 1> {
    virtual void Unmodeled(ReferenceSlot<Count>*);
};

template <>
class ReferenceSlots<0> {};

class TESObjectREFR : public ReferenceSlots<140> {
public:
    virtual NiAVObject* Get3D() const;
    bool GetEditorDead() const;

private:
    unsigned char unmodeledReferenceState[0x2f8];
};

class Actor : public TESObjectREFR {
public:
    LIMB_ENUM GetDamageLocation(NiNode* node);
    BGSBodyPartData* GetBodyPartData() const;

private:
    AIProcess* currentProcess;
};

namespace ActorUtils {
    NiAVObject* GetBodyPart3D(const Actor& actor, NiAVObject& root, const LIMB_ENUM& limb, bool replacementNode);
}

// src: PC_PDB_2019 0x140d9cab0
LIMB_ENUM Actor::GetDamageLocation(NiNode* node) {
    LIMB_ENUM location = BGSBodyPartDefs::kNone;
    if (node && currentProcess) {
        NiAVObject* root = Get3D();
        if (currentProcess->level <= AIProcess::kMiddleHigh) {
            while (node && node != root && location == BGSBodyPartDefs::kNone) {
                for (int limb = BGSBodyPartDefs::kTorso; limb < BGSBodyPartDefs::kCount; ++limb) {
                    if (location != BGSBodyPartDefs::kNone) {
                        break;
                    }
                    if (currentProcess->GetDamageNode(static_cast<LIMB_ENUM>(limb)) == node) {
                        location = static_cast<LIMB_ENUM>(limb);
                    }
                }
                node = node->parent;
            }
        } else if (GetEditorDead()) {
            BGSBodyPartData* bodyParts = GetBodyPartData();
            if (bodyParts) {
                for (LIMB_ENUM limb = BGSBodyPartDefs::kFirstLimb; limb < BGSBodyPartDefs::kCount;
                     limb = static_cast<LIMB_ENUM>(limb + 1)) {
                    if (location != BGSBodyPartDefs::kNone) {
                        break;
                    }
                    BGSBodyPart* part = bodyParts->GetBodyPart(limb);
                    if (part && ((part->flags & BGSBodyPart::kSeverable) || (part->flags & BGSBodyPart::kExplodable))) {
                        NiAVObject* damageNode = ActorUtils::GetBodyPart3D(*this, *root, limb, false);
                        if (damageNode) {
                            for (NiNode* ancestor = node;
                                 ancestor && ancestor != root && location == BGSBodyPartDefs::kNone;
                                 ancestor = ancestor->parent) {
                                if (damageNode == ancestor) {
                                    location = limb;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return location;
}
}   // namespace f4m_140d9cab0

// @f4 0x140d9cd20
namespace f4m_140d9cd20 {
// addr: 0x140d9cd20
// src: reasoned; PC_PDB_2019 0x140d9cd20 (Actor::IsSkinnedToDismemberedLimb, param acSegmentIndex)

class BSExtraData;
class ExtraDataList;
class BGSBodyPart;

class BGSBodyPartData;
class TESRace;

// BGSBodyPartData::GetBodyPart
BGSBodyPart* FUN_14055f600(const BGSBodyPartData* apData, unsigned int aeLimb);
// TESRace::GetBodyPartData
BGSBodyPartData* FUN_140602970(const TESRace* apRace);

BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* apList);

struct DismemberedLimb_140d9cd20 {
    char pad00[0x24];
    unsigned char ucLimb;
};

struct DismemberedLimbsExtra_140d9cd20 {
    char pad00[0x20];
    DismemberedLimb_140d9cd20** pLimbs;
    char pad28[8];
    unsigned int uiCount;
};

struct BodyPart_140d9cd20 {
    char pad00[0x120];
    unsigned char ucSegment;
};

struct Actor_140d9cd20 {
    virtual void V000(); virtual void V001(); virtual void V002(); virtual void V003();
    virtual void V004(); virtual void V005(); virtual void V006(); virtual void V007();
    virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011();
    virtual void V012(); virtual void V013(); virtual void V014(); virtual void V015();
    virtual void V016(); virtual void V017(); virtual void V018(); virtual void V019();
    virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023();
    virtual void V024(); virtual void V025(); virtual void V026(); virtual void V027();
    virtual void V028(); virtual void V029(); virtual void V030(); virtual void V031();
    virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035();
    virtual void V036(); virtual void V037(); virtual void V038(); virtual void V039();
    virtual void V040(); virtual void V041(); virtual void V042(); virtual void V043();
    virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047();
    virtual void V048(); virtual void V049(); virtual void V050(); virtual void V051();
    virtual void V052(); virtual void V053(); virtual void V054(); virtual void V055();
    virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059();
    virtual void V060(); virtual void V061(); virtual void V062(); virtual void V063();
    virtual void V064(); virtual void V065(); virtual void V066(); virtual void V067();
    virtual void V068(); virtual void V069(); virtual void V070(); virtual void V071();
    virtual void V072(); virtual void V073(); virtual void V074(); virtual void V075();
    virtual void V076(); virtual void V077(); virtual void V078(); virtual void V079();
    virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083();
    virtual void V084(); virtual void V085(); virtual void V086(); virtual void V087();
    virtual void V088(); virtual void V089(); virtual void V090(); virtual void V091();
    virtual void V092(); virtual void V093(); virtual void V094(); virtual void V095();
    virtual void V096(); virtual void V097(); virtual void V098(); virtual void V099();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131();
    virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135();
    virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143();
    virtual void V144();
    virtual TESRace* GetVisualsRace() const;

    char pad08[0xf8];
    ExtraDataList* pExtraList;

    bool FUN_140d9cd20(unsigned char acSegmentIndex);
};

extern BGSBodyPartData* DAT_1459da308;
extern Actor_140d9cd20* DAT_1459d6fd0;
extern BGSBodyPartData* DAT_1459da300;

bool Actor_140d9cd20::FUN_140d9cd20(unsigned char acSegmentIndex)
{
    DismemberedLimbsExtra_140d9cd20* pExtra =
        (DismemberedLimbsExtra_140d9cd20*)GetDismemberedLimbsExtraData(pExtraList);
    BGSBodyPartData* pBodyPartData = 0;
    if (DAT_1459da308 && this == DAT_1459d6fd0)
        pBodyPartData = DAT_1459da308;
    TESRace* pRace = GetVisualsRace();
    if (!pBodyPartData) {
        if (pRace)
            pBodyPartData = FUN_140602970(pRace);
        if (!pBodyPartData)
            pBodyPartData = DAT_1459da300;
    }
    bool bResult = false;
    if (pExtra && pBodyPartData) {
        unsigned int uiCount = pExtra->uiCount;
        unsigned int i = 0;
        do {
            if (i >= uiCount)
                break;
            BodyPart_140d9cd20* pPart = (BodyPart_140d9cd20*)FUN_14055f600(
                pBodyPartData, pExtra->pLimbs[i]->ucLimb);
            if (pPart && pPart->ucSegment == acSegmentIndex)
                bResult = true;
            ++i;
        } while (!bResult);
    }
    return bResult;
}
}   // namespace f4m_140d9cd20

// @f4 0x140d9ce10
namespace f4m_140d9ce10 {
namespace BGSBodyPartDefs { enum LIMB_ENUM { LIMB_NONE = -1 }; }
class BGSBodyPart;
class BGSExplosion;
class TESObjectCELL;
class TESObjectREFR;
class MagicItem;
class EffectItem;
class MagicCaster;
class Actor;
class TESRace;
class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM) const;
};
class BGSBodyPart {
public:
    char partData[0x114];
    unsigned char flags;
};
class BGSDebris {
public:
    void SpawnDebris(TESObjectCELL*, const NiPoint3&, unsigned, float, TESObjectREFR*) const;
};
class TESRace {
public:
    BGSBodyPartData* GetBodyPartData() const;
    BGSExplosion* GetExplosion(BGSBodyPart*);
    BGSDebris* GetExplosionGenericDebris(BGSBodyPart*);
    unsigned char GetExplosionGenericDebrisCount(BGSBodyPart*);
    float GetExplosionGenericDebrisScale(BGSBodyPart*) const;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float entry[3][4];
    NiMatrix3& operator=(const NiMatrix3& rhs) {
        for (unsigned row = 0; row < 3; ++row)
            for (unsigned col = 0; col < 4; ++col)
                entry[row][col] = rhs.entry[row][col];
        return *this;
    }
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject {
public:
    char objectData[0x70];
    NiTransform m_kWorld;
};
struct SpawnExplosionData {
    BGSExplosion* pExplosionBase;
    TESObjectCELL* pCell;
    TESObjectREFR* pOwnerRef;
    TESObjectREFR* pExplodedRef;
    TESObjectREFR* pSpawnRef;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicCaster* pCaster;
    NiPoint3 Origin;
    NiMatrix3 Rotation;
    float fScale;
    SpawnExplosionData() : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0),
        pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f) {}
};
class Explosion {
public:
    static Explosion* SpawnExplosion(SpawnExplosionData&);
};
struct ReferenceMethods {
    void* formAndReferenceMethods[145];
    TESRace* (*GetRace)(Actor*);
};
class TESObjectREFR {
public:
    ReferenceMethods* methods;
    char referenceData[0xb8-8];
    TESObjectCELL* parentCell;
    float GetScale() const;
};
class Actor : public TESObjectREFR {
public:
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject* apOldLimb, const NiTransform& aTrans);
};
extern Actor* DAT_1459d6fd0;
extern BGSBodyPartData* DAT_1459da308;
extern BGSBodyPartData* DAT_1459da300;

// src: PC_PDB_2019 0x140d9ce10
void Actor::ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM aeLimbIndex, NiAVObject* apOldLimb, const NiTransform& aTrans) {
    BGSBodyPartData* partData = 0;
    if (DAT_1459da308 && this == DAT_1459d6fd0)
        partData = DAT_1459da308;
    TESRace* race = methods->GetRace(this);
    if (!partData) {
        if (race) partData = race->GetBodyPartData();
        if (!partData) partData = DAT_1459da300;
    }
    race = methods->GetRace(this);
    if (!partData || !parentCell) return;
    BGSBodyPart* part = partData->GetBodyPart(aeLimbIndex);
    if (!part || !(part->flags & 8)) return;
    if (race->GetExplosion(part)) {
        SpawnExplosionData data;
        data.pExplosionBase = race->GetExplosion(part);
        data.pCell = parentCell;
        data.Origin.x = aTrans.m_Translate.x;
        data.Origin.y = aTrans.m_Translate.y;
        data.Origin.z = aTrans.m_Translate.z;
        data.Rotation = apOldLimb->m_kWorld.m_Rotate;
        Explosion::SpawnExplosion(data);
    }
    if (race->GetExplosionGenericDebris(part) && race->GetExplosionGenericDebrisCount(part)) {
        TESObjectCELL* cell = parentCell;
        float scale = GetScale() * race->GetExplosionGenericDebrisScale(part);
        race->GetExplosionGenericDebris(part)->SpawnDebris(cell, aTrans.m_Translate,
            race->GetExplosionGenericDebrisCount(part), scale, this);
    }
}
}   // namespace f4m_140d9ce10
