// src/f4staging/f4blk_140c30000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stddef.h>

// @f4 0x140c3f000
namespace f4m_140c3f000 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140c3ef10(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140c3f000(BSTEventSink* sink);
};

void BSTEventSource::FUN_140c3f000(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_140c3ef10(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140c3f000

// @f4 0x140c3f210
namespace f4m_140c3f210 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c3f210(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3f210

// @f4 0x140c3f260
namespace f4m_140c3f260 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c3f260 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c3f260 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c3f260* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140c3f260* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c3f260(void* context, Entry140c3f260** item)
{
    EntryManager140c3f260* manager = DAT_1458cd0a0;
    Entry140c3f260* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c3f260

// @f4 0x140c3f2b0
namespace f4m_140c3f2b0 {
struct Object_140c3f2b0
{
    Object_140c3f2b0* FUN_140c3f2b0();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 0x7f7fffff.
Object_140c3f2b0* Object_140c3f2b0::FUN_140c3f2b0()
{
    value = 0x7f7fffff;
    return this;
}
}   // namespace f4m_140c3f2b0

// @f4 0x140c3f550
namespace f4m_140c3f550 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c3f550(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3f550

// @f4 0x140c3f5d0
namespace f4m_140c3f5d0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c3f5d0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3f5d0

// @f4 0x140c3f660
namespace f4m_140c3f660 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140c3f660(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c3f660

// @f4 0x140c3f680
namespace f4m_140c3f680 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140c3f680(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c3f680

// @f4 0x140c3f6d0
namespace f4m_140c3f6d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140c3f6d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140c3f6d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140c3f6d0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140c3f6d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140c3f6d0(void* context, Entry140c3f6d0** item)
{
    EntryManager140c3f6d0* manager = DAT_1438ccfd0;
    Entry140c3f6d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140c3f6d0

// @f4 0x140c3f720
namespace f4m_140c3f720 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c3f720(ManagedObject* const& object)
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
}   // namespace f4m_140c3f720

// @f4 0x140c3f7f0
namespace f4m_140c3f7f0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140c3f7f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c3f7f0

// @f4 0x140c3f840
namespace f4m_140c3f840 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140c3f840(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c3f840

// @f4 0x140c3f890
namespace f4m_140c3f890 {
struct PipboyObject;
struct PipboyDataGroupArg_FUN_140c05010;

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct ActorValueEvents { struct ActorValueChangedEvent; };

// src: RTTI (PipboySpecialData and its event sink vtable)
class PipboySpecialData : public PipboyDataGroup,
                          public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    PipboySpecialData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent);
    virtual ~PipboySpecialData();
    PipboyObject* specialObject;
};

PipboySpecialData::PipboySpecialData(PipboyDataGroupArg_FUN_140c05010* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), specialObject(parent)
{
}
}   // namespace f4m_140c3f890

// @f4 0x140c3fc20
namespace f4m_140c3fc20 {
// FUN_140c3fc20: passes the call on to the object held at +0xA0.
// src: reasoned (name unknown)
struct Inner_140c3fc20 {
    uint64_t unk00;  // 00

    void FUN_140c04300();
};

struct Object_140c3fc20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    Inner_140c3fc20* inner;  // A0

    void FUN_140c3fc20();
};

void Object_140c3fc20::FUN_140c3fc20()
{
    inner->FUN_140c04300();
}
}   // namespace f4m_140c3fc20

// @f4 0x140c3fc40
namespace f4m_140c3fc40 {
// src: PC_PDB_2019 0x140c3fc40 (declaration types; members are read and written at byte offsets)

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* sink);

    uint8_t unk00[0x58];
};

class PlayerCharacter140c3fc40 {
public:
    uint8_t unk000[0x60];
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueChangedSource;  // 60
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<PlayerCharacter140c3fc40> DAT_145aa4388;  // the player

class PipboyDataGroup140c3fc40 {
public:
    virtual ~PipboyDataGroup140c3fc40();
    uint8_t unk008[0x98 - 0x8];
};

// src: RTTI
class PipboySpecialData : public PipboyDataGroup140c3fc40, public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void DoClearSink();
};

void PipboySpecialData::DoClearSink()
{
    if (DAT_145aa4388) {
        DAT_145aa4388->actorValueChangedSource.UnregisterSink(this);
    }
}
}   // namespace f4m_140c3fc40

// @f4 0x140c3fc80
namespace f4m_140c3fc80 {
struct BSFixedString {
  const char *text;
};

extern void FUN_141b10830(unsigned *result, const char *key, unsigned seed);
extern void FUN_141b42770(BSFixedString *owned, const BSFixedString *source);
extern void FUN_141b427e0(BSFixedString *owned);

template <class Value> struct PropertyIndex {
  struct Entry {
    BSFixedString key;
    Value value;
    Entry *next;
  };
  unsigned long long tableStorage;
  unsigned allocation;
  unsigned capacity;
  unsigned freeCount;
  unsigned freePosition;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  Entry *locate(const BSFixedString &key) const {
    unsigned hash;
    FUN_141b10830(&hash, key.text, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key.text == key.text) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found;
  }
  bool find(const BSFixedString &key, Value &result) const {
    Entry *found = locate(key);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
};

struct JsonValue;
struct BinarySerializer;
struct PipboyValue {
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame() = 0;
  virtual void Serialize(JsonValue *) = 0;
  virtual void SerializeChanges(BinarySerializer *, bool) = 0;
  virtual unsigned char GetType() = 0;
  virtual void changed() = 0;
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};

template <class T> struct PipboyScalar : PipboyValue {
  T value;
  void set(T replacement) {
    if (value != replacement) {
      value = replacement;
      changed();
    }
  }
};

struct PipboyObject : PipboyValue {
  PropertyIndex<PipboyValue *> fields;
  template <class T> T *get(const BSFixedString &name) const {
    PipboyValue *property = 0;
    fields.find(name, property);
    return static_cast<T *>(property);
  }
};
struct PipboyArray : PipboyValue {
  PipboyObject **items;
};

struct ActorValue;
struct ValueOwner {
  virtual ~ValueOwner();
  virtual float current(const ActorValue *);
  virtual float permanent(const ActorValue *);
  virtual float base(const ActorValue *);
  virtual void setBase(const ActorValue *, float);
  virtual void modify(const ActorValue *, float);
  virtual void restore(const ActorValue *, float);
  virtual float modifier(unsigned, const ActorValue *);
  float totalModifier(const ActorValue *attribute) {
    float total = modifier(1, attribute);
    total += modifier(0, attribute);
    total = modifier(2, attribute) + total;
    return total;
  }
};
struct PlayerValues {
  char actorState[0x58];
  ValueOwner values;
};
struct StatsEventSink {
  void *vtable;
  PipboyArray *special;
};
struct StatsGroup {
  char dataGroup[0x98];
  StatsEventSink sink;
};
extern PlayerValues *DAT_145aa4388;
extern ActorValue *DAT_145a69b70[7];
extern BSFixedString DAT_145a69b58, DAT_145a69b60;
extern void FUN_140c05110(StatsGroup *);
extern void FUN_140c05130(StatsGroup *);

unsigned FUN_140c3fc80(StatsEventSink *sink, ActorValue *const *event,
                       void *source) {
  for (unsigned i = 0; i < 7; ++i) {
    if (*event == DAT_145a69b70[i]) {
      StatsGroup *group = reinterpret_cast<StatsGroup *>(
          reinterpret_cast<char *>(sink) - offsetof(StatsGroup, sink));
      FUN_140c05110(group);
      PipboyObject *item = sink->special->items[i];
      ActorValue *attribute = *event;
      float current = DAT_145aa4388->values.current(attribute);
      item->get<PipboyScalar<int>>(DAT_145a69b58)
          ->set(static_cast<int>(current));
      ValueOwner &owner = DAT_145aa4388->values;
      float total = owner.totalModifier(attribute);
      item->get<PipboyScalar<int>>(DAT_145a69b60)->set(static_cast<int>(total));
      FUN_140c05130(group);
    }
  }
  return 0;
}
}   // namespace f4m_140c3fc80

// @f4 0x140c3fea0
namespace f4m_140c3fea0 {
class ActorValueInfo;
enum ACTOR_VALUE_MODIFIER { kPermanent, kTemporary, kDamage };
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
protected:
    virtual ~TESObjectREFRPrimary();
    unsigned char referenceState[0x50];
};
class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* DAT_145aa4388;

class BSFixedString {
public:
    const char* data() const { return pData; }
    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

private:
    const char* pData;
};
extern "C" const BSFixedString DAT_145a69b58;
extern "C" const BSFixedString DAT_145a69b60;
namespace BSCRC32 { void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); }

namespace Json { class Value; }
class BSBinarySerializer;
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual bool IsContainer() const;
    virtual void MarkDirty();

private:
    unsigned int id;
    bool dirtyToGame;
    bool dirtyToCompanion;
    PipboyValue* parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            MarkDirty();
        }
    }

private:
    T value;
};

class PipboyMemberTable {
    struct Entry {
        BSFixedString key;
        PipboyValue* value;
        Entry* next;
    };

    const Entry* Find(const BSFixedString& key) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key.data()), 0);
        const Entry* result = nullptr;
        if (entries) {
            const Entry* entry = entries + (crc & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    unsigned char tableState[0xc];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    const Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;

public:
    template <class T> bool GetAt(const BSFixedString& key, T*& value) const
    {
        if (const Entry* entry = Find(key)) {
            value = static_cast<T*>(entry->value);
            return true;
        }
        return false;
    }
};

class PipboyObject : public PipboyValue {
public:
    template <class T> PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key)
    {
        PipboyPrimitiveValue<T>* value = nullptr;
        members.GetAt(key, value);
        return value;
    }

private:
    PipboyMemberTable members;
};

class PipboySpecialData {
    void UpdateSpecial(PipboyObject& entry, const ActorValueInfo& actorValue);
};

// src: PC_PDB_2019 0x140c3fea0
void PipboySpecialData::UpdateSpecial(PipboyObject& entry, const ActorValueInfo& actorValue)
{
    const float current = DAT_145aa4388->GetActorValue(actorValue);
    PipboyPrimitiveValue<int>* currentEntry = entry.GetPrimitiveMember<int>(DAT_145a69b58);
    currentEntry->SetValue(static_cast<int>(current));

    const PlayerCharacter* player = DAT_145aa4388;
    float modifier = player->GetActorValueModifier(kTemporary, actorValue);
    modifier += player->GetActorValueModifier(kPermanent, actorValue);
    float damage = player->GetActorValueModifier(kDamage, actorValue);
    damage += modifier;
    PipboyPrimitiveValue<int>* modifierEntry = entry.GetPrimitiveMember<int>(DAT_145a69b60);
    modifierEntry->SetValue(static_cast<int>(damage));
}
}   // namespace f4m_140c3fea0
