// src/f4staging/f4blk_142360000_3_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142363a30
namespace f4m_142363a30 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp, TreeCacheNode::calcCacheableBounds (TransformBounds3D inlined)
// src: PC_PDB_2019 0x142363a30

extern "C" float floorf(float);
extern "C" float ceilf(float);

namespace Scaleform { namespace Render {

typedef size_t UPInt;

namespace Alg { template <typename T> inline void Swap(T& a, T& b) { T tmp = a; a = b; b = tmp; } }

template<class T> struct RectData { T x1, y1, x2, y2; };
template<> struct __declspec(align(16)) RectData<float> { float x1, y1, x2, y2; };

template<class T> class Rect : public RectData<T>
{
public:
    using RectData<T>::x1;
    using RectData<T>::y1;
    using RectData<T>::x2;
    using RectData<T>::y2;
    inline Rect() { SetRect(0, 0, 0, 0); }
    inline Rect(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline Rect& operator=(const Rect& rc) { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); return *this; }
    inline void SetRect(T l, T t, T r, T b) { x1 = l; y1 = t; x2 = r; y2 = b; }
    inline T Width() const { return x2 - x1; }
    inline T Height() const { return y2 - y1; }
    inline Rect& Expand(T h, T v) { x1 -= h; x2 += h; y1 -= v; y2 += v; return *this; }
    inline bool Contains(const Rect& r) const { return ((x2>=r.x2)&&(y2>=r.y2)&&(x1<=r.x1)&&(y1<=r.y1)); }
    inline bool Intersects(const Rect& r) const
    {
        if ( (y2>=r.y1)&&(r.y2>=y1) )
            if ( (r.x2>=x1)&&(x2>=r.x1) )
                return 1;
        return 0;
    }
    inline bool IntersectRect(Rect* pdest, const Rect& r) const
    {
        if (!Intersects(r)) return 0;
        pdest->x1 = (x1>r.x1) ? x1   : r.x1;
        pdest->x2 = (x2>r.x2) ? r.x2 : x2;
        pdest->y1 = (y1>r.y1) ? y1   : r.y1;
        pdest->y2 = (y2>r.y2) ? r.y2 : y2;
        return 1;
    }
};
typedef Rect<float> RectF;

template<class T> class Matrix3x4
{
public:
    T M[3][4];
};
typedef Matrix3x4<float> Matrix3F;

template<class T> class Matrix2x4
{
public:
    T M[2][4];
    void FUN_1421ad710(Rect<T>* pr, const Rect<T>& r) const;
    inline void EncloseTransform(Rect<T>* pr, const Rect<T>& r) const { FUN_1421ad710(pr, r); }
    inline void SetMatrix(const Matrix3x4<T>& m)
    {
        M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
    }
    inline void SetMatrix(T v0, T v1, T v2, T v3, T v4, T v5)
    {
        M[0][0] = v0; M[0][1] = v1; M[0][2] = 0; M[0][3] = v2;
        M[1][0] = v3; M[1][1] = v4; M[1][2] = 0; M[1][3] = v5;
    }
};
typedef Matrix2x4<float> Matrix2F;

template<class T> class Matrix4x4
{
public:
    T M[4][4];
    void FUN_142325c00(const Matrix4x4& m1, const Matrix3x4<T>& m2);
    void FUN_1423256c0(Rect<T>* pr, const Rect<T>& r) const;
    inline Matrix4x4(const Matrix4x4& m1, const Matrix3x4<T>& m2) { FUN_142325c00(m1, m2); }
    inline void EncloseTransformHomogeneous(Rect<T>* pr, const Rect<T>& r) const { FUN_1423256c0(pr, r); }
};
typedef Matrix4x4<float> Matrix4F;

class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft, ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;

    enum { View_Orientation_R90 = 0x10, View_Orientation_L90 = 0x30, View_Orientation_Mask = 0x30 };

    bool FUN_142323070(Rect<int>* prect, bool orient) const;
    inline bool GetClippedRect(Rect<int>* prect, bool orient = false) const { return FUN_142323070(prect, orient); }
    inline bool GetCullRectF(RectF* prect, bool orient = true) const
    {
        Rect<int> clipRect;
        if (!GetClippedRect(&clipRect, orient))
            return false;
        prect->SetRect((float)(clipRect.x1 - Left), (float)(clipRect.y1 - Top),
                       (float)(clipRect.x2 - Left), (float)(clipRect.y2 - Top));
        return true;
    }
    template< typename T >
    static RectF ScaleToViewport(T left, T top, T width, T height, RectF& bounds)
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width,  bounds.x1);
        viewportBounds.y1 = scaleY((int)top,  (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width,  bounds.x2);
        viewportBounds.y2 = scaleY((int)top,  (int)height, bounds.y1);
        return viewportBounds;
    }
    static float scaleX(int left, int width, float x) { return width * (x+1) / 2.f; }
    static float scaleY(int top, int height, float y) { return height * (-y+1) / 2.f; }
};

struct Entry { char pad[56]; };
struct EntryData {};
struct SnapshotPage
{
    char       pad[0x28];
    EntryData* pData[1];
    inline EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
struct EntryPage
{
    char          pad[0x28];
    SnapshotPage* pDisplaySnapshotPage;
    char          pad1[8];
    Entry         Entries[1];
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(0x1000 - 1) );
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    inline EntryData* GetDisplayData() const { return pPage->pDisplaySnapshotPage->GetCleanData(Index); }
};

struct NodeData
{
    char     pad0[0xa];
    unsigned short Flags;
    char     pad1[0x70 - 0xc];
    RectF    AproxLocalBounds;
    char     pad2[0xa0 - 0x80];
    Viewport VP;
    bool FUN_1421cfd30(RectF* bounds, bool boundsEmpty) const;
    inline bool Is3D() const { return (Flags & 0x200) != 0; }
    inline bool expandByFilterBounds(RectF* bounds, bool boundsEmpty) const { return FUN_1421cfd30(bounds, boundsEmpty); }
};

struct TreeNode : public Entry
{
    inline const NodeData* GetDisplayData() const { return (const NodeData*)EntryRef(this).GetDisplayData(); }
};

class TreeCacheNode
{
public:
    char           pad0[0x18];
    TreeCacheNode* pRoot;
    TreeNode*      pNode;
    char           pad1[8];
    TreeCacheNode* pParent;

    enum CacheableBoundResult
    {
        CacheableBoundResult_CompletelyClipped,
        CacheableBoundResult_PartiallyClipped,
        CacheableBoundResult_FullyVisible
    };
    inline TreeNode*       GetNode() const { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    inline TreeCacheNode*  GetParent() const { return pParent; }

    CacheableBoundResult calcCacheableBounds(RectF* returnBounds, Matrix2F* areaMatrix,
                                             const Matrix3F& viewMatrix, const Matrix4F& viewProjMatrix,
                                             RectF* cullRect = 0);
};

inline RectF TransformBounds3D(const Matrix4F& viewproj, const Viewport& vp, const Matrix3F& viewMatrix, const RectF& inputBounds, bool orient = false)
{
    RectF clipBounds;
    Matrix4F wvp(viewproj, viewMatrix);
    wvp.EncloseTransformHomogeneous(&clipBounds, inputBounds);
    switch(vp.Flags & Viewport::View_Orientation_Mask)
    {
        default:
            break;
        case Viewport::View_Orientation_L90:
        case Viewport::View_Orientation_R90:
            if ( orient )
                return Viewport::ScaleToViewport(0, 0, vp.Height, vp.Width, clipBounds);
            break;
    }
    return Viewport::ScaleToViewport(0, 0, vp.Width, vp.Height, clipBounds);
}

// src: PC_PDB_2019 0x142363a30
TreeCacheNode::CacheableBoundResult TreeCacheNode::calcCacheableBounds(
    RectF* returnBounds, Matrix2F* areaMatrix, const Matrix3F& viewMatrix,
    const Matrix4F& viewProjMatrix, RectF* cullRect)
{
    const NodeData* data = GetNodeData();
    if (!pRoot)
        return CacheableBoundResult_CompletelyClipped;

    bool has3d = data->Is3D();
    TreeCacheNode * pparent = this;
    while ( pparent && !has3d )
    {
        has3d |= pparent->GetNodeData()->Is3D();
        pparent = pparent->GetParent();
    }

    RectF cullRectTemp, reasonableCullRect;
    RectF viewClipRect;

    if ( !has3d )
    {
        Matrix2F viewMatrix2D;
        viewMatrix2D.SetMatrix(viewMatrix);
        *returnBounds = data->AproxLocalBounds;
        viewMatrix2D.EncloseTransform(&viewClipRect, *returnBounds);
    }
    else
    {
        const Viewport & vp = pRoot->GetNodeData()->VP;
        viewClipRect = TransformBounds3D( viewProjMatrix, vp, viewMatrix, data->AproxLocalBounds );
    }

    const Viewport & vp = pRoot->GetNodeData()->VP;
    vp.GetCullRectF(&cullRectTemp);
    if ( !cullRect )
        cullRect = &cullRectTemp;
    RectF orientCullRect = *cullRect;
    switch ( vp.Flags & Viewport::View_Orientation_Mask )
    {
        case Viewport::View_Orientation_L90:
        case Viewport::View_Orientation_R90:
            orientCullRect = cullRectTemp;
            Alg::Swap(orientCullRect.x1, orientCullRect.y1);
            Alg::Swap(orientCullRect.x2, orientCullRect.y2);
    }

    RectF expandedCullRect = orientCullRect;
    data->expandByFilterBounds(&expandedCullRect, false);
    reasonableCullRect = orientCullRect;
    reasonableCullRect.Expand(32.0f, 32.0f);
    expandedCullRect.IntersectRect(&expandedCullRect, reasonableCullRect );

    bool fullyVisible = true;
    RectF tempRect = viewClipRect;
    if (!reasonableCullRect.Contains(viewClipRect))
    {
        fullyVisible = false;
        if (!reasonableCullRect.IntersectRect(&tempRect, viewClipRect))
            return CacheableBoundResult_CompletelyClipped;
    }

    viewClipRect.x1 = floorf(tempRect.x1);
    viewClipRect.y1 = floorf(tempRect.y1);
    viewClipRect.x2 = ceilf(tempRect.x2);
    viewClipRect.y2 = ceilf(tempRect.y2);

    *returnBounds = viewClipRect;
    areaMatrix->SetMatrix(viewClipRect.Width(), 0.0f, viewClipRect.x1, 0.0f, viewClipRect.Height(), viewClipRect.y1);
    return fullyVisible ? CacheableBoundResult_FullyVisible : CacheableBoundResult_PartiallyClipped;
}

}}
}   // namespace f4m_142363a30

// @f4 0x142363fb0
namespace f4m_142363fb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142363fb0
extern "C" void* memset(void* dst, int value, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorMov
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
enum TreeNodeFlags
{
    NF_Visible              = 0x0001,
    NF_HasMask              = 0x0010,
    NF_MaskNode             = 0x0020,
    NF_3D                   = 0x0200,
    NF_HasFilter            = 0x0400,
    NF_HasViewMatrix3D      = 0x0800,
    NF_HasProjectionMatrix3D= 0x1000,
    NF_HasOrigScale9Parent  = 0x2000,
    NF_3DChild              = 0x4000,
    NF_EdgeAA_Inherit   = EdgeAA_Inherit,
    NF_EdgeAA_On        = EdgeAA_On,
    NF_EdgeAA_Off       = EdgeAA_Off,
    NF_EdgeAA_Disable   = EdgeAA_Disable,
    NF_EdgeAA_Mask      = 0x000C,
    NF_Culled           = 0x0002,
    NF_PartOfMask       = 0x0040,
    NF_PartOfScale9     = 0x0080,
    NF_PartOf3D         = 0x0100,
    NF_PartOfFilter     = 0x0200,
    NF_ExpandedBounds   = 0x0400,
    NF_TreeNode_Mask    = NF_Visible | NF_HasMask | NF_MaskNode | NF_3D | NF_EdgeAA_Mask | NF_HasFilter |
                          NF_HasViewMatrix3D | NF_HasProjectionMatrix3D | NF_HasOrigScale9Parent | NF_3DChild,
    NF_CacheNode_Mask   = NF_TreeNode_Mask |
                          NF_Culled | NF_PartOfMask | NF_PartOfScale9 | NF_ExpandedBounds | NF_3D |
                          NF_HasOrigScale9Parent | NF_PartOf3D | NF_PartOfFilter
};
enum TreeChangeConstants
{
    Change_Context_NewNode  = 0x80000000,
    Change_Context_Mask     = Change_Context_NewNode,
    Change_Matrix           = 0x00000001,
    Change_CxForm           = 0x00000002,
    Change_Visible          = 0x00000004,
    Change_AproxBounds      = 0x00000008,
    Change_MorphRatio       = 0x00000010,
    Change_EdgeAAMode       = 0x00000020,
    Change_IsMask           = 0x00000080,
    Change_ChildInsert      = 0x00000100,
    Change_ChildRemove      = 0x00000200,
    Change_Shape            = 0x00000400,
    Change_TextLayout       = Change_Shape,
    Change_Viewport         = 0x00001000,
    Change_3D               = 0x00002000,
    Change_Node_Mask        = 0x0000FFFF,
    Change_State_Scale9             = 0x00010000,
    Change_State_BlendMode          = 0x00020000,
    Change_State_MaskNode           = 0x00040000,
    Change_State_ViewMatrix3D       = 0x00080000,
    Change_State_ProjectionMatrix3D = 0x00100000,
    Change_State_Filter             = 0x00200000,
    Change_State_UserData           = 0x00400000,
    Change_State_Mask               = 0x00FF0000,
    Change_State_Effect_Mask= Change_State_BlendMode | Change_State_MaskNode | Change_State_Filter |
                              Change_State_ViewMatrix3D | Change_State_ProjectionMatrix3D | Change_State_UserData,
    Change_HandleChanges_Mask = Change_ChildInsert | Change_ChildRemove | Change_EdgeAAMode |
                                Change_Shape | Change_TextLayout | Change_MorphRatio | Change_3D | Change_Viewport,
    Update_Pattern          = 0x01000000,
    Update_PatternBounds    = 0x02000000,
    Update_Pattern_Mask     = 0x03000000,
    Update_InList           = 0x80000000
};
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextData_ImplMixin;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class EntryChange;
class Entry
{
protected:
    friend class Snapshot;
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual ~EntryData();
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetDisplayData() const;
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
    unsigned        UseCount;
    Snapshot*       pSnapshot;
    SnapshotPage*   pSnapshotPage;
    SnapshotPage*   pDisplaySnapshotPage;
    SnapshotPage*   pTempPage;
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
};
struct EntryPage : public EntryPageBase
{
    Entry           Entries[PageEntryCount];
};
struct SnapshotPage : public ListNode<SnapshotPage>
{
    EntryPage*      pEntryPage;
    SnapshotPage*   pOlderSnapshotPage;
    SnapshotPage*   pNewerSnapshotPage;
    EntryData*      pData[PageEntryCount];
    EntryData*      GetCleanData(unsigned index)        { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
    T x1, y1, x2, y2;
};
template <class T>
class Rect : public RectData<T>
{
public:
    enum NoInitType { NoInit };
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline Rect(NoInitType)                                { }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool IsEmpty() const    { return (x1 >= x2) || (y1 >= y2); }
    inline const Rect<T>& operator =  (const Rect<T> &r)   { SetRect(r); return *this; }
};
typedef Rect<float>  RectF;
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    inline Matrix2x4();
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
     Matrix2x4&  Append        (const Matrix2x4& m);
     void     EncloseTransform(Rect<T> *pr, const Rect<T>& r) const;
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4<T> &m)
{
    SetMatrix(m);
}
template<typename T>
inline void    Matrix2x4<T>::SetMatrix(const Matrix2x4<T> &m)
{
    M[0][0] = m.M[0][0];
    M[0][1] = m.M[0][1];
    M[0][2] = m.M[0][2];
    M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0];
    M[1][1] = m.M[1][1];
    M[1][2] = m.M[1][2];
    M[1][3] = m.M[1][3];
}
template<typename T>
inline Rect<T>  Matrix2x4<T>::EncloseTransform(const Rect<T>& r) const
{
    Rect<T> d(Rect<T>::NoInit);
    EncloseTransform(&d, r);
    return d;
}
template<typename T>
void    Matrix2x4<T>::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[0][3] = 0.0f;
    M[1][0] = 0.0f;
    M[1][1] = 1.0f;
    M[1][2] = 0.0f;
    M[1][3] = 0.0f;
}
template<typename T>
void    Matrix2x4<T>::SetInverse(const Matrix2x4& m)
{
    T   det = m.M[0][0] * m.M[1][1] - m.M[0][1] * m.M[1][0];
    if (det == 0.0f)
    {
        SetIdentity();
        M[0][3] = -m.M[0][3];
        M[1][3] = -m.M[1][3];
    }
    else
    {
        T   invDet = 1.0f / det;
        M[0][0] =  m.M[1][1] * invDet;
        M[1][1] =  m.M[0][0] * invDet;
        M[0][1] = -m.M[0][1] * invDet;
        M[1][0] = -m.M[1][0] * invDet;
        M[0][3] = -(M[0][0] * m.M[0][3] + M[0][1] * m.M[1][3]);
        M[1][3] = -(M[1][0] * m.M[0][3] + M[1][1] * m.M[1][3]);
    }
}
typedef Matrix2x4<float> Matrix2F;
template<>
class Matrix2x4Data<float>
{
public:
    static const unsigned Rows = 2;
    __declspec(align(16)) float M[Rows][4];
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    template <typename T>
    class Matrix3x4Ref: public Matrix3x4<T>, public RefCountBase<Matrix3x4<T>, Stat_Default_Mem>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
    template<>
    class Matrix3x4Data<float>
    {
    public:
        static const unsigned Rows = 3;
        __declspec(align(16)) float M[Rows][4];
    };
}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    enum
    {
        View_IsRenderTexture    = 1,
        View_AlphaComposite     = 2,
        View_UseScissorRect     = 4,
        View_NoSetState         = 8,
        View_Orientation_Normal = 0x00,
        View_Orientation_R90    = 0x10,
        View_Orientation_180    = 0x20,
        View_Orientation_L90    = 0x30,
        View_Orientation_Mask   = 0x30,
		View_Stereo_SplitV		= 0x40,
		View_Stereo_SplitH		= 0x80,
		View_Stereo_AnySplit    = 0xc0,
        View_RenderTextureAlpha = View_IsRenderTexture|View_AlphaComposite,
        View_HalfPixelOffset    = 0x100,
        View_NoClear            = 0x200
    };
    template< typename T >
    static RectF ScaleToViewport( T left, T top, T width, T height, RectF & bounds )
    {
        RectF viewportBounds;
        viewportBounds.x1 = scaleX((int)left, (int)width,  bounds.x1);
        viewportBounds.y1 = scaleY((int)top,  (int)height, bounds.y2);
        viewportBounds.x2 = scaleX((int)left, (int)width,  bounds.x2);
        viewportBounds.y2 = scaleY((int)top,  (int)height, bounds.y1);
        return viewportBounds;
    }
    static float scaleX(int left, int width, float x)
    {
        (left);
        return width * (x+1) / 2.f;
    }
    static float scaleY(int top, int height, float y)
    {
        (top);
        return height * (-y+1) / 2.f;
    }
};
}}
namespace Scaleform { namespace Render {
class StateData
{
public:
    class Interface
    {
    };
};
class StateBag : private StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    Matrix4x4()                              { SetIdentity(); }
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    private:
        Matrix3F    M34;
    public:
        StateBag    States;
        Cxform      Cx;
        RectF    AproxLocalBounds;
        RectF    AproxParentBounds;
        bool  Is3D() const          { return (Flags & NF_3D) != 0; }
        const Matrix2F &M2D() const { return *(Matrix2F *)(void*)&M34; }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
class TreeNodeArray
{
public:
    enum {
        FixedStoreSize = 2,
        FirstNodeSize  = 2,
        RoundMultiple  = 4,
        RoundMask      = RoundMultiple-1
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
};
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
};
class TreeRoot : public TreeContainer
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeContainer::NodeData>
    {
    public:
        Viewport VP;
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
};
}}
namespace Scaleform { namespace Render {
typedef Matrix2F Matrix;
}}
namespace Scaleform { namespace Render {
class TreeCacheNode : public ListNode<TreeCacheNode>,
                      public NewOverrideBase<StatRender_TreeCache_Mem>
{
public:
    TreeCacheRoot*          pRoot;
    TreeNode*               pNode;
    Renderer2DImpl*         pRenderer2D;
    TreeCacheNode*          pParent;
    CacheEffectChain        Effects;
private:
    TreeCacheNode*          pMask;
public:
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode*      GetParent() const            { return pParent; }
    virtual void    HandleChanges(unsigned changeBits) = 0;
    bool            calcChildMaskBounds(RectF *bounds, TreeCacheNode *child);
    void            CalcViewMatrix(Matrix2F* pviewMatrix) const;
};
class TreeCacheContainer : public TreeCacheNode
{
};
class TreeCacheRoot : public TreeCacheContainer
{
public:
    typedef TreeRoot::NodeData NodeData;
    inline TreeRoot*       GetNode() const { return (TreeRoot*)pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
};
}}
namespace Scaleform { namespace Render {
bool TreeCacheNode::calcChildMaskBounds(RectF *bounds, TreeCacheNode* child)
{
    TreeCacheNode*            maskNodeCache= child->pMask;
    const TreeNode::NodeData* maskNodeData = maskNodeCache->GetNodeData();
    if (maskNodeData->AproxParentBounds.IsEmpty())
        return false;
    bool has3d = maskNodeData->Is3D();
    TreeCacheNode * pparent = this;
    Matrix4F viewproj;
    while ( pparent && !has3d )
    {
        has3d |= pparent->GetNodeData()->Is3D();
        pparent = pparent->GetParent();
    }
    if ( has3d )
    {
        const Viewport & vp = pRoot->GetNodeData()->VP;
        RectF fullVP(-1,-1,1,1);
        switch(vp.Flags & Viewport::View_Orientation_Mask)
        {
            default:
                *bounds = Viewport::ScaleToViewport(vp.Left, vp.Top, vp.Width, vp.Height, fullVP);
                break;
            case Viewport::View_Orientation_L90:
            case Viewport::View_Orientation_R90:
                *bounds = Viewport::ScaleToViewport(vp.Left, vp.Top, vp.Height, vp.Width, fullVP);
                break;
        }
        return true;
    }
    const TreeNode::NodeData* childData = child->GetNodeData();
    Matrix m(maskNodeData->M2D());
    if (maskNodeCache->GetParent() != this)
    {
        if (maskNodeCache->GetParent() == child)
            m.Append(childData->M2D());
        else
        {
            maskNodeCache->CalcViewMatrix(&m);
            Matrix m2, m3;
            CalcViewMatrix(&m3);
            m2.SetInverse(m3);
            m.Append(m3);
        }
    }
    *bounds = m.EncloseTransform(maskNodeData->AproxLocalBounds);
    return true;
}
}}
}   // namespace f4m_142363fb0
