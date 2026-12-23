// src/f4staging/f4blk_142380000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>

// @f4 0x142387240
namespace f4m_142387240 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Stroker.cpp, Stroker::GenerateStroke
// src: PC_PDB_2019 0x142387240

namespace Scaleform { namespace Render {

typedef size_t UPInt;
typedef float  CoordType;

struct StrokeVertex
{
    CoordType x, y, dist;
};

class TessBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void ClosePath();
    virtual void FinalizePath(unsigned a, unsigned b, bool c, bool d);
};

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e { PageShift = PageSh, PageSize = 1 << PageShift, PageMask = PageSize - 1 };
    void Clear() { Size = 0; }
    UPInt GetSize() const { return Size; }
    const T& operator [] (UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
    T& operator [] (UPInt i) { return Pages[i >> PageShift][i & PageMask]; }
private:
    void*       pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class StrokePath
{
public:
    typedef ArrayPaged<StrokeVertex, 4, 16> ContainerType;
    void        Clear() { Path.Clear(); }
    bool        FUN_1423868f0();
    UPInt GetVertexCount() const { return Path.GetSize(); }
    const StrokeVertex& GetVertexPrev(UPInt i) const
    {
        if(i == 0) i += Path.GetSize();
        return Path[i - 1];
    }
    const StrokeVertex& GetVertex(UPInt i) const { return Path[i]; }
    const StrokeVertex& GetVertexNext(UPInt i) const
    {
        if(++i >= Path.GetSize()) i -= Path.GetSize();
        return Path[i];
    }
private:
    ContainerType Path;
};

class Stroker
{
public:
    void FUN_142388d50(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       const StrokeVertex& v2, CoordType dx1, CoordType dy1);
    void FUN_142388ac0(TessBase* tess, const StrokeVertex& v0, const StrokeVertex& v1,
                       CoordType d, int cap);
    void FUN_142387240(TessBase* tess);

    void*       vtbl_pad;
    void*       pHeap;
    StrokePath  Path;
    float       Width;
    int         LineJoin;
    int         StartLineCap;
    int         EndLineCap;
    float       MiterLimit;
    float       CurveTolerance;
    float       IntersectionEpsilon;
    bool        Closed;
};

void Stroker::FUN_142387240(TessBase* tess)
{
    if (!Closed)
    {
        Closed = Path.FUN_1423868f0();
    }
    if(Path.GetVertexCount() > 1)
    {
        UPInt i;
        if(Closed)
        {
            for(i = 0; i < Path.GetVertexCount(); ++i)
            {
                FUN_142388d50(tess,
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexPrev(i).dist,
                         Path.GetVertex    (i).dist);
            }
            tess->ClosePath();
            tess->FinalizePath(0, 1, false, false);
            for(i = Path.GetVertexCount(); i > 0; --i)
            {
                FUN_142388d50(tess,
                         Path.GetVertexNext(i-1),
                         Path.GetVertex    (i-1),
                         Path.GetVertexPrev(i-1),
                         Path.GetVertex    (i-1).dist,
                         Path.GetVertexPrev(i-1).dist);
            }
            tess->ClosePath();
            tess->FinalizePath(0, 1, false, false);
        }
        else
        {
            FUN_142388ac0(tess,
                    Path.GetVertex(0),
                    Path.GetVertex(1),
                    Path.GetVertex(0).dist,
                    StartLineCap);

            for(i = 1; i+1 < Path.GetVertexCount(); i++)
            {
                FUN_142388d50(tess,
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i),
                         Path.GetVertexNext(i),
                         Path.GetVertexPrev(i).dist,
                         Path.GetVertex    (i).dist);
            }

            FUN_142388ac0(tess,
                    Path.GetVertex(Path.GetVertexCount()-1),
                    Path.GetVertex(Path.GetVertexCount()-2),
                    Path.GetVertex(Path.GetVertexCount()-2).dist,
                    EndLineCap);

            for(i = Path.GetVertexCount()-2; i > 0; --i)
            {
                FUN_142388d50(tess,
                         Path.GetVertexNext(i),
                         Path.GetVertex    (i),
                         Path.GetVertexPrev(i),
                         Path.GetVertex    (i).dist,
                         Path.GetVertexPrev(i).dist);
            }
            tess->ClosePath();
            tess->FinalizePath(0, 1, false, false);
        }
    }
    Path.Clear();
    Closed = false;
}

}}
}   // namespace f4m_142387240

// @f4 0x142387730
namespace f4m_142387730 {
struct FUN_142387730_Entry
{
    float    value;
    uint32_t unk04[3];
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_142387730_Deque
{
    float FUN_142387730() const;

    uint8_t          unk00[0x18];
    uint64_t         count; // 0x18
    uint8_t          unkPad[0x10];
    FUN_142387730_Entry**   map;   // 0x30
};

float FUN_142387730_Deque::FUN_142387730() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142387730

// @f4 0x142387760
namespace f4m_142387760 {
// One 12-byte item of a block; the value read here is its first float.  src: reasoned name
struct Item12
{
    float m_fValue;           // 0x00
    uint8_t m_uiUnk04[0x08];  // 0x04
};

// A block of 16 items.  src: reasoned name
struct ItemBlock
{
    Item12 m_kItems[16];
};

// A counted array of item blocks.  src: reasoned name
struct ItemGrid
{
    uint8_t m_uiUnk000[0x18];
    uint64_t m_uiCount;      // 0x18
    uint8_t m_uiUnk020[0x30 - 0x20];
    ItemBlock** m_ppBlocks;  // 0x30
};

// Returns the value of the last item in the grid.  src: reasoned name
float GetLastValue(ItemGrid* pGrid)
{
    uint64_t i = pGrid->m_uiCount - 1;
    return pGrid->m_ppBlocks[i >> 4]->m_kItems[i & 0xF].m_fValue;
}
}   // namespace f4m_142387760

// @f4 0x142387790
namespace f4m_142387790 {
struct FUN_142387790_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[1];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_142387790_Deque
{
    float FUN_142387790() const;

    uint8_t          unk00[0x8];
    uint64_t         count; // 0x8
    uint8_t          unkPad[0x10];
    FUN_142387790_Entry**  map;   // 0x20
};

float FUN_142387790_Deque::FUN_142387790() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_142387790

// @f4 0x1423877c0
namespace f4m_1423877c0 {
struct FUN_1423877c0_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[2];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_1423877c0_Deque
{
    float FUN_1423877c0() const;

    uint8_t          unk00[0x18];
    uint64_t         count; // 0x18
    uint8_t          unkPad[0x10];
    FUN_1423877c0_Entry**  map;   // 0x30
};

float FUN_1423877c0_Deque::FUN_1423877c0() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_1423877c0

// @f4 0x1423877f0
namespace f4m_1423877f0 {
struct FUN_1423877f0_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[1];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_1423877f0_Deque
{
    float FUN_1423877f0() const;

    uint8_t          unk00[0x18];
    uint64_t         count; // 0x18
    uint8_t          unkPad[0x10];
    FUN_1423877f0_Entry**  map;   // 0x30
};

float FUN_1423877f0_Deque::FUN_1423877f0() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_1423877f0

// @f4 0x142387820
namespace f4m_142387820 {
// Does nothing (an empty override or callback).
void FUN_142387820()
{
}
}   // namespace f4m_142387820

// @f4 0x142387830
namespace f4m_142387830 {
// Does nothing (an empty override or callback).
void FUN_142387830()
{
}
}   // namespace f4m_142387830

// @f4 0x142387840
namespace f4m_142387840 {
// Returns zero.
int FUN_142387840() { return 0; }
}   // namespace f4m_142387840

// @f4 0x142387850
namespace f4m_142387850 {
// Returns zero.
int FUN_142387850() { return 0; }
}   // namespace f4m_142387850

// @f4 0x142387860
namespace f4m_142387860 {
// Returns zero.
int FUN_142387860() { return 0; }
}   // namespace f4m_142387860

// @f4 0x142387870
namespace f4m_142387870 {
// Returns zero.
int FUN_142387870() { return 0; }
}   // namespace f4m_142387870

// @f4 0x142387880
namespace f4m_142387880 {
// Returns zero.
int FUN_142387880() { return 0; }
}   // namespace f4m_142387880

// @f4 0x142387890
namespace f4m_142387890 {
// Returns zero.
int FUN_142387890() { return 0; }
}   // namespace f4m_142387890

// @f4 0x1423878a0
namespace f4m_1423878a0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423878a0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423878a0

// @f4 0x1423878b0
namespace f4m_1423878b0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423878b0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423878b0

// @f4 0x1423878c0
namespace f4m_1423878c0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1423878c0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1423878c0

// @f4 0x1423878d0
namespace f4m_1423878d0 {
// Does nothing (an empty override or callback).
void FUN_1423878d0()
{
}
}   // namespace f4m_1423878d0

// @f4 0x1423878e0
namespace f4m_1423878e0 {
// Does nothing (an empty override or callback).
void FUN_1423878e0()
{
}
}   // namespace f4m_1423878e0

// @f4 0x1423878f0
namespace f4m_1423878f0 {
// src: PC_PDB_2019 0x1423878f0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, enum values)
namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (SegmentType)
        struct Math2D
        {
            enum SegmentType
            {
                Seg_MoveTo = 0,
                Seg_LineTo = 1,
                Seg_QuadTo = 2,
                Seg_CubicTo = 3,
                Seg_EndPath = 4
            };
        };

        // src: PDB 1.10.155 (VertexType and its members)
        class StrokeSorter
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
        };

        // src: PDB 1.10.155 (members, DashStatus, GetVertex)
        class DashGenerator
        {
        public:
            enum DashStatus
            {
                Status_Ready = 0,
                Status_Polyline = 1,
                Status_Stop = 2
            };

            unsigned int GetVertex(float* x, float* y);

            const float* pDashArray;
            unsigned int DashCount;
            float DashStart;
            unsigned int CurrDash;
            float CurrRest;
            float CurrDashStart;
            StrokeSorter::VertexType* Vertices;
            unsigned int VerCount;
            const StrokeSorter::VertexType* Ver1;
            const StrokeSorter::VertexType* Ver2;
            bool Closed;
            DashStatus Status;
            unsigned int SrcVertex;
        };

        unsigned int DashGenerator::GetVertex(float* x, float* y)
        {
            unsigned int command = Math2D::Seg_MoveTo;
            while (command != Math2D::Seg_EndPath)
            {
                switch (Status)
                {
                case Status_Ready:
                    // a dash pattern needs two entries and a path two points
                    if (DashCount < 2 || VerCount < 2)
                    {
                        command = Math2D::Seg_EndPath;
                        break;
                    }
                    Status = Status_Polyline;
                    SrcVertex = 1;
                    Ver1 = &Vertices[0];
                    Ver2 = &Vertices[1];
                    CurrRest = Ver1->Dist;
                    *x = Ver1->x;
                    *y = Ver1->y;
                    return Math2D::Seg_MoveTo;

                case Status_Polyline:
                    {
                        float left = pDashArray[CurrDash] - CurrDashStart;

                        // even dashes draw, odd ones are gaps
                        command = ((CurrDash & 1) != 0) ? Math2D::Seg_MoveTo : Math2D::Seg_LineTo;

                        if (CurrRest > left)
                        {
                            // the dash ends inside this edge: step to the next dash
                            CurrRest -= left;
                            ++CurrDash;
                            if (CurrDash >= DashCount)
                            {
                                CurrDash = 0;
                            }
                            CurrDashStart = 0;
                            *x = Ver2->x - (Ver2->x - Ver1->x) * CurrRest / Ver1->Dist;
                            *y = Ver2->y - (Ver2->y - Ver1->y) * CurrRest / Ver1->Dist;
                        }
                        else
                        {
                            // the edge ends inside this dash: step to the next edge
                            CurrDashStart += CurrRest;
                            *x = Ver2->x;
                            *y = Ver2->y;
                            ++SrcVertex;
                            Ver1 = Ver2;
                            CurrRest = Ver1->Dist;
                            if (Closed)
                            {
                                if (SrcVertex > VerCount)
                                {
                                    Status = Status_Stop;
                                }
                                else
                                {
                                    Ver2 = &Vertices[(SrcVertex >= VerCount) ? 0 : SrcVertex];
                                }
                            }
                            else
                            {
                                if (SrcVertex >= VerCount)
                                {
                                    Status = Status_Stop;
                                }
                                else
                                {
                                    Ver2 = &Vertices[SrcVertex];
                                }
                            }
                        }
                        return command;
                    }

                case Status_Stop:
                    command = Math2D::Seg_EndPath;
                    break;
                }
            }
            return Math2D::Seg_EndPath;
        }
    }
}
}   // namespace f4m_1423878f0

// @f4 0x142387ad0
namespace f4m_142387ad0 {
// Returns zero.
int FUN_142387ad0() { return 0; }
}   // namespace f4m_142387ad0

// @f4 0x142387ae0
namespace f4m_142387ae0 {
// Returns zero.
int FUN_142387ae0() { return 0; }
}   // namespace f4m_142387ae0

// @f4 0x142387af0
namespace f4m_142387af0 {
struct Block
{
    uint8_t unknown000[0xc];
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint8_t unknown010[0x10];
    Block** blocks;
};

Block* FUN_142387af0(Container* container, uint64_t index)
{
    uint64_t size = container->count;
    ++index;
    if (index >= size)
    {
        index -= size;
    }
    uint64_t blockIndex = index >> 4;
    uint64_t slot = index & 0xf;
    Block* block = container->blocks[blockIndex];
    return &block[slot];
}
}   // namespace f4m_142387af0

// @f4 0x142387b20
namespace f4m_142387b20 {
struct Entry
{
    uint8_t unknown000[0xC];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t defaultIndex;
    uint8_t unknown010[0x10];
    Entry** blocks;

    Entry* FUN_142387b20(uint64_t index);
};

Entry* Object::FUN_142387b20(uint64_t index)
{
    if (index == 0)
    {
        index = defaultIndex;
    }
    return blocks[(index - 1) >> 4] + ((index - 1) & 0xf);
}
}   // namespace f4m_142387b20

// @f4 0x142387b50
namespace f4m_142387b50 {
// Returns zero.
int FUN_142387b50() { return 0; }
}   // namespace f4m_142387b50

// @f4 0x142387b60
namespace f4m_142387b60 {
// Returns zero.
int FUN_142387b60() { return 0; }
}   // namespace f4m_142387b60

// @f4 0x142387b70
namespace f4m_142387b70 {
uint32_t FUN_142387b70(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + ((static_cast<uint64_t>(static_cast<uint32_t>(arg2)) >> 4) * 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + (static_cast<uint64_t>((static_cast<uint32_t>(arg2) & 15)) * 8) + 0x4);
    return ((value3 >> 0x1d) & 1);
}
}   // namespace f4m_142387b70

// @f4 0x142387ba0
namespace f4m_142387ba0 {
// Stack-like container: storage and element count.
struct ValueStack
{
    void* data;
    size_t count;  // 0x08

    void FUN_142387ba0();
};

// Drops the top element, if any.
void ValueStack::FUN_142387ba0()
{
    if (count)
        --count;
}
}   // namespace f4m_142387ba0

// @f4 0x142387bc0
namespace f4m_142387bc0 {
struct Counter
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

void FUN_142387bc0(Counter* object)
{
    if (object->unknown008 != 0)
        --object->unknown008;
}
}   // namespace f4m_142387bc0

// @f4 0x142387be0
namespace f4m_142387be0 {
// A segmented array of pointers: 16 items per block.
struct BlockList142387be0 {
    void* vftable;       // 00
    uint64_t count;      // 08
    uint64_t blockCount; // 10
    char pad18[8];
    void*** blocks;      // 20

    void FUN_142387be0(void* const& item);
};
// Make room for block `block`.
void FUN_1423885f0(BlockList142387be0* list, uint64_t block);

// Append `item`, adding a block when the last one is full.
void BlockList142387be0::FUN_142387be0(void* const& item)
{
    uint64_t block = count >> 4;
    if (block >= blockCount)
    {
        FUN_1423885f0(this, block);
    }
    blocks[block][count & 0xf] = item;
    ++count;
}
}   // namespace f4m_142387be0

// @f4 0x142387c40
namespace f4m_142387c40 {
struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
};

struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142388690(Container* container, uint64_t index);

void FUN_142387c40(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        FUN_142388690(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_142387c40

// @f4 0x142387cb0
namespace f4m_142387cb0 {
struct Element
{
    uint32_t fields[4];
};

struct Object
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint64_t capacity;
    uint8_t unknown018[0x8];
    Element** blocks;
};

void FUN_142388730(Object* object, uint64_t blockIndex);

void FUN_142387cb0(Object* object, const Element* value)
{
    uint64_t blockIndex = object->count >> 4;
    if (blockIndex >= object->capacity)
    {
        FUN_142388730(object, blockIndex);
    }
    uint32_t slot = (uint32_t)object->count & 0xf;
    Element* block = object->blocks[blockIndex];
    block[slot] = *value;
    ++object->count;
}
}   // namespace f4m_142387cb0

// @f4 0x142387d20
namespace f4m_142387d20 {
extern "C" void* FUN_14207ffe0(void* self, uint64_t size);
extern "C" void* FUN_142936d38(void* dst, int val, uint64_t size);
extern "C" void* FUN_142936d44(void* dst, const void* src, uint64_t size);

struct Cls_142387d20 {
    void* data;
    uint64_t capacity;
    void* unk10;
};

extern "C" void FUN_142387d20(Cls_142387d20* self, uint64_t count)
{
    if (count > self->capacity) {
        void* old = self->data;
        uint64_t bytes = count << 4;
        void* mem = FUN_14207ffe0(old, bytes);
        FUN_142936d38(mem, 0, bytes);
        void* src = self->unk10;
        if (src != nullptr) {
            uint64_t copyBytes = self->capacity;
            if (copyBytes != 0) {
                copyBytes <<= 4;
                FUN_142936d44(mem, src, copyBytes);
            }
        }
        self->unk10 = mem;
        self->capacity = count;
        return;
    }
    self->capacity = count;
}
}   // namespace f4m_142387d20

// @f4 0x142387db0
namespace f4m_142387db0 {
// src: REASONED copies the observed fields in order.
void CopyDword4To4CAndCTo50(uint32_t* dest, const uint32_t* src) {
    dest[19] = src[1];
    dest[20] = src[3];
}
}   // namespace f4m_142387db0

// @f4 0x142387dc0
namespace f4m_142387dc0 {
namespace Scaleform {
namespace Render {

template<class T, unsigned PageShift, unsigned PagePool>
class ArrayPaged {
public:
    size_t GetSize() const { return Size; }
    T& operator[](size_t index) { return Pages[index >> PageShift][index & ((size_t(1) << PageShift) - 1)]; }

private:
    void* pAllocator;
    size_t Size;
    size_t NumPages;
    size_t MaxPages;
    T** Pages;
};

class StrokeSorter {
public:
    void Snap(float offsetX, float offsetY);

private:
    struct VertexType {
        float x;
        float y;
        uint32_t attributes[2];
    };

    struct PathType {
        unsigned start;
        unsigned countAndFlags;
    };

    enum { PathVertexCountMask = 0x0FFFFFFF, PathClosed = 0x20000000 };

    unsigned char precedingMembers[0x78];
    ArrayPaged<VertexType, 4, 16> OutVertices;
    ArrayPaged<PathType, 4, 16> OutPaths;
};

// src: Shared symbol map, 0x142387dc0
void StrokeSorter::Snap(float offsetX, float offsetY)
{
    for (unsigned pathIndex = 0; pathIndex < OutPaths.GetSize(); ++pathIndex) {
        const PathType& path = OutPaths[pathIndex];
        const unsigned start = path.start;
        const unsigned count = path.countAndFlags & PathVertexCountMask;
        bool snapX = false;
        bool snapY = false;
        const VertexType* previous = &OutVertices[start];
        unsigned vertexIndex = 1;
        if (path.countAndFlags & PathClosed) {
            vertexIndex = 0;
            previous = &OutVertices[start + count - 1];
        }

        for (; vertexIndex < count; ++vertexIndex) {
            const VertexType* current = &OutVertices[start + vertexIndex];
            if (previous->x == current->x && previous->y != current->y)
                snapX = true;
            if (previous->y == current->y && previous->x != current->x)
                snapY = true;
            previous = current;
        }

        if (snapX && count) {
            unsigned index = start;
            for (size_t remaining = count; remaining; ++index, --remaining) {
                const float x = OutVertices[index].x;
                OutVertices[index].x = floorf(x < 0.0f ? x - 0.5f : x + 0.5f) + offsetX;
            }
        }
        if (snapY && count) {
            size_t remaining = count;
            for (unsigned index = start; remaining; ++index, --remaining) {
                const float y = OutVertices[index].y;
                OutVertices[index].y = floorf(y < 0.0f ? y - 0.5f : y + 0.5f) + offsetY;
            }
        }
    }
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142387dc0
