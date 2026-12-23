// src/f4staging/f4blk_140ff0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140ffa4a0
namespace f4m_140ffa4a0 {
namespace BSStringPool {
struct Entry;
}

// src: reasoned layout from the weighted clip constructor and event lookup
struct SubgraphIdentifier {
    uint64_t id;
};

namespace AnimationGraphData {
struct WeightedClipData {
    SubgraphIdentifier subgraph;
    BSFixedString clipName;
    BSFixedString bindingName;
    float playbackSpeed;
    float weight;
    float duration;
    float localTime;
    bool looping;
};
}

class ScrapHeap;

// src: PC_PDB_2019 allocator and arena names, reasoned page and cursor names
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : private Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

public:
    struct Iterator {
        explicit Iterator(T* endItem) : item(endItem), page(nullptr) {}

        Iterator(Page* currentPage, T* currentItem)
        {
            page = currentPage;
            item = currentPage ? currentItem : nullptr;
        }

        T* item;
        Page* page;

        const T& operator*() const { return *item; }
        bool operator!=(const Iterator& rhs) const { return item != rhs.item; }

        Iterator& operator++()
        {
            ++item;
            if (item >= page->items + PageSize) {
                page = page->next;
                if (page)
                    item = page->items;
            }
            return *this;
        }
    };

    BSTObjectArena()
        : head(nullptr), tailLink(&head), tail(nullptr), spare(nullptr),
          writeCursor(nullptr), readCursor(nullptr), size(0)
    {}

    ~BSTObjectArena();

    Iterator begin() const
    {
        return readCursor == writeCursor ? end() : Iterator(head, readCursor);
    }

    Iterator end() const
    {
        T* item = writeCursor;
        if (tail && item >= tail->items + PageSize && tail->next)
            item = tail->next->items;
        return Iterator(item);
    }

private:
    Page* head;
    Page** tailLink;
    Page* tail;
    Page* spare;
    T* writeCursor;
    T* readCursor;
    unsigned size;
};

typedef BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> AnimationArena;

// src: PC_PDB_2019 query declaration, reasoned reference count layout
class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();

    bool QueryAnimations(float time, AnimationArena& arena, int graphIndex) const;

    long refCount;
};

// src: PC_PDB_2019 smart pointer and reference-counting policy names
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* operator->() const { return ptr; }

private:
    T* ptr;
};

typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> AnimationGraphManagerPtr;

// src: RTTI base order, PC_PDB_2019 animation graph interface, reasoned virtual slot names
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& event);
    virtual void SetAnimationGraphManagerImpl(const AnimationGraphManagerPtr& manager);
    virtual bool CreateAnimationGraphManagerImpl(AnimationGraphManagerPtr& manager);
    virtual bool GetAnimationGraphManagerImpl(AnimationGraphManagerPtr& manager) const;

    bool GetAnimationGraphManager(AnimationGraphManagerPtr& manager) const
    {
        return GetAnimationGraphManagerImpl(manager);
    }
};

class TESFile;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    uint32_t refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder {};

class Actor : public TESObjectREFR {};

class ClipGeneratorData;
class BoundAnimationData;

// src: PC_PDB_2019 lookup declarations, reasoned clip data fields
class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        AnimationClipData() : generatorData(nullptr), boundData(nullptr) {}
        bool GetEventTime(const BSFixedString& event, float& eventTime) const;

    private:
        const ClipGeneratorData* generatorData;
        const BoundAnimationData* boundData;
    };

    bool GetClipInformation(const SubgraphIdentifier& subgraph, const BSFixedString& clipName,
                            AnimationClipData& clipData) const;
};

extern AnimationClipDataSingleton* DAT_1458d0770;
extern const float DAT_142c48d68;

class CombatAnimation {
public:
    static float CalculateEventTime(const Actor& arActor, const BSFixedString& arEvent);
};

// src: PC_PDB_2019 0x140ffa4a0
float CombatAnimation::CalculateEventTime(const Actor& arActor, const BSFixedString& arEvent)
{
    float eventTime = DAT_142c48d68;
    AnimationGraphManagerPtr spmanager;
    AnimationArena animationArena;

    if (arActor.GetAnimationGraphManager(spmanager) &&
        spmanager->QueryAnimations(0.0f, animationArena, -1)) {
        for (AnimationArena::Iterator it = animationArena.begin(), end = animationArena.end();
             it != end; ++it) {
            const AnimationGraphData::WeightedClipData& clip = *it;
            const AnimationClipDataSingleton* singleton = DAT_1458d0770;
            AnimationClipDataSingleton::AnimationClipData clipData;
            if (singleton->GetClipInformation(clip.subgraph, clip.clipName, clipData)) {
                float feventTime = 0.0f;
                if (clipData.GetEventTime(arEvent, feventTime) && feventTime > clip.localTime) {
                    float time = (feventTime - clip.localTime) / clip.playbackSpeed;
                    if (time <= eventTime)
                        eventTime = time;
                }
            }
        }
    }
    return eventTime;
}
}   // namespace f4m_140ffa4a0

// @f4 0x140ffa6b0
namespace f4m_140ffa6b0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESObjectREFR;
class BGSAction;
class TESIdleForm;
class ClipGeneratorData;
class BoundAnimationData;

// Who acts and what action they take.  src: PC_PDB_2019 ActionInput
class ActionInput {
public:
    virtual ~ActionInput();

    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    uint32_t ePriority;
    uint32_t ActionData;
};

// What an action produced.  src: PC_PDB_2019 ActionOutput
class ActionOutput {
public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int32_t iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    uint32_t uiSequenceIndex;
};

// src: PC_PDB_2019 BGSActionData
class BGSActionData : public ActionInput, public ActionOutput {
public:
    uint32_t uiFlags;
};

// src: PC_PDB_2019 TESActionData
class TESActionData : public BGSActionData {
};

namespace AnimationSystemUtils {

// One animation clip an event plays.  src: PC_PDB_2019 AnimationSystemUtils::UtilsClipData
struct UtilsClipData {
    UtilsClipData();
    ~UtilsClipData();

    // src: PC_PDB_2019 0x1407ff850 (AnimationSystemUtils::UtilsClipData::operator=, folded with the copy constructor)
    UtilsClipData& FUN_1407ff850(const UtilsClipData& arCopy);

    const ClipGeneratorData* pClipData;
    const BoundAnimationData* pAnimData;
    float fPlaybackSpeed;
    float fMotionWeight;
    float fCurrentTime;
};

// src: f4decomp_symbols.json
bool GetClipInfoFromEvent(const TESObjectREFR& arRef, const BSFixedString& arEvent, UtilsClipData& arClipData);

}

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140ffa6b0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140ffa6b0Functor {
    const void* const* vtable;
    Unknown140ffa6b0Allocator* allocator;
};

// A BSScrapArray<AnimationSystemUtils::UtilsClipData>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown140ffa6b0ClipArray {
    void Add(const AnimationSystemUtils::UtilsClipData& aValue)
    {
        Unknown140ffa6b0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(AnimationSystemUtils::UtilsClipData));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            AnimationSystemUtils::UtilsClipData* slot = static_cast<AnimationSystemUtils::UtilsClipData*>(allocator.data) + index;
            if (slot) {
                slot->FUN_1407ff850(aValue);
            }
        }
    }

    Unknown140ffa6b0Allocator allocator;
    BSTArrayBase base;
};

// An attack or move animation combat plays.  src: PC_PDB_2019 CombatAnimation
class CombatAnimation {
public:
    enum STATE {
        STATE_NONE = 0,
        STATE_LOADED = 1,
        STATE_FAILED = 2
    };

    // Looks up the clips of the action's animation event once; false when that failed.
    // src: PC_PDB_2019 0x140ffa6b0
    bool LoadClipData();

    TESActionData ActionData;
    Unknown140ffa6b0ClipArray ClipData;
    STATE eState;
};

bool CombatAnimation::LoadClipData()
{
    if (eState == STATE_NONE) {
        AnimationSystemUtils::UtilsClipData clipData;
        const TESObjectREFR& ref = *ActionData.spRef;
        eState = AnimationSystemUtils::GetClipInfoFromEvent(ref, ActionData.AnimEvent, clipData) ? STATE_LOADED : STATE_FAILED;
        if (eState == STATE_LOADED) {
            ClipData.Add(clipData);
        }
    }
    return eState != STATE_FAILED;
}
}   // namespace f4m_140ffa6b0
