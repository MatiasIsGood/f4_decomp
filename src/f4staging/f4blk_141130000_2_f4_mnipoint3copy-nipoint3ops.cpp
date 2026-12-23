// src/f4staging/f4blk_141130000_2_f4_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include <float.h>

// @f4 0x141132760
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141132760 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance;
extern uint8_t DAT_145a5cfb4;

template<class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

template<class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->data)[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(this->data)[aIndex]; }

    template<class A1, class A2>
    uint32_t Add(A1 aFirst, A2 aSecond);
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

struct BSNavmeshTriangle {
    bool IsTunnel() const { return ((uiFlags >> 6) & 1) != 0; }

    uint16_t usVertices[3];
    uint16_t usTriangles[3];
    float fHeight;
    uint32_t uiFlags;
    uint8_t ucFlags14;
    uint8_t ucExtra15;
    uint16_t usExtra16;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* apNavmesh) : pNavmesh(apNavmesh) {}
    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(BSNavmesh* apNavmesh) : BSFastNavmeshTriHandle(apNavmesh) {}
    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    BSFastNavmeshEdgeHandle() {
        pNavmesh = 0;
        usTriangle = 0xFFFF;
        uiEdge = 0xFFFF;
    }

    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther) {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        uiEdge = arOther.uiEdge;
    }

    uint32_t uiEdge;
};

class CombatNavmeshSearchNode {
public:
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, uint16_t ausTriangle, const NiPoint3& arLocation) {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        fCost = 0.0f;
        usData24 = 0;
        ucData26 = 0;
        ucFlags = 0;
    }

    CombatNavmeshSearchNode SetFlags(uint8_t aucFlags) {
        ucFlags = aucFlags;
        return *this;
    }

    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arOther) {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        Location = arOther.Location;
        fCost = arOther.fCost;
        usData24 = arOther.usData24;
        ucData26 = arOther.ucData26;
        ucFlags = arOther.ucFlags;
    }

    BSNavmesh* pNavmesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
    float fCost;
    uint16_t usData24;
    uint8_t ucData26;
    uint8_t ucFlags;
};

template<class TNode, class TEdge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    uint64_t iKey;
    AStarNode<TNode, TEdge>* pParentAStarNode;
    AStarNode<TNode, TEdge>** ppPrevNode;
    AStarNode<TNode, TEdge>* pNextNode;
};

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
};

template<class T, class Alloc, uint32_t PageSize>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[PageSize];
        Page* pNext;
    };

    struct PosBox {
        T* p;
    };

    struct Iterator {
        PosBox pos;
        Page* pPage;

        Iterator(const Iterator& arOther) : pos(arOther.pos), pPage(arOther.pPage) {}
        Iterator() : pPage(0) { pos.p = 0; }
        Iterator(T* apCurrent, Page* apPage) : pPage(apPage) { pos.p = apCurrent; }

        T& operator*() const { return *pos.p; }
        bool operator!=(const Iterator& arOther) const { return pos.p != arOther.pos.p; }
        Iterator& operator++() {
            ++pos.p;
            if (pos.p >= pPage->items + PageSize) {
                pPage = pPage->pNext;
                if (pPage) {
                    pos.p = pPage->items;
                }
            }
            return *this;
        }
    };

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurrentPage(0)
        , pCurrentPageEnd(0)
        , pEnd(0)
        , pBegin(0)
        , uiSize(0) {}

    ~BSTObjectArena();

    Iterator begin() const {
        return (pBegin == pEnd) ? end() : Iterator(pHead ? pBegin : 0, pHead);
    }

    Iterator end() const {
        T* pCur = pEnd;
        if (pCurrentPage && pCur >= pCurrentPage->items + PageSize) {
            if (pCurrentPage->pNext) {
                pCur = pCurrentPage->pNext->items;
            }
        }
        return Iterator(pCur, 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurrentPage;
    T* pCurrentPageEnd;
    T* pEnd;
    T* pBegin;
    uint32_t uiSize;
};

class Pathing;

template<>
struct BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> > >
    : public BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> >
    , public BSTSingletonSDMOpStaticBuffer<Pathing> {
private:
    static Pathing*& QInstancePtr() {
        static Pathing* pinstanceS;
        return pinstanceS;
    }

public:
    static Pathing* QInstance() { return QInstancePtr(); }
};

class Pathing {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc20() = 0;
    virtual void GetAllLoadedNavmeshes(
        BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>& arNavmeshes) = 0;

    static Pathing* QInstance() {
        return BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing> > >::QInstance();
    }
};

struct CombatSphereQuery {
    CombatSphereQuery(float afX, float afY, float afZ, float afRadius)
        : usUnk00(0)
        , ucUnk02(DAT_145a5cfb4)
        , ucUnk03(0)
        , fRadius(afRadius) {
        Center.x = afX;
        Center.y = afY;
        Center.z = afZ;
    }

    uint16_t usUnk00;
    uint8_t ucUnk02;
    uint8_t ucUnk03;
    NiPoint3 Center;
    float fRadius;
};

struct CheckLocationFunctor {
    CheckLocationFunctor(const CombatSphereQuery& arSphere) : pSphere(&arSphere) {}
    const CombatSphereQuery* pSphere;
};

int FUN_14111f670(void* apShapes, const CheckLocationFunctor& arFunctor);

class CombatPathingSearchArea {
public:
    __forceinline bool CheckSphere(const CombatSphereQuery& arSphere) const {
        return FUN_14111f670(const_cast<uint8_t*>(&ucShapes), CheckLocationFunctor(arSphere)) == 1;
    }

    __forceinline bool CheckLocation(float afX, float afY, float afZ, float afRadius) const {
        return CheckSphere(CombatSphereQuery(afX, afY, afZ, afRadius));
    }

    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    uint64_t unk00;
    uint64_t unk08;
    uint8_t ucShapes;
};

class CombatPathingRequest {
public:
    bool TestSearchFlag(uint32_t auiBit) const { return ((uiSearchFlags >> auiBit) & 1) != 0; }
    bool IsTunnelRestricted() const { return TestSearchFlag(4); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    BSPathingLocation StartLocation;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint16_t unkB8;
    uint16_t uiSearchFlags;
    uint32_t unkBC;
    float fActorRadius;
    uint32_t unkC4;
    uint64_t unkC8;
    uint64_t unkD0;
    struct ActorAttributes {
        uint32_t unk00;
        uint8_t ucTraversalFlags;
        uint8_t unk05;
        uint16_t unk06;
    } Attributes;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    CombatPathingSearchArea* pSearchArea;
};

class CombatNavmeshSearch {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyDistract {
public:
    bool IsPreferredLocation(const NiPoint3& arLocation) const {
        CombatPathingRequest* pReq = pSearch->pRequest;
        CombatPathingSearchArea* pArea = pReq->pSearchArea;
        return pArea && pArea->CheckPreferredLocation(arLocation, pReq->fActorRadius);
    }

    bool GetNodeConnections(
        const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    CombatNavmeshSearch* pSearch;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

template<class TBase>
class CombatPathingSearchPolicyTunnel : public TBase {
public:
    bool GetNodeConnections(
        const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    static bool CheckTraversal(const CombatPathingRequest& arRequest, uint8_t aucFlags) {
        const bool bGround = (aucFlags & 1) != 0;
        const bool bWater = ((aucFlags >> 2) & 1) != 0;
        const uint8_t ucReq = arRequest.Attributes.ucTraversalFlags;
        const bool bCanFly = ((ucReq >> 3) & 1) != 0;
        const bool bCanWalk = !((ucReq >> 4) & 1);
        const bool bCanSwim = ((ucReq >> 1) & 1) != 0;
        if ((aucFlags & 0x10) != 0 && !bCanFly) {
            return false;
        }
        if (bGround && !bCanWalk) {
            return false;
        }
        if (bWater && !bCanSwim && !bCanFly) {
            return false;
        }
        return true;
    }

    float fTunnelCost;
    bool bTunneled;
};

// src: PC_PDB_2019 0x141132760
template<>
bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract>::GetNodeConnections(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    if (!bTunneled && fTunnelCost < FLT_MAX && apNode->NodeData.pNavmesh->Triangles[apNode->NodeData.usTriangle].IsTunnel()) {
        CombatPathingRequest* pRequest = pSearch->pRequest;
        if (!pRequest->IsTunnelRestricted() || !((pRequest->StartLocation.uiFlags & 2u) > 0u)) {
            BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> navmeshArray;
            Pathing::QInstance()->GetAllLoadedNavmeshes(navmeshArray);

            typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator NavmeshIter;
            for (NavmeshIter it = navmeshArray.begin(), end = navmeshArray.end(); it != end; ++it) {
                struct IdxBox {
                    uint16_t v;
                } idx;
                for (idx.v = 0; idx.v < (*it)->Triangles.size; ++idx.v) {
                    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& sp = *it;
                    const BSNavmeshTriangle& rTriangle = sp->Triangles[idx.v];
                    BSNavmesh* pNavmesh = sp;
                    if (!rTriangle.IsTunnel()) {
                        continue;
                    }
                    if (pNavmesh == apNode->NodeData.pNavmesh && idx.v == apNode->NodeData.usTriangle) {
                        continue;
                    }

                    if (!CheckTraversal(*pRequest, rTriangle.ucFlags14)) {
                        continue;
                    }

                    const NiPoint3* pVertices = &pNavmesh->Vertices[0];
                    const BSNavmeshTriangle& rCenterTriangle = pNavmesh->Triangles[idx.v];
                    BSFastNavmeshTriLocation triangleLocation(pNavmesh);
                    const NiPoint3& kV0 = pVertices[(&rCenterTriangle.usVertices[0])[0]];
                    (&triangleLocation.usTriangle)[0] = idx.v;

                    NiPoint3 kCenter = kV0;
                    kCenter += pVertices[rCenterTriangle.usVertices[1]];
                    kCenter += pVertices[rCenterTriangle.usVertices[2]];
                    kCenter *= 0.333333f;
                    triangleLocation.Location = kCenter;

                    if (pRequest->IsTunnelRestricted()) {
                        float dx = kCenter.x - pRequest->StartLocation.Location.x;
                        float dy = kCenter.y - pRequest->StartLocation.Location.y;
                        float dz = kCenter.z - pRequest->StartLocation.Location.z;
                        float fDistSq = dy * dy + dx * dx + dz * dz;
                        if (fDistSq >= fCombatPathingTunnelHavokSearchDistance.Float() * fCombatPathingTunnelHavokSearchDistance.Float()) {
                            continue;
                        }
                    }

                    if (pRequest->pSearchArea && !pRequest->pSearchArea->CheckLocation(kCenter.x, kCenter.y, kCenter.z, pRequest->fActorRadius)) {
                        continue;
                    }

                    arConnectionArray.Add(
                        CombatNavmeshSearchNode(pNavmesh, idx.v, kCenter).SetFlags(IsPreferredLocation(triangleLocation.Location) ? 4 : 0),
                        BSFastNavmeshEdgeHandle());
                }
            }
        }
        bTunneled = true;
    }

    return CombatPathingSearchPolicyDistract::GetNodeConnections(apNode, arConnectionArray);
}
}   // namespace f4m_141132760
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141132c40
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141132c40 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141132c40 (function name, parameters, locals navmeshArray and triangleLocation)
// The layouts of the search request, navmesh and search node below are private stand-ins: unknown members are named
// by their offsets.

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    template <class T1, class T2>
    unsigned int Add(T1 aArg1, T2 aArg2);

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const;

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];      // 00
    unsigned short Triangles[3];     // 06
    unsigned int unknown0c;          // 0c
    bool IsFound() const { return ((uiFlags >> 6) & 1) != 0; }
    bool IsWater() const { return (ucTraversalFlags & 1) != 0; }
    bool IsDoor() const { return ((ucTraversalFlags >> 2) & 1) != 0; }
    bool IsPreferred() const { return (ucTraversalFlags & 0x10) != 0; }

    unsigned int uiFlags;            // 10
    unsigned char ucTraversalFlags;  // 14
    unsigned char unknown15;
    unsigned short unknown16;
};

class BSNavmesh
{
public:
    unsigned __int64 unknown00;
    unsigned __int64 unknown08;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;            // 10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;  // 28
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();
    void* pScrapHeap;
};

struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
};

template <class T, class TAllocator, unsigned int PageCapacity>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[PageCapacity * sizeof(T)];
        Page* pNext;
    };

    struct Iterator
    {
        struct PosBox { T* p; };
        Iterator(const Iterator& other) : pCurrPos(other.pCurrPos), pCurrPage(other.pCurrPage) {}
        Iterator(T* apPos, Page* apPage) : pCurrPage(apPage) { pCurrPos.p = apPos; }

        bool operator!=(const Iterator& arOther) const { return pCurrPos.p != arOther.pCurrPos.p; }

        Iterator& operator++()
        {
            ++pCurrPos.p;
            if (pCurrPos.p >= reinterpret_cast<T*>(pCurrPage->cBuffer + sizeof(pCurrPage->cBuffer)))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos.p = reinterpret_cast<T*>(pCurrPage);
            }
            return *this;
        }

        T& operator*() { return *pCurrPos.p; }

        PosBox pCurrPos;
        Page* pCurrPage;
    };

    static const char* PageEnd(const Page* apPage) { return apPage->cBuffer + sizeof(apPage->cBuffer); }

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    Iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos
            ? Iterator(end().pCurrPos.p, 0)
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= const_cast<char*>(PageEnd(pCurr)))
        {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = reinterpret_cast<char*>(pNext);
        }
        return Iterator(reinterpret_cast<T*>(pPos), pCurr);
    }

    Page* pHead;         // 08
    Page** ppTail;       // 10
    Page* pCurr;         // 18
    Page* pAvail;        // 20
    char* pCurrAddPos;   // 28
    char* pCurrHeadPos;  // 30
    unsigned int Size;   // 38
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

class Pathing
{
public:
    virtual void unknown00();
    virtual void unknown01();
    virtual void unknown02();
    virtual void unknown03();
    virtual void unknown04();
    virtual void GetLoadedNavmeshes(NavmeshArena& arNavmeshArray);
};

extern Pathing* DAT_1458cd038;
extern float DAT_142c48d68;
extern float DAT_1437248f0;
extern unsigned char DAT_145a5cfb4;

namespace CombatMathUtilities
{
struct GenericShape;
}

struct LocationQuery
{
    unsigned short usUnknown00;   // 00
    unsigned char ucShapeType;    // 02
    unsigned char ucUnknown03;    // 03
    NiPoint3 Location;            // 04
    float fRadius;                // 10
};

class lambda_65d78d845d16d96f17746701a962be3a
{
public:
    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& arShape) const;

    const LocationQuery& rQuery;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiAllocSize;
    unsigned int uiUsingInternalBuffer;
    void* pBuffer;
    unsigned char InternalBufferExtension[N];
};

BSContainer::ForEachResult FUN_14111f670(
    const BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >* apShapes,
    lambda_65d78d845d16d96f17746701a962be3a* apFunctor);

class CombatPathingSearchArea
{
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;

    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const
    {
        LocationQuery query;
        query.usUnknown00 = 0;
        query.ucShapeType = DAT_145a5cfb4;
        query.ucUnknown03 = 0;
        query.Location = arLocation;
        query.fRadius = afRadius;
        lambda_65d78d845d16d96f17746701a962be3a functor = { query };
        return FUN_14111f670(&ShapesA, &functor) == BSContainer::Continue;
    }

    unsigned __int64 unknown00;
    unsigned __int64 unknown08;
    BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > ShapesA;   // 10
};

class CombatPathingRequest
{
public:
    bool QUseRadius() const { return ((usFlagsBA >> 4) & 1) != 0; }
    // Q14: the unsigned greater-than form gives the original's ja branch
    bool QExcludeTunnels() const { return (ucFlags82 & 2) > 0; }

    unsigned char unknown00[0x58];
    NiPoint3 Location;                    // 58
    unsigned char unknown64[0x1e];
    unsigned char ucFlags82;              // 82
    unsigned char unknown83[0x37];
    // Q14: a 16-bit flags field gives the original's byte load, shift and bit test (a byte field folds into one test)
    unsigned short usFlagsBA;             // ba
    unsigned char unknownbc[4];
    float fRadius;                        // c0
    unsigned char unknownc4[0x18];
    unsigned char ucTraversalFlags;       // dc
    unsigned char unknowndd[0x7b];
    CombatPathingSearchArea* pSearchArea; // 158
};

class CombatPathingSearch
{
public:
    unsigned char unknown00[0x170];
    CombatPathingRequest* pRequest;       // 170
};

struct NavmeshTriangleLocation
{
    BSNavmesh* pNavmesh;          // 00
    unsigned short usTriangle;    // 08
    unsigned short unknown0a;
    unsigned int unknown0c;
    NiPoint3 Location;            // 10
};

class CombatNavmeshSearchNode
{
public:
    CombatNavmeshSearchNode(BSNavmesh* apNavmesh, unsigned short ausTriangle, const NiPoint3& arLocation)
    {
        pNavmesh = apNavmesh;
        usTriangle = ausTriangle;
        Location = arLocation;
        fCost = 0.0f;
        usUnknown24 = 0;
        ucUnknown26 = 0;
        ucFlags = 0;
    }
    CombatNavmeshSearchNode SetFlags(unsigned char aucFlags) { ucFlags = aucFlags; return *this; }
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& arOther)
    {
        pNavmesh = arOther.pNavmesh;
        usTriangle = arOther.usTriangle;
        Location = arOther.Location;
        fCost = arOther.fCost;
        usUnknown24 = arOther.usUnknown24;
        ucUnknown26 = arOther.ucUnknown26;
        ucFlags = arOther.ucFlags;
    }

    BSNavmesh* pNavmesh;          // 00
    unsigned short usTriangle;    // 08
    unsigned short unknown0a;
    unsigned int unknown0c;
    NiPoint3 Location;            // 10
    unsigned int unknown1c;
    float fCost;                  // 20
    unsigned short usUnknown24;   // 24
    unsigned char ucUnknown26;    // 26
    unsigned char ucFlags;        // 27
};

struct BSFastNavmeshEdgeHandle
{
    BSFastNavmeshEdgeHandle() : pNavmesh(0), usTriangle(0xffff), uiEdge(0xffff) {}
    BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arOther)
        : pNavmesh(arOther.pNavmesh), usTriangle(arOther.usTriangle), uiEdge(arOther.uiEdge) {}

    BSNavmesh* pNavmesh;          // 00
    unsigned short usTriangle;    // 08
    unsigned short unknown0a;
    unsigned int unknown0c;
    unsigned int uiEdge;          // 10
};

template <class TNode, class TEdge>
class AStarNode
{
public:
    float fCost;          // 00
    float fHeuristic;     // 04
    TNode NodeData;       // 08
    TEdge ParentLink;     // 30
};

class CombatPathingSearchPolicyFlank
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    CombatPathingRequest* GetRequest() const { return pSearch->pRequest; }

    bool IsPreferredLocation(const NiPoint3& arLocation) const
    {
        CombatPathingRequest* pRequest = GetRequest();
        CombatPathingSearchArea* pSearchArea = pRequest->pSearchArea;
        return pSearchArea && pSearchArea->CheckPreferredLocation(arLocation, pRequest->fRadius);
    }

    CombatPathingSearch* pSearch;   // 00
    unsigned __int64 unknown08;
    unsigned __int64 unknown10;
    unsigned __int64 unknown18;
    unsigned __int64 unknown20;
    unsigned __int64 unknown28;
    unsigned __int64 unknown30;
    unsigned __int64 unknown38;
    unsigned __int64 unknown40;
    unsigned __int64 unknown48;
    unsigned __int64 unknown50;
};

template <class TPolicy>
class CombatPathingSearchPolicyTunnel : public TPolicy
{
public:
    bool GetNodeConnections(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
        BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray);

    float fTunnelCost;   // 58
    bool bTunneled;      // 5c
};

struct IdxBox { unsigned short v; };
static bool CheckTraversal(const CombatPathingRequest& arRequest, unsigned char aucFlags)
{
    unsigned char ucTraversal = arRequest.ucTraversalFlags;
    bool bCanUsePreferred = ((ucTraversal >> 3) & 1) != 0;
    bool bAllowWater = ((ucTraversal >> 4) & 1) == 0;
    bool bCanUseDoors = ((ucTraversal >> 1) & 1) != 0;
    bool bWater = (aucFlags & 1) != 0;
    bool bDoor = ((aucFlags >> 2) & 1) != 0;
    if ((aucFlags & 0x10) != 0 && !bCanUsePreferred)
        return false;
    if (bWater && !bAllowWater)
        return false;
    if (bDoor && !bCanUseDoors && !bCanUsePreferred)
        return false;
    return true;
}

// src: PC_PDB_2019 0x141132c40
template <>
bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyFlank>::GetNodeConnections(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode,
    BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> >& arConnectionArray)
{
    if (!bTunneled && fTunnelCost < DAT_142c48d68)
    {
        BSNavmesh* pNodeNavmesh = apNode->NodeData.pNavmesh;
        if (pNodeNavmesh->Triangles[apNode->NodeData.usTriangle].IsFound())
        {
            CombatPathingRequest* pRequest = GetRequest();
            if (!(pRequest->QUseRadius() && pRequest->QExcludeTunnels()))
            {
                NavmeshArena navmeshArray;
                DAT_1458cd038->GetLoadedNavmeshes(navmeshArray);
                for (NavmeshArena::Iterator it = navmeshArray.begin(), itEnd = navmeshArray.end(); it != itEnd; ++it)
                {
                    IdxBox idx;
                    for (idx.v = 0; idx.v < (*it)->Triangles.size; ++idx.v)
                    {
                        BSTSmartPointer<BSNavmesh>& sp = *it;
                        BSNavmeshTriangle& rTriangle = sp->Triangles[idx.v];
                        BSNavmesh* pNavmesh = sp;
                        if (!rTriangle.IsFound())
                            continue;
                        if (pNavmesh == apNode->NodeData.pNavmesh && idx.v == apNode->NodeData.usTriangle)
                            continue;

                        if (!CheckTraversal(*pRequest, rTriangle.ucTraversalFlags))
                            continue;

                        const BSNavmeshTriangle& rCenterTriangle = pNavmesh->Triangles[idx.v];
                        const NiPoint3* pVertices = static_cast<const NiPoint3*>(pNavmesh->Vertices.data);
                        NavmeshTriangleLocation triangleLocation;
                        triangleLocation.pNavmesh = pNavmesh;
                        const NiPoint3& kV0 = pVertices[rCenterTriangle.Vertices[0]];
                        triangleLocation.usTriangle = idx.v;
                        NiPoint3 kCenter = kV0;
                        kCenter += pVertices[rCenterTriangle.Vertices[1]];
                        kCenter += pVertices[rCenterTriangle.Vertices[2]];
                        kCenter *= 0.333333f;
                        triangleLocation.Location = kCenter;

                        if (pRequest->QUseRadius())
                        {
                            NiPoint3 kDelta = kCenter - pRequest->Location;
                            if (kDelta * kDelta >= DAT_1437248f0 * DAT_1437248f0)
                                continue;
                        }

                        if (pRequest->pSearchArea && !pRequest->pSearchArea->CheckLocation(kCenter, pRequest->fRadius))
                            continue;

                        arConnectionArray.Add(
                            CombatNavmeshSearchNode(pNavmesh, idx.v, kCenter).SetFlags(IsPreferredLocation(triangleLocation.Location) ? 4 : 0),
                            BSFastNavmeshEdgeHandle());
                    }
                }
            }
            bTunneled = true;
        }
    }
    return CombatPathingSearchPolicyFlank::GetNodeConnections(apNode, arConnectionArray);
}
}   // namespace f4m_141132c40
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
