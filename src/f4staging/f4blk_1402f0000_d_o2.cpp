// src/f4staging/f4blk_1402f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <string.h>
#include <functional>

// @f4 0x1402fd430
namespace f4m_1402fd430 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AnimGraph;
void FUN_140301390(AnimGraph* graph, void* result, bool flag);
void FUN_140302740(AnimGraph* graph);

struct AnimHolder {
    uint64_t unk00;
    uint8_t graph[8];
};

struct AnimOwner {
    void FUN_1402fd430();

    uint8_t unk00[0xa8];
    AnimHolder* holder;
};

// Shuts down and frees the animation holder.
void AnimOwner::FUN_1402fd430() {
    if (holder) {
        uint8_t result[8];
        FUN_140301390(reinterpret_cast<AnimGraph*>(holder->graph), result, true);
        AnimHolder* old = holder;
        if (old) {
            FUN_140302740(reinterpret_cast<AnimGraph*>(old->graph));
            GetMemoryManager()->Deallocate(old, false);
        }
        holder = 0;
    }
}
}   // namespace f4m_1402fd430

// @f4 0x1402fd7c0
namespace f4m_1402fd7c0 {
class MemoryManager;
extern void FUN_141b10830(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue) throw();
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class TESBoundObject;
class BGSStaticCollection {
public:
  struct REF_COL_DATA {
    float location[3], angle[3];
    float scale;
  };
  typedef BSSimpleList<REF_COL_DATA> RefList;
  struct DataMap;
  char boundObjectState[0x68];
  char modelMaterialSwapState[0x40];
  DataMap *pDataMap;
  void RemoveObjectFromDataMap(TESBoundObject *apObject);
};
typedef BGSStaticCollection::RefList RefList;
extern void FUN_140302120(RefList *self) throw();

static __forceinline void DeleteList(RefList *p) throw() {
  FUN_140302120(p);
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), p, false);
}

struct BGSStaticCollection::DataMap {
  struct Entry {
    TESBoundObject *key;
    RefList *value;
    Entry *next;
  };
  void *mapState;
  unsigned int traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned int Hash(TESBoundObject *const &key) {
    unsigned int hash;
    FUN_141b10830(hash, (unsigned __int64)key, 0);
    return hash;
  }
  __forceinline bool find(TESBoundObject *const &key, Entry *&found) const {
    unsigned int hash = Hash(key);
    found = 0;
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return found != 0;
  }
  __forceinline bool GetAt(TESBoundObject *const &key, RefList *&value) const {
    Entry *entry;
    bool found = find(key, entry);
    if (found)
      value = entry->value;
    return found;
  }
  __forceinline bool RemoveAt(TESBoundObject *const &key) {
    unsigned int hash = Hash(key);
    if (entries) {
      Entry *entry = &entries[hash & (capacity - 1)];
      if (entry->next) {
        Entry *prev = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == sentinel) {
              if (prev)
                prev->next = sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++freeCount;
            return true;
          }
          prev = entry;
          entry = entry->next;
        } while (entry != sentinel);
      }
    }
    return false;
  }
};

// src: PC_PDB_2019 0x1402fd7c0
void BGSStaticCollection::RemoveObjectFromDataMap(TESBoundObject *apObject) {
  if (apObject) {
    RefList *plist;
    if (pDataMap->GetAt(apObject, plist) && plist) {
      DeleteList(plist);
      pDataMap->RemoveAt(apObject);
    }
  }
}
}   // namespace f4m_1402fd7c0

// @f4 0x1402fd960
namespace f4m_1402fd960 {
struct EntryKey;
struct ObjectEntry;
struct EntryTable
{
    uint32_t liveCount;
    uint32_t capacity;
    void* allocator;
    void* freeEntry;
    void* endOfChain;
    ObjectEntry* entries;
};

struct EntryRegistry
{
    uint64_t generation;
    EntryTable entries;
};

struct EntryOwner
{
    EntryRegistry* Registry() const
    {
        const size_t registryOffset = 0xa8;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<EntryRegistry* const*>(storage + registryOffset);
    }
};

typedef std::function<void(EntryKey*, ObjectEntry*)> EntryVisitor;
void FUN_140300d50(EntryTable* entries, EntryVisitor** visitor);

// Visits the registered entries and destroys the consumed callback.
void FUN_1402fd960(const EntryOwner* owner, EntryVisitor* visitor)
{
    if (EntryRegistry* registry = owner->Registry())
    {
        EntryVisitor* callback = visitor;
        FUN_140300d50(&registry->entries, &callback);
    }
    visitor->~EntryVisitor();
}
}   // namespace f4m_1402fd960

// @f4 0x1402fdee0
namespace f4m_1402fdee0 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_142c73510[];
void FUN_1400431d0(__int64, int, __int64, __int64);
__int64 FUN_141b6f0e0(__int64, __int64);
void FUN_141c8d6b0(__int64, __int64);
void FUN_141c8d6f0(__int64);

void FUN_1402fdee0(__int64 obj, __int64 obj2, unsigned char flag)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    __int64 ptr2;
    __int64 value2;
    __int64 ptr = *(__int64*)((char*)obj + 0x68);
    __int64 value = obj + 104;
    if (flag != 0) {
        FUN_141c8d6b0((__int64)&locals.third, ((Callback)*(__int64*)((char*)ptr + 0x38))(value));
        ptr2 = FUN_141b6f0e0((__int64)&locals, (__int64)locals.item36);
        *(int*)((char*)obj2 + 8) = (unsigned int)*(int*)((char*)ptr2 + 8);
        value2 = ((__int64)(unsigned int)*(int*)((char*)ptr2 + 4) << 32) | (unsigned int)*(int*)ptr2;
        *(int*)obj2 = (unsigned int)value2;
        *(int*)((char*)obj2 + 4) = (unsigned int)(__int64)((unsigned __int64)value2 >> 32);
        FUN_141c8d6f0((__int64)&locals.third);
        return;
    }
    FUN_1400431d0((__int64)&locals.third, 260, (__int64)DAT_142c73510, ((Callback)*(__int64*)((char*)ptr + 0x38))(value));
    __int64 ptr3 = FUN_141b6f0e0((__int64)&locals, (__int64)&locals.third);
    *(int*)((char*)obj2 + 8) = (unsigned int)*(int*)((char*)ptr3 + 8);
    __int64 value3 = ((__int64)(unsigned int)*(int*)((char*)ptr3 + 4) << 32) | (unsigned int)*(int*)ptr3;
    *(int*)obj2 = (unsigned int)value3;
    *(int*)((char*)obj2 + 4) = (unsigned int)(__int64)((unsigned __int64)value3 >> 32);
}
}   // namespace f4m_1402fdee0
