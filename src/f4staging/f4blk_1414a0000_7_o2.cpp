// src/f4staging/f4blk_1414a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1414a7010
namespace f4m_1414a7010 {
namespace BSResource {
enum ErrorCode { Success, NotFound, Busy = 6 };
struct ID {
  unsigned file, extension, directory;

  unsigned __int64 fileKey() const {
    return (static_cast<unsigned __int64>(extension) << 32) | file;
  }
};
struct EntryBase;
struct Cursor;
} // namespace BSResource
using namespace BSResource;
extern BSFixedString *FUN_141b41ca0(BSFixedString *) throw();
extern BSFixedString *FUN_141b41e40(BSFixedString *, BSFixedString *) throw();
extern BSFixedString *FUN_141b41d70(BSFixedString *,
                                    const BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct OwnedFixedString {
  BSFixedString value;
  explicit OwnedFixedString(const BSFixedString &src) {
    FUN_141b41d70(&value, &src);
  }
  explicit OwnedFixedString(BSFixedString &&other) {
    FUN_141b41e40(&value, &other);
  }
  ~OwnedFixedString() { FUN_141b41e60(&value); }
};
struct EntryQueue {
  char queue[24];
};
extern void FUN_140005280(EntryQueue *, EntryBase *) throw();

namespace BShkbHkxDB {
struct DBTraits {
  struct ArgsType {
    bool *pLoadedToken;
    OwnedFixedString DBDataType;
    ArgsType(const BSFixedString &kind) : pLoadedToken(0), DBDataType(kind) {
      if (pLoadedToken)
        *pLoadedToken = false;
    }
  };
};
} // namespace BShkbHkxDB
typedef BShkbHkxDB::DBTraits::ArgsType RequestArgs;
struct Cache {
  char table[24];
};
struct EntryDBBase {
  char entryDB[0x80];
  Cache ECache;
  char cacheStorage[0x22600 - 0x80 - sizeof(Cache)];
  struct {
    EntryQueue Buckets[32];
    volatile unsigned uiStep;
    void Push(EntryBase *entry, unsigned delay) {
      delay += uiStep;
      delay &= 31;
      FUN_140005280(&Buckets[delay], entry);
    }
  } ReleaseQueue;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
};
extern EntryDB *DAT_1438ccfd0;
extern bool FUN_141b6e100(EntryBase *) throw();

struct Handle {
  EntryBase *pEntry;
  Handle() : pEntry(0) {}
  Handle(Handle &&other) throw() : pEntry(other.pEntry) { other.pEntry = 0; }
  static void Release(EntryBase *pEntry) {
    if (pEntry) {
      EntryDB *db = DAT_1438ccfd0;
      if (FUN_141b6e100(pEntry))
        db->base.ReleaseQueue.Push(pEntry, 31);
    }
  }
  ~Handle() throw() { Release(pEntry); }
  void adopt(EntryBase *next) {
    EntryBase *old = pEntry;
    pEntry = next;
    Release(old);
  }
  void reset(EntryBase *value) {
    if (value != pEntry) {
      EntryBase *old = pEntry;
      pEntry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  OwnedFixedString name;
  unsigned nextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n) throw()
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), nextBusy(~0u) {}
  HandleEntry(HandleEntry &&other) throw()
      : handle(static_cast<Handle &&>(other.handle)),
        name(static_cast<BSFixedString &&>(other.name.value)),
        nextBusy(other.nextBusy) {
    other.nextBusy = ~0u;
  }
};

struct HandleArray {
  unsigned capacity;
  union {
    char local[48];
    HandleEntry *heap;
  } storage;
  BSTArrayBase count;
  HandleEntry *data() {
    return capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(storage.local)
               : storage.heap;
  }
};
extern void FUN_141b715e0(Cursor *) throw();
struct Reader {
  Cursor *cursor;
  ~Reader() throw() { FUN_141b715e0(cursor); }
};

extern Reader FUN_141b71700() throw();
extern bool FUN_141b72000(Cursor *, const ID &) throw();
struct CursorInitializer {
  Reader &reader;
  explicit CursorInitializer(Reader &r) : reader(r) {}
};
extern EntryBase *FUN_1414a8100(void *, const ID &,
                                const CursorInitializer &) throw();
extern ErrorCode FUN_141b6d750(void *, EntryBase *, int &, unsigned) throw();
extern ErrorCode FUN_1414ad1e0(void *, const char *, EntryBase *, unsigned,
                               const RequestArgs &) throw();

extern unsigned FUN_1414ab600(HandleArray *, HandleEntry &&) throw();
extern void (*DAT_1436d8c38)();

extern EntryBase *FUN_1414a7d70(Cache *, const ID &,
                                void (*)(const EntryBase &)) throw();
extern EntryBase *FUN_1414ab340(Cache *, const ID &) throw();
extern void FUN_1414ac970(const EntryBase &);
extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x73; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
namespace BShkbHkxDB {
class QueuedHandles {
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  static __forceinline ErrorCode
  RequestEntry(EntryDBBase *db, const char *name, EntryBase *entry,
               const RequestArgs &arArgs, Handle &h, unsigned requestPriority) {
    int action = 0;
    ErrorCode requested = FUN_141b6d750(db, entry, action, requestPriority);
    h.adopt(entry);
    if (action == 1)
      requested = FUN_1414ad1e0(db, name, entry, requestPriority, arArgs);
    return requested;
  }
  static __forceinline ErrorCode request(EntryDBBase *db, const char *name,
                                         const RequestArgs &arArgs, Handle &h,
                                         unsigned requestPriority,
                                         bool allowSearch,
                                         const ID &aID) throw() {
    ErrorCode result = NotFound;
    EntryBase *entry;
    if (allowSearch)
      entry = FUN_1414a7d70(&db->ECache, aID, FUN_1414ac970);
    else if (!(entry = FUN_1414ab340(&db->ECache, aID))) {
      Reader reader = FUN_141b71700();
      if (FUN_141b72000(reader.cursor, aID))
        entry = FUN_1414a8100(&db->ECache, aID, CursorInitializer(reader));
    }
    if (entry) {
      if (entry == h.pEntry)
        h.reset(0);
      result = RequestEntry(db, name, entry, arArgs, h, requestPriority);
      if (result == Busy)
        DAT_1436d8c38();
    }
    return result;
  }
  __forceinline unsigned addHandle(Handle &h, BSFixedString &&name) throw() {
    return FUN_1414ab600(&HandlesA,
                         HandleEntry(static_cast<Handle &&>(h),
                                     static_cast<BSFixedString &&>(name)));
  }
  __forceinline void addReady(Handle &h, BSFixedString &&name) throw() {
    if (h.pEntry)
      addHandle(h, static_cast<BSFixedString &&>(name));
  }
  __forceinline void addBusy(Handle &h, BSFixedString &&name) throw() {
    if (h.pEntry) {
      unsigned index = FUN_1414ab600(
          &HandlesA, HandleEntry(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name)));
      ++uiBusyCount;
      HandlesA.data()[index].nextBusy = BusyList;
      BusyList = index;
    }
  }

public:
  bool AddRequest(const ID &arID, bool abAllowSearch,
                  const BSFixedString &arDBDataType);
};

} // namespace BShkbHkxDB
// src: PC_PDB_2019 0x1414a7010
bool BShkbHkxDB::QueuedHandles::AddRequest(const ID &arID, bool abAllowSearch,
                                           const BSFixedString &arDBDataType) {
  MemoryContext context;
  bool accepted = true;
  Handle h;
  RequestArgs args(arDBDataType);
  unsigned requestPriority = priority;
  ErrorCode result = NotFound;
  if (arID.fileKey() || arID.directory)
    result = request(&DAT_1438ccfd0->base, 0, args, h, requestPriority,
                     abAllowSearch, arID);
  if (result != Success && result != Busy)
    h.reset(0);
  switch (result) {
  case Success: {
    BSFixedString storage;
    addReady(h, static_cast<BSFixedString &&>(*FUN_141b41ca0(&storage)));
    FUN_141b41e60(&storage);
    break;
  }
  case Busy: {
    BSFixedString storage;
    addBusy(h, static_cast<BSFixedString &&>(*FUN_141b41ca0(&storage)));
    FUN_141b41e60(&storage);
    break;
  }
  default:
    accepted = false;
  }
  return accepted;
}
}   // namespace f4m_1414a7010

// @f4 0x1414a7990
namespace f4m_1414a7990 {
class BSFixedString;
class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy> class BSStringT {
    T buffer[N];
    T *pString;
    unsigned short sLen, sMaxLen;

public:
    BSStringT(const char *apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    bool Set(const char *apString, unsigned __int64 auiMaxLen);
    const char *c_str() const { return pString ? pString : ""; }
    unsigned int Length() const {
        return sLen == 65535 ? unsigned(strlen(pString)) : sLen;
    }
    void SetAt(unsigned __int64 auiIndex, T aChar) {
        if (pString && auiIndex < Length())
            pString[auiIndex] = aChar;
    }
};

extern const BSFixedString DAT_145adfad8;

class BShkbHkxDB {
public:
    class QueuedHandles {
    public:
        bool AddRequest(const char *apNameText, bool abAllowSearch, const BSFixedString &arDBDataType);
        bool AddhkxRequestExtensionFixed(const char *apFilename);
    };
};

// src: PC_PDB_2019 0x1414a7990
bool BShkbHkxDB::QueuedHandles::AddhkxRequestExtensionFixed(const char *apFilename) {
    BSStringT<char, 260, FixedLengthMemoryManagementPol> filenameToRequest(apFilename);
    if (filenameToRequest.Length())
        filenameToRequest.SetAt((unsigned __int64)filenameToRequest.Length() - 1, 't');
    bool result = AddRequest(filenameToRequest.c_str(), false, DAT_145adfad8);
    if (filenameToRequest.Length())
        filenameToRequest.SetAt((unsigned __int64)filenameToRequest.Length() - 1, 'x');
    if (!result)
        result = AddRequest(filenameToRequest.c_str(), false, DAT_145adfad8);
    return result;
}
}   // namespace f4m_1414a7990

// @f4 0x1414a7b30
namespace f4m_1414a7b30 {
extern volatile long DAT_145fff094;
extern volatile long DAT_145fff098;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BShkbHkxDB {
class QueuedHandles {
public:
    virtual void GenerateKey();
    QueueKey key;
};
}

// src: PC_PDB_2019 0x1414a7b30
void BShkbHkxDB::QueuedHandles::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&DAT_145fff094);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&DAT_145fff098);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace f4m_1414a7b30

// @f4 0x1414a7b80
namespace f4m_1414a7b80 {
struct Object;

struct Object
{
	char pad00[0xd0];
	unsigned __int64 ud0;
	unsigned __int64 ud8;
};



void FUN_1414a7b80(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->ud0 = auiArg1;
	apThis->ud8 = auiArg2;
}
}   // namespace f4m_1414a7b80

// @f4 0x1414a7ba0
namespace f4m_1414a7ba0 {
class IAnimationGraphManagerLoadingTask;

void FUN_1414a7ba0(IAnimationGraphManagerLoadingTask*)
{
}
}   // namespace f4m_1414a7ba0

// @f4 0x1414a7bb0
namespace f4m_1414a7bb0 {
struct Callable
{
    virtual void unknown000();
};

struct Owner
{
    uint8_t unknown000[0xd0];
    Callable* target;
    void (*callback)(Callable*);
};

void FUN_1414a7bb0(Owner* owner)
{
    void (*callback)(Callable*) = owner->callback;
    if (callback != NULL)
        callback(owner->target);
}
}   // namespace f4m_1414a7bb0

// @f4 0x1414a7bd0
namespace f4m_1414a7bd0 {
struct Object_1414a7bd0 {
    uint8_t unk00[0x78]; 
    uint32_t flag;       
};

void FUN_1414a88d0(Object_1414a7bd0* self, void* arg);

bool FUN_1414a7bd0(Object_1414a7bd0* self)
{
    void* local;
    FUN_1414a88d0(self, &local);
    self->flag = 0;
    return true;
}
}   // namespace f4m_1414a7bd0

// @f4 0x1414a7c10
namespace f4m_1414a7c10 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1414a7c10(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1414a7c10

// @f4 0x1414a7c80
namespace f4m_1414a7c80 {
struct ManagedObject
{
    void* dispatch;
    uint32_t references;
    volatile uint32_t state;
};

struct ObjectRegistry;
struct ObjectManager
{
    ObjectRegistry* GetRegistry()
    {
        const size_t registryOffset = 0x100;
        return reinterpret_cast<ObjectRegistry*>(reinterpret_cast<char*>(this) + registryOffset);
    }
};

extern ObjectManager* DAT_1438ccfd0;
void FUN_1400041b0(ObjectRegistry* registry, ManagedObject* object);

bool FUN_1414a7c80(void* visitor, ManagedObject* const& entry)
{
    ManagedObject* object = entry;
    ObjectManager* manager = DAT_1438ccfd0;
    const uint32_t state = object->state & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->GetRegistry(), object);
        (void)object->state;
    }
    return true;
}
}   // namespace f4m_1414a7c80

// @f4 0x1414a7cd0
namespace f4m_1414a7cd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1414a7cd0(ManagedObject* const& object)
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
}   // namespace f4m_1414a7cd0

// @f4 0x1414a7d70
namespace f4m_1414a7d70 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager *, int *);
void *FUN_141b7db90(unsigned);
void FUN_141b7dbe0(void *);

template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange((long *)&value, desired, expected);
  }
  void releaseWriter(T desired) {
    _mm_mfence();
    _InterlockedExchange((long *)&value, desired);
  }
  void decrement() { _InterlockedDecrement((long *)&value); }
  void increment() { _InterlockedIncrement((long *)&value); }
};
struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
struct EntryBase;
void FUN_141b6cfb0(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { FUN_141b6cfb0(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class BSAnimationDBData;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BShkbHkxDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<BSAnimationDBData>,
    EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
extern ResourceEntry DAT_1436cb10c;
ResourceEntry **FUN_1414ae1e0(Cache *, const ID &, ResourceEntry *);
ResourceEntry *FUN_1414abd50(Cache *, const ID &);
void FUN_1414ad4e0(Cache *);

// src: PC_PDB_2019 0x1414a7d70
template <>
template <>
ResourceEntry *Cache::Acquire<void(const ResourceEntry &)>(
    const ID &arID, void (&arFunctor)(const ResourceEntry &)) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = FUN_1414ae1e0(this, arID, &DAT_1436cb10c);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &DAT_1436cb10c;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = FUN_1414abd50(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        FUN_1414ad4e0(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          FUN_141b7db90(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *old = ppTable[i];
        if (old && old != &DAT_1436cb10c)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      FUN_141b7dbe0(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace f4m_1414a7d70
