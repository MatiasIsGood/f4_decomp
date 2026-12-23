// src/f4staging/f4blk_140150000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1401556a0
namespace f4m_1401556a0 {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
        {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

    // A scratch block that lives as long as the object.
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(uint64_t auiSize, uint64_t auiAlignment);
        ~AutoScrapBuffer();

        void* GetPtr() const { return pData; }

        void* pData;
    };

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(uint32_t* apSize);
bool FUN_141b10f40(uint32_t* apSize, const BSTArrayBase::IAllocatorFunctor& arFunctor, uint32_t auiCapacity, uint32_t auiNewSize, uint32_t auiItemSize);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSTArray()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&size);
    }

    bool SetAllocSize(uint32_t auiNewSize) { return FUN_141b10f40(&size, BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiNewSize, sizeof(T)); }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class TESForm;

// A form record header.
struct FORM
{
    uint32_t form;            // 00
    uint32_t length;          // 04
    uint32_t flags;           // 08
    uint32_t formID;          // 0C
    uint32_t versionControl;  // 10
    uint16_t formVersion;     // 14
    uint16_t vcVersion;       // 16
};

class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    char pad000[0x29C];
    FORM m_currentform;          // 29C
    uint32_t m_currentchunkID;   // 2B4
    uint32_t m_actualChunkSize;  // 2B8
};

namespace BGSTypedFormValuePair
{
union SharedVal
{
    uint32_t i;
    float f;
};

typedef BSTArray<BSTTuple<TESForm*, SharedVal> > ValueArray;

void Clear(ValueArray*& arpArray);
void SetFormValue(ValueArray*& arpArray, const TESForm* apForm, uint32_t auiValue);
void Load(ValueArray*& arpArray, TESFile* apFile);

// One pair as the file stores it.
struct FileData
{
    uint32_t formID;
    uint32_t value;
};

// One pair as files before form version 94 stored it.
struct OldFileData
{
    uint32_t formID;
    uint16_t value;
    uint16_t pad06;
};
}

// src: PC_PDB_2019 0x1401556a0
void BGSTypedFormValuePair::Load(ValueArray*& arpArray, TESFile* apFile)
{
    Clear(arpArray);
    uint32_t count = apFile->m_actualChunkSize / sizeof(FileData);
    if (apFile->m_currentform.formVersion >= 0x5E)
    {
        if (count)
        {
            if (!arpArray)
            {
                arpArray = new ValueArray;
            }
            arpArray->SetAllocSize(count);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            FileData* data = static_cast<FileData*>(buffer.GetPtr());
            apFile->GetChunkData(data, count * sizeof(FileData));
            for (uint32_t i = 0; i < count; ++i)
            {
                const TESForm* form = reinterpret_cast<const TESForm*>(static_cast<uintptr_t>(data[i].formID));
                if (form)
                {
                    SetFormValue(arpArray, form, data[i].value);
                }
            }
        }
    }
    else
    {
        if (count)
        {
            if (!arpArray)
            {
                arpArray = new ValueArray;
            }
            arpArray->SetAllocSize(count);
            MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
            OldFileData* data = static_cast<OldFileData*>(buffer.GetPtr());
            apFile->GetChunkData(data, count * sizeof(OldFileData));
            for (uint32_t i = 0; i < count; ++i)
            {
                const TESForm* form = reinterpret_cast<const TESForm*>(static_cast<uintptr_t>(data[i].formID));
                if (form)
                {
                    SetFormValue(arpArray, form, data[i].value);
                }
            }
        }
    }
}
}   // namespace f4m_1401556a0

// @f4 0x1401558d0
namespace f4m_1401558d0 {
struct TESFile;
class TESForm {
public:
  void *methods;
  struct Files {
    TESFile **data;
    int count;
  } *sourceFiles;
};
extern TESFile *FUN_14012f980(TESFile *, unsigned);
extern void FUN_140131fa0(const TESFile *, unsigned &);
extern TESForm *FUN_140152c90(unsigned);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);
namespace BGSTypedFormValuePair {
union SharedVal {
  float value;
  TESForm *form;
};
} // namespace BGSTypedFormValuePair
template <class K, class V> struct BSTTuple {
  K first;
  V second;
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct iterator : IteratorBase {
    T *value;
    iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const iterator &other) const {
      return value != other.value;
    }
    T *operator->() const { return value; }
    iterator &operator++() {
      ++value;
      return *this;
    }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
  ~BSTArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
  static void operator delete(void *p) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
  }
};
namespace BGSTypedFormValuePair {
typedef BSTTuple<TESForm *, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> Pairs;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x62; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
static inline TESForm *resolve(unsigned &uitempint, TESForm *apOwner) {
  TESFile *file = apOwner->sourceFiles && apOwner->sourceFiles->count > 0
                      ? apOwner->sourceFiles
                            ->data[unsigned(apOwner->sourceFiles->count) - 1]
                      : 0;
  if (uitempint > 0x7ff && file) {
    TESFile *indexed = FUN_14012f980(file, (uitempint >> 24) + 1);
    if (!indexed)
      indexed = file;
    FUN_140131fa0(indexed, uitempint);
  }
  return FUN_140152c90(uitempint);
}
// src: PC_PDB_2019 0x1401558d0
void InitItem(Pairs *&arpPairs, TESForm *apOwner) {
  MemoryContext context;
  if (arpPairs) {
    bool missing = false;
    for (Pair &pair : *arpPairs) {
      Pair *p = &pair;
      unsigned uitempint = unsigned(reinterpret_cast<size_t>(p->first));
      if ((uitempint && apOwner && !(p->first = resolve(uitempint, apOwner))) ||
          !p->first)
        missing = true;
    }
    if (missing) {
      Pairs *a = arpPairs;
      for (auto p = a->begin(); (a && p != a->end());) {
        if (!p->first)
          p = a->erase(p.value);
        else
          ++p;
      }
      if (!arpPairs->size) {
        delete arpPairs;
        arpPairs = 0;
      }
    }
  }
}
} // namespace BGSTypedFormValuePair
}   // namespace f4m_1401558d0
