// src/f4staging/f4blk_142330000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x142330160
namespace f4m_142330160 {
void FUN_1423259f0(void* apThis);

void* FUN_142330160(void* apThis)
{
	FUN_1423259f0(apThis);
	return apThis;
}
}   // namespace f4m_142330160

// @f4 0x142330180
namespace f4m_142330180 {
void FUN_142325d30(void* apThis);

void* FUN_142330180(void* apThis)
{
	FUN_142325d30(apThis);
	return apThis;
}
}   // namespace f4m_142330180

// @f4 0x1423301a0
namespace f4m_1423301a0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423301a0(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_1423301a0(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_1423301a0

// @f4 0x1423301e0
namespace f4m_1423301e0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_1423301e0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_1423301e0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_1423301e0

// @f4 0x142330230
namespace f4m_142330230 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_142330230(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::FUN_142330230(const ObjectPtr& other)
{
    if (other.object)
        FUN_14210ebf0(other.object);
    object = other.object;
    return this;
}
}   // namespace f4m_142330230

// @f4 0x1423303c0
namespace f4m_1423303c0 {
extern "C" void FUN_14210ebf0(void* self);

struct Cls_1423303c0 {
    void* ptr0;
    void* ptr8;
};

extern "C" Cls_1423303c0* FUN_1423303c0(Cls_1423303c0* self, Cls_1423303c0* src)
{
    void* p0 = src->ptr0;
    if (p0 != nullptr) {
        FUN_14210ebf0(p0);
    }
    self->ptr0 = src->ptr0;
    void* p8 = src->ptr8;
    if (p8 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(p8);
        reinterpret_cast<void(*)(void*)>(vtbl[1])(p8);
    }
    self->ptr8 = src->ptr8;
    return self;
}
}   // namespace f4m_1423303c0

// @f4 0x142330420
namespace f4m_142330420 {
extern const char DAT_142d274a0;
extern const char DAT_142eeb1b0;
extern const char DAT_142ebbaf0;
extern const char DAT_142ebba80;

namespace Scaleform {

class MemoryHeap;
void Link_RenderStats(); // src: PC_PDB_2019 0x14243e410

// src: reasoned layout of the reference-counted base
struct RefCountImplCore {
    RefCountImplCore(const void* derivedTable) : VTable(&DAT_142d274a0)
    {
        static_cast<AtomicCounter&>(RefCount) = 1;
        VTable = derivedTable;
    }

private:
    typedef volatile int AtomicCounter;

    const void* VTable;
    int RefCount;
};

// src: reasoned layout of the intrusive list and its sentinel
template <class T>
struct ListNode {
    T* Prev;
    T* Next;
};

template <class T>
struct List {
    ListNode<T> Root;

    List()
    {
        T* sentinel = static_cast<T*>(&Root);
        Root.Prev = sentinel;
        Root.Next = sentinel;
    }
};

// src: reasoned layout of the local-heap array
template <class T>
struct ArrayLH {
    T* Data;
    size_t Size;
    size_t Capacity;

    ArrayLH() : Data(0), Size(0), Capacity(0) {}
};

// src: reasoned layout of the paged display-data allocator
template <class T, unsigned PageSize>
struct ListAllocLH_POD {
    struct Page;
    Page* Pages;
    T* FreeItems;
    unsigned NumElementsInPage;
    Page* LastPage;
    Page** NextPage;

    ListAllocLH_POD()
        : Pages(0), FreeItems(0), NumElementsInPage(PageSize), LastPage(0), NextPage(&Pages)
    {}
};

namespace Render {

class HAL;
class MatrixState;
class RenderBufferManager;
class ThreadCommandQueue;
struct BeginDisplayData;
struct RenderQueueItem;

// src: PC_PDB_2019 0x142330420
struct UserDataState {
    struct Data;
};

// src: reasoned layout of the polymorphic list node
struct HALNotify : ListNode<HALNotify> {
    virtual ~HALNotify();
};

// src: PC_PDB_2019 0x14232f790
class RenderQueue {
public:
    RenderQueue();

private:
    RenderQueueItem* Items;
    size_t Size;
    size_t Head;
    size_t Tail;
};

// src: PC_PDB_2019 0x14232f7b0
class RenderQueueProcessor {
public:
    RenderQueueProcessor(RenderQueue& queue, HAL* hal);

private:
    // src: reasoned storage for queue processing and its work buffers
    RenderQueue& Queue;
    HAL* Owner;
    void* CacheInterface;
    RenderQueueItem* CurrentItem;
    size_t PrepareBuffer[24];
    size_t EmitBuffer[13];
};

// src: reasoned name for the pass used outside a display
enum DisplayPass {
    DisplayPass_All = 3
};

// src: reasoned retail layout of the profiling state
struct ProfileViews {
    const void* VTable;
    struct ProfileModifier {
        const void* VTable;
        unsigned Flags;

        ProfileModifier() : Flags(0)
        {
            VTable = &DAT_142ebba80;
        }
    };

    ProfileModifier Modifier;

    ProfileViews() : VTable(&DAT_142ebbaf0) {}
};

// src: reasoned layout of the viewport and rectangle
struct Viewport {
    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned Flags;

    Viewport()
    {
        BufferWidth = BufferHeight = 0;
        Left = Top = 0;
        Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0;
        Flags = 0;
    }
};

struct Rect {
    int Left;
    int Top;
    int Right;
    int Bottom;

    Rect() : Left(0), Top(0), Right(0), Bottom(0) {}
};

template <class T>
struct Matrix3x4;
template <class T>
struct Matrix4x4;

// src: PC_PDB_2019 0x142330420
class HAL : public RefCountImplCore {
public:
    HAL(ThreadCommandQueue* commandQueue);

private:
    struct Stats {
        size_t Primitives;
        size_t Meshes;
        size_t Triangles;

        Stats() : Primitives(0), Meshes(0), Triangles(0) {}
    };

    // src: reasoned names for default blend, stencil, and raster states
    struct HALBlendState {
        unsigned Mode;
        bool SourceAlpha;
        bool ForceAlpha;
        bool Enabled;

        HALBlendState() : Mode(0), SourceAlpha(false), ForceAlpha(false), Enabled(false) {}
    };

    enum DepthStencilMode {
        DepthStencil_Disabled = 1
    };

    enum RasterModeType {
        RasterMode_Solid = 0
    };

    struct BlendStackEntry;
    struct MaskStackEntry;
    struct RenderTargetEntry;
    struct FilterStackEntry;

    unsigned HALState;
    DisplayPass CurrentPass;
    List<HALNotify> NotifyList;
    MatrixState* Matrices;
    ProfileViews Profiler;
    Stats AccumulatedStats;
    unsigned long VMCFlags;
    unsigned long FillFlags;
    void* RenderThreadID;
    MemoryHeap* pHeap;
    ThreadCommandQueue* pRTCommandQueue;
    RenderQueue Queue;
    RenderBufferManager* pRenderBufferManager;
    RenderQueueProcessor QueueProcessor;
    ArrayLH<Matrix3x4<float> > ViewMatrix3DStack;
    ArrayLH<Matrix4x4<float> > ProjectionMatrix3DStack;
    HALBlendState CurrentBlendState;
    DepthStencilMode CurrentDepthStencilState;
    unsigned CurrentStencilRef;
    bool StencilChecked;
    bool StencilAvailable;
    bool MultiBitStencil;
    bool DepthBufferAvailable;
    RasterModeType NextSceneRasterMode;
    RasterModeType CurrentSceneRasterMode;
    RasterModeType AppliedSceneRasterMode;
    ArrayLH<BlendStackEntry> BlendModeStack;
    ArrayLH<MaskStackEntry> MaskStack;
    unsigned MaskStackTop;
    ArrayLH<RenderTargetEntry> RenderTargetStack;
    ArrayLH<FilterStackEntry> FilterStack;
    int CacheableIndex;
    int CacheablePrepIndex;
    ListAllocLH_POD<BeginDisplayData, 127> BeginDisplayDataList;
    ArrayLH<const UserDataState::Data*> UserDataStack;
    Viewport VP;
    Rect ViewRect;
};

} // namespace Render
} // namespace Scaleform

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {
namespace Render {

// src: PC_PDB_2019 0x142330420
HAL::HAL(ThreadCommandQueue* commandQueue)
    : RefCountImplCore(&DAT_142eeb1b0), HALState(0), CurrentPass(DisplayPass_All), Matrices(0),
      VMCFlags(0), FillFlags(0), RenderThreadID(0), pHeap(0), pRTCommandQueue(commandQueue),
      pRenderBufferManager(0), QueueProcessor(Queue, this),
      CurrentDepthStencilState(DepthStencil_Disabled), CurrentStencilRef(0),
      StencilChecked(false), StencilAvailable(false), MultiBitStencil(false), DepthBufferAvailable(false),
      NextSceneRasterMode(RasterMode_Solid), CurrentSceneRasterMode(RasterMode_Solid),
      AppliedSceneRasterMode(RasterMode_Solid), MaskStackTop(0), CacheableIndex(-1), CacheablePrepIndex(-1)
{
    pHeap = DAT_146577eb0;
    Link_RenderStats();
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142330420

// @f4 0x142330670
namespace f4m_142330670 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x3];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
};

struct Object
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x3];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
};

void FUN_14210ebf0(unsigned __int64);

Object* FUN_142330670(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	if (v0)
	{
	FUN_14210ebf0(v0);
	}
	apThis->u0 = apArg1->u0;
	apThis->u8 = (unsigned char)apArg1->u8;
	unsigned int v1 = apArg1->u18;
	unsigned int v2 = apArg1->u14;
	unsigned int v3 = apArg1->u10;
	apThis->uc = apArg1->uc;
	apThis->u10 = v3;
	apThis->u14 = v2;
	apThis->u18 = v1;
	return apThis;
}
}   // namespace f4m_142330670

// @f4 0x1423306f0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_1423306f0 {
#define SF_NOVTABLE __declspec(novtable)

// Render::MatrixState vftable
extern const void* const DAT_142ebbb90[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        C* pObject;
    };

    namespace Render
    {
        class HAL;
        class StereoImplBase : public RefCountBase<StereoImplBase, 2>
        {
        };

        enum StereoDisplay
        {
            StereoCenter,
            StereoLeft,
            StereoRight
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            Matrix2x4(const Matrix2x4& m)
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

            Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
            {
                M[0][0] = sx;
                M[0][1] = shx;
                M[0][2] = 0;
                M[0][3] = tx;
                M[1][0] = shy;
                M[1][1] = sy;
                M[1][2] = 0;
                M[1][3] = ty;
            }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }
            static Matrix2x4 Translation(T tx, T ty) { return Matrix2x4(1, 0, tx, 0, 1, ty); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[1][2] = 0;
                M[0][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m2).Append(m1);
            }
            Matrix2x4& Append(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[1][0] * m.M[0][1];
                M[1][0] = t.M[0][0] * m.M[1][0] + t.M[1][0] * m.M[1][1];
                M[0][1] = t.M[0][1] * m.M[0][0] + t.M[1][1] * m.M[0][1];
                M[1][1] = t.M[0][1] * m.M[1][0] + t.M[1][1] * m.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = t.M[0][3] * m.M[0][0] + t.M[1][3] * m.M[0][1] + m.M[0][3];
                M[1][3] = t.M[0][3] * m.M[1][0] + t.M[1][3] * m.M[1][1] + m.M[1][3];
                return *this;
            }

            void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1)
            {
                M[0][0] = m0.M[0][0] * m1.M[0][0] + m0.M[1][0] * m1.M[0][1];
                M[1][0] = m0.M[0][0] * m1.M[1][0] + m0.M[1][0] * m1.M[1][1];
                M[0][1] = m0.M[0][1] * m1.M[0][0] + m0.M[1][1] * m1.M[0][1];
                M[1][1] = m0.M[0][1] * m1.M[1][0] + m0.M[1][1] * m1.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = m0.M[0][3] * m1.M[0][0] + m0.M[1][3] * m1.M[0][1] + m1.M[0][3];
                M[1][3] = m0.M[0][3] * m1.M[1][0] + m0.M[1][3] * m1.M[1][1] + m1.M[1][3];
            }

            Matrix2x4& operator=(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
                return *this;
            }

            T M[2][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix3x4
        {
        public:
            Matrix3x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }

            T M[3][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix4x4
        {
        public:
            Matrix4x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            T M[4][4];
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Matrix3x4<float> Matrix3F;
        typedef Matrix4x4<float> Matrix4F;

        class SF_NOVTABLE MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            MatrixState();
            MatrixState(HAL* phal);

            Matrix2F View2D;
            Matrix3F View3D;
            Matrix4F Proj3D;
            Matrix4F Proj3DLeft;
            Matrix4F Proj3DRight;
            Matrix2F User;
            Matrix2F User3D;
            Matrix2F Orient2D;
            Matrix4F Orient3D;
            Rect<int> ViewRectOriginal;
            Rect<int> ViewRect;
            Matrix2F UserView;
            Matrix4F UVPO;
            Matrix4F ViewRectCompensated3D;
            bool UVPOChanged;
            bool OrientationSet;
            StereoDisplay S3DDisplay;
            Ptr<StereoImplBase> S3DImpl;
            HAL* pHAL;
            Matrix2F FullViewportMVP;
        };

        // src: PC_PDB_2019 0x1423306f0
        MatrixState::MatrixState(HAL* phal)
            : RefCountBase<MatrixState, 65>(DAT_142ebbb90), UVPOChanged(false), OrientationSet(false), S3DDisplay(StereoCenter), pHAL(phal)
        {
            FullViewportMVP = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
        }
    }
}
}   // namespace f4m_1423306f0
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142330a60
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142330a60 {
#define SF_NOVTABLE __declspec(novtable)

// Render::MatrixState vftable
extern const void* const DAT_142ebbb90[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        explicit RefCountImplCore(const void* const* vt) : RefCount(1) { *reinterpret_cast<const void* const**>(this) = vt; }
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountVImpl : public RefCountImplCore
    {
    public:
        RefCountVImpl() {}
        explicit RefCountVImpl(const void* const* vt) : RefCountImplCore(vt) {}
        void AddRef();
        void Release();
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
        explicit RefCountBaseStatImpl(const void* const* vt) : Base(vt) {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountVImpl, StatType>
    {
    public:
        RefCountBase() {}
        explicit RefCountBase(const void* const* vt) : RefCountBaseStatImpl<RefCountVImpl, StatType>(vt) {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }

        C* pObject;
    };

    namespace Render
    {
        class HAL;
        class StereoImplBase : public RefCountBase<StereoImplBase, 2>
        {
        };

        enum StereoDisplay
        {
            StereoCenter,
            StereoLeft,
            StereoRight
        };

        template <class T>
        class Rect
        {
        public:
            Rect() : x1(0), y1(0), x2(0), y2(0) {}

            T x1, y1, x2, y2;
        };

        template <class T>
        class __declspec(align(16)) Matrix2x4
        {
        public:
            Matrix2x4() { SetIdentity(); }

            Matrix2x4(const Matrix2x4& m)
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

            Matrix2x4(T sx, T shx, T tx, T shy, T sy, T ty)
            {
                M[0][0] = sx;
                M[0][1] = shx;
                M[0][2] = 0;
                M[0][3] = tx;
                M[1][0] = shy;
                M[1][1] = sy;
                M[1][2] = 0;
                M[1][3] = ty;
            }

            void SetIdentity()
            {
                M[0][0] = 1;
                M[0][1] = 0;
                M[0][2] = 0;
                M[0][3] = 0;
                M[1][0] = 0;
                M[1][1] = 1;
                M[1][2] = 0;
                M[1][3] = 0;
            }

            static Matrix2x4 Scaling(T sx, T sy) { return Matrix2x4(sx, 0, 0, 0, sy, 0); }
            static Matrix2x4 Translation(T tx, T ty) { return Matrix2x4(1, 0, tx, 0, 1, ty); }

            Matrix2x4& Prepend(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
                M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
                M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
                M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
                M[1][2] = 0;
                M[0][2] = 0;
                M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
                M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
                return *this;
            }

            friend Matrix2x4 operator*(const Matrix2x4& m1, const Matrix2x4& m2)
            {
                return Matrix2x4(m2).Append(m1);
            }
            Matrix2x4& Append(const Matrix2x4& m)
            {
                Matrix2x4 t(*this);
                M[0][0] = t.M[0][0] * m.M[0][0] + t.M[1][0] * m.M[0][1];
                M[1][0] = t.M[0][0] * m.M[1][0] + t.M[1][0] * m.M[1][1];
                M[0][1] = t.M[0][1] * m.M[0][0] + t.M[1][1] * m.M[0][1];
                M[1][1] = t.M[0][1] * m.M[1][0] + t.M[1][1] * m.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = t.M[0][3] * m.M[0][0] + t.M[1][3] * m.M[0][1] + m.M[0][3];
                M[1][3] = t.M[0][3] * m.M[1][0] + t.M[1][3] * m.M[1][1] + m.M[1][3];
                return *this;
            }

            void SetToAppend(const Matrix2x4& m0, const Matrix2x4& m1)
            {
                M[0][0] = m0.M[0][0] * m1.M[0][0] + m0.M[1][0] * m1.M[0][1];
                M[1][0] = m0.M[0][0] * m1.M[1][0] + m0.M[1][0] * m1.M[1][1];
                M[0][1] = m0.M[0][1] * m1.M[0][0] + m0.M[1][1] * m1.M[0][1];
                M[1][1] = m0.M[0][1] * m1.M[1][0] + m0.M[1][1] * m1.M[1][1];
                M[0][2] = 0;
                M[1][2] = 0;
                M[0][3] = m0.M[0][3] * m1.M[0][0] + m0.M[1][3] * m1.M[0][1] + m1.M[0][3];
                M[1][3] = m0.M[0][3] * m1.M[1][0] + m0.M[1][3] * m1.M[1][1] + m1.M[1][3];
            }

            Matrix2x4& operator=(const Matrix2x4& m)
            {
                M[0][0] = m.M[0][0];
                M[0][1] = m.M[0][1];
                M[0][2] = m.M[0][2];
                M[0][3] = m.M[0][3];
                M[1][0] = m.M[1][0];
                M[1][1] = m.M[1][1];
                M[1][2] = m.M[1][2];
                M[1][3] = m.M[1][3];
                return *this;
            }

            T M[2][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix3x4
        {
        public:
            Matrix3x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }

            T M[3][4];
        };

        template <class T>
        class __declspec(align(16)) Matrix4x4
        {
        public:
            Matrix4x4() { SetIdentity(); }
            void SetIdentity()
            {
                memset(M, 0, sizeof(M));
                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }

            T M[4][4];
        };

        typedef Matrix2x4<float> Matrix2F;
        typedef Matrix3x4<float> Matrix3F;
        typedef Matrix4x4<float> Matrix4F;

        class SF_NOVTABLE MatrixState : public RefCountBase<MatrixState, 65>
        {
        public:
            MatrixState();
            MatrixState(HAL* phal);

            Matrix2F View2D;
            Matrix3F View3D;
            Matrix4F Proj3D;
            Matrix4F Proj3DLeft;
            Matrix4F Proj3DRight;
            Matrix2F User;
            Matrix2F User3D;
            Matrix2F Orient2D;
            Matrix4F Orient3D;
            Rect<int> ViewRectOriginal;
            Rect<int> ViewRect;
            Matrix2F UserView;
            Matrix4F UVPO;
            Matrix4F ViewRectCompensated3D;
            bool UVPOChanged;
            bool OrientationSet;
            StereoDisplay S3DDisplay;
            Ptr<StereoImplBase> S3DImpl;
            HAL* pHAL;
            Matrix2F FullViewportMVP;
        };

        // src: PC_PDB_2019 0x142330a60
        MatrixState::MatrixState()
            : RefCountBase<MatrixState, 65>(DAT_142ebbb90), UVPOChanged(false), OrientationSet(false), S3DDisplay(StereoCenter), pHAL(0)
        {
            FullViewportMVP = Matrix2F::Scaling(2, -2) * Matrix2F::Translation(-0.5f, -0.5f);
        }
    }
}
}   // namespace f4m_142330a60
#pragma pop_macro("SF_NOVTABLE")

// @f4 0x142330dc0
namespace f4m_142330dc0 {
struct Object;

struct Member10_Object
{
	char data[0x28];
};

struct Object
{
	char* p0;
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	unsigned __int64 u38;
};

extern char DAT_142eeb0a0[];
void FUN_142330e00(void*);

Object* FUN_142330dc0(Object* apThis, void*, unsigned __int64 auiArg2)
{
	apThis->u8 = 1;
	apThis->p0 = DAT_142eeb0a0;
	FUN_142330e00(&apThis->k10);
	apThis->u38 = auiArg2;
	return apThis;
}
}   // namespace f4m_142330dc0

// @f4 0x142330e00
namespace f4m_142330e00 {
uint64_t FUN_14210ec90(uint64_t);
uint64_t FUN_14210ebf0(uint64_t);

struct ObservedLayout2 {
    uint32_t field0;
    uint32_t field4;
    uint8_t field8;
    uint8_t field9;
    uint8_t unknowna[6];
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
};

uint64_t FUN_142330e00(uint64_t arg1, const ObservedLayout2* typed2)
{
    const uint32_t value101 = typed2->field0;
    *reinterpret_cast<uint32_t*>(arg1) = value101;
    const uint32_t value201 = typed2->field4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = value201;
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    const uint64_t value401 = typed2->field20;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value401;
    const uint8_t value481 = typed2->field8;
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value481));
    const uint8_t value551 = typed2->field9;
    *reinterpret_cast<uint8_t*>(arg1 + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value551));
    const uint64_t value621 = typed2->field10;
    if (!(value621 == 0)) {
        FUN_14210ebf0(value621);
    }
    const uint64_t value761 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value761 == 0)) {
        FUN_14210ec90(value761);
    }
    const uint64_t value901 = typed2->field10;
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value901;
    const uint64_t value981 = typed2->field18;
    if (!(value981 == 0)) {
        FUN_14210ebf0(value981);
    }
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value1121 == 0)) {
        FUN_14210ec90(value1121);
    }
    const uint64_t value1261 = typed2->field18;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value1261;
    return arg1;
}
}   // namespace f4m_142330e00

// @f4 0x142330ff0
namespace f4m_142330ff0 {
struct Registry {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void* unk70(void* second, void* first, const uint32_t* type);
};

extern Registry* DAT_146577eb0;

// FUN_142330ff0: registers its two arguments with the registry under type 0x41.  src: reasoned name (placeholder kept)
void* FUN_142330ff0(void* first, void* second)
{
    uint32_t type = 0x41;
    return DAT_146577eb0->unk70(second, first, &type);
}
}   // namespace f4m_142330ff0
