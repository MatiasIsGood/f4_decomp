// src/f4staging/f4blk_140c00000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x140c0d000
namespace f4m_140c0d000 {
extern "C" void FUN_140c05110(void* self);
extern "C" void* FUN_1403fdf70(void* self);
extern "C" void FUN_140c10b60(void* self, void* arg);
extern "C" void FUN_140c0f980(void* self, uint32_t arg);
extern "C" uint32_t FUN_140c0abb0();
extern "C" void* FUN_140c170c0(void* owner, const uint64_t* key);
extern "C" void FUN_140c10fa0(void* self, uint32_t arg);
extern "C" void FUN_140c05130(void* self);
extern "C" uint64_t DAT_145aa4388;
extern "C" uint64_t DAT_145a69448;

struct Cls_140c0d000 {
    uint8_t unk00[0x48];
    void* unk48;
};

struct Arg_140c0d000 {
    uint8_t unk00[8];
    void* unk08;
    uint64_t unk10;
};

struct ScatterEntry_140c0d000 {
    void** vtbl;
    uint8_t unk08[0x10];
    uint32_t unk18;
};

extern "C" int FUN_140c0d000(Cls_140c0d000* self, Arg_140c0d000* arg)
{
    if (arg->unk10 == DAT_145aa4388) {
        uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0xa0;
        FUN_140c05110(base);
        void* p = *reinterpret_cast<void**>(arg->unk08);
        uint32_t edi = *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1a);
        if (edi == 0x1d || edi == 0x2b) {
            void* r = FUN_1403fdf70(reinterpret_cast<void*>(DAT_145aa4388));
            if (r != nullptr) {
                FUN_140c10b60(base, r);
            }
            FUN_140c0f980(base, edi);
        }
        if (edi == 0x1d) {
            uint32_t v = FUN_140c0abb0();
            ScatterEntry_140c0d000* entry = static_cast<ScatterEntry_140c0d000*>(
                FUN_140c170c0(self->unk48, &DAT_145a69448));
            if (entry->unk18 != v) {
                void** vtbl = entry->vtbl;
                entry->unk18 = v;
                reinterpret_cast<void(*)(void*)>(vtbl[5])(entry);
            }
            FUN_140c10fa0(base, 0x2b);
        }
        FUN_140c05130(base);
    }
    return 0;
}
}   // namespace f4m_140c0d000

// @f4 0x140c0d0e0
namespace f4m_140c0d0e0 {
void FUN_140c10fa0(char*, uint32_t);
extern uint32_t DAT_145aa4390;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c0d0e0(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145aa4390;
    uint32_t value2 = *reinterpret_cast<uint32_t*>(arg1);
    if (value2 == value1) {
        char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
        if (value3 != 0) {
            char* value4 = *reinterpret_cast<char**>(value3);
            uint32_t result5 = (*reinterpret_cast<uint32_t (***)(char*)>(value3))[4](value3);
            if (result5 != 1) {
                FUN_140c10fa0((arg0 - 0xB0), 0x2B);
                FUN_140c10fa0((arg0 - 0xB0), 0x1D);
                FUN_140c10fa0((arg0 - 0xB0), 0x30);
            }
        }
    }
    return 0;
}
}   // namespace f4m_140c0d0e0

// @f4 0x140c0d150
namespace f4m_140c0d150 {
void FUN_140c10fa0(char*, uint32_t);
extern uint32_t DAT_145aa4390;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c0d150(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145aa4390;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    if (value2 == value1) {
        FUN_140c10fa0((arg0 - 0xB8), 0x2B);
        FUN_140c10fa0((arg0 - 0xB8), 0x1D);
        FUN_140c10fa0((arg0 - 0xB8), 0x30);
    }
    return 0;
}
}   // namespace f4m_140c0d150

// @f4 0x140c0d1b0
namespace f4m_140c0d1b0 {
void FUN_140c05110(char*);
void FUN_140c05130(char*);
void FUN_140c10b60(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c0d1b0(char* arg0, char* arg1)
{
    FUN_140c05110((arg0 - 0xC0));
    char* value2 = *reinterpret_cast<char**>(arg1);
    FUN_140c10b60((arg0 - 0xC0), value2);
    FUN_140c05130((arg0 - 0xC0));
    return 0;
}
}   // namespace f4m_140c0d1b0

// @f4 0x140c0d200
namespace f4m_140c0d200 {
void FUN_141b10830(uint32_t& hash, const char* key, uint32_t start);

struct BSFixedString
{
    const char* data;
};

extern BSFixedString DAT_145a69458;

struct HolotapeForm
{
    uint8_t unk00[0x28];
    uint32_t flags;     // 28

    bool IsPlaying() const { return (flags >> 2) & 1; }
};

struct HolotapeInstance
{
    HolotapeForm* FUN_14056ea70();
};

struct PlayerCharacter
{
    bool FUN_140eb99d0(bool force);

    uint8_t unk000[0xA40];
    HolotapeInstance* holotape;     // A40
};

extern PlayerCharacter* DAT_145aa4388;

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void SetDirty();

    uint64_t unk08;
    uint64_t unk10;
    bool value;     // 18
};

struct PipboyEntry
{
    const char* key;
    PipboyValue* value;
    PipboyEntry* next;
};

struct PipboyIterator
{
    PipboyIterator(PipboyEntry* e) : entry(e) {}
    PipboyEntry* entry;
};

struct PipboyMemberTable
{
    uint32_t unk00;             // 00
    uint32_t capacity;          // 04
    uint32_t free;              // 08
    uint32_t good;              // 0C
    PipboyEntry* sentinel;      // 10
    uint64_t unk18;             // 18
    PipboyEntry* entries;       // 20

    PipboyIterator Find(const BSFixedString& key)
    {
        uint32_t hash;
        FUN_141b10830(hash, key.data, 0);
        PipboyEntry* found = 0;
        if (entries)
        {
            PipboyEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key.data)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return PipboyIterator(found);
    }
};

struct PipboyObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PipboyMemberTable members;  // 20
};

struct HolotapeStateSink
{
    void* vtable;           // 00
    uint64_t unk08;         // 08
    uint64_t unk10;         // 10
    uint64_t unk18;         // 18
    PipboyObject* object;   // 20

    int FUN_140c0d200(const void* event, void* source);
};

inline HolotapeForm* GetHolotapeForm()
{
    HolotapeInstance* holotape = DAT_145aa4388->holotape;
    return holotape->FUN_14056ea70();
}

int HolotapeStateSink::FUN_140c0d200(const void*, void*)
{
    bool playing;
    if (DAT_145aa4388->holotape && DAT_145aa4388->FUN_140eb99d0(false) && !GetHolotapeForm()->IsPlaying())
        playing = true;
    else
        playing = false;
    PipboyObject* root = object;
    PipboyValue* entry = 0;
    PipboyIterator it = root->members.Find(DAT_145a69458);
    if (it.entry)
        entry = it.entry->value;
    if (entry->value != playing)
    {
        entry->value = playing;
        entry->SetDirty();
    }
    return 0;
}
}   // namespace f4m_140c0d200

// @f4 0x140c0d2f0
namespace f4m_140c0d2f0 {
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

template <class T>
class BSTEventSource {
public:
    uint64_t unk00;
};

template <class T>
class BSTEventSink {
public:
    virtual void v0();
    virtual BSEventNotifyControl ProcessEvent(const T& rEvent, BSTEventSource<T>* apSource) = 0;
};

class BGSInventoryItem {
public:
    struct Form {
        uint64_t unk00;
        uint64_t unk08;
        uint32_t unk10;
        uint32_t uiFormID;
    };
    Form* pObject;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& aHandle) const;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t aData, uint32_t aSize);
}

extern uint32_t DAT_145aa4390;
extern BGSInventoryInterface* DAT_1458d4980;

void FUN_140c05110(void* apThis);
void FUN_140c05130(void* apThis);

class PipboyDataGroup {
public:
    virtual void v0();
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;
};

struct ItemEntryMap {
    struct Entry {
        uint32_t key;
        uint32_t unk04;
        void* value;
        Entry* pNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    Entry* pSentinel;
    uint64_t unk20;
    Entry* pEntries;

    inline Entry* GetBucket(uint32_t aHash) const {
        if (!pEntries) {
            return 0;
        }
        return &pEntries[aHash & (uiSize - 1)];
    }
};

class PipboyInventoryData
    : public PipboyDataGroup
    , public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    ItemEntryMap ItemEntries;

private:
    void RepopulateItem(const BGSInventoryItem* apItem);

protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& rEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apSource);
};

// src: PC_PDB_2019 0x140c0d2f0
BSEventNotifyControl PipboyInventoryData::ProcessEvent(const BGSInventoryItemEvent::Event& rEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apSource) {
    (void)apSource;
    if (rEvent.hOwner == DAT_145aa4390) {
        FUN_140c05110(this);
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(rEvent.hItem);
        if (item) {
            uint32_t key = item->pObject->uiFormID;
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, key, 0);
            ItemEntryMap::Entry* entry = ItemEntries.GetBucket(hash);
            if (entry && entry->pNext) {
                do {
                    if (entry->key == key) {
                        RepopulateItem(item);
                        break;
                    }
                    entry = entry->pNext;
                    if (!entry) {
                        break;
                    }
                } while (entry != ItemEntries.pSentinel);
            }
        }
        FUN_140c05130(this);
    }
    return kContinue;
}
}   // namespace f4m_140c0d2f0

// @f4 0x140c0d760
namespace f4m_140c0d760 {
void FUN_140c10fa0(char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140c0d760(char* arg0)
{
    FUN_140c10fa0((arg0 - 0xE0), 0x2B);
    FUN_140c10fa0((arg0 - 0xE0), 0x1D);
    FUN_140c10fa0((arg0 - 0xE0), 0x30);
    FUN_140c10fa0((arg0 - 0xE0), 0x2C);
    return 0;
}
}   // namespace f4m_140c0d760

// @f4 0x140c0d7b0
namespace f4m_140c0d7b0 {
// src: PC_PDB_2019 0x140c0d7b0

// The form whose ID keys the inventory data.
class TESForm {
public:
    uint8_t unk00[0x14];
    uint32_t formID;      // 0x14
};

class BGSInventoryItem {
public:
    class Stack;

    TESForm* form;        // 0x00
};

class BGSInventoryItem::Stack {
public:
    uint8_t unk00[0x18];
};

// A scatter table's owner.
struct Owner_140b99210 {
};

class PipboyObject : public Owner_140b99210 {
public:
    uint8_t unk00[0x10];
};

template <class T>
class PipboyPrimitiveValue {
public:
    T value;
};

class PipboyArray {
public:
    template <class T>
    PipboyPrimitiveValue<T>& CreateElement(T value);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& result, uint32_t value, uint32_t seed);
}

void* ScatterTableFindValue_140b99210(Owner_140b99210* owner, const uint64_t& key);

extern uint64_t DAT_145a69380;

struct PipboyHashEntry {
    uint32_t key;              // 0x00
    uint32_t unk04;            // 0x04
    uint64_t unk08;            // 0x08
    PipboyHashEntry* next;     // 0x10
};

class PipboyHashTable {
public:
    __forceinline PipboyHashEntry* FindEntry(const BGSInventoryItem* apInventoryItem)
    {
        uint32_t key = apInventoryItem->form->formID;
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);

        if (!data)
            return 0;

        size_t index = static_cast<size_t>(mask - 1) & crc;
        PipboyHashEntry* entry = &data[index];
        if (!entry)
            return 0;
        if (!entry->next)
            return 0;

        do
        {
            if (entry->key == key)
                return entry;
            entry = entry->next;
        } while (entry && entry != end);
        return 0;
    }

    uint8_t unk000[0xfc];
    uint32_t mask;             // 0xfc
    uint8_t unk100[4];
    PipboyHashEntry* end;      // 0x108
    uint8_t unk110[8];
    PipboyHashEntry* data;     // 0x118
};

class PipboyInventoryData {
private:
    struct StackEntry {
        PipboyObject* object;      // 0x00
    };

    void AddItemToData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID);
    void CreateItemInData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID);
    StackEntry* GetMergeableStackEntry(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack);
    void UpdateMergeableData(const BGSInventoryItem::Stack* apStack, PipboyObject* apObject);

    PipboyHashTable m_HashTable;
};

void PipboyInventoryData::AddItemToData(const BGSInventoryItem* apInventoryItem, const BGSInventoryItem::Stack* apStack, uint32_t auiStackID)
{
    if (!m_HashTable.FindEntry(apInventoryItem))
    {
        CreateItemInData(apInventoryItem, apStack, auiStackID);
        return;
    }

    m_HashTable.FindEntry(apInventoryItem);

    StackEntry* entry = GetMergeableStackEntry(apInventoryItem, apStack);
    if (!entry)
    {
        CreateItemInData(apInventoryItem, apStack, auiStackID);
        return;
    }

    PipboyArray* array = static_cast<PipboyArray*>(ScatterTableFindValue_140b99210(entry->object, DAT_145a69380));
    array->CreateElement(auiStackID);
    UpdateMergeableData(apStack, entry->object);
}
}   // namespace f4m_140c0d7b0

// @f4 0x140c0d900
namespace f4m_140c0d900 {
struct BSFixedString {
  const char *data;
};
class PipboyValue {
public:
  PipboyValue(PipboyValue *parent) throw();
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
  __forceinline PipboyPrimitiveValue(PipboyValue *owner, T initial) throw()
      : PipboyValue(owner), value(initial) {}
  void Set(T v) {
    if (value != v) {
      value = v;
      ValueChanged();
    }
  }
  T value;
};
struct PipboyObject : PipboyValue {};
class PipboyArray : public PipboyValue {
public:
  PipboyArray(PipboyValue *owner);
};


extern void FUN_141b10830(unsigned &aiCRC, unsigned __int64 auiData,
                          unsigned aInitialValue);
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

class TESBoundObject {
public:
  char formData[0x14];
  int formID;
};
class BGSInventoryItem {
public:
  class Stack;
  TESBoundObject *object;
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &h) throw() { this->bits = h.bits; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESObjectREFR {
public:
  ObjectHandle GetHandle() throw();
};
namespace InventoryInterface {
class Handle {
public:
  Handle(ObjectHandle, TESBoundObject *) throw();
  unsigned id;
};
} // namespace InventoryInterface
extern TESObjectREFR *DAT_145aa4388;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *) throw();
static __forceinline void *Allocate(size_t bytes) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450((char *)&DAT_1438cc980, &DAT_1438cce00);
  return DAT_1438cc980.Allocate(bytes, 0, false);
}
struct StackEntry {
  PipboyObject *object;
  InventoryInterface::Handle handle;
  StackEntry(ObjectHandle owner, TESBoundObject *obj) throw()
      : object(0), handle(owner, obj) {}
};
struct ItemEntry {
  void *first;
  ItemEntry() throw() : first(0) {}
};
extern bool FUN_140c19760(ItemEntry *, StackEntry *const &) throw();
struct ItemSlot {
  int key;
  ItemEntry *value;
  ItemSlot *next;
};
class ItemKernel;
struct PreviousValueHandler {};
extern bool FUN_140c17660(ItemKernel *, ItemSlot *, unsigned, const int &,
                          ItemEntry *const &, PreviousValueHandler &) throw();
extern void FUN_140c1b870(ItemKernel *) throw();
extern void FUN_141b107a0(unsigned &, unsigned, unsigned) throw();
class ItemKernel {
public:
  unsigned flags, capacity, freeCount, lastFree;
  ItemSlot *sentinel;
  void *allocator;
  ItemSlot *entries;
  __forceinline ItemSlot *Find(int key) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    ItemSlot *match = 0;
    if (entries) {
      ItemSlot *slot = entries + (hash & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key) {
            match = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    return match;
  }
  __forceinline void SetAt(const int &key, ItemEntry *const &value) {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    unsigned hashValue = hash;
    PreviousValueHandler handler;
    while (!FUN_140c17660(this, entries, hashValue, key, value, handler))
      FUN_140c1b870(this);
  }
};
extern char DAT_145a69310;
extern int FUN_140c18df0(void *, PipboyObject *, PipboyObject *) throw();
extern bool FUN_141b10e10(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          void *, unsigned, unsigned, unsigned) throw();
class SortedObjectArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  static __forceinline int Compare(PipboyObject *const &lhs,
                                   PipboyObject *const &rhs) {
    return FUN_140c18df0(&DAT_145a69310, lhs, rhs);
  }
  __forceinline int InsertSorted(PipboyObject *const &value) {
    int index = -1;
    if (!size)
      index = 0;
    else {
      int low = 0, high = size - 1;
      while (low <= high && index == -1) {
        int mid = low + ((high - low) >> 1);
        int result = Compare(
            value,
            static_cast<PipboyObject **>(data)[static_cast<unsigned>(mid)]);
        if (result > 0)
          low = mid + 1;
        else if (result < 0)
          high = mid - 1;
        else
          index = mid;
      }
      if (index == -1)
        index = low;
    }
    if (index != -1) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
      if (FUN_141b10e10(this, f, data, capacity, index, sizeof(value)))
        new (static_cast<PipboyObject **>(data) + static_cast<unsigned>(index))
            PipboyObject *(value);
    }
    return index;
  }
};
class PipboyInventoryData {
  char dataGroup[0xe8];
  PipboyObjectBody *rInventoryObject;
  void *itemTableState;
  ItemKernel ItemEntries;
  char InvComponents[0x30];
  SortedObjectArray SortedItems;
  void CreateItemInData(const BGSInventoryItem *,
                        const BGSInventoryItem::Stack *, unsigned);
};
extern PipboyArray *FUN_140c10240(PipboyInventoryData *,
                                  const BGSInventoryItem *) throw();
extern PipboyObject &FUN_140c152f0(PipboyArray *) throw();
extern void FUN_140c0de10(PipboyInventoryData *,
                          const BGSInventoryItem *) throw();
extern void FUN_140c0df50(PipboyInventoryData *, const BGSInventoryItem *,
                          const BGSInventoryItem::Stack *, PipboyObject *,
                          const unsigned &, unsigned) throw();
extern unsigned FUN_140c47b10(const PipboyValue *) throw();
extern void FUN_140c04780(PipboyArray *, PipboyValue *, int) throw();
extern BSFixedString DAT_145a69468, DAT_145a694a8, DAT_145a694b8, DAT_145a694b0,
    DAT_145a694c0;
extern TESBoundObject *DAT_1459dcbb0, *DAT_1459dcc20;
extern PipboyPrimitiveValue<unsigned> *
FUN_140b8acf0(PipboyObject *, const BSFixedString &) throw();
extern PipboyPrimitiveValue<bool> *FUN_140b99330(PipboyObject *,
                                                 const BSFixedString &) throw();

// src: PC_PDB_2019 0x140c0d900
void PipboyInventoryData::CreateItemInData(
    const BGSInventoryItem *apInventoryItem,
    const BGSInventoryItem::Stack *apStack, unsigned auiStackID) {
  PipboyObject *value = &FUN_140c152f0(FUN_140c10240(this, apInventoryItem));
  void *storage = Allocate(sizeof(StackEntry));
  StackEntry *pnewStackEntry =
      storage
          ? new (storage)
                StackEntry(DAT_145aa4388->GetHandle(), apInventoryItem->object)
          : 0;
  pnewStackEntry->object = value;
  int formID = apInventoryItem->object->formID;
  {
    ItemEntry *pnewItemEntry;
    bool existing;
    {
      StackEntry *listValue = pnewStackEntry;
      if (ItemEntries.Find(formID)) {
        ItemEntry *pexistingItemEntry;
        ItemSlot *slot = ItemEntries.Find(apInventoryItem->object->formID);
        if (slot)
          pexistingItemEntry = slot->value;
        FUN_140c19760(pexistingItemEntry, listValue);
        existing = true;
      } else {
        pnewItemEntry = new (Allocate(sizeof(ItemEntry))) ItemEntry;
        FUN_140c19760(pnewItemEntry, listValue);
        existing = false;
      }
    }
    if (!existing) {
      int key = apInventoryItem->object->formID;
      ItemEntries.SetAt(key, pnewItemEntry);
    }
  }
  FUN_140c0de10(this, apInventoryItem);
  FUN_140c0df50(this, apInventoryItem, apStack, value,
                pnewStackEntry->handle.id, auiStackID);
  PipboyArray *array =
      static_cast<PipboyArray *>(rInventoryObject->members.Get(DAT_145a69468));
  int index = SortedItems.InsertSorted(value);
  unsigned id = FUN_140c47b10(value);
  PipboyPrimitiveValue<unsigned> *primitive =
      new (Allocate(sizeof(PipboyPrimitiveValue<unsigned>)))
          PipboyPrimitiveValue<unsigned>(array, id);
  FUN_140c04780(array, primitive, index);
  if (apInventoryItem->object->formID == DAT_1459dcbb0->formID) {
    PipboyPrimitiveValue<unsigned> *selected =
        FUN_140b8acf0(rInventoryObject, DAT_145a694a8);
    selected->Set(FUN_140c47b10(value));
    FUN_140b99330(rInventoryObject, DAT_145a694b8)->Set(true);
  }
  if (apInventoryItem->object->formID == DAT_1459dcc20->formID) {
    PipboyPrimitiveValue<unsigned> *selected =
        FUN_140b8acf0(rInventoryObject, DAT_145a694b0);
    selected->Set(FUN_140c47b10(value));
    FUN_140b99330(rInventoryObject, DAT_145a694c0)->Set(true);
  }
}
}   // namespace f4m_140c0d900

// @f4 0x140c0de10
namespace f4m_140c0de10 {
struct BGSComponent;
class PipboyInventoryData;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

typedef BSTTuple<BGSComponent*, uint32_t> ComponentEntry;

class TESObjectMISC : public TESBoundObject
{
public:
    char pad1b[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

class BGSInventoryItem
{
public:
    uint32_t SumStackCounts() const;

    TESBoundObject* pObject;
    void* spStackData;
};

struct lambda_7659d2c78939f22cee978fc47b83666e
{
    PipboyInventoryData* pThis;
    uint32_t* pItemCount;
    const BGSInventoryItem** ppInventoryItem;

    lambda_7659d2c78939f22cee978fc47b83666e(PipboyInventoryData* apThis, uint32_t& arItemCount, const BGSInventoryItem*& arInventoryItem)
        : pThis(apThis), pItemCount(&arItemCount), ppInventoryItem(&arInventoryItem)
    {
    }

    int operator()(const BGSComponent* apComponent, uint32_t auiCount) const;
};

template <class F>
void ForEachComponent(BSTArray<ComponentEntry>* apComponents, const F& arFunctor)
{
    if (apComponents)
    {
        ComponentEntry* it = apComponents->begin();
        ComponentEntry* last = apComponents->end();
        for (; it != last; ++it)
        {
            if (!arFunctor(it->first, it->second))
                break;
        }
    }
}

class PipboyInventoryData
{
public:
    void AddComponents(const BGSInventoryItem* apInventoryItem);
};

// src: PC_PDB_2019 0x140c0de10
void PipboyInventoryData::AddComponents(const BGSInventoryItem* apInventoryItem)
{
    if (apInventoryItem->pObject->formType == 0x23)
    {
        uint32_t itemCount = apInventoryItem->SumStackCounts();
        BSTArray<ComponentEntry>* pComponents = static_cast<TESObjectMISC*>(apInventoryItem->pObject)->pComponents;
        ForEachComponent(
            pComponents,
            lambda_7659d2c78939f22cee978fc47b83666e(this, itemCount, apInventoryItem));
    }
}
}   // namespace f4m_140c0de10

// @f4 0x140c0deb0
namespace f4m_140c0deb0 {
struct BGSComponent;
class PipboyInventoryData;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;
};

class TESBoundObject : public TESForm
{
};

typedef BSTTuple<BGSComponent*, uint32_t> ComponentEntry;

class TESObjectMISC : public TESBoundObject
{
public:
    char pad1b[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

class BGSInventoryItem
{
public:
    uint32_t SumStackCounts() const;

    TESBoundObject* pObject;
    void* spStackData;
};

struct lambda_4ac3eecd5200524db0fa507f046e3eae
{
    PipboyInventoryData* pThis;
    uint32_t* pItemCount;
    const BGSInventoryItem** ppInventoryItem;

    lambda_4ac3eecd5200524db0fa507f046e3eae(PipboyInventoryData* apThis, uint32_t& arItemCount, const BGSInventoryItem*& arInventoryItem)
        : pThis(apThis), pItemCount(&arItemCount), ppInventoryItem(&arInventoryItem)
    {
    }

    int operator()(const void* apComponent, uint32_t auiCount) const;
};

template <class F>
void ForEachComponent(BSTArray<ComponentEntry>* apComponents, const F& arFunctor)
{
    if (apComponents)
    {
        ComponentEntry* it = apComponents->begin();
        ComponentEntry* last = apComponents->end();
        for (; it != last; ++it)
        {
            if (!arFunctor(it->first, it->second))
                break;
        }
    }
}

class PipboyInventoryData
{
public:
    void AddComponents_140c0deb0(const BGSInventoryItem* apInventoryItem);
};

void PipboyInventoryData::AddComponents_140c0deb0(const BGSInventoryItem* apInventoryItem)
{
    if (apInventoryItem->pObject->formType == 0x23)
    {
        uint32_t itemCount = apInventoryItem->SumStackCounts();
        BSTArray<ComponentEntry>* pComponents = static_cast<TESObjectMISC*>(apInventoryItem->pObject)->pComponents;
        ForEachComponent(
            pComponents,
            lambda_4ac3eecd5200524db0fa507f046e3eae(this, itemCount, apInventoryItem));
    }
}
}   // namespace f4m_140c0deb0
