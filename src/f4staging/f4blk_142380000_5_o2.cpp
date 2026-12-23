// src/f4staging/f4blk_142380000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423855f0
namespace f4m_1423855f0 {
// A sorted-range container whose data lives at +0x10 and whose element count
// is stored at +0x8; the comparator walks elements of 0x10 bytes each.
struct SortedRange {
    void* unk00;
    uint64_t count;
    void* unk10;
};

typedef bool (*RangeComparator)(const void* item, void* context);

size_t FUN_142385610(SortedRange* range, size_t first, size_t last,
                     void* context, RangeComparator compare);

// Searches the whole filled range of the container with the supplied comparator.
size_t FUN_1423855f0(SortedRange* range, void* context, RangeComparator compare) {
    return FUN_142385610(range, 0, range->count, context, compare);
}
}   // namespace f4m_1423855f0

// @f4 0x142385610
namespace f4m_142385610 {
// A sorted array of 16-byte entries.
struct SortedEntry
{
    void* key;
    void* value;
};

struct SortedEntryArray
{
    void* unk00;
    void* unk08;
    SortedEntry* entries;

    __int64 FUN_142385610(__int64 first, __int64 last, const void* target, bool (*less)(const SortedEntry*, const void*));
};

// Binary search for the first index in [first, last) whose entry is not less than target.
__int64 SortedEntryArray::FUN_142385610(__int64 first, __int64 last, const void* target, bool (*less)(const SortedEntry*, const void*))
{
    __int64 count = last - first;
    while (0 < count)
    {
        __int64 half = count >> 1;
        __int64 mid = first + half;
        if (less(&entries[mid], target))
        {
            first = mid + 1;
            count -= half + 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_142385610

// @f4 0x142385a90
namespace f4m_142385a90 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142385a90
extern "C" float sqrtf(float x);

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
typedef float CoordType;
namespace Math2D
{
template<class V1, class V2>
inline CoordType Distance(const V1& v1, const V2& v2)
{
    CoordType dx = v2.x - v1.x;
    CoordType dy = v2.y - v1.y;
    return sqrtf(dx*dx + dy*dy);
}
}}}
namespace Scaleform { namespace Render {
class TessBase
{
};
}}
namespace Scaleform { namespace Render {
class StrokeSorter : public TessBase
{
public:
    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        bool      snapY;
    };
};
class DashGenerator
{
    enum DashStatus
    {
        Status_Ready,
        Status_Polyline,
        Status_Stop
    };
public:
    DashGenerator(const float* dashArray, unsigned dashCount, float dashStart,
                  StrokeSorter::VertexType* ver, unsigned verCount, bool closed);
private:
    const float* pDashArray;
    unsigned     DashCount;
    float        DashStart;
    unsigned     CurrDash;
    float        CurrRest;
    float        CurrDashStart;
    StrokeSorter::VertexType* Vertices;
    unsigned     VerCount;
    const StrokeSorter::VertexType* Ver1;
    const StrokeSorter::VertexType* Ver2;
    bool         Closed;
    DashStatus   Status;
    unsigned     SrcVertex;
};
}}
namespace Scaleform { namespace Render {
DashGenerator::DashGenerator(const float* dashArray, unsigned dashCount, float dashStart,
                             StrokeSorter::VertexType* ver, unsigned verCount, bool closed) :
    pDashArray(dashArray),
    DashCount(dashCount),
    DashStart(dashStart),
    CurrDash(0),
    CurrRest(0),
    CurrDashStart(0),
    Vertices(ver),
    VerCount(verCount),
    Ver1(0),
    Ver2(0),
    Closed(closed),
    Status(Status_Ready),
    SrcVertex(0)
{
    if (DashStart > 0)
    {
        float ds = DashStart;
        CurrDash = 0;
        CurrDashStart = 0.0;
        while(ds > 0)
        {
            if(ds > pDashArray[CurrDash])
            {
                ds -= pDashArray[CurrDash];
                ++CurrDash;
                CurrDashStart = 0;
                if(CurrDash >= DashCount)
                    CurrDash = 0;
            }
            else
            {
                CurrDashStart = ds;
                ds = 0.0;
            }
        }
    }
    unsigned i1 = 0;
    unsigned i2 = 0;
    float dist;
    for (i1 = 1; i1 < VerCount; ++i1)
    {
        dist = Math2D::Distance(Vertices[i1-1], Vertices[i1]);
        if (dist > 1e-10f)
        {
            if (i2 < i1-1)
                Vertices[i2] = Vertices[i1-1];
            Vertices[i2++].Dist = dist;
        }
    }
    Vertices[i2].Dist = 1e10f;
    VerCount = i2 + 1;
    if (Closed && VerCount > 2)
    {
        dist = Math2D::Distance(Vertices[0], Vertices[VerCount-1]);
        if (dist > 1e-10f)
        {
            Vertices[VerCount-1].Dist = dist;
        }
        else
        {
            VerCount--;
            Vertices[VerCount-1].Dist = Math2D::Distance(Vertices[0], Vertices[VerCount-1]);
        }
    }
}
}}
}   // namespace f4m_142385a90

// @f4 0x142385ca0
namespace f4m_142385ca0 {
// src: PC_PDB_2019 0x142385ca0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { namespace Render { class LinearHeap; } }

extern char DAT_142f005f0[];

class Scaleform_Render_TessBase
{
public:
    Scaleform_Render_TessBase(void* aunk00) : unk00(aunk00) {}

    void* unk00;   // 00
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

struct Scaleform_Render_ArrayUnsafe_Scaleform_Render_St_3944
{
    Scaleform_Render_ArrayUnsafe_Scaleform_Render_St_3944(void* aunk00) : unk00(aunk00), unk08(0), unk10(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793_78
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793_78(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

struct Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602_A0
{
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602_A0(void* aunk00) : unk00(aunk00), unk08(0), unk10(0), unk18(0), unk20(0) {}

    void* unk00;   // 00
    uint64_t unk08;   // 08
    uint64_t unk10;   // 10
    uint64_t unk18;   // 18
    uint64_t unk20;   // 20
};

namespace Scaleform {
namespace Render {
class StrokeSorter : public Scaleform_Render_TessBase
{
public:
    StrokeSorter(Scaleform::Render::LinearHeap*);

    void* pHeap;   // 08 Scaleform::Render::LinearHeap*
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793 SrcVertices;   // 10 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602 SrcPaths;   // 38 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>
    Scaleform_Render_ArrayUnsafe_Scaleform_Render_St_3944 SortedPaths;   // 60 Scaleform::Render::ArrayUnsafe<Scaleform::Render::StrokeSorter::SortedPathType>
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_1793_78 OutVertices;   // 78 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::VertexType,4,16>
    Scaleform_Render_ArrayPaged_Scaleform_Render_Str_2602_A0 OutPaths;   // A0 Scaleform::Render::ArrayPaged<Scaleform::Render::StrokeSorter::PathType,4,16>
    unsigned int LastVertex;   // C8
};
}
}


Scaleform::Render::StrokeSorter::StrokeSorter(Scaleform::Render::LinearHeap* heap)
    : Scaleform_Render_TessBase((void*)DAT_142f005f0), pHeap((void*)heap), SrcVertices((void*)heap), SrcPaths((void*)heap), SortedPaths((void*)heap), OutVertices((void*)heap), OutPaths((void*)heap), LastVertex(0)
{
}
}   // namespace f4m_142385ca0

// @f4 0x142385d40
namespace f4m_142385d40 {
// A small aggregate: two floats followed by a zeroed int.
struct FloatPair
{
    float x;
    float y;
    int   zero;
};

// FUN_142385d40: store two supplied floats and clear the trailing int,
// returning the same object pointer.
FloatPair* FUN_142385d40(FloatPair* self, float a, float b)
{
    self->x = a;
    self->y = b;
    self->zero = 0;
    return self;
}
}   // namespace f4m_142385d40

// @f4 0x142385d60
namespace f4m_142385d60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    int m40; // +0x40
    int m44; // +0x44
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned char m54; // +0x54
};

extern unsigned char DAT_142f00570[];

Object* FUN_142385d60(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = DAT_142f00570;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m18)[0] = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m54 = 0;
    apArg1->m38 = 0x3f800000;
    apArg1->m3c = 2;
    apArg1->m40 = 2;
    apArg1->m44 = 2;
    apArg1->m48 = 0x40400000;
    apArg1->m4c = 0x3f800000;
    apArg1->m50 = 0x3c23d70a;
    return apArg1;
}
}   // namespace f4m_142385d60

// @f4 0x142385dc0
namespace f4m_142385dc0 {
struct PathEntry;

struct PathSlot {
    PathEntry* entry;
};

struct PagedPathArray {
    size_t count;
    size_t capacity;
    size_t pageCount;
    size_t pageCapacity;
    PathSlot** pages;
};

PathSlot* FUN_142385dc0(const PagedPathArray* array, size_t index)
{
    const size_t page = index / 16;
    const size_t offset = index % 16;
    return &array->pages[page][offset];
}
}   // namespace f4m_142385dc0

// @f4 0x142385de0
namespace f4m_142385de0 {
// One 12-byte entry.  src: reasoned name
struct Entry {
    char unknown000[0xc];
};

// Entries stored in pages of 16, the page table at +0x20.  src: reasoned name
struct PagedArray {
    char unknown000[0x20];
    Entry** pages;

    Entry* FUN_142385de0(uint64_t index) const;
};

// The entry at the index.
Entry* PagedArray::FUN_142385de0(uint64_t index) const
{
    return &pages[index >> 4][index & 15];
}
}   // namespace f4m_142385de0

// @f4 0x142385e00
namespace f4m_142385e00 {
struct Entry12
{
	int iA;
	int iB;
	int iC;
};

Entry12* FUN_142385e00(char* apThis, unsigned __int64 auiIndex)
{
	return &(*reinterpret_cast<Entry12***>(apThis + 0x20))[auiIndex >> 4][auiIndex & 0xf];
}
}   // namespace f4m_142385e00

// @f4 0x142385e20
namespace f4m_142385e20 {
extern "C" uint64_t FUN_142385e20(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint64_t* array = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(rcx) + 0x20);

    uint64_t array_idx = rdx >> 4;
    uint32_t offset_bits = static_cast<uint32_t>(rdx & 0xF);
    uint64_t base_val = array[array_idx];

    return base_val + (static_cast<uint64_t>(offset_bits) << 4);
}
}   // namespace f4m_142385e20

// @f4 0x142385e40
namespace f4m_142385e40 {
struct Item_142385e40
{
    uint8_t unk00[0x10];
};

struct Object_142385e40
{
    Item_142385e40* FUN_142385e40(uint64_t index) const;

    uint8_t unk00[0x10];
    Item_142385e40* items; // 0x10
};

// The address of the item at the index.
Item_142385e40* Object_142385e40::FUN_142385e40(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_142385e40

// @f4 0x142385e50
namespace f4m_142385e50 {
struct Item_142385e50
{
    uint8_t unk00[0x10];
};

struct Object_142385e50
{
    Item_142385e50* FUN_142385e50(uint64_t index) const;

    uint8_t unk00[0x10];
    Item_142385e50* items; // 0x10
};

// The address of the item at the index.
Item_142385e50* Object_142385e50::FUN_142385e50(uint64_t index) const
{
    return &items[index];
}
}   // namespace f4m_142385e50

// @f4 0x142385e60
namespace f4m_142385e60 {
void FUN_140003110(void *object);

extern void *DAT_142eeade0;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_142385e60(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142eeade0;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_142385e60

// @f4 0x142385e90
namespace f4m_142385e90 {
extern void* DAT_142eeade0[];
void FreeDefaultAlignedAllocation(void* apMemory);

void** FUN_142385e90(void** apThis, unsigned int auiFlags)
{
	*apThis = DAT_142eeade0;
	if (auiFlags & 1)
		FreeDefaultAlignedAllocation(apThis);
	return apThis;
}
}   // namespace f4m_142385e90

// @f4 0x142385ec0
namespace f4m_142385ec0 {
struct Grad {
    void FUN_142386330(float x, float y, int mode);
    void FUN_142385ec0(float x0, float y0, float x1, float y1, float x2, float y2);
};
void Grad::FUN_142385ec0(float x0, float y0, float x1, float y1, float x2, float y2) {
    FUN_142386330(x0, y0, 3);
    FUN_142386330(x1, y1, 3);
    FUN_142386330(x2, y2, 3);
}
}   // namespace f4m_142385ec0

// @f4 0x142385f20
namespace f4m_142385f20 {
// src: PC_PDB_2019 0x142385f20
// Scaleform::Render::StrokeSorter::AddOffset,
// from Scaleform/Render/Render_Stroker.cpp.

namespace Scaleform {
namespace Render {

typedef float   CoordType;
typedef size_t  UPInt;
typedef unsigned char UByte;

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

template<class T>
class ArrayUnsafe
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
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

class StrokeSorter : public TessBase
{
public:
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

    struct VertexType
    {
        CoordType x, y;
        CoordType Dist;
        UByte     segType;
        bool      snapX;
        bool      snapY;
    };

    void AddOffset(CoordType offsetX, CoordType offsetY);

private:
    enum
    {
        NumVerMask  = 0x0FFFFFFF
    };

    LinearHeap*                     pHeap;
    ArrayPaged<VertexType, 4, 16>   SrcVertices;
    ArrayPaged<PathType,   4, 16>   SrcPaths;
    ArrayUnsafe<SortedPathType>     SortedPaths;
    ArrayPaged<VertexType, 4, 16>   OutVertices;
    ArrayPaged<PathType,   4, 16>   OutPaths;
    unsigned                        LastVertex;
};

void StrokeSorter::AddOffset(CoordType offsetX, CoordType offsetY)
{
    unsigned i, j;
    for(i = 0; i < OutPaths.GetSize(); ++i)
    {
        unsigned start  = OutPaths[i].start;
        unsigned numVer = OutPaths[i].numVer & NumVerMask;

        for (j = 0; j < numVer; ++j)
        {
            OutVertices[start+j].x += offsetX;
            OutVertices[start+j].y += offsetY;
        }
    }
}

}} // Scaleform::Render
}   // namespace f4m_142385f20
