// src/f4staging/f4blk_1428e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stddef.h>
#include <string.h>

// @f4 0x1428efb40
namespace f4m_1428efb40 {
struct Point2i {
  int x, y;
  __m128i vector() const { return _mm_setr_epi32(x, y, 0, 0); }
};

struct Int4 {
  int x, y, z, w;
  Int4() : x(0), y(0), z(0), w(0) {}
};

static inline __m128i selectLanes(const __m128i &mask, const __m128i &yes,
                                  const __m128i &no) {
  return _mm_or_si128(_mm_andnot_si128(mask, no), _mm_and_si128(yes, mask));
}
static inline __m128i minLanes(__m128i a, __m128i b) {
  return selectLanes(_mm_cmpgt_epi32(a, b), b, a);
}
static inline __m128i maxLanes(__m128i a, __m128i b) {
  return selectLanes(_mm_cmpgt_epi32(a, b), a, b);
}

struct Bounds2i {
  Point2i low, high;
  void set(const __m128i &lower, const __m128i &upper) {
    Int4 lowerLanes, upperLanes;
    _mm_storeu_si128(reinterpret_cast<__m128i *>(&upperLanes), upper);
    _mm_storeu_si128(reinterpret_cast<__m128i *>(&lowerLanes), lower);
    Point2i highPoint = {upperLanes.x, upperLanes.y};
    Point2i lowPoint = {lowerLanes.x, lowerLanes.y};
    low = lowPoint;
    high = highPoint;
  }
};

struct TaggedRect {
  int group, layer;
  Bounds2i bounds;
  int next;
  bool matches(int wantedGroup, int wantedLayer) const {
    return group == wantedGroup && layer == wantedLayer;
  }
};

struct RectList {
  void *allocator;
  TaggedRect *entries;
  int capacity, count;

  TaggedRect &linked(int link) {
    return entries[static_cast<ptrdiff_t>(link) - 1];
  }
};

bool FUN_1428f2000(RectList *, const TaggedRect &);

// src: list traversal, two tag comparisons and the union of overlapping bounds
void MergeLinkedRectangles(RectList &list, int &head, int stop, int group,
                           int layer, __m128i &low, __m128i &high) {
  int index = head;
  while (index != stop) {
    if (list.linked(index).matches(group, layer)) {
      const Bounds2i &rect = list.entries[index - 1].bounds;
      __m128i entryLow = rect.low.vector(), entryHigh = rect.high.vector();
      __m128i left = maxLanes(low, entryLow), right = minLanes(high, entryHigh);
      if (!_mm_movemask_epi8(_mm_cmpgt_epi32(left, right))) {
        low = minLanes(low, entryLow);
        high = maxLanes(high, entryHigh);
        break;
      }
    }
    index = list.linked(index).next;
  }
  if (index == stop) {
    TaggedRect entry;
    entry.group = group;
    entry.layer = layer;
    entry.bounds.set(low, high);
    entry.next = head;
    FUN_1428f2000(&list, entry);
    head = list.count;
    return;
  }
  list.entries[index - 1].bounds.set(low, high);
  // Restart at the head after a merge. The enlarged bounds can reach an earlier
  // entry.
  bool merged;
  do {
    merged = false;
    int *link = &head;
    while (*link != stop) {
      int other = *link;
      if (index != other && list.linked(other).matches(group, layer)) {
        const Bounds2i &rect = list.entries[other - 1].bounds;
        __m128i entryLow = rect.low.vector(), entryHigh = rect.high.vector();
        __m128i left = maxLanes(low, entryLow),
                right = minLanes(high, entryHigh);
        if (!_mm_movemask_epi8(_mm_cmpgt_epi32(left, right))) {
          low = minLanes(low, entryLow);
          high = maxLanes(high, entryHigh);
          list.entries[index - 1].bounds.set(low, high);
          *link = list.linked(other).next;
          merged = true;
          break;
        }
      }
      link = &list.entries[other - 1].next;
    }
  } while (merged);
}
}   // namespace f4m_1428efb40

// @f4 0x1428eff80
namespace f4m_1428eff80 {
struct CellPortalRange {
    int first, count;
};
struct PackedPortal {
    unsigned target, flags, low, high;
};
struct PortalLink {
    unsigned target, flags, lowX, highX, lowY, highY;
    int next;
};
struct PortalTile {
    char header[0x7c];
    int cellCount;
};
struct TileOffsets {
    unsigned header[5], cellPortals, packedPortals, end;
};
struct WriteBlock {
    unsigned char *start, *cursor, *end;
};
struct SectionOffsets {
    int start, cursor;
};
struct PortalWriter {
    void *allocator;
    SectionOffsets sections[16];
    int section;
    bool pending;
    char state[11];
    WriteBlock *blocks;
    int capacity, blockCount;

    void *allocate(size_t bytes, unsigned &offset) {
        unsigned size = (static_cast<unsigned>(bytes) + 15) & ~15u;
        WriteBlock &block = blocks[blockCount - 1];
        void *result = block.cursor;
        memset(result, 0, size);
        block.cursor += size;
        offset = sections[section].cursor - sections[section].start;
        sections[section].cursor += size;
        return result;
    }
};
struct PortalBuild {
    char header[0x58];
    PortalTile **tiles;
    char tileInfo[0x128];
    PortalLink *links;
    int capacity, linkCount;
    char linkInfo[8];
    int *heads;
    char headInfo[8];
    PortalWriter writer;
    TileOffsets *offsets;
    char outputInfo[8];
    int error;
};
extern bool FUN_1428f2dd0(PortalWriter *, size_t, unsigned);

bool FUN_1428eff80(PortalBuild *build, int tile) {
    if (!build->linkCount)
        return true;
    size_t cellBytes = sizeof(CellPortalRange) * build->tiles[tile]->cellCount;
    size_t portalBytes = sizeof(PackedPortal) * build->linkCount;
    if (!FUN_1428f2dd0(&build->writer, cellBytes + portalBytes + 32, 65536)) {
        build->error = 1;
        return false;
    }
    CellPortalRange *ranges = static_cast<CellPortalRange *>(
        build->writer.allocate(cellBytes, build->offsets[tile].cellPortals));
    PackedPortal *portals = static_cast<PackedPortal *>(
        build->writer.allocate(portalBytes, build->offsets[tile].packedPortals));
    build->writer.pending = false;
    int count = 0;
    for (int i = 0; i < build->tiles[tile]->cellCount; ++i) {
        int start = count;
        int index = build->heads[i];
        while (index) {
            --index;
            const PortalLink &link = build->links[index];
            PackedPortal record;
            record.high = (link.highX << 16) | link.highY;
            record.target = link.target;
            record.low = (link.lowX << 16) | link.lowY;
            record.flags = link.flags;
            portals[count] = record;
            index = build->links[index].next;
            ++count;
        }
        ranges[i].first = start;
        ranges[i].count = count - start;
    }
    return true;
}
}   // namespace f4m_1428eff80
