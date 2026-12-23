// src/f4staging/f4blk_141970000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14197e8c0
namespace f4m_14197e8c0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION *);
class hkCriticalSection {
  char m_section[40];
public:
  ~hkCriticalSection() { DeleteCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section)); }
};
class hkgpJobQueue { char m_jobState[168]; public: ~hkgpJobQueue(); };
class hkgpIndexedMesh { char m_meshState[136]; public: virtual ~hkgpIndexedMesh(); };
class hkgpCgoInternal {
public:
  struct VertexInfo { char m_vertexState[64]; ~VertexInfo(); };
  struct TriangleInfo { hkVector4f m_plane; char m_edgeState[48]; };
  struct EdgeInfo { char m_edgeState[48]; };
  struct TreeNode { char m_nodeState[24]; };
  struct Set { void *m_data; };
  char m_config[80];
  void *m_cstMetric, *m_geometry;
  hkgpIndexedMesh m_topology;
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  hkArray<EdgeInfo> m_edgesStorage;
  struct EdgeTree { hkArray<TreeNode> m_nodes; char m_treeState[32]; } m_edgesTree;
  hkArray<EdgeInfo *> m_invalidEdges;
  hkArray<Set> m_sets;
  hkgpJobQueue m_jobQueue;
  hkCriticalSection m_lock;
  void reset();
  ~hkgpCgoInternal();
};
// src: PC_PDB_2019 0x14197e8c0
hkgpCgoInternal::~hkgpCgoInternal() { reset(); }
}   // namespace f4m_14197e8c0
