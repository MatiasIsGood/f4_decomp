// src/f4staging/f4blk_1403a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1403a7000
namespace f4m_1403a7000 {
void FUN_1403a7000(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg4);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) + value1 + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) * 2) + 0x55ec) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
        const uint8_t value5 = *reinterpret_cast<const uint8_t*>(arg4 + 0x1);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) * 2) + value4 + 0x55ed) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
        const uint8_t value8 = *reinterpret_cast<const uint8_t*>(arg4 + 0x2);
        *reinterpret_cast<uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) + ((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3)))) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 0x121)) * 2) + value7 + 0x55ee) = static_cast<uint8_t>(static_cast<uint32_t>(value8));
    }
}
}   // namespace f4m_1403a7000

// @f4 0x1403a7060
namespace f4m_1403a7060 {
// addr: 0x1403a7060
// src: reasoned

struct NiColor_1403a7060 {
    float r;
    float g;
    float b;
};

struct LandData_1403a7060 {
    uint8_t unk00[0x55ec];
    int8_t normals[0x121][0x121][3];
};

struct LandNormals_1403a7060 {
    void FUN_1403a7060(int32_t row, int32_t column, const NiColor_1403a7060& normal);

    uint8_t unk00[0x40];
    LandData_1403a7060* data;
};

// Stores a terrain vertex normal as signed bytes scaled by 127.
void LandNormals_1403a7060::FUN_1403a7060(int32_t row, int32_t column, const NiColor_1403a7060& normal) {
    if (data) {
        data->normals[row][column][0] = static_cast<int8_t>(static_cast<int32_t>(normal.r * 127.0f));
        data->normals[row][column][1] = static_cast<int8_t>(static_cast<int32_t>(normal.g * 127.0f));
        data->normals[row][column][2] = static_cast<int8_t>(static_cast<int32_t>(normal.b * 127.0f));
    }
}
}   // namespace f4m_1403a7060

// @f4 0x1403a70e0
namespace f4m_1403a70e0 {
class NiBound {
public:
    NiBound(const NiBound& bound) : m_kCenter(bound.m_kCenter), m_fRadius(bound.m_fRadius) {}

    void CopyRadius(const NiBound& bound) { memcpy(&m_fRadius, &bound.m_fRadius, sizeof(m_fRadius)); }

    static bool TestIntersect(float time, const NiBound& first, const NiPoint3& firstVelocity,
                              const NiBound& second, const NiPoint3& secondVelocity);

private:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAVObject {
public:
    const NiBound& GetWorldBound() const { return m_kWorldBound; }

private:
    unsigned char m_objectAndTransformState[0xb0];
    NiBound m_kWorldBound;
    unsigned char m_previousTransformAndCollisionState[0x60];
};

class BSGeometry : public NiAVObject {};

class NiNode : public NiAVObject {
public:
    BSGeometry* GetLandGeometry() const { return static_cast<BSGeometry*>(m_kChildren.data[0]); }

private:
    struct ChildArray {
        void* dispatch;
        NiAVObject** data;
        unsigned short capacity, size, count, growBy;
    } m_kChildren;
};

class TESObjectLAND {
protected:
    void RunGeometryEnumBlock(int block, const NiBound& bound, void (*visit)(BSGeometry*, void*), void* context);

private:
    enum { kGeometryLoaded = 8 };
    unsigned char m_formState[0x28];
    unsigned int m_landFlags;
    unsigned char m_textureAndCellState[0x14];
    NiNode** m_landBlocks;
};

extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x1403a70e0
void TESObjectLAND::RunGeometryEnumBlock(int block, const NiBound& bound,
                                        void (*visit)(BSGeometry*, void*), void* context) {
    if (m_landFlags & kGeometryLoaded) {
        BSGeometry* geometry = m_landBlocks[block]->GetLandGeometry();
        const NiBound& worldBound = geometry->GetWorldBound();
        NiBound geometryBound(worldBound);
        geometryBound.CopyRadius(worldBound);
        if (NiBound::TestIntersect(0.0f, bound, DAT_145c08da0, geometryBound, DAT_145c08da0))
            visit(geometry, context);
    }
}
}   // namespace f4m_1403a70e0

// @f4 0x1403a7850
namespace f4m_1403a7850 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryManager {
  void FUN_141b0f450(unsigned *state);
  void FUN_141b0f2e0(void *memory, bool aligned);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
static inline void freeMemory(void *memory) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
  DAT_1438cc980.FUN_141b0f2e0(memory, false);
}
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() const { DAT_146a8c9c0 = previous; }
};
struct GrassPage {
  char pageData[0x6570];
  GrassPage *next;
  void FUN_1403a7e40();
  ~GrassPage() { FUN_1403a7e40(); }
  static void operator delete(void *p) { freeMemory(p); }
};
struct GrassResource {
  virtual ~GrassResource();
};
extern GrassPage *DAT_1459d6af8;
extern unsigned DAT_1459d6af4, DAT_1459d6af0;
extern GrassResource *DAT_1459d6b78, *DAT_1459d6b80;
extern void *DAT_1459d6b10, *DAT_1459d6b58, *DAT_1459d6b60, *DAT_1459d6b68,
    *DAT_1459d6b70;
extern void *DAT_1459d6b18[4];

void FUN_1403a7850() {
  MemoryContext context(105);
  GrassPage *page = DAT_1459d6af8;
  while (page) {
    GrassPage *old = page;
    page = page->next;
    delete old;
  }
  DAT_1459d6af4 = 0;
  DAT_1459d6af0 = 0;
  DAT_1459d6af8 = 0;
  delete DAT_1459d6b78;
  DAT_1459d6b78 = 0;
  delete DAT_1459d6b80;
  DAT_1459d6b80 = 0;
  freeMemory(DAT_1459d6b10);
  freeMemory(DAT_1459d6b58);
  freeMemory(DAT_1459d6b60);
  freeMemory(DAT_1459d6b68);
  freeMemory(DAT_1459d6b70);
  DAT_1459d6b10 = 0;
  DAT_1459d6b58 = 0;
  DAT_1459d6b60 = 0;
  DAT_1459d6b68 = 0;
  DAT_1459d6b70 = 0;
  for (int i = 0; i < 4; ++i) {
    freeMemory(DAT_1459d6b18[i]);
    DAT_1459d6b18[i] = 0;
  }
  context.restore();
}
}   // namespace f4m_1403a7850

// @f4 0x1403a7be0
namespace f4m_1403a7be0 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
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

class NiNode;
class TESLandTexture;
class hknpShape;
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long uiRefCount;
};
class BSTriShape : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *p) throw() {
    if (m_pObject != p) {
      T *old = m_pObject;
      m_pObject = p;
      if (p)
        _InterlockedIncrement(&p->uiRefCount);
      if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
        old->DeleteThis();
    }
    return *this;
  }
};
struct NiPoint2 {
  float x, y;
  NiPoint2() {}
  NiPoint2(float a, float b) : x(a), y(b) {}
};
struct CHAR_NORM {
  char x, y, z;
};
struct SaveLoadArray {
  void *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned pad2;
};

extern TESLandTexture *DAT_1459d6b78;
extern BSSpinLock DAT_1459d6b98;
extern unsigned DAT_1459d6af0;
extern unsigned DAT_1459d6af4;

class TESObjectLAND {
public:
  struct LoadedLandData {
    NiNode *ppMesh[4];
    float pfHeights[1156];
    unsigned char pPercentArrays[4][289][12];
    unsigned char pColors[4][289][3];
    CHAR_NORM pNormals[4][289];
    SaveLoadArray SaveLoadHfDataA;
    NiPointer<BSTriShape> spGeom[4];
    NiPointer<BSTriShape> spBorder;
    NiPoint2 HeightExtents;
    TESLandTexture *pDefQuadTexture[4];
    TESLandTexture *pQuadTextureArray[4][12];
    int iCellX;
    int iCellY;
    float fBaseHeight;
    LoadedLandData *pNext;

    static void Release(LoadedLandData *apLoadedLandData) throw();
    static void operator delete(void *p) throw() {
      FUN_141b0f2e0(GetMemoryManager(), p, false);
    }

  private:
    ~LoadedLandData() throw();
  };
};
extern TESObjectLAND::LoadedLandData *DAT_1459d6af8;

// src: PC_PDB_2019 0x1403a7be0
void TESObjectLAND::LoadedLandData::Release(LoadedLandData *apLoadedLandData) throw() {
  AutoMemContext context(0x69);
  if (apLoadedLandData) {
    DAT_1459d6b98.Lock();
    if (DAT_1459d6af0 + DAT_1459d6af4 < 37) {
      ++DAT_1459d6af0;
      for (int i = 0; i < 4; ++i)
        apLoadedLandData->pDefQuadTexture[i] = DAT_1459d6b78;
      apLoadedLandData->HeightExtents = NiPoint2(FLT_MAX, -FLT_MAX);
      apLoadedLandData->spBorder = 0;
      apLoadedLandData->fBaseHeight = 0.0f;
      apLoadedLandData->pNext = DAT_1459d6af8;
      DAT_1459d6af8 = apLoadedLandData;
    } else {
      delete apLoadedLandData;
    }
    --DAT_1459d6af4;
    DAT_1459d6b98.Unlock();
  }
}
}   // namespace f4m_1403a7be0

// @f4 0x1403a7d70
namespace f4m_1403a7d70 {
extern "C" void FUN_141b10fd0(void* self);
extern "C" void FUN_141b10d00(void* self);
extern uint64_t DAT_1459d6b78;

struct RefObject1403a7d70
{
    virtual ~RefObject1403a7d70();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Ptr1403a7d70
{
    RefObject1403a7d70* ptr;

    Ptr1403a7d70() : ptr(0) {}

    void Reset()
    {
        RefObject1403a7d70* old = ptr;
        if (old) {
            ptr = 0;
            long count0 = _InterlockedDecrement(&old->refCount);
            if (count0 == 0)
                old->DeleteThis();
        }
    }
};

struct Member6378_1403a7d70
{
    void* unk0;
    void* unk8;
    Member6378_1403a7d70() { FUN_141b10fd0(this); }
};

struct Member6388_1403a7d70
{
    void* unk0;
    Member6388_1403a7d70() { FUN_141b10d00(this); }
};

struct Range1403a7d70
{
    void* unk0;
    float unk8;
    float unkc;
    Range1403a7d70()
    {
        unk8 = 3.402823466e+38f;
        unkc = -3.402823466e+38f;
        unk0 = 0;
    }
};

class TESObjectLAND
{
public:
    struct LoadedLandData
    {
        void* unk0[4];
        uint8_t unk20[0x6378 - 0x20];
        Member6378_1403a7d70 unk6378;
        Member6388_1403a7d70 unk6388;
        Ptr1403a7d70 unk6390[4];
        Range1403a7d70 unk63b0;
        uint64_t unk63c0[4];
        uint8_t unk63e0[0x6560 - 0x63e0];
        void* unk6560;
        uint32_t unk6568;

        LoadedLandData();
    };
};

// src: PC_PDB_2019 0x1403a7d70
TESObjectLAND::LoadedLandData::LoadedLandData() : unk6560(0), unk6568(0)
{
    for (uint32_t i = 0; i < 4; ++i) {
        unk0[i] = 0;
        unk6390[i].Reset();
        unk63c0[i] = DAT_1459d6b78;
    }
}
}   // namespace f4m_1403a7d70

// @f4 0x1403a7ff0
namespace f4m_1403a7ff0 {
// Does nothing (an empty override or callback).
void FUN_1403a7ff0()
{
}
}   // namespace f4m_1403a7ff0
