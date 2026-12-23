// src/f4staging/f4blk_140c40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140c410b0
namespace f4m_140c410b0 {
struct _RTL_CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

namespace BGSInventoryItemEvent {
    struct Event {
        uint32_t hOwner;
        uint32_t hItem;
    };
}

template <typename T>
class BSTEventSource;

template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apEventSource) = 0;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct ConditionBoyEvent;
namespace ActorItemEquipped { struct Event; }

class TESBoundObject {
public:
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandle) const;
};

class TESObjectREFR {
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void MarkChanged();
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    uint64_t unk08;
    uint64_t unk10;
    T value;
};

class PipboyObject {
public:
    template <typename T>
    T* GetMember(const uint64_t& arKey);
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    CRITICAL_SECTION dataLock;
    uint64_t unk88;
    uint64_t unk90;
};

class PipboyStatsData
    : public PipboyDataGroup
    , public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public BSTEventSink<PlayerActiveEffectChanged::Event>
    , public BSTEventSink<ConditionBoyEvent>
    , public BSTEventSink<ActorItemEquipped::Event>
    , public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    PipboyObject* pPlayerStatsObject;

protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apEventSource);
};

extern uint32_t DAT_145aa4390;
extern BGSInventoryInterface* DAT_1458d4980;
extern TESObjectREFR* DAT_145aa4388;
extern TESBoundObject* DAT_1459dcbb0;
extern TESBoundObject* DAT_1459dcc20;
extern uint64_t DAT_145a69c30;
extern uint64_t DAT_145a69c38;

PipboyPrimitiveValue<unsigned int>* FUN_140c170c0(PipboyObject* apObject, const uint64_t& arKey);

// src: PC_PDB_2019 0x140c410b0
BSEventNotifyControl PipboyStatsData::ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>*)
{
    if (arEvent.hOwner == DAT_145aa4390) {
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEvent.hItem);
        if (item) {
            uint32_t formID = item->object->formID;
            if (formID == DAT_1459dcbb0->formID) {
                unsigned int count = DAT_145aa4388->GetInventoryObjectCount(DAT_1459dcbb0);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = FUN_140c170c0(pPlayerStatsObject, DAT_145a69c30);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            } else if (formID == DAT_1459dcc20->formID) {
                unsigned int count = DAT_145aa4388->GetInventoryObjectCount(DAT_1459dcc20);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = FUN_140c170c0(pPlayerStatsObject, DAT_145a69c38);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            }
        }
    }

    return kContinue;
}
}   // namespace f4m_140c410b0

// @f4 0x140c411b0
namespace f4m_140c411b0 {
uint32_t FUN_140c421c0(char*);
char* FUN_140c4eb80(char*);
void FUN_140c41520(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c411b0(char* arg0, char* arg1)
{
    uint32_t result1 = FUN_140c421c0(arg1);
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        char* result3 = FUN_140c4eb80(value2);
        uint32_t value4 = *reinterpret_cast<uint32_t*>((result3 + 0x70));
        uint32_t value5 = value4 >> 0xf;
        if ((value5 & 1) == 0) {
            if (result1 != 0x3B) {
                char* value6 = *reinterpret_cast<char**>(arg0);
                FUN_140c41520(value6, arg1, value5);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c411b0

// @f4 0x140c41390
namespace f4m_140c41390 {
extern "C" void* FUN_14006b1f0();
extern "C" uint8_t DAT_145a69c00;
extern "C" uint8_t DAT_145a69c08;
extern "C" uint8_t DAT_145a69c10;
extern "C" uint8_t DAT_145a69c18;
extern "C" uint8_t DAT_145a69bf0;
extern "C" uint8_t DAT_145a69bf8;
extern "C" uint8_t DAT_145a69c40;

extern "C" void* FUN_140c41390(void* self, void* key)
{
    void* rax = FUN_14006b1f0();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x118)) {
        return &DAT_145a69c00;
    }
    rax = FUN_14006b1f0();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x1f8)) {
        return &DAT_145a69c08;
    }
    rax = FUN_14006b1f0();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x128)) {
        return &DAT_145a69c10;
    }
    rax = FUN_14006b1f0();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x208)) {
        return &DAT_145a69c18;
    }
    rax = FUN_14006b1f0();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x178)) {
        return &DAT_145a69bf0;
    }
    rax = FUN_14006b1f0();
    if (key == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xc8)) {
        return &DAT_145a69bf8;
    }
    return &DAT_145a69c40;
}
}   // namespace f4m_140c41390

// @f4 0x140c41450
namespace f4m_140c41450 {
struct PipboyOwner_140c41450;

struct PipboyChild_140c41450 {
    uint8_t unk00[0x18];
    uint8_t holdCount;      // 0x18
};

struct Holder_140c41450 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual PipboyChild_140c41450* unk38();   // 0x38
};

struct Player_140c41450 {
    uint8_t unk00[0x110];
    Holder_140c41450 holder;    // 0x110
};

struct PipboyOwner_140c41450 {
    uint8_t unk00[0xc8];
    void* unkC8;                // 0xc8
    void* unkD0;                // 0xd0
};

struct Player_140c451e0;

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern Player_140c451e0* DAT_145aa4388;
extern uint8_t DAT_145a69c48;

void FUN_141b0f450(uint64_t* manager, int* state);
void* FUN_140c04160(void* storage, void* owner);
void FUN_140c31a60(void* owner, void* key, void* object);
void FUN_140c42930(PipboyChild_140c41450* child, PipboyOwner_140c41450** owner);

void FUN_140c41450(PipboyOwner_140c41450* self)
{
    void* owner = self->unkC8;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x80, 0, false);
    void* object;
    if (storage)
        object = FUN_140c04160(storage, owner);
    else
        object = 0;
    FUN_140c31a60(owner, &DAT_145a69c48, object);
    self->unkD0 = object;
    PipboyOwner_140c41450* target = self;
    PipboyChild_140c41450* child = ((Player_140c41450*)DAT_145aa4388)->holder.unk38();
    if (child) {
        ++child->holdCount;
        FUN_140c42930(child, &target);
        --child->holdCount;
    }
}
}   // namespace f4m_140c41450

// @f4 0x140c41d00
namespace f4m_140c41d00 {
struct PipboyValue;
struct PipboyArray {
  char valueState[0x18];
  PipboyValue **items;
  unsigned FUN_140c04260() const;
  void FUN_140c04270(unsigned index);
};
struct ActiveEffect {
  char form[0x48];
  void *source;
};
struct KeyName {
  const char *text;
};
extern KeyName DAT_145a69c60;
struct PipboyValue {
  PipboyArray *FUN_140b99210(const KeyName &);
};
extern void FUN_141b10830(unsigned *, const void *, unsigned);
struct Visitor {
  PipboyValue **value;
};
template <class Key> struct ValueMap {
  struct Entry {
    Key key;
    PipboyValue *value;
    Entry *next;
  };
  unsigned allocation, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned long long storage;
  unsigned hash(const Key &key) const {
    unsigned result;
    FUN_141b10830(&result, key, 0);
    return result;
  }
  bool locate(const Key &key, Entry *&out) const {
    Entry *found = 0;
    unsigned h = hash(key);
    if (entries) {
      Entry *entry = entries + (h & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    out = found;
    return found != 0;
  }
  bool find(const Key &key, PipboyValue *&result) const {
    Entry *found = 0;
    locate(key, found);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
  void FUN_140c42800(Entry *, unsigned, const Key &, Visitor &);
};
struct PipboyEffectList {
  char menuState[0xd0];
  PipboyArray *groups;
  char groupState[8];
  ValueMap<void *> groupMap;
  ValueMap<ActiveEffect *> effectMap;
};
// src: STRING Effects, removal from a grouped Pip-Boy effect list.
void FUN_140c41d00(PipboyEffectList *list, ActiveEffect *const &effect) {
  PipboyValue *value = 0;
  list->effectMap.find(effect, value);
  if (value) {
    void *key = effect->source;
    PipboyValue *group = 0;
    list->groupMap.find(key, group);
    if (group) {
      PipboyArray *children = group->FUN_140b99210(DAT_145a69c60);
      for (unsigned i = 0; i < children->FUN_140c04260(); ++i)
        if (children->items[i] == value) {
          children->FUN_140c04270(i);
          break;
        }
      if (!children->FUN_140c04260()) {
        for (unsigned i = 0; i < list->groups->FUN_140c04260(); ++i)
          if (list->groups->items[i] == group) {
            list->groups->FUN_140c04270(i);
            break;
          }
        do {
          void *key = effect->source;
          unsigned h = list->groupMap.hash(key);
          if (!list->groupMap.entries)
            break;
          ValueMap<void *>::Entry *e =
              list->groupMap.entries + (h & (list->groupMap.capacity - 1));
          if (!e->next)
            break;
          ValueMap<void *>::Entry *prev = 0;
          do {
            if (e->key == key) {
              ValueMap<void *>::Entry *next = e->next;
              if (next == list->groupMap.sentinel) {
                if (prev)
                  prev->next = list->groupMap.sentinel;
                e->next = 0;
              } else {
                e->next = 0;
                memcpy_s(e, sizeof(*e), next, sizeof(*e));
                next->next = 0;
              }
              ++list->groupMap.freeCount;
              break;
            }
            prev = e;
            e = e->next;
          } while (e != list->groupMap.sentinel);
        } while (false);
      }
    }
    unsigned hash = list->effectMap.hash(effect);
    Visitor visit = {&value};
    list->effectMap.FUN_140c42800(list->effectMap.entries, hash, effect, visit);
  }
}
}   // namespace f4m_140c41d00

// @f4 0x140c41ff0
namespace f4m_140c41ff0 {
// PipboyStatsData::UpdateEffect (0x140c41ff0): refreshes an active effect's Pip-Boy entries: the icon of its spell's
// group and whether the effect is shown.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};



class MagicItem;
class EffectItem;

class EffectSetting
{
public:
    bool GetFlag9() const { return ((uiFlags >> 9) & 1) != 0; }

    char cPad00[0x70];
    unsigned int uiFlags;   // 70
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    bool GetActive() const { return ((uiFlags >> 15) & 1) == 0; }

    char cPad00[0x48];
    MagicItem* pSpell;          // 48
    EffectItem* pEffect;        // 50
    char cPad58[0x84 - 0x58];
    unsigned int uiFlags;       // 84
    char cPad88[0x90 - 0x88];
    int eCastingType;           // 90
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ITEM_ICON_ID_NONE = 0
    };
};

namespace nsPipboyStatsData
{
    PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

    inline bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect, float afDuration)
    {
        return arspEffect->GetActive() && (arspEffect->eCastingType != 3 || afDuration > 0.0f || arspEffect->QEffectSetting()->GetFlag9());
    }
}

namespace nsStatsMenuUtils
{
    void GetEffectDisplayInfo(MagicItem* apSpell, EffectItem* apEffect, float& arfMagnitude, float& arfDuration);
}

template <class T>
class PipboyPrimitiveValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void SetDirtyToGame();      // 28

    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    unsigned int uiID;
    bool bDirtyToGame;
    void* pParent;
    T Value;    // 18
};

class PipboyObject
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
};

extern BSFixedString DAT_145a69c58;     // the icon
extern BSFixedString DAT_145a69c80;     // shown

class PipboyStatsData : public PipboyDataGroup
{
private:
    void UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

public:
    char cPad008[0xd8 - 0x08];
    BSTHashMap<const MagicItem*, PipboyObject*, BSTDefaultScatterTable> SpellObjects;     // d8
    BSTHashMap<ActiveEffect*, PipboyObject*, BSTDefaultScatterTable> EffectObjects;    // 108
};

// src: PC_PDB_2019 0x140c41ff0
void PipboyStatsData::UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
{
    PipboyObject* pSpellObject;
    if (SpellObjects.GetValue(static_cast<const MagicItem*>(arspEffect->pSpell), pSpellObject))
        *pSpellObject->GetMember<PipboyPrimitiveValue<unsigned int> >(DAT_145a69c58) = nsPipboyStatsData::GetEffectIconID(arspEffect);
    PipboyObject* pEffectObject;
    if (EffectObjects.GetValue(arspEffect.pObject, pEffectObject))
    {
        float fMagnitude = 0.0f;
        float fDuration = 0.0f;
        nsStatsMenuUtils::GetEffectDisplayInfo(arspEffect->pSpell, arspEffect->pEffect, fMagnitude, fDuration);
        *pEffectObject->GetMember<PipboyPrimitiveValue<bool> >(DAT_145a69c80) = nsPipboyStatsData::ShouldDisplayEffect(arspEffect, fDuration);
    }
}
}   // namespace f4m_140c41ff0
