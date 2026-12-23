// src/f4staging/f4blk_1421e0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1421eb240
namespace f4m_1421eb240 {
// src: PC_PDB_2019 0x1421eb240 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, called virtual slots, helper names)
namespace Scaleform
{
    namespace Render
    {
        template <class T> class Matrix2x4Data;
        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member)
        template <>
        class Matrix2x4Data<float>
        {
        public:
            __declspec(align(16)) float M[2][4];
        };

        // src: PDB 1.10.155 (base, copy constructor, SetMatrix, Ty, IsValid)
        template <>
        class Matrix2x4<float> : public Matrix2x4Data<float>
        {
        public:
            Matrix2x4(const Matrix2x4& m) { SetMatrix(m); }

            void SetMatrix(const Matrix2x4& m)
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

            float& Ty() { return M[1][3]; }

            bool IsValid() const
            {
                return M[0][0] >= -FLT_MAX && M[0][0] <= FLT_MAX && M[0][1] >= -FLT_MAX && M[0][1] <= FLT_MAX &&
                       M[0][2] >= -FLT_MAX && M[0][2] <= FLT_MAX && M[0][3] >= -FLT_MAX && M[0][3] <= FLT_MAX &&
                       M[1][0] >= -FLT_MAX && M[1][0] <= FLT_MAX && M[1][1] >= -FLT_MAX && M[1][1] <= FLT_MAX &&
                       M[1][2] >= -FLT_MAX && M[1][2] <= FLT_MAX && M[1][3] >= -FLT_MAX && M[1][3] <= FLT_MAX;
            }
        };

        // src: PDB 1.10.155 (function name)
        template <class T>
        inline T PixelsToTwips(T x)
        {
            return x * 20;
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (function names)
        namespace NumberUtil
        {
            inline bool IsNaN(double v)
            {
                union
                {
                    double d;
                    unsigned __int64 bits;
                } u;
                u.d = v;
                return (u.bits & 0x7FF0000000000000ull) == 0x7FF0000000000000ull &&
                       (u.bits & 0x000FFFFFFFFFFFFFull) != 0;
            }

            inline bool IsNEGATIVE_INFINITY(double v)
            {
                union
                {
                    double d;
                    unsigned __int64 bits;
                } u;
                u.d = v;
                return u.bits == 0xFFF0000000000000ull;
            }

            inline bool IsPOSITIVE_INFINITY(double v)
            {
                union
                {
                    double d;
                    unsigned __int64 bits;
                } u;
                u.d = v;
                return u.bits == 0x7FF0000000000000ull;
            }
        }

        // src: PDB 1.10.155 (members, called slots, SetY)
        class DisplayObjectBase
        {
        public:
            struct GeomDataType
            {
                int X;
                int Y;
            };

            virtual ~DisplayObjectBase();
            virtual void unknownVirtual008();
            virtual const Render::Matrix2x4<float>& GetMatrix() const;
            virtual void SetMatrix(const Render::Matrix2x4<float>& m);
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void SetY(double y);
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual void unknown0e0();
            virtual void unknown0e8();
            virtual void unknown0f0();
            virtual void unknown0f8();
            virtual void unknown100();
            virtual void unknown108();
            virtual void unknown110();
            virtual void unknown118();
            virtual void unknown120();
            virtual void unknown128();
            virtual void unknown130();
            virtual void unknown138();
            virtual void unknown140();
            virtual void unknown148();
            virtual void unknown150();
            virtual void unknown158();
            virtual void unknown160();
            virtual void unknown168();
            virtual void unknown170();
            virtual void unknown178();
            virtual void unknown180();
            virtual void unknown188();
            virtual void unknown190();
            virtual void unknown198();
            virtual void unknown1a0();
            virtual void SetAcceptAnimMoves(bool accept);

            uint8_t unknown008[0x48];
            GeomDataType* pGeomData;
        };

        void DisplayObjectBase::SetY(double y)
        {
            if (NumberUtil::IsNaN(y))
            {
                return;
            }
            if (NumberUtil::IsNEGATIVE_INFINITY(y) || NumberUtil::IsPOSITIVE_INFINITY(y))
            {
                y = 0;
            }
            SetAcceptAnimMoves(0);

            Render::Matrix2x4<float> m = GetMatrix();
            pGeomData->Y = int(floor(Render::PixelsToTwips(y)));
            m.Ty() = (float)pGeomData->Y;
            if (m.IsValid())
            {
                SetMatrix(m);
            }
        }
    }
}
}   // namespace f4m_1421eb240

// @f4 0x1421eb500
namespace f4m_1421eb500 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421eb500
typedef __int64 ptrdiff_t;
extern "C" double sqrt(double x);
extern "C" double atan2(double y, double x);
extern "C" float sinf(float x);
extern "C" float cosf(float x);
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned __int64    UInt64;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
struct AtomicOpsRawBase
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
struct AllocInfo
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
 public:
    inline Matrix2x4(const Matrix2x4 &m);
    T &Sx()     ;
    T &Shx()    ;
    T &Tx()     { return M[0][3]; }
    T &Shy()    ;
    T &Sy()     ;
    T &Ty()     { return M[1][3]; }
    const T &Tx()   const   { return M[0][3]; }
    const T &Ty()   const   { return M[1][3]; }
    inline void        SetMatrix(const Matrix2x4 &m);
     bool        IsValid() const;
     Double  GetXScaleDouble() const;
     Double  GetYScaleDouble() const;
     Double  GetRotationDouble() const;
private:
	static double _atan2(double arg1, double arg2)
	{
		return atan2(arg1, arg2);
	}
	static double _sqrt(double arg)
	{
		return sqrt(arg);
	}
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
Double  Matrix2x4<T>::GetXScaleDouble() const
{
    return _sqrt(Double(M[0][0]) * Double(M[0][0]) + Double(M[1][0]) * Double(M[1][0]));
}
template<typename T>
Double Matrix2x4<T>::GetYScaleDouble() const
{
    return _sqrt(Double(M[1][1]) * Double(M[1][1]) + Double(M[0][1]) * Double(M[0][1]));
}
template<typename T>
Double  Matrix2x4<T>::GetRotationDouble() const
{
    return _atan2(Double(M[1][0]), Double(M[0][0]));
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
namespace Scaleform { namespace GFx {
class InteractiveObject;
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
public:
    virtual ~LogBase () ;
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
struct EntryPage;
class EntryData;
class Entry
{
};
class EntryData
{
};
class EntryRef
{
};
struct EntryPageBase : public ListNode<EntryPageBase>
{
};
enum {
    EntryPageAllocAlign = 0x1000,
    EntryPageAllocSize  = 0x1000 - sizeof(void*),
    PageEntryCount      = (EntryPageAllocSize - sizeof(EntryPageBase)) / sizeof(Entry)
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
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
public:
    typedef Matrix2F                    Matrix;
    typedef Render::BlendMode           BlendType;
    struct GeomDataType : public NewOverrideBase<StatMV_MovieClip_Mem>
    {
        int     X, Y;
        Double  XScale, YScale;
        Double  Rotation;
        Matrix  OrigMatrix;
    };
protected:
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
    bool                    Is3D() const                        ;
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
};
}}
namespace Scaleform { namespace GFx {
void ASCharacter_MatrixScaleAndRotate2x2(Render::Matrix2F& m, float sx, float sy, float radians)
{
    float   cosAngle = cosf(radians);
    float   sinAngle = sinf(radians);
    float   x00 = m.Sx();
    float   x01 = m.Shx();
    float   x10 = m.Shy();
    float   x11 = m.Sy();
    m.Sx() = (x00*cosAngle-x10*sinAngle)*sx;
    m.Shx() = (x01*cosAngle-x11*sinAngle)*sy;
    m.Shy() = (x00*sinAngle+x10*cosAngle)*sx;
    m.Sy() = (x01*sinAngle+x11*cosAngle)*sy;
}
void DisplayObjectBase::SetYScale(Double yscale)
{
    if (NumberUtil::IsNaN(yscale) ||
        NumberUtil::IsNEGATIVE_INFINITY(yscale) || NumberUtil::IsPOSITIVE_INFINITY(yscale))
    {
        return;
    }
    SetAcceptAnimMoves(0);
    pGeomData->YScale = yscale;
    if (Is3D())
        UpdateTransform3D();
    else
    {
        const Matrix& chm = GetMatrix();
        Matrix m = pGeomData->OrigMatrix;
        m.Tx() = chm.Tx();
        m.Ty() = chm.Ty();
        Double origYScale = m.GetYScaleDouble();
        if (origYScale == 0 || yscale > 1E+16)
        {
            yscale = 0;
            origYScale = 1;
        }
        ASCharacter_MatrixScaleAndRotate2x2(m,
            float(pGeomData->XScale/(m.GetXScaleDouble()*100.)),
            float(yscale/(origYScale* 100.)),
            float(-m.GetRotationDouble() + pGeomData->Rotation * (double(3.14159265358979323846)) / 180.));
        if (m.IsValid())
            SetMatrix(m);
    }
}
}}
}   // namespace f4m_1421eb500

// @f4 0x1421eba40
namespace f4m_1421eba40 {
namespace Scaleform {
namespace Render {
template <class T> class Point {
public:
    T x, y;
};

template <class T> class __declspec(align(16)) Matrix2x4 {
public:
    T M[2][4];

    Matrix2x4()
    {
        _mm_store_ps(M[0], _mm_setr_ps(1, 0, 0, 0));
        _mm_store_ps(M[1], _mm_setr_ps(0, 1, 0, 0));
    }

    Matrix2x4& operator=(const Matrix2x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        return *this;
    }

    void TransformByInverse(Point<T>* result, const Point<T>& point) const;
};

template <class T> class __declspec(align(16)) Matrix3x4 {
public:
    T M[3][4];

    Matrix3x4()
    {
        memset(M, 0, sizeof M);
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
    }

    Matrix3x4(const Matrix3x4& other)
    {
        *this = other;
    }

    Matrix3x4& operator=(const Matrix3x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        M[2][0] = other.M[2][0];
        M[2][1] = other.M[2][1];
        M[2][2] = other.M[2][2];
        M[2][3] = other.M[2][3];
        return *this;
    }

    void MultiplyMatrix(const Matrix3x4& left, const Matrix3x4& right);
};

template <class T> class __declspec(align(16)) Matrix4x4 {
public:
    T M[4][4];

    Matrix4x4()
    {
        memset(M, 0, sizeof M);
        M[0][0] = 1;
        M[1][1] = 1;
        M[2][2] = 1;
        M[3][3] = 1;
    }

    Matrix4x4& operator=(const Matrix4x4& other)
    {
        M[0][0] = other.M[0][0];
        M[0][1] = other.M[0][1];
        M[0][2] = other.M[0][2];
        M[0][3] = other.M[0][3];
        M[1][0] = other.M[1][0];
        M[1][1] = other.M[1][1];
        M[1][2] = other.M[1][2];
        M[1][3] = other.M[1][3];
        M[2][0] = other.M[2][0];
        M[2][1] = other.M[2][1];
        M[2][2] = other.M[2][2];
        M[2][3] = other.M[2][3];
        M[3][0] = other.M[3][0];
        M[3][1] = other.M[3][1];
        M[3][2] = other.M[3][2];
        M[3][3] = other.M[3][3];
        return *this;
    }
};

class ScreenToWorld {
    float ScreenX, ScreenY, LastX, LastY;

public:
    Matrix4x4<float> Projection;
    Matrix3x4<float> View;
    Matrix3x4<float> World;

    void GetWorldPoint(Point<float>* result);
};

namespace ContextImpl {
struct EntryData {
    unsigned char Reserved[0xa];
    unsigned short Flags;
};

class Entry {
    unsigned char Reserved[0x38];

public:
    bool Is3D() const;
};

struct SnapshotPage {
    unsigned char Reserved[0x28];
    EntryData* Entries[72];
};

struct EntryPage {
    unsigned char Reserved[0x20];
    SnapshotPage* pSnapshot;
    unsigned char SnapshotState[0x10];
    Entry Entries[72];
};

inline bool Entry::Is3D() const
{
    const EntryPage* page = reinterpret_cast<const EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(0xfff));
    unsigned index = static_cast<unsigned>(this - page->Entries);
    return ((page->pSnapshot->Entries[index]->Flags >> 9) & 1) != 0;
}
}
}

namespace GFx {
using Render::Matrix2x4;
using Render::Matrix3x4;
using Render::Matrix4x4;
using Render::Point;

class MovieImpl {
    unsigned char Reserved[0x130];

public:
    Render::ScreenToWorld ScreenToWorld;
};

class ASMovieRootBase {
    unsigned char Reserved[0x10];

public:
    MovieImpl* pMovieImpl;
};

class DisplayObjectBase {
public:
    virtual ~DisplayObjectBase();
    virtual void DisplayTypeSlot() = 0;
    virtual const Matrix2x4<float>& GetMatrix() const;
    virtual void SetMatrix(const Matrix2x4<float>& matrix);
    virtual const Matrix3x4<float>& GetMatrix3D() const;
    virtual void SetMatrix3D(const Matrix3x4<float>& matrix);
    virtual bool GetProjectionMatrix3D(Matrix4x4<float>* matrix, bool inherit) const;
    virtual void SetProjectionMatrix3D(const Matrix4x4<float>& matrix);
    virtual void ClearProjectionMatrix3D();
    virtual bool GetViewMatrix3D(Matrix3x4<float>* matrix, bool inherit) const;

    bool Is3D(bool inherit) const;
    bool Is3D() const { return pRenderNode && pRenderNode->Is3D(); }
    void GetWorldMatrix(Matrix2x4<float>* matrix) const;
    void GetWorldMatrix3D(Matrix3x4<float>* matrix) const;
    void TransformPointToLocal(Point<float>* result, const Point<float>& point, bool inParentSpace,
                               const Matrix2x4<float>* matrix) const;

private:
    unsigned char ReferenceState[0x18];
    ASMovieRootBase* pASRoot;
    unsigned char DisplayState[0x10];
    DisplayObjectBase* pParent;
    unsigned char ResourceState[8];
    Render::ContextImpl::Entry* pRenderNode;
};

// src: DisplayObjectBase symbol map
void DisplayObjectBase::TransformPointToLocal(Point<float>* result, const Point<float>& point,
                                              bool inParentSpace, const Matrix2x4<float>* matrix) const
{
    const DisplayObjectBase* parent = nullptr;
    bool is3D;
    if (inParentSpace) {
        if (!Is3D()) {
            if (matrix)
                matrix->TransformByInverse(result, point);
            else
                GetMatrix().TransformByInverse(result, point);
            return;
        }
        is3D = true;
    } else if (Is3D()) {
        is3D = true;
    } else {
        parent = pParent;
        is3D = parent && parent->Is3D(true);
    }

    if (is3D) {
        Matrix3x4<float> view;
        Matrix4x4<float> projection;
        Matrix3x4<float> world;
        if (pParent) {
            pParent->GetWorldMatrix3D(&world);
            const Matrix3x4<float>& local = GetMatrix3D();
            const Matrix3x4<float> parentWorld(world);
            world.MultiplyMatrix(parentWorld, local);
        } else {
            world = GetMatrix3D();
        }

        Render::ScreenToWorld& screen = pASRoot->pMovieImpl->ScreenToWorld;
        if (GetProjectionMatrix3D(&projection, true))
            screen.Projection = projection;
        if (GetViewMatrix3D(&view, true))
            screen.View = view;
        screen.World = world;
        screen.GetWorldPoint(result);
    } else {
        Matrix2x4<float> world;
        if (parent) {
            parent->GetWorldMatrix(&world);
            const Matrix2x4<float>& local = GetMatrix();
            const float xx = world.M[0][0], xy = world.M[0][1];
            const float yx = world.M[1][0], yy = world.M[1][1];
            world.M[0][0] = local.M[0][0] * xx + local.M[1][0] * xy;
            world.M[1][0] = local.M[0][0] * yx + local.M[1][0] * yy;
            float newXY = xx;
            newXY *= local.M[0][1];
            newXY += xy * local.M[1][1];
            world.M[0][1] = newXY;
            world.M[1][1] = local.M[0][1] * yx + local.M[1][1] * yy;
            world.M[0][2] = world.M[1][2] = 0;
            world.M[0][3] += xx * local.M[0][3] + xy * local.M[1][3];
            world.M[1][3] += yx * local.M[0][3] + yy * local.M[1][3];
        } else {
            world = GetMatrix();
        }
        world.TransformByInverse(result, point);
    }
}
}
}
}   // namespace f4m_1421eba40
