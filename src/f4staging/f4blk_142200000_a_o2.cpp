// src/f4staging/f4blk_142200000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14220a340
namespace f4m_14220a340 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObjContainer.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14220a340
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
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
    const ValueType& operator [] (UPInt index) const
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
class EventId;
class InteractiveObject;
}}
namespace Scaleform { namespace GFx {
class ASString;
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
enum FocusMovedType
{
    GFx_FocusMovedByMouse     = 1,
    GFx_FocusMovedByKeyboard  = 2,
    GFx_FocusMovedByAS        = 3
};
}}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class MovieImpl;
}
}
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
namespace Scaleform { namespace GFx {
class ResourceId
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
public:
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite
    };
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
protected:
    virtual bool    IsVerboseActionErrors() const   ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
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
class DrawingContext;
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
public:
    virtual Log*            GetLog() const;
    virtual bool            IsVerboseAction() const;
    bool                        IsInteractiveObject() const
    {
        return (Flags & Mask_InteractiveObject) != 0;
    }
    InteractiveObject*          CharToInteractiveObject();
    virtual bool                IsUsedAsMask() const ;
    virtual void SetStateChangeFlags(UInt8 flags) ;
    virtual UInt8 GetStateChangeFlags() const ;
    virtual CharacterDef::CharacterDefType GetType() const ;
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
class CharacterHandle : public NewOverrideBase<StatMV_MovieClip_Mem>
{
};
class DisplayObject : public DisplayObjectBase
{
protected:
    mutable Ptr<CharacterHandle>    pNameHandle;
    union
    {
        DisplayObject*              pMaskCharacter;
        DisplayObject*              pMaskOwner;
    };
    struct ScrollRectInfo : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    ScrollRectInfo*                 pScrollRect;
    UInt16                          Flags;
    virtual ASString        CreateNewInstanceName() const;
public:
    virtual DrawingContext* GetDrawingContext() ;
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
    friend class DisplayObjContainer;
public:
    InteractiveObject*  pPlayNext;
    InteractiveObject*  pPlayPrev;
    union
    {
        InteractiveObject* pPlayNextOpt;
        InteractiveObject* pNextUnloaded;
    };
    InteractiveObject*  pPlayPrevOpt;
protected:
    Ptr<MovieDefImpl>               pDefImpl;
    UInt32      Flags;
    SInt16      TabIndex;
    UInt16      FocusGroupMask;
    UInt8       RollOverCnt;
public:
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx) const;
    virtual bool   IsFocusAllowed(MovieImpl* proot, unsigned controllerIdx);
public:
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
public:
    virtual bool            IsTabable() const;
    virtual bool            IsFocusRectEnabled() const;
    virtual bool            IsFocusEnabled(FocusMovedType = GFx_FocusMovedByKeyboard) const;
    virtual void            OnEventUnload();
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };
    virtual void            OnFocus(FocusEventType event,
        InteractiveObject* oldOrNewFocusCh, unsigned controllerIdx, FocusMovedType fmt);
    virtual void            OnGettingKeyboardFocus(unsigned controllerIdx, FocusMovedType) ;
    virtual bool            OnLosingKeyboardFocus
        (InteractiveObject* newFocusCh, unsigned controllerIdx, FocusMovedType fmt = GFx_FocusMovedByKeyboard);
    virtual RectF           GetFocusRect() const;
    virtual void            CloneInternalData(const InteractiveObject* src);
    virtual void            SetPause(bool pause)    ;
    virtual bool            OnKeyEvent(const EventId& id, int* pkeyMask);
    virtual bool            OnCharEvent(UInt32 wcharCode, unsigned controllerIdx);
    virtual bool            OnMouseWheelEvent(int mwDelta);
    virtual void            PropagateMouseEvent(const EventId& id);
    virtual bool            OnMouseEvent(const EventId& id)     ;
    virtual void            PropagateKeyEvent(const EventId& id, int* pkeyMask);
    virtual void            SetDisplayCallback(void (__cdecl * callback)(void*), void* userPtr);
    virtual void            DoDisplayCallback();
    virtual int             CheckAdvanceStatus(bool playingNow) ;
    virtual void            PropagateNoAdvanceGlobalFlag() ;
    virtual void            PropagateNoAdvanceLocalFlag() ;
    virtual void            PropagateFocusGroupMask(unsigned mask)
    {
        FocusGroupMask = (UInt16)mask;
    }
};
inline
InteractiveObject* DisplayObjectBase::CharToInteractiveObject()
{
    return IsInteractiveObject() ? static_cast<InteractiveObject*>(this) : 0;
}
}}
namespace Scaleform { namespace GFx {
class DisplayList : public NewOverrideBase<StatMV_MovieClip_Mem>
{
public:
    class DisplayEntry
    {
    private:
        DisplayObjectBase*          pCharacter;
    public:
        unsigned                    TreeIndex;
    public:
        DisplayObjectBase* GetDisplayObject() const
        {
            return pCharacter;
        }
    };
private:
    ArrayLH<DisplayEntry>  DisplayObjectArray;
public:
    UPInt           GetCount() const        { return DisplayObjectArray.GetSize(); }
    DisplayObjectBase*  GetDisplayObject(UPInt index) const  { return DisplayObjectArray[index].GetDisplayObject(); }
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
protected:
    DisplayList         mDisplayList;
public:
    virtual void        PropagateFocusGroupMask(unsigned mask);
};
}}
namespace Scaleform { namespace GFx {
void DisplayObjContainer::PropagateFocusGroupMask(unsigned mask)
{
    InteractiveObject::PropagateFocusGroupMask(mask);
    for (UPInt i = 0, n = mDisplayList.GetCount(); i < n; ++i)
    {
        InteractiveObject* ch = mDisplayList.GetDisplayObject(i)->CharToInteractiveObject();
        if (ch)
        {
            ch->FocusGroupMask = (UInt16)mask;
            ch->PropagateFocusGroupMask(mask);
        }
    }
}
}}
}   // namespace f4m_14220a340

// @f4 0x14220a3d0
namespace f4m_14220a3d0 {
struct CountedPtr_142207b40;

struct Object_14220a3d0;

void FUN_142206ce0(void* self, void* arg1, void* arg2);
void FUN_14210ecb0(CountedPtr_142207b40*);

struct Object_14220a3d0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300(void* arg1, void* arg2);

    long refCount;              
    char unk0C[0xCC];           
    char subD8[0x228];          
};

void FUN_14220a3d0(Object_14220a3d0* self, void* arg1, void* arg2)
{
    if (self)
        ++self->refCount;

    if (self->unk1d8())
    {
        FUN_142206ce0(self->subD8, arg1, arg2);
        self->unk300(arg1, arg2);
    }

    FUN_14210ecb0((CountedPtr_142207b40*)self);
}
}   // namespace f4m_14220a3d0

// @f4 0x14220a440
namespace f4m_14220a440 {
struct EventData_14220a440
{
    int32_t type;              
    uint8_t unk04[0x0d];       
    int8_t value;              
};

struct SubStruct_14220a440
{
    uint8_t unk00[0x2220];     
    uint32_t count;            
};

struct SubHolder_14220a440
{
    uint8_t unk00[0x10];       
    SubStruct_14220a440* sub;  
};

struct Result_14220a440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void process(EventData_14220a440* data);   
};

struct Handler_14220a440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual Result_14220a440* getResult();   
};

struct Object_14220a440
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool shouldProcess();   

    int32_t counter;                 
    uint8_t unk0c[0x14];             
    SubHolder_14220a440* subHolder;  
    uint8_t fill28[0x45];            
    uint8_t stateIndex;              
    uint8_t unk6e[0x6a];             
    uint8_t contextD8[1];            
};

void FUN_142204300(Object_14220a440* object, int value, SubStruct_14220a440* sub);
void FUN_142206d80(uint8_t* context, EventData_14220a440* data);
void* FUN_14210ecb0(Object_14220a440* object);

void* FUN_14220a440(Object_14220a440* object, EventData_14220a440* data)
{
    if (object)
        ++object->counter;

    if (data->type == 8)
    {
        SubStruct_14220a440* sub = object->subHolder->sub;
        if (sub->count > 0u)
            FUN_142204300(object, static_cast<int>(data->value), sub);
    }

    if (object->shouldProcess())
    {
        FUN_142206d80(object->contextD8, data);

        uint8_t index = object->stateIndex;
        if (index)
        {
            uint32_t* slots = reinterpret_cast<uint32_t*>(object);
            Handler_14220a440* handler = reinterpret_cast<Handler_14220a440*>(slots + index);
            Result_14220a440* result = handler->getResult();
            result->process(data);
        }
    }

    return FUN_14210ecb0(object);
}
}   // namespace f4m_14220a440

// @f4 0x14220a5a0
namespace f4m_14220a5a0 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_14220a8e0(Object* object, Object* target, uint64_t count);
void FUN_14210ebf0(void* source);

void FUN_14220a5a0(Object* object, void* const& source)
{
    FUN_14220a8e0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_14210ebf0(source);
        *last = source;
    }
}
}   // namespace f4m_14220a5a0

// @f4 0x14220a600
namespace f4m_14220a600 {
struct Object
{
    void** items;
    uint64_t count;
};

void FUN_14220a8e0(Object* object, Object* target, uint64_t count);
void FUN_14210ebf0(void* source);

void FUN_14220a600(Object* object, void* const& source)
{
    FUN_14220a8e0(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (source != NULL)
            FUN_14210ebf0(source);
        *last = source;
    }
}
}   // namespace f4m_14220a600

// @f4 0x14220a6a0
namespace f4m_14220a6a0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct DisplayObjContainer;

struct Object
{
    int m0; // +0x0
};

struct DisplayObjContainer
{
    void RemoveDisplayObject(int depth, Object* id);
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void FUN_1421e84a0(void*);
void FUN_142206f20(void*, void*, int, void*);

// src: PC_PDB_2019 0x14220a6a0
void DisplayObjContainer::RemoveDisplayObject(int depth, Object* id)
{
    {
        int tmp;
        tmp = id->m0;
        FUN_142206f20(&this->md8, this, depth, &tmp);
    }
    FUN_1421e84a0(this);
}
}   // namespace f4m_14220a6a0

// @f4 0x14220a6e0
namespace f4m_14220a6e0 {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    unsigned char md8; // +0xd8
};

void* FUN_1422057b0(void*);
void FUN_142207060(void*, void*, void*);

void FUN_14220a6e0(Object* apArg1)
{
    void* result = FUN_1422057b0(&apArg1->md8);
    if ((__int64)result >= 0)
    {
        FUN_142207060(&apArg1->md8, apArg1, result);
    }
}
}   // namespace f4m_14220a6e0

// @f4 0x14220a720
namespace f4m_14220a720 {
// src: PC_PDB_2019 0x14220a720
namespace Scaleform {
namespace GFx {

class CharPosInfo;
class DisplayObjectBase;
class DisplayObject;

struct ASStringNode
{
    char pad[0x20];
    unsigned int Size;
};

class ASString
{
public:
    ASStringNode* pNode;
    bool IsEmpty() const { return pNode->Size == 0; }
};

class ASMovieRootBase
{
public:
    struct VTable
    {
        void* slots[40];
        void (*Slot40)(ASMovieRootBase* self, DisplayObjectBase* ch); // +0x140
    };
    VTable* vtbl;
};

class DisplayObjectBase
{
public:
    void* vtbl;
    char pad08[0x18];
    ASMovieRootBase* pASRoot; // +0x20
    char pad28[0x42];
    volatile unsigned char FlagsLo; // +0x6a
    unsigned char FlagsHi;    // +0x6b

    bool IsDisplayObject() const { return (FlagsHi & 1) != 0; }
    bool IsFlag7() const { unsigned char f = FlagsLo >> 7; return f & 1; }
    DisplayObject* CharToDisplayObject_Unsafe() { return (DisplayObject*)this; }
    void SetDirtyFlag();
};

class DisplayObject : public DisplayObjectBase
{
public:
    void SetName(const ASString& name);
};

class DisplayList
{
public:
    void ReplaceDisplayObject(DisplayObjectBase* powner, const CharPosInfo& pos, DisplayObjectBase* ch);
};

class DisplayObjContainer : public DisplayObjectBase
{
public:
    char pad70[0x68];
    DisplayList mDisplayList; // +0xd8

    void ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name);
};

void DisplayObjContainer::ReplaceDisplayObject(const CharPosInfo& pos, DisplayObjectBase* ch, const ASString& name)
{
    if (!name.IsEmpty() && IsDisplayObject())
        ch->CharToDisplayObject_Unsafe()->SetName(name);
    mDisplayList.ReplaceDisplayObject(this, pos, ch);
    if (!name.IsEmpty() && ch->IsFlag7())
        pASRoot->vtbl->Slot40(pASRoot, ch);
    SetDirtyFlag();
}

}
}
}   // namespace f4m_14220a720

// @f4 0x14220a7b0
namespace f4m_14220a7b0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return DAT_146577eb0->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return DAT_146577eb0->Realloc(p, newSize); }
    static void Free(void* p) { DAT_146577eb0->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
class AmpMovieObjectDesc;
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14220a7b0
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14220a7b0

// @f4 0x14220a860
namespace f4m_14220a860 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorGH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x14220a860
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<unsigned char, AllocatorGH<unsigned char, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_14220a860

// @f4 0x14220a8e0
namespace f4m_14220a8e0 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorLH
{
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

class AmpMovieObjectDesc;
}
void FUN_14210ec90(Scaleform::AmpMovieObjectDesc* p);
namespace Scaleform {
class AmpMovieObjectDesc
{
};

template <class T>
class Ptr
{
public:
    T* pObject;
    ~Ptr() { if (pObject) FUN_14210ec90(pObject); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

// src: PC_PDB_2019 0x14220a8e0
template <>
void ArrayDataBase<Ptr<AmpMovieObjectDesc>, AllocatorLH<Ptr<AmpMovieObjectDesc>, 2>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    UPInt oldSize = Size;
    if (newSize < oldSize)
    {
        UPInt count = oldSize - newSize;
        Ptr<AmpMovieObjectDesc>* p = Data + newSize + count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~Ptr();
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.GetCapacity())
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}


}
}   // namespace f4m_14220a8e0

// @f4 0x14220aaa0
namespace f4m_14220aaa0 {
namespace Scaleform { namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void v3d();
    virtual void v3e();
    virtual void v3f();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v4a();
    virtual void v4b();
    virtual void v4c();
    virtual void v4d();
    virtual void v4e();
    virtual void SetStateChangeFlags(unsigned char flags);   // 278
};
class DisplayList {
public:
    struct DisplayEntry {
        DisplayObjectBase* GetDisplayObject() const { return pCharacter; }
        DisplayObjectBase* pCharacter;
        uint64_t unk08;
    };
    unsigned long long GetCount() const { return Size; }
    DisplayObjectBase* GetDisplayObject(unsigned long long index) const { return Data[index].GetDisplayObject(); }
    DisplayEntry* Data;           // 00
    unsigned long long Size;      // 08
};
class InteractiveObject : public DisplayObjectBase {
public:
    virtual void SetStateChangeFlags(unsigned char flags) {
        Flags &= ~0xF0000u;
        Flags |= (flags & 0xFu) << 16;
    }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t Flags;   // b8
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
};
class DisplayObjContainer : public InteractiveObject {
public:
    virtual void SetStateChangeFlags(unsigned char flags);
    DisplayList mDisplayList;   // d8
};
}}

using namespace Scaleform::GFx;

// src: PC_PDB_2019 0x14220aaa0
void DisplayObjContainer::SetStateChangeFlags(unsigned char flags) {
    InteractiveObject::SetStateChangeFlags(flags);
    unsigned long long n = mDisplayList.GetCount();
    for (unsigned long long i = 0; i < n; ++i)
        mDisplayList.GetDisplayObject(i)->SetStateChangeFlags(flags);
}
}   // namespace f4m_14220aaa0

// @f4 0x14220ab20
namespace f4m_14220ab20 {
void FUN_1421ec7f0(void* self);

class Item_14220ab20
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
};

struct ItemArray_14220ab20
{
    uint8_t unk000[0xd8];
    Item_14220ab20** items;
    uint64_t count;
};

void FUN_14220ab20(ItemArray_14220ab20* self)
{
    FUN_1421ec7f0(self);

    uint64_t count = self->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            Item_14220ab20* item = *(Item_14220ab20**)((uint8_t*)self->items + offset);
            if (item != 0)
                item->unk60();
            offset += 0x10;
            --count;
        } while (count != 0);
    }
}
}   // namespace f4m_14220ab20

// @f4 0x14220ac20
namespace f4m_14220ac20 {
struct Object;

struct Object
{
    uint8_t pad0[0x1f40];
    void* m1f40; // +0x1f40
    void* m1f48; // +0x1f48
    uint8_t pad1f50[0x8];
    int m1f58; // +0x1f58
};


Object* FUN_14220ac20(Object* apArg1)
{
    apArg1->m1f40 = 0;
    apArg1->m1f48 = 0;
    apArg1->m1f58 = 0;
    return apArg1;
}
}   // namespace f4m_14220ac20

// @f4 0x14220ac40
namespace f4m_14220ac40 {
struct Object_14220ac40
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    uint32_t unk40;             
    uint32_t unk44;             
    uint32_t unk48;             
    uint8_t unk4c;              
};

Object_14220ac40* FUN_14220ac40(Object_14220ac40* object)
{
    memset(object, 0, 0x30);
    object->unk4c &= 0xe0;
    object->unk44 = 0;
    object->unk48 = 0;
    object->unk30 = 0;
    object->unk38 = 0;
    object->unk40 = 0xffffffff;
    return object;
}
}   // namespace f4m_14220ac40

// @f4 0x14220ac80
namespace f4m_14220ac80 {
namespace Scaleform {

namespace GFx { class InteractiveObject; }

template <class C> class WeakPtr
{
public:
    void* pProxy;
};

// Stands in for ArrayBase<ArrayData<WeakPtr<GFx::InteractiveObject>, AllocatorLH<..., 2>, ArrayDefaultPolicy> >.
class InteractiveObjectWeakArray
{
public:
    WeakPtr<GFx::InteractiveObject>& FUN_14220ac80(unsigned __int64 index);

    WeakPtr<GFx::InteractiveObject>* Data;
    unsigned __int64                 Size;
    unsigned __int64                 Policy;
};

// src: PC_PDB_2019 0x14220ac80
// ArrayBase::operator[]: returns the element at index (no bounds check in release).
WeakPtr<GFx::InteractiveObject>& InteractiveObjectWeakArray::FUN_14220ac80(unsigned __int64 index)
{
    return Data[index];
}

}
}   // namespace f4m_14220ac80

// @f4 0x14220ac90
namespace f4m_14220ac90 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { class InputEventsQueue; } }

void FUN_14220ac90(Scaleform::GFx::InputEventsQueue* object, int type, double first, double second, double third, double fourth);

namespace Scaleform { namespace GFx {

class InputEventsQueueEntry
{
public:
    uint32_t unknown000;
    uint8_t unknown004[4];
    int unknown008;
    double unknown010;
    double unknown018;
    double unknown020;
    double unknown028;
};

class InputEventsQueue
{
    friend void f4m_14220ac90::FUN_14220ac90(InputEventsQueue* object, int type, double first, double second, double third, double fourth);
protected:
    InputEventsQueueEntry* AddEmptyQueueEntry();
};

} }

void FUN_14220ac90(Scaleform::GFx::InputEventsQueue* object, int type, double first, double second, double third, double fourth)
{
    Scaleform::GFx::InputEventsQueueEntry* entry = object->AddEmptyQueueEntry();
    entry->unknown000 = 5;
    entry->unknown008 = type;
    entry->unknown010 = first;
    entry->unknown018 = second;
    entry->unknown020 = third;
    entry->unknown028 = fourth;
}
}   // namespace f4m_14220ac90

// @f4 0x14220acf0
namespace f4m_14220acf0 {
struct RingBuffer_14220acf0
{
    uint8_t unk00[0x1f40];
    uint64_t head;      
    uint64_t tail;      
};

uint8_t* FUN_14220acf0(RingBuffer_14220acf0* buffer)
{
    if (buffer->tail == 0x64)
    {
        ++buffer->head;
        uint64_t next = buffer->head;
        buffer->tail = 0x63;
        if (next == 0x64)
            next = 0;
        buffer->head = next;
    }

    uint64_t tail = buffer->tail;
    uint64_t index = buffer->head + tail;
    if (index >= 0x64)
        index -= 0x64;

    buffer->tail = tail + 1;

    return (uint8_t*)buffer + index * 0x50;
}
}   // namespace f4m_14220acf0

// @f4 0x14220ad60
namespace f4m_14220ad60 {
struct EventData_14220ad60
{
    uint32_t type;      
    uint32_t unk04;
    uint32_t value;     
    float    x;         
    float    y;         
    uint8_t  flag;      
};

EventData_14220ad60* FUN_14220acf0(void* self);

void FUN_14220ad60(void* self, uint32_t value, float x, float y, uint8_t flag)
{
    EventData_14220ad60* data = FUN_14220acf0(self);
    data->type = 4;
    data->value = value;
    data->flag = flag;
    data->x = x;
    data->y = y;
}
}   // namespace f4m_14220ad60

// @f4 0x14220adb0
namespace f4m_14220adb0 {
struct RingBuffer_14220acf0;

struct Node_14220adb0 {
    int type;              
    int unk04;             
    int value;             
    int unk0c;             
    double a;              
    double b;              
    double c;              
    double d;              
    double e;              
    double f;              
    double g;              
    double h;              
};
uint8_t* FUN_14220acf0(RingBuffer_14220acf0*);

Node_14220adb0* FUN_14220adb0(void* context, int value, double a, double b,
                              double c, double d, double e, double f, double g, double h)
{
    Node_14220adb0* node = reinterpret_cast<Node_14220adb0*>(FUN_14220acf0(reinterpret_cast<RingBuffer_14220acf0*>(context)));
    node->type = 6;
    node->value = value;
    node->a = a;
    node->b = b;
    node->c = c;
    node->d = d;
    node->e = e;
    node->f = f;
    node->g = g;
    node->h = h;
    return node;
}
}   // namespace f4m_14220adb0

// @f4 0x14220ae40
namespace f4m_14220ae40 {
struct KeyModifiers_14220ae40
{
    unsigned char States;
};

struct InputEventsQueueEntry_14220ae40
{
    unsigned long EventType;
    unsigned long m_4;
    unsigned long WcharCode;
    unsigned long Code;
    unsigned char Ascii;
    unsigned char SpecialKeysState;
    unsigned char KeyboardIndex;
    unsigned char IsKeyDown;
};

struct InputEventsQueue_14220ae40
{
    char Queue[0x1F40];
    unsigned __int64 StartPos;
    unsigned __int64 UsedEntries;
    char LastMousePos[0x20];
    unsigned long LastMousePosMask;

    void FUN_14220ae40(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown, KeyModifiers_14220ae40 specialKeysState, unsigned char keyboardIndex);
};

extern InputEventsQueueEntry_14220ae40* FUN_14220acf0(InputEventsQueue_14220ae40* queue);

// src: PC_PDB_2019 0x14220ae40
void InputEventsQueue_14220ae40::FUN_14220ae40(unsigned long code, unsigned char ascii, unsigned long wcharCode, bool isKeyDown, KeyModifiers_14220ae40 specialKeysState, unsigned char keyboardIndex)
{
    InputEventsQueueEntry_14220ae40* entry = FUN_14220acf0(this);
    entry->EventType = 1;
    (&entry->Code)[0] = code;
    entry->Ascii = ascii;
    entry->WcharCode = wcharCode;
    entry->SpecialKeysState = specialKeysState.States;
    entry->KeyboardIndex = keyboardIndex;
    entry->IsKeyDown = isKeyDown;
}
}   // namespace f4m_14220ae40

// @f4 0x14220aea0
namespace f4m_14220aea0 {
struct RingBuffer_14220acf0;

struct Object_14220aea0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
};

struct Owner_14220aea0 {
    uint8_t unk00[0x1f58];
    uint32_t mask;
};

extern float DAT_142c9bdc0;
uint8_t* FUN_14220acf0(RingBuffer_14220acf0*);

Object_14220aea0* FUN_14220aea0(Owner_14220aea0* owner, int index, float* pos, int arg3, uint8_t arg4)
{
    float x = pos[0];
    if (x != DAT_142c9bdc0)
        owner->mask &= ~(1 << index);

    Object_14220aea0* entry = reinterpret_cast<Object_14220aea0*>(FUN_14220acf0(reinterpret_cast<RingBuffer_14220acf0*>(owner)));
    entry->unk00 = 0;
    entry->unk14 = (uint8_t)index;
    entry->unk08 = *(uint32_t*)pos;
    entry->unk0c = *(uint32_t*)((uint8_t*)pos + 4);
    entry->unk10 = (uint16_t)arg3;
    entry->unk13 = arg4;
    return entry;
}
}   // namespace f4m_14220aea0

// @f4 0x14220af20
namespace f4m_14220af20 {
struct Slot_14220af20
{
    uint32_t x;   
    uint32_t y;   
};

struct Container_14220af20
{
    uint8_t unk00[0x1f50];        
    Slot_14220af20 slots[1];      
    uint32_t mask;                
};

void FUN_14220af20(Container_14220af20* container, uint32_t index, const Slot_14220af20* value)
{
    if (index < 1)
    {
        container->mask |= 1u << index;
        container->slots[index].x = value->x;
        container->slots[index].y = value->y;
    }
}
}   // namespace f4m_14220af20

// @f4 0x14220af60
namespace f4m_14220af60 {
struct RingBuffer_14220acf0;

extern float DAT_142c9bdc0;

struct Object_14220af60 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint16_t unk10;
    uint8_t  unk12;
    uint8_t  unk13;
    uint8_t  unk14;
};

struct Owner_14220af60 {
    uint8_t unk00[0x1f58];
    uint32_t mask;
};
uint8_t* FUN_14220acf0(RingBuffer_14220acf0*);

Object_14220af60* FUN_14220af60(Owner_14220af60* owner, int index, const float* value, int flags)
{
    float v = value[0];
    if (v != DAT_142c9bdc0)
        owner->mask &= ~(1u << index);

    Object_14220af60* entry = reinterpret_cast<Object_14220af60*>(FUN_14220acf0(reinterpret_cast<RingBuffer_14220acf0*>(owner)));
    entry->unk00 = 0;
    entry->unk14 = (uint8_t)index;
    entry->unk08 = *(const uint32_t*)value;
    entry->unk0c = *(const uint32_t*)((const uint8_t*)value + 4);
    entry->unk12 = (uint8_t)flags;
    entry->unk10 = 0;
    entry->unk13 = 0x20;
    return entry;
}
}   // namespace f4m_14220af60

// @f4 0x14220afe0
namespace f4m_14220afe0 {
namespace Scaleform
{
	class String;

	namespace GFx
	{
		class InputEventsQueueEntry
		{
		public:
			uint32_t type;
			uint32_t pad04;
			String* code;
			String* level;
			String* extensionId;
			String* contextId;
		};

		class InputEventsQueue
		{
		public:
			void AddStatusEvent(String* code, String* level, String* extensionId, String* contextId);
		};

		extern InputEventsQueueEntry* FUN_14220acf0(InputEventsQueue* queue);

		// src: PC_PDB_2019 0x14220afe0
		void InputEventsQueue::AddStatusEvent(String* code, String* level, String* extensionId, String* contextId)
		{
			InputEventsQueueEntry* entry = FUN_14220acf0(this);
			entry->type = 7;
			(&entry->code)[0] = code;
			entry->level = level;
			entry->extensionId = extensionId;
			entry->contextId = contextId;
		}
	}
}
}   // namespace f4m_14220afe0
