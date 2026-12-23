// src/f4staging/f4blk_140780000_0_f5_mbsscraparray-bstarray-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>
#include <intrin.h>

// @f4 0x140780c10
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140780c10 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// NiPoint3::ZERO
extern NiPoint3 DAT_145c08da0;

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    void* pHeapData;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return bLocal ? (void*)&pHeapData : pHeapData; }

    char cLocalRest[N - sizeof(void*)];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* oldPtr = pPtr;
        if (oldPtr) {
            oldPtr->DecRef();
        }
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* newPtr = other.pPtr;
        T* oldPtr = pPtr;
        if (newPtr != oldPtr) {
            if (newPtr) {
                newPtr->IncRef();
            }
            pPtr = newPtr;
            if (oldPtr) {
                oldPtr->DecRef();
            }
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

class BSPathingAvoidNodeArray {
public:
    float ComputeCenter(const NiPoint3& point, NiPoint3& center) const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;                         // +0x08
    uint32_t unk0C;
    NiPoint3 Start;                        // +0x10
    uint32_t unk1C;
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90;
    BSPathingAvoidNodeArray* pAvoidNodes;  // +0x98
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0;
    uint32_t unkD8;
    uint8_t ucFlags;                       // +0xDC
    uint64_t unkE0, unkE8, unkF0, unkF8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158;
    uint64_t unk160, unk168, unk170;
};

class PathingRequestClosePoint : public BSPathingRequest {
public:
    float fMinRadius;                      // +0x178
    float fMaxRadius;                      // +0x17C
};

class BSNavmeshTriangle {
public:
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t unk10;
    uint16_t usFlags;                      // +0x14
    uint16_t usCoverFlags;
};

template <class T>
class BSNavmeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* GetAt(uint32_t index) const { return &((T*)data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID() const;

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
    const BSNavmeshTriangle* GetTriangle(uint16_t index) const { return (const BSNavmeshTriangle*)Triangles.data + index; }

    long refCount;                         // +0x08
    BSNavmeshArray<NiPoint3> Vertices;     // +0x10
    BSNavmeshArray<BSNavmeshTriangle> Triangles;   // +0x28
};

struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(BSNavmesh* navmesh, uint16_t triangle) : pNavMesh(navmesh), usTriangle(triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        return *this;
    }
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(BSNavmesh* navmesh, uint32_t triangle)
        : BSFastNavmeshTriHandle(navmesh, (uint16_t)triangle)
    {
    }

    NiPoint3 Location;
};

inline uint32_t MakeNodeKey(const BSFastNavmeshTriHandle& handle) { const uint16_t triangle = handle.usTriangle; return (handle.pNavMesh->GetID() << 16) | triangle; }

struct BSFastNavmeshEdgeHandle;
class BSNavmeshInfo;

namespace BSRandom {
float Float(float min, float max);
}

class ExpiredNavmeshesAutoReadLock {
public:
    ExpiredNavmeshesAutoReadLock();
    ~ExpiredNavmeshesAutoReadLock();
};

class BSPathing {
public:
    virtual ~BSPathing();
    virtual void Unk01();
    virtual void Unk02();
    virtual void GetAllLoadedInfos(BSScrapArray<const BSNavmeshInfo*>& infos);
};

// BSPathing::pInstanceS
extern BSPathing* DAT_1458ceb18;

extern SettingT<INISettingCollection> fPreferredTriangleMultiplierSC;

template <>
BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> >::~BSTArray();

class NavmeshSearchClosePointFilters {
public:
    NavmeshSearchClosePointFilters(const BSPathingRequest& request, const BSScrapArray<const BSNavmeshInfo*>& infos);

    void* unk00;
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> > Navmeshes;   // +0x08
    BSTArray<void*, BSTSmallArrayHeapAllocator<64> > unk118;   // +0x118
    void* unk168;
    void* unk170;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // +0x178
    void* unk180;
    void* unk188;
};

template <class NODE, class LINK>
class AStarNode;

template <class NODE, class LINK, int HEAPS>
class AStarSearch {
public:
    virtual ~AStarSearch();

    template <class Allocator>
    bool Search(BSTArray<NODE, Allocator>& nodes, BSTArray<LINK, Allocator>& links, bool flag);
    AStarNode<NODE, LINK>* AddNode(unsigned __int64 key, const NODE& node, float cost, float heuristic);

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
    uint64_t unk108, unk110, unk118;
    AStarNode<NODE, LINK>* pStartNode;     // +0x120
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
};

class NavMeshSearchClosePoint : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
    bool BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSFastNavmeshTriLocation& arStartNode, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray);

    BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> spCurrentRequest;   // +0x168
    BSFastNavmeshTriLocation StartNode;    // +0x170
    float fMinDistance;                    // +0x190
    NiPoint3 Origin;                       // +0x194
    NiPoint3 Result;                       // +0x1A0
    NiPoint3 AvoidNodeCenter;              // +0x1AC
    float fDistanceUpperBound;             // +0x1B8
    NavmeshSearchClosePointFilters* pFilters;   // +0x1C0
    bool bAllowWater;                      // +0x1C8
};

static_assert(offsetof(NavMeshSearchClosePoint, spCurrentRequest) == 0x168, "");
static_assert(offsetof(NavMeshSearchClosePoint, bAllowWater) == 0x1C8, "");
static_assert(offsetof(PathingRequestClosePoint, fMinRadius) == 0x178, "");
static_assert(offsetof(BSPathingRequest, ucFlags) == 0xDC, "");
static_assert(offsetof(BSPathingRequest, pAvoidNodes) == 0x98, "");
static_assert(offsetof(NavmeshSearchClosePointFilters, spRequest) == 0x178, "");
static_assert(offsetof(BSNavmesh, Triangles) == 0x28, "");

// src: PC_PDB_2019 0x140780c10
bool NavMeshSearchClosePoint::BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount>& aspRequest, const BSFastNavmeshTriLocation& arStartNode, BSScrapArray<BSFastNavmeshTriLocation>& arReturnNodeArray, BSScrapArray<BSFastNavmeshEdgeHandle>& arReturnLinkArray)
{
    if ((aspRequest->ucFlags & 1) || (aspRequest->ucFlags & 2) || (aspRequest->ucFlags & 4)) {
        spCurrentRequest = aspRequest;
        StartNode = arStartNode;
        fMinDistance = BSRandom::Float(aspRequest->fMinRadius, aspRequest->fMaxRadius);
        NiPoint3 startPoint = aspRequest->Start;
        NiPoint3& avoidCenter = AvoidNodeCenter; // Q14: the avoid centre under a short name, kept for the bytes (the PDB lists no such local)
        avoidCenter = NiPoint3::ZERO;
        fDistanceUpperBound = 0.0f;
        const BSPathingAvoidNodeArray* avoidNodes = spCurrentRequest->pAvoidNodes; // Q14: the avoid array pointer, kept for the bytes (the PDB lists no such local)
        if (avoidNodes) {
            fDistanceUpperBound = avoidNodes->ComputeCenter(startPoint, avoidCenter);
        }
        BSNavmesh* __restrict navmesh = arStartNode.pNavMesh; // Q14: the start triangle's navmesh, kept for the bytes (the PDB lists no such local)
        uint32_t triangleIndex = arStartNode.usTriangle; // Q14: the start triangle index, kept for the bytes (the PDB lists no such local)
        const NiPoint3* vertices = (const NiPoint3*)navmesh->Vertices.data; // Q14: the navmesh vertex array, kept for the bytes (the PDB lists no such local)
        const BSNavmeshTriangle* corners = navmesh->Triangles.GetAt(triangleIndex); // Q14: the start triangle, kept for the bytes (the PDB lists no such local)
        const uint16_t firstIndex = corners->Vertices[0]; // Q14: the first vertex index, kept for the bytes (the PDB lists no such local)
        BSFastNavmeshTriLocation startNode(navmesh, triangleIndex);
        const BSNavmeshTriangle* triangleArray = (const BSNavmeshTriangle*)arStartNode.pNavMesh->Triangles.data; // Q14: the triangle array, kept for the bytes (the PDB lists no such local)
        NiPoint3 center = vertices[firstIndex]; // Q14: the triangle centre, kept for the bytes (the PDB lists no such local)
        center += vertices[corners->Vertices[1]];
        center += vertices[corners->Vertices[2]];
        center *= 0.333333f;
        const BSNavmeshTriangle* triangle = triangleArray + (uint16_t)triangleIndex; // Q14: the start triangle pointer, kept for the bytes (the PDB lists no such local)
        const uint8_t requestFlags = spCurrentRequest->ucFlags; // Q14: a copy of the request flags, kept for the bytes (the PDB lists no such local)
        startNode.Location.x = center.x;
        startNode.Location.y = center.y;
        startNode.Location.z = center.z;
        bAllowWater = (requestFlags & 2) || (requestFlags & 8) || (triangle && (triangle->usFlags & 4));
        float heuristic = fDistanceUpperBound - (startNode.Location - avoidCenter).Length(); // Q14: the heuristic, kept for the bytes (the PDB lists no such local)
        if (heuristic > fDistanceUpperBound) {
            heuristic = fDistanceUpperBound;
        } else if (heuristic < 0.0f) {
            heuristic = 0.0f;
        }
        heuristic *= fPreferredTriangleMultiplierSC.uValue.f;
        AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* node = AddNode(MakeNodeKey(startNode), startNode, 0.0f, heuristic); // Q14: the added start node, kept for the bytes (the PDB lists no such local)
        if (!pStartNode) {
            pStartNode = node;
        }
        ExpiredNavmeshesAutoReadLock lockNavmeshes;
        BSScrapArray<const BSNavmeshInfo*> allLoadedInfos;
        DAT_1458ceb18->GetAllLoadedInfos(allLoadedInfos);
        NavmeshSearchClosePointFilters filters(*aspRequest, allLoadedInfos);
        pFilters = &filters;
        Search(arReturnNodeArray, arReturnLinkArray, true);
        pFilters = 0;
    }
    return arReturnNodeArray.size != 0;
}
}   // namespace f4m_140780c10
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
