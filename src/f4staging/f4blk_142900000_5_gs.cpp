// src/f4staging/f4blk_142900000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142905950
namespace f4m_142905950 {
extern "C" void FUN_142902670(void* buffer, void* source, void* arg, uint32_t value);
extern "C" void FUN_142903700(void* buffer) throw();

struct Color_142905950
{
    float r;
    float g;
    float b;
    float a;
};

struct Arg_142905950
{
    uint8_t pad00[0x0c];
    float field0c;
};

struct SubObject_142905950
{
    uint8_t pad00[0x40];
    void* renderer;
};

struct SourceObject_142905950
{
    SubObject_142905950* sub;
};

struct RenderVtable_142905950
{
    uint8_t pad00[0x18];
    void (*render)(void* renderer, Arg_142905950* arg, float* field, Color_142905950* color);
};

struct InitCallFunctor_142905950
{
    SourceObject_142905950* source;
    Arg_142905950* arg;
    uint32_t value;
    InitCallFunctor_142905950(SourceObject_142905950* s, Arg_142905950* a, uint32_t v) : source(s), arg(a), value(v) {}
    void operator()(void* buffer) const { FUN_142902670(buffer, source, arg, value); }
};

void FUN_142905950(SourceObject_142905950* self, Arg_142905950* arg, uint32_t value)
{
    uint8_t buffer[0x698];
    Color_142905950 color;

    InitCallFunctor_142905950 initCall(self, arg, value);
    initCall(buffer);
    FUN_142903700(buffer);

    SubObject_142905950* sub = self->sub;

    color.r = 1.0f;
    color.b = 0.0f;
    color.g = 1.0f;
    color.a = 1.0f;

    void* renderer = sub->renderer;
    float* __restrict field = &arg->field0c;

    if (nullptr != renderer) {
        RenderVtable_142905950* vtable = *(RenderVtable_142905950**)renderer;
        vtable->render(renderer, arg, field, &color);
    }
}
}   // namespace f4m_142905950

// @f4 0x142905a00
namespace f4m_142905a00 {
namespace Umbra {
class Vector3 {
public:
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
};
class Vector4 {
public:
    float x, y, z, w;
};
class Transformer {
public:
    char transformState[0x560];
    bool hasFarPlane;
    Vector3 FUN_1428fc590(int) const;
};
class DebugRenderer {
public:
    virtual ~DebugRenderer();
    virtual void addLine(const Vector3 &, const Vector3 &, const Vector4 &)=0;
};
class QueryContext {
    struct State {
        char queryState[0x40];
        DebugRenderer *renderer;
    } *state;
    void addLine(const Vector3 &a, const Vector3 &b, const Vector4 &color) {
        if (state->renderer)
            state->renderer->addLine(a,b,color);
    }
public:
    void visualizeFrustum(const Transformer &, Vector4);
};
// src: PC_PDB_2019 0x142905a00
void QueryContext::visualizeFrustum(const Transformer &transform, Vector4 color) {
    Vector3 corners[8];
    for (int i=0; i<4; ++i) {
        corners[i] = transform.FUN_1428fc590(i);
    }
    addLine(corners[0],corners[1],color);
    addLine(corners[1],corners[3],color);
    addLine(corners[3],corners[2],color);
    addLine(corners[2],corners[0],color);
    if (transform.hasFarPlane) {
        for (int i=4; i<8; ++i) {
            corners[i] = transform.FUN_1428fc590(i);
        }
        addLine(corners[4],corners[5],color);
        addLine(corners[5],corners[7],color);
        addLine(corners[7],corners[6],color);
        addLine(corners[6],corners[4],color);
        addLine(corners[0],corners[4],color);
        addLine(corners[1],corners[5],color);
        addLine(corners[2],corners[6],color);
        addLine(corners[3],corners[7],color);
    }
}
}
}   // namespace f4m_142905a00

// @f4 0x142905c60
namespace f4m_142905c60 {
namespace Umbra {
struct KDTree {
    static int getLUTSize(int);
};
} // namespace Umbra

struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float coord[3];
    };
    Vec3() {}
    Vec3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Vec4 {
    float x, y, z, w;
    Vec4(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
};
struct Bounds {
    Vec3 low, high;
};

struct DataArray {
    const char *base;
    unsigned offset;
    int stride;
    int count;
    DataArray(const void *ptr, unsigned off, int bytes, int size)
        : base(static_cast<const char *>(ptr)), offset(off), stride(bytes), count(size) {}
    const char *data() const {
        if (!offset)
            return 0;
        return base + offset;
    }
};

struct TreeIndex {
    TreeIndex() : nodeCount(0), nodes(0) {}
    TreeIndex(unsigned n, const unsigned *data)
        : nodeCount(n), nodes(data), ranks(data + unsigned((int(n) * 2 + 31) >> 5)) {}
    unsigned nodeCount;
    const unsigned *nodes;
    const unsigned *ranks;
};
struct SpatialTree : TreeIndex {
    DataArray splits;
    SpatialTree() : TreeIndex(), splits(0, 0, 0, 0) {}
    SpatialTree(unsigned n, const unsigned *data, const DataArray &planes)
        : TreeIndex(n, data), splits(planes) {}
};

struct NodeInfo {
    unsigned char level;
    unsigned char axis;
    unsigned char faceMask, flags;
};

// The fourth component of each corner carries the node index or packed split information.
struct NodeBounds {
    Vec3 low;
    union {
        int node;
        float nodeBits;
    };
    Vec3 high;
    union {
        NodeInfo info;
        float infoBits;
    };
    NodeBounds &operator=(const NodeBounds &src) {
        low.x = src.low.x;
        low.y = src.low.y;
        low.z = src.low.z;
        nodeBits = src.nodeBits;
        high.x = src.high.x;
        high.y = src.high.y;
        high.z = src.high.z;
        infoBits = src.infoBits;
        return *this;
    }
    NodeBounds() : low(0, 0, 0), node(-1), high(0, 0, 0) {}
};

struct EmptyPayload {};
struct StackEntry : NodeBounds {
    int branch;
    EmptyPayload payload;
};

struct TreeDesc {
    char pad0[0x14];
    Bounds bounds;
    unsigned nodesAndFlags;
    unsigned nodesOffset;
    char pad34[8];
    unsigned planeOffset;
};

struct Traverser {
    SpatialTree tree;
    int top;
    StackEntry stack[40];
};

struct DebugRenderer {
    virtual ~DebugRenderer();
    virtual void slot1();
    virtual void slot2();
    virtual void drawBox(const Vec3 *low, const Vec3 *high, const Vec4 *color) = 0;
};

struct State {
    const TreeDesc *desc;
    char pad[0x38];
    DebugRenderer *renderer;
};

struct QueryContext {
    State *state;
};

struct TreeIterator {
    // The traversal passed to the child push starts eight bytes into the iterator.
    char pad00[8];
    Traverser traversal;
    bool first;
    bool next(NodeBounds &box);
};

extern void FUN_1428e1da0(Traverser &self, int branches, float split, unsigned char reverse,
                          EmptyPayload left, EmptyPayload right);

static inline float midpoint(const NodeBounds &bounds, unsigned axis) {
    return (bounds.high.coord[axis] + bounds.low.coord[axis]) * 0.5f;
}
__forceinline bool TreeIterator::next(NodeBounds &box) {
    Traverser &t = traversal;
    while (t.top != -1) {
        first = false;
        const StackEntry *entries = t.stack;
        const NodeBounds &leaf = entries[t.top];
        if (entries[t.top].info.axis != 3) {
            const NodeBounds &bounds = t.stack[t.top];
            float split;
            if (bounds.node < t.tree.splits.count) {
                split =
                    reinterpret_cast<const float *>(t.tree.splits.base + t.tree.splits.offset)[bounds.node];
            } else {
                split = midpoint(bounds, bounds.info.axis);
            }
            FUN_1428e1da0(t, 3, split, 1, t.stack[t.top].payload, t.stack[t.top].payload);
        } else {
            box = leaf;
            t.top--;
            return true;
        }
    }
    return false;
}

void FUN_142905c60(QueryContext *ctx) {
    const TreeDesc *source = ctx->state->desc;
    unsigned count = source->nodesAndFlags >> 5;
    DataArray req(source, source->nodesOffset, 4,
                  ((count * 2 + 31) >> 5) + (Umbra::KDTree::getLUTSize(count) >> 2));
    const unsigned *words = reinterpret_cast<const unsigned *>(req.data());
    const TreeDesc *desc = ctx->state->desc;
    DataArray planes(desc, desc->planeOffset, 4, desc->nodesAndFlags >> 5);
    SpatialTree spatial(ctx->state->desc->nodesAndFlags >> 5, words, planes);
    TreeIterator iterator;
    Traverser &t = iterator.traversal;

    Bounds world = ctx->state->desc->bounds;
    t.top = -1;
    t.tree = spatial;
    if (t.tree.nodeCount) {
        NodeBounds &entry = t.stack[0];
        NodeBounds root;
        root.low = world.low;
        root.high = world.high;
        root.node = 0;
        root.info.level = 0;
        root.info.axis = t.tree.nodes[0] & 3;
        root.info.faceMask = 0x3f;
        root.info.flags = 0;
        entry = root;
        ++t.top;
    }
    iterator.first = true;
    NodeBounds box;
    while (iterator.next(box)) {
        Vec4 color(1.0f, 1.0f, 0.0f, 1.0f);
        DebugRenderer *r = ctx->state->renderer;
        if (r)
            r->drawBox(&box.low, &box.high, &color);
    }
}
}   // namespace f4m_142905c60
