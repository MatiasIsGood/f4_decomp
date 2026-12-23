// src/f4staging/f4blk_140150000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140150b70
namespace f4m_140150b70 {
class TESFile;
class TESFileArray;
class MemoryManager {
public:
  struct AutoScrapBuffer {
    AutoScrapBuffer(size_t, size_t);
    ~AutoScrapBuffer();
    void *buffer;
  };
};
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
struct FilePool : BSTArrayHeapAllocator, BSTArrayBase {};
extern FilePool DAT_1458d36a0;

template <class T> struct BSStaticArray {
  T *data;
  unsigned size;
  void SetSize(unsigned);
};
struct FileScratch : MemoryManager::AutoScrapBuffer {
  BSStaticArray<TESFile *> files;
  explicit FileScratch(unsigned count)
      : AutoScrapBuffer(sizeof(TESFile *) * count, 8) {
    files.data = static_cast<TESFile **>(buffer);
    files.size = count;
  }
};
class TESFileArray : public BSStaticArray<TESFile *> {
  static const TESFileArray *GetOrCreate(TESFile *const *, unsigned);

protected:
  const TESFileArray *Remove(TESFile *) const;
};
// src: PC_PDB_2019 0x140150b70
const TESFileArray *TESFileArray::Remove(TESFile *apFile) const {
  const TESFileArray *found;
  unsigned count = size;
  unsigned pos = 0;
  while (pos < count && data[pos] != apFile)
    ++pos;
  switch (count - pos) {
  case 0:
    found = this;
    break;
  case 1: {
    found = 0;
    TESFileArray **entries = static_cast<TESFileArray **>(DAT_1458d36a0.data);
    for (unsigned i = 0; !found && i < DAT_1458d36a0.size; ++i) {
      TESFileArray *item = entries[i];
      bool same = item->size == count - 1;
      for (unsigned j = 0; same && j < item->size; ++j)
        same = item->data[j] == this->data[j];
      if (same)
        found = item;
    }
    if (!found) {
      TESFileArray *created = 0;
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
      void *storage =
          FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                        sizeof(TESFileArray), 0, false);
      if (storage) {
        created = new (storage) TESFileArray;
        created->data = 0;
        created->size = 0;
        unsigned n = this->size - 1;
        created->SetSize(n);
        for (unsigned i = 0; i < this->size && i < n; ++i)
          created->data[i] = this->data[i];
      } else
        created = 0;
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&DAT_1458d36a0);
      unsigned index = DAT_1458d36a0.AddUninitialized(
          allocator, DAT_1458d36a0.capacity, sizeof(created));
      if (index != -1)
        new (static_cast<TESFileArray **>(DAT_1458d36a0.data) + index)
            TESFileArray *(created);
      found = created;
    }
    break;
  }
  default:
    FileScratch fileA(count - 1);
    unsigned j = 0;
    for (; j < pos; ++j)
      fileA.files.data[j] = data[j];
    for (unsigned i = j + 1; i < size; ++i)
      fileA.files.data[j++] = data[i];
    found = GetOrCreate(fileA.files.data, fileA.files.size);
  }
  return found;
}
}   // namespace f4m_140150b70
