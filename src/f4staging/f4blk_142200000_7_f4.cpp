// src/f4staging/f4blk_142200000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>

// @f4 0x142207360
namespace f4m_142207360 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayList.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142207360
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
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
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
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
    SizePolicy  Policy;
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
class EventId;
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
public:
    static const unsigned Rows = 2;
    T   M[Rows][4];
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
namespace Scaleform { namespace Render {
class Cxform
{
public:
    __declspec(align(16)) float M[2][4];
};
}}
namespace Scaleform {
namespace GFx {
using Render::Cxform;
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
using Render::Matrix3F;
using Render::Matrix4F;
}}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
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
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
class EntryData
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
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
    void                    SetDepth(int d)                     { Depth = d; }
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
    const Cxform&           GetCxform() const;
    void                    SetCxform(const Cxform& cx);
	virtual BlendType       GetBlendMode() const;
	virtual void            SetBlendMode(BlendType blend);
    virtual float           GetRatio() const ;
    virtual void            SetRatio(float)  ;
    void                    SetClipDepth(UInt16 d)              { ClipDepth = d; }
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
    virtual Render::TreeContainer* GetRenderContainer() ;
    virtual void            Restart()                               ;
    virtual void            AdvanceFrame(bool nextFrame, float framePos = 0.0f);
    virtual bool            OnEvent(const EventId& ) ;
    virtual void            OnEventLoad()               ;
    virtual bool            OnUnloading();
protected:
    virtual void            OnEventUnload();
public:
    void                    OnUnload()
    {
        OnEventUnload();
    }
    inline void          MarkForRemove(bool remove)
    {
        if (remove) Flags |= Mask_MarkedForRemove;
        else        Flags &= ~Mask_MarkedForRemove;
    }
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
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
struct CharPosInfoFlags
{
    enum
    {
        Flags_HasDepth          = 0x001,
        Flags_HasCharacterId    = 0x002,
        Flags_HasMatrix         = 0x004,
        Flags_HasCxform         = 0x008,
        Flags_HasRatio          = 0x010,
        Flags_HasFilters        = 0x020,
        Flags_HasClipDepth      = 0x040,
        Flags_HasBlendMode      = 0x080,
        Flags_HasClassName      = 0x100,
        Flags_HasVisibility     = 0x200,
    };
    UInt16               Flags;
    inline bool HasMatrix() const      { return (Flags & Flags_HasMatrix) != 0; }
    inline bool HasCxform() const      { return (Flags & Flags_HasCxform) != 0; }
    inline bool HasBlendMode() const   { return (Flags & Flags_HasBlendMode) != 0; }
    inline bool HasVisibility() const  { return (Flags & Flags_HasVisibility) != 0; }
};
class CharPosInfo
{
public:
    Cxform              ColorTransform;
    Matrix2F            Matrix_1;
    Ptr<Render::FilterSet> pFilters;
    float               Ratio;
    int                 Depth;
    ResourceId          CharacterId;
    const char*         ClassName;
    UInt16              ClipDepth;
    CharPosInfoFlags    Flags;
    UInt8               BlendMode;
    UInt8               Visible;
    inline bool HasMatrix() const      { return Flags.HasMatrix(); }
    inline bool HasCxform() const      { return Flags.HasCxform(); }
    inline bool HasBlendMode() const   { return Flags.HasBlendMode(); }
    inline bool HasVisibility() const  { return Flags.HasVisibility(); }
};
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    enum AddFlags
    {
        Flags_ReplaceIfDepthIsOccupied  = 0x1,
        Flags_DeadOnArrival             = 0x2,
        Flags_PlaceObject               = 0x4
    };
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        void    SetDisplayObject(DisplayObjectBase* pch)
        {
            DisplayObjectBase* prevch = GetDisplayObject();
            if (prevch)
                prevch->Release();
            pCharacter = pch;
            if (pch)
                pch->AddRef();
        }
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
        int     GetDepth() const            { return GetDisplayObject()->GetDepth(); }
        void    MarkForRemove(bool remove)
        {
            GetDisplayObject()->MarkForRemove(remove);
        }
        void    ClearMarkForRemove() { MarkForRemove(false); }
        bool    IsInRenderTree() const { return TreeIndex != ~0u; }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
    struct  DepthToIndexContainer : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
	mutable DepthToIndexContainer *DepthToIndexMap;
    mutable DisplayObject*   pCachedChar;
    UInt16                   ModId;
    enum
    {
        Flags_DepthToIndexInvalid       = 0x1,
        Flags_MayContainForeignElems    = 0x2
    };
	mutable UInt8                 Flags;
private:
    void            CheckAndInvalidateDepthMappings()
    {
        if ((Flags & Flags_MayContainForeignElems) != 0)
            Flags |= Flags_DepthToIndexInvalid;
    }
    void InsertIntoRenderTree(DisplayObjectBase* owner, UPInt index);
    void ReplaceRenderTreeNode(DisplayObjectBase* owner, UPInt index);
public:
    void            AddDisplayObject(DisplayObjectBase* owner, const CharPosInfo &pos, DisplayObjectBase* ch, UInt32 addFlags);
    void            ReplaceDisplayObject(DisplayObjectBase* owner, const CharPosInfo &pos, DisplayObjectBase* ch);
    UPInt           FindDisplayIndex(int depth) const;
};
}}
namespace Scaleform { namespace GFx {
void    DisplayList::ReplaceDisplayObject(DisplayObjectBase* owner, const CharPosInfo &pos, DisplayObjectBase* ch)
{
    UPInt   size    = DisplayObjectArray.GetSize();
    int     depth   = pos.Depth;
    UPInt   index   = FindDisplayIndex(depth);
    if (index >= size)
    {
        AddDisplayObject(owner, pos, ch, Flags_ReplaceIfDepthIsOccupied);
        return;
    }
    DisplayEntry&   di = DisplayObjectArray[index];
    if (di.GetDepth() != depth)
    {
        AddDisplayObject(owner, pos, ch, Flags_ReplaceIfDepthIsOccupied);
        return;
    }
    ++ModId;
    Ptr<DisplayObjectBase>  poldCh = di.GetDisplayObject();
    ch->SetDepth(depth);
    ch->Restart();
    di.ClearMarkForRemove();
    if (!di.IsInRenderTree())
    {
        InsertIntoRenderTree(owner, index);
    }
    di.SetDisplayObject(ch);
    ch->SetCxform(pos.HasCxform() ? pos.ColorTransform : poldCh->GetCxform());
    ch->SetMatrix(pos.HasMatrix() ? pos.Matrix_1 : poldCh->GetMatrix());
    ch->SetBlendMode(pos.HasBlendMode() ?
        (DisplayObjectBase::BlendType)(pos.BlendMode) : poldCh->GetBlendMode());
    ch->SetRatio(pos.Ratio);
    ch->SetClipDepth(pos.ClipDepth);
    ch->SetFilters(pos.pFilters);
    if (pos.HasVisibility())
        ch->SetVisible(pos.Visible ? true : false);
    else
        ch->SetVisible(poldCh->GetVisible());
    ReplaceRenderTreeNode(owner, index);
    CheckAndInvalidateDepthMappings();
    pCachedChar = 0;
    poldCh->OnUnload();
    ch->OnEventLoad();
}
}}
}   // namespace f4m_142207360

// @f4 0x142207c20
namespace f4m_142207c20 {
namespace Scaleform {
template <class T, int Stat> struct AllocatorLH {};
struct ArrayDefaultPolicy {};
template <class T, class A, class P> struct ArrayData {
  typedef T ValueType;
  T *Buffer;
  unsigned __int64 Size, Capacity;
  void FUN_142207a80(const void *, unsigned __int64);
};
template <class D> class ArrayBase {
  typedef typename D::ValueType T;

public:
  typedef unsigned __int64 Index;
  D Data;
  T &operator[](Index i) { return Data.Buffer[i]; }
  void FUN_142206ea0(Index);
  void InsertAt(Index i, const T &v) {
    const Index old = Data.Size;
    Data.FUN_142207a80(this, old + 1);
    for (Index n = old; n < old + 1; ++n)
      new (Data.Buffer + n) T;
    if (i < Data.Size - 1)
      memmove(Data.Buffer + i + 1, Data.Buffer + i,
              (Data.Size - i - 1) * sizeof(T));
    new (Data.Buffer + i) T(v);
  }
};
namespace GFx {

class DisplayObjectBase {
public:
  void *vtable;
  unsigned RefCount;
  char objectState[32];
  int Depth;
  unsigned CreateFrame;
  char placementState[54];
  unsigned short Flags;
  bool IsMarkedForRemove() const { return (Flags >> 15) & 1; }
  void AddRef() { ++RefCount; }
  void FUN_14210ecb0() const;
};
class DisplayList {
  typedef unsigned __int64 Index;
  class DisplayEntry {
  public:
    DisplayEntry() : pCharacter(0), TreeIndex(~0u), MaskTreeIndex(~0u) {}
    DisplayObjectBase *pCharacter;
    unsigned TreeIndex, MaskTreeIndex;
    DisplayEntry(const DisplayEntry &o) {
      pCharacter = o.pCharacter;
      if (pCharacter)
        pCharacter->AddRef();
      TreeIndex = o.TreeIndex;
      MaskTreeIndex = o.MaskTreeIndex;
    }
    ~DisplayEntry() {
      if (pCharacter)
        pCharacter->FUN_14210ecb0();
    }
    void SetCharacter(DisplayObjectBase *p) {
      if (pCharacter)
        pCharacter->FUN_14210ecb0();
      pCharacter = p;
      if (p)
        p->AddRef();
    }
    __forceinline DisplayEntry &operator=(const DisplayEntry &o) {
      SetCharacter(o.pCharacter);
      TreeIndex = o.TreeIndex;
      MaskTreeIndex = o.MaskTreeIndex;
      return *this;
    }
  };
  ArrayBase<
      ArrayData<DisplayEntry, AllocatorLH<DisplayEntry, 2>, ArrayDefaultPolicy>>
      DisplayObjectArray;
  void *DepthToIndexMap;
  DisplayObjectBase *pCachedChar;
  unsigned short ModId;
  unsigned char Flags;

public:
  Index FindDisplayIndex(int) const;

private:
  bool SwapRenderTreeNodes(DisplayObjectBase *, Index, Index);
  void RemoveFromRenderTree(DisplayObjectBase *, Index);
  void InsertIntoRenderTree(DisplayObjectBase *, Index);
  static void SetDepth(DisplayObjectBase *ch, int depth, unsigned frame) {
    if (ch) {
      ch->Depth = depth;
      ch->CreateFrame = frame + 1;
    }
  }

public:
  bool SwapDepths(DisplayObjectBase *owner, int depth1, int depth2,
                  unsigned frame);
};
// src: PC_PDB_2019 0x142207c20
bool DisplayList::SwapDepths(DisplayObjectBase *owner, int depth1, int depth2,
                             unsigned frame) {
  if (depth1 == depth2)
    return true;
  Index i = FindDisplayIndex(depth1);
  if (i >= DisplayObjectArray.Data.Size ||
      DisplayObjectArray[i].pCharacter->Depth != depth1 || i == Index(-1))
    return false;
  Index j = FindDisplayIndex(depth2);
  if ((i < DisplayObjectArray.Data.Size &&
       DisplayObjectArray[i].pCharacter->IsMarkedForRemove()) ||
      (j < DisplayObjectArray.Data.Size &&
       DisplayObjectArray[j].pCharacter->IsMarkedForRemove()))
    return false;
  pCachedChar = 0;
  if (j < DisplayObjectArray.Data.Size &&
      DisplayObjectArray[j].pCharacter->Depth == depth2) {
    {
      DisplayEntry &left = DisplayObjectArray[i],
                   &right = DisplayObjectArray[j];
      DisplayEntry temp(left);
      left = right;
      right = temp;
    }
    SwapRenderTreeNodes(owner, i, j);
    SetDepth(DisplayObjectArray[i].pCharacter, depth1, frame);
  } else {
    DisplayEntry de(DisplayObjectArray[i]);
    RemoveFromRenderTree(owner, i);
    DisplayObjectArray.FUN_142206ea0(i);
    if (i < j)
      --j;
    DisplayObjectArray.InsertAt(j, de);
    InsertIntoRenderTree(owner, j);
  }
  SetDepth(DisplayObjectArray[j].pCharacter, depth2, frame);
  ++ModId;
  if (Flags & 2)
    Flags |= 1;
  return true;
}
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142207c20

// @f4 0x142207ed0
namespace f4m_142207ed0 {
// src: PC_PDB_2019 0x142207ed0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, helper names, layouts, base classes, enum values, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class T, int Id, class Policy>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (class)
    struct ArrayDefaultPolicy
    {
    };

    // src: PDB 1.10.155 (class)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
        void Release() const;
    };

    class WeakPtrProxy;

    // src: PDB 1.10.155 (base, member)
    class RefCountWeakSupportImpl : public RefCountNTSImpl
    {
    public:
        WeakPtrProxy* pWeakProxy;
    };

    // src: PDB 1.10.155 (base)
    template <class Parent, int Id>
    class RefCountBaseStatImpl : public Parent
    {
    };

    // src: PDB 1.10.155 (base)
    template <class Owner, int Id>
    class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Id>
    {
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, members, Mask_IndirectTransform, HasIndirectTransform)
        class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>
        {
        public:
            enum FlagMasks
            {
                Mask_IndirectTransform = 0x8000
            };

            bool HasIndirectTransform() const { return (Flags & Mask_IndirectTransform) != 0; }

            uint8_t unknown018[0x52];
            unsigned short Flags;
            uint8_t unknown06c[0x4];
        };

        // src: PDB 1.10.155 (DisplayEntry and its members and helpers, members, GetCount, GetDisplayObject, SwapRenderTreeNodes)
        class DisplayList
        {
        public:
            class DisplayEntry
            {
            public:
                DisplayEntry(const DisplayEntry& other)
                {
                    pCharacter = 0;
                    *this = other;
                }
                ~DisplayEntry()
                {
                    DisplayObjectBase* previous = GetDisplayObject();
                    if (previous)
                    {
                        previous->Release();
                    }
                }

                void operator=(const DisplayEntry& other)
                {
                    SetDisplayObject(other.GetDisplayObject());
                    TreeIndex = other.TreeIndex;
                    MaskTreeIndex = other.MaskTreeIndex;
                }
                void SetDisplayObject(DisplayObjectBase* object)
                {
                    DisplayObjectBase* previous = GetDisplayObject();
                    if (previous)
                    {
                        previous->Release();
                    }
                    pCharacter = object;
                    if (object)
                    {
                        object->AddRef();
                    }
                }
                DisplayObjectBase* GetDisplayObject() const { return pCharacter; }

                DisplayObjectBase* pCharacter;
                unsigned int TreeIndex;
                unsigned int MaskTreeIndex;
            };

            unsigned __int64 GetCount() const { return DisplayObjectArray.GetSize(); }
            DisplayObjectBase* GetDisplayObject(unsigned __int64 index) const { return DisplayObjectArray[index].GetDisplayObject(); }

            bool SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2);

        private:
            bool SwapRenderTreeNodes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2);

        public:
            ArrayLH<DisplayEntry, 2, ArrayDefaultPolicy> DisplayObjectArray;
            void* DepthToIndexMap;
            void* pCachedChar;
            unsigned short ModId;
            unsigned char Flags;
        };

        bool DisplayList::SwapEntriesAtIndexes(DisplayObjectBase* owner, unsigned __int64 origIndex1, unsigned __int64 origIndex2)
        {
            if (origIndex1 == origIndex2)
            {
                return true;
            }

            // keep the first entry while its slot is overwritten
            DisplayEntry first = DisplayObjectArray[origIndex1];

            // entries with an indirect transform are not swapped
            if (first.GetDisplayObject()->HasIndirectTransform() ||
                (origIndex2 < DisplayObjectArray.GetSize() && GetDisplayObject(origIndex2)->HasIndirectTransform()))
            {
                return false;
            }

            ++ModId;
            DisplayObjectArray[origIndex1] = DisplayObjectArray[origIndex2];
            DisplayObjectArray[origIndex2] = first;
            return SwapRenderTreeNodes(owner, origIndex1, origIndex2);
        }
    }
}
}   // namespace f4m_142207ed0
