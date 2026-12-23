// src/f4staging/f4blk_140240000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140240160
namespace f4m_140240160 {
// FUN_140240160: 89 bytes.
// Real name (PC_PDB_2019): PowerUtils::PowerGrid::CalculateCapacityAndLoad
// Declaration: void PowerUtils::PowerGrid::CalculateCapacityAndLoad()
// Decorated: ?CalculateCapacityAndLoad@PowerGrid@PowerUtils@@QEAAXXZ
// Original source file: Shared/misc/Workshop.cpp
// Tag it: // src: PC_PDB_2019 0x140240160

namespace PowerUtils
{
    struct GridAdjacencyMapNode;

    class PowerGrid
    {
    public:
        void CalculateCapacityAndLoad();

        uint64_t adjacencyMapHeader;    // 0x0
        char adjacencyTable[0x60];      // 0x8
        float fCapacity;                // 0x68
        float fLoad;                    // 0x6c
    };
}

// std::_Func_base<ForEachResult, GridAdjacencyMapNode&>: the callable held by the std::function.
class NodeFunctionImpl
{
public:
    virtual NodeFunctionImpl* _Copy(void* apWhere) const;
    virtual NodeFunctionImpl* _Move(void* apWhere);
    virtual int _Do_call(PowerUtils::GridAdjacencyMapNode& arNode);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDealloc);
};

// std::_Func_impl<_Callable_obj<lambda>>'s vtable for the lambda that sums each node's capacity and load.
extern const void* DAT_142c66888;

// std::function<ForEachResult(GridAdjacencyMapNode&)> holding the lambda (capturing the grid) in its small buffer.
struct NodeFunction
{
    __forceinline ~NodeFunction()
    {
        if (pImpl)
            pImpl->_Delete_this(pImpl != (NodeFunctionImpl*)this);
    }

    const void* pVtable;
    PowerUtils::PowerGrid* pGrid;
    void* pSpare;
    NodeFunctionImpl* pImpl;
};

// BSTScatterTableBase<...>::ForEachImpl<lambda>: the hash map's ForEach, given a wrapper holding the functor by reference.
struct NodeFunctionRef
{
    NodeFunction* pFunction;
};
void FUN_140224e50(void* apTable, NodeFunctionRef& arFunctor);

void PowerUtils::PowerGrid::CalculateCapacityAndLoad()
{
    fCapacity = 0.0f;
    fLoad = 0.0f;
    NodeFunction kFunction;
    kFunction.pVtable = &DAT_142c66888;
    kFunction.pGrid = this;
    kFunction.pImpl = (NodeFunctionImpl*)&kFunction;
    NodeFunctionRef kRef = { &kFunction };
    FUN_140224e50(adjacencyTable, kRef);
}
}   // namespace f4m_140240160
