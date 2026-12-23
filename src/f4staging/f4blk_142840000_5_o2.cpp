// src/f4staging/f4blk_142840000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x142845520
namespace f4m_142845520 {
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item) : current(item) {}
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayConstIterator& rhs) const { return current != rhs.current; }
private:
    const T* current;
};

class BSPackedCombinedGeomDataExtra {
public:
    struct ShapeData {
        struct InstanceArray : BSTArrayHeapAllocator, BSTArrayBase {};
        InstanceArray* instances;
        unsigned int triangleCounts[3];
        unsigned int indexOffsets[3];
        unsigned int vertexCount;
    };
    struct ShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
        typedef BSTArrayConstIterator<ShapeData> Iterator;
        Iterator begin() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data));
        }
        Iterator end() const
        {
            if (!size)
                return Iterator(0);
            return Iterator(static_cast<const ShapeData*>(data) + size);
        }
    };

    bool ShouldUseMergeInstancing() const;
};

// src: PC_PDB_2019 0x142845520
bool BSPackedCombinedGeomDataExtra::ShouldUseMergeInstancing() const
{
    const char* extra = reinterpret_cast<const char*>(this);
    const unsigned int vertexCount = *reinterpret_cast<const unsigned int*>(extra + 0x98);
    const unsigned int triangleCount = *reinterpret_cast<const unsigned int*>(extra + 0x9c);
    if (vertexCount < 64 || triangleCount < 96)
        return false;

    const ShapeArray& shapes = *reinterpret_cast<const ShapeArray*>(extra + 0x78);
    for (const ShapeData& shape : shapes) {
        if (shape.instances->size > 1)
            return true;
    }
    return false;
}
}   // namespace f4m_142845520

// @f4 0x142845580
namespace f4m_142845580 {
struct ShapeSrc_142845580
{
    char pad00[0x10];
    uint32_t uiCount;
};

struct ShapeData_142845580
{
    ShapeSrc_142845580* pShape;
    uint32_t uiNum[3];
    char pad14[0x14];
};

struct ShapeArray_142845580
{
    ShapeData_142845580* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    struct iterator
    {
        ShapeData_142845580* p;
        iterator(ShapeData_142845580* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        const ShapeData_142845580& operator*() const { return *p; }
    };
    iterator begin() const { return iterator(!size ? 0 : data); }
    iterator end() const { return iterator(!size ? 0 : data + size); }
};

class BSPackedCombinedGeomDataExtra
{
public:
    unsigned int CountShapes() const;

    char pad00[0x78];
    ShapeArray_142845580 ShapeDataA;
};

// src: PC_PDB_2019 0x142845580
unsigned int BSPackedCombinedGeomDataExtra::CountShapes() const
{
    unsigned int uiCount = 0;
    for (unsigned int i = 0; i < 3; ++i)
    {
        for (const ShapeData_142845580& d : ShapeDataA)
        {
            if (d.uiNum[i] > 0)
                uiCount += d.pShape->uiCount;
        }
    }
    return uiCount;
}
}   // namespace f4m_142845580

// @f4 0x142845600
namespace f4m_142845600 {
class NiExtraData {
public:
    void* vtbl;
    unsigned int m_uiRefCount;
    void* m_kName;
};

struct ShapeSource {
    char pad[16];
    unsigned int uiIndexCount;
};

class BSPackedCombinedGeomDataExtra : public NiExtraData {
public:
    struct ShapeData {
        ShapeSource* pSource;
        unsigned int uiIndexCounts[3];
        char pad[20];
    };

    template <class T>
    struct Array {
        T* pData;
        unsigned int uiCapacity;
        unsigned int uiPad;
        unsigned int uiSize;
        struct const_iterator {
            const T* p;
            const_iterator(const T* ap) : p(ap) {}
            const T& operator*() const { return *p; }
            const_iterator& operator++() { ++p; return *this; }
            bool operator!=(const const_iterator& r) const { return p != r.p; }
        };
        const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
        const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }
    };

    unsigned int CalculateBestIndexAlignment() const;

    char DataMap[48];
    char SrcDataMap[48];
    Array<ShapeData> ShapeDataA;
    unsigned __int64 uiVertexDesc;
    unsigned int uiTotalVerts;
    unsigned int uiTotalPrims;
    float fExtraLeafAnimDatas[2];
    bool bOwnShapeData;
};

// src: PC_PDB_2019 0x142845600
unsigned int BSPackedCombinedGeomDataExtra::CalculateBestIndexAlignment() const
{
    unsigned int uiTotalWeight = 0;
    unsigned int uiWeightedAlign = 0;
    unsigned int uiMinAlign = 16;

    for (unsigned int uiLOD = 0; uiLOD < 3; ++uiLOD) {
        for (const ShapeData& kData : ShapeDataA) {
            unsigned int uiCount = kData.uiIndexCounts[uiLOD];
            if (uiCount) {
                unsigned int uiWeight = kData.pSource->uiIndexCount;
                uiTotalWeight += uiWeight;
                // Pick the largest alignment that pads no more than the minimum one does.
                unsigned int uiBaseWaste = ((uiCount - 1) / uiMinAlign + 1) * uiMinAlign - uiCount;
                unsigned int uiAlign = uiMinAlign;
                do {
                    uiAlign *= 2;
                } while (((uiCount - 1) / uiAlign + 1) * uiAlign - uiCount <= uiBaseWaste);
                uiWeightedAlign += (uiAlign / 2) * uiWeight;
            }
        }
    }

    unsigned int uiAverage = uiWeightedAlign / uiTotalWeight;
    unsigned int uiResult = uiMinAlign;
    if (uiAverage > uiResult) {
        do {
            uiResult *= 2;
        } while (uiResult < uiAverage);
    }
    if (uiResult < 32 && uiTotalPrims > 0x800)
        uiResult = 32;
    return uiResult;
}
}   // namespace f4m_142845600

// @f4 0x142845720
namespace f4m_142845720 {
extern "C" void FUN_141c82e20(void* self, void* a2, uint8_t a3);
extern "C" void FUN_141b473f0(void* self, void* a2);
extern "C" void* DAT_143097dd8;

extern "C" void* FUN_142845720(void* self, void* a2, void* a3, uint8_t a4)
{
    FUN_141c82e20(self, a3, a4);
    *(void**)self = &DAT_143097dd8;
    FUN_141b473f0(reinterpret_cast<uint8_t*>(self) + 0x90, a2);
    return self;
}
}   // namespace f4m_142845720

// @f4 0x142845770
namespace f4m_142845770 {
struct Member90
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x88];
	Member90 k90;
};
void FUN_141c82f00(Object* apThis);
extern void* DAT_143097dd8[];
void FUN_141b473a0(void* apThis);

Object* FUN_142845770(Object* apThis)
{
	FUN_141c82f00(apThis);
	apThis->pVtable = DAT_143097dd8;
	FUN_141b473a0(&apThis->k90);
	return apThis;
}
}   // namespace f4m_142845770

// @f4 0x1428457b0
namespace f4m_1428457b0 {
typedef unsigned __int64 FilePosition;
struct BSSystemFile {
  unsigned state;
  void setStatus(unsigned code) { state = (state & 0x80000000u) | code; }
  void *file;
};
extern int FUN_141b47920(BSSystemFile *, const void *, FilePosition, FilePosition &);
extern void FUN_141b46fa0(BSSystemFile *);
extern const void *DAT_143097dd8[];
struct PackedGeometry {
  void *source;
  unsigned header[5];
  unsigned allocationSize;
  unsigned dataSize;
  unsigned vertexFormat;
  unsigned char data[1];
};
struct GeometryPage {
  PackedGeometry *entries[1024];
  GeometryPage *next;
};
struct GeometryCursor {
  PackedGeometry **entry;
  GeometryPage *page;
  GeometryCursor(PackedGeometry **p, GeometryPage *owner) : entry(p), page(owner) {}
  void advance() {
    ++entry;
    if (entry >= page->entries + 1024) {
      page = page->next;
      if (page) entry = page->entries;
    }
  }
};
struct BSPackedSharedGeometryBuilder {
  const void **methods;
  GeometryPage *firstPage;
  void *pageAllocator;
  GeometryPage *lastPage;
  void *pageStorage;
  PackedGeometry **last;
  PackedGeometry **first;
  unsigned count;
  char builderState[0x4d];
  bool skipWrite;
  BSSystemFile output;
  PackedGeometry **endEntry() const {
    PackedGeometry **cursor = last;
    if (lastPage && cursor >= lastPage->entries + 1024 && lastPage->next)
      cursor = lastPage->next->entries;
    return cursor;
  }
  GeometryCursor begin() const {
    return first == last ? GeometryCursor(endEntry(), 0) : GeometryCursor(firstPage ? first : 0, firstPage);
  }
  void write(const void *data, FilePosition size, FilePosition &written) {
    int result = FUN_141b47920(&output, data, size, written);
    output.setStatus(result);
  }
};
extern void FUN_141c83380(BSPackedSharedGeometryBuilder *);
void FUN_1428457b0(BSPackedSharedGeometryBuilder *builder) {
  builder->methods = DAT_143097dd8;
  if (!builder->skipWrite) {
    struct FileHeader { unsigned signature, count; };
    FileHeader header = {0x67737062, builder->count};
    FilePosition written = 0;
    builder->write(&header, sizeof(header), written);
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      builder->write((*it.entry)->header, sizeof((*it.entry)->header), written);
    }
    for (GeometryCursor it = builder->begin(), end(builder->endEntry(), 0);
         it.entry != end.entry; it.advance()) {
      PackedGeometry *geometry = *it.entry;
      builder->write(geometry->data, geometry->dataSize, written);
    }
  }
  FUN_141b46fa0(&builder->output);
  FUN_141c83380(builder);
}
}   // namespace f4m_1428457b0

// @f4 0x1428459f0
namespace f4m_1428459f0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct Slot_1428459f0
{
    void* value;

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }
};

struct Source_1428459f0
{
    char pad00[0x50];
    char sub50[0x38];
    uint32_t count;             // 0x88
    char pad8c[0xb0 - 0x8c];
    Slot_1428459f0* slots;      // 0xb0
};

struct Capture_1428459f0
{
    Source_1428459f0* source;
    struct Capture_1428459f0* self;
    void* owner;
    uint8_t* failed;
    Source_1428459f0* source2;
    int* counter;
};

class Owner_1428459f0
{
public:
    char pad00[0xa0];
    bool ok;                    // 0xa0

    void FUN_1428459f0(Source_1428459f0* src);
};

void FUN_142848280(void* sub, Capture_1428459f0* capture);

void Owner_1428459f0::FUN_1428459f0(Source_1428459f0* src)
{
    src->slots = new Slot_1428459f0[src->count];
    int counter = 0;
    uint8_t failed = 0;
    Capture_1428459f0 capture;
    capture.failed = &failed;
    capture.counter = &counter;
    capture.owner = this;
    capture.source2 = src;
    capture.source = src;
    capture.self = (Capture_1428459f0*)&capture.owner;
    FUN_142848280(src->sub50, &capture);
    ok = failed == 0;
}
}   // namespace f4m_1428459f0
