// src/f4staging/f4blk_142470000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x142471010
namespace f4m_142471010 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::generateSelection
// src: Scaleform GFx 4.3.28, Src/Render/Render_TessGen.h MeshGenerator::Clear, Render_Containers.h LinearHeap::ClearAndRelease
// src: PC_PDB_2019 0x142471010

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned int UInt32;
typedef unsigned char UByte;

class MemoryHeap
{
public:
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6(); virtual void m7();
    virtual void m8(); virtual void m9(); virtual void m10(); virtual void m11();
    virtual void  Free(void* p);
};
extern MemoryHeap* DAT_146577eb0;           // Memory::pGlobalHeap

template<class T, int StaticSize> class ArrayStaticBuffPOD
{
public:
    ArrayStaticBuffPOD(MemoryHeap* heap = 0) :
        pHeap(heap), Size(0), Reserved(StaticSize), Data(Static)
    {}
    ~ArrayStaticBuffPOD()
    {
        Clear();
    }
    void Clear()
    {
        if (Data != Static)
            DAT_146577eb0->Free(Data);
        Data = Static;
        Size = 0;
    }
    void FUN_14246cc80(const T& val);
    void PushBack(const T& val) { FUN_14246cc80(val); }
    const T& operator [] (UPInt i) const { return Data[i]; }
          T& operator [] (UPInt i)       { return Data[i]; }
private:
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    T           Static[StaticSize];
    T*          Data;
};

namespace Render {

extern __declspec(align(16)) const float DAT_142c68f30[4];
extern __declspec(align(16)) const float DAT_142c4c7e0[4];

class LinearHeap
{
public:
    void ClearAndRelease()
    {
        if (MaxPages)
        {
            PageType* page = pPagePool + MaxPages - 1;
            while (MaxPages--)
            {
                if (page->pStart)
                {
                    pHeap->Free(page->pStart);
                }
                --page;
            }
            pHeap->Free(pPagePool);
        }
        pPagePool = pLastPage = 0;
        MaxPages  = 0;
    }
private:
    struct PageType
    {
        UByte* pStart;
        UByte* pEnd;
        UByte* pFree;
    };
    MemoryHeap* pHeap;
    UPInt       Granularity;
    PageType*   pPagePool;
    PageType*   pLastPage;
    UPInt       MaxPages;
};

struct __declspec(align(16)) Matrix2F
{
    float M[2][4];
    Matrix2F()
    {
        _mm_store_ps(&M[0][0], _mm_load_ps(DAT_142c68f30));
        _mm_store_ps(&M[1][0], _mm_load_ps(DAT_142c4c7e0));
    }
    void FUN_1420cfec0(const Matrix2F& m);
    Matrix2F GetInverse() const
    {
        Matrix2F m;
        m.FUN_1420cfec0(*this);
        return m;
    }
    void Transform(float* x, float* y) const
    {
        float tx = *x;
        float ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

struct ToleranceParams
{
    char  pad[0x38];
    float EdgeAAScale;
    char  pad2[0x48 - 0x3c];
};

struct RectF
{
    float x1, y1, x2, y2;
    RectF(float l, float t, float r, float b) : x1(l), y1(t), x2(r), y2(b) {}
    bool IsEmpty() const { return (x1 >= x2) || (y1 >= y2); }
    bool Intersects(const RectF& r) const
    {
        if ( (y2>=r.y1)&&(r.y2>=y1) )
            if ( (r.x2>=x1)&&(x2>=r.x1) )
                return 1;
        return 0;
    }
    void Clear() { SetRect(0, 0, 0 + 0, 0 + 0); }
    void SetRect(float x, float y, float w, float h) { x1 = x; y1 = y; x2 = x + w; y2 = y + h; }
    RectF& Intersect(const RectF& rr)
    {
        RectF r(rr.x1, rr.y1, rr.x2, rr.y2);
        if (!Intersects(r))
        {
            Clear();
            return *this;
        }
        x1 = (x1>r.x1) ? x1    : r.x1;
        x2 = (x2>r.x2) ? r.x2  : x2;
        y1 = (y1>r.y1) ? y1    : r.y1;
        y2 = (y2>r.y2) ? r.y2  : y2;
        return *this;
    }
};

class Tessellator
{
public:
    virtual ~Tessellator();
    virtual void Clear();
    virtual void v2();
    virtual void v3();
    virtual void AddVertex(float x, float y);
    virtual void ClosePath();
    virtual void FinalizePath(unsigned leftStyle, unsigned rightStyle, bool a, bool b);
    virtual void Transform(const Matrix2F& m);
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned GetVertexCount() const;
    virtual unsigned GetMeshCount() const;
    virtual unsigned GetMeshVertexCount(unsigned meshIdx) const;
    virtual unsigned GetMeshTriangleCount(unsigned meshIdx) const;

    void FUN_1423746c0(int rule);
    void FUN_142374770(const ToleranceParams& p);
    void FUN_1423746a0(float w);
    void FUN_142374d40(bool a);
    enum { FillNonZero = 0 };
    char pad[0x568 - 8];
};

struct ClearIface
{
    virtual void v0();
    virtual void Clear();
};

struct MeshGenerator
{
    LinearHeap  Heap1;
    LinearHeap  Heap2;
    LinearHeap  Heap3;
    LinearHeap  Heap4;
    Tessellator mTess;
    ClearIface  mStroker;
    char        pad0[0x660 - 0x608 - sizeof(ClearIface)];
    ClearIface  mStrokeSorter;
    char        pad1[0x730 - 0x660 - sizeof(ClearIface)];
    ClearIface  mHairliner;
    char        pad2[0x9d0 - 0x730 - sizeof(ClearIface)];
    ClearIface  mStrokerAA;

    void Clear()
    {
        mTess.Clear();
        mStroker.Clear();
        mStrokeSorter.Clear();
        mHairliner.Clear();
        mStrokerAA.Clear();
        Heap1.ClearAndRelease();
        Heap2.ClearAndRelease();
        Heap3.ClearAndRelease();
        Heap4.ClearAndRelease();
    }
    void FUN_1421d66a0();
};

struct VertexFormat;
extern const VertexFormat DAT_143872f80;

struct VertexCountType { unsigned VStart, IStart; };

struct VertexOutputFill
{
    unsigned            VertexCount;
    unsigned            IndexCount;
    const VertexFormat* pFormat;
    unsigned            FillIndex0, FillIndex1;
    unsigned            MergeFlags;
    unsigned            MeshIndex;
};

class VertexOutput
{
public:
    virtual void v0();
    virtual bool BeginOutput(VertexOutputFill* fills, unsigned count, const Matrix2F& m);
    virtual void EndOutput();
};

struct TextMeshLayer
{
    int      Type;
    unsigned Start;
    unsigned Count;
};

struct TextMeshEntry
{
    unsigned vt0;
    UInt32   mColor;
    UPInt    pad;
    float    Coord[4];
    UPInt    pad2;
};

struct Renderer2DImpl
{
    char            pad0[0x58];
    MeshGenerator   MeshGen;
    // placed so that Tolerances lands at 0xcd8
    char            pad1[0xcd8 - 0x58 - sizeof(MeshGenerator)];
    ToleranceParams Tolerances;
    MeshGenerator* GetMeshGen() { return &MeshGen; }
    const ToleranceParams& GetToleranceParams() const { return Tolerances; }
};

enum { BF_Clip = 8, Mesh_EdgeAA = 1, Mesh_Mask = 2 };

class TextMeshProvider
{
public:
    bool generateSelection(Renderer2DImpl* ren, VertexOutput* verOut,
                           const TextMeshLayer& layer, const Matrix2F& mtx,
                           unsigned meshGenFlags);
private:
    void FUN_142471fb0(Tessellator* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount);
    bool FUN_14246ffc0(VertexOutput* verOut);

    char           pad0[0x20];
    UInt32         Flags;
    char           pad1[0x48 - 0x24];
    TextMeshEntry* Entries;
    char           pad2[0xb0 - 0x50];
    RectF          ClipBox;
    char           pad3[0xd0 - 0xc0];
    RectF          Bounds;
};

bool TextMeshProvider::generateSelection(Renderer2DImpl* ren, VertexOutput* verOut,
                                         const TextMeshLayer& layer, const Matrix2F& mtx,
                                         unsigned meshGenFlags)
{
    MeshGenerator* gen = ren->GetMeshGen();
    gen->Clear();
    gen->mTess.FUN_1423746c0(Tessellator::FillNonZero);
    gen->mTess.FUN_142374770(ren->GetToleranceParams());

    ArrayStaticBuffPOD<UInt32, 16> colors(DAT_146577eb0);

    const ToleranceParams param = ren->GetToleranceParams();
    bool edgeAA = ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0);
    gen->mTess.FUN_1423746a0(edgeAA ? param.EdgeAAScale * 0.5f : 0.0f);
    for(unsigned i = 0; i < layer.Count; ++i)
    {
        const TextMeshEntry& ent = Entries[i+layer.Start];
        RectF r(ent.Coord[0], ent.Coord[1], ent.Coord[2], ent.Coord[3]);

        if (Flags & BF_Clip)
            r.Intersect(ClipBox);
        else
            r.Intersect(Bounds);

        if (!r.IsEmpty())
        {
            float x, y;
            x = r.x1; y = r.y1; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
            x = r.x2; y = r.y1; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
            x = r.x2; y = r.y2; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
            x = r.x1; y = r.y2; mtx.Transform(&x, &y); gen->mTess.AddVertex(x, y);
        }
        colors.PushBack(ent.mColor);
        gen->mTess.ClosePath();
        gen->mTess.FinalizePath(0, i+1, false, false);
    }

    gen->mTess.FUN_142374d40(false);

    bool ret = true;
    if (gen->mTess.GetMeshCount() && gen->mTess.GetVertexCount())
    {
        gen->mTess.Transform(mtx.GetInverse());
        Matrix2F m16i = gen->mTess.StretchTo(-32768+4, -32768+4, 32768-4, 32768-4);

        VertexOutputFill vfill = { gen->mTess.GetMeshVertexCount(0),
                                   gen->mTess.GetMeshTriangleCount(0) * 3,
                                   &DAT_143872f80, 0, 0, 0 };

        ret = verOut->BeginOutput(&vfill, 1, m16i);
        if (ret)
        {
            VertexCountType verCount;
            verCount.VStart = 0; verCount.IStart = 0;
            FUN_142471fb0(&gen->mTess, verOut, &colors[0], verCount);
            verOut->EndOutput();
        }
    }
    else
       ret = FUN_14246ffc0(verOut);

    gen->Clear();
    return ret;
}

}}
}   // namespace f4m_142471010

// @f4 0x1424716f0
namespace f4m_1424716f0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TextMeshProvider.cpp, TextMeshProvider::generateUnderlines
// src: PC_PDB_2019 0x1424716f0

extern "C" float floorf(float);

namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;
typedef float CoordType;

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void Pad4() = 0;
    virtual void Pad5() = 0;
    virtual void Pad6() = 0;
    virtual void Pad7() = 0;
    virtual void Pad8() = 0;
    virtual void Pad9() = 0;
    virtual void Pad10() = 0;
    virtual void Pad11() = 0;
    virtual void Free(void* ptr) = 0;
};

extern MemoryHeap* DAT_146577eb0;
inline MemoryHeap* GetGlobalHeap() { return DAT_146577eb0; }

template<class T, int StaticSize, int SID> class ArrayStaticBuffPOD
{
public:
    ArrayStaticBuffPOD(MemoryHeap* heap = 0) :
        pHeap(heap), Size(0), Reserved(StaticSize), Data(Static)
    {}
    ~ArrayStaticBuffPOD()
    {
        Clear();
    }
    void Clear()
    {
        if (Data != Static)
            DAT_146577eb0->Free(Data);
        Data = Static;
        Size = 0;
    }
    void PushBack(const T& val);
    T& operator [] (UPInt i) { return Data[i]; }
private:
    ArrayStaticBuffPOD(const ArrayStaticBuffPOD& v);
    MemoryHeap* pHeap;
    UPInt       Size;
    UPInt       Reserved;
    T           Static[StaticSize];
    T*          Data;
};

template<class T> class ArrayDH
{
public:
    T& operator [] (UPInt i) { return Data[i]; }
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
    MemoryHeap* pHeap;
};

namespace Render {

class LinearHeap
{
    struct PageType
    {
        unsigned char* pStart;
        unsigned char* pEnd;
        unsigned char* pFree;
    };
public:
    void ClearAndRelease()
    {
        if (MaxPages)
        {
            PageType* page = pPagePool + MaxPages - 1;
            while (MaxPages--)
            {
                if (page->pStart)
                {
                    pHeap->Free(page->pStart);
                }
                --page;
            }
            pHeap->Free(pPagePool);
        }
        pPagePool = pLastPage = 0;
        MaxPages  = 0;
    }
private:
    MemoryHeap* pHeap;
    UPInt       Granularity;
    PageType*   pPagePool;
    PageType*   pLastPage;
    UPInt       MaxPages;
};

class __declspec(align(16)) Matrix2F
{
public:
    float M[2][4];
    Matrix2F()
    {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
    void FUN_1420cfec0(const Matrix2F& m);
    Matrix2F GetInverse() const
    {
        Matrix2F m;
        m.FUN_1420cfec0(*this);
        return m;
    }
    void Transform(float* x, float* y) const
    {
        float tx = *x;
        float ty = *y;
        float rx = M[0][0] * tx + M[0][1] * ty + M[0][3];
        float ry = M[1][0] * tx + M[1][1] * ty + M[1][3];
        *x = rx;
        *y = ry;
    }
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void        Clear() = 0;
    virtual CoordType   GetLastX() const = 0;
    virtual CoordType   GetLastY() const = 0;
    virtual void        AddVertex(CoordType x, CoordType y) = 0;
    virtual void        ClosePath() = 0;
    virtual void        FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                     bool leftComplex, bool rightComplex) = 0;
    virtual void        Transform(const Matrix2F& m) = 0;
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2) = 0;
    virtual unsigned    GetVertexCount() const = 0;
    virtual unsigned    GetMeshCount() const = 0;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const = 0;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const = 0;
};

class StrokerTypes
{
public:
    enum LineCapType { ButtCap, SquareCap, RoundCap };
    enum LineJoinType { MiterJoin, MiterBevelJoin, RoundJoin, BevelJoin };
};

class TessPart : public TessBase
{
public:
    virtual void        Clear();
    virtual CoordType   GetLastX() const;
    virtual CoordType   GetLastY() const;
    virtual void        AddVertex(CoordType x, CoordType y);
    virtual void        ClosePath();
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
    virtual void        Transform(const Matrix2F& m);
    virtual Matrix2F    StretchTo(float x1, float y1, float x2, float y2);
    virtual unsigned    GetVertexCount() const;
    virtual unsigned    GetMeshCount() const;
    virtual unsigned    GetMeshVertexCount(unsigned meshIdx)  const;
    virtual unsigned    GetMeshTriangleCount(unsigned meshIdx) const;
};

template<int N> class TessSized : public TessPart
{
    char Pad[N - sizeof(TessPart)];
};

class StrokerAA : public StrokerTypes, public TessPart
{
public:
    void SetStyleLeft(int v)          { StyleLeft = v; }
    void SetStyleRight(int v)         { StyleRight = v; }
    void SetSolidWidth(CoordType v)   { WidthLeft = WidthRight = v / 2; }
    void SetEdgeAAWidth(CoordType v)  { AaWidthLeft = AaWidthRight = v*2; }
    void SetLineJoin(LineJoinType v)  { LineJoin = v; }
    void SetLineCap(LineCapType v)    { StartLineCap = EndLineCap = v; }
private:
    LineJoinType  LineJoin;
    LineCapType   StartLineCap;
    LineCapType   EndLineCap;
    CoordType     MiterLimit;
    int           StyleLeft;
    int           StyleRight;
    CoordType     WidthLeft;
    CoordType     WidthRight;
    CoordType     AaWidthLeft;
    CoordType     AaWidthRight;
};

struct MeshGenerator
{
    LinearHeap          Heap1;
    LinearHeap          Heap2;
    LinearHeap          Heap3;
    LinearHeap          Heap4;
    TessSized<0x568>    mTess;
    TessSized<0x58>     mStroker;
    TessSized<0xd0>     mStrokeSorter;
    TessSized<0x2a0>    mHairliner;
    StrokerAA           mStrokerAA;

    void Clear()
    {
        TessBase* t = &mTess;
        t->Clear();
        t = &mStroker;
        t->Clear();
        t = &mStrokeSorter;
        t->Clear();
        t = &mHairliner;
        t->Clear();
        t = &mStrokerAA;
        t->Clear();
        Heap1.ClearAndRelease();
        Heap2.ClearAndRelease();
        Heap3.ClearAndRelease();
        Heap4.ClearAndRelease();
    }
};

struct VertexFormat;
extern VertexFormat DAT_143872f80;

class VertexOutput
{
public:
    struct Fill
    {
        unsigned            VertexCount;
        unsigned            IndexCount;
        const VertexFormat* pFormat;
        unsigned            FillIndex0;
        unsigned            FillIndex1;
        UPInt               MergeFlags;
    };
    virtual ~VertexOutput() {}
    virtual bool BeginOutput(const Fill* fills, unsigned fillCount, const Matrix2F& m) = 0;
    virtual void EndOutput() = 0;
};

class Renderer2DImpl
{
public:
    MeshGenerator* GetMeshGen() { return reinterpret_cast<MeshGenerator*>(reinterpret_cast<char*>(this) + 0x58); }
};

enum TextUnderlineStyle
{
    TextUnderline_Single,
    TextUnderline_Thick,
    TextUnderline_Dotted,
    TextUnderline_DottedThick,
    TextUnderline_Dithered,
    TextUnderline_DitheredThick
};

enum MeshGenFlags { Mesh_EdgeAA = 1, Mesh_Mask = 2 };

struct UnderlineEnt
{
    unsigned Style;
    float    x,y;
    float    Len;
};

struct TextMeshEntry
{
    unsigned short LayerType;
    unsigned short TextureId;
    UInt32         mColor;
    void*          pFill;
    UnderlineEnt   EntryData;
    char           PadEnt[8];
};

struct TextMeshLayer
{
    int      Type;
    unsigned Start;
    unsigned Count;
};

class TextMeshProvider
{
public:
    struct VertexCountType
    {
        unsigned VStart;
        unsigned IStart;
        VertexCountType() : VStart(0), IStart(0) {}
    };
private:
    char                Pad0[0x48];
    ArrayDH<TextMeshEntry> Entries;

    void setMeshData(TessBase* tess, VertexOutput* verOut, const UInt32* colors, VertexCountType& verCount);
    bool generateNullVectorMesh(VertexOutput* verOut);
    bool generateUnderlines(Renderer2DImpl* ren, VertexOutput* verOut,
                            const TextMeshLayer& layer, const Matrix2F& mtx, unsigned meshGenFlags);
};

bool TextMeshProvider::generateUnderlines(Renderer2DImpl* ren, VertexOutput* verOut,
                                          const TextMeshLayer& layer, const Matrix2F& mtx,
                                          unsigned meshGenFlags)
{
    ArrayStaticBuffPOD<UInt32, 16, 2> colors(GetGlobalHeap());
    MeshGenerator* gen = ren->GetMeshGen();
    gen->Clear();

    bool edgeAA = ((meshGenFlags & Mesh_EdgeAA) != 0 && (meshGenFlags & Mesh_Mask) == 0);

    gen->mStrokerAA.SetLineCap(StrokerTypes::ButtCap);
    gen->mStrokerAA.SetLineJoin(StrokerTypes::MiterJoin);
    if (edgeAA)
    {
        gen->mStrokerAA.SetSolidWidth(0.0f);
        gen->mStrokerAA.SetEdgeAAWidth(0.48f);
    }
    else
    {
        gen->mStrokerAA.SetSolidWidth(1.0f);
        gen->mStrokerAA.SetEdgeAAWidth(0.0f);
    }

    unsigned i;
    for (i = 0; i < layer.Count; ++i)
    {
        const TextMeshEntry& ent = Entries[i+layer.Start];
        const UnderlineEnt& und = ent.EntryData;

        if (edgeAA)
        {
            if (und.Style == TextUnderline_Thick || und.Style == TextUnderline_DottedThick)
                gen->mStrokerAA.SetSolidWidth(2.0f);
            else
                gen->mStrokerAA.SetSolidWidth(0.0f);

            if (und.Style == TextUnderline_DitheredThick)
                gen->mStrokerAA.SetSolidWidth(0.5f);

            if (und.Style == TextUnderline_Dithered)
                gen->mStrokerAA.SetEdgeAAWidth(0.25f);
            else
                gen->mStrokerAA.SetEdgeAAWidth(0.48f);
        }
        else
        {
            if (und.Style == TextUnderline_Thick || und.Style == TextUnderline_DottedThick)
                gen->mStrokerAA.SetSolidWidth(2.0f);
            else
                gen->mStrokerAA.SetSolidWidth(1.0f);

            if (und.Style == TextUnderline_DitheredThick)
                gen->mStrokerAA.SetSolidWidth(1.5f);

            gen->mStrokerAA.SetEdgeAAWidth(0.0f);
        }

        gen->mStrokerAA.SetStyleLeft(i+1);
        gen->mStrokerAA.SetStyleRight(i+1);
        colors.PushBack(ent.mColor);

        float x1 = und.x;
        float y1 = und.y;
        float x2 = und.x + und.Len;
        float y2 = y1;

        mtx.Transform(&x1, &y1);
        mtx.Transform(&x2, &y2);

        if (und.Style == TextUnderline_Single || und.Style == TextUnderline_Thick)
        {
            gen->mStrokerAA.AddVertex(x1, floorf(y1)+0.5f);
            gen->mStrokerAA.AddVertex(x2, floorf(y2)+0.5f);
            gen->mStrokerAA.FinalizePath(0, 0, false, false);
        }

        float x;
        if (und.Style == TextUnderline_Dotted || und.Style == TextUnderline_DottedThick)
        {
            x1 = floorf(x1)-0.5f;
            x2 = floorf(x2)+0.5f;
            y1 = floorf(y1)+0.5f;
            y2 = floorf(y2)+0.5f;
            for (x = x1; x <= x2; x += 5)
            {
                gen->mStrokerAA.AddVertex(x,   floorf(y1)+0.5f);
                gen->mStrokerAA.AddVertex(x+2, floorf(y2)+0.5f);
                gen->mStrokerAA.FinalizePath(0, 0, false, false);
            }
        }

        if (und.Style == TextUnderline_Dithered || und.Style == TextUnderline_DitheredThick)
        {
            x1 = floorf(x1);
            x2 = floorf(x2)+1;
            y1 = floorf(y1)+0.5f;
            y2 = floorf(y2)+0.5f;
            float dx = 4;
            float dy = 0.75f;
            if (und.Style == TextUnderline_DitheredThick)
            {
                dx = 6;
                dy = 1.25f;
            }
            for (x = x1; x <= x2; x += dx)
            {
                gen->mStrokerAA.AddVertex(x,      floorf(y1)+dy);
                gen->mStrokerAA.AddVertex(x+dx/2, floorf(y2)-dy);
            }
            gen->mStrokerAA.FinalizePath(0, 0, false, false);
        }
    }

    bool ret = true;
    if (gen->mStrokerAA.GetVertexCount())
    {
        gen->mStrokerAA.Transform(mtx.GetInverse());
        Matrix2F m16i = gen->mStrokerAA.StretchTo(-32768+4, -32768+4, 32768-4, 32768-4);

        VertexOutput::Fill vfill = { gen->mStrokerAA.GetMeshVertexCount(0),
                                     gen->mStrokerAA.GetMeshTriangleCount(0) * 3,
                                     &DAT_143872f80, 0, 0, 0 };

        ret = verOut->BeginOutput(&vfill, 1, m16i);
        if (ret)
        {
            VertexCountType verCount;
            setMeshData(&gen->mStrokerAA, verOut, &colors[0], verCount);
            verOut->EndOutput();
        }
    }
    else
        ret = generateNullVectorMesh(verOut);

    gen->mStrokerAA.SetStyleLeft(1);
    gen->mStrokerAA.SetStyleRight(1);
    gen->Clear();
    return true;
}

}}
}   // namespace f4m_1424716f0
