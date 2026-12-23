// src/f4staging/f4blk_141aa0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141aa37a0
namespace f4m_141aa37a0 {
// src: Havok 2014.1.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.h
class hkMonitorStreamAnalyzer
{
public:
    enum { NUM_VALUES = 12 };

    struct Node
    {
        enum NodeType
        {
            NODE_TYPE_TIMER,
            NODE_TYPE_DIRECTORY,
            NODE_TYPE_SINGLE
        };
        enum NodeFlags
        {
            FLAGS_REQUEST_SELF = 1 << 0,
            FLAGS_TIME_IS_NOT_ABSOLUTE = 1 << 1
        };

        Node(Node* parent, const char* name, NodeType type);
        // src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
        __forceinline void* operator new(hk_size_t)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
        }

        float m_value[12];
        hkUint32 m_count[12];
        hkArray<Node*> m_children;
        double m_absoluteStartTime;
        Node* m_parent;
        const char* m_name;
        hkUint32 m_userFlags;
        hkUint32 m_totalCallCountForChildren;
        hkEnum<NodeType, hkUint16> m_type;
        hkFlags<NodeFlags, hkUint16> m_flags;
    };
};

typedef hkMonitorStreamAnalyzer::Node Node;

// src: Havok 2013.2.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// @f4-second-body 0x141aa3660
bool FUN_141aa3660(Node* mainNode, const char* childName, int& childId) // findChildWithHint
{
    if ((mainNode->m_children.getSize() > childId) && (hkString::strCmp(mainNode->m_children[childId]->m_name, childName) == 0))
    {
        return true;
    }
    for (int iChild = 0; iChild < mainNode->m_children.getSize(); ++iChild)
    {
        if (hkString::strCmp(mainNode->m_children[iChild]->m_name, childName) == 0)
        {
            childId = iChild;
            return true;
        }
    }
    return false;
}

// src: Havok 2013.2.0 SDK, Common/Base/Monitor/MonitorStreamAnalyzer/hkMonitorStreamAnalyzer.cpp
// src: PDB 1.10.155 0x141aa37a0
void mergeSubTree(Node* mainTree, Node* subTree, int destTimerId, int sourceTimerId, float smoothingFactor)
{
    if (destTimerId >= hkMonitorStreamAnalyzer::NUM_VALUES)
        destTimerId = hkMonitorStreamAnalyzer::NUM_VALUES - 1;

    int childId = 0;
    for (int iSource = 0; iSource < subTree->m_children.getSize(); ++iSource)
    {
        Node* pDestNode = 0;
        Node* pSourceNode = subTree->m_children[iSource];

        if (!FUN_141aa3660(mainTree, subTree->m_children[iSource]->m_name, childId))
        {
            pDestNode = new Node(mainTree, pSourceNode->m_name, pSourceNode->m_type);
        }
        else
        {
            pDestNode = mainTree->m_children[childId];
        }

        pDestNode->m_value[destTimerId] += (1.0f - smoothingFactor) * pSourceNode->m_value[sourceTimerId];
        pDestNode->m_count[destTimerId] = pSourceNode->m_count[sourceTimerId];
        mergeSubTree(pDestNode, pSourceNode, destTimerId, sourceTimerId, smoothingFactor);

        if (childId < subTree->m_children.getSize() - 1)
        {
            childId++;
        }
    }
}
}   // namespace f4m_141aa37a0
