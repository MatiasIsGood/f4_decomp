// src/f4staging/f4blk_1419f0000_1_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f1380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419f1380 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (hkgpJobQueue, its IJob and Box members and appendJob)
struct hkgpJobQueue
{
    struct IJob
    {
        IJob(int multiplicity) : m_id(-1), m_multiplicity(multiplicity) {}
        virtual ~IJob() {}
        virtual void run() const = 0;

        int m_id;
        int m_multiplicity;
        hkInplaceArray<int, 8> m_dependencies;
    };

    template <typename T>
    struct Box : public IJob
    {
        // src: Havok 2014.1.0 SDK, hkMemoryRouter.h (the class allocator)
        __forceinline void* __cdecl operator new(hk_size_t) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(sizeof(Box))); }
        __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(sizeof(Box))); }

        Box(const T& job, int multiplicity) : IJob(multiplicity), m_job(job) {}
        void run() const;

        mutable T m_job;
    };

    template <typename T>
    void appendJob(const T& job, int multiplicity = 1) { push(new Box<T>(job, multiplicity)); }

    void waitForCompletion();

private:
    void push(IJob* job);

    unsigned char unknown000[0xa8];
};

// src: PDB 1.10.155 (the cost-gradient simplifier: its config with the multi-threaded flag at +0x2f)
struct hkgpCgo
{
    struct Config
    {
        unsigned char unknown000[0x2f];
        bool m_multiThreaded;
        unsigned char unknown030[0x20];
    };

    Config m_config;
};

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

// src: PDB 1.10.155 (the internal simplifier: the triangle handle, the action, the process config, the update job, the invalid edge list and the job queue)
struct hkgpCgoInternal : hkgpCgo
{
    struct EdgeInfo;

    struct HTriangle
    {
        hkgpIndexedMeshDefinitions::Triangle* m_triangle;
    };

    struct Action
    {
        unsigned int m_flip : 1;
        unsigned int m_collapse : 1;

        Action(unsigned int flip = 0, unsigned int collapse = 0) : m_flip(flip), m_collapse(collapse) {}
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
        unsigned char unknown074[0x0c];
        hkSimdFloat32 m_maxError;
        hkVector4f m_vertex;
    };

    struct UpdateJob
    {
        UpdateJob(hkgpCgoInternal* cgo, EdgeInfo** edges, int count)
            : m_instance(cgo), m_edges(edges), m_count(count) {}

        hkgpCgoInternal* m_instance;
        EdgeInfo** m_edges;
        int m_count;

        // @f4-second-body 0x1419f6d50
        __forceinline void run()
        {
            ProcessConfig config;
            EdgeInfo**& edges = m_edges; // Q14: alias of m_edges, kept for the bytes (the PDB lists no such local); the carried job body is 279 B with it (exact), 279 B without it with 2 bytes differing
            for (int i = 0; i < m_count; ++i)
            {
                m_instance->updateEdge(config, edges[i]);
            }
        }
    };

    bool update();
    void updateEdge(ProcessConfig& config, EdgeInfo* edge);
    EdgeInfo* getBestEdge();

    unsigned char unknown050[0x100];
    hkArray<EdgeInfo*, hkContainerHeapAllocator> m_invalidEdges;
    unsigned char unknown160[0x10];
    hkgpJobQueue m_jobQueue;
    unsigned char unknown218[0x28];
};

// src: PC_PDB_2019 0x1419f1380
bool hkgpCgoInternal::update()
{
    const bool multiThreaded = m_config.m_multiThreaded != 0;

    for (int i = 0; i < m_invalidEdges.getSize(); i += 16)
    {
        UpdateJob job(this, &m_invalidEdges[i], hkMath::min2(m_invalidEdges.getSize() - i, 16));
        if (multiThreaded)
        {
            m_jobQueue.appendJob(job);
        }
        else
        {
            job.run();
        }
    }

    m_jobQueue.waitForCompletion();
    m_invalidEdges.clear();
    return getBestEdge() != 0;
}
}   // namespace f4m_1419f1380
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
