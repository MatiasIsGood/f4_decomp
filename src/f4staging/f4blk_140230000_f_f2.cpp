// src/f4staging/f4blk_140230000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14023fc00
namespace f4m_14023fc00 {
class ActorValueInfo;
class ActorValue {
public:
  char avData[0x3f8];
  ActorValueInfo *pPowerRadiation;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};

class TESObjectREFR {
public:
  char formHeader[0x14];
  unsigned formID;
  char refrData[0x58 - 0x18];
  ActorValueOwner avOwner;
  float GetPowerRadiation() const {
    const ActorValueInfo &av = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerRadiation;
    return avOwner.GetActorValue(av);
  }
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}

namespace PowerUtils {
struct GridConnection {
  unsigned aToNode;
  unsigned aConnection;
};
struct ConnSet;

struct MapEntry {
  unsigned key;
  ConnSet *value;
  MapEntry *next;
};

struct AdjacencyTable {
  void *header;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  MapEntry *sentinel;
  void *allocator;
  MapEntry *entries;
  __forceinline MapEntry *Find(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    MapEntry *match = 0;
    if (entries) {
      MapEntry *e = &entries[hash & (capacity - 1)];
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
  __forceinline bool GetAt(unsigned key, ConnSet *&out) const {
    MapEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out = e->value;
    return hit;
  }
};

struct ConnectionVisitor {
  const TESObjectREFR *pOther;
  bool *pDirectConnection;
  bool *pResult;
};
struct ReverseConnectionVisitor {
  const TESObjectREFR *pOther;
  bool *pDirectConnection;
  bool *pResult;
};

class PowerGrid {
public:
  AdjacencyTable AdjacencyMap;
  bool AreDirectlyConnected(const TESObjectREFR &arRefr0,
                            const TESObjectREFR &arRefr1);
};
}

extern void FUN_140221fc0(PowerUtils::ConnSet *apSet,
                          PowerUtils::ConnectionVisitor *apVisitor);
extern void FUN_1402232a0(PowerUtils::ConnSet *apSet,
                          PowerUtils::ReverseConnectionVisitor *apVisitor);

// src: PC_PDB_2019 0x14023fc00
bool PowerUtils::PowerGrid::AreDirectlyConnected(const TESObjectREFR &arRefr0,
                                                 const TESObjectREFR &arRefr1) {
  bool result = false;
  bool directConnection = arRefr0.GetPowerRadiation() != 0.0f && arRefr1.GetPowerRadiation() != 0.0f;
  {
    ConnSet *pSet;
    if (AdjacencyMap.GetAt(arRefr0.formID, pSet) && pSet) {
      ConnectionVisitor visitor = {&arRefr1, &directConnection, &result};
      FUN_140221fc0(pSet, &visitor);
    }
  }
  if (!result) {
    ConnSet *pSet;
    if (AdjacencyMap.GetAt(arRefr1.formID, pSet) && pSet) {
      ReverseConnectionVisitor visitor = {&arRefr0, &directConnection, &result};
      FUN_1402232a0(pSet, &visitor);
    }
  }
  return result;
}
}   // namespace f4m_14023fc00
