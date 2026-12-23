// src/f4staging/f4blk_141ab0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ab7d30
namespace f4m_141ab7d30 {
// src: PC_PDB_2019 0x141ab7d30

// One bone's mapping into the transform set: a list of bone indices, so the
// outer array's element destructor is itself an hkArray teardown (stride 0x10,
// freeing sizeof(hkInt16) * capacity).
class hkMeshBoneIndexMapping
{
public:
    hkArray<hkInt16, hkContainerHeapAllocator> m_boneIndices;
};

class __declspec(novtable) hkIndexedTransformSet : public hkReferencedObject
{
public:
    virtual ~hkIndexedTransformSet();

private:
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;                    // 0x10
    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_inverseMatrices;             // 0x20
    hkArray<hkInt16, hkContainerHeapAllocator> m_matricesOrder;                  // 0x30
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_matricesNames;              // 0x40
    hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> m_indexMappings;   // 0x50
    hkBool m_allMatricesAreAffine;                                               // 0x60
};

hkIndexedTransformSet::~hkIndexedTransformSet()
{
}
}   // namespace f4m_141ab7d30
