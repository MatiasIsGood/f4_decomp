// src/f4staging/f4blk_140580000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140588910
namespace f4m_140588910 {
class TESFile;
class TESNPC;
class TESDataHandler {
public:
  void ReleaseForm(class TESForm *);
  bool AddFormToDataHandler(class TESForm *);
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}

class TESForm {
public:
  virtual ~TESForm();
  virtual void vf01();
  virtual void vf02();
  virtual void vf03();
  virtual void vf04();
  virtual void vf05();
  virtual void vf06();
  virtual void vf07();
  virtual void vf08();
  virtual void vf09();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void MarkChanged(unsigned);
  TESFile *GetFile(int) const;
  char pad08[0x08];
  unsigned flags;
  unsigned formID;
  char pad18[0x08];
};

extern void *FUN_1400030d0(unsigned __int64);

class BGSRelationship : public TESForm {
public:
  enum RELATIONSHIP_LEVEL { RL_NONE = 0 };
  BGSRelationship();
  static void *operator new(size_t size) { return FUN_1400030d0(size); }
  static BGSRelationship *SetRelationshipLevel(TESNPC *apNPC1, TESNPC *apNPC2,
                                               RELATIONSHIP_LEVEL aeLevel);
  TESNPC *pNPC1;
  TESNPC *pNPC2;
  void *pAssocType;
  unsigned uiPackedData;
};

struct RelationMap {
  struct Entry {
    unsigned __int64 key;
    BGSRelationship *value;
    Entry *next;
  };
  struct NoOp {};
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(unsigned __int64 key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline Entry *Find(unsigned __int64 key) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  __forceinline void Erase(unsigned __int64 key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern RelationMap DAT_1437144f8;
extern TESDataHandler *DAT_1458cf080;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern bool FUN_140589680(RelationMap *, RelationMap::Entry *, unsigned,
                          const unsigned __int64 &, BGSRelationship *const &,
                          RelationMap::NoOp &);
extern void FUN_14058a040(RelationMap *);

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

static __forceinline void SetLevel(BGSRelationship *p, unsigned level) {
  p->uiPackedData &= 0x80000000;
  p->uiPackedData |= level;
  p->MarkChanged(2);
}

// src: PC_PDB_2019 0x140588910
BGSRelationship *
BGSRelationship::SetRelationshipLevel(TESNPC *apNPC1, TESNPC *apNPC2,
                                      RELATIONSHIP_LEVEL aeLevel) {
  MemoryContext context(0x62);
  BGSRelationship *result = 0;
  if (apNPC1 && apNPC2) {
    unsigned id2 = reinterpret_cast<TESForm *>(apNPC2)->formID;
    unsigned id1 = reinterpret_cast<TESForm *>(apNPC1)->formID;
    if (id1 < id2) {
      unsigned t = id2;
      id2 = id1;
      id1 = t;
    }
    unsigned __int64 key = (unsigned __int64(id1) << 32) | id2;
    unsigned __int64 uikey = key;
    RelationMap::Entry *entry = DAT_1437144f8.Find(key);
    if (entry)
      result = entry->value;
    if (!result) {
      if (aeLevel != 4) {
        BGSRelationship *prelation = new BGSRelationship();
        result = prelation;
        prelation->pNPC1 = apNPC1;
        result->pNPC2 = apNPC2;
        unsigned hash = RelationMap::Hash(key);
        RelationMap::NoOp noop;
        while (!FUN_140589680(&DAT_1437144f8, DAT_1437144f8.entries, hash,
                              uikey, prelation, noop))
          FUN_14058a040(&DAT_1437144f8);
        DAT_1458cf080->AddFormToDataHandler(result);
      }
    } else if (aeLevel == 4) {
      if (!result->GetFile(-1)) {
        DAT_1458cf080->ReleaseForm(result);
        DAT_1437144f8.Erase(key);
        delete result;
        result = 0;
      } else {
        result->uiPackedData &= 0x80000004;
        result->uiPackedData |= 4;
        result->MarkChanged(2);
        result->uiPackedData &= 0x7fffffff;
        result->MarkChanged(2);
        result = 0;
      }
    }
    if (result)
      SetLevel(result, aeLevel);
  }
  return result;
}
}   // namespace f4m_140588910
