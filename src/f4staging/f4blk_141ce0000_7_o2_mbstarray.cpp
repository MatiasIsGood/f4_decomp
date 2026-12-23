// src/f4staging/f4blk_141ce0000_7_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <string.h>

// @f4 0x141ce7f60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141ce7f60 {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() throw();
};

namespace BSBTreeFile {
class MemoryPager {
public:
  bool AcquireRoot(void *&, unsigned __int64 &, unsigned &) throw();

protected:
  MemoryPager(unsigned, unsigned) throw();
  unsigned uiPageSize;
};
} // namespace BSBTreeFile
namespace BSGraphics {
class Renderer {
public:
  static bool IsFormatSRGB(unsigned) throw();
};
} // namespace BSGraphics
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArray() throw() {}
  explicit BSTArray(unsigned n) throw() {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f(this);
    InitialReserve(f, n, sizeof(T));
  }
};

class NiObject : public NiRefObject {};
class NiTexture : public NiObject {
protected:
  const char *m_kName;
  unsigned uiFlags;
  NiTexture *m_pkPrev, *m_pkNext;
  void *spStream, *pRendererTexture;
  unsigned char DesiredDegradeLevel, SavedDegradeLevel;
  bool m_bIsDDX : 1;
  bool m_bIsSRGB : 1;
};
namespace BSTextureArray {
struct Info {
  unsigned uiWidth, uiHeight, uiFormat, uiUserKey;
  Info() {}
  Info(const Info &o)
      : uiWidth(o.uiWidth), uiHeight(o.uiHeight), uiFormat(o.uiFormat),
        uiUserKey(o.uiUserKey) {}
};
class Texture : public NiTexture {
protected:
  Texture(const Info &arInfo) throw();

public:
  virtual ~Texture() throw();
  float *pfLODLevel;
  void *pLODLevelsBuffer;
  bool bDirty;
};
struct PagerType : BSBTreeFile::MemoryPager {
  PagerType() : MemoryPager(0, 2048) {}
};
struct Tree {
  struct RootPage {
    char entries[2044];
    unsigned header;
  };
  struct Head {
    PagerType *pg;
    void *root;
  } head;
  unsigned __int64 rootIdx;
  unsigned uiActive, uiDepth;
  Tree(PagerType *p) : rootIdx(0), uiActive(0), uiDepth(0) {
    Head init = {p, 0};
    head = init;
    void *page = 0;
    unsigned fresh = 0;
    bool acquired = head.pg->AcquireRoot(page, rootIdx, fresh);
    head.root = page;
    if (fresh)
      static_cast<RootPage *>(page)->header = 0x80000000;
    uiDepth += acquired;
  }
};
struct Cursor {
  struct PageEntry {
    void *pPage;
    unsigned __int64 uiPageIndex;
    PageEntry() : pPage(0), uiPageIndex(0) {}
  };
  PageEntry aPages[7];
  unsigned auiPositions[6];
  unsigned uiDepth, uiLeafPos;
  Cursor() : uiDepth(0), uiLeafPos(0) {
    memset(auiPositions, 0, sizeof(auiPositions));
  }
};

class MasterTexture;
} // namespace BSTextureArray

class BSTextureArray::MasterTexture : public BSTextureArray::Texture {
public:
  MasterTexture(const Info &arInfo, unsigned auiRequiredSliceCount);
  virtual ~MasterTexture() throw();

private:
  void Initialize() throw();

public:
  struct PhysicalEntry;
  struct VirtualToPhysicalEntry {
    unsigned ID[3], uiRefCount;
    PhysicalEntry *pEntry;
    unsigned uiPriority, uiLastPrefetchFrame;
  };
  struct Cursor Cursor;
  Info CreationInfo;
  PagerType Pg;
  Tree IDToVirtualTree;
  BSTArray<VirtualToPhysicalEntry> VirtualToPhysicalA;
  BSTArray<unsigned> VirtualPriorizedA;
  BSTArray<unsigned> VirtualAvailableA;
  PhysicalEntry *PhysicalEntryA;
  PhysicalEntry *pFree;
  PhysicalEntry *pLRU;
  MasterTexture *pNext;
  BSReadWriteLock Lock;
  unsigned uiTotalEntry;
  unsigned uiUsedSlices;
  bool bMappingPending;
};

// src: PC_PDB_2019 0x141ce7f60
BSTextureArray::MasterTexture::MasterTexture(const Info &arInfo,
                                             unsigned auiRequiredSliceCount)
    : Texture(arInfo), CreationInfo(arInfo), IDToVirtualTree(&Pg),
      VirtualToPhysicalA(auiRequiredSliceCount),
      VirtualPriorizedA(auiRequiredSliceCount), PhysicalEntryA(0), pFree(0),
      pLRU(0), pNext(0), Lock(), uiTotalEntry(auiRequiredSliceCount),
      uiUsedSlices(0), bMappingPending(false) {
  m_bIsSRGB = BSGraphics::Renderer::IsFormatSRGB(arInfo.uiFormat);
  Initialize();
}
}   // namespace f4m_141ce7f60
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
