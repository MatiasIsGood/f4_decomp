// src/f4staging/f4blk_1421d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421d1080
namespace f4m_1421d1080 {
namespace Scaleform
{
// src: PC_PDB_2019 (Scaleform::RefCountImplCore: vtable, then the count)
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

    int RefCount;   // 0x08
};

// src: PC_PDB_2019 (Scaleform::RefCountVImpl; Release 0x14210ec90)
class RefCountVImpl : public RefCountImplCore
{
public:
    void Release();
};

// src: Scaleform SDK (Ptr<C>: releases the object when it goes)
template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

namespace Render
{
// src: Scaleform SDK (Rect<T>: x1, y1, x2, y2)
template <class T>
class Rect
{
public:
    Rect(T left, T top, T right, T bottom) : x1(left), y1(top), x2(right), y2(bottom) {}

    T x1;
    T y1;
    T x2;
    T y2;
};
typedef Rect<float> RectF;

// src: Scaleform SDK (Matrix2x4<T>: two rows of four)
template <class T>
class Matrix2x4Data
{
public:
    T M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data<T>
{
public:
    // the element accessors return by value (a const reference gives another register order in GetYScale)
    T Sx() const { return this->M[0][0]; }
    T Shx() const { return this->M[0][1]; }
    T Shy() const { return this->M[1][0]; }
    T Sy() const { return this->M[1][1]; }
    T GetXScale() const { return sqrtf(Sx() * Sx() + Shy() * Shy()); }
    T GetYScale() const { return sqrtf(Sy() * Sy() + Shx() * Shx()); }
    T GetScale() const
    {
        T x = 0.707106781f * Sx() + 0.707106781f * Shx();
        T y = 0.707106781f * Shy() + 0.707106781f * Sy();
        return sqrtf(x * x + y * y);
    }
};

// src: Scaleform SDK (reference-counted fill and image objects of a stroke style)
class ComplexFill : public RefCountVImpl
{
};
class Image : public RefCountVImpl
{
};
struct ShapePosInfo;

// src: Scaleform SDK (stroke scaling bits of StrokeStyleType::Flags)
enum StrokeScalingType
{
    StrokeScaling_Normal = 0x00,
    StrokeScaling_Horizontal = 0x02,
    StrokeScaling_Vertical = 0x04,
    StrokeScaling_None = 0x06,
    StrokeScaling_Mask = 0x06
};

// src: Scaleform SDK (StrokeStyleType; layout reasoned from this function: the 8 bytes at 0x10 are not read here)
struct StrokeStyleType
{
    float Width;                // 0x00
    unsigned Color;             // 0x04
    unsigned Flags;             // 0x08
    float Miter;                // 0x0c
    unsigned __int64 uiPad10;   // 0x10 (not an array: the game has no security cookie for this local)
    Ptr<ComplexFill> pFill;     // 0x18
    Ptr<Image> pImage;          // 0x20
};

// src: PC_PDB_2019 (Scaleform::Render::ShapeDataInterface, 16 bytes; slot 5 reads a stroke style)
class ShapeDataInterface : public RefCountVImpl
{
public:
    virtual bool IsEmpty() const = 0;
    virtual unsigned GetFillStyleCount() const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, struct FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
};

template <class M>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, RectF* bounds);

template <class M>
RectF ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, unsigned* styles);

// src: PC_PDB_2019 0x1421d1080
template <class M>
RectF ComputeBoundsRoundStroke(const ShapeDataInterface& shape, const M& trans, ShapePosInfo* pos, float* coord, unsigned* styles)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(styles[2], &strokeStyle);

    float scale = 1.0f;
    switch (strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal: scale = trans.GetScale(); break;
    case StrokeScaling_Horizontal: scale = trans.GetXScale(); break;
    case StrokeScaling_Vertical: scale = trans.GetYScale(); break;
    }
    float sw = strokeStyle.Width * scale;

    ExpandBoundsToPath(shape, trans, pos, coord, &bounds);
    if (bounds.x2 >= bounds.x1 && bounds.y2 >= bounds.y1)
    {
        sw *= 0.5f;
        bounds.x1 -= sw;
        bounds.y1 -= sw;
        bounds.x2 += sw;
        bounds.y2 += sw;
    }
    return bounds;
}

template RectF ComputeBoundsRoundStroke<Matrix2x4<float> >(const ShapeDataInterface&, const Matrix2x4<float>&, ShapePosInfo*, float*, unsigned*);
}
}
}   // namespace f4m_1421d1080

// @f4 0x1421d1d70
namespace f4m_1421d1d70 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d1d70
extern "C" float sqrtf(float x);
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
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
class SysAllocBase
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
class RefCountImplCore
{
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    FUN_14210ec90();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline Ptr() : pObject(0)
    { }
    inline ~Ptr()
    {
        if (pObject) pObject->FUN_14210ec90();
    }
    inline C* operator -> ()  const        ;
    inline operator C* () const            ;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform { namespace Render {
class LinearHeap
{
    struct PageType
    {
    };
public:
    MemoryHeap* GetMemoryHeap() ;
private:
    MemoryHeap*     pHeap;
    UPInt           Granularity;
    PageType*       pPagePool;
    PageType*       pLastPage;
    UPInt           MaxPages;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) ;
    void Set(unsigned bit);
    UInt32 operator [] (unsigned bit) const;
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
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(const Rect<T> &rc)                         { SetRect(rc); }
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(const Rect<T> &rc)                       { SetRect(rc.x1, rc.y1, rc.x2, rc.y2); }
    inline bool IsNormal() const   ;
    inline Rect<T>& ExpandToPoint(T x, T y);
};
template <class T>
inline Rect<T>& Rect<T>::ExpandToPoint(T x, T y)
{
    x1 = Alg::Min<T>(x1, x);
    y1 = Alg::Min<T>(y1, y);
    x2 = Alg::Max<T>(x2, x);
    y2 = Alg::Max<T>(y2, y);
    return *this;
}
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
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
 public:
     T       GetScale() const;
     T       GetXScale() const;
     T       GetYScale() const;
private:
	static float _sqrt(float arg)
	{
		return sqrtf(arg);
	}
};
template<typename T>
T  Matrix2x4<T>::GetXScale() const
{
    return _sqrt((M[0][0]) * (M[0][0]) + (M[1][0]) * (M[1][0]));
}
template<typename T>
T  Matrix2x4<T>::GetYScale() const
{
    return _sqrt((M[1][1]) * (M[1][1]) + (M[0][1]) * (M[0][1]));
}
template<typename T>
T Matrix2x4<T>::GetScale() const
{
    T x = 0.707106781f * M[0][0] + 0.707106781f * M[0][1];
    T y = 0.707106781f * M[1][0] + 0.707106781f * M[1][1];
    return _sqrt(x*x + y*y);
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
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafe :
    public ArrayUnsafeBase<T, AllocatorGH<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    ShapePosInfo() ;
    ShapePosInfo(unsigned pos) ;
};
enum ShapePathType
{
    Shape_NewPath  = 1,
    Shape_NewLayer = 2,
    Shape_EndShape = 0
};
enum PathEdgeType
{
    Edge_LineTo  = 1,
    Edge_QuadTo  = 2,
    Edge_CubicTo = 3,
    Edge_EndPath = 0,
    Edge_MaxCoord = 6
};
enum StrokeStyleFlags
{
    StrokeFlag_StrokeHinting  = 0x0001,
    StrokeScaling_Normal      = 0x0000,
    StrokeScaling_Horizontal  = 0x0002,
    StrokeScaling_Vertical    = 0x0004,
    StrokeScaling_None        = 0x0006,
    StrokeScaling_Mask        = 0x0006,
    StrokeFlag_ComplexFill    = 0x0008,
    StrokeJoin_Round          = 0x0000,
    StrokeJoin_Bevel          = 0x0010,
    StrokeJoin_Miter          = 0x0020,
    StrokeJoin_Mask           = 0x0030,
    StrokeCap_Round           = 0x0000,
    StrokeCap_None            = 0x0040,
    StrokeCap_Square          = 0x0080,
    StrokeCap_Mask            = 0x00C0,
    StrokeEndCap_Round        = 0x0000,
    StrokeEndCap_None         = 0x0100,
    StrokeEndCap_Square       = 0x0200,
    StrokeEndCap_Mask         = 0x0300
};
struct ComplexFill : public RefCountBase<ComplexFill, StatRender_TreeCache_Mem>
{
};
struct FillStyleType
{
};
struct DashArray : public RefCountBase<DashArray, StatRender_TreeCache_Mem>
{
};
struct StrokeStyleType
{
    float               Width;
    float               Units;
    unsigned            Flags;
    float               Miter;
    UInt32              Color;
    Ptr<ComplexFill>    pFill;
    Ptr<DashArray>      pDashes;
};
class ShapeDataInterface : public RefCountBase<ShapeDataInterface, StatRender_TreeCache_Mem>
{
public:
    virtual bool     IsEmpty() const ;
    virtual unsigned GetFillStyleCount()   const = 0;
    virtual unsigned GetStrokeStyleCount() const = 0;
    virtual void GetFillStyle(unsigned idx, FillStyleType* p) const = 0;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* p) const = 0;
    virtual unsigned GetStartingPos() const = 0;
    virtual void Rewind() const ;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned* styles) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
struct ToleranceParams
{
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
enum SegmentType
{
    Seg_MoveTo  = 0,
    Seg_LineTo  = 1,
    Seg_QuadTo  = 2,
    Seg_CubicTo = 3,
    Seg_EndPath = 4
};
}}}
namespace Scaleform { namespace Render {
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
struct StrokeGenerator;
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
struct VertexBasic
{
    float x,y;
};
class TessBase
{
public:
    virtual ~TessBase() ;
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
};
class VertexPath : public TessBase
{
public:
    typedef VertexBasic VertexType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    UPInt             GetNumVertices()        const { return Vertices.GetSize(); }
    const VertexType& GetVertex(unsigned idx) const { return Vertices[idx]; }
private:
    ArrayPaged<VertexBasic, 4, 16>  Vertices;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    virtual RectF   GetCorrectBounds(const Matrix2F& m, float morphRatio,
                                     StrokeGenerator* gen, const ToleranceParams* tol) const;
private:
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
private:
    ContainerType Path;
};
class StrokerTypes
{
public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };
    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        RoundJoin,
        BevelJoin
    };
};
class Stroker : public StrokerTypes, public TessBase
{
public:
    void    SetToleranceParam(const ToleranceParams& param);
    void    SetWidth(CoordType v)           { Width = v/2;  }
    void    SetLineJoin(LineJoinType v)     { LineJoin = v; }
    void    SetStartLineCap(LineCapType v)  { StartLineCap = v; }
    void    SetEndLineCap(LineCapType v)    { EndLineCap = v; }
    void    SetMiterLimit(CoordType v)      { MiterLimit = v; }
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
private:
    LinearHeap*     pHeap;
    StrokePath      Path;
    CoordType       Width;
    LineJoinType    LineJoin;
    LineCapType     StartLineCap;
    LineCapType     EndLineCap;
    CoordType       MiterLimit;
    CoordType       CurveTolerance;
    CoordType       IntersectionEpsilon;
};
class StrokeSorter : public TessBase
{
    enum
    {
        NumVerMask  = 0x0FFFFFFF,
        VisitedFlag = 0x40000000,
        ClosedFlag  = 0x20000000
    };
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };
    struct SortedPathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        Clear();
    virtual CoordType   GetLastX() const ;
    virtual CoordType   GetLastY() const ;
    virtual void        AddVertex(CoordType x, CoordType y);
    unsigned GetPathCount() const
    {
        return (unsigned)OutPaths.GetSize();
    }
    unsigned GetVertexCount(unsigned pathIdx) const
    {
        return OutPaths[pathIdx].numVer & NumVerMask;
    }
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const
    {
        const PathType& p = OutPaths[pathIdx];
        unsigned n = p.numVer & NumVerMask;
        return OutVertices[p.start + ((verIdx < n) ? verIdx : verIdx-n)];
    }
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
    PathArrayType                   OutPaths;
    unsigned                        LastVertex;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
    LinearHeap      Heap2;
    Stroker         mStroker;
    StrokeSorter    mStrokeSorter;
    VertexPath      mPath;
};
}}
namespace Scaleform { namespace Render {
void TessellateQuadCurve(TessBase* con, const ToleranceParams& param,
                         CoordType x2, CoordType y2,
                         CoordType x3, CoordType y3);
void TessellateCubicCurve(TessBase* con, const ToleranceParams& param,
                          CoordType x2, CoordType y2,
                          CoordType x3, CoordType y3,
                          CoordType x4, CoordType y4);
}}
namespace Scaleform { namespace Render {
template<class Transformer>
ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen);
}}
namespace Scaleform { namespace Render {
enum BoundEdges
{
    Bound_OuterEdges,
    Bound_FillEdges,
    Bound_AllEdges
};
template<class Transformer>
void ExpandBoundsToFill(const ShapeDataInterface& shape, const Transformer& trans, RectF* bounds,
                        BoundEdges edgesToCheck=Bound_OuterEdges);
template<class Transformer>
RectF ComputeBoundsFillAndStrokesSimplified(const ShapeDataInterface& shape, const Transformer& trans,
                                            BoundEdges edgesToCheck=Bound_OuterEdges);
template<class Transformer>
RectF ComputeBoundsRoundStrokeSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                     const Transformer& trans, float scaledWidth, StrokeGenerator* gen);
template<class Transformer>
RectF ComputeBoundsSingleStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen, const ToleranceParams& tol)
{
    StrokeStyleType strokeStyle;
    shape.GetStrokeStyle(strokeStyleIdx, &strokeStyle);
    float widthScale = 1.0f;
    switch(strokeStyle.Flags & StrokeScaling_Mask)
    {
    case StrokeScaling_Normal:      widthScale = trans.GetScale();  break;
    case StrokeScaling_Horizontal:  widthScale = trans.GetXScale(); break;
    case StrokeScaling_Vertical:    widthScale = trans.GetYScale(); break;
    case StrokeScaling_None:                                        break;
    }
    float scaledWidth = strokeStyle.Width * widthScale;
    if ((strokeStyle.Flags & StrokeJoin_Mask) == StrokeJoin_Round &&
        (strokeStyle.Flags & StrokeCap_Mask)  == StrokeCap_Round)
    {
        return ComputeBoundsRoundStrokeSorter(shape, pos, strokeStyleIdx, trans, scaledWidth, gen);
    }
    StrokerTypes::LineJoinType join     = StrokerTypes::RoundJoin;
    StrokerTypes::LineCapType  startCap = StrokerTypes::RoundCap;
    StrokerTypes::LineCapType  endCap   = StrokerTypes::RoundCap;
    switch(strokeStyle.Flags & StrokeJoin_Mask)
    {
    case StrokeJoin_Round: break;
    case StrokeJoin_Bevel: join = StrokerTypes::BevelJoin; break;
    case StrokeJoin_Miter: join = StrokerTypes::MiterJoin; break;
    }
    switch(strokeStyle.Flags & StrokeCap_Mask)
    {
    case StrokeCap_Round:  break;
    case StrokeCap_None:   startCap = StrokerTypes::ButtCap;   break;
    case StrokeCap_Square: startCap = StrokerTypes::SquareCap; break;
    }
    switch(strokeStyle.Flags & StrokeEndCap_Mask)
    {
    case StrokeEndCap_Round:  break;
    case StrokeEndCap_None:   endCap = StrokerTypes::ButtCap;   break;
    case StrokeEndCap_Square: endCap = StrokerTypes::SquareCap; break;
    }
    gen->mStroker.SetWidth(scaledWidth);
    gen->mStroker.SetLineJoin(join);
    gen->mStroker.SetStartLineCap(startCap);
    gen->mStroker.SetEndLineCap(endCap);
    gen->mStroker.SetMiterLimit(strokeStyle.Miter);
    gen->mStroker.SetToleranceParam(tol);
    AddStrokeToSorter(shape, pos, strokeStyleIdx, trans, gen);
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    unsigned i, j;
    gen->mStroker.Clear();
    for (i = 0; i < gen->mStrokeSorter.GetPathCount(); ++i)
    {
        gen->mPath.Clear();
        unsigned n = gen->mStrokeSorter.GetVertexCount(i);
        for (j = 0; j < n; )
        {
            const StrokeSorter::VertexType& v1 = gen->mStrokeSorter.GetVertex(i, j++);
            if (v1.segType == Math2D::Seg_MoveTo || v1.segType == Math2D::Seg_LineTo)
            {
                gen->mStroker.AddVertex(v1.x, v1.y);
            }
            else
            if (v1.segType == Math2D::Seg_QuadTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateQuadCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y);
            }
            else
            if (v1.segType == Math2D::Seg_CubicTo)
            {
                const StrokeSorter::VertexType& v2 = gen->mStrokeSorter.GetVertex(i, j++);
                const StrokeSorter::VertexType& v3 = gen->mStrokeSorter.GetVertex(i, j++);
                TessellateCubicCurve(&gen->mStroker, tol, v1.x, v1.y, v2.x, v2.y, v3.x, v3.y);
            }
        }
        gen->mStroker.GenerateStroke(&gen->mPath);
        for (j = 0; j < gen->mPath.GetNumVertices(); ++j)
        {
            const VertexPath::VertexType& v = gen->mPath.GetVertex(j);
            bounds.ExpandToPoint(v.x, v.y);
        }
    }
    return bounds;
}
template<class Transformer>
void ExpandBoundsToLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                const Transformer& trans, StrokeGenerator* gen,
                                const ToleranceParams& tol, RectF* bounds)
{
    BitSet strokeStyles(gen->Heap1.GetMemoryHeap());
    ShapePathType pathType;
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = *pos;
        pathType = shape.ReadPathInfo(pos, coord, styles);
        if (pathType == Shape_EndShape)
        {
            *pos = prevPos;
            break;
        }
        if (pathType == Shape_NewLayer && !first)
        {
            *pos = prevPos;
            break;
        }
        if (styles[2] && strokeStyles[styles[2]] == 0)
        {
            RectF b2 = ComputeBoundsSingleStroke(shape, &prevPos, styles[2], trans, gen, tol);
            if (b2.IsNormal())
            {
                bounds->ExpandToPoint(b2.x1, b2.y1);
                bounds->ExpandToPoint(b2.x2, b2.y2);
            }
            strokeStyles.Set(styles[2]);
        }
        shape.SkipPathData(pos);
        first = false;
    }
}
template<class Transformer>
void ExpandBoundsToStrokes(const ShapeDataInterface& shape, const Transformer& trans,
                           StrokeGenerator* gen, const ToleranceParams& tol, RectF* bounds)
{
    ShapePathType pathType;
    ShapePosInfo pos(shape.GetStartingPos());
    ShapePosInfo prevPos;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    for(;;)
    {
        prevPos = pos;
        pathType = shape.ReadPathInfo(&pos, coord, styles);
        if (pathType == Shape_EndShape)
            break;
        pos = prevPos;
        ExpandBoundsToLayerStrokes(shape, &pos,trans, gen, tol, bounds);
        first = false;
    }
}
template<class Transformer>
RectF ComputeBoundsFillAndStrokes(const ShapeDataInterface& shape, const Transformer& trans,
                                  StrokeGenerator* gen, const ToleranceParams& tol,
                                  BoundEdges edgesToCheck=Bound_OuterEdges)
{
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    ExpandBoundsToFill(shape, trans, &bounds, edgesToCheck);
    if (shape.GetStrokeStyleCount())
    {
        shape.Rewind();
        ExpandBoundsToStrokes(shape, trans, gen, tol, &bounds);
    }
    return bounds;
}
}}
namespace Scaleform { namespace Render {
template RectF ComputeBoundsSingleStroke<Matrix2F>(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Matrix2F& trans, StrokeGenerator* gen, const ToleranceParams& tol);
}}
}   // namespace f4m_1421d1d70
