// src/f4staging/f4blk_141cb0000_8_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x141cb85a0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141cb85a0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

enum BSEventNotifyControl { kContinue };
namespace BSResource {
class Stream;
}
template <class T, template <class> class Policy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSResource::Stream *pPtr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

// The registration callback receives the sink subobject at offset 88.
template <class T> class ArchiveEventSink : public BSTEventSink<T> {
  public:
    virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class BSThread {
    unsigned char threadState[72];

  public:
    virtual ~BSThread();
};
namespace BSResource {
enum ErrorCode { kNone };
struct ID {
    unsigned file, ext, dir;
    ID() : file(0), ext(0), dir(0) {}
    unsigned __int64 fileID() const { return (static_cast<unsigned __int64>(ext) << 32) | file; }
    bool operator==(const ID &rhs) const { return (dir == rhs.dir) & (fileID() == rhs.fileID()); }
    bool operator<(const ID &rhs) const {
        return (dir < rhs.dir) | ((dir == rhs.dir) & (fileID() < rhs.fileID()));
    }
};
class NameFoundEvent;
namespace Archive2 {
class DataReader {
  public:
    StreamPtr stream;
    void *dataLoader;
    void *stringLoader;
    unsigned totalFiles;
    ErrorCode GetData(void *, size_t) const;
    const char *QCurrentString() const;
    ErrorCode NextString() const;
    ErrorCode Reset() const;
};
class RegisteredEvent {
  public:
    enum { kDX10 = 0x30315844 };
    DataReader reader;
    ID nameID;
    const char *nameText;
    unsigned contentsFormat, fileCount;
};
struct ClearRegistryEvent;
} // namespace Archive2
} // namespace BSResource
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class T> struct WritePolicy {
    static void Lock(T &m) { m.LockForWrite(); }
    static void Unlock(T &m) { m.UnlockWrite(); }
};
typedef BSAutoLock<BSReadWriteLock, WritePolicy> WriteLock;
namespace BSTextureStreamer {
using BSResource::ID;
struct Chunk {
    unsigned __int64 offset;
    unsigned packedSize, size;
    unsigned short first, last;
    unsigned align;
    Chunk() : offset(0), packedSize(0), size(0), first(0), last(0) {}
};
struct TextureEntryHeader {
    ID id;
    unsigned char dataFileIndex, chunkCount;
    unsigned short chunkOffset;
    TextureEntryHeader() : id(), dataFileIndex(0), chunkCount(0), chunkOffset(0) {}
};
struct TextureDesc : TextureEntryHeader {
    unsigned __int64 header;
    Chunk chunks[4];
    BSFixedString name;
    __forceinline TextureDesc() : TextureEntryHeader(), header(0) {
        chunkOffset = sizeof(TextureEntryHeader) + sizeof(header);
    }
};
// Interior and leaf pages share the count and leaf flag in the final word.
struct Page {
    enum {
        maxKeys =
            (4096 - sizeof(unsigned) - sizeof(unsigned __int64)) / (sizeof(ID) + sizeof(unsigned __int64))
    };
    ID keys[maxKeys];
    unsigned __int64 children[maxKeys + 1];
    unsigned pageData, count;
    Page *branch() { return count & 0x80000000u ? 0 : this; }
    __forceinline unsigned search(const ID &key) const {
        unsigned lo = 0, hi = count;
        while (lo < hi) {
            unsigned mid = lo + hi;
            mid >>= 1;
            const ID &entry = keys[mid];
            if (key == entry) {
                hi = mid;
                break;
            }
            if (key < entry)
                hi = mid;
            else
                lo = mid + 1;
        }
        return hi;
    }
};
static_assert(sizeof(Page) == 4096, "Texture index page size");
struct PageRef {
    Page *page;
    unsigned __int64 handle;
    PageRef() : page(0), handle(0) {}
};
struct Cursor {
    PageRef levels[16];
    unsigned positions[16];
    unsigned depth;
    __forceinline Cursor() {
        const unsigned half = 8;
        memset(positions, 0, half * sizeof(unsigned));
        memset(positions + half, 0, half * sizeof(unsigned));
        depth = 0;
    }
    void clear() {
        if (depth) {
            unsigned i = depth - 1;
            do {
                levels[i].handle = 0;
                positions[i] = 0;
            } while (i--);
            depth = 0;
        }
    }
};
// Leaf search takes the same page pointer the cursor used for the leaf test.
extern bool FUN_141cb9ee0(const Page *, const ID &, unsigned &);
struct Tree {
    void *pager;
    Page *root;
    unsigned __int64 rootIndex;
    unsigned count, height;
};
// CursorInsertAt receives the tree first, then the cursor and both descriptors by reference.
extern bool FUN_141cb5690(Tree *, Cursor &, const TextureDesc &, TextureDesc &, bool);
struct TextureIndex {
    unsigned char dataFiles[0xc38];
    Tree tree;
    BSReadWriteLock writeLock;
};
struct Writer {
    Cursor cursor;
    TextureDesc previous;
    WriteLock lock;
    TextureIndex &files;
    __forceinline Writer(TextureIndex &ix) : lock(ix.writeLock), files(ix) {}
    ~Writer() { cursor.clear(); }
};
// GetDataFileIndex and AddDataFile both receive the index as their first argument.
extern unsigned FUN_141cb68b0(TextureIndex *, const ID &);
extern void FUN_141cb4060(TextureIndex *, const StreamPtr &, const ID &, unsigned);
class Manager : public BSThread,
                public BSTEventSink<BSResource::NameFoundEvent>,
                public ArchiveEventSink<BSResource::Archive2::RegisteredEvent>,
                public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
                public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer> {
    unsigned __int64 queuesAndThreadState[(626096 - 112) / sizeof(unsigned __int64)];
    BSReadWriteLock StreamArrayLock;
    void *Pg;
    TextureIndex Tr;

  public:
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &,
                                              BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;
using BSResource::Archive2::RegisteredEvent;
// src: PC_PDB_2019 0x141cb85a0
BSEventNotifyControl Manager::ProcessEvent(const RegisteredEvent &arEvt, BSTEventSource<RegisteredEvent> *) {
    if (arEvt.contentsFormat == RegisteredEvent::kDX10 && arEvt.fileCount) {
        MemoryContext context(42);
        TextureIndex &index = Tr;
        Writer wrtr(index);
        TextureDesc e;
        WriteLock streams(StreamArrayLock);
        BSResource::ErrorCode error = BSResource::kNone;
        unsigned file = FUN_141cb68b0(&index, arEvt.nameID);
        for (unsigned i = 0; i < arEvt.fileCount; ++i) {
            if (error)
                break;
            error = arEvt.reader.GetData(&e, e.chunkOffset);
            if (error)
                continue;
            error = arEvt.reader.GetData(e.chunks, e.chunkCount * sizeof(Chunk));
            if (error)
                continue;
            e.dataFileIndex = static_cast<unsigned char>(file);
            if (const char *name = arEvt.reader.QCurrentString()) {
                e.name << name;
                error = arEvt.reader.NextString();
            }

            Tree &tr = index.tree;
            const ID &key = e.id;
            bool found = false;
            if (wrtr.cursor.levels[0].page != tr.root) {
                wrtr.cursor.levels[0].page = tr.root;
                wrtr.cursor.levels[0].handle = tr.rootIndex;
            }

            unsigned depth = 0;
            do {
                Page *page = wrtr.cursor.levels[depth].page;
                Page *branch = page->branch();
                if (branch) {
                    unsigned pos = branch->search(key);
                    wrtr.cursor.positions[depth++] = pos;
                    if (wrtr.cursor.levels[depth].handle != branch->children[pos]) {
                        wrtr.cursor.levels[depth].page = reinterpret_cast<Page *>(branch->children[pos]);
                        wrtr.cursor.levels[depth].handle = branch->children[pos];
                    }
                } else {
                    found = FUN_141cb9ee0(page, key, wrtr.cursor.positions[depth++]);
                }
            } while (depth < tr.height);
            wrtr.cursor.depth = depth;

            FUN_141cb5690(&tr, wrtr.cursor, e, wrtr.previous, found);
        }
        if (!error)
            FUN_141cb4060(&index, arEvt.reader.stream, arEvt.nameID, static_cast<unsigned char>(file));
        arEvt.reader.Reset();
    }
    return kContinue;
}
}   // namespace f4m_141cb85a0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb8ce0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141cb8ce0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSResource {
struct ID {
    unsigned file, ext, dir;
    ID() : file(0), ext(0), dir(0) {}
};
} // namespace BSResource
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
template <class T> struct WritePolicy {
    static void Lock(T& m) { m.LockForWrite(); }
    static void Unlock(T& m) { m.UnlockWrite(); }
};
typedef BSAutoLock<BSReadWriteLock, WritePolicy> WriteLock;
namespace BSTextureStreamer {
using BSResource::ID;
struct Chunk {
    unsigned __int64 offset;
    unsigned packedSize, size;
    unsigned short first, last;
    unsigned align;
    Chunk() : offset(0), packedSize(0), size(0), first(0), last(0) {}
};
struct TextureEntryHeader {
    ID id;
    unsigned char dataFileIndex, chunkCount;
    unsigned short chunkOffset;
    TextureEntryHeader() : id(), dataFileIndex(0), chunkCount(0), chunkOffset(0) {}
};
struct TextureDesc : TextureEntryHeader {
    unsigned __int64 header;
    Chunk chunks[4];
    BSFixedString name;
    __forceinline TextureDesc() : TextureEntryHeader(), header(0) {
        chunkOffset = sizeof(TextureEntryHeader) + sizeof(header);
    }
};
struct Page;
struct PageRef {
    Page* page;
    unsigned __int64 handle;
    PageRef() : page(0), handle(0) {}
};
struct Cursor {
    PageRef levels[16];
    unsigned positions[16];
    unsigned depth;
    __forceinline Cursor() {
        const unsigned half = 8;
        memset(positions, 0, half * sizeof(unsigned));
        memset(positions + half, 0, half * sizeof(unsigned));
        depth = 0;
    }
    void clear() {
        if (depth) {
            unsigned i = depth - 1;
            do {
                levels[i].handle = 0;
                positions[i] = 0;
            } while (i--);
            depth = 0;
        }
    }
};
struct TextureIndex {
    unsigned char dataFiles[0xc38];
    unsigned char tree[32];
    BSReadWriteLock writeLock;
};
struct Writer {
    Cursor cursor;
    TextureDesc previous;
    WriteLock lock;
    TextureIndex& files;
    __forceinline Writer(TextureIndex& ix) : lock(ix.writeLock), files(ix) {}
    ~Writer() { cursor.clear(); }
};

struct RemovalEntry {
    ID key;
    RemovalEntry* next;
};
// The folded cleanup call receives the occupied entry in both argument positions.
extern void FUN_140d0fa90(RemovalEntry* entry, RemovalEntry* value);

struct RemovalTable {
    unsigned hashPolicy;
    unsigned capacity;
    uint64_t availability; // The free count and last free index reset together.
    RemovalEntry* sentinel;
    void* allocator;
    RemovalEntry* entries;

    __forceinline void Clear() {
        if (entries) {
            RemovalEntry* entry = entries;
            for (unsigned left = capacity; left--; ++entry) {
                if (entry->next) {
                    FUN_140d0fa90(entry, entry);
                    entry->next = 0;
                }
            }
            RemovalEntry* buffer = entries;
            MemoryManager::Instance().Deallocate(buffer, false);
            entries = 0;
        }
        capacity = 0;
        availability = 0;
    }
};
struct LooseTextureSet {
    void* policy;
    RemovalTable table;
};
class Pager;
class Manager {
    unsigned char queuesAndThreadState[626096];
    BSReadWriteLock StreamArrayLock;
    Pager* Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;

  public:
    void Refresh();
};

struct RefreshVisitor {
    Manager* manager;
    TextureDesc& scratch;
    Writer& writer;
};
struct RefreshShim {
    const RefreshVisitor& visitor;
};
// The traversal receives the scatter table and a reference to the visitor adapter.
extern void FUN_141cb0c90(const RemovalTable* table, const RefreshShim& visitor);

// src: PC_PDB_2019 0x141cb8ce0
void Manager::Refresh() {
    Writer wrtr(Tr);
    WriteLock streams(StreamArrayLock);
    MemoryContext context(42);
    TextureDesc escratch;
    RefreshVisitor visit = {this, escratch, wrtr};
    RefreshShim shim = {visit};
    FUN_141cb0c90(&LooseTexturesToRemove.table, shim);
    LooseTexturesToRemove.table.Clear();
}
} // namespace BSTextureStreamer
}   // namespace f4m_141cb8ce0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
