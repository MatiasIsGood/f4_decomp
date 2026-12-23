// src/f4staging/f4blk_141d00000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x141d04270
namespace f4m_141d04270 {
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

// src: RTTI for BSBoxConstructor.
class BSBoxConstructor
{
  public:
    virtual ~BSBoxConstructor();
    virtual bool FUN_141d04270(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    NiPoint3 dimensions;
};

bool BSBoxConstructor::FUN_141d04270(ShapePoints &points, void *, ShapeIndices &indices) const
{
    const float x = dimensions.x * 0.5f;
    const float y = dimensions.y * 0.5f;
    const float z = dimensions.z * 0.5f;
    points.setSize(8);
    indices.setSize(36);
    points[0] = NiPoint3(-x, y, z);
    points[1] = NiPoint3(x, y, z);
    points[2] = NiPoint3(x, -y, z);
    points[3] = NiPoint3(-x, -y, z);
    points[4] = NiPoint3(-x, y, -z);
    points[5] = NiPoint3(x, y, -z);
    points[6] = NiPoint3(x, -y, -z);
    points[7] = NiPoint3(-x, -y, -z);

    indices[0] = 0;
    indices[1] = 2;
    indices[2] = 1;
    indices[3] = 0;
    indices[4] = 3;
    indices[5] = 2;

    indices[6] = 0;
    indices[7] = 7;
    indices[8] = 3;
    indices[9] = 0;
    indices[10] = 4;
    indices[11] = 7;

    indices[12] = 1;
    indices[13] = 4;
    indices[14] = 0;
    indices[15] = 1;
    indices[16] = 5;
    indices[17] = 4;

    indices[18] = 2;
    indices[19] = 5;
    indices[20] = 1;
    indices[21] = 2;
    indices[22] = 6;
    indices[23] = 5;

    indices[24] = 3;
    indices[25] = 6;
    indices[26] = 2;
    indices[27] = 3;
    indices[28] = 7;
    indices[29] = 6;

    indices[30] = 4;
    indices[31] = 6;
    indices[32] = 7;
    indices[33] = 4;
    indices[34] = 5;
    indices[35] = 6;
    return true;
}
}   // namespace f4m_141d04270

// @f4 0x141d04580
namespace f4m_141d04580 {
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

// src: RTTI for BSBoxConstructor and BSShapeConstructor.
class BSShapeConstructor
{
  public:
    virtual ~BSShapeConstructor();
};
class BSBoxConstructor : public BSShapeConstructor
{
  public:
    virtual bool FUN_141d04270(ShapePoints &points, void *attributes, ShapeIndices &indices) const;
    virtual bool FUN_141d04580(ShapePoints &points, void *attributes, ShapeEdges &edges) const;
    NiPoint3 dimensions;
};

bool BSBoxConstructor::FUN_141d04580(ShapePoints &points, void *, ShapeEdges &edges) const
{
    const float x = dimensions.x * 0.5f;
    const float y = dimensions.y * 0.5f;
    const float z = dimensions.z * 0.5f;
    points.setSize(16);
    edges.setSize(16);

    points[0] = NiPoint3(-x, y, z);
    points[1] = NiPoint3(x, y, z);
    points[2] = NiPoint3(x, -y, z);
    points[3] = NiPoint3(-x, -y, z);
    points[4] = points[0];
    points[5] = NiPoint3(-x, y, -z);
    points[6] = NiPoint3(-x, -y, -z);
    points[7] = NiPoint3(x, -y, -z);
    points[8] = NiPoint3(x, y, -z);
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
}   // namespace f4m_141d04580
