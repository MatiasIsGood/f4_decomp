// src/f4staging/f4blk_1411e0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1411e3cf0
namespace f4m_1411e3cf0 {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T, class Allocator> class BSTArray;
class BSNavmeshInfo;
class BSPathingCell;

// Field names and offsets are from the PDB.
class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMesh, unsigned short ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arRhs);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// 0x28 bytes; the navmesh, triangle and point are what this function passes to BSPathingLocation (names are guesses).
struct BSNavmeshEdgeLocation {
    const BSNavmeshInfo* pNavMesh;
    unsigned short usTriangle;
    uint16_t uiUnknown0A;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    NiPoint3 Location;
};

class BSScrapArrayAllocator {
public:
    void* pScrapHeap;   // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayConstIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayConstIterator& operator++() { ++pEntry; return *this; }
    const T& operator*() const { return *pEntry; }

    const T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const T* GetData() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// 0x20 bytes; only the float at +4 is read here (passed as the first height to the pathing distance).
struct BSPathingActorAttributes {
    uint32_t uiUnknown00;   // meaning unknown
    float fUnknown04;       // meaning unknown; used as the actor's height
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

// Field offsets are from the PDB; the members before ActorAttributes are not used here.
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();

    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;   // Start
    uint64_t uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68;   // Start, Goal
    uint64_t uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;   // Goal
    uint64_t uiUnknownA0, uiUnknownA8, uiUnknownB0, uiUnknownB8;   // Restrictions, SearchParameters
    BSPathingActorAttributes ActorAttributes;
    uint64_t uiUnknownE0, uiUnknownE8, uiUnknownF0, uiUnknownF8;   // ActorAvoidanceParameters
    uint64_t uiUnknown100;   // spDefaultParameters
    uint64_t uiUnknown108, uiUnknown110, uiUnknown118;   // MeanderSettings
    uint64_t uiUnknown120, uiUnknown128, uiUnknown130;   // OptionalStartArray
    uint64_t uiUnknown138;   // the three path idle flags
};

// Field names and offsets are from the PDB; the members before fTargetHeight are not used here.
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t uiUnknown140;   // hActor
    int32_t iUnknown144;     // Flags
    float fTargetHeight;
};

// Field names and offsets are from the PDB.
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    uint64_t uiUnknown08;   // VirtualPathingNodes capacity
    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40;
    uint64_t uiUnknown48, uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    uint64_t uiUnknown80;   // VirtualPathingNodes size
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0;   // CurrentPathingNodes
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

class CombatUtilities {
public:
    static float CalculatePathingDistanceSquared(const NiPoint3& arFrom, const NiPoint3& arTo, float afFromHeight, float afToHeight);
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

class CombatPathBuilder : public IPathBuilder {
public:
    bool FindCloseLocation(const NiPoint3& arLocation, float afRadius, const NiPoint3& arStartLocation,
        const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, BSPathingLocation& arCloseLocation) const;

    BSTSmartPointer<CombatPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
};

extern const float DAT_142c48d68;   // read-only float constant FLT_MAX (real name unknown); read from memory each time
extern const float DAT_142c52e94;   // read-only float constant 10.0 (real name unknown); used as the goal height

// src: PC_PDB_2019 0x1411e3cf0
bool CombatPathBuilder::FindCloseLocation(const NiPoint3& arLocation, float afRadius, const NiPoint3& arStartLocation,
    const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, BSPathingLocation& arCloseLocation) const
{
    float fBestDistance = DAT_142c48d68;
    for (const BSNavmeshEdgeLocation& rEdge : arEdgeArray) {
        float fDeltaX = arStartLocation.x - rEdge.Location.x;
        float fDeltaY = arStartLocation.y - rEdge.Location.y;
        float fDeltaZ = arStartLocation.z - rEdge.Location.z;
        float fDistance = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
        if (fDistance < fBestDistance) {
            float fGoalHeight = spSolution->bRequestGoalUnused ? DAT_142c52e94 : spRequest->fTargetHeight;
            if (CombatUtilities::CalculatePathingDistanceSquared(rEdge.Location, arLocation,
                    spRequest->ActorAttributes.fUnknown04, fGoalHeight) < afRadius * afRadius) {
                arCloseLocation = BSPathingLocation(rEdge.Location, rEdge.pNavMesh, rEdge.usTriangle);
                fBestDistance = fDistance;
            }
        }
    }
    // true when some edge point was accepted
    return !(fBestDistance >= DAT_142c48d68);
}
}   // namespace f4m_1411e3cf0
