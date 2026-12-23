// src/f4staging/f4blk_142390000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x142396070
namespace f4m_142396070 {
// src: PC_PDB_2019 0x142396070 (function name)
// src: PDB 1.10.155 (class, member and parameter names, layouts, template arguments)
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            // src: PDB 1.10.155 (members)
            struct CubicCurveCoord
            {
                float x1;
                float y1;
                float x2;
                float y2;
                float x3;
                float y3;
                float x4;
                float y4;
            };

            template <class Curve>
            void SubdivideCubic(const Curve& c, float t, Curve* c1, Curve* c2);

            // Splits the cubic curve c at parameter t (de Casteljau) into c1 before t and c2 after it. Every value is
            // read before anything is written, so c1 or c2 may be c itself.
            template <>
            void SubdivideCubic<CubicCurveCoord>(const CubicCurveCoord& c, float t, CubicCurveCoord* c1,
                                                 CubicCurveCoord* c2)
            {
                float startX = c.x1;
                float startY = c.y1;
                float abX = c.x1 + t * (c.x2 - c.x1);
                float abY = c.y1 + t * (c.y2 - c.y1);
                float bcX = c.x2 + t * (c.x3 - c.x2);
                float bcY = c.y2 + t * (c.y3 - c.y2);
                float cdX = c.x3 + t * (c.x4 - c.x3);
                float cdY = c.y3 + t * (c.y4 - c.y3);
                float abcX = abX + t * (bcX - abX);
                float abcY = abY + t * (bcY - abY);
                float bcdX = bcX + t * (cdX - bcX);
                float bcdY = bcY + t * (cdY - bcY);
                float splitX = abcX + t * (bcdX - abcX);
                float splitY = abcY + t * (bcdY - abcY);
                float endX = c.x4;
                float endY = c.y4;

                c1->x1 = startX;
                c1->y1 = startY;
                c1->x2 = abX;
                c1->y2 = abY;
                c1->x3 = abcX;
                c1->y3 = abcY;
                c1->x4 = splitX;
                c1->y4 = splitY;

                c2->x1 = splitX;
                c2->y1 = splitY;
                c2->x2 = bcdX;
                c2->y2 = bcdY;
                c2->x3 = cdX;
                c2->y3 = cdY;
                c2->x4 = endX;
                c2->y4 = endY;
            }
        }
    }
}
}   // namespace f4m_142396070

// @f4 0x142396260
namespace f4m_142396260 {
// src: PC_PDB_2019 0x142396260 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, layouts, template arguments)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots 0 to 14 and their names); overloads are listed in the order that gives the
    // PDB's slots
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
        virtual void* Alloc(unsigned __int64, const AllocInfo*) = 0;
        virtual void* Alloc(unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
        virtual void* Realloc(void*, unsigned __int64) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, unsigned __int64, unsigned __int64, const AllocInfo*) = 0;
    };

    // Memory::pGlobalHeap (src: PDB 1.10.155), a static member the shared map does not name
    extern MemoryHeap* DAT_146577eb0;

    // src: PDB 1.10.155 (members, PushBack and its parameter): an array that keeps its first StaticCount elements
    // in place and moves to the heap beyond them
    template <class Element, int StaticCount, int HeapTag>
    class ArrayStaticBuffPOD
    {
    public:
        void PushBack(const Element& val)
        {
            if (Size < StaticCount)
            {
                Static[Size++] = val;
                return;
            }
            if (Size == StaticCount)
            {
                Reserved *= 2;
                Data = (Element*)(pHeap ? pHeap->Alloc(Reserved * sizeof(Element), 0)
                                        : DAT_146577eb0->AllocAutoHeap(this, Reserved * sizeof(Element), 0));
                memcpy(Data, Static, sizeof(Static));
            }
            else if (Size >= Reserved)
            {
                Reserved *= 2;
                Data = (Element*)DAT_146577eb0->Realloc(Data, Reserved * sizeof(Element));
            }
            Data[Size++] = val;
        }

    private:
        MemoryHeap* pHeap;
        unsigned __int64 Size;
        unsigned __int64 Reserved;
        Element Static[StaticCount];
        Element* Data;
    };

    namespace Render
    {
        namespace Math2D
        {
            // src: PDB 1.10.155 (members)
            struct QuadCoord
            {
                float cx;
                float cy;
                float ax;
                float ay;
            };

            // src: PDB 1.10.155 (member, QuadTo, its parameters and local)
            class QuadCurvePath
            {
            public:
                void QuadTo(float cx, float cy, float ax, float ay)
                {
                    QuadCoord c = {cx, cy, ax, ay};
                    Quads.PushBack(c);
                }

            private:
                ArrayStaticBuffPOD<QuadCoord, 32, 2> Quads;
            };

            // src: PDB 1.10.155 (parameters)
            inline float Distance(float x1, float y1, float x2, float y2)
            {
                float spanX = x2 - x1;
                float spanY = y2 - y1;
                return sqrtf(spanX * spanX + spanY * spanY);
            }

            // src: PDB 1.10.155 (parameters): the signed distance of (x, y) from the line through 1 and 2
            inline float LinePointDistance(float x1, float y1, float x2, float y2, float x, float y)
            {
                float spanX = x2 - x1;
                float spanY = y2 - y1;
                float span = sqrtf(spanX * spanX + spanY * spanY);
                if (span == 0)
                {
                    return Distance(x1, y1, x, y);
                }
                return ((x - x2) * spanY - (y - y2) * spanX) / span;
            }

            // src: PDB 1.10.155 (parameters): where the line through a and b meets the line through c and d; false
            // when they are parallel within epsilon
            inline bool Intersection(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy,
                                     float* x, float* y, float epsilon)
            {
                float along = (ay - cy) * (dx - cx) - (ax - cx) * (dy - cy);
                float cross = (bx - ax) * (dy - cy) - (by - ay) * (dx - cx);
                if (fabsf(cross) < epsilon)
                {
                    return false;
                }
                float ratio = along / cross;
                *x = ax + ratio * (bx - ax);
                *y = ay + ratio * (by - ay);
                return true;
            }

            template <class Output>
            void SubdivideCubicToQuads(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4,
                                       Output& path);

            // Approximates the cubic curve 1-2-3-4 by quadratic curves: one quadratic through the meeting point of
            // the end tangents when it stays close enough to the cubic, else the cubic is split in half (de
            // Casteljau) and each half approximated in turn.
            template <>
            void SubdivideCubicToQuads<QuadCurvePath>(float x1, float y1, float x2, float y2, float x3, float y3,
                                                      float x4, float y4, QuadCurvePath& path)
            {
                float allowance = Distance(x1, y1, x2, y2) + Distance(x2, y2, x3, y3) + Distance(x3, y3, x4, y4);

                allowance *= 1.0f / 200.0f;

                float controlX;
                float controlY;
                if (!Intersection(x1, y1, x2, y2, x3, y3, x4, y4, &controlX, &controlY, allowance))
                {
                    controlX = (x2 + x3) / 2;
                    controlY = (y2 + y3) / 2;
                }

                float startMidX = (x1 + controlX) / 2;
                float startMidY = (y1 + controlY) / 2;
                float endMidX = (controlX + x4) / 2;
                float endMidY = (controlY + y4) / 2;
                float apexX = (startMidX + endMidX) / 2;
                float apexY = (startMidY + endMidY) / 2;

                float abX = (x1 + x2) / 2;
                float abY = (y1 + y2) / 2;
                float bcX = (x2 + x3) / 2;
                float bcY = (y2 + y3) / 2;
                float cdX = (x3 + x4) / 2;
                float cdY = (y3 + y4) / 2;
                float abcX = (abX + bcX) / 2;
                float abcY = (abY + bcY) / 2;
                float bcdX = (bcX + cdX) / 2;
                float bcdY = (bcY + cdY) / 2;
                float splitX = (abcX + bcdX) / 2;
                float splitY = (abcY + bcdY) / 2;

                float error = fabsf(fabsf(LinePointDistance(x1, y1, x4, y4, apexX, apexY)) -
                                    fabsf(LinePointDistance(x1, y1, x4, y4, splitX, splitY))) +
                              fabsf(LinePointDistance(abcX, abcY, bcdX, bcdY, apexX, apexY));

                if (error < allowance)
                {
                    path.QuadTo(controlX, controlY, x4, y4);
                    return;
                }
                SubdivideCubicToQuads(x1, y1, abX, abY, abcX, abcY, splitX, splitY, path);
                SubdivideCubicToQuads(splitX, splitY, bcdX, bcdY, cdX, cdY, x4, y4, path);
            }
        }
    }
}
}   // namespace f4m_142396260

// @f4 0x142396730
namespace f4m_142396730 {
namespace Scaleform
{
    namespace Render
    {
        namespace Math2D
        {
            struct QuadCoordType
            {
                float x1;
                float y1;
                float x2;
                float y2;
                float x3;
                float y3;
            };

            template<class CurveType>
            void SubdivideQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, CurveType* c1, CurveType* c2);
        }
    }
}

// Splits the quadratic curve at parameter t (de Casteljau) into c1 and c2.
// src: PC_PDB_2019 0x142396730
template<class CurveType>
void Scaleform::Render::Math2D::SubdivideQuadCurve(float x1, float y1, float x2, float y2, float x3, float y3, float t, CurveType* c1, CurveType* c2)
{
    float x12 = x1 + t * (x2 - x1);
    float y12 = y1 + t * (y2 - y1);
    float x23 = x2 + t * (x3 - x2);
    float y23 = y2 + t * (y3 - y2);
    float x123 = x12 + t * (x23 - x12);
    float y123 = y12 + t * (y23 - y12);
    c1->x1 = x1;
    c1->y1 = y1;
    c1->x2 = x12;
    c1->y2 = y12;
    c1->x3 = x123;
    c1->y3 = y123;
    c2->x1 = x123;
    c2->y1 = y123;
    c2->x2 = x23;
    c2->y2 = y23;
    c2->x3 = x3;
    c2->y3 = y3;
}

template void Scaleform::Render::Math2D::SubdivideQuadCurve<Scaleform::Render::Math2D::QuadCoordType>(float x1, float y1, float x2, float y2, float x3, float y3, float t,
                                                                                                     Scaleform::Render::Math2D::QuadCoordType* c1, Scaleform::Render::Math2D::QuadCoordType* c2);
}   // namespace f4m_142396730

// @f4 0x1423968c0
namespace f4m_1423968c0 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* DAT_146577eb0;

void FUN_1423968c0(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_1423968c0

// @f4 0x142396920
namespace f4m_142396920 {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    void* unknown018;
    uint8_t unknown020[0x1f8];
    void* unknown218;
};

struct Manager
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern "C" Manager* DAT_146577eb0;

void FUN_142396920(Object* object)
{
    void* current = object->unknown218;
    void* head = &object->unknown018;
    if (current != head)
    {
        DAT_146577eb0->unknown060(current);
        object->unknown218 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown218 = head;
        object->unknown008 = 0;
    }
}
}   // namespace f4m_142396920

// @f4 0x142396bf0
namespace f4m_142396bf0 {
namespace Scaleform {
namespace Render {
namespace Math2D {

// src: PC_PDB_2019 0x142396bf0
bool CheckMonoQuadIntersection(float x1, float y1, float x2, float y2, float x3, float y3, float x, float y)
{
    if (!(y >= y1 && y < y3)) {
        return false;
    }

    const int rightOfFirstEdge = (y2 - y1) * (x - x2) - (y - y2) * (x2 - x1) > 0.0f;
    const int rightOfSecondEdge = (y3 - y2) * (x - x3) - (y - y3) * (x3 - x2) > 0.0f;
    const int rightOfChord = (y3 - y1) * (x - x3) - (y - y3) * (x3 - x1) > 0.0f;

    if (rightOfFirstEdge & rightOfSecondEdge & rightOfChord) {
        return true;
    }
    if ((rightOfFirstEdge ^ 1) & (rightOfSecondEdge ^ 1) & (rightOfChord ^ 1)) {
        return false;
    }

    const float curvature = y1 - y2 * 2.0f + y3;
    float t = -1.0f;
    if (curvature == 0.0f) {
        if (y3 - y1 != 0.0f) {
            t = (y - y1) / (y3 - y1);
        }
    } else {
        const float discriminant = y2 * y2 - (y3 - y) * y1 - y * 2.0f * y2 + y3 * y;
        t = ((discriminant > 0.0f ? sqrtf(discriminant) : 0.0f) + y1 - y2) / curvature;
    }

    const float firstX = (x2 - x1) * t + x1;
    const float secondX = (x3 - x2) * t + x2;
    return x > (secondX - firstX) * t + firstX;
}

}
}
}
}   // namespace f4m_142396bf0

// @f4 0x142396e60
namespace f4m_142396e60 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_HitTest.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142396e60

namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b)
    {  T temp(a); a = b; b = temp; }
}}
namespace Scaleform {
struct MemAddressStub { };
}
namespace Scaleform { namespace Render {
namespace Math2D
{
struct QuadCoordType
{
    float x1, y1, x2, y2, x3, y3;
};
template<class CurveType>
void SubdivideQuadCurve(float x1, float y1,
                        float x2, float y2,
                        float x3, float y3,
                        float t,
                        CurveType* c1, CurveType* c2)
{
    float x12  = x1  + t*(x2  - x1);
    float y12  = y1  + t*(y2  - y1);
    float x23  = x2  + t*(x3  - x2);
    float y23  = y2  + t*(y3  - y2);
    float x123 = x12 + t*(x23 - x12);
    float y123 = y12 + t*(y23 - y12);
    c1->x1 = x1;
    c1->y1 = y1;
    c1->x2 = x12;
    c1->y2 = y12;
    c1->x3 = x123;
    c1->y3 = y123;
    c2->x1 = x123;
    c2->y1 = y123;
    c2->x2 = x23;
    c2->y2 = y23;
    c2->x3 = x3;
    c2->y3 = y3;
}
}
}}
namespace Scaleform { namespace Render {
namespace Math2D {
bool CheckMonoQuadIntersection(float x1, float y1, float x2, float y2,
                               float x3, float y3, float x,  float y);
bool CheckQuadIntersection(float x1, float y1, float x2, float y2,
                            float x3, float y3, float x,  float y)
{
    if(y2 >= y1 && y2 <= y3)
    {
        return CheckMonoQuadIntersection(x1, y1, x2, y2, x3, y3, x, y);
    }
    float dy = (2*y2 - y1 - y3);
    float ty = (dy == 0) ? -1 : (y2 - y1) / dy;
    QuadCoordType c1, c2;
    SubdivideQuadCurve(x1, y1, x2, y2, x3, y3, ty, &c1, &c2);
    if(c1.y1 > c1.y3)
    {
        Alg::Swap(c1.x1, c1.x3);
        Alg::Swap(c1.y1, c1.y3);
    }
    if(c2.y1 > c2.y3)
    {
        Alg::Swap(c2.x1, c2.x3);
        Alg::Swap(c2.y1, c2.y3);
    }
    return CheckMonoQuadIntersection(c1.x1, c1.y1, c1.x2, c1.y2, c1.x3, c1.y3, x, y) !=
           CheckMonoQuadIntersection(c2.x1, c2.y1, c2.x2, c2.y2, c2.x3, c2.y3, x, y);
}
}
}}
}   // namespace f4m_142396e60
