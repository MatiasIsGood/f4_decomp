// src/f4staging/f4blk_142360000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14236b0d0
namespace f4m_14236b0d0 {
struct _Alloc_14236b0d0 {
    void** vtbl;
    void Free(void* p) {
        typedef void (__fastcall *Fn)(void*, void*);
        ((Fn)vtbl[12])(this, p);
    }
};

extern "C" extern _Alloc_14236b0d0* DAT_146577eb0;

struct _Buf_14236b0d0 {
    uint64_t unk00;
    uint64_t size;
    uint8_t unk10[0x8];
    uint8_t inlineBuf[0x360];
    uint8_t* ptr;

    // Frees heap-backed buffer if out-of-line and resets cursor to inline storage.
    // src: reasoned name
    void Reset_14236b0d0();
};

void _Buf_14236b0d0::Reset_14236b0d0() {
    if (ptr != inlineBuf) {
        DAT_146577eb0->Free(ptr);
    }
    ptr = inlineBuf;
    size = 0;
}
}   // namespace f4m_14236b0d0

// @f4 0x14236b140
namespace f4m_14236b140 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_14236b140(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14236b140

// @f4 0x14236b180
namespace f4m_14236b180 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_14236b180(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14236b180

// @f4 0x14236b1c0
namespace f4m_14236b1c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp, Scale9GridInfo::Transform and ::AdjustBounds
// src: PC_PDB_2019 0x14236b1c0

namespace Scaleform { namespace Render {

template<class T> struct Rect
{
    T x1, y1, x2, y2;
    Rect() {}
    Rect(T a, T b, T c, T d) : x1(a), y1(b), x2(c), y2(d) {}
};
typedef Rect<float> RectF;

template<class T> struct Matrix2x4
{
    T M[2][4];
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};
typedef Matrix2x4<float> Matrix2F;

extern const unsigned char DAT_142f00428[13];

struct Scale9GridInfo
{
    char     RefBase[16];
    RectF    Scale9;
    Matrix2F S9gMatrix;
    Matrix2F ShapeMatrix;
    RectF    Bounds;
    RectF    ResultingGrid;
    Matrix2F InverseMatrix;
    Matrix2F ResultingMatrices[9];

    inline unsigned Transform(float* x, float* y) const
    {
        ShapeMatrix.Transform(x, y);
        unsigned areaCode = (*x > ResultingGrid.x2) |
                           ((*y > ResultingGrid.y2) << 1) |
                           ((*x < ResultingGrid.x1) << 2) |
                           ((*y < ResultingGrid.y1) << 3);
        ResultingMatrices[DAT_142f00428[areaCode]].Transform(x, y);
        InverseMatrix.Transform(x, y);
        return areaCode;
    }
    RectF AdjustBounds(const RectF& bounds) const;
};

// src: PC_PDB_2019 0x14236b1c0
RectF Scale9GridInfo::AdjustBounds(const RectF& bounds) const
{
    float x1 = bounds.x1;
    float y1 = bounds.y1;
    float x2 = bounds.x2;
    float y2 = bounds.y1;
    float x3 = bounds.x2;
    float y3 = bounds.y2;
    float x4 = bounds.x1;
    float y4 = bounds.y2;
    Transform(&x1, &y1);
    Transform(&x2, &y2);
    Transform(&x3, &y3);
    Transform(&x4, &y4);

    float xb1=x1, yb1=y1, xb2=x1, yb2=y1;
    if (x2 < xb1) xb1 = x2; if (y2 < yb1) yb1 = y2;
    if (x2 > xb2) xb2 = x2; if (y2 > yb2) yb2 = y2;
    if (x3 < xb1) xb1 = x3; if (y3 < yb1) yb1 = y3;
    if (x3 > xb2) xb2 = x3; if (y3 > yb2) yb2 = y3;
    if (x4 < xb1) xb1 = x4; if (y4 < yb1) yb1 = y4;
    if (x4 > xb2) xb2 = x4; if (y4 > yb2) yb2 = y4;

    return RectF(xb1, yb1, xb2, yb2);
}

}}
}   // namespace f4m_14236b1c0

// @f4 0x14236b700
namespace f4m_14236b700 {
extern "C" void* DAT_146577eb0;

// The object whose inline buffer is at 0x18 and whose data pointer is at 0x378.
// src: reasoned name
struct InlineBuffer
{
    uint8_t m_auGap00[8];
    uint64_t m_uField08;           // 0x08
    uint8_t m_auGap10[8];
    uint8_t m_auInline18[0x360];   // 0x18
    void* m_pField378;             // 0x378
};

// src: reasoned name — frees the heap block and resets the pointer to the inline buffer.
void FUN_14236b700(InlineBuffer* self)
{
    uint8_t* inlineBuffer = self->m_auInline18;
    if (self->m_pField378 != inlineBuffer)
    {
        void* manager = DAT_146577eb0;
        void** vtable = *(void***)manager;
        typedef void (__fastcall * FreeFn)(void*, void*);
        FreeFn freeFn = (FreeFn)vtable[0x60 / sizeof(void*)];
        freeFn(manager, self->m_pField378);
    }

    self->m_pField378 = inlineBuffer;
    self->m_uField08 = 0;
}
}   // namespace f4m_14236b700

// @f4 0x14236b760
namespace f4m_14236b760 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14236b760
extern "C" float sqrtf(float x);

namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
}}}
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
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
};
class RefCountImpl : public RefCountImplCore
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
    inline Matrix2x4(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_0, T v3_Tx, T v4_Shy, T v5_Sy, T v6_0, T v7_Ty);
     Matrix2x4&  Append        (const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);
    Matrix2x4& SetRectToParl(T x1, T y1, T x2, T y2,
                            const T* parl);
    inline Matrix2x4&      Invert();
    inline void			Transform(T* x, T* y) const;
};
template<typename T>
inline void Matrix2x4<T>::Transform(T* x, T* y) const
{
    T tx = *x;
    T ty = *y;
    *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
    *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
}
template<typename T>
Matrix2x4<T>& Matrix2x4<T>::SetParlToParl(const T* src, const T* dst)
{
    SetMatrix(src[2] - src[0], src[4] - src[0],  0, src[0],
              src[3] - src[1], src[5] - src[1], 0, src[1]);
    Matrix2x4 d(dst[2] - dst[0], dst[4] - dst[0], 0, dst[0],
                dst[3] - dst[1], dst[5] - dst[1], 0, dst[1]);
    Invert();
    Append(d);
    return *this;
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
struct Scale9GridInfo : public RefCountBase<Scale9GridInfo, StatRender_TreeCache_Mem>
{
    RectF               Scale9;
    Matrix2F            S9gMatrix;
    Matrix2F            ShapeMatrix;
    RectF               Bounds;
    RectF               ResultingGrid;
    Matrix2F            InverseMatrix;
    Matrix2F            ResultingMatrices[9];
    void        Compute();
};
}}
namespace Scaleform { namespace Render {
void Scale9GridInfo::Compute()
{
    float gx1 = Scale9.x1;
    float gy1 = Scale9.y1;
    float gx2 = Scale9.x2;
    float gy2 = Scale9.y2;
    float bx1 = Bounds.x1;
    float by1 = Bounds.y1;
    float bx2 = Bounds.x2;
    float by2 = Bounds.y2;
    if (bx1 >= gx1) bx1 = gx1-0.9f;
    if (by1 >= gy1) by1 = gy1-0.9f;
    if (bx2 <= gx2) bx2 = gx1+0.9f;
    if (by2 <= gy2) by2 = gy1+0.9f;
    float tx1 = bx1;
    float ty1 = by1;
    float tx2 = bx2;
    float ty2 = by1;
    float tx3 = bx2;
    float ty3 = by2;
    float tx4 = bx1;
    float ty4 = by2;
    S9gMatrix.Transform(&tx1, &ty1);
    S9gMatrix.Transform(&tx2, &ty2);
    S9gMatrix.Transform(&tx3, &ty3);
    S9gMatrix.Transform(&tx4, &ty4);
    float w = Math2D::Distance(tx1, ty1, tx2, ty2);
    float h = Math2D::Distance(tx2, ty2, tx3, ty3);
    if (w == 0) w = 0.001f;
    if (h == 0) h = 0.001f;
    float kx1 = (gx1 - bx1) / w;
    float ky1 = (gy1 - by1) / h;
    float kx2 = (bx2 - gx2) / w;
    float ky2 = (by2 - gy2) / h;
    float d = kx1 + kx2;
    if (d > 1)
    {
        d += 0.05f;
        kx1 /= d;
        kx2 /= d;
    }
    d = ky1 + ky2;
    if (d > 1)
    {
        d += 0.05f;
        ky1 /= d;
        ky2 /= d;
    }
    float ox1 = tx1 + (tx2-tx1) * kx1;
    float oy1 = ty1 + (ty2-ty1) * kx1;
    float ox2 = tx2 - (tx2-tx1) * kx2;
    float oy2 = ty2 - (ty2-ty1) * kx2;
    float ox3 = tx2 + (tx3-tx2) * ky1;
    float oy3 = ty2 + (ty3-ty2) * ky1;
    float ox4 = tx3 - (tx3-tx2) * ky2;
    float oy4 = ty3 - (ty3-ty2) * ky2;
    float ox5 = tx3 - (tx3-tx4) * kx2;
    float oy5 = ty3 - (ty3-ty4) * kx2;
    float ox6 = tx4 + (tx3-tx4) * kx1;
    float oy6 = ty4 + (ty3-ty4) * kx1;
    float ox7 = tx4 - (tx4-tx1) * ky2;
    float oy7 = ty4 - (ty4-ty1) * ky2;
    float ox8 = tx1 + (tx4-tx1) * ky1;
    float oy8 = ty1 + (ty4-ty1) * ky1;
    float ix1 = ox8 + (tx2-tx1) * kx1;
    float iy1 = oy8 + (ty2-ty1) * kx1;
    float ix2 = ox3 - (tx2-tx1) * kx2;
    float iy2 = oy3 - (ty2-ty1) * kx2;
    float ix3 = ox4 - (tx3-tx4) * kx2;
    float iy3 = oy4 - (ty3-ty4) * kx2;
    float ix4 = ox7 + (tx3-tx4) * kx1;
    float iy4 = oy7 + (ty3-ty4) * kx1;
    float pr[6];
    { pr[0]=tx1; pr[1]=ty1; pr[2]=ox1; pr[3]=oy1; pr[4]=ix1; pr[5]=iy1; }; ResultingMatrices[0].SetRectToParl(bx1, by1, gx1, gy1, pr);
    { pr[0]=ox1; pr[1]=oy1; pr[2]=ox2; pr[3]=oy2; pr[4]=ix2; pr[5]=iy2; }; ResultingMatrices[1].SetRectToParl(gx1, by1, gx2, gy1, pr);
    { pr[0]=ox2; pr[1]=oy2; pr[2]=tx2; pr[3]=ty2; pr[4]=ox3; pr[5]=oy3; }; ResultingMatrices[2].SetRectToParl(gx2, by1, bx2, gy1, pr);
    { pr[0]=ox8; pr[1]=oy8; pr[2]=ix1; pr[3]=iy1; pr[4]=ix4; pr[5]=iy4; }; ResultingMatrices[3].SetRectToParl(bx1, gy1, gx1, gy2, pr);
    { pr[0]=ix1; pr[1]=iy1; pr[2]=ix2; pr[3]=iy2; pr[4]=ix3; pr[5]=iy3; }; ResultingMatrices[4].SetRectToParl(gx1, gy1, gx2, gy2, pr);
    { pr[0]=ix2; pr[1]=iy2; pr[2]=ox3; pr[3]=oy3; pr[4]=ox4; pr[5]=oy4; }; ResultingMatrices[5].SetRectToParl(gx2, gy1, bx2, gy2, pr);
    { pr[0]=ox7; pr[1]=oy7; pr[2]=ix4; pr[3]=iy4; pr[4]=ox6; pr[5]=oy6; }; ResultingMatrices[6].SetRectToParl(bx1, gy2, gx1, by2, pr);
    { pr[0]=ix4; pr[1]=iy4; pr[2]=ix3; pr[3]=iy3; pr[4]=ox5; pr[5]=oy5; }; ResultingMatrices[7].SetRectToParl(gx1, gy2, gx2, by2, pr);
    { pr[0]=ix3; pr[1]=iy3; pr[2]=ox4; pr[3]=oy4; pr[4]=tx3; pr[5]=ty3; }; ResultingMatrices[8].SetRectToParl(gx2, gy2, bx2, by2, pr);
    ResultingGrid.x1 = gx1;
    ResultingGrid.y1 = gy1;
    ResultingGrid.x2 = gx2;
    ResultingGrid.y2 = gy2;
}
}}
}   // namespace f4m_14236b760
