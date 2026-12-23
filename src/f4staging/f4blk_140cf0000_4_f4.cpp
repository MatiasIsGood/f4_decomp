// src/f4staging/f4blk_140cf0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cf4570
namespace f4m_140cf4570 {
typedef unsigned long long u64;
extern "C" __declspec(dllimport) char *strpbrk(const char *, const char *);
extern "C" __declspec(dllimport) int strcpy_s(char *, unsigned __int64, const char *);
extern "C" __declspec(dllimport) int strcat_s(char *, unsigned __int64, const char *);
extern "C" void *memset(void *, int, unsigned __int64);
extern "C" unsigned __int64 strlen(const char *);

class BSFixedString {
public:
  const char *data;
  BSFixedString();
  BSFixedString(const char *);
  ~BSFixedString();
  unsigned QLength() const;
  const char *QString() const;
  BSFixedString &operator=(const char *);
  bool operator==(const BSFixedString &o) const { return data == o.data; }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, u64 auiData, unsigned aInitialValue);
}
extern u64 FUN_140cf3350(const char *apFileID);
extern void FUN_140cf33f0(u64 aPlayerID, BSFixedString &arNameSuffix);
extern bool FUN_140cf62a0(void *self, void *apTable, unsigned hash, const u64 &key,
                          const BSFixedString &value, void *prev);
extern void FUN_140cfb950(void *self);
extern const char *DAT_143731870;
extern char DAT_142d38020[];

struct SavefileMetadata {
  char fileID[0x120];
  u64 playerID;
};
struct Entry {
  u64 key;
  BSFixedString value;
  Entry *next;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline Entry *Find(u64 key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
};
// Q14: the length goes through this inline wrapper (it orders the two strlen counters as the game does).
static __forceinline unsigned __int64 Length(const char *s) { return strlen(s); }
static __forceinline u64 FileIDFromName(const char *name) {
  u64 id = 0;
  if (name[0]) {
    const char *p = strpbrk(name, DAT_142d38020);
    if (p)
      id = FUN_140cf3350(p + 1);
  }
  return id;
}
class BGSSaveLoadFileEntry {
public:
  const char *GetPlayerName();
};
struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
class BGSSaveLoadManager {
public:
  char pad[0x78];
  Kernel names;
protected:
  BGSSaveLoadFileEntry *AddSaveGame(const SavefileMetadata &, int);
  friend struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a;
};
struct NoOp {};

struct lambda_5e6a89b4fd22cafb97abff21b4cdf78a {
  const u64 *target;
  BGSSaveLoadManager *mgr;
  const char *saveFileName;
  void operator()(const SavefileMetadata &meta) const;
};

// src: PC_PDB_2019 0x140cf4570
void lambda_5e6a89b4fd22cafb97abff21b4cdf78a::operator()(
    const SavefileMetadata &meta) const {
  u64 fileID = meta.playerID;
  if (!fileID)
    fileID = FileIDFromName(meta.fileID);
  const u64 key = fileID;
  if (*target && fileID != *target)
    return;
  BGSSaveLoadFileEntry *entry = mgr->AddSaveGame(meta, -1);
  if (*saveFileName && entry && fileID) {
    if (mgr->names.Find(fileID))
      return;
    BSFixedString playername(entry->GetPlayerName());
    bool differs = playername.QLength() && !(playername == BSFixedString(DAT_143731870));
    if (differs) {
      BSFixedString suffix;
      FUN_140cf33f0(fileID, suffix);
      if (suffix.QLength()) {
        char ptemp[260] = "\0";
        strcpy_s(ptemp, 260, playername.QString());
        // Q14: the terminator is written with a one-byte memset, which keeps its own zero register.
        if (Length(suffix.QString()) + playername.QLength() > 25)
          memset(&ptemp[25 - Length(suffix.QString())], 0, 1);
        strcat_s(ptemp, 260, suffix.QString());
        playername = ptemp;
      }
      Kernel &table = mgr->names;
      unsigned hash;
      BSCRC32::GenerateCRC(hash, fileID, 0);
      const unsigned hashValue = hash;
      NoOp noop;
      while (!FUN_140cf62a0(&table, table.entries, hashValue, key, playername, &noop))
        FUN_140cfb950(&table);
    }
  }
}
}   // namespace f4m_140cf4570
