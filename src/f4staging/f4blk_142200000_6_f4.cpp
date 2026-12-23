// src/f4staging/f4blk_142200000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422065a0
namespace f4m_1422065a0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422065a0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
}
namespace Scaleform {
    typedef double  Double;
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
class   WeakPtrProxy;
class RefCountImplCore
{
protected:
    int    RefCount;
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy*   pWeakProxy;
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr(C &robj) : pObject(&robj)
    { }
    inline Ptr(C *pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       { return Data.Size;  }
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T>   inline const T PMin(const T a, const T b)
{
    typedef char assertion_failed___FILE___74[2*!!(sizeof(T) == sizeof(UPInt))-1] ;;
    return (a < b) ? a : b;
}
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
typedef Point<float> PointF;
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
};
typedef Matrix2x4<float> Matrix2F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix4x4;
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
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
}}
namespace Scaleform { namespace GFx {
class ResourceId
{
};
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class MovieDefImpl;
class CharacterDef : public Resource
{
};
}}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
    class LoadProcess;
}
}
namespace Scaleform {
namespace GFx {
struct  TagInfo;
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
public:
    virtual ~LogBase () ;
};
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
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template<class C> struct NonlocalCloneArg;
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
    union {
        Entry*      pPrev;
        EntryChange*pChange;
    };
    union {
        Entry*      pNext;
        UPInt       RefCount;
    };
    void            destroyHelper();
public:
    inline const EntryData* GetReadOnlyDataBase() const;
    inline void         AddRef()      { RefCount++; }
    inline void         Release()     { if (--RefCount == 0) destroyHelper(); }
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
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
    SnapshotPage*   pSnapshotPage;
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
    EntryData*      pData[PageEntryCount];
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
    template<class T>
    T*      CreateEntry();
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
template <class C, class B>
class ContextData_ImplMixin : public B
{
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
public:
    class NodeData : public Context::EntryData
    {
    };
    void        SetMaskNode(TreeNode* node);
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
    struct ArrayData
    {
        TreeNode*       pNodes[FirstNodeSize];
    };
    union  {
        TreeNode*  pNodes[FixedStoreSize];
        UPInt      pData[FixedStoreSize];
    };
    static bool       hasArrayDataBit(UPInt data)  { return (data & 1) != 0; }
    static ArrayData* toArrayData(UPInt data)      { return (ArrayData*)(data & ~(UPInt)1); }
    bool        hasArrayData() const  { return hasArrayDataBit(pData[0]); }
    ArrayData*  getArrayData() const  { return toArrayData(pData[0]); }
public:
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
class TreeContainer : public TreeNode
{
public:
    class NodeData : public ContextData_ImplMixin<NodeData, TreeNode::NodeData>
    {
    public:
        TreeNodeArray Children;
    };
     inline const NodeData* GetReadOnlyData() const { return (const NodeData*)Entry::GetReadOnlyDataBase(); }
    bool        Insert(UPInt index, TreeNode* pnode);
    void        Remove(UPInt index, UPInt count);
    TreeNode* GetAt(UPInt index) const
    {
        return GetReadOnlyData()->Children.GetAt(index);
    }
};
}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
protected:
    MovieImpl*          pMovieImpl;
public:
    inline MovieImpl* GetMovieImpl() const  { return pMovieImpl; }
    virtual void SetMovie(MovieImpl* pmovie);
};
}}
namespace Scaleform {
namespace GFx {
using Render::FilterSet;
class FontManager;
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    enum
    {
        INVALID_DEPTH                   = -1
    };
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    enum FlagMasks
    {
        Mask_Scale9GridExists   = 0x01,
        Mask_TopmostLevel       = 0x02,
        Mask_HitTestNegative    = 0x04,
        Mask_HitTestPositive    = 0x08,
        Mask_HitTest            = Mask_HitTestNegative | Mask_HitTestPositive,
        Mask_Unloaded           = 0x10,
        Mask_JustLoaded         = 0x20,
        Mask_MarkedForRemove    = 0x40,
        Mask_InteractiveObject  = 0x80,
        Mask_ScriptableObject   = 0x100,
        Mask_DisplayObjContainer= 0x200,
        Mask_Sprite             = 0x400,
        Mask_MovieClip          = 0x800,
        Mask_Unloading          = 0x1000,
        Mask_Loaded             = 0x2000,
        Mask_Visible            = 0x4000,
        Mask_IndirectTransform  = 0x8000
    };
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    int                     GetDepth() const                    { return Depth; }
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetMatrix(const Matrix& m);
    virtual const Matrix3F& GetMatrix3D() const;
    virtual void            SetMatrix3D(const Matrix3F& m);
    virtual bool            GetProjectionMatrix3D(Matrix4F *m, bool bInherit=false) const;
    virtual void            SetProjectionMatrix3D(const Matrix4F& m);
    virtual void            ClearProjectionMatrix3D();
    virtual bool            GetViewMatrix3D(Matrix3F *m, bool bInherit=false) const;
    virtual void            SetViewMatrix3D(const Matrix3F& m);
    virtual void            ClearViewMatrix3D();
    virtual void            UpdateViewAndPerspective();
    virtual void            UpdateTransform3D();
    virtual bool            Has3D() ;
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    UInt16                  GetClipDepth() const                { return ClipDepth; }
    virtual void            SetScale9Grid(const RectF& rect);
    virtual void            PropagateScale9GridExists() ;
    virtual void            SetX(Double x);
    virtual Double          GetX() const;
    virtual void            SetY(Double y);
    virtual Double          GetY() const;
    virtual void            SetZ(Double yz);
    virtual Double          GetZ() const;
    virtual void            SetXScale(Double xscale);
    virtual Double          GetXScale() const;
    virtual void            SetYScale(Double yscale);
    virtual Double          GetYScale() const;
    virtual void            SetZScale(Double zscale);
    virtual Double          GetZScale() const;
    virtual void            SetRotation(Double rotation);
    virtual Double          GetRotation() const;
    virtual void            SetXRotation(Double xrotation);
    virtual Double          GetXRotation() const;
    virtual void            SetYRotation(Double yrotation);
    virtual Double          GetYRotation() const;
    virtual void            SetFOV(Double fovdeg);
    virtual Double          GetFOV() const;
    virtual void            SetFocalLength(Double focalLength);
    virtual Double          GetFocalLength() const;
    virtual void            SetProjectionCenter(PointF projCenter);
    virtual PointF          GetProjectionCenter() const;
    virtual void            SetWidth(Double width);
    virtual Double          GetWidth() const;
    virtual void            SetHeight(Double height);
    virtual Double          GetHeight() const;
    virtual Double          GetMouseX() const ;
    virtual Double          GetMouseY() const ;
    virtual bool            GetAcceptAnimMoves() const          ;
    virtual bool            GetContinueAnimationFlag() const    ;
    virtual void            SetAcceptAnimMoves(bool accept)     ;
    virtual bool            GetCacheAsBitmap() const;
    virtual void            SetCacheAsBitmap(bool enable);
    virtual void            SetFilters(const FilterSet* filters);
    virtual const FilterSet*GetFilters() const;
    virtual void            SetVisible(bool visible)            ;
    virtual bool            GetVisible() const                  ;
    virtual void            ForceShutdown () ;
    virtual RectF           GetBounds(const Matrix &t) const     ;
    virtual RectF           GetRectBounds(const Matrix &t) const ;
    virtual bool            PointTestLocal(const Render::PointF &pt, UInt8 hitTestMask = 0) const;
    struct TopMostDescr
    {
    };
    enum TopMostResult
    {
        TopMost_Found           = 1,
        TopMost_FoundNothing    = 2,
        TopMost_Continue        = 3
    };
    virtual TopMostResult       GetTopMostMouseEntity(const Render::PointF &pt, TopMostDescr* pdescr);
    virtual CharacterDef*   GetCharacterDef() const            = 0;
    virtual MovieDefImpl*   GetResourceMovieDef() const ;
    virtual FontManager*    GetFontManager() const      ;
    virtual InteractiveObject* GetTopParent(bool ignoreLockRoot = false) const;
    Render::TreeNode*       GetRenderNode() const;
    virtual Render::TreeContainer* GetRenderContainer() ;
    Render::Context&        GetRenderContext() const;
public:
    bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }
    MovieImpl*        GetMovieImpl() const    { return pASRoot->GetMovieImpl(); }
protected:
    ASMovieRootBase*        pASRoot;
    ResourceId              Id;
    int                     Depth;
    unsigned                CreateFrame;
    union
    {
        InteractiveObject*  pParent;
        DisplayObjectBase*  pParentChar;
    };
    mutable float           LastHitTestX;
    mutable Ptr<Render::TreeNode> pRenNode;
    GeomDataType*           pGeomData;
    PerspectiveDataType*    pPerspectiveData;
    IndirectTransformDataType* pIndXFormData;
    UInt16                  ClipDepth;
    mutable UInt16          Flags;
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    enum
    {
        INVALID_DEPTH                   = DisplayObjectBase::INVALID_DEPTH,
        THRESHOLD_CNT                   = 10
    };
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
        unsigned                    MaskTreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
        int     GetDepth() const            { return GetDisplayObject()->GetDepth(); }
        int     GetClipDepth() const        { return GetDisplayObject()->GetClipDepth(); }
        bool    IsInRenderTree() const { return TreeIndex != ~0u; }
        bool    IsMaskedTreeNode() const { return MaskTreeIndex != ~0u; }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
private:
    void InsertIntoRenderTree(DisplayObjectBase* owner, UPInt index);
};
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    void                UpdateTransformParent(DisplayObjectBase* obj, DisplayObjectBase* transfParent);
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::InsertIntoRenderTree(DisplayObjectBase* owner, UPInt index)
{
    DisplayEntry& di = DisplayObjectArray[index];
    if (di.GetDisplayObject()->HasIndirectTransform())
    {
        owner->GetMovieImpl()->UpdateTransformParent(di.GetDisplayObject(), owner);
        return;
    }
    Render::TreeContainer* pcontainerNode = owner->GetRenderContainer();
    DisplayObjectBase* ch = di.GetDisplayObject();
    Ptr<Render::TreeNode> renNode = ch->GetRenderNode();
    bool masked = false;
    if (index == 0)
        di.TreeIndex = 0;
    else
    {
        SPInt prevIdx = (SPInt)Alg::PMin(index - 1, DisplayObjectArray.GetSize()-1);
        while (prevIdx >= 0 && (!DisplayObjectArray[prevIdx].IsInRenderTree()))
            --prevIdx;
        if (prevIdx < 0)
            di.TreeIndex = 0;
        else
        {
            const DisplayEntry& prevDE = DisplayObjectArray[prevIdx];
            if (prevDE.GetClipDepth() != 0 || prevDE.MaskTreeIndex != ~0u)
            {
                UPInt maskEntryIdx = prevIdx;
                UPInt alreadyMaskedEntries = 0;
                while (maskEntryIdx > 0 && (DisplayObjectArray[maskEntryIdx].IsMaskedTreeNode() || !DisplayObjectArray[maskEntryIdx].IsInRenderTree()))
                {
                    if (DisplayObjectArray[maskEntryIdx].IsInRenderTree())
                        ++alreadyMaskedEntries;
                    --maskEntryIdx;
                }
                const DisplayEntry& maskEntry = DisplayObjectArray[maskEntryIdx];
                if (ch->GetDepth() <= maskEntry.GetClipDepth() &&
                    (ch->GetDepth() > maskEntry.GetDepth() || ch->GetDepth() == INVALID_DEPTH))
                {
                    masked = true;
                    di.TreeIndex     = maskEntry.TreeIndex;
                    di.MaskTreeIndex = (unsigned)alreadyMaskedEntries;
                    Render::TreeContainer* maskNode = static_cast<Render::TreeContainer*>(pcontainerNode->GetAt(maskEntry.TreeIndex));
                    if (ch->GetClipDepth() == 0)
                    {
                        maskNode->Insert(di.MaskTreeIndex, renNode);
                    }
                    else
                    {
                        Ptr<Render::TreeContainer> node = *owner->GetRenderContext().CreateEntry<Render::TreeContainer>();
                        node->SetMaskNode(renNode);
                        maskNode->Insert(di.MaskTreeIndex, node);
                    }
                    for (UPInt i = index + 1; i < DisplayObjectArray.GetSize() &&
                        DisplayObjectArray[i].GetDepth() <= maskEntry.GetClipDepth() &&
                        DisplayObjectArray[i].GetDepth() > maskEntry.GetDepth(); ++i)
                    {
                        if (DisplayObjectArray[i].IsInRenderTree())
                        {
                            ++DisplayObjectArray[i].MaskTreeIndex;
                        }
                    }
                }
            }
            if (!masked)
            {
                di.TreeIndex = prevDE.TreeIndex + 1;
            }
        }
    }
    int treeIndexDelta = 1;
    if (!masked)
    {
        UPInt updateFromIndex = index + 1;
        if (ch->GetClipDepth() != 0)
        {
            Ptr<Render::TreeContainer> maskNode = *owner->GetRenderContext().CreateEntry<Render::TreeContainer>();
            maskNode->SetMaskNode(renNode);
            if (index + 1 < DisplayObjectArray.GetSize())
            {
                unsigned tidx = DisplayObjectArray[index + 1].TreeIndex;
                while (!DisplayObjectArray[index + 1].IsInRenderTree())
                {
                    ++updateFromIndex;
                    ++index;
                    if (index + 1 < DisplayObjectArray.GetSize())
                        tidx = DisplayObjectArray[index + 1].TreeIndex;
                    else
                        break;
                }
                if (tidx != ~0u)
                {
                    for (UPInt i = index + 1, j = 0;
                        i < DisplayObjectArray.GetSize() &&
                        DisplayObjectArray[i].GetDepth() <= ch->GetClipDepth() &&
                        DisplayObjectArray[i].GetDepth() > ch->GetDepth(); ++i)
                    {
                        DisplayEntry& de = DisplayObjectArray[i];
                        ++updateFromIndex;
                        if (!de.IsInRenderTree())
                        {
                            continue;
                        }
                        if (de.GetClipDepth() != 0)
                            break;
                        Ptr<Render::TreeNode> tnode = pcontainerNode->GetAt(tidx);
                        pcontainerNode->Remove(tidx, 1);
                        de.TreeIndex     = di.TreeIndex;
                        de.MaskTreeIndex = (unsigned)j;
                        maskNode->Insert(de.MaskTreeIndex, tnode);
                        --treeIndexDelta;
                        ++j;
                    }
                }
            }
            pcontainerNode->Insert(di.TreeIndex, maskNode);
        }
        else
        {
            pcontainerNode->Insert(di.TreeIndex, renNode);
        }
        for (UPInt i = updateFromIndex; i < DisplayObjectArray.GetSize(); ++i)
        {
            DisplayEntry& de = DisplayObjectArray[i];
            if (de.TreeIndex != ~0u)
            {
                de.TreeIndex += treeIndexDelta;
            }
        }
    }
}
}}
}   // namespace f4m_1422065a0

// @f4 0x142206aa0
namespace f4m_142206aa0 {
// src: PC_PDB_2019 0x142206aa0
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp line 716 (DisplayList::MarkAllEntriesForRemoval)
// Layouts: GFx_DisplayList.h (DisplayList, DisplayEntry), GFx_DisplayObject.h (DisplayObjectBase), SF_RefCount.h (Ptr)

namespace Scaleform {

typedef size_t UPInt;

namespace GFx {

class DisplayObjectBase
{
public:
    UPInt       Stub0;
    int         RefCount;
    int         Stub1;
    UPInt       Stub2[3];
    int         Stub3;
    int         Depth;
    unsigned    CreateFrame;
    char        Stub4[54];
    unsigned short Flags;

    void FUN_14210ecb0();
};

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    Ptr(C* p) : pObject(p) { if (pObject) pObject->RefCount++; }
    ~Ptr() { if (pObject) pObject->FUN_14210ecb0(); }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

class DisplayList
{
public:
    class DisplayEntry
    {
    public:
        DisplayObjectBase* pCharacter;
        unsigned           TreeIndex;
        unsigned           MaskTreeIndex;

        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
        void MarkForRemove(bool f) { if (f) pCharacter->Flags |= 0x40; }
    };

    template<class T>
    struct ArrayStub
    {
        T*    pData;
        UPInt Size;
        UPInt Capacity;

        UPInt GetSize() const { return Size; }
        T& operator[](UPInt i) { return pData[i]; }
    };

    void MarkAllEntriesForRemoval(DisplayObjectBase* owner, unsigned targetFrame);
    void FUN_1422070b0(DisplayObjectBase* owner, UPInt index);

    ArrayStub<DisplayEntry> DisplayObjectArray;
};

void DisplayList::MarkAllEntriesForRemoval(DisplayObjectBase* owner, unsigned targetFrame)
{
    UPInt i, n = DisplayObjectArray.GetSize();
    for (i = 0; i < n; i++)
    {
        DisplayEntry& de = DisplayObjectArray[i];
        Ptr<DisplayObjectBase> ch = de.GetDisplayObject();

        int depth = ch->Depth;
        if (!ch.GetPtr() || (depth >= 0 && depth < 16384 && ch->CreateFrame > targetFrame))
        {
            de.MarkForRemove(true);
            FUN_1422070b0(owner, i);
        }
    }
}

} // namespace GFx

} // namespace Scaleform
}   // namespace f4m_142206aa0
