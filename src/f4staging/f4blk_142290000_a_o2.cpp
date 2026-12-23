// src/f4staging/f4blk_142290000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14229a310
namespace f4m_14229a310 {
struct Outer_142297c60;

struct SubObject_14229a310
{
    uint8_t unk00[0xA0];
    uint16_t flags;              
};

struct Inner_14229a310
{
    uint8_t unk00[0xD8];
    SubObject_14229a310 *sub;    
};

struct Object_14229a310
{
    uint8_t unk00[0xE0];
    Inner_14229a310 *inner;      
};

void FUN_1423edfb0(SubObject_14229a310 *sub);
void* FUN_1421e6400(Outer_142297c60*);
void* FUN_1423f2a90(void*);

void FUN_14229a310(Object_14229a310 *object, char flag)
{
    SubObject_14229a310 *sub = object->inner->sub;
    if (sub)
    {
        if (flag)
            sub->flags |= 0x100;
        else
            FUN_1423edfb0(sub);

        FUN_1423f2a90(FUN_1421e6400((Outer_142297c60*)object));
    }
}
}   // namespace f4m_14229a310

// @f4 0x14229a410
namespace f4m_14229a410 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14229a410
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
typedef unsigned __int64    UInt64;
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
namespace Scaleform { namespace Alg {
template <typename T> inline int     IRound(const T a)
    { return (a > 0.0) ? (int)(a + 0.5) : (int)(a - 0.5); }
}}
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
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
    inline C* operator -> ()  const        { return pObject; }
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
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
};
}
namespace Scaleform { namespace GFx {
class InteractiveObject;
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline explicit Point(T value)     { SetPoint(value); }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T val)                { x=y=val; }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline void SetPoint(const Point<T> &pt)   { SetPoint(pt.x, pt.y); }
    inline const Point<T>& operator = (const Point<T> &pt) { SetPoint(pt); return *this; }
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
    inline Point<T> TopLeft() const       { return Point<T>(x1, y1); }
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
    inline Matrix2x4(const Matrix2x4 &m);
    inline void        SetMatrix(const Matrix2x4 &m);
     void     SetIdentity();
     void     SetInverse(const Matrix2x4& m);
    inline Matrix2x4&      Invert();
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
     void     TransformByInverse(Point<T>* result, const Point<T>& p) const;
    inline Point<T>    TransformByInverse(const Point<T>& p) const;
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
inline Matrix2x4<T>&      Matrix2x4<T>::Invert()
{
    SetInverse( Matrix2x4<T>(*this) );
    return *this;
}
template<typename T>
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
}
template<typename T>
inline Point<T> Matrix2x4<T>::TransformByInverse(const Point<T>& p) const
{
    Point<T> pt;
    TransformByInverse(&pt, p);
    return pt;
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
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
}
template<typename T>
void    Matrix2x4<T>::TransformByInverse(Point<T>* result, const Point<T>& p) const
{
    Matrix2x4<T>(*this).Invert().Transform(result, p);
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
template <typename T> T TwipsToPixels(T x) ;
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
}}
namespace Scaleform {
namespace GFx {
using Render::Matrix2F;
using Render::TwipsToPixels;
using Render::PixelsToTwips;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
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
class EntryData;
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
}}
namespace Scaleform { namespace Render {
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
};
}}
namespace Scaleform {
namespace GFx {
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, StatMV_Other_Mem>
{
};
}}
namespace Scaleform { namespace GFx {
namespace NumberUtil {
    inline bool __stdcall IsNaN(Double v)
    {
        typedef char assertion_failed___FILE___80[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return ((u.I & 0x7FF0000000000000) == 0x7FF0000000000000 && (u.I & 0xFFFFFFFFFFFFF));
    }
    inline bool __stdcall IsPOSITIVE_INFINITY(Double v)
    {
        typedef char assertion_failed___FILE___91[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0x7FF0000000000000);
    }
    inline bool __stdcall IsNEGATIVE_INFINITY(Double v)
    {
        typedef char assertion_failed___FILE___102[2*!!(sizeof(double) == sizeof(UInt64))-1] ;;
        union
        {
            UInt64  I;
            double  D;
        } u;
        u.D = v;
        return (u.I == 0xFFF0000000000000);
    }
}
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
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        int     X, Y;
    };
    struct IndirectTransformDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
    struct PerspectiveDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
    };
protected:
    virtual Ptr<Render::TreeNode>   CreateRenderNode(Render::Context& context) const =0;
public:
    virtual const Matrix&   GetMatrix() const;
    virtual void            SetX(Double x);
public:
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
    UInt8                   AvmObjOffset;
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
};
}}
namespace Scaleform { namespace GFx {
class InteractiveObject : public DisplayObject
{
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
    void                    (__cdecl *pDisplayCallback)(void*);
    void*                   DisplayCallbackUserPtr;
};
}}
namespace Scaleform {
namespace GFx {
struct TextFieldDef : public CharacterDef
{
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    const RectF& GetViewRect();
};
}}}
namespace Scaleform {
namespace GFx {
namespace Text {
using namespace Render::Text;
}}}
namespace Scaleform {
namespace GFx {
class TextField : public InteractiveObject
{
protected:
    Ptr<TextFieldDef>   pDef;
    Ptr<Text::DocView>  pDocument;
public:
    virtual void            SetX(Double x);
};
}}
namespace Scaleform {
namespace GFx {
void TextField::SetX(Double x)
{
    if (NumberUtil::IsNaN(x))
        return;
    if (NumberUtil::IsNEGATIVE_INFINITY(x) || NumberUtil::IsPOSITIVE_INFINITY(x))
        x = 0;
    Matrix m    = GetMatrix();
    Double newX = PixelsToTwips(x);
    Render::PointF     p((float)newX);
    p           = m.TransformByInverse(p);
    Render::PointF r   = pDocument->GetViewRect().TopLeft();
    p.x         -= r.x;
    p           = m.Transform(p);
    DisplayObjectBase::SetX(TwipsToPixels(p.x));
    if (pGeomData)
        pGeomData->X = Alg::IRound(newX);
}
}}
}   // namespace f4m_14229a410

// @f4 0x14229a660
namespace f4m_14229a660 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct TextField;

struct TextField
{
    void SetXScale(float xscale);
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};

void* FUN_1421e6400(TextField*);
void FUN_1421eafa0(TextField*, float);
void* FUN_1423f2a90(void*);

// src: PC_PDB_2019 0x14229a660
void TextField::SetXScale(float xscale)
{
    this->mfc |= 0x2000;
    void* result = FUN_1421e6400(this);
    FUN_1423f2a90(result);
    FUN_1421eafa0(this, xscale);
}
}   // namespace f4m_14229a660

// @f4 0x14229a6a0
namespace f4m_14229a6a0 {
namespace Scaleform {
namespace Render {
template <class T> struct Point {
  T x, y;
  Point(T x_, T y_) : x(x_), y(y_) {}
};
template <class T> class __declspec(align(16)) Matrix2x4 {
public:
  T M[2][4];
  Matrix2x4(const Matrix2x4 &other) {
    M[0][0] = other.M[0][0];
    M[0][1] = other.M[0][1];
    M[0][2] = other.M[0][2];
    M[0][3] = other.M[0][3];
    M[1][0] = other.M[1][0];
    M[1][1] = other.M[1][1];
    M[1][2] = other.M[1][2];
    M[1][3] = other.M[1][3];
  }
  void SetInverse(const Matrix2x4 &other);
  Point<T> Transform(const Point<T> &p) const {
    Point<T> out(0,0);
    out.y = M[1][0]*p.x + M[1][1]*p.y + M[1][3];
    out.x = M[0][0]*p.x + M[0][1]*p.y + M[0][3];
    return out;
  }
  Matrix2x4 GetInverse() const {
    Matrix2x4 inv(*this);
    Matrix2x4 src(inv);
    inv.SetInverse(src);
    return inv;
  }
  Point<T> TransformByInverse(const Point<T> &p) const {
    Matrix2x4 inv = GetInverse();
    return inv.Transform(p);
  }
};
}

namespace Render { template<class T> class Rect { public: T x1,y1,x2,y2; }; namespace Text {
class DocView { public: const Rect<float>& GetViewRect(); };
} }
namespace GFx {
class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void Release();
    virtual const Render::Matrix2x4<float>& GetMatrix() const;
    char displayState[72];
    struct GeomDataType { int X,Y; } *pGeomData;
    virtual void SetY(double);
};
class TextField : public DisplayObjectBase {
    char interactiveState[136];
    Render::Text::DocView* pDocument;
public:
    void SetY(double y);
};
union NumberBits { double number; unsigned __int64 bits; };
inline bool IsNaN(double n) {
    NumberBits value; value.number=n;
    return (value.bits & 0x7ff0000000000000ULL)==0x7ff0000000000000ULL && (value.bits & 0xfffffffffffffULL)!=0;
}
inline bool IsNegativeInfinity(double n) {
    NumberBits value; value.number=n; return value.bits==0xfff0000000000000ULL;
}
inline bool IsPositiveInfinity(double n) {
    NumberBits value; value.number=n; return value.bits==0x7ff0000000000000ULL;
}
// src: PC_PDB_2019 0x14229a6a0
void TextField::SetY(double y) {
    if (IsNaN(y)) return;
    if (IsNegativeInfinity(y) || IsPositiveInfinity(y)) y = 0.0;
    y *= 20.0;
    const Render::Matrix2x4<float> matrix(GetMatrix());
    Render::Point<float> pos(0,float(y));
    Render::Point<float> pt=matrix.TransformByInverse(pos);
    pt.y -= pDocument->GetViewRect().y1;
    DisplayObjectBase::SetY(matrix.Transform(pt).y * 0.05f);
    if (pGeomData)
        pGeomData->Y = int(y > 0 ? y + 0.5 : y - 0.5);
}
}}
}   // namespace f4m_14229a6a0

// @f4 0x14229a8f0
namespace f4m_14229a8f0 {
struct Object;

struct Object
{
    uint8_t pad0[0xfc];
    int mfc; // +0xfc
};

void* FUN_1421e6400(Object*);
void FUN_1421eb500(Object*, float);
void* FUN_1423f2a90(void*);

void FUN_14229a8f0(Object* apArg1, float apArg2)
{
    apArg1->mfc |= 0x2000;
    void* result = FUN_1421e6400(apArg1);
    FUN_1423f2a90(result);
    FUN_1421eb500(apArg1, apArg2);
}
}   // namespace f4m_14229a8f0

// @f4 0x14229a980
namespace f4m_14229a980 {
namespace Scaleform {
namespace Render {
template <class T> class Point
{
public:
    Point(T x, T y) { SetPoint(x, y); }
    Point() {}
    Point(const Point& point) { SetPoint(point); }
    const Point& operator=(const Point& point)
    {
        SetPoint(point);
        return *this;
    }
    void SetPoint(T newX, T newY)
    {
        x = newX;
        y = newY;
    }
    void SetPoint(const Point& point) { SetPoint(point.x, point.y); }
    T x, y;
};

template <class T> class Rect
{
public:
    Point<T> TopLeft() const { return Point<T>(x1, y1); }
    T x1, y1, x2, y2;
};

template <class T> class Matrix2x4
{
public:
    void TransformByInverse(Point<T>* result, const Point<T>& point) const;
    Point<T> TransformByInverse(const Point<T>& point) const
    {
        Point<T> transformed;
        TransformByInverse(&transformed, point);
        return transformed;
    }
    Point<T> Transform(const Point<T>& point) const
    {
        Point<T> transformed;
        Transform(&transformed, point);
        return transformed;
    }
    void Transform(Point<T>* result, const Point<T>& point) const
    {
        result->x = M[0][0] * point.x + M[0][1] * point.y + M[0][3];
        result->y = M[1][0] * point.x + M[1][1] * point.y + M[1][3];
    }
private:
    T M[2][4];
};

namespace Text {
class DocView
{
public:
    const Rect<float>& GetViewRect();
};
}
}

namespace GFx {
class Value
{
public:
    class DisplayInfo
    {
    public:
        enum Flag { V_x = 1, V_y = 2 };
        bool IsFlagSet(Flag flag) const { return (Flags & flag) != 0; }
        double GetX() const { return X; }
        double GetY() const { return Y; }

    private:
        double X, Y;
        unsigned char otherProperties[0xc4];
        unsigned short Flags;
    };
};

class DisplayObjectBase
{
public:
    virtual ~DisplayObjectBase();
    virtual void SetMatrix(const Render::Matrix2x4<float>&);
    virtual const Render::Matrix2x4<float>& GetMatrix() const;

protected:
    struct GeomDataType
    {
        int X, Y;
    };

    unsigned char objectState[0x48];
    GeomDataType* pGeomData;
};

class TextField : public DisplayObjectBase
{
public:
    Render::Point<float> TransformToTextRectSpace(const Value::DisplayInfo& info) const;

private:
    unsigned char textState[0x88];
    Render::Text::DocView* pDocument;
};

// src: PC_PDB_2019 0x14229a980
Render::Point<float> TextField::TransformToTextRectSpace(const Value::DisplayInfo& info) const
{
    const Render::Matrix2x4<float>& matrix = GetMatrix();
    Render::Point<float> point(
        info.IsFlagSet(Value::DisplayInfo::V_x) ? static_cast<float>(info.GetX() * 20.0) : static_cast<float>(pGeomData->X),
        info.IsFlagSet(Value::DisplayInfo::V_y) ? static_cast<float>(info.GetY() * 20.0) : static_cast<float>(pGeomData->Y));
    point = matrix.TransformByInverse(point);
    const Render::Point<float> origin = pDocument->GetViewRect().TopLeft();
    point.x -= origin.x;
    point.y -= origin.y;
    point = matrix.Transform(point);
    point.x = point.x * 0.05f;
    point.y = point.y * 0.05f;
    return point;
}
}
}
}   // namespace f4m_14229a980

// @f4 0x14229ab40
namespace f4m_14229ab40 {
namespace Scaleform {
namespace Render {
template <class T> class Rect {
public:
    T x1, y1, x2, y2;
};
class Matrix2F {
public:
    float m[2][4];
};
namespace Text {
class DocView {
public:
    Rect<float> const& GetViewRect();
};
}
}
namespace GFx {
class DisplayObjectBase {
public:
    struct GeomDataType {
        int X;
        int Y;
        double XScale;
        double YScale;
        double Rotation;
        Render::Matrix2F OrigMatrix;
        double Z;
        double XRotation;
        double YRotation;
        double ZScale;
    };
    virtual ~DisplayObjectBase();
    virtual void SetMatrix(Render::Matrix2F const&);
    virtual Render::Matrix2F const& GetMatrix() const;
    GeomDataType& GetGeomData(GeomDataType&) const;
    void SetGeomData(GeomDataType const&);
};
class TextField : public DisplayObjectBase {
public:
    GeomDataType& UpdateAndGetGeomData(GeomDataType*, bool);
private:
    char displayData[0xd8];
    Render::Text::DocView* pDocument;
    char textState[0x14];
    unsigned int Flags;
};

// src: PC_PDB_2019 0x14229ab40
DisplayObjectBase::GeomDataType& TextField::UpdateAndGetGeomData(GeomDataType* output, bool forceUpdate)
{
    GetGeomData(*output);
    if (forceUpdate || (Flags & 0x2000)) {
        Render::Rect<float> const& view = pDocument->GetViewRect();
        float x = view.x1;
        float y = view.y1;
        Render::Matrix2F const& matrix = GetMatrix();
        double transformedX = double(matrix.m[0][0]) * x;
        double transformedY = double(matrix.m[1][0]) * x;
        transformedX += double(matrix.m[0][1]) * y;
        transformedY += double(matrix.m[1][1]) * y;
        transformedX += matrix.m[0][3];
        transformedY += matrix.m[1][3];
        output->X = static_cast<int>(transformedX > 0.0 ? transformedX + 0.5 : transformedX - 0.5);
        output->Y = static_cast<int>(transformedY > 0.0 ? transformedY + 0.5 : transformedY - 0.5);
        SetGeomData(*output);
        Flags &= ~0x2000u;
    }
    return *output;
}
}
}
}   // namespace f4m_14229ab40
