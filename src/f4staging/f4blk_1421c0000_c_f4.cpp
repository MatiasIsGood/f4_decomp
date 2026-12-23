// src/f4staging/f4blk_1421c0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421cc140
namespace f4m_1421cc140 {
namespace Scaleform {

typedef size_t UPInt;

template <class T, class S>
inline T* ConstructAlt(void* p, const S& source)
{
    return ::new (p) T(source);
}

namespace Render {

namespace ContextImpl {

template <class C>
struct NonlocalCloneArg
{
    const C* pC;

    NonlocalCloneArg(const C& c) : pC(&c) {}
    NonlocalCloneArg(const NonlocalCloneArg& src) : pC(src.pC) {}
};

}

class TreeNodeArray
{
public:
    TreeNodeArray() { pData[0] = pData[1] = 0; }

    UPInt pData[2];
};

class TreeNode
{
public:
    class NodeData
    {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src);
        virtual ~NodeData();

        char nodeState[0x88];
    };
};

class TreeContainer : public TreeNode
{
public:
    class NodeData : public TreeNode::NodeData
    {
    public:
        NodeData(ContextImpl::NonlocalCloneArg<NodeData> src)
            : TreeNode::NodeData(ContextImpl::NonlocalCloneArg<TreeNode::NodeData>(*src.pC))
        {
        }
        virtual ~NodeData();

        TreeNodeArray Children;
    };
};

}

// src: PC_PDB_2019 0x1421cc140
template Render::TreeContainer::NodeData* ConstructAlt<Render::TreeContainer::NodeData, Render::ContextImpl::NonlocalCloneArg<Render::TreeContainer::NodeData> >(
    void* p, const Render::ContextImpl::NonlocalCloneArg<Render::TreeContainer::NodeData>& source);

}
}   // namespace f4m_1421cc140
