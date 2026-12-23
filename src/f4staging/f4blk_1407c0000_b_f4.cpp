// src/f4staging/f4blk_1407c0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407cb3a0
namespace f4m_1407cb3a0 {
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, unsigned*);
class BSBitFieldHeapAllocator {
public:
    unsigned* allocation;
    void Allocate(unsigned words);
    BSBitFieldHeapAllocator() : allocation(0) {}
};
template<class Allocator> class BSBitField : public Allocator {
    union { unsigned* heap; unsigned local; };
    unsigned words;
public:
    static void* operator new(size_t bytes) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(bytes, 0, false);
    }
    explicit BSBitField(unsigned bits) : heap(0), words((bits + 31) / 32) {
        if (words > 1) {
            Allocate(words);
            heap = allocation;
        }
    }
    void FUN_1407cb780(unsigned flags);
    unsigned* Data() { return words > 1 ? heap : &local; }
};
class TESFile {
public:
    char fileState[0x2b8];
    unsigned chunkSize;
    bool GetChunkData(void*, unsigned);
};
class BGSTerrainVisibilityData {
    BSBitField<BSBitFieldHeapAllocator>* field;
public:
    void Load(TESFile*);
};
void BGSTerrainVisibilityData::Load(TESFile* file) {
    if (file) {
        unsigned bytes = file->chunkSize;
        if (bytes) {
            if (field) field->FUN_1407cb780(1);
            field = new BSBitField<BSBitFieldHeapAllocator>(bytes * 8);
            file->GetChunkData(field->Data(), bytes / 4 * 4);
        }
    }
}
}   // namespace f4m_1407cb3a0

// @f4 0x1407cbac0
namespace f4m_1407cbac0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
class MemoryManager;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();

inline MemoryManager *GetMemoryManager() throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}

struct MemoryContext {
  unsigned int uiPrevious;
  explicit MemoryContext(unsigned int auiContext) throw() : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
  ~MemoryContext() throw() { DAT_146a8c9c0 = uiPrevious; }
};

class BSBitFieldHeapAllocator;
extern void FUN_1407cb820(BSBitFieldHeapAllocator *self, unsigned int auiNewSize) throw();
class BSBitFieldHeapAllocator {
public:
  unsigned int *pHeap;
  BSBitFieldHeapAllocator() throw() : pHeap(0) {}
  void Allocate(unsigned int auiNewSize) throw() { FUN_1407cb820(this, auiNewSize); }
};

extern void *FUN_1407cb780(void *self, unsigned int arg0) throw();
template <class Allocator> class BSBitField : public Allocator {
public:
  unsigned int *pBits;
  unsigned int uiSize;
  explicit BSBitField(unsigned int auiBits) throw() : pBits(0), uiSize((auiBits + 31) >> 5) {
    if (uiSize > 1) {
      this->Allocate(uiSize);
      pBits = this->pHeap;
    }
  }
  void Delete() throw() { FUN_1407cb780(this, 1); }
  unsigned int *GetData() throw() { return uiSize > 1 ? pBits : reinterpret_cast<unsigned int *>(&pBits); }
  static void *operator new(size_t aSize) throw() { return FUN_141b0efd0(GetMemoryManager(), aSize, 0, false); }
};

class BGSTerrainVisibilityData;
class BGSTerrainVisibilityData {
public:
  void *pData;
  explicit BGSTerrainVisibilityData(BSBitField<BSBitFieldHeapAllocator> *apBits) throw();
  static void *operator new(size_t aSize) throw() { return FUN_141b0efd0(GetMemoryManager(), aSize, 0, false); }
  static void operator delete(void *) throw();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  T *operator->() const throw() { return ptr; }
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
  unsigned totalSize;
  long flags;
  unsigned Open() throw() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous | 14, previous) != previous);
    return DoOpen();
  }
  void Close() throw() {
    long previous;
    do {
      previous = flags;
    } while (_InterlockedCompareExchange(&flags, previous & ~14, previous) != previous);
    DoClose();
  }
  unsigned Read(void *out, size_t size, size_t &actual) throw() {
    return flags & 1 ? 8 : DoRead(out, size, actual);
  }
};
} // namespace BSResource

namespace BGSTerrainVisibilityDataDB {
struct DBTraits {
  struct ArgsType;
  static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, const char *,
                     const ArgsType &, BGSTerrainVisibilityData *&arpResult);
};
} // namespace BGSTerrainVisibilityDataDB

// src: PC_PDB_2019 0x1407cbac0
void BGSTerrainVisibilityDataDB::DBTraits::Create(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &arspStream, const char *, const ArgsType &,
    BGSTerrainVisibilityData *&arpResult) {
  MemoryContext context(0x69);
  if (arspStream->Open() == 0) {
    size_t ui64read = 0;
    unsigned int uisize;
    arspStream->Read(&uisize, 4, ui64read);
    unsigned int uiBits = uisize * 8;
    BSBitField<BSBitFieldHeapAllocator> *pBits = new BSBitField<BSBitFieldHeapAllocator>(uiBits);
    if (arspStream->Read(pBits->GetData(), uisize, ui64read) != 0 || ui64read != uisize) {
      pBits->Delete();
      pBits = 0;
    }
    arpResult = new BGSTerrainVisibilityData(pBits);
    arspStream->Close();
  }
}
}   // namespace f4m_1407cbac0

// @f4 0x1407cbd30
namespace f4m_1407cbd30 {
// BGSTerrainVisibilityDataDB::InitSDM, ported from the BSVisDB twin 0x1427b6750

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct Scope1407cbd30 {
    Scope1407cbd30(uint32_t a_type) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = a_type; }
    ~Scope1407cbd30() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

struct EntryDB1407cbd30 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB1407cbd30* DAT_145a545b8;
extern uint32_t DAT_145a545ac;
extern char DAT_145a545c0[];
EntryDB1407cbd30* FUN_1407cd060(void*);
void FUN_141b7d160(void** out, bool flag);
void FUN_141b7d350(uint32_t id, EntryDB1407cbd30* db);

static inline void Help_1()
{
    if (!DAT_145a545b8)
        DAT_145a545b8 = FUN_1407cd060(DAT_145a545c0);
}

void FUN_1407cbd30()
{
    Scope1407cbd30 scope(9);
    void* root = 0;
    Help_1();
    FUN_141b7d160(&root, false);
    DAT_145a545b8->root = root;
    FUN_141b7d350(DAT_145a545ac, DAT_145a545b8);
}
}   // namespace f4m_1407cbd30
