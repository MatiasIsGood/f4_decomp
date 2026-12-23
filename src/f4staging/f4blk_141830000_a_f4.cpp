// src/f4staging/f4blk_141830000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14183ac40
namespace f4m_14183ac40 {
// src: PC_PDB_2019 0x14183ac40
// int hkcdDynamicSimdTree::allocateNode(bool hasThreadContext) (Havok/Geometry/Internal/DataStructures/SimdTree/
// hkcdSimdTree.cpp): takes a node from the free list, or appends a cleared one.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

// HK_QUADREAL_MAX, HK_QUADREAL_MINUS_MAX
extern const hkQuadFloat32 DAT_143828660;
extern const hkQuadFloat32 DAT_1438286b0;

// src: Havok (hkCriticalSection on Windows, a CRITICAL_SECTION)
class hkCriticalSection
{
public:
    void enter() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(m_section)); }
    void leave() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(m_section)); }

    __declspec(align(8)) char m_section[0x28];
};

// src: Havok (hkcdSimdTree)
struct hkcdSimdTree
{
    // src: Havok (hkcdSimdTree::Node: four children's AABBs in SoA form, and their data)
    struct Node
    {
        void clear()
        {
            lx.m_quad = DAT_143828660;
            ly.m_quad = DAT_143828660;
            lz.m_quad = DAT_143828660;
            hx.m_quad = DAT_1438286b0;
            hy.m_quad = DAT_1438286b0;
            hz.m_quad = DAT_1438286b0;
            m_data[2] = 0;
            m_data[3] = 0;
            m_data[0] = 0;
            m_data[1] = 0;
        }

        hkVector4f lx, hx, ly, hy, lz, hz;  // 00
        hkUint32 m_data[4];                 // 60
    };

    void* m_buildContext;                                   // 00
    hkArray<Node, hkContainerHeapAllocator> m_nodes;        // 08
};

// src: PC_PDB_2019 (hkcdDynamicSimdTree, 0x288 bytes)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    struct Location
    {
        hkUint32 m_data;
    };

    int allocateNode(bool hasThreadContext);

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;             // 018
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;              // 128
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;                 // 238
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;              // 248
    hkCriticalSection m_allocationLock;                                         // 258
    int m_numAllocations;                                                       // 280
};

int hkcdDynamicSimdTree::allocateNode(bool hasThreadContext)
{
    if (hasThreadContext)
        m_allocationLock.enter();
    m_numAllocations++;

    int index;
    if (m_freeNodes.getSize())
    {
        index = m_freeNodes.back();
        m_freeNodes.popBack();
    }
    else
    {
        const Node* oldNodes = m_nodes.begin();
        index = m_nodes.getSize();
        m_nodes.expandOne().clear();
        m_nodesParents.expandOne().m_data = 0;
        if (hasThreadContext && m_nodes.begin() != oldNodes)
        {
            if (1)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Nodes array has been reallocated, this will break the data-structure in multithreaded.";
                if (hkError::messageError(0xfdbc34be, assertBuf, "DataStructures\\SimdTree\\hkcdSimdTree.cpp", 1591))
                {
                    __debugbreak();
                }
            }
        }
    }

    if (hasThreadContext)
        m_allocationLock.leave();
    return index;
}
}   // namespace f4m_14183ac40
