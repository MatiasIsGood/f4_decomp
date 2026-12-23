// src/f4staging/f4blk_142380000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <math.h>

// @f4 0x142386150
namespace f4m_142386150 {
struct PathBuilder;
void FUN_142386330(PathBuilder* path, float x, float y, uint32_t command);

void FUN_142386150(PathBuilder* path, float startX, float startY, float endX, float endY)
{
    const uint32_t lineCommand = 2;
    FUN_142386330(path, startX, startY, lineCommand);
    return FUN_142386330(path, endX, endY, lineCommand);
}
}   // namespace f4m_142386150

// @f4 0x142386190
namespace f4m_142386190 {
struct StrokeVertex
{
    float x;
    float y;
    float dist;

    StrokeVertex& operator=(const StrokeVertex& other)
    {
        x = other.x;
        y = other.y;
        dist = other.dist;
        return *this;
    }
};

struct StrokeVertexPaged
{
    void* heap;
    size_t size;
    size_t numPages;
    size_t maxPages;
    StrokeVertex** pages;

    void FUN_142388690(size_t page);
    void FUN_142386190(const StrokeVertex& vertex);
};

// Appends a vertex; first stores the distance from the previous vertex and drops a zero-length step.
void StrokeVertexPaged::FUN_142386190(const StrokeVertex& vertex)
{
    if (size)
    {
        size_t last = size - 1;
        StrokeVertex& previous = pages[last >> 4][last & 15];
        float dx = vertex.x - previous.x;
        float dy = vertex.y - previous.y;
        previous.dist = sqrtf(dy * dy + dx * dx);
        if (!(previous.dist > 0.0f))
            return;
    }
    size_t page = size >> 4;
    if (page >= numPages)
        FUN_142388690(page);
    pages[page][size & 15] = vertex;
    ++size;
}
}   // namespace f4m_142386190

// @f4 0x142386260
namespace f4m_142386260 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142386260
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
class LinearHeap
{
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
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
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
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class StrokeSorter : public TessBase
{
    struct PathType
    {
    };
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UInt8     segType;
        bool      snapX;
        bool      snapY;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    virtual void        AddVertex(CoordType x, CoordType y);
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
};
}}
namespace Scaleform { namespace Render {
void StrokeSorter::AddVertex(CoordType x, CoordType y)
{
    VertexType v = { x, y, 0, Math2D::Seg_LineTo, false, false };
    SrcVertices.PushBack(v);
}
}}
}   // namespace f4m_142386260

// @f4 0x142386300
namespace f4m_142386300 {
extern "C" void FUN_142386190(void* dst, void* src);

// src: reasoned name
struct Vector3
{
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: reasoned name
void FUN_142386300(void* self, float a, float b)
{
    Vector3 value;
    value.m_fX = a;
    value.m_fY = b;
    value.m_fZ = 0.0f;
    FUN_142386190((char*)self + 0x10, &value);
}
}   // namespace f4m_142386300

// @f4 0x142386330
namespace f4m_142386330 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142386330
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
class LinearHeap
{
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
    void PushBack(const T& val)
    {
        *dataPtr() = val;
        ++Size;
    }
    void PopBack()
    {
        if(Size) --Size;
    }
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }
    const T& Back() const
    {
        return (*this)[Size - 1];
    }
private:
    void allocPage(UPInt nb);
    T* dataPtr()
    {
        UPInt nb = Size >> PageShift;
        if(nb >= NumPages)
        {
            allocPage(nb);
        }
        return Pages[nb] + (Size & PageMask);
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};
template<class T> class ArrayUnsafe
{
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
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
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class StrokeSorter : public TessBase
{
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
        bool      snapX;
        bool      snapY;
    };
    typedef ArrayPaged<VertexType, 4, 16> VertexArrayType;
    typedef ArrayPaged<PathType,   4, 16> PathArrayType;
    virtual void        AddVertex(CoordType x, CoordType y);
    void AddVertexNV(CoordType x, CoordType y, unsigned segType=Math2D::Seg_LineTo);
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
void StrokeSorter::AddVertexNV(CoordType x, CoordType y, unsigned segType)
{
    if (SrcVertices.GetSize() == LastVertex && SrcVertices.GetSize() &&
        SrcVertices.Back().x == x && SrcVertices.Back().y == y)
    {
        LastVertex = SrcPaths.Back().start;
        SrcPaths.PopBack();
    }
    else
    {
        VertexType v = { x, y, 0, (UInt8)segType, false, false };
        SrcVertices.PushBack(v);
    }
}
}}
}   // namespace f4m_142386330

// @f4 0x142386550
namespace f4m_142386550 {
// src: PC_PDB_2019 0x142386550
// Scaleform::Render::Stroker::CalcEquidistant,
// from Scaleform/Render/Render_Stroker.cpp.

namespace Scaleform {
namespace Render {

typedef float  CoordType;
typedef size_t UPInt;

class LinearHeap
{
public:
    void* Alloc(UPInt size);
};

// Page-based array: fixed-size pages of 1 << PageSh elements, allocated
// on first use.
template<class T, unsigned PageSh, unsigned PtrPoolInc>
class ArrayPaged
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

    void Clear()
    {
        Size = 0;
    }

    const T& operator [] (UPInt i) const
    {
        return Pages[i >> PageShift][i & PageMask];
    }

    T& operator [] (UPInt i)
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

// A stroked-path vertex with the distance to its neighbour.
struct StrokeVertex
{
    CoordType x;
    CoordType y;
    CoordType dist;
};

// Path storage that filters coinciding vertices and knows the distances.
class StrokePath
{
public:
    void Clear()
    {
        Path.Clear();
    }

    UPInt GetVertexCount() const
    {
        return Path.GetSize();
    }

    const StrokeVertex& GetVertexPrev(UPInt i) const
    {
        if (i == 0)
            i += Path.GetSize();
        return Path[i - 1];
    }

    const StrokeVertex& GetVertex(UPInt i) const
    {
        return Path[i];
    }

    const StrokeVertex& GetVertexNext(UPInt i) const
    {
        if (++i >= Path.GetSize())
            i -= Path.GetSize();
        return Path[i];
    }

private:
    ArrayPaged<StrokeVertex, 4, 16> Path;
};

class TessBase
{
public:
    virtual ~TessBase();

    virtual void      Clear() = 0;
    virtual CoordType GetLastX() const = 0;
    virtual CoordType GetLastY() const = 0;
    virtual void      AddVertex(CoordType x, CoordType y) = 0;
    virtual void      ClosePath() = 0;
    virtual void      FinalizePath(unsigned leftStyle, unsigned rightStyle,
                                   bool leftComplex, bool rightComplex) = 0;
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

    enum EquidistantDir
    {
        DirForward,
        DirBackward
    };
};

class Stroker : public TessBase, public StrokerTypes
{
public:
    void CalcEquidistant(TessBase* tess, EquidistantDir dir);

private:
    void calcJoin(TessBase* tess,
                  const StrokeVertex& v0,
                  const StrokeVertex& v1,
                  const StrokeVertex& v2,
                  CoordType len1,
                  CoordType len2);

    LinearHeap*  pHeap;
    StrokePath   Path;
    CoordType    Width;
    LineJoinType LineJoin;
    LineCapType  StartLineCap;
    LineCapType  EndLineCap;
    CoordType    MiterLimit;
    CoordType    CurveTolerance;
    CoordType    IntersectionEpsilon;
    bool         Closed;
};

//------------------------------------------------------------------------
void Stroker::CalcEquidistant(TessBase* tess, EquidistantDir dir)
{
    if (Path.GetVertexCount() > 2)
    {
        UPInt i;
        if (dir == DirForward)
        {
            for (i = 0; i < Path.GetVertexCount(); ++i)
            {
                calcJoin(tess,
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexPrev(i).dist,
                         Path.GetVertex    (i).dist);
            }
        }
        else
        {
            for (i = Path.GetVertexCount(); i > 0; --i)
            {
                calcJoin(tess,
                         Path.GetVertexNext(i - 1),
                         Path.GetVertex    (i - 1),
                         Path.GetVertexPrev(i - 1),
                         Path.GetVertex    (i - 1).dist,
                         Path.GetVertexPrev(i - 1).dist);
            }
        }
        tess->ClosePath();
        tess->FinalizePath(0, 1, false, false);
    }
    Path.Clear();
}

}} // Scaleform::Render
}   // namespace f4m_142386550

// @f4 0x1423867b0
namespace f4m_1423867b0 {
void FUN_1423867b0(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_1423867b0

// @f4 0x1423867c0
namespace f4m_1423867c0 {
struct AllocationContext;
struct ResourceEntry;

struct ResourceArray
{
    ResourceEntry* entries;
    size_t capacity;
    size_t count;
    void* allocation;


    void Reset()
    {
        count = 0;
        capacity = 0;
        entries = 0;
        allocation = 0;
    }
};

struct OwnedResourceArray : ResourceArray
{
    void* allocator;
};

struct ResourceTables
{
    void* dispatch;
    AllocationContext* context;
    void* owner;
    OwnedResourceArray active;
    OwnedResourceArray pending;
    void* firstReference;
    void* lastReference;
    size_t referenceCapacity;
    OwnedResourceArray retained;
    ResourceArray retired;
    uint32_t revision;

    void FUN_1423867c0();
};

void FUN_14213f3f0(AllocationContext* context);

void ResourceTables::FUN_1423867c0()
{
    active.Reset();
    pending.Reset();
    firstReference = 0;
    lastReference = 0;
    retained.Reset();
    retired.Reset();
    revision = 0;
    return FUN_14213f3f0(context);
}
}   // namespace f4m_1423867c0

// @f4 0x142386840
namespace f4m_142386840 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	char pad38[0x1c];
	unsigned char u54;
};

void FUN_14213f3f0(unsigned __int64);

void FUN_142386840(Object* apThis)
{
	apThis->u28 = 0;
	apThis->u20 = 0;
	apThis->u18 = 0;
	apThis->u30 = 0;
	apThis->u54 = 0;
	FUN_14213f3f0(apThis->u8);
}
}   // namespace f4m_142386840

// @f4 0x142386860
namespace f4m_142386860 {
class StandInClass {
public:
    void FUN_142386860();
};

void StandInClass::FUN_142386860()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142386860

// @f4 0x142386880
namespace f4m_142386880 {
class StandInClass {
public:
    void FUN_142386880();
};

void StandInClass::FUN_142386880()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_142386880

// @f4 0x1423868a0
namespace f4m_1423868a0 {
class StandInClass {
public:
    void FUN_1423868a0();
};

void StandInClass::FUN_1423868a0()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423868a0

// @f4 0x1423868c0
namespace f4m_1423868c0 {
struct Object_1423868c0
{
    void FUN_1423868c0();

    uint8_t unk00[0x8];
    void* first; // 0x08
    void* second; // 0x10
};

// Clears both pointers.
void Object_1423868c0::FUN_1423868c0()
{
    first = NULL;
    second = NULL;
}
}   // namespace f4m_1423868c0

// @f4 0x1423868d0
namespace f4m_1423868d0 {
class StandInClass {
public:
    void FUN_1423868d0();
};

void StandInClass::FUN_1423868d0()
{
    *(uintptr_t*)(this + 0x18) = 0;
    *(uintptr_t*)(this + 0x10) = 0;
    *(uintptr_t*)(this + 8) = 0;
    *(uintptr_t*)(this + 0x20) = 0;
}
}   // namespace f4m_1423868d0

// @f4 0x1423868f0
namespace f4m_1423868f0 {
// src: PDB 1.10.155

float FUN_142937ace(float val);

namespace Scaleform {
namespace Render {

struct StrokeVertex // src: PDB 1.10.155
{
    float x;
    float y;
    float dist;
};

template <class T, int PageShift = 4, int PageSize = 16>
struct ArrayPaged // src: PDB 1.10.155
{
    enum {
        PageMask = PageSize - 1
    };

    void* pHeap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;

    size_t GetSize() const { return Size; }
    T& operator[](size_t index) {
        return Pages[index >> PageShift][index & PageMask];
    }
    const T& operator[](size_t index) const {
        return Pages[index >> PageShift][index & PageMask];
    }
    void PopBack() {
        if (Size != 0) {
            --Size;
        }
    }
};

struct StrokePath // src: PDB 1.10.155
{
    ArrayPaged<StrokeVertex, 4, 16> Path;

    bool ClosePath();
};

bool StrokePath::ClosePath()
{
    if (Path.GetSize() > 1) {
        const StrokeVertex& v0 = Path[0];
        StrokeVertex& last = Path[Path.GetSize() - 1];

        float dx = v0.x - last.x;
        float dy = v0.y - last.y;
        float d = FUN_142937ace(dy * dy + dx * dx);
        last.dist = d;
        if (d > 0.0f) {
            return false;
        }

        Path.PopBack();
        return Path.GetSize() > 2;
    }

    return false;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_1423868f0

// @f4 0x1423869a0
namespace f4m_1423869a0 {
// Does nothing (an empty override or callback).
void FUN_1423869a0()
{
}
}   // namespace f4m_1423869a0

// @f4 0x1423869b0
namespace f4m_1423869b0 {
struct Member10
{
	char data[0x44];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned char u54;
};
void FUN_1423868f0(void* apThis);

void FUN_1423869b0(Object* apThis)
{
	FUN_1423868f0(&apThis->k10);
	apThis->u54 = 1;
}
}   // namespace f4m_1423869b0

// @f4 0x1423869e0
namespace f4m_1423869e0 {
extern "C" float FUN_142937ace(float x);

struct Vec2_1423869e0 {
    float x;
    float y;
};

struct Vec3_1423869e0 {
    float x;
    float y;
    float z;
};

extern "C" bool FUN_1423869e0(Vec3_1423869e0* self, Vec2_1423869e0* other)
{
    float dx = other->x - self->x;
    float dy = other->y - self->y;
    float dist = FUN_142937ace(dx * dx + dy * dy);
    self->z = dist;
    return dist > 0.0f;
}
}   // namespace f4m_1423869e0

// @f4 0x142386a20
namespace f4m_142386a20 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp line 587 (StrokeSorter::FinalizePath)
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_ArrayPaged.h (ArrayPagedBase::PushBack, CutAt, GetSize)
// src: PC_PDB_2019 0x142386a20
typedef unsigned long long UPInt;
typedef float CoordType;

namespace Scaleform {
namespace Render {

class LinearHeap;

template<class T, int PageSh, int PtrPoolInc> class ArrayPaged
{
public:
    void PushBack(const T& val)
    {
        *acquireDataPtr() = val;
        ++Size;
    }
    void CutAt(UPInt newSize)
    {
        if (newSize < Size)
            Size = newSize;
    }
    UPInt GetSize() const { return Size; }

private:
    T* acquireDataPtr()
    {
        UPInt np = Size >> PageSh;
        if (np >= NumPages)
            allocPage(np);
        return Pages[np] + (Size & ((1 << PageSh) - 1));
    }
    void allocPage(UPInt nb);

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T**   Pages;
};

class StrokeSorter
{
public:
    struct PathType
    {
        unsigned start;
        unsigned numVer;
    };

    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        unsigned char segType;
        bool      snapX;
        bool      snapY;
    };

    enum
    {
        NumVerMask  = 0x0FFFFFFF,
        VisitedFlag = 0x40000000,
        ClosedFlag  = 0x20000000
    };

    virtual void FinalizePath(unsigned closeFlag, unsigned, bool, bool);

private:
    virtual ~StrokeSorter();
    LinearHeap*                       pHeap;
    ArrayPaged<VertexType, 4, 16>     SrcVertices;
    ArrayPaged<PathType, 4, 16>       SrcPaths;
    UPInt                             unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    UPInt                             unkA0, unkA8, unkB0, unkB8, unkC0;
    unsigned                          LastVertex;
};

void StrokeSorter::FinalizePath(unsigned closeFlag, unsigned, bool, bool)
{
    if (SrcVertices.GetSize() > LastVertex+1)
    {
        PathType p = { LastVertex, (unsigned)SrcVertices.GetSize() - LastVertex };
        if (closeFlag)
            p.numVer |= ClosedFlag;
        SrcPaths.PushBack(p);
        LastVertex = (unsigned)SrcVertices.GetSize();
    }
    else
    {
        SrcVertices.CutAt(LastVertex);
    }
}

} // Render
} // Scaleform
}   // namespace f4m_142386a20

// @f4 0x142386ac0
namespace f4m_142386ac0 {
// Does nothing (an empty override or callback).
void FUN_142386ac0()
{
}
}   // namespace f4m_142386ac0
