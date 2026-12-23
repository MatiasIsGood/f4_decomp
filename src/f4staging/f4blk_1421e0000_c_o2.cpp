// src/f4staging/f4blk_1421e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421ec060
namespace f4m_1421ec060 {
namespace Scaleform
{
    namespace Render
    {
        template <class T>
        class Point
        {
        public:
            Point() {}
            Point(const Point<T>& pt) : x(pt.x), y(pt.y) {}
            void Offset(T dx, T dy) { x += dx; y += dy; }
            const Point<T>& operator=(const Point<T>& pt) { x = pt.x; y = pt.y; return *this; }

            T x;
            T y;
        };

        template <class T>
        class Rect
        {
        public:
            T Width() const { return x2 - x1; }
            T Height() const { return y2 - y1; }

            T x1, y1, x2, y2;
        };

        template <class T> class Matrix2x4;
    }

    namespace GFx
    {
        class DisplayObjectBase
        {
        public:
            void TransformPointToLocal(Render::Point<float>* p, const Render::Point<float>& pt,
                bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const;
        };

        class DisplayObject : public DisplayObjectBase
        {
        public:
            struct ScrollRectInfo
            {
                Render::Rect<double> Rectangle;
            };

            bool TransformPointToLocalAndCheckBounds(Render::Point<float>* p, const Render::Point<float>& pt,
                bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const;

            char pad0[0x80];
            ScrollRectInfo* pScrollRect;   // +0x80
        };

        // src: PC_PDB_2019 0x1421ec060
        bool DisplayObject::TransformPointToLocalAndCheckBounds(Render::Point<float>* p, const Render::Point<float>& pt,
            bool bPtInParentSpace, const Render::Matrix2x4<float>* mat) const
        {
            if (pScrollRect)
            {
                Render::Point<float> pt2;
                TransformPointToLocal(&pt2, pt, bPtInParentSpace, mat);
                *p = pt2;
                p->Offset((float)pScrollRect->Rectangle.x1, (float)pScrollRect->Rectangle.y1);
                if (pt2.x < 0 || pt2.y < 0 || pt2.x > pScrollRect->Rectangle.Width() || pt2.y > pScrollRect->Rectangle.Height())
                    return false;
            }
            else
                TransformPointToLocal(p, pt, bPtInParentSpace, mat);
            return true;
        }
    }
}
}   // namespace f4m_1421ec060

// @f4 0x1421ec130
namespace f4m_1421ec130 {
struct Object_1421ec130 {
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

Object_1421ec130* FUN_1421ec130(Object_1421ec130* matrix, float x, float y, float z)
{
    memset(matrix, 0, 0x30);
    matrix->m03 = x;
    matrix->m13 = y;
    matrix->m23 = z;
    matrix->m00 = 1.0f;
    matrix->m11 = 1.0f;
    matrix->m22 = 1.0f;
    return matrix;
}
}   // namespace f4m_1421ec130

// @f4 0x1421ecd80
namespace f4m_1421ecd80 {
void FUN_142128e20(void* object);

struct Entry16_1421ecd80
{
    void* unk00;
    void* unk08;
};

void FUN_1421ecd80(Entry16_1421ecd80* items, uint64_t count)
{
    if (count == 0)
        return;
    Entry16_1421ecd80* cursor = items;
    do {
        void* item = cursor->unk00;
        if (item != 0)
            FUN_142128e20(item);
        cursor += 1;
        --count;
    } while (count != 0);
}
}   // namespace f4m_1421ecd80

// @f4 0x1421ecdc0
namespace f4m_1421ecdc0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_1421281b0(void*, Object2*);
void FUN_142128e20(void*);

void* FUN_1421ecdc0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    if (apArg2->m0 != 0)
    {
        FUN_1421281b0(apArg2->m0, apArg2);
    }
    if (0 != apArg1->m0)
    {
        FUN_142128e20(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    return apArg1;
}
}   // namespace f4m_1421ecdc0

// @f4 0x1421ece10
namespace f4m_1421ece10 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    unsigned char m40; // +0x40
    uint8_t pad41[0x7];
    void* m48; // +0x48
};

void FUN_14211e2e0(void*, int);

Object* FUN_1421ece10(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    FUN_14211e2e0(&apArg1->m18, 0);
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace f4m_1421ece10

// @f4 0x1421ece40
namespace f4m_1421ece40 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_14211e360(void*);
void FUN_1421ecea0(void*);

void FUN_1421ece40(Object* apArg1)
{
    FUN_1421ecea0(apArg1);
    FUN_14211e360(&apArg1->m18);
}
}   // namespace f4m_1421ece40

// @f4 0x1421ece60
namespace f4m_1421ece60 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_140003110(void*);
void FUN_142128e20(void*, int);

void* FUN_1421ece60(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        FUN_142128e20(apArg1->m0, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421ece60

// @f4 0x1421ecea0
namespace f4m_1421ecea0 {
typedef void* volatile VolatilePtr;
typedef volatile uint32_t* VolatileCount;

extern "C" void FUN_142128e20(void* pResource);
extern VolatilePtr DAT_146577eb0;

inline void releaseList(void* list)
{
    void* heap = DAT_146577eb0;
    void** vt = reinterpret_cast<void***>(heap)[0];
    void (*freeFn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(vt[12]);
    freeFn(heap, list);
}

// src: PC_PDB_2019 0x1421ecea0
void Destroy(void* pBinding)
{
    void* const entries = reinterpret_cast<VolatilePtr*>(pBinding)[2];
    if (!entries)
        return;

    void** it = reinterpret_cast<void***>(pBinding)[2];
    const uint32_t count = reinterpret_cast<VolatileCount>(pBinding)[2];
    size_t n = count;
    if (count)
    {
        do
        {
            void* resource = it[0];
            if (resource)
                FUN_142128e20(resource);
            it += 2;
        } while (--n);
    }

    releaseList(reinterpret_cast<VolatilePtr*>(pBinding)[2]);
    reinterpret_cast<void***>(pBinding)[2] = 0;
}
}   // namespace f4m_1421ecea0
