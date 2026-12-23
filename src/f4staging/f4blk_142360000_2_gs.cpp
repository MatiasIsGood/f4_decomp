// src/f4staging/f4blk_142360000_2_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142362320
namespace f4m_142362320 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142362320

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
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class EntryData
{
};
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect( )                                         { SetRect(0, 0, 0, 0); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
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
    typedef Matrix3x4<float> Matrix3F;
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
    public:
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
    };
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
    Matrix4x4(const Matrix4x4 &m1, const Matrix3x4<T> &m2)  { MultiplyMatrix(m1, m2); }
     void MultiplyMatrix(const Matrix4x4 &m1, const Matrix3x4<T> &m2);
     void      EncloseTransformHomogeneous(Rect<T> *pr, const Rect<T>& r) const;
};
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
RectF TransformBounds3D( const Matrix4F& viewproj, const Viewport & vp, const Matrix3F& viewMatrix, const RectF & inputBounds, bool orient = false )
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
}}
}   // namespace f4m_142362320

// @f4 0x142362980
namespace f4m_142362980 {
namespace Scaleform {
namespace Render {

class State;
class FilterSet;
class ViewMatrix3DState;
class ProjectionMatrix3DState;
class TreeCacheRoot;
class TreeCacheNode;
struct TransformArgs;

// The node-change bits occupy the low bits of the transform flags.
enum TransformFlags {
    Transform_MatrixChanged = 0x01,
    Transform_CxformChanged = 0x02,
    Transform_Has2D = 0x40,
    Transform_Has3D = 0x80,
    Transform_ParentHasFilter = 0x100
};

enum StateType { State_Filter = 3 };

class StateBag {
public:
    const State* GetState(StateType type) const;

private:
    uintptr_t StateStorage[2];
};

class FilterState {
public:
    const FilterSet* GetFilters() const;
};

class FilterSet {
public:
    bool IsContributing() const;
};

template <class T> class Rect {
public:
    T x1, y1, x2, y2;

    Rect() {}
    Rect(const Rect& source) : x1(source.x1), y1(source.y1), x2(source.x2), y2(source.y2) {}
    void SetRect(T left, T top, T right, T bottom)
    {
        x1 = left;
        y1 = top;
        x2 = right;
        y2 = bottom;
    }
};

template <class T> class Matrix2x4 {
public:
    T M[2][4];

    void SetToAppend(const Matrix2x4& first, const Matrix2x4& second);

    void Set(const Matrix2x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
    }
};

template <class T> class Matrix3x4 {
public:
    T M[3][4];

    void MultiplyMatrix(const Matrix3x4& first, const Matrix3x4& second);

    void Set(const Matrix3x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
        M[2][0] = source.M[2][0];
        M[2][1] = source.M[2][1];
        M[2][2] = source.M[2][2];
        M[2][3] = source.M[2][3];
    }
};

template <class T> class Matrix4x4 {
public:
    T M[4][4];

    void Set(const Matrix4x4& source)
    {
        M[0][0] = source.M[0][0];
        M[0][1] = source.M[0][1];
        M[0][2] = source.M[0][2];
        M[0][3] = source.M[0][3];
        M[1][0] = source.M[1][0];
        M[1][1] = source.M[1][1];
        M[1][2] = source.M[1][2];
        M[1][3] = source.M[1][3];
        M[2][0] = source.M[2][0];
        M[2][1] = source.M[2][1];
        M[2][2] = source.M[2][2];
        M[2][3] = source.M[2][3];
        M[3][0] = source.M[3][0];
        M[3][1] = source.M[3][1];
        M[3][2] = source.M[3][2];
        M[3][3] = source.M[3][3];
    }
};

class Cxform {
public:
    float M[2][4];

    void SetToAppend(const Cxform& first, const Cxform& second);
};

class TreeNode {
public:
    class NodeData {
    public:
        virtual ~NodeData();

        uint16_t RefCount;
        uint16_t Flags;

        union __declspec(align(16)) {
            Matrix2x4<float> Matrix2D;
            Matrix3x4<float> Matrix3D;
        };
        StateBag States;
        Cxform Color;
        Rect<float> ApproxLocalBounds;
        Rect<float> ApproxParentBounds;

        bool Is3D() const { return (Flags >> 9) & 1; }
        bool HasFilter() const { return (Flags >> 10) & 1; }

        const FilterState* GetFilterState() const
        {
            return reinterpret_cast<const FilterState*>(States.GetState(State_Filter));
        }
    };

    const NodeData* GetDisplayData() const;

private:
    uint64_t EntryStorage[7];
};

struct DisplaySnapshotPage {
    uint8_t Header[0x28];
    uintptr_t NodeDataSlots[72];
};

struct EntryPage {
    uint8_t Header[0x28];
    const DisplaySnapshotPage* DisplaySnapshot;
    uint8_t EntryMetadata[8];
    TreeNode Entries[72];
};

inline const TreeNode::NodeData* TreeNode::GetDisplayData() const
{
    const uintptr_t entryAddress = reinterpret_cast<uintptr_t>(this);
    const uintptr_t pageAddress = entryAddress & ~uintptr_t(4095);
    const EntryPage* page = reinterpret_cast<const EntryPage*>(pageAddress);
    const intptr_t entryOffset = static_cast<intptr_t>(entryAddress - pageAddress);
    const intptr_t headerSize = static_cast<intptr_t>(offsetof(EntryPage, Entries));
    const unsigned index = static_cast<unsigned>((entryOffset - headerSize) /
                                                  static_cast<intptr_t>(sizeof(TreeNode)));
    return reinterpret_cast<const NodeData*>(page->DisplaySnapshot->NodeDataSlots[index] & ~uintptr_t(1));
}

struct TransformArgs {
    Rect<float> CullRect;
    Matrix3x4<float> Matrix3D;
    const ViewMatrix3DState* View;
    const ProjectionMatrix3DState* Projection;
    Matrix4x4<float> ViewProjection;
    bool ViewProjectionDirty;
    __declspec(align(16)) Matrix2x4<float> Matrix2D;
    Cxform Color;

    // Child transforms and color are supplied during traversal, not inherited here.
    explicit TransformArgs(const TransformArgs& source)
        : CullRect(source.CullRect), View(source.View), Projection(source.Projection),
          ViewProjectionDirty(source.ViewProjectionDirty)
    {
        ViewProjection.Set(source.ViewProjection);
    }

    void GetMatrix3D(TransformFlags flags, Matrix3x4<float>* result) const;
    void SetViewProj(const TreeNode::NodeData* data, const TransformArgs* parent);
};

struct CacheNodeLink {
    TreeCacheNode* Prev;
    TreeCacheNode* Next;
};

class TreeCacheNode : public CacheNodeLink {
public:
    virtual ~TreeCacheNode();
    virtual void HandleChanges(unsigned changes);
    virtual void UpdateChildSubtree(const TreeNode::NodeData* data, uint16_t flags);
    virtual void HandleRemoveNode();
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                 TransformFlags flags);

    TransformFlags updateCulling(const TreeNode::NodeData* data, const TransformArgs& args,
                                 Rect<float>* cullRect, TransformFlags flags);

protected:
    friend class TreeCacheContainer;
    enum CacheFlag { Cache_BoundsDirty = 0x0400 };

    TreeCacheRoot* Root;
    TreeNode* Node;
    void* Renderer;
    TreeCacheNode* Parent;
    void* Effects;
    TreeCacheNode* Mask;
    uint16_t Depth;
    uint16_t Flags;
    uint32_t UpdateFlags;
    uint8_t PatternStorage[0x10];
    Rect<float> ParentBounds;
};

struct CacheNodeList {
    CacheNodeLink Root;

    TreeCacheNode* GetFirst() const { return Root.Next; }
    bool IsNull(const TreeCacheNode* node) const
    {
        return node == static_cast<const TreeCacheNode*>(&Root);
    }
};

class TreeCacheContainer : public TreeCacheNode {
public:
    virtual void UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                 TransformFlags flags);

private:
    CacheNodeList Children;
};

// src: shared symbol registry
void TreeCacheContainer::UpdateTransform(const TreeNode::NodeData* data, const TransformArgs& args,
                                         TransformFlags flags)
{
    TransformArgs childArgs(args);
    flags = updateCulling(data, args, &childArgs.CullRect, flags);
    const Rect<float>& bounds = data->ApproxParentBounds;
    ParentBounds.SetRect(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    Flags &= static_cast<uint16_t>(~Cache_BoundsDirty);

    const unsigned changeMask = Transform_MatrixChanged | Transform_CxformChanged;
    for (TreeCacheNode* child = Children.GetFirst(); !Children.IsNull(child); child = child->Next) {
        const TreeNode::NodeData* childData = child->Node->GetDisplayData();
        TransformFlags childFlags = static_cast<TransformFlags>(flags | (child->UpdateFlags & changeMask));
        child->UpdateFlags &= ~changeMask;

        if (!childData->Is3D()) {
            if (flags & Transform_Has2D) {
                childArgs.Matrix2D.SetToAppend(childData->Matrix2D, args.Matrix2D);
            } else {
                childArgs.Matrix2D.Set(childData->Matrix2D);
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_Has2D);
            if (flags & Transform_Has3D) {
                childArgs.Matrix3D.Set(args.Matrix3D);
            }
        } else {
            if (flags & Transform_Has2D) {
                Matrix3x4<float> parentMatrix;
                args.GetMatrix3D(flags, &parentMatrix);
                childArgs.Matrix3D.MultiplyMatrix(parentMatrix, childData->Matrix3D);
                childFlags = static_cast<TransformFlags>(childFlags & ~Transform_Has2D);
            } else if (flags & Transform_Has3D) {
                Matrix3x4<float> parentMatrix;
                args.GetMatrix3D(flags, &parentMatrix);
                childArgs.Matrix3D.MultiplyMatrix(parentMatrix, childData->Matrix3D);
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_Has3D);
        }

        childArgs.SetViewProj(childData, &args);
        bool appendParentColor = true;
        if (data->HasFilter()) {
            const FilterState* filterState = data->GetFilterState();
            const FilterSet* filters = filterState ? filterState->GetFilters() : 0;
            if (filters && filters->IsContributing()) {
                appendParentColor = false;
            }
            childFlags = static_cast<TransformFlags>(childFlags | Transform_ParentHasFilter);
        }

        if (appendParentColor) {
            childArgs.Color.SetToAppend(childData->Color, args.Color);
        } else {
            childArgs.Color = childData->Color;
        }
        child->UpdateTransform(childData, childArgs, childFlags);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142362980

// @f4 0x142362db0
namespace f4m_142362db0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142362db0
typedef __int64 ptrdiff_t;
extern "C" void* memcpy(void* dst, const void* src, size_t count);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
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
    };
    union {
    };
};
template<class T, class B = T> class List
{
public:
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
protected:
public:
protected:
};
}
namespace Scaleform {
template<int Stat>
class NewOverrideBase
{
public:
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
public:
};
template<class T>
class ConstructorMov
{
public:
};
}
namespace Scaleform { namespace Render {
template<class N>
class DepthUpdateArrayPOD
{
    N*          pDepth;
    unsigned    DepthUsed;
    unsigned    DepthAvailable;
    MemoryHeap* pHeap;
    N           NullValue;
    bool grow(unsigned depth)
    ;
public:
    unsigned GetDepthUsed() const { return DepthUsed; }
    N    Get(unsigned index) const
    {
        ((void)0);
        return pDepth[index];
    }
    void Link(unsigned index, N* pnext, N val)
    {
        if ((index < DepthAvailable) || grow(index+1))
        {
            *pnext = pDepth[index];
            pDepth[index] = val;
            if (DepthUsed < (index + 1))
                DepthUsed = index + 1;
        }
    }
    void Clear()
    {
        for (unsigned i = 0; i < DepthUsed; i++)
            pDepth[i] = NullValue;
        DepthUsed = 0;
    }
};
}}
namespace Scaleform {
class RefCountImplCore
{
protected:
public:
};
class RefCountNTSImplCore
{
protected:
public:
};
class RefCountImpl : public RefCountImplCore
{
public:
};
class RefCountVImpl : public RefCountImplCore
{
public:
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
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
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
struct SnapshotPage;
class EntryData;
class Entry
{
protected:
    friend class Snapshot;
    union {
    };
    union {
        UPInt       RefCount;
    };
    EntryData*      pNative;
    TreeCacheNode*  pRenderer;
    Entry*          pParent;
    struct PropagateNode : public ListNode<PropagateNode>
    {
    };
    PropagateNode   PNode;
protected:
public:
    inline const EntryData* GetDisplayDataBase() const;
};
class EntryData
{
public:
    virtual void        Destroy()                            = 0;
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
private:
};
const EntryData* Entry::GetDisplayDataBase() const
{
    return EntryRef(this).GetDisplayData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
    ((void)0);
}
EntryData* EntryRef::GetDisplayData() const
{
    return pPage->pDisplaySnapshotPage->GetCleanData(Index);
}
}}}
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
    void    Prepend(const Cxform& c);
};
}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
public:
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
public:
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
    static Matrix2x4    Identity;
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     Matrix2x4&  Append        (const Matrix2x4& m);
private:
};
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
    public:
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        static Matrix3x4    Identity;
        Matrix3x4(const Matrix3x4 &mat)          { *this = mat;  }
        Matrix3x4(const Matrix2x4<T> &m);
        void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
        void Set(const Matrix3x4 &mat)      { Set(&mat.M[0][0], 12); }
         void MultiplyMatrix(const Matrix3x4 &m1, const Matrix3x4 &m2);
        void Append(const Matrix3x4 &matrixA)
        {
            Matrix3x4 matrixThis = *this;
            MultiplyMatrix(matrixA, matrixThis);
        }
        inline const Matrix3x4&            operator =  (const Matrix3x4 &m)
        {
            Set(m);
            return *this;
        }
    private:
    };
    template<typename T>
    inline Matrix3x4<T>::Matrix3x4(const Matrix2x4<T> &m)
    {
        M[0][0] = m.M[0][0];
        M[0][1] = m.M[0][1];
        M[0][2] = m.M[0][2];
        M[0][3] = m.M[0][3];
        M[1][0] = m.M[1][0];
        M[1][1] = m.M[1][1];
        M[1][2] = m.M[1][2];
        M[1][3] = m.M[1][3];
        M[2][0] = 0;
        M[2][1] = 0;
        M[2][2] = 1.0f;
        M[2][3] = 0;
    }
    template <typename T>
    class Matrix3x4Ref: public Matrix3x4<T>, public RefCountBase<Matrix3x4<T>, Stat_Default_Mem>
    {
    public:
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
enum StateType
{
    State_None,
    State_BlendMode,
    State_Scale9,
    State_Filter,
    State_MaskNode,
    State_ViewMatrix3D,
    State_ProjectionMatrix3D,
    State_UserData,
    State_OrigScale9Parent,
    State_Internal_MaskOwner,
    State_OrigNodeBounds,
    State_Type_Count
};
class StateData
{
public:
    class Interface
    {
    public:
        enum RefBehaviour
        {
            Ref_All,
            Ref_NoTreeNode,
            Ref_ReleaseTreeNodeOnly
        };
    };
    class Interface_Value : public Interface
    {
    public:
    };
protected:
    union {
    };
    union {
        UPInt      DataValue;
    };
};
class State : public StateData
{
public:
};
class StateBag : private StateData
{
public:
    const State* GetState(StateType type) const;
    template<class S>
    const S*     GetState() const
    {
        return static_cast<const S*>(GetState(S::GetType_Static()));
    }
protected:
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
    enum NoInitType { NoInit };
    Matrix4x4(NoInitType) {  }
private:
};
template <typename T>
class Matrix4x4Ref: public Matrix4x4<T>, public RefCountBase<Matrix4x4<T>, Stat_Default_Mem>
{
public:
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class FilterSet;
enum BlendMode
{
    Blend_None          = 0,
    Blend_Normal        = 1,
    Blend_Layer         = 2,
    Blend_Multiply      = 3,
    Blend_Screen        = 4,
    Blend_Lighten       = 5,
    Blend_Darken        = 6,
    Blend_Difference    = 7,
    Blend_Add           = 8,
    Blend_Subtract      = 9,
    Blend_Invert        = 10,
    Blend_Alpha         = 11,
    Blend_Erase         = 12,
    Blend_Overlay       = 13,
    Blend_HardLight     = 14,
    Blend_Overwrite,
    Blend_OverwriteAll,
    Blend_FullAdditive,
    Blend_FilterBlend,
    Blend_Ignore,
    Blend_Count,
    Blend_Invalid,
};
class BlendState : public State
{
public:
    static StateType GetType_Static() { return State_BlendMode; }
    BlendMode GetBlendMode() const    { return (BlendMode)DataValue; }
    static bool IsTargetAllocationNeededForBlendMode(BlendMode mode);
};
class ViewMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ViewMatrix3D; }
};
class ProjectionMatrix3DState : public State
{
public:
    static StateType GetType_Static() { return State_ProjectionMatrix3D; }
};
class FilterState : public State
{
public:
    static StateType GetType_Static() { return State_Filter; }
    const FilterSet* GetFilters() const;
};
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
        bool  HasFilter() const     { return (Flags & NF_HasFilter) != 0; }
        bool  HasProjectionMatrix3D() const     { return (Flags & NF_HasProjectionMatrix3D) != 0; }
        bool  HasViewMatrix3D() const           { return (Flags & NF_HasViewMatrix3D) != 0; }
        bool  Is3D() const          { return (Flags & NF_3D) != 0; }
        template<class S>
        const S* GetState() const   { return States.GetState<S>(); }
        const Matrix2F &M2D() const { return *(Matrix2F *)(void*)&M34; }
        const Matrix3F &M3D() const { return M34; }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
protected:
};
}}
namespace Scaleform { namespace Render {
class FilterSet : public RefCountBase<FilterSet, Stat_Default_Mem>
{
public:
    bool          IsContributing() const;
protected:
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
}}
namespace Scaleform { namespace Render {
class TreeCacheRoot;
class BundleEntry
{
    friend class BundleIterator;
private:
    BundleEntry*  pNextPattern;
public:
    bool UpdateBundleEntry(TreeCacheRoot* tr, Renderer2DImpl* r, const BundleIterator& ibundles);
private:
};
class BundleIterator
{
    BundleEntry* pFirst;
    BundleEntry* pLast;
public:
    BundleIterator(BundleEntry* first, BundleEntry* last) : pFirst(first), pLast(last) { }
    BundleEntry* operator -> () const { return pFirst; }
    operator bool () const            { return (pFirst != 0); }
    void operator ++ (int)
    {
        ((void)0);
        if (pFirst == pLast)
            pFirst = pLast = 0;
        else
            pFirst = pFirst->pNextPattern;
    }
};
class BundleEntryRange
{
    BundleEntry*  pFirst;
    BundleEntry*  pLast;
    UInt32        Length;
public:
    BundleIterator GetIterator() const { return BundleIterator(pFirst, pLast); }
};
}}
namespace Scaleform { namespace Render {
class CacheEffectChain
{
public:
private:
};
}}
namespace Scaleform { namespace Render {
enum TransformFlags
{
    TF_None             = 0,
    TF_Matrix           = Change_Matrix,
    TF_Cxform           = Change_CxForm,
    TF_NeedCull         = 0x00000010,
    TF_CullCxform       = 0x00000020,
    TF_Has2D            = 0x00000040,
    TF_Has3D            = 0x00000080,
    TF_ParentCacheable  = 0x00000100,
    TF_ForceRecache     = 0x00000200,
    TF_ParentLayerBlend = 0x00000400,
    TF_Matrix_Cxform   = TF_Matrix | TF_Cxform,
    TF_Matrix_NeedCull = TF_Matrix | TF_NeedCull,
    TF_Cxform_NeedCull = TF_Cxform | TF_NeedCull,
    TF_Matrix_Cxform_NeedCull = TF_Matrix_Cxform | TF_NeedCull,
    TF_NeedCull_CullCxform = TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_CullCxform   = TF_Matrix | TF_Cxform | TF_CullCxform,
    TF_Matrix_NeedCull_CullCxform = TF_Matrix | TF_NeedCull | TF_CullCxform,
    TF_Cxform_NeedCull_CullCxform = TF_Cxform | TF_NeedCull | TF_CullCxform,
    TF_Matrix_Cxform_NeedCull_CullCxform = TF_Matrix_Cxform | TF_NeedCull | TF_CullCxform
};
struct TransformArgs
{
public:
    RectF               CullRect;
private:
    Matrix3F            Mat3D;
    const ViewMatrix3DState* viewState;
    const ProjectionMatrix3DState* projState;
    mutable Matrix4F    ViewProj;
    mutable bool        bRecomputeViewProj;
public:
    Matrix2F            Mat;
    Cxform              Cx;
    TransformArgs(const RectF & cullRect, const Matrix2F& mat2D, const Matrix3F& mat3D, const Cxform& cx)
        : CullRect(cullRect), Mat3D(mat3D),
        viewState(0), projState(0), ViewProj(Matrix4F::NoInit), bRecomputeViewProj(false),
        Mat(mat2D), Cx(cx) { }
    void SetMatrix3D(const Matrix3F& m) { Mat3D = m; }
    void AppendMatrix3D(const Matrix3F& m) { Mat3D.Append(m); }
    void SetViewProj(const ViewMatrix3DState* vsIn, const ProjectionMatrix3DState* psIn)
    {
        if (vsIn)
        {
            viewState = vsIn;
            bRecomputeViewProj = true;
        }
        if (psIn)
        {
            projState = psIn;
            bRecomputeViewProj = true;
        }
    }
    void SetViewProj(const TreeNode::NodeData* data, const TransformArgs* t)
    {
        if (t)
            CopyViewProj(*t);
        if (data)
        {
            const ViewMatrix3DState* vs = data->HasViewMatrix3D() ? data->GetState<ViewMatrix3DState>() : 0;
            const ProjectionMatrix3DState* ps = data->HasProjectionMatrix3D() ? data->GetState<ProjectionMatrix3DState>() : 0;
            SetViewProj(vs, ps);
        }
    }
private:
    void CopyViewProj(const TransformArgs& copy)
    ;
};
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
    UInt16                  Depth;
private:
    UInt16                  Flags;
public:
    unsigned                UpdateFlags;
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        ((void)0);
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    inline bool IsDrawn() const
    {
        return (Flags & (NF_Visible|NF_Culled)) == NF_Visible || (Flags&NF_PartOfMask);
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    TreeCacheNode*      GetParent() const            { return pParent; }
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform(const TreeNode::NodeData* pdata,
                                    const TransformArgs& t, TransformFlags flags) = 0;
    inline void     addParentToDepthPatternUpdate();
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
    virtual void    propagate3DFlag(unsigned parent3D);
    virtual void    UpdateBundlePattern(unsigned flags);
};
class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    BundleEntryRange CachedChildPattern;
};
class TreeCacheRoot : public TreeCacheContainer
{
public:
    RectF           ViewCullRect;
    bool            ViewValid;
    TreeCacheNode*  pUpdateList;
    bool            DepthUpdatesChained;
    DepthUpdateArrayPOD<TreeCacheNode*> DepthUpdates;
    void    ClearDepthUpdates()
    {
        DepthUpdates.Clear();
        DepthUpdatesChained = false;
    }
    void AddToDepthUpdate(TreeCacheNode *pnode, unsigned flags);
    void    UpdateTreeData();
};
inline void  TreeCacheNode::addParentToDepthPatternUpdate()
{
    if (pRoot && GetParent())
        pRoot->AddToDepthUpdate(GetParent(), Update_Pattern);
}
}}
extern unsigned DAT_146591b7c;   // BundlePatternFrameId
namespace Scaleform { namespace Render {
extern const Matrix2F DAT_1436d4300;   // Matrix2F::Identity
extern const Matrix3F DAT_1458d0810;   // Matrix3F::Identity
}}
namespace Scaleform { namespace Render {
// @f4-second-body 0x14235f920
inline void TreeCacheRoot::AddToDepthUpdate( TreeCacheNode *pnode, unsigned flags )
{
    ((void)0);
    if (!(pnode->UpdateFlags & Update_InList))
    {
        if (DepthUpdatesChained)
        {
            DepthUpdates.Link(pnode->Depth, &pnode->pNextUpdate, pnode);
        }
        else
        {
            pnode->pNextUpdate = pUpdateList;
            pUpdateList = pnode;
        }
        flags |= Update_InList;
    }
    pnode->UpdateFlags |= flags;
}
void TreeCacheRoot::UpdateTreeData()
{
    ;
    unsigned depthUsed = DepthUpdates.GetDepthUsed();
    unsigned i;
    for (i = 0; i < depthUsed; i++)
    {
        TreeCacheNode* pnodeCache = DepthUpdates.Get(i);
        while(pnodeCache)
        {
            unsigned transformChangeFlags =
                pnodeCache->UpdateFlags & (Change_Matrix|Change_CxForm);
            if (pnodeCache->UpdateFlags & Change_State_Scale9)
            {
                TreeCacheNode* p = pnodeCache->GetParent();
                pnodeCache->propagateScale9Flag(p ? (p->GetFlags() & NF_PartOfScale9) : 0);
                pnodeCache->UpdateFlags &= ~Change_State_Scale9;
                transformChangeFlags |= Change_Matrix;
            }
            if (pnodeCache->UpdateFlags & Change_3D)
            {
                pnodeCache->ApplyFlags(NF_3D, pnodeCache->GetNodeData()->Is3D() ? NF_3D : 0 );
                pnodeCache->propagate3DFlag(0);
                pnodeCache->UpdateFlags &= ~Change_3D;
                transformChangeFlags |= Change_Matrix;
            }
            if ( !transformChangeFlags )
            {
                TreeCacheNode* p = pnodeCache;
                while ( p )
                {
                    const TreeNode::NodeData* data = p->GetNodeData();
                    if ( data->HasFilter() )
                    {
                        const FilterState* filterState = data->GetState<FilterState>();
                        const FilterSet* filters =  filterState ? filterState->GetFilters() : 0;
                        if ( filters && filters->IsContributing() )
                        {
                            transformChangeFlags |= TF_ForceRecache;
                            break;
                        }
                    }
                    const BlendState* blendState = data->GetState<BlendState>();
                    if (blendState && BlendState::IsTargetAllocationNeededForBlendMode(blendState->GetBlendMode()))
                    {
                        transformChangeFlags |= TF_ForceRecache;
                        break;
                    }
                    p = p->GetParent();
                }
            }
            if (transformChangeFlags)
            {
                ((void)0);
                const TreeNode::NodeData* pdata = pnodeCache->GetNodeData();
                TransformFlags flags = (TransformFlags)
                    (transformChangeFlags | (ViewValid ? TF_NeedCull : 0));
                bool is3d = pdata->Is3D();
                bool anyTransformChanged = transformChangeFlags != 0;
                TransformArgs  args(ViewCullRect,
                    is3d ? DAT_1436d4300 : pdata->M2D(),
                    is3d ? pdata->M3D() : DAT_1458d0810,
                    pdata->Cx);
                args.SetViewProj(pdata, 0);
                flags = (TransformFlags)(flags | (is3d ? TF_Has3D : TF_Has2D));
                const ViewMatrix3DState* viewState = pdata && pdata->HasViewMatrix3D() ? pdata->GetState<ViewMatrix3DState>() : 0;
                const ProjectionMatrix3DState* projState = pdata && pdata->HasProjectionMatrix3D() ? pdata->GetState<ProjectionMatrix3DState>() : 0;
                TreeCacheNode* p = pnodeCache->GetParent();
                while(p)
                {
                    if (!p->IsDrawn())
                        flags = (TransformFlags)(flags & ~TF_NeedCull);
                    const TreeNode::NodeData* data = p->GetNodeData();
                    if (flags & TF_Has3D)
                        args.AppendMatrix3D(data->Is3D() ? data->M3D() : data->M2D());
                    else
                    {
                        if (data->Is3D())
                        {
                            args.SetMatrix3D(args.Mat);
                            args.AppendMatrix3D(data->M3D());
                            args.Mat.SetIdentity();
                            flags = (TransformFlags)(flags & ~TF_Has2D);
                            flags = (TransformFlags)(flags | TF_Has3D);
                        }
                        else
                            args.Mat.Append(data->M2D());
                    }
                    anyTransformChanged |= ((p->UpdateFlags & (Change_Matrix|Change_CxForm)) != 0);
                    if ( data->HasFilter() )
                    {
                        const FilterState* filterState = data->GetState<FilterState>();
                        const FilterSet* filters =  filterState ? filterState->GetFilters() : 0;
                        if ( filters && filters->IsContributing() )
                        {
                            if ( anyTransformChanged )
                            {
                                p->UpdateFlags |= Update_Pattern|Change_State_Filter;
                                p->addParentToDepthPatternUpdate();
                            }
                            flags = (TransformFlags)(flags | TF_ParentCacheable);
                        }
                    }
                    const BlendState* blendState = data->GetState<BlendState>();
                    if (blendState)
                    {
                        if (BlendState::IsTargetAllocationNeededForBlendMode(blendState->GetBlendMode()))
                        {
                            if (anyTransformChanged)
                            {
                                p->UpdateFlags |= Update_Pattern|Change_State_BlendMode;
                                p->addParentToDepthPatternUpdate();
                            }
                        }
                    }
                    if ((flags&TF_ParentCacheable) == 0)
                        args.Cx.Prepend(data->Cx);
                    if (!viewState && data->HasViewMatrix3D())
                        viewState = data->GetState<ViewMatrix3DState>();
                    if (!projState && data->HasProjectionMatrix3D())
                        projState = data->GetState<ProjectionMatrix3DState>();
                    p = p->GetParent();
                }
                if (viewState || projState)
                    args.SetViewProj(viewState, projState);
                pnodeCache->UpdateTransform(pdata, args, flags);
                pnodeCache->UpdateFlags &= ~(Change_Matrix|Change_CxForm);
            }
            pnodeCache = pnodeCache->pNextUpdate;
        }
    }
    depthUsed = DepthUpdates.GetDepthUsed();
    for (i = depthUsed; i != 0; i--)
    {
        TreeCacheNode* pnodeCache = DepthUpdates.Get(i-1);
        while(pnodeCache)
        {
            if (pnodeCache->UpdateFlags & Update_Pattern_Mask)
            {
                pnodeCache->UpdateBundlePattern(0);
                pnodeCache->UpdateFlags &= ~Update_Pattern_Mask;
            }
            pnodeCache->UpdateFlags &= ~Update_InList;
            pnodeCache = pnodeCache->pNextUpdate;
        }
    }
    ClearDepthUpdates();
    BundleIterator ibundles = CachedChildPattern.GetIterator();
    while(ibundles)
    {
        ibundles->UpdateBundleEntry(this, pRenderer2D, ibundles);
        ibundles++;
    }
    DAT_146591b7c++;
}
}}
}   // namespace f4m_142362db0
