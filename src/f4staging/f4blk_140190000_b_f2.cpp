// src/f4staging/f4blk_140190000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <stddef.h>

// @f4 0x14019b7b0
namespace f4m_14019b7b0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  float squaredLength() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sum;
  }
  NiPoint3 &operator*=(float f) {
    x *= f;
    y *= f;
    z *= f;
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  float rows[3][4];
  NiPoint3 apply(const NiPoint3 &v) const {
    float ox = v.x * rows[0][0];
    ox += v.y * rows[1][0];
    ox += v.z * rows[2][0];
    float oy = v.x * rows[0][1];
    oy += v.y * rows[1][1];
    oy += v.z * rows[2][1];
    float oz = v.x * rows[0][2];
    oz += v.y * rows[1][2];
    oz += v.z * rows[2][2];
    return NiPoint3(ox, oy, oz);
  }
};
struct TESObjectREFR {
  char formAndRotation[0xd0];
  NiPoint3 position;
  void FUN_140408790(NiMatrix3 &) const;
  float FUN_1403f8540() const;
};
struct ScrapStorage {
  void *heap;
  void *backing;
  unsigned capacity;
  ScrapStorage() : heap(0), backing(0), capacity(0) {}
  void *data() const { return backing; }
  void FUN_141b114b0();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
template <class T> struct ScrapArray : ScrapStorage {
  BSTArrayBase array;
  ScrapArray() { FUN_141b10d00(&array); }
  bool empty() const { return array.size == 0; }
  T *storage() const { return static_cast<T *>(data()); }
  struct Iterator {
    T *item;
    Iterator(T *p) : item(p) {}
    T &operator*() const { return *item; }
    Iterator &operator++() {
      ++item;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return item != other.item; }
  };
  Iterator begin() const { return empty() ? 0 : storage(); }
  Iterator end() const {
    return Iterator(empty() ? 0 : storage() + array.size);
  }
  ~ScrapArray() {
    if (backing) {
      T *items = static_cast<T *>(data());
      unsigned count = array.size;
      for (unsigned i = 0; i < count; ++i)
        items[i].~T();
      FUN_141b114b0();
      array.size = 0;
    }
    FUN_141b10fc0(&array);
  }
};
struct MarkerPoint {
  NiPoint3 position;
  char placement[36];
};
struct MarkerGroup {
  unsigned index;
  ScrapArray<MarkerPoint> points;
};
extern bool FUN_14019b2d0(TESObjectREFR *, void *, unsigned, bool, bool,
                          TESObjectREFR *, ScrapArray<MarkerGroup> &);
extern bool FUN_14019b3f0(TESObjectREFR *, void *, unsigned, bool,
                          TESObjectREFR *, NiPoint3 &);
bool FUN_14019b7b0(TESObjectREFR *source, void *context, unsigned action,
                   bool special, TESObjectREFR *furniture, int markerIndex,
                   NiPoint3 &result) throw() {
  NiPoint3 point;
  bool found = false;
  ScrapArray<MarkerGroup> groups;
  float best = FLT_MAX;
  NiPoint3 origin = source->position;
  bool any = markerIndex == -1;
  if (FUN_14019b2d0(source, context, action, special, false, furniture,
                    groups)) {
    for (const MarkerGroup &group : groups) {
      if (!any && group.index != static_cast<unsigned>(markerIndex))
        continue;
      for (const MarkerPoint &marker : group.points) {
        float distance = (origin - marker.position).squaredLength();
        if (distance < best) {
          result = marker.position;
          best = distance;
          found = true;
        }
      }
    }
  }
  if (!found &&
      FUN_14019b3f0(source, context, action, special, furniture, point)) {
    point *= source->FUN_1403f8540();
    NiMatrix3 rotation;
    source->FUN_140408790(rotation);
    point = rotation.apply(point);
    result = point + source->position;
    found = true;
  }
  return found;
}
}   // namespace f4m_14019b7b0
