// src/f4staging/f4blk_141fe0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141feb220
namespace f4m_141feb220 {
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdConvexCellsTree2D;
class hkcdConvexCellsCollection {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
};
class hkcdConvexCellsTree3D : public hkReferencedObject {
public:
    hkcdConvexCellsTree3D(hkcdPlanarGeometry*, bool);
    hkcdConvexCellsCollection::CellId createBoundaryCell();
};
class hkcdPlanarSolid : public hkReferencedObject {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned, 0xffffffff, NodeIdDiscriminant> NodeId;
    struct Node {
        unsigned uiUnknown00; // meaning unknown
        unsigned uiUnknown04; // meaning unknown
        unsigned uiUnknown08; // meaning unknown
        NodeId uiUnknown0C; // meaning unknown
        unsigned uiUnknown10; // meaning unknown
        unsigned uiUnknown14; // meaning unknown
        unsigned uiUnknown18; // meaning unknown

        Node() : uiUnknown00(-1), uiUnknown18(15) {}
    };
    struct NodeStorage : hkReferencedObject {
        hkArray<Node> uiUnknown10; // meaning unknown
        NodeId uiUnknown20; // meaning unknown
    };
    hkcdPlanarEntityDebugger* uiUnknown10; // meaning unknown
    NodeStorage* uiUnknown18; // meaning unknown
    const hkcdPlanarGeometryPlanesCollection* uiUnknown20; // meaning unknown
    NodeId uiUnknown28; // meaning unknown
};
class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
};
struct hkcdBspBooleanImpl {
    hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
    hkcdConvexCellsTree3D* m_regions;
    hkcdConvexCellsTree2D* m_regions2d;
    bool m_swapInputTrees;
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];

    void setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand*, hkcdPlanarGeometry&);
};

// src: PC_PDB_2019 0x141feb220
void hkcdBspBooleanImpl::setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom)
{
    hkcdPlanarSolid* solid = inputOutputOperand->m_solid;
    m_result[0] = inputOutputOperand;
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(72);
    m_regions = new (memory) hkcdConvexCellsTree3D(&commonGeom, false);
    hkcdConvexCellsCollection::CellId firstRegionId = m_regions->createBoundaryCell();

    hkcdPlanarSolid::NodeStorage* storage = solid->uiUnknown18;
    hkcdPlanarSolid::NodeId nodeId = storage->uiUnknown20;
    if (nodeId.value() != hkcdPlanarSolid::NodeId::InvalidValue) {
        storage->uiUnknown20 = storage->uiUnknown10[storage->uiUnknown20.value()].uiUnknown0C;
        storage->uiUnknown10[nodeId.value()].uiUnknown0C = hkcdPlanarSolid::NodeId(-1);
    } else {
        storage->uiUnknown10.expandOne().uiUnknown0C = hkcdPlanarSolid::NodeId(-1);
        nodeId = hkcdPlanarSolid::NodeId(storage->uiUnknown10.getSize() - 1);
    }

    hkcdPlanarSolid::Node& node = solid->uiUnknown18->uiUnknown10[nodeId.value()];
    node.uiUnknown10 = 0x0fffffff;
    node.uiUnknown14 = 0;
    node.uiUnknown04 = node.uiUnknown08 = -1;
    node.uiUnknown18 = 0;

    hkcdPlanarSolid::Node& root = solid->uiUnknown18->uiUnknown10[nodeId.value()];
    root.uiUnknown00 = -1;
    root.uiUnknown14 = firstRegionId.value();
    root.uiUnknown18 = 3;
    solid->uiUnknown28 = nodeId;
}
}   // namespace f4m_141feb220
