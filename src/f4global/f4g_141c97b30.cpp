#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTSingletonImplicit.h"

namespace BSResource {
struct ID {
  unsigned uiFile, uiExt, uiDir;
};
namespace SDirectory2 {
class Cursor;
}
using SDirectory2::Cursor;
enum ErrorCode { Success, NotFound, Busy = 6 };
struct EntryBase;
} // namespace BSResource
using namespace BSResource;
// The cache exposes only entry pointers here. The queue stores one 24-byte
// header per step.
struct EntryQueue {
  char queue[24];
};
extern void FUN_1400f06c0(EntryQueue *, EntryBase *);
// The database passes its utility and cache subobjects separately to the
// request calls.
struct EntryDBBase {
  char utility[128];
  char cache[128];
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
  char cacheStorage[0x22700 - 0x100 - sizeof(EntryDBBase)];
  struct {
    EntryQueue Queues[64];
    volatile unsigned uiStep;
    void Push(EntryBase *entry, unsigned delay) {
      delay += uiStep;
      delay &= 63;
      FUN_1400f06c0(&Queues[delay], entry);
    }
  } releaseQueue;
};
extern EntryDB *DAT_1458d0800;
extern bool FUN_141b6e100(EntryBase *);
// A texture handle owns one entry and defers release through the database.
struct Handle {
  EntryBase *entry;
  Handle() : entry(0) {}
  Handle(Handle &&other) : entry(other.entry) { other.entry = 0; }
  static void Release(EntryBase *entry) {
    if (entry) {
      EntryDB *db = DAT_1458d0800;
      if (FUN_141b6e100(entry))
        db->releaseQueue.Push(entry, 63);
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
  ::Handle Handle;
  BSFixedString Name;
  unsigned NextBusy;
  HandleEntry(::Handle &&h, BSFixedString &&n)
      : Handle(static_cast<::Handle &&>(h)),
        Name(static_cast<BSFixedString &&>(n)), NextBusy(~0u) {}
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
namespace BSTextureDB {
struct TextureIDs {
  ID DDSID, DDXID, BTXID, EmptyID;
};
} // namespace BSTextureDB
extern ErrorCode FUN_141c984c0(Handle &, const ID &, bool, unsigned, unsigned,
                               bool);
extern void FUN_140cb9e00(const EntryBase &);
extern EntryBase *FUN_140cb2a20(void *, const ID &,
                                void (&)(const EntryBase &));
extern EntryBase *FUN_140cb7e50(void *, const ID &);
extern void FUN_141b715e0(Cursor *);
// The directory returns a single cursor with ownership of the reader lock.
struct Reader {
  Cursor *cursor;
  ~Reader() { FUN_141b715e0(cursor); }
};
extern Reader FUN_141b71700();
extern bool FUN_141b72000(Cursor &, const ID &);
// The cache initializer captures the reader by reference.
struct CursorInitializer {
  Reader &reader;
};
extern EntryBase *FUN_141c987d0(void *, const ID &, const CursorInitializer &);
enum RequestAction { NoAction, QueueToStreamer };
extern ErrorCode FUN_141b6d750(void *, EntryBase *, RequestAction &, unsigned);
// The streamer reads the load level followed by five one-byte options.
struct TextureArgs {
  unsigned uiLoadLevel;
  bool bIsCubeMap, bReplicateCubeMap, bIsDDX, bIsSRGB, AllowDegrade;
};
extern ErrorCode FUN_141c9bc00(void *, const char *, EntryBase *, unsigned,
                               const TextureArgs &);
extern unsigned FUN_141c9a820(HandleArray *, HandleEntry &&);
extern void (*DAT_1436d8c38)();

namespace BSTextureDB {
// Two handles fit in local storage. Busy entries form an index chain.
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

protected:
  void Add(Handle &&amHandle, bool abBusy, BSFixedString &&amName) {
    if (!amHandle.entry)
      return;
    unsigned index = FUN_141c9a820(
        &HandlesA, HandleEntry(static_cast<Handle &&>(amHandle),
                               static_cast<BSFixedString &&>(amName)));
    if (abBusy) {
      ++uiBusyCount;
      HandlesA.data()[index].NextBusy = BusyList;
      BusyList = index;
    }
  }
};
class QueuedHandles : public ResourceCollection {
public:
  void AddRequest(const ID &arID, bool abAllowSearch, bool abIsCubeMap,
                  unsigned auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB,
                  bool aAllowDegrade);
};
static __forceinline ErrorCode requestEntry(const ID &arID, Handle &handle,
                                            const TextureArgs &args,
                                            unsigned requestPriority,
                                            bool abAllowSearch) {
  ErrorCode result = NotFound;
  EntryDBBase &db = DAT_1458d0800->base;
  EntryBase *entry;
  if (abAllowSearch)
    entry = FUN_140cb2a20(db.cache, arID, FUN_140cb9e00);
  else {
    entry = FUN_140cb7e50(db.cache, arID);
    if (!entry) {
      Reader reader = FUN_141b71700();
      if (FUN_141b72000(*reader.cursor, arID)) {
        CursorInitializer init = {reader};
        entry = FUN_141c987d0(db.cache, arID, init);
      }
    }
  }
  if (entry) {
    if (handle.entry == entry)
      handle.reset(0);
    RequestAction action = NoAction;
    result = FUN_141b6d750(db.utility, entry, action, requestPriority);
    handle.reset(entry);
    if (action == QueueToStreamer)
      result = FUN_141c9bc00(db.utility, 0, entry, requestPriority, args);
    if (result == Busy)
      DAT_1436d8c38();
  }
  return result;
}
// src: PC_PDB_2019 0x141c97b30
void QueuedHandles::AddRequest(const ID &arID, bool abAllowSearch,
                               bool abIsCubeMap, unsigned auiLoadLevel,
                               bool abReplicateCubeMap, bool abIsSRGB,
                               bool aAllowDegrade) {
  Handle handle;
  ErrorCode result = FUN_141c984c0(handle, arID, abIsSRGB, auiLoadLevel,
                                   priority, aAllowDegrade);
  if (result == NotFound) {
    TextureArgs args;
    unsigned extension = arID.uiExt;
    // The singleton owns these IDs independently of the request arguments.
    const TextureIDs *__restrict ids =
        &BSTSingletonImplicit<TextureIDs>::QInstance();
    args.bIsCubeMap = abIsCubeMap;
    args.bReplicateCubeMap = abReplicateCubeMap;
    args.bIsDDX = extension == ids->DDXID.uiExt;
    args.bIsSRGB = abIsSRGB;
    args.uiLoadLevel = auiLoadLevel;
    args.AllowDegrade = aAllowDegrade;
    result = requestEntry(arID, handle, args, priority, abAllowSearch);
  }
  switch (result) {
  case Success:
    Add(static_cast<Handle &&>(handle), false, BSFixedString());
    break;
  case Busy:
    Add(static_cast<Handle &&>(handle), true, BSFixedString());
    break;
  }
}
} // namespace BSTextureDB
