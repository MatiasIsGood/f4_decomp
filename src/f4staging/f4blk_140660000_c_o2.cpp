// src/f4staging/f4blk_140660000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>

// @f4 0x14066c090
namespace f4m_14066c090 {
extern "C" void FUN_140670900(void* self);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14066c090 {
    void* ptr;
};

struct RefObj_14066c090 {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[0x10];
};

extern "C" void FUN_14066c090(Cls_14066c090* self)
{
    RefObj_14066c090* obj = static_cast<RefObj_14066c090*>(self->ptr);
    if (obj != nullptr) {
        self->ptr = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_140670900(reinterpret_cast<uint8_t*>(obj) + 0x10);
            FUN_141b41e60(reinterpret_cast<uint8_t*>(obj) + 8);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_14066c090

// @f4 0x14066c100
namespace f4m_14066c100 {
// Always true (a trivial override).
bool FUN_14066c100()
{
    return true;
}
}   // namespace f4m_14066c100

// @f4 0x14066c400
namespace f4m_14066c400 {
// BSResource::PrepareName: joins the prefix and the name into the buffer. // src: PDB 1.10.155
extern "C" const char* FUN_141b7cd40(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);

// BSResource::ID: file, extension and directory hashes of a path. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* apID, const char* apName): fills the ID, returns `apID`. // src: PDB 1.10.155
extern "C" BSResourceID* FUN_141b6f0e0(BSResourceID* apID, const char* apName);

// BSResource::IEntryDB::ExistsIn // src: PDB 1.10.155
extern "C" bool FUN_141b6d300(unsigned __int64 aEntryDB, const BSResourceID* apID);

extern "C" const char DAT_142c57bd8[];      // "meshes\\"
extern "C" unsigned __int64 DAT_1459de828;  // the face gen entry database instance

// BSResource::NameContext: a path buffer and the resolved name inside it. // src: PDB 1.10.155
struct BSResourceNameContext
{
    char cBuff[260];
    const char* pName;
};

// BSFaceGenDB::FG::ExistsIn // src: PDB 1.10.155
bool FUN_14066c400(const char* apNameText)
{
    BSResourceID id;
    BSResourceNameContext ctx;
    const char* pName = FUN_141b7cd40(ctx.cBuff, 260, apNameText, DAT_142c57bd8);
    unsigned __int64 database = DAT_1459de828;
    ctx.pName = pName;
    return FUN_141b6d300(database, FUN_141b6f0e0(&id, pName));
}
}   // namespace f4m_14066c400

// @f4 0x14066c460
namespace f4m_14066c460 {
struct Str_14066c460 { const char* p; void* q; };
struct Cache_14066c460 { char pad[0x180]; char sub[1]; };
struct Globals_14066c460 { char pad[0x180]; char sub[8]; };

extern Globals_14066c460* DAT_1459de828;

const char* FUN_141b7cd40(char* buf, uint64_t size, const char* src, const char* prefix);
Str_14066c460* FUN_141b6f0e0(Str_14066c460* out, const char* s);
void* FUN_140671770(void* table, Str_14066c460* key);
void FUN_140670e40(void** slot, void* value);

bool FUN_14066c460(const char* name, void** out)
{
    if (name && *name) {
        struct PB { char buf[0x104]; const char* path; } pb;
        pb.path = FUN_141b7cd40(pb.buf, 0x104, name, "meshes\\");
        Globals_14066c460* g = DAT_1459de828;
        Str_14066c460 tmp;
        void* found = FUN_140671770(&g->sub, FUN_141b6f0e0(&tmp, pb.path));
        bool ok = found != 0;
        if (*out == found)
            FUN_140670e40(out, 0);
        FUN_140670e40(out, found);
        return ok;
    }
    return false;
}
}   // namespace f4m_14066c460

// @f4 0x14066c520
namespace f4m_14066c520 {
extern "C" void FUN_141b41d40(void* self, const char* str);
extern "C" void FUN_14066fb90(void* self);
extern "C" void FUN_14292f560(void* self, void* out);

struct Cls_14066c520 {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[8];
    uint8_t unk10[0x10];
};

extern "C" Cls_14066c520* FUN_14066c520(Cls_14066c520* self, void* src)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(src);
    uint8_t* q = p + 8;
    self->unk00 = 0;
    if (*reinterpret_cast<uint64_t*>(q + 0x18) >= 0x10) {
        q = *reinterpret_cast<uint8_t**>(q);
    }
    FUN_141b41d40(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<const char*>(q));
    FUN_14066fb90(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_14292f560(src, reinterpret_cast<uint8_t*>(self) + 0x10);
    return self;
}
}   // namespace f4m_14066c520

// @f4 0x14066c580
namespace f4m_14066c580 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x7];
    Second second;

    void FUN_14066c580();
};

void FUN_140670900(Second* second);
void FUN_141b41e60(First* first);

// Tears the members down, last first.
void Owner::FUN_14066c580()
{
    FUN_140670900(&second);
    FUN_141b41e60(&first);
}
}   // namespace f4m_14066c580

// @f4 0x14066c5b0
namespace f4m_14066c5b0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext_14066c5b0
{
    explicit ScopedMemoryContext_14066c5b0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_14066c5b0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSResource
{
    class Location;
    class IEntryDB
    {
    public:
        virtual void v0();
    };

    void GetLocationRoot(Location*& arpRoot, bool abCreate) throw();
    void RegisterDBForExtension(unsigned int auiExt, IEntryDB* apDB) throw();

    template <class Traits>
    class EntryDB : public IEntryDB
    {
    public:
        EntryDB() throw();
        char pad[0xf8];
        Location* pRoot;            // 0x100
    };
}

namespace BSFaceGenDB
{
    namespace FG  { struct DBTraits; }
    namespace TRI { struct DBTraits; }

    void InitSDM();
}

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* DAT_1458d08a0;
extern char DAT_1459de830[0x108];
extern unsigned int DAT_1459de80c;
extern BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>* DAT_1459de828;
extern char DAT_1459f0330[0x108];
extern unsigned int DAT_1459de81c;

// src: PC_PDB_2019 0x14066c5b0
void BSFaceGenDB::InitSDM()
{
    ScopedMemoryContext_14066c5b0 memoryContext(0x4d);
    BSResource::Location* proot;
    BSResource::GetLocationRoot(proot, false);
    if (!DAT_1458d08a0)
        DAT_1458d08a0 = new (DAT_1459de830) BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>();
    DAT_1458d08a0->pRoot = proot;
    BSResource::RegisterDBForExtension(DAT_1459de80c, DAT_1458d08a0);
    if (!DAT_1459de828)
        DAT_1459de828 = new (DAT_1459f0330) BSResource::EntryDB<BSFaceGenDB::FG::DBTraits>();
    DAT_1459de828->pRoot = proot;
    BSResource::RegisterDBForExtension(DAT_1459de81c, DAT_1459de828);
}
}   // namespace f4m_14066c5b0

// @f4 0x14066c680
namespace f4m_14066c680 {
class Pool_14066c680 {
public:
    virtual void unk00(int mode) = 0;
};

extern "C" uint32_t DAT_1459de80c;
extern "C" uint32_t DAT_1459de81c;
extern "C" uintptr_t DAT_1458d08a0;
extern "C" uintptr_t DAT_1459de828;

void FUN_141b7d3d0(uint32_t id, uint64_t* out);
void FUN_14066e2c0(uint8_t* items, uint8_t** cursor);
void FUN_14066e1d0(uint8_t* items, uint8_t** cursor);

void FUN_14066c680()
{
    uint64_t context;
    FUN_141b7d3d0(DAT_1459de80c, &context);

    uint8_t* temp = (uint8_t*)(DAT_1458d08a0 + 0x100);
    uint8_t* items = temp + 0x11600;
    uint8_t* cursor = temp;
    for (uint64_t i = 0x20; i != 0; --i)
        FUN_14066e2c0(items, &cursor);

    Pool_14066c680* pool = (Pool_14066c680*)DAT_1458d08a0;
    if (pool != 0) {
        pool->unk00(0);
        DAT_1458d08a0 = 0;
    }

    FUN_141b7d3d0(DAT_1459de81c, &context);

    cursor = (uint8_t*)(DAT_1459de828 + 0x100);
    uint8_t* items2 = cursor + 0x10600;
    for (uint64_t i = 0x20; i != 0; --i)
        FUN_14066e1d0(items2, &cursor);

    Pool_14066c680* pool2 = (Pool_14066c680*)DAT_1459de828;
    if (pool2 != 0) {
        pool2->unk00(0);
        DAT_1459de828 = 0;
    }
}
}   // namespace f4m_14066c680

// @f4 0x14066c770
namespace f4m_14066c770 {
// The first global sink.  src: reasoned name
extern "C" void* DAT_1458d08a0;

// The second global sink.  src: reasoned name
extern "C" void* DAT_1459de828;

// Applies the first update.  src: reasoned name
extern "C" void FUN_140673af0(void* aSink, unsigned char aFlag);

// Applies the second update.  src: reasoned name
extern "C" void FUN_140673a40(void* aSink, unsigned char aFlag);

// Applies both updates.
// src: reasoned name
void FUN_14066c770(unsigned char a1)
{
    FUN_140673af0(DAT_1458d08a0, a1);
    FUN_140673a40(DAT_1459de828, a1);
}
}   // namespace f4m_14066c770

// @f4 0x14066c7b0
namespace f4m_14066c7b0 {
class NiBinaryStream;

namespace BSFaceGenDB {
struct ReleaseQueue;
struct TriDatabase;
struct CoordDatabase;
}

extern "C" {
void FUN_14066ded0(void* aLock, void* aFunctor);
void FUN_14066de20(void* aLock, void* aFunctor);
bool FUN_141b6e100(void* apEntry);
void FUN_1400f0620(void* apBucket, void* apEntry);
void FUN_1400f0580(void* apBucket, void* apEntry);
extern BSFaceGenDB::TriDatabase* DAT_1458d08a0;
extern BSFaceGenDB::CoordDatabase* DAT_1459de828;
}

namespace BSFaceGenDB {

// Output buffer and destination stream used while enumerating cached entries.
struct OutputDataInfoFunctor {
  char cOutputBuffer[520];
  NiBinaryStream* pStream;
};

struct CoordHandle {
  void* pEntry;
};
struct TriHandle {
  void* pEntry;
};

struct CoordFunctor {
  OutputDataInfoFunctor* aFunctor;
  CoordHandle* h;
};
struct TriFunctor {
  OutputDataInfoFunctor* aFunctor;
  TriHandle* h;
};

struct EntryBucket {
  void* pSlots[3];
};

struct ReleaseQueue {
  EntryBucket Buckets[32];
  volatile unsigned int uiStep;
};

// Layout of the two entry databases: the cache and the release queue.
struct TriDatabase {
  char pad0[0x180];
  char ECache[0x11580];
  ReleaseQueue ReleaseQueue;
};
struct CoordDatabase {
  char pad0[0x180];
  char ECache[0x10580];
  ReleaseQueue ReleaseQueue;
};

using f4m_14066c7b0::DAT_1458d08a0;
using f4m_14066c7b0::DAT_1459de828;

// src: PC_PDB_2019 0x14066c7b0
void OutputCaches(NiBinaryStream* apStream)
{
  CoordFunctor coordFunctor;
  TriFunctor triFunctor;
  OutputDataInfoFunctor functor;
  TriHandle triEntry;
  CoordHandle coordEntry;

  functor.pStream = apStream;
  triFunctor.aFunctor = &functor;
  triEntry.pEntry = nullptr;
  triFunctor.h = &triEntry;
  FUN_14066ded0(&DAT_1458d08a0->ECache, &triFunctor);

  void* pTriEntry = triEntry.pEntry;
  if (pTriEntry != nullptr)
  {
    TriDatabase* triDb = DAT_1458d08a0;
    if (FUN_141b6e100(pTriEntry))
    {
      unsigned int bucketIndex = triDb->ReleaseQueue.uiStep + 31;
      bucketIndex &= 0x1F;
      unsigned __int64 n = (unsigned __int64)bucketIndex * 3;
      unsigned __int64* pq = &n;
      FUN_1400f0620(&((void**)triDb)[*pq + 0x22e0], pTriEntry);
    }
  }

  coordFunctor.aFunctor = &functor;
  coordFunctor.h = &coordEntry;
  coordEntry.pEntry = nullptr;
  FUN_14066de20(&DAT_1459de828->ECache, &coordFunctor);

  void* pCoordEntry = coordEntry.pEntry;
  if (pCoordEntry != nullptr)
  {
    CoordDatabase* coordDb = DAT_1459de828;
    if (FUN_141b6e100(pCoordEntry))
    {
      unsigned int bucketIndex = coordDb->ReleaseQueue.uiStep + 31;
      bucketIndex &= 0x1F;
      FUN_1400f0580(&coordDb->ReleaseQueue.Buckets[bucketIndex], pCoordEntry);
    }
  }
}

}  // namespace BSFaceGenDB
}   // namespace f4m_14066c7b0

// @f4 0x14066c8d0
namespace f4m_14066c8d0 {
namespace BSResource {
enum ErrorCode {};
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
  ID(const char *apName);
};
struct EntryBase {
  ID NameID;
};
template <class Storage, class Args> class Entry : public EntryBase {};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
class EntryDBBaseUtil {
public:
  enum RequestAction {};
  ErrorCode RequestEntryAction(EntryBase *apEntry, RequestAction &arResult, unsigned int aPriority) const;
};
template <class Entry, class DB> class RHandleType {
public:
  Entry *pEntry;
  RHandleType &operator=(Entry *apRhs);
};
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize, const char *apName, const char *apPrefix);
} // namespace BSResource

template <class T, class Policy> class BSTSmartPointer;
struct BSTSmartPointerIntrusiveRefCount;

namespace BSFaceGenDB {
namespace FG {
class CoordData;
struct DBTraits {};
} // namespace FG
} // namespace BSFaceGenDB

namespace BSResource {
typedef EntryDB<BSFaceGenDB::FG::DBTraits> FGDB;
typedef EntryDBTraits<BSFaceGenDB::FG::DBTraits, FGDB> FGDBTraits;
typedef Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData, BSTSmartPointerIntrusiveRefCount>, FGDBTraits::CArgs>
    FGEntry;
template <class T> class EntryDBBase : public EntryDBBaseUtil {
public:
  ErrorCode QueueToStreamer(const char *apNameText, FGEntry *apEntry, unsigned int aPriority,
                            const bool &arUserArgs);
};
} // namespace BSResource

struct FGCache {
  char cacheData[0x20];
};
template <> class BSResource::EntryDB<BSFaceGenDB::FG::DBTraits> {
public:
  char databaseState[0x100];
  BSResource::EntryDBBase<BSResource::FGDBTraits> kBase;
  char entryState[0x7f];
  FGCache kCache;
};
extern BSResource::FGDB *DAT_1459de828;
extern void (*DAT_1436d8c38)();
// The cache passes this folded no-op callback an FG entry.
extern void FUN_1406744b0(const BSResource::FGEntry &arEntry);
extern BSResource::FGEntry *FUN_14066ccf0(FGCache *self, const BSResource::ID &arID,
                                          void (&arFunctor)(const BSResource::FGEntry &));

namespace BSFaceGenDB {
namespace FG {
// src: PC_PDB_2019 0x14066c8d0
BSResource::ErrorCode Request(const char *apNameText,
                              BSResource::RHandleType<BSResource::FGEntry, BSResource::FGDB> &arResult,
                              bool abStreamable, unsigned int auiPriority) {
  BSResource::ErrorCode result = static_cast<BSResource::ErrorCode>(1);
  if (apNameText && *apNameText) {
    struct NameContext {
      char name[260];
      const char *preparedName;
    } ctx;
    const char *pName = ctx.preparedName =
        BSResource::PrepareName(ctx.name, sizeof(ctx.name), apNameText, "meshes\\");
    BSResource::FGDB *pdb = DAT_1459de828;
    BSResource::ErrorCode requestResult = static_cast<BSResource::ErrorCode>(1);
    BSResource::FGEntry *pentry = FUN_14066ccf0(&pdb->kCache, BSResource::ID(pName), FUN_1406744b0);
    if (pentry) {
      if (arResult.pEntry == pentry)
        arResult = 0;
      BSResource::EntryDBBaseUtil::RequestAction action =
          static_cast<BSResource::EntryDBBaseUtil::RequestAction>(0);
      requestResult = pdb->kBase.RequestEntryAction(pentry, action, auiPriority);
      arResult = pentry;
      if (action == 1)
        requestResult = pdb->kBase.QueueToStreamer(pName, pentry, auiPriority, abStreamable);
    }
    if (requestResult == 6)
      DAT_1436d8c38();

    result = requestResult;
    if (result != 0 && result != 6)
      arResult = 0;
  }
  return result;
}
} // namespace FG
} // namespace BSFaceGenDB
}   // namespace f4m_14066c8d0

// @f4 0x14066ca30
namespace f4m_14066ca30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14066ca30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14066ca30

// @f4 0x14066cac0
namespace f4m_14066cac0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_14066cac0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14066cac0

// @f4 0x14066cb10
namespace f4m_14066cb10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14066cb10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14066cb10

// @f4 0x14066cc10
namespace f4m_14066cc10 {
struct Object
{
    void* unknown000;
    void* unknown008;
};

void FUN_140670ec0(void* object, void* value);
void FUN_140671370(void* object, void* source, void* target);

void FUN_14066cc10(Object* object, void* source, void* target)
{
    FUN_140670ec0(object->unknown008, target);
    FUN_140671370(object->unknown000, source, object->unknown008);
}
}   // namespace f4m_14066cc10

// @f4 0x14066cc70
namespace f4m_14066cc70 {
void FUN_140670e40(void* apA, void* apB);
void FUN_1406712b0(void* apA, void* apB, void* apC);

void FUN_14066cc70(void** apThis, void* apA, void* apB)
{
	FUN_140670e40(apThis[1], apB);
	FUN_1406712b0(apThis[0], apA, apThis[1]);
}
}   // namespace f4m_14066cc70

// @f4 0x14066ccf0
namespace f4m_14066ccf0 {
namespace BSResource {

struct FileID_14066ccf0 {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct ID_14066ccf0 : public FileID_14066ccf0 {
    uint32_t uiDir;
};

struct Entry_14066ccf0 {
    ID_14066ccf0 id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt_14066ccf0 {
    volatile long v;
    explicit VolInt_14066ccf0(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t DAT_1436d4350;
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

extern BSResource::Entry_14066ccf0* FUN_140672e10(void* self, const BSResource::ID_14066ccf0& arID);
extern void FUN_140675dd0(void* self);
extern BSResource::Entry_14066ccf0** FUN_140677870(void* self, const BSResource::ID_14066ccf0& arID, void* sentinel);
extern void* FUN_141b0efd0(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void FUN_141b0f450(void* memMgr, uint32_t* fence);
extern void FUN_141b6cfb0(void* entry, const BSResource::ID_14066ccf0& arID);
extern void* FUN_141b7db90(uint32_t size);
extern void FUN_141b7dbe0(void* ptr);

namespace BSResource {

struct REntryCache_14066ccf0 {
    volatile long lock;
    uint32_t pad04;
    Entry_14066ccf0** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt_14066ccf0 expected(cur);
        VolInt_14066ccf0 desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt_14066ccf0 exp2(cur);
            VolInt_14066ccf0 des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt_14066ccf0 desired((long)0x80000000);
        VolInt_14066ccf0 expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt_14066ccf0 zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry_14066ccf0** table, uint32_t cap, Entry_14066ccf0* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry_14066ccf0* Acquire(const ID_14066ccf0& arID, void (&arFunctor)(const Entry_14066ccf0&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x14066ccf0
Entry_14066ccf0* REntryCache_14066ccf0::Acquire(const ID_14066ccf0& arID, void (&arFunctor)(const Entry_14066ccf0&)) {
    Entry_14066ccf0* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry_14066ccf0** ppSlot = FUN_140677870(this, arID, &DAT_1436d4350);
        if (ppSlot) {
            Entry_14066ccf0* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry_14066ccf0*)&DAT_1436d4350);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = FUN_140672e10(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        FUN_140675dd0(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry_14066ccf0** newTable = (Entry_14066ccf0**)FUN_141b7db90(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry_14066ccf0* e = pTable[i];
                if (e && e != (Entry_14066ccf0*)&DAT_1436d4350) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            Entry_14066ccf0* e = (Entry_14066ccf0*)FUN_141b0efd0(DAT_1438cc980, sizeof(Entry_14066ccf0), 0, false);
            if (e) {
                FUN_141b6cfb0(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            FUN_141b7dbe0(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace f4m_14066ccf0
