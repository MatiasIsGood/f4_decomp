// src/f4staging/f4blk_140040000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>
#include <new>

// @f4 0x1400461b0
namespace f4m_1400461b0 {
class Controller {
public:
    virtual ~Controller();
};

template <class T>
struct UniquePtr {
    ~UniquePtr() {
        if (pointer) {
            delete pointer;
        }
    }

    UniquePtr& operator=(UniquePtr&& other) {
        if (this != &other) {
            T* incoming = other.pointer;
            other.pointer = 0;
            if (incoming != pointer) {
                if (pointer) {
                    delete pointer;
                }
                pointer = incoming;
            }
        }
        return *this;
    }

    T* pointer;
    uint64_t deleter;
};

struct ControllerOwner {
    void FUN_1400461b0(UniquePtr<Controller> controller);

    uint64_t unk00;
    UniquePtr<Controller> current;
};

// Takes ownership of the controller.
void ControllerOwner::FUN_1400461b0(UniquePtr<Controller> controller) {
    current = static_cast<UniquePtr<Controller>&&>(controller);
}
}   // namespace f4m_1400461b0

// @f4 0x140046610
namespace f4m_140046610 {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    const char* QString() const;
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

private:
    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    operator const T*() const { return pString ? pString : ""; }
    int SPrintF(const T* pFormat, ...);

private:
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& arItem);
    const T* GetData() const { return static_cast<const T*>(this->data); }
    const T& operator[](uint32_t i) const { return GetData()[i]; }
    uint32_t QSize() const { return size; }
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.QSize() && uiIndex == (uint32_t)-1; ++i) {
        if (arArray[i] == arItem)
            uiIndex = i;
    }
    if (uiIndex == (uint32_t)-1)
        return arArray.Add(arItem);
    return uiIndex;
}

// The user data folder path (real name unknown).
extern char DAT_145edb530[];

namespace PluginsFile {
// Full path of Plugins.txt; the same steps open WriteOut (0x140046330), so it is kept as one file-local helper.
// src: reasoned name
inline BSFixedString GetPluginsFilename()
{
    BSStringT<char, 260, FixedLengthMemoryManagementPol> kPath;
    kPath.SPrintF("%sPlugins.txt", DAT_145edb530);
    return BSFixedString(kPath);
}

// src: PC_PDB_2019 0x140046610
void CollectFiles(BSTArray<BSFixedString, BSTArrayHeapAllocator>& aFilesList, bool aCheckedOnly)
{
    BSFixedString strdataFilename(GetPluginsFilename());
    FILE* pfile = 0;
    fopen_s(&pfile, strdataFilename.QString(), "r");
    if (pfile) {
        char acLine[512];  // one line of Plugins.txt (real fixed-size buffer)
        while (fgets(acLine, 512, pfile)) {
            size_t uiLength = strlen(acLine);
            if (acLine[0] != '#' && uiLength > 1) {
                if (acLine[uiLength - 1] == '\n')
                    acLine[uiLength - 1] = '\0';
                if (!aCheckedOnly || acLine[0] == '*') {
                    const char* ppluginname = acLine;
                    if (acLine[0] == '*')
                        ppluginname = acLine + 1;
                    AddUnique(aFilesList, BSFixedString(ppluginname));
                }
            }
        }
        fclose(pfile);
    }
}
}
}   // namespace f4m_140046610

// @f4 0x140046f80
namespace f4m_140046f80 {
class BGSKeyword;
class BGSAttachParentArray {
public:
  void SetParentGroupNumber(BGSKeyword *, unsigned);
};
struct ParentGroup {
  BGSKeyword *parent;
  unsigned group;
  ParentGroup &operator=(const ParentGroup &rhs) {
    if (&rhs != this) {
      parent = rhs.parent;
      group = rhs.group;
    }
    return *this;
  }
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct Allocation : BSTArrayHeapAllocator {
  Allocation() { FUN_141b10fd0(this); }
};
struct Count : BSTArrayBase {
  Count() { FUN_141b10d00(this); }
};
struct ParentGroups : Allocation, Count {
  unsigned find(BGSKeyword *parent) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (parent == static_cast<ParentGroup *>(data)[i].parent)
        index = i;
    return index;
  }
};
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_141b0f2e0(MemoryManager *, void *, bool);

struct Entry {
  const BGSAttachParentArray *key;
  ParentGroups *value;
  Entry *next;
};
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
extern bool FUN_140048140(void *, Entry *, unsigned,
                          const BGSAttachParentArray *const &,
                          ParentGroups *const &, void *);
extern void FUN_140049460(void *);
extern unsigned FUN_140047b10(ParentGroups *, BGSKeyword *, unsigned);
extern void FUN_140049570(ParentGroups *, unsigned, unsigned);
extern void *FUN_1400487e0(ParentGroups *, unsigned);
extern void FUN_1400493a0(const BGSAttachParentArray *const &,
                          ParentGroups *const &);
struct ParentTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const BGSAttachParentArray *key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const BGSAttachParentArray *key, ParentGroups *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && e->key != key) {
          e = e->next;
          if (!e)
            break;
          if (e == sentinel) {
            e = 0;
            break;
          }
        }
        found = e;
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  void resetFreeSlots() {
    availability.freeCount = 0;
    availability.freeIndex = 0;
  }
};
extern ParentTable DAT_1436cdf18;
// src: PC_PDB_2019 0x140046f80
void BGSAttachParentArray::SetParentGroupNumber(BGSKeyword *apParent,
                                                unsigned auiGroupID) {
  if (!apParent)
    return;
  ParentTable &table = DAT_1436cdf18;
  ParentGroups *pgroupA = 0;
  table.Get(this, pgroupA);
  if (auiGroupID) {
    if (!pgroupA) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      void *mem = FUN_141b0efd0(&DAT_1438cc980, sizeof(ParentGroups), 0, false);
      pgroupA = mem ? new (mem) ParentGroups : 0;
      ParentGroups *value = pgroupA;
      const BGSAttachParentArray *key = this;
      unsigned crc;
      struct NoOpPreviousValueFunctor {
      } previous;
      FUN_141b10830(crc, reinterpret_cast<size_t>(key), 0);
      unsigned hash = crc;
      while (!FUN_140048140(&table, table.entries, hash, key, value, &previous))
        FUN_140049460(&table);
    }
    unsigned index = pgroupA->find(apParent);
    if (index != ~0u) {
      ParentGroup group = {apParent, auiGroupID};
      static_cast<ParentGroup *>(pgroupA->data)[index] = group;
    } else
      FUN_140047b10(pgroupA, apParent, auiGroupID);
  } else if (pgroupA) {
    unsigned index = pgroupA->find(apParent);
    if (index == ~0u)
      return;
    FUN_140049570(pgroupA, index, 1);
    if (!pgroupA->size) {
      unsigned hash = ParentTable::Hash(this);
      if (table.entries) {
        Entry *cursor = table.entries + (hash & (table.capacity - 1));
        if (cursor->next) {
          Entry *previous = 0;
          do {
            if (cursor->key == this) {
              Entry *next = cursor->next;
              if (next == table.sentinel) {
                if (previous)
                  previous->next = table.sentinel;
                cursor->next = 0;
              } else {
                cursor->next = 0;
                memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                next->next = 0;
              }
              ++table.availability.freeCount;
              break;
            }
            previous = cursor;
            cursor = cursor->next;
          } while (cursor != table.sentinel);
        }
      }
      FUN_1400487e0(pgroupA, 1);
      if (table.capacity == table.availability.freeCount) {
        if (table.entries) {
          Entry *e = table.entries;
          unsigned left = table.capacity;
          while (left--) {
            if (e->next) {
              FUN_1400493a0(e->key, e->value);
              e->next = 0;
            }
            ++e;
          }
          Entry *buffer = table.entries;
          if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980),
                          &DAT_1438cce00);
          FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
          table.entries = 0;
          table.capacity = 0;
        } else {
          table.capacity = 0;
        }
        table.resetFreeSlots();
      }
    }
  }
}
}   // namespace f4m_140046f80
