// src/f4staging/f4blk_1419f0000_1_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1419f1750
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419f1750 {
#define g_vectorfConstants DAT_143828450
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
// src: havok_2013_2 Common/Base/Math/Functions/hkMathFuncs.h:21
#define HK_FLOAT_MAX 3.40282e+38f

// src: PC_PDB_2019 0x1419f1750, partial layouts
class hkGeometry : public hkReferencedObject {
public:
    struct Triangle;
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Vertex { Vertex* m_prev; Vertex* m_next; hkUint64 m_index; int m_lidx,m_numRefs; };
    struct Triangle {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkUint64 m_index;
        int m_set, m_material, m_flags, m_lidx;
        // src: Havok 2013.2 Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:107
        __forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
    };
    // src: Havok 2013.2 Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.h:55, Topology/hkgpTopology.h:159-162 and hkgpTopology.inl ip1mod3
    struct Edge {
        Triangle* m_triangle;
        hkUint32 m_index;
        static __forceinline unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex*& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
    };
}
// src: Havok 2014.1.0 Common/Base/Container/Tree/hkSortedTree.h and hkSortedTree.inl insert
template<class T,class Compare,class I,int N> struct hkSortedTree {
    struct Node { T m_value; I m_children[2], m_parent; };
    hkArray<Node> m_nodes;
    I m_size, m_root, m_free;
    struct Prng { hkUint32 m_x, m_y, m_z, m_w, m_c; };
    Prng m_prng;
    void preAllocateNodes(int);
    void insertNode(I);
    I insert(const T& value) {
        if (!m_free) preAllocateNodes(N);
        I idx = m_free;
        m_free = m_nodes[m_free].m_parent;
        m_nodes[idx].m_value = value;
        insertNode(idx);
        ++m_size;
        return idx;
    }
};
// src: Havok 2014.1.0 Common/Base/Thread/CriticalSection/Win32/hkWin32CriticalSection.inl
class hkCriticalSection {
public:
    CRITICAL_SECTION m_section;
    void enter() { EnterCriticalSection(&m_section); }
    void leave() { LeaveCriticalSection(&m_section); }
};
struct hkgpIndexedMesh {
    void* m_vtable;
    hkUint64 m_memSizeAndRefCount;
    hkUint64 unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    hkUint64 unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
};
struct hkgpJobQueue {
    hkUint64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    hkUint64 unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unkA0;
};
struct hkgpCgo {
    struct Config {
        int m_semantic, m_combinator;
        float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
        float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation,m_proportionalShrinking,m_multiPass,m_multiThreaded;
        hkBool m_protectNakedBoundaries,m_protectMaterialBoundaries,m_decimateComponents;
        void* m_tracker;
        int m_solverAccuracy;
        float m_minDistance,m_minConvergence;
        hkBool m_project,m_buildClusters,m_useAccumulatedError,m_useLegacySolver;
    };
};
struct hkgpCgoInternal : hkgpCgo {
    template<class T> struct ArrayCollector {
        hkArray<T>& m_output;
        explicit ArrayCollector(hkArray<T>& output) : m_output(output) {}
    };
    struct HTriangle { hkgpIndexedMeshDefinitions::Triangle* m_triangle;
        hkgpIndexedMeshDefinitions::Triangle* operator->() const { return m_triangle; }
    };
    struct Action {
        unsigned m_flip : 1;
        unsigned m_collapse : 1;
        hkBool isLocked() const { return !(m_flip | m_collapse); }
        Action(unsigned flip=0,unsigned collapse=0) : m_flip(flip),m_collapse(collapse) {}
    };
    struct EdgeInfo {
        hkgpIndexedMeshDefinitions::Edge m_edge;
        hkVector4f m_vertex;
        float m_error;
        Action m_action;
        int m_nodeIndex,m_invalidIndex;
    };
    struct ProcessedVertex { hkVector4f m_vertex; hkSimdFloat32 m_error; bool m_valid; };
    struct ProcessConfig {
        hkArray<HTriangle> m_ring;
        hkArray<hkVector4f> m_planes;
        hkSimdFloat32 m_vtxError,m_vertexW;
        int m_edgeIndices[2];
        hkVector4f m_edgeVertices[2];
        Action m_action;
        hkSimdFloat32 m_maxError;
        hkVector4f m_vertex;
        void reset() {
            m_ring.clear();
            m_planes.clear();
            m_action = Action();
        }
        void accept(const ProcessedVertex& pv) {
            m_vertex = pv.m_vertex;
            m_maxError = pv.m_error;
            m_action = Action(0,1);
        }
    };
    struct VertexInfo {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed,m_isNaked;
        int m_material;
    };
    struct TriangleInfo {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_planes[3],m_cid;
        bool m_removed;
    };
    struct Set { float m_error; int m_index; };
    struct ICustomMetric {
        virtual ~ICustomMetric();
        virtual void onReset(hkgpCgoInternal* cgo) = 0;
        virtual void onBake() = 0;
        virtual void onLoad(hkGeometry* geometry) = 0;
        virtual void evaluate(EdgeInfo* e, ProcessConfig& cfg) = 0;
    };
    Config m_config;
    ICustomMetric* m_cstMetric;
    hkGeometry* m_geometry;
    hkgpIndexedMesh m_topology;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;
    hkArray<EdgeInfo> m_edgesStorage;
    hkSortedTree<EdgeInfo*,EdgeInfo,int,16> m_edgesTree;
    hkArray<EdgeInfo*> m_invalidEdges;
    hkArray<Set> m_sets;
    hkgpJobQueue m_jobQueue;
    hkCriticalSection m_lock;
    bool checkInside(const hkArray<hkVector4f>&, const hkVector4f&) const;
    void computeError(const hkArray<hkVector4f>&, const hkVector4f&, hkSimdFloat32&) const;
    bool processVertex(const ProcessConfig&,const hkVector4f&,ProcessedVertex&) const;
    bool projectVertex(const hkArray<hkVector4f>&, hkVector4f&) const;
    bool solveVertex(ProcessConfig&,bool,const hkVector4f&) const;
    bool checkTwist(int,int,const hkVector4f&,const hkArrayBase<HTriangle>&) const;
    void updateEdge(ProcessConfig&,EdgeInfo*);
};
static_assert(sizeof(hkgpCgoInternal)==576 && sizeof(hkgpCgoInternal::ProcessConfig)==160, "cgo");
static_assert(sizeof(hkgpCgoInternal::VertexInfo)==64 && sizeof(hkgpCgoInternal::EdgeInfo)==48, "edge");
typedef hkgpCgoInternal::HTriangle HTriangle;
// src: PC_PDB_2019 hkgpCgoInternals.cpp:46-51 computeUnionOfSortedArray<HTriangle>
void FUN_1419f4780(const hkArray<HTriangle>&, const hkArray<HTriangle>&, hkgpCgoInternal::ArrayCollector<HTriangle>&);
// @f4-second-body 0x1419f4660
static void FUN_1419f4660(const hkArray<HTriangle>& a, const hkArray<HTriangle>& b, hkArray<HTriangle>& output)
{
    output.clear();
    output.reserve(a.getSize()+b.getSize());
    {
        hkgpCgoInternal::ArrayCollector<HTriangle> collector(output);
        FUN_1419f4780(a,b,collector);
    }
}

// src: PC_PDB_2019 hkgpCgoInternals.cpp:46-51 computeUnionOfSortedArray<int>
void FUN_1419f49e0(const hkArray<int>&, const hkArray<int>&, hkgpCgoInternal::ArrayCollector<int>&);
// @f4-second-body 0x1419f46f0
static void FUN_1419f46f0(const hkArray<int>& a, const hkArray<int>& b, hkArray<int>& output)
{
    output.clear();
    output.reserve(a.getSize()+b.getSize());
    {
        hkgpCgoInternal::ArrayCollector<int> collector(output);
        FUN_1419f49e0(a,b,collector);
    }
}

// src: PC_PDB_2019 0x1419f45e0 projectOnPlanes, same object; internal linkage as in the unit
// @f4-second-body 0x1419f45e0
static void FUN_1419f45e0(const hkArray<hkVector4f>& planes,const hkVector4f& x,hkVector4f& xOut)
{
    hkVector4f point = x;
    for (int j=0; j<planes.getSize(); ++j) {
        const hkVector4f& plane = planes[j];
        hkSimdFloat32 offset;
        offset.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),plane.dot4xyz1(point));
        point.subMul(plane,offset);
    }
    xOut = point;
}



// src: Havok 2014.1 Geometry/Internal/Algorithms/Distance/hkcdDistancePointLine.inl:36-57
static __forceinline hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart, hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta; delta.setSub(lineStart,lineEnd);
    hkVector4f origin; origin.setSub(lineStart,point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f projection; projection.setSubMul(origin,delta,fraction);
    hkSimdFloat32 projLengthSqrd = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f projectionOnLine; projectionOnLine.setAdd(point,projection);
        projectionOut->setXYZ_W(projectionOnLine,fraction);
    }
    return projLengthSqrd;
}


// src: PC_PDB_2019 0x1419f2dd0 hkgpCgoInternals.cpp:1012-1029
// @f4-second-body 0x1419f2dd0
bool hkgpCgoInternal::checkInside(const hkArray<hkVector4f>& planes, const hkVector4f& vertex) const
{
    hkVector4f threshold; threshold.setAll(m_config.m_minDistance);
    hkVector4f v;
    v.setXYZ_W(vertex,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    const int n = planes.getSize();
    int i = 0;
    for (; i<n-3; i+=4) {
        hkVector4f distances;
        hkVector4fUtil::dot4_1vs4(v,planes[i],planes[i+1],planes[i+2],planes[i+3],distances);
        if (distances.less(threshold).anyIsSet()) return false;
    }
    for (; i<n; ++i) {
        if (planes[i].dot<4>(v) < threshold.getComponent<0>()) return false;
    }
    return true;
}

// src: PC_PDB_2019 0x1419f24b0 hkgpCgoInternals.cpp:887-943
// @f4-second-body 0x1419f24b0
bool hkgpCgoInternal::processVertex(const ProcessConfig& pcfg, const hkVector4f& vertexIn, ProcessedVertex& vertexOut) const
{
    const hkSimdFloat32 minDistance = hkSimdFloat32::fromFloat(m_config.m_minDistance);
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(m_config.m_maxDistance);
    const hkSimdFloat32 shrink = hkSimdFloat32::fromFloat(m_config.m_maxShrink);
    vertexOut.m_error = pcfg.m_maxError;
    vertexOut.m_vertex = vertexIn;
    vertexOut.m_valid = false;
    hkVector4f& vertex = vertexOut.m_vertex;
    if (m_config.m_project && !checkInside(pcfg.m_planes,vertexIn))
        return false;
    if (!m_config.m_proportionalShrinking && !shrink.isEqualZero()) {
        hkVector4f projected;
        hkcdPointSegmentDistanceSquared(vertex,pcfg.m_edgeVertices[0],pcfg.m_edgeVertices[1],&projected);
        vertex.setInterpolate(vertex,projected,shrink);
    }
    hkSimdFloat32 error;
    computeError(pcfg.m_planes,vertex,error);
    if (m_config.m_useAccumulatedError) error.add(pcfg.m_vtxError);
    hkSimdFloat32 limit = pcfg.m_maxError;
    switch (m_config.m_semantic) {
        case 1: limit = minDistance + (maxDistance-minDistance)*pcfg.m_vertexW; break;
        case 3: error.mul(pcfg.m_vertexW); break;
        case 4: error.add(pcfg.m_vertexW); break;
        case 2: limit = pcfg.m_vertexW; break;
    }
    limit.setMin(limit,pcfg.m_maxError);
    if (error < limit) {
        vertexOut.m_error = error;
        vertexOut.m_valid = true;
        if (m_config.m_proportionalShrinking && !shrink.isEqualZero()) {
            hkSimdFloat32 alpha;
            alpha.setClampedZeroOne((error/limit)*shrink);
            hkVector4f projected;
            hkcdPointSegmentDistanceSquared(vertex,pcfg.m_edgeVertices[0],pcfg.m_edgeVertices[1],&projected);
            vertex.setInterpolate(vertex,projected,alpha);
        }
    }
    return vertexOut.m_valid;
}

// src: PC_PDB_2019 0x1419f2ef0 hkgpCgoInternals.cpp:535
// @f4-second-body 0x1419f2ef0
bool hkgpCgoInternal::solveVertex(ProcessConfig& pcfg, bool project, const hkVector4f& vertex) const
{
    hkVector4f position = vertex;
    if (!project || projectVertex(pcfg.m_planes, position)) {
        ProcessedVertex pv;
        if (processVertex(pcfg, position, pv)) {
            pcfg.accept(pv);
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x1419f1750
void hkgpCgoInternal::updateEdge(ProcessConfig& pcfg, EdgeInfo* e)
{
    pcfg.reset();
    pcfg.m_maxError = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    pcfg.m_vertex.setZero();
    pcfg.m_edgeIndices[0] = int(e->m_edge.start()->m_index);
    pcfg.m_edgeIndices[1] = int(e->m_edge.end()->m_index);
    pcfg.m_edgeVertices[0] = m_geometry->m_vertices[pcfg.m_edgeIndices[0]];
    pcfg.m_edgeVertices[1] = m_geometry->m_vertices[pcfg.m_edgeIndices[1]];
    const VertexInfo& v0 = m_vertices[pcfg.m_edgeIndices[0]];
    const VertexInfo& v1 = m_vertices[pcfg.m_edgeIndices[1]];
    pcfg.m_vtxError = hkSimdFloat32::fromFloat(hkMath::max2(v0.m_error,v1.m_error));
    switch (m_config.m_combinator) {
    case 0: {
        hkVector4f w0; w0.setAll(pcfg.m_edgeVertices[0].getW());
        hkVector4f w1; w1.setAll(pcfg.m_edgeVertices[1].getW());
        hkVector4f combined;
        combined.setMin(w0,w1);
        pcfg.m_vertexW = hkSimdFloat32::convert(combined.m_quad);
        break;
    }
    case 1: {
        hkVector4f w0; w0.setAll(pcfg.m_edgeVertices[0].getW());
        hkVector4f w1; w1.setAll(pcfg.m_edgeVertices[1].getW());
        hkVector4f combined;
        combined.setMax(w0,w1);
        pcfg.m_vertexW = hkSimdFloat32::convert(combined.m_quad);
        break;
    }
    case 2: {
        hkVector4f w0; w0.setBroadcast<3>(pcfg.m_edgeVertices[0]);
        hkVector4f w1; w1.setBroadcast<3>(pcfg.m_edgeVertices[1]);
        const hkSimdFloat32 first = hkSimdFloat32::convert(w0.m_quad);
        const hkSimdFloat32 second = hkSimdFloat32::convert(w1.m_quad);
        pcfg.m_vertexW = (second + first) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        break;
    }
    }
    const hkVector4f& x0 = pcfg.m_edgeVertices[0];
    const hkVector4f& x1 = pcfg.m_edgeVertices[1];
    pcfg.m_ring.clear();
    FUN_1419f4660(v0.m_ring,v1.m_ring,pcfg.m_ring);
    pcfg.m_planes.clear();
    {
        hkArray<int> planes;
        FUN_1419f46f0(v0.m_planes,v1.m_planes,planes);
        pcfg.m_planes.reserve(pcfg.m_ring.getSize()+planes.getSize());
        for (int i=0; i<pcfg.m_ring.getSize(); ++i)
            pcfg.m_planes.pushBack(m_triangles[int(pcfg.m_ring[i]->m_index)].m_plane);
        for (int i=0; i<planes.getSize(); ++i)
            pcfg.m_planes.pushBack(m_triangles[planes[i]].m_plane);
    }

    if (!(v0.m_isFixed && v1.m_isFixed)) {
        ProcessedVertex pv;
        if (m_cstMetric) {
            m_cstMetric->evaluate(e,pcfg);
        } else if (v0.m_isFixed || v1.m_isFixed) {
            if (processVertex(pcfg,pcfg.m_edgeVertices[!v0.m_isFixed],pv))
                pcfg.accept(pv);
        } else if (v0.m_isNaked ^ v1.m_isNaked) {
            if (processVertex(pcfg,pcfg.m_edgeVertices[!v0.m_isNaked],pv))
                pcfg.accept(pv);
        } else if (pcfg.m_action.isLocked()) {
            solveVertex(pcfg,m_config.m_project,x0);
            solveVertex(pcfg,m_config.m_project,x1);
            if (!m_config.m_useLegacySolver) {
                const int accuracy = m_config.m_solverAccuracy;
                hkVector4f vertex, direction;
                const hkVector4f origin = x0;
                hkSimdFloat32 length;
                direction.setSub(x1,x0);
                length = direction.normalizeWithLength<3>();
                vertex.setAdd(x0,x1);
                vertex.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
                const int count = pcfg.m_planes.getSize();
                const hkVector4f* planes = pcfg.m_planes.begin();
                for (int i=1; i<=accuracy; ++i) {
                    hkSimdFloat32 maxDist2;
                    maxDist2 = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
                    for (int j=0; j<count; ++j) {
                        const hkVector4f& plane = planes[j];
                        hkSimdFloat32 dist;
                        dist = plane.dot4xyz1(vertex);
                        const hkSimdFloat32 d2 = dist*dist;
                        maxDist2.setSelect(maxDist2.less(d2),d2,maxDist2);
                    }
                    hkVector4f relative;
                    relative.setSub(vertex,origin);
                    hkSimdFloat32 along = relative.dot<3>(direction);
                    along.setSelect(along.less(length),along,length);
                    along.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),along);
                    hkVector4f closest;
                    closest.setAddMul(origin,direction,along);
                    hkVector4f offset;
                    offset.setSub(vertex,closest);
                    hkSimdFloat32 factor;
                    factor.setDiv<HK_ACC_FULL,HK_DIV_IGNORE>(hkSimdFloat32::getConstant<HK_QUADREAL_1>(),hkSimdFloat32::fromInt32(i));
                    hkVector4f next;
                    next.setSubMul(vertex,offset,factor);
                    FUN_1419f45e0(pcfg.m_planes,next,next);
                    vertex = next;
                }
                for (int i=0; i<accuracy; ++i)
                    FUN_1419f45e0(pcfg.m_planes,vertex,vertex);
                if (processVertex(pcfg,vertex,pv)) pcfg.accept(pv);
            } else {
                const int accuracy = m_config.m_solverAccuracy;
                const hkSimdFloat32 convergence = hkSimdFloat32::fromFloat(m_config.m_minConvergence);
                hkInplaceArray<float,128> spans;
                spans.setSize(accuracy+2);
                hkSimdFloat32 lower; lower.setZero(); hkSimdFloat32 upper = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                for (int pass=0; pass<accuracy; ++pass) {
                    hkSimdFloat32 initial = pcfg.m_maxError;
                    lower.store<1>(&spans[0]);
                    upper.store<1>(&spans[accuracy+1]);
                    int best = 0;
                    hkSimdFloat32 step;
                    step.setDiv<HK_ACC_FULL,HK_DIV_IGNORE>(hkSimdFloat32::getConstant<HK_QUADREAL_1>(),hkSimdFloat32::fromInt32(accuracy+1));
                    for (int i=1; i<accuracy+1; ++i) {
                        hkSimdFloat32 t = lower + hkSimdFloat32::fromInt32(i)*step*(upper-lower);
                        hkVector4f vertex;
                        vertex.setInterpolate(x0,x1,t);
                        t.store<1>(&spans[i]);
                        if (solveVertex(pcfg,m_config.m_project,vertex)) best=i;
                    }
                    if (!best || !(initial-pcfg.m_maxError > convergence)) break;
                    lower.setFromFloat(spans[best-1]);
                    upper.setFromFloat(spans[best+1]);
                }
            }
        }
    }
    e->m_vertex = pcfg.m_vertex;
    pcfg.m_maxError.store<1>(&e->m_error);
    e->m_action = pcfg.m_action;
    e->m_invalidIndex = -1;
    if (m_config.m_decimateComponents) {
        const float error = m_sets[e->m_edge.m_triangle->m_set].m_error;
        if (error < e->m_error) {
            e->m_action.m_collapse = 1;
            e->m_error = error;
            e->m_vertex.setInterpolate(x0,x1,hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        }
    }
    e->m_vertex.setW(pcfg.m_vertexW);
    if (e->m_error < HK_FLOAT_MAX &&
        checkTwist(pcfg.m_edgeIndices[0],pcfg.m_edgeIndices[1],e->m_vertex,pcfg.m_ring)) {
        m_lock.enter();
        e->m_nodeIndex = m_edgesTree.insert(e);
        m_lock.leave();
    }
}
}   // namespace f4m_1419f1750
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("g_vectorfConstants")
