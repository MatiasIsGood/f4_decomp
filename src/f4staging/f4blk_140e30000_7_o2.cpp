// src/f4staging/f4blk_140e30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e374c0
namespace f4m_140e374c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0xbc];
    unsigned char mbc; // +0xbc
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern void* DAT_145aa4388;
void* FUN_14000ab60(void*, void*);
void* FUN_140d78330(void*, void*, float, unsigned char, unsigned char);
void* FUN_140e96be0();

void FUN_140e374c0(Object* apArg1, void* apArg2)
{
    Object2* tmp;
    tmp = 0;
    FUN_14000ab60(&apArg1->mbc, &tmp);
    void* value11 = 0;
    void* value12 = tmp;
    if (tmp != 0)
    {
        void* value6 = (tmp->m1a == 0x41 ? tmp : 0);
        Object3* value7 = (Object3*)tmp;
        if ((tmp->m1a == 0x41 ? tmp : 0) != 0)
        {
            void* value2 = (tmp->m1a == 0x41 ? tmp : 0);
            void* value3 = tmp;
            FUN_140d78330((tmp->m1a == 0x41 ? tmp : 0), apArg2, 0.0f, 1, 0);
            if ((void*)apArg2 == (void*)DAT_145aa4388)
            {
                FUN_140e96be0();
            }
            value6 = value2;
            value7 = (Object3*)value3;
        }
        Object4* sub = (Object4*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value6;
        value12 = value7;
    }
}
}   // namespace f4m_140e374c0

// @f4 0x140e37560
namespace f4m_140e37560 {
extern const unsigned DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESBoundObject;
class BGSAction;
class TESPackage;
class AIProcess;
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR {
  NiPoint3A Angle, Location;
  TESBoundObject *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0x90];
  OBJ_REFR data;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  void ReenableInputForPlayer();
  bool GetEditorDead() const;
};
class Actor : public TESObjectREFR {
public:
  char actorComponents[0x134 - 0xf0];
  unsigned bReanimating : 1;
  unsigned nWeaponState : 3;
  int GetWeaponState() const { return nWeaponState; }
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  struct Methods {
    void *actorMethods[201];
    void (*DrawWeaponMagicHands)(Actor *, bool);
  };
  void DrawWeaponMagicHands(bool draw) {
    (*reinterpret_cast<Methods **>(this))->DrawWeaponMagicHands(this, draw);
  }
  bool PerformAction(BGSAction *, TESObjectREFR *);
  void SetHasBeenEaten(bool);
  void AttackAlarm(Actor *, bool);
};
class PlayerCharacter : public Actor {
public:
  void SetAIControlledPackage(bool);
};
class PlayerCamera {
public:
  void StopTempForced3rdPerson();
};
extern PlayerCharacter *DAT_145aa4388;
extern Actor *DAT_1459d6fd0;
extern PlayerCamera *DAT_1458ceb28;
namespace CorpseEaten {
void NotifyOfCorpseEaten();
}
extern BGSAction *FUN_140802d70();
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;

struct HighProcessData {
  char processState[0x17c];
  float fActivationHeight;
  char animationAndIdleState[0x571 - 0x180];
  bool bPlayIdle;
};
class AIProcess {
public:
  void *lowAndMiddleData[2];
  HighProcessData *pHigh;
  char packageState[0xbc - 0x18];
  ObjectHandle hTarget;
  void ProcessCannibal(Actor *apActor) throw();
  bool SetTargetForPackage(Actor *);
  bool GetCurrentActionComplete() const;
  void SetCurrentActionComplete(bool);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetRunOncePackage(TESPackage *, Actor *);
  bool StopCurrentIdle(Actor &, bool, bool);
};
// src: PC_PDB_2019 0x140e37560
void AIProcess::ProcessCannibal(Actor *apActor) throw() {
  if (!pHigh)
    return;
  if (apActor->nWeaponState) {
    apActor->DrawWeaponMagicHands(false);
    return;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  }
  if (sptarget && !sptarget.m_pObject->TestFlag(11) &&
      !sptarget.m_pObject->TestFlag(5)) {
    if (apActor->GetWeaponState() >= 3)
      apActor->DrawWeaponMagicHands(false);
    Actor *target = sptarget.m_pObject->cFormType == 0x41
                        ? static_cast<Actor *>(sptarget.m_pObject)
                        : 0;
    if (!GetCurrentActionComplete()) {
      if (pHigh)
        pHigh->fActivationHeight =
            sptarget.m_pObject->data.Location.z - apActor->data.Location.z;
      if (apActor->PerformAction(FUN_140802d70(), target)) {
        if (apActor == DAT_1459d6fd0)
          CorpseEaten::NotifyOfCorpseEaten();
        if (target)
          target->SetHasBeenEaten(true);
        SetCurrentActionComplete(true);
        if (pHigh)
          pHigh->bPlayIdle = false;
        if (pHigh)
          pHigh->fActivationHeight = 0;
      }
    } else if (pHigh && pHigh->bPlayIdle) {
      AddToProcedureIndexRunning(apActor, 1);
      DAT_145aa4388->ReenableInputForPlayer();
      if (target) {
        if (!target->GetEditorDead()) {
          target->AttackAlarm(apActor, false);
          target->pCurrentProcess->SetRunOncePackage(0, target);
        }
        apActor->pCurrentProcess->SetRunOncePackage(0, DAT_145aa4388);
        DAT_145aa4388->SetAIControlledPackage(false);
        DAT_1458ceb28->StopTempForced3rdPerson();
      }
    }
  } else {
    apActor->pCurrentProcess->StopCurrentIdle(*apActor, true, true);
    AddToProcedureIndexRunning(apActor, 1);
    apActor->pCurrentProcess->SetRunOncePackage(0, DAT_145aa4388);
    DAT_145aa4388->SetAIControlledPackage(false);
  }
}
}   // namespace f4m_140e37560

// @f4 0x140e37830
namespace f4m_140e37830 {
extern "C" {
    extern uint32_t DAT_1438cce04;
}

struct FUN_140e37830_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_140e37830(FUN_140e37830_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = DAT_1438cce04;
        uint32_t* target = (uint32_t*)rdx;
        target[0x440 / 4] = val;
    }
}
}   // namespace f4m_140e37830

// @f4 0x140e37850
namespace f4m_140e37850 {
// FUN_140e37850: returns the value at +0x70 of the linked object, or null without one.

struct LinkedObject
{
    unsigned char pad00[0x70];
    void* value;
};

struct LinkHolder
{
    void* FUN_140e37850() const;

    unsigned char pad00[0x10];
    LinkedObject* linked;
};

void* LinkHolder::FUN_140e37850() const
{
    LinkedObject* object = linked;
    if (object) {
        return object->value;
    }
    return object;
}
}   // namespace f4m_140e37850

// @f4 0x140e37870
namespace f4m_140e37870 {
// The part's setting at +0x70.  src: reasoned name
struct Part {
    char unknown000[0x70];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e37870(void* value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e37870(void* value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e37870

// @f4 0x140e37890
namespace f4m_140e37890 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset384(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[225];
    }
    return 0.0f;
}
}   // namespace f4m_140e37890

// @f4 0x140e378b0
namespace f4m_140e378b0 {
// FUN_140e378b0: sets the float at +0x384 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e378b0 {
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
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint32_t unk380;  // 380
    float    value;  // 384
};

struct Object_140e378b0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e378b0* inner;  // 10

    void FUN_140e378b0(float a_value);
};

void Object_140e378b0::FUN_140e378b0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e378b0

// @f4 0x140e378d0
namespace f4m_140e378d0 {
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset573(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1395]) {
        return true;
    }
    return false;
}
}   // namespace f4m_140e378d0

// @f4 0x140e378f0
namespace f4m_140e378f0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e378f0(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x573] = v; }
}   // namespace f4m_140e378f0

// @f4 0x140e37910
namespace f4m_140e37910 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e37910(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x58b] = v; }
}   // namespace f4m_140e37910

// @f4 0x140e37e80
namespace f4m_140e37e80 {
// The part's setting at +0x36c.  src: reasoned name
struct Part {
    char unknown000[0x36c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e37e80();
};

// Sets the part's setting to 2139095039, if there is a part.
void Owner::FUN_140e37e80()
{
    if (part)
        part->setting = 2139095039;
}
}   // namespace f4m_140e37e80

// @f4 0x140e37ea0
namespace f4m_140e37ea0 {
struct LinkedData
{
    uint8_t unk000[0x4b8];
    void* target;  // 0x4b8
};

struct DataHolder
{
    void* unk00;
    void* unk08;
    LinkedData* data;  // 0x10
};

// Returns the target of the holder's data, or null when there is no data.
void* FUN_140e37ea0(const DataHolder* holder)
{
    LinkedData* data = holder->data;
    return data ? data->target : 0;
}
}   // namespace f4m_140e37ea0
