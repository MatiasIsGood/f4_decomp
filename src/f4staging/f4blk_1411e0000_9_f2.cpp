// src/f4staging/f4blk_1411e0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1411e97a0
namespace f4m_1411e97a0 {
struct PathPosition {
    float x, y, z;
    bool operator==(const PathPosition &other) const {
        return x == other.x && y == other.y && z == other.z;
    }
};
struct PathTriangle {
    const void *navigation;
    unsigned short triangle;
};
struct PathLocation {
    PathTriangle surface;
    PathPosition position;
    unsigned char traversalData[12];

    bool operator==(const PathLocation &other) const {
        return surface.navigation == other.surface.navigation && surface.triangle == other.surface.triangle &&
               position == other.position;
    }
};
static_assert(sizeof(PathLocation) == 40, "path location layout");
struct PathLocations : BSTArrayHeapAllocator, BSTArrayBase {
    const PathLocation &operator[](unsigned index) const {
        return static_cast<const PathLocation *>(data)[index];
    }
};

// src: REASONED from the combat path caller and the location equality test.
unsigned FUN_1411e97a0(const PathLocations &locations, const PathLocation &key, unsigned start) {
    unsigned result = unsigned(-1);
    for (unsigned i = start; i < locations.size && result == unsigned(-1); ++i)
        if (locations[i] == key)
            result = i;
    return result;
}
}   // namespace f4m_1411e97a0
