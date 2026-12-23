// src/f4staging/f4blk_141310000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x141314120
namespace f4m_141314120 {
extern "C" void FUN_14270e710(void* a, void* b);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

struct SaveLoadInterface;

struct SaveLoadInterfaceVtbl {
    uint64_t pad[0xa0 / 8];
    void* (*getScriptObject)(SaveLoadInterface* self);
};

struct SaveLoadInterface {
    SaveLoadInterfaceVtbl* vtbl;
};

struct Relay {
    Table events;
};

void FUN_141314120(const Relay* relay, SaveLoadInterface* arSaveLoadInterface)
{
    TableIterator it = relay->events.begin();
    TableIterator last = relay->events.end();
    while (it != last) {
        SaveLoadInterfaceVtbl* vtbl = arSaveLoadInterface->vtbl;
        void* scriptObject = vtbl->getScriptObject(arSaveLoadInterface);
        FUN_14270e710(scriptObject, it.cur);
        ++it;
    }
}
}   // namespace f4m_141314120

// @f4 0x1413141d0
namespace f4m_1413141d0 {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  void *pStart;
  void *pEnd;
  char *pCurrent;
};
} // namespace BSStorageDefs
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
};
class BSStorage {
public:
  virtual ~BSStorage();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void FUN_vslot4();
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const void *apData);

  BSStorageDefs::ErrorCode WriteData(unsigned __int64 auiSize, const void *apData) {
    BSStorageDefs::ErrorCode eResult;
    if (UseStreamBuffer && upStreamBuffer) {
      eResult = PrepareStreamBuffer(auiSize);
      if (eResult == BSStorageDefs::kSuccess) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<unsigned int *>(pBuffer->pCurrent) = *static_cast<const unsigned int *>(apData);
        pBuffer->pCurrent += auiSize;
      }
    } else {
      eResult = Write(auiSize, apData);
    }
    return eResult;
  }

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
  BSIntrusiveRefCounted kRefCount;
  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSScript {
class Object;
class IVirtualMachine;
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
} // namespace BSScript

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

namespace GameScript {
namespace Internal {
// The map's value type (`anonymous namespace'::CustomEventTargets in the game).
class CustomEventTargets;
class CustomEventRelay : public BSIntrusiveRefCounted {
public:
  // The Save lambda's captures; its call operator is out of line (a lambda type cannot be named here).
  struct SaveEventFunctor {
    BSContainer::ForEachResult FUN_141315260(const BSFixedString &arEventName,
                                             const BSTSmartPointer<CustomEventTargets> &arspTargets) const;
    BSContainer::ForEachResult operator()(const BSFixedString &arEventName, const BSTSmartPointer<CustomEventTargets> &arspTargets) const {
      return FUN_141315260(arEventName, arspTargets);
    }
    bool *pbResult;
    const BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
    BSStorage *pStorage;
  };

  bool Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const;

  BSTHashMap<BSFixedString, BSTSmartPointer<CustomEventTargets> > EventsMap;
};

// src: PC_PDB_2019 0x1413141d0
bool CustomEventRelay::Save(BSStorage &arStorage, const BSScript::IVMSaveLoadInterface &aSaveLoadInterface) const {
  unsigned int uiCount = EventsMap.QSize();
  bool bResult = arStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bResult) {
    SaveEventFunctor kFunctor = {&bResult, &aSaveLoadInterface, &arStorage};
    EventsMap.ForEach(kFunctor);
  }
  return bResult;
}
} // namespace Internal
} // namespace GameScript
}   // namespace f4m_1413141d0

// @f4 0x141314310
namespace f4m_141314310 {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int FUN_140466520(Object* object, int count);

bool FUN_141314310(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = FUN_140466520(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace f4m_141314310

// @f4 0x141314b10
namespace f4m_141314b10 {
void FUN_141316e60(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_141314b10(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    FUN_141316e60((arg0 + 0x10), &out1);
}
}   // namespace f4m_141314b10

// @f4 0x141314b40
namespace f4m_141314b40 {
struct Params {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

int FUN_141315770(Params* p, uint64_t* key, uint64_t* value);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int FUN_141314b40(Table* table, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = a;
    p.b = b;
    p.c = c;
    p.d = d;
    p.e = e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = FUN_141315770(&p, &it.cur->key, &it.cur->value);
        ++it;
    }
    return result;
}
}   // namespace f4m_141314b40

// @f4 0x141314c20
namespace f4m_141314c20 {
// src: reasoned name. Visitor step adding a pointer key to a hash set (BSTScatterTable-style: hash = CRC-32 of the
// pointer): done at once when there is no set; otherwise inserts the key and reports done when the table's size
// (capacity - free count) is zero. Always continues.

struct KeyObject;

void FUN_141b10830(uint32_t* hash, const KeyObject* key, uint32_t seed);   // BSCRC32 of a pointer

struct PointerSetTable
{
    uint32_t unk00;
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08

    uint32_t size() const { return capacity - freeCount; }
    char unk0c[0x20 - 0x0c];
    void* entries;        // 20
};

bool FUN_1412f4d80(PointerSetTable* table, void* entries, uint32_t hash, KeyObject* const* key, char* inserted);

struct PointerSet
{
    char unk00[0x10];
    PointerSetTable table;   // 10
};

struct AddKeyToSetFunctor
{
    KeyObject* const* key;

    int operator()(void* unused, PointerSet*& set, bool& done) const;
};

int AddKeyToSetFunctor::operator()(void* unused, PointerSet*& set, bool& done) const
{
    done = set == 0;
    if (!done) {
        KeyObject* const* k = key;
        PointerSet* s = set;
        uint32_t hash;
        FUN_141b10830(&hash, *k, 0);
        char inserted;
        FUN_1412f4d80(&s->table, s->table.entries, hash, k, &inserted);
        done = set->table.size() == 0;
    }
    return 1;
}
}   // namespace f4m_141314c20
