// src/f4staging/f4blk_1405d0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1405d4500
namespace f4m_1405d4500 {
class BSFixedString {
public:
  const char *text;
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  const char *text;
  ~BSFixedStringCS();
};
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags;
  char formData[12];
  bool HasFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
};
class TESFullName : public BaseFormComponent {
public:
  BSFixedStringCS cFullName;
};
class BGSStoryManagerTreeForm : public TESForm {
public:
  void *nodeData;
};
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);
template <class T>
class QuestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~QuestArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
class EditorID {
public:
  char *text;
  unsigned short size, capacity;
  ~EditorID() {
    char *old = text;
    if (old) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
      FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), old,
                    false);
      text = 0;
    }
  }
};
class QueuedPromoteQuestTask {
public:
  virtual ~QueuedPromoteQuestTask();
  char taskData[0x28];
  long refCount;
};
class PromoteTaskPointer {
public:
  QueuedPromoteQuestTask *task;
  ~PromoteTaskPointer() {
    QueuedPromoteQuestTask *old = task;
    if (old) {
      unsigned newRefCount = _InterlockedDecrement(&old->refCount);
      if (newRefCount == 0)
        delete old;
    }
  }
};
class TESCondition {
public:
  void *head;
  ~TESCondition();
};
extern void FUN_141b16b20(unsigned int *apTable);
struct StageIndex {
  void *source;
  unsigned *table;
  char hashState[16];
  ~StageIndex() { FUN_141b16b20(table); }
};
struct LocationTable;
struct DialogueTable;
struct HandleArray;
extern void FUN_14049b310(LocationTable *);
extern void FUN_1405ef100(DialogueTable *);
extern void FUN_1405eeb20(HandleArray *);
struct LocationTable {
  char tableData[40];
  ~LocationTable() { FUN_14049b310(this); }
};
struct DialogueTable {
  char tableData[40];
  ~DialogueTable() { FUN_1405ef100(this); }
};
struct LocationMap {
  void *allocator;
  LocationTable table;
};
struct DialogueMap {
  void *allocator;
  DialogueTable table;
};
struct HandleArray {
  char data[24];
  ~HandleArray() { FUN_1405eeb20(this); }
};
class TESQuest;
struct EventEntry {
  TESQuest *quest;
  void *event;
  EventEntry *next;
};
extern EventEntry *DAT_143715ad8, *DAT_143715ac8;
extern unsigned DAT_143715abc, DAT_143715ac0;
extern void FUN_1405d48b0(TESQuest *self);
extern void FUN_1405de630(TESQuest *self, bool abForce);
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  QuestArray<class BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  QuestArray<struct FileOffset> FileOffsetA;
  QuestArray<class BGSBaseAlias *> pAliasesA;
  LocationMap pAliasedLocMap;
  HandleArray hAliasedHandlesA;
  unsigned long long AliasAccessLock;
  void *pNonDormantLocation, *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  char data[8];
  unsigned uiEventID;
  QuestArray<class TESQuestStage *> m_listStages;
  QuestArray<class BGSQuestObjective *> m_listObjectives;
  StageIndex StageTable, ObjectiveTable, AliasesTable;
  TESCondition objConditions, StoryManagerConditions;
  DialogueMap BranchedDialogueA[2];
  QuestArray<class TESTopic *> TopicsA[6];
  QuestArray<class BGSScene *> ScenesA;
  void *pTextGlobalA;
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  EditorID cFormEditorID;
  void *pStartEventData;
  PromoteTaskPointer spPromoteTask;
  QuestArray<unsigned> PromotedRefsArray;
  virtual ~TESQuest();
};

// src: PC_PDB_2019 0x1405d4500
TESQuest::~TESQuest() {
  FUN_1405d48b0(this);
  if (!HasFlag(14))
    FUN_1405de630(this, true);
  if (DAT_143715ad8) {
    unsigned hash = static_cast<unsigned>(reinterpret_cast<size_t>(this) >> 3);
    EventEntry *entry = DAT_143715ad8 + (hash & (DAT_143715abc - 1));
    if (entry->next) {
      EventEntry *previous = 0;
      do {
        if (entry->quest == this) {
          EventEntry *next = entry->next;
          if (next == DAT_143715ac8) {
            if (previous)
              previous->next = DAT_143715ac8;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = 0;
          }
          ++DAT_143715ac0;
          break;
        }
        previous = entry;
        entry = entry->next;
      } while (entry != DAT_143715ac8);
    }
  }
}
}   // namespace f4m_1405d4500

// @f4 0x1405d4b60
namespace f4m_1405d4b60 {
class BGSLocAlias;
class BGSQuestObjective;
class BGSRefAlias;
class BGSRefCollectionAlias;
class BSFixedString;
class MemoryManager;
class TESCondition;
class TESFile;
class TESForm;
class TESFullName;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
class TESQuestTarget;
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = id;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion;
  char chunkHeader[6];
  unsigned uiChunkSize, fileSize, fileOffset;
};
extern int FUN_1401312a0(TESFile *self);
extern void FUN_140154520(TESForm *self, class TESFile *apFile);
extern void FUN_140153d70(TESForm *self, bool abInit);
extern void FUN_1405d5e60(TESQuest *self, class TESFile *apFile,
                          unsigned int aOffset);
extern int FUN_1401316e0(TESFile *self);
extern void *FUN_1400030d0(unsigned __int64 aSize);
extern bool FUN_1405f9210(TESQuestStageItem *self, class TESFile *apFile);
extern void FUN_1405f8e90(TESQuestStage *self, class TESQuestStageItem *apItem);
extern bool FUN_1401317f0(TESFile *self, void *apData, unsigned int auiMaxSize);
extern unsigned int FUN_1405e5380(void *self, class BGSLocAlias *aP0);
extern unsigned int FUN_1405e5440(void *self, class BGSRefCollectionAlias *aP0);
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned int FUN_1405e53e0(void *self, class BGSRefAlias *aP0);
extern void FUN_1405f8f80(TESQuestStage *self, class TESFile *apFile);
extern unsigned int FUN_141b10d80(BSTArrayBase *self, void *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize);
extern class BSFixedString &FUN_141b41e70(BSFixedString *self,
                                          char const *apString);
extern void FUN_1401544d0(TESForm *self, class TESFile *apFile);
extern void FUN_14072aa30(TESCondition *self, class TESFile *apFile);
extern void FUN_1405fae00(TESQuestTarget *self, class TESFile *apFile);
extern void FUN_1405e0850(TESQuest *self, class BGSQuestObjective *apObjective);
extern void FUN_140577550(BGSQuestObjective *self,
                          class TESQuestTarget *apTarget);
extern bool FUN_140131730(TESFile *self);
extern void FUN_140154230(TESForm const *self, class TESFile *apFile);
extern void FUN_140577480(BGSQuestObjective *self, class TESFile *apFile);
extern void FUN_140051400(void *self, class TESFile *apFile);
extern void FUN_140159870(class TESFullName *apFullName, class TESFile *apFile);
extern void FUN_1405f92b0(TESQuestStageItem *self, class TESFile &arFile);
class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void ClearData();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void LoadBoundObjectData(TESFile *);
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *);
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual bool SetFormEditorID(const char *);
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void *GetObjectTemplate();
  char formData[0x18];
};

class TESQuest;
class TESFullName {
public:
  void *methods;
  void *localizedName;
};
class BGSStoryManagerTreeForm : public TESForm {
  char treeState[8];
};
class TESCondition {
public:
  void *head;
};
class BSFixedString {
public:
  const char *data;
};
class TESQuestTarget {
public:
  unsigned flags;
  TESCondition objConditions;
  char targetData[0x38 - 0x10];
  TESQuestTarget();
};
class BGSQuestObjective {
public:
  void *strDisplayText;
  TESQuest *pOwnerQuest;
  char objectiveData[0x28 - 0x10];
  BGSQuestObjective();
};
class TESQuestStageItem {
public:
  TESCondition objConditions;
  void *m_pNextQuest;
  unsigned LogEntry;
  unsigned char m_Data, ucIndex;
  bool m_bHasLogEntry;
  char itemState[0x28 - 0x17];
  TESQuestStageItem();
};
class TESQuestStage {
public:
  char stageData[32];
  TESQuestStage();
};
class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  virtual void Load(TESFile *);
};
class BGSRefAlias : public BGSBaseAlias {
public:
  char aliasState[0x48 - 8];
  BGSRefAlias(TESQuest *, unsigned);
};
extern BGSRefCollectionAlias *FUN_1402abc80(BGSRefCollectionAlias *, TESQuest *,
                                            unsigned);
class BGSRefCollectionAlias : public BGSBaseAlias {
public:
  char aliasState[0x50 - 8];
  BGSRefCollectionAlias(TESQuest *, unsigned);
};
class BGSLocAlias : public BGSBaseAlias {
public:
  char aliasState[0x60 - 8];
  BGSLocAlias(TESQuest *, unsigned);
};
class TESGlobal;
class BGSLocation;
struct ArrayAllocation {
  const void *methods;
  BSTArrayHeapAllocator *allocator;
};
extern const void *const DAT_142c4a948[];
extern const void *const DAT_142c496c8[];
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
template <class T> struct BSTArray : public BSTArrayHeapAllocator {
  BSTArrayBase base;

  void Add(T value, bool checkIndex) {
    ArrayAllocation f = {DAT_142c4a948, this};
    unsigned i = FUN_141b10d80(&base, &f, capacity, sizeof(T));
    f.methods = DAT_142c496c8;
    if (!checkIndex || i != ~0u)
      new (static_cast<T *>(data) + i) T(value);
  }
};
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  char instanceData[0x70 - 0x38];
  BSTArray<BGSBaseAlias *> pAliasesA;
  char aliasesState[0xd8 - 0x88];
  BGSLocation *pNonDormantLocation;
  TESGlobal *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  struct QuestData {
    float delay;
    unsigned short flags;
    unsigned char priority, type;
  } data;
  unsigned uiEventID;
  BSTArray<TESQuestStage *> m_listStages;
  char stageState[0x198 - 0x118];
  TESCondition StoryManagerConditions;
  char dialogueState[0x2a8 - 0x1a0];
  BSTArray<TESGlobal *> *pTextGlobalA;
  TESCondition *GetConditions() {
    typedef TESCondition *(*Fn)(TESQuest *);
    return (*reinterpret_cast<Fn **>(this))[0x260 / 8](this);
  }
  virtual bool Load(TESFile *);
};
struct QuestMapEntry {
  TESQuest *key;
  void *value;
  QuestMapEntry *next;
};
extern QuestMapEntry *DAT_143715ad8;
extern QuestMapEntry *DAT_143715ac8;
extern unsigned DAT_143715abc, DAT_143715ac0;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
// src: PC_PDB_2019 0x1405d4b60
bool TESQuest::Load(TESFile *apFile) {
  if (static_cast<unsigned char>(FUN_1401312a0(apFile)) != 80)
    return false;
  TESQuestStage *stage = 0;
  TESQuestStageItem *item = 0;
  BGSQuestObjective *objective = 0;
  TESQuestTarget *target = 0;
  bool story = false;
  FUN_140154520(this, apFile);
  FUN_140153d70(this, false);
  MemoryContext questContext(0x62);
  bool persistent = (data.flags & 0x8000) != 0;
  unsigned char itemIndex = 0;
  FUN_1405d5e60(this, apFile, apFile->fileOffset);
  if (DAT_143715ad8) {
    unsigned index =
        static_cast<unsigned>(reinterpret_cast<size_t>(this) >> 3) &
        (DAT_143715abc - 1);
    QuestMapEntry *entry = DAT_143715ad8 + index;
    if (entry->next) {
      QuestMapEntry *prev = 0;
      do {
        if (entry->key == this) {
          QuestMapEntry *next = entry->next;
          if (next == DAT_143715ac8) {
            if (prev)
              prev->next = DAT_143715ac8;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = 0;
          }
          ++DAT_143715ac0;
          break;
        }
        prev = entry;
        entry = entry->next;
      } while (entry != DAT_143715ac8);
    }
  }
  while (int chunk = FUN_1401316e0(apFile)) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext editorContext(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      FUN_1401317f0(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'DAMV':
      FUN_140154230(this, apFile);
      break;
    case 'LMBO':
    case 'ETBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        FUN_140051400(items, apFile);
      break;
    case 'PCTS':
      FUN_1401544d0(this, apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'LLUF':
      FUN_140159870(this, apFile);
      break;

    case 'ATAD': {
      struct OldData {
        unsigned char flags, priority;
        float delay;
        unsigned type;
      } olddata;
      olddata.flags = 0;
      olddata.priority = 0;
      olddata.delay = 0;
      olddata.type = 0;
      FUN_1401317f0(apFile, &olddata, sizeof(olddata));
      data.delay = olddata.delay;
      data.flags = olddata.flags;
      data.priority = olddata.priority;
      data.type = olddata.type;
      break;
    }
    case 'MAND': {
      struct PersistData {
        unsigned short flags;
        unsigned char priority, reserved;
        float delay;
        unsigned char type;
        unsigned char padding[3];
      } persistData;
      FUN_1401317f0(apFile, &persistData, sizeof(persistData));
      data.flags = persistData.flags;
      data.delay = persistData.delay;
      data.priority = persistData.priority;
      data.type = persistData.type;
      break;
    }
    case 'MANE':
      FUN_1401317f0(apFile, &uiEventID, 4);
      break;
    case 'MANF': {
      unsigned uiflags = 0;
      FUN_1401317f0(apFile, &uiflags, 4);
      break;
    }
    case 'MANL': {
      unsigned uitempint = 0;
      FUN_1401317f0(apFile, &uitempint, 4);
      pNonDormantLocation =
          reinterpret_cast<BGSLocation *>(static_cast<size_t>(uitempint));
      break;
    }
    case 'MANX': {
      unsigned uitempint = 0;
      FUN_1401317f0(apFile, &uitempint, 4);
      pQuestCompleteXPGlobal =
          reinterpret_cast<TESGlobal *>(static_cast<size_t>(uitempint));
      break;
    }
    case 'MANS': {
      char cfile[260];
      FUN_1401317f0(apFile, cfile, sizeof(cfile));
      FUN_141b41e70(&cSWFFile, cfile);
      break;
    }
    case 'TXEN':
      story = true;
      break;
    case 'ADTC':
      if (item)
        FUN_14072aa30(&item->objConditions, apFile);
      else if (target)
        FUN_14072aa30(&target->objConditions, apFile);
      else if (story)
        FUN_14072aa30(&StoryManagerConditions, apFile);
      else
        FUN_14072aa30(GetConditions(), apFile);
      break;
    case 'LGTQ': {
      unsigned uiglobid = 0;
      FUN_1401317f0(apFile, &uiglobid, 4);
      if (uiglobid) {
        if (!pTextGlobalA) {
          void *storage = FUN_1400030d0(sizeof(BSTArray<TESGlobal *>));
          BSTArray<TESGlobal *> *globals;
          if (storage) {
            globals = static_cast<BSTArray<TESGlobal *> *>(storage);
            FUN_141b10fd0(globals);
            FUN_141b10d00(&globals->base);
          } else
            globals = 0;
          pTextGlobalA = globals;
        }
        pTextGlobalA->Add(
            reinterpret_cast<TESGlobal *>(static_cast<size_t>(uiglobid)),
            false);
      }
      break;
    }
    case 'MANC':
      if (item) {
        FUN_1405f92b0(item, *apFile);
        item->m_bHasLogEntry = true;
      }
      break;
    case 'JBOQ': {
      void *storage = FUN_1400030d0(sizeof(BGSQuestObjective));
      objective = storage ? new (storage) BGSQuestObjective : 0;
      FUN_140577480(objective, apFile);
      objective->pOwnerQuest = this;
      FUN_1405e0850(this, objective);
      break;
    }
    case 'ATSQ': {
      stage = 0;
      item = 0;
      void *storage = FUN_1400030d0(sizeof(TESQuestTarget));
      target = storage ? new (storage) TESQuestTarget : 0;
      FUN_1405fae00(target, apFile);
      if (!objective) {
        storage = FUN_1400030d0(sizeof(BGSQuestObjective));
        objective = storage ? new (storage) BGSQuestObjective : 0;
        objective->pOwnerQuest = this;
        FUN_1405e0850(this, objective);
      }
      FUN_140577550(objective, target);
      break;
    }
    case 'XDNI': {
      void *storage = FUN_1400030d0(sizeof(TESQuestStage));
      stage = storage ? new (storage) TESQuestStage : 0;
      FUN_1405f8f80(stage, apFile);
      m_listStages.Add(stage, true);
      itemIndex = 0;
      break;
    }
    case 'TDSQ':
      if (stage) {
        void *storage = FUN_1400030d0(sizeof(TESQuestStageItem));
        item = storage ? new (storage) TESQuestStageItem : 0;
        FUN_1405f9210(item, apFile);
        item->ucIndex = itemIndex++;
        FUN_1405f8e90(stage, item);
      }
      continue;
    case 'ADCS':
    case 'DSLS':
    case 'RHCS':
    case 'MANQ':
    case 'ORCS':
    case 'RVCS':
    case 'VRCS':
    case 'XTCS':
      if (item) {
        FUN_1405f9210(item, apFile);
        continue;
      }
      break;
    case 'TSLA': {
      unsigned uiID = 0;
      FUN_1401317f0(apFile, &uiID, 4);
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
      void *storage =
          FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980),
                        sizeof(BGSRefAlias), 0, false);
      BGSRefAlias *alias = storage ? new (storage) BGSRefAlias(this, uiID) : 0;
      FUN_1405e53e0(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    case 'SCLA': {
      unsigned uiID = 0;
      FUN_1401317f0(apFile, &uiID, 4);
      void *storage = FUN_1400030d0(sizeof(BGSRefCollectionAlias));
      BGSRefCollectionAlias *alias =
          storage ? FUN_1402abc80(static_cast<BGSRefCollectionAlias *>(storage),
                                  this, uiID)
                  : 0;
      FUN_1405e5440(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    case 'SLLA': {
      unsigned uiID = 0;
      FUN_1401317f0(apFile, &uiID, 4);
      void *storage = FUN_1400030d0(sizeof(BGSLocAlias));
      BGSLocAlias *alias = storage ? new (storage) BGSLocAlias(this, uiID) : 0;
      FUN_1405e5380(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    }
    if (!FUN_140131730(apFile))
      break;
  }
  if (persistent)
    data.flags |= 0x8000;
  else
    data.flags &= 0x7fff;
  return true;
}
}   // namespace f4m_1405d4b60
