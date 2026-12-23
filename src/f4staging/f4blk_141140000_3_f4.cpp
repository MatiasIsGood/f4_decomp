// src/f4staging/f4blk_141140000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141143aa0
namespace f4m_141143aa0 {
class CombatNavmeshSearch; class CombatPathBuilder; class CombatNavmeshSearchNode; class BSFastNavmeshEdgeHandle;
extern "C" void* FUN_1411e6950(void*);
extern "C" void* FUN_1411ecd60(void*, void*);
class CombatPathingRequest {
public:
  bool QuerySearchFlag(CombatNavmeshSearch* search) const {
   typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
   return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
  }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; };
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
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
template<class T,class E,int N> class __declspec(novtable) AStarSearch : public AStarSearchBase {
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
class __declspec(novtable) CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
  enum STATE { STATE_DEFAULT=0 };
  CombatPathBuilder* pBuilder;
  BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
  SearchArray<CombatNavmeshSearchNode> NodeArray;
  SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
  SearchArray<CombatNavmeshSearchNode> WaypointArray;
  const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
  STATE eState;
  CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&) { FUN_1411e6950(this); }
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;
  CombatPathingGoalPolicyFlee() {
   Location.x=DAT_145c08da0; Location.y=DAT_145c08da4; (&Location.z)[0]=DAT_145c08da8; fMinDistance=0.0f;
  }
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingRequest* pRequest;
  bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
  CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
  void Setup(CombatNavmeshSearch* search) { FUN_1411ecd60(this,search); }
};
template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
  CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
  virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");

template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyFlee,CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
  if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
  CombatPathingGoalPolicyFlee::Setup(this);
  CombatPathingSearchPolicyStandard::Setup(this);
}
}   // namespace f4m_141143aa0
