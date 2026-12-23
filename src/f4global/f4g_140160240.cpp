#include "BSTArray.h"
#include <stddef.h>

struct MemoryManager {
  void FUN_141b0f2e0(void *, bool);
  void FUN_141b0f450(int *);
  void *FUN_141b0efd0(size_t, unsigned, bool);
};
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
inline void *operator new[](size_t bytes, MemoryManager &heap) throw() {
  if (DAT_1438cce00 != 2)
    heap.FUN_141b0f450(&DAT_1438cce00);
  return heap.FUN_141b0efd0(bytes, 0, false);
}
inline void operator delete[](void *ptr, MemoryManager &heap) throw() {
  heap.FUN_141b0f2e0(ptr, false);
}
namespace BSResource {
struct FileID {
  unsigned file, extension;
  FileID() : file(0), extension(0) {}
  unsigned long long packed() const {
    return (static_cast<unsigned long long>(extension) << 32) | file;
  }
  void assign(unsigned long long key) {
    file = static_cast<unsigned>(key);
    extension = static_cast<unsigned>(key >> 32);
  }
};
struct ID : FileID {
  unsigned directory;
  ID() : directory(0) {}
  ID &operator=(const ID &other) {
    directory = other.directory;
    assign(other.packed());
    return *this;
  }
};
} // namespace BSResource
struct ScrapStorage {
  void *heap;
  void *data;
  unsigned capacity;
  ScrapStorage() : heap(0), data(0), capacity(0) {}
  void FUN_141b114b0();
};
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
template <class T> struct ModelArray : ScrapStorage {
  BSTArrayBase array;
  ModelArray() { FUN_141b10d00(&array); }
  void release() {
    if (data) {
      FUN_141b114b0();
      array.size = 0;
    }
    FUN_141b10fc0(&array);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
struct TESFile;
typedef ModelArray<BSResource::ID> ResourceArray;
typedef ModelArray<unsigned> AddonArray;
extern void FUN_140161210(ResourceArray &, signed char &, AddonArray &,
                          ResourceArray &, TESFile *);

// src: TESModel resource members and file identifier layout
void FUN_140160240(BSResource::ID *&textures, signed char &numTextures,
                   signed char &numTexturesSRGB, unsigned *&addons,
                   signed char &numAddons, BSResource::ID *&materials,
                   signed char &numMaterials, TESFile *file) {
  ResourceArray textureIDs;
  AddonArray addonIDs;
  ResourceArray materialIDs;
  FUN_140161210(textureIDs, numTexturesSRGB, addonIDs, materialIDs, file);
  if (textureIDs.array.size)
    textures = new (DAT_1438cc980) BSResource::ID[textureIDs.array.size];
  for (unsigned i = 0; i < textureIDs.array.size; ++i)
    textures[i] = textureIDs[i];
  if (materialIDs.array.size)
    materials = new (DAT_1438cc980) BSResource::ID[materialIDs.array.size];
  for (unsigned i = 0; i < materialIDs.array.size; ++i)
    materials[i] = materialIDs[i];
  numTextures = static_cast<signed char>(textureIDs.array.size);
  numMaterials = static_cast<signed char>(materialIDs.array.size);
  if (addonIDs.array.size) {
    addons = new (DAT_1438cc980) unsigned[addonIDs.array.size];
    for (unsigned i = 0; i < addonIDs.array.size; ++i)
      addons[i] = addonIDs[i];
  }
  numAddons = static_cast<signed char>(addonIDs.array.size);
  materialIDs.release();
  addonIDs.release();
  textureIDs.release();
}
