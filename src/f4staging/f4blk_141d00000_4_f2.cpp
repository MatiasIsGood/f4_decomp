// src/f4staging/f4blk_141d00000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <math.h>

// @f4 0x141d048a0
namespace f4m_141d048a0 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &v) const
    {
        return NiPoint3(x - v.x, y - v.y, z - v.z);
    }
    NiPoint3 operator+(const NiPoint3 &v) const
    {
        return NiPoint3(x + v.x, y + v.y, z + v.z);
    }
    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }
    float dot(const NiPoint3 &v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
    NiPoint3 cross(const NiPoint3 &v) const
    {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float unitize()
    {
        float length = sqrtf(dot(*this));
        if (length > 1.0e-6f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

class ScrapHeap;
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase
{
    T &operator[](unsigned i)
    {
        return static_cast<T *>(this->data)[i];
    }
    void setSize(unsigned count)
    {
        if (size != count && count > this->capacity)
        {
            bool resized;
            if (this->capacity == 0)
                resized = this->Allocate(count, sizeof(T));
            else
                resized = this->Reallocate(count, size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        size = count;
    }
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> ShapePoints;
typedef BSTArray<unsigned short, BSScrapArrayAllocator> ShapeIndices;
typedef BSTArray<bool, BSScrapArrayAllocator> ShapeEdges;

// src: RTTI for BSShapeConstructor and BSOrientedBoxConstructor.
class BSShapeConstructor
{
  public:
    virtual ~BSShapeConstructor();
};
class BSOrientedBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool FUN_141d048a0(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 start, end;
    float halfWidth, height;
    virtual bool FUN_141d04cf0(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
};

bool BSOrientedBoxConstructor::FUN_141d048a0(ShapePoints &points, void *, ShapeIndices &indices) const
{
    points.setSize(8);
    indices.setSize(36);
    NiPoint3 up(0.0f, 0.0f, 1.0f);
    NiPoint3 side = (start - end).cross(up);
    side.z = 0.0f;
    side.unitize();
    side = side * halfWidth;
    NiPoint3 lift(0.0f, 0.0f, height);
    points[0] = end - side + lift;
    points[1] = end + side + lift;
    points[2] = end - side;
    points[3] = end + side;
    points[4] = start - side + lift;
    points[5] = start + side + lift;
    points[6] = start - side;
    points[7] = start + side;

    indices[0] = 4;
    indices[1] = 6;
    indices[2] = 0;
    indices[3] = 0;
    indices[4] = 6;
    indices[5] = 2;

    indices[6] = 1;
    indices[7] = 3;
    indices[8] = 5;
    indices[9] = 5;
    indices[10] = 3;
    indices[11] = 7;

    indices[12] = 5;
    indices[13] = 7;
    indices[14] = 4;
    indices[15] = 4;
    indices[16] = 7;
    indices[17] = 6;

    indices[18] = 0;
    indices[19] = 2;
    indices[20] = 1;
    indices[21] = 1;
    indices[22] = 2;
    indices[23] = 3;

    indices[24] = 5;
    indices[25] = 4;
    indices[26] = 1;
    indices[27] = 1;
    indices[28] = 4;
    indices[29] = 0;

    indices[30] = 6;
    indices[31] = 7;
    indices[32] = 2;
    indices[33] = 2;
    indices[34] = 7;
    indices[35] = 3;
    return true;
}
}   // namespace f4m_141d048a0

// @f4 0x141d04cf0
namespace f4m_141d04cf0 {
struct NiPoint3
{
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    NiPoint3 &operator=(const NiPoint3 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3 &v) const
    {
        return NiPoint3(x - v.x, y - v.y, z - v.z);
    }
    NiPoint3 operator+(const NiPoint3 &v) const
    {
        return NiPoint3(x + v.x, y + v.y, z + v.z);
    }
    NiPoint3 operator*(float s) const
    {
        return NiPoint3(x * s, y * s, z * s);
    }
    float dot(const NiPoint3 &v) const
    {
        return x * v.x + y * v.y + z * v.z;
    }
    NiPoint3 cross(const NiPoint3 &v) const
    {
        return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
    }
    float unitize()
    {
        float length = sqrtf(dot(*this));
        if (length > 1.0e-6f)
        {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        }
        else
        {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

class ScrapHeap;
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase
{
    T &operator[](unsigned i)
    {
        return static_cast<T *>(this->data)[i];
    }
    void setSize(unsigned count)
    {
        if (size != count && count > this->capacity)
        {
            bool resized;
            if (this->capacity == 0)
                resized = this->Allocate(count, sizeof(T));
            else
                resized = this->Reallocate(count, size, 0, 0, sizeof(T));
            if (!resized)
                return;
        }
        size = count;
    }
};

typedef BSTArray<NiPoint3, BSScrapArrayAllocator> ShapePoints;
typedef BSTArray<unsigned short, BSScrapArrayAllocator> ShapeIndices;
typedef BSTArray<bool, BSScrapArrayAllocator> ShapeEdges;

// src: RTTI for BSShapeConstructor and BSOrientedBoxConstructor.
class BSShapeConstructor
{
  public:
    virtual ~BSShapeConstructor();
};
class BSOrientedBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool FUN_141d048a0(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 start, end;
    float halfWidth, height;
    virtual bool FUN_141d04cf0(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
};

bool BSOrientedBoxConstructor::FUN_141d04cf0(ShapePoints &points, void *, ShapeEdges &edges) const
{
    NiPoint3 up(0.0f, 0.0f, 1.0f);
    NiPoint3 side = (start - end).cross(up);
    side.z = 0.0f;
    side.unitize();
    side = side * halfWidth;
    NiPoint3 lift(0.0f, 0.0f, height);
    points.setSize(16);
    edges.setSize(16);

    // Trace the top and bottom outlines, then the remaining vertical edges.
    points[0] = start + side + lift;
    points[1] = end + side + lift;
    points[2] = end - side + lift;
    points[3] = start - side + lift;
    points[4] = points[0];
    points[5] = start + side;
    points[6] = start - side;
    points[7] = end - side;
    points[8] = end + side;
    points[9] = points[5];
    points[10] = points[3];
    points[11] = points[6];
    points[12] = points[1];
    points[13] = points[8];
    points[14] = points[2];
    points[15] = points[7];

    edges[0] = true;
    edges[1] = true;
    edges[2] = true;
    edges[3] = true;
    edges[4] = true;
    edges[5] = true;
    edges[6] = true;
    edges[7] = true;
    edges[8] = true;
    edges[9] = false;
    edges[10] = true;
    edges[11] = false;
    edges[12] = true;
    edges[13] = false;
    edges[14] = true;
    edges[15] = false;
    return true;
}
}   // namespace f4m_141d04cf0
