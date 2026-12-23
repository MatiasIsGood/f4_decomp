// src/f4staging/f4blk_140250000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <stdio.h>

// @f4 0x14025f660
namespace f4m_14025f660 {
struct MatrixRow {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  MatrixRow &operator=(const MatrixRow &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
struct NiMatrix3 {
  MatrixRow rows[3];
};
extern const NiMatrix3 DAT_143848810;
class NiAVObject {
public:
  char objectState[0x30];
  NiMatrix3 rotation;
  NiPoint3 translation;
};
class MemoryManager;
struct FlexExtAsset;
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
extern void FUN_141b0f450(char *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
static inline MemoryManager *GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
static inline char *AllocatePath(size_t bytes) {
  return static_cast<char *>(
      FUN_141b0efd0(GetMemoryManager(), bytes, 0, false));
}
struct ModelEntry {
  char entryState[0x20];
  NiAVObject *model;
};
struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void FUN_14000e6f0(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    FUN_14000e6f0(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};
struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *DAT_1458cd0a0;
extern bool FUN_141b6e100(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  ~ModelHandle() {
    ModelEntry *current = entry;
    if (current) {
      ModelDatabase *db = DAT_1458cd0a0;
      if (FUN_141b6e100(current))
        db->queue.Push(current, 511);
    }
  }
};
struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(1), priority(0) {
    useLOD = 1;
    forceLoad = 0;
    loadTextures = 1;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};
extern int FUN_141c8df60(const char *, void *, void *);
extern FlexExtAsset *FUN_14025f0f0(NiAVObject *, float, float, const char *);

namespace NVFlex {
struct DebrisTemplate {
  char *path;
  FlexExtAsset *asset;
  float scale;
  char particleState[20];
  DebrisTemplate() : path(0), asset(0) {}
};
// src: PC_PDB_2019 0x14025f660
DebrisTemplate *LoadDebris(const char *path, float scale,
                           float particleSpacingScale) {
  ModelArgs argstype;
  ModelHandle hmodel;
  int error = FUN_141c8df60(path, &hmodel, &argstype);
  if (!error) {
    NiAVObject *root = hmodel.entry->model;
    FlexExtAsset *asset =
        FUN_14025f0f0(root, scale, particleSpacingScale, path);
    root->translation.x = 0;
    root->translation.y = 0;
    root->translation.z = 0;
    root->rotation = DAT_143848810;
    DebrisTemplate *result = new (FUN_141b0efd0(
        GetMemoryManager(), sizeof(DebrisTemplate), 0, false)) DebrisTemplate;
    result->asset = asset;
    result->scale = scale;
    result->path = AllocatePath(strlen(path) + 1);
    strcpy(result->path, path);
    return result;
  } else {
    printf("%s:", path);
    if (error == 1)
      printf("EC_NOT_EXIST\n");
    else if (error == 2)
      printf("EC_INVALID_PATH\n");
    else if (error == 3)
      printf("EC_FILE_ERROR\n");
    else if (error == 4)
      printf("EC_INVALID_TYPE\n");
    else if (error == 5)
      printf("EC_MEMORY_ERROR\n");
    else if (error == 7)
      printf("EC_INVALID_PARAM\n");
    else if (error == 8)
      printf("EC_UNSUPPORTED\n");
    else
      printf("POOP ERROR\n");
    return 0;
  }
}
} // namespace NVFlex
}   // namespace f4m_14025f660
