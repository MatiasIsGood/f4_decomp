// src/f4staging/f4blk_140f90000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140f97cc0
namespace f4m_140f97cc0 {
class ScrapHeap;
class BShkbAnimationGraph;

namespace BSStringPool {
    class Entry;
}

namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue,
        SkipChildren
    };
}

enum SEX {
};

enum IO_TASK_PRIORITY {
};

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& aOther);
    BSFixedString(BSFixedString&& aOther);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

void FUN_1414a5bd0(struct SubgraphIdentifier* aIdentifier);   // SubgraphIdentifier::SubgraphIdentifier
void FUN_1414a5ba0(struct SubgraphHandle* aHandle);           // SubgraphHandle::SubgraphHandle

struct SubgraphIdentifier
{
    SubgraphIdentifier() { FUN_1414a5bd0(this); }

    unsigned __int64 ulIdentifier;
};

struct SubgraphHandle
{
    SubgraphHandle() { FUN_1414a5ba0(this); }

    unsigned __int64 ulHandle;
};

template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple(const TFirst& aFirst, const TSecond& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& aOther) : first(aOther.first), second(aOther.second) {}
    BSTTuple(BSTTuple&& aOther) : first(static_cast<TFirst&&>(aOther.first)), second(static_cast<TSecond&&>(aOther.second)) {}

    TFirst first;
    TSecond second;
};

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();

    ScrapHeap* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class TAllocator, int Count>
class BSTObjectArena : public TAllocator
{
public:
    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

private:
    void* Reserve();

public:
    unsigned int Add(T&& aValue)
    {
        T* pValue = static_cast<T*>(Reserve());
        if (pValue)
            new (pValue) T(static_cast<T&&>(aValue));
        return 0;
    }

    struct Page
    {
        uint8_t unknown000[Count * sizeof(T)];
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
    uint32_t unknown03c;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> BSFixedStringArena;

template <int Count>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize & 0x7fffffff; }
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? static_cast<void*>(inlineBuffer) : pBuffer; }

    unsigned int uiAllocSize;
    uint32_t unknown004;
    union {
        void* pBuffer;
        uint8_t inlineBuffer[Count];
    };
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<TAllocator> allocatorFunctor(this);
        unsigned int index = AddUninitialized(allocatorFunctor, this->QAllocSize(), sizeof(T));
        if (index != static_cast<unsigned int>(-1))
        {
            T* pItem = static_cast<T*>(this->QBuffer()) + index;
            if (pItem)
                *pItem = aItem;
        }
        return index;
    }
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<Count * static_cast<int>(sizeof(T))> >
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return formID; }

    uint8_t unknown008[0xc];
    unsigned int formID;
    uint8_t unknown018[0x8];
};

class TESRace : public TESForm
{
public:
    uint8_t unknown020[0x6d8 - 0x20];
};

class TESObjectREFRInterveningBases
{
public:
    virtual ~TESObjectREFRInterveningBases();

    uint8_t unknown028[0x28];
};

class TESObjectREFR : public TESForm, public TESObjectREFRInterveningBases, public IKeywordFormBase
{
public:
    uint8_t unknown058[0x110 - 0x58];
};

class Actor : public TESObjectREFR
{
public:
    SEX GetAnimationSex() const;
};

template <class T>
class BSScrapArray
{
public:
    uint8_t unknown000[0x18];
};

class BGSAnimationSubGraphDataSingleton
{
public:
    enum Role
    {
    };

    bool GetMatchedSubGraphData(unsigned int aRaceFormID, const Role& aRole, const IKeywordFormBase& aKeywordForm, const BSScrapArray<IKeywordFormBase const*>& aTargetA, bool aThird, SubgraphIdentifier& aIdentifier, BSFixedString& aGraphName, BSFixedStringArena& aAnimationPathA) const;
};

class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeSubGraph(BShkbAnimationGraph& aAnimGraph, const BSFixedString& aGraphName, const BSFixedStringArena& aAnimationPathA, const BSFixedStringArena& aDynamicAnimationsA, const IO_TASK_PRIORITY& aPriority, SubgraphHandle& aHandle);
};

class BShkbAnimationGraphSwapData;

class BShkbAnimationGraph
{
public:
    uint8_t unknown000[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
    uint8_t unknown03a8[0x3d0 - 0x3a8];
};

namespace InteractionUtils {
    bool GatherPreloadAnimations(const TESRace& aRace, const TESObjectREFR& aActor, const SubgraphIdentifier& aIdentifier, SEX aSex, bool aThird, BSFixedStringArena& aDynamicAnimationsA);
}

extern BGSAnimationSubGraphDataSingleton* DAT_1458ced70;   // the animation subgraph data singleton instance
extern BSBehaviorGraphSwapSingleton* DAT_145a58600;        // the behavior graph swap singleton instance

namespace {

    struct SubBehaviorLoadingFunctor
    {
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arAnimGraph);

        BSTObjectArena<BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>, BSTObjectArenaScrapAlloc, 32>& rIdleManagerRootsA;
        const TESRace& rRaceC;
        const BGSAnimationSubGraphDataSingleton::Role eRoleC;
        const Actor& rActorC;
        const BSScrapArray<IKeywordFormBase const*>& rTargetAC;
        const IO_TASK_PRIORITY ePriorityC;
        BSTSmallArray<SubgraphHandle, 2>& rHandleContainer;
        BSTSmallArray<SubgraphIdentifier, 2>& rIDContainer;
        bool bThird;
        bool bSuccess;
    };

}

// src: PC_PDB_2019 0x140f97cc0
BSContainer::ForEachResult SubBehaviorLoadingFunctor::operator()(BShkbAnimationGraph& arAnimGraph)
{
    if (arAnimGraph.pSwapData)
    {
        BSFixedString graphName;
        BSFixedStringArena animationPathA;
        SubgraphIdentifier identifier;

        if (DAT_1458ced70->GetMatchedSubGraphData(rRaceC.GetFormID(), eRoleC, rActorC, rTargetAC, !bThird, identifier, graphName, animationPathA))
        {
            BSFixedStringArena dynamicAnimationsToLoadA;

            if (static_cast<unsigned int>(eRoleC) <= 1)
                InteractionUtils::GatherPreloadAnimations(rRaceC, rActorC, identifier, rActorC.GetAnimationSex(), !bThird, dynamicAnimationsToLoadA);

            SubgraphHandle subgraphHandle;

            if (DAT_145a58600->InitializeSubGraph(arAnimGraph, graphName, animationPathA, dynamicAnimationsToLoadA, ePriorityC, subgraphHandle))
            {
                bSuccess = true;
                rHandleContainer.Add(subgraphHandle);
                rIDContainer.Add(identifier);
                rIdleManagerRootsA.Add(BSTTuple<BSTTuple<BSFixedString, bool>, SubgraphIdentifier>(BSTTuple<BSFixedString, bool>(graphName, !bThird), identifier));
            }
        }
    }

    bThird = false;
    return BSContainer::Continue;
}
}   // namespace f4m_140f97cc0
