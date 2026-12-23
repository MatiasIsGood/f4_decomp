// src/f4staging/f4blk_140350000_c_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_48.h"
#include <intrin.h>
#include <new>

// @f4 0x14035c540
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_14035c540 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
template <class T> struct BSTAtomicValue {
  T value;
  unsigned compareExchange(T expected, T desired) {
    return _InterlockedCompareExchange(&value, desired, expected);
  }
  void decrement() { _InterlockedDecrement(&value); }
  void increment() { _InterlockedIncrement(&value); }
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
enum ErrorCode { Success, NotFound, Busy = 6 };
struct ID {
  unsigned uiFile, uiExt, uiDir;
  ID(const char *name);
  unsigned __int64 fileKey() const {
    return (static_cast<unsigned __int64>(uiExt) << 32) | uiFile;
  }
  bool operator==(const ID &other) const {
    return (fileKey() == other.fileKey()) & (uiDir == other.uiDir);
  }
};
// Only the ID and control word of a model entry are accessed here.
struct EntryBase {
  ID id;
  BSTAtomicValue<volatile long> Ctrl;
};

namespace SDirectory2 {
class Cursor;
}
using SDirectory2::Cursor;
} // namespace BSResource
namespace BSModelDB {
struct NameContext {
  char buffer[260];
  const char *name;
  NameContext(const char *);
  ~NameContext();
};
} // namespace BSModelDB
namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
struct DBTraits {
  struct ArgsType {
    int eLODFadeMult;
    unsigned uiLoadLevel;
    unsigned char flags;
    void *spOwner;
  };
};
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
using namespace BSResource;
using BGSCombinedCellGeometryDB::ModelDB::DBTraits;
// The release queue advances by one 24-byte entry queue per step.
struct EntryQueue {
  char queue[24];
};
extern void FUN_1400f04e0(EntryQueue *, EntryBase *);
extern EntryBase DAT_1436d4354;
struct Cache {
  BSTAtomicValue<volatile long> Ctrl;
  EntryBase **ppTable;
  unsigned TableSize;
  __forceinline void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value & 0x7fffffffu;
    unsigned observed = Ctrl.compareExchange(prior, prior + 1);
    while (observed != prior) {
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
      } else
        prior = observed;
      prior &= 0x7fffffffu;
      observed = Ctrl.compareExchange(prior, prior + 1);
    }
  }

  __forceinline EntryBase **findSlot(const ID &id) {
    EntryBase **result = 0;
    unsigned mask = TableSize - 1, i = id.uiFile & mask, left = TableSize;
    do {
      EntryBase **slot = ppTable + i;
      if (!*slot) {
        if (!result)
          result = slot;
        left = 1;
      } else if (*slot == &DAT_1436d4354) {
        if (!result)
          result = slot;
        i = (i * 5 + 1) & mask;
      } else if ((*slot)->id == id) {
        result = slot;
        left = 1;
      } else
        i = (i * 5 + 1) & mask;
    } while (--left);
    return result;
  }
  __forceinline EntryBase *find(const ID &id) {
    BSSafeSleep sleep;
    AcquireReadCtrl(sleep);
    EntryBase *e = 0;
    EntryBase **slot = findSlot(id);
    EntryBase *old = slot ? *slot : 0;
    if (old && old != &DAT_1436d4354 && old->id == id) {
      old->Ctrl.increment();
      e = old;
      _mm_mfence();
    }
    Ctrl.decrement();
    return e;
  }
};
// The request sees the database base, with the cache following its utility.
struct EntryDBBase {
  char entryDB[0x80];
  Cache cache;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x90700 - 0x100 - sizeof(EntryDBBase)];
  struct {
    EntryQueue queues[4];
    volatile unsigned step;
    void Push(EntryBase *e, unsigned delay) {
      delay += step;
      delay &= 3;
      FUN_1400f04e0(&queues[delay], e);
    }
  } releaseQueue;
};
extern EntryDB *DAT_1458d08a8;
extern bool FUN_141b6e100(EntryBase *);
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = DAT_1458d08a8;
      if (FUN_141b6e100(entry))
        db->releaseQueue.Push(entry, 3);
    }
  }
  ~Handle() { Release(entry); }
  void reset(EntryBase *value) {
    if (value != entry) {
      EntryBase *old = entry;
      entry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  BSFixedString name;
  unsigned NextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n)
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), NextBusy(~0u) {}
  HandleEntry(HandleEntry &&other)
      : handle(static_cast<Handle &&>(other.handle)),
        name(static_cast<BSFixedString &&>(other.name)),
        NextBusy(other.NextBusy) {
    other.NextBusy = ~0u;
  }
};
extern void *DAT_142c5bf48[], *DAT_142c496c8[];
struct HandleArray {
  // The high capacity bit selects the inline pair in the allocator buffer.
  struct Buffer {
    unsigned capacity;
    union {
      char local[48];
      HandleEntry *heap;
    } storage;
  };
  union {
    BSTSmallArrayHeapAllocator<48> allocator;
    Buffer buffer;
  };
  BSTArrayBase count;
  HandleEntry *data() {
    return buffer.capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(buffer.storage.local)
               : buffer.storage.heap;
  }
  __forceinline unsigned append(HandleEntry &&entry) {
    struct SmallArrayFunctor {
      void **vtable;
      BSTSmallArrayHeapAllocator<48> *allocator;
    } f = {DAT_142c5bf48, &allocator};
    unsigned i = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        buffer.capacity & 0x7fffffff, sizeof(HandleEntry));
    f.vtable = DAT_142c496c8;
    new (data() + i) HandleEntry(static_cast<HandleEntry &&>(entry));
    return i;
  }
};
extern unsigned FUN_1403676f0(HandleArray *, HandleEntry &&);
extern EntryBase *FUN_14035f7c0(Cache *, const ID &,
                                void (&)(const EntryBase &));
extern void FUN_14036c070(const EntryBase &);

extern void FUN_141b715e0(Cursor *);
// The directory returns a reader handle containing a single cursor.
struct Reader {
  Cursor *cursor;
  ~Reader() { FUN_141b715e0(cursor); }
};
extern Reader FUN_141b71700();
extern bool FUN_141b72000(Cursor &, const ID &);
// The initializer passed to the cache captures the reader by reference.
struct CursorInitializer {
  Reader &reader;
  explicit CursorInitializer(Reader &r) : reader(r) {}
};
extern EntryBase *FUN_14035fb50(Cache *, const ID &, const CursorInitializer &);
enum RequestAction { NoAction, QueueToStreamer };
extern ErrorCode FUN_141b6d750(const EntryDBBase *, EntryBase *,
                               RequestAction &, unsigned);
extern ErrorCode FUN_14036de30(EntryDBBase *, const char *, EntryBase *,
                               unsigned, const DBTraits::ArgsType &);
extern bool FUN_141c8eb60(const ID &);
extern void (*DAT_1436d8c38)();
namespace BGSCombinedCellGeometryDB {
namespace ModelDB {
class ResourceCollection {
protected:
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
};
class QueuedHandles : public ResourceCollection {
  static __forceinline ErrorCode request(EntryDBBase *db, const ID &aID,
                                         const DBTraits::ArgsType &arArgs,
                                         Handle &h, unsigned requestPriority,
                                         bool errorStream) {
    ErrorCode result = NotFound;
    EntryBase *e;
    if (errorStream)
      e = FUN_14035f7c0(&db->cache, aID, FUN_14036c070);
    else {
      e = db->cache.find(aID);
      if (!e) {
        Reader reader = FUN_141b71700();
        if (FUN_141b72000(*reader.cursor, aID)) {
          e = FUN_14035fb50(&db->cache, aID, CursorInitializer(reader));
        }
      }
    }
    if (e) {
      if (h.entry == e && h.entry)
        h.reset(0);
      RequestAction action = NoAction;
      result = FUN_141b6d750(db, e, action, requestPriority);
      h.reset(e);
      if (action == QueueToStreamer)
        result = FUN_14036de30(db, 0, e, requestPriority, arArgs);
      if (result == Busy)
        DAT_1436d8c38();
    }
    return result;
  }
  __forceinline unsigned addHandle(Handle &h, BSFixedString &&name) {
    return HandlesA.append(HandleEntry(static_cast<Handle &&>(h),
                                       static_cast<BSFixedString &&>(name)));
  }
  __forceinline void addReady(Handle &h, BSFixedString &&name) {
    if (h.entry)
      addHandle(h, static_cast<BSFixedString &&>(name));
  }
  __forceinline void addBusy(Handle &h, BSFixedString &&name) {
    if (h.entry) {
      unsigned index = FUN_1403676f0(
          &HandlesA, HandleEntry(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name)));
      ++uiBusyCount;
      HandlesA.data()[index].NextBusy = BusyList;
      BusyList = index;
    }
  }

public:
  ErrorCode AddRequest(const char *apNameText,
                       const DBTraits::ArgsType &arArgs);
};
// src: PC_PDB_2019 0x14035c540
ErrorCode QueuedHandles::AddRequest(const char *apNameText,
                                    const DBTraits::ArgsType &arArgs) {
  if (!apNameText || !*apNameText)
    return NotFound;
  BSModelDB::NameContext ctx(apNameText);
  ID id(ctx.name);
  Handle h;
  bool errorStream = false;
  ErrorCode result;
  do {
    result =
        request(&DAT_1458d08a8->base, id, arArgs, h, priority, errorStream);
    // Q14: A word-sized status keeps the callback and cache miss on the same
    // dispatch.
    const size_t status = result;
    if (status == Success || result == Busy) {
      if (status != Success) {
        addBusy(h, BSFixedString(ctx.name));
      } else {
        addReady(h, BSFixedString(ctx.name));
      }
      break;
    }
    if (errorStream || !(arArgs.flags & 4))
      break;
    errorStream = FUN_141c8eb60(id);
  } while (errorStream);
  return result;
}
} // namespace ModelDB
} // namespace BGSCombinedCellGeometryDB
}   // namespace f4m_14035c540
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
