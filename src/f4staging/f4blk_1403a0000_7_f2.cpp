// src/f4staging/f4blk_1403a0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1403a7190
namespace f4m_1403a7190 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool) throw();
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned context) throw() : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~AutoMemContext() throw() { DAT_146a8c9c0 = previous; }
};
static inline MemoryManager *GetMemoryManager() throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
static inline void *Allocate(size_t size) throw() {
  return FUN_141b0efd0(GetMemoryManager(), size, 0, false);
}
template <class T> static inline T *AllocateArray(size_t count) throw() {
  return static_cast<T *>(Allocate(count * sizeof(T)));
}
class BGSTextureSet {
public:
  char data[0x350];
  BGSTextureSet() throw();
  static void *operator new(size_t size) throw() { return Allocate(size); }
};
class BGSMaterialType;
class TESLandTexture {
public:
  char form[0x20];
  BGSTextureSet *pTextureSet;
  char surfaceData[8];
  BGSMaterialType *pMaterialType;
  char rest[0x18];
  TESLandTexture() throw();
  static void *operator new(size_t size) throw() { return Allocate(size); }
};
class BGSDefaultObjectManager {
public:
  char form[0x10];
  unsigned iFormFlags;
  char objects[0xbc];
  BGSMaterialType *pDefaultMaterial;
  bool IsInitialized() const { return (iFormFlags >> 3) & 1; }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct NiColorA {
  float r, g, b, a;
  NiColorA() throw() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
  NiColorA(float fr, float fg, float fb, float fa) throw()
      : r(fr), g(fg), b(fb), a(fa) {}
  static void *operator new[](size_t size) throw() { return Allocate(size); }
};
extern int FUN_1400431d0(char *, size_t, const char *, ...) throw();
extern void FUN_1404c3620(BGSTextureSet *, int, const char *) throw();
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();
extern const char *DAT_1436e9738, *DAT_1436e9750, *DAT_1436e9768;
extern float DAT_1436e97b0;
extern unsigned short *DAT_1459d6b10;
extern NiPoint3 *DAT_1459d6b18[4];
extern float DAT_1459d6b38[4];
extern float DAT_1459d6b48[4];
extern NiColorA *DAT_1459d6b58;
extern NiPoint3 *DAT_1459d6b60;
extern NiPoint2 *DAT_1459d6b68;
extern unsigned char *DAT_1459d6b70;
extern TESLandTexture *DAT_1459d6b78;
extern BGSTextureSet *DAT_1459d6b80;
class TESObjectLAND {
public:
  class LoadedLandData {
  public:
    static void InitSDM() throw();
  };
};
// src: PC_PDB_2019 0x1403a7190
void TESObjectLAND::LoadedLandData::InitSDM() throw() {
  AutoMemContext context(0x69);
  if (!DAT_1459d6b78) {
    char strname[260];
    DAT_1459d6b80 = new BGSTextureSet;
    FUN_1400431d0(strname, 260, "Landscape\\%s", DAT_1436e9738);
    FUN_1404c3620(DAT_1459d6b80, 0, strname);
    FUN_1400431d0(strname, 260, "Landscape\\%s", DAT_1436e9750);
    FUN_1404c3620(DAT_1459d6b80, 1, strname);
    FUN_1400431d0(strname, 260, "Landscape\\%s", DAT_1436e9768);
    FUN_1404c3620(DAT_1459d6b80, 7, strname);
    DAT_1459d6b78 = new TESLandTexture;
    DAT_1459d6b78->pTextureSet = DAT_1459d6b80;
    if (FUN_14006b2a0().IsInitialized())
      DAT_1459d6b78->pMaterialType = FUN_14006b2a0().pDefaultMaterial;
    DAT_1459d6b10 = AllocateArray<unsigned short>(16 * 16 * 6);
    int index = 0;
    for (short y = 0; y < 16; ++y) {
      for (short x = 0; x < 16; ++x) {
        if ((x ^ y) & 1) {
          DAT_1459d6b10[index++] = (y + 1) * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x + 1;
          DAT_1459d6b10[index++] = y * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x;
        } else {
          DAT_1459d6b10[index++] = (y + 1) * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x;
          DAT_1459d6b10[index++] = y * 17 + x + 1;
          DAT_1459d6b10[index++] = (y + 1) * 17 + x + 1;
        }
      }
    }
    float tiles = DAT_1436e97b0;
    if (tiles == 0.0f)
      tiles = 16.0f;
    float scale = 4.0f / tiles;
    DAT_1459d6b58 = new NiColorA[17 * 17];
    DAT_1459d6b60 = AllocateArray<NiPoint3>(17 * 17);
    DAT_1459d6b70 = AllocateArray<unsigned char>(17 * 17);
    DAT_1459d6b68 = AllocateArray<NiPoint2>(17 * 17);
    int vertex = 0;
    for (short y = 0; y < 17; ++y) {
      for (short x = 0; x < 17; ++x) {
        DAT_1459d6b58[vertex] = NiColorA(1.0f, 1.0f, 1.0f, 0.0f);
        NiPoint3 &normal = DAT_1459d6b60[vertex];
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 1.0f;
        DAT_1459d6b70[vertex] = 1;
        DAT_1459d6b68[vertex] = NiPoint2((float)x / scale, (float)y / scale);
        ++vertex;
      }
    }
    DAT_1459d6b38[0] = -2048.0f;
    DAT_1459d6b48[0] = -2048.0f;
    DAT_1459d6b38[1] = 0.0f;
    DAT_1459d6b48[1] = -2048.0f;
    DAT_1459d6b38[2] = -2048.0f;
    DAT_1459d6b48[2] = 0.0f;
    DAT_1459d6b38[3] = 0.0f;
    DAT_1459d6b48[3] = 0.0f;
    for (int quad = 0; quad < 4; ++quad) {
      DAT_1459d6b18[quad] = AllocateArray<NiPoint3>(17 * 17);
      int quadVertex = 0;
      for (short y = 0; y < 17; ++y) {
        for (short x = 0; x < 17; ++x) {
          NiPoint3 &point = DAT_1459d6b18[quad][quadVertex++];
          float fy = (float)(y * 128) + DAT_1459d6b48[quad];
          float fx = (float)(x * 128) + DAT_1459d6b38[quad];
          point.y = fy;
          point.z = -2048.0f;
          point.x = fx;
        }
      }
    }
  }
}
}   // namespace f4m_1403a7190
