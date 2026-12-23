// src/f4staging/f4blk_142380000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <math.h>

// @f4 0x142388190
namespace f4m_142388190 {
namespace Scaleform {
namespace Render {

class LinearHeap {
public:
    void* Alloc(size_t bytes);
};

template <class T, unsigned PageShift, unsigned InitialPageCount>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Pages[i >> PageShift][i & PageMask]; }

    void PushBack(const T& value)
    {
        const size_t page = Size >> PageShift;
        if (page >= NumPages)
            allocPage(page);
        Pages[page][Size & PageMask] = value;
        ++Size;
    }

private:
    enum { PageSize = 1 << PageShift, PageMask = PageSize - 1 };

    void allocPage(size_t page);

    friend class StrokeSorter;

    LinearHeap* Heap;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

template <class T>
class ArrayUnsafe {
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t i) { return Data[i]; }
    T* GetData() { return Data; }

    void Resize(size_t size)
    {
        if (size > Size) {
            T* data = static_cast<T*>(Heap->Alloc(size * sizeof(T)));
            memset(data, 0, size * sizeof(T));
            if (Data && Size)
                memcpy(data, Data, Size * sizeof(T));
            Data = data;
        }
        Size = size;
    }

private:
    LinearHeap* Heap;
    size_t Size;
    T* Data;
};

class StrokeSorter {
public:
    struct VertexType {
        float x;
        float y;
        unsigned segmentType;
        unsigned flags;
    };

    struct PathType {
        unsigned start;
        unsigned num;
    };

    struct SortedPathType {
        float x;
        float y;
        PathType* path;
    };

    virtual void AddVertex(float x, float y);
    virtual void FinalizePath(unsigned leftStyle, unsigned rightStyle, bool leftComplex, bool rightComplex);
    void Sort();

private:
    enum PathFlags {
        PathCountMask = 0x0fffffff,
        PathClosed = 0x20000000,
        PathVisited = 0x40000000
    };

    void appendPath(PathType* output, PathType* input);
    unsigned findNext(const PathType& path) const;

    LinearHeap* Heap;
    ArrayPaged<VertexType, 4, 16> SrcVertices;
    ArrayPaged<PathType, 4, 16> SrcPaths;
    ArrayUnsafe<SortedPathType> SortedPaths;
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
    unsigned LastVertex;
};

bool FUN_1423895b0(const StrokeSorter::SortedPathType& left, const StrokeSorter::SortedPathType& right);

} // namespace Render

namespace Alg {

template <class Array, class Less>
void QuickSortSliced(Array& array, size_t start, size_t end, Less less);

} // namespace Alg

namespace Render {

// src: shared symbol map
void StrokeSorter::Sort()
{
    const size_t numPaths = SrcPaths.GetSize();
    for (size_t i = 0; i < numPaths; ++i) {
        const PathType path = SrcPaths[i];
        SrcPaths.PushBack(path);
    }

    SortedPaths.Resize(numPaths);
    for (size_t pathIndex = 0; pathIndex != numPaths;) {
        const VertexType& first = SrcVertices[SrcPaths[pathIndex].start];
        SortedPathType& sorted = SortedPaths[pathIndex];
        sorted.x = first.x;
        sorted.y = first.y;
        sorted.path = &SrcPaths[pathIndex];
        if (++pathIndex >= numPaths)
            break;
    }
    Alg::QuickSortSliced(SortedPaths, 0, SortedPaths.GetSize(), FUN_1423895b0);

    for (size_t i = 0; i < SortedPaths.GetSize(); ++i) {
        if ((i + SortedPaths.GetData())->path->num & PathVisited)
            continue;

        unsigned next = static_cast<unsigned>(i);
        PathType path = {0, 0};
        unsigned start;
        unsigned countAndFlags;
        do {
            SortedPaths[next & PathCountMask].path->num |= PathVisited;
            appendPath(&path, SortedPaths[next & PathCountMask].path);

            start = path.start;
            countAndFlags = path.num;
            const VertexType& first = OutVertices[start];
            const VertexType& last = OutVertices[start + ((countAndFlags & PathCountMask) - 1)];
            if (first.x == last.x && first.y == last.y)
                break;
            next = findNext(path);
        } while (next != static_cast<unsigned>(-1));

        const VertexType& first = OutVertices[start];
        const VertexType& last = OutVertices[start + ((countAndFlags & PathCountMask) - 1)];
        if (first.x == last.x && first.y == last.y)
            path.num = countAndFlags | PathClosed;
        const size_t page = OutPaths.Size >> 4;
        if (page >= OutPaths.NumPages) {
            if (page >= OutPaths.MaxPages) {
                if (OutPaths.Pages) {
                    PathType** pages = static_cast<PathType**>(
                        OutPaths.Heap->Alloc(2 * OutPaths.MaxPages * sizeof(PathType*)));
                    memcpy(pages, OutPaths.Pages, OutPaths.NumPages * sizeof(PathType*));
                    OutPaths.Pages = pages;
                    OutPaths.MaxPages *= 2;
                } else {
                    OutPaths.MaxPages = 16;
                    OutPaths.Pages = static_cast<PathType**>(OutPaths.Heap->Alloc(16 * sizeof(PathType*)));
                }
            }
            OutPaths.Pages[page] = static_cast<PathType*>(OutPaths.Heap->Alloc(16 * sizeof(PathType)));
            ++OutPaths.NumPages;
        }
        OutPaths.Pages[page][OutPaths.Size & 15] = path;
        ++OutPaths.Size;
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142388190

// @f4 0x142388520
namespace f4m_142388520 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* FUN_142388520(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142388520

// @f4 0x142388540
namespace f4m_142388540 {
struct Arg1;

#pragma pack(push, 1)
struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned __int64 u14;
	unsigned int u1c;
};
#pragma pack(pop)



Arg1* FUN_142388540(void*, Arg1* apArg1)
{
	apArg1->u0 = 0x3f800000;
	apArg1->u14 = 0x3f800000;
	apArg1->u8 = 0;
	apArg1->u10 = 0;
	apArg1->u1c = 0;
	return apArg1;
}
}   // namespace f4m_142388540

// @f4 0x142388560
namespace f4m_142388560 {
struct Element
{
    uint8_t unknown000[0x4];
    uint8_t unknown004[0xc];
};

class Callback
{
public:
    virtual void unknown000();
    virtual void unknown008(Element* element, uint8_t* field);
};

class Container
{
public:
    void FUN_142388560(Callback* callback);

    uint8_t unknown000[0x80];
    uint64_t count;
    uint8_t unknown088[0x10];
    Element** pages;
};

void Container::FUN_142388560(Callback* callback)
{
    for (uint64_t index = 0; index < count; ++index)
    {
        Element* element = &pages[index >> 4][index & 0xf];
        callback->unknown008(element, element->unknown004);
    }
}
}   // namespace f4m_142388560

// @f4 0x1423885d0
namespace f4m_1423885d0 {
// Does nothing (an empty override or callback).
void FUN_1423885d0()
{
}
}   // namespace f4m_1423885d0

// @f4 0x1423885e0
namespace f4m_1423885e0 {
// Does nothing (an empty override or callback).
void FUN_1423885e0()
{
}
}   // namespace f4m_1423885e0

// @f4 0x1423885f0
namespace f4m_1423885f0 {
// Grows a pointer vector when the requested slot is out of range, then creates
// a fresh 128-byte element, stores it in that slot and returns it.
// The three sibling routines (0x142388690, 0x142388730) instantiate the same
// operation with larger element sizes (0xc0 and 0x100).

extern "C" void* FUN_14207ffe0(void* heap, uint64_t size);

struct AllocHeap {
    char unk00[8];
};

struct ElemVector {
    AllocHeap* heap;   // +0x00
    uint32_t   unk08;  // +0x08
    uint32_t   unk0C;  // +0x0C
    uint64_t   count;  // +0x10
    uint64_t   capacity; // +0x18
    void**     data;   // +0x20
};

void* FUN_1423885f0(ElemVector* self, uint64_t index)
{
    if (index >= self->capacity) {
        if (self->data) {
            void* grown = FUN_14207ffe0(self->heap, self->capacity * 16);
            memcpy(grown, self->data, self->count * 8);
            self->data = (void**)grown;
            self->capacity *= 2;
        } else {
            self->capacity = 16;
            self->data = (void**)FUN_14207ffe0(self->heap, 128);
        }
    }
    void* elem = FUN_14207ffe0(self->heap, 128);
    self->data[index] = elem;
    self->count++;
    return elem;
}
}   // namespace f4m_1423885f0

// @f4 0x142388690
namespace f4m_142388690 {
extern void* FUN_14207ffe0(void*, size_t);

// src: REASONED allocates or grows the arena-backed pointer table and installs the allocated block at the requested index.
void InsertArenaPointerTableBlockOfSizeC0_142388690(uintptr_t* fields, size_t index) {
    if (index >= fields[3]) {
        if (fields[4]) {
            void* table = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 16 * fields[3]);
            memcpy(table, reinterpret_cast<const void*>(fields[4]), 8 * fields[2]);
            fields[4] = reinterpret_cast<uintptr_t>(table);
            fields[3] *= 2;
        } else {
            fields[3] = 0x10;
            fields[4] = reinterpret_cast<uintptr_t>(FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0x80));
        }
    }
    void* entry = FUN_14207ffe0(reinterpret_cast<void*>(fields[0]), 0xc0);
    reinterpret_cast<void**>(fields[4])[index] = entry;
    ++fields[2];
}
}   // namespace f4m_142388690

// @f4 0x142388730
namespace f4m_142388730 {
extern "C" {
void* FUN_14207ffe0(void* allocator, uint64_t size);
}

struct Array {
    void* allocator;
    uint64_t unk08;
    uint64_t count;
    uint64_t capacity;
    void** data;
};

void FUN_142388730(Array* self, uint64_t index)
{
    if (index >= self->capacity) {
        if (self->data != nullptr) {
            void* newData = FUN_14207ffe0(self->allocator, self->capacity * 16);
            memcpy(newData, self->data, self->count * 8);
            self->data = (void**)newData;
            self->capacity += self->capacity;
        } else {
            self->capacity = 16;
            self->data = (void**)FUN_14207ffe0(self->allocator, 128);
        }
    }
    void* value = FUN_14207ffe0(self->allocator, 256);
    self->data[index] = value;
    ++self->count;
}
}   // namespace f4m_142388730

// @f4 0x1423887d0
namespace f4m_1423887d0 {
// src: PC_PDB_2019 0x1423887d0 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, template arguments, helpers)
namespace Scaleform
{
    namespace Render
    {
        class LinearHeap;

        // src: PDB 1.10.155 (members, PushBack, GetSize, operator[], allocPage, dataPtr)
        template <class T, unsigned Shift, unsigned Growth>
        class ArrayPaged
        {
        public:
            void PushBack(const T& value)
            {
                *dataPtr() = value;
                ++Size;
            }

            unsigned __int64 GetSize() const { return Size; }

            // the element's page is the index's high bits, its slot the low bits
            const T& operator[](unsigned __int64 index) const { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }
            T& operator[](unsigned __int64 index) { return Pages[index >> Shift][index & ((1 << Shift) - 1)]; }

        private:
            void allocPage(unsigned __int64 page);

            // the slot after the last element, with a new page when the last one is full
            T* dataPtr()
            {
                unsigned __int64 page = Size >> Shift;
                if (page >= NumPages)
                {
                    allocPage(page);
                }
                return Pages[page] + (Size & ((1 << Shift) - 1));
            }

            LinearHeap* pHeap;
            unsigned __int64 Size;
            unsigned __int64 NumPages;
            unsigned __int64 MaxPages;
            T** Pages;
        };

        // src: PDB 1.10.155 (slot 0, size)
        class TessBase
        {
        public:
            virtual ~TessBase();
        };

        // src: PDB 1.10.155 (base, members, VertexType, PathType, appendPath)
        class StrokeSorter : public TessBase
        {
        public:
            struct VertexType
            {
                float x;
                float y;
                float Dist;
                unsigned char segType;
                bool snapX;
                bool snapY;
            };

            struct PathType
            {
                unsigned int start;
                unsigned int numVer;
            };

        private:
            void appendPath(PathType* dst, PathType* src);

            LinearHeap* pHeap;
            ArrayPaged<VertexType, 4, 16> SrcVertices;
            uint8_t unknown038[0x40];
            ArrayPaged<VertexType, 4, 16> OutVertices;
        };

        // copies the source path's vertices to the end of the output, starting the destination path there when it
        // has none yet (its first vertex then comes from the source too)
        void StrokeSorter::appendPath(PathType* dst, PathType* src)
        {
            if (dst->numVer == 0)
            {
                dst->start = (unsigned int)OutVertices.GetSize();
                OutVertices.PushBack(SrcVertices[src->start]);
                ++dst->numVer;
            }
            unsigned int count = src->numVer & 0x0fffffff;   // the low 28 bits are the count
            for (unsigned int k = 1; k < count; ++k)
            {
                OutVertices.PushBack(SrcVertices[src->start + k]);
                ++dst->numVer;
            }
        }
    }
}
}   // namespace f4m_1423887d0

// @f4 0x142388900
namespace f4m_142388900 {
namespace Scaleform {
namespace Render {

class TessBase_142388900
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(float x, float y);
};

class Stroker_142388900 : public TessBase_142388900
{
public:
    char unk08[0x30];
    float Width;
    int LineJoin;
    int StartLineCap;
    int EndLineCap;
    float MiterLimit;
    float CurveTolerance;

private:
    void calcArc(TessBase_142388900* tess, float x, float y, float dx1, float dy1, float dx2, float dy2);
};

// src: PC_PDB_2019 0x142388900
void Stroker_142388900::calcArc(TessBase_142388900* tess, float x, float y, float dx1, float dy1, float dx2, float dy2)
{
    float a1 = atan2f(dy1, dx1);
    float a2 = atan2f(dy2, dx2);
    float da = acosf(Width / (Width + CurveTolerance * 0.25f)) * 2.0f;

    tess->unk20(x + dx1, y + dy1);
    if (a1 > a2)
        a2 += 6.2831855f;

    int n = int((a2 - a1) / da);
    da = (a2 - a1) / (n + 1);
    a1 += da;
    for (int i = 0; i < n; i++)
    {
        tess->unk20(x + cosf(a1) * Width, y + sinf(a1) * Width);
        a1 += da;
    }
    tess->unk20(x + dx2, y + dy2);
}

}
}
}   // namespace f4m_142388900

// @f4 0x142388ac0
namespace f4m_142388ac0 {
// src: PC_PDB_2019 0x142388ac0
// Scaleform::Render::Stroker::calcCap, from Scaleform/Render/Render_Stroker.cpp.

typedef size_t UPInt;

namespace Scaleform {
namespace Render {

typedef float CoordType;

class TessBase
{
public:
    virtual ~TessBase();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void AddVertex(CoordType x, CoordType y);
};

class StrokeVertex
{
public:
    CoordType x;
    CoordType y;
    CoordType dist;
};

class StrokePath
{
public:
    void*           pHeap;
    UPInt           Size;
    UPInt           NumPages;
    UPInt           MaxPages;
    StrokeVertex**  Pages;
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

namespace Math2D {
const CoordType Pi = (CoordType)3.14159265358979323846;
}

class Stroker : public TessBase
{
public:
    void calcCap(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                 CoordType len, StrokerTypes::LineCapType cap);

private:
    void*                           pHeap;
    StrokePath                      Path;
    CoordType                       Width;
    StrokerTypes::LineJoinType      LineJoin;
    StrokerTypes::LineCapType       StartLineCap;
    StrokerTypes::LineCapType       EndLineCap;
    CoordType                       MiterLimit;
    CoordType                       CurveTolerance;
    CoordType                       IntersectionEpsilon;
    bool                            Closed;
};

void Stroker::calcCap(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                      CoordType len, StrokerTypes::LineCapType cap)
{
    if (Width == 0)
    {
        tess->AddVertex(v0.x, v0.y);
        return;
    }

    CoordType dx1 = (v1.y - v0.y) / len;
    CoordType dy1 = (v0.x - v1.x) / len;
    CoordType dx2 = 0;
    CoordType dy2 = 0;

    dx1 *= Width;
    dy1 *= Width;

    if (cap != StrokerTypes::RoundCap)
    {
        if (cap == StrokerTypes::SquareCap)
        {
            dx2 = dy1;
            dy2 = dx1;
        }
        tess->AddVertex(v0.x - dx1 + dx2, v0.y - dy1 - dy2);
        tess->AddVertex(v0.x + dx1 + dx2, v0.y + dy1 - dy2);
    }
    else
    {
        CoordType a1 = atan2f(-dy1, -dx1);
        CoordType a2 = a1 + Math2D::Pi;
        CoordType da = acosf(Width / (Width + 0.25f * CurveTolerance)) * 2;
        int i;
        int n = int((a2 - a1) / da);
        da = (a2 - a1) / (n + 1);
        a1 += da;

        tess->AddVertex(v0.x - dx1, v0.y - dy1);
        for (i = 0; i < n; i++)
        {
            tess->AddVertex(v0.x + cosf(a1) * Width,
                            v0.y + sinf(a1) * Width);
            a1 += da;
        }
        tess->AddVertex(v0.x + dx1, v0.y + dy1);
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142388ac0

// @f4 0x142388d50
namespace f4m_142388d50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp, Stroker::calcJoin
// src: PC_PDB_2019 0x142388d50

namespace Scaleform { namespace Render {

typedef float CoordType;

class TessBase {
public:
    virtual ~TessBase();
    virtual void Clear();
    virtual CoordType GetLastX() const;
    virtual CoordType GetLastY() const;
    virtual void AddVertex(CoordType x, CoordType y);
};

struct StrokeVertex { float x, y, dist; };

struct StrokerTypes {
    enum LineJoinType { MiterJoin, MiterBevelJoin, RoundJoin, BevelJoin };
};

inline CoordType CrossProduct(const StrokeVertex& v1, const StrokeVertex& v2, const StrokeVertex& v)
{
    return (v.x - v2.x)*(v2.y - v1.y) - (v.y - v2.y)*(v2.x - v1.x);
}

inline bool Intersection(CoordType ax, CoordType ay, CoordType bx, CoordType by,
                         CoordType cx, CoordType cy, CoordType dx, CoordType dy,
                         CoordType* x, CoordType* y, CoordType epsilon)
{
    CoordType na  = (ay-cy) * (dx-cx) - (ax-cx) * (dy-cy);
    CoordType den = (bx-ax) * (dy-cy) - (by-ay) * (dx-cx);
    if(fabsf(den) < epsilon)
        return false;
    CoordType u = na / den;
    *x = ax + u * (bx-ax);
    *y = ay + u * (by-ay);
    return true;
}

class Stroker : public StrokerTypes, public TessBase
{
public:
    void calcJoin(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                  const StrokeVertex& v2, CoordType len1, CoordType len2);
    void FUN_142388900(TessBase* tess, CoordType x, CoordType y,
                       CoordType dx1, CoordType dy1, CoordType dx2, CoordType dy2);
    void FUN_142389160(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       const StrokeVertex& v2, CoordType dx1, CoordType dy1,
                       CoordType dx2, CoordType dy2, LineJoinType lineJoin,
                       CoordType miterLimit, CoordType epsilon, CoordType dbevel);
private:
    void* pHeap;
    char Path[40];
    CoordType Width;
    LineJoinType LineJoin;
    int StartLineCap;
    int EndLineCap;
    CoordType MiterLimit;
    CoordType CurveTolerance;
    CoordType IntersectionEpsilon;
    bool Closed;
};

void Stroker::calcJoin(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       const StrokeVertex& v2, CoordType len1, CoordType len2)
{
    if (Width == 0)
    {
        tess->AddVertex(v1.x, v1.y);
        return;
    }

    CoordType dx1, dy1, dx2, dy2;
    CoordType epsilon = (len1 + len2) * IntersectionEpsilon;

    dx1 = Width * (v1.y - v0.y) / len1;
    dy1 = Width * (v0.x - v1.x) / len1;
    dx2 = Width * (v2.y - v1.y) / len2;
    dy2 = Width * (v1.x - v2.x) / len2;

    if(CrossProduct(v0, v1, v2) > 0)
    {
        CoordType minLen = (len1 < len2) ? len1 : len2;
        FUN_142389160(tess, v0, v1, v2, dx1, dy1, dx2, dy2,
                      MiterBevelJoin, minLen / Width, epsilon, 0);
    }
    else
    {
        CoordType dx = (dx1 + dx2) / 2;
        CoordType dy = (dy1 + dy2) / 2;
        CoordType dbevel = sqrtf(dx * dx + dy * dy);
        LineJoinType lineJoin = LineJoin;
        if(lineJoin == RoundJoin || lineJoin == BevelJoin)
        {
            if((Width - dbevel) < CurveTolerance * (0.25f/2))
            {
                if(Intersection(v0.x + dx1, v0.y + dy1,
                                v1.x + dx1, v1.y + dy1,
                                v1.x + dx2, v1.y + dy2,
                                v2.x + dx2, v2.y + dy2,
                                &dx, &dy, epsilon))
                {
                    tess->AddVertex(dx, dy);
                }
                else
                {
                    tess->AddVertex(v1.x + dx1, v1.y + dy1);
                }
                return;
            }
        }

        switch(lineJoin)
        {
        case MiterJoin:
        case MiterBevelJoin:
            FUN_142389160(tess, v0, v1, v2, dx1, dy1, dx2, dy2,
                          lineJoin, MiterLimit, epsilon, dbevel);
            break;
        case RoundJoin:
            FUN_142388900(tess, v1.x, v1.y, dx1, dy1, dx2, dy2);
            break;
        default:
            tess->AddVertex(v1.x + dx1, v1.y + dy1);
            tess->AddVertex(v1.x + dx2, v1.y + dy2);
            break;
        }
    }
}

}}
}   // namespace f4m_142388d50
