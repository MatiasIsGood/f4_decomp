// src/f4staging/f4blk_141b70000_2_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include <new>

// @f4 0x141b721a0
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_141b721a0 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class ScrapHeap;

// src: PDB 1.10.155 (the scrap allocator base: the scrap heap pointer)
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};

// src: PDB 1.10.155 (the scrap allocator: its private base and the allocate call)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase {
public:
  void *Allocate(unsigned int auiSize) const;
};

// src: PDB 1.10.155 (the arena: its pages, iterator, members and the entry allocation)
template <typename TEntryType, typename TAllocatorType, unsigned int CountC>
class BSTObjectArena : protected TAllocatorType {
public:
  struct Page {
    char cBuffer[CountC * sizeof(TEntryType)];
    Page *pNext;
  };
  struct Iterator {
    TEntryType *pCurrPos;
    Page *pCurrPage;
    Iterator(TEntryType *apCurrPos, Page *apCurrPage)
        : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}
    bool operator!=(const Iterator &arOther) const {
      return pCurrPos != arOther.pCurrPos;
    }
    Iterator &operator++() {
      if (++pCurrPos >= PageEndT(pCurrPage)) {
        pCurrPage = pCurrPage->pNext;
        if (pCurrPage)
          pCurrPos = reinterpret_cast<TEntryType *>(pCurrPage);
      }
      return *this;
    }
  };
  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0),
        pCurrHeadPos(0), Size(0) {}
  ~BSTObjectArena();
  TEntryType *Allocate(const TEntryType &arEntry) {
    TEntryType *entry = static_cast<TEntryType *>(Reserve());
    new (entry) TEntryType(arEntry);
    return entry;
  }
  Iterator begin() const {
    return pCurrHeadPos == pCurrAddPos
               ? end()
               : Iterator(pHead ? reinterpret_cast<TEntryType *>(pCurrHeadPos)
                                : 0,
                          pHead);
  }
  Iterator end() const {
    TEntryType *entry = reinterpret_cast<TEntryType *>(pCurrAddPos);
    if (pCurr && entry >= PageEndT(pCurr) && pCurr->pNext)
      entry = reinterpret_cast<TEntryType *>(pCurr->pNext);
    return Iterator(entry, 0);
  }

private:
  static const char *PageEnd(const Page *apPage) {
    return apPage->cBuffer + sizeof(apPage->cBuffer);
  }
  static const TEntryType *PageEndT(const Page *apPage) {
    return reinterpret_cast<const TEntryType *>(PageEnd(apPage));
  }
  void *Reserve() {
    if (!pCurr || pCurrAddPos == PageEnd(pCurr)) {
      Page *page;
      if (pAvail) {
        page = pAvail;
        pAvail = page->pNext;
      } else {
        page = static_cast<Page *>(TAllocatorType::Allocate(sizeof(Page)));
      }
      if (page) {
        page->pNext = 0;
        *ppTail = page;
        ppTail = &page->pNext;
        pCurr = page;
      } else {
        page = 0;
        pCurr = 0;
      }
      pCurrAddPos = reinterpret_cast<char *>(page);
      if (!pCurrHeadPos)
        pCurrHeadPos = reinterpret_cast<char *>(page);
    }
    ++Size;
    void *result = pCurrAddPos;
    pCurrAddPos = reinterpret_cast<char *>(result) + sizeof(TEntryType);
    return result;
  }
  Page *pHead;
  Page **ppTail;
  Page *pCurr;
  Page *pAvail;
  char *pCurrAddPos;
  char *pCurrHeadPos;
  unsigned int Size;
};

namespace BSResource {

class Location;

// src: PDB 1.10.155 (the file identifier: file and extension words)
struct FileID {
  unsigned int uiFile;
  unsigned int uiExt;
  FileID(unsigned int auiFile, unsigned int auiExt);
  unsigned __int64 QFileAndExt() const {
    return ((unsigned __int64)uiExt << 32) | uiFile;
  }
  void SetFileAndExt(unsigned __int64 aulFileAndExt) {
    uiFile = (unsigned int)aulFileAndExt;
    uiExt = (unsigned int)(aulFileAndExt >> 32);
  }
  const FileID &operator=(const FileID &aRhs) {
    uiFile = aRhs.uiFile;
    uiExt = aRhs.uiExt;
    return *this;
  }
};

// src: PDB 1.10.155 (the resource identifier: the file identifier base and the directory word)
struct ID : FileID {
  unsigned int uiDir;
  ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt)
      : FileID(auiFile, auiExt), uiDir(auiDir) {}
  const ID &operator=(const ID &aRhs) {
    uiDir = aRhs.uiDir;
    SetFileAndExt(aRhs.QFileAndExt());
    return *this;
  }
};

} // namespace BSResource

namespace BSBTreeFile {

// src: PDB 1.10.155 (the tree policy for the archive index: the entry and key types are carried as typedefs here)
template <typename TEntryType, typename TKeyType, unsigned int PageSizeC>
struct PGFSEDL {
  typedef TEntryType EntryType;
  typedef TKeyType KeyType;
};

// src: PDB 1.10.155 (the tree: its cursor, page pointer and members; the cursor release and the declared calls)
template <typename TPagerType, typename TPolicyType, unsigned int DepthC>
class BPTree {
public:
  struct PagePtr {
    void *pV;
  };
  struct Cursor {
    struct PageEntry {
      PagePtr pPage;
      unsigned __int64 uiPageIndex;
    };
    PageEntry PageA[DepthC];
    unsigned int uiPosA[DepthC];
    unsigned int uiDepth;
  };
  TPagerType *pFPol;
  PagePtr pRoot;
  unsigned __int64 uiRootPageIndex;
  unsigned int uiActive;
  unsigned int uiDepth;
  bool CursorGoto(Cursor &arCursor,
                  const typename TPolicyType::KeyType &arKey) const;
  bool CursorNext(Cursor &arCursor,
                  typename TPolicyType::EntryType &arEntry) const;
  bool CursorInsertAt(Cursor &arCursor,
                      const typename TPolicyType::EntryType &arEntry,
                      typename TPolicyType::EntryType &arPrevEntry,
                      bool abFound);
  void CursorRelease(Cursor &arCursor) const {
    if (arCursor.uiDepth) {
      unsigned int index = arCursor.uiDepth - 1;
      do {
        arCursor.PageA[index].uiPageIndex = 0;
        arCursor.uiPosA[index] = 0;
      } while (index--);
      arCursor.uiDepth = 0;
    }
  }
};

} // namespace BSBTreeFile

namespace BSResource {
namespace Archive2 {
// src: PDB 1.10.155 (the archive index: its pager, entry records, cursor with entry, tree and lock; the gap before the tree is ours)
class Index {
public:
  class Pager {
    unsigned int unknown000;
  };
  struct Chunk {
    unsigned __int64 DataFileOffset;
    unsigned int CompressedSize;
    unsigned int UncompressedSize;
  };
  struct Loose {
    BSResource::Location *pLocation;
    BSFixedString NameText;
  };
  struct EntryHeader {
    ID NameID;
    unsigned char DataFileIndex;
    unsigned char ChunkCount;
    unsigned short ChunkOffsetOrType;
    EntryHeader(const EntryHeader &arOther)
        : NameID(arOther.NameID), DataFileIndex(arOther.DataFileIndex),
          ChunkCount(arOther.ChunkCount),
          ChunkOffsetOrType(arOther.ChunkOffsetOrType) {}
  };
  class Entry : public EntryHeader {
  public:
    char Buffer[16];
    BSFixedString StringName;
    Entry(const Entry &arRhs)
        : EntryHeader(arRhs), StringName(arRhs.StringName) {
      if (arRhs.QIsChunk())
        new (Buffer) Chunk(*arRhs.QChunk());
      else
        new (Buffer) Loose(*arRhs.QLoose());
    }
    bool QIsChunk() const { return ChunkOffsetOrType != 0; }
    Chunk *QChunk() { return reinterpret_cast<Chunk *>(Buffer); }
    const Chunk *QChunk() const {
      return reinterpret_cast<const Chunk *>(Buffer);
    }
    Loose *QLoose() { return reinterpret_cast<Loose *>(Buffer); }
    const Loose *QLoose() const {
      return reinterpret_cast<const Loose *>(Buffer);
    }
  };
  class CursorWithEntry
      : public BSBTreeFile::BPTree<
            Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16>::Cursor {
  public:
    Entry E;
  };
  unsigned char unknown000[0x1c38];
  BSBTreeFile::BPTree<Index::Pager,
                      BSBTreeFile::PGFSEDL<Index::Entry, ID, 4096>, 16>
      Tr;
  BSReadWriteLock Lock;
};
} // namespace Archive2

namespace SDirectory2 {
class Cursor;
// src: PDB 1.10.155 (the thread cursor: only the cursor access is declared)
class ThreadCursor {
public:
  Cursor *GetCursor();
};
// src: PDB 1.10.155 (the directory cursor: the cursor with entry base and the index pointer)
class Cursor : public Archive2::Index::CursorWithEntry {
public:
  Archive2::Index *pIndex;
};

extern "C" ThreadCursor *DAT_145c05ff0;

// src: PC_PDB_2019 0x141b721a0
void ReplicateDirTo(const ID &arSourceDirID, const ID &arDestDirID,
                    bool abFilterExt, unsigned int aExtFilter) {
  BSTObjectArena<Archive2::Index::Entry, BSTObjectArenaScrapAlloc, 32> arena;
  Cursor *cursor = DAT_145c05ff0->GetCursor();
  cursor->pIndex->Lock.LockForRead();
  cursor->pIndex->Tr.CursorGoto(*cursor, arSourceDirID);
  while (cursor->pIndex->Tr.CursorNext(*cursor, cursor->E)) {
    if (cursor->E.NameID.uiDir != arSourceDirID.uiDir)
      break;
    if (!abFilterExt || cursor->E.NameID.uiExt == aExtFilter)
      arena.Allocate(cursor->E);
  }
  cursor->pIndex->Tr.CursorRelease(*cursor);
  cursor->pIndex->Lock.UnlockRead();

  cursor = DAT_145c05ff0->GetCursor();
  cursor->pIndex->Lock.LockForWrite();
  BSTObjectArena<Archive2::Index::Entry, BSTObjectArenaScrapAlloc,
                 32>::Iterator it = arena.begin();
  BSTObjectArena<Archive2::Index::Entry, BSTObjectArenaScrapAlloc,
                 32>::Iterator end = arena.end();
  for (; it != end; ++it) {
    Archive2::Index::Entry *entry = it.pCurrPos;
    entry->NameID = ID(arDestDirID.uiDir, entry->NameID.uiFile, entry->NameID.uiExt);
    Archive2::Index *index = cursor->pIndex; // Q14: kept for the bytes (the PDB lists no such local); 988 B with it (exact), 988 B without it with 88 bytes differing
    index->Tr.CursorInsertAt(*cursor, *entry, cursor->E,
                             index->Tr.CursorGoto(*cursor, entry->NameID));
  }
  cursor->pIndex->Tr.CursorRelease(*cursor);
  cursor->pIndex->Lock.UnlockWrite();
}
} // namespace SDirectory2
} // namespace BSResource
}   // namespace f4m_141b721a0
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
