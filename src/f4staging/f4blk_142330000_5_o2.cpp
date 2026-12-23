// src/f4staging/f4blk_142330000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <math.h>
#include <stdint.h>

// @f4 0x142335090
namespace f4m_142335090 {
extern "C" void FUN_142334a50(void* self, void* alloc, size_t cap);
struct GArr {
    void* data;
    size_t size;
    size_t cap;
    void FUN_142335090(void* alloc, size_t newSize);
};
void GArr::FUN_142335090(void* alloc, size_t newSize) {
    if (newSize < size) {
        if (newSize >= (cap >> 1)) {
            size = newSize;
            return;
        }
        FUN_142334a50(this, alloc, newSize);
    } else {
        if (newSize <= cap) {
            size = newSize;
            return;
        }
        FUN_142334a50(this, alloc, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace f4m_142335090

// @f4 0x1423350f0
namespace f4m_1423350f0 {
struct Releasable {
    virtual void Vfunc0();
    virtual void Vfunc1();
    virtual void Release();
};

struct Entry {
    void* buffer;
    Releasable* object;
};

struct EntryArray {
    Entry* data;
    uint64_t size;
    uint64_t capacity;

    void Resize(void* allocator, uint64_t newSize);
};

void FUN_14210ec90(void* buffer);
void FUN_142334b00(EntryArray* array, void* allocator, uint64_t newCapacity);

void EntryArray::Resize(void* allocator, uint64_t newSize)
{
    uint64_t oldSize = size;
    if (newSize < oldSize) {
        uint64_t count = oldSize - newSize;
        Entry* entry = data + (count + newSize) - 1;
        for (; count != 0; count--, entry--) {
            if (entry->object != 0)
                entry->object->Release();
            if (entry->buffer != 0)
                FUN_14210ec90(entry->buffer);
        }
        if (newSize < capacity / 2)
            FUN_142334b00(this, allocator, newSize);
        size = newSize;
    } else if (newSize > capacity) {
        FUN_142334b00(this, allocator, newSize + (newSize >> 2));
        size = newSize;
    } else {
        size = newSize;
    }
}
}   // namespace f4m_1423350f0

// @f4 0x1423351c0
namespace f4m_1423351c0 {
class RefCounted;
void FUN_14210ec90(RefCounted* object);

// A 32-byte array element whose first member is a counted reference.
struct CountedEntry {
    RefCounted* object;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;

    ~CountedEntry() {
        if (object) {
            FUN_14210ec90(object);
        }
    }
};

struct CountedEntryArray {
    CountedEntry* data;
    size_t size;
    size_t capacity;
};

void FUN_142334bb0(CountedEntryArray* array, const void* heap, size_t capacity);

// Destroys count entries starting at first, last one first.
inline void DestructArray(CountedEntry* first, size_t count) {
    first += count - 1;
    for (size_t i = 0; i < count; ++i, --first) {
        first->~CountedEntry();
    }
}

// Resizes the array without constructing new entries: shrinking destroys the tail (and gives memory back
// when less than half is used), growing past the capacity reserves a quarter extra.
void FUN_1423351c0(CountedEntryArray* array, const void* heap, size_t newSize) {
    size_t oldSize = array->size;
    if (newSize < oldSize) {
        DestructArray(array->data + newSize, oldSize - newSize);
        if (newSize < (array->capacity >> 1)) {
            FUN_142334bb0(array, heap, newSize);
        }
    } else if (newSize > array->capacity) {
        FUN_142334bb0(array, heap, newSize + (newSize >> 2));
    }
    array->size = newSize;
}
}   // namespace f4m_1423351c0

// @f4 0x142335280
namespace f4m_142335280 {
// Array header layout.  src: PDB 1.10.155
struct ArrayConstPolicy
{
    unsigned __int64 Capacity;
};

struct ScaleformArrayDataBase
{
    void* Data;
    unsigned __int64 Size;
    ArrayConstPolicy Policy;
};

// src: PDB 1.10.155
// Scaleform::ArrayDataBase<Scaleform::Render::Matrix3x4<float>,
//   Scaleform::AllocatorLH<Scaleform::Render::Matrix3x4<float>,2>,
//   Scaleform::ArrayConstPolicy<0,8,1> >::ResizeNoConstruct
void FUN_142334c60(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize);

// Resizes the array without constructing the new elements. When the backing
// block must change, grow the request by a quarter before reserving it.
void FUN_142335280(ScaleformArrayDataBase* array, void* pheapAddr, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = newSize;
    if (newSize < array->Size)
    {
        if (oldSize < array->Policy.Capacity >> 1)
        {
            ScaleformArrayDataBase* self = array;
            FUN_142334c60(array, pheapAddr, newSize);
            self->Size = oldSize;
            return;
        }
        array->Size = oldSize;
        return;
    }
    if (oldSize <= array->Policy.Capacity)
    {
        array->Size = oldSize;
        return;
    }
    newSize += newSize >> 2;
    ScaleformArrayDataBase* self = array;
    FUN_142334c60(array, pheapAddr, newSize);
    self->Size = oldSize;
}
}   // namespace f4m_142335280

// @f4 0x1423352e0
namespace f4m_1423352e0 {
struct BufferAllocator;

struct ResizableBuffer {
    void* data;
    size_t size;
    size_t capacity;

    void FUN_142334d10(BufferAllocator* allocator, size_t newCapacity);
    void FUN_1423352e0(BufferAllocator* allocator, size_t newSize);
};

void ResizableBuffer::FUN_1423352e0(BufferAllocator* allocator, size_t newSize) {
    if (newSize < size) {
        if (newSize < capacity / 2)
            FUN_142334d10(allocator, newSize);
    } else if (newSize > capacity) {
        FUN_142334d10(allocator, newSize + newSize / 4);
    }
    size = newSize;
}
}   // namespace f4m_1423352e0

// @f4 0x142335340
namespace f4m_142335340 {
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct Cls_142335340 {
    float f00;
    uint8_t unk04[0x10];
    float f14;
    uint8_t unk18[0x10];
    float f28;
    uint8_t unk2c[0x10];
    float f3c;
};

extern "C" Cls_142335340* FUN_142335340(Cls_142335340* self, float a, float b, float c)
{
    FUN_142936d38(self, 0, 0x40);
    self->f00 = a;
    self->f14 = b;
    self->f28 = c;
    self->f3c = 1.0f;
    return self;
}
}   // namespace f4m_142335340

// @f4 0x1423353c0
namespace f4m_1423353c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423353c0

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
class MemoryHeap;
}
namespace Scaleform {
template<class T>
struct ListNode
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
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
};
typedef Point<float> PointF;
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
    inline void        SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty);
     void     SetIdentity();
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend const Matrix2x4      operator * (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
		return Matrix2x4<T>(m1).Prepend(m2);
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
inline void    Matrix2x4<T>::SetMatrix(T v0_Sx, T v1_ShX, T v2_Tx, T v3_Shy, T v4_Sy, T v5_Ty)
{
    M[0][0] = v0_Sx;
    M[0][1] = v1_ShX;
    M[0][2] = 0;
    M[0][3] = v2_Tx;
    M[1][0] = v3_Shy;
    M[1][1] = v4_Sy;
    M[1][2] = 0;
    M[1][3] = v5_Ty;
}
template<typename T>
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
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
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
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
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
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
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
public:
     void SetIdentity();
    void Clear()                        {  memset(M, 0, sizeof(M)); }
};
template<typename T>
inline void Matrix4x4<T>::SetIdentity()
{
    Clear();
    M[0][0] = 1;
    M[1][1] = 1;
    M[2][2] = 1;
    M[3][3] = 1;
}
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class Viewport
{
public:
    int      BufferWidth, BufferHeight;
    int      Left, Top;
    int      Width, Height;
    int      ScissorLeft,  ScissorTop;
    int      ScissorWidth, ScissorHeight;
    unsigned Flags;
    enum
    {
        View_IsRenderTexture    = 1,
        View_AlphaComposite     = 2,
        View_UseScissorRect     = 4,
        View_NoSetState         = 8,
        View_Orientation_Normal = 0x00,
        View_Orientation_R90    = 0x10,
        View_Orientation_180    = 0x20,
        View_Orientation_L90    = 0x30,
        View_Orientation_Mask   = 0x30,
		View_Stereo_SplitV		= 0x40,
		View_Stereo_SplitH		= 0x80,
		View_Stereo_AnySplit    = 0xc0,
        View_RenderTextureAlpha = View_IsRenderTexture|View_AlphaComposite,
        View_HalfPixelOffset    = 0x100,
        View_NoClear            = 0x200
    };
    Viewport()
    {
        BufferWidth = 0; BufferHeight = 0;
        Left = Top = 0; Width = Height = 1;
        ScissorLeft = ScissorTop = ScissorWidth = ScissorHeight = 0; Flags = 0;
    }
};
}}
namespace Scaleform { namespace Render {
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
    Matrix2F            View2D;
    Matrix3F            View3D;
    Matrix4F            Proj3D;
    mutable Matrix4F    Proj3DLeft;
    mutable Matrix4F    Proj3DRight;
    Matrix2F            User;
    Matrix2F            User3D;
    Matrix2F            Orient2D;
    Matrix4F            Orient3D;
    Rect<int>           ViewRectOriginal;
    mutable Rect<int>   ViewRect;
    mutable Matrix2F    UserView;
    mutable Matrix4F    UVPO;
    mutable Matrix4F    ViewRectCompensated3D;
    mutable bool        UVPOChanged;
    bool                OrientationSet;
    virtual Viewport    SetOrientation(const Viewport& vp);
};
}}
namespace Scaleform { namespace Render {
Viewport MatrixState::SetOrientation(const Viewport& vp)
{
    OrientationSet = 0;
    UVPOChanged = 1;
    switch (vp.Flags & Viewport::View_Orientation_Mask)
    {
    case Viewport::View_Orientation_Normal:
        Orient2D.SetIdentity();
        Orient3D.SetIdentity();
        break;
    case Viewport::View_Orientation_R90:
    case Viewport::View_Orientation_L90:
        {
            OrientationSet = 1;
            float flipm = ((vp.Flags & Viewport::View_Orientation_Mask) == Viewport::View_Orientation_L90 ? -1.0f : 1.0f);
            Orient2D.SetMatrix(0, -flipm, flipm < 0 ? 0 : (float)vp.BufferWidth,
                               flipm, 0,  flipm < 0 ? (float)vp.BufferHeight : 0);
            Orient3D.M[0][0] = 0;
            Orient3D.M[0][1] = flipm;
            Orient3D.M[1][1] = 0;
            Orient3D.M[1][0] = -flipm;
        }
        break;
    }
    UserView = View2D * (User * Orient2D);
    Viewport viewport;
    PointF tl = Orient2D.Transform(PointF((float)vp.Left, (float)vp.Top));
    PointF br = Orient2D.Transform(PointF(float(vp.Left+vp.Width), float(vp.Top+vp.Height)));
    viewport.Flags = vp.Flags;
    viewport.Left = (int)ceilf(Alg::Min(tl.x, br.x));
    viewport.Top = (int)ceilf(Alg::Min(tl.y, br.y));
    viewport.Width = (int)ceilf(fabsf(tl.x - br.x));
    viewport.Height = (int)ceilf(fabsf(tl.y - br.y));
    if (viewport.Flags & Viewport::View_UseScissorRect)
    {
        PointF sctl = Orient2D.Transform(PointF((float)vp.ScissorLeft, (float)vp.ScissorTop));
        PointF scbr = Orient2D.Transform(PointF(float(vp.ScissorLeft+vp.ScissorWidth),
                                                float(vp.ScissorTop+vp.ScissorHeight)));
        viewport.Flags = vp.Flags;
        viewport.ScissorLeft = (int)ceilf(Alg::Min(sctl.x, scbr.x));
        viewport.ScissorTop = (int)ceilf(Alg::Min(sctl.y, scbr.y));
        viewport.ScissorWidth = (int)ceilf(fabsf(sctl.x - scbr.x));
        viewport.ScissorHeight = (int)ceilf(fabsf(sctl.y - scbr.y));
    }
    viewport.BufferWidth = vp.BufferWidth;
    viewport.BufferHeight = vp.BufferHeight;
    return viewport;
}
}}
}   // namespace f4m_1423353c0

// @f4 0x142335870
namespace f4m_142335870 {
struct Values_142335870
{
    uint32_t v[5];
};

struct Owner_142335870
{
    void FUN_142335870(const Values_142335870* source);

    char pad00[0x10];
    uint32_t a;     // 0x10
    uint32_t b;     // 0x14
    uint32_t c;     // 0x18
    uint32_t d;     // 0x1c
    uint32_t e;     // 0x20
};

void Owner_142335870::FUN_142335870(const Values_142335870* source)
{
    a = source->v[0];
    b = source->v[1];
    c = source->v[2];
    d = source->v[3];
    e = source->v[4];
}
}   // namespace f4m_142335870

// @f4 0x142335890
namespace f4m_142335890 {
// Record that stores a 32-bit state word at 0x2c.
struct Object
{
    void*    unk00;   // 0x00
    void*    unk08;   // 0x08
    void*    unk10;   // 0x10
    void*    unk18;   // 0x18
    void*    unk20;   // 0x20
    uint32_t unk28;   // 0x28
    uint32_t unk2c;   // 0x2c
};

// Stores the given state word.
void FUN_142335890(Object* self, uint32_t value)
{
    self->unk2c = value;
}
}   // namespace f4m_142335890

// @f4 0x1423358a0
namespace f4m_1423358a0 {
struct Object
{
    int32_t unknown000;
    int32_t unknown004;
    int32_t unknown008;
    int32_t unknown00c;
    int32_t unknown010;
    int32_t unknown014;
    uint8_t unknown018[0x10];
    uint32_t unknown028;
};

void FUN_1423358a0(Object* object, uint32_t type)
{
    switch (object->unknown028 & 0xc0)
    {
    case 0x40:
        object->unknown014 >>= 1;
        object->unknown00c >>= 1;
        if (type == 2)
        {
            int32_t half = object->unknown004 >> 1;
            object->unknown00c += half;
        }
        break;
    case 0x80:
        object->unknown010 >>= 1;
        object->unknown008 >>= 1;
        if (type == 2)
        {
            int32_t half = object->unknown000 >> 1;
            object->unknown008 += half;
        }
        break;
    }
}
}   // namespace f4m_1423358a0

// @f4 0x1423358e0
namespace f4m_1423358e0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HAL.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423358e0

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
class MemoryHeap;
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
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
}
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
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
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
    inline Point()                     { }
    inline Point(T x2, T y2)           { SetPoint(x2,y2); }
    inline void SetPoint(T x2, T y2)           { x=x2; y=y2; }
    inline const Point<T>   operator - (const Point<T> &pt) const { return Point<T>(x-pt.x, y-pt.y); }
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
    inline T Height() const    { return y2-y1; }
};
typedef Point<float> PointF;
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
     Matrix2x4&  Prepend       (const Matrix2x4& m);
     void		Transform(Point<T>* result, const Point<T>& p) const;
    inline Point<T>		Transform(const Point<T>& p) const;
    inline const Matrix2x4&            operator =  (const Matrix2x4 &m)
	{
		SetMatrix(m);
		return *this;
	}
    inline friend const Matrix2x4      operator * (const Matrix2x4 &m1, const Matrix2x4 &m2)
	{
		return Matrix2x4<T>(m1).Prepend(m2);
	}
    inline friend const PointF        operator * (const Matrix2x4 &m,  const PointF &pt)
	{
		return m.Transform(pt);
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
inline Point<T> Matrix2x4<T>::Transform(const Point<T>& p) const
{
    Point<T> pt;
    Transform(&pt, p);
    return pt;
}
template<typename T>
Matrix2x4<T>&  Matrix2x4<T>::Prepend(const Matrix2x4<T>& m)
{
    Matrix2x4<T> t = *this;
    M[0][0] = t.M[0][0] * m.M[0][0] + t.M[0][1] * m.M[1][0];
    M[1][0] = t.M[1][0] * m.M[0][0] + t.M[1][1] * m.M[1][0];
    M[0][1] = t.M[0][0] * m.M[0][1] + t.M[0][1] * m.M[1][1];
    M[1][1] = t.M[1][0] * m.M[0][1] + t.M[1][1] * m.M[1][1];
    M[0][2] = M[1][2] = 0;
    M[0][3] = t.M[0][0] * m.M[0][3] + t.M[0][1] * m.M[1][3] + t.M[0][3];
    M[1][3] = t.M[1][0] * m.M[0][3] + t.M[1][1] * m.M[1][3] + t.M[1][3];
    return *this;
}
template<typename T>
void    Matrix2x4<T>::Transform(Point<T>* result, const Point<T>& p) const
{
    result->x = M[0][0] * p.x + M[0][1] * p.y + M[0][3];
    result->y = M[1][0] * p.x + M[1][1] * p.y + M[1][3];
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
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
    class Matrix3x4Data
    {
    public:
        static const unsigned Rows = 3;
        T   M[Rows][4];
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
public:
    static const unsigned Rows = 4;
    T   M[Rows][4];
};
template <typename T>
class Matrix4x4 : public Matrix4x4Data<T>
{
};
typedef Matrix4x4<float>    Matrix4F;
}}
namespace Scaleform { namespace Render {
class MatrixState : public RefCountBase<MatrixState, StatRender_Mem>
{
public:
    Matrix2F            View2D;
    Matrix3F            View3D;
    Matrix4F            Proj3D;
    mutable Matrix4F    Proj3DLeft;
    mutable Matrix4F    Proj3DRight;
    Matrix2F            User;
    Matrix2F            User3D;
    Matrix2F            Orient2D;
    Matrix4F            Orient3D;
    Rect<int>           ViewRectOriginal;
    mutable Rect<int>   ViewRect;
    mutable Matrix2F    UserView;
    mutable Matrix4F    UVPO;
    mutable Matrix4F    ViewRectCompensated3D;
    mutable bool        UVPOChanged;
    virtual void        SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D);
};
}}
namespace Scaleform { namespace Render {
void MatrixState::SetUserMatrix(const Matrix2F& user, const Matrix2F& user3D)
{
    UVPOChanged = 1;
    User = user;
    UserView = View2D * (User * Orient2D);
    User3D = user3D;
    if (ViewRect.Width() > 0 && ViewRect.Height() > 0)
    {
        float w = (float)(ViewRect.Width());
        float h = (float)(ViewRect.Height());
        PointF center = PointF(w * 0.5f, h * 0.5f);
        PointF dc = User3D * center - center;
        User3D.M[0][3] = ( 2.0f * dc.x / w);
        User3D.M[1][3] = (-2.0f * dc.y / h);
    }
    else
    {
        User3D.M[0][3] = 0.0f;
        User3D.M[1][3] = 0.0f;
    }
}
}}
}   // namespace f4m_1423358e0

// @f4 0x142335af0
namespace f4m_142335af0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned __int64);
};



void FUN_142335af0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V2(auiArg1, auiArg1);
}
}   // namespace f4m_142335af0

// @f4 0x142335b00
namespace f4m_142335b00 {
// An eight-float transform block.  src: reasoned name
struct Transform32
{
    float m_afValues[8];
};

// The transform product: fills the first block and returns it.  src: reasoned name
extern "C" Transform32& FUN_142149550(Transform32& rOut, const Transform32& rA, const Transform32& rB);

// The object this initialiser fills in.  src: reasoned name
struct TransformHolder
{
    uint8_t m_uiUnk000[0x10];
    Transform32 m_kMat010;  // 0x10
    uint8_t m_uiUnk030[0x120 - 0x30];
    Transform32 m_kMat120;  // 0x120
    uint8_t m_uiUnk140[0x160 - 0x140];
    Transform32 m_kMat160;  // 0x160
    uint8_t m_uiUnk180[0x1e0 - 0x180];
    Transform32 m_kMat1E0;  // 0x1E0

    void Init(const Transform32* pMat);
};

// Copies the given transform in, then stores the product of the two later blocks
// into the 0x1E0 block.  src: reasoned name
void TransformHolder::Init(const Transform32* pMat)
{
    m_kMat010 = *pMat;

    Transform32 kFirst;
    Transform32 kSecond;
    const Transform32& rkProduct =
        FUN_142149550(kSecond, m_kMat010, FUN_142149550(kFirst, m_kMat120, m_kMat160));

    for (int i = 0; i < 8; ++i)
        m_kMat1E0.m_afValues[i] = rkProduct.m_afValues[i];
}
}   // namespace f4m_142335b00

// @f4 0x142335bc0
namespace f4m_142335bc0 {
uint64_t FUN_142936d38(uint64_t, uint32_t, uint32_t);

uint64_t FUN_142335bc0(uint64_t arg1, float arg2, float arg3, float arg4)
{
    FUN_142936d38(arg1, 0, static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x40));
    *reinterpret_cast<float*>(arg1 + 0xc) = arg2;
    *reinterpret_cast<float*>(arg1 + 0x1c) = arg3;
    *reinterpret_cast<float*>(arg1 + 0x2c) = arg4;
    *reinterpret_cast<uint32_t*>(arg1) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = 0x3f800000;
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = 0x3f800000;
    return arg1;
}
}   // namespace f4m_142335bc0

// @f4 0x142335c50
namespace f4m_142335c50 {
class Heap_142335c50 {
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
    virtual void* Alloc(void* poolId, uint32_t size, int* tag);
};

extern "C" Heap_142335c50* DAT_146577eb0;

struct FreeNode_142335c50 {
    FreeNode_142335c50* next;
};

struct Block_142335c50 {
    uint8_t data[0x1fc0];
    Block_142335c50* next;
};

struct Pool_142335c50 {
    Block_142335c50* head;
    Block_142335c50* tail;
    uint32_t curIdx;
    uint32_t unk14;
    FreeNode_142335c50* freeList;
    void* poolId;
};

void* FUN_142335c50(Pool_142335c50* self) {
    FreeNode_142335c50* n = self->freeList;
    if (n) {
        self->freeList = n->next;
        return n;
    }
    if (self->curIdx < 0x7F) {
        return self->tail->data + ((uint64_t)self->curIdx++ << 6);
    }
    int tag = 2;
    Block_142335c50* blk = (Block_142335c50*)DAT_146577eb0->Alloc(self->poolId, 0x1FC8, &tag);
    blk->next = 0;
    if (self->tail) {
        self->tail->next = blk;
    } else {
        self->head = blk;
    }
    self->tail = blk;
    self->curIdx = 1;
    return blk;
}
}   // namespace f4m_142335c50

// @f4 0x142335cf0
namespace f4m_142335cf0 {
struct Arg1;

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
};

void FUN_142335d10(unsigned __int64, unsigned int, unsigned int, unsigned int);

void FUN_142335cf0(unsigned __int64 auiArg0, Arg1* apArg1)
{
	FUN_142335d10(auiArg0, apArg1->u0, apArg1->u4, apArg1->u5);
}
}   // namespace f4m_142335cf0

// @f4 0x142335d10
namespace f4m_142335d10 {
namespace Scaleform
{
namespace Render
{
enum BlendMode
{
    Blend_None = 0,
    Blend_Normal = 1,
    Blend_Layer = 2,
    Blend_Multiply = 3,
    Blend_Screen = 4,
    Blend_Lighten = 5,
    Blend_Darken = 6,
    Blend_Difference = 7,
    Blend_Add = 8,
    Blend_Subtract = 9,
    Blend_Invert = 10,
    Blend_Alpha = 11,
    Blend_Erase = 12,
    Blend_Overlay = 13,
    Blend_HardLight = 14,
    Blend_Count = 20
};

// reasoned names: the profiler views can override the blend mode for display
class ProfileViews
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BlendMode GetBlendMode(BlendMode mode);
};

class HAL
{
public:
    enum FillFlagsType
    {
        FF_Multiply = 0x01,
        FF_Invert = 0x02,
        FF_Blending = 0x20
    };

    struct HALBlendState
    {
        BlendMode Mode;
        bool SourceAc;
        bool ForceAc;
    };

    virtual ~HAL();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void applyBlendModeImpl(BlendMode mode, bool sourceAc, bool forceAc);

    void applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc);

private:
    ProfileViews& GetProfiler() { return *(ProfileViews*)((char*)this + 0x30); }
    unsigned& GetFillFlags() { return *(unsigned*)((char*)this + 0x64); }
    HALBlendState& GetCurrentBlendState() { return *(HALBlendState*)((char*)this + 0x220); }
};

// src: PC_PDB_2019 0x142335d10
void HAL::applyBlendMode(BlendMode mode, bool sourceAc, bool forceAc)
{
    if (GetCurrentBlendState().Mode == mode && GetCurrentBlendState().SourceAc == sourceAc &&
        GetCurrentBlendState().ForceAc == forceAc)
        return;

    if ((unsigned)mode >= Blend_Count)
        mode = Blend_None;
    mode = GetProfiler().GetBlendMode(mode);

    unsigned& fillFlags = GetFillFlags();
    fillFlags &= ~(FF_Multiply | FF_Invert);
    if (mode == Blend_Multiply || mode == Blend_Screen)
        fillFlags |= FF_Multiply;
    else if (mode == Blend_Invert)
        fillFlags |= FF_Invert;

    if (mode > Blend_Normal)
        fillFlags |= FF_Blending;
    else
        fillFlags &= ~FF_Blending;

    GetCurrentBlendState().Mode = mode;
    GetCurrentBlendState().SourceAc = sourceAc;
    GetCurrentBlendState().ForceAc = forceAc;
    applyBlendModeImpl(mode, sourceAc, forceAc);
}
}
}
}   // namespace f4m_142335d10

// @f4 0x142335dd0
namespace f4m_142335dd0 {
struct FUN_142335dd0_Struct {
    void* vtable;
    uint8_t unk08[0x21E];
    uint8_t unk226;
};

extern "C" void FUN_142335dd0(FUN_142335dd0_Struct* self, uint8_t value)
{
    if (self->unk226 != value) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*VFunc)(FUN_142335dd0_Struct*);
        VFunc func = reinterpret_cast<VFunc>(vtable[0x158 / 8]);
        func(self);
        self->unk226 = value;
    }
}
}   // namespace f4m_142335dd0

// @f4 0x142335e10
namespace f4m_142335e10 {
struct FUN_142335e10_Struct {
    void* vtable;
    uint8_t unk08[0x234];
    uint32_t unk23c;
};

extern "C" void FUN_142335e10(FUN_142335e10_Struct* self, uint32_t value)
{
    if (value != self->unk23c) {
        void** vtable = *reinterpret_cast<void***>(self);
        typedef void (*VFunc)(FUN_142335e10_Struct*, uint32_t);
        VFunc func = reinterpret_cast<VFunc>(vtable[0x2a0 / 8]);
        func(self, value);
        self->unk23c = value;
    }
}
}   // namespace f4m_142335e10
