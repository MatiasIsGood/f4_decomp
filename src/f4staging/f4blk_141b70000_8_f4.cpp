// src/f4staging/f4blk_141b70000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"

// @f4 0x141b78800
namespace f4m_141b78800 {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long dwTlsIndex, void *lpTlsValue);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSFixedString {
public:
  BSFixedString();
  const char *pString;
};

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantSpinLock {
  long value;
  void Lock() {
    SpinWait spin;
    while (_InterlockedCompareExchange(&value, 1, 0) != 0)
      spin.wait();
    _mm_mfence();
  }
  void Unlock() {
    _mm_mfence();
    _InterlockedExchange(&value, 0);
  }
};

template <class T> struct BSAutoLockNR {
  T *pLock;
  explicit BSAutoLockNR(T &lock) : pLock(&lock) { pLock->Lock(); }
  ~BSAutoLockNR() {
    if (pLock)
      pLock->Unlock();
  }
};

namespace BSResource {
struct ID {
  unsigned file, ext, dir;
};
namespace Archive2 {
namespace Index {
class Entry {
public:
  unsigned char data[40];
};
} // namespace Index
} // namespace Archive2
} // namespace BSResource

namespace BSBTreeFile {
class MemoryPager {};
} // namespace BSBTreeFile

namespace BSResource {
namespace Archive2 {
namespace Index {
class Pager : public BSBTreeFile::MemoryPager {};
} // namespace Index
} // namespace Archive2
} // namespace BSResource

namespace BSBTreeFile {
template <class T, class KEY, unsigned PAGE_SIZE> struct PGFSEDL {};

template <class PAGER, class IMPL, unsigned MAX_DEPTH> class BPTree {
public:
  struct PagePtr {
    void *pPage;
    unsigned __int64 uiIndex;
  };
  struct Cursor {
    Cursor();
    PagePtr Pages[MAX_DEPTH];
    unsigned Positions[MAX_DEPTH];
    unsigned uiDepth;
  };
};

typedef BPTree<BSResource::Archive2::Index::Pager,
               PGFSEDL<BSResource::Archive2::Index::Entry, BSResource::ID, 4096>, 16>
    IndexTree;
} // namespace BSBTreeFile

namespace BSResource {
namespace SDirectory2 {

struct Directory2Root {
  void *pVTable;
  char pager[1];
};
extern Directory2Root *DAT_145c05fe8;

struct Cursor : BSBTreeFile::IndexTree::Cursor {
  unsigned __int64 uiOffset;
  unsigned uiFlags;
  unsigned uiLimit;
  char data[0x10];
  BSFixedString name;
  void *pPager;

  __forceinline Cursor(Directory2Root *apRoot)
      : uiOffset(0), uiFlags(0), uiLimit(0x100000), pPager(&apRoot->pager) {}

  static void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
};

template <class T> struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Add(T value) {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
  }
};

class BSTEventSinkBase {
public:
  virtual void Slot0();
};

class ThreadCursor : public BSTEventSinkBase {
public:
  unsigned uiSingletonState;
  BSNonReentrantSpinLock Lock;
  PtrArray<Cursor *> CursorA;
  unsigned TlsSlot;

  Cursor *GetCursor();
};

// src: PC_PDB_2019 0x141b78800
Cursor *ThreadCursor::GetCursor() {
  Cursor *pCursor = static_cast<Cursor *>(TlsGetValue(TlsSlot));
  if (!pCursor) {
    pCursor = new Cursor(DAT_145c05fe8);
    TlsSetValue(TlsSlot, pCursor);
    BSAutoLockNR<BSNonReentrantSpinLock> lock(Lock);
    CursorA.Add(pCursor);
  }
  return pCursor;
}

} // namespace SDirectory2
} // namespace BSResource
}   // namespace f4m_141b78800

// @f4 0x141b78e80
namespace f4m_141b78e80 {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSResource { namespace Archive2 { namespace Index {
struct EntryHeader { ID id; uint32_t flags; };
class Entry : public EntryHeader {
public:
    char Buffer[16];
    BSFixedString StringName;
    Entry(const Entry&);
};
} } }

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSResource::Archive2::Index::Entry ArchiveEntry;
// src: PC_PDB_2019 0x141b78e80
template<>
void PGFSEDL<ArchiveEntry, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const ArchiveEntry& entry, unsigned pos, BSResource::ID& split)
{
    if (pos < Half) {
        CopyEntries(dest->EntryA, src->EntryA + Half, Half);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(ArchiveEntry));
            ArchiveEntry* first = src->EntryA + pos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (src->EntryA + pos) ArchiveEntry(entry);
        src->SetCount(Half + 1);
        dest->SetCount(Half);
        split.Set(src->EntryA[Half].id);
    } else {
        pos -= Half;
        CopyEntries(dest->EntryA, src->EntryA + Half, pos);
        new (dest->EntryA + pos) ArchiveEntry(entry);
        const unsigned count = Half - pos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(ArchiveEntry));
            const ArchiveEntry* first = src->EntryA + (pos + Half);
            memcpy_s(dest->EntryA + (pos + 1), bytes, first, bytes);
        }
        src->SetCount(Half);
        dest->SetCount(Half + 1);
        split.Set(src->EntryA[Half - 1].id);
    }
}
}
}   // namespace f4m_141b78e80
