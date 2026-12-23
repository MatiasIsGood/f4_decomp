// src/f4staging/f4blk_141b70000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include "BSReadWriteLock.h"
#include <new>
#include <type_traits>

// @f4 0x141b71170
namespace f4m_141b71170 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    if (ptr)
      ptr->release();
  }
  T *operator->() const { return ptr; }
};
namespace BSResource {
class Stream {
public:
  virtual ~Stream();
  virtual unsigned DoOpen();
  virtual void DoClose();
  virtual void DoClone();
  virtual void DoGetKey();
  virtual void DoGetInfo();
  virtual unsigned DoRead(void *, size_t, size_t &);
  virtual unsigned DoReadAt(void *, size_t, size_t, size_t &);
  unsigned totalSize;
  long flags;
  unsigned ReadAt(void *out, size_t size, size_t offset, size_t &actual) {
    return (flags & 1) ? 8 : DoReadAt(out, size, offset, actual);
  }
  void release() {
    long value = flags, next, previous;
    do {
      previous = value;
      next = previous - 0x1000;
      value = _InterlockedCompareExchange(&flags, next, previous);
    } while (value != previous);
    if (!(next & 0xfffff000))
      delete this;
  }
};
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
namespace Archive2 {
class IPathStringIterator {
public:
  virtual void operator()(const char *) const = 0;
};
struct ScrapBuffer {
  void *pPtr;
  ScrapBuffer() {}
  ScrapBuffer(size_t size, size_t alignment) { FUN_141b0ecc0(size, alignment); }
  void FUN_141b0ecc0(size_t, size_t);
  void FUN_141b0ed40();
  ~ScrapBuffer() { FUN_141b0ed40(); }
};
struct Header {
  unsigned magic, version, format, numFiles;
  size_t stringTableOffset;
};
struct FolderRecord {
  size_t hash;
  unsigned fileCount, offset;
};
struct ArchiveDirectory {
  unsigned signature, version, offset, flags, folderCount, fileCount,
      folderNameSize, fileNameSize;
  unsigned short archiveType, reserved;
  void *owner;
  ScrapBuffer folders, names;
  FolderRecord *folderList;
  const char *folderNames, *fileNames, *fileRecords;
  unsigned result;
  void FUN_141b740c0(const StreamPtr &, bool);
};
namespace DataReader {
struct StringLoader {
  ScrapBuffer Buffer;
  StreamPtr spStream;
  size_t InitialPosition, Position, IOBufferPos, IOBufferEnd;
  char CurrentString[260];
  unsigned TotalStrings, NextStringIndex;
  unsigned short CurrentStringLength;
  StringLoader(size_t offset, unsigned count)
      : Buffer(0x100000, 8), InitialPosition(offset), Position(offset),
        IOBufferPos(0), IOBufferEnd(0), TotalStrings(count),
        NextStringIndex(0) {}
  unsigned FUN_141b78970(const StreamPtr &, void *, size_t);
  unsigned FUN_141b796f0(const StreamPtr &);
};
} // namespace DataReader
// src: PC_PDB_2019 0x141b71170
void IterateArchivePathStrings(const StreamPtr &arspStream,
                               const IPathStringIterator &arFunctor) {
  unsigned magic = 0;
  size_t nread = 0;
  if (arspStream->ReadAt(&magic, sizeof(magic), 0, nread))
    return;
  if (magic == 0x58445442) {
    Header hdr;
    if (arspStream->ReadAt(&hdr, sizeof(hdr), 0, nread) || hdr.version > 1 ||
        !hdr.stringTableOffset ||
        hdr.stringTableOffset >= arspStream->totalSize)
      return;
    const size_t offset = hdr.stringTableOffset;
    const unsigned count = hdr.numFiles;
    DataReader::StringLoader sloader(offset, count);
    if (sloader.NextStringIndex < sloader.TotalStrings) {
      if (sloader.FUN_141b78970(arspStream, &sloader.CurrentStringLength,
                                sizeof(sloader.CurrentStringLength)) ||
          sloader.FUN_141b78970(arspStream, sloader.CurrentString,
                                sloader.CurrentStringLength))
        sloader.CurrentStringLength = 0;
      ++sloader.NextStringIndex;
    } else
      sloader.CurrentStringLength = 0;
    sloader.CurrentString[sloader.CurrentStringLength] = 0;
    for (unsigned i = 0; i < sloader.TotalStrings; ++i) {
      arFunctor(sloader.CurrentString);
      sloader.FUN_141b796f0(arspStream);
    }
  } else if (magic == 0x415342) {
    ArchiveDirectory bsa;
    bsa.FUN_141b740c0(arspStream, true);
    if (!bsa.result) {
      const char *folder = bsa.folderNames, *file = bsa.fileNames;
      for (unsigned i = 0; i < bsa.folderCount; ++i) {
        for (unsigned j = 0; j < bsa.folderList[i].fileCount; ++j) {
          char fullPath[259];
          strcpy_s(fullPath, sizeof(fullPath), folder);
          strcat_s(fullPath, sizeof(fullPath), "//");
          strcat_s(fullPath, sizeof(fullPath), file);
          arFunctor(fullPath);
          file += strlen(file) + 1;
        }
        folder += strlen(folder) + 1;
      }
    }
  }
}
} // namespace Archive2
} // namespace BSResource
}   // namespace f4m_141b71170

// @f4 0x141b717a0
namespace f4m_141b717a0 {
// Source: disassembly of 0x141b717a0 (and its twin 0x141b718c0, the Entry constructor 0x141b74500) + PDB class layouts
// (Index, Entry, EntryHeader, Loose, CursorWithEntry, SDirectory2::Cursor, BPTree, NameTable) and PDB function facts
// (parameter / local names); callee names from the symbol map.

namespace BSStringPool {
    class Entry;
}

// Q5: private copy of the layout-only shared BSFixedString (the shared header declares no members yet); methods by
// their symbol-map names
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& arString);
    BSFixedString(BSFixedString&& arString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);

    BSStringPool::Entry* pData;   // 0x0
};

namespace BSResource {
class Location;
class Stream;
class AsyncStream;

// src: PC_PDB_2019 BSResource::ID (FileID base: uiFile, uiExt; uiDir)
struct FileID {
    uint32_t uiFile;   // 0x0
    uint32_t uiExt;    // 0x4
};

struct ID : public FileID {
    uint32_t uiDir;    // 0x8
};
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 BSTSmartPointer (8 bytes: pPtr)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;   // 0x0
};

namespace BSBTreeFile {
// src: PC_PDB_2019 BSBTreeFile::MemoryPager (4 bytes)
class MemoryPager {
public:
    uint32_t uiPageSize;   // 0x00
};

// src: PC_PDB_2019 BSBTreeFile::PageBasics / PGFSEDL (empty policy bases of the tree)
template <class Key, unsigned int PageSize>
struct PageBasics {
};

template <class Entry, class Key, unsigned int PageSize>
struct PGFSEDL : public PageBasics<Key, PageSize> {
    typedef Entry EntryType;   // src: reasoned (the tree's entry type)
};

template <class Pager, class Policy, unsigned int Depth>
class BPTree : public Policy {
public:
    // src: PC_PDB_2019 PagePtr (8 bytes: pIN / pLN / pV)
    class PagePtr {
    public:
        void* pV;
    };

    // src: PC_PDB_2019 Cursor
    struct Cursor {
        struct PageEntry {
            PagePtr pPage;          // 0x00
            uint64_t uiPageIndex;   // 0x08
        };

        PageEntry PageA[Depth];
        uint32_t uiPosA[Depth];
        uint32_t uiDepth;
    };

    bool CursorGoto(Cursor& arCursor, const BSResource::ID& arKey) const;
    bool CursorInsertAt(Cursor& arCursor, const typename Policy::EntryType& arEntry,
                        typename Policy::EntryType& arOld, bool abFound);

    Pager* pFPol;                // 0x00
    PagePtr pRoot;               // 0x08
    uint64_t uiRootPageIndex;    // 0x10
    uint32_t uiActive;           // 0x18
    uint32_t uiDepth;            // 0x1c
};
}

// src: PC_PDB_2019 BSTSmallIndexScatterTableUtil (empty base)
struct BSTSmallIndexScatterTableUtil {
};

// src: PC_PDB_2019 type name of Index::NameTable
template <class Ptr, class Access>
struct BSTSmallIndexScatterTableTraits {
};

// src: PC_PDB_2019 BSTSmallIndexScatterTable<...> (32 bytes)
template <class Traits>
class BSTSmallIndexScatterTable;

template <class Ptr, class Access>
class BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<Ptr, Access> >
    : public BSTSmallIndexScatterTableUtil, public Access {
public:
    uint32_t* pTableA;     // 0x08
    uint32_t uiSize;       // 0x10
    uint32_t uiMask;       // 0x14
    uint32_t uiAvail;      // 0x18
    uint32_t uiLastFree;   // 0x1c
};

namespace BSResource {
namespace Archive2 {
struct RegisteredEvent;
struct ClearRegistryEvent;

class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent> {
public:
    // src: PC_PDB_2019 BSResource::Archive2::Index::NameIDAccess (empty)
    struct NameIDAccess {
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::EntryHeader (16 bytes)
    struct EntryHeader {
        // src: reasoned (a new header: the name, no data file, no chunks, type 0)
        EntryHeader(const ID& arNameID) : NameID(arNameID), DataFileIndex(0), ChunkCount(0), ChunkOffsetOrType(0) {}

        ID NameID;                     // 0x00
        uint8_t DataFileIndex;         // 0x0c
        uint8_t ChunkCount;            // 0x0d
        uint16_t ChunkOffsetOrType;    // 0x0e
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::Loose (16 bytes)
    struct Loose {
        // src: reasoned (builds the loose-file payload from a name and its location)
        Loose(const BSFixedString& arNameText, Location* apLocation) : pLocation(apLocation), NameText(arNameText) {}
        // src: reasoned (move: takes the name, clears the source location)
        Loose(Loose&& arLoose) : pLocation(arLoose.pLocation), NameText(static_cast<BSFixedString&&>(arLoose.NameText))
        {
            arLoose.pLocation = 0;
        }

        Location* pLocation;      // 0x00
        BSFixedString NameText;   // 0x08
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::Entry (40 bytes); body from 0x141b74500
    class Entry : public EntryHeader {
    public:
        Entry(const ID& arNameID, Loose&& amLoose) : EntryHeader(arNameID)
        {
            new (Buffer) Loose(static_cast<Loose&&>(amLoose));
            StringName = reinterpret_cast<Loose*>(Buffer)->NameText;
        }
        // src: reasoned (type 0 = a loose file: the buffer holds a Loose)
        ~Entry()
        {
            if (ChunkOffsetOrType == 0)
                reinterpret_cast<Loose*>(Buffer)->~Loose();
        }
        const Entry& operator=(const Entry& arEntry);

        char Buffer[16];            // 0x10
        BSFixedString StringName;   // 0x20
    };

    // src: PC_PDB_2019 BSResource::Archive2::Index::Pager (base MemoryPager)
    class Pager : public BSBTreeFile::MemoryPager {
    };

    typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16> Tree;   // src: reasoned (short name)

    // src: PC_PDB_2019 BSResource::Archive2::Index::CursorWithEntry (368 bytes)
    class CursorWithEntry : public Tree::Cursor {
    public:
        Entry E;   // 0x148
    };

    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > NameTable;   // 0x10
    BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> DataFileA[256];              // 0x30
    BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> AsyncDataFileA[256];    // 0x830
    ID DataFileNameIDA[256];                                                               // 0x1030
    uint32_t DataFileCount;                                                                // 0x1c30
    Tree Tr;                                                                               // 0x1c38
    BSReadWriteLock Lock;                                                                  // 0x1c58
};
}

namespace SDirectory2 {
// src: PC_PDB_2019 BSResource::SDirectory2::HandlePolicy (empty)
struct HandlePolicy {
};

// src: PC_PDB_2019 BSResource::SDirectory2::WriterHandlePolicy<BSResource::SDirectory2::Cursor> (1 byte)
template <class T>
struct WriterHandlePolicy : public HandlePolicy {
};

// src: PC_PDB_2019 BSResource::SDirectory2::Cursor (376 bytes)
class Cursor : public Archive2::Index::CursorWithEntry {
public:
    Archive2::Index* pIndex;   // 0x170
};

// src: PC_PDB_2019 0x141b717a0 (params arWriter, arNameID, apNameText, apLocation; local e)
void Register(const BSTSmartPointer<Cursor, WriterHandlePolicy>& arWriter, const ID& arNameID, const char* apNameText,
              Location* apLocation)
{
    Archive2::Index::Entry e(arNameID, Archive2::Index::Loose(BSFixedString(apNameText), apLocation));   // Q14: the name as an explicit temporary
    Archive2::Index* pIndex = arWriter->pIndex;   // src: reasoned
    pIndex->Tr.CursorInsertAt(*arWriter, e, arWriter->E, pIndex->Tr.CursorGoto(*arWriter, e.NameID));
    arWriter->E = e;
}
}
}
}   // namespace f4m_141b717a0

// @f4 0x141b718c0
namespace f4m_141b718c0 {
namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString&);
    BSFixedString(BSFixedString&&);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
    BSStringPool::Entry* pData;
};

template<class T, class Policy> class BSTSmartPointer
{
public:
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class Event> class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template<class Container, class Access> struct BSTSmallIndexScatterTableTraits;
template<class Traits> class BSTSmallIndexScatterTable
{
    uint64_t uiUnknown00; // meaning unknown
    uint32_t* table;
    uint32_t capacity, mask, freeCount, lastFree;
};

// Private field names without symbols are inferred from their use.
namespace BSBTreeFile
{
    template<class E, class K, int PageSize> struct PGFSEDL
    {
        typedef E Entry;
        typedef K Key;
    };
    template<class Pager, class Format, int Levels> class BPTree
    {
    public:
        Pager* pFPol;
        struct Cursor
        {
            struct PageEntry { void* node; uint64_t pageID; };
            PageEntry PageA[Levels];
            uint32_t uiPosA[Levels]; // Selected slot at each cursor level.
            uint32_t uiDepth;
        };
        bool CursorGoto(Cursor&, const typename Format::Key&) const;
        bool CursorInsertAt(Cursor&, const typename Format::Entry&, typename Format::Entry&, bool);
    };
}

namespace BSResource
{
    class Location;
    class Stream;
    class AsyncStream;
    struct FileID
    {
        FileID(const FileID& other) : uiFile(other.uiFile), uiExt(other.uiExt) {}
        uint32_t uiFile, uiExt;
    };
    struct ID : FileID { uint32_t uiDir; };
    namespace Archive2
    {
        class RegisteredEvent;
        struct ClearRegistryEvent;
        class Index : public BSTEventSink<RegisteredEvent>, public BSTEventSink<ClearRegistryEvent>
        {
        public:
            class Pager;
            struct NameIDAccess;
            struct Loose
            {
                Loose(Location* loc, const BSFixedString& text) : location(loc), name(text) {}
                Loose(Loose&& other) : location(other.location), name(static_cast<BSFixedString&&>(other.name))
                {
                    other.location = nullptr;
                }
                Location* location;
                BSFixedString name;
            };
            struct EntryHeader
            {
                EntryHeader(const ID& source) : id(source), dataFileIndex(0), uiUnknown0D(0), flags(0) {}
                ID id;
                uint8_t dataFileIndex;
                uint8_t uiUnknown0D; // meaning unknown
                uint16_t flags;
            };
            class Entry : public EntryHeader
            {
            public:
                Entry(const ID& id, Loose&& file) : EntryHeader(id)
                {
                    new (Buffer) Loose(static_cast<Loose&&>(file));
                    StringName = reinterpret_cast<Loose*>(Buffer)->name;
                }
                ~Entry()
                {
                    if (flags == 0)
                        reinterpret_cast<Loose*>(Buffer)->~Loose();
                }
                const Entry& operator=(const Entry&);
                char Buffer[16]; // Storage for the active entry payload.
                BSFixedString StringName;
            };
            typedef BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16> Tree;
            class CursorWithEntry : public Tree::Cursor
            {
            public:
                Entry entry;
            };
            BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<ID*, NameIDAccess> > nameTable;
            BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> streams[256];
            BSTSmartPointer<AsyncStream, BSTSmartPointerIntrusiveRefCount> asyncStreams[256];
            ID dataFileIDs[256];
            uint32_t dataFileCount;
            Tree tree;
        };
    }
    namespace SDirectory2
    {
        class Cursor : public Archive2::Index::CursorWithEntry
        {
        public:
            Archive2::Index* pIndex;
        };
        struct WriterHandlePolicy;
        void Register(const BSTSmartPointer<Cursor, WriterHandlePolicy>& arWriter, const ID& arNameID,
                      const BSFixedString& arNameText, Location* apLocation);
    }
}

// src: PC_PDB_2019 0x141b718c0
void BSResource::SDirectory2::Register(const BSTSmartPointer<Cursor, WriterHandlePolicy>& arWriter,
    const ID& arNameID, const BSFixedString& arNameText, Location* apLocation)
{
    typedef Archive2::Index Index;
    Index::Entry e(arNameID, Index::Loose(apLocation, arNameText));
    Index& index = *arWriter.pPtr->pIndex;
    Cursor& cursor = *arWriter.pPtr;
    bool found = index.tree.CursorGoto(cursor, e.id);
    index.tree.CursorInsertAt(cursor, e, cursor.entry, found);
    arWriter.pPtr->entry = e;
}
}   // namespace f4m_141b718c0

// @f4 0x141b719d0
namespace f4m_141b719d0 {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

private:
    const char* data;
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }

private:
    T* ptr;
};

namespace BSResource {
class Location;

struct ID {
    uint32_t file;
    uint32_t extension;
    uint32_t directory;

    uint64_t fileKey() const { return (static_cast<uint64_t>(extension) << 32) | file; }
};

namespace Archive2 {
namespace Index {
class Pager;

struct LooseFile {
    Location* location;
    BSFixedString name;
};

struct ArchivedFile {
    uint64_t offset;
    uint64_t packedSizes;
};

class Entry {
public:
    Entry(const Entry& other)
        : id(other.id), attributes(other.attributes), flags(other.flags), archiveIndex(other.archiveIndex),
          name(other.name)
    {
        if (other.archiveIndex != 0) {
            new (&source) ArchivedFile(other.archivedFile());
        } else {
            new (&source) LooseFile(other.looseFile());
        }
    }

    ~Entry()
    {
        if (archiveIndex == 0) {
            reinterpret_cast<LooseFile*>(&source)->~LooseFile();
        }
    }

    const Entry& operator=(const Entry& other);
    void SetID(const ID& replacement)
    {
        id.directory = replacement.directory;
        const uint64_t fileKey = replacement.fileKey();
        id.file = static_cast<uint32_t>(fileKey);
        id.extension = static_cast<uint32_t>(fileKey >> 32);
    }

    ID id;

private:
    const LooseFile& looseFile() const { return *reinterpret_cast<const LooseFile*>(&source); }
    const ArchivedFile& archivedFile() const { return *reinterpret_cast<const ArchivedFile*>(&source); }

    uint8_t attributes;
    uint8_t flags;
    uint16_t archiveIndex;
    std::aligned_storage<sizeof(LooseFile), __alignof(LooseFile)>::type source;
    BSFixedString name;
};
}
}
}

namespace BSBTreeFile {
template <class Entry, class Key, unsigned PageSize>
struct PGFSEDL {
    typedef Entry EntryType;
    typedef Key KeyType;
};

template <class Pager, class Layout, unsigned Order>
class BPTree {
public:
    struct Cursor {
        unsigned char traversalState[0x148];
    };

    bool CursorGoto(Cursor& cursor, const typename Layout::KeyType& key) const;
    bool CursorInsertAt(Cursor& cursor, const typename Layout::EntryType& entry,
                        typename Layout::EntryType& previousEntry, bool found);
};
}

namespace BSResource {
namespace SDirectory2 {
typedef BSBTreeFile::BPTree<Archive2::Index::Pager,
                           BSBTreeFile::PGFSEDL<Archive2::Index::Entry, ID, 4096>, 16> DirectoryTree;

struct DirectoryIndex {
    unsigned char pageState[0x1c38];
    DirectoryTree tree;
};

class Cursor : public DirectoryTree::Cursor {
public:
    Archive2::Index::Entry entry;
    DirectoryIndex* directory;
};

struct WriterHandlePolicy;

// src: PC_PDB_2019 0x141b719d0
void ReplicateTo(const BSTSmartPointer<Cursor, WriterHandlePolicy>& writer, const ID& id)
{
    Archive2::Index::Entry entry(writer.get()->entry);
    entry.SetID(id);
    Cursor* const cursor = writer.get();
    DirectoryIndex* const directory = cursor->directory;
    const bool found = directory->tree.CursorGoto(*cursor, entry.id);
    directory->tree.CursorInsertAt(*cursor, entry, cursor->entry, found);
    writer.get()->entry = entry;
}
}
}
}   // namespace f4m_141b719d0
