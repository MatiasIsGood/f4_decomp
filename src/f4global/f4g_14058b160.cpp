#include "f4_common.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray_inst.h"
#include <new>

#include "IKeywordFormBase.h"
#include "MemoryManager.h"
#include "TESForm.h"

static inline void *HeapAllocate(size_t size) {
  return MemoryManager::Instance().Allocate(size, 0, false);
}
static inline void HeapFree(void *mem) { MemoryManager::Instance().Deallocate(mem, false); }

extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = id; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class TESFile {
public:
  char fileData[0x2b8];
  unsigned m_actualChunkSize;
};

class BGSKeywordForm {
public:
  BGSKeywordForm();
  char data[0x20];
};
class BGSScenePhase {
public:
  BGSScenePhase();
  ~BGSScenePhase();
  char data[0x18];
};
class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
  virtual bool Load(TESFile *apFile);
};
class TESCondition {
public:
  void *pHead;
};
class TESQuest;

template <class T>
static __forceinline void Append(BSTArray<T, BSTArrayHeapAllocator> &array, const T &item) {
  unsigned index = array.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array),
                                          array.capacity, sizeof(T));
  if (index != 0xffffffff)
    new (static_cast<T *>(array.data) + index) T(item);
}

class BGSScene : public TESForm, public IKeywordFormBase {
public:
  unsigned m_uFlags;
  BSTArray<BGSScenePhase *, BSTArrayHeapAllocator> PhasesA;
  BSTArray<unsigned, BSTArrayHeapAllocator> ActorsA;
  BSTArray<unsigned, BSTArrayHeapAllocator> ActorFlagsA;
  BSTArray<unsigned, BSTArrayHeapAllocator> ActorProgressionFlagsA;
  BSTArray<BGSSceneAction *, BSTArrayHeapAllocator> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  TESCondition RepeatConditions;
  bool Load(TESFile *apFile);
};

// Direct member calls pass their object first.
extern void FUN_140154520(TESForm *self, class TESFile *apFile);
extern void FUN_140153d70(TESForm *self, bool abInit);
extern void FUN_141b10830(unsigned int &aiCRC, uint64_t auiData, unsigned int aInitialValue);
// The chunk dispatch compares the full 32-bit tag.
extern CHUNK_ID FUN_1401316e0(TESFile *self);
extern void FUN_1401410d0(BGSKeywordForm *self, class TESFile *apFile);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize);
// Both Add calls receive the actor array first. Only the progression flags pass by reference.
extern unsigned int FUN_1400b08a0(BSTArray<unsigned, BSTArrayHeapAllocator> *self,
                                  unsigned int const &aValue);
extern unsigned int FUN_140592060(BSTArray<unsigned, BSTArrayHeapAllocator> *self, int flags);
extern void FUN_140154230(TESForm const *self, class TESFile *apFile);
extern void FUN_14072aa30(TESCondition *self, class TESFile *apFile);
extern void FUN_140596c00(BGSScene *self, float afDistance);
// The action type comes from a two-byte chunk and is zero-extended for the factory.
extern class BGSSceneAction *FUN_140597410(int aeType);
extern void FUN_14058ae90(BGSScene *self, class BGSSceneAction *apAction);
extern bool FUN_14059edc0(BGSScenePhase *self, class TESFile *apFile);
extern void FUN_1401544d0(TESForm *self, class TESFile *apFile);
extern void FUN_140596f60(BGSScene *self, float afFOV);
extern void FUN_140596df0(BGSScene *self, float afDistance);
extern void FUN_140051400(BGSMod::Template::Items *self, class TESFile *apFile);
extern void FUN_14058ccb0(BGSScene *self, unsigned short ausBeginStage, unsigned short ausEndStage);
extern bool FUN_140131730(TESFile *self);

struct KeywordEntry {
  void Set(const BGSScene *const &aKey, BGSKeywordForm *const &aValue, KeywordEntry *link) {
    key = aKey;
    value = aValue;
    next = link;
  }
  const BGSScene *key;
  BGSKeywordForm *value;
  KeywordEntry *next;
};
struct NoOpPreviousValueFunctor {};
struct KeywordTable;
// Rehash takes the same table object as the insertion it retries.
extern void FUN_140596060(KeywordTable *self);
struct KeywordTable {
  unsigned flags, capacity, freeCount, lastFree;
  KeywordEntry *sentinel;
  void *allocator;
  KeywordEntry *entries;
  __forceinline KeywordEntry *Find(const BGSScene *const &key) {
    unsigned hash;
    FUN_141b10830(hash, reinterpret_cast<size_t>(key), 0);
    KeywordEntry *match = 0;
    if (entries) {
      KeywordEntry *e = &entries[hash & (capacity - 1)];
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

// GetFreeEntry returns a slot in the supplied keyword table.
extern KeywordEntry *FUN_1405957c0(KeywordTable *self, KeywordEntry *apTable);

// SetAt receives the table object first. The key and value arguments point to pointer slots.
// @f4-second-body 0x140593870
bool FUN_140593870(KeywordTable *self, KeywordEntry *apTable, unsigned auiHashValue,
                   const BGSScene *const &aKey, BGSKeywordForm *const &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    KeywordEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      slot->Set(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      KeywordEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        KeywordEntry *available = FUN_1405957c0(self, apTable);
        if (available) {
          unsigned hash;
          FUN_141b10830(hash, reinterpret_cast<size_t>(slot->key), 0);
          KeywordEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            available->Set(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(KeywordEntry), slot, sizeof(KeywordEntry));
            head->next = available;
            slot->Set(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
extern KeywordTable DAT_1437146f0;
extern unsigned DAT_143714650;
extern const unsigned short DAT_142cbbbc0;

struct QuestStages {
  unsigned short usBegin, usEnd;
  QuestStages() : usBegin(DAT_142cbbbc0), usEnd(DAT_142cbbbc0) {}
};

enum SceneChunk {
  kCTDA = 0x41445443,
  kVMAD = 0x44414d56,
  kEDID = 0x44494445,
  kALID = 0x44494c41,
  kOBND = 0x444e424f,
  kOBTE = 0x4554424f,
  kOBML = 0x4c4d424f,
  kANAM = 0x4d414e41,
  kCNAM = 0x4d414e43,
  kDNAM = 0x4d414e44,
  kFNAM = 0x4d414e46,
  kHNAM = 0x4d414e48,
  kLNAM = 0x4d414e4c,
  kPNAM = 0x4d414e50,
  kTNAM = 0x4d414e54,
  kPTRN = 0x4e525450,
  kSTCP = 0x50435453,
  kCRIS = 0x53495243,
  kSCQS = 0x53514353,
  kOBLT = 0x544c424f,
  kNEXT = 0x5458454e,
  kACTV = 0x56544341,
  kKSIZ = 0x5a49534b
};

// src: PC_PDB_2019 0x14058b160
bool BGSScene::Load(TESFile *apFile) {
  unsigned uiid = 0;
  bool bResult = true;
  FUN_140154520(this, apFile);
  FUN_140153d70(this, false);
  BGSKeywordForm *pKeywordData = 0;
  KeywordEntry *pEntry = DAT_1437146f0.Find(this);
  if (pEntry)
    pKeywordData = pEntry->value;
  do {
    int chunk = FUN_1401316e0(apFile);
    if (!chunk)
      break;
    if (chunk == kKSIZ) {
      if (!pKeywordData) {
        void *mem = HeapAllocate(sizeof(BGSKeywordForm));
        pKeywordData = mem ? new (mem) BGSKeywordForm : 0;
      }
      const BGSScene *key = this;
      unsigned hash;
      FUN_141b10830(hash, reinterpret_cast<size_t>(this), 0);
      unsigned hashValue = hash;
      KeywordTable &table = DAT_1437146f0;
      NoOpPreviousValueFunctor handler;
      while (!FUN_140593870(&table, table.entries, hashValue, key, pKeywordData, handler))
        FUN_140596060(&table);
    }
    switch (chunk) {
    case kEDID: {
      MemoryContext nameContext(98);
      MemoryManager::AutoScrapBuffer buffer(apFile->m_actualChunkSize, 8);
      char *text = static_cast<char *>(buffer.pPtr);
      FUN_1401317f0(apFile, text, apFile->m_actualChunkSize);
      SetFormEditorID(text);
      break;
    }
    case kOBND:
      LoadObjectBound(apFile);
      break;
    case kVMAD:
      FUN_140154230(this, apFile);
      break;
    case kCTDA:
      FUN_14072aa30(&RepeatConditions, apFile);
      break;
    case kALID: {
      unsigned idata = 0xffffffff;
      FUN_1401317f0(apFile, &idata, 4);
      Append(ActorsA, idata);
      FUN_1400b08a0(&ActorProgressionFlagsA, DAT_143714650);
      FUN_140592060(&ActorFlagsA, 0);
      break;
    }
    case kOBTE:
    case kOBML:
    case kOBLT:
      if (BGSMod::Template::Items *items = GetObjectTemplate())
        FUN_140051400(items, apFile);
      break;
    case kANAM: {
      unsigned short itype = 0;
      FUN_1401317f0(apFile, &itype, 2);
      BGSSceneAction *pAction = FUN_140597410(itype);
      if (bResult && pAction->Load(apFile))
        FUN_14058ae90(this, pAction);
      else
        delete pAction;
      break;
    }
    case kCNAM: {
      float fvalue = 0.0f;
      FUN_1401317f0(apFile, &fvalue, 4);
      if (fvalue > 0.0f)
        FUN_140596c00(this, fvalue);
      break;
    }
    case kDNAM: {
      unsigned idata = 0;
      FUN_1401317f0(apFile, &idata, 4);
      static_cast<unsigned *>(ActorProgressionFlagsA.data)[uiid++] = idata;
      break;
    }
    case kFNAM:
      FUN_1401317f0(apFile, &uiFlags, 4);
      break;
    case kHNAM: {
      MemoryContext phaseContext(107);
      void *mem = HeapAllocate(sizeof(BGSScenePhase));
      BGSScenePhase *pPhase = mem ? new (mem) BGSScenePhase : 0;
      if (bResult && FUN_14059edc0(pPhase, apFile)) {
        Append(PhasesA, pPhase);
      } else if (pPhase) {
        pPhase->~BGSScenePhase();
        HeapFree(pPhase);
      }
      break;
    }
    case kLNAM: {
      unsigned idata = 0;
      FUN_1401317f0(apFile, &idata, 4);
      static_cast<unsigned *>(ActorFlagsA.data)[uiid] = idata;
      break;
    }
    case kPNAM: {
      unsigned idata = 0;
      FUN_1401317f0(apFile, &idata, 4);
      pParentQuest = reinterpret_cast<TESQuest *>(static_cast<size_t>(idata));
      break;
    }
    case kTNAM: {
      unsigned iid;
      FUN_1401317f0(apFile, &iid, 4);
      pTemplateScene = reinterpret_cast<BGSScene *>(static_cast<size_t>(iid));
      break;
    }
    case kPTRN:
      LoadPreviewTransform(apFile);
      break;
    case kSTCP:
      FUN_1401544d0(this, apFile);
      break;
    case kCRIS: {
      float fvalue = 0.0f;
      FUN_1401317f0(apFile, &fvalue, 4);
      if (fvalue > 20.0f)
        FUN_140596f60(this, fvalue);
      else
        FUN_140596f60(this, 0.0f);
      break;
    }
    case kSCQS: {
      QuestStages kdata;
      FUN_1401317f0(apFile, &kdata, 4);
      FUN_14058ccb0(this, kdata.usBegin, kdata.usEnd);
      break;
    }
    case kNEXT:
      bResult = true;
      break;
    case kACTV: {
      float fvalue = 0.0f;
      FUN_1401317f0(apFile, &fvalue, 4);
      if (fvalue > 0.0f)
        FUN_140596df0(this, fvalue);
      break;
    }
    case kKSIZ:
      FUN_1401410d0(pKeywordData, apFile);
      break;
    }
    bResult = FUN_140131730(apFile);
  } while (bResult);
  return bResult;
}
