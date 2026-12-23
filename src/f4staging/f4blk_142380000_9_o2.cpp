// src/f4staging/f4blk_142380000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142389160
namespace f4m_142389160 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp, Stroker::calcMiter (+ Render_Math2D.h Intersection, Distance)
// src: PC_PDB_2019 0x142389160

namespace Scaleform { namespace Render {

typedef float CoordType;

struct StrokeVertex { CoordType x; CoordType y; CoordType dist; };

class TessBase
{
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void AddVertex(CoordType x, CoordType y);
};

struct StrokerTypes
{
    enum LineJoinType { MiterJoin, MiterBevelJoin, RoundJoin, BevelJoin };
    enum LineCapType { ButtCap, SquareCap, RoundCap };
};

namespace Math2D {
inline bool Intersection(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                         CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y, CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabs(den) < epsilon)
        return false;
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
inline CoordType Distance(CoordType x1, CoordType y1, CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
}

class Stroker : public TessBase
{
public:
    typedef StrokerTypes::LineJoinType LineJoinType;
    enum { MiterBevelJoin = StrokerTypes::MiterBevelJoin };
    void*     pHeap;
    char      Path[40];
    CoordType Width;
    void calcMiter(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1, const StrokeVertex& v2,
                   CoordType dx1, CoordType dy1, CoordType dx2, CoordType dy2,
                   LineJoinType lineJoin, CoordType miterLimit, CoordType epsilon, CoordType dbevel);
};

void Stroker::calcMiter(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1, const StrokeVertex& v2,
                        CoordType dx1, CoordType dy1, CoordType dx2, CoordType dy2,
                        LineJoinType lineJoin, CoordType miterLimit, CoordType epsilon, CoordType dbevel)
{
    CoordType xi  = v1.x;
    CoordType yi  = v1.y;
    CoordType di  = 1;
    CoordType lim = Width * miterLimit;
    bool miterLimitExceeded = true;
    bool intersectionFailed = true;

    if(Math2D::Intersection(v0.x+dx1, v0.y+dy1, v1.x+dx1, v1.y+dy1,
                            v1.x+dx2, v1.y+dy2, v2.x+dx2, v2.y+dy2,
                            &xi, &yi, epsilon))
    {
        di = Math2D::Distance(v1.x, v1.y, xi, yi);
        if(di <= lim)
        {
            tess->AddVertex(xi, yi);
            miterLimitExceeded = false;
        }
        intersectionFailed = false;
    }
    else
    {
        CoordType x2 = v1.x + dx1;
        CoordType y2 = v1.y + dy1;
        if(((v0.x - x2)*dy1 - (v0.y - y2)*dx1 < 0.0) !=
           ((v2.x - x2)*dy1 - (v2.y - y2)*dx1 < 0.0))
        {
            tess->AddVertex(v1.x + dx1, v1.y + dy1);
            miterLimitExceeded = false;
        }
    }

    if(miterLimitExceeded)
    {
        switch(lineJoin)
        {
        case MiterBevelJoin:
            tess->AddVertex(v1.x + dx1, v1.y + dy1);
            tess->AddVertex(v1.x + dx2, v1.y + dy2);
            break;

        default:
            if(intersectionFailed)
            {
                tess->AddVertex(v1.x + dx1 - dy1 * miterLimit,
                                v1.y + dy1 + dx1 * miterLimit);
                tess->AddVertex(v1.x + dx2 + dy2 * miterLimit,
                                v1.y + dy2 - dx2 * miterLimit);
            }
            else
            {
                CoordType x1 = v1.x + dx1;
                CoordType y1 = v1.y + dy1;
                CoordType x2 = v1.x + dx2;
                CoordType y2 = v1.y + dy2;
                di = (lim - dbevel) / (di - dbevel);
                tess->AddVertex(x1 + (xi - x1) * di, y1 + (yi - y1) * di);
                tess->AddVertex(x2 + (xi - x2) * di, y2 + (yi - y2) * di);
            }
            break;
        }
    }
}

}}
}   // namespace f4m_142389160

// @f4 0x1423895b0
namespace f4m_1423895b0 {
namespace Scaleform { namespace Render {

class StrokeSorter
{
public:
    struct SortedPathType
    {
        float firstKey, secondKey;
    };
};

} }

// Order of the paths in StrokeSorter::Sort: by the first key, equal ones by the second.
bool FUN_1423895b0(const Scaleform::Render::StrokeSorter::SortedPathType& left, const Scaleform::Render::StrokeSorter::SortedPathType& right)
{
    if (left.firstKey == right.firstKey)
        return left.secondKey < right.secondKey;
    return left.firstKey < right.firstKey;
}
}   // namespace f4m_1423895b0

// @f4 0x1423895e0
namespace f4m_1423895e0 {
struct PagedStorage {
    void* heap;
    size_t size;
    size_t pageCount;
    size_t pageCapacity;
    uint64_t** pages;
};

extern void FUN_1423885f0(PagedStorage* storage, size_t pageIndex);

uint64_t* FUN_1423895e0(PagedStorage* storage)
{
    const size_t elementsPerPage = 16;
    size_t pageIndex = storage->size / elementsPerPage;
    if (pageIndex >= storage->pageCount) {
        FUN_1423885f0(storage, pageIndex);
    }
    return &storage->pages[pageIndex][storage->size % elementsPerPage];
}
}   // namespace f4m_1423895e0

// @f4 0x142389620
namespace f4m_142389620 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142388690(Object* object, uint64_t blockIndex);

Element* FUN_142389620(Object* object)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142388690(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142389620

// @f4 0x142389670
namespace f4m_142389670 {
class MemoryHeap;

// A 16-byte element of the paged array (16 elements per 256-byte page).
struct PagedArrayItem
{
    void* first;
    void* second;
};

// Scaleform-style ArrayPaged (PageShift 4) whose pages come from a heap.
struct PagedItemArray
{
    PagedArrayItem* GetNextFreeItem();
    void FUN_142388730(size_t pageIndex);

    MemoryHeap* heap;         // 00
    size_t size;              // 08
    size_t numPages;          // 10
    size_t maxPages;          // 18
    PagedArrayItem** pages;   // 20
};



// src: reasoned name: makes sure the page for index `size` exists (allocating it through the heap) and
// returns the slot one past the last element, as Scaleform's ArrayPaged does before a push.
PagedArrayItem* PagedItemArray::GetNextFreeItem()
{
    size_t pageIndex = size >> 4;
    if (pageIndex >= numPages) {
        FUN_142388730(pageIndex);
    }
    return pages[pageIndex] + (size & 15);
}
}   // namespace f4m_142389670

// @f4 0x1423896b0
namespace f4m_1423896b0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1423896b0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
}
namespace Scaleform { namespace Alg {
template<class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array& arr, UPInt start, UPInt end, const Value& val, Less less)
{
    SPInt first = (SPInt)start;
    SPInt len   = (SPInt)(end - start);
    SPInt half;
    SPInt middle;
    while(len > 0)
    {
        half = len >> 1;
        middle = first + half;
        if(less(arr[middle], val))
        {
            first = middle + 1;
            len   = len - half - 1;
        }
        else
        {
            len = half;
        }
    }
    return (UPInt)first;
}
template<class Array, class Value, class Less>
UPInt LowerBound(const Array& arr, const Value& val, Less less)
{
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}
}}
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
template<class T> class ArrayUnsafe
{
public:
    UPInt GetSize() const
    {
        return Size;
    }
    const T& operator [] (UPInt i) const { return Array[i]; }
private:
    LinearHeap* pHeap;
    UPInt       Size;
    T*          Array;
};
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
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
        CoordType   x, y;
        PathType*   thisPath;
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
    virtual void        AddVertex(CoordType x, CoordType y);
private:
    static bool cmpPaths(const SortedPathType& a, const SortedPathType& b)
    {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    }
    unsigned    findNext(const PathType& outPath) const;
private:
    LinearHeap*                     pHeap;
    VertexArrayType                 SrcVertices;
    PathArrayType                   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    VertexArrayType                 OutVertices;
};
}}
namespace Scaleform { namespace Render {
unsigned StrokeSorter::findNext(const PathType& outPath) const
{
    const VertexType& end = OutVertices[outPath.start + (outPath.numVer & NumVerMask) - 1];
    SortedPathType find = { end.x, end.y };
    UPInt idx = Alg::LowerBound(SortedPaths, find, cmpPaths);
    for (; idx < SortedPaths.GetSize(); ++idx)
    {
        const SortedPathType& p2 = SortedPaths[idx];
        if (p2.x != find.x || p2.y != find.y)
        {
            break;
        }
        if ((p2.thisPath->numVer & VisitedFlag) == 0)
        {
            return (unsigned)idx;
        }
    }
    return ~0U;
}
}}
}   // namespace f4m_1423896b0

// @f4 0x1423898a0
namespace f4m_1423898a0 {
extern char DAT_142f00680[];
namespace Scaleform { namespace Render {
class LinearHeap;
class TessBase { public: void* pVTable; };
struct HeapArray
{
    LinearHeap* pHeap;
    unsigned long long a, b, c, d;
    void Init(LinearHeap* h) { a = 0; b = 0; c = 0; d = 0; pHeap = h; }
};
class StrokerAA : public TessBase
{
public:
    StrokerAA(LinearHeap* heap);
    int LineJoin;
    int StartLineCap;
    int EndLineCap;
    float MiterLimit;
    unsigned StyleLeft;
    unsigned StyleRight;
    unsigned unk20;
    unsigned unk24;
    float WidthLeft;
    float WidthRight;
    float AaWidth;
    float Epsilon;
    bool bClosed;
    HeapArray Path;
    HeapArray Vertices;
    HeapArray Triangles;
    unsigned long long unkb8;
    unsigned long long unkc0;
    unsigned SolidL;
    unsigned SolidR;
    unsigned TotalL;
    unsigned TotalR;
};
// src: PC_PDB_2019 0x1423898a0
StrokerAA::StrokerAA(LinearHeap* heap)
{
    pVTable = DAT_142f00680;
    LineJoin = 2;
    StartLineCap = 2;
    EndLineCap = 2;
    MiterLimit = 3.0f;
    StyleLeft = 1;
    StyleRight = 1;
    unk20 = 0;
    unk24 = 0;
    WidthLeft = 0.5f;
    WidthRight = 0.5f;
    AaWidth = 1.0f;
    Epsilon = 0.01f;
    bClosed = false;
    Path.Init(heap);
    Vertices.Init(heap);
    Triangles.Init(heap);
    SolidL = 0x7149f2ca;
    SolidR = 0x7149f2ca;
    TotalL = 0xf149f2ca;
    TotalR = 0xf149f2ca;
}
}}
}   // namespace f4m_1423898a0

// @f4 0x142389980
namespace f4m_142389980 {
struct Record {
    float    x;      // 0x0
    float    y;      // 0x4
    uint16_t a;      // 0x8
    uint16_t b;      // 0xa
};

Record* FUN_142389980(Record* self, float x, float y, uint16_t a, uint16_t b)
{
    self->x = x;
    self->y = y;
    self->b = b;
    self->a = a;
    return self;
}
}   // namespace f4m_142389980

// @f4 0x1423899a0
namespace f4m_1423899a0 {
struct InputState
{
    uint64_t inputSlots[7];
    uint16_t inputFlags;
};

InputState* FUN_1423899a0(InputState* state)
{
    for (size_t index = 0; index < 7; ++index)
        state->inputSlots[index] = 0;
    state->inputFlags = 0;
    return state;
}
}   // namespace f4m_1423899a0

// @f4 0x1423899d0
namespace f4m_1423899d0 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_1423899d0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_1423899d0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423899d0

// @f4 0x1423899f0
namespace f4m_1423899f0 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_1423899f0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_1423899f0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_1423899f0

// @f4 0x142389a10
namespace f4m_142389a10 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142389a10(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142389a10(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142389a10

// @f4 0x142389a30
namespace f4m_142389a30 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142389a30(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142389a30(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142389a30

// @f4 0x142389a50
namespace f4m_142389a50 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142389a50(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142389a50

// @f4 0x142389a80
namespace f4m_142389a80 {
// Applies the point to the owner's sub-object.  src: reasoned name
extern "C" void FUN_142386190(void* aSub, float* aPoint);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x40];
};

// Builds the point and applies it.
// src: reasoned name
void FUN_142389a80(Self* self, float a2, float a3)
{
    float point[3];
    point[0] = a2;
    point[1] = a3;
    point[2] = 0.0f;
    FUN_142386190((char*)self + 0x40, point);
}
}   // namespace f4m_142389a80

// @f4 0x142389ab0
namespace f4m_142389ab0 {
struct Member40
{
	char data[0x30];
};

struct Object
{
	char pad00[0x38];
	volatile unsigned char u38;
	char pad39[0x7];
	Member40 k40;
	volatile unsigned __int64 u70;
	volatile unsigned __int64 u78;
	volatile unsigned __int64 u80;
	volatile unsigned __int64 u88;
	char pad90[0x8];
	volatile unsigned __int64 u98;
	volatile unsigned __int64 ua0;
	volatile unsigned __int64 ua8;
	volatile unsigned __int64 ub0;
	char padb8[0x10];
	volatile unsigned int uc8;
	volatile unsigned int ucc;
	volatile unsigned int ud0;
	volatile unsigned int ud4;
};
void FUN_1423868d0(void* apThis);

void FUN_142389ab0(Object* apThis)
{
	FUN_1423868d0(&apThis->k40);
	apThis->u80 = 0;
	apThis->u78 = 0;
	apThis->u70 = 0;
	apThis->u88 = 0;
	apThis->ua8 = 0;
	apThis->ua0 = 0;
	apThis->u98 = 0;
	apThis->ub0 = 0;
	apThis->u38 = 0;
	apThis->uc8 = 0x7149f2ca;
	apThis->ucc = 0x7149f2ca;
	apThis->ud0 = 0xf149f2ca;
	apThis->ud4 = 0xf149f2ca;
}
}   // namespace f4m_142389ab0

// @f4 0x142389b70
namespace f4m_142389b70 {
struct Member40
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	unsigned char u38;
	char pad39[0x7];
	Member40 k40;
};
void FUN_1423868f0(void* apThis);

void FUN_142389b70(Object* apThis)
{
	FUN_1423868f0(&apThis->k40);
	apThis->u38 = 1;
}
}   // namespace f4m_142389b70

// @f4 0x142389b90
namespace f4m_142389b90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      FinalizePath and the same-unit bodies tagged below need)
// src: PC_PDB_2019 0x142389b90
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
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
    UPInt GetSize() const
    {
        return Size;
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
}}
namespace Scaleform { namespace Render {
typedef float CoordType;
namespace Math2D
{
const CoordType Pi = (CoordType)3.14159265358979323846;
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
template<class V1, class V2, class V3>
inline CoordType CrossProduct(const V1& v1, const V2& v2, const V3& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}
inline CoordType Distance(CoordType x1, CoordType y1,
                          CoordType x2, CoordType y2)
{
    CoordType dx = x2 - x1;
    CoordType dy = y2 - y1;
    return sqrtf(dx * dx + dy * dy);
}
inline bool Intersection(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y,
                         CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
    {
        return false;
    }
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}
}}}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class RectData
{
};
}}
namespace Scaleform { namespace Render {
class TessBase
{
public:
    virtual unsigned    GetMeshCount() const = 0;
};
}}
namespace Scaleform { namespace Render {
struct StrokeVertex
{
    CoordType x;
    CoordType y;
    CoordType dist;
};
class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
    void        Clear();
    bool        ClosePath();
    UPInt GetVertexCount() const
    {
        return Path.GetSize();
    }
    StrokeVertex& GetVertex(UPInt i)
    {
        return Path[i];
    }
    const StrokeVertex& GetVertexNext(UPInt i) const
    {
        if(++i >= Path.GetSize()) i -= Path.GetSize();
        return Path[i];
    }
    const StrokeVertex& GetVertexForw(UPInt i) const
    {
        i += 2;
        if(i >= Path.GetSize()) i -= Path.GetSize();
        return Path[i];
    }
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
}}
namespace Scaleform { namespace Render {
class StrokerAA : public StrokerTypes, public TessBase
{
public:
    struct VertexType
    {
    };
    struct TriangleType
    {
        unsigned v1, v2, v3;
    };
    virtual void        FinalizePath(unsigned, unsigned, bool, bool);
private:
    enum VertexMarkers
    {
        MarkerSolidL = 0xFFFFFFFC,
        MarkerSolidR = 0xFFFFFFFD,
        MarkerTotalL = 0xFFFFFFFE,
        MarkerTotalR = 0xFFFFFFFF
    };
    struct WidthsType
    {
        CoordType solidWidthL;
        CoordType solidWidthR;
        CoordType solidWidth;
        CoordType totalWidthL;
        CoordType totalWidthR;
        CoordType totalWidth;
        CoordType widthCoeff;
        CoordType solidCoeffL;
        CoordType solidCoeffR;
        CoordType solidLimitL;
        CoordType solidLimitR;
        CoordType totalLimitL;
        CoordType totalLimitR;
        bool      solidFlagL;
        bool      solidFlagR;
        bool      aaFlagL;
        bool      aaFlagR;
        bool      solidFlag;
        bool      rightSideCalc;
        WidthsType() :
            solidWidthL(0), solidWidthR(0), solidWidth(0),
            totalWidthL(0), totalWidthR(0), totalWidth(0),
            widthCoeff(0),
            solidCoeffL(0), solidCoeffR(0),
            solidLimitL(0), solidLimitR(0),
            totalLimitL(0), totalLimitR(0),
            solidFlagL(0),  solidFlagR(0),
            aaFlagL(0),     aaFlagR(0),
            solidFlag(0),   rightSideCalc(0)
        {}
    };
    struct JoinParamType
    {
        CoordType dx1SolidL, dy1SolidL, dx1TotalL, dy1TotalL;
        CoordType dx2SolidL, dy2SolidL, dx2TotalL, dy2TotalL;
        CoordType dx3SolidL, dy3SolidL, dx3TotalL, dy3TotalL;
        CoordType dx1SolidR, dy1SolidR, dx1TotalR, dy1TotalR;
        CoordType dx2SolidR, dy2SolidR, dx2TotalR, dy2TotalR;
        CoordType dx3SolidR, dy3SolidR, dx3TotalR, dy3TotalR;
        CoordType dbSolidL, dbTotalL, dbSolidR, dbTotalR;
        CoordType xMiterPrevL, yMiterPrevL;
        CoordType xMiterPrevR, yMiterPrevR;
        CoordType dMiterPrevL, dMiterPrevR;
        CoordType xMiterThisL, yMiterThisL;
        CoordType xMiterThisR, yMiterThisR;
        CoordType dMiterThisL, dMiterThisR;
        CoordType xMiterNextL, yMiterNextL;
        CoordType xMiterNextR, yMiterNextR;
        CoordType dMiterNextL, dMiterNextR;
        CoordType xSolidMiterL, ySolidMiterL;
        CoordType xSolidMiterR, ySolidMiterR;
        CoordType dSolidMiterL, dSolidMiterR;
        bool badMiterPrevL, badMiterPrevR;
        bool badMiterThisL, badMiterThisR;
        bool badMiterNextL, badMiterNextR;
        bool rightTurnPrev, rightTurnThis, rightTurnNext;
        bool overlapPrev, overlapThis;
        JoinParamType() :
            dx1SolidL(0), dy1SolidL(0), dx1TotalL(0), dy1TotalL(0),
            dx2SolidL(0), dy2SolidL(0), dx2TotalL(0), dy2TotalL(0),
            dx3SolidL(0), dy3SolidL(0), dx3TotalL(0), dy3TotalL(0),
            dx1SolidR(0), dy1SolidR(0), dx1TotalR(0), dy1TotalR(0),
            dx2SolidR(0), dy2SolidR(0), dx2TotalR(0), dy2TotalR(0),
            dx3SolidR(0), dy3SolidR(0), dx3TotalR(0), dy3TotalR(0),
            dbSolidL(0), dbTotalL(0), dbSolidR(0), dbTotalR(0),
            xMiterPrevL(0), yMiterPrevL(0),
            xMiterPrevR(0), yMiterPrevR(0),
            dMiterPrevL(0), dMiterPrevR(0),
            xMiterThisL(0), yMiterThisL(0),
            xMiterThisR(0), yMiterThisR(0),
            dMiterThisL(0), dMiterThisR(0),
            xMiterNextL(0), yMiterNextL(0),
            xMiterNextR(0), yMiterNextR(0),
            dMiterNextL(0), dMiterNextR(0),
            xSolidMiterL(0), ySolidMiterL(0),
            xSolidMiterR(0), ySolidMiterR(0),
            dSolidMiterL(0), dSolidMiterR(0),
            badMiterPrevL(0), badMiterPrevR(0),
            badMiterThisL(0), badMiterThisR(0),
            badMiterNextL(0), badMiterNextR(0),
            rightTurnPrev(0), rightTurnThis(0), rightTurnNext(0),
            overlapPrev(0), overlapThis(0) {}
    };
    unsigned addVertex(CoordType x, CoordType y, unsigned style, unsigned alpha=1);
    void addTriangle(unsigned v1, unsigned v2, unsigned v3);
    void calcWidths(WidthsType& w) const;
    void calcButtCap(const StrokeVertex& v1,
                     const StrokeVertex& v2,
                     CoordType len,
                     const WidthsType& w,
                     bool endFlag);
    void calcRoundCap(const StrokeVertex& v1,
                      const StrokeVertex& v2,
                      CoordType len,
                      const WidthsType& w,
                      bool endFlag);
    void calcCap(const StrokeVertex& v1,
                 const StrokeVertex& v2,
                 CoordType len,
                 const WidthsType& w,
                 bool endFlag);
    void calcRoundJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p);
    void calcBevelJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p,
                       LineJoinType lineJoin);
    void calcMiterJoin(const StrokeVertex& v1,
                       const WidthsType& w,
                       const JoinParamType& p,
                       LineJoinType lineJoin);
    static
    bool MitersIntersect(CoordType ax, CoordType ay,
                         CoordType bx, CoordType by,
                         CoordType cx, CoordType cy,
                         CoordType dx, CoordType dy,
                         CoordType epsilon);
    void calcJoinParam(const StrokeVertex& v1,
                       const StrokeVertex& v2,
                       const StrokeVertex& v3,
                       const WidthsType& w,
                       JoinParamType& p);
    void calcInitialJoinParam(const StrokeVertex& v1,
                              const StrokeVertex& v2,
                              const WidthsType& w,
                              JoinParamType& p);
    void calcJoin(const StrokeVertex& v1,
                  const StrokeVertex& v2,
                  const StrokeVertex& v3,
                  const WidthsType& w,
                  JoinParamType& p);
    void calcButtJoin(const StrokeVertex& v1,
                      const StrokeVertex& v2,
                      CoordType len,
                      const WidthsType& w);
    LineJoinType                    LineJoin;
    LineCapType                     StartLineCap;
    LineCapType                     EndLineCap;
    CoordType                       MiterLimit;
    unsigned                        StyleLeft;
    unsigned                        StyleRight;
    CoordType                       WidthLeft;
    CoordType                       WidthRight;
    CoordType                       AaWidthLeft;
    CoordType                       AaWidthRight;
    CoordType                       Tolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
    StrokePath                      Path;
    ArrayPaged<VertexType, 4, 16>   Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned                        SolidL;
    unsigned                        SolidR;
    unsigned                        TotalL;
    unsigned                        TotalR;
};
}}
namespace Scaleform { namespace Render {
void StrokerAA::calcCap(const StrokeVertex& v0,
                        const StrokeVertex& v1,
                        CoordType len,
                        const WidthsType& w,
                        bool endFlag)
{
    switch(endFlag ? EndLineCap : StartLineCap)
    {
    case ButtCap:
    case SquareCap: calcButtCap  (v0, v1, len, w, endFlag); break;
    case RoundCap:  calcRoundCap (v0, v1, len, w, endFlag); break;
    }
}
// @f4-second-body 0x14238d8d0
void StrokerAA::calcRoundJoin(const StrokeVertex& v1,
                              const WidthsType& w,
                              const JoinParamType& p)
{
    CoordType xSolid, ySolid;
    CoordType xTotal, yTotal;
    CoordType dx, dy, a1, a2, da;
    unsigned  newSolidL, newTotalL, newSolidR, newTotalR;
    int       i, n;
    bool      overlap = p.overlapPrev | p.overlapThis;
    if(p.rightTurnThis)
    {
        if((2*w.solidWidthR - p.dbTotalR) < Tolerance * (0.25f/2))
        {
            calcMiterJoin(v1, w, p, MiterJoin);
            return;
        }
        xTotal = overlap ? v1.x + p.dx1TotalR : p.xMiterThisR;
        yTotal = overlap ? v1.y + p.dy1TotalR : p.yMiterThisR;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffR;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffR;
        newSolidL = addVertex(v1.x - p.dx1SolidL, v1.y - p.dy1SolidL, StyleLeft);
        newTotalL = w.aaFlagL?
                    addVertex(v1.x - p.dx1TotalL, v1.y - p.dy1TotalL, StyleLeft, 0):
                    newSolidL;
        newSolidR = w.solidFlag?
                    addVertex(xSolid, ySolid, StyleRight):
                    newSolidL;
        newTotalR = w.aaFlagR?
                    addVertex(xTotal, yTotal, StyleRight, 0):
                    newSolidR;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidL, newSolidR, newSolidL);
            addTriangle(SolidL, SolidR,  newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(TotalL, SolidL,  newSolidL);
            addTriangle(TotalL, newSolidL, newTotalL);
        }
        if(w.aaFlagR)
        {
            addTriangle(SolidR, newTotalR, newSolidR);
            addTriangle(SolidR, TotalR,  newTotalR);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidR =             addVertex(v1.x + p.dx2SolidR, v1.y + p.dy2SolidR, StyleRight);
            TotalR = w.aaFlagR ? addVertex(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR, StyleRight, 0) : newSolidR;
        }
        a1 = atan2f(-p.dy1TotalL, -p.dx1TotalL);
        a2 = atan2f(-p.dy2TotalL, -p.dx2TotalL);
        if(a1 < a2) a2 -= 2 * Math2D::Pi;
        da = acosf(w.totalWidthL / (w.totalWidthL + 0.25f * Tolerance)) * 2;
        n = int((a1 - a2) / da) + 1;
        da = (a1 - a2) / n;
        a1 -= da;
        for(i = 0; i < n; i++)
        {
            dx = cosf(a1);
            dy = sinf(a1);
            if(w.solidFlag)
            {
                newSolidL = addVertex(v1.x + dx * w.solidWidthL,
                                      v1.y + dy * w.solidWidthL,
                                      StyleLeft);
            }
            newTotalL = w.aaFlagL ?
                        addVertex(v1.x + dx * w.totalWidthL,
                                  v1.y + dy * w.totalWidthL,
                                  StyleLeft, 0):
                        newSolidL;
            if(w.solidFlagL)
            {
                addTriangle(SolidR, newSolidL, SolidL);
            }
            if(w.aaFlagL)
            {
                addTriangle(SolidL, newSolidL, TotalL);
                addTriangle(TotalL, newSolidL, newTotalL);
            }
            SolidL = newSolidL;
            TotalL = newTotalL;
            a1 -= da;
        }
    }
    else
    {
        if((2*w.solidWidthL - p.dbTotalL) < Tolerance * (0.25f/2))
        {
            calcMiterJoin(v1, w, p, MiterJoin);
            return;
        }
        xTotal = overlap ? v1.x - p.dx1TotalL : p.xMiterThisL;
        yTotal = overlap ? v1.y - p.dy1TotalL : p.yMiterThisL;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffL;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffL;
        newSolidR = addVertex(v1.x + p.dx1SolidR, v1.y + p.dy1SolidR, StyleRight);
        newTotalR = w.aaFlagR ?
                    addVertex(v1.x + p.dx1TotalR, v1.y + p.dy1TotalR, StyleRight, 0):
                    newSolidR;
        newSolidL = w.solidFlag ?
                    addVertex(xSolid, ySolid, StyleLeft):
                    newSolidR;
        newTotalL = w.aaFlagL ?
                    addVertex(xTotal, yTotal, StyleLeft, 0) :
                    newSolidL;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidR, newSolidR, newSolidL);
            addTriangle(SolidR, newSolidL, SolidL);
        }
        if(w.aaFlagR)
        {
            addTriangle(TotalR, newSolidR, SolidR);
            addTriangle(TotalR, newTotalR, newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(SolidL, newSolidL, newTotalL);
            addTriangle(SolidL, newTotalL, TotalL);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidL = addVertex(v1.x - p.dx2SolidL, v1.y - p.dy2SolidL, StyleLeft);
            TotalL = w.aaFlagL ?
                       addVertex(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL, StyleLeft, 0):
                       newSolidL;
        }
        a1 = atan2f(p.dy1TotalR, p.dx1TotalR);
        a2 = atan2f(p.dy2TotalR, p.dx2TotalR);
        if(a1 > a2) a2 += 2 * Math2D::Pi;
        da = acosf(w.totalWidthR / (w.totalWidthR + 0.25f * Tolerance)) * 2;
        n = int((a2 - a1) / da) + 1;
        da = (a2 - a1) / n;
        a1 += da;
        for(i = 0; i < n; i++)
        {
            dx = cosf(a1);
            dy = sinf(a1);
            if(w.solidFlag)
            {
                newSolidR = addVertex(v1.x + dx * w.solidWidthR,
                                      v1.y + dy * w.solidWidthR,
                                      StyleRight);
            }
            newTotalR = w.aaFlagR ?
                        addVertex(v1.x + dx * w.totalWidthR,
                                  v1.y + dy * w.totalWidthR,
                                  StyleRight, 0):
                        newSolidR;
            if(w.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolidR);
            }
            if(w.aaFlagR)
            {
                addTriangle(SolidR, TotalR,  newSolidR);
                addTriangle(TotalR, newTotalR, newSolidR);
            }
            SolidR = newSolidR;
            TotalR = newTotalR;
            a1 += da;
        }
    }
}
// @f4-second-body 0x14238b200
void StrokerAA::calcBevelJoin(const StrokeVertex& v1,
                              const WidthsType& w,
                              const JoinParamType& p,
                              LineJoinType lineJoin)
{
    CoordType xSolid, ySolid, kSolid=0;
    CoordType xTotal, yTotal, kTotal;
    CoordType d2, k2, x1, y1;
    unsigned  newSolidL, newTotalL, newSolidR, newTotalR;
    bool      overlap = p.overlapPrev | p.overlapThis;
    if(p.rightTurnThis)
    {
        xTotal = overlap ? v1.x + p.dx1TotalR : p.xMiterThisR;
        yTotal = overlap ? v1.y + p.dy1TotalR : p.yMiterThisR;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffR;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffR;
        if(lineJoin == MiterJoin)
        {
            d2 = p.dSolidMiterL - p.dbSolidL;
            if(d2 == 0) d2 = 1;
            kSolid = w.totalLimitL - p.dbSolidL - w.totalWidthL + w.solidWidthL;
            if(kSolid > d2) kSolid = d2;
            k2 = w.solidLimitL - p.dbSolidL;
            kSolid = (kSolid + k2) / (2 * d2);
            d2 = p.dMiterThisL - p.dbTotalL;
            if(d2 == 0) d2 = 1;
            kTotal = w.totalLimitL - p.dbTotalL;
            k2 = w.solidLimitL - p.dbTotalL + w.totalWidthL - w.solidWidthL;
            kTotal = (kTotal + k2) / (2 * d2);
            x1 = v1.x - p.dx1SolidL;
            y1 = v1.y - p.dy1SolidL;
            newSolidL = addVertex(x1 + (p.xSolidMiterL - x1) * kSolid,
                                  y1 + (p.ySolidMiterL - y1) * kSolid,
                                  StyleLeft);
        }
        else
        {
            newSolidL = addVertex(v1.x - p.dx1SolidL,
                                  v1.y - p.dy1SolidL,
                                  StyleLeft);
            d2 = (p.dMiterThisL - p.dbTotalL);
            if(d2 == 0) d2 = 1;
            kTotal = (p.dbSolidL + w.totalWidthL - w.solidWidthL - p.dbTotalL) / d2;
        }
        if(w.aaFlagL)
        {
            x1 = v1.x - p.dx1TotalL;
            y1 = v1.y - p.dy1TotalL;
            newTotalL = addVertex(x1 + (p.xMiterThisL - x1) * kTotal,
                                  y1 + (p.yMiterThisL - y1) * kTotal,
                                  StyleLeft, 0);
        }
        else
        {
            newTotalL = newSolidL;
        }
        newSolidR = w.solidFlag ?
                    addVertex(xSolid, ySolid, StyleRight) :
                    newSolidL;
        newTotalR = w.aaFlagR ?
                    addVertex(xTotal, yTotal, StyleRight, 0) :
                    newSolidR;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidL, newSolidR, newSolidL);
            addTriangle(SolidL, SolidR,  newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(TotalL, SolidL,  newSolidL);
            addTriangle(TotalL, newSolidL, newTotalL);
        }
        if(w.aaFlagR)
        {
            addTriangle(SolidR, newTotalR, newSolidR);
            addTriangle(SolidR, TotalR,  newTotalR);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidR = addVertex(v1.x + p.dx2SolidR, v1.y + p.dy2SolidR, StyleRight);
            TotalR = w.aaFlagR ?
                       addVertex(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR, StyleRight, 0) :
                       newSolidR;
        }
        if(w.totalWidthL - p.dbTotalL > Tolerance * 0.25f / 4)
        {
            if(w.solidFlag)
            {
                if(lineJoin == MiterJoin)
                {
                    x1 = v1.x - p.dx2SolidL;
                    y1 = v1.y - p.dy2SolidL;
                    newSolidL = addVertex(x1 + (p.xSolidMiterL - x1) * kSolid,
                                          y1 + (p.ySolidMiterL - y1) * kSolid,
                                          StyleLeft);
                }
                else
                {
                    newSolidL = addVertex(v1.x - p.dx2SolidL,
                                          v1.y - p.dy2SolidL,
                                          StyleLeft);
                }
            }
            if(w.aaFlagL)
            {
                x1 = v1.x - p.dx2TotalL;
                y1 = v1.y - p.dy2TotalL;
                newTotalL = addVertex(x1 + (p.xMiterThisL - x1) * kTotal,
                                      y1 + (p.yMiterThisL - y1) * kTotal,
                                      StyleLeft, 0);
            }
            else
            {
                newTotalL = newSolidL;
            }
            if(w.solidFlagL)
            {
                addTriangle(SolidR, newSolidL, SolidL);
            }
            if(w.aaFlagL)
            {
                addTriangle(SolidL, newSolidL, TotalL);
                addTriangle(TotalL, newSolidL, newTotalL);
            }
            SolidL = newSolidL;
            TotalL = newTotalL;
        }
    }
    else
    {
        xTotal = overlap ? v1.x - p.dx1TotalL : p.xMiterThisL;
        yTotal = overlap ? v1.y - p.dy1TotalL : p.yMiterThisL;
        xSolid = v1.x + (xTotal - v1.x) * w.solidCoeffL;
        ySolid = v1.y + (yTotal - v1.y) * w.solidCoeffL;
        if(lineJoin == MiterJoin)
        {
            d2 = p.dSolidMiterR - p.dbSolidR;
            if(d2 == 0) d2 = 1;
            kSolid = w.totalLimitR - p.dbSolidR - w.totalWidthR + w.solidWidthR;
            if(kSolid > d2) kSolid = d2;
            k2 = w.solidLimitR - p.dbSolidR;
            kSolid = (kSolid + k2) / (2 * d2);
            d2 = p.dMiterThisR - p.dbTotalR;
            if(d2 == 0) d2 = 1;
            kTotal = w.totalLimitR - p.dbTotalR;
            k2 = w.solidLimitR - p.dbTotalR + w.totalWidthR - w.solidWidthR;
            kTotal = (kTotal + k2) / (2 * d2);
            x1 = v1.x + p.dx1SolidR;
            y1 = v1.y + p.dy1SolidR;
            newSolidR = addVertex(x1 + (p.xSolidMiterR - x1) * kSolid,
                                  y1 + (p.ySolidMiterR - y1) * kSolid,
                                  StyleRight);
        }
        else
        {
            newSolidR = addVertex(v1.x + p.dx1SolidR,
                                  v1.y + p.dy1SolidR,
                                  StyleRight);
            d2 = (p.dMiterThisR - p.dbTotalR);
            if(d2 == 0) d2 = 1;
            kTotal = (p.dbSolidR + w.totalWidthR - w.solidWidthR - p.dbTotalR) / d2;
        }
        if(w.aaFlagR)
        {
            x1 = v1.x + p.dx1TotalR;
            y1 = v1.y + p.dy1TotalR;
            newTotalR = addVertex(x1 + (p.xMiterThisR - x1) * kTotal,
                                  y1 + (p.yMiterThisR - y1) * kTotal,
                                  StyleRight, 0);
        }
        else
        {
            newTotalR = newSolidR;
        }
        newSolidL = w.solidFlag ?
                    addVertex(xSolid, ySolid, StyleLeft) :
                    newSolidR;
        newTotalL = w.aaFlagL ?
                    addVertex(xTotal, yTotal, StyleLeft, 0) :
                    newSolidL;
        if(w.solidFlagL || w.solidFlagR)
        {
            addTriangle(SolidR, newSolidR, newSolidL);
            addTriangle(SolidR, newSolidL, SolidL);
        }
        if(w.aaFlagR)
        {
            addTriangle(TotalR, newSolidR, SolidR);
            addTriangle(TotalR, newTotalR, newSolidR);
        }
        if(w.aaFlagL)
        {
            addTriangle(SolidL, newSolidL, newTotalL);
            addTriangle(SolidL, newTotalL, TotalL);
        }
        SolidL = newSolidL;
        TotalL = newTotalL;
        SolidR = newSolidR;
        TotalR = newTotalR;
        if(overlap)
        {
            SolidL = addVertex(v1.x - p.dx2SolidL, v1.y - p.dy2SolidL, StyleLeft);
            TotalL = w.aaFlagL ?
                       addVertex(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL, StyleLeft, 0) :
                       newSolidL;
        }
        if(w.totalWidthR - p.dbTotalR > Tolerance * 0.25f / 4)
        {
            if(w.solidFlag)
            {
                if(lineJoin == MiterJoin)
                {
                    x1 = v1.x + p.dx2SolidR;
                    y1 = v1.y + p.dy2SolidR;
                    newSolidR = addVertex(x1 + (p.xSolidMiterR - x1) * kSolid,
                                          y1 + (p.ySolidMiterR - y1) * kSolid,
                                          StyleRight);
                }
                else
                {
                    newSolidR = addVertex(v1.x + p.dx2SolidR,
                                          v1.y + p.dy2SolidR,
                                          StyleRight);
                }
            }
            if(w.aaFlagR)
            {
                x1 = v1.x + p.dx2TotalR;
                y1 = v1.y + p.dy2TotalR;
                newTotalR = addVertex(x1 + (p.xMiterThisR - x1) * kTotal,
                                      y1 + (p.yMiterThisR - y1) * kTotal,
                                      StyleRight, 0);
            }
            else
            {
                newTotalR = newSolidR;
            }
            if(w.solidFlagR)
            {
                addTriangle(SolidL, SolidR, newSolidR);
            }
            if(w.aaFlagR)
            {
                addTriangle(SolidR, TotalR,  newSolidR);
                addTriangle(TotalR, newTotalR, newSolidR);
            }
            SolidR = newSolidR;
            TotalR = newTotalR;
        }
    }
}
// @f4-second-body 0x14238ce90
void StrokerAA::calcMiterJoin(const StrokeVertex& v1,
                              const WidthsType& w,
                              const JoinParamType& p,
                              LineJoinType lineJoin)
{
    CoordType xSolidL, ySolidL, xSolidR, ySolidR;
    CoordType xTotalL, yTotalL, xTotalR, yTotalR;
    unsigned  newSolidL, newTotalL, newSolidR, newTotalR;
    bool      overlap = p.overlapPrev | p.overlapThis;
    if(p.rightTurnThis)
    {
        xTotalL = p.xMiterThisL;
        yTotalL = p.yMiterThisL;
        xSolidL = v1.x + (xTotalL - v1.x) * w.solidCoeffL;
        ySolidL = v1.y + (yTotalL - v1.y) * w.solidCoeffL;
        if(p.dMiterThisL > w.totalLimitL)
        {
            switch(lineJoin)
            {
                case MiterJoin:
                case MiterBevelJoin: calcBevelJoin(v1, w, p, lineJoin); return;
                default: break;
            }
        }
        xTotalR = overlap ? v1.x + p.dx1TotalR : p.xMiterThisR;
        yTotalR = overlap ? v1.y + p.dy1TotalR : p.yMiterThisR;
        xSolidR = v1.x + (xTotalR - v1.x) * w.solidCoeffR;
        ySolidR = v1.y + (yTotalR - v1.y) * w.solidCoeffR;
    }
    else
    {
        xTotalR = p.xMiterThisR;
        yTotalR = p.yMiterThisR;
        xSolidR = v1.x + (xTotalR - v1.x) * w.solidCoeffR;
        ySolidR = v1.y + (yTotalR - v1.y) * w.solidCoeffR;
        if(p.dMiterThisR > w.totalLimitR)
        {
            switch(lineJoin)
            {
                case MiterJoin:
                case MiterBevelJoin: calcBevelJoin(v1, w, p, lineJoin); return;
                default: break;
            }
        }
        xTotalL = overlap ? v1.x - p.dx1TotalL : p.xMiterThisL;
        yTotalL = overlap ? v1.y - p.dy1TotalL : p.yMiterThisL;
        xSolidL = v1.x + (xTotalL - v1.x) * w.solidCoeffL;
        ySolidL = v1.y + (yTotalL - v1.y) * w.solidCoeffL;
    }
    newSolidL =               addVertex(xSolidL, ySolidL, StyleLeft);
    newTotalL = w.aaFlagL   ? addVertex(xTotalL, yTotalL, StyleLeft, 0) : newSolidL;
    newSolidR = w.solidFlag ? addVertex(xSolidR, ySolidR, StyleRight)   : newSolidL;
    newTotalR = w.aaFlagR   ? addVertex(xTotalR, yTotalR, StyleRight, 0): newSolidR;
    if(w.solidFlagL || w.solidFlagR)
    {
        addTriangle(SolidL, newSolidR, newSolidL);
        addTriangle(SolidL, SolidR,  newSolidR);
    }
    if(w.aaFlagL)
    {
        addTriangle(TotalL, SolidL,  newSolidL);
        addTriangle(TotalL, newSolidL, newTotalL);
    }
    if(w.aaFlagR)
    {
        addTriangle(SolidR, newTotalR, newSolidR);
        addTriangle(SolidR, TotalR,  newTotalR);
    }
    SolidL = newSolidL;
    TotalL = newTotalL;
    SolidR = newSolidR;
    TotalR = newTotalR;
    if(overlap)
    {
        if(p.rightTurnThis)
        {
            SolidR = addVertex(v1.x + p.dx2SolidR, v1.y + p.dy2SolidR, StyleRight);
            TotalR = w.aaFlagR ?
                       addVertex(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR, StyleRight, 0) :
                       newSolidR;
        }
        else
        {
            SolidL = addVertex(v1.x - p.dx2SolidL, v1.y - p.dy2SolidL, StyleLeft);
            TotalL = w.aaFlagL ?
                       addVertex(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL, StyleLeft, 0) :
                       newSolidL;
        }
    }
}
// @f4-second-body 0x14238a9a0
bool StrokerAA::MitersIntersect(CoordType ax, CoordType ay,
                                CoordType bx, CoordType by,
                                CoordType cx, CoordType cy,
                                CoordType dx, CoordType dy,
                                CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType nb  = (bx-ax) * (ay-cy) - (by-ay) * (ax-cx);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
    {
        return true;
    }
    CoordType ua = na / den;
    CoordType ub = nb / den;
    return ua >= 0 && ua <= 1 && ub >= 0 && ub <= 1;
}
// @f4-second-body 0x14238c570
void StrokerAA::calcJoinParam(const StrokeVertex& v1,
                              const StrokeVertex& v2,
                              const StrokeVertex& v3,
                              const WidthsType& w,
                              JoinParamType& p)
{
    p.dx1SolidL = p.dx2SolidL;
    p.dy1SolidL = p.dy2SolidL;
    p.dx1SolidR = p.dx2SolidR;
    p.dy1SolidR = p.dy2SolidR;
    p.dx1TotalL = p.dx2TotalL;
    p.dy1TotalL = p.dy2TotalL;
    p.dx1TotalR = p.dx2TotalR;
    p.dy1TotalR = p.dy2TotalR;
    p.dx2SolidL = p.dx3SolidL;
    p.dy2SolidL = p.dy3SolidL;
    p.dx2SolidR = p.dx3SolidR;
    p.dy2SolidR = p.dy3SolidR;
    p.dx2TotalL = p.dx3TotalL;
    p.dy2TotalL = p.dy3TotalL;
    p.dx2TotalR = p.dx3TotalR;
    p.dy2TotalR = p.dy3TotalR;
    CoordType dx = (v3.y - v2.y) / v2.dist;
    CoordType dy = (v2.x - v3.x) / v2.dist;
    p.dx3SolidL = dx * w.solidWidthL;
    p.dy3SolidL = dy * w.solidWidthL;
    p.dx3SolidR = dx * w.solidWidthR;
    p.dy3SolidR = dy * w.solidWidthR;
    p.dx3TotalL = dx * w.totalWidthL;
    p.dy3TotalL = dy * w.totalWidthL;
    p.dx3TotalR = dx * w.totalWidthR;
    p.dy3TotalR = dy * w.totalWidthR;
    p.xMiterPrevL = p.xMiterThisL;
    p.yMiterPrevL = p.yMiterThisL;
    p.xMiterPrevR = p.xMiterThisR;
    p.yMiterPrevR = p.yMiterThisR;
    p.dMiterPrevL = p.dMiterThisL;
    p.dMiterPrevR = p.dMiterThisR;
    p.xMiterThisL = p.xMiterNextL;
    p.yMiterThisL = p.yMiterNextL;
    p.xMiterThisR = p.xMiterNextR;
    p.yMiterThisR = p.yMiterNextR;
    p.dMiterThisL = p.dMiterNextL;
    p.dMiterThisR = p.dMiterNextR;
    p.badMiterPrevL = p.badMiterThisL;
    p.badMiterPrevR = p.badMiterThisR;
    p.badMiterThisL = p.badMiterNextL;
    p.badMiterThisR = p.badMiterNextR;
    CoordType epsilon = (v2.dist + v3.dist) * IntersectionEpsilon;
    bool intersectionFailed = true;
    if(w.rightSideCalc)
    {
        dx = (p.dx1TotalR + p.dx2TotalR) / 2;
        dy = (p.dy1TotalR + p.dy2TotalR) / 2;
        p.dbTotalR = sqrtf(dx * dx + dy * dy);
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;
        p.dbTotalL = p.dbTotalR * w.widthCoeff;
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;
        if(Math2D::Intersection(v1.x + p.dx2TotalR, v1.y + p.dy2TotalR,
                                v2.x + p.dx2TotalR, v2.y + p.dy2TotalR,
                                v2.x + p.dx3TotalR, v2.y + p.dy3TotalR,
                                v3.x + p.dx3TotalR, v3.y + p.dy3TotalR,
                                &p.xMiterNextR, &p.yMiterNextR, epsilon))
        {
            p.dMiterNextR = Math2D::Distance(v2.x, v2.y,
                                             p.xMiterNextR,
                                             p.yMiterNextR);
            p.dMiterNextL = p.dMiterNextR * w.widthCoeff;
            p.xMiterNextL = v2.x - (p.xMiterNextR - v2.x) * w.widthCoeff;
            p.yMiterNextL = v2.y - (p.yMiterNextR - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }
    else
    {
        dx = (p.dx1TotalL + p.dx2TotalL) / 2;
        dy = (p.dy1TotalL + p.dy2TotalL) / 2;
        p.dbTotalL = sqrtf(dx * dx + dy * dy);
        p.dbSolidL = p.dbTotalL * w.solidCoeffL;
        p.dbTotalR = p.dbTotalL * w.widthCoeff;
        p.dbSolidR = p.dbTotalR * w.solidCoeffR;
        if(Math2D::Intersection(v1.x - p.dx2TotalL, v1.y - p.dy2TotalL,
                                v2.x - p.dx2TotalL, v2.y - p.dy2TotalL,
                                v2.x - p.dx3TotalL, v2.y - p.dy3TotalL,
                                v3.x - p.dx3TotalL, v3.y - p.dy3TotalL,
                                &p.xMiterNextL, &p.yMiterNextL, epsilon))
        {
            p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
            p.dMiterNextR = p.dMiterNextL * w.widthCoeff;
            p.xMiterNextR = v2.x - (p.xMiterNextL - v2.x) * w.widthCoeff;
            p.yMiterNextR = v2.y - (p.yMiterNextL - v2.y) * w.widthCoeff;
            intersectionFailed = p.badMiterNextL = p.badMiterNextR = false;
        }
    }
    p.rightTurnPrev = p.rightTurnThis;
    p.rightTurnThis = p.rightTurnNext;
    p.rightTurnNext = Math2D::CrossProduct(v1, v2, v3) > 0;
    if(intersectionFailed)
    {
        dx = w.rightSideCalc ? v2.x + p.dx2TotalR : v2.x - p.dx2TotalL;
        dy = w.rightSideCalc ? v2.y + p.dy2TotalR : v2.y - p.dy2TotalL;
        if((Math2D::CrossProduct(v1.x, v1.y, v2.x, v2.y, dx, dy) < 0) ==
           (Math2D::CrossProduct(v2.x, v2.y, v3.x, v3.y, dx, dy) < 0))
        {
            p.xMiterNextL = v2.x - p.dx2TotalL;
            p.yMiterNextL = v2.y - p.dy2TotalL;
            p.dMiterNextL = w.totalLimitL;
            p.xMiterNextR = v2.x + p.dx2TotalR;
            p.yMiterNextR = v2.y + p.dy2TotalR;
            p.dMiterNextR = w.totalLimitR;
            p.badMiterNextL = p.badMiterNextR = false;
        }
        else
        {
            dx = v2.x - (v1.x + v3.x) / 2;
            dy = v2.y - (v1.y + v3.y) / 2;
            if(p.rightTurnNext)
            {
                p.xMiterNextR = v2.x + p.dx2TotalR;
                p.yMiterNextR = v2.y + p.dy2TotalR;
                p.dMiterNextR = w.totalLimitR;
                p.badMiterNextR = true;
                p.xMiterNextL = v2.x + dx * 1024;
                p.yMiterNextL = v2.y + dy * 1024;
                p.dMiterNextL = Math2D::Distance(v2.x, v2.y, p.xMiterNextL, p.yMiterNextL);
                p.badMiterNextL = false;
            }
            else
            {
                p.xMiterNextL = v2.x - p.dx2TotalL;
                p.yMiterNextL = v2.y - p.dy2TotalL;
                p.dMiterNextL = w.totalLimitL;
                p.badMiterNextL = true;
                p.xMiterNextR = v2.x + dx * 1024;
                p.yMiterNextR = v2.y + dy * 1024;
                p.dMiterNextR = Math2D::Distance(v2.x, v2.y, p.xMiterNextR, p.yMiterNextR);
                p.badMiterNextR = false;
            }
        }
    }
    p.overlapPrev = p.overlapThis;
    p.overlapThis = p.rightTurnThis ? p.badMiterThisR : p.badMiterThisL;
    if(!p.overlapThis)
    {
        p.overlapThis = MitersIntersect(p.xMiterThisL, p.yMiterThisL,
                                        p.xMiterThisR, p.yMiterThisR,
                                        p.xMiterNextL, p.yMiterNextL,
                                        p.xMiterNextR, p.yMiterNextR,
                                        epsilon);
    }
    p.xSolidMiterL = v1.x + (p.xMiterThisL - v1.x) * w.solidCoeffL;
    p.ySolidMiterL = v1.y + (p.yMiterThisL - v1.y) * w.solidCoeffL;
    p.xSolidMiterR = v1.x + (p.xMiterThisR - v1.x) * w.solidCoeffR;
    p.ySolidMiterR = v1.y + (p.yMiterThisR - v1.y) * w.solidCoeffR;
    p.dSolidMiterL = p.dMiterThisL * w.solidCoeffL;
    p.dSolidMiterR = p.dMiterThisR * w.solidCoeffR;
}
void StrokerAA::calcInitialJoinParam(const StrokeVertex& v1,
                                     const StrokeVertex& v2,
                                     const WidthsType& w,
                                     JoinParamType& p)
{
    CoordType dx = (v2.y - v1.y) / v1.dist;
    CoordType dy = (v1.x - v2.x) / v1.dist;
    p.dx3SolidL = dx * w.solidWidthL;
    p.dy3SolidL = dy * w.solidWidthL;
    p.dx3SolidR = dx * w.solidWidthR;
    p.dy3SolidR = dy * w.solidWidthR;
    p.dx3TotalL = dx * w.totalWidthL;
    p.dy3TotalL = dy * w.totalWidthL;
    p.dx3TotalR = dx * w.totalWidthR;
    p.dy3TotalR = dy * w.totalWidthR;
    p.xMiterNextL = v1.x - p.dx3TotalL;
    p.yMiterNextL = v1.y - p.dy3TotalL;
    p.xMiterNextR = v1.x + p.dx3TotalR;
    p.yMiterNextR = v1.y + p.dy3TotalR;
    p.dMiterNextL = w.totalWidthL;
    p.dMiterNextR = w.totalWidthR;
    p.badMiterNextL =
    p.badMiterNextR =
    p.rightTurnNext =
    p.overlapThis   = false;
}
void StrokerAA::calcJoin(const StrokeVertex& v1,
                         const StrokeVertex& v2,
                         const StrokeVertex& v3,
                         const WidthsType& w,
                         JoinParamType& p)
{
    calcJoinParam(v1, v2, v3, w, p);
    switch(LineJoin)
    {
    case MiterJoin:
    case MiterBevelJoin:
        calcMiterJoin(v1, w, p, LineJoin);
        break;
    case RoundJoin:
        calcRoundJoin(v1, w, p);
        break;
    case BevelJoin:
        calcBevelJoin(v1, w, p, BevelJoin);
        break;
    }
}
void StrokerAA::FinalizePath(unsigned, unsigned, bool, bool)
{
    if (!Closed)
    {
        Closed = Path.ClosePath();
    }
    SolidL = unsigned(MarkerSolidL);
    SolidR = unsigned(MarkerSolidR);
    TotalL = unsigned(MarkerTotalL);
    TotalR = unsigned(MarkerTotalR);
    WidthsType widths;
    calcWidths(widths);
    JoinParamType joinParam;
    UPInt i;
    if(Closed)
    {
        if(Path.GetVertexCount() > 2)
        {
            calcJoinParam(Path.GetVertex(Path.GetVertexCount() - 2),
                          Path.GetVertex(Path.GetVertexCount() - 1),
                          Path.GetVertex(0),
                          widths, joinParam);
            calcJoinParam(Path.GetVertex(Path.GetVertexCount() - 1),
                          Path.GetVertex(0),
                          Path.GetVertex(1),
                          widths, joinParam);
            UPInt startTri = Triangles.GetSize();
            for(i = 0; i < Path.GetVertexCount(); i++)
            {
                calcJoin(Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexForw(i),
                         widths, joinParam);
            }
            for(i = 0; i < 6 && startTri + i < Triangles.GetSize(); i++)
            {
                TriangleType& tri = Triangles[startTri + i];
                if(tri.v1 == MarkerSolidL) tri.v1 = SolidL;
                if(tri.v1 == MarkerSolidR) tri.v1 = SolidR;
                if(tri.v1 == MarkerTotalL) tri.v1 = TotalL;
                if(tri.v1 == MarkerTotalR) tri.v1 = TotalR;
                if(tri.v2 == MarkerSolidL) tri.v2 = SolidL;
                if(tri.v2 == MarkerSolidR) tri.v2 = SolidR;
                if(tri.v2 == MarkerTotalL) tri.v2 = TotalL;
                if(tri.v2 == MarkerTotalR) tri.v2 = TotalR;
                if(tri.v3 == MarkerSolidL) tri.v3 = SolidL;
                if(tri.v3 == MarkerSolidR) tri.v3 = SolidR;
                if(tri.v3 == MarkerTotalL) tri.v3 = TotalL;
                if(tri.v3 == MarkerTotalR) tri.v3 = TotalR;
            }
        }
    }
    else
    {
        if(Path.GetVertexCount() > 1)
        {
            CoordType avrInc  = (WidthLeft + WidthRight) / 2;
            if(StartLineCap == SquareCap)
            {
                StrokeVertex& v0 = Path.GetVertex(0);
                StrokeVertex& v1 = Path.GetVertex(1);
                v0.x -= (v1.x - v0.x) * avrInc / v0.dist;
                v0.y -= (v1.y - v0.y) * avrInc / v0.dist;
                v0.dist += avrInc;
            }
            if(EndLineCap == SquareCap)
            {
                StrokeVertex& v0 = Path.GetVertex(Path.GetVertexCount() - 2);
                StrokeVertex& v1 = Path.GetVertex(Path.GetVertexCount() - 1);
                v1.x += (v1.x - v0.x) * avrInc / v0.dist;
                v1.y += (v1.y - v0.y) * avrInc / v0.dist;
                v0.dist += avrInc;
            }
            calcCap(Path.GetVertex(0),
                    Path.GetVertex(1),
                    Path.GetVertex(0).dist,
                    widths,
                    false);
            if(Path.GetVertexCount() > 2)
            {
                calcInitialJoinParam(Path.GetVertex(0),
                                     Path.GetVertex(1),
                                     widths, joinParam);
                calcJoinParam(Path.GetVertex(0),
                              Path.GetVertex(1),
                              Path.GetVertex(2),
                              widths, joinParam);
                UPInt end = Path.GetVertexCount() - 2;
                for(i = 1; i < end; i++)
                {
                    calcJoin(Path.GetVertex(i),
                             Path.GetVertex(i+1),
                             Path.GetVertex(i+2),
                             widths, joinParam);
                }
                const StrokeVertex& v0 = Path.GetVertex(end);
                const StrokeVertex& v1 = Path.GetVertex(end + 1);
                      StrokeVertex  vLast;
                vLast.x    = 2*v1.x - v0.x;
                vLast.y    = 2*v1.y - v0.y;
                vLast.dist = v0.dist;
                calcJoin(Path.GetVertex(i),
                         Path.GetVertex(i+1),
                         vLast,
                         widths, joinParam);
            }
            calcButtJoin(Path.GetVertex(Path.GetVertexCount() - 2),
                         Path.GetVertex(Path.GetVertexCount() - 1),
                         Path.GetVertex(Path.GetVertexCount() - 2).dist,
                         widths);
            calcCap(Path.GetVertex(Path.GetVertexCount() - 1),
                    Path.GetVertex(Path.GetVertexCount() - 2),
                    Path.GetVertex(Path.GetVertexCount() - 2).dist,
                    widths,
                    true);
        }
    }
    Path.Clear();
    Closed = false;
}
}}
}   // namespace f4m_142389b90
