// src/f4staging/f4blk_1421e0000_0_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1421e0c50
namespace f4m_1421e0c50 {
namespace Scaleform {
class RefCountVImpl {
    unsigned RefCount;

public:
    virtual ~RefCountVImpl();
};

namespace Render {
class BundleEntryRange;
class FillData;
class Image;
class MeshBase;
class Renderer2DImpl;
class StrokeGenerator;
class Texture;
class TreeCacheRoot;
class VertexOutput;
struct ToleranceParams;
struct TransformArgs;
enum EdgeAAMode : int;
enum TransformFlags : int;
template <class T> class Rect;

extern "C" const __m128 DAT_142c68f30;
extern "C" const __m128 DAT_142c4c7e0;

template <class T> class Matrix2x4 {
    __declspec(align(16)) T M[2][4];

public:
    void SetIdentity()
    {
        _mm_store_ps(M[0], DAT_142c68f30);
        _mm_store_ps(M[1], DAT_142c4c7e0);
    }

    Matrix2x4& operator=(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        return *this;
    }
};

template <class T> class Matrix4x4 {
    __declspec(align(16)) T M[4][4];
};

class MeshProvider {
public:
    virtual ~MeshProvider();
    virtual void AddRef();
    virtual void Release();
    virtual bool GetData(MeshBase*, VertexOutput*, unsigned);
    virtual void OnEvict(MeshBase*);
    virtual Rect<float> GetIdentityBounds() const;
    virtual Rect<float> GetBounds(const Matrix2x4<float>&) const;
    virtual Rect<float> GetCorrectBounds(const Matrix2x4<float>&, float, StrokeGenerator*,
                                        const ToleranceParams*) const;
    virtual bool HitTestShape(const Matrix2x4<float>&, float, float, float, StrokeGenerator*,
                              const ToleranceParams*) const;
    virtual unsigned GetLayerCount() const;
    virtual unsigned GetFillCount(unsigned layer, unsigned flags) const;
    virtual void GetFillData(FillData*, unsigned layer, unsigned fill, unsigned flags);
    virtual void GetFillMatrix(MeshBase*, Matrix2x4<float>*, unsigned layer, unsigned fill,
                               unsigned flags);
};

class ShapeMeshProvider : public RefCountVImpl, public MeshProvider {};

namespace ContextImpl {
class EntryData;
struct EntryPage;

class Entry {
    char EntryState[0x38];

protected:
    const EntryData* GetDisplayData() const;
};

struct EntryDataPage {
    char PageState[0x28];
    uintptr_t Entries[72];

    const EntryData* GetEntry(unsigned index) const
    {
        return reinterpret_cast<const EntryData*>(Entries[index] & ~uintptr_t(1));
    }
};

struct EntryPage {
    char PageState[0x28];
    EntryDataPage* pDisplayPage;
    char PageEnd[8];
    Entry Entries[72];
};

inline const EntryData* Entry::GetDisplayData() const
{
    const EntryPage* page =
        reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    const unsigned index = static_cast<unsigned>(this - page->Entries);
    return page->pDisplayPage->GetEntry(index);
}
} // namespace ContextImpl

class TreeNode : public ContextImpl::Entry {
public:
    class NodeData;
};

class TreeShape : public TreeNode {
public:
    class NodeData {
        char NodeState[0x90];

    public:
        ShapeMeshProvider* pMeshProvider;
        float MorphRatio;
    };

    const NodeData* GetDisplayData() const
    {
        return reinterpret_cast<const NodeData*>(Entry::GetDisplayData());
    }
};

namespace MatrixPoolImpl {
struct DataHeader {
    char AllocationState[0xf];
    unsigned char Format;
};

struct EntryHandle {
    DataHeader* pHeader;
};

struct MatrixElementOffsets {
    unsigned char Matrix;
    unsigned char OptionalElements[4];
};
extern "C" const MatrixElementOffsets DAT_143872fd4[16];

class HMatrix {
    enum { HasMatrix3D = 0x10, OptionalElementsMask = 0xf };
    EntryHandle* pHandle;

public:
    bool Has3D() const { return (pHandle->pHeader->Format & HasMatrix3D) != 0; }

    const Matrix2x4<float>& GetMatrix2D() const
    {
        const DataHeader* header = pHandle->pHeader;
        const int offset = DAT_143872fd4[header->Format & OptionalElementsMask].Matrix << 4;
        return *reinterpret_cast<const Matrix2x4<float>*>(reinterpret_cast<const char*>(header + 1) + offset);
    }

    void SetTextureMatrix(const Matrix2x4<float>& matrix, unsigned index);
};
} // namespace MatrixPoolImpl

class PrimitiveFill {
    char FillState[0x20];
    Texture* pTextures[2];

public:
    Texture* GetTexture(unsigned index) const { return pTextures[index]; }
};

class Primitive {
    char PrimitiveState[0x20];

public:
    PrimitiveFill* pFill;
};

class Bundle {
    char BundleState[0x48];
};

class PrimitiveBundle : public Bundle {
public:
    Primitive Prim;
};

class BundleEntry {
    char EntryState[0x28];

public:
    Bundle* pBundle;
};

class MeshKey {
    char KeyState[0x18];

public:
    MeshBase* pMesh;
};

class TreeCacheNode {
protected:
    enum {
        CF_EdgeAA_Mask = 0xc,
        CF_EdgeAA_On = 4,
        CF_PartOfMask = 0x40,
        CF_PartOfScale9 = 0x80
    };

    TreeCacheNode* pPrev;
    TreeCacheNode* pNext;
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer;
    TreeCacheNode* pParent;
    char CacheState[0x10];
    unsigned short Depth;
    unsigned short Flags;
    char CacheEnd[0x24];

public:
    const TreeNode* GetNode() const { return pNode; }

    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned);
    virtual void UpdateChildSubtree(const TreeNode::NodeData*, unsigned short);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData*, const TransformArgs&, TransformFlags);
    virtual void propagateMaskFlag(unsigned);
    virtual void propagateScale9Flag(unsigned);
    virtual void propagateEdgeAA(EdgeAAMode);
    virtual void propagate3DFlag(unsigned);
    virtual void UpdateBundle();
    virtual bool GetPatternChain(BundleEntryRange*, unsigned);
    virtual bool IsPatternChainValid() const;
    virtual void forceUpdateImages();

    Matrix4x4<float> GetViewProj() const;
};

class TreeCacheMeshBase : public TreeCacheNode {
protected:
    BundleEntry SorterShapeNode;
    char MeshCacheState[0x10];
    MatrixPoolImpl::HMatrix M;

    virtual void ComputeFinalMatrix(const TransformArgs&, TransformFlags);

public:
    virtual MeshBase* GetMesh();
    virtual void RemoveMesh();
};

class TreeCacheShapeLayer : public TreeCacheMeshBase {
    MeshKey* pMeshKey;
    Image* pImage;
    bool Complex;
    unsigned Layer;

    const TreeShape::NodeData* GetShapeDisplayData() const
    {
        const TreeNode* node;
        if (!pNode)
            node = pParent->GetNode();
        else
            node = pNode;
        return static_cast<const TreeShape*>(node)->GetDisplayData();
    }

    bool updateMeshKey(Renderer2DImpl*, ShapeMeshProvider*, float, const Matrix2x4<float>&,
                       unsigned meshGenFlags, unsigned* keyFlags);

public:
    virtual MeshBase* GetMesh();
    const TreeShape::NodeData* GetShapeNodeData() const;
    ShapeMeshProvider* GetMeshProvider() const;
    void getShapeMatrixFrom3D(const TreeShape::NodeData*, Matrix2x4<float>*,
                              const Matrix4x4<float>&) const;
};

enum MeshGenFlags { MeshGen_EdgeAA = 1, MeshGen_Mask = 2, MeshGen_Scale9 = 8 };

// src: PC_PDB_2019 0x1421e0c50
MeshBase* TreeCacheShapeLayer::GetMesh()
{
    if (pRoot && (!pMeshKey || !pMeshKey->pMesh)) {
        unsigned meshGenFlags;
        if (Flags & CF_PartOfMask)
            meshGenFlags = MeshGen_Mask;
        else {
            meshGenFlags = 0;
            if ((Flags & CF_EdgeAA_Mask) == CF_EdgeAA_On)
                meshGenFlags = MeshGen_EdgeAA;
        }
        if (Flags & CF_PartOfScale9)
            meshGenFlags |= MeshGen_Scale9;

        Matrix2x4<float> viewMatrix;
        if (M.Has3D()) {
            const Matrix4x4<float> viewProj = GetViewProj();
            getShapeMatrixFrom3D(GetShapeNodeData(), &viewMatrix, viewProj);
        } else {
            viewMatrix = M.GetMatrix2D();
        }

        const float morphRatio = GetShapeDisplayData()->MorphRatio;
        updateMeshKey(pRenderer, GetShapeDisplayData()->pMeshProvider,
                      morphRatio, viewMatrix, meshGenFlags, nullptr);

        if (!Complex && SorterShapeNode.pBundle &&
            static_cast<const PrimitiveBundle*>(SorterShapeNode.pBundle)->Prim.pFill->GetTexture(0)) {
            Matrix2x4<float> textureMatrix;
            textureMatrix.SetIdentity();
            GetMeshProvider()->GetFillMatrix(pMeshKey->pMesh, &textureMatrix, Layer, 0, meshGenFlags);
            M.SetTextureMatrix(textureMatrix, 0);
        }
    }
    return pMeshKey ? pMeshKey->pMesh : nullptr;
}
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421e0c50
