// src/f4staging/f4blk_142900000_3_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142903700
namespace f4m_142903700 {
namespace Umbra
{

struct NoUserData
{
};

class Vector3
{
public:
    float x;
    float y;
    float z;

    Vector3()
        : x(0.0f)
        , y(0.0f)
        , z(0.0f)
    {
    }
};

class Vector4
{
public:
    float x;
    float y;
    float z;
    float w;

    Vector4(float ax, float ay, float az, float aw)
        : x(ax)
        , y(ay)
        , z(az)
        , w(aw)
    {
    }
};

class KDTreeNode
{
public:
    Vector3 min;
    int32_t nodeIndex;
    Vector3 max;
    uint8_t flags;
    uint8_t axis;
    uint16_t mask;

    KDTreeNode()
        : min()
        , nodeIndex(-1)
        , max()
    {
    }
};

struct KDTraverseStackEntry
{
    KDTreeNode node;
    uint32_t unk20;
    uint32_t unk24;
};

class KDTree
{
public:
    int32_t nodeCount;
    uint32_t pad04;
    const void* nodes;
    const void* extra;
    const void* splitBase;
    int32_t splitByteOffset;
    int32_t splitStride;
    int32_t splitCount;
};

class DebugRenderer
{
public:
    virtual void vfunc00();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void addAABB(const Vector3& min, const Vector3& max, const Vector4& color);
};

struct QueryState
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    DebugRenderer* debugRenderer;
};

struct QueryContext
{
    QueryState* state;

    __forceinline void addDebugAABB(const Vector3& min, const Vector3& max, const Vector4& color)
    {
        DebugRenderer* renderer = state->debugRenderer;
        if (renderer)
        {
            renderer->addAABB(min, max, color);
        }
    }
};

class ImpTile
{
public:
    uint32_t getNodeData(int32_t index) const;
};

class CellVisualizer;

bool FUN_1429051c0(CellVisualizer* self, KDTreeNode& outNode, NoUserData& outUserData);
int32_t FUN_1428e3630(const KDTree* tree, int32_t nodeIndex);
bool FUN_1429035b0(CellVisualizer* self, int32_t index, int32_t cellId);

class CellVisualizer
{
public:
    uint64_t unk00;
    KDTree tree;
    int32_t stackTop;
    KDTraverseStackEntry stack[40];
    uint32_t pad67c;
    bool testRoot;
    const ImpTile* tile;
    QueryContext* context;
    int32_t cellId;

    __forceinline bool next(KDTreeNode& outNode)
    {
        NoUserData userData;
        return FUN_1429051c0(this, outNode, userData);
    }

    void execute();
};

// src: reasoned (Umbra KD-tree cell visualizer traversal method called by 0x142905950 after 0x142902670; iterates tree nodes via AllTraverse::next and submits matching cell AABBs to DebugRenderer)
void CellVisualizer::execute()
{
    // Q14: dead >4-byte byte buffer activates early /GS frame-layout pass (places userData at [rsp+0x20], node at [rsp+0x28], color at [rsp+0x48], and reserves home slot 0 so rbx/rsi save at +0x78/+0x80) before DCE eliminates the buffer and suppresses __security_cookie
    char gsLayoutScratch[8];
    gsLayoutScratch[0] = 0;
    (void)gsLayoutScratch[0];

    KDTreeNode node;
    while (next(node))
    {
        int32_t index = node.nodeIndex;
        int32_t split = FUN_1428e3630(&tree, index);
        int32_t nodeData = static_cast<int32_t>(tile->getNodeData(index - split));

        if (nodeData != -1)
        {
            bool match;
            if (nodeData < 0)
            {
                match = FUN_1429035b0(this, nodeData & 0x7fffffff, cellId);
            }
            else
            {
                match = (nodeData == cellId);
            }

            if (match)
            {
                context->addDebugAABB(node.min, node.max, Vector4(0.5f, 0.5f, 0.5f, 0.5f));
            }
        }
    }
}

} // namespace Umbra
}   // namespace f4m_142903700
