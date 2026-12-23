// src/f4staging/f4blk_1407f0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x1407ff8f0
namespace f4m_1407ff8f0 {
class BSFixedString;
struct BSAnimationGraphEvent;

template<class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSIntrusiveRefCounted
{
    mutable long refCount;
    unsigned int DecRef() const { return _InterlockedDecrement(&refCount); }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template<class T> static void Release(T* ptr)
    {
        if (ptr && ptr->DecRef() == 0)
            delete ptr;
    }
};

template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { Policy::Release(pPtr); }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace AnimationSystemUtils
{
    template<class Visitor> struct VisithkbGraphFunctor
    {
        Visitor& visitor;
    };
}

namespace AnimationSystemUtils
{
    struct WillEventChangeStateFunctor
    {
        WillEventChangeStateFunctor(const BSFixedString& name, bool& result) : eventName(name), changesState(result)
        {
            changesState = false;
        }
        const BSFixedString& eventName;
        bool& changesState;
    };
}

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    virtual ~BSAnimationGraphManager();
    static void operator delete(void* object);
    // VisitActiveGraph instantiated with the Havok graph visitor adapter.
    void FUN_140804f20(const AnimationSystemUtils::VisithkbGraphFunctor<AnimationSystemUtils::WillEventChangeStateFunctor>& visitor) const;
};

class IAnimationGraphManagerHolder
{
public:
    typedef BSTSmartPointer<BSAnimationGraphManager> ManagerPtr;
    bool GetAnimationGraphManager(ManagerPtr& manager) const { return GetAnimationGraphManagerImpl(manager); }

protected:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& eventName);
    virtual void EventSuccessfullyProcessed();
    virtual void EventNotProcessed();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr& manager) const = 0;
};

class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { TESFileArray* array; };
class TESForm : public BaseFormComponent
{
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject : public NiRefObject {};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class TESObjectREFR : public TESForm, public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder
{};

namespace AnimationSystemUtils
{
    // src: PC_PDB_2019 0x1407ff8f0
    bool WillEventChangeState(const TESObjectREFR& ref, const BSFixedString& eventName)
    {
        bool changesState = false;
        IAnimationGraphManagerHolder::ManagerPtr manager;
        if (ref.GetAnimationGraphManager(manager)) {
            WillEventChangeStateFunctor check(eventName, changesState);
            VisithkbGraphFunctor<WillEventChangeStateFunctor> visitor = { check };
            manager->FUN_140804f20(visitor);
        }
        return changesState;
    }
}
}   // namespace f4m_1407ff8f0

// @f4 0x1407ffb70
namespace f4m_1407ffb70 {
struct SubgraphIdentifier {
    uint64_t identifier;
};

class ClipGeneratorData;
class BoundAnimationData;
class BSScrapArrayAllocator;

namespace AnimationGraphData {
struct WeightedClipData {
    SubgraphIdentifier subgraph;  // +0x00
    BSFixedString clipName;       // +0x08
    void* pClip;                  // +0x10
    float fWeight;                // +0x18
    float fUnk1c;                 // +0x1c
    float fLocalTime;             // +0x20
    float fDuration;              // +0x24
    uint64_t unk28;               // +0x28
};
}

class BSTObjectArenaScrapAllocBase {
public:
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
};

// A paged arena: pages of N items linked through the pointer after the last item.
template <class T, class Alloc, uint32_t N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page* pNext;
    };

    class iterator {
    public:
        iterator(T* apItem, Page* apPage) : pItem(apItem), pPage(apPage) {}

        T& operator*() const { return *pItem; }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++()
        {
            ++pItem;
            if (pItem >= pPage->items + N) {
                pPage = pPage->pNext;
                if (pPage) {
                    pItem = pPage->items;
                }
            }
            return *this;
        }

        T* pItem;
        Page* pPage;
    };

    BSTObjectArena()
        : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr),
          pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();

    iterator begin()
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    iterator end()
    {
        T* pos = pCurrAddPos;
        if (pCurr && pos >= pCurr->items + N && pCurr->pNext) {
            pos = pCurr->pNext->items;
        }
        return iterator(pos, nullptr);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

template <class T, class Alloc>
class BSTArray {
public:
    template <class A1, class A2, class A3, class A4, class A5>
    uint32_t Add(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5);

    void* pHeap;
    T* pData;
    uint32_t uiCapacity;
    BSTArrayBase base;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSAnimationGraphManager {
public:
    bool QueryAnimations(float afWeightThreshold,
                         BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32>& arClipsA,
                         int aiGraphIndex) const;
};

class AnimationClipDataSingleton {
public:
    class AnimationClipData {
    public:
        AnimationClipData() : pGeneratorData(nullptr), pBoundData(nullptr) {}

        const ClipGeneratorData* pGeneratorData;
        const BoundAnimationData* pBoundData;
    };

    bool GetClipInformation(const SubgraphIdentifier& arSubgraph, const BSFixedString& arClipName,
                            AnimationClipData& arData) const;
};

extern AnimationClipDataSingleton* DAT_1458d0770;

namespace AnimationSystemUtils {
struct UtilsClipData;

// src: PC_PDB_2019 0x1407ffb70
bool GetClipInfo(const BSAnimationGraphManager& arGraphManagerToCheck, int aiGraphIndexToCheck,
                 BSScrapArray<UtilsClipData>& arClipData)
{
    bool result = false;
    BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> clipsA;
    if (arGraphManagerToCheck.QueryAnimations(0.0f, clipsA, aiGraphIndexToCheck)) {
        for (auto& clip : clipsA) {
            AnimationClipDataSingleton::AnimationClipData clipData;
            if (DAT_1458d0770->GetClipInformation(clip.subgraph, clip.clipName, clipData) && clipData.pBoundData &&
                clipData.pGeneratorData) {
                arClipData.Add(clipData.pGeneratorData, clipData.pBoundData, clip.fWeight, clip.fLocalTime,
                               clip.fDuration);
                result = true;
            }
        }
    }
    return result;
}
}
}   // namespace f4m_1407ffb70
