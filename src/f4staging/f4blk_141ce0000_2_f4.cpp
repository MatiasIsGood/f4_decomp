// src/f4staging/f4blk_141ce0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141ce2a50
namespace f4m_141ce2a50 {
// src: PC_PDB_2019 0x141ce2a50
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 DAT_145c08da0; // NiPoint3::ZERO
class NiColorA;
class NiMatrix3;

class BSShapeConstructor
{
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

class BSOrientedBoxConstructor : public BSShapeConstructor
{
public:
    BSOrientedBoxConstructor(const NiPoint3& arLeftVertex, const NiPoint3& arRightVertex, float afDepth, float afHeight)
        : kLeftVertex(arLeftVertex), kRightVertex(arRightVertex), fDepth(afDepth), fHeight(afHeight) {}
    NiPoint3 kLeftVertex;
    NiPoint3 kRightVertex;
    float fDepth;
    float fHeight;
};

class BSGeometryConstructor
{
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddOrientedWireBox(const NiPoint3& arLeftVertex, const NiPoint3& arRightVertex, float afDepth, float afHeight, const NiColorA& arColor, const NiMatrix3& arOrientation);
};

void BSGeometryConstructor::AddOrientedWireBox(const NiPoint3& arLeftVertex, const NiPoint3& arRightVertex, float afDepth, float afHeight, const NiColorA& arColor, const NiMatrix3& arOrientation)
{
    BSOrientedBoxConstructor orientedBoxConstructor(arLeftVertex, arRightVertex, afDepth, afHeight);
    AddWireShape(orientedBoxConstructor, DAT_145c08da0, arColor, arOrientation);
}
}   // namespace f4m_141ce2a50

// @f4 0x141ce2c00
namespace f4m_141ce2c00 {
// src: PC_PDB_2019 0x141ce2c00

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3 operator-(const NiPoint3& kPt) const { return NiPoint3(x - kPt.x, y - kPt.y, z - kPt.z); }

    float x;
    float y;
    float z;
};

class NiColorA;
class NiMatrix3;

class BSShapeConstructor {
public:
    virtual ~BSShapeConstructor();
};

// Builds an arrow of the given head size along a direction.
class BSArrowConstructor : public BSShapeConstructor {
public:
    BSArrowConstructor(float afSize, const NiPoint3& arDirection) : fSize(afSize), kDirection(arDirection) {}

    float fSize;
    NiPoint3 kDirection;
};

class BSGeometryConstructor {
public:
    void AddWireShape(BSShapeConstructor& arShape, const NiPoint3& arPosition, const NiColorA& arColor,
                      const NiMatrix3& arOrientation);
    void AddWireArrow(const NiPoint3& arStart, const NiPoint3& arEnd, float afSize, const NiColorA& arColor,
                      const NiMatrix3& arOrientation);
};

// Adds a wire arrow from the start point to the end point.
void BSGeometryConstructor::AddWireArrow(const NiPoint3& arStart, const NiPoint3& arEnd, float afSize,
                                         const NiColorA& arColor, const NiMatrix3& arOrientation)
{
    BSArrowConstructor kArrow(afSize, arEnd - arStart);
    AddWireShape(kArrow, arStart, arColor, arOrientation);
}
}   // namespace f4m_141ce2c00

// @f4 0x141ce2e00
namespace f4m_141ce2e00 {
class NiPoint3;
class NiColorA;
class NiMatrix3;

class BSShapeConstructor
{
public:
    BSShapeConstructor() {}
    virtual ~BSShapeConstructor();
};

extern float DAT_14609a124;

class BSDiskConstructor : public BSShapeConstructor
{
public:
    BSDiskConstructor(float afRadius) : fRadius(afRadius), fInnerRadius(0.0f), fThickness(DAT_14609a124), uiSegments(0x24) {}

    float fRadius;
    float fInnerRadius;
    float fThickness;
    uint32_t uiSegments;
};

class BSGeometryConstructor
{
public:
    void AddDisk(float afRadius, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
    void AddShape(BSShapeConstructor& arShape, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce2e00
void BSGeometryConstructor::AddDisk(float afRadius, const NiPoint3& arCenter, const NiColorA& arColor, const NiMatrix3& arOrientation)
{
    BSDiskConstructor kDisk(afRadius);
    AddShape(kDisk, arCenter, arColor, arOrientation);
}
}   // namespace f4m_141ce2e00

// @f4 0x141ce2ee0
namespace f4m_141ce2ee0 {
class NiColorA
{
public:
    float red;
    float green;
    float blue;
    float alpha;
};

class NiMatrix3;
class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }

    unsigned int GetSize() const { return this->size; }
    bool SetSize(unsigned int count);
    T& operator[](size_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor();
    virtual bool CreateData(BSScrapArray<NiPoint3>& vertices, BSScrapArray<NiColorA>& colors,
                            BSScrapArray<unsigned short>& indices);
};

class BSNiTriShapeConstructor
{
public:
    void AddTriangles(const BSScrapArray<NiPoint3>& vertices, const BSScrapArray<NiColorA>& colors,
                      const BSScrapArray<unsigned short>& indices);

private:
    unsigned char triangleData[0x28];
};

class BSGeometryConstructor
{
public:
    void AddShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color,
                  const NiMatrix3& rotation);

protected:
    void TransformVertices(BSScrapArray<NiPoint3>& vertices, const NiPoint3& position, const NiMatrix3& rotation);

private:
    BSNiTriShapeConstructor triangles;
};

// src: PC_PDB_2019 0x141ce2ee0
void BSGeometryConstructor::AddShape(BSShapeConstructor& shape, const NiPoint3& position, const NiColorA& color,
                                     const NiMatrix3& rotation)
{
    BSScrapArray<NiPoint3> vertices;
    BSScrapArray<NiColorA> colors;
    BSScrapArray<unsigned short> indices;
    shape.CreateData(vertices, colors, indices);
    if (vertices.GetSize()) {
        TransformVertices(vertices, position, rotation);
        const unsigned int vertexCount = vertices.GetSize();
        if (colors.GetSize() != vertexCount) {
            colors.SetSize(vertexCount);
            for (unsigned int index = 0; index < vertexCount; ++index) {
                colors[index] = color;
            }
        }
        triangles.AddTriangles(vertices, colors, indices);
    }
}
}   // namespace f4m_141ce2ee0
