// src/f4staging/f4blk_140c40000_7_f5_mbsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include <math.h>
#include <new>
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"

// @f4 0x140c47e50
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_140c47e50 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = nullptr;
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class BSFixedStringCS {
public:
  BSFixedStringCS(const char *text);
  ~BSFixedStringCS();
  const char *data;
};

class BGSKeyword;
// The keyword interface calls slot one with a keyword and a null context.
class KeywordQuery {
public:
  virtual ~KeywordQuery();
  virtual bool HasKeyword(const BGSKeyword *keyword, const void *data) const;
};
class BGSLocation;
namespace Workshop {
struct WorkshopModeEvent;
int GetPowerRating(const TESObjectREFR &);
int GetFoodRating(const TESObjectREFR &);
int GetWaterRating(const TESObjectREFR &);
int GetSafetyRating(const TESObjectREFR &);
int GetBedsRating(const TESObjectREFR &);
int GetHappinessRating(const TESObjectREFR &);
} // namespace Workshop

// The handle expression completes before the smart pointer is initialized.
class WorkshopRef : public NiPointer<TESObjectREFR> {
public:
  explicit WorkshopRef(const ObjectRefHandle &handle) { FUN_14000ac90(handle, *this); }
};

// The workshop array supplies a pair of handle iterators, both null when empty.
class HandleArray : public BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> {
public:
  class const_iterator {
  public:
    const_iterator(const ObjectRefHandle *entry) : entry(entry) {}
    const ObjectRefHandle &operator*() const { return *entry; }
    const_iterator &operator++() {
      ++entry;
      return *this;
    }
    bool operator!=(const const_iterator &other) const { return entry != other.entry; }
    const ObjectRefHandle *entry;
  };
  const_iterator begin() const {
    return size == 0 ? 0 : static_cast<const ObjectRefHandle *>(data);
  }
  const_iterator end() const {
    return size == 0 ? 0 : static_cast<const ObjectRefHandle *>(data) + size;
  }
};

static inline void *AllocateValue(unsigned __int64 size) {
  return MemoryManager::Instance().Allocate(size, 0, false);
}

class PipboyValue {
public:
  PipboyValue(unsigned __int64 parent);
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
      : PipboyValue((unsigned __int64)owner), value(initial) {}
  T value;
};
class PipboyObject;
extern void FUN_140c31a60(PipboyObject *self, const BSFixedString &arName, PipboyValue *apMember);
class PipboyArray;
extern void FUN_140c045c0(PipboyArray *self, PipboyValue *apElement);

class PipboyObject : public PipboyValue {
public:
  PipboyObject(PipboyValue *owner);
  template <class T> __forceinline void CreateMember(const BSFixedString &name, const T &value) {
    void *mem = AllocateValue(0x20);
    PipboyValue *member = mem ? new (mem) PipboyPrimitiveValue<T>(this, value) : 0;
    FUN_140c31a60(this, name, member);
  }
  template <class T>
  __forceinline T *CreateMemberObject(const BSFixedString &name, unsigned __int64 size) {
    void *mem = AllocateValue(size);
    T *member = mem ? new (mem) T(this) : 0;
    FUN_140c31a60(this, name, member);
    return member;
  }
};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
  template <class T> __forceinline T &AddElement(unsigned __int64 size) {
    void *mem = AllocateValue(size);
    T *element = mem ? new (mem) T(this) : 0;
    FUN_140c045c0(this, element);
    return *element;
  }
};
extern PipboyPrimitiveValue<BSFixedStringCS> &
FUN_140c156a0(PipboyObject *self, const BSFixedString &arName, const BSFixedStringCS &aValue);

extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData, unsigned aInitialValue);
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);

struct NoOpPreviousValueFunctor {};
typedef unsigned (*GetValueFunction)(const TESObjectREFR &);
typedef int (*RatingFunction)(const TESObjectREFR &);
// SetAt receives the kernel, table, key and value by address. The handler is empty.
struct ObjectKernel;
struct FunctionKernel;
extern bool FUN_140c49ba0(ObjectKernel *self, void *apTable, unsigned auiHashValue,
                          const unsigned &aKey, PipboyObject *const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_140c4ae00(ObjectKernel *self);
extern bool FUN_140c49e80(FunctionKernel *self, void *apTable, unsigned auiHashValue,
                          const BSFixedStringCS &aKey, const GetValueFunction &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_140c4b020(FunctionKernel *self);

struct ObjectKernel {
  unsigned flags, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  void *entries;
  __forceinline void SetAt(const unsigned &key, PipboyObject *const &value) {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!FUN_140c49ba0(this, entries, hashValue, key, value, handler))
      FUN_140c4ae00(this);
  }
};
struct FunctionKernel {
  unsigned flags, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocator;
  void *entries;
  __forceinline void SetAt(const BSFixedStringCS &key, const GetValueFunction &value) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key.data, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!FUN_140c49e80(this, entries, hashValue, key, value, handler))
      FUN_140c4b020(this);
  }
};
struct ObjectMap {
  void *state;
  ObjectKernel kernel;
};
struct FunctionMap {
  void *state;
  FunctionKernel kernel;
};

class PipboyDataGroup {
public:
  virtual ~PipboyDataGroup();
  virtual void Populate(bool);
  char pad[0x90];
};

extern void FUN_1401f4190(BSTEventSink<Workshop::WorkshopModeEvent> *apSink);
extern ActorValue &FUN_14006b1f0();
extern const char *FUN_14069f620(const ActorValueInfo *self);
extern const HandleArray &FUN_1401f65e0();
extern void FUN_140c1ae50(BSTEventSource<ActorValueEvents::ActorValueChangedEvent> *self,
                          BSTEventSink<ActorValueEvents::ActorValueChangedEvent> *pSink);
extern BGSLocation *FUN_14040eff0(const TESObjectREFR *self);
extern const char *FUN_1401599b0(const TESForm *apObj);
extern unsigned FUN_1401ee910(const TESObjectREFR &arWorkshop);
extern unsigned FUN_1401ee810(const TESObjectREFR &arWorkshop);
extern unsigned FUN_1401ee850(const TESObjectREFR &arWorkshop);
extern unsigned FUN_1401ee7d0(const TESObjectREFR &arWorkshop);
extern unsigned FUN_1401ee8d0(const TESObjectREFR &arWorkshop);
extern unsigned FUN_1401ee890(const TESObjectREFR &arWorkshop);
extern unsigned FUN_1401ee950(const TESObjectREFR &arWorkshop);
extern ObjectRefHandle FUN_1401f5860(const TESObjectREFR &arRefr);

extern const float DAT_142c4caf0;
extern ActorValueInfo *DAT_1459dc670;
extern ActorValueInfo *DAT_1459dc6e0;
extern BGSKeyword *DAT_1459dd7f0;
extern BSFixedString DAT_145a69dd0, DAT_145a69da0, DAT_145a69dc8, DAT_145a69db8, DAT_145a69db0,
    DAT_145a69dc0;

class PipboyWorkshopData : public PipboyDataGroup,
                           public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                           public BSTEventSink<Workshop::WorkshopModeEvent> {
public:
  virtual void Populate(bool);
  PipboyArray &rWorkshopArray;
  ObjectMap WorkshopMap;
  FunctionMap RatingUpdateFunctions;
  FunctionMap GetValueFunctions;
};
extern void FUN_140c49550(PipboyWorkshopData *self, const ActorValueInfo &arInfo,
                          const RatingFunction &arRating, const GetValueFunction &arGet);
extern void FUN_140c49390(const TESObjectREFR &arWorkshop, const BSFixedStringCS &arTextKey,
                          unsigned aValue, int aRating, PipboyArray &arWorkshopDataSection);
extern void FUN_140c48ed0(PipboyWorkshopData *self, PipboyObject &arWorkshopEntry,
                          TESObjectREFR &arWorkshop);

// src: PC_PDB_2019 0x140c47e50
void PipboyWorkshopData::Populate(bool) {
  FUN_1401f4190(this);
  FUN_140c49550(this, *FUN_14006b1f0().pPOWER_GENERATED, Workshop::GetPowerRating, FUN_1401ee7d0);
  FUN_140c49550(this, *FUN_14006b1f0().pRESOURCE_FOOD, Workshop::GetFoodRating, FUN_1401ee810);
  FUN_140c49550(this, *FUN_14006b1f0().pRESOURCE_WATER, Workshop::GetWaterRating, FUN_1401ee850);
  FUN_140c49550(this, *FUN_14006b1f0().pRESOURCE_SAFETY, Workshop::GetSafetyRating, FUN_1401ee8d0);
  FUN_140c49550(this, *FUN_14006b1f0().pRESOURCE_BED, Workshop::GetBedsRating, FUN_1401ee890);
  if (DAT_1459dc670) {
    BSFixedStringCS actorName(FUN_14069f620(DAT_1459dc670));
    GetValueFunctions.kernel.SetAt(actorName, FUN_1401ee910);
  }
  if (DAT_1459dc6e0)
    FUN_140c49550(this, *DAT_1459dc6e0, Workshop::GetHappinessRating, FUN_1401ee950);

  const HandleArray &workshops = FUN_1401f65e0();
  for (HandleArray::const_iterator it = workshops.begin(), last = workshops.end(); it != last;
       ++it) {
    WorkshopRef spworkshop(*it);
    if (spworkshop) {
      TESObjectREFR &workshop = *spworkshop;
      FUN_140c1ae50(&workshop, this);
      PipboyObject &entry = rWorkshopArray.AddElement<PipboyObject>(0x98);
      PipboyObject *workshopEntry = &entry;
      BGSLocation *location = FUN_14040eff0(&workshop);
      const ActorValueInfo &owned = *FUN_14006b1f0().pWORKSHOP_PLAYER_OWNED;
      entry.CreateMember<bool>(DAT_145a69dd0, fabsf(workshop.GetActorValue(owned)) > DAT_142c4caf0);
      FUN_140c156a0(&entry, DAT_145a69da0,
                    BSFixedStringCS(FUN_1401599b0((const TESForm *)location)));
      PipboyArray *ratings = entry.CreateMemberObject<PipboyArray>(DAT_145a69dc8, 0x80);
      if (DAT_1459dc670) {
        BSFixedStringCS actorName(FUN_14069f620(DAT_1459dc670));
        FUN_140c49390(workshop, actorName, FUN_1401ee910(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(FUN_14069f620(FUN_14006b1f0().pRESOURCE_FOOD));
        FUN_140c49390(workshop, actorName, FUN_1401ee810(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(FUN_14069f620(FUN_14006b1f0().pRESOURCE_WATER));
        FUN_140c49390(workshop, actorName, FUN_1401ee850(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(FUN_14069f620(FUN_14006b1f0().pPOWER_GENERATED));
        FUN_140c49390(workshop, actorName, FUN_1401ee7d0(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(FUN_14069f620(FUN_14006b1f0().pRESOURCE_SAFETY));
        FUN_140c49390(workshop, actorName, FUN_1401ee8d0(workshop), 0, *ratings);
      }
      {
        BSFixedStringCS actorName(FUN_14069f620(FUN_14006b1f0().pRESOURCE_BED));
        FUN_140c49390(workshop, actorName, FUN_1401ee890(workshop), 0, *ratings);
      }
      if (DAT_1459dc6e0) {
        BSFixedStringCS actorName(FUN_14069f620(DAT_1459dc6e0));
        FUN_140c49390(workshop, actorName, FUN_1401ee950(workshop), 0, *ratings);
      }
      entry.CreateMember<bool>(DAT_145a69db8, reinterpret_cast<const KeywordQuery &>(
                                                  static_cast<const IKeywordFormBase &>(workshop))
                                                      .HasKeyword(DAT_1459dd7f0, 0) != 0);
      entry.CreateMember<int>(DAT_145a69db0, 0);
      FUN_140c48ed0(this, entry, workshop);
      WorkshopRef spworkshopMapMarker(FUN_1401f5860(workshop));
      entry.CreateMember<unsigned>(DAT_145a69dc0,
                                   spworkshopMapMarker ? spworkshopMapMarker->iFormID : 0);
      WorkshopMap.kernel.SetAt(workshop.GetFormID(), workshopEntry);
    }
  }
}
}   // namespace f4m_140c47e50
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
