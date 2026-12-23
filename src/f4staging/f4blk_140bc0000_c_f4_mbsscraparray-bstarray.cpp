// src/f4staging/f4blk_140bc0000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include <utility>
#include "BSTArray_inst.h"

// @f4 0x140bcc830
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bcc830 {
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *current = ptr;
    if (current)
      current->release();
  }
  T *get() const { return ptr; }
  operator bool() const { return get() != 0; }
  T *operator->() const { return get(); }
};
namespace BSResource {
enum ErrorCode { kNone };
struct Info;
class StreamBase {
public:
  virtual ~StreamBase();
  virtual unsigned DoOpen();
  virtual void DoClose();
  virtual unsigned __int64 DoGetKey() const;
  virtual ErrorCode DoGetInfo(Info &);
  unsigned uiTotalSize;
  long uiFlags;
  unsigned GetSize() const { return uiTotalSize; }
  bool IsWritable() const { return (uiFlags & 1) != 0; }
  unsigned Open() {
    long previous;
    do {
      previous = uiFlags;
    } while (_InterlockedCompareExchange(&uiFlags, previous | 14, previous) !=
             previous);
    return DoOpen();
  }
  void release() {
    long value = uiFlags, next, previous;
    do {
      previous = value;
      next = previous - 0x1000;
      value = _InterlockedCompareExchange(&uiFlags, next, previous);
    } while (value != previous);
    if (!(next & 0xfffff000))
      delete this;
  }
};
class Stream : public StreamBase {
public:
  virtual ~Stream();
  virtual void DoClone();
  virtual unsigned DoRead(void *, size_t, size_t &);
  unsigned Read(void *out, size_t size, size_t &actual) {
    return IsWritable() ? 8 : DoRead(out, size, actual);
  }
};
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
} // namespace BSResource

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSStringPool {
class Entry;
}
class BSFixedStringCS {
public:
  BSStringPool::Entry *pData;
  void swap(BSFixedStringCS &other) { std::swap(pData, other.pData); }
  explicit BSFixedStringCS(const char *);
  BSFixedStringCS(const BSFixedStringCS &);
  BSFixedStringCS(BSFixedStringCS &&);
  ~BSFixedStringCS();
  unsigned QLength() const;
  BSFixedStringCS &operator=(const BSFixedStringCS &);
};

namespace BSResource {
class Location;
extern ErrorCode GetOrCreateStream(const char *, StreamPtr &, bool, Location *);
} // namespace BSResource


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T *Buffer() { return static_cast<T *>(QBuffer()); }
  unsigned GetSize() const { return size; }
  T &GetAt(unsigned index) { return Buffer()[index]; }
  T *GetPointer(unsigned index) { return data ? Buffer() + index : 0; }
  T *begin() { return GetPointer(0); }
  void Swap(unsigned first, unsigned second) {
    (*this)[first].swap((*this)[second]);
  }
  T &operator[](unsigned i) { return GetAt(i); }
  void Clear() {
    T *word = begin();
    if (word) {
      for (unsigned i = 0, count = size; i < count; ++i)
        word[i].~T();
      Deallocate();
      size = 0;
    }
  }
  ~BSScrapArray() { Clear(); }
  void Add(T &&word) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      index =
          AddUninitialized(static_cast<const IAllocatorFunctor &>(allocator),
                           QAllocSize(), sizeof(T));
    }
    T *slot = Buffer() + index;
    if (slot)
      new (slot) T(std::move(word));
  }
};

struct CompareWordLengths {
  unsigned Length(const BSFixedStringCS &word) const { return word.QLength(); }
  __forceinline int operator()(const BSFixedStringCS &lhs,
                               const BSFixedStringCS &rhs) const {
    unsigned leftLength = Length(lhs);
    return static_cast<int>(leftLength - Length(rhs));
  }
};
template <typename T>
__forceinline void SiftDown(BSScrapArray<T> &words, unsigned root,
                            unsigned count, CompareWordLengths compare) {
  unsigned child = 2 * root + 1;
  T item = words[root];
  for (; child < count; child = 2 * root + 1) {
    if (child + 1 < count) {
      const T *first = words.begin();
      unsigned length = compare.Length(first[child]);
      if (static_cast<int>(length - compare.Length(words[child + 1])) < 0)
        ++child;
    }
    if (compare(words[child], item) < 0)
      break;
    const T &source = words[child];
    T &destination = words[root];
    destination = source;
    root = child;
  }
  words[root] = item;
}
template <typename T> __forceinline void HeapSort(BSScrapArray<T> &words) {
  if (words.GetSize() <= 1)
    return;
  for (int root = static_cast<int>(words.GetSize() / 2) - 1; root >= 0; --root)
    SiftDown(words, root, words.GetSize(), CompareWordLengths());
  for (int last = static_cast<int>(words.GetSize()) - 1; last > 0; --last) {
    words.Swap(0, last);
    SiftDown(words, 0, last, CompareWordLengths());
  }
}
namespace HackingGame {
class WordBucket {
public:
  size_t uiID;
  size_t GetID() const { return uiID; }
  BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> DataA;
};
} // namespace HackingGame
typedef BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator> WordBuckets;
extern WordBuckets DAT_145a68e80;
static inline HackingGame::WordBucket &GetBucket(unsigned index) {
  return static_cast<HackingGame::WordBucket *>(DAT_145a68e80.data)[index];
}
// The bucket operations receive the array as their first argument.
extern void FUN_140bd2280(WordBuckets *, bool);
extern unsigned FUN_140bcf2d0(WordBuckets *, size_t);
extern unsigned
FUN_140bd1e20(BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> *,
              const BSFixedStringCS &);
namespace HackingGame {
// src: PC_PDB_2019 0x140bcc830
void ParseDictionaryFile() {
  char pfilename[260];
  strcpy_s(pfilename, sizeof(pfilename), "Interface\\FalloutDict.txt");
  BSResource::StreamPtr spstream;
  BSResource::GetOrCreateStream(pfilename, spstream, false, 0);
  if (!spstream || spstream->Open() != 0 || !spstream->GetSize())
    return;
  MemoryManager::AutoScrapBuffer buffer(spstream->GetSize() + 1, 8);
  char *buff = static_cast<char *>(buffer.pPtr);
  memset(buff, 0, spstream->GetSize() + 1);
  size_t uiread = 0;
  spstream->Read(buff, spstream->GetSize(), uiread);
  if (uiread != spstream->GetSize())
    return;
  FUN_140bd2280(&DAT_145a68e80, true);
  BSScrapArray<BSFixedStringCS> allWordsA;
  {
    unsigned length = static_cast<unsigned>(strlen(buff)) + 1;
    MemoryManager::AutoScrapBuffer copy(length, 8);
    char *text = static_cast<char *>(copy.pPtr);
    strcpy_s(text, length, buff);
    allWordsA.Clear();
    char *context = 0;
    for (char *word = strtok_s(text, " \r\n", &context); word;
         word = strtok_s(0, " \r\n", &context))
      allWordsA.Add(BSFixedStringCS(word));
  }
  HeapSort(allWordsA);
  unsigned bucket = 0;
  for (unsigned i = 0; i < allWordsA.GetSize(); ++i) {
    size_t len = allWordsA[i].QLength();
    if (!DAT_145a68e80.size || len != GetBucket(bucket).GetID())
      bucket = FUN_140bcf2d0(&DAT_145a68e80, len);
    FUN_140bd1e20(&GetBucket(bucket).DataA, allWordsA[i]);
  }
}
} // namespace HackingGame
}   // namespace f4m_140bcc830
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
