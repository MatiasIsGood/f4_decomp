// src/f4staging/f4blk_1421d0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421d3fb0
namespace f4m_1421d3fb0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421d3fb0
extern "C" void* memset(void* dst, int value, size_t count);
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
class SysAllocPaged : public SysAllocBase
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
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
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
template<class C>
class Ptr
{
public:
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
namespace Scaleform { namespace Render {
class LinearHeap
{
public:
    MemoryHeap* GetMemoryHeap() { return pHeap; }
private:
    MemoryHeap*     pHeap;
};
template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
};
class BitSet
{
public:
    BitSet(MemoryHeap* heap) :
        Size(32),
        Local(0),
        pData(&Local),
        pHeap(heap)
    {}
    ~BitSet()
    {
        if (pData != &Local)
            pHeap->Free(pData);
    }
    void Set(unsigned bit)
    {
        if (bit >= Size)
            resize(bit+1);
        pData[bit >> 5] |= 1 << (bit & 31);
    }
    UInt32 operator [] (unsigned bit) const
    {
        return (bit < Size) ? (pData[bit >> 5] & (1 << (bit & 31))) : 0;
    }
private:
    void resize(unsigned newSize)
    {
        unsigned oldWords = (Size    + 31) >> 5;
        unsigned newWords = (newSize + 31) >> 5;
        if (newWords < oldWords*2)
            newWords = oldWords*2;
        if (newWords > oldWords)
        {
            if (pData == &Local)
            {
                pData = (UInt32*)pHeap->Alloc(newWords * sizeof(UInt32));
                *pData = Local;
            }
            else
            {
                pData = (UInt32*)pHeap->Realloc(pData, newWords * sizeof(UInt32));
            }
            memset(pData + oldWords, 0, (newWords - oldWords) * sizeof(UInt32));
            Size = newWords * 32;
        }
    }
    unsigned    Size;
    UInt32      Local;
    UInt32*     pData;
    MemoryHeap* pHeap;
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
};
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
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
}}
namespace Scaleform { namespace Render {
struct ShapePosInfo
{
    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Sfactor;
    bool Initialized;
    ShapePosInfo() : Pos(0), StartX(0), StartY(0), LastX(0), LastY(0),
        FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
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
struct FillStyleType
{
};
struct StrokeStyleType
{
    float               Width;
    unsigned            Flags;
    float               Miter;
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
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};
}}
namespace Scaleform { namespace Render {
struct Scale9GridData;
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix4x4Data
{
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
class Renderer2DImpl;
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
class RenderQueueItem
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
class VertexPath : public TessBase
{
public:
    virtual void        Clear();
};
class TransformerBase
{
public:
    virtual float GetScale() const = 0;
    virtual float GetXScale() const = 0;
    virtual float GetYScale() const = 0;
};
}}
namespace Scaleform { namespace Render {
template<class ContainerType>
class ShapeDataFloatTempl : public ShapeDataInterface
{
};
}}
namespace Scaleform { namespace Render {
template<class TransformerType>
class TransformerWrapper : public TransformerBase
{
public:
    TransformerWrapper() ;
    TransformerWrapper(const TransformerType* tr) ;
    virtual void Transform(float* x, float* y) const ;
    virtual float GetScale() const ;
    virtual float GetXScale() const ;
    virtual float GetYScale() const ;
};
struct MorphShapeData : public RefCountBase<MorphShapeData, StatRender_TreeCache_Mem>
{
};
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    bool            HitTestShape(const Matrix2F& m, float x, float y, float morphRatio,
                                 StrokeGenerator* gen, const ToleranceParams* tol, Scale9GridInfo* s9g) const;
private:
    Ptr<ShapeDataInterface>     pShapeData;
    Ptr<MorphShapeData>         pMorphData;
};
}}
namespace Scaleform { namespace Render {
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
    void    SetWidth(CoordType v)           ;
    void    SetLineJoin(LineJoinType v)     ;
    void    SetStartLineCap(LineCapType v)  ;
    void    SetEndLineCap(LineCapType v)    ;
    void    SetMiterLimit(CoordType v)      ;
    virtual void        Clear();
    virtual void        AddVertex(CoordType x, CoordType y);
    void                GenerateStroke(TessBase* tess);
};
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        UInt8     segType;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    unsigned GetPathCount() const;
    unsigned GetVertexCount(unsigned pathIdx) const;
    const VertexType& GetVertex(unsigned pathIdx, unsigned verIdx) const;
};
}}
namespace Scaleform { namespace Render {
struct StrokeGenerator
{
    LinearHeap      Heap1;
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
bool HitTestFill(const ShapeDataInterface& shape, const Transformer& trans, float x, float y);
template<class Transformer>
ShapePathType AddStrokeToSorter(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                                const Transformer& trans, StrokeGenerator* gen);
bool HitTestGeneralStroke(const VertexPath& path, float x, float y);
template<class Transformer>
bool HitTestRoundJoinStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                            const Transformer& trans, float scaledWidth, float x, float y,
                            StrokeGenerator* gen, const ToleranceParams& tol);
template<class Transformer>
bool HitTestSingleStroke(const ShapeDataInterface& shape, ShapePosInfo* pos, unsigned strokeStyleIdx,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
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
        return HitTestRoundJoinStroke(shape, pos, strokeStyleIdx, trans, scaledWidth, x, y, gen, tol);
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
        if (HitTestGeneralStroke(gen->mPath, x, y))
            return true;
    }
    return false;
}
template<class Transformer>
bool HitTestLayerStrokes(const ShapeDataInterface& shape, ShapePosInfo* pos,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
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
            if (HitTestSingleStroke(shape, &prevPos, styles[2], trans, x, y, gen, tol))
                return true;
            strokeStyles.Set(styles[2]);
        }
        shape.SkipPathData(pos);
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestShapeStrokes(const ShapeDataInterface& shape,
                         const Transformer& trans, float x, float y,
                         StrokeGenerator* gen, const ToleranceParams& tol)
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
        if (HitTestLayerStrokes(shape, &pos, trans, x, y, gen, tol))
            return true;
        first = false;
    }
    return false;
}
template<class Transformer>
bool HitTestFillAndStrokes(const ShapeDataInterface& shape,
                           const Transformer& trans, float x, float y,
                           StrokeGenerator* gen, const ToleranceParams& tol)
{
    if (HitTestFill(shape, trans, x, y))
    {
        return true;
    }
    if (shape.GetStrokeStyleCount())
    {
        shape.Rewind();
        return HitTestShapeStrokes(shape, trans, x, y, gen, tol);
    }
    return false;
}
}}
namespace Scaleform { namespace Render {
class MorphInterpolator : public ShapeDataInterface
{
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio,
                      const ShapePosInfo& pos2);
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned idx, FillStyleType* f1) const;
    virtual void GetStrokeStyle(unsigned idx, StrokeStyleType* s1) const;
    virtual unsigned GetStartingPos() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos1, float* coord1, unsigned* styles1) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos1, float* coord1) const;
};
template bool HitTestLayerStrokes<TransformerBase>(const ShapeDataInterface& shape, ShapePosInfo* pos,
                                                    const TransformerBase& trans, float x, float y,
                                                    StrokeGenerator* gen, const ToleranceParams& tol);
}}
}   // namespace f4m_1421d3fb0
