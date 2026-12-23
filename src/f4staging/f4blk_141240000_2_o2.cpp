// src/f4staging/f4blk_141240000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141242140
namespace f4m_141242140 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141242140(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242140

// @f4 0x1412421c0
namespace f4m_1412421c0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412421c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412421c0

// @f4 0x141242250
namespace f4m_141242250 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141242250(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141242250

// @f4 0x141242270
namespace f4m_141242270 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141242270(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141242270

// @f4 0x1412422c0
namespace f4m_1412422c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1412422c0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1412422c0

// @f4 0x141242310
namespace f4m_141242310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141242310(ManagedObject* const& object)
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
}   // namespace f4m_141242310

// @f4 0x1412423e0
namespace f4m_1412423e0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1412423e0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1412423e0

// @f4 0x141242430
namespace f4m_141242430 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141242430 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141242430 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141242430* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141242430* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141242430(void* context, Entry141242430** item)
{
    EntryManager141242430* manager = DAT_1458cd0a0;
    Entry141242430* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141242430

// @f4 0x141242480
namespace f4m_141242480 {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 DAT_143848810;
struct NiQuaternion {
  float w, x, y, z;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
};
class NiAVObject : public NiRefObject {};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer &operator=(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->references);
      ptr = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->references);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

class BSSoundHandle {
public:
  bool Play() throw();
  unsigned int uiID;
  bool bAssumeSuccess;
  int eState;
};
class BSISoundDescriptor {
public:
  struct ExtraResolutionData;
};
class BSAudioManager {
public:
  void GetSoundHandleByName(BSSoundHandle &arHandle, const char *apSoundName, float afDistance,
                            unsigned int auiUsageFlags,
                            BSISoundDescriptor::ExtraResolutionData *apData) throw();
};
extern BSAudioManager *FUN_141ac9a70() throw();
extern const char *DAT_1438046a0;

class Actor {};
class PlayerCharacter : public Actor {
public:
  void Show1stPerson(bool abFirstPerson) throw();
};
extern PlayerCharacter *DAT_145aa4388;

namespace BGSBodyPartDefs {
enum LIMB_ENUM { LIMB_NONE = 0 };
}
namespace ActorUtils {
NiAVObject *GetBodyPart3D(const Actor &arActor, const BGSBodyPartDefs::LIMB_ENUM &arePart, bool abCheckFirst,
                          bool abTarget) throw();
}

class HUDModeType;
namespace HUDMode {
const HUDModeType &QVATSPlayback() throw();
}
extern void FUN_140ae1ff0(const HUDModeType &arHUDMode) throw();

class VATS {
public:
  void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult) throw();
};
extern VATS *DAT_1458e2a30;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int aMax) throw();
}
extern float DAT_145adaec0;

struct TESCameraState {
  virtual ~TESCameraState();
  virtual void Begin();
  char inputAndRefs[16];
  void *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0x140 - 0x54];
};
struct BleedoutCameraState : ThirdPersonState {
  NiMatrix3 RotationMtx;
  float fZoom, fPitch, fYaw, fRandHeading;
  NiPointer<NiAVObject> spAnimatedBone;
  BSSoundHandle ActiveSound;
  bool bUseCurrentHeading;
  void Begin();
};

// src: PC_PDB_2019 0x141242480
void BleedoutCameraState::Begin() {
  RotationMtx = DAT_143848810;
  unsigned int uiRand = BSRandom::UnsignedInt(0xffffffff);
  fRandHeading = (float)uiRand * DAT_145adaec0 * 3.0518509e-05f;
  FUN_140ae1ff0(HUDMode::QVATSPlayback());
  DAT_1458e2a30->SetMagicTimeSlowdown(0.8f, 0.8f);
  FUN_141ac9a70()->GetSoundHandleByName(ActiveSound, DAT_1438046a0, 0.0f, 0x802, 0);
  ActiveSound.Play();
  DAT_145aa4388->Show1stPerson(false);
  BGSBodyPartDefs::LIMB_ENUM part = BGSBodyPartDefs::LIMB_NONE;
  spAnimatedBone = ActorUtils::GetBodyPart3D(*DAT_145aa4388, part, false, false);
}
}   // namespace f4m_141242480

// @f4 0x141242650
namespace f4m_141242650 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_141242650
{
    virtual ~NiRefObject_141242650();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

extern void* DAT_1458e2a30; // the player camera

void  FUN_140fe39f0(void* camera, float x, float y);
void  FUN_141ac8110(void* effect);
void* FUN_140a507a0();
void  FUN_140ae2030(void* camera);

// src: RTTI
class BleedoutCameraState
{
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
    virtual void End(); // slot 10

    uint8_t                unk008[0x178];
    NiRefObject_141242650* target; // 0x180
    uint8_t                effect[0x10]; // 0x188
};

// Virtual slot 10: drops the target, resets the camera offset, stops the effect and resets the camera.
void BleedoutCameraState::End()
{
    NiRefObject_141242650* old = target;
    if (old)
    {
        target = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
        {
            old->DeleteThis();
        }
    }
    if (DAT_1458e2a30)
    {
        FUN_140fe39f0(DAT_1458e2a30, 0.0f, 0.0f);
    }
    FUN_141ac8110(effect);
    FUN_140ae2030(FUN_140a507a0());
}
}   // namespace f4m_141242650

// @f4 0x1412426c0
namespace f4m_1412426c0 {
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    set(r.x, r.y, r.z, r.w);
    return *this;
  }
  void set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  bool equals(const NiPoint4 &rhs) const {
    int mask =
        _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(&x), _mm_load_ps(&rhs.x)));
    enum { allTrue = 0x80, allFalse = 0x20 };
    unsigned result = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
    return (result & allTrue) != 0;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 row[3];
  bool operator==(const NiMatrix3 &other) const {
    return row[0].equals(other.row[0]) && row[1].equals(other.row[1]) &&
           row[2].equals(other.row[2]);
  }
  NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (unsigned i = 0; i < 3; ++i) {
      row[i] = m.row[i];
    }
    return *this;
  }
};
extern const NiMatrix3 DAT_143848810;
struct NiQuaternion {
  float w, x, y, z;
  void FUN_141ba9370(float pitch, float roll, float yaw);
  void FUN_1401a27b0(NiMatrix3 &rotation) const;
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    unsigned int uRefs = _InterlockedDecrement(&references);
    if (!uRefs)
      DeleteThis();
  }
};
struct BSHandleRefObject : NiRefObject {
  void release() {
    if (!(_InterlockedDecrement(&references) & 0x3ff))
      DeleteThis();
  }
};
struct Actor {
  struct Methods {
    void *preceding[199];
    float (*GetHeading)(const Actor *);
  } *methods;
  char objectHeader[24];
  BSHandleRefObject handle;
  void release() { handle.release(); }
};
struct NiUpdateData {
  NiUpdateData()
      : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiNode : NiRefObject {
  char sceneData[0x20];
  NiTransform local;
  void FUN_141ba3be0(NiUpdateData &);
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  void release() {
    if (ptr) {
      ptr->release();
      ptr = 0;
    }
  }
};
struct PlayerCamera {
  bool FUN_14124d2e0(NiPointer<Actor> &);
  bool FUN_14082e7c0(NiPointer<NiNode> &);
};
struct TESCameraState;
template <class T> class BSTSmartPointer;
struct TESCameraState {
  virtual void Update(BSTSmartPointer<TESCameraState> &);
  char inputAndRefs[16];
  PlayerCamera *camera;
  unsigned stateID;
};
struct ThirdPersonState : TESCameraState {
  NiQuaternion rotation, animationRotation;
  NiPoint3 position;
  char thirdPersonData[0xe4];
};
struct BleedoutCameraState : ThirdPersonState {

  NiMatrix3 cameraRotation;
  float distance, pitch, headingOffset, startHeading;
  NiNode *targetNode;
  char blendState[8];
  bool useActor;
  void Update(BSTSmartPointer<TESCameraState> &);
  bool FUN_141242bf0(NiPoint3 &position, const NiMatrix3 &rotation);
};
// src: RTTI BleedoutCameraState, TESCameraState virtual Update.
void BleedoutCameraState::Update(BSTSmartPointer<TESCameraState> &) {
  bool found = false;
  for (unsigned i = 0; !found && i < 4; ++i) {
    if (i || cameraRotation == DAT_143848810) {
      NiQuaternion q;
      if (!useActor) {
        q.FUN_141ba9370(pitch, 0.0f, startHeading + 90.0f * i);
      } else {
        NiPointer<Actor> actor;
        float actorHeading = camera->FUN_14124d2e0(actor)
                                 ? actor->methods->GetHeading(actor.ptr)
                                 : 0.0f;
        q.FUN_141ba9370(pitch, 0.0f, actorHeading + headingOffset);
        actor.release();
      }
      q.FUN_1401a27b0(cameraRotation);
    }
    found = FUN_141242bf0(position, cameraRotation);
  }
  if (found) {
    NiPointer<NiNode> node;
    if (camera->FUN_14082e7c0(node)) {
      node->local.rotate = cameraRotation;
      node->local.translate = position;
      NiUpdateData update;
      node->FUN_141ba3be0(update);
    }
    node.release();
  }
}
}   // namespace f4m_1412426c0

// @f4 0x141242b20
namespace f4m_141242b20 {
class NiQuaternion {
public:
    void FromEulerAnglesXYZ(float x, float y, float z);
};

class Actor;

struct ActorVtable141242b20 {
    void* unused[0x638 / 8];
    float (__fastcall* getAngle)(Actor* self);
};

class Actor {
public:
    ActorVtable141242b20* vtable;
};

struct RefVtable141242b20 {
    void* unused;
    void (__fastcall* destroy)(void* self);
};

struct RefCount141242b20 {
    RefVtable141242b20* vtable;
    long count;
};

template <class T> class NiPointer {
public:
    T* ptr;
};

class PlayerCamera {
public:
    bool GetCameraTarget(NiPointer<Actor>& target) const;
};

class BleedoutCameraState {
public:
    void UpdateRotation(NiQuaternion& out, float angle) const;
};

namespace {

inline void releaseActor141242b20(NiPointer<Actor>& p)
{
    Actor* actor = p.ptr;
    if (!actor)
        return;
    RefCount141242b20* rc = (RefCount141242b20*)((char*)actor + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->count, -1L);
    if (((prev - 1) & 0x3ff) == 0)
        rc->vtable->destroy(rc);
}

}

// src: PC_PDB_2019 0x141242b20
void BleedoutCameraState::UpdateRotation(NiQuaternion& out, float angle) const
{
    const char* self = (const char*)this;
    if (!*(const bool*)(self + 0x190))
    {
        float a = angle + *(const float*)(self + 0x17c);
        out.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
    }
    else
    {
        PlayerCamera* cam = *(PlayerCamera**)(self + 0x18);
        NiPointer<Actor> target;
        target.ptr = 0;
        float y = cam->GetCameraTarget(target) ? target.ptr->vtable->getAngle(target.ptr) : 0.0f;
        float a = y + *(const float*)(self + 0x178);
        out.FromEulerAnglesXYZ(*(const float*)(self + 0x174), 0.0f, a);
        releaseActor141242b20(target);
    }
}
}   // namespace f4m_141242b20

// @f4 0x141242d50
namespace f4m_141242d50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141242d50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242d50

// @f4 0x141242dd0
namespace f4m_141242dd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141242dd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242dd0

// @f4 0x141242e60
namespace f4m_141242e60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141242e60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141242e60

// @f4 0x141242e80
namespace f4m_141242e80 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141242e80(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141242e80

// @f4 0x141242ed0
namespace f4m_141242ed0 {
extern unsigned __int64 DAT_1438ccfd0;

// src: PDB 1.10.155 - BSResource::Entry ref-count control word
struct ResourceEntryCtrl {
    volatile unsigned int Value;  // offset 0x0c in ResourceEntry
};

// src: PDB 1.10.155 - BSResource::Entry<...>
struct ResourceEntry {
    char pad0[0x0c];
    ResourceEntryCtrl Ctrl;
};

// src: PDB 1.10.155 - BSResource::EntryDBBase<...>::ForceLoadEntry
extern "C" void FUN_1400041b0(void* dbBase, ResourceEntry* entry);

// src: PDB 1.10.155 - <lambda_59ffb4d4bcb008064cf6b854ab424193>::operator()
char FUN_141242ed0(void* aHandle, ResourceEntry** a2)
{
    ResourceEntry* entry = *a2;
    unsigned __int64 instance = DAT_1438ccfd0;
    unsigned int state = entry->Ctrl.Value & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0) {
        FUN_1400041b0((void*)(instance + 0x100), entry);
        (void)entry->Ctrl.Value;
    }
    return 1;
}
}   // namespace f4m_141242ed0

// @f4 0x141242f20
namespace f4m_141242f20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141242f20(ManagedObject* const& object)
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
}   // namespace f4m_141242f20

// @f4 0x141242ff0
namespace f4m_141242ff0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141242ff0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141242ff0
