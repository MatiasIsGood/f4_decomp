// src/f4staging/f4blk_140c80000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140c85af0
namespace f4m_140c85af0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    void operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
};
class MemoryManager;
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char*, unsigned*);
class ExtraDataList;
extern void FUN_140080790(ExtraDataList*);
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            FUN_140080790(this);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Storage> class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};
class TESObjectREFR;
class Actor;
class TESWorldSpace;
class TESObjectCELL;
class TESForm;
class TESBoundObject;
class AIProcess;
class BGSDynamicPersistenceManager;
class MagicTarget;
class EffectSetting;
class ActiveEffect;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern unsigned DAT_1438cce04;
struct FormMethods {
    void* formMethods[46];
    bool (*IsBoundObject)(const TESForm*);
    void* referenceMethods[124];
    void (*MoveHavok)(TESObjectREFR*, bool);
};
class TESForm {
public:
    virtual ~TESForm();
    FormMethods* Methods() const { return *reinterpret_cast<FormMethods* const*>(this); }
    void* sourceFiles;
    unsigned flags, formID;
    unsigned short changeFlags;
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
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
    TESObjectCELL* pParentCell;
    ObjectRefHandle* FUN_140411410(ObjectRefHandle* result);
};
class Actor : public TESObjectREFR {
public:
    unsigned char actorData[0x240];
    AIProcess* pCurrentProcess;
};
class EffectSetting {
public:
    unsigned char effectData[0x78];
    TESBoundObject* associatedItem;
};
class ActiveEffect {
public:
    unsigned char effectData[0x58];
    MagicTarget* target;
    unsigned char runtimeData[0x38];
};
struct NEW_REFR_DATA {
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    void* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    void* instanceFilter;
    void* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};

class TESDataHandler { public: ObjectRefHandle FUN_1401140b0(NEW_REFR_DATA&); };
extern TESDataHandler* DAT_1458cf080;
extern BGSDynamicPersistenceManager* DAT_1458d0888;
extern ActorHandle* FUN_1400229c0(ActorHandle* result, Actor*);
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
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
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class SummonCreatureEffect : public ActiveEffect {
public:
    NiPoint3 AppearLocation, AppearRotation;
    ActorHandle hSummonedCreature;
    void* spSummonVisual;
    bool bPlacement, bSummonStarted, bSummonVisualPlaced;
    void DoSummon();
};
extern class Actor * FUN_140c6cc60(MagicTarget *self);
extern class EffectSetting * FUN_140c4eb80(ActiveEffect const *self);
extern class TESWorldSpace * FUN_14040f290(TESObjectREFR const *self);
extern void FUN_14040c060(TESObjectREFR *self, class NiPoint3 const & arPoint);
extern bool FUN_140d8c020(Actor *self, bool & abDeleteMeOut, bool abImmediate, bool abNeedToAdd);
extern bool FUN_14018bf80(BGSDynamicPersistenceManager *self, class TESObjectREFR * apRef, class TESForm * apOwner);
extern int FUN_14065cb60(int aeSoundLevel, float afSoundLevelMult);
extern void FUN_140e37ec0(AIProcess *self, class Actor * __formal, class NiPoint3 const & arLocation, int aiSoundLevel, class TESObjectREFR * apRef);
extern void FUN_140d241c0(void * ahRef);
extern void FUN_1403f3cf0(TESObjectREFR *self, bool abDeleted);
// src: PC_PDB_2019 0x140c85af0
void SummonCreatureEffect::DoSummon() {
    if (!target) return;
    Actor* owner = FUN_140c6cc60(target);
    if (!owner || bSummonStarted) return;
    TESBoundObject* creature = FUN_140c4eb80(this)->associatedItem;
    if (!creature || !creature->Methods()->IsBoundObject(creature)) return;
    TESObjectCELL* cell = owner->pParentCell;
    NiPointer<TESObjectREFR> spcreatureref;
    TESWorldSpace* world = FUN_14040f290(owner);
    NEW_REFR_DATA refData;
    refData.location = AppearLocation;
    refData.direction = AppearRotation;
    refData.object = creature;
    refData.interior = cell;
    refData.world = world;
    refData.reference = 0;
    refData.addPrimitive = 0;
    refData.additionalData = 0;
    refData.extra.ptr = 0;
    refData.instanceFilter = 0;
    refData.modExtra = 0;
    refData.maxLevel = 0;
    refData.forcePersist = false;
    refData.clearStillLoadingFlag = true;
    refData.initializeScripts = true;
    refData.initiallyDisabled = false;
    ObjectRefHandle hcreatureRef = DAT_1458cf080->FUN_1401140b0(refData);
    RefManager::GetSmartPointer(hcreatureRef, spcreatureref);
    TESObjectREFR* ref = spcreatureref.ptr;
    if (ref) {
        Actor* actor = ref->formType == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            ActorHandle handle;
            if (!(actor->refCount & 0x3ff)) handle.value = DAT_1438cce04;
            else FUN_1400229c0(&handle, actor);
            hSummonedCreature = handle;
            FUN_14040c060(actor, AppearLocation);
            actor->Methods()->MoveHavok(actor, false);
            bool bdeleteCreature;
            FUN_140d8c020(actor, bdeleteCreature, false, false);
            FUN_14018bf80(DAT_1458d0888, actor, owner);
            if (AIProcess* process = owner->pCurrentProcess)
                FUN_140e37ec0(process, owner, AppearLocation, FUN_14065cb60(0, 1.0f), actor);
            if (bdeleteCreature) {
                ObjectRefHandle handle;
                FUN_140d241c0(actor->FUN_140411410(&handle));
            } else {
                bPlacement = true;
                bSummonStarted = false;
            }
        } else {
            FUN_1403f3cf0(ref, true);
        }
    }
}
}   // namespace f4m_140c85af0

// @f4 0x140c85dd0
namespace f4m_140c85dd0 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator*(float fScalar) const { return NiPoint3(x * fScalar, y * fScalar, z * fScalar); }

    float x, y, z;
};

class TESForm
{
public:
    virtual void FormSlot0();
    virtual void FormSlot1();
    virtual void FormSlot2();
    virtual void FormSlot3();
    virtual void FormSlot4();
    virtual void FormSlot5();
    virtual void FormSlot6();
    virtual void FormSlot7();
    virtual void FormSlot8();
    virtual void FormSlot9();
    virtual void FormSlot10();
    virtual void FormSlot11();
    virtual void FormSlot12();
    virtual void FormSlot13();
    virtual void FormSlot14();
    virtual void FormSlot15();
    virtual void FormSlot16();
    virtual void FormSlot17();
    virtual void FormSlot18();
    virtual void FormSlot19();
    virtual void FormSlot20();
    virtual void FormSlot21();
    virtual void FormSlot22();
    virtual void FormSlot23();
    virtual void FormSlot24();
    virtual void FormSlot25();
    virtual void FormSlot26();
    virtual void FormSlot27();
    virtual void FormSlot28();
    virtual void FormSlot29();
    virtual void FormSlot30();
    virtual void FormSlot31();
    virtual void FormSlot32();
    virtual void FormSlot33();
    virtual void FormSlot34();
    virtual void FormSlot35();
    virtual void FormSlot36();
    virtual void FormSlot37();
    virtual void FormSlot38();
    virtual void FormSlot39();
    virtual void FormSlot40();
    virtual void FormSlot41();
    virtual void FormSlot42();
    virtual void FormSlot43();
    virtual void FormSlot44();
    virtual void FormSlot45();
    virtual bool IsBoundObject() const;      // slot 46
};

class TESBoundObject : public TESForm
{
public:
    float GetBoundXYSize() const;
};

class EffectSetting
{
public:
    struct EffectSettingData
    {
        unsigned int iFlags;        // 0x00
        float fBaseCost;            // 0x04
        TESForm* pAssociatedForm;   // 0x08
    };

    char pad00[0x70];
    EffectSettingData data;         // 0x70
};

class Actor
{
public:
    virtual void ActorSlot0();
    virtual void ActorSlot1();
    virtual void ActorSlot2();
    virtual void ActorSlot3();
    virtual void ActorSlot4();
    virtual void ActorSlot5();
    virtual void ActorSlot6();
    virtual void ActorSlot7();
    virtual void ActorSlot8();
    virtual void ActorSlot9();
    virtual void ActorSlot10();
    virtual void ActorSlot11();
    virtual void ActorSlot12();
    virtual void ActorSlot13();
    virtual void ActorSlot14();
    virtual void ActorSlot15();
    virtual void ActorSlot16();
    virtual void ActorSlot17();
    virtual void ActorSlot18();
    virtual void ActorSlot19();
    virtual void ActorSlot20();
    virtual void ActorSlot21();
    virtual void ActorSlot22();
    virtual void ActorSlot23();
    virtual void ActorSlot24();
    virtual void ActorSlot25();
    virtual void ActorSlot26();
    virtual void ActorSlot27();
    virtual void ActorSlot28();
    virtual void ActorSlot29();
    virtual void ActorSlot30();
    virtual void ActorSlot31();
    virtual void ActorSlot32();
    virtual void ActorSlot33();
    virtual void ActorSlot34();
    virtual void ActorSlot35();
    virtual void ActorSlot36();
    virtual void ActorSlot37();
    virtual void ActorSlot38();
    virtual void ActorSlot39();
    virtual void ActorSlot40();
    virtual void ActorSlot41();
    virtual void ActorSlot42();
    virtual void ActorSlot43();
    virtual void ActorSlot44();
    virtual void ActorSlot45();
    virtual void ActorSlot46();
    virtual void ActorSlot47();
    virtual void ActorSlot48();
    virtual void ActorSlot49();
    virtual void ActorSlot50();
    virtual void ActorSlot51();
    virtual void ActorSlot52();
    virtual void ActorSlot53();
    virtual void ActorSlot54();
    virtual void ActorSlot55();
    virtual void ActorSlot56();
    virtual void ActorSlot57();
    virtual void ActorSlot58();
    virtual void ActorSlot59();
    virtual void ActorSlot60();
    virtual void ActorSlot61();
    virtual void ActorSlot62();
    virtual void ActorSlot63();
    virtual void ActorSlot64();
    virtual void ActorSlot65();
    virtual void ActorSlot66();
    virtual void ActorSlot67();
    virtual void ActorSlot68();
    virtual void ActorSlot69();
    virtual void ActorSlot70();
    virtual void ActorSlot71();
    virtual void ActorSlot72();
    virtual void ActorSlot73();
    virtual void ActorSlot74();
    virtual void ActorSlot75();
    virtual void ActorSlot76();
    virtual void ActorSlot77();
    virtual void ActorSlot78();
    virtual void ActorSlot79();
    virtual void ActorSlot80();
    virtual void ActorSlot81();
    virtual void ActorSlot82();
    virtual void ActorSlot83();
    virtual void ActorSlot84();
    virtual void ActorSlot85();
    virtual void ActorSlot86();
    virtual void ActorSlot87();
    virtual void ActorSlot88();
    virtual void ActorSlot89();
    virtual void ActorSlot90();
    virtual void ActorSlot91();
    virtual void ActorSlot92();
    virtual void ActorSlot93();
    virtual void ActorSlot94();
    virtual void ActorSlot95();
    virtual void ActorSlot96();
    virtual void ActorSlot97();
    virtual void ActorSlot98();
    virtual void ActorSlot99();
    virtual void ActorSlot100();
    virtual void ActorSlot101();
    virtual void ActorSlot102();
    virtual void ActorSlot103();
    virtual void ActorSlot104();
    virtual void ActorSlot105();
    virtual void ActorSlot106();
    virtual void ActorSlot107();
    virtual void ActorSlot108();
    virtual void ActorSlot109();
    virtual void ActorSlot110();
    virtual void ActorSlot111();
    virtual void ActorSlot112();
    virtual void ActorSlot113();
    virtual void ActorSlot114();
    virtual void ActorSlot115();
    virtual void ActorSlot116();
    virtual void ActorSlot117();
    virtual void ActorSlot118();
    virtual void ActorSlot119();
    virtual void ActorSlot120();
    virtual void ActorSlot121();
    virtual void ActorSlot122();
    virtual void ActorSlot123();
    virtual void ActorSlot124();
    virtual void ActorSlot125();
    virtual void ActorSlot126();
    virtual void ActorSlot127();
    virtual void ActorSlot128();
    virtual void ActorSlot129();
    virtual void ActorSlot130();
    virtual void ActorSlot131();
    virtual void ActorSlot132();
    virtual void ActorSlot133();
    virtual void ActorSlot134();
    virtual void ActorSlot135();
    virtual void ActorSlot136();
    virtual void ActorSlot137();
    virtual void ActorSlot138();
    virtual void ActorSlot139();
    virtual void ActorSlot140();
    virtual void ActorSlot141();
    virtual void ActorSlot142();
    virtual void ActorSlot143();
    virtual void ActorSlot144();
    virtual void ActorSlot145();
    virtual void ActorSlot146();
    virtual void ActorSlot147();
    virtual void ActorSlot148();
    virtual void ActorSlot149();
    virtual void ActorSlot150();
    virtual void ActorSlot151();
    virtual void ActorSlot152();
    virtual void ActorSlot153();
    virtual void ActorSlot154();
    virtual void ActorSlot155();
    virtual void ActorSlot156();
    virtual void ActorSlot157();
    virtual void ActorSlot158();
    virtual void ActorSlot159();
    virtual void ActorSlot160();
    virtual void ActorSlot161();
    virtual void ActorSlot162();
    virtual void ActorSlot163();
    virtual void ActorSlot164();
    virtual void ActorSlot165();
    virtual void ActorSlot166();
    virtual void ActorSlot167();
    virtual void ActorSlot168();
    virtual void ActorSlot169();
    virtual void ActorSlot170();
    virtual void ActorSlot171();
    virtual void ActorSlot172();
    virtual void ActorSlot173();
    virtual void ActorSlot174();
    virtual void ActorSlot175();
    virtual void ActorSlot176();
    virtual void ActorSlot177();
    virtual void ActorSlot178();
    virtual void ActorSlot179();
    virtual void ActorSlot180();
    virtual void ActorSlot181();
    virtual void ActorSlot182();
    virtual void ActorSlot183();
    virtual void ActorSlot184();
    virtual void ActorSlot185();
    virtual void ActorSlot186();
    virtual void ActorSlot187();
    virtual void ActorSlot188();
    virtual void ActorSlot189();
    virtual void ActorSlot190();
    virtual void ActorSlot191();
    virtual void ActorSlot192();
    virtual void ActorSlot193();
    virtual void ActorSlot194();
    virtual void ActorSlot195();
    virtual void ActorSlot196();
    virtual void ActorSlot197();
    virtual void ActorSlot198();
    virtual float GetFacingAngle() const;   // slot 199

    float GetRadius() const;
    unsigned char GetTraversalFlags() const;
};

class BSNavmeshInfo;

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();

    NiPoint3 Location;                      // 0x00
    char pad0c[0x30 - 0x0c];
};

struct BSPathingAvoidNode
{
    enum AVOID_NODE_TYPE { SPHERE = 0 };

    BSPathingAvoidNode(const NiPoint3& arCenter, float afRadius, float afCost)
        : Point1(arCenter), fRadius(afRadius), fCost(afCost), eType(SPHERE) {}
    BSPathingAvoidNode(const BSPathingAvoidNode& arNode)
    {
        Point1 = arNode.Point1;
        Point2 = arNode.Point2;
        fRadius = arNode.fRadius;
        fCost = arNode.fCost;
        eType = arNode.eType;
    }

    NiPoint3 Point1;            // 0x00
    NiPoint3 Point2;            // 0x0c
    float fRadius;              // 0x18
    float fCost;                // 0x1c
    AVOID_NODE_TYPE eType;      // 0x20
};

// Stand-ins binding the out-of-line BSTArrayHeapAllocator / BSTArrayBase ctors and dtors.
struct BSTArrayHeapAllocatorCtor_FUN_141b10fd0 : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocatorCtor_FUN_141b10fd0() throw();
};

struct BSTArrayHeapAllocator_FUN_141b11250 : BSTArrayHeapAllocatorCtor_FUN_141b10fd0
{
    ~BSTArrayHeapAllocator_FUN_141b11250();
};

struct BSTArrayBaseCtor_FUN_141b10d00 : BSTArrayBase
{
    BSTArrayBaseCtor_FUN_141b10d00() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : BSTArrayBaseCtor_FUN_141b10d00
{
    ~BSTArrayBase_FUN_141b10fc0();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray() { Clear(); }

    void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    void Add(const T& arItem)
    {
        uint32_t uiCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, uiCapacity, sizeof(T));
        new (static_cast<T*>(data) + uiIndex) T(arItem);
    }
};

template <class T>
class BSTArrayRefCounted : public BSTArray<T>
{
public:
    BSTArrayRefCounted() : m_uiRefCount(0) {}
    ~BSTArrayRefCounted() { this->Clear(); }

    unsigned int m_uiRefCount;  // 0x18
};

class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode>
{
};

class BSPathing
{
public:
    struct CheckLineOfSightFilter
    {
        virtual ~CheckLineOfSightFilter() {}
        virtual bool Filter(const void* apObject) const = 0;
    };

    bool CheckLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation* apEndLocation, CheckLineOfSightFilter* apFilter);
};

struct CheckLineOfSightFilterMisc : public BSPathing::CheckLineOfSightFilter
{
    CheckLineOfSightFilterMisc(bool abLargeObject) : bLargeObject(abLargeObject) {}
    virtual bool Filter(const void* apObject) const;

    bool bLargeObject;          // 0x08
};

class Pathing : public BSPathing
{
public:
    static Pathing* QInstance();

    BSPathingLocation MakePathingLocation(const Actor* apActor);
    bool FindClosestLocationForSphere(BSPathingLocation& arStart, float afSearchRadius, float afSphereRadius, BSPathingLocation& arFoundLocation, BSPathingAvoidNodeArray* apAvoidNodes, unsigned char aeTraversalFlags, bool abCheckLOS) const;
};

extern Pathing* DAT_1458cd038;
inline Pathing* Pathing::QInstance() { return DAT_1458cd038; }

extern float DAT_14372dec8;         // summon search distance (512.0)
extern const float DAT_142c4b1a0;   // 0.5f
extern const float DAT_1438a6a28;   // 80.0f

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
};

class SummonCreatureEffect : public ActiveEffect
{
public:
    bool GetBestSummonLocation(Actor* apOwnerActor, NiPoint3& arReturnLocation);
};

// src: PC_PDB_2019 0x140c85dd0
bool SummonCreatureEffect::GetBestSummonLocation(Actor* apOwnerActor, NiPoint3& arReturnLocation)
{
    bool bfound = false;
    TESForm* pform = QEffectSetting()->data.pAssociatedForm;
    if (pform && pform->IsBoundObject())
    {
        TESBoundObject* pobject = static_cast<TESBoundObject*>(pform);
        BSPathingLocation ownerPathingLocation = Pathing::QInstance()->MakePathingLocation(apOwnerActor);
        float fownerRadius = apOwnerActor->GetRadius();
        float fsummonRadius = pobject->GetBoundXYSize();
        float fangle = apOwnerActor->GetFacingAngle();
        float fsin = sinf(fangle);
        float fcos = cosf(fangle);
        NiPoint3 searchLocation = NiPoint3(fsin, fcos, 0.0f) * (DAT_142c4b1a0 * DAT_14372dec8 + (fsummonRadius + fownerRadius)) + ownerPathingLocation.Location;

        BSPathingLocation searchPathingLocation;
        CheckLineOfSightFilterMisc filter(fsummonRadius > DAT_1438a6a28);
        Pathing::QInstance()->CheckLineOfSight(ownerPathingLocation, searchLocation, &searchPathingLocation, &filter);

        BSPathingAvoidNodeArray avoidNodeArray;
        avoidNodeArray.Add(BSPathingAvoidNode(ownerPathingLocation.Location, fsummonRadius + fownerRadius, 1000.0f));

        float fsearchRadius = fsummonRadius + fownerRadius + DAT_14372dec8;
        BSPathingLocation foundLocation;
        if (Pathing::QInstance()->FindClosestLocationForSphere(searchPathingLocation, fsearchRadius, fsummonRadius, foundLocation, &avoidNodeArray, apOwnerActor->GetTraversalFlags(), true))
        {
            arReturnLocation = foundLocation.Location;
            bfound = true;
        }
    }
    return bfound;
}
}   // namespace f4m_140c85dd0
