// src/f4staging/f4blk_141240000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14124c020
namespace f4m_14124c020 {
struct Holder
{
    bool FUN_14124c020() const;
};

// Returns whether the object linked at +0x140 has its byte flag at +0x21c set.
bool Holder::FUN_14124c020() const
{
    const uint8_t* linked = *reinterpret_cast<const uint8_t* const*>(reinterpret_cast<const uint8_t*>(this) + 0x140);
    bool result = false;
    if (linked && linked[0x21c])
        result = true;
    return result;
}
}   // namespace f4m_14124c020

// @f4 0x14124c050
namespace f4m_14124c050 {
struct FUN_14124c050_Object;
void FUN_14083b140(FUN_14124c050_Object* object);

// Reasoned: hands on the object at 0x140 when there is one.
struct FUN_14124c050_Owner
{
    void FUN_14124c050();

    uint8_t         unk00[0x140];
    FUN_14124c050_Object* object; // 0x140
};

void FUN_14124c050_Owner::FUN_14124c050()
{
    if (object)
        FUN_14083b140(object);
}
}   // namespace f4m_14124c050

// @f4 0x14124c070
namespace f4m_14124c070 {
struct FUN_14124c070_Context
{
    uint8_t unk00[0x140];
    void* sub_ptr;
};

struct FUN_14124c070_SubStruct
{
    uint8_t unk00[0x1a0];
    uint64_t val;
};

extern "C" bool FUN_14124c070(FUN_14124c070_Context* self)
{
    void* sub_ptr = self->sub_ptr;
    bool result = false;

    if (sub_ptr != nullptr)
    {
        FUN_14124c070_SubStruct* sub = (FUN_14124c070_SubStruct*)sub_ptr;
        if (sub->val != 0)
        {
            result = true;
        }
    }

    return result;
}
}   // namespace f4m_14124c070

// @f4 0x14124c0a0
namespace f4m_14124c0a0 {
extern "C" void FUN_14083b150(void* rcx);

struct FUN_14124c0a0_Target
{
    uint8_t unk00[0x140];
    void* ptr_140;
};

extern "C" void FUN_14124c0a0(FUN_14124c0a0_Target* self, void* rdx_val, void* r8_val, void* r9_val)
{
    if (r8_val != nullptr)
    {
        if (r9_val != nullptr)
        {
            if (rdx_val != nullptr)
            {
                void* rcx_val = self->ptr_140;
                if (rcx_val != nullptr)
                {
                    FUN_14083b150(rcx_val);
                }
            }
        }
    }
}
}   // namespace f4m_14124c0a0

// @f4 0x14124c0d0
namespace f4m_14124c0d0 {
// Forwards the call to the target object.  src: reasoned name
extern "C" void FUN_14083b210(void* target, void* arg2, void* arg3, void* arg4);

// An object that holds a forwarding target at 0x140.  src: reasoned name
struct ForwardingHolder {
    char pad00[0x140];
    void* target;  // 0x140
};

// Forwards the three arguments to the holder's target when all of them are present.  src: reasoned name
void ForwardToTarget(ForwardingHolder* self, void* arg2, void* arg3, void* arg4)
{
    if (arg3 != NULL && arg4 != NULL && arg2 != NULL)
    {
        void* target = self->target;
        if (target != NULL)
            FUN_14083b210(target, arg2, arg3, arg4);
    }
}
}   // namespace f4m_14124c0d0

// @f4 0x14124c100
namespace f4m_14124c100 {
// src: PC_PDB_2019 0x14124c100

class NiMatrix3
{
public:
    float m_afEntry[3][3];

    bool ToEulerAnglesXYZ(float& afX, float& afY, float& afZ) const;
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void FromEulerAnglesXYZ(float fX, float fY, float fZ);
    NiQuaternion& operator*=(NiQuaternion const& arRhs);

    NiQuaternion operator*(NiQuaternion const& arRhs) const
    {
        NiQuaternion kResult = *this;
        return kResult *= arRhs;
    }
};

class PlayerCamera
{
public:
    NiQuaternion ApplyCameraShake(NiQuaternion const& arRotation);
};

extern float GetCameraShake(float fAmount, NiMatrix3& arMatrix);
extern const NiQuaternion DAT_143848c00;
extern float DAT_1458d08b4;

NiQuaternion PlayerCamera::ApplyCameraShake(NiQuaternion const& arRotation)
{
    NiMatrix3 cameraShakeMat;
    float fy, fz, fx;
    NiQuaternion quat = DAT_143848c00;

    float fAmount = GetCameraShake(DAT_1458d08b4, cameraShakeMat);

    if (fAmount > 0.0f)
    {
        cameraShakeMat.ToEulerAnglesXYZ(fx, fy, fz);
        quat.FromEulerAnglesXYZ(fx * fAmount, fy * fAmount, fz * fAmount);
    }

    quat = arRotation * quat;
    return quat;
}
}   // namespace f4m_14124c100

// @f4 0x14124c5d0
namespace f4m_14124c5d0 {
class NiPoint3;
class AIProcess;
class TESObjectREFR;
class BGSScene;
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
  bool valid() const { return this->value != DAT_1438cce04; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class AIProcess {
public:
  ObjectHandle FUN_140e753a0() const;
};
class BGSScene {
public:
  ObjectHandle GetLastSpeaker();
  ObjectHandle GetLastTarget();
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  BGSScene *GetCurrentScene() {
    struct Methods {
      void *formMethods[92];
      BGSScene *(*getScene)(TESForm *);
    };
    return (*reinterpret_cast<Methods **>(this))->getScene(this);
  }
  char formFields[0x12];
  unsigned char formType;
  char remainingForm[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
struct ActorState {
  struct Methods {
    void *movement[36];
    int (*GetSitSleepState)(ActorState *);
  } *vtable;
  int GetSitSleepState() { return vtable->GetSitSleepState(this); }
};
class Actor : public TESObjectREFR {
public:
  char referenceFields[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
  char actorFields[0x300 - 0x130];
  AIProcess *currentProcess;
};
class PlayerCharacter : public Actor {
public:
  char playerFields[0xd70 - sizeof(Actor)];
  BGSScene *pScene;
  BGSScene *GetScene() {
    return GetCurrentScene() ? GetCurrentScene() : pScene;
  }
};
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_143804c68, DAT_143804c50, DAT_143804c80, DAT_145adb07c;
extern float DAT_143804cc8, DAT_143804cf8, DAT_145b5b6d0;
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  explicit NiPointer(const ObjectHandle &h);
  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
        h.value = 0;
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(const ObjectHandle &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
extern bool FUN_140e0f2c0(const Actor *, NiPointer<Actor> &);
extern bool FUN_1409cc980(const Actor &);
extern float FUN_140d866a0(const Actor *);
extern bool FUN_140823860(Actor *, NiPoint3 &, float, float);
extern int FUN_140e44ad0(const AIProcess *);
extern void FUN_140d96fc0(Actor *);
extern void FUN_140d96ff0(Actor *);
extern Handle FUN_1400229c0(Actor *);
inline Handle GetActorHandle(Actor *a) {
  if (a && !(a->refCount & 0x3ff))
    return Handle();
  return FUN_1400229c0(a);
}
class PlayerCamera {
public:
  char cameraFields[0x28];
  void *currentState;
  char cameraBody[0x64 - 0x30];
  Handle hCameraTarget;
  char TempReturnStatesA[0xe0 - 0x68];
  void *CameraStatesA[13];
  char physics[0x160 - 0x148];
  Handle hSavedCollidedActor;
  char fovData[0x184 - 0x164];
  float fCurPlayerVisible;
  char positionData[0x1ac - 0x188];
  bool bSavedFadeOutCloseActors;
  void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool) throw();
};
extern PlayerCamera *DAT_1458ceb28;
// src: PC_PDB_2019 0x14124c5d0
void PlayerCamera::CollideAndFadeOutActor(NiPoint3 &arCollisionPoint,
                                          Actor *&arCollidedActorP,
                                          bool abFadeOutCloseActors) throw() {
  NiPointer<Actor> sptarget;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      static_cast<const Handle &>(hCameraTarget), sptarget);
  if (currentState && currentState == CameraStatesA[5])
    return;
  NiPointer<Actor> spplayerMount;
  FUN_140e0f2c0(DAT_145aa4388, spplayerMount);
  if (arCollidedActorP && spplayerMount.ptr == arCollidedActorP)
    arCollidedActorP = 0;
  if (sptarget.ptr) {
    Actor *actor = sptarget.ptr->formType == 0x41 ? sptarget.ptr : 0;
    if (actor && actor->currentProcess) {
      bool occupied = actor->currentProcess->FUN_140e753a0().valid();
      if (occupied && actor->actorState.GetSitSleepState() != 3 &&
          actor->actorState.GetSitSleepState() != 7) {
        if (arCollidedActorP != DAT_145aa4388)
          fCurPlayerVisible = 1.0f;
      } else {
        float radius = occupied                       ? DAT_143804c68
                       : FUN_1409cc980(*sptarget.ptr) ? DAT_143804c50
                                                      : DAT_143804c80;
        radius *= DAT_145adb07c;
        float offset = DAT_143804cc8;
        bool hit = FUN_140823860(sptarget.ptr, arCollisionPoint, radius,
                                 FUN_140d866a0(sptarget.ptr) - offset);
        if (hit || fCurPlayerVisible < DAT_143804cf8) {
          if (hit)
            fCurPlayerVisible = 0.0f;
          fCurPlayerVisible += DAT_145b5b6d0;
          if (!arCollidedActorP)
            arCollidedActorP = DAT_145aa4388;
        }
      }
    }
  }
  NiPointer<Actor> spOldCollidedActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hSavedCollidedActor, spOldCollidedActor);
  BGSScene *scene = DAT_145aa4388->GetScene();
  if (scene && DAT_1458ceb28->currentState &&
      DAT_1458ceb28->currentState == DAT_1458ceb28->CameraStatesA[12]) {
    NiPointer<TESObjectREFR> spspeak(scene->GetLastSpeaker());
    NiPointer<TESObjectREFR> sptarg(scene->GetLastTarget());
    if ((spspeak.ptr && spspeak.ptr == arCollidedActorP) ||
        (sptarg.ptr && sptarg.ptr == arCollidedActorP))
      arCollidedActorP = 0;
  }
  if (spOldCollidedActor.ptr != arCollidedActorP ||
      bSavedFadeOutCloseActors != abFadeOutCloseActors) {
    if (spOldCollidedActor.ptr && bSavedFadeOutCloseActors &&
        spOldCollidedActor.ptr->currentProcess &&
        FUN_140e44ad0(spOldCollidedActor.ptr->currentProcess) == 2)
      FUN_140d96fc0(spOldCollidedActor.ptr);
    if (arCollidedActorP && arCollidedActorP->currentProcess &&
        FUN_140e44ad0(arCollidedActorP->currentProcess) == 0) {
      if (abFadeOutCloseActors)
        FUN_140d96ff0(arCollidedActorP);
      hSavedCollidedActor = GetActorHandle(arCollidedActorP);
    } else if (abFadeOutCloseActors) {
      hSavedCollidedActor.value = DAT_1438cce04;
    }
    bSavedFadeOutCloseActors = abFadeOutCloseActors;
  }
}
}   // namespace f4m_14124c5d0

// @f4 0x14124ca20
namespace f4m_14124ca20 {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct Body {
    uint8_t data[0x90];
};

struct World {
    uint8_t pad00[0x20];
    Body* bodies;
    uint8_t pad28[0x668];
    hknpThreadSafetyCheck safetyCheck;
};

struct ReadGuard {
    ReadGuard(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
    ~ReadGuard() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct Holder {
    uint8_t pad00[0x148];
    int32_t bodyIdx;
    uint8_t pad14c[0x0c];
    World* world;
};

extern "C" Body* FUN_14124ca20(Holder* self) {
    World* w = self->world;
    if (w) {
        int32_t idx = self->bodyIdx;
        if (idx != 0x7fffffff) {
            ReadGuard guard(w->safetyCheck);
            return &w->bodies[idx];
        }
    }
    return 0;
}
}   // namespace f4m_14124ca20
