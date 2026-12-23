// src/f4staging/f4blk_1421e0000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421e2780
namespace f4m_1421e2780 {
namespace Scaleform {
namespace Render {

template<class T>
class Rect {
public:
    T x1, y1, x2, y2;
};

template<class T>
class __declspec(align(16)) Matrix2x4 {
public:
    Matrix2x4& SetParlToParl(const T* source, const T* destination);

    T GetDeterminant() const
    {
        return M[0][0] * M[1][1] - M[0][1] * M[1][0];
    }

    T GetScale() const
    {
        const T diagonal = 0.7071067811865475244f;
        const T x = M[0][1] * diagonal + M[0][0] * diagonal;
        const T y = M[1][1] * diagonal + M[1][0] * diagonal;
        return sqrtf(x * x + y * y);
    }

    void ClearNonScaleTerms()
    {
        M[0][1] = 0;
        M[0][2] = 0;
        M[0][3] = 0;
        M[1][0] = 0;
        M[1][2] = 0;
        M[1][3] = 0;
    }

    T M[2][4];
};

template<class T>
class __declspec(align(16)) Matrix3x4 {
    T M[3][4];
};

template<class T>
class __declspec(align(16)) Matrix4x4 {
public:
    void MultiplyMatrix(const Matrix4x4& lhs, const Matrix3x4<T>& rhs);
    void TransformHomogeneousAndScaleCorners(const Rect<T>& bounds, T width, T height, T* corners) const;

private:
    T M[4][4];
};

namespace MatrixPoolImpl {

struct ElementsInfo {
    uint8_t OtherOffsets[4];
    uint8_t MatrixOffset;
};

extern "C" const ElementsInfo DAT_143872fd0[16];
extern "C" const Matrix3x4<float> DAT_1458d0810;

struct DataHeader {
    const Matrix3x4<float>& GetMatrix3D() const
    {
        const int matrixOffset = GetElementInfo().MatrixOffset * 16;
        const char* elements = reinterpret_cast<const char*>(this + 1);
        return *reinterpret_cast<const Matrix3x4<float>*>(elements + matrixOffset);
    }

    const ElementsInfo& GetElementInfo() const
    {
        return DAT_143872fd0[Format & ElementMask];
    }

    enum { ElementMask = 0xf };
    char HeaderFields[0xf];
    uint8_t Format;
};

struct EntryHandle {
    const DataHeader* Header;
};

class HMatrix {
public:
    bool Has3D() const
    {
        return ((Handle->Header->Format >> Matrix3DFlagBit) & 1) != 0;
    }

    const Matrix3x4<float>& GetMatrix3D() const
    {
        if (!Has3D())
            return DAT_1458d0810;

        return Handle->Header->GetMatrix3D();
    }

private:
    enum { Matrix3DFlagBit = 4 };
    const EntryHandle* Handle;
};

} // namespace MatrixPoolImpl

class MeshBase;
class VertexOutput;

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData(MeshBase*, VertexOutput*, unsigned);
    virtual void OnEvict(MeshBase*);
    virtual Rect<float> GetIdentityBounds() const;
};

class MeshProviderRefCount {
protected:
    virtual ~MeshProviderRefCount();

private:
    unsigned RefCount;
};

class ShapeMeshProvider : public MeshProviderRefCount, public MeshProvider {
public:
    unsigned GetLayerStroke(unsigned layer) const { return DrawLayers[layer].StrokeStyle; }

private:
    struct DrawLayer {
        unsigned ShapePos;
        unsigned FillCount;
        unsigned FillIndex;
        unsigned StrokeStyle;
        unsigned ImageType;
    };

    char KeySupportFields[0x10];
    const DrawLayer* DrawLayers;
};

class TreeShape {
public:
    class NodeData {
    public:
        char TreeNodeFields[0x90];
        const ShapeMeshProvider* MeshProvider;
    };
};

class Viewport {
public:
    int BufferWidth, BufferHeight;
    int Left, Top, Width, Height;
};

class TreeRoot {
public:
    class NodeData {
    public:
        char ContainerFields[0xa0];
        Viewport View;
    };
};

namespace ContextImpl {

struct Entry {
    char EntryFields[0x38];
};

struct SnapshotPage {
    char SnapshotFields[0x28];
    uintptr_t TaggedData[72];
};

struct EntryPage {
    char PageFields[0x28];
    const SnapshotPage* Display;
    void* ChangePage;
    Entry Entries[72];
};

} // namespace ContextImpl

class TreeCacheRoot {
public:
    const TreeRoot::NodeData* GetDisplayData() const
    {
        const uintptr_t address = reinterpret_cast<uintptr_t>(Node);
        const uintptr_t pageAddress = address & ~uintptr_t(4095);
        const ContextImpl::EntryPage* page = reinterpret_cast<const ContextImpl::EntryPage*>(pageAddress);
        const ptrdiff_t entryOffset = address - pageAddress - offsetof(ContextImpl::EntryPage, Entries);
        const unsigned index = static_cast<unsigned>(entryOffset / ptrdiff_t(sizeof(ContextImpl::Entry)));
        const uintptr_t data = page->Display->TaggedData[index];
        return reinterpret_cast<const TreeRoot::NodeData*>(data & ~uintptr_t(1));
    }

private:
    char CacheFields[0x20];
    const ContextImpl::Entry* Node;
};

struct ToleranceParams {
    float OtherTolerances[16];
    float MinDet3D;
    float MinScale3D;
};

struct Renderer2DImpl {
    char RenderFields[0xcd8];
    ToleranceParams Tolerances;
};

class TreeCacheShapeLayer {
public:
    void getShapeMatrixFrom3D(const TreeShape::NodeData* shape, Matrix2x4<float>* matrix,
                              const Matrix4x4<float>& viewProj) const;

private:
    char CacheLinks[0x18];
    const TreeCacheRoot* Root;
    const ContextImpl::Entry* Node;
    const Renderer2DImpl* Renderer;
    char MeshFields[0x80];
    MatrixPoolImpl::HMatrix Matrix;
    char ShapeLayerFields[0x14];
    unsigned Layer;
};

struct ShapeProjectionWorkspace {
    explicit ShapeProjectionWorkspace(const ShapeMeshProvider* mesh)
        : Bounds(mesh->GetIdentityBounds())
    {
    }

    float ShapeCorners[6];
    __declspec(align(16)) Rect<float> Bounds;
    Matrix4x4<float> Projected;
    __declspec(align(16)) float ProjectedCorners[8];
};

// src: PC_PDB_2019 0x1421e2780
void TreeCacheShapeLayer::getShapeMatrixFrom3D(const TreeShape::NodeData* shape, Matrix2x4<float>* matrix,
                                               const Matrix4x4<float>& viewProj) const
{
    ShapeProjectionWorkspace projection(shape->MeshProvider);
    const ToleranceParams& tolerances = Renderer->Tolerances;
    projection.Projected.MultiplyMatrix(viewProj, Matrix.GetMatrix3D());

    const Viewport& viewport = Root->GetDisplayData()->View;
    projection.Projected.TransformHomogeneousAndScaleCorners(
        projection.Bounds, static_cast<float>(viewport.Width), static_cast<float>(viewport.Height),
        projection.ProjectedCorners);

    projection.ShapeCorners[0] = projection.Bounds.x1;
    projection.ShapeCorners[1] = projection.Bounds.y1;
    projection.ShapeCorners[2] = projection.Bounds.x2;
    projection.ShapeCorners[3] = projection.Bounds.y1;
    projection.ShapeCorners[4] = projection.Bounds.x2;
    projection.ShapeCorners[5] = projection.Bounds.y2;
    matrix->SetParlToParl(projection.ShapeCorners, projection.ProjectedCorners);

    if (fabsf(matrix->GetDeterminant()) < tolerances.MinDet3D) {
        const float scale = matrix->GetScale();
        matrix->ClearNonScaleTerms();
        matrix->M[0][0] = scale;
        matrix->M[1][1] = scale;
    }

    if (shape->MeshProvider->GetLayerStroke(Layer)) {
        float strokeScale = matrix->GetScale();
        const float minScale = tolerances.MinScale3D;
        if (strokeScale < minScale)
            strokeScale = minScale;
        matrix->M[0][0] = strokeScale;
        matrix->M[1][1] = strokeScale;
        matrix->ClearNonScaleTerms();
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421e2780
