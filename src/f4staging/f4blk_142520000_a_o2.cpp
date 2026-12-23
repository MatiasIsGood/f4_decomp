// src/f4staging/f4blk_142520000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <atomic>
#include <stdint.h>

// @f4 0x14252a0e0
namespace f4m_14252a0e0 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14302df80[];
}

void FUN_14252a0e0(void* self)
{
    *(void**)self = DAT_14302df80;
}
}   // namespace f4m_14252a0e0

// @f4 0x14252a100
namespace f4m_14252a100 {
struct RefCounted
{
    uint8_t unknown000[8];
    long unknown008;
};

struct Source
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    RefCounted* unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
};

struct PathSmootherRayCastUsePreferredTris
{
    virtual void unknown000();
    uint32_t unknown008;
    uint8_t unknown00c[4];
    RefCounted* unknown010;
    uint8_t unknown018;
    uint8_t unknown019;

    PathSmootherRayCastUsePreferredTris(const Source* source)
    {
        unknown008 = source->unknown000;
        unknown010 = source->unknown008;
        if (source->unknown008 != nullptr)
            _InterlockedIncrement(&source->unknown008->unknown008);
        unknown018 = source->unknown010;
        unknown019 = source->unknown011;
    }
};

PathSmootherRayCastUsePreferredTris* FUN_14252a100(PathSmootherRayCastUsePreferredTris* object, const Source* source)
{
    __assume(object != nullptr);
    return new (object) PathSmootherRayCastUsePreferredTris(source);
}
}   // namespace f4m_14252a100

// @f4 0x14252a140
namespace f4m_14252a140 {
extern "C" void* DAT_1430322b8;
extern "C" void* DAT_14302df80;

struct RefCounted_14252a140 {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct PathSmootherRayCastUsePreferredTris_14252a140 {
    void* vtable;
    uint64_t unk08;
    RefCounted_14252a140* ref;
};

extern "C" void FUN_14252a140(PathSmootherRayCastUsePreferredTris_14252a140* self)
{
    self->vtable = &DAT_1430322b8;
    RefCounted_14252a140* ref = self->ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->Release(1);
        }
    }
    self->vtable = &DAT_14302df80;
}
}   // namespace f4m_14252a140

// @f4 0x14252a190
namespace f4m_14252a190 {
struct PathSmootherRayCastUsePreferredTris;

bool FUN_14252c900(void* start, void* end, void* path, void* triangles, uint32_t* hit, void* options);

// src: RTTI (slot 1 of PathSmootherRayCastUsePreferredTris's vtable); the function's name is not known. Casts the ray
// with FUN_14252c900 against the preferred triangles at +0x8, into a scratch hit value.
bool FUN_14252a190(PathSmootherRayCastUsePreferredTris* object, void* start, void* end, void* path, void* options)
{
    uint32_t hit;
    return FUN_14252c900(start, end, path, reinterpret_cast<char*>(object) + 8, &hit, options);
}
}   // namespace f4m_14252a190

// @f4 0x14252a1e0
namespace f4m_14252a1e0 {
struct NavTriangle;
extern void FUN_141b10830(unsigned *, NavTriangle *, unsigned);
template <class T> struct TriangleMap {
  void FUN_14252d080(unsigned);
  explicit TriangleMap(unsigned count) { FUN_14252d080(count); }
  struct Entry {
    NavTriangle *key;
    T value;
    Entry *next;
    Entry(NavTriangle *source, T data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, NavTriangle *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

struct NavTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
struct NavPoint {
  float x, y, z;
};
struct NavMesh {
  char meshState[0x28];
  NavTriangle *triangles;
};
struct PathStep {
  NavMesh *mesh;
  unsigned short index;
  __declspec(align(8)) NavPoint point;
};
struct TrianglePath {
  void *state;
  PathStep *steps;
  unsigned capacity, allocation, count;
};
struct PathFilter {
  virtual ~PathFilter();
  volatile long references;
};
struct RayOptions {
  float weight;
  PathFilter *filter;
  unsigned char mode, policy;
  RayOptions(const RayOptions &other)
      : weight(other.weight), filter(other.filter) {
    if (other.filter)
      _InterlockedIncrement(&other.filter->references);
    mode = other.mode;
    policy = other.policy;
  }
};

extern void FUN_14252de00(TriangleMap<unsigned> *);
struct NavLocation;
class PathSmootherRayCastUseTrianglePath {
  virtual ~PathSmootherRayCastUseTrianglePath();
  virtual bool FUN_14252a460(const NavLocation &, const NavPoint &,
                             NavLocation &, float &);
  TrianglePath *path;
  void *indexOwner;
  TriangleMap<unsigned> table;
  RayOptions options;

public:
  PathSmootherRayCastUseTrianglePath(TrianglePath *, const RayOptions &);
};
// src: RTTI PathSmootherRayCastUseTrianglePath and its triangle index.
PathSmootherRayCastUseTrianglePath::PathSmootherRayCastUseTrianglePath(
    TrianglePath *source, const RayOptions &settings)
    : path(source), table(source->count * 2), options(settings) {
  for (unsigned value = 0; value < path->count; ++value) {
    NavTriangle *key =
        path->steps[value].mesh->triangles + path->steps[value].index;
    if (!key)
      continue;
    TriangleMap<unsigned> &map = table;
    unsigned firstHash;
    FUN_141b10830(&firstHash, key, 0);
    const unsigned hash = firstHash;
    typedef TriangleMap<unsigned>::Entry Entry;
    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, value, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, value))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          FUN_141b10830(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->next = map.sentinel;
            entry->key = key;
            entry->value = value;
          }

          break;
        }
      }
      FUN_14252de00(&map);
    }
  }
}
}   // namespace f4m_14252a1e0

// @f4 0x14252a410
namespace f4m_14252a410 {
uint64_t FUN_14252d370(uint64_t);
class DispatchInterface14252a410_2a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char DAT_1430322d0[];
extern unsigned char DAT_14302df80[];

uint64_t FUN_14252a410(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_1430322d0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (value2 == 0) {
        const uint64_t callResult1 = FUN_14252d370(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df80);
        return reinterpret_cast<uintptr_t>(DAT_14302df80);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t callResult1 = FUN_14252d370(arg1 + 0x18);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df80);
        return reinterpret_cast<uintptr_t>(DAT_14302df80);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14252a410_2a*>(value2)->Invoke(1);
    FUN_14252d370(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302df80);
    return reinterpret_cast<uintptr_t>(DAT_14302df80);
}
}   // namespace f4m_14252a410

// @f4 0x14252a460
namespace f4m_14252a460 {
// The record the array element describes.  src: reasoned name
struct ElementRecord {
    void* first;    // +0x00
    void* second;   // +0x08
    uint32_t index; // +0x10
    uint32_t pad14;
};

// The owner of the element and the shared array.  src: reasoned name
struct ElementOwner {
    char pad00[8];
    void* second;   // +0x08
    void* first;    // +0x10
    char pad18[0x28];
    void* array;    // +0x40
};

// Adds the record to the shared list.  src: reasoned name
extern "C" void FUN_14252cac0(void* first, void* second, void* third, void* array,
                              ElementRecord* record, void* last);

// Adds an element built from the owner's two values.  src: reasoned name
void FUN_14252a460(ElementOwner* self, void* first, void* second, void* third,
                   void* last)
{
    ElementRecord record;
    record.first = reinterpret_cast<void*>(&self->first);
    record.second = self->second;
    record.index = 0xFFFFFFFF;

    FUN_14252cac0(first, second, third, &self->array, &record, last);
}
}   // namespace f4m_14252a460

// @f4 0x14252a4c0
namespace f4m_14252a4c0 {
void FUN_14252c410(void** object, void* first, void* second, void* third, void* fourth);

// Calls FUN_14252c410 with the address of a local copy of the object pointer, passing the other four arguments through.
void FUN_14252a4c0(void* object, void* first, void* second, void* third, void* fourth)
{
    void* target = object;
    FUN_14252c410(&target, first, second, third, fourth);
}
}   // namespace f4m_14252a4c0

// @f4 0x14252af20
namespace f4m_14252af20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NiPointer() throw()
    {
        T* old = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }

    T* object;
};

struct SharedObjectFlags {
    SharedObjectFlags(const NiPointer<NiRefObject>& a_object, uint8_t a_flagA, uint8_t a_flagB)
        : object(a_object), flagA(a_flagA), flagB(a_flagB)
    {
    }

    NiPointer<NiRefObject> object;
    uint8_t flagA;
    uint8_t flagB;
};

struct SearchRange {
    void* first;
    void* second;
};

class SharedObjectQuery
{
public:
    bool FUN_14252af20(void* first, void* second);

    void* vtable;
    SharedObjectFlags shared;
};

bool FUN_14252bb70(SearchRange* range, void* result, SharedObjectFlags* shared) throw();

// src: reasoned name
bool SharedObjectQuery::FUN_14252af20(void* first, void* second)
{
    SearchRange range = {first, second};
    SharedObjectFlags copy(shared.object, shared.flagA, shared.flagB);
    void* result;
    return FUN_14252bb70(&range, &result, &copy);
}
}   // namespace f4m_14252af20
