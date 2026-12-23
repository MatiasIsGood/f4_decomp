// src/f4staging/f4blk_142260000_6_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422661f0
namespace f4m_1422661f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawingContext.cpp, DrawingContext::ComputeBound
// src: PC_PDB_2019 0x1422661f0

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    C* GetPtr() const { return pObject; }
    C* operator->() const { return pObject; }
};

namespace Render {

template<class T>
class RectData {
public:
    T x1, y1, x2, y2;
};
template<>
class RectData<float> {
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
template<class T>
class Rect : public RectData<T> {
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    Rect() { x1 = 0; y1 = 0; x2 = 0; y2 = 0; }
    Rect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    Rect(const Rect<T>& rc) { SetRect(rc); }
    void SetRect(const Rect<T>& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; }
    const Rect<T>& operator=(const Rect<T>& r) { SetRect(r); return *this; }
    inline Rect<T>& Union(T l, T t, T r, T b);
    inline Rect<T>& Union(const Rect<T>& r) { return Union(r.x1, r.y1, r.x2, r.y2); }
    inline void UnionRect(Rect<T>* pdest, const Rect<T>& r) const
    {
        pdest->x1 = (x1>r.x1) ? r.x1 : x1;
        pdest->x2 = (x2>r.x2) ? x2   : r.x2;
        pdest->y1 = (y1>r.y1) ? r.y1 : y1;
        pdest->y2 = (y2>r.y2) ? y2   : r.y2;
    }
};
template<class T>
inline Rect<T>& Rect<T>::Union(T left, T top, T right, T bottom)
{
    Rect<T> ur;
    UnionRect(&ur, Rect<T>(left, top, right, bottom));
    SetRect(ur);
    return *this;
}
typedef Rect<float> RectF;

class ContextImpl {
public:
    class EntryData {
    public:
        virtual void v00();
    };
    class Entry {
    public:
        char pad0[0x38];
    };
    struct SnapshotPage { void* l0; void* l1; void* pEntryPage; void* pOlder; void* pNewer; EntryData* pData[1]; };
    struct EntryPage { void* l0; void* l1; unsigned UseCount; void* pSnapshot; SnapshotPage* pSnapshotPage; void* d; void* t; Entry Entries[1]; };
    struct EntryRef {
        EntryPage* pPage;
        unsigned Index;
        EntryRef(const Entry* pentry)
        {
            pPage = (EntryPage*)(((size_t)pentry) & ~(size_t)0xfff);
            Index = unsigned(pentry - &pPage->Entries[0]);
        }
        EntryData* GetData() const { return pPage->pSnapshotPage->pData[Index]; }
    };
};

class TreeNode : public ContextImpl::Entry {
public:
    const ContextImpl::EntryData* GetReadOnlyDataBase() const
    {
        return ContextImpl::EntryRef(this).GetData();
    }
};

class TreeNodeArray
{
public:
    struct ArrayData
    {
        int   RefCount;
        UPInt Size;
        TreeNode* pNodes[2];
    };
    union {
        TreeNode* pNodes[2];
        UPInt     pData[2];
    };
    static bool       hasArrayDataBit(UPInt data) { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)     { return (ArrayData*)(data & ~(UPInt)1); }
    bool       hasArrayData() const { return hasArrayDataBit(pData[0]); }
    ArrayData* getArrayData() const { return toArrayData(pData[0]); }

    UPInt GetSize() const
    {
        if (!pNodes[0])
            return 0;
        if (hasArrayData())
            return getArrayData()->Size;
        return pNodes[1] ? 2 : 1;
    }
    TreeNode* GetAt(UPInt index) const
    {
        TreeNode*const* nodes;
        if (hasArrayData())
        {
            ArrayData* data = getArrayData();
            nodes = data->pNodes;
        }
        else
        {
            nodes = pNodes;
        }
        return nodes[index];
    }
};

class RCBase {
public:
    virtual ~RCBase() {}
    int RefCount;
};
class MeshProvider {
public:
    virtual ~MeshProvider() {}
    virtual void mv1();
    virtual void mv2();
    virtual void mv3();
    virtual void mv4();
    virtual RectF GetIdentityBounds() const;
};
class ShapeMeshProvider : public RCBase, public MeshProvider {
public:
};

class TreeShape : public TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        char pad[0x90 - 8];
        ShapeMeshProvider* pMeshProvider;
    };
    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetReadOnlyDataBase(); }
    ShapeMeshProvider* GetShape() const { return GetReadOnlyData()->pMeshProvider; }
};

class TreeContainer : public TreeNode {
public:
    class NodeData : public ContextImpl::EntryData {
    public:
        char pad[0x90 - 8];
        TreeNodeArray Children;
    };
    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetReadOnlyDataBase(); }
    TreeNode* GetAt(UPInt index) const { return GetReadOnlyData()->Children.GetAt(index); }
    UPInt GetSize() const { return GetReadOnlyData()->Children.GetSize(); }
};

}

namespace GFx {

using Render::RectF;
using Render::TreeContainer;
using Render::TreeShape;
using Render::ShapeMeshProvider;

class DrawingContext {
public:
    char pad[0x20];
    Ptr<TreeContainer> pTreeContainer;
    void UpdateRenderNode();
    void ComputeBound(RectF* pRect) const;
};

void DrawingContext::ComputeBound(RectF* pRect) const
{
     const_cast<DrawingContext*>(this)->UpdateRenderNode();
     for (UPInt i = 0, n = pTreeContainer->GetSize(); i < n; ++i)
     {
         TreeShape* tsh = static_cast<TreeShape*>(pTreeContainer->GetAt(i));
         ShapeMeshProvider* meshProv = tsh->GetShape();
         RectF b = meshProv->GetIdentityBounds();
         if (i == 0)
             *pRect = b;
         else
             pRect->Union(b);
     }
}

}}
}   // namespace f4m_1422661f0

// @f4 0x1422667c0
namespace f4m_1422667c0 {
namespace Scaleform
{
typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Ptr<C>, reduced)
template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }

protected:
    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Render::Point<T>)
template <class T>
class Point
{
public:
    T x, y;
};
typedef Point<float> PointF;

// src: Scaleform SDK (Render::Rect<T>)
template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;

    bool Contains(const Point<T>& pt) const
    {
        return (pt.x <= x2) && (pt.x >= x1) && (pt.y <= y2) && (pt.y >= y1);
    }
};
typedef Rect<float> RectF;

// src: Scaleform SDK (Render::Matrix2x4<T>)
template <class T>
class Matrix2x4
{
public:
    T M[2][4];
};
typedef Matrix2x4<float> Matrix2F;

class ShapeDataInterface;

template <class M>
bool HitTestFill(const ShapeDataInterface& shape, const M& m, float x, float y);

// src: PC_PDB_2019 (Scaleform::Render::MeshProvider, the slots before GetIdentityBounds)
class MeshProvider
{
public:
    virtual ~MeshProvider();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual RectF GetIdentityBounds() const;    // slot 5
};

// src: PC_PDB_2019 (Scaleform::Render::ShapeMeshProvider, reduced)
class ShapeMeshProvider
{
public:
    char unk00[0x10];
    MeshProvider Provider;              // 10
    char unk18[0x58 - 0x18];
    ShapeDataInterface* pShapeData;     // 58
};

namespace ContextImpl
{
// src: Scaleform SDK (ContextImpl::EntryData, reduced)
class EntryData
{
};

// src: Scaleform SDK (ContextImpl::SnapshotPage, reduced: the entries' data pointers of the snapshot)
struct SnapshotPage
{
    char unk00[0x28];
    EntryData* pData[1];    // 28
};

// src: Scaleform SDK (ContextImpl::EntryPage, reduced: 4 KB aligned page of 0x38-byte entries)
struct EntryPage
{
    enum { PageSize = 0x1000 };

    char unk00[0x20];
    SnapshotPage* pSnapshotPage;    // 20
    char unk28[0x38 - 0x28];
};

// src: Scaleform SDK (ContextImpl::Entry, reduced)
class Entry
{
public:
    EntryPage* GetEntryPage() const
    {
        return (EntryPage*)((UPInt)this & ~(UPInt)(EntryPage::PageSize - 1));
    }
    unsigned GetEntryIndex() const
    {
        return (unsigned)(this - (const Entry*)(GetEntryPage() + 1));
    }
    const EntryData* GetDisplayDataBase() const
    {
        return GetEntryPage()->pSnapshotPage->pData[GetEntryIndex()];
    }

protected:
    char unk00[0x38];
};
}

// src: PC_PDB_2019 (Scaleform::Render::TreeNode)
class TreeNode : public ContextImpl::Entry
{
};

// src: PC_PDB_2019 (Scaleform::Render::TreeShape)
class TreeShape : public TreeNode
{
public:
    // src: Scaleform SDK (TreeShape::NodeData, reduced)
    struct NodeData : public ContextImpl::EntryData
    {
        char unk00[0x90];
        ShapeMeshProvider* pMeshProvider;   // 90
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetDisplayDataBase(); }
};

// src: Scaleform SDK (the child list of a container: up to two nodes inline, else a tagged pointer to an array)
class NodeArray
{
public:
    struct ArrayData
    {
        UPInt RefCount;     // 00
        UPInt Size;         // 08
        TreeNode* Nodes[1]; // 10
    };

    UPInt GetSize() const
    {
        if (!Data[0])
            return 0;
        if (Data[0] & 1)
            return ((ArrayData*)(Data[0] & ~(UPInt)1))->Size;
        return Data[1] ? 2 : 1;
    }

    TreeNode* GetAt(UPInt i) const
    {
        TreeNode* const* nodes = (TreeNode* const*)Data;
        if (*(const unsigned char*)Data & 1)
            nodes = ((ArrayData*)(Data[0] & ~(UPInt)1))->Nodes;
        return nodes[i];
    }

    UPInt Data[2];
};

// src: PC_PDB_2019 (Scaleform::Render::TreeContainer)
class TreeContainer : public TreeNode
{
public:
    // src: Scaleform SDK (TreeContainer::NodeData, reduced)
    struct NodeData : public ContextImpl::EntryData
    {
        char unk00[0x90];
        NodeArray Children;     // 90
    };

    const NodeData* GetReadOnlyData() const { return (const NodeData*)GetDisplayDataBase(); }
};
}

// The identity matrix (Scaleform::Render::Matrix2x4<float>::Identity).
extern const Render::Matrix2F DAT_1436d4300;

namespace GFx
{
class DisplayObjectBase;

// src: PC_PDB_2019 (Scaleform::GFx::DrawingContext)
class DrawingContext
{
public:
    void UpdateRenderNode();
    bool DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const;

    char unk00[0x20];
    Ptr<Render::TreeContainer> pTreeContainer;  // 20
};

// src: PC_PDB_2019 0x1422667c0
bool DrawingContext::DefPointTestLocal(const Render::PointF& pt, bool testShape, const DisplayObjectBase* pinst) const
{
    const_cast<DrawingContext*>(this)->UpdateRenderNode();
    for (UPInt i = 0, n = pTreeContainer->GetReadOnlyData()->Children.GetSize(); i < n; ++i)
    {
        const Render::TreeShape* shape = (const Render::TreeShape*)pTreeContainer->GetReadOnlyData()->Children.GetAt(i);
        Render::ShapeMeshProvider* provider = shape->GetReadOnlyData()->pMeshProvider;
        Render::RectF bounds = provider->Provider.GetIdentityBounds();
        if (bounds.Contains(pt))
        {
            if (testShape)
                return Render::HitTestFill(*provider->pShapeData, DAT_1436d4300, pt.x, pt.y);
            return true;
        }
    }
    return false;
}
}
}
}   // namespace f4m_1422667c0
