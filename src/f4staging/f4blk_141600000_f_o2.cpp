// src/f4staging/f4blk_141600000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x14160fc90
namespace f4m_14160fc90 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct TrackedObject {
    uint8_t unk00[0x28];
    uint64_t key;
    uint8_t unk30[5];
    bool registered;
};

struct ObjectHandle {
    TrackedObject* object;
};

struct ObjectEntry {
    uint64_t key;
    void* value;
    ObjectEntry* next;
};

extern void* DAT_1458d0770;
void FUN_141610030(void* registry, const uint64_t* key, TrackedObject* object);
void FUN_141617050(ObjectHandle* handle, void* value);

struct ObjectTracker {
    bool FUN_14160fc90(ObjectHandle* handle);

    uint8_t unk00[0x54];
    uint32_t capacity;
    uint64_t unk58;
    ObjectEntry* sentinel;
    uint64_t unk68;
    ObjectEntry* entries;
};

// Hands an already tracked object's value to the handle (false); otherwise registers the object once (true).
bool ObjectTracker::FUN_14160fc90(ObjectHandle* handle) {
    TrackedObject* object = handle->object;
    if (!object) {
        return false;
    }
    uint32_t hash;
    FUN_141b10830(&hash, object->key, 0);
    ObjectEntry* found = 0;
    if (entries) {
        ObjectEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == object->key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    void* value = 0;
    bool result = found != 0;
    if (result) {
        value = found->value;
    }
    if (value) {
        FUN_141617050(handle, value);
        return false;
    }
    TrackedObject* current = handle->object;
    if (!current) {
        return false;
    }
    if (!current->registered) {
        if (DAT_1458d0770) {
            FUN_141610030(DAT_1458d0770, &current->key, current);
        }
        current->registered = true;
    }
    return true;
}
}   // namespace f4m_14160fc90

// @f4 0x14160fd70
namespace f4m_14160fd70 {
struct _FILETIME;
class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual bool Good() const;
};
class BSResourceNiBinaryStream : public NiBinaryStream {
public:
  unsigned GetLine(char *, unsigned, int);
};
namespace BSStringUtilities {
char *Rstrip(char *);
}
extern void FUN_141b41ca0(BSFixedString *);
extern void FUN_141b41e60(BSFixedString *);
extern void FUN_1416ebde0(NiBinaryStream &, BSFixedString &);
extern void FUN_141b10830(unsigned &, unsigned __int64, unsigned);
struct LoadedGraphData;
struct ClipGeneratorData;
extern char DAT_14382b078;
template <class T> struct ClipMap {
  struct Entry {
    BSFixedString key;
    T value;
    Entry *next;
  };
  struct Storage {
    unsigned policy, capacity, freeCount, lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    Entry *Find(Entry *entries, unsigned hash, const BSFixedString &key) const {
      Entry *found = 0;
      if (entries) {
        Entry *cursor = entries + (static_cast<size_t>(capacity - 1) & hash);
        if (cursor && cursor->next)
          do {
            if (cursor->key.pData == key.pData) {
              found = cursor;
              break;
            }
            cursor = cursor->next;
          } while (cursor && cursor != sentinel);
      }
      return found;
    }
    void Set(const BSFixedString &key, const T &value);
    bool Get(const BSFixedString &key, T &result) const {
      Entry *found = Find(entries, ClipMap<T>::Hash(key), key);
      bool valid = found != 0;
      if (valid)
        result = found->value;
      return valid;
    }
    Storage()
        : capacity(0), freeCount(0), lastFree(0),
          sentinel(reinterpret_cast<Entry *>(&DAT_14382b078)), entries(0) {}
  };
  void *hashPolicy;
  Storage table;
  void Set(const BSFixedString &key, const T &value) { table.Set(key, value); }
  static unsigned Hash(const BSFixedString &key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
    return hash;
  }
  bool Get(const BSFixedString &key, T &result) const {
    return table.Get(key, result);
  }
};
struct LoadedGraphData {
  ClipMap<const ClipGeneratorData *> mClipGenerators;
  ~LoadedGraphData();
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
typedef ClipMap<const LoadedGraphData *> GraphMap;
struct NoOpPreviousValueFunctor {};
extern bool FUN_141614740(GraphMap::Storage *, GraphMap::Entry *, unsigned,
                          const BSFixedString &, const LoadedGraphData *const &,
                          NoOpPreviousValueFunctor &);
extern void FUN_141619cb0(GraphMap::Storage *);
extern void FUN_141610df0(unsigned, BSResourceNiBinaryStream &,
                          ClipMap<const ClipGeneratorData *> &);
extern void FUN_141611330(unsigned, BSResourceNiBinaryStream &,
                          ClipMap<const ClipGeneratorData *> &);
template <>
inline void GraphMap::Storage::Set(const BSFixedString &key,
                                   const LoadedGraphData *const &value) {
  unsigned hash = GraphMap::Hash(key);
  NoOpPreviousValueFunctor handler;
  while (!FUN_141614740(this, entries, hash, key, value, handler))
    FUN_141619cb0(this);
}
class AnimationClipDataSingleton {
  char eventSinks[24];
  GraphMap mClipGeneratorData;
  bool ReadClipGeneratorDataHelper(BSResourceNiBinaryStream &,
                                   const _FILETIME &, bool);
};
// src: PC_PDB_2019 0x14160fd70
bool AnimationClipDataSingleton::ReadClipGeneratorDataHelper(
    BSResourceNiBinaryStream &arFileToReadFrom, const _FILETIME &arSavedTime,
    bool abShouldStoreC) {
  bool success = !abShouldStoreC;
  LoadedGraphData *ploadGraphTemp = new LoadedGraphData;
  const LoadedGraphData *value = ploadGraphTemp;
  BSFixedString rootGraphFilepath;
  FUN_141b41ca0(&rootGraphFilepath);
  bool valid = arFileToReadFrom.Good();
  if (valid) {
    char line[1024];
    arFileToReadFrom.GetLine(line, sizeof(line), '\n');
    BSStringUtilities::Rstrip(line);
    unsigned version = atoi(line + 1);
    if (version >= 4)
      FUN_1416ebde0(arFileToReadFrom, rootGraphFilepath);
    if (version >= 3)
      FUN_141610df0(version, arFileToReadFrom, ploadGraphTemp->mClipGenerators);
    else
      FUN_141611330(version, arFileToReadFrom, ploadGraphTemp->mClipGenerators);
  }
  if (valid && abShouldStoreC) {
    const LoadedGraphData *previous;
    if (mClipGeneratorData.Get(rootGraphFilepath, previous))
      delete previous;
    mClipGeneratorData.Set(rootGraphFilepath, value);
    success = true;
  } else
    delete ploadGraphTemp;
  FUN_141b41e60(&rootGraphFilepath);
  return success;
}
}   // namespace f4m_14160fd70
