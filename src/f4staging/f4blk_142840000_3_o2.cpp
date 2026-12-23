// src/f4staging/f4blk_142840000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142843080
namespace f4m_142843080 {
class NiStream;

class BSPackedCombinedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedGeomDataExtra::LinkObject(NiStream& stream)
{
}
}   // namespace f4m_142843080

// @f4 0x142843090
namespace f4m_142843090 {
void FUN_141b96450();

void FUN_142843090(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_142843090

// @f4 0x1428430a0
namespace f4m_1428430a0 {
// src: PC_PDB_2019 0x1428430a0
class NiBinaryStream {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual unsigned __int64 Write(const void* p, unsigned __int64 n);
    unsigned __int64 m_pos;
};
class NiStream {
public:
    char pad[0x3a0];
    NiBinaryStream* m_pkFile;
};
class NiExtraData {
public:
    virtual void e0();
    void SaveBinary(NiStream& arStream);
    char pad[0x10];
};
class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    virtual void SaveBinary(NiStream& arStream);
    char mapA[0x30];
    char mapB[0x30];
    char arr[0x10];
    unsigned int arrSize;
    unsigned int padA;
    unsigned __int64 f90;
    unsigned int f98, f9c, fa0, fa4;
};
extern "C" void FUN_1428481d0(void* map, void* closure);

__forceinline static void StreamWrite(NiStream& s, const void* p, unsigned __int64 n)
{
    NiBinaryStream* f = s.m_pkFile;
    f->m_pos += f->Write(p, n);
}

struct SaveClosure {
    BSPackedCombinedGeomDataExtra* self;
    NiStream** ps;
};

void BSPackedCombinedGeomDataExtra::SaveBinary(NiStream& arStream)
{
    NiExtraData::SaveBinary(arStream);
    StreamWrite(arStream, &f90, 8);
    StreamWrite(arStream, &f98, 4);
    StreamWrite(arStream, &f9c, 4);
    StreamWrite(arStream, &fa0, 4);
    StreamWrite(arStream, &fa4, 4);
    union { unsigned int count; NiStream* ps; } slot;
    slot.count = arrSize;
    StreamWrite(arStream, &slot.count, 4);
    slot.ps = &arStream;
    SaveClosure c;
    c.self = this;
    c.ps = &slot.ps;
    FUN_1428481d0(&mapB[8], &c);
}
}   // namespace f4m_1428430a0

// @f4 0x1428431c0
namespace f4m_1428431c0 {
class BSPackedCombinedGeomDataExtra;

bool FUN_1428431c0(const BSPackedCombinedGeomDataExtra*)
{
    return false;
}
}   // namespace f4m_1428431c0

// @f4 0x1428431d0
namespace f4m_1428431d0 {
extern "C" {
    extern int DAT_1438cce00;
    extern int DAT_1438cc980;
    void FUN_141b0f450(void* a, void* b);
    void* FUN_141b0efd0(void* a, unsigned long b, unsigned long c, unsigned long d);
    void* FUN_14283ff40(void* a);
}

// Thread-local guard slot (TLS template offset 0x9c0).
// src: reasoned name - guards a resource-manager lookup with a thread-local value.
extern "C" __declspec(thread) int DAT_146a8c9c0;

struct Guard {
    int value;
    __forceinline Guard(int v) : value(DAT_146a8c9c0) { DAT_146a8c9c0 = v; }
    __forceinline ~Guard() { DAT_146a8c9c0 = value; }
};

void* FUN_1428431d0()
{
    Guard oldGuard(0x3b);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* block = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, 0);
    if (block) {
        void* r = FUN_14283ff40(block);
        return r;
    }
    return 0;
}
}   // namespace f4m_1428431d0

// @f4 0x142843260
namespace f4m_142843260 {
class MemoryManager;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void FUN_141b0f2e0(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *self) throw();

static __forceinline void MemoryFree(void *apMem) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  FUN_141b0f2e0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), apMem, false);
}

namespace BSStaticTriShapeDB {
struct CpuBuffer;
void DecRef(CpuBuffer *apShape) throw();
}
namespace BSGraphics {
class TriShape;
}

class BSTAlignedHeapArrayAllocatorBase {
public:
  void Deallocate() throw();
  void *data;
  unsigned int capacity;
};
extern void FUN_141b11790(BSTAlignedHeapArrayAllocatorBase *self) throw();

struct CombinedElementArray {
  BSTAlignedHeapArrayAllocatorBase allocator;
  BSTArrayBase base;
  ~CombinedElementArray() throw() {
    if (allocator.data) {
      allocator.Deallocate();
      base.size = 0;
    }
    FUN_141b10fc0(&base);
    FUN_141b11790(&allocator);
  }
  static void operator delete(void *apMem) throw() { MemoryFree(apMem); }
};

template <class Key> struct ScatterTable {
  struct Entry {
    Key key;
    unsigned int value;
    Entry *next;
  };
  unsigned int pad00;
  unsigned int capacity;
  unsigned int free;
  unsigned int good;
  Entry *sentinel;
  void *allocatorPad;
  Entry *entries;

  template <class F> __forceinline void Clear(F aFunctor) throw() {
    Entry *pEntry = entries;
    if (pEntry) {
      for (unsigned int n = capacity; n;) {
        --n;
        if (pEntry->next) {
          aFunctor(*pEntry);
          pEntry->next = 0;
        }
        ++pEntry;
      }
      MemoryFree(entries);
      capacity = 0;
      entries = 0;
    } else {
      capacity = 0;
    }
    free = 0;
    good = 0;
  }
};

extern void FUN_1428403d0(ScatterTable<BSStaticTriShapeDB::CpuBuffer *> *self) throw();
extern void FUN_142840490(ScatterTable<BSGraphics::TriShape *> *self) throw();

struct CpuBufferMap {
  void *hashPolicy;
  ScatterTable<BSStaticTriShapeDB::CpuBuffer *> table;
  ~CpuBufferMap() throw() { FUN_1428403d0(&table); }
};
struct TriShapeMap {
  void *hashPolicy;
  ScatterTable<BSGraphics::TriShape *> table;
  ~TriShapeMap() throw() { FUN_142840490(&table); }
};

class TriShapeOwner {
public:
  virtual void Unk00();
  virtual void Unk01();
  virtual void Unk02();
  virtual void Unk03();
  virtual void Unk04();
  virtual void Unk05();
  virtual void Unk06();
  virtual void ReleaseTriShape(BSGraphics::TriShape *apShape) throw();
};
extern TriShapeOwner *DAT_145c08f08;

class NiExtraData {
public:
  virtual ~NiExtraData();
  char extraData[0x10];
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
  struct ShapeData {
    CombinedElementArray *pElements;
    unsigned int data[8];
  };
  struct ShapeDataArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ShapeData &operator[](unsigned int i) const throw() {
      return static_cast<ShapeData *>(allocator.data)[i];
    }
    ~ShapeDataArray() throw() {
      if (allocator.data) {
        allocator.Deallocate();
        base.size = 0;
      }
      FUN_141b10fc0(&base);
      FUN_141b11250(&allocator);
    }
  };

  virtual ~BSPackedCombinedGeomDataExtra();

  CpuBufferMap DataMap;
  TriShapeMap SrcDataMap;
  ShapeDataArray ShapeDataA;
  unsigned __int64 uiVertexDesc;
  unsigned int uiTotalVerts;
  unsigned int uiTotalPrims;
  float fExtraLeafAnimDatas[2];
  bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142843260
BSPackedCombinedGeomDataExtra::~BSPackedCombinedGeomDataExtra() {
  DataMap.table.Clear(
      [this](ScatterTable<BSStaticTriShapeDB::CpuBuffer *>::Entry &arEntry) {
        unsigned int uiIndex = arEntry.value;
        if (bOwnShapeData)
          BSStaticTriShapeDB::DecRef(arEntry.key);
        delete ShapeDataA[uiIndex].pElements;
      });
  SrcDataMap.table.Clear(
      [this](ScatterTable<BSGraphics::TriShape *>::Entry &arEntry) {
        if (bOwnShapeData)
          DAT_145c08f08->ReleaseTriShape(arEntry.key);
      });
}
}   // namespace f4m_142843260
