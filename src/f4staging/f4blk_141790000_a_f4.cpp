// src/f4staging/f4blk_141790000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x14179aa80
namespace f4m_14179aa80 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct TimerCommand {
        const char* command;
        unsigned time;
    };
    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }
    void timer(const char* name) {
        TimerCommand* entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->command = name;
            entry->time = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    hknpBodyId();
};
class hknpShape;
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};
class hknpBroadPhaseConfig : public hkReferencedObject {
public:
    struct Layer;
    virtual int getNumLayers() const = 0;
    virtual const Layer& getLayer(hkUint8) const = 0;
    virtual void getLayerIndices(const hknpBodyId*, int, hknpBody*, hkUint8*) const = 0;
};
template<class Index, class Data, class Bounds> class hknpHybridAabbTree;
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void removeBodyBatch(BroadPhaseTree*, const hknpBodyId*, int, hknpBody*);
    static void addBodyBatch(BroadPhaseTree*, hkUint8, const hknpBodyId*, int, hknpBody*);
};
class hknpHybridBroadPhase {
public:
    virtual ~hknpHybridBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
    BroadPhaseTree* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
};
class hknpHybridBroadPhaseInternals : public hknpHybridBroadPhase {
public:
    void assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices, int numIds, hknpBody* bodies);
};

// src: PC_PDB_2019 0x14179aa80
void hknpHybridBroadPhaseInternals::assignBodiesToTrees(hknpBodyId* ids, hkUint8* layerIndices,
                                                         int numIds, hknpBody* bodies) {
    hkMonitorStream::getInstance().timer("TtGetLayerIndices");
    m_broadPhaseConfig->getLayerIndices(ids, numIds, bodies, layerIndices);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkInplaceArray<hknpBodyId,64> bodiesToRemove[8];
    hkInplaceArray<hknpBodyId,64> bodiesToAdd[8];
    for (int i = 0; i < numIds; ++i) {
        unsigned prevTree = bodies[ids[i].m_value].m_broadPhaseId >> 29;
        int newTree = layerIndices[i];
        if (prevTree == newTree && m_isTreeVolatile[newTree])
            continue;
        bodiesToRemove[prevTree].pushBackUnchecked(ids[i]);
        bodiesToAdd[newTree].pushBackUnchecked(ids[i]);
        if (bodiesToRemove[prevTree].getSize() == 64 || bodiesToAdd[newTree].getSize() == 64) {
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToRemove[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToRemove[j].clear();
                }
            }
            for (hkUint8 j = 0; j < m_numLayers; ++j) {
                if (bodiesToAdd[j].getSize() > 0) {
                    hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
                    m_isTreeDirty[j] = true;
                    bodiesToAdd[j].clear();
                }
            }
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToRemove[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::removeBodyBatch(m_trees[j], bodiesToRemove[j].begin(), bodiesToRemove[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
    for (hkUint8 j = 0; j < m_numLayers; ++j) {
        if (bodiesToAdd[j].getSize() > 0) {
            hknpHybridBroadPhaseUtils::addBodyBatch(m_trees[j], j, bodiesToAdd[j].begin(), bodiesToAdd[j].getSize(), bodies);
            m_isTreeDirty[j] = true;
        }
    }
}
}   // namespace f4m_14179aa80
