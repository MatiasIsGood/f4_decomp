// src/f4staging/f4blk_142100000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

// @f4 0x14210c0b0
namespace f4m_14210c0b0 {
struct Object_14210c0b0 {
    void* object;              
    void* key;                 
    uint64_t unk10;            
    uint32_t index;            
    uint32_t unk1c;            
};

struct RefCounted_14210c0b0 {
    uint64_t unk00;            
    uint64_t refCount;         
};

struct Owner_14210c0b0 {
    uint8_t unk0000[0x3128];   
    Object_14210c0b0* entries;  
    uint64_t count;            
};

void* FUN_1421e6400(void* source);
void FUN_142141350(void* object);

void FUN_14210c0b0(Owner_14210c0b0* owner, void* key, void* source)
{
    uint64_t count = owner->count;
    void* newObject = 0;
    uint64_t index = 0;
    if (count != 0) {
        Object_14210c0b0* entries = owner->entries;
        do {
            if (entries[index].key == key) {
                Object_14210c0b0* entry = &entries[index];
                if (source != 0) {
                    newObject = FUN_1421e6400(source);
                    if (newObject != 0)
                        ((RefCounted_14210c0b0*)newObject)->refCount++;
                }
                void* oldObject = entry->object;
                if (oldObject != 0) {
                    if (--((RefCounted_14210c0b0*)oldObject)->refCount == 0)
                        FUN_142141350(oldObject);
                }
                entry->object = newObject;
                entry->index = -1;
                break;
            }
        } while (++index < count);
    }
}
}   // namespace f4m_14210c0b0

// @f4 0x14210c140
namespace f4m_14210c140 {
class Child {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void Refresh();
};

struct ChildEntry {
    uint64_t key;
    Child* child;
};

struct Panel {
    uint8_t pad0[0x58];
    ChildEntry* entries;
    uint64_t count;
    uint8_t pad1[0xf0 - 0x68];
    float currentX;
    float currentY;
    float targetX;
    float targetY;
};

void FUN_14210c140(Panel* panel)
{
    if (panel->targetX == panel->currentX && panel->targetY == panel->currentY)
        return;
    for (uint32_t i = 0; i < panel->count; ++i) {
        Child* child = panel->entries[i].child;
        if (child)
            child->Refresh();
    }
}
}   // namespace f4m_14210c140

// @f4 0x14210c1b0
namespace f4m_14210c1b0 {
// src: Scaleform GFx 4.3.28, GFx/GFx_PlayerImpl.cpp, MovieImpl::UpdateViewport
// src: PC_PDB_2019 0x14210c1b0
namespace Scaleform {

namespace Render {

template<typename T>
class __declspec(align(16)) Rect
{
public:
    T x1, y1, x2, y2;
    Rect() {}
    Rect(T xx1, T yy1, T xx2, T yy2) : x1(xx1), y1(yy1), x2(xx2), y2(yy2) {}
    Rect(const Rect& r) : x1(r.x1), y1(r.y1), x2(r.x2), y2(r.y2) {}
    Rect& operator = (const Rect& r) { x1 = r.x1; y1 = r.y1; x2 = r.x2; y2 = r.y2; return *this; }
    T Width() const  { return x2 - x1; }
    T Height() const { return y2 - y1; }
    void SetWidth(T w)  { x2 = x1 + w; }
    void SetHeight(T h) { y2 = y1 + h; }
    bool operator != (const Rect& r) const { return ((x1 != r.x1) || (x2 != r.x2) || (y1 != r.y1) || (y2 != r.y2)); }
};
typedef Rect<float> RectF;

template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <typename T> T PixelsToTwips(T x) { return T((x) * T(20.)); }
template <> inline float  TwipsToPixels(float x)  { return x * 0.05f; }
template <> inline double TwipsToPixels(double x) { return x * 0.05;  }

} // Render

namespace Alg {
template<class T> inline T Max(const T& a, const T& b) { return (b < a) ? a : b; }
}

namespace GFx {

using Render::RectF;
using Render::TwipsToPixels;
using Render::PixelsToTwips;

struct MovieDataHeaderHolder
{
    char pad[0x60];
    RectF FrameRect;
};
struct MovieDataDef
{
    char pad[0x40];
    MovieDataHeaderHolder* pData;
};
struct MovieBindData
{
    char pad[0x18];
    MovieDataDef* pDataDef;
};
struct MovieDefImpl
{
    char pad[0x38];
    MovieBindData* pBindData;
    const RectF& GetFrameRectInTwips() const { return pBindData->pDataDef->pData->FrameRect; }
};

class Viewport
{
public:
    int BufferWidth, BufferHeight;
    int Left, Top;
    int Width, Height;
    int ScissorLeft, ScissorTop;
    int ScissorWidth, ScissorHeight;
    unsigned Flags;
    float Scale;
    float AspectRatio;
};

class MovieImpl
{
public:
    enum ScaleModeType { SM_NoScale, SM_ShowAll, SM_ExactFit, SM_NoBorder };
    enum AlignType
    {
        Align_Center, Align_TopCenter, Align_BottomCenter, Align_CenterLeft, Align_CenterRight,
        Align_TopLeft, Align_TopRight, Align_BottomLeft, Align_BottomRight
    };

    char pad0[0x48];
    MovieDefImpl* pMainMovieDef;
    char pad1[0xa0 - 0x50];
    Viewport mViewport;
    float PixelScale;
    float ViewScaleX;
    float ViewScaleY;
    float ViewOffsetX;
    float ViewOffsetY;
    ScaleModeType ViewScaleMode;
    AlignType ViewAlignment;
    RectF VisibleFrameRect;

    void FUN_142108270();   // ResetViewportMatrix
    void FUN_14210c140();   // UpdateViewAndPerspective
    void UpdateViewport();
};

void MovieImpl::UpdateViewport()
{
    RectF prevVisibleFrameRect = VisibleFrameRect;
    float prevViewOffsetX       = ViewOffsetX;
    float prevViewOffsetY       = ViewOffsetY;
    float prevViewScaleX        = ViewScaleX;
    float prevViewScaleY        = ViewScaleY;
    float prevPixelScale        = PixelScale;

    if (pMainMovieDef)
    {
        RectF viewportRect(PixelsToTwips(float(mViewport.Left)),
            PixelsToTwips(float(mViewport.Top)),
            PixelsToTwips(float(mViewport.Left + mViewport.Width)),
            PixelsToTwips(float(mViewport.Top + mViewport.Height)));
        const float viewWidth = viewportRect.Width();
        const float viewHeight = viewportRect.Height();
        const float frameWidth = pMainMovieDef->GetFrameRectInTwips().Width();
        const float frameHeight = pMainMovieDef->GetFrameRectInTwips().Height();
        switch(ViewScaleMode)
        {
        case SM_NoScale:
            {
                const float scaledViewWidth  = viewWidth * mViewport.AspectRatio * mViewport.Scale;
                const float scaledViewHieght = viewHeight * mViewport.Scale;

                switch(ViewAlignment)
                {
                case Align_Center:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                case Align_TopLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_TopCenter:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_TopRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = 0;
                    break;
                case Align_BottomLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_BottomCenter:
                    VisibleFrameRect.x1 = (float)PixelsToTwips((int)TwipsToPixels(frameWidth/2 - scaledViewWidth/2));
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_BottomRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = frameHeight - scaledViewHieght;
                    break;
                case Align_CenterLeft:
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                case Align_CenterRight:
                    VisibleFrameRect.x1 = frameWidth - scaledViewWidth;
                    VisibleFrameRect.y1  = (float)PixelsToTwips((int)TwipsToPixels(frameHeight/2 - scaledViewHieght/2));
                    break;
                }
                VisibleFrameRect.SetWidth(scaledViewWidth);
                VisibleFrameRect.SetHeight(scaledViewHieght);
                ViewOffsetX = TwipsToPixels(VisibleFrameRect.x1);
                ViewOffsetY = TwipsToPixels(VisibleFrameRect.y1);
                ViewScaleX = mViewport.AspectRatio * mViewport.Scale;
                ViewScaleY = mViewport.Scale;
                break;
            }
        case SM_ShowAll:
        case SM_NoBorder:
            {
                const float viewWidthWithRatio = viewWidth * mViewport.AspectRatio;
                if ((ViewScaleMode == SM_ShowAll && viewWidthWithRatio/frameWidth < viewHeight/frameHeight) ||
                    (ViewScaleMode == SM_NoBorder && viewWidthWithRatio/frameWidth > viewHeight/frameHeight))
                {
                    float visibleHeight = frameWidth * viewHeight / viewWidthWithRatio;
                    VisibleFrameRect.x1 = 0;
                    VisibleFrameRect.y1 = frameHeight/2 - visibleHeight/2;
                    VisibleFrameRect.SetWidth(frameWidth);
                    VisibleFrameRect.SetHeight(visibleHeight);

                    ViewOffsetX = 0;
                    ViewOffsetY = TwipsToPixels(VisibleFrameRect.y1);
                    ViewScaleX = viewWidth ? (frameWidth / viewWidth) : 0.0f;
                    ViewScaleY = ViewScaleX / mViewport.AspectRatio;
                }
                else
                {
                    float visibleWidth = frameHeight * viewWidthWithRatio / viewHeight;
                    VisibleFrameRect.x1 = frameWidth/2 - visibleWidth/2;
                    VisibleFrameRect.y1 = 0;
                    VisibleFrameRect.SetWidth(visibleWidth);
                    VisibleFrameRect.SetHeight(frameHeight);

                    ViewOffsetX = TwipsToPixels(VisibleFrameRect.x1);
                    ViewOffsetY = 0;
                    ViewScaleY = viewHeight ? (frameHeight / viewHeight) : 0.0f;
                    ViewScaleX = ViewScaleY * mViewport.AspectRatio;
                }
            }
            break;
        case SM_ExactFit:
            VisibleFrameRect.x1 = VisibleFrameRect.y1 = 0;
            VisibleFrameRect.SetWidth(frameWidth);
            VisibleFrameRect.SetHeight(frameHeight);
            ViewOffsetX = ViewOffsetY = 0;
            ViewScaleX = viewWidth  ? (VisibleFrameRect.Width() / viewWidth) : 0.0f;
            ViewScaleY = viewHeight ? (VisibleFrameRect.Height() / viewHeight) : 0.0f;
            break;
        }
        PixelScale = Alg::Max((ViewScaleX == 0) ? 0.005f : 1.0f/ViewScaleX,
                           (ViewScaleY == 0) ? 0.005f : 1.0f/ViewScaleY);
    }
    else
    {
        ViewOffsetX = ViewOffsetY = 0;
        ViewScaleX = ViewScaleY = 1.0f;
        PixelScale = TwipsToPixels(float(20.0f));
    }

    FUN_142108270();

    if (prevVisibleFrameRect != VisibleFrameRect || prevViewOffsetX != ViewOffsetX ||
        prevViewOffsetY      != ViewOffsetY      || prevViewScaleX  != ViewScaleX  ||
        prevViewScaleY       != ViewScaleY       || prevPixelScale  != PixelScale)
    {
        FUN_14210c140();
    }
}

}}
}   // namespace f4m_14210c1b0

// @f4 0x14210c8f0
namespace f4m_14210c8f0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Point3
{
public:
    T Dot(const Point3& p) const { return x * p.x + y * p.y + z * p.z; }

    // Sets this point to the cross product a x b.
    void Cross(const Point3& a, const Point3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    void Normalize()
    {
        T length = sqrt(x * x + y * y + z * z);
        x /= length;
        y /= length;
        z /= length;
    }

    T x;
    T y;
    T z;
};

template<typename T>
class Matrix3x4
{
public:
    // View (camera) matrix for a camera at eyePt looking along zAxis, with upVec giving the up direction.
    // src: PC_PDB_2019 0x14210c8f0
    void View(const Point3<T>& eyePt, const Point3<T>& zAxis, const Point3<T>& upVec)
    {
        Point3<T> xAxis;
        xAxis.Cross(upVec, zAxis);
        xAxis.Normalize();
        Point3<T> yAxis;
        yAxis.Cross(zAxis, xAxis);

        M[0][0] = xAxis.x;
        M[0][1] = xAxis.y;
        M[0][2] = xAxis.z;
        M[0][3] = -xAxis.Dot(eyePt);
        M[1][0] = yAxis.x;
        M[1][1] = yAxis.y;
        M[1][2] = yAxis.z;
        M[1][3] = -yAxis.Dot(eyePt);
        M[2][0] = zAxis.x;
        M[2][1] = zAxis.y;
        M[2][2] = zAxis.z;
        M[2][3] = -zAxis.Dot(eyePt);
    }

    T M[3][4];
};

template void Matrix3x4<float>::View(const Point3<float>& eyePt, const Point3<float>& zAxis, const Point3<float>& upVec);

}
}
}   // namespace f4m_14210c8f0

// @f4 0x14210cad0
namespace f4m_14210cad0 {
float FUN_142937ace(float, float, float);
uint64_t FUN_14210c8f0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14210cad0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
    };
    LocalHelperState1 localState1;
    const float value201 = *reinterpret_cast<const float*>(arg3);
    const float value301 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value361 = *reinterpret_cast<const float*>(arg2);
    const float value581 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float value631 = *reinterpret_cast<const float*>(arg3 + 0x8);
    const float value731 = *reinterpret_cast<const float*>(arg2 + 0x8);
    const float callResult1031 = FUN_142937ace(((((value201 - value361) * (value201 - value361)) + ((value301 - value581) * (value301 - value581))) + ((value631 - value731) * (value631 - value731))), ((value301 - value581) * (value301 - value581)), ((value631 - value731) * (value631 - value731)));
    localState1.value1 = ((value201 - value361) / callResult1031);
    localState1.value2 = ((value301 - value581) / callResult1031);
    localState1.value3 = ((value631 - value731) / callResult1031);
    const uint64_t callResult1541 = FUN_14210c8f0(arg1, arg2, reinterpret_cast<uintptr_t>(&localState1), arg4);
    return callResult1541;
}
}   // namespace f4m_14210cad0

// @f4 0x14210cb90
namespace f4m_14210cb90 {
float FUN_142937ace(float, float, float);
uint64_t FUN_14210c8f0(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t FUN_14210cb90(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        float value1;
        float value2;
        float value3;
    };
    LocalHelperState1 localState1;
    const float value201 = *reinterpret_cast<const float*>(arg2);
    const float value291 = *reinterpret_cast<const float*>(arg2 + 0x4);
    const float value341 = *reinterpret_cast<const float*>(arg3);
    const float value571 = *reinterpret_cast<const float*>(arg3 + 0x4);
    const float value631 = *reinterpret_cast<const float*>(arg2 + 0x8);
    const float value731 = *reinterpret_cast<const float*>(arg3 + 0x8);
    const float callResult1031 = FUN_142937ace(((((value201 - value341) * (value201 - value341)) + ((value291 - value571) * (value291 - value571))) + ((value631 - value731) * (value631 - value731))), ((value291 - value571) * (value291 - value571)), ((value631 - value731) * (value631 - value731)));
    localState1.value1 = ((value201 - value341) / callResult1031);
    localState1.value2 = ((value291 - value571) / callResult1031);
    localState1.value3 = ((value631 - value731) / callResult1031);
    const uint64_t callResult1541 = FUN_14210c8f0(arg1, arg2, reinterpret_cast<uintptr_t>(&localState1), arg4);
    return callResult1541;
}
}   // namespace f4m_14210cb90

// @f4 0x14210cf40
namespace f4m_14210cf40 {
class BSFixedStringCS { public: BSFixedStringCS(); const char* data; };

struct Matrix3x4F
{
	union { float M[3][4]; uint64_t Q[6]; };
	Matrix3x4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; }
};
struct Matrix4F
{
	union { float M[4][4]; uint64_t Q[8]; };
	Matrix4F() { memset(M[0], 0, 16); memset(M[1], 0, 16); memset(M[2], 0, 16); memset(M[3], 0, 16); M[0][0] = 1.0f; M[1][1] = 1.0f; M[2][2] = 1.0f; M[3][3] = 1.0f; }
};

class BSGFxDisplayObject
{
public:
	struct DisplayObjectInit
	{
		DisplayObjectInit();
		uint8_t unk00[0x60];
		Matrix3x4F matrix3D;    // 60
		Matrix4F projection;    // 90
		uint32_t unkD0;
		uint16_t flags;         // D4
		uint8_t unkD6[0xe0 - 0xd6];
		BSFixedStringCS name;   // E0
		BSFixedStringCS path;   // E8
		int32_t index;          // F0
		uint64_t unkF8;
		uint64_t unk100;
		struct Ptr { Ptr() : p(0) {} void* p; } unk108;
	};
};

// src: PC_PDB_2019 0x14210cf40
BSGFxDisplayObject::DisplayObjectInit::DisplayObjectInit() : flags(0), index(-1), unkF8(0), unk100(0)
{
}
}   // namespace f4m_14210cf40
