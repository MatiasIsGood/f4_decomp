// src/f4staging/f4blk_1421d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1421dc300
namespace f4m_1421dc300 {
namespace Scaleform {

class RefCountImplCore_FUN_14210ead0 {
public:
    virtual ~RefCountImplCore_FUN_14210ead0();

private:
    long RefCount;
};

typedef RefCountImplCore_FUN_14210ead0 RefCountImplCore;

class RefCountVImpl : public RefCountImplCore {
public:
    void Release();
};

template <class T> class Ptr {
public:
    Ptr() : pObject(nullptr) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    T* pObject;
};

namespace Render {

class ComplexFill : public RefCountVImpl {};
struct DashArray : RefCountVImpl {};
struct FillStyleType;
struct ToleranceParams;

struct StrokeStyleType {
    enum { Hinting = 1 };

    float Width;
    float Units;
    unsigned Flags;
    float Miter;
    unsigned Color;
    Ptr<ComplexFill> pFill;
    Ptr<DashArray> pDashes;
};

struct ShapePosInfo {
    explicit ShapePosInfo(unsigned pos)
        : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0),
          NumFillBits(0), NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Scale(1.0f), Initialized(false)
    {}

    unsigned Pos;
    int StartX, StartY;
    int LastX, LastY;
    unsigned FillBase, StrokeBase;
    unsigned NumFillBits, NumStrokeBits;
    unsigned Fill0, Fill1, Stroke;
    float Scale;
    bool Initialized;
};

enum ShapePathType { Shape_EndShape, Shape_NewPath, Shape_NewLayer };
enum PathEdgeType { Edge_EndPath, Edge_LineTo, Edge_QuadTo, Edge_CubicTo };

class ShapeDataInterface : public RefCountVImpl {
public:
    virtual bool IsEmpty() const;
    virtual unsigned GetFillStyleCount() const;
    virtual unsigned GetStrokeStyleCount() const;
    virtual void GetFillStyle(unsigned index, FillStyleType* style) const;
    virtual void GetStrokeStyle(unsigned index, StrokeStyleType* style) const;
    virtual unsigned GetStartingPos() const;
    virtual void Rewind() const;
    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const;
    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const;
    virtual void SkipPathData(ShapePosInfo* pos) const;
};

class ShapeDataFloat : public ShapeDataInterface {
    unsigned char FloatShapeState[0x58];
};

struct MorphShapeData : RefCountVImpl {
    unsigned char MorphState[0x38];
    ShapeDataFloat Shape1;
    ShapeDataFloat Shape2;
};

class MorphInterpolator : public ShapeDataInterface {
public:
    MorphInterpolator(ShapeDataInterface* shape, MorphShapeData* morph, float ratio, const ShapePosInfo& pos);

    virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coordinates, unsigned* styles) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadPathInfo(pos, coordinates, styles);

        float target[6];
        unsigned targetStyles[3];
        ShapePathType path = pMorphData->Shape1.ReadPathInfo(pos, coordinates, styles);
        pMorphData->Shape2.ReadPathInfo(&Pos2, target, targetStyles);
        if (path != Shape_EndShape) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
        }
        return path;
    }

    virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coordinates) const
    {
        if (!pMorphData.GetPtr())
            return pShapeData->ReadEdge(pos, coordinates);

        float target[6];
        PathEdgeType edge = pMorphData->Shape1.ReadEdge(pos, coordinates);
        pMorphData->Shape2.ReadEdge(&Pos2, target);
        if (edge != Edge_EndPath) {
            coordinates[0] += (target[0] - coordinates[0]) * MorphRatio;
            coordinates[1] += (target[1] - coordinates[1]) * MorphRatio;
            if (edge == Edge_QuadTo || edge == Edge_CubicTo) {
                coordinates[2] += (target[2] - coordinates[2]) * MorphRatio;
                coordinates[3] += (target[3] - coordinates[3]) * MorphRatio;
                if (edge == Edge_CubicTo) {
                    coordinates[4] += (target[4] - coordinates[4]) * MorphRatio;
                    coordinates[5] += (target[5] - coordinates[5]) * MorphRatio;
                }
            }
        }
        return edge;
    }

    virtual void SkipPathData(ShapePosInfo* pos) const
    {
        if (!pMorphData.GetPtr()) {
            pShapeData->SkipPathData(pos);
        } else {
            pMorphData->Shape1.SkipPathData(pos);
            pMorphData->Shape2.SkipPathData(&Pos2);
        }
    }

private:
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
    float MorphRatio;
    mutable ShapePosInfo Pos2;
    mutable ShapePosInfo SavedPos2;
};

class TransformerBase {
public:
    virtual ~TransformerBase();
    virtual void Transform(float* x, float* y) const;
    virtual float GetScale() const;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual float GetLastX() const;
    virtual float GetLastY() const;
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned left, unsigned right, bool leftComplex, bool rightComplex);
};

class StrokeSorter : public TessBase {
public:
    void AddVertexNV(float x, float y, unsigned segmentType);
    void AddQuad(float cx, float cy, float ax, float ay);
    void AddCubic(float cx1, float cy1, float cx2, float cy2, float ax, float ay);
    void Sort();
    void GenerateDashes(const DashArray* dashes, const ToleranceParams& tolerance, float scale);
    void Transform(const TransformerBase* transformer);
    void Snap(float offsetX, float offsetY);
    void AddOffset(float offsetX, float offsetY);
};

struct MeshGenerator {
    unsigned char TessellationState[0x660];
    StrokeSorter Sorter;
};

class ShapeMeshProvider {
public:
    void GetStrokeStyle(unsigned styleIndex, StrokeStyleType* style, float morphRatio) const;

private:
    void addToStrokeSorter(MeshGenerator* generator, const ToleranceParams& tolerance,
                           const TransformerBase* transformer, unsigned startPos, unsigned strokeIndex,
                           float snapOffset, float morphRatio);

    unsigned char MeshProviderState[0x58];
    Ptr<ShapeDataInterface> pShapeData;
    Ptr<MorphShapeData> pMorphData;
};

// src: PC_PDB_2019 0x1421dc300
void ShapeMeshProvider::addToStrokeSorter(MeshGenerator* generator, const ToleranceParams& tolerance,
                                          const TransformerBase* transformer, unsigned startPos,
                                          unsigned strokeIndex, float snapOffset, float morphRatio)
{
    ShapePosInfo pos(startPos);
    ShapePosInfo morphPos(startPos);
    StrokeStyleType stroke;
    GetStrokeStyle(strokeIndex, &stroke, morphRatio);
    MorphInterpolator shape(pShapeData.GetPtr(), pMorphData.GetPtr(), morphRatio, morphPos);
    bool first = true;
    float coordinates[6];
    unsigned styles[3];
    ShapePathType path;
    while ((path = shape.ReadPathInfo(&pos, coordinates, styles)) != Shape_EndShape) {
        if (!first && path == Shape_NewLayer)
            break;
        first = false;
        if (styles[2] == strokeIndex) {
            StrokeSorter& sorter = generator->Sorter;
            sorter.AddVertexNV(coordinates[0], coordinates[1], Edge_LineTo);
            PathEdgeType edge;
            while ((edge = shape.ReadEdge(&pos, coordinates)) != Edge_EndPath) {
                if (edge == Edge_LineTo) {
                    sorter.AddVertexNV(coordinates[0], coordinates[1], Edge_LineTo);
                } else if (edge == Edge_QuadTo) {
                    sorter.AddQuad(coordinates[0], coordinates[1], coordinates[2], coordinates[3]);
                } else if (edge == Edge_CubicTo) {
                    sorter.AddCubic(coordinates[0], coordinates[1], coordinates[2], coordinates[3],
                                    coordinates[4], coordinates[5]);
                }
            }
            sorter.FinalizePath(0, 0, false, false);
        } else {
            shape.SkipPathData(&pos);
        }
    }

    generator->Sorter.Sort();
    if (stroke.pDashes.GetPtr())
        generator->Sorter.GenerateDashes(stroke.pDashes.GetPtr(), tolerance, transformer->GetScale());
    generator->Sorter.Transform(transformer);
    if (stroke.Flags & StrokeStyleType::Hinting) {
        if (!stroke.pDashes.GetPtr())
            generator->Sorter.Snap(snapOffset, snapOffset);
    } else if (snapOffset > 0.0f) {
        generator->Sorter.AddOffset(snapOffset, snapOffset);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1421dc300

// @f4 0x1421dc830
namespace f4m_1421dc830 {
// src: PC_PDB_2019 0x1421dc830 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0, Release)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        void FUN_14210ec90();   // RefCountImpl::Release (src: PDB 1.10.155)

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->, destructor; the destructor's release call is RefCountImpl's, by placeholder)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->FUN_14210ec90();
            }
        }

        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        class Image;
        class GradientData;
        class MorphShapeData;
        struct StrokeStyleType;

        // src: PDB 1.10.155 (enum values)
        enum WrapMode
        {
            Wrap_Repeat = 0,
            Wrap_Clamp = 1,
            Wrap_Mask = 1,
            Wrap_Count = 2
        };

        // src: PDB 1.10.155 (enum name; values not used here)
        enum PathEdgeType
        {
        };

        // src: PDB 1.10.155 (enum values)
        enum ShapePathType
        {
            Shape_NewPath = 1,
            Shape_NewLayer = 2,
            Shape_EndShape = 0
        };

        // src: PDB 1.10.155 (member, GetWrapMode)
        struct ImageFillMode
        {
            WrapMode GetWrapMode() const { return (WrapMode)(Fill & (unsigned char)Wrap_Mask); }

            unsigned char Fill;
        };

        // src: PDB 1.10.155 (members, constructor)
        template <class T>
        struct Point
        {
            Point(T px, T py) : x(px), y(py) {}

            T x;
            T y;
        };

        // src: PDB 1.10.155 (IsFreeRotation, Transform; size)
        template <class T>
        class Matrix2x4
        {
        public:
            // the header's helpers; the game keeps IsFreeRotation out of line (library's default tolerance)
            inline bool IsFreeRotation(T tolerance = 1e-6f) const;
            Point<T> Transform(const Point<T>& p) const
            {
                return Point<T>(M[0][0] * p.x + M[0][1] * p.y + M[0][3], M[1][0] * p.x + M[1][1] * p.y + M[1][3]);
            }

            T M[2][4];
        };

        // a matrix rotates freely when the unit x vector, without the translation, keeps both components
        template <class T>
        inline bool Matrix2x4<T>::IsFreeRotation(T tolerance) const
        {
            Matrix2x4<T> linear(*this);
            linear.M[0][3] = 0;
            linear.M[1][3] = 0;
            Point<T> unitX = linear.Transform(Point<T>(1, 0));
            return fabsf(unitX.x) > tolerance && fabsf(unitX.y) > tolerance;
        }

        // src: PDB 1.10.155 (members). The PDB's base is RefCountBase<ComplexFill,71>, whose chain ends in RefCountImpl;
        // the stand-in derives from RefCountImpl directly.
        struct ComplexFill : public RefCountImpl
        {
            Ptr<Image> pImage;
            Ptr<GradientData> pGradient;
            Matrix2x4<float> ImageMatrix;
            ImageFillMode FillMode;
            unsigned int BindIndex;
        };

        // src: PDB 1.10.155 (members)
        struct FillStyleType
        {
            unsigned long Color;
            Ptr<ComplexFill> pFill;
        };

        // src: PDB 1.10.155 (members, constructor)
        struct ShapePosInfo
        {
            ShapePosInfo(unsigned int pos)
                : Pos(pos), StartX(0), StartY(0), LastX(0), LastY(0), FillBase(0), StrokeBase(0), NumFillBits(0),
                  NumStrokeBits(0), Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false)
            {
            }

            unsigned int Pos;
            int StartX;
            int StartY;
            int LastX;
            int LastY;
            unsigned int FillBase;
            unsigned int StrokeBase;
            unsigned int NumFillBits;
            unsigned int NumStrokeBits;
            unsigned int Fill0;
            unsigned int Fill1;
            unsigned int Stroke;
            float Sfactor;
            bool Initialized;
        };

        // src: PDB 1.10.155 (base, slots 0-10)
        class ShapeDataInterface : public RefCountImpl
        {
        public:
            virtual ~ShapeDataInterface();
            virtual bool IsEmpty() const;
            virtual unsigned int GetFillStyleCount() const = 0;
            virtual unsigned int GetStrokeStyleCount() const = 0;
            virtual void GetFillStyle(unsigned int idx, FillStyleType* p) const = 0;
            virtual void GetStrokeStyle(unsigned int idx, StrokeStyleType* p) const = 0;
            virtual unsigned int GetStartingPos() const = 0;
            virtual void Rewind() const;
            virtual ShapePathType ReadPathInfo(ShapePosInfo* pos, float* coord, unsigned int* styles) const = 0;
            virtual PathEdgeType ReadEdge(ShapePosInfo* pos, float* coord) const = 0;
            virtual void SkipPathData(ShapePosInfo* pos) const;
        };

        // src: PDB 1.10.155 (slot 0, size)
        class MeshProvider_KeySupport
        {
        public:
            virtual ~MeshProvider_KeySupport();

            uint8_t unknown008[0x20];
        };

        // src: PDB 1.10.155 (base, members, DrawLayerType, checkI9gLayer)
        class ShapeMeshProvider : public MeshProvider_KeySupport
        {
        public:
            struct DrawLayerType
            {
                unsigned int StartPos;
                unsigned int StartFill;
                unsigned int FillCount;
                unsigned int StrokeStyle;
                int Image9GridType;
            };

            bool checkI9gLayer(const DrawLayerType& dl) const;

            uint8_t unknown028[0x30];
            Ptr<ShapeDataInterface> pShapeData;
            Ptr<MorphShapeData> pMorphData;
        };

        // a layer can take the image's 9-grid only without a morph, when its first path has exactly one fill (left
        // or right, no stroke) that is an unrotated, clamped image, and that one path is the whole layer
        bool ShapeMeshProvider::checkI9gLayer(const DrawLayerType& dl) const
        {
            if (pMorphData.GetPtr())
            {
                return false;
            }

            ShapePosInfo posInfo(dl.StartPos);
            float coords[6];
            unsigned int styles[3];
            ShapePathType type = pShapeData->ReadPathInfo(&posInfo, coords, styles);
            if ((type == Shape_NewLayer || type == Shape_NewPath) && (styles[0] == 0) != (styles[1] == 0) &&
                styles[2] == 0)
            {
                unsigned int index = styles[0] ? styles[0] : styles[1];
                FillStyleType f;
                pShapeData->GetFillStyle(index, &f);
                if (f.pFill.GetPtr() != 0 && f.pFill->pImage.GetPtr() != 0 && !f.pFill->ImageMatrix.IsFreeRotation() &&
                    f.pFill->FillMode.GetWrapMode() == Wrap_Clamp)
                {
                    pShapeData->SkipPathData(&posInfo);
                    type = pShapeData->ReadPathInfo(&posInfo, coords, styles);
                    if (type == Shape_NewLayer || type == Shape_EndShape)
                    {
                        return true;
                    }
                }
            }
            return false;
        }
    }
}
}   // namespace f4m_1421dc830

// @f4 0x1421dca70
namespace f4m_1421dca70 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_ShapeMeshProvider.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421dca70
namespace Scaleform {
typedef size_t              UPInt;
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
template<class T>
class AtomicPtr : public AtomicValueBase<T*>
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
protected:
    int    RefCount;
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
protected:
    C   *pObject;
public:
    inline C* operator -> ()  const        { return pObject; }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b);
template <typename T> inline const T Max(const T a, const T b);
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
    inline Rect(T left, T top, T right, T bottom)          { SetRect(left, top, right, bottom); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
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
    inline Matrix2x4();
     void     SetIdentity();
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2,
                            const T* parl);
    inline void			Transform(T* x, T* y) const;
};
template<typename T>
inline Matrix2x4<T>::Matrix2x4()
{
    SetIdentity();
}
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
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
Matrix2x4<T>& Matrix2x4<T>::SetRectToParl(T x1, T y1, T x2, T y2,
                                          const T* parl)
{
    T src[6];
    src[0] = x1; src[1] = y1;
    src[2] = x2; src[3] = y1;
    src[4] = x2; src[5] = y2;
    return SetParlToParl(src, parl);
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
    ShapePosInfo(unsigned pos) : Pos(pos), StartX(0), StartY(0),
        LastX(0), LastY(0),         FillBase(0), StrokeBase(0), NumFillBits(0), NumStrokeBits(0),
        Fill0(0), Fill1(0), Stroke(0), Sfactor(1.0f), Initialized(false) {}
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
struct FillStyleType
{
};
struct StrokeStyleType
{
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
    RectF               Scale9;
    Matrix2F            S9gMatrix;
    Matrix2F            ShapeMatrix;
    RectF               Bounds;
    RectF               ResultingGrid;
    Matrix2F            InverseMatrix;
    Matrix2F            ResultingMatrices[9];
    Scale9GridInfo(const Scale9GridData* s9g, const Matrix2F& viewMtx);
    unsigned    Transform(float* x, float* y) const;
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
inline void PointOnQuadCurve(CoordType x1, CoordType y1,
                             CoordType x2, CoordType y2,
                             CoordType x3, CoordType y3,
                             CoordType t,
                             CoordType* x, CoordType* y);
inline void PointOnCubicCurve(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x3, CoordType y3,
                              CoordType x4, CoordType y4,
                              CoordType t,
                              CoordType* x, CoordType* y);
inline CoordType QuadCurveExtremum(CoordType x1, CoordType x2, CoordType x3);
inline void CubicCurveExtremum(CoordType x1, CoordType x2, CoordType x3, CoordType x4, CoordType* t1, CoordType* t2);
}}}
namespace Scaleform { namespace Render {
struct StrokeGenerator;
class MeshProvider
{
public:
    virtual RectF   GetCorrectBounds(const Matrix2F& m, float morphRatio, StrokeGenerator* gen, const ToleranceParams* tol) const;
};
class MeshProvider_RCImpl : public RefCountBase<MeshProvider_RCImpl, Stat_Default_Mem>,
    public MeshProvider
{
};
}}
namespace Scaleform { namespace Render {
class MeshKeySetHandle
{
    friend class MeshKeyManager;
    friend class MeshKeySet;
    AtomicPtr<MeshKeyManager> pManager;
    MeshKeySet* pKeySet;
};
class MeshProvider_KeySupport : public MeshProvider_RCImpl
{
    MeshKeySetHandle hKeySet;
};
}}
namespace Scaleform { namespace Render {
class ShapeMeshProvider : public MeshProvider_KeySupport
{
public:
    enum I9gType
    {
        I9gNone,
        I9gNormalSlice,
        I9gMergedSlice
    };
    struct DrawLayerType
    {
        unsigned StartPos;
        unsigned StartFill;
        unsigned FillCount;
        unsigned StrokeStyle;
        I9gType  Image9GridType;
    };
    unsigned GetLayerStartPos(unsigned drawLayer) const { return DrawLayers[drawLayer].StartPos; }
private:
    void computeImgAdjustMatrix(const Scale9GridData* s9g, unsigned drawLayer,
                                unsigned imgFillStyle, Matrix2F* mtx);
    ArrayLH_POD<DrawLayerType>  DrawLayers;
    ArrayLH_POD<unsigned>       FillToStyleTable;
    Ptr<ShapeDataInterface>     pShapeData;
};
}}
namespace Scaleform { namespace Render {
template<class Transformer>
void ExpandBoundsToPath(const ShapeDataInterface& shape, const Transformer& trans,
                        ShapePosInfo* pos, float* coord, RectF* bounds)
{
    trans.Transform(&coord[0], &coord[1]);
    bounds->ExpandToPoint(coord[0], coord[1]);
    float lastX = coord[0];
    float lastY = coord[1];
    PathEdgeType edgeType;
    while((edgeType = shape.ReadEdge(pos, coord)) != Edge_EndPath)
    {
        if(edgeType == Edge_LineTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            bounds->ExpandToPoint(coord[0], coord[1]);
            lastX = coord[0];
            lastY = coord[1];
        }
        else
        if(edgeType == Edge_QuadTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            float x, y, t;
            t = Math2D::QuadCurveExtremum(lastX, coord[0], coord[2]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            t = Math2D::QuadCurveExtremum(lastY, coord[1], coord[3]);
            if (t > 0 && t < 1)
            {
                Math2D::PointOnQuadCurve(lastX, lastY,
                                         coord[0], coord[1],
                                         coord[2], coord[3],
                                         t, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[2], coord[3]);
            lastX = coord[2];
            lastY = coord[3];
        }
        else
        if(edgeType == Edge_CubicTo)
        {
            trans.Transform(&coord[0], &coord[1]);
            trans.Transform(&coord[2], &coord[3]);
            trans.Transform(&coord[3], &coord[4]);
            float x, y, t1, t2;
            Math2D::CubicCurveExtremum(lastX, coord[0], coord[2], coord[4], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            Math2D::CubicCurveExtremum(lastY, coord[1], coord[3], coord[5], &t1, &t2);
            if (t1 > 0 && t1 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t1, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            if (t2 > 0 && t2 < 1)
            {
                Math2D::PointOnCubicCurve(lastX, lastY,
                                          coord[0], coord[1],
                                          coord[2], coord[3],
                                          coord[4], coord[5],
                                          t2, &x, &y);
                bounds->ExpandToPoint(x, y);
            }
            bounds->ExpandToPoint(coord[4], coord[5]);
            lastX = coord[4];
            lastY = coord[5];
        }
    }
}
}}
namespace Scaleform { namespace Render {
void ShapeMeshProvider::computeImgAdjustMatrix(const Scale9GridData* s9g,
                                               unsigned drawLayer, unsigned imgFillStyle,
                                               Matrix2F* mtx)
{
    ShapePosInfo pos(GetLayerStartPos(drawLayer));
    ShapePathType pathType;
    float coord[Edge_MaxCoord];
    unsigned styles[3];
    bool first = true;
    RectF bounds(1e30f, 1e30f, -1e30f, -1e30f);
    Matrix2F im;
    while((pathType = pShapeData->ReadPathInfo(&pos, coord, styles)) != Shape_EndShape)
    {
        if (!first && pathType == Shape_NewLayer)
            break;
        first = false;
        if (styles[0] == imgFillStyle || styles[1] == imgFillStyle)
        {
            ExpandBoundsToPath(*pShapeData, im, &pos, coord, &bounds);
        }
        else
        {
            pShapeData->SkipPathData(&pos);
        }
    }
    mtx->SetIdentity();
    if (bounds.x1 < bounds.x2 && bounds.y1 < bounds.y2)
    {
        Scale9GridInfo s(s9g, Matrix2F());
        float p[6] = { bounds.x1, bounds.y1, bounds.x2, bounds.y1, bounds.x2, bounds.y2 };
        s.Transform(&p[0], &p[1]);
        s.Transform(&p[2], &p[3]);
        s.Transform(&p[4], &p[5]);
        mtx->SetRectToParl(bounds.x1, bounds.y1, bounds.x2, bounds.y2, p);
    }
}
}}
}   // namespace f4m_1421dca70
