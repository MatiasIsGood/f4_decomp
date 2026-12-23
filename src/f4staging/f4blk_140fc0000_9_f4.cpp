// src/f4staging/f4blk_140fc0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>

// @f4 0x140fc91f0
namespace f4m_140fc91f0 {
class HandleManager;
class bhkNPCollisionObject;
class NiLight;
class NiNode;
class ActorCause;
class QueuedFile;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class BSMagicShaderParticles;
class TESObjectWEAP;
class TESObjectCELL;
class TESBoundObject;
class TESAmmo;
class TBO_InstanceData;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

class BSHandleRefObject : public NiRefObject {};
class NiAVObject;
template <class T>
class NiPointer
{
    T* m_pObject;
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct NiMatrix3
{
    NiPoint3A entry[3];  // Three rows of the rotation matrix.
};

struct NiTransform
{
    NiMatrix3 rotate;     // +00
    NiPoint3 translate;   // +30
    float scale;          // +3C
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle; // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : Handle(rhs) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T*);
};

template <class Interface> class BSPointerHandleSmartPointer;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U> unsigned int Add(U);
};

class TESFile;
struct TESFileContainer { TESFile** files; };  // field name is a guess

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event&);
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    unsigned char cNotifying;                            // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    ExtraDataList* spExtraList;                  // +100 (a BSTSmartPointer in the source)
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1  // guess
    };
}

namespace MagicSystem
{
    enum CastingSource
    {
        CASTING_SOURCE_LEFT_HAND = 0  // guess
    };
}

class BSSoundHandle
{
public:
    unsigned int uiID;     // +00 guess
    bool bAssumeSuccess;   // +04 guess
    unsigned char cState;  // +05 guess
};

class TESForm;
class BGSObjectInstance
{
public:
    TESForm* pObject;                 // +00 guess
    TBO_InstanceData* pInstanceData;  // +08 guess
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;  // guess
};

class Projectile : public TESObjectREFR
{
public:
    class Manager;
    struct ImpactData;
    class WobbleControl;
    BSTArray<ImpactData> ImpactsA;                     // +110
    NiTransform kFollowOffset;                         // +130
    NiPointer<bhkNPCollisionObject> spCollisionObject; // +170
    NiPointer<TESObjectREFR> spDroppedRefr;            // +178
    NiPoint3 MovementDirection;                        // +180
    NiPoint3 Velocity;                                 // +18C
    NiPointer<NiLight> spLight;                        // +198
    NiPointer<ActorCause> spActorCause;                // +1A0
    BSPointerHandle<TESObjectREFR> hShooter;           // +1A8
    BSPointerHandle<TESObjectREFR> hDesiredTarget;     // +1AC
    BSSoundHandle hSndHandle;                          // +1B0
    BSSoundHandle hSndCountdown;                       // +1B8
    BGSExplosion* pExplosion;                          // +1C0
    MagicItem* pSpell;                                 // +1C8
    MagicSystem::CastingSource eCastingSource;         // +1D0
    EffectSetting* pAVEffect;                          // +1D8
    NiPointer<QueuedFile> spProjectileDBFiles;         // +1E0
    void* hMuzzleFlashDBHandle;                        // +1E8 (a model database handle in the source)
    NiPointer<NiNode> spMuzzleFlashArt;                // +1F0
    BSMagicShaderParticles* pParticles;                // +1F8
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;            // +200
    NiPointer<NiAVObject> spTargetLimbObj;             // +208
    NiAVObject* pClonePoolKey;                         // +210
    float fPower;                                      // +218
    float fSpeedMult;                                  // +21C
    float fRange;                                      // +220
    float fAge;                                        // +224
    float fDamage;                                     // +228
    float fAlpha;                                      // +22C
    float fExplosionTimer;                             // +230
    float fBlinkTimer;                                 // +234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;    // +238
    TESAmmo* pAmmoSource;                              // +248
    BGSEquipIndex EquipIndex;                          // +250
    float fDistanceMoved;                              // +254
    float fMovementDelta;                              // +258
    float fScale;                                      // +25C
    unsigned __int64 uiFlags;                          // +260
};

class ProjectileBeginUpdateEvent
{
public:
    Projectile* pProjectile; // name is a guess
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
typedef BSPointerHandleManagerInterface<Projectile, HandleManager> ProjectileHandleInterface;
typedef BSPointerHandleSmartPointer<ProjectileHandleInterface> ProjectileSmartPointer;

class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void Add(Projectile* apProjectile);

    BSTArray<ProjectileSmartPointer> UnlimitedA;
    BSTArray<ProjectileSmartPointer> LimitedA;
    BSTArray<ProjectileSmartPointer> PendingA;
    BSSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
};

extern uint32_t DAT_1438cce04;

// The thread's memory-context guard (the name is a guess): files the allocations made in its scope under one context.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};


// src: PC_PDB_2019 0x140fc91f0
void Projectile::Manager::Add(Projectile* apProjectile)
{
    MemoryContextScope kContext(0x6A);
    if (!apProjectile || !(apProjectile->m_uiRefCount & 0x3FF))
        return;

    BSPointerHandle<Projectile> created = ProjectileHandleInterface::CreateHandle(apProjectile);
    BSPointerHandle<Projectile> handle(created);
    if (handle.iHandle == DAT_1438cce04)
        return;

    BSAutoLock<BSSpinLock> lock(ProjectileLock);
    if (static_cast<bool>((apProjectile->uiFlags >> 8) & 1))
    {
        UnlimitedA.Add(handle);
        ProjectileBeginUpdateEvent event = { apProjectile };
        ProjectileCreatedSource.Notify(event);
    }
    else
    {
        PendingA.Add(handle);
    }
}
}   // namespace f4m_140fc91f0

// @f4 0x140fc9740
namespace f4m_140fc9740 {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);       // out of line for this element type
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);   // out of line for this element type

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

    // ConditionalRemove<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>, kept out of line (no spellable name in the map)
    void FUN_140fdb440(const lambda_b505f105c4c5b4c01c8fd5c41f7cca49& aFunctor, bool abRemoveFast);
};

class TESObjectCELL;

// src: PC_PDB_2019 (TESObjectREFR; only what is used here)
class TESObjectREFR
{
public:
    char cPad000[0xb8];
    TESObjectCELL* pParentCell;     // 0xb8
    char cPad0c0[0x110 - 0xc0];
};

// src: PC_PDB_2019 (Projectile; the impacts array and the flags)
class Projectile : public TESObjectREFR
{
public:
    class Manager;

    BSTArray<unsigned char, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    char cPad128[0x260 - 0x128];
    unsigned __int64 uiFlags;                                  // 0x260
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 (BSPointerHandleSmartPointer: the object, kept alive while the handle is valid)
template <class Interface>
class BSPointerHandleSmartPointer;
template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >
{
public:
    Projectile* get() const { return pObject; }

    Projectile* pObject;
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjectilePtr;

// src: PC_PDB_2019 (BSTSingletonSDM<T, Op>: the singleton base; its byte is not read here)
template <class T, class Op>
class BSTSingletonSDM
{
public:
    unsigned char unk00;
};

struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (Projectile::Manager)
class Projectile::Manager : public BSTSingletonSDM<Projectile::Manager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ForceCleanup();

    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> UnlimitedA;  // 0x08
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> LimitedA;    // 0x20
    BSTArray<ProjectilePtr, BSTArrayHeapAllocator> PendingA;    // 0x38
    BSSpinLock ProjectileLock;                                  // 0x50
};

// The closure of the delete-and-remove lambda: captures this.  src: PC_PDB_2019 (<lambda_b505f105c4c5b4c01c8fd5c41f7cca49>)
struct lambda_b505f105c4c5b4c01c8fd5c41f7cca49
{
    Projectile::Manager* pThis;
};

// The closure of the pending-list lambda (no captures): marks projectiles that are gone or finished.
struct ShouldRemovePending
{
    BSContainer::ForEachResult operator()(ProjectilePtr& aspProjectile, bool& abShouldDelete) const
    {
        Projectile* pProjectile = aspProjectile.get();
        abShouldDelete = !pProjectile || !pProjectile->pParentCell
                         || (static_cast<bool>((pProjectile->uiFlags >> 25) & 1)
                             && (pProjectile->ImpactsA.size == 0 || static_cast<bool>((pProjectile->uiFlags >> 22) & 1)));
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140fc9740
void Projectile::Manager::ForceCleanup()
{
    BSAutoLock<BSSpinLock> kLock(ProjectileLock);
    ShouldRemovePending shouldRemove;
    PendingA.ConditionalRemove(shouldRemove, true);
    lambda_b505f105c4c5b4c01c8fd5c41f7cca49 deleteProjectileAndRemove = { this };
    LimitedA.FUN_140fdb440(deleteProjectileAndRemove, false);
    UnlimitedA.FUN_140fdb440(deleteProjectileAndRemove, true);
}
}   // namespace f4m_140fc9740

// @f4 0x140fc99a0
namespace f4m_140fc99a0 {
class TESForm {
public:
  virtual ~TESForm();
  char formData[24];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refCount;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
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
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  TESObjectREFR();
  char referenceData[0xb0];
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator &);
extern void FUN_141b10d00(BSTArrayBase &);
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSTArray() {
    FUN_141b10fd0(allocator);
    FUN_141b10d00(count);
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 DAT_145c08da0;
class __declspec(align(16)) NiTransform {
  float rotation[12], translation[3], scale;

public:
  NiTransform() : scale(1.0f) {}
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
struct BSSoundHandle {
  unsigned soundID;
  unsigned char assumeSuccess, state;
  BSSoundHandle() : soundID(~0u), assumeSuccess(0), state(0) {}
};
class TBO_InstanceData;
class BGSObjectInstance {
  void *object, *instanceData;

public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;
class TESAmmo;
struct BGSEquipIndex {
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
  ~BGSEquipIndex() {}
};
class Projectile : public TESObjectREFR {
  struct ImpactData;
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  Projectile();
  virtual ~Projectile();
};
extern void FUN_141b8fdd0(NiTransform *);
extern void FUN_140fcb6d0(Projectile *);

// src: PC_PDB_2019 0x140fc99a0
Projectile::Projectile()
    : MovementDirection(DAT_145c08da0), Velocity(DAT_145c08da0), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(0), eCastingSource(4),
      pAVEffect(0), hMuzzleFlashDBHandle(0), pParticles(0), eTargetLimb(-1),
      pClonePoolKey(0), fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0),
      fDamage(0), fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0),
      pAmmoSource(0), fDistanceMoved(0), fMovementDelta(0), fScale(1.0f),
      uiFlags(0), bArtRequested(false), bAnimationsLoaded(false) {
  FUN_141b8fdd0(&kFollowOffset);
  FUN_140fcb6d0(this);
}
}   // namespace f4m_140fc99a0

// @f4 0x140fc9bc0
namespace f4m_140fc9bc0 {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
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
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 DAT_145c08da0;
struct __declspec(align(16)) NiTransform {
  char rotationAndTranslation[0x3c];
  float scale;
  NiTransform() : scale(1.0f) {}
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct ImpactArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ImpactArray() {
    FUN_141b10fd0(&allocator);
    FUN_141b10d00(&count);
  }
};
template <class T> struct NiPointer {
  T *pointer;
  NiPointer() : pointer(0) {}
};
struct BSSoundHandle {
  unsigned id;
  unsigned short state;
  BSSoundHandle() : id(~0u), state(0) {}
};
class MagicItem;
class ProjectileLaunchData {
public:
  char trajectory[0x68];
  MagicItem *spell;
  int castingSource;
};
struct WeaponInstance;
extern void FUN_1402f7b50(WeaponInstance *, void *, void *);
struct WeaponInstance {
  void *object;
  void *data;
  WeaponInstance() { FUN_1402f7b50(this, 0, 0); }
};
class Projectile;
extern void FUN_140fd33f0(Projectile *, const ProjectileLaunchData &);
extern void SetDwordBitAt10Mask8(unsigned *, bool);

class Projectile : public TESObjectREFR {
public:
  Projectile(const ProjectileLaunchData &arData);
  virtual ~Projectile();
  ImpactArray ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<void> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<void> spLight, spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  void *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  void *pAVEffect;
  NiPointer<void> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<void> spMuzzleFlashArt;
  void *pParticles;
  int eTargetLimb;
  void *spTargetLimbObj, *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  WeaponInstance WeaponSource;
  void *pAmmoSource;
  struct BGSEquipIndex {
    unsigned index;
    BGSEquipIndex(unsigned i = ~0u) : index(i) {}
  };
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;
};

// src: PC_PDB_2019 0x140fc9bc0
Projectile::Projectile(const ProjectileLaunchData &arData)
    : spCollisionObject(), spDroppedRefr(), MovementDirection(DAT_145c08da0),
      Velocity(DAT_145c08da0), spLight(), spActorCause(), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(arData.spell),
      eCastingSource(arData.castingSource), pAVEffect(0),
      spProjectileDBFiles(), hMuzzleFlashDBHandle(0), spMuzzleFlashArt(),
      pParticles(0), eTargetLimb(-1), spTargetLimbObj(0), pClonePoolKey(0),
      fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0), fDamage(0),
      fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0), pAmmoSource(0) {
  fDistanceMoved = 0;
  fMovementDelta = 0;
  fScale = 1.0f;
  uiFlags = 0;
  bArtRequested = bAnimationsLoaded = false;
  FUN_140fd33f0(this, arData);
  SetDwordBitAt10Mask8(reinterpret_cast<unsigned *>(this), false);
}
}   // namespace f4m_140fc9bc0
