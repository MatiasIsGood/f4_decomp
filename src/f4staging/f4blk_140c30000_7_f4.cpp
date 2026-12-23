// src/f4staging/f4blk_140c30000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include <cstdint>
#include <cstddef>

// @f4 0x140c37140
namespace f4m_140c37140 {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned size;
  BSTObjectArena()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  ~BSTObjectArena();
  struct Iterator {
    T *value;
    Page *page;
    Iterator(T *value, Page *page) : value(value), page(page) {}
    Iterator(const Iterator &other) : value(other.value), page(other.page) {}
    void advance() {
      ++value;
      if (value >= page->entries + N) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    T *current = endPos;
    if (tail && current >= tail->entries + N && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
  bool empty() const { return size == 0; }
  bool IsInArray(T item) const {
    Iterator it = begin();
    Iterator last = end();
    for (; it.value != last.value; it.advance()) {
      if (*it.value == item)
        return true;
    }
    return false;
  }
};

class BGSQuestObjective;
typedef BSTObjectArena<BGSQuestObjective *, BSTObjectArenaScrapAlloc, 32>
    ObjectiveArena;

class TESQuest {
public:
  char questState[0xf7];
  unsigned char ucQuestType;
  void GetObjectiveORBlock(ObjectiveArena &arArray,
                           BGSQuestObjective *apObjective);
};
class BGSQuestObjective {
public:
  const char *strDisplayText;
  TESQuest *pOwnerQuest;
  void **pTargetsA;
  unsigned int uiNumTargets;
  unsigned short usIndex;
};
class BGSInstancedQuestObjective {
public:
  BGSQuestObjective *pObjective;
  unsigned int uiInstanceID;
  unsigned int eInstanceState;
};

template <class A, class B> struct BSTTuple {
  A first;
  B second;
  BSTTuple(A a, B b) : first(a), second(b) {}
  BSTTuple(const BSTTuple &k) : first(k.first), second(k.second) {}
  bool operator==(const BSTTuple &k) const {
    return first == k.first && second == k.second;
  }
};
typedef BSTTuple<TESQuest *, unsigned __int64> QuestKey;
extern const QuestKey DAT_145a69940;
extern const unsigned __int64 DAT_145a69938;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, const void *__restrict apData,
                 unsigned int aiByteCount, unsigned int aInitialValue);
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData,
                 unsigned int aInitialValue);
}
static inline void Hash(unsigned &h, const QuestKey &k) {
  BSCRC32::GenerateCRC(h, &k, sizeof(k), 0);
}
static inline void Hash(unsigned &h, const unsigned __int64 &k) {
  BSCRC32::GenerateCRC(h, k, 0);
}
template <class K, class V> class ScatterMap {
public:
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  void *allocatorPolicy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(const K &key, V &out) const {
    Entry *found = 0;
    unsigned hash;
    Hash(hash, key);
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && !(entry->key == key)) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};

class ObjectiveArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  BGSInstancedQuestObjective *Data() {
    return static_cast<BGSInstancedQuestObjective *>(data);
  }
  BGSInstancedQuestObjective &operator[](unsigned i) { return Data()[i]; }
  void Insert(unsigned index, const BGSInstancedQuestObjective &item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (InsertUninitialized(functor, data, capacity, index,
                            sizeof(BGSInstancedQuestObjective)))
      new (&(*this)[index]) BGSInstancedQuestObjective(item);
  }
};

class PipboyValue {
public:
  virtual ~PipboyValue();
  virtual void CleanDirtyToGame();
  virtual void Serialize(void *);
  virtual void SerializeChanges(void *, bool);
  virtual unsigned char GetType();
  virtual void ValueChanged();
  unsigned id;
  bool dirtyGame, dirtyCompanion;
  PipboyValue *parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
  void SetValue(T newValue) {
    if (value != newValue) {
      value = newValue;
      ValueChanged();
    }
  }
};
class PipboyObject : public PipboyValue {
public:
  PipboyObject(PipboyValue *apParent);
  ScatterMap<unsigned __int64, PipboyPrimitiveValue<bool> *> members;
  char addedAndRemoved[0x98 - 0x48];
};
class PipboyArray : public PipboyValue {
  friend class PipboyQuestData;
  void InsertElement(PipboyValue *apElement, int aiIndex);
};

class PipboyQuestData {
  char dataGroup[0xa8];
  unsigned uiSortIndex;
  PipboyArray &rQuestArray;
  ScatterMap<QuestKey, ObjectiveArray *> ObjectivesByQuest;
  void AddObjectiveToQuest(const BGSInstancedQuestObjective &arQuestObjective,
                           PipboyArray *apObjectiveDataArray);
  void SetObjectiveToPipboyData(
      const BGSInstancedQuestObjective &arQuestObjective,
      PipboyObject &arObjectiveStructure, bool abIsOrObjective);
  PipboyObject *GetQuest(const QuestKey &arQuestKey);
  PipboyObject *GetObjective(const BGSInstancedQuestObjective *apQuestObjective,
                             PipboyObject *apQuestStructure);
  static QuestKey Key(const BGSInstancedQuestObjective *objective) {
    return objective && objective->pObjective->pOwnerQuest &&
                   objective->pObjective->pOwnerQuest->ucQuestType == 6
               ? DAT_145a69940
               : QuestKey(objective->pObjective->pOwnerQuest,
                          objective->uiInstanceID);
  }
};

// True when the two objectives belong to one OR block; an empty block is
// looked up again from the other objective's side.
static inline bool IsInSameORBlock(const ObjectiveArena &addedObjectiveOrBlock,
                                   BGSQuestObjective *current,
                                   BGSQuestObjective *objective) {
  if (addedObjectiveOrBlock.empty()) {
    ObjectiveArena currentObjectiveOrBlock;
    current->pOwnerQuest->GetObjectiveORBlock(currentObjectiveOrBlock, current);
    return currentObjectiveOrBlock.IsInArray(objective);
  }
  return addedObjectiveOrBlock.IsInArray(current);
}

// src: PC_PDB_2019 0x140c37140
void PipboyQuestData::AddObjectiveToQuest(
    const BGSInstancedQuestObjective &arQuestObjective,
    PipboyArray *apObjectiveDataArray) {
  ObjectiveArray *objectives = 0;
  QuestKey key(Key(&arQuestObjective));
  ObjectivesByQuest.Get(key, objectives);
  BGSQuestObjective *objective = arQuestObjective.pObjective;
  unsigned insertIndex = objectives->size;
  TESQuest *quest = objective->pOwnerQuest;
  ObjectiveArena addedObjectiveOrBlock;
  quest->GetObjectiveORBlock(addedObjectiveOrBlock,
                             arQuestObjective.pObjective);
  for (unsigned i = 0; i < objectives->size; ++i) {
    BGSQuestObjective *current = (*objectives)[i].pObjective;
    if (IsInSameORBlock(addedObjectiveOrBlock, current, objective)) {
      if (objective->usIndex <= current->usIndex) {
        insertIndex = i;
        break;
      }
      insertIndex = i + 1;
    }
  }
  void *storage = MemoryManager::Instance().Allocate(sizeof(PipboyObject), 0, false);
  PipboyObject *objectiveData =
      storage ? new (storage) PipboyObject(apObjectiveDataArray) : 0;
  apObjectiveDataArray->InsertElement(objectiveData, insertIndex);
  objectives->Insert(insertIndex, arQuestObjective);
  bool isOrObjective = false;
  if (insertIndex != 0)
    isOrObjective = addedObjectiveOrBlock.IsInArray(
        (*objectives)[insertIndex - 1].pObjective);
  SetObjectiveToPipboyData(arQuestObjective, *objectiveData, isOrObjective);
  if (!isOrObjective && insertIndex != objectives->size - 1) {
    BGSInstancedQuestObjective *items = objectives->Data();
    BGSInstancedQuestObjective nextObjectiveInstance = items[insertIndex + 1];
    QuestKey nextKey(Key(&arQuestObjective));
    PipboyObject *nextObjective =
        GetObjective(&nextObjectiveInstance, GetQuest(nextKey));
    if (nextObjective) {
      PipboyPrimitiveValue<bool> *orValue = 0;
      nextObjective->members.Get(DAT_145a69938, orValue);
      if (orValue)
        orValue->SetValue(true);
    }
  }
}
}   // namespace f4m_140c37140

// @f4 0x140c37790
namespace f4m_140c37790 {
// src: PC_PDB_2019 0x140c37790

class MemoryManager {
protected:
    static void UpdateInitState(char* apInit, unsigned int* apState);
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager* GetSingleton();
};

extern "C" {
    extern char DAT_1438cc980;
    extern unsigned int DAT_1438cce00;
}

inline MemoryManager* MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2) {
        UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return reinterpret_cast<MemoryManager*>(&DAT_1438cc980);
}

class BSFixedStringCS {
public:
    const char* pData;
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
};

template <typename CharT>
class DynamicMemoryManagementPol {
public:
    void Deallocate(CharT* apBuffer) {
        if (apBuffer) {
            MemoryManager::GetSingleton()->Deallocate(apBuffer, false);
        }
    }
};

template <typename CharT, int Size, template <typename> class AllocPolicy>
class BSStringT : public AllocPolicy<CharT> {
public:
    CharT* pString;
    uint16_t usLength;
    uint16_t usMaxLength;

    BSStringT() : pString(nullptr), usLength(0), usMaxLength(0) {}
    ~BSStringT() {
        this->Deallocate(pString);
    }
    const CharT* Get() const {
        return pString ? pString : "";
    }
};

struct QUEST_DATA {
    float fQuestDelayTime;
    uint16_t usFlags;
    uint8_t ucPriority;
    uint8_t ucQuestType;
};

class TESQuest {
public:
    uint64_t pad00;
    uint64_t pad08;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint64_t pad18[7];
    uint32_t uiCurrentInstanceID;
    uint32_t pad54;
    uint64_t pad58[19];
    QUEST_DATA data;

    bool GetActive() const;
};

class QuestTargetArray;

namespace nsQuestMenuUtils {
// src: PC_PDB_2019 0x140c37790
class GetQuestTargetInfoFunctor {
public:
    QuestTargetArray& rActiveTargets;
    bool bFound;
    int iFormId;

    explicit GetQuestTargetInfoFunctor(QuestTargetArray& arTargets)
        : rActiveTargets(arTargets), bFound(false), iFormId(0) {}
};
}

class BGSQuestObjective {
public:
    void* strDisplayText;
    TESQuest* pOwnerQuest;

    template <typename Functor>
    void VisitTargets(Functor& arFunctor);
};

enum QUEST_OBJECTIVE_STATE {
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

// src: PC_PDB_2019 0x140c37790
class BGSInstancedQuestObjective {
public:
    BGSQuestObjective* pObjective;
    uint32_t uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;

    void GetDisplayText(BSStringT<char, -1, DynamicMemoryManagementPol>& arText) const;
};

class PlayerCharacter {
public:
    bool GetQuestTargetArray(TESQuest* const& arQuest, QuestTargetArray*& arpArray);
};

// src: PC_PDB_2019 0x140c37790
class PipboyValue {
public:
    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;

    explicit PipboyValue(uint64_t auiParent);
    virtual ~PipboyValue();

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;

    PipboyPrimitiveValue(const T& arValue, uint64_t auiParent)
        : PipboyValue(auiParent), Value(arValue) {}
    virtual ~PipboyPrimitiveValue() {}
};

// src: PC_PDB_2019 0x140c37790
class PipboyObject : public PipboyValue {
private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
public:
    template <typename T>
    PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue) {
        PipboyPrimitiveValue<T>* pVal = new PipboyPrimitiveValue<T>(arValue, reinterpret_cast<uint64_t>(this));
        AddMember(arName, pVal);
        return *pVal;
    }
};

template <>
PipboyPrimitiveValue<BSFixedStringCS>& PipboyObject::CreateMember<BSFixedStringCS>(
    const BSFixedString& arName, const BSFixedStringCS& arValue);

extern "C" {
    extern const BSFixedString DAT_145a698d0;
    extern const BSFixedString DAT_145a698e0;
    extern const BSFixedString DAT_145a698e8;
    extern const BSFixedString DAT_145a698f0;
    extern const BSFixedString DAT_145a698f8;
    extern const BSFixedString DAT_145a69900;
    extern const BSFixedString DAT_145a69918;
    extern const BSFixedString DAT_145a69930;
    extern const BSFixedString DAT_145a69938;
    extern PlayerCharacter* DAT_145aa4388;
}

static inline bool IsMiscObjective(const BGSInstancedQuestObjective* apObjective) {
    return apObjective &&
           apObjective->pObjective->pOwnerQuest &&
           apObjective->pObjective->pOwnerQuest->data.ucQuestType == 6;
}

// src: PC_PDB_2019 0x140c37790
class PipboyQuestData {
private:
    void SetObjectiveToPipboyData(
        const BGSInstancedQuestObjective& arQuestObjective,
        PipboyObject& arObjectiveStructure,
        bool abIsOrObjective);
};

void PipboyQuestData::SetObjectiveToPipboyData(
    const BGSInstancedQuestObjective& arQuestObjective,
    PipboyObject& arObjectiveStructure,
    bool abIsOrObjective)
{
    bool bIsMisc = IsMiscObjective(&arQuestObjective);

    BSStringT<char, -1, DynamicMemoryManagementPol> objectivetext;
    arQuestObjective.GetDisplayText(objectivetext);
    arObjectiveStructure.CreateMember<BSFixedStringCS>(DAT_145a698d0, BSFixedStringCS(objectivetext.Get()));

    bool bEnabled =
        (arQuestObjective.eInstanceState != QOS_COMPLETED &&
         arQuestObjective.eInstanceState != QOS_COMPLETED_DISPLAYED &&
         arQuestObjective.pObjective->pOwnerQuest != nullptr &&
         !(static_cast<bool>((arQuestObjective.pObjective->pOwnerQuest->data.usFlags & 2) != 0)) &&
         ((static_cast<uint8_t>(arQuestObjective.pObjective->pOwnerQuest->data.usFlags) & 1) != 0));
    arObjectiveStructure.CreateMember<bool>(DAT_145a698f8, bEnabled);

    bool bFailed =
        (arQuestObjective.eInstanceState == QOS_FAILED ||
         arQuestObjective.eInstanceState == QOS_FAILED_DISPLAYED);
    arObjectiveStructure.CreateMember<bool>(DAT_145a69930, bFailed);

    bool bCompleted =
        (arQuestObjective.eInstanceState == QOS_COMPLETED ||
         arQuestObjective.eInstanceState == QOS_COMPLETED_DISPLAYED);
    arObjectiveStructure.CreateMember<bool>(DAT_145a69900, bCompleted);

    arObjectiveStructure.CreateMember<bool>(DAT_145a69938, abIsOrObjective);

    if (bIsMisc) {
        TESQuest* pQuest = arQuestObjective.pObjective->pOwnerQuest;
        bool bActive =
            pQuest->GetActive() &&
            arQuestObjective.pObjective->pOwnerQuest->uiCurrentInstanceID == arQuestObjective.uiInstanceID;
        arObjectiveStructure.CreateMember<bool>(DAT_145a698f0, bActive);
        uint32_t uiFormID = arQuestObjective.pObjective->pOwnerQuest->uiFormID;
        arObjectiveStructure.CreateMember<uint32_t>(DAT_145a698e0, uiFormID);
        uint32_t uiInstID = arQuestObjective.uiInstanceID;
        arObjectiveStructure.CreateMember<uint32_t>(DAT_145a698e8, uiInstID);
    }

    if (arQuestObjective.eInstanceState < QOS_COMPLETED ||
        arQuestObjective.eInstanceState > QOS_FAILED_DISPLAYED)
    {
        QuestTargetArray* pTargets = nullptr;
        TESQuest* pQuest = arQuestObjective.pObjective->pOwnerQuest;
        DAT_145aa4388->GetQuestTargetArray(pQuest, pTargets);
        if (pTargets) {
            nsQuestMenuUtils::GetQuestTargetInfoFunctor functor(*pTargets);
            arQuestObjective.pObjective->VisitTargets(functor);
            if (functor.bFound) {
                arObjectiveStructure.CreateMember<int>(DAT_145a69918, functor.iFormId);
            }
        }
    }
}
}   // namespace f4m_140c37790

// @f4 0x140c37cc0
namespace f4m_140c37cc0 {
extern void FUN_141b10830(unsigned &result, unsigned __int64 key, unsigned seed);

template <class Value> struct PropertyIndex {
    struct Entry {
        BSFixedString key;
        Value value;
        Entry *next;
    };
    unsigned long long tableStorage;
    unsigned allocation;
    unsigned capacity;
    unsigned freeCount;
    unsigned freePosition;
    Entry *sentinel;
    void *allocator;
    Entry *entries;

    __forceinline Entry *locate(const BSFixedString &key) const {
        unsigned hash;
        FUN_141b10830(hash, reinterpret_cast<unsigned __int64>(key.pData), 0);
        Entry *found = 0;
        if (entries) {
            Entry *entry = entries + (size_t(capacity - 1) & hash);
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
    __forceinline bool find(const BSFixedString &key, Value &result) const {
        Entry *found = locate(key);
        bool present = found != 0;
        if (present)
            result = found->value;
        return present;
    }
};

struct JsonValue;
struct BinarySerializer;
class PipboyValue {
public:
    // The base constructor takes the parent address as an unsigned 64-bit value.
    PipboyValue(unsigned __int64 parent);
    virtual ~PipboyValue();
    virtual void CleanDirtyToGame();
    virtual void Serialize(JsonValue *);
    virtual void SerializeChanges(BinarySerializer *, bool);
    virtual unsigned char GetType();
    virtual void ValueChanged();
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    PipboyValue *parent;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue(PipboyValue *owner, const T &initial)
        : PipboyValue(reinterpret_cast<unsigned __int64>(owner)), value(initial) {}
    T value;
    void set(T replacement) {
        if (value != replacement) {
            value = replacement;
            ValueChanged();
        }
    }
};

class PipboyObject : public PipboyValue {
public:
    PropertyIndex<PipboyValue *> fields;
    template <class T> __forceinline T *get(const BSFixedString &name) const {
        PipboyValue *property = 0;
        fields.find(name, property);
        return static_cast<T *>(property);
    }
};

struct QUEST_DATA {
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority, ucQuestType;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(usFlags >> bit) & 1) != 0; }
};
class TESQuest {
public:
    char questForm[0x50];
    unsigned uiCurrentInstanceID;
    char questRecords[0x9c];
    QUEST_DATA data;
};
class BGSQuestObjective {
public:
    BSFixedString displayText;
    TESQuest *pOwningQuest;
};
enum QUEST_OBJECTIVE_STATE { Undisplayed, Displayed, Completed, CompletedDisplayed, Failed, FailedDisplayed };
class BGSInstancedQuestObjective {
public:
    BGSQuestObjective *pObjective;
    unsigned uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
    TESQuest *GetQuest() const { return pObjective->pOwningQuest; }
    // Both state tests produce a full-width result before the one-byte property update.
    unsigned IsCompleted() const { return eInstanceState == Completed || eInstanceState == CompletedDisplayed; }
    unsigned IsFailed() const { return eInstanceState == Failed || eInstanceState == FailedDisplayed; }
};
class PlayerCharacter;
class QuestTargetArray;
namespace nsQuestMenuUtils {
struct GetQuestTargetInfoFunctor {
    QuestTargetArray &rActiveTargets;
    bool bFound;
    int iFormId;
};
} // namespace nsQuestMenuUtils
using nsQuestMenuUtils::GetQuestTargetInfoFunctor;
extern PlayerCharacter *DAT_145aa4388;
extern BSFixedString DAT_145a698d0, DAT_145a698f8, DAT_145a69930, DAT_145a69900, DAT_145a698f0, DAT_145a69918;
extern const char DAT_142c4bb83[];
struct ObjectiveText {
    char *data;
    unsigned short size, capacity;
    ObjectiveText() : data(0), size(0), capacity(0) {}
    ~ObjectiveText() {
        if (char *s = data)
            MemoryManager::Instance().Deallocate(s, false);
    }
};
// GetDisplayText fills the dynamic string buffer by reference.
extern void FUN_1405684f0(const BGSInstancedQuestObjective *, ObjectiveText &);
class BSFixedStringCS {
public:
    BSStringPool::Entry *pData;

    BSFixedStringCS &operator=(const BSFixedStringCS &);
};
// Construction returns the string address used for comparison and destruction.
extern BSFixedStringCS *FUN_141b42740(BSFixedStringCS *, const char *);
extern void FUN_141b427e0(BSFixedStringCS *);
extern bool FUN_1405d6aa0(const TESQuest *);
extern bool FUN_140ea4cf0(PlayerCharacter *, TESQuest *const &, QuestTargetArray *&);
// VisitTargets takes the objective and a mutable visitor.
extern void FUN_140c392c0(BGSQuestObjective *, GetQuestTargetInfoFunctor &);
extern PipboyPrimitiveValue<bool> *FUN_140c171e0(PipboyObject *, const BSFixedString &);
extern PipboyPrimitiveValue<int> *FUN_140c17030(PipboyObject *, const BSFixedString &);
extern void FUN_140c31a60(PipboyObject *, const BSFixedString &, PipboyValue *);
extern void FUN_140c313d0(PipboyObject *, const BSFixedString &);
static __forceinline void SetTarget(PipboyObject &object, const int &value) {
    PipboyPrimitiveValue<int> *existing = FUN_140c17030(&object, DAT_145a69918);
    if (!existing) {
        void *mem = MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<int>), 0, false);
        PipboyPrimitiveValue<int> *n = mem ? new (mem) PipboyPrimitiveValue<int>(&object, value) : 0;
        FUN_140c31a60(&object, DAT_145a69918, n);
    } else {
        existing->set(value);
    }
}
class PipboyQuestData {
    void UpdateObjective(const BGSInstancedQuestObjective &, PipboyObject &);
};
// src: PC_PDB_2019 0x140c37cc0
void PipboyQuestData::UpdateObjective(const BGSInstancedQuestObjective &arQuestObjective,
                                      PipboyObject &arObjectiveStructure) {
    bool miscellaneous =
        &arQuestObjective && arQuestObjective.GetQuest() && arQuestObjective.GetQuest()->data.ucQuestType == 6;
    ObjectiveText objectivetext;
    FUN_1405684f0(&arQuestObjective, objectivetext);
    {
        const char *text = objectivetext.data ? objectivetext.data : DAT_142c4bb83;
        PipboyPrimitiveValue<BSFixedStringCS> *member =
            arObjectiveStructure.get<PipboyPrimitiveValue<BSFixedStringCS>>(DAT_145a698d0);
        BSFixedStringCS temp;
        BSFixedStringCS &string = *FUN_141b42740(&temp, text);
        if (member->value.pData != string.pData) {
            member->value = string;
            member->ValueChanged();
        }
        FUN_141b427e0(&string);
    }
    bool pending = !arQuestObjective.IsCompleted() && arQuestObjective.GetQuest() &&
                   !arQuestObjective.GetQuest()->data.HasFlag(1);
    arObjectiveStructure.get<PipboyPrimitiveValue<bool>>(DAT_145a698f8)->set(pending);
    const unsigned failed = arQuestObjective.IsFailed();
    arObjectiveStructure.get<PipboyPrimitiveValue<unsigned char>>(DAT_145a69930)
        ->set(static_cast<unsigned char>(failed));
    const unsigned completed = arQuestObjective.IsCompleted();
    arObjectiveStructure.get<PipboyPrimitiveValue<unsigned char>>(DAT_145a69900)
        ->set(static_cast<unsigned char>(completed));
    if (miscellaneous) {
        bool active = FUN_1405d6aa0(arQuestObjective.GetQuest()) &&
                      arQuestObjective.GetQuest()->uiCurrentInstanceID == arQuestObjective.uiInstanceID;
        FUN_140c171e0(&arObjectiveStructure, DAT_145a698f0)->set(active);
    }
    if (arQuestObjective.eInstanceState < Completed || arQuestObjective.eInstanceState > FailedDisplayed) {
        QuestTargetArray *targets = 0;
        TESQuest *quest = arQuestObjective.GetQuest();
        FUN_140ea4cf0(DAT_145aa4388, quest, targets);
        if (targets) {
            GetQuestTargetInfoFunctor info = {*targets, false, 0};
            FUN_140c392c0(arQuestObjective.pObjective, info);
            if (info.bFound) {
                SetTarget(arObjectiveStructure, info.iFormId);
                return;
            }
        }
    }
    FUN_140c313d0(&arObjectiveStructure, DAT_145a69918);
}
}   // namespace f4m_140c37cc0
