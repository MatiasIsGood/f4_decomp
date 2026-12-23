// src/f4staging/f4blk_1419c0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419c3930
namespace f4m_1419c3930 {
struct hknpConstraintCinfo
{
    void* m_constraintData;
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned char m_pad10[8];
};

struct hknpBodyCinfo;

// hkError::messageAssert
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hkArray<char> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<char> m_motionCinfos;
    hkArray<char> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

namespace hknpRagdollUtils
{
namespace
{
    struct ConstraintTreeNode
    {
        void* operator new(hk_size_t n) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(n)); }
        void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(ConstraintTreeNode)); }

        int m_bodyId;
        hkArray<int> m_constraintIds;
        ConstraintTreeNode* m_parent;
        hkArray<ConstraintTreeNode*> m_children;
    };

    struct ConstraintTree
    {
        static ConstraintTreeNode* createConstraintTree(const hknpPhysicsSystemData* system, hkArray<ConstraintTreeNode*>& treeStorage);
    };

    // src: PC_PDB_2019 0x1419c3930
    ConstraintTreeNode* ConstraintTree::createConstraintTree(const hknpPhysicsSystemData* system, hkArray<ConstraintTreeNode*>& treeStorage)
    {
        hkArray<int> bodyToNodes;
        bodyToNodes.setSize(system->m_bodyCinfos.getSize(), -1);

        for (int i = 0; i < system->m_constraintCinfos.getSize(); ++i)
        {
            const hknpConstraintCinfo& cinfo = system->m_constraintCinfos[i];

            const int parentId = cinfo.m_bodyB;
            if (parentId == 0x7fffffff)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid parent body id in constraint. Cannot use world-attached body in a ragdoll.";
                FUN_1416ddfb0(0xabbae849, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x15c);
                return 0;
            }
            ConstraintTreeNode* parentNode;
            if (bodyToNodes[parentId] == -1)
            {
                parentNode = new ConstraintTreeNode;
                parentNode->m_bodyId = parentId;
                parentNode->m_parent = 0;
                treeStorage.pushBack(parentNode);
                bodyToNodes[parentId] = treeStorage.getSize() - 1;
            }
            else
            {
                parentNode = treeStorage[bodyToNodes[parentId]];
            }

            const int childId = cinfo.m_bodyA;
            if (childId == 0x7fffffff)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid child body id in constraint.";
                FUN_1416ddfb0(0xabbae850, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x172);
                return 0;
            }
            ConstraintTreeNode* childNode;
            if (bodyToNodes[childId] == -1)
            {
                childNode = new ConstraintTreeNode;
                childNode->m_bodyId = childId;
                treeStorage.pushBack(childNode);
                bodyToNodes[childId] = treeStorage.getSize() - 1;
            }
            else
            {
                childNode = treeStorage[bodyToNodes[childId]];
            }

            childNode->m_parent = parentNode;
            parentNode->m_children.pushBack(childNode);
            parentNode->m_constraintIds.pushBack(i);
        }

        int first = 0; // Q14: initialised ahead of the empty check
        if (bodyToNodes.getSize() == 0)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Empty constraint hierarchy in physics system.";
            FUN_1416ddfb0(0xabba5424, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x190);
            return 0;
        }

        for (; first < bodyToNodes.getSize(); ++first)
        {
            if (bodyToNodes[first] >= 0)
            {
                break;
            }
        }
        if (first >= bodyToNodes.getSize() || bodyToNodes[first] >= treeStorage.getSize())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid constraint hierarchy in physics system.";
            FUN_1416ddfb0(0xabba5425, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x19d);
            return 0;
        }

        ConstraintTreeNode* node = treeStorage[bodyToNodes[first]];
        hkArray<ConstraintTreeNode*> visitedNodes;
        while (node->m_parent)
        {
            node = node->m_parent;
            if (visitedNodes.indexOf(node) != -1)
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Cyclic constraint graph detected while searching for root node.";
                FUN_1416ddfb0(0xabba6582, assertBuf, "RagdollUtils\\hknpRagdollUtils.cpp", 0x1a8);
                return 0;
            }
            visitedNodes.pushBack(node);
        }
        return node;
    }
}

// keeps the internal-linkage target emitted
void* g_createConstraintTree = (void*)&ConstraintTree::createConstraintTree;
}
}   // namespace f4m_1419c3930
