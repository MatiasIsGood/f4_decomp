// src/f4staging/f4blk_140030000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14003a230
namespace f4m_14003a230 {
struct BSFixedString { ~BSFixedString(); void* data; };
struct StringPair_14003a230 { BSFixedString key; BSFixedString value; };
struct StringPairArray_14003a230 { StringPair_14003a230* data; void DestroyRange(uint32_t index, uint32_t count); };
void StringPairArray_14003a230::DestroyRange(uint32_t index, uint32_t count) { StringPair_14003a230* p = data + index; for (uint32_t i = 0; i < count; i++) p[i].~StringPair_14003a230(); }
}   // namespace f4m_14003a230

// @f4 0x14003a3c0
namespace f4m_14003a3c0 {
class BSReadWriteLock;
extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);
extern void FUN_141b107a0(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern bool FUN_141b10d50(BSTArrayBase *self, void *arFunctor, unsigned auiReserveSize, unsigned auiElemSize);
extern const void *DAT_142c49db8[];

class BSAutoReadLock {
public:
  BSReadWriteLock *pLock;
  explicit BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { FUN_141b10930(pLock); }
  ~BSAutoReadLock() {
    if (pLock)
      FUN_141b10bf0(pLock);
  }
};

namespace BSResource {
struct ID {
  unsigned uiFile;
  unsigned uiExt;
  unsigned uiDir;
  ID(const char *apPath);
};
}

class BSFixedString {
public:
  ~BSFixedString();
  const char *data;
};

class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
struct ScrapFunctor {
  const void *const *vtable;
  BSScrapArrayAllocator *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  static void DestructItems(T *apItems, unsigned auiCount) {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  explicit BSScrapArray(unsigned auiReserve) {
    FUN_141b10d00(this);
    ScrapFunctor functor = {DAT_142c49db8, this};
    FUN_141b10d50(this, &functor, auiReserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), size);
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};

template <class T> struct Slot {
  unsigned key;
  T value;
  Slot *next;
};
template <class T> struct Table {
  unsigned allocatorState, capacity, freeCount, freeOffset;
  Slot<T> *sentinel;
  void *allocator;
  Slot<T> *entries;
  __forceinline Slot<T> *find(unsigned key) const {
    unsigned hash;
    FUN_141b107a0(hash, key, 0);
    Slot<T> *match = 0;
    if (entries) {
      Slot<T> *iter = entries + ((capacity - 1) & hash);
      if (iter && iter->next) {
        do {
          if (iter->key == key) {
            match = iter;
            break;
          }
          iter = iter->next;
        } while (iter && iter != sentinel);
      }
    }
    return match;
  }
  __forceinline bool get(unsigned key, T &out) const {
    Slot<T> *entry = find(key);
    bool found = entry != 0;
    if (found)
      out = entry->value;
    return found;
  }
};

class TESObjectREFR;
template <unsigned N> class BSStaticStringT {
public:
  char *pString;
  unsigned short usLen, usMax;
};
extern bool FUN_140037840(TESObjectREFR &arActor, BSScrapArray<BSFixedString> &arRandomFilenameA, BSStaticStringT<260> &arOutPath);
extern BSStaticStringT<260> &FUN_1400395c0(BSStaticStringT<260> *self, const char *apString);

class DynamicIdleDataSingletonHelper {
public:
  struct FileInfo;
  struct FileArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
  struct CollectNames {
    BSScrapArray<BSFixedString> &rNames;
    explicit CollectNames(BSScrapArray<BSFixedString> &arNames) : rNames(arNames) {}
  };
  void *sinks[3];
  void *mapHeader;
  Table<FileArray *> DirectoryToFileLookup;
  char DataLock[8];
  bool GetFilePath(const char *apDirectory, TESObjectREFR &arActor, BSStaticStringT<260> &arOutPath) const;
};
extern void FUN_140038510(DynamicIdleDataSingletonHelper::FileArray *self, const DynamicIdleDataSingletonHelper::CollectNames &arFunctor);

// src: PC_PDB_2019 0x14003a3c0
bool DynamicIdleDataSingletonHelper::GetFilePath(const char *apDirectory, TESObjectREFR &arActor,
                                                 BSStaticStringT<260> &arOutPath) const {
  BSAutoReadLock lock((BSReadWriteLock *)DataLock);
  BSResource::ID sdir(apDirectory);
  bool result = false;
  FileArray *pFiles = 0;
  if (DirectoryToFileLookup.get(sdir.uiDir, pFiles) && pFiles && pFiles->size) {
    BSScrapArray<BSFixedString> randomAnimA(pFiles->size);
    FUN_140038510(pFiles, CollectNames(randomAnimA));
    result = FUN_140037840(arActor, randomAnimA, arOutPath);
    FUN_1400395c0(&arOutPath, ".hkx");
  }
  return result;
}
}   // namespace f4m_14003a3c0
