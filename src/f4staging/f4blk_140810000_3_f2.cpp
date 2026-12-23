// src/f4staging/f4blk_140810000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140813560
namespace f4m_140813560 {
struct BSFixedString {
  const void *entry;
  BSFixedString() { FUN_141b41ca0(); }
  ~BSFixedString() { FUN_141b41e60(); }
  void FUN_141b41ca0();
  void FUN_141b41e60();
  void FUN_141b41ed0(const BSFixedString &) throw();
  BSFixedString &operator=(const BSFixedString &s) throw() {
    FUN_141b41ed0(s);
    return *this;
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  float dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float length() const { return sqrtf(dot(*this)); }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float distance(const NiPoint3 &p) const { return (*this - p).length(); }
};
struct __declspec(align(16)) NiMatrix3 {
  __m128 rows[3];
};
struct NiTransform;
extern const NiTransform DAT_145c08db0;

struct NiTransform {
  NiMatrix3 rotation;
  NiPoint3 translate;
  float scale;
  NiTransform(const NiTransform &other)
      : rotation(other.rotation), scale(1.0f) {
    _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
  }
};
struct Placement {
  NiTransform transform;
  unsigned group;
  BSFixedString name;
  Placement() : transform(DAT_145c08db0), group(0) {}
};
struct NamedPlacement {
  BSFixedString key;
  Placement value;
};
struct PlacementPage {
  NamedPlacement entries[32];
  PlacementPage *next;
};
struct PlacementIterator {
  NamedPlacement *position;
  PlacementPage *page;
  PlacementIterator(NamedPlacement *at, PlacementPage *owner)
      : position(at), page(owner) {}
  PlacementIterator(const PlacementIterator &i)
      : position(i.position), page(i.page) {}
  void operator++() {
    if (++position >= page->entries + 32) {
      page = page->next;
      if (page)
        position = page->entries;
    }
  }
};
struct PlacementList {
  PlacementPage *head, **link, *tail, *unused;
  NamedPlacement *endPosition, *first;
  PlacementIterator end() const {
    NamedPlacement *stop = endPosition;
    if (tail && stop >= tail->entries + 32 && tail->next)
      stop = tail->next->entries;
    return PlacementIterator(stop, 0);
  }
  PlacementIterator begin() const {
    return first == endPosition ? end()
                                : PlacementIterator(head ? first : 0, head);
  }
};
struct PlacementEntry {
  BSFixedString key;
  PlacementList *items;
  PlacementEntry *next;
};
extern void FUN_141b10830(unsigned *, const void *, unsigned) throw();
struct PlacementTable {
  unsigned storagePolicy, capacity, freeCount, lastFree;
  PlacementEntry *sentinel;
  void *storage;
  PlacementEntry *entries;
  bool findList(const BSFixedString &key, PlacementList *&list) const {
    unsigned hash;
    FUN_141b10830(&hash, key.entry, 0);
    PlacementEntry *found = 0;
    if (entries) {
      PlacementEntry *entry = &entries[(capacity - 1) & hash];
      if (entry && entry->next) {
        do {
          if (entry->key.entry == key.entry) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      list = found->items;
    return present;
  }
};
extern PlacementTable DAT_14374bb78;
static inline PlacementTable *GetPlacementTable() { return &DAT_14374bb78; }
bool FUN_140813560(const BSFixedString &key, const Placement &reference,
                   BSFixedString &result) {
  Placement fallback;
  PlacementList *placements;
  Placement *best = 0;
  PlacementTable *table = GetPlacementTable();
  if (table && table->findList(key, placements)) {
    PlacementList &list = *placements;
    for (PlacementIterator it = list.begin();
         it.position != list.end().position; ++it) {
      NamedPlacement &pair = *it.position;
      if (pair.value.group == reference.group && &pair.value != &reference) {
        if (!best) {
          best = &pair.value;
          result = pair.key;
        } else {
          float previousDistance =
              best->transform.translate.distance(reference.transform.translate);
          float candidateDistance = pair.value.transform.translate.distance(
              reference.transform.translate);
          if (candidateDistance > previousDistance) {
            best = &pair.value;
            result = pair.key;
          }
        }
      }
    }
  }
  return best != 0;
}
}   // namespace f4m_140813560
