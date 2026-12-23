// src/f4staging/f4blk_1401e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1401ee010
namespace f4m_1401ee010 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401ee010(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401ee010

// @f4 0x1401ee060
namespace f4m_1401ee060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401ee060(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1401ee060

// @f4 0x1401ee0d0
namespace f4m_1401ee0d0 {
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

int FUN_1401ee0d0(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_1401ee0d0

// @f4 0x1401ee130
namespace f4m_1401ee130 {
// FUN_1401ee130: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1401ee130;

class Checker_1401ee130 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1401ee130* a_item);  // 20
};

struct Callback_1401ee130 {
    bool*              result;   // 00
    Checker_1401ee130* checker;  // 08

    uint32_t FUN_1401ee130(void* a_key, Item_1401ee130* a_item);
};

uint32_t Callback_1401ee130::FUN_1401ee130(void* a_key, Item_1401ee130* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1401ee130

// @f4 0x1401ee670
namespace f4m_1401ee670 {
class TESObjectREFR;

class Workshop
{
public:
    enum StartWorkshopStatus : uint8_t
    {
        kNone = 0,
        kStarted = 1,
        kAlreadyOwned = 2,
        kBlocked = 3
    };

    static TESObjectREFR* FindNearbyWorkshop(StartWorkshopStatus& arStatus);
};

extern TESObjectREFR* DAT_145aa4388;
extern uint8_t DAT_1458df5e5;

extern "C" TESObjectREFR* FUN_1401f5610(const TESObjectREFR& object);
extern "C" bool FUN_14040c6d0(const TESObjectREFR* object);
extern "C" bool FUN_140ea3ba0();

// src: PC_PDB_2019 0x1401ee670
TESObjectREFR* Workshop::FindNearbyWorkshop(StartWorkshopStatus& arStatus)
{
    arStatus = kStarted;
    TESObjectREFR* workshop = FUN_1401f5610(*DAT_145aa4388);
    if (workshop) {
        if (DAT_1458df5e5 != 0) {
            arStatus = kAlreadyOwned;
        } else if (FUN_14040c6d0(workshop) && !FUN_140ea3ba0()) {
            arStatus = kBlocked;
        } else {
            arStatus = kNone;
        }
    }
    return workshop;
}
}   // namespace f4m_1401ee670

// @f4 0x1401ee6f0
namespace f4m_1401ee6f0 {
extern uint64_t DAT_145aa4388;
extern uint8_t DAT_1458df5e5;
extern uint8_t DAT_1458df5eb;
extern uint8_t DAT_1458df5ec;

void* FUN_1401ee670();
void FUN_1401f8830(void* buffer, uint64_t value);
void FUN_14020a3a0(void* object);

struct Header_1401ee6f0
{
    uint8_t flag;
};

void* FUN_1401ee6f0(Header_1401ee6f0* header)
{
    void* object = FUN_1401ee670();
    if (object != 0 && header->flag == 0)
    {
        uint8_t buffer[0x30];
        FUN_1401f8830(buffer, DAT_145aa4388);
        if (DAT_1458df5e5 == 0)
        {
            FUN_14020a3a0(object);
        }
        else
        {
            DAT_1458df5eb = 1;
            DAT_1458df5ec = 1;
        }
        return object;
    }
    return object;
}
}   // namespace f4m_1401ee6f0

// @f4 0x1401ee7d0
namespace f4m_1401ee7d0 {
extern "C" void* FUN_14006b1f0(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[832];
    uint64_t m_uField0x340;  // 0x340
};

// src: reasoned name
int FUN_1401ee7d0(Self* self)
{
    Object* object = (Object*)FUN_14006b1f0(self);
    return (int)self->m_kField58.Method(object->m_uField0x340);
}
}   // namespace f4m_1401ee7d0

// @f4 0x1401ee810
namespace f4m_1401ee810 {
extern "C" void* FUN_14006b1f0(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[856];
    uint64_t m_uField0x358;  // 0x358
};

// src: reasoned name
int FUN_1401ee810(Self* self)
{
    Object* object = (Object*)FUN_14006b1f0(self);
    return (int)self->m_kField58.Method(object->m_uField0x358);
}
}   // namespace f4m_1401ee810

// @f4 0x1401ee850
namespace f4m_1401ee850 {
extern "C" void* FUN_14006b1f0(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[864];
    uint64_t m_uField0x360;  // 0x360
};

// src: reasoned name
int FUN_1401ee850(Self* self)
{
    Object* object = (Object*)FUN_14006b1f0(self);
    return (int)self->m_kField58.Method(object->m_uField0x360);
}
}   // namespace f4m_1401ee850

// @f4 0x1401ee890
namespace f4m_1401ee890 {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* FUN_14006b1f0(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x18];
    float (*m_pfn18)(void* aSelf, void* aArg);  // 0x18
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x370];
    void* m_p370;  // 0x370
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int FUN_1401ee890(Self* self)
{
    Object* obj = (Object*)FUN_14006b1f0(self);
    float value = self->m_inner.m_pVtbl->m_pfn18(&self->m_inner, obj->m_p370);
    return (int)value;
}
}   // namespace f4m_1401ee890

// @f4 0x1401ee8d0
namespace f4m_1401ee8d0 {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* FUN_14006b1f0(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x08];
    float (*m_pfn8)(void* aSelf, void* aArg);  // 0x08
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x368];
    void* m_p368;  // 0x368
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int FUN_1401ee8d0(Self* self)
{
    Object* obj = (Object*)FUN_14006b1f0(self);
    float value = self->m_inner.m_pVtbl->m_pfn8(&self->m_inner, obj->m_p368);
    return (int)value;
}
}   // namespace f4m_1401ee8d0

// @f4 0x1401ee910
namespace f4m_1401ee910 {
class ValueSource {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual float GetValue(void* context);
};

extern void* DAT_1459dc670;

struct ValueHolder {
    int32_t FUN_1401ee910();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Reads the value for the current context as an integer.
int32_t ValueHolder::FUN_1401ee910() {
    void* context = DAT_1459dc670;
    if (context) {
        return static_cast<int32_t>(source.GetValue(context));
    }
    return 0;
}
}   // namespace f4m_1401ee910

// @f4 0x1401ee950
namespace f4m_1401ee950 {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* DAT_1459dc6e0;

int FUN_1401ee950(Object* object)
{
    void* callbackData = DAT_1459dc6e0;
    if (callbackData != NULL)
    {
        return (int)object->unknown058.unknown008(callbackData);
    }
    return 0;
}
}   // namespace f4m_1401ee950

// @f4 0x1401ee990
namespace f4m_1401ee990 {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* DAT_1459dc750;

int FUN_1401ee990(Object* object)
{
    void* callbackData = DAT_1459dc750;
    if (callbackData != NULL)
    {
        return (int)object->unknown058.unknown008(callbackData);
    }
    return 0;
}
}   // namespace f4m_1401ee990

// @f4 0x1401ee9d0
namespace f4m_1401ee9d0 {
extern void* DAT_1459dc750;
extern void* DAT_1459dc6e0;

class Source_1401ee9d0
{
public:
    virtual void Dummy0();
    virtual float GetValue(void* key);
};

class Owner_1401ee9d0
{
public:
    int FUN_1401ee9d0();

    char pad[0x58];
    Source_1401ee9d0 source;    // 0x58
};

int Owner_1401ee9d0::FUN_1401ee9d0()
{
    int b = 0;
    int a = b;
    if (DAT_1459dc750)
        a = (int)source.GetValue(DAT_1459dc750);
    if (DAT_1459dc6e0)
        b = (int)source.GetValue(DAT_1459dc6e0);
    return a - b;
}
}   // namespace f4m_1401ee9d0

// @f4 0x1401eea40
namespace f4m_1401eea40 {
struct ActorValueInfo;

extern ActorValueInfo* DAT_1459dc750;
extern ActorValueInfo* DAT_1459dc6e0;

// src: modding community (ActorValueOwner)
struct ActorValueOwner
{
    virtual void  unk00();
    virtual float GetValue(ActorValueInfo* info); // slot 1
};

struct Actor_1401eea40
{
    int32_t FUN_1401eea40();

    uint8_t         unk00[0x58];
    ActorValueOwner values; // 0x58
};

// Returns the difference between two of the actor's values, each truncated to a whole number.
int32_t Actor_1401eea40::FUN_1401eea40()
{
    int32_t second = 0;
    int32_t first = 0;
    if (DAT_1459dc750)
    {
        first = static_cast<int32_t>(values.GetValue(DAT_1459dc750));
    }
    if (DAT_1459dc6e0)
    {
        second = static_cast<int32_t>(values.GetValue(DAT_1459dc6e0));
    }
    return first - second;
}
}   // namespace f4m_1401eea40

// @f4 0x1401eeb10
namespace f4m_1401eeb10 {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class ValueOwner {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* DAT_1458e04b8;

int FUN_1401eeb10(ValueOwner* self)
{
    ValueContext* context = DAT_1458e04b8;
    float value = context ? self->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace f4m_1401eeb10

// @f4 0x1401eeb70
namespace f4m_1401eeb70 {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class ValueOwner {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* DAT_1458e04f0;

int FUN_1401eeb70(ValueOwner* self)
{
    ValueContext* context = DAT_1458e04f0;
    float value = context ? self->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace f4m_1401eeb70

// @f4 0x1401eebd0
namespace f4m_1401eebd0 {
extern void* DAT_1458e0528;

class ValueSource {
public:
    virtual void v00();
    virtual float GetValue(void* context);
};

struct ValueOwner {
    int32_t FUN_1401eebd0();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Returns -1 when the current value is positive, else 0.
int32_t ValueOwner::FUN_1401eebd0() {
    void* context = DAT_1458e0528;
    float value = context ? source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace f4m_1401eebd0

// @f4 0x1401eec30
namespace f4m_1401eec30 {
bool FUN_1402101a0();

// 0 on success, -1 on failure.
int FUN_1401eec30()
{
    return FUN_1402101a0() ? 0 : -1;
}
}   // namespace f4m_1401eec30

// @f4 0x1401eec50
namespace f4m_1401eec50 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
};

struct KeywordQuery
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    KeywordQuery keywordQuery;
};

extern Form* DAT_1458df678;
bool FUN_140da75a0(Actor* actor);

inline Actor* AsActor(Form* reference)
{
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

inline bool HasExcludedKeyword(Form* reference)
{
    Actor* actor = AsActor(reference);
    if (actor && FUN_140da75a0(actor))
    {
        Form* keyword = DAT_1458df678;
        if (!keyword || keyword->formType != 4)
            keyword = 0;
        return actor->keywordQuery.HasKeyword(keyword, false);
    }
    return false;
}

Actor* FUN_1401eec50(Form* reference)
{
    if (reference)
    {
        Actor* actor = AsActor(reference);
        if (actor && FUN_140da75a0(actor) && !HasExcludedKeyword(reference))
            return actor;
    }
    return 0;
}
}   // namespace f4m_1401eec50

// @f4 0x1401eecf0
namespace f4m_1401eecf0 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
};

struct KeywordQuery
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    KeywordQuery keywordQuery;
};

extern Form* DAT_1458df678;
bool FUN_140da75a0(Actor* actor);

bool FUN_1401eecf0(Form* reference)
{
    if (reference)
    {
        Actor* actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor && FUN_140da75a0(actor))
        {
            Form* keyword = DAT_1458df678;
            if (!keyword || keyword->formType != 4)
                keyword = 0;
            if (actor->keywordQuery.HasKeyword(keyword, false))
                return true;
        }
    }
    return false;
}
}   // namespace f4m_1401eecf0

// @f4 0x1401eed60
namespace f4m_1401eed60 {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
};

class Actor;
class ActorValueInfo;
class BGSKeyword;
class TESObjectREFR;

class ActorValue {
public:
  char earlierInfos[0xd8];
  ActorValueInfo *pHealth;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
  void Release() throw() { DeleteThis(); }
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &arEventName);
  bool NotifyAnimationGraph(const BSFixedString &arEventName) throw() { return NotifyAnimationGraphImpl(arEventName); }
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
  float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class TESForm {
public:
  void **methods;
  void *pSourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  void SetDestroyed(bool abVal) throw();
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
class TESObjectREFR : public TESForm {
public:
  RefCountBase handleRef;
  char eventSinks[0x18];
  IAnimationGraphManagerHolder animGraphHolder;
  char keywordBase[8];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
};

enum ACTOR_LIFE_STATE { kAlive, kDying, kDead, kUnconscious, kReanimate, kRecycle, kRestrained, kEssentialDown };
struct ActorState {
  void *movementStateVtable;
  unsigned int moveMode : 14;
  unsigned int flyState : 3;
  ACTOR_LIFE_STATE lifeState : 4;
  unsigned int knockState : 4;
  unsigned int otherStates : 7;
  ACTOR_LIFE_STATE GetLifeState() const { return lifeState; }
  void SetLifeStateBits(ACTOR_LIFE_STATE aeState) { lifeState = aeState; }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x20];
  ActorState actorState;

  bool IsImmobile() const throw();
  void SetEssentialDown(bool abValue) throw();
  void SetUnconscious(bool abFlag) throw();
  void UpdateAfterRevive() throw() {
    typedef void (*Fn)(Actor *);
    reinterpret_cast<Fn>(methods[256])(this);
  }
};

class BGSDestructibleObjectForm {
public:
  static void ClearDestruction(TESObjectREFR *apRef) throw();
};
namespace PowerUtils {
bool ItemCanBePowered(const TESObjectREFR &arRefr) throw();
void SetInitialState(TESObjectREFR &arRefr) throw();
}

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *apObject) throw() : ptr(apObject) {
    if (ptr)
      _InterlockedIncrement(&ptr->handleRef.refs);
  }
  ~NiPointer() throw() {
    if (ptr) {
      RefCountBase *base = &ptr->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->Release();
    }
  }
};

template <class E> class BSTEventSource {
public:
  void Notify(const E &arEvent) throw();
};

extern BGSKeyword *DAT_1458dff40;

namespace Workshop {
struct ItemRepairedEvent {
  NiPointer<TESObjectREFR> workshop, item;
  ItemRepairedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apItem) : workshop(apWorkshop), item(apItem) {}
};
template <class E> BSTEventSource<E> &QSource() throw();
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();
bool IsPowered(TESObjectREFR &arRefr) throw();
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) throw();
void QueueResourceRecalculation(TESObjectREFR &arWorkshop) throw();

static inline bool IsLifeState(ACTOR_LIFE_STATE aeState, ACTOR_LIFE_STATE aeTarget) { return aeState == aeTarget; }

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

// src: PC_PDB_2019 0x1401eed60
void Repair(TESObjectREFR &arRepairRef) {
  BGSDestructibleObjectForm::ClearDestruction(&arRepairRef);
  arRepairRef.SetDestroyed(false);
  Actor *pActor = AsActor(&arRepairRef);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arRepairRef)) {
    const Actor *pTurret = IsTurret(&arRepairRef);
    if (pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f)) {
      if (IsLifeState(pActor->actorState.GetLifeState(), kUnconscious))
        pActor->actorState.SetLifeStateBits(kEssentialDown);
      pActor->SetEssentialDown(false);
      pActor->UpdateAfterRevive();
      if (PowerUtils::ItemCanBePowered(*pActor)) {
        bool bPowered = IsPowered(*pActor);
        if (bPowered)
          pActor->actorState.SetLifeStateBits(kUnconscious);
        pActor->SetUnconscious(!bPowered);
      }
      HandleTurretLifeStateChange(*pActor);
    }
  }
  TESObjectREFR *pWorkshop = arRepairRef.pExtraList->GetLinkedRef(DAT_1458dff40, true);
  if (pWorkshop)
    QSource<ItemRepairedEvent>().Notify(ItemRepairedEvent(pWorkshop, &arRepairRef));
  BSFixedString resetEvent("Reset");
  arRepairRef.animGraphHolder.NotifyAnimationGraph(resetEvent);
  PowerUtils::SetInitialState(arRepairRef);
  if (pWorkshop && !((arRepairRef.formFlags >> 24) & 1))
    QueueResourceRecalculation(*pWorkshop);
}
} // namespace Workshop
}   // namespace f4m_1401eed60

// @f4 0x1401eef60
namespace f4m_1401eef60 {
// Clear while the work is still pending.
extern bool DAT_1458df5e5;
void FUN_14020e390();

void FUN_1401eef60()
{
    if (!DAT_1458df5e5)
    {
        FUN_14020e390();
    }
}
}   // namespace f4m_1401eef60
