// src/f4staging/f4blk_142360000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142364920
namespace f4m_142364920 {
struct NodeBase
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
};

struct Node : NodeBase
{
    uint8_t unknown008[8];
    Node* next;
};

struct Object
{
    uint8_t unknown000[0x68];
    Node* unknown068;
    Node* unknown070;
    Node* first;
};

void FUN_142364920(Object* object)
{
    Node* current = object->first;
    Node** endSlot = &object->unknown070;
    while (current != (Node*)(endSlot ? endSlot - 1 : nullptr))
    {
        current->unknown060();
        current = current->next;
    }
}
}   // namespace f4m_142364920

// @f4 0x142364960
namespace f4m_142364960 {
// Does nothing (an empty override or callback).
void FUN_142364960()
{
}
}   // namespace f4m_142364960

// @f4 0x142364970
namespace f4m_142364970 {
class Allocator_142364970
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void* Allocate(uint64_t size, uint32_t alignment);
};

class Freer_142364970
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* block);
};

void* FUN_142936d44(void* dest, const void* src, size_t size);

extern Freer_142364970* DAT_146577eb0;

struct SmallArray_142364970
{
    uint64_t* data;             // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0c
    Allocator_142364970* allocator; // 0x10
    uint64_t fill;              // 0x18
    uint64_t inlineData[4];     // 0x20

    bool FUN_142364970(uint32_t newCapacity);
};

bool SmallArray_142364970::FUN_142364970(uint32_t newCapacity)
{
    uint32_t rounded = (newCapacity + 31) & 0xffffffe0;
    uint64_t* block = (uint64_t*)allocator->Allocate((uint64_t)rounded * 8, 0);
    if (!block)
        return false;
    FUN_142936d44(block, data, (uint64_t)size * 8);
    uint32_t extra = rounded - size;
    for (uint32_t i = 0; i < extra; ++i)
        block[size + i] = fill;
    if (data != inlineData)
        DAT_146577eb0->Free(data);
    data = block;
    capacity = newCapacity;
    return true;
}
}   // namespace f4m_142364970

// @f4 0x142364a20
namespace f4m_142364a20 {
void* FUN_142936d44(void* dst, const void* src, uint64_t n);

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void* Alloc(uint64_t size, uint64_t align, uint64_t info);
    virtual void v10();
    virtual void v11();
    virtual void Free(void* ptr);
};
extern MemoryHeap* DAT_146577eb0;

namespace Render
{
struct Rect2F
{
    float x1, y1, x2, y2;
    float z[4];
};

template <class T>
class FixedSizeArray
{
protected:
    bool grow(uint64_t reserve);

    unsigned char DataReserve[1040];    // 0x000
    uint64_t Size;                      // 0x410
    uint64_t Reserve;                   // 0x418
    T* pData;                           // 0x420
};

// src: PC_PDB_2019 0x142364a20
template <class T>
bool FixedSizeArray<T>::grow(uint64_t reserve)
{
    reserve = (reserve + 31) & ~(uint64_t)31;
    T* pnew = (T*)DAT_146577eb0->Alloc(reserve * sizeof(T), 16, 0);
    if (pnew)
    {
        FUN_142936d44(pnew, pData, Size * sizeof(T));
        if (pData != (T*)(((uintptr_t)DataReserve + 15) & ~(uintptr_t)15))
            DAT_146577eb0->Free(pData);
        pData = pnew;
        Reserve = reserve;
        return true;
    }
    return false;
}

template bool FixedSizeArray<Rect2F>::grow(uint64_t);
}
}
}   // namespace f4m_142364a20

// @f4 0x142364ad0
namespace f4m_142364ad0 {
struct Listener_142364ad0;

struct Link_142364ad0
{
    void* prev;
    Listener_142364ad0* next;
};

struct Listener_142364ad0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Notify(uint32_t flags);

    Link_142364ad0 link;

    static Listener_142364ad0* FromLink(Link_142364ad0* l)
    {
        return l ? (Listener_142364ad0*)((char*)l - 8) : 0;
    }
};

struct Owner_142364ad0
{
    char pad[0x4a];
    uint16_t flags;
    char pad2[0x70 - 0x4c];
    Link_142364ad0 head;

    void FUN_142364ad0(uint32_t mask);
};

void Owner_142364ad0::FUN_142364ad0(uint32_t mask)
{
    uint32_t bit = flags & 0x200;
    if (mask == 0x200 && bit)
        return;
    mask |= bit;
    for (Listener_142364ad0* n = head.next; n != Listener_142364ad0::FromLink(&head); n = n->link.next)
        n->Notify(mask);
}
}   // namespace f4m_142364ad0

// @f4 0x142364b40
namespace f4m_142364b40 {
// Does nothing (an empty override or callback).
void FUN_142364b40()
{
}
}   // namespace f4m_142364b40

// @f4 0x142364b50
namespace f4m_142364b50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364b50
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
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
    bool IsNull (const ValueType* p) const { return p == (const T*)(const B*)&Root; }
private:
    ListNode<B> Root;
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
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class ViewMatrix3DState : public State
{
};
class ProjectionMatrix3DState : public State
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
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
    TreeCacheNode*          pNextUpdate;
    RectF                   SortParentBounds;
public:
    virtual ~TreeCacheNode();
    unsigned    GetFlags() const { return Flags; }
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    virtual void    HandleChanges(unsigned changeBits) = 0;
    virtual void    UpdateChildSubtree(const TreeNode::NodeData*, UInt16 depth);
    virtual void    HandleRemoveNode();
    virtual void    UpdateTransform(const TreeNode::NodeData* pdata,
                                    const TransformArgs& t, TransformFlags flags) = 0;
    virtual void    propagateMaskFlag(unsigned partOfMask);
    virtual void    propagateScale9Flag(unsigned partOfScale9);
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
class TreeCacheContainer : public TreeCacheNode
{
public:
    List<TreeCacheNode> Children;
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
template<class C>
class FixedSizeArray
{
};
struct Rect2F
{
};
}}
namespace Scaleform { namespace Render {
void TreeCacheContainer::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    if ((GetFlags() & NF_EdgeAA_Mask) == (unsigned)edgeAA)
        return;
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
    TreeCacheNode* child = Children.GetFirst();
    while(!Children.IsNull(child))
    {
        child->propagateEdgeAA(edgeAA);
        child = child->pNext;
    }
}
}}
}   // namespace f4m_142364b50

// @f4 0x142364c20
namespace f4m_142364c20 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeCacheNode.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142364c20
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
}}
namespace Scaleform { namespace Render {
class TreeCacheNode;
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
}
    using ContextImpl::Context;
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
}}}
namespace Scaleform { namespace Render {
template <class T>
class RectData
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
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    public:
        unsigned GetFlags() const   { return Flags; }
        EdgeAAMode GetEdgeAAMode() const          { return (EdgeAAMode)(GetFlags() & NF_EdgeAA_Mask); }
    };
      inline const NodeData* GetDisplayData() const { return (const NodeData*)Entry::GetDisplayDataBase(); }
};
}}
namespace Scaleform { namespace Render {
class Renderer2DImpl;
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
    inline void  ApplyFlags(unsigned clearMask, unsigned setMask)
    {
        Flags = (UInt16) ((Flags & ~clearMask) | setMask);
    }
    static EdgeAAMode CalcEdgeAAMode(const TreeNode::NodeData* node, EdgeAAMode parentMode = EdgeAA_On)
    {
        if (parentMode == EdgeAA_Disable)
            return EdgeAA_Disable;
        EdgeAAMode nodeMode = node->GetEdgeAAMode();
        return (nodeMode == EdgeAA_Inherit) ? parentMode : nodeMode;
    }
    typedef TreeNode::NodeData NodeData;
    inline TreeNode*       GetNode() const     { return pNode; }
    inline const NodeData* GetNodeData() const { return GetNode()->GetDisplayData(); }
    virtual void    propagateEdgeAA(EdgeAAMode parentEdgeAA);
};
}}
namespace Scaleform { namespace Render {
void TreeCacheNode::propagateEdgeAA(EdgeAAMode parentEdgeAA)
{
    EdgeAAMode edgeAA = TreeCacheNode::CalcEdgeAAMode(GetNodeData(), parentEdgeAA);
    ApplyFlags(NF_EdgeAA_Mask, edgeAA);
}
}}
}   // namespace f4m_142364c20

// @f4 0x142364ca0
namespace f4m_142364ca0 {
namespace Scaleform {
namespace Render {

class TreeCacheNode;

struct ListLink {
    void* reserved;
    TreeCacheNode* next;
};

struct ShiftBits { unsigned char bits : 8; };

class TreeCacheNodeBase {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void propagateMaskFlag(unsigned int partOfMask) {}
};

class TreeCacheNode : public TreeCacheNodeBase, public ListLink {
public:
    unsigned char pad[0x32];
    unsigned short Mask;               // +0x4a
    unsigned char pad2[4];
};

// Singly-linked list whose end iterator is the sentinel base downcast to a node.
struct ChildList {
    ListLink head;

    TreeCacheNode* begin() const { return static_cast<TreeCacheNode*>(head.next); }
    TreeCacheNode* end() const { return static_cast<TreeCacheNode*>(const_cast<ListLink*>(&head)); }
};

class TreeCacheContainer : public TreeCacheNode {
public:
    unsigned char pad3[0x20];
    ChildList Children;
    unsigned char pad4[0x10];

    void propagateMaskFlag(unsigned int partOfMask); // src: PC_PDB_2019 0x142364ca0
};

void TreeCacheContainer::propagateMaskFlag(unsigned int partOfMask) // src: PC_PDB_2019 0x142364ca0
{
    TreeCacheNode* node = Children.begin();
    Mask = static_cast<unsigned short>((Mask & ~0x40) | partOfMask);
    unsigned int savedMask = partOfMask;

    while (node != Children.end())
    {
        unsigned int low = *reinterpret_cast<unsigned char*>(&node->Mask);
        ShiftBits w;
        w.bits = low >> 5;
        if (!(w.bits & 1))
            node->propagateMaskFlag(savedMask);
        node = static_cast<TreeCacheNode*>(node->next);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142364ca0

// @f4 0x142364d10
namespace f4m_142364d10 {
// The object holding the flags word at +0x4a.  src: reasoned name
struct FlagsObject {
    char pad00[0x4a];
    uint16_t flags;   // +0x4a
};

// Replaces the low flag bits while keeping the rest.
void FUN_142364d10(FlagsObject* self, uint16_t value)
{
    self->flags = (self->flags & 0xffbf) | value;
}
}   // namespace f4m_142364d10

// @f4 0x142364d20
namespace f4m_142364d20 {
namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef unsigned short UInt16;

// src: PC_PDB_2019 (class name).  An intrusive list node: previous and next.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

// src: PC_PDB_2019 (class name).  The list keeps a sentinel root; an element is "null" when it is the root.
template <class T, class B = T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return p == toElement(&Root); }
    static T* GetNext(const T* p) { return p->pNext; }

private:
    static T* toElement(const ListNode<B>* p) { return static_cast<T*>(static_cast<B*>(const_cast<ListNode<B>*>(p))); }
    ListNode<B> Root;
};

namespace Render {

    enum StateType {
        State_Scale9 = 2
    };

    class State;

    // src: PC_PDB_2019 (class name; GetState is bound in the shared symbol map)
    class StateBag {
    public:
        const State* GetState(StateType type) const;
    };

    // A node's render data.  Reasoned layout: its state bag.
    struct NodeData {
        char Unknown00[0x40];
        StateBag States;   // +0x40
    };

    // The table a page of entries reads its data from: one tagged pointer per entry.  Reasoned layout.
    struct EntryTable {
        char Unknown00[0x28];
        UPInt Data[1];   // +0x28
    };

    struct Entry;

    // Entries live in 4 KB pages; the page header names its table.  Reasoned layout.
    struct EntryPage {
        enum { PageSize = 0x1000 };

        char Unknown00[0x28];
        EntryTable* pTable;   // +0x28
        char Unknown30[0x08];
    };

    // src: PC_PDB_2019 (class name).  A 0x38-byte tree entry.
    struct Entry {
        char Unknown00[0x38];

        EntryPage* GetPage() const { return reinterpret_cast<EntryPage*>(reinterpret_cast<UPInt>(this) & ~(UPInt)(EntryPage::PageSize - 1)); }
        unsigned GetIndex() const
        {
            const Entry* pFirst = reinterpret_cast<const Entry*>(GetPage() + 1);
            return (unsigned)(this - pFirst);
        }
        const NodeData* GetReadOnlyData() const
        {
            return reinterpret_cast<const NodeData*>(GetPage()->pTable->Data[GetIndex()] & ~(UPInt)1);
        }
    };

    // src: PC_PDB_2019 (class and member names).  Reasoned layout.
    class TreeCacheNode : public ListNode<TreeCacheNode> {
    public:
        enum {
            NF_PartOfScale9 = 0x80
        };

        virtual void VirtualFunction00();
        virtual void VirtualFunction01();
        virtual void VirtualFunction02();
        virtual void VirtualFunction03();
        virtual void VirtualFunction04();
        virtual void VirtualFunction05();
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown18[0x08];
        const Entry* pNode;   // +0x20
        char Unknown28[0x22];
        UInt16 Flags;         // +0x4a
    };

    // src: PC_PDB_2019 (class name and member names)
    class TreeCacheContainer : public TreeCacheNode {
    public:
        virtual void propagateScale9Flag(unsigned partOfScale9);

        char Unknown50[0x20];
        List<TreeCacheNode> Children;   // +0x70
    };

    // src: PC_PDB_2019 0x142364d20
    void TreeCacheContainer::propagateScale9Flag(unsigned partOfScale9)
    {
        if (pNode->GetReadOnlyData()->States.GetState(State_Scale9)) {
            partOfScale9 |= NF_PartOfScale9;
        }
        if ((Flags & NF_PartOfScale9) != partOfScale9) {
            Flags = (UInt16)((Flags & ~NF_PartOfScale9) | partOfScale9);
            for (TreeCacheNode* pChild = Children.GetFirst(); !Children.IsNull(pChild); pChild = List<TreeCacheNode>::GetNext(pChild)) {
                pChild->propagateScale9Flag(partOfScale9);
            }
        }
    }

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142364d20

// @f4 0x142364df0
namespace f4m_142364df0 {
struct ChunkTable_142364df0
{
    uint8_t unk00[0x28];            
    uintptr_t slots[1];             
};

struct HeapRegion_142364df0
{
    uint8_t unk00[0x28];            
    ChunkTable_142364df0* table;    
};

struct State_142364df0
{
    uint8_t unk00[0x20];            
    void* chunk;                    
    uint8_t unk28[0x22];            
    uint16_t flags;                 
};

void* FUN_1421cb880(uintptr_t ptr, uint32_t arg);

void FUN_142364df0(State_142364df0* state, uint32_t flags)
{
    uintptr_t address = (uintptr_t)state->chunk;
    HeapRegion_142364df0* region = (HeapRegion_142364df0*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    uintptr_t slot = region->table->slots[(uint32_t)index];
    uintptr_t ptr = (slot & ~(uintptr_t)1) + 0x40;
    if (FUN_1421cb880(ptr, 2) != 0)
        flags |= 0x80;
    state->flags &= 0xff7f;
    state->flags |= flags;
}
}   // namespace f4m_142364df0
