// src/f4staging/f4blk_142100000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x142104160
namespace f4m_142104160 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142104160
namespace Scaleform {
typedef size_t              UPInt;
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
}
namespace Scaleform {
class RefCountImplCore
{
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
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat>
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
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
}
namespace Scaleform {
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
    inline T Width() const     { return x2-x1; }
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
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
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
namespace Scaleform { namespace Render {
template <class T>
class Point3
{
public:
    T   x;
    T   y;
    T   z;
    inline Point3(T x2, T y2, T z2)               { SetPoint(x2,y2, z2); }
    inline void SetPoint(T x2, T y2, T z2)         { x=x2; y=y2; z=z2;}
    inline T Magnitude() const                     { return sqrt(x*x+y*y+z*z); }
    inline void Normalize()
    {
        T length = Magnitude();
        x = x/length;
        y = y/length;
        z = z/length;
    }
    inline const Point3<T>   operator - (const Point3<T> &pt) const  { return Point3<T>(x-pt.x, y-pt.y, z-pt.z); }
};
typedef Point3<float> Point3F;
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    public:
         void ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec);
         void ViewLH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec);
         void View  (const Point3<T>& eyePt, const Point3<T>& viewVector, const Point3<T>& upVec);
    };
    template<typename T>
    inline void Matrix3x4<T>::ViewRH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (eyePt - lookAtPt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }
    template<typename T>
    inline void Matrix3x4<T>::ViewLH(const Point3<T>& eyePt, const Point3<T>& lookAtPt, const Point3<T>& upVec)
    {
        Point3<T> zAxis = (lookAtPt - eyePt);
        zAxis.Normalize();
        View(eyePt, zAxis, upVec);
    }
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
public:
     void PerspectiveOffCenterLH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void PerspectiveOffCenterRH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void OrthoOffCenterRH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
     void OrthoOffCenterLH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};
typedef Matrix4x4<float>    Matrix4F;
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
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
};
}}}
namespace Scaleform {
namespace GFx {
class Movie : public RefCountBase<Movie, StatMV_Other_Mem>, public StateBag
{
};
}}
namespace Scaleform {
namespace GFx {
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, StatMV_MovieClip_Mem>,
                          public LogBase<DisplayObjectBase>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class MovieImpl : public Movie
{
public:
    static void MakeViewAndPersp3D(Matrix3F *matView, Matrix4F *matPersp,
        const RectF &vfr,
        const PointF &projCenter,
        float fieldOfView=55.0f,
        float focalLength=0,
        bool bInvertY=false);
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
void MovieImpl::MakeViewAndPersp3D(Matrix3F *matView, Matrix4F *matPersp,
                                   const RectF &frameRect,
                                   const PointF &projCenter,
                                   float fieldOfView,
                                   float focalLength,
                                   bool bInvertY)
{
    float displayWidth = fabs(frameRect.Width());
    const float nearZ = focalLength ? focalLength / 100.0f : 1.0f;
    const float farZ  = focalLength ? focalLength * 100.0f : Alg::Max(displayWidth, 100000.0f);
    float r = frameRect.x2 - projCenter.x;
    float l = -(projCenter.x - frameRect.x1);
    float b = -(frameRect.y2 - projCenter.y);
    float t = projCenter.y - frameRect.y1;
    float fovYAngle = (float)(double(fieldOfView)*((double(3.14159265358979323846)))/(double(180.0)));
    float pixelPerUnitRatio = displayWidth*.5f;
    float eyeZ;
    if (focalLength)
        eyeZ = focalLength;
    else
        eyeZ = (fieldOfView <= 0) ? pixelPerUnitRatio : (pixelPerUnitRatio/tanf(fovYAngle/2.f));
    if (matView)
    {
        Point3F vEyePt( projCenter.x, projCenter.y, (-eyeZ < -farZ) ? -farZ : -eyeZ);
        Point3F vLookatPt(projCenter.x, projCenter.y, 0);
        Point3F vUpVec( 0, bInvertY ? 1.f : -1.f, 0 );
        if (bInvertY)
            matView->ViewLH(vEyePt, vLookatPt, vUpVec );
        else
            matView->ViewRH(vEyePt, vLookatPt, vUpVec );
    }
    if (matPersp)
    {
        if (fieldOfView <= 0)
        {
            if (bInvertY)
                matPersp->OrthoOffCenterLH(l, r, b, t, nearZ, farZ);
            else
                matPersp->OrthoOffCenterRH(l, r, b, t, nearZ, farZ);
        }
        else
        {
            if (bInvertY)
                matPersp->PerspectiveOffCenterLH(eyeZ, l, r, b, t, nearZ, farZ);
            else
                matPersp->PerspectiveOffCenterRH(eyeZ, l, r, b, t, nearZ, farZ);
        }
    }
}
}}
}   // namespace f4m_142104160

// @f4 0x1421044f0
namespace f4m_1421044f0 {
int FUN_1421246d0(void* object, void* context);

struct Node_1421044f0;

struct NodeVTable_1421044f0
{
    void* unk00;
    void* (*unk08)(Node_1421044f0* self);
};

struct Node_1421044f0
{
    NodeVTable_1421044f0* vtable;
    uint8_t unk08[0x14];
    uint32_t mask;
};

bool FUN_1421044f0(Node_1421044f0* node, void* context, uint32_t flags)
{
    uint32_t bits = flags;
    uint32_t high = (flags & 0x300) != 0 ? 0xFFFFFFFFu : 0u;
    uint32_t low = (flags & 0x10) | 3;
    uint32_t mask = (high & 0x300) | low;
    mask &= node->mask;
    uint32_t expected = bits & 0x313;
    if (mask == expected)
    {
        void* object = node->vtable->unk08(node);
        if (FUN_1421246d0(object, context) == 0)
            return true;
    }
    return false;
}
}   // namespace f4m_1421044f0

// @f4 0x1421045b0
namespace f4m_1421045b0 {
struct Point3F {
    float x;
    float y;
    float z;

    void FUN_1421045b0();
};

// Scales the point to unit length.
void Point3F::FUN_1421045b0() {
    float length = sqrtf(x * x + y * y + z * z);
    x /= length;
    y /= length;
    z /= length;
}
}   // namespace f4m_1421045b0

// @f4 0x142104630
namespace f4m_142104630 {
namespace Scaleform
{
	namespace Render
	{
		template <class T>
		class Point  // src: Scaleform SDK
		{
		public:
			Point() {}
			Point(T a_x, T a_y) : x(a_x), y(a_y) {}

			T x, y;
		};

		template <class T>
		class Matrix2x4  // src: Scaleform SDK
		{
		public:
			void TransformByInverse(Point<T>* a_result, const Point<T>& a_point) const;

			T m[2][4];
		};
	}

	namespace GFx
	{
		class InputEventsQueue  // src: Scaleform SDK
		{
		public:
			void AddMouseMove(unsigned a_mouseIndex, const Render::Point<float>& a_pos);
			void AddMouseButtonEvent(unsigned a_mouseIndex, const Render::Point<float>& a_pos, unsigned a_buttonsSt, unsigned a_flags);
		};

		struct MouseState
		{
			uint8_t  unk00[0x30];
			uint32_t buttonsState;  // 30
			uint8_t  unk34[0x1C];
		};

		class MovieImpl  // src: Scaleform SDK
		{
		public:
			void FUN_142104630(float a_x, float a_y, unsigned a_buttons, unsigned a_mouseIndex);

			uint8_t                   unk0000[0x110];
			Render::Matrix2x4<float>  viewportMatrix;  // 0110
			uint8_t                   unk0130[0x138];
			InputEventsQueue          inputEvents;     // 0268
			uint8_t                   unk0269[0x1F67];
			MouseState                mouseState[1];   // 21D0 (GFX_MAX_MICE_SUPPORTED = 1)
			uint32_t                  mouseCount;      // 2220
		};
	}
}

using namespace Scaleform;
using namespace Scaleform::GFx;

void MovieImpl::FUN_142104630(float a_x, float a_y, unsigned a_buttons, unsigned a_mouseIndex)
{
	Render::Point<float> point;
	viewportMatrix.TransformByInverse(&point, Render::Point<float>(a_x, a_y));
	if (a_mouseIndex >= mouseCount)
		return;
	inputEvents.AddMouseMove(a_mouseIndex, point);
	unsigned prevButtons = mouseState[a_mouseIndex].buttonsState;
	unsigned mask = 1;
	for (unsigned i = 0; i < 16; ++i, mask <<= 1) {
		unsigned curButton = a_buttons & mask;
		if (curButton && !(prevButtons & mask))
			inputEvents.AddMouseButtonEvent(a_mouseIndex, point, curButton, 0);
		else if ((prevButtons & mask) && !curButton)
			inputEvents.AddMouseButtonEvent(a_mouseIndex, point, mask & prevButtons, 0x80);
	}
}
}   // namespace f4m_142104630

// @f4 0x1421047d0
namespace f4m_1421047d0 {
struct Matrix4 { float m[16]; };
void FUN_1421047d0(Matrix4* self, float left, float right, float top, float bottom, float nearPlane, float farPlane)
{
    memset(self, 0, sizeof(*self));
    self->m[0] = 2.0f / (right - left);
    self->m[5] = 2.0f / (bottom - top);
    self->m[10] = 1.0f / (farPlane - nearPlane);
    self->m[11] = nearPlane / (nearPlane - farPlane);
    self->m[3] = (left + right) / (left - right);
    self->m[7] = (top + bottom) / (top - bottom);
    self->m[15] = 1.0f;
}
}   // namespace f4m_1421047d0

// @f4 0x1421048c0
namespace f4m_1421048c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h, Matrix4x4<T>::OrthoOffCenterRH (float)
// src: PC_PDB_2019 0x1421048c0
typedef unsigned long long size_t;
extern "C" void* memset(void* dest, int value, size_t count);

namespace Scaleform { namespace Render {

template<typename T> class Matrix4x4
{
public:
    T M[4][4];

    void Clear() { memset(M, 0, sizeof(M)); }
    void OrthoOffCenterRH(T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};

template<>
void Matrix4x4<float>::OrthoOffCenterRH(float viewMinX, float viewMaxX, float viewMinY, float viewMaxY, float fNearZ, float fFarZ)
{
    Clear();

    float dz = fNearZ - fFarZ;
    M[0][0] = 2.f / (viewMaxX-viewMinX);
    M[1][1] = 2.f / (viewMaxY-viewMinY);
    M[2][2] = 1.f / dz;
    M[2][3] = fNearZ / dz;
    M[3][3] = 1;
    M[0][3] = (viewMinX+viewMaxX) / (viewMinX-viewMaxX);
    M[1][3] = (viewMinY+viewMaxY) / (viewMinY-viewMaxY);
}

}}
}   // namespace f4m_1421048c0

// @f4 0x1421049b0
namespace f4m_1421049b0 {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix4x4
{
public:
    void Clear() { memset(M, 0, sizeof(M)); }

    // Left-handed perspective projection of the view window [l, r] x [b, t] at focal distance f, with depth range [zn, zf].
    // src: PC_PDB_2019 0x1421049b0
    void PerspectiveOffCenterLH(T f, T l, T r, T b, T t, T zn, T zf)
    {
        Clear();
        M[0][0] = 2.0f * f / (r - l);
        M[1][1] = 2.0f * f / (t - b);
        M[2][2] = zf / (zf - zn);
        M[3][2] = 1.0f;
        M[2][3] = zn * zf / (zn - zf);
        M[0][2] = (l + r) / (l - r);
        M[1][2] = (b + t) / (b - t);
    }

    T M[4][4];
};

template void Matrix4x4<float>::PerspectiveOffCenterLH(float f, float l, float r, float b, float t, float zn, float zf);

}
}
}   // namespace f4m_1421049b0

// @f4 0x142104aa0
namespace f4m_142104aa0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h (Matrix4x4<T>::PerspectiveOffCenterRH, Clear)
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix4x4.h (Matrix4x4Data<float> with SF_SIMD_ALIGN)
// src: PC_PDB_2019 0x142104aa0

namespace Scaleform {
namespace Render {

template<typename T> class Matrix4x4Data
{
public:
    static const unsigned Rows = 4;
    T M[Rows][4];
};

template<> class Matrix4x4Data<float>
{
public:
    static const unsigned Rows = 4;
    __declspec(align(16)) float M[Rows][4];   // SF_SIMD_ALIGN (SF_SIMD_SSE.h:27)
};

template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
    using Matrix4x4Data<T>::M;

    void Clear() { memset(M, 0, sizeof(M)); }

    void PerspectiveOffCenterRH(T focalLength, T viewMinX, T viewMaxX, T viewMinY, T viewMaxY, T fNearZ, T fFarZ);
};

template<>
void Matrix4x4<float>::PerspectiveOffCenterRH(float focalLength, float viewMinX, float viewMaxX,
                                              float viewMinY, float viewMaxY, float fNearZ, float fFarZ)
{
    Clear();

    float dz = fNearZ - fFarZ;
    M[0][0] = 2.f * focalLength / (viewMaxX-viewMinX);
    M[1][1] = 2.f * focalLength / (viewMaxY-viewMinY);
    M[2][2] = fFarZ / dz;
    M[3][2] = -1;
    M[2][3] = fNearZ * fFarZ / dz;
    M[0][2] = (viewMinX+viewMaxX) / (viewMaxX-viewMinX);
    M[1][2] = (viewMinY+viewMaxY) / (viewMaxY-viewMinY);
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142104aa0

// @f4 0x142104c80
namespace f4m_142104c80 {
void FUN_14210ec90(void* p);

class Backend_142104c80
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* Slot33(void* a, void* b, void* c);
    virtual void v34();
    virtual void* Slot35(void* a);
};

struct Owner_142104c80
{
    char pad[0x18];
    Backend_142104c80* backend;   // 0x18

    void FUN_142104c80(void* a, void* b, void* c, void** out, void* arg);
};

void Owner_142104c80::FUN_142104c80(void* a, void* b, void* c, void** out, void* arg)
{
    backend->Slot33(a, b, c);
    if (out)
    {
        void* result = backend->Slot35(arg);
        if (*out)
            FUN_14210ec90(*out);
        *out = result;
    }
}
}   // namespace f4m_142104c80

// @f4 0x142104ce0
namespace f4m_142104ce0 {
namespace Scaleform
{
class MemoryHeap;

namespace Render
{
template <class T>
class Point;
}

namespace GFx
{
class ASString;
class DisplayObject;
class DisplayObjContainer;
class InteractiveObject;
class MovieDefImpl;
class MovieDefRootNode;
class MovieImpl;
class MouseState;
struct ProcessFocusKeyInfo;
enum FocusMovedType : int;

typedef Render::Point<float> PointF;

class InputEventsQueueEntry
{
public:
    enum QueueEntryType : int;

    struct AccelerometerEntry
    {
        int IdAcc;
        double Timestamp;
        double AccelerationX;
        double AccelerationY;
        double AccelerationZ;
    };

    struct GeolocationEntry
    {
        int IdGeo;
        double Latitude;
        double Longitude;
        double Altitude;
        double HAccuracy;
        double VAccuracy;
        double Speed;
        double Heading;
        double Timestamp;
    };

    union Entry
    {
        AccelerometerEntry accelerometerEntry;
        GeolocationEntry geolocationEntry;
    };

    QueueEntryType t;
    Entry u;
};

class EventId
{
public:
    enum IdCode
    {
        Event_AccelerometerUpdate = 0x1000024
    };

    explicit EventId(IdCode id)
        : Id(id), WcharCode(0), KeyCode(0), AsciiCode(0), RollOverCnt(0), KeysState(0),
          MouseWheelDelta(0)
    {
        ControllerIndex = -1;
    }

    uint32_t Id;
    uint32_t WcharCode;
    uint32_t KeyCode;
    union
    {
        uint8_t AsciiCode;
        uint8_t ButtonId;
        unsigned TouchID;
    };
    uint8_t RollOverCnt;
    int8_t ControllerIndex;
    uint8_t KeysState;
    int8_t MouseWheelDelta;
};

class AccelerometerEventId : public EventId
{
public:
    AccelerometerEventId(int idAcc, double timestamp, double x, double y, double z)
        : EventId(Event_AccelerometerUpdate), IdAcc(idAcc), Timestamp(timestamp),
          AccelerationX(x), AccelerationY(y), AccelerationZ(z)
    {
    }

    int IdAcc;
    double Timestamp;
    double AccelerationX;
    double AccelerationY;
    double AccelerationZ;
};

class ASMovieRootBase
{
public:
    virtual ~ASMovieRootBase();
    virtual void SetMovie(MovieImpl* movie);
    virtual void AdvanceFrame(bool nextFrame);
    virtual void ChangeMouseCursorType(unsigned mouseIndex, unsigned cursorType);
    virtual bool CheckAvm();
    virtual void ClearDisplayList();
    virtual MovieDefRootNode* CreateMovieDefRootNode(MemoryHeap* heap, MovieDefImpl* definition,
                                                     bool imported);
    virtual void DoActions();
    virtual InteractiveObject* FindTarget(const ASString& path) const;
    virtual void ForceCollect(unsigned gcFlags);
    virtual void ForceEmergencyCollect();
    virtual void SuspendGC(bool suspend);
    virtual void ScheduleGC(unsigned gcFlags);
    virtual void GenerateMouseEvents(unsigned mouseIndex);
    virtual void GenerateTouchEvents(unsigned mouseIndex);
    virtual void GenerateGestureEvents(InteractiveObject* topmost, unsigned phase, const PointF& position,
                                       const PointF& offset, const PointF& scale, float rotation,
                                       unsigned gestureMask);
    virtual DisplayObjContainer* GetRootMovie(DisplayObject* object) const;
    virtual bool Init(MovieDefImpl* definition);
    virtual void NotifyMouseEvent(const InputEventsQueueEntry* entry, const MouseState& mouse, int index);
    virtual void NotifyOnResize();
    virtual void NotifyQueueSetFocus(InteractiveObject* character, unsigned controller, FocusMovedType type);
    virtual void NotifyTransferFocus(InteractiveObject* current, InteractiveObject* next, unsigned controller);
    virtual bool NotifyOnFocusChange(InteractiveObject* current, InteractiveObject* next, unsigned controller,
                                     FocusMovedType type, ProcessFocusKeyInfo* info);
    virtual void NotifyGamePadAnalogEvent(const EventId* event);
    virtual void NotifyStatusEvent(const EventId* event);
    virtual void NotifyAccelerometerEvent(const EventId* event, int eventId);
};

class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();

protected:
    volatile int RefCount;
};

class StateBag
{
public:
    virtual ~StateBag();
};

class Movie : public RefCountImplCore, public StateBag
{
public:
    ASMovieRootBase* pASMovieRoot;
};

class MovieImpl : public Movie
{
public:
    void ProcessAccelerometer(const InputEventsQueueEntry* qe);
};

// src: PC_PDB_2019 0x142104ce0
void MovieImpl::ProcessAccelerometer(const InputEventsQueueEntry* qe)
{
    const InputEventsQueueEntry::AccelerometerEntry& entry = qe->u.accelerometerEntry;
    AccelerometerEventId eventId(entry.IdAcc, entry.Timestamp, entry.AccelerationX,
                                 entry.AccelerationY, entry.AccelerationZ);
    pASMovieRoot->NotifyAccelerometerEvent(&eventId, entry.IdAcc);
}
}
}
}   // namespace f4m_142104ce0
