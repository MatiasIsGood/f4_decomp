// src/f4staging/f4blk_140630000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"

// @f4 0x140638cf0
namespace f4m_140638cf0 {
class hknpBSWorld;
class bhkWorld {
  public:
    char worldState[0x60];
    hknpBSWorld *spWorldNP;
};
class CellHfCollision {
  public:
    void CalcAabb(hkAabb &) const;
};
class ExtraDataList {
  public:
    CellHfCollision *GetCellHfCollision() const;
};
class TESObjectCELL {
  public:
    char formAndLocks[0x40];
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    ExtraDataList *spExtraList;
    bhkWorld *GetbhkWorld() const;
    bool GetMaxHeight(float &) const;
};
struct GridCell {
    bool IsAttached() const { return pCell && pCell->cCellState == 8; }
    TESObjectCELL *pCell;
};
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
class GridCellArray {
  public:
    char gridOrigin[0x10];
    unsigned int size;
    char gridAndAttachQueue[0x2c];
    class QueuedDetach {
      public:
        TESObjectCELL *pCell;
        unsigned long long detachData;
    };
    BSTArray<QueuedDetach, BSTArrayHeapAllocator> QueuedDetachA;
    GridCell *Get(unsigned int, unsigned int) const;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char bodyData[0x4c];
};
struct hknpBodyId {
    unsigned value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpBodyManager {
    void *m_world;
    void *m_motionManager;
    hkArray<hknpBody> m_bodies;
    char bodyState[0x40];
    unsigned m_peakBodyIndex;
    struct BodyIterator {
        const hknpBodyManager &manager;
        int index;
        BodyIterator(const hknpBodyManager &m) : manager(m), index(0) { next(); }
        void next() {
            while (++index <= static_cast<int>(manager.m_peakBodyIndex)) {
                if (manager.m_bodies[index].m_flags & 3)
                    return;
            }
            index = -1;
        }
        const hknpBody &getBody() const { return manager.m_bodies[index]; }
    };
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    char worldState[0x690 - 0x10 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    void getBodyAabb(hknpBodyId, hkAabb &) const;
    hknpBodyManager::BodyIterator getBodyIterator() {
        struct ReadAccess {
            hknpThreadSafetyCheck &check;
            ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
            ~ReadAccess() { check.releaseReadAccess(); }
        } access(m_threadSafetyCheck);
        return hknpBodyManager::BodyIterator(m_bodyManager);
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    char worldTail[0x6d0 - sizeof(hknpWorld)];
    bhkWorld *m_userData;
};
extern __declspec(thread) bool DAT_146a8d539;
extern void FUN_141d6d8d0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
class bhkWorldReadLock {
    hknpBSWorld *world;
    int mode;

  public:
    bhkWorldReadLock(bhkWorld *owner) : mode(0) {
        if (!DAT_146a8d539) {
            world = owner ? owner->spWorldNP : 0;
            if (world)
                FUN_141d6d8d0(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    ~bhkWorldReadLock() {
        if (world) {
            if (mode == 0)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};
extern const float DAT_142c4b1cc, DAT_142cbef50;
extern float DAT_1459db74c;
struct CellBoundUpdate {
    hkAabb &worldAabb;
    CellBoundUpdate(hkAabb &aabb) : worldAabb(aabb) {}
    __forceinline void operator()(TESObjectCELL *cell) const {
        CellHfCollision *collision = cell->spExtraList->GetCellHfCollision();
        if (collision)
            collision->CalcAabb(worldAabb);
        float height = 0;
        if (cell->GetMaxHeight(height)) {
            const float converted = height * DAT_1459db74c;
            worldAabb.m_max(2) = converted > worldAabb.m_max(2) ? converted : worldAabb.m_max(2);
        }
    }
};
// The queued detach visitor receives the same bound by reference as the grid walk.
extern BSContainer::ForEachResult FUN_140639790(BSTArray<GridCellArray::QueuedDetach, BSTArrayHeapAllocator> *,
                                                const CellBoundUpdate &);

class LoadedAreaBound : public NiRefObject {
    hkAabb LoadedBounds;
    TESObjectCELL *pCurrentCell;
    hknpBSWorld *pWorld;
    bool bRecomputeBounds;

  protected:
    bool GetBoundFromCell(TESObjectCELL *, GridCellArray *, hkAabb &);
};

// src: PC_PDB_2019 0x140638cf0
bool LoadedAreaBound::GetBoundFromCell(TESObjectCELL *apCell, GridCellArray *apCellGrid, hkAabb &arBound) {
    bhkWorld *world = apCell->GetbhkWorld();
    pWorld = world ? world->spWorldNP : 0;
    if (pWorld) {
        hkAabb worldAabb;
        worldAabb.setEmpty();
        if (apCell->sCellFlags & 1) {
            bhkWorldReadLock lock(pWorld->m_userData);
            hknpBodyManager::BodyIterator it = pWorld->getBodyIterator();
            for (; it.index != -1; it.next()) {
                unsigned flags = it.getBody().m_flags;
                if ((flags & 1) && !(flags & 16)) {
                    hkAabb bodyAabb;
                    hknpBodyId id = {static_cast<unsigned>(it.index)};
                    pWorld->getBodyAabb(id, bodyAabb);
                    worldAabb.includeAabb(bodyAabb);
                }
            }
        } else if (apCellGrid) {

            CellBoundUpdate cellBoundUpdate(worldAabb);
            CellBoundUpdate queuedUpdate = cellBoundUpdate;
            unsigned size = apCellGrid->size;
            for (unsigned x = 0; x < size; ++x) {
                for (unsigned y = 0; y < size; ++y) {
                    const GridCell &gridCell = *apCellGrid->Get(x, y);
                    TESObjectCELL *cell = gridCell.pCell;
                    if (gridCell.IsAttached()) {
                        cellBoundUpdate(cell);
                    }
                }
            }
            FUN_140639790(&apCellGrid->QueuedDetachA, queuedUpdate);
            worldAabb.m_max(2) += DAT_142c4b1cc;
            worldAabb.m_min(2) += DAT_142cbef50;
        }
        arBound = worldAabb;
        return arBound.isValid();
    }
    return false;
}
}   // namespace f4m_140638cf0
