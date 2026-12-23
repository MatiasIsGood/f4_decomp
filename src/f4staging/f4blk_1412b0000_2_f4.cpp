// src/f4staging/f4blk_1412b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"

// @f4 0x1412b2340
namespace f4m_1412b2340 {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class SleepWaitMenu : public IMenu {
public:
    // SleepWaitMenu::SleepWaitMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    SleepWaitMenu* FUN_1412b0ba0(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pSleepWaitMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a SleepWaitMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<SleepWaitMenu, &g_pSleepWaitMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = DAT_146577eb0->Alloc(0x108);  // sizeof(SleepWaitMenu)
    if (memory) {
        return static_cast<SleepWaitMenu*>(memory)->FUN_1412b0ba0(message);
    }
    return 0;
}
}   // namespace f4m_1412b2340

// @f4 0x1412b2f70
namespace f4m_1412b2f70 {

extern BSReadWriteLock DAT_145adc4b8;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > SpeakerHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

extern SpeakerHandle DAT_1438cce04;   // the null handle
extern SpeakerHandle DAT_145aa4390;   // the player's handle

static SpeakerHandle GetHandle(TESObjectREFR* speaker)
{
    if (speaker && !(speaker->BSHandleRefObject::GetRefCount() & 0x3ff))
        return DAT_1438cce04;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(speaker);
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS&);
    ~BSFixedStringCS();
    const char* QString() const;
    BSStringPool::Entry* pData;
};

namespace BSStringUtilities { bool IsWhitespaceString(const char*); }

class TESQuest;
class TESTopic;
class TESGlobal;
// src: PC_PDB_2019 0x1412b2f70. Only the prefix through bSaidOnce is used.
class TESTopicInfo : public TESForm {
public:
    TESTopic* pParentTopic;       // 0x20
    TESGlobal* pResetGlobal;       // 0x28
    TESTopicInfo* pDataInfo;  // 0x30
    void* objConditions;      // 0x38
    unsigned short iInfoIndex;          // 0x40
    unsigned char ucSubtitlePriority;   // 0x42
    bool bSaidOnce;                     // 0x43
};

namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

template<class T> class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : pEntry(p) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& other) const { return pEntry != other.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T* pEntry;
};

struct SubtitleInfo {
    SpeakerHandle hSpeaker; // name inferred
    BSFixedStringCS text; // name inferred
    TESTopicInfo* pTopicInfo; // name inferred
    int priority; // name inferred
    float distanceSquared; // name inferred
};

typedef BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitleStorage;
unsigned int FUN_1412b4650(SubtitleStorage*, const SubtitleInfo&); // Add
void FUN_1412b4820(SubtitleStorage*, unsigned int, unsigned int); // Remove

// Inline traversal for the subtitle array. Removal leaves the next element at the same index.
class SubtitleList : public SubtitleStorage {
    typedef SubtitleInfo T;
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() const {
        if (size == 0)
            return iterator(0);
        return iterator(GetData());
    }
    iterator end() const {
        if (size == 0)
            return iterator(0);
        return iterator(GetData() + size);
    }
    void Add(const T& entry) { FUN_1412b4650(this, entry); }
    iterator RemoveAt(iterator pos) {
        unsigned int index = static_cast<unsigned int>(pos.pEntry - GetData());
        FUN_1412b4820(this, index, 1);
        if (!size)
            return iterator(0);
        return iterator(GetData() + index);
    }
    iterator RemoveFast(iterator pos);

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (it != end() && result == BSContainer::Continue) {
            bool bshouldDelete = false;
            result = aFunctor(*it.pEntry, bshouldDelete);
            if (bshouldDelete) {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            } else {
                ++it;
            }
        }
    }
};

class BGSScene : public TESForm {
public:
    const BSTArray<unsigned int, BSTArrayHeapAllocator>& GetActors() const;
    TESQuest* ParentQuest() const
    {
        return *reinterpret_cast<TESQuest* const*>(reinterpret_cast<const char*>(this) + 0xA8);
    }
};

class PlayerCharacter
{
public:
    BGSScene* GetCurrentScene() const
    {
        typedef BGSScene* (*GetScene)(const PlayerCharacter*);
        GetScene const* table = *reinterpret_cast<GetScene const* const*>(this);
        return table[92](this);
    }
};

extern PlayerCharacter* DAT_145aa4388;

class MenuTopicManager {
public:
    const SpeakerHandle& CurrentSpeaker() const
    {
        return *reinterpret_cast<const SpeakerHandle*>(reinterpret_cast<const char*>(this) + 0x14);
    }
    bool InDialogue() const
    {
        return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x4C);
    }
};
extern MenuTopicManager* DAT_1458ceb30;   // MenuTopicManager::pinstanceS

extern float DAT_142c48d68;    // initial comparison distance
extern Setting DAT_143809e20;   // a bool setting, name not known
extern Setting DAT_143809e38;   // a bool setting, name not known

// Removes the entries of priority 0 or less.  src: reasoned from the inlined predicate
class RemoveLowPriority {
public:
    BSContainer::ForEachResult operator()(SubtitleInfo& arInfo, bool& abShouldDelete) const;
};

inline BSContainer::ForEachResult RemoveLowPriority::operator()(SubtitleInfo& arInfo, bool& abShouldDelete) const
{
    abShouldDelete = arInfo.priority <= 0;
    return BSContainer::Continue;
}

class SceneSpeakerTest {
public:
    // By-reference captures passed into the array traversal.
    bool& shouldShow;
    TESQuest*& pquest;
    SpeakerHandle& hspeaker;
};
// BSTArray<unsigned int, BSTArrayHeapAllocator>::ForEach for the lambda above
BSContainer::ForEachResult FUN_1412b4380(const BSTArray<unsigned int, BSTArrayHeapAllocator>* apArray, const SceneSpeakerTest& arFunctor);

class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void ShowSubtitle(TESObjectREFR* apSpeaker, const BSFixedStringCS& arSubtitleText, TESTopicInfo* apTopicInfo, bool aSpokenToPlayer);
protected:
    SubtitleList SubtitlePriorityArray;
    SpeakerHandle hCurrentSpeaker;
};

// src: PC_PDB_2019 0x1412b2f70
void SubtitleManager::ShowSubtitle(TESObjectREFR* apSpeaker, const BSFixedStringCS& arSubtitleText, TESTopicInfo* apTopicInfo, bool aSpokenToPlayer)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x42), false, 0, 0);
    if (!apSpeaker || BSStringUtilities::IsWhitespaceString(arSubtitleText.QString()))
        return;

    // Dialogue and ambient subtitles have separate settings.
    bool shouldShow = true;
    {
        SpeakerHandle hspeaker = GetHandle(apSpeaker);
        if (DAT_1458ceb30->InDialogue()) {
            shouldShow = false;
            if (!DAT_143809e38.uValue.b)
                return;
            if (DAT_145aa4390.iBits == hspeaker.iBits) {
                shouldShow = true;
            } else if (DAT_145aa4388->GetCurrentScene()) {
                TESQuest* pquest = DAT_145aa4388->GetCurrentScene()->ParentQuest();
                SceneSpeakerTest kFunctor = { shouldShow, pquest, hspeaker };
                FUN_1412b4380(&DAT_145aa4388->GetCurrentScene()->GetActors(), kFunctor);
            } else {
                shouldShow = DAT_1458ceb30->CurrentSpeaker().iBits == hspeaker.iBits;
            }
        } else {
            shouldShow = DAT_143809e20.uValue.b;
        }
    }
    if (!shouldShow)
        return;

    // Only explicit priorities at either end override the spoken-to-player default.
    int priority = aSpokenToPlayer ? 2 : 1;
    if (apTopicInfo) {
        int topicPriority = apTopicInfo->ucSubtitlePriority;
        if (topicPriority == 0 || topicPriority == 3)
            priority = topicPriority;
    }

    DAT_145adc4b8.LockForWrite();
    {
        SubtitleInfo newInfo = {
            SpeakerHandle(GetHandle(apSpeaker)), arSubtitleText, apTopicInfo, priority, DAT_142c48d68 };
        if (priority > 0) {
            RemoveLowPriority kRemoveTest;
            SubtitlePriorityArray.ConditionalRemove(kRemoveTest, false);
        }
        SubtitlePriorityArray.Add(newInfo);
    }
    DAT_145adc4b8.UnlockWrite();
}
}   // namespace f4m_1412b2f70
