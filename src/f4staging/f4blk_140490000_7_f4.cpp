// src/f4staging/f4blk_140490000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140497150
namespace f4m_140497150 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

private:
    uint32_t previous;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* state);
};

extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();

class IOManager;
extern "C" IOManager* DAT_145fff088;

class IOManager {
public:
    void Pause();
    void Resume();
    uint32_t GetThreadID() const { return threadId; }

private:
    unsigned char threadState[0x1420];
    uint32_t threadId;
};

class TESFile;

class TESForm {
public:
    TESFile* GetFile(int index);

private:
    unsigned char formState[0x20];
};

enum CHUNK_ID {
    kNoChunk = 0,
    kMaxHeightData = 0x5444484d // MHDT
};

class TESFile {
public:
    bool FindForm(TESForm* form);
    CHUNK_ID GetTESChunk();
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);
    uint32_t GetChunkSize() const { return chunkSize; }

private:
    unsigned char fileState[0x2b8];
    uint32_t chunkSize;
};

class TESWorldSpace : public TESForm {
public:
    void LoadLowResMaxHeightData();

private:
    unsigned char worldState[0x2a8];
    void* lowResMaxHeightData;
};

// src: PC_PDB_2019 0x140497150
void TESWorldSpace::LoadLowResMaxHeightData()
{
    AutoMemContext memoryContext(0x68);
    if (!lowResMaxHeightData) {
        IOManager* ioManager = DAT_145fff088;
        const unsigned long currentThreadId = GetCurrentThreadId();
        bool paused;
        if (currentThreadId != ioManager->GetThreadID()) {
            ioManager->Pause();
            paused = true;
        } else {
            paused = false;
        }

        TESFile* file = GetFile(-1);
        if (file && file->FindForm(this)) {
            for (CHUNK_ID chunk = file->GetTESChunk(); chunk != kNoChunk; chunk = file->GetTESChunk()) {
                if (chunk == kMaxHeightData) {
                    const uint32_t size = file->GetChunkSize();
                    lowResMaxHeightData = MemoryManager::GetSingleton().Allocate(size, 0, false);
                    file->GetChunkData(lowResMaxHeightData, size);
                    break;
                }
                if (!file->NextChunk())
                    break;
            }
        }

        if (paused)
            DAT_145fff088->Resume();
    }
}
}   // namespace f4m_140497150

// @f4 0x1404976f0
namespace f4m_1404976f0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};
class BSScrapArrayAllocator {
public:
  void *scrapHeap;
  void *data;
  unsigned capacity;
};
extern const void *DAT_142c49db8[], *DAT_142c496c8[];
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b10fc0(BSTArrayBase *);
extern void FUN_141b114b0(BSScrapArrayAllocator *);
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
  BSTArrayBase elements;
  struct Functor {
    const void **vtable;
    BSScrapArrayAllocator *allocator;
  };

public:
  BSScrapArray() {
    scrapHeap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(&elements);
  }
  ~BSScrapArray() {
    if (data) {
      FUN_141b114b0(this);
      elements.size = 0;
    }
    FUN_141b10fc0(&elements);
  }
  unsigned size() const { return elements.size; }
  const T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
  void append(const T &value) {
    Functor f = {DAT_142c49db8, this};
    unsigned index = elements.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f), capacity,
        sizeof(T));
    f.vtable = DAT_142c496c8;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class TESObjectCELL {
public:
  void FindQualifyingMaxHeightLocationsFromPoint(
      const NiPoint3 &, float, float, float, BSScrapArray<NiPoint3> &) const;
};
class TESWorldSpace {
public:
  TESObjectCELL *GetCellFromKey(unsigned) const;
  bool GetFlightMaxHeightAtPoint(const NiPoint3 &, float, float &) const;
  void FindQualifyingFlightMaxHeightLocationsFromPoint(
      const NiPoint3 &, float, float, float, float,
      BSScrapArray<NiPoint3> &) const;
};
inline short worldCell(float coord) {
  float whole = float(int(coord));
  return short(int(coord - whole >= 0 ? whole : whole - 1.0f) >> 12);
}
// src: PC_PDB_2019 0x1404976f0
void TESWorldSpace::FindQualifyingFlightMaxHeightLocationsFromPoint(
    const NiPoint3 &arPointC, float afEntityRadiusC, float afRadiusMinC,
    float afRadiusMaxC, float afHeightMaxC,
    BSScrapArray<NiPoint3> &arLocationsA) const {
  short minX = worldCell(arPointC.x - afRadiusMaxC),
        maxX = worldCell(arPointC.x + afRadiusMaxC);
  short minY = worldCell(arPointC.y - afRadiusMaxC),
        maxY = worldCell(arPointC.y + afRadiusMaxC);
  float ceiling = afHeightMaxC - afEntityRadiusC;
  for (short x = minX; x <= maxX; ++x) {
    for (short y = minY; y <= maxY; ++y) {
      TESObjectCELL *cell =
          GetCellFromKey((unsigned(x) << 16) | static_cast<unsigned short>(y));
      if (!cell)
        continue;
      BSScrapArray<NiPoint3> locationsA;
      cell->FindQualifyingMaxHeightLocationsFromPoint(
          arPointC, afRadiusMinC, afRadiusMaxC, ceiling, locationsA);
      for (unsigned i = 0; i < locationsA.size(); ++i) {
        NiPoint3 loc = locationsA[i];
        float fmaxHeight = -3.402823466e38F;
        const NiPoint3 point(loc);
        GetFlightMaxHeightAtPoint(point, afEntityRadiusC, fmaxHeight);
        if (!(fmaxHeight > ceiling)) {
          loc.z = fmaxHeight + afEntityRadiusC;
          arLocationsA.append(loc);
        }
      }
    }
  }
}
}   // namespace f4m_1404976f0
