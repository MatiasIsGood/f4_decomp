// src/f4staging/f4blk_1410e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include <type_traits>

// @f4 0x1410eb330
namespace f4m_1410eb330 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
//                      CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode
// Game/AI/Combat/CombatBehaviorAvoidThreat.cpp
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyAvoidThreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    void* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    void* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class POLICY>
class CombatPathingSearchPolicyTunnel : public POLICY
{
public:
    float fTunnelCost;  // +0x0C
    bool bTunneled;     // +0x10
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1410eb330
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
                     CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1410eb330

// @f4 0x1410eb430
namespace f4m_1410eb430 {
// CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
//                      CombatPathingSearchPolicyStandard>::AddStartNode
// Game/AI/Combat/CombatBehaviorAvoidThreat.cpp
//
// The start node is built in `node` and handed to AddNode as a by-value copy (an inline helper taking the
// node by value). That keeps `node` itself unexposed, so the key's triangle read after the virtual
// QNavmeshID call comes from a register, and the copy is what lands on the stack before the call.

template <class T>
class NiPointer
{
public:
    T* m_pObject;  // +0x00

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // +0x00

    T* operator->() const { return pPtr; }
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;  // slot 1
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;        // +0x00
    unsigned short iTriangle;   // +0x08

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arHandle) : pNavmesh(arHandle.pNavmesh), iTriangle(arHandle.iTriangle) {}

    unsigned int QKey() const { return (pNavmesh->QNavmeshID() << 16) | iTriangle; }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
    NiPoint3 Location;  // +0x10
};

struct BSFastNavmeshEdgeHandle : public BSFastNavmeshTriHandle
{
    int iEdge;  // +0x10
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum { FLAG_PREFERRED = 4 };

    float fDistance;            // +0x20
    unsigned short usUserData;  // +0x24
    unsigned char ucGoalIndex;  // +0x26
    unsigned char ucFlags;      // +0x27

    CombatNavmeshSearchNode() {}
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLocation, bool abPreferred)
        : BSFastNavmeshTriLocation(arLocation), fDistance(0.0f), usUserData(0), ucGoalIndex(0),
          ucFlags(abPreferred ? FLAG_PREFERRED : 0)
    {
    }
};

template <class NODE, class LINK>
class AStarNode;

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class CombatPathingRequest
{
public:
    unsigned int uiRefCount;                           // +0x00
    unsigned int uiRequestID;                          // +0x04
    NiPoint3 kStartLocations[15];                      // +0x08
    float fActorHeight;                                // +0xBC
    float fRadius;                                     // +0xC0 (ActorAttributes.fRadius)
    NiPoint3 kGoalLocations[12];                       // +0xC4
    unsigned int uiFlags;                              // +0x154
    NiPointer<CombatPathingSearchArea> spSearchArea;   // +0x158
};

template <class NODE, class LINK, int SIZE>
class AStarSearch
{
public:
    virtual ~AStarSearch();

    AStarNode<NODE, LINK>* AddNode(unsigned __int64 auiKey, const NODE& arNode, float afCost, float afHeuristic);

    AStarNode<NODE, LINK>* AddStartNodeCopy(unsigned __int64 auiKey, NODE aNode, float afCost, float afHeuristic)
    {
        AStarNode<NODE, LINK>* pNode = AddNode(auiKey, aNode, afCost, afHeuristic);
        if (!pStartAStarNode)
            pStartAStarNode = pNode;
        return pNode;
    }

    void* apOpenList[35];                       // +0x008
    AStarNode<NODE, LINK>* pStartAStarNode;     // +0x120
    AStarNode<NODE, LINK>* pGoalAStarNode;      // +0x128
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost) = 0;

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingSearchArea* pSearchArea = spRequest->spSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, spRequest->fRadius);
    }

    void* apSearchData[8];                                // +0x130
    BSTSmartPointer<CombatPathingRequest> spRequest;      // +0x170
    void* apSearchState[11];                              // +0x178
};

class CombatPathingGoalPolicyAvoidThreat
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const { return 0.0f; }

    void* pSearch;                // +0x00
    NiPoint3 kValidLocation;      // +0x08
    float fValidDistance;         // +0x14
};

class CombatPathingSearchPolicyStandard
{
public:
    unsigned int GetNodeKey(const CombatNavmeshSearchNode& arNode) const { return arNode.QKey(); }

    void* pSearch;    // +0x00
    float fCostMult;  // +0x08
};

template <class GOAL_POLICY, class SEARCH_POLICY>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL_POLICY, public SEARCH_POLICY
{
public:
    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddStartNode(
        const BSFastNavmeshTriLocation& arStartNode, float afCost);
};

// src: PC_PDB_2019 0x1410eb430
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyAvoidThreat,
                     CombatPathingSearchPolicyStandard>::AddStartNode(
    const BSFastNavmeshTriLocation& arStartNode, float afCost)
{
    CombatNavmeshSearchNode node(arStartNode, IsPreferredLocation(arStartNode.Location));
    return AddStartNodeCopy(GetNodeKey(node), node, afCost, GetHeuristic(node));
}
}   // namespace f4m_1410eb430

// @f4 0x1410eb530
namespace f4m_1410eb530 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_1410eb530(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1410eb530

// @f4 0x1410eb590
namespace f4m_1410eb590 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t field_00;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void process(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void FUN_1410eb590(Handler* handler, Container* container)
{
    for (Element& element : container->elements)
        handler->process(&element, 0.0f);
}
}   // namespace f4m_1410eb590

// @f4 0x1410eb870
namespace f4m_1410eb870 {
// src: reasoned name

void* FUN_1410eb600(void*, void*);

void* FUN_1410eb870(char* rcx)
{
    return FUN_1410eb600(rcx + 208, rcx);
}
}   // namespace f4m_1410eb870

// @f4 0x1410eb880
namespace f4m_1410eb880 {
// src: reasoned name

void* FUN_1410eb600(void*, void*);

void* FUN_1410eb880(char* rcx)
{
    return FUN_1410eb600(rcx + 152, rcx);
}
}   // namespace f4m_1410eb880

// @f4 0x1410eb890
namespace f4m_1410eb890 {
// src: reasoned name

void* FUN_1410eb600(void*, void*);

void* FUN_1410eb890(char* rcx)
{
    return FUN_1410eb600(rcx + 120, rcx);
}
}   // namespace f4m_1410eb890

// @f4 0x1410eb8a0
namespace f4m_1410eb8a0 {
// src: reasoned name

void* FUN_1410eb600(void*, void*);

void* FUN_1410eb8a0(char* rcx)
{
    return FUN_1410eb600(rcx + 64, rcx);
}
}   // namespace f4m_1410eb8a0

// @f4 0x1410eb8b0
namespace f4m_1410eb8b0 {
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat,CombatPathingSearchPolicyStandard> >::CloneRequest
// src: PC_PDB_2019 0x1410eb8b0

// MemoryManager::Instance cbuffer and init fence.  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern "C" {
void FUN_141b0f450(void* cbuffer, unsigned int* uiinitFence);                      // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* cbuffer, unsigned int size, void* alignment, bool zero); // MemoryManager::Allocate
}

class CombatNavmeshSearch;

// Goal policy data of the avoid-threat request.  // src: PDB 1.10.155
class CombatPathingGoalPolicyAvoidThreat
{
public:
    CombatPathingGoalPolicyAvoidThreat() throw() : pSearch(nullptr) {}

    CombatNavmeshSearch* pSearch;  // 0x00
    float fCurrentThreatScore;     // 0x08
    float fActorHealth;            // 0x0c
};

// Search policy data of the standard search.  // src: PDB 1.10.155
class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() throw()
        : pSearch(nullptr), pRequest(nullptr), uiSearchFlags(0x10000), bCanFloat(false) {}

    CombatNavmeshSearch* pSearch;  // 0x00
    void* pRequest;                // 0x08
    unsigned int uiSearchFlags;    // 0x10
    bool bCanFloat;                // 0x14
};

// Pathing request base: refcounted and polymorphic.  // src: PDB 1.10.155
class CombatPathingRequest
{
public:
    CombatPathingRequest() throw();
    virtual ~CombatPathingRequest();
    virtual unsigned int GetType();
    virtual void CopyTo(CombatPathingRequest* other);

    volatile long m_uiRefCount;  // 0x008
    char payload[0x15c];         // 0x00c (BSPathingRequest payload)
};

// Playable request for one goal/search policy pair.  // src: PDB 1.10.155
template <class GoalData, class SearchData>
class CombatPathingRequestGeneric : public CombatPathingRequest
{
public:
    CombatPathingRequestGeneric() throw() : Goal(), Search() {}

    virtual void CopyTo(CombatPathingRequest* other);

    GoalData Goal;      // 0x168
    SearchData Search;  // 0x178
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> AvoidThreatRequest;

// Holder whose only member is the BSTSmartPointer to the request.  // src: PDB 1.10.155
template <class T>
class CombatPathRequest
{
public:
    T* spRequest;  // 0x00
};

typedef CombatPathRequest<AvoidThreatRequest> AvoidThreatRequestHolder;

// BSTSmartPointer assign: attach the new pointer, release the old one.  // src: CommonLibF4
static void AssignSlot(AvoidThreatRequest** slot, AvoidThreatRequest* copy)
{
    AvoidThreatRequest* oldPtr = *slot;
    if (copy != oldPtr) {
        if (copy)
            _InterlockedIncrement(&copy->m_uiRefCount);
        *slot = copy;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->m_uiRefCount) == 0)
                delete oldPtr;
        }
    }
}

AvoidThreatRequest* FUN_1410eb8b0(AvoidThreatRequestHolder* self)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    AvoidThreatRequest* copy = new (FUN_141b0efd0(DAT_1438cc980, 0x190u, nullptr, false)) AvoidThreatRequest;

    self->spRequest->CopyTo(copy);
    AssignSlot(&self->spRequest, copy);
    return self->spRequest;
}
}   // namespace f4m_1410eb8b0

// @f4 0x1410eb9b0
namespace f4m_1410eb9b0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void FUN_1410eb8b0(void*);

void FUN_1410eb9b0(Object* apArg1)
{
    FUN_1410eb8b0(&apArg1->md0);
}
}   // namespace f4m_1410eb9b0

// @f4 0x1410eb9c0
namespace f4m_1410eb9c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void FUN_1410eb8b0(void*);

void FUN_1410eb9c0(Object* apArg1)
{
    FUN_1410eb8b0(&apArg1->m98);
}
}   // namespace f4m_1410eb9c0

// @f4 0x1410eb9d0
namespace f4m_1410eb9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_1410eb8b0(void*);

void FUN_1410eb9d0(Object* apArg1)
{
    FUN_1410eb8b0(&apArg1->m78);
}
}   // namespace f4m_1410eb9d0

// @f4 0x1410eb9e0
namespace f4m_1410eb9e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void FUN_1410eb8b0(void*);

void FUN_1410eb9e0(Object* apArg1)
{
    FUN_1410eb8b0(&apArg1->m40);
}
}   // namespace f4m_1410eb9e0

// @f4 0x1410eb9f0
namespace f4m_1410eb9f0 {
// FUN_1411edc80: helper invoked before the fields are copied.
void FUN_1411edc80(void* arg1, void* arg2);

// CombatPathingRequestGeneric: only the fields touched by this function are modelled.
// src: RTTI (class key from the owner of virtual slot 2)
struct CombatPathingRequestGeneric {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint64_t field60;
    uint64_t field68;
    uint64_t field70;
    uint64_t field78;
    uint64_t field80;
    uint64_t field88;
    uint64_t field90;
    uint64_t field98;
    uint64_t fieldA0;
    uint64_t fieldA8;
    uint64_t fieldB0;
    uint64_t fieldB8;
    uint64_t fieldC0;
    uint64_t fieldC8;
    uint64_t fieldD0;
    uint64_t fieldD8;
    uint64_t fieldE0;
    uint64_t fieldE8;
    uint64_t fieldF0;
    uint64_t fieldF8;
    uint64_t field100;
    uint64_t field108;
    uint64_t field110;
    uint64_t field118;
    uint64_t field120;
    uint64_t field128;
    uint64_t field130;
    uint64_t field138;
    uint64_t field140;
    uint64_t field148;
    uint64_t field150;
    uint64_t field158;
    uint64_t field160;
    uint64_t field168;
    uint64_t field170;
    uint64_t field178;
    uint64_t field180;
    uint64_t field188;
};

// FUN_1410eb9f0: virtual function slot 2 of the generic combat pathing request with the
// avoid-threat goal policy and the standard search policy (src: RTTI).
void FUN_1410eb9f0(CombatPathingRequestGeneric* self, CombatPathingRequestGeneric* out)
{
    FUN_1411edc80(self, out);
    out->field168 = self->field168;
    out->field170 = self->field170;
    out->field178 = self->field178;
    out->field180 = self->field180;
    out->field188 = self->field188;
}
}   // namespace f4m_1410eb9f0

// @f4 0x1410ebb80
namespace f4m_1410ebb80 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class CombatObjectBase
{
};

class CombatCoveredPath
{
};

class CombatPathingGoalPolicyAvoidThreat
{
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric
{
public:
    CombatPathRequestGeneric() throw() : mode(0), searchType(1), done(0) {}

    uint16_t mode;
    uint16_t searchType;
    uint8_t done;
};

class CombatPathDestinationNone
{
};

class CombatPathBase_FUN_1408ab420
{
public:
    CombatPathBase_FUN_1408ab420() throw();
    virtual void Dummy0();

    char pad08[0x78 - 8];
};

class __declspec(novtable) CoveredPathData : public CombatPathBase_FUN_1408ab420
{
public:
    CoveredPathData() throw() : field78(0), field80(0), field90(0), field98(0) {}

    void* field78;
    void* field80;
    char pad88[8];
    void* field90;
    void* field98;
};

template <class Path, class Request, class Destination>
class CombatPathT : public CoveredPathData, public Request
{
public:
    CombatPathT() throw() {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy();
};

typedef CombatPathT<CombatCoveredPath,
                    CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>,
                    CombatPathDestinationNone> CoveredPath_1410ebb80;

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* FUN_1410ebb80();
};

template <>
CombatObjectBase* BSTDerivedCreator<CoveredPath_1410ebb80, CombatObjectBase>::FUN_1410ebb80()
{
    return (CombatObjectBase*)new CoveredPath_1410ebb80();
}
}   // namespace f4m_1410ebb80

// @f4 0x1410ebc10
namespace f4m_1410ebc10 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatObjectSaveLoadManager;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime, fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    unsigned hActor, eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : hActor(0), Flags(0) {}
};

class CombatPathingRequest;
class CombatPathingGoalPolicyAvoidThreat {
    CombatPathingRequest* pRequest;
    float fCurrentThreatScore, fActorHealth;
public:
    CombatPathingGoalPolicyAvoidThreat() : pRequest(nullptr) {}
};
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    void* pState;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template<class Goal, class Search>
class CombatPathRequestGeneric {
    CombatPathingRequest* pRequest;
    Goal GoalData;
    Search SearchData;
public:
    CombatPathRequestGeneric() : pRequest(nullptr) {}
};
class CombatPathDestinationNone {};

template<class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> AvoidThreatPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x1410ebc10
CombatObjectBase* BSTDerivedCreator<AvoidThreatPath, CombatObjectBase>::Create() const {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(AvoidThreatPath), 0, false);
    return new (storage) AvoidThreatPath;
}
}   // namespace f4m_1410ebc10

// @f4 0x1410ebcc0
namespace f4m_1410ebcc0 {
struct MemoryManager;
struct PathingTarget;
struct ThreatData;

struct AvoidThreatRequest
{
    const void* dispatch;
    std::aligned_storage<0x160, 8>::type baseRequest;
    PathingTarget* target;
    uint64_t goalConfiguration;
    ThreatData* threats;
    struct SearchState
    {
        void* context;
        uint32_t flags;
        bool hasGoal;

        void Initialize()
        {
            context = nullptr;
            hasGoal = false;
            flags = 0x10000;
        }
    };
    SearchState search;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d68518[];

void FUN_141b0f450(MemoryManager*, int32_t* state);
void* FUN_141b0efd0(MemoryManager*, size_t bytes, uint32_t alignment, bool aligned);
void FUN_1411ed6e0(AvoidThreatRequest* request);

AvoidThreatRequest* FUN_1410ebcc0()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    AvoidThreatRequest* request = static_cast<AvoidThreatRequest*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(AvoidThreatRequest), 0, false));
    if (request)
    {
        FUN_1411ed6e0(request);
        request->dispatch = DAT_142d68518;
        request->target = nullptr;
        request->threats = nullptr;
        request->search.Initialize();
        return request;
    }
    return nullptr;
}
}   // namespace f4m_1410ebcc0

// @f4 0x1410ebd50
namespace f4m_1410ebd50 {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyAvoidThreat;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* FUN_1410e6000(Request* request, const PathingSolutionPtr& solution);

struct BuilderFlags {
    unsigned int bits;
    bool useStandardGoal() const { return (bits >> 1) & 1; }
    bool finishedBuilding() const { return (bits & 1) != 0; }
};

// src: PC_PDB_2019 0x1410ebd50
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& solution)
{
    const BuilderFlags& flags = *reinterpret_cast<const BuilderFlags*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return FUN_1410e6000(this, solution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>(this, solution);
}
}   // namespace f4m_1410ebd50

// @f4 0x1410ebd70
namespace f4m_1410ebd70 {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyAvoidThreat, CombatPathingSearchPolicyStandard>
extern char DAT_142d69178;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct Owner_FUN_1410ebd70
{
    char pad[0x144];
    int flags;
};

struct PathBuilder_FUN_1410ebd70
{
    void* vtbl;
    Owner_FUN_1410ebd70* owner;
};

struct Search_FUN_1410ebd70
{
    void* vtbl;
};

void FUN_1410e80f0(void* memory, PathBuilder_FUN_1410ebd70* builder, Owner_FUN_1410ebd70** owner);
Search_FUN_1410ebd70* FUN_1410e8190(void* memory, PathBuilder_FUN_1410ebd70* builder, Owner_FUN_1410ebd70** owner);

Search_FUN_1410ebd70* FUN_1410ebd70(PathBuilder_FUN_1410ebd70* self)
{
    switch ((self->owner->flags >> 30) & 3)
    {
    case 0:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x1f8, 0, false);
            if (memory)
                return FUN_1410e8190(memory, self, &self->owner);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            Search_FUN_1410ebd70* search = (Search_FUN_1410ebd70*)FUN_141b0efd0(&DAT_1438cc980, 0x200, 0, false);
            if (search)
            {
                FUN_1410e80f0(search, self, &self->owner);
                search->vtbl = &DAT_142d69178;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace f4m_1410ebd70
