// src/f4staging/f4blk_1407f0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407f2680
namespace f4m_1407f2680 {
class BGSStoryManagerQuestFinder;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
// The story manager tree visitor.  src: PC_PDB_2019
class BGSStoryManagerTreeVisitor {
public:
    enum VisitControl { kStop = 0, kAbort = 1, kContinue = 2 };
    virtual ~BGSStoryManagerTreeVisitor();
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode& aNode) = 0;
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode& aNode, bool abCanReset) = 0;
};
// A story manager tree item (branch, quest or event node).  src: RTTI
class BGSStoryManagerTreeForm {
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03(); virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06(); virtual void Unk_07(); virtual void Unk_08(); virtual void Unk_09(); virtual void Unk_0A(); virtual void Unk_0B(); virtual void Unk_0C();
    virtual void SetFlag(uint32_t flag);  // 68
    virtual void Unk_0E(); virtual void Unk_0F(); virtual void Unk_10(); virtual void Unk_11(); virtual void Unk_12(); virtual void Unk_13(); virtual void Unk_14(); virtual void Unk_15(); virtual void Unk_16(); virtual void Unk_17(); virtual void Unk_18(); virtual void Unk_19(); virtual void Unk_1A(); virtual void Unk_1B(); virtual void Unk_1C(); virtual void Unk_1D(); virtual void Unk_1E(); virtual void Unk_1F();
    virtual void Unk_20(); virtual void Unk_21(); virtual void Unk_22(); virtual void Unk_23(); virtual void Unk_24(); virtual void Unk_25(); virtual void Unk_26(); virtual void Unk_27(); virtual void Unk_28(); virtual void Unk_29(); virtual void Unk_2A(); virtual void Unk_2B(); virtual void Unk_2C(); virtual void Unk_2D(); virtual void Unk_2E(); virtual void Unk_2F();
    virtual void Unk_30(); virtual void Unk_31(); virtual void Unk_32(); virtual void Unk_33(); virtual void Unk_34(); virtual void Unk_35(); virtual void Unk_36(); virtual void Unk_37(); virtual void Unk_38(); virtual void Unk_39(); virtual void Unk_3A(); virtual void Unk_3B(); virtual void Unk_3C(); virtual void Unk_3D(); virtual void Unk_3E(); virtual void Unk_3F();
    virtual void Unk_40(); virtual void Unk_41(); virtual void Unk_42(); virtual void Unk_43(); virtual void Unk_44(); virtual void Unk_45(); virtual void Unk_46(); virtual void Unk_47(); virtual void Unk_48(); virtual void Unk_49(); virtual void Unk_4A();
    virtual BGSStoryManagerTreeForm* GetChild(uint32_t index);       // 258
    virtual void* GetConditions();                                   // 260
    virtual BGSStoryManagerTreeVisitor::VisitControl AcceptVisitor(BGSStoryManagerTreeVisitor& visitor);  // 268
    virtual uint32_t GetActiveCount();                               // 270
    uint64_t unk08;
    uint32_t formFlags;      // 10
    uint32_t unk14;
    uint64_t unk18;
    uint32_t lastVisitor;    // 20
    uint32_t unk24;
    void* owner;             // 28
    uint64_t unk30;
    uint32_t maxActive;      // 38
    uint32_t nodeFlags;      // 3C
    uint64_t unk40;
    BGSStoryManagerTreeForm** children;  // 48
    int32_t childCapacity;  // 50
    int32_t unk54;
    uint32_t childCount;     // 58
    uint32_t unk5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t uiNumQuestsToStart;        // C0
    uint32_t unkC4;
    float* ChildrenLastRunA;     // C8
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    int64_t unkE8;
    uint32_t unkF0;
    uint8_t unkF4;
    uint8_t questFlags;      // F5
};
// A quest node of the story manager tree.  src: PC_PDB_2019
class BGSStoryManagerQuestNode : public BGSStoryManagerTreeForm {
};
class TESObjectREFR;
class TESForm;
// The parameters of a condition test.  src: PC_PDB_2019 (the constructor)
struct ConditionCheckParams {
    ConditionCheckParams() {}
    TESObjectREFR* pSubject;
    TESObjectREFR* pTarget;
    const TESForm* pForm;
    void* pStoryEvent;  // 18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
};
extern TESObjectREFR* DAT_145aa4388;
extern void* DAT_1458d0ac0;
extern void* DAT_1458d32f8;
extern void* DAT_1458d0778;
extern bool DAT_145a57f80;
extern const float DAT_142c67c3c;
void* FUN_14072a770(ConditionCheckParams*, TESObjectREFR*, TESObjectREFR*, const TESForm*);
extern "C" void FUN_141b10830(uint32_t* result, const void* key, uint32_t seed);
float FUN_140d1db20(void* calendar);
bool FUN_14072afe0(void* conditions, ConditionCheckParams* paramdata);
extern "C" void FUN_1407eebe0(void* log, int code, void* owner, BGSStoryManagerTreeForm* item, void* parent, bool flag, float a, float b);
extern "C" bool FUN_1407f61e0(BGSStoryManagerTreeForm* node, uint32_t visitor, uint32_t index, bool log);
extern "C" int FUN_1407f6090(BGSStoryManagerTreeForm* node, uint32_t visitor);
float FUN_1407f51b0(BGSStoryManagerTreeForm* node, BGSStoryManagerTreeForm* quest);
extern "C" bool FUN_1400d9f10(void* manager, BGSStoryManagerTreeForm* item);
extern "C" int FUN_141b12de0(int low, int high);
// Q14: the scatter tables' key hash as a small inline helper
static inline uint32_t HashKey(const void* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}
struct CountEntry {
    BGSStoryManagerTreeForm* key;
    uint32_t value;
    CountEntry* next;
};
struct CountMap;
bool FUN_1407f3ba0(CountMap* map, CountEntry* entries, unsigned int hash, BGSStoryManagerQuestNode* const& key, const uint32_t* value, uint8_t* inserted);
extern "C" void FUN_1407f4710(CountMap* map);
// Run count per tree item.
struct CountMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    CountEntry* sentinel;
    uint64_t unk18;
    CountEntry* entries;
    uint64_t unk28;
    // Q14: the map's lookup written as two small inline members (entry search, then the value copy)
    CountEntry* FindEntry(BGSStoryManagerTreeForm* const& key) const
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        CountEntry* found = 0;
        if (entries) {
            CountEntry* e = &entries[size_t(hash) & (capacity - 1)];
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
    bool Find(BGSStoryManagerTreeForm* const& key, uint32_t& value) const
    {
        CountEntry* found = FindEntry(key);
        bool ok = found != 0;
        if (ok)
            value = found->value;
        return ok;
    }
};
struct SetEntry {
    BGSStoryManagerTreeForm* key;
    SetEntry* next;
};
struct VisitedSet;
extern "C" void FUN_1407f4820(VisitedSet* set);
// Tree items already tried.
struct VisitedSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* sentinel;
    uint64_t unk18;
    SetEntry* entries;
    uint64_t unk28;
    // Q14: the set's lookup written as a small inline member
    bool Contains(BGSStoryManagerTreeForm* key)
    {
        unsigned int hash;
        FUN_141b10830(&hash, key, 0);
        if (entries) {
            SetEntry* e = &entries[size_t(hash) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key)
                        return true;
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return false;
    }
};
// Finds the quest a story manager event starts.  src: RTTI
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
    virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode& aNode);
    virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode& aNode, bool abCanReset);
    uint64_t unk08;
    int32_t depth;                       // 10
    uint32_t unk14;
    BGSStoryManagerTreeForm* current;    // 18
    BGSStoryManagerTreeForm** stack;     // 20
    uint32_t stackCapacity;              // 28
    uint32_t unk2c;
    uint32_t stackSize;                  // 30
    uint32_t unk34;
    uint32_t visitorID;                  // 38
    uint32_t unk3c;
    uint32_t uiEventID;                  // 40
    uint32_t unk44;
    void* pEvent;                    // 48
    uint64_t unk50;
    uint8_t bSharedEvent;                     // 58
    uint8_t bStillLooking;                    // 59
    uint16_t unk5a;
    uint32_t unk5c;
    uint64_t unk60;
    CountMap NumQuestsStarted;                  // 68
    VisitedSet KnownFailures;                  // 98
};
// Visits a quest node: tries its quests (in order or at random) until one starts.
// src: PC_PDB_2019 0x1407f2680
BGSStoryManagerTreeVisitor::VisitControl BGSStoryManagerQuestFinder::VisitQuestNode(BGSStoryManagerQuestNode& aNode, bool abCanReset)
{
    // Q14: a local pointer to the node, used for every access (the parameter itself only serves as the map key)
    BGSStoryManagerQuestNode* node = &aNode;
    CountMap* counts = &NumQuestsStarted;
    // Q14: declared at function scope and initialized via its constructor address
    ConditionCheckParams paramdata;
    uint32_t uinumQuestsStarted = 0;
    // Q14: shared value slot for all three CountMap inserts
    uint32_t mapValue;
    NumQuestsStarted.Find(node, uinumQuestsStarted);
    VisitControl result = kContinue;
    current = node;
    if (depth >= 0) {
        result = stack[(uint32_t)depth]->AcceptVisitor(*this);
        if (result == 0) {
            uint32_t n = node->childCount;
            BGSStoryManagerTreeForm* const& item = stack[(uint32_t)depth];
            uint32_t found = (uint32_t)-1;
            for (uint32_t i = 0; i < n && found == (unsigned int)-1; ++i) {
                if (node->children[i] == item)
                    found = i;
            }
            if (found != (uint32_t)-1) {
                node->ChildrenLastRunA[found] = FUN_140d1db20(DAT_1458d0ac0);
                node->SetFlag(0x80000000);
            }
            // Q14: single-bit flag tests written as a shift and a bool conversion
            if ((bool)((node->nodeFlags >> 18) & 1)) {
                ++uinumQuestsStarted;
                {
                  // Q14: the map's insert loop (SetAt, then Rehash and retry) written out at each call
                  mapValue = uinumQuestsStarted;
                      uint32_t hash = HashKey(node);
                      uint8_t inserted;
                      while (!FUN_1407f3ba0(counts, counts->entries, hash, &aNode, &mapValue, &inserted))
                          FUN_1407f4710(counts);
                }
                if (uinumQuestsStarted < node->uiNumQuestsToStart)
                    result = kContinue;
            }
        }
        if (result != 1)
            --depth;
    }
    if (result == 2) {
        FUN_14072a770(&paramdata, DAT_145aa4388, DAT_145aa4388, 0);
        paramdata.pStoryEvent = pEvent;
        bool done = false;
        uint32_t maxActive = node->maxActive;
        if (maxActive && node->GetActiveCount() >= maxActive) {
            FUN_1407eebe0(DAT_1458d32f8, 5, pEvent, node, node->owner, false, 0.0f, 0.0f);
        } else if (abCanReset && !FUN_14072afe0(node->GetConditions(), &paramdata)) {
            FUN_1407eebe0(DAT_1458d32f8, 4, pEvent, node, node->owner, false, 0.0f, 0.0f);
        } else {
            FUN_1407eebe0(DAT_1458d32f8, 3, pEvent, node, node->owner, false, 0.0f, 0.0f);
            uint32_t n = node->childCount;
              if (node->nodeFlags & 1) {
                  uint32_t remaining = n;
                  for (uint32_t i = 0; i < n; ++i) {
                      BGSStoryManagerTreeForm* child = node->GetChild(i);
                      if (KnownFailures.Contains(child) || !FUN_1407f61e0(node, visitorID, i, false) || (bool)((child->formFlags >> 5) & 1))
                          --remaining;
                  }
                  while (remaining && !done) {
                      int pick = FUN_141b12de0(0, remaining);
                      for (uint32_t i = 0; i < n; ++i) {
                          BGSStoryManagerTreeForm* child = node->GetChild(i);
                          if (KnownFailures.Contains(child))
                              continue;
                          if (!FUN_1407f61e0(node, visitorID, i, DAT_145a57f80) || (bool)((child->formFlags >> 5) & 1))
                              continue;
                          if (pick == 0) {
                              result = node->children[i]->AcceptVisitor(*this);
                              switch (result) {
                              case 0:
                                  done = true;
                                  node->ChildrenLastRunA[i] = FUN_140d1db20(DAT_1458d0ac0);
                                  node->SetFlag(0x80000000);
                                  if ((bool)((node->nodeFlags >> 18) & 1)) {
                                      ++uinumQuestsStarted;
                                      {
                                          mapValue = uinumQuestsStarted;
                                          uint32_t hash = HashKey(node);
                                          uint8_t inserted;
                                          while (!FUN_1407f3ba0(counts, counts->entries, hash, &aNode, &mapValue, &inserted))
                                              FUN_1407f4710(counts);
                                      }
                                      if (uinumQuestsStarted < node->uiNumQuestsToStart) {
                                          result = kContinue;
                                          done = false;
                                      }
                                  }
                                  break;
                              case 1:
                                  done = true;
                                  break;
                              case 2:
                                  {
                                      // Q14: the set's insert (BSTSet::Insert) written out at the call
                                      VisitedSet* set = &KnownFailures;
                                      BGSStoryManagerTreeForm* key = node->GetChild(i);
                                      uint32_t hash = HashKey(key);
                                      for (;;) {
                                          SetEntry* table = set->entries;
                                          if (table) {
                                              uint32_t mask = set->capacity - 1;
                                              SetEntry* bucket = &table[size_t(hash) & mask];
                                              if (!bucket->next) {
                                                  bucket->next = set->sentinel;
                                                  bucket->key = key;
                                                  --set->freeCount;
                                                  break;
                                              }
                                              SetEntry* e = bucket;
                                              bool present = false;
                                              do {
                                                  if (e->key == key) {
                                                      present = true;
                                                      break;
                                                  }
                                                  e = e->next;
                                              } while (e != set->sentinel);
                                              if (present)
                                                  break;
                                              uint32_t freeLeft = set->freeCount;
                                              SetEntry* slot = 0;
                                              if (freeLeft) {
                                                  do {
                                                      // Q14: inline cursor update keeps the mask live and preserves slot/home ordering
                                      SetEntry* c = &table[set->freeCursor = (set->freeCursor - 1) & mask];
                                                      if (!c->next)
                                                          slot = c;
                                                  } while (!slot);
                                                  set->freeCount = freeLeft - 1;
                                                  uint32_t residentHash;
                                                  FUN_141b10830(&residentHash, bucket->key, 0);
                                                  SetEntry* home = &table[size_t(residentHash) & (set->capacity - 1)];
                                                  if (bucket == home) {
                                                      SetEntry* next = bucket->next;
                                                      slot->key = key;
                                                      slot->next = next;
                                                      bucket->next = slot;
                                                  } else {
                                                      while (home->next != bucket)
                                                          home = home->next;
                                                      memcpy_s(slot, sizeof(*slot), bucket, sizeof(*bucket));
                                                      home->next = slot;
                                                      bucket->next = set->sentinel;
                                                      bucket->key = key;
                                                  }
                                                  break;
                                              }
                                          }
                                          FUN_1407f4820(set);
                                      }
                                  }
                                  break;
                              }
                              --remaining;
                              break;
                          }
                          --pick;
                      }
                  }
              } else {
                  const float hoursToDays = DAT_142c67c3c;
                  for (uint32_t i = 0; !done && i < n; ++i) {
                      BGSStoryManagerTreeForm* child = node->children[i];
                      // Q14: Keep each eligible child in a single block across the ordered checks.
                      if (child->lastVisitor != visitorID && !(bool)((child->formFlags >> 5) & 1)) {
                          bool ok = true;
                          ok &= !FUN_1400d9f10(DAT_1458d0778, child);
                          if (!ok) {
                              FUN_1407eebe0(DAT_1458d32f8, 6, pEvent, child, node, false, 0.0f, 0.0f);
                              continue;
                          }
                          if ((bool)((node->nodeFlags >> 16) & 1)) {
                              ok &= node->ChildrenLastRunA[i] == 0.0f;
                              if (!ok) {
                                  FUN_1407eebe0(DAT_1458d32f8, 9, pEvent, child, node, false, 0.0f, 0.0f);
                                  continue;
                              }
                          }
                          if (FUN_1407f51b0(node, child) * hoursToDays > 0.0f) {
                              float last = node->ChildrenLastRunA[i];
                              if (last != 0.0f) {
                                  // Q14: cache singleton pointers and reset threshold across calls
                                  void* calendar = DAT_1458d0ac0;
                                  float fReset = FUN_1407f51b0(node, child) * hoursToDays;
                                  if (FUN_140d1db20(calendar) - last < fReset) {
                                      float fH = FUN_1407f51b0(node, child) * hoursToDays;
                                      void* calendarLog = DAT_1458d0ac0;
                                      void* storyManager = DAT_1458d32f8;
                                      FUN_1407eebe0(storyManager, 7, pEvent, child, node, false, FUN_140d1db20(calendarLog) - last, fH);
                                      continue;
                                  }
                              }
                          }
                          if (!ok)
                              continue;
                          if ((child->questFlags & 1) && node->ChildrenLastRunA[i] > 0.0f) {
                              FUN_1407eebe0(DAT_1458d32f8, 8, pEvent, child, node, false, 0.0f, 0.0f);
                              continue;
                          }
                          result = node->children[i]->AcceptVisitor(*this);
                          switch (result) {
                          case 0:
                              done = true;
                              node->ChildrenLastRunA[i] = FUN_140d1db20(DAT_1458d0ac0);
                              node->SetFlag(0x80000000);
                              if ((bool)((node->nodeFlags >> 18) & 1)) {
                                  ++uinumQuestsStarted;
                                  {
                                      mapValue = uinumQuestsStarted;
                                      uint32_t hash;
                                      hash = HashKey(node);
                                      uint8_t inserted;
                                      while (!FUN_1407f3ba0(&NumQuestsStarted, NumQuestsStarted.entries, hash, &aNode, &mapValue, &inserted))
                                          FUN_1407f4710(&NumQuestsStarted);
                                  }
                                  if (uinumQuestsStarted < node->uiNumQuestsToStart) {
                                      result = kContinue;
                                      done = false;
                                  }
                              }
                              break;
                          case 1:
                              done = true;
                              if ((bool)((node->nodeFlags >> 18) & 1) && uinumQuestsStarted < node->uiNumQuestsToStart)
                                  bStillLooking = 1;
                              break;
                          }
                      }
                  }
              }
            if (!done && (bool)((node->nodeFlags >> 16) & 1) && abCanReset) {
                void* owner = node->owner;
                FUN_1407eebe0(DAT_1458d32f8, 10, pEvent, node, owner, false, 0.0f, 0.0f);
                if (FUN_1407f6090(node, visitorID))
                    result = VisitQuestNode(*node, false);
            }
        }
    }
    if (result != 1)
        node->lastVisitor = visitorID;
    if ((bool)((node->nodeFlags >> 17) & 1)) {
        bSharedEvent = 1;
        if (result == 0)
            result = kContinue;
    } else if (result == 2) {
        if (uinumQuestsStarted != 0)
            result = kStop;
    }
    return result;
}
}   // namespace f4m_1407f2680
