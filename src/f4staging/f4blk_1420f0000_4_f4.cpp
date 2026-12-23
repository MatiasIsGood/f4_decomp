// src/f4staging/f4blk_1420f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1420f4eb0
namespace f4m_1420f4eb0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// Note: __forceinline is the library's own SF_INLINE (Kernel/SF_Types.h:388) on Swap (Kernel/SF_Alg.h:28).
// src: PC_PDB_2019 0x1420f4eb0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
struct AtomicOpsRawBase
{
};
template<class T>
class AtomicValueBase
{
};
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
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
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
public:
    inline void    AddRef() const { RefCount++; }
     void    Release() const;
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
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
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    template<class R>
    inline Ptr(Ptr<R> &src)
    {
        if (src) src->AddRef();
        pObject = src;
    }
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline const Ptr<C>& operator = (const Ptr<C> &src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Alg {
template <typename T> __forceinline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
template <typename T>   inline const T Abs(const T v);
template<class Array, class Less>
void QuickSortSliced(Array& arr, UPInt start, UPInt end, Less less)
{
    enum
    {
        Threshold = 9
    };
    if(end - start <  2) return;
    SPInt  stack[80];
    SPInt* top   = stack;
    SPInt  base  = (SPInt)start;
    SPInt  limit = (SPInt)end;
    for(;;)
    {
        SPInt len = limit - base;
        SPInt i, j, pivot;
        if(len > Threshold)
        {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);
            i = base + 1;
            j = limit - 1;
            if(less(arr[j],    arr[i])) Swap(arr[j],    arr[i]);
            if(less(arr[base], arr[i])) Swap(arr[base], arr[i]);
            if(less(arr[j], arr[base])) Swap(arr[j], arr[base]);
            for(;;)
            {
                do i++; while( less(arr[i], arr[base]) );
                do j--; while( less(arr[base], arr[j]) );
                if( i > j )
                {
                    break;
                }
                Swap(arr[i], arr[j]);
            }
            Swap(arr[base], arr[j]);
            if(j - base > limit - i)
            {
                top[0] = base;
                top[1] = j;
                base   = i;
            }
            else
            {
                top[0] = i;
                top[1] = limit;
                limit  = j;
            }
            top += 2;
        }
        else
        {
            j = base;
            i = j + 1;
            for(; i < limit; j = i, i++)
            {
                for(; less(arr[j + 1], arr[j]); j--)
                {
                    Swap(arr[j + 1], arr[j]);
                    if(j == base)
                    {
                        break;
                    }
                }
            }
            if(top > stack)
            {
                top  -= 2;
                base  = top[0];
                limit = top[1];
            }
            else
            {
                break;
            }
        }
    }
}
template<class Array, class Less>
void QuickSort(Array& arr, Less less)
{
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH_POD : AllocatorBaseGH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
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
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    UPInt   GetSize()       const       ;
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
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
    inline Point<T> Center() const     ;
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
 public:
    Rect<T>            EncloseTransform(const Rect<T>& r) const;
};
typedef Matrix2x4<float> Matrix2F;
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
}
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
template <typename T>
class Matrix4x4Data
{
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
}}
namespace Scaleform {
namespace GFx {
using Render::RectF;
using Render::PointF;
using Render::Matrix2F;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
};
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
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
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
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
}}
namespace Scaleform {
namespace GFx {
class Value : public ListNode<Value>
{
    friend class MovieImpl;
};
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjContainer;
}}
namespace Scaleform {
namespace GFx {
class AvmDisplayObjBase
{
};
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
public:
    Matrix                  GetLevelMatrix() const              ;
public:
    bool                        IsDisplayObjContainer() const;
    DisplayObjContainer*        CharToDisplayObjContainer_Unsafe();
};
class DisplayObject : public DisplayObjectBase
{
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
public:
    struct FillTabableParams
    {
        ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem>* Array;
        bool    TabIndexed;
        bool    InclFocusEnabled;
    };
    virtual RectF           GetFocusRect() const;
};
}}
namespace Scaleform { namespace GFx {
class DisplayObjContainer : public InteractiveObject
{
public:
    void                FillTabableArray(InteractiveObject::FillTabableParams* params);
};
}}
namespace Scaleform { namespace GFx {
class Sprite : public DisplayObjContainer
{
};
}}
namespace Scaleform {
namespace GFx {
class TabIndexSortFunctor
{
public:
    inline bool operator()(const InteractiveObject* a, const InteractiveObject* b) const;
};
class AutoTabSortFunctor
{
    enum
    {
        Epsilon = 20
    };
public:
    inline bool operator()(const InteractiveObject* a, const InteractiveObject* b) const
    {
        DisplayObjectBase::Matrix ma = a->GetLevelMatrix();
        DisplayObjectBase::Matrix mb = b->GetLevelMatrix();
        RectF aRect  = ma.EncloseTransform(a->GetFocusRect());
        RectF bRect  = mb.EncloseTransform(b->GetFocusRect());
        PointF centerA = aRect.Center();
        PointF centerB = bRect.Center();
        if (Alg::Abs(aRect.y1 - bRect.y1) <= Epsilon ||
            Alg::Abs(aRect.y2 - bRect.y2) <= Epsilon ||
            Alg::Abs(centerA.y - centerB.y) <= Epsilon)
        {
            return centerA.x < centerB.x;
        }
        return centerA.y < centerB.y;
    }
};
struct FocusGroupDescr
{
    ArrayDH<Ptr<InteractiveObject>, StatMV_Other_Mem> TabableArray;
    enum
    {
        TabableArray_Initialized        = 0x1,
        TabableArray_WithFocusEnabled   = 0x2
    };
    UInt8                               TabableArrayStatus;
    void                ResetTabableArray();
    Sprite* GetModalClip(MovieImpl* proot);
};
struct ProcessFocusKeyInfo : public NewOverrideBase<StatMV_Other_Mem>
{
    FocusGroupDescr*        pFocusGroup;
    bool                    InclFocusEnabled;
};
class MovieImpl : public Movie
{
public:
    struct LevelInfo
    {
        Ptr<InteractiveObject>  pSprite;
    };
protected:
    void                FillTabableArray(const ProcessFocusKeyInfo* pfocusInfo);
public:
    ArrayLH<LevelInfo, StatMV_Other_Mem>  MovieLevels;
};
}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx {
}}
template void Scaleform::Alg::QuickSortSliced<
    Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::GFx::StatMV_Other_Mem>,
    Scaleform::GFx::AutoTabSortFunctor
>(Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::InteractiveObject>, Scaleform::GFx::StatMV_Other_Mem>& arr,
  Scaleform::UPInt start, Scaleform::UPInt end, Scaleform::GFx::AutoTabSortFunctor less);

}   // namespace f4m_1420f4eb0
