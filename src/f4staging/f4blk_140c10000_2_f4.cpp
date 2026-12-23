// src/f4staging/f4blk_140c10000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140c120f0
namespace f4m_140c120f0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

class EffectItem;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;

    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* pObj = pObject;
        if (pObj && _InterlockedDecrement(&pObj->uiRefCount) == 0)
        {
            delete pObj;
        }
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class EffectArrayIterator
{
public:
    EffectArrayIterator(T* apPtr) : pCurrent(apPtr) {}
    T& operator*() const { return *pCurrent; }
    EffectArrayIterator& operator++() { ++pCurrent; return *this; }
    bool operator!=(EffectArrayIterator aOther) const { return pCurrent != aOther.pCurrent; }

private:
    T* pCurrent;
};

template <class T, class Allocator>
class EffectArray : public Allocator, public BSTArrayBase
{
public:
    EffectArrayIterator<T> begin() const
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }

    EffectArrayIterator<T> end() const
    {
        return size ? static_cast<T*>(data) + size : 0;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const
    {
        for (const auto& rItem : *this)
        {
            if (arFunctor(rItem) != BSContainer::kContinue)
                return BSContainer::kAbort;
        }
        return BSContainer::kContinue;
    }
};

class EnchantmentItem : public TESForm
{
public:
    uint64_t uiMagicItemData[15];
    EffectArray<EffectItem*, BSTArrayHeapAllocator> EffectList;
};

struct EffectItemVisitor
{
    BGSObjectInstance& rEnchantment;
    BGSObjectInstance& rUnknownTarget;
    void* pCollector;

    EffectItemVisitor(BGSObjectInstance& arEnch, BGSObjectInstance& arUnknownTarget, void* apCollector)
        : rEnchantment(arEnch), rUnknownTarget(arUnknownTarget), pCollector(apCollector)
    {
    }

    BSContainer::ForEachResult FUN_140c12200(EffectItem* apEffect) const;

    BSContainer::ForEachResult operator()(EffectItem* apEffect) const
    {
        return FUN_140c12200(apEffect);
    }
};

struct EnchantmentVisitor
{
    void* pCollector;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnch) const;
};

// src: PC_PDB_2019 0x140c120f0
BSContainer::ForEachResult EnchantmentVisitor::operator()(EnchantmentItem* apEnch) const
{
    BGSObjectInstance enchantment(apEnch, 0);
    BGSObjectInstance unknownTarget(0, 0);
    if (apEnch)
    {
        EffectItemVisitor kVisitor(enchantment, unknownTarget, pCollector);
        apEnch->EffectList.ForEach(kVisitor);
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140c120f0

// @f4 0x140c12560
namespace f4m_140c12560 {
struct BSFixedString {
  const char *data;
};
struct BSFixedStringCS {
  const char *data;
  BSFixedStringCS *FUN_141b42740(const char *);
  void FUN_141b427e0();
  ~BSFixedStringCS() { FUN_141b427e0(); }
};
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
template <class T> struct PipboyPrimitiveValue : PipboyValue {
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial)
      : PipboyValue((unsigned __int64)owner), value(initial) {}
  T value;
};
struct PipboyObject : PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
};
struct TESFullName {
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual const char *GetFullName() const;
};
struct BGSComponent {
  char formState[0x14];
  unsigned formID;
  char pad[0x68 - 0x18];
  TESFullName fullName;
};
struct BGSInventoryItem {};
struct FavoritesManager {};
struct MemoryManager {
  void *Allocate(unsigned __int64 size, unsigned alignment, bool aligned);
};

extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
extern PipboyArray *FUN_140b99210(PipboyObject *self,
                                  const BSFixedString &arName);
extern PipboyObject &FUN_140c152f0(PipboyArray *self);
extern void *FUN_140c156a0(PipboyObject *self, const BSFixedString &arName,
                           const BSFixedStringCS &aValue);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_140c170c0(PipboyObject *self, const BSFixedString &arName);
extern void FUN_140c31a60(PipboyObject *self, const BSFixedString &arName,
                          PipboyValue *apMember);
extern bool FUN_141270710(const FavoritesManager *self,
                          const BGSComponent *apComponent);
extern char const *FUN_1401a6510(const BGSInventoryItem *self,
                                 unsigned auiStackID);

struct Entry {
  const void *key;
  PipboyObject *value;
  Entry *next;
};
struct NoOpPreviousValueFunctor {};
struct Kernel;
extern bool FUN_140c177d0(Kernel *self, Entry *apTable, unsigned auiHashValue,
                          const BGSComponent *const &aKey,
                          PipboyObject *const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_140c1b980(Kernel *self);
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BGSComponent *key) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline void SetAt(const BGSComponent *hashKey, const BGSComponent *const &key, PipboyObject *const &value) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)hashKey, 0);
    unsigned hashValue = hash;
    NoOpPreviousValueFunctor handler;
    while (!FUN_140c177d0(this, entries, hashValue, key, value, handler))
      FUN_140c1b980(this);
  }
};

struct MemberEntry {
  const char *key;
  PipboyValue *value;
  MemberEntry *next;
};
struct MemberMap {
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  MemberEntry *sentinel;
  void *allocator;
  MemberEntry *entries;
  __forceinline MemberEntry *Find(const BSFixedString &key) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key.data, 0);
    MemberEntry *match = 0;
    if (entries) {
      MemberEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline PipboyValue *Get(const BSFixedString &key) {
    PipboyValue *value = 0;
    MemberEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      value = e->value;
    return value;
  }
};
struct PipboyObjectBody : PipboyObject {
  MemberMap members;
};

struct PipboyInventoryData {
  char pad0[0xe8];
  PipboyObject *root;
  char pad1[0x128 - 0xf0];
  Kernel components;
};

extern BSFixedString DAT_145a69450, DAT_145a69338, DAT_145a69348,
    DAT_145a69370, DAT_145a69360, DAT_145a693d8;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern FavoritesManager *DAT_145a5fc90;

static inline void *AllocateValue(unsigned __int64 size) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(size, 0, false);
}

struct lambda_7659d2c78939f22cee978fc47b83666e {
  PipboyInventoryData *self;
  const unsigned *count;
  const BGSInventoryItem *const *item;
  int operator()(const BGSComponent *apForm, unsigned aCount) const;
};

// src: PC_PDB_2019 0x140c12560
int lambda_7659d2c78939f22cee978fc47b83666e::operator()(
    const BGSComponent *apForm, unsigned aCount) const {
  const BGSComponent *key = apForm;
  Entry *pcomponentEntry = self->components.Find(apForm);
  PipboyObject *pcomponent = pcomponentEntry ? pcomponentEntry->value : 0;
  if (pcomponent) {
    PipboyPrimitiveValue<unsigned> *countValue =
        (PipboyPrimitiveValue<unsigned> *)FUN_140c170c0(pcomponent,
                                                         DAT_145a69348);
    unsigned total = *count * aCount + countValue->value;
    if (countValue->value != total) {
      countValue->value = total;
      countValue->ValueChanged();
    }
  } else {
    PipboyArray *array = FUN_140b99210(self->root, DAT_145a69450);
    PipboyObject &created = FUN_140c152f0(array);
    pcomponent = &created;
    PipboyObject *stored = pcomponent;
    {
      BSFixedStringCS name;
      FUN_140c156a0(pcomponent, DAT_145a69338,
                    *name.FUN_141b42740(apForm->fullName.GetFullName()));
    }
    {
      unsigned formID = apForm->formID;
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<unsigned>(pcomponent, formID)
              : 0;
      FUN_140c31a60(pcomponent, DAT_145a69370, v);
    }
    {
      unsigned total = *count * aCount;
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<unsigned>(pcomponent, total)
              : 0;
      FUN_140c31a60(pcomponent, DAT_145a69348, v);
    }
    {
      bool favorite = FUN_141270710(DAT_145a5fc90, apForm);
      void *mem = AllocateValue(0x20);
      PipboyValue *v =
          mem ? new (mem) PipboyPrimitiveValue<bool>(pcomponent, favorite)
              : 0;
      FUN_140c31a60(pcomponent, DAT_145a69360, v);
    }
    {
      void *mem = AllocateValue(0x80);
      PipboyValue *v = mem ? new (mem) PipboyArray(pcomponent) : 0;
      FUN_140c31a60(pcomponent, DAT_145a693d8, v);
    }
    self->components.SetAt(apForm, key, stored);
  }
  PipboyObjectBody *body = static_cast<PipboyObjectBody *>(pcomponent);
  PipboyArray *components =
      (PipboyArray *)body->members.Get(DAT_145a693d8);
  PipboyObject &entry = FUN_140c152f0(components);
  {
    BSFixedStringCS label;
    FUN_140c156a0(&entry, DAT_145a69338,
                  *label.FUN_141b42740(FUN_1401a6510(*item, 0)));
  }
  return 1;
}
}   // namespace f4m_140c12560

// @f4 0x140c129f0
namespace f4m_140c129f0 {
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
  void Set(unsigned next) {
    if (value != next) {
      value = next;
      methods->Changed(this);
    }
  }
};
struct BSFixedStringCS {
  const char *data;
  void FUN_141b42770(const BSFixedStringCS &);
  BSFixedStringCS *FUN_141b42740(const char *);
  void FUN_141b427e0();
  ~BSFixedStringCS() { FUN_141b427e0(); }
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
struct BSFixedString {
  const char *data;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key.data, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool GetAt(const BSFixedString &key,
                           PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> __forceinline T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct PipboyArray : PipboyValue {
  PipboyValue **data;
};
extern void *FUN_140c170c0(PipboyObject *self, const BSFixedString &arName);
extern PipboyArray *FUN_140b99210(PipboyObject *self,
                                  const BSFixedString &arName);
extern unsigned FUN_140c04260(const PipboyArray *self);
extern void FUN_140c04270(PipboyArray *self, unsigned aiIndex);
struct BGSInventoryItem;
extern char const *FUN_1401a6510(const BGSInventoryItem *self,
                                 unsigned auiStackID);
extern "C" __declspec(dllimport) int memcpy_s(void *, unsigned __int64, const void *, unsigned __int64);

struct Entry {
  const void *key;
  PipboyObject *value;
  Entry *next;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(const void *key) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline void Remove(const void *key) {
    unsigned hash;
    FUN_141b10830(hash, (unsigned __int64)key, 0);
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e->next) {
        Entry *prev = 0;
        do {
          if (e->key == key) {
            Entry *next = e->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              e->next = 0;
            } else {
              e->next = 0;
              memcpy_s(e, 0x18, next, 0x18);
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          prev = e;
          e = e->next;
        } while (e != sentinel);
      }
    }
  }
};
struct PipboyInventoryData {
  char pad0[0xe8];
  PipboyObject *root;
  char pad1[0x128 - 0xf0];
  Kernel components;
};

extern BSFixedString DAT_145a69450, DAT_145a69338, DAT_145a69348,
    DAT_145a693d8;

struct lambda_4ac3eecd5200524db0fa507f046e3eae {
  PipboyInventoryData *self;
  const unsigned *count;
  const BGSInventoryItem *const *item;
  int operator()(const void *apForm, unsigned aCount) const;
};

// src: PC_PDB_2019 0x140c129f0
int lambda_4ac3eecd5200524db0fa507f046e3eae::operator()(const void *apForm,
                                                        unsigned aCount) const {
  const void *key = apForm;
  Entry *entry = self->components.Find(key);
  PipboyObject *pcomponent = entry ? entry->value : 0;
  if (pcomponent) {
    PipboyUInt *countValue =
        (PipboyUInt *)FUN_140c170c0(pcomponent, DAT_145a69348);
    countValue->Set(countValue->value - *count * aCount);
    PipboyArray *components = FUN_140b99210(pcomponent, DAT_145a693d8);
    bool removed = false;
    for (unsigned i = 0; !removed && i < FUN_140c04260(components); ++i) {
      PipboyObject *component = static_cast<PipboyObject *>(components->data[i]);
      bool same;
      {
        BSFixedStringCS name;
        name.FUN_141b42770(component->Get<PipboyString>(DAT_145a69338)->value);
        BSFixedStringCS label;
        same = label.FUN_141b42740(FUN_1401a6510(*item, 0))->data == name.data;
      }
      if (same) {
        FUN_140c04270(components, i);
        removed = true;
      }
    }
    if (FUN_140c04260(components) == 0) {
      PipboyArray *array = self->root->Get<PipboyArray>(DAT_145a69450);
      bool done = false;
      for (unsigned i = 0; !done && i < FUN_140c04260(array); ++i) {
        if (pcomponent == array->data[i]) {
          FUN_140c04270(array, i);
          done = true;
        }
      }
      self->components.Remove(key);
    }
  }
  return 1;
}
}   // namespace f4m_140c129f0

// @f4 0x140c12e60
namespace f4m_140c12e60 {
// Pipboy value layouts as in the submitted siblings 0x140c142f0 and 0x140c129f0 (PipboyInventoryData.obj).
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& arString);   // out of line in the listing
    BSFixedStringCS(BSFixedStringCS&& arString);        // out of line in the listing
    ~BSFixedStringCS();                                 // out of line in the listing
    bool operator==(const BSFixedStringCS& arString) const { return data == arString.data; }
    const char* data;
};
struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
};
extern void FUN_141b10830(unsigned& aiCRC, unsigned __int64 auiData, unsigned aInitialValue);   // BSCRC32::GenerateCRC

struct PipboyValue {
    void* methods;
    char valueState[16];
};
template <class T> struct PipboyPrimitiveValue : PipboyValue {
    T Value;   // 0x18
    operator T() const { return Value; }
};
struct MemberMapStorage {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };
    void* tableState;
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry* sentinel;
    void* allocator;
    Entry* entries;
    Entry* Find(const BSFixedString& key) const {
        unsigned hash;
        FUN_141b10830(hash, (unsigned __int64)key.data, 0);
        Entry* match = 0;
        if (entries) {
            Entry* e = entries + ((capacity - 1) & hash);
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return match;
    }
    bool GetAt(const BSFixedString& key, PipboyValue*& output) const {
        Entry* e = Find(key);
        bool hit = e != 0;
        if (hit)
            output = e->value;
        return hit;
    }
};
struct PipboyObject : PipboyValue {
    MemberMapStorage MemberMap;   // 0x18
    template <class T> T* GetMember(const BSFixedString& arName) const {
        PipboyValue* value = 0;
        MemberMap.GetAt(arName, value);
        return static_cast<T*>(value);
    }
};
struct PipboyArray : PipboyValue {
    PipboyValue** data;   // 0x18
};
// PipboyObject::GetMember<PipboyArray> and PipboyArray::GetSize, called out of line in the listing
extern PipboyArray* FUN_140b99210(PipboyObject* self, const BSFixedString& arName);
extern unsigned FUN_140c04260(const PipboyArray* self);

extern BSFixedString DAT_145a69388, DAT_145a69338;

// src: PC_PDB_2019 0x140c12e60 (`anonymous namespace'::GetItemCardEntry; an unreferenced anonymous-namespace function
// is discarded by the compiler, so it is written under its address name)
PipboyObject* FUN_140c12e60(PipboyObject* apItemObj, const BSFixedStringCS& aValueID)
{
    PipboyObject* pResult = 0;
    if (apItemObj) {
        PipboyArray* pList = FUN_140b99210(apItemObj, DAT_145a69388);
        for (unsigned i = 0; !pResult && i < FUN_140c04260(pList); ++i) {
            PipboyObject* pEntry = static_cast<PipboyObject*>(pList->data[i]);
            PipboyPrimitiveValue<BSFixedStringCS>* pValueID;
            if (pEntry && (pValueID = pEntry->GetMember<PipboyPrimitiveValue<BSFixedStringCS> >(DAT_145a69338)) != 0 &&
                BSFixedStringCS(*pValueID) == aValueID)
                pResult = pEntry;
        }
    }
    return pResult;
}
}   // namespace f4m_140c12e60
