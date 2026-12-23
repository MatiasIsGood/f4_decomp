// src/f4staging/f4blk_142360000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x14236c210
namespace f4m_14236c210 {
struct SampleAxes {
    float x[4];
    float y[4];
};

float FUN_14236c210(const SampleAxes* samples)
{
    const float diagonal = 0.70710678f;
    float total = 0.0f;
    for (int i = 5; i < 14; ++i) {
        const SampleAxes& sample = samples[i];
        float x = sample.x[1] * diagonal + sample.x[0] * diagonal;
        float y = sample.y[1] * diagonal + sample.y[0] * diagonal;
        total += sqrtf(y * y + x * x);
    }
    return total / 9.0f;
}
}   // namespace f4m_14236c210

// @f4 0x14236c520
namespace f4m_14236c520 {
float FUN_142937ace(float value);   // sqrtf (the CRT function; Scaleform calls it out of line)
extern const float DAT_142c4b1b0;   // 3.0f

namespace Scaleform { namespace Render {

template <class T>
class Matrix2x4
{
public:
    T GetXScale() const { return FUN_142937ace(M[0][0] * M[0][0] + M[1][0] * M[1][0]); }

    T M[2][4];
};

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

struct Scale9GridInfo
{
    float GetXScale() const;

    char pad00[0x10];                       // RefCountBase
    Rect<float> Scale9;                     // 0x10
    Matrix2x4<float> S9gMatrix;             // 0x20
    Matrix2x4<float> ShapeMatrix;           // 0x40
    Rect<float> Bounds;                     // 0x60
    Rect<float> ResultingGrid;              // 0x70
    Matrix2x4<float> InverseMatrix;         // 0x80
    Matrix2x4<float> ResultingMatrices[9];  // 0xa0
};

// src: PC_PDB_2019 0x14236c520
float Scale9GridInfo::GetXScale() const
{
    float s = 0;
    s += ResultingMatrices[0].GetXScale();
    s += ResultingMatrices[1].GetXScale();
    s += ResultingMatrices[2].GetXScale();
    return s / DAT_142c4b1b0;
}

} }
}   // namespace f4m_14236c520

// @f4 0x14236c5c0
namespace f4m_14236c5c0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp, Scale9GridInfo::GetYScale
// src: Scaleform GFx 4.3.28, Src/Render/Render_Matrix2x4.h, Matrix2x4<T>::GetYScale
// src: PC_PDB_2019 0x14236c5c0

extern "C" float sqrtf(float);
extern "C" double sqrt(double);

namespace Scaleform { namespace Render {

template<typename T>
class Matrix2x4
{
public:
    T M[2][4];

    static float _sqrt(float arg)
    {
        return sqrtf(arg);
    }
    static double _sqrt(double arg)
    {
        return sqrt(arg);
    }

    T GetYScale() const
    {
        return _sqrt((M[1][1]) * (M[1][1]) + (M[0][1]) * (M[0][1]));
    }
};

typedef Matrix2x4<float> Matrix2F;

class Scale9GridInfo
{
public:
    char pad[160];
    Matrix2F ResultingMatrices[9];

    float GetYScale() const;
};

float Scale9GridInfo::GetYScale() const
{
    float scale = 0;
    for(int i = 0; i < 9; i += 3)
    {
        scale += ResultingMatrices[i].GetYScale();
    }
    return scale / 3.0f;
}

} } // Scaleform::Render
}   // namespace f4m_14236c5c0

// @f4 0x14236c630
namespace f4m_14236c630 {
struct Object;
struct Arg1;

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	char pad30[0xc];
	unsigned int u3c;
	char pad40[0xc];
	unsigned int u4c;
	char pad50[0x20];
	Member70_Object k70;
};

struct Member20_Arg1
{
	char data[0xc];
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	Member20_Arg1 k20;
	unsigned int u2c;
	unsigned int u30;
};

void FUN_14236d970(void*, void*, unsigned int);

void FUN_14236c630(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u10;
	apArg1->u4 = apThis->u14;
	apArg1->u8 = apThis->u18;
	apArg1->uc = apThis->u1c;
	apArg1->u10 = apThis->u20;
	apArg1->u14 = apThis->u24;
	apArg1->u18 = apThis->u28;
	apArg1->u1c = apThis->u2c;
	FUN_14236d970(&apThis->k70, &apArg1->k20, 0);
	apArg1->u2c = apThis->u3c;
	unsigned int v0 = apThis->u4c;
	apArg1->u30 = v0;
}
}   // namespace f4m_14236c630

// @f4 0x14236c6a0
namespace f4m_14236c6a0 {
namespace Scaleform { class MemoryHeap; }
// Memory::pGlobalHeap (src: PDB 1.10.155)
extern Scaleform::MemoryHeap* DAT_146577eb0;

// src: PC_PDB_2019 0x14236c6a0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots and their names): the allocator interface the array talks to
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(unsigned __int64, SysAllocPaged*) = 0;
        virtual void DestroyArena(unsigned __int64) = 0;
        virtual bool ArenaIsEmpty(unsigned __int64) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&) = 0;
        virtual void SetLimitHandler(LimitHandler*) = 0;
        virtual void SetLimit(unsigned __int64) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual unsigned __int64 GetFootprint() = 0;
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual const void* GetExactDebugInfo() = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
    };


    // src: PDB 1.10.155 (members, PushBack and its parameter): an array that keeps its first StaticCount elements
    // in place and moves to the heap beyond them
    template <class Element, int StaticCount, int HeapTag>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const Element& val);

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        Element Static[StaticCount];
        Element* Data;
    };

    // Appends val: the first StaticCount elements go to the array's own storage; the first one beyond moves them to
    // a heap block of twice the reserved space, which doubles whenever it fills.
    template <>
    void ArrayStaticBuffPOD<unsigned short, 72, 2>::PushBack(const unsigned short& val)
    {
        if (Size < 72)
        {
            Static[Size++] = val;
        }
        else
        {
            if (Size == 72)
            {
                Reserved *= 2;
                unsigned short* p;
                if (pHeap)
                    p = (unsigned short*)pHeap->Alloc(Reserved * 2, 0);
                else
                    p = (unsigned short*)DAT_146577eb0->AllocAutoHeap(this, Reserved * 2, 0);
                Data = p;
                memcpy(p, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                unsigned __int64 bytes = Reserved * 2;
                Data = (unsigned short*)DAT_146577eb0->Realloc(Data, bytes);
            }
            Data[Size++] = val;
        }
    }
}
}   // namespace f4m_14236c6a0

// @f4 0x14236c7f0
namespace f4m_14236c7f0 {
namespace Scaleform
{
struct AllocInfo;
class SysAllocPaged;

// src: Scaleform heap interfaces and virtual dispatch
class MemoryHeap
{
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, SysAllocPaged* allocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
    virtual void SetLimitHandler(LimitHandler* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t alignment, const AllocInfo* info);
    virtual void* Realloc(void* allocation, size_t size);
    virtual void Free(void* allocation);
    virtual void* AllocAutoHeap(const void* owner, size_t size, const AllocInfo* info);
    virtual void* AllocAutoHeap(const void* owner, size_t size, size_t alignment, const AllocInfo* info);
};

namespace Render
{
class Scale9GridTess
{
public:
    // src: PC_PDB_2019 0x14236c7f0
    struct TmpVertexType
    {
        unsigned int AreaCode;
        unsigned int VerIdx;
        float Slope;
    };
};
}

// src: PC_PDB_2019 0x14236c7f0
template <class T, size_t StaticSize, size_t Grow>
class ArrayStaticBuffPOD
{
    MemoryHeap* pHeap;
    size_t Size;
    size_t Reserved;
    T Static[StaticSize];
    T* Data;

public:
    void PushBack(const T& val);
};
}

extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform {

// src: Scaleform heap allocation interface
class Memory {
public:
    static void* Alloc(MemoryHeap* heap, size_t bytes)
    {
        return heap->Alloc(bytes, 0);
    }

    static void* AllocAutoHeap(const void* owner, size_t bytes)
    {
        return DAT_146577eb0->AllocAutoHeap(owner, bytes, 0);
    }
};

}

// src: PC_PDB_2019 0x14236c7f0
template <>
void Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Scale9GridTess::TmpVertexType, 72, 2>::PushBack(
    const Render::Scale9GridTess::TmpVertexType& val)
{
    typedef Render::Scale9GridTess::TmpVertexType T;

    if (Size < 72) {
        Static[Size++] = val;
    } else {
        if (Size == 72) {
            Reserved *= 2;
            void* allocation = pHeap ? Memory::Alloc(pHeap, Reserved * sizeof(T))
                                     : Memory::AllocAutoHeap(this, Reserved * sizeof(T));
            Data = static_cast<T*>(allocation);
            struct StaticBuffer {
                T Elements[72];
            };
            *static_cast<StaticBuffer*>(allocation) = *reinterpret_cast<const StaticBuffer*>(Static);
        } else if (Size >= Reserved) {
            T* allocation = Data;
            Reserved *= 2;
            const size_t bytes = Reserved * sizeof(T);
            Data = static_cast<T*>(DAT_146577eb0->Realloc(allocation, bytes));
        }
        Data[Size++] = val;
    }
}
}   // namespace f4m_14236c7f0

// @f4 0x14236c9a0
namespace f4m_14236c9a0 {
namespace Scaleform {
namespace Render {

// Intersects segment A-B with line C-D; writes the point on A-B.  src: PC_PDB_2019 0x14236c9a0
bool SegmentLineIntersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy,
                             float* x, float* y, float epsilon)
{
    float denom = (dy - cy) * (bx - ax) - (dx - cx) * (by - ay);
    if (fabs(denom) < epsilon)
        return false;
    float t = ((dx - cx) * (ay - cy) - (dy - cy) * (ax - cx)) / denom;
    if (t < -1e-5f || t > 1.00001f)
        return false;
    *x = ax + t * (bx - ax);
    *y = ay + t * (by - ay);
    return true;
}

}
}
}   // namespace f4m_14236c9a0

// @f4 0x14236cb20
namespace f4m_14236cb20 {
namespace Scaleform { namespace Render {

struct Rect_float_14236cb20
{
	float left, top, right, bottom;
};

struct Matrix2x4_float_14236cb20
{
	float m[8];
};

struct Scale9GridInfo
{
	float unk00, unk04, unk08, unk0c;
	Rect_float_14236cb20 Scale9;
	Matrix2x4_float_14236cb20 S9gMatrix;
	Matrix2x4_float_14236cb20 ShapeMatrix;
	Rect_float_14236cb20 Bounds;
	Rect_float_14236cb20 ResultingGrid;
	Matrix2x4_float_14236cb20 InverseMatrix;
	Matrix2x4_float_14236cb20 ResultingMatrices[9];

	unsigned int Transform(float* x, float* y) const;
};

}}

extern unsigned char DAT_142f00428[];

// src: PC_PDB_2019 0x14236cb20
unsigned int Scaleform::Render::Scale9GridInfo::Transform(float* x, float* y) const
{
	float px = x[0];
	float py = y[0];
	x[0] = py * ShapeMatrix.m[1] + px * ShapeMatrix.m[0] + ShapeMatrix.m[3];
	y[0] = py * ShapeMatrix.m[5] + px * ShapeMatrix.m[4] + ShapeMatrix.m[7];

	unsigned int code = 0;
	float tx = x[0];
	float ty = y[0];
	code = (code << 1) | (unsigned int)(ResultingGrid.top > ty);
	code = (code << 1) | (unsigned int)(ResultingGrid.left > tx);
	code = (code << 1) | (unsigned int)(ty > ResultingGrid.bottom);
	code = (code << 1) | (unsigned int)(tx > ResultingGrid.right);

	const Matrix2x4_float_14236cb20& m = ResultingMatrices[DAT_142f00428[code]];
	x[0] = ty * m.m[1] + tx * m.m[0] + m.m[3];
	y[0] = ty * m.m[5] + tx * m.m[4] + m.m[7];

	tx = x[0];
	ty = y[0];
	x[0] = ty * InverseMatrix.m[1] + tx * InverseMatrix.m[0] + InverseMatrix.m[3];
	y[0] = ty * InverseMatrix.m[5] + tx * InverseMatrix.m[4] + InverseMatrix.m[7];
	return code;
}
}   // namespace f4m_14236cb20

// @f4 0x14236cc50
namespace f4m_14236cc50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Scale9Grid.cpp, Scale9GridTess::addCorner
// src: PC_PDB_2019 0x14236cc50

namespace Scaleform {

class MemoryHeap;

template<class T, int StaticSize, int SID = 2>
class ArrayStaticBuffPOD
{
public:
    void PushBack(const T& val);
private:
    MemoryHeap* pHeap;
    size_t      Size;
    size_t      Reserved;
    T           Static[StaticSize];
    T*          Data;
};

namespace Render {

typedef float CoordType;

namespace Math2D {
inline CoordType CrossProduct(CoordType x1, CoordType y1,
                              CoordType x2, CoordType y2,
                              CoordType x,  CoordType y)
{
    return (x - x2)*(y2 - y1) - (y - y2)*(x2 - x1);
}
}

template<class T>
class Matrix2x4
{
public:
    T M[2][4];
    inline void Transform(T* x, T* y) const
    {
        T tx = *x;
        T ty = *y;
        *x = M[0][0] * tx + M[0][1] * ty + M[0][3];
        *y = M[1][0] * tx + M[1][1] * ty + M[1][3];
    }
};
typedef Matrix2x4<float> Matrix2F;

struct Image9GridVertex
{
    float x, y;
    float u, v;
    void Set(float x_, float y_, float u_, float v_)
    {
        x = x_;
        y = y_;
        u = u_;
        v = v_;
    }
};

struct Scale9GridTess
{
    struct TmpVertexType
    {
        unsigned AreaCode;
        unsigned VerIdx;
        float    Slope;
    };

    typedef ArrayStaticBuffPOD<TmpVertexType, 8*9> TmpVertices;

    void addCorner(TmpVertices& ver, const float* c, float x, float y,
                   const Matrix2F& toUV,
                   unsigned code1, unsigned code2, unsigned code3, unsigned code4);

    Image9GridVertex Vertices[24];
    unsigned         VerCount;
};

void Scale9GridTess::addCorner(TmpVertices& ver, const float* c, float x, float y,
                               const Matrix2F& toUV,
                               unsigned code1, unsigned code2, unsigned code3, unsigned code4)
{
    float c1 = Math2D::CrossProduct(c[0], c[1], c[2], c[3], x, y);
    float c2 = Math2D::CrossProduct(c[2], c[3], c[4], c[5], x, y);
    float c3 = Math2D::CrossProduct(c[4], c[5], c[6], c[7], x, y);
    float c4 = Math2D::CrossProduct(c[6], c[7], c[0], c[1], x, y);

    bool cp1 = c1 <= 0;
    bool cp2 = c2 <= 0;
    bool cp3 = c3 <= 0;
    bool cp4 = c4 <= 0;

    bool cp5 = c1 >= 0;
    bool cp6 = c2 >= 0;
    bool cp7 = c3 >= 0;
    bool cp8 = c4 >= 0;

    if ((cp1 == cp2 && cp2 == cp3 && cp3 == cp4) ||
        (cp5 == cp6 && cp6 == cp7 && cp7 == cp8))
    {
        float u = x;
        float v = y;
        toUV.Transform(&u, &v);
        TmpVertexType tmpVer1 = { code1, VerCount, 0 };
        TmpVertexType tmpVer2 = { code2, VerCount, 0 };
        TmpVertexType tmpVer3 = { code3, VerCount, 0 };
        TmpVertexType tmpVer4 = { code4, VerCount, 0 };
        ver.PushBack(tmpVer1);
        ver.PushBack(tmpVer2);
        ver.PushBack(tmpVer3);
        ver.PushBack(tmpVer4);
        Vertices[VerCount].Set(x, y, u, v);
        VerCount++;
    }
}

}}
}   // namespace f4m_14236cc50

// @f4 0x14236cf00
namespace f4m_14236cf00 {
// One four-component entry in the destination list.
struct Entry
{
    float x;                  // 0x00
    float y;                  // 0x04
    float z;                  // 0x08
    float w;                  // 0x0c
};

// The destination list.
struct Self
{
    Entry entries[24];        // 0x000
    uint32_t count;           // 0x180
};

// The other list's owner.
struct Other;

// The three-component key appended to the other list.
struct Point
{
    int32_t first;            // 0x00
    int32_t second;           // 0x04
    float third;              // 0x08
};

extern "C" void FUN_14236c7f0(Other* other, Point* point);

// Appends the point to both lists.
extern "C" void FUN_14236cf00(Self* self, Other* other, float x, float y, float z, float w, int32_t id)
{
    Point point;
    point.first = id;
    point.second = self->count;
    point.third = 0.0f;
    FUN_14236c7f0(other, &point);

    Entry* entry = &self->entries[self->count];
    entry->x = x;
    entry->y = y;
    entry->z = z;
    entry->w = w;
    ++self->count;
}
}   // namespace f4m_14236cf00

// @f4 0x14236cf90
namespace f4m_14236cf90 {
// src: PC_PDB_2019 0x14236cf90 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (template arguments, PushBack)
    template <class T, int Count, int Id>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const T& item);
    };

    namespace Render
    {
        // src: PDB 1.10.155 (member, Transform)
        template <class T>
        class Matrix2x4
        {
        public:
            // the 2D affine part: two rows, the translation in the last column
            void Transform(T* px, T* py) const
            {
                const T inX = *px;
                const T inY = *py;
                *px = M[0][0] * inX + M[0][1] * inY + M[0][3];
                *py = M[1][0] * inX + M[1][1] * inY + M[1][3];
            }

            T M[2][4];
        };

        // src: PDB 1.10.155 (members, Set)
        struct Image9GridVertex
        {
            void Set(float px, float py, float pu, float pv)
            {
                x = px;
                y = py;
                u = pu;
                v = pv;
            }

            float x;
            float y;
            float u;
            float v;
        };

        // src: PDB 1.10.155 (members, TmpVertexType, addVertices)
        struct Scale9GridTess
        {
            struct TmpVertexType
            {
                unsigned int AreaCode;
                unsigned int VerIdx;
                float Slope;
            };


            void addVertices(ArrayStaticBuffPOD<TmpVertexType, 72, 2>& ver, const Matrix2x4<float>& toUV, float x, float y, unsigned int code1, unsigned int code2);

            Image9GridVertex Vertices[24];
            unsigned int VerCount;
            ArrayStaticBuffPOD<unsigned short, 72, 2> Indices;
        };

        void Scale9GridTess::addVertices(ArrayStaticBuffPOD<TmpVertexType, 72, 2>& ver, const Matrix2x4<float>& toUV, float x, float y, unsigned int code1, unsigned int code2)
        {
            // texture coordinates come from the position through the UV matrix
            float texU = x;
            float texV = y;
            toUV.Transform(&texU, &texV);

            // both area codes point at the vertex about to be added
            TmpVertexType tmpVer1 = { code1, VerCount, 0 };
            TmpVertexType tmpVer2 = { code2, VerCount, 0 };
            ver.PushBack(tmpVer1);
            ver.PushBack(tmpVer2);

            Vertices[VerCount].Set(x, y, texU, texV);
            VerCount++;
        }
    }
}
}   // namespace f4m_14236cf90
