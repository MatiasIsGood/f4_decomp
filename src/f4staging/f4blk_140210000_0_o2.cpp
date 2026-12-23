// src/f4staging/f4blk_140210000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1402100f0
namespace f4m_1402100f0 {
extern "C" uint8_t DAT_1458df5e5;
extern "C" uint32_t DAT_1438cce04;
extern "C" uint32_t DAT_1458df96c;
extern "C" bool FUN_1401f2e00();
extern "C" uint32_t* FUN_140411410(void* self, void* out);
extern "C" bool FUN_14020eaa0(void* self);

extern "C" bool FUN_1402100f0(void* self)
{
    uint32_t tmp;
    if (DAT_1458df5e5 == 0) {
        goto fail;
    }
    if (!FUN_1401f2e00()) {
        goto fail;
    }
    if (DAT_1458df96c == DAT_1438cce04) {
        goto fail;
    }
    {
        uint32_t* p = FUN_140411410(self, &tmp);
        if (*p != DAT_1458df96c) {
            if (!FUN_14020eaa0(self)) {
                goto fail;
            }
        }
    }
    return true;
fail:
    return false;
}
}   // namespace f4m_1402100f0

// @f4 0x140210160
namespace f4m_140210160 {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* pointer, uint32_t value);
};

struct Object
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* DAT_1458e0800;

bool FUN_140210160(Object* object)
{
    void* pointer = DAT_1458e0800;
    if (pointer != NULL && object->unknown050.unknown008(pointer, 0))
        return true;
    return false;
}
}   // namespace f4m_140210160

// @f4 0x1402101a0
namespace f4m_1402101a0 {
// What a rate is asked about. Only pointers to it are passed around and nothing here reads
// through them, so it stays opaque.
struct RateSubject;

// The part of the object that answers for a subject, reached through its own vtable; the slot
// at +0x18 is the one asked for a rate. The three slots above it are not called here (Q5).
struct RateConsumer
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual float rate(RateSubject* subject); // +0x18
};

// The object this runs for, with that part at +0x58.
struct RateOwner
{
    uint8_t gap00[0x58];  // +0x00
    RateConsumer consumer; // +0x58
};

// The shared object the accessor underneath hands back; the subject it currently works for is
// at +0x370, and only that field is read here (Q5).
struct RateService
{
    uint8_t gap00[0x370]; // +0x00
    RateSubject* subject; // +0x370
};

// The shared service, waiting while another thread is still building it.
extern RateService* FUN_14006b1f0();

// The two subjects weighed against the service's own; either can be unset.
extern RateSubject* DAT_1459dc670;
extern RateSubject* DAT_1459dc6a8;

// Whether the service's own subject is at least as good as the difference between the first
// of the two subjects and the second. Without the first subject there is nothing to compare,
// and without a difference - which needs the second subject to be set at all - there is
// nothing to clear, so both cases are satisfied.
bool FUN_1402101a0(RateOwner* owner)
{
    RateService* service = FUN_14006b1f0();
    float own = owner->consumer.rate(service->subject);

    if (DAT_1459dc670 != 0) {
        float difference = owner->consumer.rate(DAT_1459dc670);
        if (DAT_1459dc6a8 != 0) {
            difference -= owner->consumer.rate(DAT_1459dc6a8);
        }

        if (difference > 0.0f) {
            return own >= difference;
        }
    }
    return true;
}
}   // namespace f4m_1402101a0

// @f4 0x140210240
namespace f4m_140210240 {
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
};
class ActorValueInfo : public TESForm {
public:
  char infoData[0x14c];
  unsigned int uFlags;
  bool GetFlag(unsigned int auMask) const { return (uFlags & auMask) != 0; }
  int eAVType;
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {
public:
  BSPointerHandle() {}
};
class TESObjectREFR : public TESForm {
public:
  char refBases[0x38];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
};
class Actor : public TESObjectREFR {
public:
  bool IsImmobile() const throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return first;
  }
  T *end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return last;
  }
};

class TESDataHandler {
public:
  char earlierArrays[0x998];
  BSTArray<ActorValueInfo *> actorValueInfos;
};

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator> &arArray, const T &arValue) throw();

extern BGSKeyword *DAT_1458dff40;
extern TESDataHandler *DAT_1458cf080;
extern BSReadWriteLock DAT_1458e0770;
extern BSTArray<BSPointerHandle<TESObjectREFR> > DAT_1458e0778;
extern float DAT_1458df618;
extern float DAT_1436dc158;

struct TurretLifeStateFunctor {
  TESObjectREFR &rTurret;
  bool &rDestroyed;
};
extern int FUN_1402103f0(TurretLifeStateFunctor *self, ActorValueInfo *apInfo) throw();

namespace Workshop {
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

template <class F> static inline void ForEachResourceValue(F &arFunctor) {
  BSTArray<ActorValueInfo *> &rInfos = DAT_1458cf080->actorValueInfos;
  for (ActorValueInfo **pIter = rInfos.begin(), **pEnd = rInfos.end(); pIter != pEnd; ++pIter) {
    ActorValueInfo *pInfo = *pIter;
    if (pInfo && pInfo->eAVType == 9 && !pInfo->GetFlag(2)) {
      if (!FUN_1402103f0(&arFunctor, pInfo))
        break;
    }
  }
}

// src: PC_PDB_2019 0x140210240
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) {
  Actor *pActor = AsActor(&arTurret);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arTurret)) {
    TESObjectREFR *pWorkshop = arTurret.pExtraList->GetLinkedRef(DAT_1458dff40, true);
    if (pWorkshop) {
      const Actor *pTurret = IsTurret(&arTurret);
      bool destroyed = pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f);
      TurretLifeStateFunctor functor = {arTurret, destroyed};
      ForEachResourceValue(functor);
      DAT_1458e0770.LockForWrite();
      if (!DAT_1458e0778.size)
        DAT_1458df618 = DAT_1436dc158;
      AddUnique(DAT_1458e0778, pWorkshop->GetHandle());
      DAT_1458e0770.UnlockWrite();
    }
  }
}
} // namespace Workshop
}   // namespace f4m_140210240

// @f4 0x140210750
namespace f4m_140210750 {
extern uint32_t DAT_1458dfe5c;
uint32_t* FUN_140411410(void*, void*);

void FUN_140210750(void* a, void* b, void* c)
{
    uint32_t d;
    DAT_1458dfe5c = *FUN_140411410(a, &d);
}
}   // namespace f4m_140210750

// @f4 0x1402107a0
namespace f4m_1402107a0 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" bool FUN_1401f4960(void* self, void* arg);
extern "C" void* DAT_1458dfdc0;
extern "C" void* DAT_145aa4388;

struct RefCounted_1402107a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool FUN_1402107a0()
{
    void* result = nullptr;
    FUN_14000ab60(&DAT_1458dfdc0, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        bool r = FUN_1401f4960(ptr, DAT_145aa4388);
        RefCounted_1402107a0* rc = reinterpret_cast<RefCounted_1402107a0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace f4m_1402107a0

// @f4 0x140210950
namespace f4m_140210950 {
// src: reasoned name unknown; kept as the placeholder.

class ActorValueInfo;

// The actor value interface of an actor.
class ValueOwner140210950 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void SetValue(ActorValueInfo* apInfo, float afValue);
    virtual void V05(); virtual void V06();
    virtual float GetModifier(int aiModifier, ActorValueInfo* apInfo);
    virtual void ModValue(ActorValueInfo* apInfo, float afDelta);
};

struct Actor140210950 {
    uint8_t unk00[0x58];
    ValueOwner140210950 ValueOwner;
};

// Clears one actor value on the actor: removes its damage modifier, then zeroes it. Always continues.
struct ResetValue140210950 {
    Actor140210950* pActor;

    uint32_t FUN_140210950(ActorValueInfo* apInfo);
};

uint32_t ResetValue140210950::FUN_140210950(ActorValueInfo* apInfo)
{
    pActor->ValueOwner.ModValue(apInfo, -pActor->ValueOwner.GetModifier(2, apInfo));
    pActor->ValueOwner.SetValue(apInfo, 0.0f);
    return 1;
}
}   // namespace f4m_140210950

// @f4 0x1402109f0
namespace f4m_1402109f0 {
struct TESBoundObject;
struct BGSKeyword;
struct BGSKeywordForm;
struct InventoryStack;

struct InventoryItem
{
    TESBoundObject* object;
    InventoryStack* stacks;
};

struct KeywordCounts
{
    const BGSKeyword* const* primaryKeyword;
    uint32_t* primaryCount;
    const BGSKeyword* const* secondaryKeyword;
    uint32_t* secondaryCount;
};

struct StackKeywordVisitor
{
    BGSKeywordForm** keywordForm;
    KeywordCounts counts;
};

BGSKeywordForm* FUN_1401414d0(TESBoundObject* object);
uint32_t FUN_140228590(InventoryItem* item, StackKeywordVisitor* visitor);

uint32_t FUN_1402109f0(const KeywordCounts* counts, InventoryItem* item)
{
    BGSKeywordForm* keywordForm = FUN_1401414d0(item->object);
    if (keywordForm)
    {
        StackKeywordVisitor visitor = { &keywordForm, *counts };
        FUN_140228590(item, &visitor);
    }
    return 1;
}
}   // namespace f4m_1402109f0

// @f4 0x140210aa0
namespace f4m_140210aa0 {
struct Matcher_140210aa0
{
    virtual uint64_t unk00();
    virtual bool unk08(void* first, void* second);
};

struct Node_140210aa0
{
    uint64_t unk00;                       
    Matcher_140210aa0 matcher;            
};

struct Source_140210aa0
{
    Node_140210aa0* node;                 
};

struct Value_140210aa0
{
    void* value;                          
};

struct Target_140210aa0
{
    Source_140210aa0* unk00;              
    Value_140210aa0* unk08;               
    uint32_t* unk10;                      
    Value_140210aa0* unk18;               
    uint32_t* unk20;                      
};

struct Context_140210aa0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    void* unk18;                          
    uint32_t amount;                      
};

void* FUN_14008a430(void* key, void* scope);

int FUN_140210aa0(Target_140210aa0* target, Context_140210aa0* context)
{
    uint32_t* destination;
    if (target->unk00->node->matcher.unk08(
            target->unk08->value,
            FUN_14008a430(context->unk18, context)))
        destination = target->unk10;
    else if (target->unk00->node->matcher.unk08(
            target->unk18->value,
            FUN_14008a430(context->unk18, target->unk00->node)))
        destination = target->unk20;
    else
        return 1;

    *destination += context->amount;
    return 1;
}
}   // namespace f4m_140210aa0

// @f4 0x140210b60
namespace f4m_140210b60 {
struct HandleRefObject_140210b60
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count
};

class Component_140210b60
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual float GetValue(uint32_t kind, void* argument);   // 0x38
};

class Reference_140210b60
{
public:
    virtual void Unknown00();

    char pad008[0x18];
    HandleRefObject_140210b60 handleRef;     // 0x20
    char pad030[0x58 - 0x30];
    Component_140210b60 component;           // 0x58
};

struct Visitor_140210b60
{
    float* total;
    void* argument;

    int FUN_140210b60(const uint32_t* handle);
};

struct ReferencePtr_140210b60
{
    Reference_140210b60* pointer;
};

void FUN_14000ab60(const uint32_t* handle, ReferencePtr_140210b60* reference);

int Visitor_140210b60::FUN_140210b60(const uint32_t* handle)
{
    ReferencePtr_140210b60 found;
    found.pointer = 0;
    FUN_14000ab60(handle, &found);
    Reference_140210b60* reference = found.pointer;
    if (reference)
    {
        float value = reference->component.GetValue(2, argument);
        *total += value < 0.0f ? -value : value;
        HandleRefObject_140210b60* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace f4m_140210b60
