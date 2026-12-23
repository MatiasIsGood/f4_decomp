// src/f4staging/f4blk_141790000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14179c6f0
namespace f4m_14179c6f0 {
class hknpBody;
struct hknpBodyId {
    unsigned serialAndIndex;
};
struct HybridNode {
    unsigned short bounds[8];
    int leaf;
    unsigned links[3];
};
struct PackedBodyBounds {
    unsigned short min[4], max[4];
};
struct HybridLeaf {
    int count;
    unsigned header[3];
    PackedBodyBounds bounds[31];
};
struct HybridTree {
    HybridNode *nodes;
    char nodeStorage[24];
    unsigned root;
    int leafCount;
    char state[8];
    hkArray<HybridLeaf, hkContainerHeapAllocator> leaves;
    char leafStorage[16];
    int objectsPerLeaf;
};

template <class T> class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
    T *stackBuffer;
    int requested;

  public:
    explicit hkLocalArray(int size) : requested(size) {
        this->m_data = size ? hkAllocateStack<T>(size) : 0;
        this->m_capacityAndFlags = size | this->DONT_DEALLOCATE_FLAG;
        stackBuffer = this->m_data;
    }
    ~hkLocalArray() {
        if (stackBuffer == this->begin())
            this->clear();
        hkDeallocateStack(stackBuffer, requested);
    }
};
extern void FUN_141918790(unsigned, void *, void *);
extern void FUN_1417904c0(void *, hknpBody *, hknpBodyId *, int);

class hknpHybridBroadPhaseInternals {
    char base[16];
    HybridTree *layers[256];

  public:
    void fullRebuild(hknpBody *bodies, unsigned char layerIndex);
};

// src: PC_PDB_2019 0x14179c6f0
void hknpHybridBroadPhaseInternals::fullRebuild(hknpBody *bodies, unsigned char layerIndex) {
    HybridTree *tree = layers[layerIndex];
    hkLocalArray<unsigned> leafIndices(tree->leafCount);
    FUN_141918790(tree->root, tree, &leafIndices);
    hkLocalArray<hknpBodyId> ids(tree->objectsPerLeaf * leafIndices.getSize());
    for (int i = 0; i < leafIndices.getSize(); ++i) {
        unsigned leaf = tree->nodes[static_cast<int>(leafIndices[i])].leaf;
        int j = 0;
        if (tree->leaves[static_cast<int>(leaf)].count <= 0) continue;
        do {
            const PackedBodyBounds &bounds = tree->leaves[leaf].bounds[j];
            hknpBodyId id = {(unsigned(bounds.max[3]) << 16) | bounds.min[3]};
            ids.pushBackUnchecked(id);
        } while (++j < tree->leaves[leaf].count);
    }
    FUN_1417904c0(tree, bodies, ids.begin(), ids.getSize());
}
}   // namespace f4m_14179c6f0
