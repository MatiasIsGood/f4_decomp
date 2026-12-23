// src/f4staging/f4blk_142560000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <float.h>
#include <new>

// @f4 0x142567120
namespace f4m_142567120 {
extern void FUN_141b10d00(BSTArrayBase* array);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

template <class T, unsigned Count>
class BSTSmallArray {
    unsigned capacity;
    union {
        T* heap;
        unsigned char local[Count * sizeof(T)];
    };
    BSTArrayBase elements;
public:
    BSTSmallArray() : capacity(0x80000000u) { FUN_141b10d00(&elements); }
};

namespace VelocityObstacle {
    struct Polygon {
        NiPoint3 BoundsMin, BoundsMax;
        BSTSmallArray<NiPoint3, 10> Vertices;
        Polygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
                    BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    };
    struct ObstaclePolygon {
        Polygon PolygonData;
        enum VO_TYPE { DefaultType = 1 } eType;
        ObstaclePolygon() : eType(DefaultType) {}
    };
}

class ScrapHeap;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x142567120
void BSTArray<VelocityObstacle::ObstaclePolygon, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef VelocityObstacle::ObstaclePolygon Item;
    Item* next = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Item;
}
}   // namespace f4m_142567120

// @f4 0x1425671c0
namespace f4m_1425671c0 {
extern void FUN_141b10d00(BSTArrayBase* array);

struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};

template <class T, unsigned Count>
class BSTSmallArray {
    unsigned capacity;
    union {
        T* heap;
        unsigned char local[Count * sizeof(T)];
    };
    BSTArrayBase elements;
public:
    BSTSmallArray() : capacity(0x80000000u) { FUN_141b10d00(&elements); }
};

namespace VelocityObstacle {
    struct Polygon {
        NiPoint3 BoundsMin, BoundsMax;
        BSTSmallArray<NiPoint3, 10> Vertices;
        Polygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
                    BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX) {}
    };
    struct ObstaclePolygon {
        Polygon PolygonData;
        enum VO_TYPE { DefaultType = 1 } eType;
        ObstaclePolygon() : eType(DefaultType) {}
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1425671c0
void BSTArray<VelocityObstacle::ObstaclePolygon, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef VelocityObstacle::ObstaclePolygon Item;
    Item* next = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Item;
}
}   // namespace f4m_1425671c0
