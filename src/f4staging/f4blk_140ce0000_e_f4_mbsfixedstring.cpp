// src/f4staging/f4blk_140ce0000_e_f4_mbsfixedstring.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdlib.h>

// @f4 0x140ceeb90
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace f4m_140ceeb90 {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
typedef unsigned __int64 PlayerIDType;
typedef void *HANDLE;
struct FILETIME {
  unsigned long low, high;
};
struct WIN32_FIND_DATAA {
  unsigned long dwFileAttributes;
  FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime;
  unsigned long nFileSizeHigh, nFileSizeLow, dwReserved0, dwReserved1;
  char cFileName[260], cAlternateFileName[14];
};
extern "C" __declspec(dllimport) HANDLE __stdcall FindFirstFileA(const char *, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
extern "C" __declspec(dllimport) int __stdcall FindClose(HANDLE);
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern char DAT_145edb640[];
extern const char *DAT_1436d5168;
extern const char DAT_142c4be78[], DAT_142d38020[];
extern unsigned DAT_143789b1c, DAT_143789b18, DAT_143789c90;

struct MemoryContextScope {
  unsigned saved;
  MemoryContextScope(unsigned value) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = value; }
  ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
};
struct SaveString {
  char *text;
  unsigned lengths;
  SaveString() : text(0), lengths(0) {}
};
class SavefileMetadata {
public:
  char FileNameA[260];
  FILETIME CreationTimestamp;
  unsigned __int64 PlayerLevel;
  unsigned FilenameVersion, SaveGameNumber;
  PlayerIDType PlayerID;
  SaveString PlayerName, PlayerLocID, PlayTime;
  bool IsValid, HasSaveNumber, NeedsSync, Modded;
  bool Survival;
  SavefileMetadata()
      : PlayerLevel(0), FilenameVersion(0), SaveGameNumber(0), PlayerID(0), IsValid(false),
        HasSaveNumber(false), NeedsSync(false), Modded(false), Survival(false) {
    memset(FileNameA, 0, sizeof(FileNameA));
  }
  ~SavefileMetadata();
  void FillDataFromFileName(const char *);
  __forceinline PlayerIDType GetPlayerID() const {
    if (PlayerID)
      return PlayerID;
    PlayerIDType id = 0;
    if (FileNameA[0]) {
      const char *part = strpbrk(FileNameA, DAT_142d38020);
      if (part)
        id = ParsePlayerID(++part);
    }
    return id;
  }

  // The player field has eight hexadecimal digits and optional survival and modded flags.
  static __forceinline PlayerIDType ParsePlayerID(const char *digits) {
    PlayerIDType id = 0;
    if (digits && *digits) {
      char *end = 0;
      id = _strtoui64(digits, &end, 16);
      if (end - digits != 8)
        id = 0;
      else if (end) {
        if (*end == 'S') {
          id |= PlayerIDType(DAT_143789b1c) << 32;
          ++end;
        }
        if (*end == 'M')
          id |= PlayerIDType(DAT_143789b18) << 32;
      }
    }
    return id;
  }

  unsigned GetSaveNumber() const {
    if (HasSaveNumber)
      return SaveGameNumber;
    unsigned result = 1;
    if (!_strnicmp(FileNameA, "Autosave", 8))
      result = atoi(FileNameA + 8);
    else if (!_strnicmp(FileNameA, "Save", 4))
      result = atoi(FileNameA + 4);
    return result;
  }
};

class BGSSaveLoadFileEntry {
public:
  char *pFileName;
  char *pPlayerName, *pPlayerTitle, *pLocation, *pPlayTime, *pRaceName;
  int iVersion;
  unsigned uiSaveGameNumber;
};
class BGSSaveLoadManager;
struct SaveFilter {
  PlayerIDType &id;
  BGSSaveLoadManager *manager;
  bool &collect;
};
// The filter receives its captured state first and the parsed metadata second.
extern void FUN_140cf4570(const SaveFilter *, const SavefileMetadata &);
// The three predicates pass the entry's filename to prefix checks for
// Autosave, Quicksave and Exitsave, in that order.
extern bool FUN_140cdad30(BGSSaveLoadFileEntry *);
extern bool FUN_140cdad20(BGSSaveLoadFileEntry *);
extern bool FUN_140cdad10(BGSSaveLoadFileEntry *);
extern void FUN_140cdad80(BGSSaveLoadFileEntry *);
typedef BSTArray<BGSSaveLoadFileEntry *, BSTArrayHeapAllocator> SaveGameArray;
// ClearArray takes the list by reference and a flag to release its storage.
extern void FUN_140cf4f10(SaveGameArray &, bool);
extern void FUN_1401ed3e0(const unsigned &, const BSFixedString &);
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);

struct NoOpPreviousValueFunctor {};
template <typename Key> struct SaveEntry {
  Key key;
  BSFixedString value;
  SaveEntry *next;
  SaveEntry(const Key &k, const BSFixedString &v, SaveEntry *n) : key(k), value(v), next(n) {}
};
template <typename Key> struct SaveMap {
  struct HashPolicy {
  } policy;
  struct Kernel {
    typedef SaveEntry<Key> Entry;
    unsigned flags, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    void Insert(const Key &, const BSFixedString &);
  } kernel;
  unsigned size() const { return kernel.capacity - kernel.freeCount; }
};
typedef SaveMap<unsigned>::Kernel SaveKernel;
typedef SaveKernel::Entry AutosaveEntry;
// The kernel is the receiver. Both allocation and insertion also receive the table.
extern AutosaveEntry *FUN_140cfa430(SaveKernel *, AutosaveEntry *);
extern void FUN_140cfb730(SaveKernel *);

// ConstructEntry receives the destination, link and both source references.
// @f4-second-body 0x140cf9430
void FUN_140cf9430(AutosaveEntry *dest, AutosaveEntry *next, const unsigned &key,
                   const BSFixedString &value) {
  new (dest) AutosaveEntry(key, value, next);
}

// SetAtIfNotPresent passes the kernel first and the storage pointer second.
// @f4-second-body 0x140cf6410
int FUN_140cf6410(SaveKernel *self, AutosaveEntry *apTable, unsigned auiHashValue,
                  const unsigned &aKey, const BSFixedString &aValue,
                  NoOpPreviousValueFunctor &arPreviousValueHandler) {
  int result = 0;
  if (apTable) {
    AutosaveEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) AutosaveEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = 1;
    } else {
      AutosaveEntry *current = slot;
      do {
        if (current->key == aKey) {
          result = -1;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        AutosaveEntry *available = FUN_140cfa430(self, apTable);
        if (available) {
          unsigned hash;
          FUN_141b107a0(hash, slot->key, 0);
          AutosaveEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            FUN_140cf9430(available, slot->next, aKey, aValue);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(AutosaveEntry), slot, sizeof(AutosaveEntry));
            head->next = available;
            FUN_140cf9430(slot, self->sentinel, aKey, aValue);
          }
          result = 1;
        }
      }
    }
  }
  return result;
}

template <> __forceinline void SaveKernel::Insert(const unsigned &key, const BSFixedString &value) {
  NoOpPreviousValueFunctor previous;
  unsigned crc;
  FUN_141b107a0(crc, key, 0);
  const unsigned hash = crc;
  while (!FUN_140cf6410(this, entries, hash, key, value, previous))
    FUN_140cfb730(this);
}

namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class BGSSaveLoadManager : public BSTEventSink<SPECIALMenuEvent::NameChangedEvent> {
public:
  SaveGameArray SaveGameListA;
  bool bIsSaveListBuilt;
  unsigned iSaveGameCount, iCurrentSaveGameNumber;
  PlayerIDType SaveGameListBuildID;
  unsigned uiCurrentAutoSaveNumber;
  bool bSimulatedMode, bAutosaveDisabledForDiskspace;
  unsigned uiQueuedTasks;
  unsigned SaveOperationDelayCounter;
  BGSSaveLoadFileEntry *pQueuedEntryToLoad;
  unsigned __int64 uiLastSaveTime;
  bool bSavingAllowed;
  char *pMostRecentSaveGame;
  int iMostRecentSaveGameDeviceID;
  SaveMap<PlayerIDType> PlayerIDNameMap;
  SaveMap<BSFixedString> EditorIdLocationMap;
  PlayerIDType CurrentPlayerID, DisplayPlayerID;
  BSFixedString SavefileNameToDelete;
  SaveMap<unsigned> AutosaveFileNames;
  BSFixedString QuicksaveFileName, ExitsaveFileName;
  void ConvertSaveGames();
  void BuildSaveGameList(PlayerIDType aPlayerID);
};

typedef BGSSaveLoadFileEntry *File;
typedef File *Cursor;
struct ReverseIterator {
  Cursor current;
  ReverseIterator(Cursor slot) : current(slot) {}
  bool operator!=(const ReverseIterator &other) const { return current != other.current; }
  File operator*() const { return *current; }
  ReverseIterator &operator++() {
    --current;
    return *this;
  }
};
struct SaveFiles {
  const SaveGameArray &files;
  ReverseIterator begin() const {
    Cursor data = static_cast<Cursor>(files.data);
    return !files.size ? 0 : data + (files.size - 1);
  }
  ReverseIterator end() const {
    Cursor data = static_cast<Cursor>(files.data);
    return !files.size ? 0 : data - 1;
  }
};

// src: PC_PDB_2019 0x140ceeb90
void BGSSaveLoadManager::BuildSaveGameList(PlayerIDType aPlayerID) {
  MemoryContextScope context(0x58);
  ConvertSaveGames();
  if (bIsSaveListBuilt) {
    FUN_140cf4f10(SaveGameListA, true);
    bIsSaveListBuilt = false;
    iSaveGameCount = 0;
  }
  iCurrentSaveGameNumber = 1;
  uiCurrentAutoSaveNumber = 0;
  SaveGameListBuildID = aPlayerID;
  bool bcollectplayerIDs = !PlayerIDNameMap.size() && !aPlayerID;
  SaveFilter AddSaveGameFiltered = {aPlayerID, this, bcollectplayerIDs};
  char searchPath[260];
  WIN32_FIND_DATAA data;
  strcpy_s(searchPath, DAT_145edb640);
  strcat_s(searchPath, DAT_1436d5168);
  CreateDirectoryA(searchPath, 0);
  strcat_s(searchPath, DAT_142c4be78);
  strcat_s(searchPath, ".fos");
  HANDLE files = FindFirstFileA(searchPath, &data);
  if (files != reinterpret_cast<HANDLE>(-1)) {
    do {
      if (data.nFileSizeLow) {
        SavefileMetadata saveParser;
        saveParser.FillDataFromFileName(data.cFileName);
        FUN_140cf4570(&AddSaveGameFiltered, saveParser);
      }
    } while (FindNextFileA(files, &data));
    FindClose(files);
  }

  bool allAutosaves = false;
  SaveMap<unsigned>::Kernel &kernel = AutosaveFileNames.kernel;
  {
    SaveMap<unsigned>::Kernel::Entry *p = kernel.entries;
    if (p) {
      for (unsigned left = kernel.capacity; left; ++p) {
        --left;
        if (p->next) {
          FUN_1401ed3e0(p->key, p->value);
          p->next = 0;
          p->value.~BSFixedString();
        }
      }
    } else {
      kernel.capacity = 0;
    }
    kernel.freeCount = kernel.capacity;
    kernel.lastFree = kernel.capacity;
  }
  QuicksaveFileName = BSFixedString();
  ExitsaveFileName = BSFixedString();

  SaveFiles saves = {SaveGameListA};
  for (ReverseIterator it = saves.begin(); it != saves.end(); ++it) {
    BGSSaveLoadFileEntry *entry = *it;
    bool autosave = FUN_140cdad30(entry);
    bool quicksave = FUN_140cdad20(entry);
    bool exitsave = FUN_140cdad10(entry);
    const char *name = entry->pFileName;
    SavefileMetadata saveParser;
    saveParser.FillDataFromFileName(name);
    if (saveParser.GetPlayerID() == aPlayerID) {
      if (autosave) {
        unsigned saveNumber = saveParser.GetSaveNumber();
        if (!uiCurrentAutoSaveNumber)
          uiCurrentAutoSaveNumber = saveNumber;
        if (!allAutosaves) {
          kernel.Insert(saveNumber, BSFixedString(name));
          allAutosaves = kernel.capacity - kernel.freeCount == DAT_143789c90;
        }
      } else if (quicksave && !QuicksaveFileName.QLength()) {
        QuicksaveFileName = BSFixedString(name);
      } else if (exitsave && !ExitsaveFileName.QLength()) {
        ExitsaveFileName = BSFixedString(name);
      }
      if (iCurrentSaveGameNumber <= 1 && !quicksave && !autosave && !exitsave) {
        if (entry->uiSaveGameNumber == ~0u)
          FUN_140cdad80(entry);
        iCurrentSaveGameNumber = entry->uiSaveGameNumber + 1;
      }
    }
    if (iCurrentSaveGameNumber > 1 && uiCurrentAutoSaveNumber && allAutosaves &&
        QuicksaveFileName.QLength() && ExitsaveFileName.QLength())
      break;
  }

  uiCurrentAutoSaveNumber = uiCurrentAutoSaveNumber % DAT_143789c90 + 1;
  bIsSaveListBuilt = true;
  uiQueuedTasks &= ~0x1000;
}
}   // namespace f4m_140ceeb90
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
