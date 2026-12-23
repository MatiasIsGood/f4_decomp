// src/f4staging/f4blk_1428f0000_e_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x1428fee30
namespace f4m_1428fee30 {
namespace Umbra {
template <class T> inline const T &maximum(const T &a, const T &b) {
  return a >= b ? a : b;
}
template <class T> inline const T &minimum(const T &a, const T &b) {
  return a <= b ? a : b;
}
typedef void (*IndexCallback)(void *);
extern void FUN_1428fe4b0(void *);
extern void FUN_1428fea10(void *);
extern void FUN_142937244(void *, size_t, int, IndexCallback, IndexCallback);
extern void FUN_1429372a8(void *, size_t, int, IndexCallback);

namespace DAT_1428fe4b0 {
struct Base {
  void *buffer;
  struct Entry {
    int depth, index;
  } *entry;
  int previous;
  Base();
};
} // namespace DAT_1428fe4b0
namespace DAT_1428fea10 {
struct SavedIndex : public DAT_1428fe4b0::Base {
  using DAT_1428fe4b0::Base::Base;
  ~SavedIndex();
};
} // namespace DAT_1428fea10
struct DepthBufferAccess {
  typedef DAT_1428fea10::SavedIndex SavedIndex;
  const void *context;
  const __m128 *buffer;
  float maxDepth;
  bool writable;
  SavedIndex entries[2];
  DepthBufferAccess() : context(0), buffer(0), maxDepth(1.0f) {
    // Q14: Keep the constructor cleanup path explicit without changing the normal body.
    if (false)
      FUN_142937244(entries, sizeof(SavedIndex), 2, FUN_1428fe4b0,
                    FUN_1428fea10);
  }
  void reset() { entries[0].buffer = 0; }
  void bind(const __m128 *data) {
    buffer = data;
    writable = false;
  }
  ~DepthBufferAccess() {
    // Q14: Keep the cleanup path explicit without changing the normal body.
    if (false)
      FUN_1429372a8(entries, sizeof(SavedIndex), 2, FUN_1428fea10);
  }
};
struct Rect {
  int left, top, right, bottom;
  Rect(const Rect &r)
      : left(r.left), top(r.top), right(r.right), bottom(r.bottom) {}
  void include(const Rect &other) {
    left = minimum(left, other.left);
    top = minimum(top, other.top);
    right = maximum(right, other.right);
    bottom = maximum(bottom, other.bottom);
  }
};
class ImpOcclusionBuffer;
extern void FUN_1428fcfd0(ImpOcclusionBuffer *, const Rect &);

struct DepthIterator {
  char *row;
  char *endRow;
  __m128 *tile;
  int firstTile, tilesMinusOne, left;
  DepthIterator(const __m128 *data, int x, int y, int right, int bottom) {
    bottom -= y;
    char *start =
        reinterpret_cast<char *>(const_cast<__m128 *>(data)) + y * 1024;
    endRow = start + bottom * 1024;
    row = start;
    firstTile = x * 64;
    tilesMinusOne = (right - x) / 2 - 1;
    left = tilesMinusOne;
    tile = reinterpret_cast<__m128 *>(row + firstTile);
  }

  struct DepthQuad {
    __m128 depths;
    explicit DepthQuad(__m128 v) : depths(v) {}
    __m128 values() const { return depths; }
    void store(__m128 *out) const { *out = values(); }
    DepthQuad maximum(const DepthQuad &other) const {
      return DepthQuad(_mm_max_ps(values(), other.values()));
    }
  };
  // Each tile covers two adjacent four-by-four blocks.
  struct Block {
    __m128 values[4];
    __m128 *row(int y) { return values + y; }
  };
  __m128 *data() const { return tile; }
  Block *blocks() const { return reinterpret_cast<Block *>(data()); }
  template <int i> Block &block() const { return blocks()[i / 4]; }
  template <int i> __m128 *pixels() const { return block<i>().row(i % 4); }
  template <int i> DepthQuad load() const { return DepthQuad(*pixels<i>()); }
  template <int i> void store(const DepthQuad &q) const {
    q.store(pixels<i>());
  }
  template <int i> void merge(const DepthIterator &other) {
    store<i>(load<i>().maximum(other.load<i>()));
  }

  bool done() const { return left == 0 && row >= endRow; }
  void advance() {
    if (!left) {
      row += 1024;
      if (row < endRow) {
        tile = reinterpret_cast<__m128 *>(row + firstTile);
        left = tilesMinusOne;
      }
    } else {
      tile += 8;
      --left;
    }
  }
};

class ImpOcclusionBuffer {
  char camera[0x570];
  Rect m_scissor;
  char bufferState[16];
  void *m_buffer;
  int m_flags;
  float m_maxDepth;
  __m128 m_depth[16 * 16 * 4];

public:
  void combine(const ImpOcclusionBuffer &other);
};
// src: reasoned from the scissor and depth-buffer merge at 0x1428fee30
void ImpOcclusionBuffer::combine(const ImpOcclusionBuffer &other) {
  Rect source = other.m_scissor;
  if (other.m_maxDepth > m_maxDepth)
    m_maxDepth = other.m_maxDepth;
  Rect bounds = m_scissor;
  bounds.include(source);
  FUN_1428fcfd0(this, bounds);
  if (m_buffer && other.m_buffer) {
    DepthBufferAccess dst;
    dst.reset();
    DepthBufferAccess src;
    src.reset();
    dst.bind(m_depth);
    src.bind(other.m_depth);
    int bottom = source.bottom >> 2, right = source.right >> 2;
    int top = source.top >> 2, left = source.left >> 2;
    DepthIterator target(dst.buffer, left, top, right, bottom);
    DepthIterator input(src.buffer, left, top, right, bottom);
    while (true) {
      if (target.done())
        return;
      target.merge<0>(input);
      target.merge<1>(input);
      target.merge<2>(input);
      target.merge<3>(input);
      target.merge<4>(input);
      target.merge<5>(input);
      target.merge<6>(input);
      target.merge<7>(input);
      target.advance();
      input.advance();
    }
  }
}
} // namespace Umbra
}   // namespace f4m_1428fee30
