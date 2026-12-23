// src/f4staging/f4blk_141570000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14157ff80
namespace f4m_14157ff80 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


void* FUN_14157ff80(Object* apArg1)
{
    return &apArg1->m60->m20;
}
}   // namespace f4m_14157ff80

// @f4 0x14157ff90
namespace f4m_14157ff90 {
// The static mesh tree: only its primitive list is used here.
struct hkcdStaticMeshTreeBase {
    // Four vertex indices; repeated indices tell triangles and custom primitives from quads.
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };

        Type getType() const
        {
            const int i3 = m_indices[3];
            const int i2 = m_indices[2];
            const int i1 = m_indices[1];
            if (i3 == i2) {
                return i2 == i1 ? CUSTOM : TRIANGLE;
            }
            if (m_indices[0] == 0xde && i1 == 0xad && i2 == 0xde && i3 == i1) {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    char unk00[0x50];
    hkArray<Primitive> m_primitives;
};

// The shared data of a compressed mesh shape (a counted object holding the mesh tree).
struct hknpCompressedMeshShapeData {
    char unk00[0x10];
    hkcdStaticMeshTreeBase m_meshTree;
};

// The composite shape base; its own members are not used here.
class hknpCompositeShape {
protected:
    char unk00[0x60];
};

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    const hkcdStaticMeshTreeBase* getMesh() const { return &m_data->m_meshTree; }

protected:
    void computeRuntimeInfo();

    hknpCompressedMeshShapeData* m_data;
    char m_quadIsFlat[24];
    char m_triangleIsInterior[24];
    int m_numTriangles;
    int m_numConvexShapes;
};

// src: PC_PDB_2019 0x14157ff90
void hknpCompressedMeshShape::computeRuntimeInfo()
{
    m_numTriangles = 0;
    m_numConvexShapes = 0;
    const hkcdStaticMeshTreeBase* mesh = getMesh();
    for (int primitiveIndex = 0; primitiveIndex < mesh->m_primitives.getSize(); primitiveIndex++) {
        switch (mesh->m_primitives[primitiveIndex].getType()) {
        case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
            m_numTriangles++;
            break;
        case hkcdStaticMeshTreeBase::Primitive::QUAD:
            m_numTriangles += 2;
            break;
        case hkcdStaticMeshTreeBase::Primitive::CUSTOM:
            m_numConvexShapes++;
            break;
        }
    }
}
}   // namespace f4m_14157ff90
