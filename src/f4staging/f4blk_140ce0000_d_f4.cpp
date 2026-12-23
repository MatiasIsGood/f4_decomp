// src/f4staging/f4blk_140ce0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140ced6f0
namespace f4m_140ced6f0 {
static const unsigned MAX_PATH = 260;
extern "C" __declspec(dllimport) int __stdcall CreateDirectoryA(const char *, void *);

extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryManager;
class TESDataHandler;
class MessageMenuManager;
class BGSSaveLoadGame;
class BGSSaveLoadFile;
class BGSSaveLoadManager;
class PlayerCharacter;
class IMessageBoxCallback;
struct SavefileMetadata;
struct BSString;
class BSFixedString;
class BSScrapArrayAllocator;

extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired);

extern void FUN_140ec2130(void *self, bool, bool);
extern void FUN_140ec2180(void *self);
extern const char *FUN_140cda5b0(BGSSaveLoadFile *self);
extern void FUN_140cf97d0(SavefileMetadata *self, const char *apSaveName);
extern void FUN_140cf8470(SavefileMetadata *self);
extern bool FUN_140117d00(TESDataHandler *self, bool abEverModded);
extern void FUN_1412ada60(MessageMenuManager *self, const char *apHeaderText, const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext, bool abReverse, bool aEnsureUnique);
extern BGSSaveLoadFile *FUN_140cda5d0(const char *apFileName, bool abWrite, unsigned aiBufferSize);
extern void FUN_140cda690(BGSSaveLoadFile *self, const char *apFileName);
extern bool FUN_140cda490(BGSSaveLoadFile *self);
extern void FUN_140cda3c0(BGSSaveLoadFile *self);
extern bool FUN_140cf2c00(BGSSaveLoadManager *self, BGSSaveLoadFile *apFile, bool aPushLevelInformationToLoadingMenu);
extern bool FUN_140cde9f0(BGSSaveLoadGame *self, BGSSaveLoadFile *apFile, bool abIgnoreMissingContent,
                          void *arMissingFilesA);
extern unsigned __int64 FUN_140cf3350(const char *apFileID);
extern void FUN_140cf1980(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void FUN_140cf2330(BGSSaveLoadManager *self);
extern bool FUN_140044040(BSString *self, const char *apString, unsigned __int64 auiMaxLen);
extern BSString &FUN_14006e150(BSString *self, const char *apString);
extern const char *FUN_141b41fe0(const BSFixedString *self);
extern const char *FUN_14292bcd0(const char *apMasterFileName);
extern void FUN_141b114b0(BSScrapArrayAllocator *self);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_140cecb70(BGSSaveLoadManager *self, const char *apFileName, char *apFullPath, bool abWrite);
extern void FUN_140cffc70(const char *apSaveFileName, unsigned auiOutputStats);
extern int FUN_140eb06b0(const PlayerCharacter *self);
extern BSFixedString &FUN_141b41e70(BSFixedString *self, const char *apString);
extern void FUN_140cecf50(BGSSaveLoadManager *self, const char *apFileName, int aiDeviceID,
                          bool abSkipRemainingSavesCheck);
extern BSFixedString *FUN_141b41ca0(BSFixedString *self);
extern void FUN_141b41e60(BSFixedString *self);
extern BSFixedString &FUN_141b41fc0(BSFixedString *self, BSFixedString *aRhs);
extern bool FUN_140cef4a0(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void FUN_140ceeb90(BGSSaveLoadManager *self, unsigned __int64 aPlayerID);
extern void FUN_140cf0060(BGSSaveLoadManager *self, const char *apSaveFileName, int aiDeviceID);

extern TESDataHandler *DAT_1458cf080;
extern MessageMenuManager *DAT_1458d0ae8;
extern BGSSaveLoadGame *DAT_145a73360;
extern PlayerCharacter *DAT_145aa4388;
extern char DAT_145a734c0[260];
extern int DAT_143789b10;
extern unsigned DAT_145a735c4;
extern unsigned DAT_143789b14;
extern bool DAT_143789c60;
extern char DAT_145edb640[];
extern const char *DAT_1436d5168;
extern const char *DAT_14372e888;
extern const char DAT_142c4bb83[];
extern const char DAT_142c55330[];
extern const char DAT_142d380b4[];
extern const char DAT_142d38020[];
extern const void *DAT_142d38060[];

class MemoryManager {
public:
  static MemoryManager *GetSingleton() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
  }
};

struct MemoryContextScope {
  explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
  uint32_t saved;
};

struct ScopedInventoryChangeMessageContext {
  ScopedInventoryChangeMessageContext(bool a, bool b) { FUN_140ec2130(this, a, b); }
  ~ScopedInventoryChangeMessageContext() { FUN_140ec2180(this); }
  bool value;
};

class BSFixedString {
public:
  const char *data;
};

struct BSString {
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  explicit BSString(const char *text) : pString(0), usLen(0), usMaxLen(0) { FUN_140044040(this, text, 0); }
  BSString &operator+=(const char *text) { return FUN_14006e150(this, text); }
};

struct BSStringInit {
  char *pString;
  unsigned lengths;
  BSStringInit() : pString(0), lengths(0) {}
};

struct SavefileMetadata {
  char fileID[MAX_PATH];
  unsigned unk104;
  unsigned unk108;
  unsigned __int64 unk110;
  unsigned __int64 unk118;
  unsigned __int64 playerID;
  BSStringInit playerName;
  BSStringInit locationName;
  BSStringInit playTime;
  union Flags {
    Flags() : all(0) {}
    unsigned all;
    bool flag[4];
  } unk158;
  bool unk15c;
  SavefileMetadata() : unk110(0), unk118(0), playerID(0), unk15c(false) {
    memset(fileID, 0, sizeof(fileID));
  }
  ~SavefileMetadata() { FUN_140cf8470(this); }
  bool IsModded() const { return unk158.flag[3]; }
  unsigned __int64 GetPlayerID() const {
    unsigned __int64 id = playerID;
    if (!id) {
      id = 0;
      if (fileID[0]) {
        const char *p = strpbrk(fileID, DAT_142d38020);
        if (p)
          id = FUN_140cf3350(p + 1);
      }
    }
    return id;
  }
};

class BSScrapArrayAllocator {
public:
  void *allocator;
  BSFixedString *data;
  unsigned capacity;
};

struct BSScrapStringArray {
  BSScrapArrayAllocator allocator;
  BSTArrayBase base;
  BSScrapStringArray() {
    allocator.allocator = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    FUN_141b10d00(&base);
  }
  ~BSScrapStringArray() {
    BSFixedString *p = allocator.data;
    if (p) {
      unsigned n = base.size;
      if (n) {
        size_t count = n;
        do {
          FUN_141b41e60(p);
          ++p;
        } while (--count);
      }
      FUN_141b114b0(&allocator);
      base.size = 0;
    }
    FUN_141b10fc0(&base);
  }
  unsigned size() const { return base.size; }
  struct iterator {
    BSFixedString *item;
    bool operator!=(const iterator &other) const { return item != other.item; }
    iterator &operator++() {
      ++item;
      return *this;
    }
  };
  iterator begin() {
    BSFixedString *p = allocator.data;
    if (!base.size)
      p = 0;
    iterator it;
    it.item = p;
    return it;
  }
  iterator end() {
    BSFixedString *p = 0;
    if (base.size)
      p = allocator.data + base.size;
    iterator it;
    it.item = p;
    return it;
  }
};

struct LoadGameMissingContentCallBack {
  const void *const *vtable;
  unsigned refCount;
  LoadGameMissingContentCallBack() : refCount(0) { vtable = DAT_142d38060; }
  static void *operator new(size_t size) { return FUN_141b0efd0(MemoryManager::GetSingleton(), size, 0, false); }
};

class BGSSaveLoadFile {
public:
  char fileName[MAX_PATH];
  static void operator delete(void *p) { FUN_141b0f2e0(MemoryManager::GetSingleton(), p, false); }
  ~BGSSaveLoadFile() { FUN_140cda3c0(this); }
};

struct BGSSaveLoadFileEntry {
  const char *fileName;
};

class BGSSaveLoadManager {
public:
  virtual ~BGSSaveLoadManager();
  struct SaveGameArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return !(size > 0); }
    unsigned length() const { return size; }
    BGSSaveLoadFileEntry **dataPtr() const { return static_cast<BGSSaveLoadFileEntry **>(data); }
    BGSSaveLoadFileEntry *&operator[](unsigned i) const { return dataPtr()[i]; }
    BGSSaveLoadFileEntry *lookup(unsigned i) const {
      if (empty())
        return 0;
      return (*this)[i];
    }
  } SaveGameListA;
  char pad20[0xd8 - 0x20];
  unsigned __int64 DisplayPlayerID;
  BSFixedString SavefileNameToDelete;
  char pade8[0x130 - 0xe8];
  BGSSaveLoadFile *pSaveLoadFile;

  bool DoLoadGame(const char *apFileName, int aiDeviceID, unsigned auiOutputStats, bool aCheckForMods,
                  bool abIgnoreMissingContent);
};

// The retail build has nothing to wait for once the file is closed.
static inline bool IsSaveFileBusy(const char *) { return false; }
static inline bool IsModdedSave(const char *apFileName) {
  SavefileMetadata metadata;
  FUN_140cf97d0(&metadata, apFileName);
  return metadata.IsModded();
}

// src: PC_PDB_2019 0x140ced6f0
bool BGSSaveLoadManager::DoLoadGame(const char *apFileName, int aiDeviceID, unsigned auiOutputStats,
                                    bool aCheckForMods, bool abIgnoreMissingContent) {
  MemoryContextScope memoryContext(0x58);
  ScopedInventoryChangeMessageContext scopedMessageContext(true, false);
  char pfileNameCopy[MAX_PATH];
  if (pSaveLoadFile)
    strcpy_s(pfileNameCopy, FUN_140cda5b0(pSaveLoadFile));
  else if (apFileName)
    strcpy_s(pfileNameCopy, apFileName);

  BGSSaveLoadFile *pfile = 0;
  if (aCheckForMods && !IsModdedSave(pfileNameCopy) && FUN_140117d00(DAT_1458cf080, false)) {
    strcpy_s(DAT_145a734c0, apFileName);
    DAT_143789b10 = aiDeviceID;
    DAT_145a735c4 = auiOutputStats;
    DAT_143789b14 = 0x8000;
    FUN_1412ada60(DAT_1458d0ae8, DAT_142c4bb83, "$LoadVanillaSaveWithMods",
                  reinterpret_cast<IMessageBoxCallback *>(new LoadGameMissingContentCallBack), 6, false, false);
  } else {
    pfile = pSaveLoadFile;
    if (!pfile) {
      char pfileName[MAX_PATH];
      strcpy_s(pfileName, apFileName);
      size_t length = strlen(pfileName);
      if (length < 4 || _stricmp(pfileName + length - 4, ".fos") != 0)
        strcat_s(pfileName, ".fos");
      char psavesDirectory[MAX_PATH];
      strcpy_s(psavesDirectory, DAT_145edb640);
      strcat_s(psavesDirectory, DAT_1436d5168);
      CreateDirectoryA(psavesDirectory, 0);
      char pfullPath[MAX_PATH];
      strcpy_s(pfullPath, psavesDirectory);
      strcat_s(pfullPath, pfileName);
      pfile = FUN_140cda5d0(pfullPath, false, 0x200000);
      if (pfile) {
        FUN_140cda690(pfile, apFileName);
        FUN_140cda490(pfile);
      }
    }
  }

  bool result = false;
  if (pfile) {
    bool ignoreMissingContent = abIgnoreMissingContent;
    if (!DAT_143789c60)
      ignoreMissingContent = true;
    if (FUN_140cda490(pfile)) {
      if (FUN_140cf2c00(this, pfile, true)) {
        BSScrapStringArray missingfilesA;
        result = FUN_140cde9f0(DAT_145a73360, pfile, ignoreMissingContent, &missingfilesA);
        if (result) {
          SavefileMetadata nameParser;
          FUN_140cf97d0(&nameParser, pfile->fileName);
          FUN_140cf1980(this, nameParser.GetPlayerID());
          FUN_140cf2330(this);
        } else {
          strcpy_s(DAT_145a734c0, apFileName);
          DAT_143789b10 = aiDeviceID;
          DAT_145a735c4 = auiOutputStats;
          DAT_143789b14 = 0x100;
          BSString msgText(DAT_14372e888);
          if (missingfilesA.size() != 0) {
            msgText += DAT_142c55330;
            int remaining = 10;
            BSScrapStringArray::iterator it = missingfilesA.begin();
            BSScrapStringArray::iterator end = missingfilesA.end();
            for (; it != end; ++it) {
              msgText += DAT_142c55330;
              const char *title = FUN_14292bcd0(FUN_141b41fe0(it.item));
              if (!title)
                title = FUN_141b41fe0(it.item);
              msgText += title;
              if (--remaining == 0) {
                msgText += DAT_142d380b4;
                break;
              }
            }
          }
          LoadGameMissingContentCallBack *pcallback = new LoadGameMissingContentCallBack;
          char *ptext = msgText.pString;
          FUN_1412ada60(DAT_1458d0ae8, DAT_142c4bb83, ptext ? ptext : DAT_142c4bb83,
                        reinterpret_cast<IMessageBoxCallback *>(pcallback), 6, false, false);
          if (ptext)
            FUN_141b0f2e0(MemoryManager::GetSingleton(), ptext, false);
        }
      } else {
        result = false;
      }
    }
    if (pfile != pSaveLoadFile) {
      char pfileName[MAX_PATH];
      strcpy_s(pfileName, pfile->fileName);
      delete pfile;
      while (IsSaveFileBusy(pfileName)) {
      }
    }
  }

  if (result) {
    if (auiOutputStats) {
      char pfullPath[MAX_PATH];
      FUN_140cecb70(this, apFileName, pfullPath, false);
      FUN_140cffc70(pfullPath, auiOutputStats);
    }
    if (FUN_140eb06b0(DAT_145aa4388) == 6 && _strnicmp(pfileNameCopy, "Exitsave", 8) == 0) {
      char pdeletefile[MAX_PATH];
      strcpy_s(pdeletefile, pfileNameCopy);
      FUN_141b41e70(&SavefileNameToDelete, pdeletefile);
      FUN_140cecf50(this, FUN_141b41fe0(&SavefileNameToDelete), -1, false);
      {
        BSFixedString empty;
        FUN_141b41fc0(&SavefileNameToDelete, FUN_141b41ca0(&empty));
        FUN_141b41e60(&empty);
      }
      if (!FUN_140cef4a0(this, DisplayPlayerID)) {
        FUN_140ceeb90(this, DisplayPlayerID);
        BGSSaveLoadFileEntry *entry = SaveGameListA.lookup(SaveGameListA.length() - 1);
        if (entry)
          FUN_140cf0060(this, entry->fileName, aiDeviceID);
      }
    } else {
      FUN_140cf0060(this, pfileNameCopy, aiDeviceID);
    }
  }
  return result;
}
}   // namespace f4m_140ced6f0
