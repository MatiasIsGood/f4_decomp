// src/f4staging/f4blk_140d20000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>

// @f4 0x140d20130
namespace f4m_140d20130 {
// A data record.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESForm : public BaseFormComponent {
public:
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
class BSHandleRefObject : public NiRefObject {
};
// An event receiver.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
// An event sender (no vtable).  src: PC_PDB_2019 (class name); layout src: reasoned
template <class Event>
class BSTEventSource {
public:
    uint8_t pad00[0x58];
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BeamProjectileImpactEvent;
// The other bases of a reference.  src: PC_PDB_2019 (class names)
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class Projectile;
// A placed object.  src: PC_PDB_2019 (class name and bases); layout src: modding community (CommonLibF4)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();
    virtual void VirtualSlot177();
    virtual void VirtualSlot178();
    virtual void VirtualSlot179();
    virtual void VirtualSlot180();
    virtual void VirtualSlot181();
    // The reference as a projectile, or null.  src: reasoned
    virtual Projectile* AsProjectile();
    uint8_t padB8[0x58];
};

class TBO_InstanceData;
class TESObjectWEAP : public TESForm {
};
// A form with its instance data.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSObjectInstance {
public:
    // src: PC_PDB_2019 (bound names)
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};
// The same for one form type.  src: PC_PDB_2019 (class name)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// A position.  src: PC_PDB_2019 (class name)
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }
    float x;
    float y;
    float z;
};
// A rotation.  src: PC_PDB_2019 (class name)
class NiMatrix3 {
public:
    float entry[3][4];
};

// The magic system's types.  src: PC_PDB_2019 (namespace name)
namespace MagicSystem {
    // Where a spell is cast from.  src: PC_PDB_2019 (enum name); value names src: modding community (CommonLibF4)
    enum CastingSource {
        kLeftHand = 0,
        kRightHand = 1,
        kOther = 2,
        kInstant = 3,
        kCastingSourceCount = 4,
    };
}

class BGSProjectile;
// A shot in flight.  src: PC_PDB_2019 (class name); layout src: reasoned
class Projectile : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProjectile* GetProjectileBase() const;
    uint8_t pad110[0xc0];
    MagicSystem::CastingSource eCastingSource;    // +1D0
    uint8_t pad1D4[0x44];
    float fPower;                                 // +218
    uint8_t pad21C[0x1c];
    BGSObjectInstanceT<TESObjectWEAP> kWeaponSource;  // +238
};

class Actor;
class TESObjectCELL;
class MagicItem;
class EffectItem;
// What casts a spell.  src: PC_PDB_2019 (class name); virtual order src: reasoned
class MagicCaster {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    // src: reasoned
    virtual MagicSystem::CastingSource GetCastingSource() const;
};
// An explosion's base form.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSExplosion {
public:
    uint8_t pad00[0x100];
    BGSProjectile* pSpawnProjectile;   // +100
};

// What an explosion is made from.  src: PC_PDB_2019 (struct name, fields and types)
struct SpawnExplosionData {
    BGSExplosion* pExplosionBase;    // +00
    TESObjectCELL* pCell;            // +08
    TESObjectREFR* pOwnerRef;        // +10
    TESObjectREFR* pExplodedRef;     // +18
    TESObjectREFR* pSpawnRef;        // +20
    MagicItem* pSpell;               // +28
    EffectItem* pEffect;             // +30
    MagicCaster* pCaster;            // +38
    NiPoint3 Origin;                 // +40
    NiMatrix3 Rotation;              // +50
    float fScale;                    // +80
};

// An explosion.  src: PC_PDB_2019 (class name); layout src: reasoned
class Explosion : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    Explosion(SpawnExplosionData& arData);
    uint8_t pad110[0x4f0];
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// A dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    Allocator allocator;
    BSTArrayBase base;
};

// A handle to a reference.  src: PC_PDB_2019 (class names)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    uint32_t iHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};

// An explosion that jumps from target to target.  src: PC_PDB_2019 (class name, bases, fields and types)
class ChainExplosion : public Explosion, public BSTEventSink<BeamProjectileImpactEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    ChainExplosion(SpawnExplosionData& arData);
protected:
    // src: PC_PDB_2019 (bound name)
    void SetCurrentTarget(Actor* apTarget);

    NiPoint3 NextProjectileOrigin;                                         // +608
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> hPastTargetsA; // +618
    BSPointerHandle<Actor> hCurrentTarget;                                 // +630
    BSPointerHandle<Projectile> hProjectile;                               // +634
    BGSProjectile* pOriginalProjectileBase;                                // +638
    MagicItem* pSpell;                                                     // +640
    BGSObjectInstanceT<TESObjectWEAP> SourceWeapon;                        // +648
    MagicSystem::CastingSource eCastingSource;                             // +658
    float fTimer;                                                          // +65C
    float fEffectiveness;                                                  // +660
    float fProjectilePower;                                                // +664
    bool bWaiting;                                                         // +668
};

// The effectiveness one jump takes away.  src: reasoned
extern const float DAT_14372d5c8;

// Copies the spawn data, takes the casting source, power and projectile from the projectile it came from (or the
// caster and the explosion's own projectile), and aims at the exploded actor.  src: PC_PDB_2019 0x140d20130
ChainExplosion::ChainExplosion(SpawnExplosionData& arData) : Explosion(arData), pOriginalProjectileBase(0),
    pSpell(arData.pSpell), SourceWeapon(0, 0), eCastingSource(MagicSystem::kCastingSourceCount), fTimer(0.0f),
    fEffectiveness(1.0f), fProjectilePower(1.0f), bWaiting(false)
{
    NextProjectileOrigin = arData.Origin;
    Projectile* pProjectile;
    if (arData.pSpawnRef && (pProjectile = arData.pSpawnRef->AsProjectile()) != 0) {
        SourceWeapon = pProjectile->kWeaponSource;
        eCastingSource = pProjectile->eCastingSource;
        fProjectilePower = pProjectile->fPower;
        pOriginalProjectileBase = pProjectile->GetProjectileBase();
    } else {
        MagicSystem::CastingSource eSource = MagicSystem::kCastingSourceCount;
        if (arData.pCaster) {
            eSource = arData.pCaster->GetCastingSource();
        }
        eCastingSource = eSource;
        fProjectilePower = 1.0f;
        pOriginalProjectileBase = arData.pExplosionBase->pSpawnProjectile;
    }
    fEffectiveness -= DAT_14372d5c8;
    if (arData.pExplodedRef) {
        // 0x41 is the form type of a placed actor.
        SetCurrentTarget(arData.pExplodedRef->formType == 0x41 ? reinterpret_cast<Actor*>(arData.pExplodedRef) : 0);
    }
}
}   // namespace f4m_140d20130

// @f4 0x140d20550
namespace f4m_140d20550 {
class TESForm {
public:
  virtual ~TESForm();
  void *SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long iRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&iRefCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
class Projectile : public TESObjectREFR {};
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned auiMinSize);
extern void FUN_140d09eb0(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusuedMetaDataArg);
extern bool FUN_140023740(void *aHandle, void *spSmartPointerOut);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned aiUnusuedMetaDataArg);
extern void FUN_140d09c70(BGSSaveGameBuffer *self, unsigned aiVariableValue);
template <class T> struct HeldForm {
  T *form;
  explicit HeldForm(T *value) : form(value) {}
  ~HeldForm() {
    if (form)
      form->DecRefCount();
  }
};
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  template <class T>
  void Save(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes != sizeof(T)) {
      FUN_140d09eb0(this, source, bytes, sizeof(T), flags);
      return;
    }
    T value = *source;
    unsigned end = iBufferPosition + sizeof(T);
    if (end > iBufferSize)
      FUN_140d0a110(this, end);
    *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
    iBufferPosition = end;
  }
  template <class T>
  void SaveHandle(unsigned handle, bool (*resolve)(void *, void *)) {
    T *held = 0;
    resolve(&handle, &held);
    HeldForm<T> owned(held);
    FUN_140d09aa0(this, owned.form, 0);
  }
};
struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class Explosion;
extern void FUN_140fac640(Explosion *, BGSSaveFormBuffer *);
extern bool FUN_140c69b80(void *, void *);
class Explosion {
public:
  virtual void SaveGame(BGSSaveFormBuffer *);
private:
  char explosionState[1528];
};
class ChainExplosion : public Explosion {
  void *eventSink;
  float NextProjectileOrigin[3];
  ActorHandleArray hPastTargetsA;
  unsigned hCurrentTarget;
  unsigned hProjectile;
  void *pOriginalProjectileBase, *pSpell;
  char SourceWeapon[16];
  unsigned eCastingSource;
  float fTimer, fEffectiveness, fProjectilePower;
  bool bWaiting;
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140d20550
void ChainExplosion::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  FUN_140fac640(this, apSaveGameBuffer);
  apSaveGameBuffer->Save(&fEffectiveness, sizeof(fEffectiveness));
  apSaveGameBuffer->Save(&fTimer, sizeof(fTimer));
  apSaveGameBuffer->Save(&bWaiting, sizeof(bWaiting));
  apSaveGameBuffer->Save(&fProjectilePower, sizeof(fProjectilePower));
  apSaveGameBuffer->SaveHandle<Actor>(hCurrentTarget, FUN_140023740);
  apSaveGameBuffer->SaveHandle<Projectile>(hProjectile, FUN_140c69b80);
  ActorHandleArray *targets = &hPastTargetsA;
  unsigned count = targets ? hPastTargetsA.size : 0;
  FUN_140d09c70(apSaveGameBuffer, count);
  for (unsigned i = 0; i < count; ++i)
    apSaveGameBuffer->SaveHandle<Actor>(static_cast<unsigned *>(targets->data)[static_cast<int>(i)], FUN_140023740);
}
}   // namespace f4m_140d20550

// @f4 0x140d20990
namespace f4m_140d20990 {
enum BSEventNotifyControl {
  BSEventNotifyControl_Continue = 0,
  BSEventNotifyControl_Stop = 1
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();

  void DecRefCount() {
    if ((_InterlockedDecrement((long *)&m_uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }

  unsigned int m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {};

class TESForm {
public:
  virtual ~TESForm();
  char pad8[0x18];
};

class Actor : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}

  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *get() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <unsigned int A, unsigned int B> class BSUntypedPointerHandle {
public:
  unsigned int iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apObject);
  static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T> &arHandle,
                              NiPointer<T> &arSmartPointer);
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  __forceinline unsigned int Add(const T &arItem) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> Functor(this);
    unsigned int uiIndex = AddUninitialized(Functor, capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (&((T *)data)[uiIndex]) T(arItem);
    return uiIndex;
  }
};

struct BeamProjectileImpactEvent {
  class Projectile *pProjectile;
  NiPoint3 ContactPoint;
};

template <class Event> class BSTEventSource;

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink() {}
  virtual BSEventNotifyControl ProcessEvent(const Event &arEvt,
                                            BSTEventSource<Event> *apSrc) = 0;
};

template <class Event> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<Event> *apSink);
};

class Explosion {
public:
  virtual ~Explosion();
  char pad8[0x600 - 8];
};

extern "C" float DAT_14372d5c8;
extern "C" BSUntypedPointerHandle<21, 5> DAT_1438cce04;

class ChainExplosion : public Explosion,
                       public BSTEventSink<BeamProjectileImpactEvent> {
public:
  virtual BSEventNotifyControl
  ProcessEvent(const BeamProjectileImpactEvent &arEvt,
               BSTEventSource<BeamProjectileImpactEvent> *apSrc);

  __forceinline void ChainToNextTarget() {
    fEffectiveness -= DAT_14372d5c8;
    BSPointerHandle<Actor> hNext =
        BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(0);
    hCurrentTarget = hNext;
    if (hCurrentTarget.iHandle != DAT_1438cce04.iHandle)
      hPastTargetsA.Add(hCurrentTarget);
  }

  NiPoint3 NextProjectileOrigin;
  char pad614[4];
  BSTArray<BSPointerHandle<Actor> > hPastTargetsA;
  BSPointerHandle<Actor> hCurrentTarget;
  BSPointerHandle<class Projectile> hProjectile;
  void *pOriginalProjectileBase;
  void *pSpell;
  char SourceWeapon[0x10];
  int eCastingSource;
  float fTimer;
  float fEffectiveness;
  float fProjectilePower;
  bool bWaiting;
};

// src: PC_PDB_2019 0x140d20990
BSEventNotifyControl
ChainExplosion::ProcessEvent(const BeamProjectileImpactEvent &arEvt,
                             BSTEventSource<BeamProjectileImpactEvent> *apSrc) {
  bWaiting = false;
  fTimer = 0.0f;
  NextProjectileOrigin = arEvt.ContactPoint;
  apSrc->UnregisterSink(this);

  BSPointerHandle<Actor> hTarget = hCurrentTarget;
  NiPointer<Actor> spTarget;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hTarget, spTarget);
  if (spTarget) {
    ChainToNextTarget();
  }
  return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140d20990

// @f4 0x140d20ef0
namespace f4m_140d20ef0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
  NiPoint3 &operator=(const NiPoint3 &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    return *this;
  }
};
class Projectile;
struct FormOps {
  void *members[201];
  bool (*isBeam)(Projectile *);
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[24];
  FormOps *Methods() const { return *reinterpret_cast<FormOps *const *>(this); }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned char referenceData[136];
  void *parentCell;
};
class Actor : public TESObjectREFR {};
class Projectile : public TESObjectREFR {
public:
  char state[0x100];
  void *pExplosionType;
  char flight[0x98];
  unsigned __int64 uiFlags;
  char impactState[16];
  char impactEvents;
};
struct BGSProjectileData {
  unsigned iFlags;
  float fGravity, fSpeed;
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
};
struct BGSProjectile {
  char formState[192];
  BGSProjectileData Data;
  float GetSpeed() const { return Data.fSpeed; }
};
class InstanceData {
public:
  virtual ~InstanceData();
  long refs;
  char properties[92];
  void *ammo;
};
struct Weapon {
  char state[0x200];
  void *ammo;
};
class BGSObjectInstance {
public:
  Weapon *object;
  InstanceData *instanceData;
  ~BGSObjectInstance() {
    InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
  BGSObjectInstance &operator=(const BGSObjectInstance &);
};
struct ProjectileLaunchData {
  NiPoint3 Origin, ContactNormal;
  BGSProjectile *pProjectileBase;
  TESObjectREFR *pShooter;
  void *pShooterCombatController;
  BGSObjectInstance FromWeapon;
  void *pFromAmmo;
  unsigned EquipIndex;
  float fZAngle, fXAngle, fYAngle;
  TESObjectREFR *pHomingTarget;
  void *pParentCell, *pSpell;
  unsigned eCastingSource;
  void *pPoison;
  int iArea;
  float fPower, fScale, fConeOfFireRadiusMult;
  int eTargetLimb;
  bool bAlwaysHit, bNoDamageOutsideCombat, bAutoAim, bUseOrigin,
      bDeferInitialization, bTracer, bForceConeOfFire, bIntentionalMiss,
      bAllow3D, bPenetrates, bIgnoreNearCollisions;
  ProjectileLaunchData();
};
template <int N, int A> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle() : value(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &p) : value(p.value) {}
};
template <class T, class S = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public S {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &r) : ptr(r.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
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
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> inline NiPointer<T> Resolve(BSPointerHandle<T> h) {
  NiPointer<T> p;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
      static_cast<const BSPointerHandle<T> &>(h), p);
  return p;
}
enum ACTOR_LOS_LOCATION : int;
class CombatUtilities {
public:
  static NiPoint3 GetAngleToProjectedTarget(NiPoint3, TESObjectREFR *, float,
                                            float, ACTOR_LOS_LOCATION);
};
extern BSPointerHandle<Projectile> FUN_140fca260(const ProjectileLaunchData &);
extern void FUN_140d220b0(void *, void *), FUN_140fcb6d0(Projectile *);

class ChainExplosion {
  char explosion[0x590];
  BSPointerHandle<TESObjectREFR> hOwner;
  char effects[0x6c];
  void *eventSink;
  NiPoint3 NextProjectileOrigin;
  char pastTargets[28];
  BSPointerHandle<Actor> hCurrentTarget;
  BSPointerHandle<Projectile> hProjectile;
  BGSProjectile *pOriginalProjectileBase;
  void *pSpell;
  BGSObjectInstance SourceWeapon;
  unsigned eCastingSource;
  float fTimer, fEffectiveness, fProjectilePower;
  bool bWaiting;

protected:
  void LaunchProjectile();
};
// src: PC_PDB_2019 0x140d20ef0
void ChainExplosion::LaunchProjectile() {
  if (!pOriginalProjectileBase)
    return;
  NiPointer<Actor> sptarget = Resolve<Actor>(hCurrentTarget);
  NiPointer<TESObjectREFR> spshooter = Resolve<TESObjectREFR>(hOwner);
  ProjectileLaunchData data;
  data.Origin = NextProjectileOrigin;
  data.pHomingTarget = sptarget.ptr;
  data.pProjectileBase = pOriginalProjectileBase;
  data.FromWeapon = SourceWeapon;
  if (SourceWeapon.object) {
    if (SourceWeapon.instanceData)
      data.pFromAmmo = SourceWeapon.instanceData->ammo;
    else
      data.pFromAmmo = SourceWeapon.object->ammo;
  } else
    data.pFromAmmo = 0;
  const BGSProjectileData &projectileData = pOriginalProjectileBase->Data;
  float gravity = projectileData.TestFlag(17) ? 1.0f : projectileData.fGravity;
  Actor *targetActor = sptarget.ptr;
  NiPoint3 angle = CombatUtilities::GetAngleToProjectedTarget(
      NextProjectileOrigin, targetActor, pOriginalProjectileBase->GetSpeed(),
      gravity, static_cast<ACTOR_LOS_LOCATION>(3));
  data.fXAngle = angle.x;
  data.fZAngle = angle.z;
  TESObjectREFR *owner = spshooter.ptr;
  data.pShooter = owner;
  void *cell = targetActor ? targetActor->parentCell
               : owner     ? owner->parentCell
                           : 0;
  data.pParentCell = cell;
  data.pSpell = pSpell;
  data.eCastingSource = eCastingSource;
  data.fPower = fEffectiveness;
  data.bAutoAim = false;
  data.bUseOrigin = true;
  data.bDeferInitialization = true;
  BSPointerHandle<Projectile> hprojectile = FUN_140fca260(data);
  NiPointer<Projectile> spprojectile;
  BSPointerHandleManagerInterface<Projectile, HandleManager>::GetSmartPointer(
      hprojectile, spprojectile);
  Projectile *projectile = spprojectile.ptr;
  if (projectile && projectile->Methods()->isBeam(projectile)) {
    hProjectile = hprojectile;
    projectile->pExplosionType = 0;
    projectile->uiFlags |= 1ui64 << 35;
    FUN_140d220b0(&projectile->impactEvents, &eventSink);
    FUN_140fcb6d0(projectile);
    bWaiting = true;
    fTimer = 1.0f;
  }
}
}   // namespace f4m_140d20ef0
