// src/f4staging/f4blk_1407e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1407ee5b0
namespace f4m_1407ee5b0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end mark of the manager's map (0xDEADBEEF).  src: reasoned
extern uint32_t DAT_14374ac2c;

class BGSStoryManager;
// The one instance.  src: reasoned
extern BGSStoryManager* DAT_1458d32f8;
// Sets the one instance when it is built.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { DAT_1458d32f8 = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
};

// Finds the quests a story event starts.  src: PC_PDB_2019 (class name)
class BGSStoryManagerQuestFinder {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManagerQuestFinder();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    char unk00[0xc0];
};

class BGSStoryManagerBranchNode;
class BSLog;

// Runs the story manager's events.  src: PC_PDB_2019 (class name, field names)
class BGSStoryManager : public BSTSingletonSDM<BGSStoryManager> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManager();
    virtual ~BGSStoryManager();
    BGSStoryManagerBranchNode* pRoot;
    BSTHashMap<&DAT_14374ac2c> EventBranchMap;
    BGSStoryManagerQuestFinder* pVisitor;
    unsigned int iNextQueryID;
    BSLog* pLog;
};

BGSStoryManager::BGSStoryManager() : pRoot(0), pVisitor(0), iNextQueryID(1), pLog(0)
{
    MemoryContextScope context(0x6c);
    pVisitor = new BGSStoryManagerQuestFinder();
}
}   // namespace f4m_1407ee5b0

// @f4 0x1407eebe0
namespace f4m_1407eebe0 {
class BGSStoryEvent { public: unsigned eventID, eventIndex; };
class BGSStoryEventManager;
class BGSRegisteredStoryEvent;
class BGSStoryManagerNodeBase;
class BGSStoryManagerTreeForm;
class BGSStoryManagerTreeForm {
public:
  virtual void FormMethod00();
  virtual void FormMethod01();
  virtual void FormMethod02();
  virtual void FormMethod03();
  virtual void FormMethod04();
  virtual void FormMethod05();
  virtual void FormMethod06();
  virtual void FormMethod07();
  virtual void FormMethod08();
  virtual void FormMethod09();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual const char *GetFormEditorID() const;
};
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
  char formData[0x20];
  BGSStoryManagerNodeBase *pParent;
};
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern bool DAT_14374abd0;
extern int DAT_14374abe8;
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
class BSLog {
  char logStorage[0x58];
public:
  static void *operator new(size_t size) {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
  }
  BSLog(const char *, const char *, bool, unsigned, unsigned);
  bool WriteEntry(const char *, bool);
};
extern BGSStoryEventManager &FUN_14038ad70();
extern const BGSRegisteredStoryEvent *FUN_1407ed250(const BGSStoryEventManager *, unsigned);
extern void FUN_1407ed570(BGSStoryEventManager *, char *, unsigned, const BGSStoryEvent &);
extern const char *FUN_1407ecf50(const BGSRegisteredStoryEvent *);
extern int FormatTextBuffer(char *, size_t, const char *, ...);

class BGSStoryManager {
  char managerState[0x58];
  BSLog *pLog;
public:
  enum LOG_ENTRY_TYPE {
    StartEvent, TimedOutEvent, FinishedEvent, NodePassed, NodeFailed,
    MaxQuests, AlreadyRunning, WaitingForReset, RunOnce, AlreadyRunUnderNode,
    ResetNode, QuestPassed, QuestFailed, UnfilledAliases, TimedOutAliases
  };
  void AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm,
                   BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset);
};

// src: PC_PDB_2019 0x1407eebe0
void BGSStoryManager::AddLogEntry(LOG_ENTRY_TYPE aeType, const BGSStoryEvent *apEvent, BGSStoryManagerTreeForm *apForm,
                                  BGSStoryManagerNodeBase *apParentForm, bool abConsumedEvent, float afTimePassed, float afTimeUntilReset) {
  if (!DAT_14374abd0 || !apEvent || (DAT_14374abe8 != -1 && static_cast<unsigned>(DAT_14374abe8) != apEvent->eventIndex))
    return;
  char cbuf[1024];
  cbuf[0] = 0;
  char cparentDashes[260];
  unsigned depth = 0;
  for (BGSStoryManagerNodeBase *parent = apParentForm; parent; parent = parent->pParent)
    ++depth;
  for (unsigned i = 0; i < depth; ++i)
    cparentDashes[i] = '-';
  cparentDashes[depth] = 0;
  switch (aeType) {
  case StartEvent: {
    char peventbuf[1024];
    unsigned eventIndex = apEvent->eventIndex;
    const BGSRegisteredStoryEvent *eventData = FUN_1407ed250(&FUN_14038ad70(), eventIndex);
    FUN_1407ed570(&FUN_14038ad70(), peventbuf, sizeof(peventbuf), *apEvent);
    unsigned eventID = apEvent->eventID;
    FormatTextBuffer(cbuf, sizeof(cbuf), "Started processing event %08X: %s - %s\r\n", eventID, FUN_1407ecf50(eventData), peventbuf);
    break;
  }
  case TimedOutEvent: {
    char peventbuf[1024];
    FUN_1407ed570(&FUN_14038ad70(), peventbuf, sizeof(peventbuf), *apEvent);
    FormatTextBuffer(cbuf, sizeof(cbuf), "Timed out processing event\r\n");
    break;
  }
  case FinishedEvent: {
    char peventbuf[1024];
    FUN_1407ed570(&FUN_14038ad70(), peventbuf, sizeof(peventbuf), *apEvent);
    FormatTextBuffer(cbuf, sizeof(cbuf), "Finished process event.\r\n");
    break;
  }
  case NodePassed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' passed\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case NodeFailed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' failed conditions\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case AlreadyRunning: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' is already running\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID());
    break;
  }
  case WaitingForReset: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' waiting for reset (%4.2f/%4.2f hours)\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID(), afTimePassed * 24.0f, afTimeUntilReset * 24.0f);
    break;
  }
  case RunOnce: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' has already been run and cannot be run again.\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID());
    break;
  }
  case AlreadyRunUnderNode: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' under Node '%s' has already been run and cannot be run again because it is under a do all before repeating node.\r\n", cparentDashes, apForm->GetFormEditorID(), apParentForm->GetFormEditorID());
    break;
  }
  case ResetNode: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' is flagged as do all before repeating and is resetting after failing to pick a quest.\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case MaxQuests: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' has reached its maximum number of running quests\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case QuestPassed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' passed %s\r\n", cparentDashes, apForm->GetFormEditorID(), abConsumedEvent ? "(ate event)" : "(shared event)");
    break;
  }
  case QuestFailed: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' failed conditions\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case UnfilledAliases: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' failed to fill aliases\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  case TimedOutAliases: {
    FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' timed out filling aliases\r\n", cparentDashes, apForm->GetFormEditorID());
    break;
  }
  }
  if (strlen(cbuf)) {
    if (!pLog)
      pLog = new BSLog("StoryManager", "Logs/StoryManager", true, 4, 2048);
    pLog->WriteEntry(cbuf, false);
  }
}
}   // namespace f4m_1407eebe0
