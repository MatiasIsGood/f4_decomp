// src/f4staging/f4blk_1424f0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x1424fc480
namespace f4m_1424fc480 {
class BSPathingLockData;
class BSPathingDoor;
class BSPathingSpace;
struct PathingCellHandle;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION : int; }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSPathingCell {
public:
    // Preceding virtuals in the cell interface.
    virtual ~BSPathingCell();
    virtual void UnknownVirtual08() = 0;
    virtual void UnknownVirtual10() = 0;
    virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0;
    virtual bool operator==(const PathingCellHandle&) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>&) const = 0;
    virtual void UnknownVirtual38() = 0;
    virtual void UnknownVirtual40() = 0;
    virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0;
    virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell>&) const = 0;
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {};

class BSNavmesh;
class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor>* pConnectedDoorsA;
    unsigned* pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell> spCell;
};

typedef const BSNavmeshInfo* Mesh;
typedef BSTSmartPointer<BSPathingDoor> Door;
template<class A> class BSNavmeshInfoPathBase {
public:
    BSTArray<Mesh,A> meshes;
    BSTArray<Door,A> doors;
};
struct BSScrapNavmeshInfoPath : BSNavmeshInfoPathBase<BSScrapArrayAllocator> {};

template<class N, class E> class AStarNode {
public:
    float fCost, fHeuristic;
};
template<class N, class E> class AStarQueue {
    float costLimit;  // guessed name
    AStarNode<N,E>* buckets[20];  // guessed: cost buckets, including the overflow bucket.
public:
    void AddNode(AStarNode<N,E>*);
};

struct BSTObjectArenaHeapAlloc {};
template<class T, class A, unsigned Count> class BSTObjectArena : public A {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};
template<class N, class E, unsigned Count> class AStarNodeHeap :
    public BSTObjectArena<AStarNode<N,E>,BSTObjectArenaHeapAlloc,Count> {};

template<class K,class V,class Entry,class A,unsigned Bytes,unsigned Flags>
class BSTBTreePolicy : public A {
    struct Node;
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};
template<class K,class V,class Table> struct BSTHashMapTraits { typedef Table table_type; };
template<class Traits> class BSTHashMapBase : public Traits, public Traits::table_type {};
template<class K,class V,class Entry,class A,unsigned Bytes,unsigned Flags> class BSTBTree :
    public BSTHashMapBase<BSTHashMapTraits<K,V,BSTBTreePolicy<K,V,Entry,A,Bytes,Flags> > > {};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
    unsigned capacity;
    union { void* heapBuffer; char localBuffer[Bytes]; }; // Inline element storage.
};
template<class T, unsigned Capacity> class BSTSmallArray :
    public BSTArray<T,BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};

class BSPrecisionTimer { __int64 start, limit; };  // field names guessed
class AStarSearchBase { unsigned uiUnknown08; /* meaning unknown */ };
enum CREATE_ASTARNODE_RESULT { NodeCreated, CostImproved, CostUnchanged };  // value names guessed
template<class N,class E> struct CopyConstructNodeHelper {
    AStarNodeHeap<N,E,512>& heap;
    const N& data;
};

template<class N,class E,int Connections> class AStarSearch : public AStarSearchBase {
    typedef AStarNode<N,E> Node;
    struct MapEntry { uint64_t Key; Node* Value; };
    AStarNodeHeap<N,E,512> NodeHeap;
    BSTBTree<uint64_t,Node*,MapEntry,BSTObjectArenaHeapAlloc,2048,0> AStarNodeMap;
    AStarQueue<N,E> SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
protected:
    Node* pStartAStarNode;
private:
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<Node*, Connections> ConnectedNodes;
    bool bIsRunningInTasklet;

    template<class H> CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(uint64_t, float, const H&, Node*&);
public:
    Node* AddNode(uint64_t key, const N& data, float cost, float heuristic) {
        Node* node = 0;
        CopyConstructNodeHelper<N,E> helper = { NodeHeap, data };
        switch (GetOrCreateAStarNode(key, cost, helper, node)) {
        case NodeCreated:
            node->fHeuristic = heuristic;
            SearchQueue.AddNode(node);
        case CostImproved:
            return node;
        case CostUnchanged:
            return 0;
        }
        return 0;
    }
public:
    virtual ~AStarSearch();
    template<class A> bool Search(BSTArray<N,A>&, BSTArray<E,A>&, bool);
};

class BSNavmeshInfoSearch : public AStarSearch<Mesh,Door,22> {
    NiPoint3 StartLocation;
    Mesh pStartMesh;
    NiPoint3 GoalLocation;
    Mesh pGoalMesh;
    BSPathingLockData* pActorLockData;
    BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;
    bool bSameSpace;
    bool bReverseDoorLockCheck;
public:
    bool Pathfind(BSPathingLockData*, const NiPoint3&, Mesh, const NiPoint3&, Mesh,
                  BSScrapNavmeshInfoPath&, BSPathing::DOOR_LOCK_DISPOSITION, bool);
};

// src: PC_PDB_2019 0x1424fc480
bool BSNavmeshInfoSearch::Pathfind(BSPathingLockData* apActorLockData,
    const NiPoint3& aStartLocation, Mesh apStartMesh, const NiPoint3& aGoalLocation,
    Mesh apGoalMesh, BSScrapNavmeshInfoPath& arReturnPath,
    BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition, bool abReverseDoorLockCheck)
{
    StartLocation = aStartLocation;
    pStartMesh = apStartMesh;
    GoalLocation = aGoalLocation;
    pGoalMesh = apGoalMesh;
    DoorLockDisposition = aeDoorLockDisposition;
    pActorLockData = apActorLockData;
    bReverseDoorLockCheck = abReverseDoorLockCheck;
    bSameSpace = apStartMesh->spCell.pPtr->IsInSameSpace(apGoalMesh->spCell);

    float heuristic;
    if (bSameSpace) {
        const NiPoint3& start = pStartMesh->ApproxLocation;
        float dx = GoalLocation.x - start.x;
        float dy = GoalLocation.y - start.y;
        float dz = GoalLocation.z - start.z;
        float squaredDistance = dx * dx + dy * dy + dz * dz;
        heuristic = sqrtf(squaredDistance) * 0.1f;
    } else {
        heuristic = 1.0f;
    }
    AStarNode<Mesh,Door>* node = AddNode(reinterpret_cast<uint64_t>(apStartMesh),
                                         apStartMesh, 0.0f, heuristic);
    if (!pStartAStarNode)
        pStartAStarNode = node;
    return Search(arReturnPath.meshes, arReturnPath.doors, true);
}
}   // namespace f4m_1424fc480

// @f4 0x1424fc820
namespace f4m_1424fc820 {
struct Node;

struct Node
{
    __int64 m0; // +0x0
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    __int64 m28; // +0x28
    __int64 m30; // +0x30
};

signed char FUN_1424fe5f0(__int64, __int64, __int64);
__int64 FUN_1424fea80(__int64);
void FUN_1424feb40(__int64, __int64, __int64);

int FUN_1424fc820(__int64 a0, __int64 a1, float a2, __int64 a3, __int64 a4)
{
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    float v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned char v1017;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1034;
    __int64 v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    __int64 v1054;
    __int64 v1055;
    v1006 = (__int64)((__int64)(a4));
    v1007 = (__int64)((__int64)(a0) + (__int64)80);
    v1008 = (__int64)((__int64)&a1);
    v1009 = (float)((float)(a2));
    v1010 = (__int64)(v1007);
    v1011 = (__int64)(v1006);
    v1012 = (__int64)((__int64)(a3));
    v1017 = (unsigned char)FUN_1424fe5f0((__int64)(v1010), (__int64)(v1008), (__int64)(v1011));
    if (v1017 != (unsigned char)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1006)));
        if (!(v1009 < (float)*(float*)((char*)(v1026)))) {
            v1027 = (unsigned int)((int)2);
            goto L1424fc90a;
        }
        v1028 = (__int64)(*(__int64*)((char*)(v1026) + 40));
        if (v1028 != (__int64)0) {
            v1029 = (__int64)(*(__int64*)((char*)(v1026) + 48));
            *(__int64*)((char*)(v1028)) = (__int64)(v1029);
        }
        v1030 = (__int64)(*(__int64*)((char*)(v1026) + 48));
        if (v1030 != (__int64)0) {
            v1031 = (__int64)(*(__int64*)((char*)(v1026) + 40));
            *(__int64*)((char*)(v1030) + 40) = (__int64)(v1031);
        }
        v1032 = (unsigned int)((unsigned int)0);
        *(__int64*)((char*)(v1026) + 40) = (__int64)(v1032);
        *(__int64*)((char*)(v1026) + 48) = (__int64)(v1032);
        v1033 = (__int64)(*(__int64*)((char*)(v1006)));
        *(float*)((char*)(v1033)) = (float)(v1009);
        v1027 = (unsigned int)((unsigned int)(v1032) + (unsigned int)1);
        goto L1424fc90a;
    }
    v1034 = (__int64)(*(__int64*)((char*)(v1012)));
    v1035 = (__int64)(*(__int64*)((char*)(v1012) + 8));
    v1040 = (__int64)FUN_1424fea80((__int64)(v1034));
    v1049 = (unsigned int)((unsigned int)0);
    if (v1040 != (__int64)0) {
        ((Node*)v1040)->m0 = (__int64)(v1049);
        v1050 = (__int64)(*(__int64*)((char*)(v1035)));
        (&((Node*)v1040)->m8)[0] = (__int64)(v1050);
        ((Node*)v1040)->m10 = (__int64)(v1049);
        ((Node*)v1040)->m18 = (__int64)(v1049);
        ((Node*)v1040)->m20 = (__int64)(v1049);
        ((Node*)v1040)->m28 = (__int64)(v1049);
        ((Node*)v1040)->m30 = (__int64)(v1049);
    } else {
        v1040 = (__int64)(v1049);
    }
    v1051 = (__int64)((__int64)(a1));
    *(__int64*)((char*)(v1006)) = (__int64)(v1040);
    v1052 = (__int64)(v1006);
    *(__int64*)((char*)(v1040) + 24) = (__int64)(v1051);
    v1053 = (__int64)(*(__int64*)((char*)(v1006)));
    v1054 = (__int64)(v1007);
    *(float*)((char*)(v1053)) = (float)(v1009);
    v1055 = (__int64)((__int64)&a1);
    FUN_1424feb40((__int64)(v1054), (__int64)(v1055), (__int64)(v1052));
    v1027 = (unsigned int)((unsigned int)(v1049));
    L1424fc90a:;
    return (int)((int)(v1027));
}
}   // namespace f4m_1424fc820
