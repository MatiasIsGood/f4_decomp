// src/f4staging/f4blk_1422d0000_c_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422dcfd0
namespace f4m_1422dcfd0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_DrawableImage.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422dcfd0
extern "C" void* memcpy(void* dst, const void* src, size_t count);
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
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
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
class RefCountVImpl : public RefCountImplCore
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
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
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
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
class Image : public ImageBase
{
};
}}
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
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    class ContextCaptureNotify;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
    using ContextImpl::ContextCaptureNotify;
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
    inline const EntryData* GetReadOnlyDataBase() const;
    inline Entry*       GetParent() const { return pParent; }
};
struct EntryListAccessor
{
};
class EntryData
{
public:
    virtual bool        PropagateUp(Entry* entry) const;
protected:
    UInt16      Type;
public:
    UInt16      Flags;
};
class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
};
class EntryRef
{
    EntryPage* pPage;
    unsigned   Index;
public:
    inline EntryRef(const Entry* pentry);
    inline EntryData*       GetData() const;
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
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
const EntryData* Entry::GetReadOnlyDataBase() const
{
    return EntryRef(this).GetData();
}
EntryRef::EntryRef(const Entry* pentry)
{
    pPage = (EntryPage*)( ((UPInt)pentry) & ~(UPInt)(EntryPageAllocAlign-1) );
    Index = unsigned(pentry - &pPage->Entries[0]);
}
EntryData* EntryRef::GetData() const
{
    return pPage->pSnapshotPage->pData[Index];
}
}}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
        static Matrix3x4    Identity;
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace Render {
class StateData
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
    static Matrix4x4    Identity;
    Matrix4x4(const Matrix4x4 &mat)          { *this = mat;  }
    void Set(const T *pVals, int count) { ((void)0); memcpy(M, pVals, count*sizeof(T));   }
    void Set(const Matrix4x4 &mat)      { Set(&mat.M[0][0], 16); }
    inline const Matrix4x4&            operator =  (const Matrix4x4 &m)
    {
        Set(m);
        return *this;
    }
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        bool  HasProjectionMatrix3D() const     { return (Flags & NF_HasProjectionMatrix3D) != 0; }
        bool  HasViewMatrix3D() const           { return (Flags & NF_HasViewMatrix3D) != 0; }
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    void SetViewMatrix3D(const Matrix3F& m);
    bool GetViewMatrix3D(Matrix3F *mat) const;
    void SetProjectionMatrix3D(const Matrix4F& m);
    bool GetProjectionMatrix3D(Matrix4F *mat) const;
    bool        HasProjectionMatrix3D() const   { return GetReadOnlyData()->HasProjectionMatrix3D(); }
    bool        HasViewMatrix3D() const   { return GetReadOnlyData()->HasViewMatrix3D(); }
    inline TreeNode*  GetParent() const;
};
class TreeContainer : public TreeNode
{
};
inline TreeNode* TreeNode::GetParent() const
{
    return static_cast<TreeNode*>(Context::Entry::GetParent());
}
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform { namespace Render {
class DrawableImage : public Image, public ListNode<DrawableImage>
{
protected:
    void setViewProj3DHelper( TreeNode* subtree, TreeRoot* root );
};
}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshProvider
{
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
void DrawableImage::setViewProj3DHelper( TreeNode* subtree, TreeRoot* root )
{
    TreeNode* node = subtree;
    while (node && (!node->HasProjectionMatrix3D() && !node->HasViewMatrix3D()))
        node = node->GetParent();
    extern Scaleform::Render::Matrix3F DAT_1458d0810;
    extern Scaleform::Render::Matrix4F DAT_1465819b0;
    Matrix3F viewMatrix(DAT_1458d0810);
    Matrix4F projMatrix(DAT_1465819b0);
    if (node)
    {
        node->GetViewMatrix3D(&viewMatrix);
        node->GetProjectionMatrix3D(&projMatrix);
    }
    root->SetViewMatrix3D(viewMatrix);
    root->SetProjectionMatrix3D(projMatrix);
}
}}
}   // namespace f4m_1422dcfd0
