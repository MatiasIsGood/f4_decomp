// src/f4staging/f4blk_142520000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142520750
namespace f4m_142520750 {
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class NiPoint3;
struct FindTriangleForLocationFilter;

class BSPathingLocation {
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter&);
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    bool HasNavMeshData() const;

    enum FacingMode { kFaceAngle = 1 };
    union FacingFlags {
        uint8_t value;
        struct {
            uint8_t mode : 2;
            uint8_t options : 6;
        } bits;
    };

    void SetFacingMode(FacingMode mode) { facing.bits.mode = mode; }

    float position[3];
    const BSNavmeshInfo* primaryNavmesh;
    const BSNavmeshInfo* secondaryNavmesh;
    BSPathingCell* cell;
    uint16_t triangleIndex;
    uint8_t navmeshFlags;
    FacingFlags facing;
};

class BSPathingStart : public BSPathingLocation {
public:
    void SetLocation(const BSPathingLocation& location) {
        const uint8_t facingFlags = facing.value;
        BSPathingLocation::operator=(location);
        facing.value = facingFlags;
    }

    float facingAngle;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(uint8_t traversalFlags, float maxRise, float maxDrop);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    float maxRise;
    float maxDrop;
    uint8_t traversalFlags;
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationTraversableFilter {
    FindTriangleForLocationWaterFilter(float waterHeight, uint8_t traversalFlags, float maxRise, float maxDrop);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    float waterHeight;
    bool allowSwimming;
};

class BSPathingCellManager {
    // The base interface entries before GetWaterHeight are not used here.
    virtual void UnmappedSlot0() = 0;
    virtual void UnmappedSlot1() = 0;
    virtual void UnmappedSlot2() = 0;
    virtual void UnmappedSlot3() = 0;
    virtual void UnmappedSlot4() = 0;
    virtual void UnmappedSlot5() = 0;
    virtual void UnmappedSlot6() = 0;
    virtual void UnmappedSlot7() = 0;
    virtual void UnmappedSlot8() = 0;

public:
    virtual float GetWaterHeight(const BSPathingLocation&) const = 0;
};

extern BSPathingCellManager* DAT_145a060e0;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class ScopedPathingMemoryContext {
public:
    ScopedPathingMemoryContext() : savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = kPathing; }
    ~ScopedPathingMemoryContext() { DAT_146a8c9c0 = savedContext; }

private:
    enum { kPathing = 74 };
    uint32_t savedContext;
};

class IPathBuilderTracker {
public:
    void Message(const char*, ...);
    void MessageWithPathingLocation(const BSPathingLocation&, const char*, ...);
};

class NullPathBuilderTracker : public IPathBuilderTracker {};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

void FUN_1425204f0(IPathBuilderTracker*, const char*, ...);

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    IPathBuilderTracker& GetPathBuilderTracker() const;

    struct OptionalStarts : BSTArrayHeapAllocator, BSTArrayBase {
        BSPathingStart& Back() const { return static_cast<BSPathingStart*>(data)[size - 1]; }
        void PopBack() {
            Back().~BSPathingStart();
            --size;
        }
    };

    uint32_t intrusiveRefCount;
    BSPathingStart start;
    float startParameters[4];
    BSPathingLocation destination;
    uint8_t destinationAndActorParameters[0x32];
    uint16_t searchFlags;
    uint8_t smoothingParameters[0x20];
    uint8_t traversalFlags;
    uint8_t avoidanceParameters[0x43];
    OptionalStarts optionalStarts;

    bool SnapDestinationToNavmesh() const {
        const unsigned int snapDestinationBit = 10;
        return ((searchFlags >> snapDestinationBit) & 1) != 0;
    }
};

class BSPathingSolution {
public:
    uint32_t intrusiveRefCount;
    uint8_t virtualPathStorage[0x7c];
    uint32_t virtualNodeCount;
    uint8_t detailedPathStorage[0x28];
    bool allowPartialPath;
};

class BSPathBuilder {
public:
    virtual ~BSPathBuilder();
    virtual bool BuildPath();

private:
    bool BuildHighLevelPath(const BSNavmeshInfo*, const BSNavmeshInfo*);
    bool BuildDetailedPath(uint32_t);

    static IPathBuilderTracker& GetTracker(const BSPathingRequest* pathRequest) {
        if (pathRequest) {
            return pathRequest->GetPathBuilderTracker();
        }
        return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

    BSPathingLocation origin;
    BSPathingRequest* request;
    BSPathingSolution* solution;
};

static_assert(sizeof(BSPathingLocation) == 0x30, "pathing location layout");
static_assert(sizeof(BSPathingStart) == 0x38, "optional path start layout");
static_assert(sizeof(FindTriangleForLocationTraversableFilter) == 0x18, "traversal filter layout");
static_assert(sizeof(FindTriangleForLocationWaterFilter) == 0x20, "water filter layout");

// src: PC_PDB_2019 0x142520750
bool BSPathBuilder::BuildPath() {
    ScopedPathingMemoryContext memoryContext;
    bool builtPath = false;

    if (request && solution) {
        origin.ClearTriangleData();
        request->destination.ClearTriangleData();

        const float maxDrop = 64.0f;
        const uint8_t originTraversalFlags = request->traversalFlags;
        const float originWaterHeight = DAT_145a060e0->GetWaterHeight(origin);
        FindTriangleForLocationWaterFilter originFilter(originWaterHeight, originTraversalFlags, 0.0f, maxDrop);

        const uint8_t destinationTraversalFlags = request->traversalFlags;
        const float destinationWaterHeight = DAT_145a060e0->GetWaterHeight(request->destination);
        FindTriangleForLocationWaterFilter destinationFilter(
            destinationWaterHeight, destinationTraversalFlags, 0.0f, maxDrop);

        if (solution->virtualNodeCount == 0) {
            const BSNavmeshInfo* originNavmesh = nullptr;
            const BSNavmeshInfo* destinationNavmesh = nullptr;

            GetTracker(request).Message("Building New Path");
            GetTracker(request).MessageWithPathingLocation(origin, "Request Origin: ");
            BSPathingRequest* destinationRequest = request;
            GetTracker(destinationRequest).MessageWithPathingLocation(
                destinationRequest->destination, "Request Destination: ");
            GetTracker(request).Message("Resolving Navmesh Infos");

            if (origin.ResolveNavMeshInfo(originFilter)) {
                originNavmesh = origin.GetBestNavMeshInfo();
            }
            while (!origin.HasNavMeshData() && request->optionalStarts.size > 0) {
                request->start.SetLocation(request->optionalStarts.Back());
                origin = request->optionalStarts.Back();
                if (request->optionalStarts.Back().facing.bits.mode == BSPathingLocation::kFaceAngle) {
                    BSPathingRequest* currentRequest = request;
                    currentRequest->start.facingAngle = currentRequest->optionalStarts.Back().facingAngle;
                    currentRequest->start.SetFacingMode(BSPathingLocation::kFaceAngle);
                }
                request->optionalStarts.PopBack();

                if (origin.ResolveNavMeshInfo(originFilter)) {
                    originNavmesh = origin.GetBestNavMeshInfo();
                }
            }

            if (request->SnapDestinationToNavmesh()) {
                FindTriangleForLocationTraversableFilter closestFilter(request->traversalFlags, 0.0f, maxDrop);
                request->destination.ResolveToClosestNavmeshAndTriangle(closestFilter);
            }
            if (request->destination.ResolveNavMeshInfo(destinationFilter)) {
                destinationNavmesh = request->destination.GetBestNavMeshInfo();
            }

            GetTracker(request).MessageWithPathingLocation(origin, "Request Origin: ");
            destinationRequest = request;
            GetTracker(destinationRequest).MessageWithPathingLocation(
                destinationRequest->destination, "Request Destination: ");

            builtPath = BuildHighLevelPath(originNavmesh, destinationNavmesh) && solution->virtualNodeCount > 1;
            if (!builtPath) {
                if (request) {
                    FUN_1425204f0(&request->GetPathBuilderTracker(), "Cannot build High-level path");
                } else {
                    FUN_1425204f0(&BSTSingletonImplicit<NullPathBuilderTracker>::QInstance(),
                                  "Cannot build High-level path");
                }
            }
        } else if (solution->virtualNodeCount > 1) {
            origin.ResolveNavMeshInfo(originFilter);
            request->destination.ResolveNavMeshInfo(destinationFilter);
            builtPath = true;
        } else {
            solution->allowPartialPath = false;
        }

        if (builtPath || solution->allowPartialPath) {
            GetTracker(request).Message("Building Detailed Path");
            const bool builtDetailedPath = BuildDetailedPath(0);
            builtPath = builtPath && builtDetailedPath;
        }
    }
    return builtPath;
}
}   // namespace f4m_142520750
