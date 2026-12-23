// src/f4staging/f4blk_140fc0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3A.h"

// @f4 0x140fcf690
namespace f4m_140fcf690 {
class HandleManager;
class TESFaction;
class TESObjectCELL;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}
    // src: reasoned name (the same handle seen as a handle of a related class)
    template <class U>
    explicit BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle == arHandle.m_handle.m_handle;
    }
    template <class U>
    bool operator!=(const BSPointerHandle<U, Handle>& arHandle) const
    {
        return m_handle.m_handle != arHandle.m_handle.m_handle;
    }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (the number of references, held in the low 10 bits of the count)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// only IsDead in slot c0 is used here, the others carry their slot numbers)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1(); virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4();
    virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    uint64_t unk100;                        // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (FIGHT_REACTION)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140da3a30
    int GetFactionRank(const TESFaction* apFaction, bool abIsPlayer) const;
    // src: PC_PDB_2019 0x140da2fb0
    FIGHT_REACTION GetFactionFightReaction(Actor* apOther);
    // src: PC_PDB_2019 0x140da2610
    BSPointerHandle<Actor> GetCommandingActor() const;
};

// src: RTTI (Projectile: its TESObjectREFR base is at 0)
// src: PC_PDB_2019 (Projectile: the handle of the shooter at 1a8)
class Projectile : public TESObjectREFR
{
public:
    bool GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction);

    // src: reasoned name (the handle of the reference that fired the projectile, handed out as a copy)
    BSPointerHandle<TESObjectREFR> GetShooterHandle() const { return hShooter; }

    uint64_t unk110;                        // 110
    uint64_t unk118;                        // 118
    uint64_t unk120;                        // 120
    uint64_t unk128;                        // 128
    uint64_t unk130;                        // 130
    uint64_t unk138;                        // 138
    uint64_t unk140;                        // 140
    uint64_t unk148;                        // 148
    uint64_t unk150;                        // 150
    uint64_t unk158;                        // 158
    uint64_t unk160;                        // 160
    uint64_t unk168;                        // 168
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    BSPointerHandle<TESObjectREFR> hShooter;        // 1a8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x1400229c0 (for Actor)
    // Makes a handle for the object, registering it with the handle manager when it has none yet.
    static BSPointerHandle<T> CreateHandle(T* apObject);
    // src: PC_PDB_2019 0x14000ac90
    // Looks the object up by handle. The pointer comes back holding one reference.
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null handle)
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// src: reasoned name (a test switch: above zero, a mine also reacts to the reference that placed it)
extern int DAT_1437279b0;

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return BSPointerHandle<Actor>(DAT_1438cce04);
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: reasoned name (the reaction is neither ally nor friend)
inline bool IsUnfriendly(FIGHT_REACTION aeReaction)
{
    return aeReaction == FIGHT_REACTION_NEUTRAL || aeReaction == FIGHT_REACTION_ENEMY;
}

// src: PC_PDB_2019 0x140fcf690
bool Projectile::GetMineReactsToTarget(Actor* apTarget, Actor* apShooterActor, TESFaction* apOwnerFaction)
{
    // Q14: the test switch is read into a local first; reading the global where it is tested compiles to
    // different code (the read moves after the lookup and the saved registers change).
    int iDebugSetting = DAT_1437279b0;
    bool bReacts = false;
    if (apTarget) {
        // Look the shooter up by its handle; the holder drops the reference at the end of the block.
        // Q14: the handle is handed over as a copy from the getter; passing the member itself compiles to
        // different code.
        BSScopedHandleRef<TESObjectREFR> spshooter(LookupRefByHandle(GetShooterHandle()));
        // The mine reacts to a living target other than its shooter, that is not in the owner's faction and that
        // the shooter is not allied or friendly with.
        // Q14: the reaction is tested through a helper comparing it with neutral and enemy; a plain
        // less-than-ally compare compiles to a signed compare where the game has an unsigned one.
        if ((iDebugSetting > 0 || apTarget != spshooter) && !apTarget->IsDead(false)
            && !(apOwnerFaction && apTarget->GetFactionRank(apOwnerFaction, true) > -1)
            && (!apShooterActor || IsUnfriendly(apShooterActor->GetFactionFightReaction(apTarget))))
            bReacts = true;

        // It does not react to a target commanded by the shooter.
        // Q14: the result is assigned once and returned at the end; returning it from inside the block gives the
        // early exit an epilogue of its own.
        BSPointerHandle<Actor> htargetCommander = apTarget->GetCommandingActor();
        bReacts = bReacts && (htargetCommander == DAT_1438cce04 || htargetCommander != GetActorHandle(apShooterActor));
    }
    return bReacts;
}
}   // namespace f4m_140fcf690

// @f4 0x140fcf860
namespace f4m_140fcf860 {
extern const hkSimdFloat32 DAT_143828670;
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
    m_hitResult = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  virtual void reset() = 0;
  virtual void addHit(const hknpCollisionResult &) = 0;
  virtual bool hasHit() const = 0;
  virtual int getNumHits() const = 0;
  virtual const hknpCollisionResult *getHits() const = 0;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  void addHit(const hknpCollisionResult &);
  bool hasHit() const;
  int getNumHits() const;
  const hknpCollisionResult *getHits() const;
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  __forceinline hknpAllHitsCollector() { reset(); }
  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = DAT_143828670;
  }
};

class CFilter {
public:
  unsigned value;
  CFilter() : value(0) {}
};
class bhkPickData {
public:
  hkVector4f npCastQuery[6];
  hknpCollisionResult npResult;
  hkRefPtr<hkReferencedObject> spCastWorld;
  unsigned __int64 CustomCollideLayers;
  hknpCollisionQueryCollector *pnpCollector;
  unsigned eCollectorType;
  bool IncrementPickTime, AllowFailedPicks, bPickFailed;
  bhkPickData(CFilter filter, const NiPoint3 &origin, const NiPoint3 &dir, float length);
};
class TESObjectCELL;
class bhkWorld;
class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  char referenceState[176];
  TESObjectCELL *parentCell;
  TESObjectCELL *GetParentCell() const { return parentCell; }
};
class Projectile : public TESObjectREFR {
public:
  virtual bool RunTargetPick();
};
extern TESObjectREFR *DAT_145aa4388;
extern const __m128 DAT_142c4a520;
extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *);
extern void FUN_140fd7090(const Projectile *, const bhkWorld &, NiPoint3A &, NiPoint3A &, CFilter &);
extern bool FUN_141d70640(bhkWorld *, bhkPickData &);
extern bool FUN_140fcfaf0(bhkPickData &, Projectile *);
extern void FUN_140fcb600(Projectile *);

// DirectXMath-style 3-component normalize that also returns the length
static __forceinline float UnitizeWithLength(NiPoint3A &arResult, const NiPoint3A &arVector) {
  __m128 v = _mm_load_ps(&arVector.x);
  __m128 vLengthSq = _mm_mul_ps(v, v);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x99);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vLength = _mm_sqrt_ps(vLengthSq);
  __m128 vZeroMask = _mm_setzero_ps();
  vZeroMask = _mm_cmpneq_ps(vZeroMask, vLength);
  vLengthSq = DAT_142c4a520;
  vLengthSq = _mm_cmpneq_ps(vLengthSq, vLength);
  __m128 vResult = _mm_div_ps(v, vLength);
  vResult = _mm_and_ps(vResult, vZeroMask);
  vLength = _mm_and_ps(vLength, vLengthSq);
  vResult = _mm_and_ps(vResult, vLengthSq);
  _mm_store_ps(&arResult.x, vResult);
  return _mm_cvtss_f32(vLength);
}

// src: PC_PDB_2019 0x140fcf860
bool Projectile::RunTargetPick() {
  bool hit = false;
  if (parentCell) {
    bhkWorld *world = FUN_1403b49a0(parentCell);
    if (world) {
      // NiPoint3A is 16-byte aligned; the kit header does not declare it yet
      __declspec(align(16)) NiPoint3A origin, dir;
      CFilter filter;
      FUN_140fd7090(this, *world, origin, dir, filter);
      __declspec(align(16)) NiPoint3A direction;
      float klength = UnitizeWithLength(direction, dir);
      bhkPickData pd(filter, origin, direction, klength);
      hknpAllHitsCollector collector;
      pd.pnpCollector = &collector;
      pd.eCollectorType = 0;
      hit = FUN_141d70640(FUN_1403b49a0(DAT_145aa4388->GetParentCell()), pd);
      if (hit)
        hit = FUN_140fcfaf0(pd, this);
      if (pd.bPickFailed)
        FUN_140fcb600(this);
    }
  }
  return hit;
}
}   // namespace f4m_140fcf860
