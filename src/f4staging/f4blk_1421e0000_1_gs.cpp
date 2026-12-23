// src/f4staging/f4blk_1421e0000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421e1210
namespace f4m_1421e1210 {
namespace Scaleform { namespace Render {

template<class T> class Matrix3x4 {
public:
    T M[3][4];
    Matrix3x4() {}
};

template<class T> class Matrix4x4 {
public:
    T M[4][4];
    Matrix4x4() {}
    Matrix4x4(const Matrix4x4& s) { Copy(s); }
    Matrix4x4& operator=(const Matrix4x4& s) { Copy(s); return *this; }
    // The game copies the matrix as sixteen separate 32-bit words (not float moves, not a block move).
    __forceinline void Copy(const Matrix4x4& s)
    {
        const uint32_t* a = (const uint32_t*)s.M;
        uint32_t* b = (uint32_t*)M;
        b[0] = a[0];
        b[1] = a[1];
        b[2] = a[2];
        b[3] = a[3];
        b[4] = a[4];
        b[5] = a[5];
        b[6] = a[6];
        b[7] = a[7];
        b[8] = a[8];
        b[9] = a[9];
        b[10] = a[10];
        b[11] = a[11];
        b[12] = a[12];
        b[13] = a[13];
        b[14] = a[14];
        b[15] = a[15];
    }
    void MultiplyMatrix(const Matrix4x4& a, const Matrix3x4<T>& b);
    void SetIdentity()
    {
        memset(M, 0, sizeof(M));
        M[0][0] = 1; M[1][1] = 1; M[2][2] = 1; M[3][3] = 1;
    }
};

struct ViewMatrix3DStateData { char header[0x10]; Matrix3x4<float> View; };
struct ProjectionMatrix3DStateData { char header[0x10]; Matrix4x4<float> Proj; };
struct ViewMatrix3DState { void* unused; ViewMatrix3DStateData* data; };
struct ProjectionMatrix3DState { void* unused; ProjectionMatrix3DStateData* data; };

struct TransformArgs {
    float CullRect[4];
    Matrix3x4<float> Mat3D;
    const ViewMatrix3DState* viewState;
    const ProjectionMatrix3DState* projState;
    Matrix4x4<float> ViewProj;
    bool bRecomputeViewProj;
    char pad[15];
    float Mat[8];
    float Cx[8];

    const Matrix4x4<float>& GetViewProj() const;
};

// src: PC_PDB_2019 0x1421e1210
const Matrix4x4<float>& TransformArgs::GetViewProj() const
{
    TransformArgs* self = const_cast<TransformArgs*>(this);
    if (bRecomputeViewProj) {
        if (viewState && projState) {
            Matrix3x4<float> view = viewState->data->View;
            Matrix4x4<float> proj = projState->data->Proj;
            Matrix4x4<float> result;
            result.MultiplyMatrix(proj, view);
            self->ViewProj = result;
        } else {
            self->ViewProj.SetIdentity();
        }
        self->bRecomputeViewProj = false;
    }
    return ViewProj;
}

} }
}   // namespace f4m_1421e1210

// @f4 0x1421e16b0
namespace f4m_1421e16b0 {
namespace Scaleform {
namespace Render {
template <class T> struct __declspec(align(16)) RectData {
  T x1, y1, x2, y2;
};
template <class T> class Rect : public RectData<T> {
public:
  Rect() { SetRect(0, 0, 0, 0); }
  Rect(T v) { SetRect(v, v, v, v); }
  struct NoInit {};
  Rect(NoInit) {}
  Rect &operator=(const Rect &r) {
    SetRect(r.x1, r.y1, r.x2, r.y2);
    return *this;
  }
  void SetRect(T a, T b, T c, T d) {
    x1 = a;
    y1 = b;
    x2 = c;
    y2 = d;
  }
  bool operator==(const Rect &r) const {
    return x1 == r.x1 && x2 == r.x2 && y1 == r.y1 && y2 == r.y2;
  }
  bool IsEmpty() const { return x1 >= x2 || y1 >= y2; }
};
template <class T> class Matrix2x4 {
public:
  T M[2][4];
  void EncloseTransform(Rect<T> *, const Rect<T> &) const;
  Rect<T> EncloseTransform(const Rect<T> &r) const {
    Rect<T> t((typename Rect<T>::NoInit()));
    EncloseTransform(&t, r);
    return t;
  }
};
template <class T> class Matrix3x4 {
public:
  T M[3][4];
  void EncloseTransform(Rect<T> *, const Rect<T> &) const;
  Rect<T> EncloseTransform(const Rect<T> &r) const {
    Rect<T> t((typename Rect<T>::NoInit()));
    EncloseTransform(&t, r);
    return t;
  }
};
namespace ContextImpl {
class EntryData {
public:
  virtual ~EntryData();
  unsigned short Type, Flags;
};
class Entry {
public:
  void *pChange;
  size_t RefCount;
  EntryData *pNative;
  void *pRenderer;
  Entry *pParent;
  void *PNode[2];
  EntryData *data() const {
    struct SnapshotPage {
      void *state[5];
      EntryData *data[72];
    };
    struct EntryPage {
      void *state[4];
      SnapshotPage *pSnapshot;
      void *links[2];
      Entry Entries[72];
    };
    const EntryPage *page =
        reinterpret_cast<const EntryPage *>(size_t(this) & ~size_t(4095));
    return page->pSnapshot->data[unsigned(this - page->Entries)];
  }

protected:
  EntryData *getWritableData(unsigned);

public:
  EntryData *writable(unsigned bits) { return getWritableData(bits); }
};
} // namespace ContextImpl
class TreeNode : public ContextImpl::Entry {
public:
  class NodeData : public ContextImpl::EntryData {
  public:
    Matrix3x4<float> M34;
    char statesAndColor[48];
    Rect<float> AproxLocalBounds, AproxParentBounds;
    bool Is3D() const { return ((Flags >> 9) & 1) != 0; }
    bool expandByFilterBounds(Rect<float> *, bool) const;
    void updateOriginalBoundState(const Rect<float> &);
  };
};
class ShapeMeshProvider {
public:
  char providerBase[16];
  struct MeshProvider {
    virtual void AddRef();
    virtual void Release();
    virtual void GetData();
    virtual void GetFillData();
    virtual void GetBounds();
    virtual Rect<float> GetIdentityBounds() const;
  } provider;
};

class TreeShape : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
    public:
        ShapeMeshProvider *pMeshProvider;
        virtual bool PropagateUp(ContextImpl::Entry *entry) const;
    };
};
// src: PC_PDB_2019 0x1421e16b0
bool TreeShape::NodeData::PropagateUp(ContextImpl::Entry *entry) const {
    Rect<float> bounds, parentBounds, orgBounds;
    if (!AproxLocalBounds.IsEmpty())
        bounds = AproxLocalBounds;
    else if (pMeshProvider)
        bounds = pMeshProvider->provider.GetIdentityBounds();
    if (!bounds.IsEmpty()) {
        orgBounds = bounds;
        expandByFilterBounds(&bounds, false);
        if (!Is3D())
            parentBounds = reinterpret_cast<const Matrix2x4<float> &>(M34).EncloseTransform(bounds);
        else
            parentBounds = M34.EncloseTransform(bounds);
    }
    if (bounds == AproxLocalBounds && parentBounds == bounds)
        return false;
    NodeData *data = static_cast<NodeData *>(entry->writable(8));
    data->AproxLocalBounds = bounds;
    data->AproxParentBounds = parentBounds;
    data->updateOriginalBoundState(orgBounds);
    return (Flags & 1) != 0;
}
}
}
}   // namespace f4m_1421e16b0

// @f4 0x1421e1c20
namespace f4m_1421e1c20 {
// src: PC_PDB_2019 0x1421e1c20 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    template <class T> struct ListNode;
    template <class T, class B> class List;

    namespace Render
    {
        template <class T> class RectData;
        template <class T> class Rect;
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;
        template <class T> class Matrix3x4Data;
        template <class T> class Matrix3x4;

        // src: PDB 1.10.155 (members; 16-byte alignment as the library declares it)
        template <>
        class RectData<float>
        {
        public:
            __declspec(align(16)) float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (base, SetRect, operator=)
        template <>
        class Rect<float> : public RectData<float>
        {
        public:
            void SetRect(float left, float top, float right, float bottom)
            {
                x1 = left;
                y1 = top;
                x2 = right;
                y2 = bottom;
            }
            void SetRect(const Rect& rect) { SetRect(rect.x1, rect.y1, rect.x2, rect.y2); }

            const Rect& operator=(const Rect& rect)
            {
                SetRect(rect);
                return *this;
            }
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        };

        // src: PDB 1.10.155 (member; 16-byte alignment as the library declares it)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (base, Set, operator=)
        template <>
        class Matrix3x4<float> : public Matrix3x4Data<float>
        {
        public:
            void Set(const float* values, int count) { memcpy(M, values, count * sizeof(float)); }
            void Set(const Matrix3x4& matrix) { Set(&matrix.M[0][0], 12); }

            const Matrix3x4& operator=(const Matrix3x4& matrix)
            {
                Set(matrix);
                return *this;
            }
        };

        // src: PDB 1.10.155 (enum values)
        enum TransformFlags
        {
            TF_NeedCull = 0x10,
            TF_CullCxform = 0x20,
            TF_Has3D = 0x80
        };

        // src: PDB 1.10.155 (enum value)
        enum TreeNodeFlags
        {
            NF_ExpandedBounds = 0x400
        };

        // src: PDB 1.10.155 (members, constructor, SetMatrix3D, GetMat3DDirect)
        struct TransformArgs
        {
            TransformArgs(const TransformArgs& source, const Matrix2x4<float>& matrix);

            void SetMatrix3D(const Matrix3x4<float>& matrix) { Mat3D = matrix; }
            const Matrix3x4<float>& GetMat3DDirect() const { return Mat3D; }

            Rect<float> CullRect;
            Matrix3x4<float> Mat3D;
            uint8_t unknown040[0x60];
            Matrix2x4<float> Mat;
            uint8_t unknown0c0[0x20];
        };

        // src: PDB 1.10.155 (NodeData)
        class TreeNode
        {
        public:
            class NodeData;
        };

        // src: PDB 1.10.155 (member)
        class TreeNode::NodeData
        {
        public:
            uint8_t unknown000[0x80];
            Rect<float> AproxParentBounds;
        };

        class TreeCacheNode;
    }

    // src: PDB 1.10.155 (members)
    template <>
    struct ListNode<Render::TreeCacheNode>
    {
        Render::TreeCacheNode* pPrev;
        Render::TreeCacheNode* pNext;
    };

    // src: PDB 1.10.155 (member, GetFirst, IsNull)
    template <>
    class List<Render::TreeCacheNode, Render::TreeCacheNode>
    {
    public:
        Render::TreeCacheNode* GetFirst() { return Root.pNext; }
        bool IsNull(const Render::TreeCacheNode* p) const;

        ListNode<Render::TreeCacheNode> Root;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (bases, members, slots, flag accessors, updateCulling)
        class TreeCacheNode : public ListNode<TreeCacheNode>
        {
        public:
            virtual ~TreeCacheNode();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknownVirtual018();
            virtual void UpdateTransform(const TreeNode::NodeData* nodeData, const TransformArgs& t,
                                         TransformFlags flags) = 0;

            unsigned int GetFlags() const { return Flags; }
            void SetFlags(unsigned int flags) { Flags = static_cast<unsigned short>(flags); }

            TransformFlags updateCulling(const TreeNode::NodeData* nodeData, const TransformArgs& t,
                                         Rect<float>* cullRect, TransformFlags flags);

            uint8_t unknown018[0x32];
            unsigned short Flags;
            uint8_t unknown04c[0x14];
            Rect<float> SortParentBounds;
        };
    }

    inline bool List<Render::TreeCacheNode, Render::TreeCacheNode>::IsNull(const Render::TreeCacheNode* p) const
    {
        return p == static_cast<const Render::TreeCacheNode*>(&Root);
    }

    namespace Render
    {
        // src: PDB 1.10.155 (base, UpdateTransform)
        class TreeCacheShapeLayer : public TreeCacheNode
        {
        public:
            virtual void UpdateTransform(const TreeNode::NodeData* nodeData, const TransformArgs& t,
                                         TransformFlags flags);
        };

        // src: PDB 1.10.155 (base, member)
        class TreeCacheContainer : public TreeCacheNode
        {
        public:
            List<TreeCacheNode, TreeCacheNode> Children;
        };

        // src: PDB 1.10.155 (base, UpdateTransform)
        class TreeCacheShape : public TreeCacheContainer
        {
        public:
            virtual void UpdateTransform(const TreeNode::NodeData* shapeData, const TransformArgs& t,
                                         TransformFlags flags);
        };

        void TreeCacheShape::UpdateTransform(const TreeNode::NodeData* shapeData, const TransformArgs& t,
                                             TransformFlags flags)
        {
            TransformArgs args(t, t.Mat);
            if (flags & TF_Has3D)
            {
                args.SetMatrix3D(t.GetMat3DDirect());
            }

            updateCulling(shapeData, t, &args.CullRect, TransformFlags(flags | TF_CullCxform));

            SortParentBounds = shapeData->AproxParentBounds;
            SetFlags(GetFlags() & ~NF_ExpandedBounds);

            flags = TransformFlags(flags & ~TF_NeedCull);

            TreeCacheNode* node = Children.GetFirst();
            while (!Children.IsNull(node))
            {
                TreeCacheShapeLayer* layer = static_cast<TreeCacheShapeLayer*>(node);
                layer->TreeCacheShapeLayer::UpdateTransform(shapeData, args, flags);
                node = node->pNext;
            }
        }
    }
}
}   // namespace f4m_1421e1c20

// @f4 0x1421e1d60
namespace f4m_1421e1d60 {
namespace Scaleform {
namespace Render {

template<class T>
class Rect {
public:
    T x1, y1, x2, y2;

    Rect(const Rect& other) : x1(other.x1), y1(other.y1), x2(other.x2), y2(other.y2) {}

    void SetRect(T left, T top, T right, T bottom) {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }
};

template<class T>
class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4() {}

    Matrix2x4(const Matrix2x4& other) { *this = other; }

    Matrix2x4& operator=(const Matrix2x4& other) {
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

template<class T> class Matrix4x4;
class Renderer2DImpl;
class ShapeMeshProvider;
class MeshKey;
class TreeCacheRoot;
class BundleEntryRange;

class TreeNode {
public:
    class NodeData {
    public:
        uint8_t nodeState[0x70];
        Rect<float> ApproxLocalBounds;
        Rect<float> ApproxParentBounds;
    };
};

class TreeShape : public TreeNode {
public:
    class NodeData : public TreeNode::NodeData {
    public:
        ShapeMeshProvider* pShape;
        float MorphRatio;
    };
};

enum TransformFlags {
    TF_Matrix = 1,
    TF_Cull = 0x20,
    TF_3D = 0x80
};

enum EdgeAAMode {
    EdgeAA_On = 4,
    EdgeAA_Mask = 0xc
};

struct TransformArgs {
    Rect<float> CullRect;
    uint8_t transform3DState[0x90];
    Matrix2x4<float> Mat2D;

    const Matrix4x4<float>& GetViewProj() const;
};

namespace MatrixPoolImpl {

struct DataHeader {
    uint8_t header[0xf];
    uint8_t Format;

    enum { Format_3D = 0x10 };
};

struct EntryHandle {
    DataHeader* pHeader;
};

class HMatrix {
public:
    bool Has3D() const { return (pHandle->pHeader->Format & DataHeader::Format_3D) != 0; }
    void SetMatrix2D(const Matrix2x4<float>& matrix);

private:
    EntryHandle* pHandle;
};

} // namespace MatrixPoolImpl

class Bundle;
struct BundleEntry {
    uint8_t linksAndSortKey[0x28];
    Bundle* pBundle;
    uint8_t updateState[0x10];
};

class Bundle {
public:
    virtual ~Bundle();
    virtual void InsertEntry(size_t index, BundleEntry* entry);
    virtual void RemoveEntries(size_t index, size_t count);
    virtual void UpdateMesh(BundleEntry* entry);
};

class TreeCacheNode {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, unsigned short flags);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags) = 0;
    virtual void propagateMaskFlag(unsigned flags);
    virtual void propagateScale9Flag(unsigned flags);
    virtual void propagateEdgeAA(EdgeAAMode mode);
    virtual void propagate3DFlag(unsigned flags);
    virtual void GetChildIterator();
    virtual bool GetPatternChain(BundleEntryRange* chain, unsigned flags);
    virtual bool IsPatternChainValid() const;
    virtual void forceUpdateImages();

    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& args, Rect<float>* clip,
                                 TransformFlags flags);

protected:
    enum { NF_PartOfMask = 0x40, NF_PartOfScale9 = 0x80, NF_BoundsValid = 0x400 };

    uint8_t listLinks[0x10];
    TreeCacheRoot* pRoot;
    TreeNode* pNode;
    Renderer2DImpl* pRenderer;
    uint8_t hierarchy[0x1a];
    uint16_t Flags;
    uint8_t updateState[0x14];
    Rect<float> SortParentBounds;
};

class TreeCacheMeshBase : public TreeCacheNode {
protected:
    virtual void ComputeFinalMatrix(const TransformArgs& args, TransformFlags flags);

    BundleEntry SortEntry;
    MatrixPoolImpl::HMatrix M;
};

class TreeCacheShapeLayer : public TreeCacheMeshBase {
public:
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags);
    void getShapeMatrixFrom3D(const TreeShape::NodeData* data, Matrix2x4<float>* matrix, const Matrix4x4<float>& viewProj) const;

private:
    bool updateMeshKey(Renderer2DImpl* renderer, ShapeMeshProvider* provider, float morphRatio,
                       const Matrix2x4<float>& matrix, unsigned meshFlags, unsigned* keyFlags);
    void updateTexture0Matrix();

    enum { MeshGen_EdgeAA = 1, MeshGen_Mask = 2, MeshGen_Scale9 = 8 };
    enum { KeyTypeMask = 7, KeyTypeHintedStroke = 3 };

    MeshKey* pMeshKey;
};

// src: shared symbol map, 0x1421e1d60
void TreeCacheShapeLayer::UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args, TransformFlags flags) {
    __declspec(align(16)) Rect<float> cullRect(args.CullRect);
    updateCulling(data, args, &cullRect, static_cast<TransformFlags>(flags | TF_Cull));
    const Rect<float>& bounds = data->ApproxParentBounds;
    SortParentBounds.SetRect(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    Flags &= ~NF_BoundsValid;
    ComputeFinalMatrix(args, flags);

    if ((flags & TF_Matrix) && pMeshKey) {
        const TreeShape::NodeData* shapeData = static_cast<const TreeShape::NodeData*>(data);
        unsigned keyFlags = 0;
        bool meshChanged = false;
        Matrix2x4<float> viewMatrix;
        if ((flags & TF_3D) && pRoot) {
            getShapeMatrixFrom3D(shapeData, &viewMatrix, args.GetViewProj());
        } else {
            viewMatrix = args.Mat2D;
        }

        unsigned meshFlags = 0;
        if (Flags & NF_PartOfMask) {
            meshFlags = MeshGen_Mask;
        } else if ((Flags & EdgeAA_Mask) == EdgeAA_On) {
            meshFlags = MeshGen_EdgeAA;
        }
        if (Flags & NF_PartOfScale9) {
            meshFlags |= MeshGen_Scale9;
        }

        if (updateMeshKey(pRenderer, shapeData->pShape, shapeData->MorphRatio, viewMatrix, meshFlags, &keyFlags)) {
            meshChanged = true;
            if (shapeData->MorphRatio != 0.0f) {
                updateTexture0Matrix();
            }
        }

        if (!M.Has3D() && (keyFlags & KeyTypeMask) == KeyTypeHintedStroke) {
            Matrix2x4<float> snapped(args.Mat2D);
            const float x = snapped.M[0][3];
            const float y = snapped.M[1][3];
            snapped.M[0][3] = floorf(x + (x < 0.0f ? -0.5f : 0.5f));
            snapped.M[1][3] = floorf(y + (y < 0.0f ? -0.5f : 0.5f));
            M.SetMatrix2D(snapped);
        }

        if (SortEntry.pBundle && meshChanged) {
            SortEntry.pBundle->UpdateMesh(&SortEntry);
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421e1d60
