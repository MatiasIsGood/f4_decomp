// src/f4staging/f4blk_140740000_e_f5_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <math.h>
#include <string.h>

// @f4 0x14074e090
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14074e090 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESForm {
public:
  virtual ~TESForm();
  void SetInitialized(bool);
};
class PathingCell {
public:
  TESForm *GetParentSpace() const;
};
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  void *pConnectedDoorsA, *pAdjacentMeshesA;
  struct DynamicMeshes : BSTArrayHeapAllocator, BSTArrayBase {
  } AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  void *pNavMesh, *pBounds;
  PathingCell *spCell;
};
class NavMeshInfo : public BSNavmeshInfo {
public:
  bool RemoveDuplicateConnections();
  ~NavMeshInfo();
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
struct NavEntry {
  unsigned key;
  NavMeshInfo *value;
  NavEntry *next;
};
inline bool IsEmpty(const NavEntry *current, const NavEntry *end) {
  return current < end && !current->next;
}
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
struct NavTable {
  void *hashPolicy;
  unsigned storage, capacity, freeCount, lastFree;
  NavEntry *sentinel;
  void *allocator;
  NavEntry *entries;
  NavEntry *end() const { return entries ? entries + capacity : 0; }
};
extern char DAT_142c49db8[], DAT_142c496c8[];
struct RemovalArray : BSScrapArrayAllocator, BSTArrayBase {
  NavMeshInfo *operator[](unsigned i) const {
    return static_cast<NavMeshInfo **>(data)[i];
  }
  void add(NavMeshInfo *pinfo) {
    struct Functor {
      const void *table;
      BSScrapArrayAllocator *allocator;
    };
    Functor f = {DAT_142c49db8, this};
    unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                      capacity, sizeof(pinfo));
    f.table = DAT_142c496c8;
    if (index != ~0u) {
      NavMeshInfo **dst = static_cast<NavMeshInfo **>(data) + index;
      if (dst)
        *dst = pinfo;
    }
  }
  ~RemovalArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern bool DAT_143744038, DAT_143743fb8;
struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned ctx) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = ctx;
  }
  ~AutoMemContext() { DAT_146a8c9c0 = previous; }
};
class NavMeshInfoMap : public TESForm {
  char inheritedFormData[112];
  bool bUpdateAll;
  char alignment[7];
  struct StaleArray : BSTArrayHeapAllocator, BSTArrayBase {
  } StaleNavmeshInfos;
  NavTable InfoMap, CKNavMeshInfoMap;
  unsigned __int64 MapLock;
  bool bInit;
  void AddInfoToCellKeyMap(BSNavmeshInfo *);
  void RemoveInfoFromCellKeyMap(BSNavmeshInfo *);

public:
  void CheckMap();
  virtual void InitItemImpl();
};
// src: PC_PDB_2019 0x14074e090
void NavMeshInfoMap::InitItemImpl() {
  AutoMemContext context(73);
  if (!bInit) {
    RemovalArray infosToRemove;
    NavEntry *it = 0, *end = 0;
    if (InfoMap.entries) {
      unsigned capacity = InfoMap.capacity;
      end = InfoMap.entries + capacity;
      it = InfoMap.entries;
      while (IsEmpty(it, end))
        ++it;
    }
    NavMeshInfo *pinfo;
    while (it != InfoMap.end()) {
      if (it)
        pinfo = it->value;
      do {
        ++it;
      } while (it < end && !it->next);
      bool missingSpace = false;
      if (!pinfo->spCell->GetParentSpace())
        missingSpace = true;
      bool remove =
          fabsf(pinfo->ApproxLocation.z) > 1.e14f || missingSpace ||
          (!pinfo->usConnectedDoorCount &&
           !static_cast<unsigned short>(pinfo->usAdjacentMeshCount +
                                        pinfo->AdjacentDynamicMeshesA.size) &&
           !pinfo->pNavMesh);
      if (DAT_143744038)
        pinfo->RemoveDuplicateConnections();
      if (remove)
        infosToRemove.add(pinfo);
      else
        AddInfoToCellKeyMap(pinfo);
    }
    for (unsigned i = 0; i < infosToRemove.size; ++i) {
      unsigned id = infosToRemove[i]->NavMeshID, hash;
      BSCRC32::GenerateCRC(hash, id, 0);
      if (InfoMap.entries) {
        unsigned slot = hash & (InfoMap.capacity - 1);
        NavEntry *head = &InfoMap.entries[slot];
        if (head->next) {
          NavEntry *entry = head, *previous = 0;
          do {
            if (entry->key == id) {
              NavEntry *next = entry->next;
              if (next == InfoMap.sentinel) {
                if (previous)
                  previous->next = InfoMap.sentinel;
                entry->next = 0;
              } else {
                entry->next = 0;
                memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                next->next = 0;
              }
              ++InfoMap.freeCount;
              break;
            }
            previous = entry;
            entry = entry->next;
          } while (entry != InfoMap.sentinel);
        }
      }
      if (infosToRemove[i]->spCell->GetParentSpace())
        RemoveInfoFromCellKeyMap(infosToRemove[i]);
      delete infosToRemove[i];
    }
    bInit = true;
    if (DAT_143743fb8)
      CheckMap();
  }
  SetInitialized(true);
}
}   // namespace f4m_14074e090
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
