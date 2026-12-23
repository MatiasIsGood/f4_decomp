// src/f4staging/f4blk_140250000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdio.h>

// @f4 0x140256b70
namespace f4m_140256b70 {
struct FlexSolver;
struct FlexMesh;
struct FlexShapeGeometry {
  FlexMesh *mesh;
  unsigned shapeData[2];
};
struct FlexVector {
  float x, y, z, w;
};
extern "C" void flexSetShapes(FlexSolver *, const FlexShapeGeometry *, int,
                              const FlexVector *, const FlexVector *,
                              const unsigned *, const FlexVector *,
                              const FlexVector *, const FlexVector *,
                              const FlexVector *, const unsigned *, int, int);

namespace NVFlex {
struct ProfileRange {
  const char *label;
  double startTime;
  bool disabled;
};
void FUN_140259cd0(ProfileRange *, const char *);
void FUN_14025a620(ProfileRange *);
void FUN_141b10830(unsigned *, FlexMesh *, unsigned);
struct MeshState {
  void *deviceData;
  unsigned lastUsed;
  unsigned attributes;
};
struct MeshBucket {
  FlexMesh *key;
  MeshState state;
  MeshBucket *next;
};
struct OverwriteExisting {};
struct MeshMap {
  unsigned metadata, capacity, freeCount, freeIndex;
  MeshBucket *sentinel;
  void *allocation;
  MeshBucket *buckets;
  bool lookup(FlexMesh *key, MeshState &value) const {
    unsigned hash;
    FUN_141b10830(&hash, key, 0);
    MeshBucket *found = 0;
    if (buckets) {
      MeshBucket *entry = buckets + (hash & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool present = found != 0;
    if (present)
      value = found->state;
    return present;
  }
};
bool FUN_140257fb0(MeshMap *, MeshBucket *, unsigned, FlexMesh *const *,
                   const MeshState *, const OverwriteExisting &);
void FUN_14025bda0(MeshMap *);
struct PinnedStorage {
  void *data;
  unsigned capacity;
};
template <class T> struct ShapeArray : PinnedStorage, BSTArrayBase {
  T *items() const { return static_cast<T *>(data); }
  T &operator[](unsigned i) const { return items()[i]; }
};
enum ShapeType { Sphere, Capsule, Box, Convex };
inline ShapeType shapeType(unsigned flags) {
  return static_cast<ShapeType>(flags & 7);
}
struct CollisionGeometryCache {
  char objectCaches[0x80];
  MeshMap meshes;
  char otherCaches[0x30];
  ShapeArray<FlexShapeGeometry> geometry;
  ShapeArray<unsigned> flags, indices;
  ShapeArray<FlexVector> boundsMin, boundsMax, positions, rotations,
      previousPositions, previousRotations;
  unsigned generation;
  void PushToDevice(FlexSolver *solver);
};

// src: STRING "NVFlex::CollisionGeometryCache::PushToDevice"
void CollisionGeometryCache::PushToDevice(FlexSolver *solver) {
  ProfileRange operation;
  FUN_140259cd0(&operation, "NVFlex::CollisionGeometryCache::PushToDevice");
  if (flags.size) {
    for (unsigned i = 0; i < flags.size; ++i) {
      if (shapeType(flags[i]) == Convex) {
        FlexMesh *mesh = geometry[indices[i]].mesh;
        MeshMap &map = meshes;
        MeshState value;
        FlexMesh *key = mesh;
        if (map.lookup(mesh, value)) {
          value.lastUsed = generation;
          unsigned hash;
          FUN_141b10830(&hash, mesh, 0);
          unsigned savedHash = hash;
          OverwriteExisting overwrite;
          while (!FUN_140257fb0(&map, map.buckets, savedHash, &key, &value,
                                overwrite))
            FUN_14025bda0(&map);
        } else {
          printf("Invalid mesh reference in shape geometries %p\n", mesh);
        }
      }
    }
    {
      ProfileRange upload;
      FUN_140259cd0(&upload, "flexSetShapes");
      flexSetShapes(solver, geometry.items(), geometry.size, boundsMin.items(),
                    boundsMax.items(), indices.items(), positions.items(),
                    rotations.items(), previousPositions.items(),
                    previousRotations.items(), flags.items(), flags.size, 2);
      FUN_14025a620(&upload);
    }
  } else {
    ProfileRange clear;
    FUN_140259cd0(&clear, "flexSetShapes0");
    flexSetShapes(solver, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
    FUN_14025a620(&clear);
  }
  ++generation;
  FUN_14025a620(&operation);
}
} // namespace NVFlex
}   // namespace f4m_140256b70

// @f4 0x140256e80
namespace f4m_140256e80 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140256e80 { uint64_t key; void* value; Entry_140256e80* next; };

struct Table_140256e80 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140256e80* sentinel;
    uint8_t pad18[0x8];
    Entry_140256e80* entries;

    __forceinline Entry_140256e80* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140256e80* result = 0;
        if (entries) {
            Entry_140256e80* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140256e80 {
    uint8_t pad0[0x50];
    Table_140256e80 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140256e80(Owner_140256e80* table, uint64_t key)
{
    void* value = 0;
    Entry_140256e80* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140256e80
