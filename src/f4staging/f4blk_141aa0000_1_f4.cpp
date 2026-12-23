// src/f4staging/f4blk_141aa0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa11a0
namespace f4m_141aa11a0 {
// Building the statistics tree over every captured frame of one thread: a root directory node gets one child tree
// per frame, each built from that frame's slice of the monitor stream.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkMonitorStreamFrameInfo
{
    hkStringPtr m_heading;
    int m_indexOfTimer0;
    int m_indexOfTimer1;
    int m_absoluteTimeCounter;
    float m_timerFactor0;
    float m_timerFactor1;
    int m_threadId;
    int m_frameStreamStart;
    int m_frameStreamEnd;
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;

class hkMonitorStreamAnalyzer
{
public:
    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };

        // The class allocator (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), reading the router through the TLS placeholder.
        void* operator new(hk_size_t)
        {
            return static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap().blockAlloc(sizeof(Node));
        }
        void operator delete(void* p)
        {
            static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960))->heap().blockFree(p, sizeof(Node));
        }

        Node(Node* parent, const char* name, NodeType type);

        hkReal m_value[12];
        hkUint32 m_count[12];
        hkArray<Node*, ContainerHeap> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkUint16 m_type;
        hkUint16 m_flags;
    };

    static Node* makeStatisticsTreeForSingleFrame(const char* frameStart, const char* frameEnd,
                                                  const hkMonitorStreamFrameInfo& frameInfo, const char* rootNodeName,
                                                  bool reuseNodesIfPossible);
    Node* makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible);

    hkArray<hkArray<hkMonitorStreamFrameInfo, ContainerHeap>, ContainerHeap> m_frameInfos;
    hkArray<char, ContainerHeap> m_data;
    int m_numThreads;
    int m_numSpus;
    const char* m_nodeIdForFrameOverview;
};

// src: PC_PDB_2019 0x141aa11a0
hkMonitorStreamAnalyzer::Node* hkMonitorStreamAnalyzer::makeStatisticsTreeForMultipleFrames(int threadId, hkBool reuseNodesIfPossible)
{
    Node* rootNode = new Node(0, "/", Node::NODE_TYPE_DIRECTORY);
    rootNode->m_children.setSize(m_frameInfos[threadId].getSize());
    for (int i = 0; i < m_frameInfos[threadId].getSize(); i++)
    {
        const hkMonitorStreamFrameInfo& info = m_frameInfos[threadId][i];
        const char* frameStart = m_data.begin() + info.m_frameStreamStart;
        const char* frameEnd = m_data.begin() + info.m_frameStreamEnd;
        rootNode->m_children[i] = makeStatisticsTreeForSingleFrame(frameStart, frameEnd, info, info.m_heading.cString(), reuseNodesIfPossible);
    }
    return rootNode;
}
}   // namespace f4m_141aa11a0
