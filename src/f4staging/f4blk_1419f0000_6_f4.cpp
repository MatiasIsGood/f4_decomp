// src/f4staging/f4blk_1419f0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f6c40
namespace f4m_1419f6c40 {
class hkgpCgoInternal
{
public:
	struct EdgeInfo;
	struct HTriangle
	{
		EdgeInfo* m_edge;
	};

	struct Action
	{
		Action() : m_flip(0), m_collapse(0) {}

		unsigned int m_flip : 1;
		unsigned int m_collapse : 1;
	};

	struct ProcessConfig
	{
		hkArray<HTriangle, hkContainerHeapAllocator> m_ring;
		hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
		hkSimdFloat32 m_vtxError;
		hkSimdFloat32 m_vertexW;
		int m_edgeIndices[2];
		hkVector4f m_edgeVertices[2];
		Action m_action;
		hkSimdFloat32 m_maxError;
		hkVector4f m_vertex;
	};

	struct UpdateJob
	{
		__forceinline void run() const
		{
			ProcessConfig config;
			for (int i = 0; i < m_count; ++i)
			{
				m_instance->updateEdge(config, m_edges[i]);
			}
		}

		hkgpCgoInternal* m_instance;
		EdgeInfo** m_edges;
		int m_count;
	};

	void updateEdge(ProcessConfig& config, EdgeInfo* edge);
};

class hkgpJobQueue
{
public:
	struct IJob
	{
		virtual ~IJob() {}
		virtual void run() const = 0;
		hkUint8 m_pad08[0x40 - 0x08];
	};
	template <typename T>
	struct Box : public IJob
	{
		virtual void run() const;
		T m_job;
	};
};

// src: PC_PDB_2019 0x1419f6c40
template <>
void hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::run() const
{
	m_job.run();
}
}   // namespace f4m_1419f6c40

// @f4 0x1419f6d50
namespace f4m_1419f6d50 {
// Layout notes: hkgpCgoInternal::UpdateJob per PDB (hkgpcgointernals.h:165, size 0x18). ProcessConfig is not in the PDB facts;
// a private stand-in carries the two arrays and the flag word the function touches (Q5 advisory).

struct hkgpCgoInternal
{
    struct EdgeInfo;
    struct ProcessConfig
    {
        struct Flags
        {
            Flags() { m_flagA = 0; m_flagB = 0; }
            unsigned m_flagA : 1;
            unsigned m_flagB : 1;
        };
        hkArray<void*, hkContainerHeapAllocator> m_pointers;   // 0x0
        hkArray<hkVector4f, hkContainerHeapAllocator> m_vectors;   // 0x10
        hkVector4f m_p0;   // 0x20
        hkVector4f m_p1;   // 0x30
        hkVector4f m_p2;   // 0x40
        hkVector4f m_p3;   // 0x50
        hkVector4f m_p4;   // 0x60
        Flags m_flags;   // 0x70
        hkVector4f m_p5;   // 0x80
        hkVector4f m_p6;   // 0x90
    };
    void updateEdge(ProcessConfig& config, EdgeInfo* edge);

    struct UpdateJob
    {
        void run();
        hkgpCgoInternal* m_instance;   // 0x0
        hkgpCgoInternal::EdgeInfo** m_edges;   // 0x8
        int m_count;   // 0x10
    };
};

void hkgpCgoInternal::UpdateJob::run()
{
    hkgpCgoInternal::ProcessConfig pcfg;
    for (int i = 0; i < m_count; ++i)
    {
        m_instance->updateEdge(pcfg, m_edges[i]);
    }
}
}   // namespace f4m_1419f6d50
