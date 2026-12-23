// src/f4staging/f4blk_142830000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14283b6a0
namespace f4m_14283b6a0 {
template<class T> struct ArrayIterator {
    T *p;
    ArrayIterator(T *value) : p(value) {}
    bool operator!=(const ArrayIterator &other) const { return p != other.p; }
    T &operator*() const { return *p; }
    void operator++() { ++p; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ArrayIterator<T> begin() const { return !size ? 0 : static_cast<T *>(data); }
    ArrayIterator<T> end() const { return !size ? 0 : static_cast<T *>(data) + size; }
};
class BSTriShape {
public:
    char object[0x158];
    unsigned char type;
};
class NiNode;
struct NodeDispatch {
    void *inherited[58];
    void (*AttachChild)(NiNode *, BSTriShape *, bool);
};
class NiNode {
public:
    NodeDispatch *dispatch;
    char sceneObject[0x100];
    unsigned __int64 flags;
    NiNode(unsigned);
};
class NiUpdateData {
public:
    float fTime;
    void *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class BSMeshCombiner {
public:
    struct ShapeEntry;
    struct DescEntry {
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;
    };
    BSTArray<DescEntry> entries;
    BSTArray<BSTriShape *> markers;
    bool bGenerateExtra;
    NiNode *DoCombine(const char *apDebugRefname);
private:
    BSTriShape *CombineSameFormatGPU(const DescEntry &);
    BSTriShape *CombineSameFormat(const DescEntry &);
};
extern unsigned __int64 DAT_145b5b6c0, DAT_145b5b6b0, DAT_146723158;
extern unsigned DAT_1438cce00, DAT_146723148, DAT_14672314c, DAT_146723150;
extern char DAT_1438cc980[];
extern const char DAT_143097ca0[], DAT_143097d18[], DAT_143097d60[];
extern __int64 FUN_141b1a1a0(const void *);
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(void *, size_t, unsigned, bool);
extern bool FUN_14285a780();
extern void FUN_141ba3be0(NiNode *, NiUpdateData &);
extern void FUN_141b15ea0(const char *, ...);
extern void FUN_141b15da0(int, const char *, ...);

static inline unsigned Milliseconds() {
    return static_cast<unsigned>((FUN_141b1a1a0(&DAT_145b5b6c0) - DAT_145b5b6c0) * 1000 / DAT_145b5b6b0);
}
// src: PC_PDB_2019 0x14283b6a0
NiNode *BSMeshCombiner::DoCombine(const char *apDebugRefname) {
    unsigned __int64 u0 = Milliseconds();
    unsigned inputCount = 0, outputCount = 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    NiNode *root = new (FUN_141b0efd0(DAT_1438cc980, 0x140, 16, true)) NiNode(0);
    if (entries.size) {
        for (const DescEntry &entry : entries) {
            BSTriShape *shape = FUN_14285a780() ? CombineSameFormatGPU(entry) : CombineSameFormat(entry);
            if (shape) {
                if (shape->type == 5)
                    root->flags |= 0x1000;
                root->dispatch->AttachChild(root, shape, true);
                for (const auto &group : entry.shapes)
                    inputCount += group.size;
                ++outputCount;
            }
        }
        for (BSTriShape *marker : markers)
            root->dispatch->AttachChild(root, marker, true);
        NiUpdateData update;
        FUN_141ba3be0(root, update);
        ++DAT_146723148;
        DAT_14672314c += inputCount;
        DAT_146723150 += outputCount;
        FUN_141b15ea0(DAT_143097ca0, apDebugRefname ? apDebugRefname : "unnamed object", inputCount, outputCount, markers.size, DAT_14672314c, DAT_146723150, DAT_146723148);
    } else {
        FUN_141b15da0(11, DAT_143097d18, apDebugRefname);
    }
    unsigned __int64 elapsed = static_cast<unsigned __int64>(Milliseconds()) - u0;
    DAT_146723158 += elapsed;
    FUN_141b15ea0(DAT_143097d60, apDebugRefname, static_cast<unsigned>(elapsed), static_cast<unsigned>(DAT_146723158));
    return root;
}
}   // namespace f4m_14283b6a0
