// src/f4staging/f4blk_1411a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411a2050
namespace f4m_1411a2050 {
class CombatNavmeshSearch; class CombatPathBuilder; class CombatNavmeshSearchNode; class BSFastNavmeshEdgeHandle;
class CombatPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; BSTSmartPointer():pObject(0){} T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };
class NiPoint3 { public: float x,y,z; NiPoint3() {} NiPoint3(const NiPoint3& p):x(p.x),y(p.y),z(p.z) {} };
extern NiPoint3 DAT_145c08da0;
template<class T,class E> class AStarNode;
struct BSIntrusiveRefCounted { unsigned int refCount; };
class AStarSearchBase : public BSIntrusiveRefCounted {};
struct BSTObjectArenaHeapAlloc {};
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class BSPrecisionTimer { public: __int64 iStartTime,iTargetTime; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(DAT_145c08da0),fMinDistance(0) {}
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
class Actor;class BSPathingLOSGridMap;class BSPathingLOSMap;
template<unsigned int I,unsigned int A>class BSUntypedPointerHandle {public:unsigned int uiHandle;BSUntypedPointerHandle():uiHandle(0) {}};
template<class T,class H>class BSPointerHandle:public H {};
class CombatPathingGoalPolicySearchWander:public CombatPathingGoalPolicy {
public:
 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hActor;
 BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
 NiPoint3 WanderLocation;
 BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount> spLOSMap;
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
// src: PC_PDB_2019 0x1411a2050
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicySearchWander::Setup(this);
 CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(this);
}



}   // namespace f4m_1411a2050

// @f4 0x1411a2880
namespace f4m_1411a2880 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatCoveredPath;

template <class T>
class CombatSharedPathT
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();

    char sharedPathState[0xC8];
};

class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;

class CombatPathDestinationNone
{
};

struct BSNavmeshLocation;

class CombatPathingGoalPolicySearchData
{
public:
    CombatPathingGoalPolicySearchData() : pSearchArea(0), pSearchCenter(0), uiSearchFlags(0) {}

    void* pSearchArea;
    void* pSearchCenter;
    unsigned int uiSearchFlags;
};

class CombatPathingGoalList
{
public:
    CombatPathingGoalList() : pGoalOwner(0) {}

    void* pGoalOwner;
    BSTArray<BSNavmeshLocation> GoalLocationsA;
    float kGoalBounds[6];
};

class CombatPathingControllerRef
{
public:
    CombatPathingControllerRef() : pController(0) {}

    void* pController;
};

class CombatPathingSearchPolicyStandardData
{
public:
    CombatPathingSearchPolicyStandardData()
        : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false)
    {
    }

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingGoalPolicySearchData GoalPolicyData;
    CombatPathingGoalList GoalList;
    CombatPathingControllerRef ControllerRef;
    CombatPathingSearchPolicyStandardData SearchPolicyData;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone>
    CombatSearchPath;

// src: PC_PDB_2019 0x1411a2880
template CombatSearchPath::CombatPathT();
}   // namespace f4m_1411a2880

// @f4 0x1411a2b80
namespace f4m_1411a2b80 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatPath;

template <class T>
class CombatSharedPathT
{
public:
    CombatSharedPathT();
    virtual ~CombatSharedPathT();

    char sharedPathState[0x90];
};

class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;

class CombatPathDestinationNone
{
};

struct BSNavmeshLocation;

class CombatPathingGoalPolicySearchData
{
public:
    CombatPathingGoalPolicySearchData() : pSearchArea(0), pSearchCenter(0), uiSearchFlags(0) {}

    void* pSearchArea;
    void* pSearchCenter;
    unsigned int uiSearchFlags;
};

class CombatPathingGoalList
{
public:
    CombatPathingGoalList() : pGoalOwner(0) {}

    void* pGoalOwner;
    BSTArray<BSNavmeshLocation> GoalLocationsA;
    float kGoalBounds[6];
};

class CombatPathingControllerRef
{
public:
    CombatPathingControllerRef() : pController(0) {}

    void* pController;
};

class CombatPathingSearchPolicyStandardData
{
public:
    CombatPathingSearchPolicyStandardData()
        : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false)
    {
    }

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingGoalPolicySearchData GoalPolicyData;
    CombatPathingGoalList GoalList;
    CombatPathingControllerRef ControllerRef;
    CombatPathingSearchPolicyStandardData SearchPolicyData;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatSharedPathT<CombatPath>,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone>
    CombatSearchPath;

// src: PC_PDB_2019 0x1411a2b80
template CombatSearchPath::CombatPathT();
}   // namespace f4m_1411a2b80

// @f4 0x1411a2e80
namespace f4m_1411a2e80 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class CombatCoveredPath
{
public:
    CombatCoveredPath();
    virtual ~CombatCoveredPath();

    char coveredPathState[0x70];
};

class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;

class CombatPathDestinationNone
{
};

struct BSNavmeshLocation;

class CombatPathingGoalPolicySearchData
{
public:
    CombatPathingGoalPolicySearchData() : pSearchArea(0), pSearchCenter(0), uiSearchFlags(0) {}

    void* pSearchArea;
    void* pSearchCenter;
    unsigned int uiSearchFlags;
};

class CombatPathingGoalList
{
public:
    CombatPathingGoalList() : pGoalOwner(0) {}

    void* pGoalOwner;
    BSTArray<BSNavmeshLocation> GoalLocationsA;
    float kGoalBounds[6];
};

class CombatPathingControllerRef
{
public:
    CombatPathingControllerRef() : pController(0) {}

    void* pController;
};

class CombatPathingSearchPolicyStandardData
{
public:
    CombatPathingSearchPolicyStandardData()
        : pTarget(0), pRequestOwner(0), usRequestFlags(0), bAllowPartial(true), bIgnoreTarget(false), bRequested(false)
    {
    }

    void* pTarget;
    void* pRequestOwner;
    unsigned short usRequestFlags;
    bool bAllowPartial;
    bool bIgnoreTarget;
    bool bRequested;
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathingGoalPolicySearchData GoalPolicyData;
    CombatPathingGoalList GoalList;
    CombatPathingControllerRef ControllerRef;
    CombatPathingSearchPolicyStandardData SearchPolicyData;
};

template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatCoveredPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone>
    CombatSearchPath;

// src: PC_PDB_2019 0x1411a2e80
template CombatSearchPath::CombatPathT();
}   // namespace f4m_1411a2e80
