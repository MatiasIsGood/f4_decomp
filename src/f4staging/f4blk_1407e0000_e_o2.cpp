// src/f4staging/f4blk_1407e0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1407ee020
namespace f4m_1407ee020 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
void FUN_141b111f0(uint64_t);

void FUN_1407ee020(int64_t *argument1,char argument2)

{
  int64_t value1;
  int64_t *destination2;
  uint64_t value3;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      destination2 = (int64_t *)(*argument1 + 0x10);
      value3 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *destination2;
        if (value1 != 0) {
          if (DAT_1438cce00 != 2) {
            FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
          }
          FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
          *destination2 = 0;
        }
        destination2 = destination2 + 5;
        value3 = value3 - 1;
      } while (value3 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b111f0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_1407ee020

// @f4 0x1407ee0d0
namespace f4m_1407ee0d0 {
struct BGSStoryEvent;  // BGSStoryEvent

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1407ee0d0

// @f4 0x1407ee100
namespace f4m_1407ee100 {
// BGSStoryEvent (56 bytes)
struct BGSStoryEvent {
    // BGSStoryEvent::BGSStoryEvent  // src: modding community (Buffout 4 PDB)
    void FUN_1407ec4e0();

    uint8_t bytes[56];
};

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BGSStoryEventArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BGSStoryEvent* item = &static_cast<BGSStoryEvent*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_1407ec4e0();
        }
        ++item;
    }
}
}   // namespace f4m_1407ee100

// @f4 0x1407ee150
namespace f4m_1407ee150 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void FUN_141b0f2e0(MemoryManager*, void*, bool);

template<class Char, int Max> class DynamicMemoryManagementPol {};
template<class Char, int Max, template<class, int> class Policy>
class BSStringT : private Policy<Char, Max> {
    Char* pString;
    unsigned short sLen, sMaxLen;
public:
    ~BSStringT() {
        Char* buffer = pString;
        if (buffer) {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
            pString = 0;
        }
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
class BGSStoryEventMember;
class BGSRegisteredStoryEvent {
    unsigned uiUniqueID;
    BSTArray<BGSStoryEventMember, BSTArrayHeapAllocator>* pMemberArray;
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;
    bool bImmediate;
};

template<>
// src: PC_PDB_2019 0x1407ee150
void BSTArray<BGSRegisteredStoryEvent, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BGSRegisteredStoryEvent* items = static_cast<BGSRegisteredStoryEvent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        items[i].~BGSRegisteredStoryEvent();
}
}   // namespace f4m_1407ee150

// @f4 0x1407ee200
namespace f4m_1407ee200 {
struct BGSStoryEvent;  // BGSStoryEvent
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSStoryEvent, BSTArrayHeapAllocator>
struct BGSStoryEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void FUN_1407ee100(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BGSStoryEventArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 56  /* sizeof(BGSStoryEvent) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 56  /* sizeof(BGSStoryEvent) */);
        }
        if (result) {
            FUN_1407ee100(size, newSize - size);
        }
    } else if (newSize >= size) {
        FUN_1407ee100(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1407ee200

// @f4 0x1407ee2a0
namespace f4m_1407ee2a0 {
struct SourceBuffer;

// A handle to an attached source, initialised empty.
struct SourceAttachment
{
    void* data;
    int32_t state;

    SourceAttachment() : data(0), state(0) {}
};

void FUN_140044040(SourceAttachment* attachment, SourceBuffer* source, int32_t flags);

// A tagged entry holding an id, a signed 16-bit code read from two bytes, and an attached source.
struct CodedEntry
{
    int32_t id;
    int32_t code;
    SourceAttachment attachment;

    CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
    CodedEntry* FUN_1407ee2a0(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
};

CodedEntry::CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes)
    : id(entryId)
{
    code = (codeBytes[1] << 8) + codeBytes[0];
    FUN_140044040(&attachment, source, 0);
}

CodedEntry* CodedEntry::FUN_1407ee2a0(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes)
{
    this->CodedEntry::CodedEntry(entryId, source, codeBytes);
    return this;
}
}   // namespace f4m_1407ee2a0

// @f4 0x1407ee2f0
namespace f4m_1407ee2f0 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: the name at 0x8, or "".
struct FUN_1407ee2f0_Object
{
    const char* FUN_1407ee2f0() const;

    uint8_t     unk00[0x8];
    const char* name; // 0x8
};

const char* FUN_1407ee2f0_Object::FUN_1407ee2f0() const
{
    return name ? name : DAT_142c4bb83;
}
}   // namespace f4m_1407ee2f0

// @f4 0x1407ee310
namespace f4m_1407ee310 {
struct Object;

struct Object
{
	signed char u0;
	signed char u1;
};



unsigned int FUN_1407ee310(Object* apThis)
{

	return (apThis->u1 << 8) + apThis->u0;
}
}   // namespace f4m_1407ee310

// @f4 0x1407ee320
namespace f4m_1407ee320 {
extern void* DAT_14374aba0[];

void* FUN_1407ee320(int32_t index)
{
    return DAT_14374aba0[index];
}
}   // namespace f4m_1407ee320

// @f4 0x1407ee340
namespace f4m_1407ee340 {
class TESForm;
class BGSKeyword;
class BGSListForm { public: int GetItemIndex(const TESForm*) const; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); virtual bool HasKeyword(const BGSKeyword*,unsigned) const=0; };
class BGSKeywordForm { public: virtual ~BGSKeywordForm(); IKeywordFormBase* Keywords() { return reinterpret_cast<IKeywordFormBase*>(reinterpret_cast<char*>(this)+8); } static BGSKeywordForm* GetFormAsKeywordForm(TESForm*); };
class BGSStoryEvent { public: unsigned uiID, uiIndex; unsigned QValue(unsigned) const; };
extern TESForm* FUN_1407ec730(const BGSStoryEvent*,unsigned);
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> { public: unsigned GetEventMemberIndex(unsigned,unsigned) const; };
class BGSStoryEventScriptFunctions { public: enum FUNCTION { IsID, IsInList, GetValue, HasKeyword, Count }; static unsigned GetEventData(const BGSStoryEvent*, FUNCTION, unsigned, void*); };
// src: PC_PDB_2019 0x1407ee340
unsigned BGSStoryEventScriptFunctions::GetEventData(const BGSStoryEvent* event,FUNCTION function,unsigned memberID,void* data) {
    if (!event || function>=Count) return 0;
    unsigned eventIndex=event->uiIndex;
    unsigned result=0;
    unsigned index=BGSStoryEventManager::QInstance().GetEventMemberIndex(eventIndex,memberID);
    if (index!=~0u) {
        switch (function) {
        case IsID: if (FUN_1407ec730(event,index)==data) result=1; break;
        case IsInList: {
            TESForm* form=FUN_1407ec730(event,index);
            if (data && static_cast<BGSListForm*>(data)->GetItemIndex(form)>=0) result=1;
            break;
        }
        case GetValue: result=event->QValue(index); break;
        case HasKeyword: {
            BGSKeywordForm* form=BGSKeywordForm::GetFormAsKeywordForm(FUN_1407ec730(event,index));
            if (form && form->Keywords()->HasKeyword(static_cast<BGSKeyword*>(data),0)) result=1;
            break;
        }
        }
    }
    return result;
}
}   // namespace f4m_1407ee340

// @f4 0x1407ee510
namespace f4m_1407ee510 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407ee510(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407ee510

// @f4 0x1407ee560
namespace f4m_1407ee560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407ee560(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407ee560

// @f4 0x1407ee6b0
namespace f4m_1407ee6b0 {
struct Object;
class Type1_48;

struct Member20_Object
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20_Object k20;
	Type1_48* p48;
	char pad50[0x8];
	unsigned __int64 u58;
};

class Type1_48
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern unsigned __int64 DAT_1458d32f8;
extern void* DAT_142d03840[];
void FUN_141cf38f0(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_1407f0290(void*);

void FUN_1407ee6b0(Object* apThis)
{
	unsigned __int64 v0 = apThis->u58;
	apThis->pVtable = DAT_142d03840;
	if (v0)
	{
	FUN_141cf38f0(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	}
	Type1_48* v1 = apThis->p48;
	if (v1)
	{
	v1->V0(1);
	}
	FUN_1407f0290(&apThis->k20);
	DAT_1458d32f8 = 0;
}
}   // namespace f4m_1407ee6b0

// @f4 0x1407ee740
namespace f4m_1407ee740 {
class TESObjectREFR;
class TESForm {
public:
  virtual ~TESForm();
  virtual void Unk_01();
  virtual void Unk_02();
  virtual void Unk_03();
  virtual void Unk_04();
  virtual void Unk_05();
  virtual void Unk_06();
  virtual void Unk_07();
  virtual void Unk_08();
  virtual void Unk_09();
  virtual void Unk_0A();
  virtual void Unk_0B();
  virtual void Unk_0C();
  virtual void Unk_0D();
  virtual void Unk_0E();
  virtual void Unk_0F();
  virtual void Unk_10();
  virtual void Unk_11();
  virtual void Unk_12();
  virtual void Unk_13();
  virtual void Unk_14();
  virtual void Unk_15();
  virtual void Unk_16();
  virtual void Unk_17();
  virtual void Unk_18();
  virtual void Unk_19();
  virtual void Unk_1A();
  virtual void Unk_1B();
  virtual void Unk_1C();
  virtual void Unk_1D();
  virtual void Unk_1E();
  virtual void Unk_1F();
  virtual void Unk_20();
  virtual void Unk_21();
  virtual void Unk_22();
  virtual void Unk_23();
  virtual void Unk_24();
  virtual void Unk_25();
  virtual void Unk_26();
  virtual void Unk_27();
  virtual void Unk_28();
  virtual void Unk_29();
  virtual void Unk_2A();
  virtual void Unk_2B();
  virtual void Unk_2C();
  virtual void Unk_2D();
  virtual void Unk_2E();
  virtual void Unk_2F();
  virtual void Unk_30();
  virtual void Unk_31();
  virtual void Unk_32();
  virtual void Unk_33();
  virtual void Unk_34();
  virtual void Unk_35();
  virtual void Unk_36();
  virtual void Unk_37();
  virtual void Unk_38();
  virtual void Unk_39();
  virtual const char *GetFormEditorID() const;
  virtual void Unk_3B();
  virtual void Unk_3C();
  virtual void Unk_3D();
  virtual void Unk_3E();
  virtual void Unk_3F();
  virtual void Unk_40();
  virtual void Unk_41();
  virtual void Unk_42();
  virtual void Unk_43();
  virtual void Unk_44();
  virtual void Unk_45();
  virtual void Unk_46();
  virtual void Unk_47();
  virtual void Unk_48();
  virtual void Unk_49();
  void *SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

class BGSStoryEvent;
class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;
class PeriodicUpdateTimer;
class BGSStoryManagerNodeBase;
class BGSStoryManagerTreeForm;

class Actor;
class BGSPackageDataList;
namespace BGSMod {
namespace Template {
class Item;
}
} // namespace BGSMod
struct ConditionCheckParams {
  TESObjectREFR *pActionRef;
  TESObjectREFR *pTargetRef;
  const TESQuest *pScopeQuest;
  const BGSStoryEvent *pScopeEvent;
  Actor *pScopeActor;
  const BGSPackageDataList *pRunningPackageData;
  BGSMod::Template::Item *pObjectTemplateItem;
  const TESForm *pExtraForms[5];
  unsigned uiExtraFormCount;
  bool bOutDispFailure;
  ConditionCheckParams(TESObjectREFR *a, TESObjectREFR *b, const TESForm *c);
};

class TESCondition {
public:
  bool IsTrue(ConditionCheckParams &aParamData) const;
  void *pHead;
};

template <class T> class BSTArray {
public:
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  T &operator[](unsigned i) { return ((T *)allocator.data)[i]; }
};

class BGSStoryManagerTreeVisitor {
public:
  enum VisitControl { kStop = 0, kTimedOut = 1, kContinue = 2 };
  virtual ~BGSStoryManagerTreeVisitor();
  virtual VisitControl VisitBranchNode(BGSStoryManagerBranchNode &aNode) = 0;
  virtual VisitControl VisitQuestNode(BGSStoryManagerQuestNode &aNode,
                                      bool abCanReset) = 0;
  virtual VisitControl VisitQuest(TESQuest &aQuest) = 0;
  virtual void Revert() = 0;
  PeriodicUpdateTimer *timer;
  int currentCursorDepth;
  BGSStoryManagerQuestNode *lastQuestParent;
  BSTArray<BGSStoryManagerTreeForm *> cursorAncestry;
  unsigned queryID;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
  virtual unsigned QChildCount() const;
  virtual BGSStoryManagerTreeForm *GetChild(unsigned aIndex) const;
  virtual TESCondition *QConditions() = 0;
  virtual BGSStoryManagerTreeVisitor::VisitControl
  AcceptVisitor(BGSStoryManagerTreeVisitor &aVisitor) = 0;
  unsigned lastVisitorID;
};

class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
  virtual unsigned GetQuestsStarted() const = 0;
  BGSStoryManagerBranchNode *parent;
  BGSStoryManagerNodeBase *prevSibling;
  unsigned maxQuests;
  unsigned flags;
  TESCondition conditions;
};

class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
  BSTArray<BGSStoryManagerNodeBase *> children;
};

class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode {};
template <class T> class BSScrapArray;
class BGSStoryManagerQuestFinder : public BGSStoryManagerTreeVisitor {
public:
  unsigned uiEventID;
  const BGSStoryEvent *pEvent;
  BSScrapArray<TESQuest *> *pFoundQuestA;
  bool bSharedEvent, bStillLooking;
};
class BGSStoryEvent {
public:
  unsigned uiID, uiIndex;
};
class BGSRegisteredStoryEvent {
public:
  const char *QName() const;
};
class BGSStoryEventManager {
public:
  const BGSRegisteredStoryEvent *GetEventData(unsigned) const;
  void BuildDisplayStringForEvent(char *, unsigned, const BGSStoryEvent &);
};
extern BGSStoryEventManager &FUN_14038ad70();
extern TESObjectREFR *DAT_145aa4388;
extern bool DAT_14374abd0;
extern unsigned DAT_14374abe8;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
extern int FormatTextBuffer(char *, size_t, const char *, ...);
class BSLog {
public:
  BSLog(const char *, const char *, bool, unsigned, unsigned) throw();
  bool WriteEntry(const char *, bool);
  void *sLogName, *sLogPath;
  bool bAddTimestamps;
  unsigned uiLogsToKeep;
  BSSpinLock kBufferLock;
  char *pBuffer;
  const unsigned uiBufferSizeC;
  char *pWritePos, *pReadPos;
  bool bFolderExists, bFileOpen;
  unsigned char kLog[16];
  static __forceinline void *operator new(size_t n) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(DAT_1438cc980, n, 0, false);
  }
};
class BGSStoryManager {
public:
  void *managerBase[2];
  BGSStoryManagerBranchNode *pRoot;
  unsigned char EventBranchMap[48];
  BGSStoryManagerQuestFinder *pVisitor;
  unsigned iNextQueryID;
  BSLog *pLog;
  BGSStoryManagerEventNode *
  GetNodeForEvent(const BGSRegisteredStoryEvent *) const;
  void GetQuestsForEvent(const BGSStoryEvent *, PeriodicUpdateTimer *, bool &,
                         bool &, bool &, BSScrapArray<TESQuest *> &);
  enum LOG_ENTRY_TYPE {
    Started,
    TimedOut,
    Finished,
    NodePassed,
    NodeFailed,
    NodeLimit,
    QuestRunning,
    WaitingForReset,
    QuestRunOnce,
    WaitingForSiblings,
    NodeReset,
    QuestPassed,
    ConditionsFailed,
    AliasesFailed,
    AliasesTimedOut
  };
  __forceinline void AddLogEntry(LOG_ENTRY_TYPE entry,
                                 const BGSStoryEvent *event,
                                 BGSStoryManagerTreeForm *form = 0,
                                 BGSStoryManagerNodeBase *parent = 0,
                                 bool consumed = false, float timePassed = 0.0f,
                                 float untilReset = 0.0f) {
    if (!DAT_14374abd0 || !event ||
        (DAT_14374abe8 != ~0u && DAT_14374abe8 != event->uiIndex))
      return;
    char cbuf[1024], cparentDashes[260], peventbuf[1024];
    cbuf[0] = 0;
    unsigned depth = 0;
    for (const BGSStoryManagerNodeBase *ancestor = parent; ancestor;
         ancestor = ancestor->parent)
      ++depth;
    memset(cparentDashes, '-', depth);
    cparentDashes[depth] = 0;
    switch (entry) {
    case NodePassed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' passed\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case NodeFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sNode '%s' failed conditions\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case NodeLimit:
      FormatTextBuffer(
          cbuf, sizeof(cbuf),
          "%sNode '%s' has reached its maximum number of running quests\r\n",
          cparentDashes, form->GetFormEditorID());
      break;
    case QuestRunning:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' is already running\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID());
      break;
    case WaitingForReset:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' waiting for reset "
                       "(%4.2f/%4.2f hours)\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID(), timePassed * 24.0f,
                       untilReset * 24.0f);
      break;
    case QuestRunOnce:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' under Node '%s' has already been run and "
                       "cannot be run again.\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       parent->GetFormEditorID());
      break;
    case WaitingForSiblings:
      FormatTextBuffer(
          cbuf, sizeof(cbuf),
          "%sQuest '%s' under Node '%s' has already been run and cannot be run "
          "again because it is under a do all before repeating node.\r\n",
          cparentDashes, form->GetFormEditorID(), parent->GetFormEditorID());
      break;
    case NodeReset:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sNode '%s' is flagged as do all before repeating and "
                       "is resetting after failing to pick a quest.\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case QuestPassed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' passed %s\r\n",
                       cparentDashes, form->GetFormEditorID(),
                       consumed ? "(ate event)" : "(shared event)");
      break;
    case ConditionsFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf), "%sQuest '%s' failed conditions\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case AliasesFailed:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' failed to fill aliases\r\n", cparentDashes,
                       form->GetFormEditorID());
      break;
    case AliasesTimedOut:
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "%sQuest '%s' timed out filling aliases\r\n",
                       cparentDashes, form->GetFormEditorID());
      break;
    case Started: {
      const unsigned eventIndex = event->uiIndex;
      const BGSRegisteredStoryEvent *record =
          FUN_14038ad70().GetEventData(eventIndex);
      FUN_14038ad70().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      const unsigned eventID = event->uiID;
      FormatTextBuffer(cbuf, sizeof(cbuf),
                       "Started processing event %08X: %s - %s\r\n", eventID,
                       record->QName(), peventbuf);
      break;
    }
    case TimedOut:
      FUN_14038ad70().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      FormatTextBuffer(cbuf, sizeof(cbuf), "Timed out processing event\r\n");
      break;
    case Finished:
      FUN_14038ad70().BuildDisplayStringForEvent(peventbuf, sizeof(peventbuf),
                                                 *event);
      FormatTextBuffer(cbuf, sizeof(cbuf), "Finished process event.\r\n");
      break;
    }
    if (strlen(cbuf)) {
      if (!pLog)
        pLog = new BSLog("StoryManager", "Logs/StoryManager", true, 4, 2048);
      pLog->WriteEntry(cbuf, false);
    }
  }
};
// src: PC_PDB_2019 0x1407ee740
void BGSStoryManager::GetQuestsForEvent(const BGSStoryEvent *apEvent,
                                        PeriodicUpdateTimer *apTimer,
                                        bool &arbTimedOut, bool &arbSharedEvent,
                                        bool &arbStillLooking,
                                        BSScrapArray<TESQuest *> &aOutArray) {
  arbTimedOut = false;
  ConditionCheckParams paramdata(DAT_145aa4388, DAT_145aa4388, 0);
  paramdata.pScopeEvent = apEvent;
  if (apEvent && pRoot->QConditions()->IsTrue(paramdata)) {
    const unsigned eventIndex = apEvent->uiIndex;
    BGSStoryManagerEventNode *node =
        GetNodeForEvent(FUN_14038ad70().GetEventData(eventIndex));
    if (node) {
      if (pVisitor->pEvent && apEvent->uiID == pVisitor->uiEventID) {
        if (pVisitor->pEvent != apEvent)
          pVisitor->pEvent = apEvent;
      } else {
        pVisitor->Revert();
        pVisitor->pEvent = apEvent;
        pVisitor->uiEventID = apEvent->uiID;
        pVisitor->queryID = iNextQueryID;
        ++iNextQueryID;
        AddLogEntry(Started, apEvent);
      }
      pVisitor->bSharedEvent = false;
      pVisitor->bStillLooking = false;
      pVisitor->pFoundQuestA = &aOutArray;
      pVisitor->timer = apTimer;
      if (node->AcceptVisitor(*pVisitor) ==
          BGSStoryManagerTreeVisitor::kTimedOut) {
        arbTimedOut = true;
        AddLogEntry(TimedOut, apEvent);
      } else {
        pVisitor->pEvent = 0;
        AddLogEntry(Finished, apEvent);
      }
      arbSharedEvent = pVisitor->bSharedEvent;
      arbStillLooking = pVisitor->bStillLooking;
      pVisitor->pFoundQuestA = 0;
    }
  }
}
}   // namespace f4m_1407ee740

// @f4 0x1407eebb0
namespace f4m_1407eebb0 {
class DispatchInterface1407eebb0_10 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_1407eebb0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407eebb0_10*>(value1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x50) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x50) + 1);
    return callResult1;
}
}   // namespace f4m_1407eebb0
