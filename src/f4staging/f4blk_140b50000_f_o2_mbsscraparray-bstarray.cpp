// src/f4staging/f4blk_140b50000_f_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x140b5f510
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b5f510 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern void FUN_141b41d70(BSFixedString *, const BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
extern const char *FUN_141b41fe0(const BSFixedString *);
inline bool operator==(const BSFixedString &lhs, const BSFixedString &rhs) { return lhs.pData == rhs.pData; }
template <class T> struct ArrayElement {
  static void Destroy(T *item) { item->~T(); }
  static void Construct(T *item, const T &value) { new (item) T(value); }
};
template <> struct ArrayElement<BSFixedString> {
  static void Destroy(BSFixedString *item) { FUN_141b41e60(item); }
  static void Construct(BSFixedString *item, const BSFixedString &value) {
    if (item)
      FUN_141b41d70(item, &value);
  }
};
class DynamicMemoryManagementPol;
template <class Char, int Limit, class Policy> class BSStringT {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  const char *c_str() const { return pString ? pString : ""; }
  bool Set(const char *, size_t);
  BSStringT(const BSStringT &rhs) : pString(0), sLen(0), sMaxLen(0) { Set(rhs.c_str(), 0); }
  bool operator==(const BSStringT &rhs) const { return Compare(rhs.c_str()) == 0; }
  int Compare(const char *text) const {
    const char *left = c_str();
    int result = 0;
    if (text)
      result = _stricmp(left, text);
    else if (pString)
      result = 1;
    return result;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() throw() {}
  explicit BSTArray(unsigned reserveSize) throw() {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), reserveSize, sizeof(T));
  }
  T *entries() const { return static_cast<T *>(this->data); }
  bool empty() const { return size == 0; }
  struct iterator {
    T *entry;
    iterator(T *p) : entry(p) {}
    T &operator*() const { return *entry; }
    iterator &operator++() {
      ++entry;
      return *this;
    }
    bool operator!=(const iterator &other) const { return entry != other.entry; }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  ~BSTArray() throw() {
    T *entry = entries();
    if (entry) {
      unsigned count = size;
      if (count) {
        size_t remaining = count;
        do {
          ArrayElement<T>::Destroy(entry);
          ++entry;
        } while (--remaining);
      }
      this->Deallocate();
      size = 0;
    }
  }
  __forceinline void Add(const T &value) {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<Allocator> functor(this);
      index = AddUninitialized(functor, this->capacity, sizeof(T));
    }
    if (index != ~0u)
      ArrayElement<T>::Construct(entries() + index, value);
  }
  __forceinline void AddUnique(const T &value) {
    unsigned found = ~0u;
    unsigned count = size;
    for (unsigned i = 0; i < count && found == ~0u; ++i)
      if (entries()[i] == value)
        found = i;
    if (found == ~0u)
      Add(value);
  }
};
class FixedStringBuffer260 {
public:
  char storage[260];
  char *text;
  unsigned short length, capacity;
  FixedStringBuffer260() : text(0), length(0), capacity(0) {}
  ~FixedStringBuffer260() { text = 0; }
  const char *c_str() const { return text ? text : ""; }
};

extern int FormatFixedString260(FixedStringBuffer260 *, const char *, ...);
class BSGameDataSystemUtility {
public:
  static BSGameDataSystemUtility &QInstance();
  char systemState[0x44c];
  char cDataPath[260];
};
class TESFile {
public:
  bool GetChecked() const;
  void SetChecked(bool);
};
class TESDataHandler {
public:
  TESFile *GetListFile(const char *);
};
extern TESDataHandler *DAT_1458cf080;
extern const char *DAT_14377fe48;
namespace PluginsFile {
void CollectFiles(BSTArray<BSFixedString> &, bool);
bool WriteOut(const BSTArray<TESFile *> &);
} // namespace PluginsFile
class IMessageBoxCallback {
public:
  const void *vtable;
  unsigned refCount;
};
extern const void *const DAT_142d20538[];
namespace ModManager {
class ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
public:
  ModsChanged_ConfirmResetCallback() {
    refCount = 0;
    vtable = DAT_142d20538;
  }
  static void *operator new(size_t bytes) { return MemoryManager::Instance().Allocate(bytes, 0, false); }
};
} // namespace ModManager

class MessageMenuManager;
extern MessageMenuManager *DAT_1458d0ae8;
enum WARNING_TYPES { ChangedModsWarning = 20 };
class MessageMenuManager {
public:
  void CreateOKMessage(const char *, const char *, IMessageBoxCallback *, WARNING_TYPES, bool);
};
extern BSTArray<BSString> DAT_145a67b80;
extern BSTArray<BSFixedString> DAT_145a67b98;
extern int WalkDirectoryEntries_140b76290(const char *, void *, bool);
namespace BSPlatform {
enum BNetResult { BNetSuccess };
}
class StartMenuBase {
public:
  static void InitialGetBlacklistCallback(BSPlatform::BNetResult, uint64_t,
                                          const BSTArray<BSString> &) throw();
};

// src: PC_PDB_2019 0x140b5f510
void StartMenuBase::InitialGetBlacklistCallback(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                                const BSTArray<BSString> &arBlacklist) throw() {
  BSTArray<BSFixedString> filenameA(32);
  BSTArray<TESFile *> pluginsToWriteA;
  bool changed = false;
  BSTArray<BSFixedString, BSScrapArrayAllocator> pluginToDisableA;
  char strTemp[260] = {};
  FixedStringBuffer260 strPath;
  const char *suffix = DAT_14377fe48;
  FormatFixedString260(&strPath, "%s%s", BSGameDataSystemUtility::QInstance().cDataPath, suffix);
  {
    struct DirectoryContext {
      char *filename;
      const BSTArray<BSString> &blacklist;
      BSTArray<BSFixedString, BSScrapArrayAllocator> &plugins;
    } context = {strTemp, arBlacklist, pluginToDisableA};
    WalkDirectoryEntries_140b76290(strPath.c_str(), &context, true);
  }
  for (const auto &name : arBlacklist)
    DAT_145a67b80.AddUnique(name);
  for (const auto &name : pluginToDisableA)
    DAT_145a67b98.AddUnique(name);
  PluginsFile::CollectFiles(filenameA, false);
  for (const auto &name : filenameA) {
    TESDataHandler *handler = DAT_1458cf080;
    TESFile *file = handler->GetListFile(FUN_141b41fe0(&name));
    for (const auto &disabled : pluginToDisableA) {
      if (!_stricmp(FUN_141b41fe0(&name), FUN_141b41fe0(&disabled)) && file && file->GetChecked()) {
        file->SetChecked(false);
        changed = true;
      }
    }
    if (file)
      pluginsToWriteA.Add(file);
  }
  if (changed) {
    PluginsFile::WriteOut(pluginsToWriteA);
    IMessageBoxCallback *callback = new ModManager::ModsChanged_ConfirmResetCallback;
    DAT_1458d0ae8->CreateOKMessage("", "$ChangedMods_ConfirmReset", callback, ChangedModsWarning, false);
  }
}
}   // namespace f4m_140b5f510
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
