// src/f4staging/f4blk_142380000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstddef>
#include <cstdint>
#include <math.h>

// @f4 0x14238a580
namespace f4m_14238a580 {
struct FUN_14238a580_Entry
{
    float    value;
    uint32_t unk04[2];
};

// Reasoned: a deque of 16-entry blocks; the value of the last entry.
struct FUN_14238a580_Deque
{
    float FUN_14238a580() const;

    uint8_t          unk00[0x48];
    uint64_t         count; // 0x48
    uint8_t          unkPad[0x10];
    FUN_14238a580_Entry**   map;   // 0x60
};

float FUN_14238a580_Deque::FUN_14238a580() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_14238a580

// @f4 0x14238a5b0
namespace f4m_14238a5b0 {
struct FUN_14238a5b0_Entry
{
    float    first;
    float    value; // 0x04
    uint32_t unk08[1];
};

// Reasoned: a deque of 16-entry blocks; the value (+4) of the last entry.
struct FUN_14238a5b0_Deque
{
    float FUN_14238a5b0() const;

    uint8_t          unk00[0x48];
    uint64_t         count; // 0x48
    uint8_t          unkPad[0x10];
    FUN_14238a5b0_Entry**  map;   // 0x60
};

float FUN_14238a5b0_Deque::FUN_14238a5b0() const
{
    uint64_t i = count - 1;
    return map[i >> 4][i & 0xf].value;
}
}   // namespace f4m_14238a5b0

// @f4 0x14238a5e0
namespace f4m_14238a5e0 {
struct Arg2;
struct Object;

#pragma pack(push, 1)
struct Arg2
{
	unsigned int u0;
	unsigned __int64 u4;
	unsigned __int64 uc;
	unsigned int u14;
	unsigned int u18;
};
#pragma pack(pop)

struct Object
{
	char pad00[0x70];
	unsigned int u70;
};



void FUN_14238a5e0(Object* apThis, void*, Arg2* apArg2)
{
	apArg2->u4 = 1;
	apArg2->u0 = 0;
	apArg2->uc = 0;
	apArg2->u14 = 0;
	unsigned int v0 = apThis->u70;
	apArg2->u18 = v0;
}
}   // namespace f4m_14238a5e0

// @f4 0x14238a600
namespace f4m_14238a600 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

bool FUN_14238a600(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14238a600

// @f4 0x14238a610
namespace f4m_14238a610 {
struct Obj {
    char m_pad[0x98];
    int m_value;
};

int FUN_14238a610(Obj* self) { return self->m_value; }
}   // namespace f4m_14238a610

// @f4 0x14238a620
namespace f4m_14238a620 {
struct Record_14238a620
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int FUN_14238a620(const Record_14238a620* record)
{
    return record->unk70;
}
}   // namespace f4m_14238a620

// @f4 0x14238a630
namespace f4m_14238a630 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14238a630(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14238a630

// @f4 0x14238a640
namespace f4m_14238a640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14238a640(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14238a640

// @f4 0x14238a650
namespace f4m_14238a650 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::GetTrianglesI16
// src: PC_PDB_2019 0x14238a650
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

namespace Scaleform {
namespace Render {

class LinearHeap;

struct TriangleType { unsigned v1, v2, v3; };

template<class T, unsigned PageSh, unsigned PtrPoolInc> class ArrayPaged
{
public:
    enum PageScale_e
    {
        PageShift = PageSh,
        PageSize  = 1 << PageShift,
        PageMask  = PageSize - 1
    };
    typedef T ValueType;
    ArrayPaged(LinearHeap* heap) :
        pHeap(heap), Size(0), NumPages(0), MaxPages(0), Pages(0) {}
    UPInt GetSize() const { return Size; }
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

class StrokerAA
{
public:
    virtual ~StrokerAA() {}
    virtual void GetTrianglesI16(unsigned meshIdx, UInt16* idx, unsigned start, unsigned num) const;
private:
    char                                  pad0[136];
    ArrayPaged<TriangleType, 4, 16>       Triangles;
};

void StrokerAA::GetTrianglesI16(unsigned, UInt16* idx, unsigned start, unsigned num) const
{
    for(unsigned j = 0; j < num; ++j)
    {
        const TriangleType& t = Triangles[start+j];
        *idx++ = (UInt16)t.v1;
        *idx++ = (UInt16)t.v2;
        *idx++ = (UInt16)t.v3;
    }
}

}
}
}   // namespace f4m_14238a650

// @f4 0x14238a6d0
namespace f4m_14238a6d0 {
struct Record_14238a6d0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
};
int FUN_14238a6d0(const Record_14238a6d0* record)
{
    return record->unk70;
}
}   // namespace f4m_14238a6d0

// @f4 0x14238a6e0
namespace f4m_14238a6e0 {
struct Container
{
    uint8_t unknown000[0x8];
    uint64_t count;
    uint8_t unknown010[0x10];
    uint32_t** buckets;
};

uint32_t* FUN_14238a6e0(Container* object, uint64_t index)
{
    uint64_t count = object->count;
    index += 2;
    if (index >= count)
        index -= count;
    uint64_t bucket = index >> 4;
    return &object->buckets[bucket][(index & 0xf) * 3];
}
}   // namespace f4m_14238a6e0

// @f4 0x14238a710
namespace f4m_14238a710 {
namespace Scaleform {

typedef size_t UPInt;

namespace Render {

class LinearHeap;

struct TessMesh {
    uint32_t MeshIdx;
    uint32_t Style1;
    uint32_t Style2;
    uint32_t Flags1;
    uint32_t Flags2;
    uint32_t StartVertex;
    uint32_t VertexCount;
};

struct TessVertex {
    float x;
    float y;
    uint32_t Idx;
    uint16_t Styles[2];
    uint16_t Flags;
    uint16_t Mesh;
};

class TessBase {
public:
    virtual ~TessBase();
    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

template <typename T, int PageSh, int PtrPoolInc>
class ArrayPaged {
public:
    enum {
        PageShift = PageSh,
        PageSize = 1 << PageShift,
        PageMask = PageSize - 1
    };

    LinearHeap* pHeap;
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;

    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt i) const { return Pages[i >> PageShift][i & PageMask]; }
};

class StrokerAA : public TessBase {
public:
    struct VertexType {
        float x;
        float y;
        uint16_t style;
        uint16_t alpha;
    };

    uint8_t unk08[0x60];
    ArrayPaged<VertexType, 4, 16> Vertices;

    virtual uint32_t GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const;
};

// src: PC_PDB_2019 0x14238a710
uint32_t StrokerAA::GetVertices(TessMesh* mesh, TessVertex* vertices, uint32_t num) const {
    uint32_t n = 0;
    for (; n < num; ++n) {
        if (mesh->StartVertex >= Vertices.GetSize()) {
            break;
        }
        const VertexType& v = Vertices[mesh->StartVertex];
        vertices->x = v.x;
        vertices->y = v.y;
        vertices->Idx = 0;
        vertices->Styles[0] = v.style;
        vertices->Styles[1] = 0;
        vertices->Flags = v.alpha ? 2 : 0;
        ++vertices;
        ++mesh->StartVertex;
    }
    return n;
}

}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_14238a710

// @f4 0x14238a9a0
namespace f4m_14238a9a0 {
// src: PC_PDB_2019 0x14238a9a0

namespace Scaleform {
namespace Render {

class StrokerAA {
public:
    static bool MitersIntersect(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy, float epsilon);
};

bool StrokerAA::MitersIntersect(float ax, float ay, float bx, float by,
                                float cx, float cy, float dx, float dy, float epsilon)
{
    float vx = bx - ax;
    float vy = by - ay;
    float wy = dy - cy;
    float wx = dx - cx;

    float denom = wy * vx - wx * vy;
    if (epsilon > fabsf(denom))
        return true;

    float px = ax - cx;
    float py = ay - cy;

    float t = (py * wx - px * wy) / denom;
    float s = (py * vx - px * vy) / denom;

    return t >= 0.0f && t <= 1.0f && s >= 0.0f && s <= 1.0f;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14238a9a0

// @f4 0x14238aab0
namespace f4m_14238aab0 {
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

void FUN_14238b0c0(Container* container, uint64_t index);

void FUN_14238aab0(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        FUN_14238b0c0(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_14238aab0

// @f4 0x14238ab20
namespace f4m_14238ab20 {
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

void FUN_14238b160(Container* container, uint64_t index);

void FUN_14238ab20(Container* container, Element* source)
{
    uint64_t index = container->count >> 4;
    if (index >= container->capacity)
    {
        FUN_14238b160(container, index);
    }
    uint32_t slot = (uint32_t)container->count & 0xf;
    Element* block = container->blocks[index];
    Element* dest = &block[slot];
    dest->unknown000 = source->unknown000;
    dest->unknown004 = source->unknown004;
    dest->unknown008 = source->unknown008;
    ++container->count;
}
}   // namespace f4m_14238ab20

// @f4 0x14238ab90
namespace f4m_14238ab90 {
// src: REASONED copies the observed fields in order.
void CopyDword4To30AndCTo34(uint32_t* dest, const uint32_t* src) {
    dest[12] = src[1];
    dest[13] = src[3];
}
}   // namespace f4m_14238ab90

// @f4 0x14238aba0
namespace f4m_14238aba0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_StrokerAA.cpp, StrokerAA::StretchTo
// src: PC_PDB_2019 0x14238aba0

namespace Scaleform { namespace Render {

typedef float CoordType;
typedef size_t UPInt;

template<class T>
class Matrix2x4
{
public:
    __declspec(align(16)) T M[2][4];

    Matrix2x4() { M[0][0] = 1; M[0][1] = 0; M[0][2] = 0; M[0][3] = 0;
                  M[1][0] = 0; M[1][1] = 1; M[1][2] = 0; M[1][3] = 0; }
    inline Matrix2x4(const Matrix2x4& m);

    void SetInverse(const Matrix2x4& m);
    Matrix2x4& SetParlToParl(const T* src, const T* dst);

    inline Matrix2x4& SetRectToRect(T srcX1, T srcY1, T srcX2, T srcY2,
                                    T dstX1, T dstY1, T dstX2, T dstY2)
    {
        T src[6];
        T dst[6];
        src[0] = srcX1; src[1] = srcY1;
        src[2] = srcX2; src[3] = srcY1;
        src[4] = srcX2; src[5] = srcY2;
        dst[0] = dstX1; dst[1] = dstY1;
        dst[2] = dstX2; dst[3] = dstY1;
        dst[4] = dstX2; dst[5] = dstY2;
        return SetParlToParl(src, dst);
    }
    inline Matrix2x4& Invert()
    {
        SetInverse(Matrix2x4<T>(*this));
        return *this;
    }
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};

template<class T>
inline Matrix2x4<T>::Matrix2x4(const Matrix2x4& m)
{
    M[0][0] = m.M[0][0]; M[0][1] = m.M[0][1]; M[0][2] = m.M[0][2]; M[0][3] = m.M[0][3];
    M[1][0] = m.M[1][0]; M[1][1] = m.M[1][1]; M[1][2] = m.M[1][2]; M[1][3] = m.M[1][3];
}

typedef Matrix2x4<float> Matrix2F;

class LinearHeap;

template<class T, int SHIFT, int PTRS>
class ArrayPaged
{
public:
    enum { PageSize = 1 << SHIFT, Mask = PageSize - 1 };
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt i)
    {
        return Pages[i >> SHIFT][i & Mask];
    }
    LinearHeap* pHeap;
    UPInt       Size;
    UPInt       NumPages;
    UPInt       MaxPages;
    T**         Pages;
};

class TessBase
{
public:
    virtual ~TessBase() {}
    virtual void Dummy1() {}
    virtual void Dummy2() {}
    virtual void Dummy3() {}
    virtual void Dummy4() {}
    virtual void Dummy5() {}
    virtual void Dummy6() {}
    virtual void Dummy7() {}
    virtual void Dummy8() {}
    virtual void Dummy9() {}
    virtual void Dummy10() {}
    virtual void Dummy11() {}
    virtual void Dummy12() {}
    virtual void Dummy13() {}
    virtual void Dummy14() {}
    virtual void Dummy15() {}
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2) = 0;
};

class StrokerAA : public TessBase
{
public:
    struct VertexType
    {
        CoordType x, y;
        unsigned  style;
    };
    virtual Matrix2F StretchTo(float x1, float y1, float x2, float y2);

    char pad0[0x68 - 8];
    ArrayPaged<VertexType, 4, 16> Vertices;
    char pad1[0xc8 - 0x68 - 40];
    CoordType MinX, MinY, MaxX, MaxY;
};

static const CoordType MinCoord = -1e30f;
static const CoordType MaxCoord =  1e30f;

Matrix2F StrokerAA::StretchTo(float x1, float y1, float x2, float y2)
{
    Matrix2F m;
    UPInt i;
    if (MinX >= MaxX || MinY >= MaxY)
    {
        MinX = MaxCoord;
        MinY = MaxCoord;
        MaxX = MinCoord;
        MaxY = MinCoord;
        for (i = 0; i < Vertices.GetSize(); ++i)
        {
            VertexType v = Vertices[i];
            if (v.x < MinX) MinX = v.x;
            if (v.y < MinY) MinY = v.y;
            if (v.x > MaxX) MaxX = v.x;
            if (v.y > MaxY) MaxY = v.y;
        }
    }
    if (MinX < MaxX && MinY < MaxY)
    {
        m.SetRectToRect(MinX, MinY, MaxX, MaxY, x1, y1, x2, y2);
        for (i = 0; i < Vertices.GetSize(); ++i)
        {
            VertexType& v = Vertices[i];
            m.Transform(&v.x, &v.y);
        }
        m.Invert();
    }
    return m;
}

}}
}   // namespace f4m_14238aba0

// @f4 0x14238ae70
namespace f4m_14238ae70 {
namespace Scaleform
{
namespace Render
{

// src: PDB 1.10.155
template <class T, int S, int N>
class ArrayPaged
{
public:
    enum
    {
        PageShift = S,
        PageSize = 1 << S,
        PageMask = PageSize - 1
    };

    unsigned __int64 GetSize() const { return Size; }

    T& operator[](unsigned __int64 i) { return Pages[i >> PageShift][i & PageMask]; }

    void* pHeap;
    unsigned __int64 Size;
    unsigned __int64 NumPages;
    unsigned __int64 MaxPages;
    T** Pages;
};

// src: PDB 1.10.155
template <class T>
class Matrix2x4
{
public:
    void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }

    T M[2][4];
};

typedef Matrix2x4<float> Matrix2F;

const float MaxCoord = 1.0e30f;     // src: PDB 1.10.155
const float MinCoord = -1.0e30f;    // src: PDB 1.10.155

// src: PDB 1.10.155
class StrokerAA
{
public:
    struct VertexType
    {
        float x;
        float y;
        unsigned __int16 style;
        unsigned __int16 alpha;
    };

    struct TriangleType
    {
        unsigned int v1;
        unsigned int v2;
        unsigned int v3;
    };

    char Unknown_00[0x68];              // TessBase, StrokerTypes and the stroke settings
    ArrayPaged<VertexType, 4, 16> Vertices;
    ArrayPaged<TriangleType, 4, 16> Triangles;
    unsigned int SolidL;
    unsigned int SolidR;
    unsigned int TotalL;
    unsigned int TotalR;
    float MinX;
    float MinY;
    float MaxX;
    float MaxY;
};

} // namespace Render
} // namespace Scaleform

// Scaleform::Render::StrokerAA::Transform  // src: PDB 1.10.155
void FUN_14238ae70(Scaleform::Render::StrokerAA* stroker,
                   const Scaleform::Render::Matrix2F& m)
{
    unsigned __int64 i;
    stroker->MinX = Scaleform::Render::MaxCoord;
    stroker->MinY = Scaleform::Render::MaxCoord;
    stroker->MaxX = Scaleform::Render::MinCoord;
    stroker->MaxY = Scaleform::Render::MinCoord;
    for (i = 0; i < stroker->Vertices.GetSize(); ++i)
    {
        Scaleform::Render::StrokerAA::VertexType& v = stroker->Vertices[i];
        m.Transform(&v.x, &v.y);
        if (v.x < stroker->MinX)
            stroker->MinX = v.x;
        if (v.y < stroker->MinY)
            stroker->MinY = v.y;
        if (v.x > stroker->MaxX)
            stroker->MaxX = v.x;
        if (v.y > stroker->MaxY)
            stroker->MaxY = v.y;
    }
}
}   // namespace f4m_14238ae70

// @f4 0x14238afa0
namespace f4m_14238afa0 {
// One 12-byte record stored in the chunked table.  src: reasoned name
struct Entry
{
    uint32_t field0;   // +0x00
    uint32_t field4;   // +0x04
    uint32_t field8;   // +0x08

    Entry(uint32_t a, uint32_t b, uint32_t c) : field0(a), field4(b), field8(c) {}
};

// The chunked store: a 64-bit count at +8, capacity at +0x10 and the chunk
// pointer array at +0x20.  src: reasoned name
struct Table
{
    uint8_t  pad000[8];
    uint64_t count;      // +0x08
    uint64_t capacity;   // +0x10
    uint8_t  pad018[8];
    Entry**  chunks;     // +0x20
};

// The object owning the table at +0x90.  src: reasoned name
struct Object
{
    uint8_t pad000[0x90];
    Table   table;   // +0x90
};

extern "C" void FUN_14238b0c0(Table* table, uint64_t index);

// Appends one 12-byte record to the chunked store.  src: reasoned name
void FUN_14238afa0(Object* self, uint32_t a2, uint32_t a3, uint32_t a4)
{
    Table* table = &self->table;

    uint64_t index = table->count >> 4;
    if (index >= table->capacity)
        FUN_14238b0c0(table, index);

    Entry* entry = &table->chunks[index][table->count & 0xf];
    *entry = Entry(a2, a3, a4);
    ++table->count;
}
}   // namespace f4m_14238afa0
