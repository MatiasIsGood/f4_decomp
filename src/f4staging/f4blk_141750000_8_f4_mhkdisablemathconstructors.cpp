// src/f4staging/f4blk_141750000_8_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141758020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141758020 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSimulationThreadContext;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpWorld;

struct CompareIslands {};
extern "C" void FUN_141759070(hknpDeactivatedIsland** pArr, int lo, int hi, CompareIslands cmp);
__forceinline void quickSortIslands(hknpDeactivatedIsland** pArr, int size, CompareIslands cmp) {
    if (size > 1) {
        FUN_141759070(pArr, 0, size - 1, cmp);
    }
}

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
    hknpBodyId() {}
    hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    int getIndex() const { return static_cast<int>(m_serialAndIndex); }
};

struct hknpMotionId {
    hkUint32 m_value;
    hknpMotionId() {}
    hknpMotionId(hkUint32 v) : m_value(v) {}
    int value() const { return static_cast<int>(m_value); }
};

class hkBitField {
public:
    hkUint32* m_words; // +0x00

    __forceinline bool get(int bitIndex) const {
        return ((m_words[bitIndex >> 5] >> (bitIndex & 0x1f)) & 1) != 0;
    }
};

struct hknpIdxRange {
    int m_start;       // +0x00
    int m_numElements; // +0x04
};

template<class T>
class hknpGrid {
public:
    T* m_cells;     // +0x00
    int m_numCells; // +0x08

    __forceinline int findCell(int globalIdx, int lo, int hi) const {
        --hi;
        while (lo <= hi) {
            int mid = (hi + lo) / 2;
            const hknpIdxRange& r = m_cells[mid];
            if (r.m_start > globalIdx) {
                hi = mid - 1;
            } else if (globalIdx < r.m_start + r.m_numElements) {
                return mid;
            } else {
                lo = mid + 1;
            }
        }
        return -1;
    }
};

class hkUnionFind {
public:
    int findRootOfNode(int i);
    hkResult assignGroups(hkArray<int, hkContainerHeapAllocator>& elementsPerGroup);
    hkResult sortByGroupId(const hkArray<int, hkContainerHeapAllocator>& elementsPerGroup,
                           hkArray<int, hkContainerHeapAllocator>& orderedElements) const;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    struct ReadLock {
        hknpThreadSafetyCheck& m_c;
        __forceinline ReadLock(hknpThreadSafetyCheck& c) : m_c(c) { m_c.acquireReadAccess(); }
        __forceinline ~ReadLock() { m_c.releaseReadAccess(); }
    };
};

class hknpBody {
public:
    char pad00[0x40];
    hkUint32 m_flags;                  // +0x40
    char pad44[0x64 - 0x44];
    hknpBodyId m_nextAttachedBodyId;   // +0x64
    hknpMotionId m_motionId;           // +0x68
    char pad6c[0x90 - 0x6c];
};

class hknpMotion {
public:
    char pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;  // +0x28
    int m_solverId;                    // +0x2c
    char pad30[0x3e - 0x30];
    hkUint8 m_cellIndex;               // +0x3e
    char pad3f[0x80 - 0x3f];
};

struct hknpDeactivationState {
    hkUint32 m_referencePosition;
    hkUint32 m_referenceOrientation;
    hkInt16 m_accumVelocityDiff;
    hkUint8 m_frameCounter;
    hkUint8 m_numDeactivationChecks;
    hkUint8 m_velocityScaleSquared[2];
    hkUint8 m_pad[2];
};

class hknpDeactivatedIsland {
public:
    __forceinline void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    __forceinline void operator delete(void* p) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpDeactivatedIsland));
    }

    char pad00[0x20];
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds; // +0x20
    char pad30[0x58 - 0x30];
    hkBool m_useExclusiveCacheRanges;                        // +0x58
    hkBool m_isMarkedForActivation;                          // +0x59
    char pad5a[0x60 - 0x5a];

    hknpDeactivatedIsland();
};

class hknpDeactivationManager {
public:
    hknpWorld* m_world;                                                  // +0x00
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates; // +0x08
    char pad18[0x48 - 0x18];
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;   // +0x48
    char pad58[0x68 - 0x58];
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands; // +0x68
    char pad78[0x94 - 0x78];
    int m_largeIslandSize;                                               // +0x94

    void deactivateIsland(const hknpSimulationThreadContext& tl, hknpDeactivatedIsland* island);
};

class hknpMotionManager {
public:
    void* m_bodyManager;                                  // +0x00
    const hknpMotion* m_motions;                          // +0x08
    char pad10[0x30 - 0x10];
    hkArray< hkArray<hknpMotionId> > m_activeMotionGrid;  // +0x30

    __forceinline hknpMotionId getMotionIdFromSolverId(int globalSolverId, const hknpGrid<hknpIdxRange>* grid, bool useIdxGrid) const {
        if (!useIdxGrid) {
            return m_activeMotionGrid[0][globalSolverId];
        }
        int cellIdx = grid->findCell(globalSolverId, 0, grid->m_numCells);
        int localIdx = globalSolverId - grid->m_cells[cellIdx].m_start;
        return m_activeMotionGrid[cellIdx][localIdx];
    }
};

class hknpWorld {
public:
    char pad00[0x20];
    const hknpBody* m_bodies;                             // +0x20
    char pad28[0xd8 - 0x28];
    hknpMotionManager m_motionManager;                    // +0xd8
    char pad118[0x4a0 - 0x118];
    hknpDeactivationManager* m_deactivationManager;       // +0x4a0
    char pad4a8[0x690 - 0x4a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;    // +0x690

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::ReadLock lock(m_threadSafetyCheck);
        return m_bodies[id.getIndex()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const {
        hknpThreadSafetyCheck::ReadLock lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }
};

class hknpDeactivationStepInfo {
public:
    hkUnionFind* m_unionFind; // +0x00
    void* m_buffer;           // +0x08
    char m_data[384];         // +0x10
    int m_numBodies;          // +0x190
    int m_numThreads;         // +0x194
    bool m_canAddEdges;       // +0x198

    void createDeactivatedIslands(const hknpSimulationThreadContext& tl,
                                  const hknpWorld& world,
                                  const hkBitField& solverVelOkToDeactivate,
                                  hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId,
                                  bool useIdxGrid);
};

void hknpDeactivationStepInfo::createDeactivatedIslands(
    const hknpSimulationThreadContext& tl,
    const hknpWorld& world,
    const hkBitField& solverVelOkToDeactivate,
    hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId,
    bool useIdxGrid)
{
    const hknpWorld& w = world;
    const hkBitField& velOk = solverVelOkToDeactivate;
    hknpDeactivationManager* dm = w.m_deactivationManager;
    hkInplaceArray<int, 5> forcedDeactivationRoots;
    if (dm->m_bodiesMarkedForDeactivation.getSize() != 0) {
        int numMarked = dm->m_bodiesMarkedForDeactivation.getSize();
        for (int i = 0; i < numMarked; ++i) {
            hknpBodyId bodyId = dm->m_bodiesMarkedForDeactivation[i];
            const hknpBody& body = w.getBody(bodyId);
            if (!(body.m_flags & 8)) {
                dm->m_bodiesMarkedForDeactivation.popBack();
            } else {
                const hknpMotion& motion = w.getMotion(body.m_motionId);
                int globalSolverId = motion.m_solverId;
                if (useIdxGrid) {
                    globalSolverId += cellIdxToGlobalSolverId->m_cells[motion.m_cellIndex].m_start;
                }
                int root = m_unionFind->findRootOfNode(globalSolverId);
                forcedDeactivationRoots.pushBack(root);
            }
        }
        dm->m_bodiesMarkedForDeactivation.clear();
    }

    hkInplaceArray<int, 256> islandSizes;
    m_unionFind->assignGroups(islandSizes);
    hkInplaceArray<int, 256> orderedGroups;
    m_unionFind->sortByGroupId(islandSizes, orderedGroups);

    const hkArray<hknpDeactivationState>& deactivationStates = w.m_deactivationManager->m_deactivationStates;
    int islandIdx = 0;
    int startIdx = 0;
    for (; islandIdx < islandSizes.getSize(); ++islandIdx) {
        int islandSize = islandSizes[islandIdx];
        bool forcedDeactivation = false;
        int firstNode = orderedGroups[startIdx];
        int numForced = forcedDeactivationRoots.getSize();
        for (int k = 0; k < numForced; ++k) {
            if (forcedDeactivationRoots[k] == firstNode) {
                forcedDeactivation = true;
                break;
            }
        }

        if (!forcedDeactivation) {
            for (int j = 0; j < islandSize; ++j) {
                if (!velOk.get(orderedGroups[startIdx + j])) {
                    goto next_island;
                }
            }
        } else {
            for (int j = 0; j < islandSize; ++j) {
                hknpMotionId motionId = w.m_motionManager.getMotionIdFromSolverId(orderedGroups[startIdx + j], cellIdxToGlobalSolverId, useIdxGrid);
                if (deactivationStates[motionId.value()].m_numDeactivationChecks == 0xff) {
                    goto next_island;
                }
            }
        }

        {
            hknpDeactivatedIsland* island = new hknpDeactivatedIsland();
            island->m_useExclusiveCacheRanges = (islandSize > w.m_deactivationManager->m_largeIslandSize);
            island->m_bodyIds.reserve(islandSize);
            for (int j = 0; j < islandSize; ++j) {
                hknpMotionId motionId = w.m_motionManager.getMotionIdFromSolverId(orderedGroups[startIdx + j], cellIdxToGlobalSolverId, useIdxGrid);
                const hknpMotion& motion = w.getMotion(motionId);
                hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
                hknpBodyId bodyId = firstBodyId;
                do {
                    const hknpBody& body = w.getBody(bodyId);
                    island->m_bodyIds.pushBack(bodyId);
                    bodyId = body.m_nextAttachedBodyId;
                } while (bodyId != firstBodyId);
            }
            w.m_deactivationManager->m_newlyDeactivatedIslands.pushBack(island);
        }
    next_island:
        startIdx += islandSizes[islandIdx];
    }

    int numNew = w.m_deactivationManager->m_newlyDeactivatedIslands.getSize();
    for (int i = 0; i < numNew; ++i) {
        hknpDeactivationManager* mgr = w.m_deactivationManager;
        mgr->deactivateIsland(tl, mgr->m_newlyDeactivatedIslands[i]);
    }
    hknpDeactivationManager* mgr = w.m_deactivationManager;
    quickSortIslands(mgr->m_newlyDeactivatedIslands.begin(), mgr->m_newlyDeactivatedIslands.getSize(), CompareIslands());
}
}   // namespace f4m_141758020
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
