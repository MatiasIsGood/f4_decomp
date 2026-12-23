// src/f4staging/f4blk_1421d0000_9_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d9280
namespace f4m_1421d9280 {
namespace Scaleform {
namespace Render {
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };
enum ShapePathType : int;
struct FillStyleType;
struct StrokeStyleType;

struct ShapePosInfo {
    unsigned char ReaderState[0x38];
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();
    virtual bool IsEmpty() const;
    virtual unsigned int GetFillStyleCount() const;
    virtual unsigned int GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned int index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned int index, StrokeStyleType* style) const;
    virtual unsigned int GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* position, float* coordinates, unsigned int* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* position, float* coordinates) const;

private:
    unsigned int RefCount;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatPathState[0x58];
};

struct MorphShapeData {
    unsigned char StyleState[0x48];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    virtual PathEdgeType ReadEdge(ShapePosInfo* position, float* coordinates) const;

private:
    const ShapeDataInterface* pShapeData;
    const MorphShapeData* pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
};

// src: PC_PDB_2019 0x1421d9280
PathEdgeType MorphInterpolator::ReadEdge(ShapePosInfo* position, float* coordinates) const {
    if (!pMorphData)
        return pShapeData->ReadEdge(position, coordinates);

    float target[6];
    PathEdgeType edge = pMorphData->Shape1.ReadEdge(position, coordinates);
    pMorphData->Shape2.ReadEdge(&Pos2, target);
    if (edge != Edge_EndPath) {
        coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
        coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
        if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
            coordinates[2] += (target[2] - coordinates[2]) * MorphRatio;
            coordinates[3] += (target[3] - coordinates[3]) * MorphRatio;
            if (edge == Edge_CubicTo) {
                coordinates[4] += (target[4] - coordinates[4]) * MorphRatio;
                coordinates[5] += (target[5] - coordinates[5]) * MorphRatio;
            }
        }
    }
    return edge;
}
}
}
}   // namespace f4m_1421d9280

// @f4 0x1421d9710
namespace f4m_1421d9710 {
namespace Scaleform {
namespace Render {

enum ShapePathType {
    Shape_EndShape,
    Shape_NewPath,
    Shape_NewLayer
};

enum { Edge_MaxCoord = 6 };

struct ShapePosInfo {
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
};

class ShapeDataInterface {
public:
    virtual ~ShapeDataInterface();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;

    volatile int RefCount;
};

template <class C>
class Ptr {
public:
    C* pObject;
    C* operator->() const { return pObject; }
    bool operator==(const C* p) const { return pObject == p; }
};

struct MorphShapeDataLayout {
    char pad00[0x48];
    char Shape1[0x68];
    char Shape2[0x68];
};

class MorphInterpolator : public ShapeDataInterface {
public:
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;

    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeDataLayout> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo Pos2s;
};

// src: PC_PDB_2019 0x1421d9710
ShapePathType MorphInterpolator::ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const
{
    if (pMorphData == 0)
        return pShapeData->ReadPathInfo(pos1, coord1, styles1);

    ShapePathType pathType = reinterpret_cast<ShapeDataInterface*>(pMorphData->Shape1)->ReadPathInfo(pos1, coord1, styles1);
    float coord2[Edge_MaxCoord];
    unsigned styles2[3];
    reinterpret_cast<ShapeDataInterface*>(pMorphData->Shape2)->ReadPathInfo(&Pos2, coord2, styles2);
    if (pathType != Shape_EndShape)
    {
        coord1[0] += (coord2[0] - coord1[0]) * MorphRatio;
        coord1[1] += (coord2[1] - coord1[1]) * MorphRatio;
    }
    return pathType;
}

}
}
}   // namespace f4m_1421d9710
