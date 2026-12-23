// src/f4staging/f4blk_142520000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x142522500
namespace f4m_142522500 {
class BSPathingSolution
{
public:
    void ClearCurrentDetailedPath();
    void SmoothHeights(const class BSPathingRequest* request);
    char m_unused00[0x88];
    uint32_t m_startIndex;
    uint32_t m_endIndex;
    char m_unused90[0x10];
    uint32_t m_nodeCount;
};

class IPathBuilderTracker {};
class NullPathBuilderTracker {};

class BSPathingRequest
{
public:
    IPathBuilderTracker& GetPathBuilderTracker() const;
    char m_unused00[0x3b];
    uint8_t m_flags3b;
    char m_unused3c[0x54];
    float m_distance;
    char m_unused94[0x2c];
    float m_curvature;
    char m_unusedc4[0x18];
    uint8_t m_flags;
};

class IPathBuilderTracker;
extern "C" IPathBuilderTracker* FUN_1424c3d40();
extern "C" void FUN_1425204f0(IPathBuilderTracker* tracker, const char* text, int start, int end);
extern "C" bool FUN_142491570(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool FUN_142491840(void* pathing, BSPathingRequest* request, BSPathingSolution& solution);
extern "C" bool FUN_142491a00(void* pathing, BSPathingSolution& solution, bool start, bool end);
extern "C" void FUN_142520ee0(void* builder);
extern "C" const char DAT_143031650[];
extern char DAT_1438a6c68;
extern void* DAT_1458ceb18;

struct RequestRef
{
    BSPathingRequest* m_ptr;
    __forceinline BSPathingRequest* get() const { return m_ptr; }
};

class BSPathBuilder
{
public:
    char m_unused00[0x38];
    BSPathingRequest* m_request;
    BSPathingSolution* m_solution;

private:
    bool BuildDetailedPath(uint32_t index);
    bool FindLoadedNodeIndices(uint32_t index, int& start, int& end);
    bool BuildDetailedPathForLoadedVirtualNodes();
    bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution& solution, uint32_t node, float curvature);
};

// src: PC_PDB_2019 0x142522500
bool BSPathBuilder::BuildDetailedPath(uint32_t index)
{
    m_solution->ClearCurrentDetailedPath();
    int start = -1;
    int end = -1;
    if (!FindLoadedNodeIndices(index, start, end))
        return true;

    m_solution->m_startIndex = start;
    m_solution->m_endIndex = end;
    bool detailed = BuildDetailedPathForLoadedVirtualNodes();
    if (!detailed)
    {
        BSPathingSolution* solution = m_solution;
        IPathBuilderTracker* tracker = m_request ? &m_request->GetPathBuilderTracker() : FUN_1424c3d40();
        FUN_1425204f0(tracker, DAT_143031650, solution->m_startIndex, solution->m_endIndex);
        if (m_solution->m_nodeCount < 2)
            return false;
    }

    FUN_142520ee0(this);
    if (m_request->m_flags & 8)
        m_solution->SmoothHeights(m_request);
    bool startTangent = FUN_142491570(DAT_1458ceb18, m_request, *m_solution);
    bool endTangent = false;
    if (detailed)
        endTangent = FUN_142491840(DAT_1458ceb18, m_request, *m_solution);

    if (DAT_1438a6c68)
    {
        FUN_142491a00(DAT_1458ceb18, *m_solution, startTangent, endTangent);
        if (startTangent)
        {
            RequestRef ref = { m_request };
            if (!(ref.get()->m_flags3b & 8))
                ValidateCurvatureOrClearTangentAtNode(*m_solution, 0, ref.get()->m_curvature);
        }
        if (endTangent)
        {
            if (m_request->m_distance == 0.0f)
                ValidateCurvatureOrClearTangentAtNode(*m_solution, m_solution->m_nodeCount - 1, m_request->m_curvature);
        }
    }
    return detailed;
}
}   // namespace f4m_142522500
