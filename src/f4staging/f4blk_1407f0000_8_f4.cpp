// src/f4staging/f4blk_1407f0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1407f8ab0
namespace f4m_1407f8ab0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void *DAT_1458d0778;

extern void FUN_141b0f450(MemoryManager *instance, unsigned *fence);
extern void FUN_141b0f2e0(MemoryManager *self, void *mem, bool aligned);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_141b11250(BSTArrayHeapAllocator *self);
extern void FUN_140436ff0(void *apSink);
extern void FUN_140388050(void *table);

struct ArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct SArray : ArrayData {
    ~SArray() {
        this->Clear();
        FUN_141b10fc0(static_cast<BSTArrayBase *>(this));
        FUN_141b11250(static_cast<BSTArrayHeapAllocator *>(this));
    }
};

struct TupleArray : SArray<unsigned> {
    static void operator delete(void *mem) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, mem, false);
    }
};

struct WaitEntry { unsigned key; unsigned pad; TupleArray *value; WaitEntry *next; };

struct WaitBase {
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    WaitEntry *entries;
    ~WaitBase() { FUN_140388050(this); }
    __forceinline void Clear() {
        if (entries) {
            WaitEntry *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { if (entry->value) delete entry->value; entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
struct WaitTable {
    void *pad00;
    WaitBase table;
};

class TESQuest;
class BGSStoryEvent;

struct TESQuestStageItemDoneEvent;
template <class E> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};
typedef BSTEventSink<TESQuestStageItemDoneEvent> SinkBase;

template <class T> struct SingletonSDM {
    char pad;
    ~SingletonSDM() { DAT_1458d0778 = 0; }
};

class BGSStoryTeller : public SingletonSDM<BGSStoryTeller>, public SinkBase {
public:
    virtual ~BGSStoryTeller();
    SArray<BGSStoryEvent> ImmediateEventsA;
    SArray<BGSStoryEvent> StoryEventQueueA;
    SArray<TESQuest *> QueuedStartQuestsA;
    SArray<TESQuest *> RunningQuestsA;
    SArray<TESQuest *> QueuedStopQuestsA;
    SArray<TESQuest *> InfoClearQuestsA;
    SArray<TESQuest *> HelloTopicQuestsA;
    SArray<TESQuest *> GreetingTopicQuestsA;
    bool bStartUpQuestsInitted;
    WaitTable QuestStageWaitMap;
};

// src: PC_PDB_2019 0x1407f8ab0
BGSStoryTeller::~BGSStoryTeller() {
    WaitBase &t = QuestStageWaitMap.table;
    if (t.entries) {
        WaitEntry *entry = t.entries;
        unsigned n = t.capacity; if (n) do { --n; if (entry->next) { if (entry->value) delete entry->value; entry->next = 0; } ++entry; } while (n);
    } else {
        t.capacity = 0;
    }
    t.freeList = t.capacity;
    t.freeCount = t.capacity;
    FUN_140436ff0(static_cast<SinkBase *>(this));
}
}   // namespace f4m_1407f8ab0

// @f4 0x1407f8d40
namespace f4m_1407f8d40 {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arItem);
};

class BGSStoryEvent {
public:
    unsigned int uiID;
    unsigned int uiIndex;
    unsigned __int64 MemberArray[6];
};

// How the story manager registered an event type.
class BGSRegisteredStoryEvent {
public:
    unsigned char unknown0[0x20];
    bool bImmediate;   // 0x20: handled right away rather than queued
};

class BGSStoryEventManager {
public:
    const BGSRegisteredStoryEvent* GetEventData(unsigned int auiIndex) const;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSStoryTeller {
public:
    void AddStoryEvent(const BGSStoryEvent& aStoryEvent);

    unsigned char unknown0[0x10];
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> ImmediateEventsA;    // 0x10
    BSTArray<BGSStoryEvent, BSTArrayHeapAllocator> StoryEventQueueA;    // 0x28
};

// src: PC_PDB_2019 0x1407f8d40
// Queues a story event, or files it with the immediate events when its type is handled immediately; allocations go
// under memory context 108.
void BGSStoryTeller::AddStoryEvent(const BGSStoryEvent& aStoryEvent)
{
    MemoryContextScope kContext(108);
    const unsigned int uiIndex = aStoryEvent.uiIndex;
    const BGSRegisteredStoryEvent* pEventData = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventData(uiIndex);
    if (pEventData && pEventData->bImmediate)
        ImmediateEventsA.Add(aStoryEvent);
    else
        StoryEventQueueA.Add(aStoryEvent);
}
}   // namespace f4m_1407f8d40
