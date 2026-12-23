// src/f4staging/f4blk_141cc0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141ccc190
namespace f4m_141ccc190 {
class NiBound {
  public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class BSCompoundFrustum {
  public:
    char frustumData[0xcc];
    bool bSkipViewFrustum;
    bool Process(const NiBound &);
};
class NiAVObject;
extern const __m128 DAT_142c5af10, DAT_142c48f60, DAT_142e31130;
extern const __m128i DAT_142e31140;
struct WidePlane {
    __m128 x, y, z, w;
};
struct Bounds4 {
    __m128 x, y, z, radius;

    explicit Bounds4(const __m128 *rows)
        : x(rows[0]), y(rows[1]), z(rows[2]), radius(rows[3]) {}
    Bounds4(__m128 a, __m128 b, __m128 c, __m128 d) : x(a), y(b), z(c), radius(d) {}
    void UnpackTo(NiBound (&bounds)[4]) const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        _mm_store_ps(&bounds[0].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0x88));
        _mm_store_ps(&bounds[1].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
        _mm_store_ps(&bounds[2].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
        _mm_store_ps(&bounds[3].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0xdd));
    }
    void Store(NiBound (&out)[4]) const {
        _mm_store_ps(&out[0].m_kCenter.x, x);
        _mm_store_ps(&out[1].m_kCenter.x, y);
        _mm_store_ps(&out[2].m_kCenter.x, z);
        _mm_store_ps(&out[3].m_kCenter.x, radius);
    }
    Bounds4 Unpack() const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        __m128 first = _mm_shuffle_ps(xyLow, zwLow, 0x88);
        __m128 second = _mm_shuffle_ps(xyLow, zwLow, 0xdd);
        __m128 third = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        __m128 fourth = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return Bounds4(first, second, third, fourth);
    }
};
struct Visibility4 {
    union {
        float packedVisibility;
        unsigned char lane[4];
    };
    void Store(__m128 v) {
        v = _mm_min_ps(_mm_max_ps(v, DAT_142c5af10), DAT_142c48f60);
        __m128i bits =
            _mm_and_si128(_mm_cvttps_epi32(_mm_mul_ps(v, DAT_142e31130)), DAT_142e31140);
        __m128i pairs = _mm_or_si128(_mm_shuffle_epi32(bits, 0xee), bits);
        __m128i odds = _mm_shuffle_epi32(pairs, 0x55);
        __m128i packed = _mm_or_si128(_mm_add_epi32(odds, odds), pairs);
        _mm_store_ss(&packedVisibility, _mm_castsi128_ps(packed));
    }
};
class BSCuller {
    struct GeometryFlags {
        // Keep the full packed visibility byte when merging the previous result.
        unsigned char bCullResults;
        bool bAlwaysRender, bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas;
    };
    // Each aligned plane or sphere row contains four floats loaded together.
    __m128 kPlanes[6], fpSphereBounds[512];
    NiAVObject *pObject[512];
    GeometryFlags pFlags[512];
    BSCompoundFrustum *pCompoundFrustum;
    unsigned uiSize;
    bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas, bIgnorePrecull;

    unsigned NeedsTest(unsigned i) const {
        return !(pFlags[i].bCullResults | static_cast<unsigned char>(pFlags[i].bAlwaysRender));
    }
    // The low bit forces evaluation. The next four bits select individual bounds.
    __forceinline unsigned BatchMask(unsigned i, bool usePrevious) const {
        unsigned mask = NeedsTest(i + 3);
        mask = (mask << 1) | NeedsTest(i + 2);
        mask = (mask << 1) | NeedsTest(i + 1);
        mask = (mask << 1) | NeedsTest(i);
        return (mask << 1) | !usePrevious;
    }
    void ProcessCompoundFrustum(bool abUsePreviousResults);
};

// src: PC_PDB_2019 0x141ccc190
void BSCuller::ProcessCompoundFrustum(bool abUsePreviousResults) {
    if (pCompoundFrustum->bSkipViewFrustum) {
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                __declspec(align(16)) NiBound kbounds[4];
                Bounds4(fpSphereBounds + i).UnpackTo(kbounds);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if (mask & 1)
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults |=
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    } else {
        const __m128 zero = DAT_142c5af10, one = DAT_142c48f60;
        __m128 planes[6];
        for (unsigned p = 0; p < 6; ++p)
            planes[p] = kPlanes[p];
        WidePlane wideplanes[6];
        for (unsigned p = 0; p < 6; ++p) {
            __m128 plane = planes[p];
            wideplanes[p].x = _mm_shuffle_ps(plane, plane, 0x00);
            wideplanes[p].y = _mm_shuffle_ps(plane, plane, 0x55);
            wideplanes[p].z = _mm_shuffle_ps(plane, plane, 0xaa);
            wideplanes[p].w = _mm_shuffle_ps(plane, plane, 0xff);
        }
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                const Bounds4 group(fpSphereBounds + i);
                __m128 visible = one;
                for (unsigned p = 0; p < 6; ++p) {
                    __m128 x = wideplanes[p].x;
                    __m128 y = wideplanes[p].y;
                    __m128 z = wideplanes[p].z;
                    __m128 dist = _mm_mul_ps(group.y, y);
                    dist = _mm_add_ps(_mm_mul_ps(group.x, x), dist);
                    dist = _mm_add_ps(_mm_mul_ps(group.z, z), dist);
                    dist = _mm_add_ps(_mm_sub_ps(dist, wideplanes[p].w), group.radius);
                    __m128 inside = _mm_cmpge_ps(dist, zero);
                    visible = _mm_mul_ps(visible, _mm_or_ps(_mm_and_ps(inside, one),
                                                            _mm_andnot_ps(inside, zero)));
                }
                __declspec(align(16)) NiBound kbounds[4];
                group.Unpack().Store(kbounds);
                Visibility4 btempresult;
                btempresult.Store(visible);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if ((mask & 1) && btempresult.lane[j])
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults =
                            btempresult.lane[j] |
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    }
}
}   // namespace f4m_141ccc190

// @f4 0x141ccc7d0
namespace f4m_141ccc7d0 {
void FUN_141cd1710(void*, unsigned char);

void FUN_141ccc7d0(void* first)
{
    FUN_141cd1710(first, 1);
}
}   // namespace f4m_141ccc7d0

// @f4 0x141ccc7e0
namespace f4m_141ccc7e0 {
struct FrustumPlanesRaw {
    float planes[6][4];
};

struct FrustumPlanes {
    __m128 planes[6];
};

__declspec(align(16)) struct RenderBatch {
    FrustumPlanes frustum;
    uint8_t batchData[0x3a70 - sizeof(FrustumPlanes)];
};

template <class T, size_t ChunkCapacity>
struct ChunkedList {
    struct Chunk {
        T items[ChunkCapacity];
        Chunk* next;
    };

    struct Iterator {
        T* cur;
        Chunk* chunk;

        Iterator() : cur(0), chunk(0) {}
        Iterator(Chunk* c, T* p) : cur(c ? p : 0), chunk(c) {}

        T* operator->() const { return cur; }

        Iterator& operator++() {
            ++cur;
            if (cur >= chunk->items + ChunkCapacity) {
                chunk = chunk->next;
                if (chunk) {
                    cur = chunk->items;
                }
            }
            return *this;
        }

        bool operator!=(const Iterator& rhs) const {
            return cur != rhs.cur;
        }
    };

    Chunk* firstChunk;
    uint64_t chunkCount;
    Chunk* lastChunk;
    uint64_t capacity;
    T* endPtr;
    T* beginPtr;
    uint64_t count;

    Iterator End() const {
        T* p = endPtr;
        if (lastChunk && p >= lastChunk->items + ChunkCapacity) {
            Chunk* next = lastChunk->next;
            if (next) {
                p = next->items;
            }
        }
        Iterator it;
        it.cur = p;
        it.chunk = 0;
        return it;
    }

    Iterator Begin() const {
        return (beginPtr == endPtr) ? End() : Iterator(firstChunk, beginPtr);
    }
};

struct BatchGroup {
    ChunkedList<RenderBatch, 1> batches;
    uint64_t userData;
};

struct FrustumBatchSet {
    FrustumPlanes frustum;
    ChunkedList<BatchGroup, 16> groups;
    BatchGroup primaryBatches;
    BatchGroup secondaryBatches;
    ChunkedList<RenderBatch, 1> tertiaryBatches;

    void FUN_141ccc7e0(const FrustumPlanesRaw* src);
};

void FrustumBatchSet::FUN_141ccc7e0(const FrustumPlanesRaw* src) {
    const float (*s)[4] = src->planes;
    __m128* d = frustum.planes;
    size_t n = 6;
    do {
        *d = _mm_loadu_ps(*s);
        ++s;
        ++d;
    } while (--n != 0);

    for (ChunkedList<RenderBatch, 1>::Iterator it = primaryBatches.batches.Begin(), end = primaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = secondaryBatches.batches.Begin(), end = secondaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<BatchGroup, 16>::Iterator group = groups.Begin(), groupEnd = groups.End();
         group != groupEnd; ++group) {
        for (ChunkedList<RenderBatch, 1>::Iterator it = group->batches.Begin(), end = group->batches.End();
             it != end; ++it) {
            const __m128* ps = frustum.planes;
            __m128* pd = it->frustum.planes;
            size_t count = 6;
            do {
                *pd = *ps;
                ++ps;
                ++pd;
            } while (--count != 0);
        }
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = tertiaryBatches.Begin(), end = tertiaryBatches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }
}
}   // namespace f4m_141ccc7e0

// @f4 0x141cccc30
namespace f4m_141cccc30 {
struct NiBound {
  float x, y, z, radius;
};
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x138 - 0x110];
  void *geometry;
  unsigned char renderState[0x18];
  unsigned char type;
};
struct CullFlags {
  unsigned char result, flagged, first, second, third;
};
struct __declspec(align(16)) Plane {
  float cells[4];
  Plane &operator=(const Plane &p) {
    _mm_store_ps(cells, _mm_load_ps(p.cells));
    return *this;
  }
};
struct PlaneSet {
  Plane data[6];
};
struct CullingWork {
  PlaneSet planes;
  float bounds[2048];
  NiAVObject *objects[512];
  CullFlags entries[512];
  void *context;
  unsigned count;
  unsigned char first, second, third;
  bool skipOverride;
  void beginGroup(bool marked) {
    first = 1;
    third = marked;
  }
};

extern int FUN_141ccb940(CullingWork *, NiAVObject *, const NiBound &, int);
struct BatchPool {
  char state[0x38];
};
extern CullingWork *FUN_14064b100(BatchPool *);
struct WorkQueue {
  BatchPool pool;
  CullingWork *current;
};
struct CullManager {
  PlaneSet planes;
  unsigned char state[0x38];
  WorkQueue objects;
  unsigned char queueState[0x40];
  WorkQueue geometry;
  void *context;
  unsigned char options[10];
  bool skipOverride;
};

void FUN_141cccc30(CullManager *manager, NiAVObject *object,
                   const NiBound &bound, unsigned flags) {
  BSGeometry *geometry = object->IsGeometry();
  if (geometry) {
    bool start = (flags & 4) != 0;
    bool end = (flags & 8) != 0;
    bool marked = (flags & 16) != 0;
    if (!(flags & 1) && geometry->geometry) {
      if (manager->geometry.current->count >= 512) {
        manager->geometry.current = FUN_14064b100(&manager->geometry.pool);
        manager->geometry.current->skipOverride = manager->skipOverride;
        manager->geometry.current->planes = manager->planes;
        manager->geometry.current->context = manager->context;
      }
      if (start) {
        manager->geometry.current->beginGroup(marked);
      }
      FUN_141ccb940(manager->geometry.current, object, bound, -1);
    } else if (start) {
      manager->geometry.current->beginGroup(marked);
    }
    if (end) {
      CullingWork *work = manager->geometry.current;
      if (work->first) {
        work->first = 0;
        work->third = 0;
      } else {
        work->second = 1;
      }
    }
  } else {
    if (manager->objects.current->count >= 512) {
      manager->objects.current = FUN_14064b100(&manager->objects.pool);
      manager->objects.current->skipOverride = manager->skipOverride;
      manager->objects.current->planes = manager->planes;
      manager->objects.current->context = manager->context;
    }
    FUN_141ccb940(manager->objects.current, object, bound, -1);
  }
}
}   // namespace f4m_141cccc30

// @f4 0x141ccce70
namespace f4m_141ccce70 {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};
class BSCompoundFrustum {
public:
  char pad[0xc4];
  uint32_t uiPlaneCount;
};
class BSCuller {
public:
  CullingPlanes kPlanes;
  char pad[0x3a60 - sizeof(CullingPlanes)];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  char pad2[3];
  bool bIgnorePrecull;
};
class BSCullingGroup;

struct CullerArenaAlloc {};
struct SubGroupAlloc {};

extern void FUN_141cd1710(void *self, bool abFreeMemory);
inline void Destroy(BSCuller *) {}
struct SubGroup;
inline void Destroy(SubGroup *);

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->items + N) {
        page = page->next;
        if (page)
          cur = page->items;
      }
    }
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;

  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else {
      pBegin = n->items;
    }
    head->next = freePages;
    freePages = head;
    head = n;
  }
  T *EndCursor() {
    T *e = pEnd;
    if (tail && e >= tail->items + N) {
      Page *n = tail->next;
      if (n)
        e = n->items;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head);
  }
  __forceinline void Clear() {
    for (; size; --size) {
      Destroy(pBegin);
      ++pBegin;
      if (pBegin >= head->items + N)
        PopPage();
    }
    while (head)
      PopPage();
    next = &head;
    tail = 0;
    pEnd = 0;
    pBegin = 0;
  }
};

struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  char pad[8];
};

inline void Destroy(SubGroup *g) { FUN_141cd1710(&g->kCullers, true); }
extern BSCuller *FUN_14064b100(void *self);
extern bool FUN_142809e30();
extern void FUN_141ccc190(BSCuller *self, bool abUsePreviousResults);
extern void FUN_141ccbdd0(BSCuller *self, bool abUsePreviousResults);
extern void FUN_141ccdac0(BSCullingGroup *self, BSCuller &arNodeCuller,
                          void *apSubGroup);

class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const void *pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void Process(bool abFirstStageOnly);
};

inline void ProcessCuller(BSCuller &c) {
  if (c.uiCount > 0) {
    if (!FUN_142809e30() || c.bIgnorePrecull) {
      if (c.pCompoundFrustum && c.pCompoundFrustum->uiPlaneCount)
        FUN_141ccc190(&c, false);
      else
        FUN_141ccbdd0(&c, false);
    }
  }
}

// src: PC_PDB_2019 0x141ccce70
void BSCullingGroup::Process(bool abFirstStageOnly) {
  if (!bUseExistingVis) {
    if (kP1GeomCuller.size) {
      kP1GeomCuller.Clear();
      pCurP1 = FUN_14064b100(&kP1GeomCuller);
      pCurP1->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCurP1->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCurP1->pCompoundFrustum = pCompoundFrustum;
    }
    kP1SubGroupA.Clear();
    for (BSCuller &c : kNodeCuller) {
      ProcessCuller(c);
      FUN_141ccdac0(this, c, 0);
    }
  }
  if (!abFirstStageOnly) {
    for (BSCuller &c : kP2GeomCuller)
      ProcessCuller(c);
    for (BSCuller &c : kP1GeomCuller)
      ProcessCuller(c);
    for (SubGroup &g : kP1SubGroupA)
      for (BSCuller &c : g.kCullers)
        ProcessCuller(c);
  }
}
}   // namespace f4m_141ccce70
