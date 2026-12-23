#include <float.h>

class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();

inline void *operator new[](size_t aSize) {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(&DAT_1438cc980, aSize, 0, false);
}

class BSFixedString;
extern void FUN_141b41ca0(BSFixedString *self) throw();
extern void FUN_141b41d70(BSFixedString *self, const BSFixedString &aRhs) throw();
class BSFixedString {
  const char *pString;

public:
  BSFixedString() { FUN_141b41ca0(this); }
  BSFixedString(const BSFixedString &aRhs) { FUN_141b41d70(this, aRhs); }
};
extern const BSFixedString DAT_145c08f00;
extern const unsigned char DAT_1436dba00;

struct SegmentMap {
  unsigned allocatorState;
  unsigned capacity, freeCount, freeOffset;
  const void *sentinel;
  void *allocator;
  void *entries;
  SegmentMap() : capacity(0), freeCount(0), freeOffset(0), sentinel(&DAT_1436dba00), entries(0) {}
};

class BSGeometrySegmentFlagData {
public:
  BSGeometrySegmentFlagData() : name(DAT_145c08f00) {}
  unsigned char state[8];
  SegmentMap segment;
  BSFixedString name;
};

class BSIntrusiveRefCounted {
public:
  BSIntrusiveRefCounted() : uiRefCount(0) {}
  unsigned uiRefCount;
};

class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
  struct PerSegmentSharedData {
    unsigned char header[8];
    float afCutOffsets[8];
  };

  BSGeometrySegmentSharedData(unsigned auiNumSegments, unsigned auiTotalNumSegments);

  BSFixedString SSFFileName;
  unsigned uiNumSegments;
  unsigned uiTotalNumSegments;
  unsigned *pSegmentStarts;
  PerSegmentSharedData *pPerSegmentSharedData;
  BSGeometrySegmentFlagData SegmentsEnabledData;
  bool bProcessedCutOffsets;
};

// src: PC_PDB_2019 0x141b9fa30
BSGeometrySegmentSharedData::BSGeometrySegmentSharedData(unsigned auiNumSegments, unsigned auiTotalNumSegments)
    : uiNumSegments(auiNumSegments), uiTotalNumSegments(auiTotalNumSegments), bProcessedCutOffsets(false) {
  pSegmentStarts = new unsigned[auiNumSegments];
  pPerSegmentSharedData = new PerSegmentSharedData[auiTotalNumSegments];
  for (unsigned i = 0; i < uiTotalNumSegments; ++i) {
    for (unsigned j = 0; j < 8; ++j)
      pPerSegmentSharedData[i].afCutOffsets[j] = FLT_MAX;
  }
}
