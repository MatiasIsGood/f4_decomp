// src/f4staging/f4blk_141970000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14197de40
namespace f4m_14197de40 {
struct hkGeometry;
class hkgpCgoInternal;
struct hkgpCgo {
  struct ClusterData;
  struct IProgress {
    virtual ~IProgress();
    virtual bool step(const hkgpCgoInternal &, float, int, int) = 0;
  };
  struct Config {
    int m_semantic, m_combinator;
    float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio,
        m_maxAngleDrift;
    float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
    int m_maxVertices;
    hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass,
        m_multiThreaded;
    hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries,
        m_decimateComponents;
    void *m_tracker;
    int m_solverAccuracy;
    float m_minDistance, m_minConvergence;
    hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
  };
  static void optimize(const Config &, hkGeometry &, IProgress *,
                       hkArray<ClusterData> *);
};

struct hkGeometry : hkReferencedObject {
  struct Triangle {
    int a, b, c, material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
class hkgpCgoInternal {
public:
  hkgpCgo::Config m_config;
  struct EdgeInfo {
    char m_geometry[32];
    float m_error;
  };
  void *m_cstMetric;
  hkGeometry *m_geometry;
  struct MeshList {
    void *first, *last;
    int count;
  };
  struct IndexedMesh {
    void *vtable, *allocator;
    MeshList vertices, triangles;
    char edgeMapAndSets[80];
  } m_topology;
  struct VertexInfo;
  struct TriangleInfo;
  struct Set;
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  hkArray<EdgeInfo> m_edgesStorage;
  struct EdgeTree {
    hkArray<void *> nodes;
    hkVector4f bounds[2];
  } m_edgesTree;
  hkArray<EdgeInfo *> m_invalidEdges;
  hkArray<Set> m_sets;
  struct JobQueue {
    char queueState[168];
  } m_jobQueue;
  struct CriticalSection {
    char section[40];
  } m_lock;
  hkgpCgoInternal();
  ~hkgpCgoInternal();
  void load(hkGeometry *);
  void analyze(hkArray<hkgpCgo::ClusterData> &) const;
  EdgeInfo *getBestEdge();
  bool collapseEdge(EdgeInfo *);
  bool update();
  void bake();
};
// src: PC_PDB_2019 0x14197de40
void hkgpCgo::optimize(const hkgpCgo::Config &config, hkGeometry &geometry,
                       IProgress *progress, hkArray<ClusterData> *clusters) {
  bool first = true, repeat = true;
  while (repeat) {
    int count = geometry.m_triangles.getSize();
    hkgpCgoInternal worker;
    worker.m_config = config;
    worker.load(&geometry);
    if (first && clusters)
      worker.analyze(*clusters);
    repeat = false;
    first = false;
    while (worker.getBestEdge() &&
           worker.getBestEdge()->m_error < config.m_maxDistance &&
           worker.m_topology.vertices.count > config.m_maxVertices) {
      float previous = worker.getBestEdge()->m_error;
      while (worker.getBestEdge() &&
             worker.getBestEdge()->m_error < config.m_maxDistance &&
             worker.m_topology.vertices.count > config.m_maxVertices) {
        if (progress && !progress->step(worker, worker.getBestEdge()->m_error,
                                        worker.m_topology.vertices.count,
                                        worker.m_triangles.getSize()))
          break;
        worker.collapseEdge(worker.getBestEdge());
        if (worker.getBestEdge()) {
          float next = worker.getBestEdge()->m_error;
          if (config.m_updateThreshold > 0 &&
              next - previous > config.m_updateThreshold)
            break;
          previous = next;
        }
      }
      worker.update();
    }
    worker.bake();
    if (geometry.m_triangles.getSize() < count && config.m_multiPass)
      repeat = true;
  }
}
}   // namespace f4m_14197de40
