// src/f4staging/f4blk_141b90000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x141b9c240
namespace f4m_141b9c240 {
void FUN_141b94a50();

void FUN_141b9c240(void)
{
    FUN_141b94a50();
    return;
}
}   // namespace f4m_141b9c240

// @f4 0x141b9c250
namespace f4m_141b9c250 {
void FUN_141b94a60();

void FUN_141b9c250(void)
{
    FUN_141b94a60();
    return;
}
}   // namespace f4m_141b9c250

// @f4 0x141b9c260
namespace f4m_141b9c260 {
// FUN_141b9c260: 357 bytes, BSGeometrySegmentData, virtual function slot 30.
// Real name (PC_PDB_2019): BSGeometrySegmentData::SaveBinary
// src: PC_PDB_2019 0x141b9c260

class NiStream;

// The byte sink a NiStream writes through. The game calls its Write virtual at
// vtable offset 0x30 and accumulates the returned byte count in a 64-bit field
// at +0x8.
struct NiBinaryStream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual uint64_t Write(const void* pvData, uint32_t uiSize);  // +0x30

    uint64_t m_uiBytesWritten;  // +0x8
};

class NiStream {
public:
    uint8_t m_unknown000[0x3a0];
    NiBinaryStream* m_pkWriter;  // +0x3a0
};

// One saved segment. The runtime size of the array elements is 0x14.
struct BSGeometrySegment {
    uint32_t m_uiStartIndex;     // +0x00
    uint32_t m_uiNumPrimitives;  // +0x04
    uint32_t m_uiStartVertex;    // +0x08
    uint32_t m_uiNumVertices;    // +0x0c
    uint32_t m_uiUnk10;          // +0x10
};

struct BSGeometrySegmentSharedData;

class NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);
};

class BSGeometrySegmentData : public NiObject {
public:
    virtual void SaveBinary(NiStream& kStream);

private:
    void RemoveEmptySubSegments();

    uint8_t m_unknown008[8];                      // +0x08
    BSGeometrySegmentSharedData* m_pkShared;      // +0x10
    BSGeometrySegment* m_pkSegments;              // +0x18
    uint8_t m_unknown020[0x0c];                   // +0x20
    uint32_t m_uiUnk2C;                           // +0x2c
    uint32_t m_uiSegmentCount;                    // +0x30
    uint32_t m_uiUnk34;                           // +0x34
};

struct BSGeometrySegmentSharedData {
    void SaveBinary(NiStream& kStream);
};

void BSGeometrySegmentData::SaveBinary(NiStream& kStream) {
    RemoveEmptySubSegments();
    NiObject::SaveBinary(kStream);

    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiUnk34, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiUnk2C, 4);
    }
    {
        NiBinaryStream* pWriter = kStream.m_pkWriter;
        pWriter->m_uiBytesWritten += pWriter->Write(&m_uiSegmentCount, 4);
    }

    for (uint32_t i = 0; i < m_uiSegmentCount; ++i) {
        BSGeometrySegment* pSegment = &m_pkSegments[i];
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiStartIndex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiNumPrimitives, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiStartVertex, 4);
        }
        {
            NiBinaryStream* pWriter = kStream.m_pkWriter;
            pWriter->m_uiBytesWritten += pWriter->Write(&pSegment->m_uiNumVertices, 4);
        }
    }

    if (m_pkShared)
        m_pkShared->SaveBinary(kStream);
}
}   // namespace f4m_141b9c260

// @f4 0x141b9c3d0
namespace f4m_141b9c3d0 {
void FUN_141b94a90();

void FUN_141b9c3d0(void)
{
    FUN_141b94a90();
    return;
}
}   // namespace f4m_141b9c3d0

// @f4 0x141b9c4b0
namespace f4m_141b9c4b0 {
// BSGeometrySegmentData vtable.  src: RTTI (??_7BSGeometrySegmentData@@6B@)
extern "C" char DAT_142e14af8[];

// The base constructor.  src: traced callee
extern "C" void FUN_141b94ee0(void* p);

// The segment initialiser.  src: traced callee
extern "C" void FUN_141b9e210(void* p, int a2, int a3);

// The geometry segment data.  src: RTTI (BSGeometrySegmentData)
struct BSGeometrySegmentData {
    void* m_pVTable;       // +0x00
    uint8_t m_pad008[8];
    uint64_t m_uField10;   // +0x10
    uint64_t m_uField18;   // +0x18
    uint64_t m_uField20;   // +0x20
    uint8_t m_pad028[0x10];
    uint32_t m_uField38;   // +0x38
};

// Constructs the geometry segment data.  src: RTTI (BSGeometrySegmentData)
BSGeometrySegmentData* FUN_141b9c4b0(BSGeometrySegmentData* self)
{
    FUN_141b94ee0(self);
    self->m_pVTable = DAT_142e14af8;

    uint64_t* pField10 = &self->m_uField10;
    *pField10 = 0;
    self->m_uField18 = 0;
    self->m_uField20 = 0;
    self->m_uField38 = 0;

    FUN_141b9e210(self, 0, 0);
    return self;
}
}   // namespace f4m_141b9c4b0

// @f4 0x141b9c500
namespace f4m_141b9c500 {
extern "C" void FUN_141b94ee0(void* self);
extern "C" void FUN_141b9e210(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_141b9fcd0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142e14af8;
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct RefCounted_141b9c500 {
    volatile long refCount;
};

struct Cls_141b9c500 {
    void* vftable;
    uint8_t unk08[8];
    void* unk10;
    void* unk18;
    void* unk20;
    uint8_t unk28[0x10];
    uint32_t unk38;
};

extern "C" Cls_141b9c500* FUN_141b9c500(Cls_141b9c500* self, uint32_t a, uint32_t b, void** src)
{
    FUN_141b94ee0(self);
    self->vftable = &DAT_142e14af8;
    void* p = *src;
    self->unk10 = p;
    RefCounted_141b9c500* q = static_cast<RefCounted_141b9c500*>(*src);
    if (q != nullptr) {
        _InterlockedIncrement(&q->refCount);
    }
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk38 = 0;
    FUN_141b9e210(self, a, b);
    RefCounted_141b9c500* r = static_cast<RefCounted_141b9c500*>(*src);
    if (r != nullptr) {
        if (_InterlockedDecrement(&r->refCount) == 0) {
            FUN_141b9fcd0(r);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, r, false);
        }
    }
    return self;
}
}   // namespace f4m_141b9c500

// @f4 0x141b9c5c0
namespace f4m_141b9c5c0 {
extern "C" {
void FUN_141b94ee0(void* obj);
void FUN_141b9e210(void* obj, uint32_t a, uint32_t b);
extern char DAT_142e14af8;
}

struct BSGeometrySegmentData {
    void* vptr;
    char pad08[8];
    void* field10;
    void* field18;
    void* field20;
    char pad28[0x10];
    uint32_t field38;
};

// Constructs a geometry segment record and registers it with the segment table.
BSGeometrySegmentData* FUN_141b9c5c0(BSGeometrySegmentData* self, uint32_t a, uint32_t b)
{
    FUN_141b94ee0(self);
    self->vptr = &DAT_142e14af8;
    memset(&self->field10, 0, sizeof(self->field10));
    self->field18 = nullptr;
    self->field20 = nullptr;
    self->field38 = 0;
    FUN_141b9e210(self, a, b);
    return self;
}
}   // namespace f4m_141b9c5c0

// @f4 0x141b9c620
namespace f4m_141b9c620 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern volatile long DAT_145c08e70;   // live NiRefObject count

void FUN_141b0f450(void* manager, int* state);

inline void Free_141b9c620(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    virtual ~NiRefObject() throw() { _InterlockedDecrement(&DAT_145c08e70); }
    virtual void DeleteThis() throw();

    volatile long refCount;   // 0x08
};

struct Shared_141b9c620
{
    volatile long refCount;
};

void FUN_141b9fcd0(Shared_141b9c620* shared) throw();

// src: RTTI (vtable ??_7BSGeometrySegmentData@@6B@)
class BSGeometrySegmentData : public NiRefObject
{
public:
    virtual ~BSGeometrySegmentData() throw();

    Shared_141b9c620* shared;   // 0x10
    void* buffer1;              // 0x18
    void* buffer2;              // 0x20
};

BSGeometrySegmentData::~BSGeometrySegmentData() throw()
{
    Free_141b9c620(buffer1);
    Free_141b9c620(buffer2);
    Shared_141b9c620* p = shared;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
    {
        FUN_141b9fcd0(p);
        Free_141b9c620(p);
    }
}
}   // namespace f4m_141b9c620

// @f4 0x141b9c710
namespace f4m_141b9c710 {
class MemoryManager {
public:
  void *Allocate(size_t size, unsigned alignment, bool aligned);
  void Deallocate(void *ptr, bool aligned);
};
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *apInstanceBuffer, unsigned *apuiInitFence);
inline MemoryManager &GetMemoryManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return *reinterpret_cast<MemoryManager *>(DAT_1438cc980);
}
struct SegmentAllocation {
  static void *operator new[](size_t size) { return GetMemoryManager().Allocate(size,0,false); }
  static void operator delete[](void *ptr) { GetMemoryManager().Deallocate(ptr,false); }
};
struct BSGeometrySegmentSharedData;
extern void *FUN_141b9fdd0(void *self, const void *aRhs);
class BSGeometrySegmentData {
  struct Segment : SegmentAllocation {
    unsigned start, count, parent, children;
    bool enabled;
    Segment() : start(0), count(0), parent(~0u), children(0), enabled(false) {}
  };
  struct DrawData : SegmentAllocation { unsigned start, count; };
  char niObject[16];
  BSGeometrySegmentSharedData *spSharedData;
  Segment *pSegments;
  DrawData *pSegmentDrawData;
  unsigned uiNumDraws,uiNumSegments,uiTotalNumSegments,uiTotalNumPrimitives,uiSegToZeroMap;
  bool bSegmentsChanged,bIgnoreSegments;
public:
  void CopyFrom(const BSGeometrySegmentData &arOther);
};
// src: PC_PDB_2019 0x141b9c710
void BSGeometrySegmentData::CopyFrom(const BSGeometrySegmentData &arOther) {
  FUN_141b9fdd0(&spSharedData,&arOther.spSharedData);
  if (arOther.uiTotalNumSegments != uiTotalNumSegments || arOther.uiNumSegments != uiNumSegments) {
    delete[] pSegments;
    delete[] pSegmentDrawData;
    pSegments=0;
    pSegmentDrawData=0;
    uiNumSegments=arOther.uiNumSegments;
    uiTotalNumSegments=arOther.uiTotalNumSegments;
    if (uiTotalNumSegments) {
      pSegments=new Segment[uiTotalNumSegments];
      pSegmentDrawData=new DrawData[uiTotalNumSegments];
    }
  }
  for (unsigned i=0;i<uiTotalNumSegments;++i)
    pSegments[i]=arOther.pSegments[i];
  uiTotalNumPrimitives=arOther.uiTotalNumPrimitives;
  bIgnoreSegments=arOther.bIgnoreSegments;
  memset(pSegmentDrawData,0,sizeof(DrawData)*uiTotalNumSegments);
  uiNumDraws=0;
  bSegmentsChanged=true;
}
}   // namespace f4m_141b9c710

// @f4 0x141b9c940
namespace f4m_141b9c940 {
struct GeometrySegment {
    unsigned firstIndex, triangles, parent, children, flags;
    void clear() {
        firstIndex = 0;
        triangles = 0;
    }
};

struct SegmentMap {
    void *metadata[3];
    unsigned *indices;
};

struct BSGeometrySegmentData {
    void *vtable;
    unsigned references;
    SegmentMap *map;
    GeometrySegment *segments;
    void *materials;
    unsigned capacity, segmentCount, totalCount, materialCount, defaultSegment;
    bool dirty;

    unsigned locate(unsigned segment, unsigned child = 0xff) const {
        segment = segment == defaultSegment ? 0u : segment;
        unsigned index = ~0u;
        if (segment < segmentCount) {
            if (map) {
                unsigned first = map->indices[segment];
                if (child == 0xff)
                    index = first;
                else if (segments[first].children > child)
                    index = (1 + child) + first;
            } else if (child == 0xff)
                index = segment;
        }
        return index;
    }
    void FUN_141b9c940(unsigned segment, unsigned child, unsigned triangles, bool reset);
};

void BSGeometrySegmentData::FUN_141b9c940(unsigned segment, unsigned child, unsigned triangles,
                                          bool reset) {
    bool subsegment = child != 0xff;
    unsigned selected = locate(segment, child);
    GeometrySegment &entry = segments[selected];
    unsigned parent = entry.parent;
    if (reset) {
        entry.firstIndex = 0;
        for (unsigned i = 0; i < totalCount; ++i) {
            GeometrySegment &part = segments[i];
            if (i == selected || i == parent) {
                part.firstIndex = 0;
                part.triangles = triangles;
            } else
                part.clear();
        }
        if (entry.children > 0)
            segments[locate(segment) + 1].triangles = triangles;
    } else {
        unsigned delta = triangles - entry.triangles;
        entry.triangles = triangles;
        unsigned indices = 3 * delta;
        if (parent != ~0u) {
            GeometrySegment &owner = segments[parent];
            owner.triangles += delta;
            unsigned end = parent + 1 + owner.children;
            for (unsigned i = selected + 1; i < end; ++i)
                segments[i].clear();
        }
        if (entry.children) {
            unsigned last = entry.firstIndex / 3 + triangles;
            unsigned begin = selected + 1;
            unsigned end = begin + entry.children;
            for (unsigned i = begin; i < end; ++i) {
                GeometrySegment &part = segments[i];
                unsigned first = part.firstIndex / 3;
                unsigned stop = first + part.triangles;
                if (first >= last)
                    part.clear();
                else if (stop > last)
                    part.triangles = last - first;
            }
        }
        if (subsegment || segment < segmentCount - 1) {
            unsigned next = subsegment ? selected + 1 : locate(segment + 1);
            for (unsigned i = next; i < totalCount; ++i)
                segments[i].firstIndex += indices;
        }
    }
    dirty = true;
}
}   // namespace f4m_141b9c940

// @f4 0x141b9cba0
namespace f4m_141b9cba0 {
// Checks that the segment tree of a geometry is consistent: every parent and child index is in range, children
// follow their parent and fit inside it, and the shared sub-index table names only top-level segments.

// One segment of a geometry's index buffer.  src: reasoned name
struct BSGeometrySegment {
    uint32_t startIndex;     // src: reasoned name
    uint32_t numPrimitives;  // src: reasoned name
    uint32_t parentIndex;    // src: reasoned name
    uint32_t numChildren;    // src: reasoned name
    uint32_t unk10;
};

// The per-geometry table of top-level segments.  src: reasoned name
struct BSGeometrySegmentSharedData {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t numTopLevelSegments;  // src: reasoned name
    uint32_t numSegments;          // src: reasoned name
    uint32_t* topLevelSegments;    // src: reasoned name
};

// src: PC_PDB_2019 (class name)
class BSGeometrySegmentData {
public:
    enum {
        kNoParent = 0xFFFFFFFF  // src: reasoned name
    };

    bool IsValid() const;

    uint64_t unk00;
    uint64_t unk08;
    BSGeometrySegmentSharedData* sharedData;  // src: reasoned name
    BSGeometrySegment* segments;              // src: reasoned name
    uint64_t unk20;
    uint32_t unk28;
    uint32_t numTopLevelSegments;  // src: reasoned name
    uint32_t numSegments;          // src: reasoned name
};

// src: PC_PDB_2019 0x141b9cba0
bool BSGeometrySegmentData::IsValid() const
{
    if (numTopLevelSegments > numSegments) {
        return false;
    }
    if (numTopLevelSegments < numSegments && !sharedData) {
        return false;
    }
    for (uint32_t i = 0; i < numSegments; ++i) {
        const BSGeometrySegment& segment = segments[i];
        if (segment.parentIndex != kNoParent) {
            if (segment.parentIndex >= numSegments || segment.numChildren != 0) {
                return false;
            }
        }
        if (segment.numChildren >= numSegments) {
            return false;
        }
        if (segment.parentIndex != kNoParent) {
            const BSGeometrySegment& parent = segments[segment.parentIndex];
            if (parent.numPrimitives < segment.numPrimitives) {
                return false;
            }
            if (segment.numPrimitives != 0 && parent.startIndex > segment.startIndex) {
                return false;
            }
        }
        uint32_t firstChild = i + 1;
        if (segment.numChildren != 0) {
            for (uint32_t child = firstChild; child < firstChild + segment.numChildren; ++child) {
                if (child >= numSegments || segments[child].parentIndex != i) {
                    return false;
                }
            }
        }
        if (sharedData) {
            if (sharedData->numTopLevelSegments != numTopLevelSegments || sharedData->numSegments != numSegments) {
                return false;
            }
            for (uint32_t j = 0; j < numTopLevelSegments; ++j) {
                uint32_t index = sharedData->topLevelSegments[j];
                if (index >= numSegments || segments[index].parentIndex != kNoParent) {
                    return false;
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_141b9cba0

// @f4 0x141b9cd00
namespace f4m_141b9cd00 {
struct FUN_141b9cd00_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t data;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c;
};

extern "C" void FUN_141b9cd00(FUN_141b9cd00_Struct* self)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            uint8_t* entry = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(i) * 0x14;
            if (entry[0x10] >= 1) {
                entry[0x10] = 0;
                self->unk3c = 1;
            }
            ++i;
        } while (i < self->count);
    }
}
}   // namespace f4m_141b9cd00

// @f4 0x141b9cd40
namespace f4m_141b9cd40 {
class NiObject : public NiRefObject {};
class BSGeometrySegmentSharedData;

class BSGeometrySegmentData : public NiObject {
public:
    struct Segment {
        unsigned int startIndex;
        unsigned int numPrimitives;
        unsigned int parentIndex;
        unsigned int childCount;
        unsigned char disableCount;
    };
    struct DrawData;

    void DisableAllSegments();
    BSGeometrySegmentSharedData* spSharedData;
    Segment* pSegments;
    DrawData* pSegmentDrawData;
    unsigned int uiNumDraws;
    unsigned int uiNumSegments;
    unsigned int uiTotalNumSegments;
    unsigned int uiTotalNumPrimitives;
    unsigned int uiSegToZeroMap;
    bool bSegmentsChanged;
    bool bIgnoreSegments;
};

// src: PC_PDB_2019 0x141b9cd40
void BSGeometrySegmentData::DisableAllSegments()
{
    for (unsigned int i = 0; i < uiTotalNumSegments; ++i) {
        unsigned char& count = pSegments[i].disableCount;
        const unsigned char previous = count;
        if (count == 0) {
            ++count;
            if (previous == 0 && count > previous)
                bSegmentsChanged = true;
        }
    }
}
}   // namespace f4m_141b9cd40

// @f4 0x141b9cd80
namespace f4m_141b9cd80 {
// One hashed name entry in the index table.  src: reasoned name
struct NameEntry {
    char pad00[4];
    uint32_t hash;      // +0x04
    char pad08[0x20];
};

// The per-object index: a name-to-slot map and the entries it names.
// src: reasoned name
struct NameIndex {
    char pad00[0x18];
    uint32_t* slots;       // +0x18
    NameEntry* entries;    // +0x20
};

// One object's range of entries: the count sits at 0xC of a 0x14-byte record.
// src: reasoned name
struct RangeEntry {
    char pad00[0xC];
    uint32_t count;        // +0x0C
    uint32_t extra;        // +0x10
};

// The stream object this lookup runs on.  src: reasoned name
struct NameTable {
    char pad00[0x10];
    NameIndex* index;      // +0x10
    RangeEntry* ranges;    // +0x18
    char pad20[0xC];
    uint32_t rangeCount;   // +0x2C
    char pad30[8];
    uint32_t defaultSlot;  // +0x38
};

// Returns the name carried by the argument.  src: reasoned name
extern "C" const void* FUN_141b41fe0(void* argument);

// Hashes the name into the caller's word.  src: reasoned name
extern "C" uint32_t* FUN_141b10470(uint32_t* hash, const void* name, int mode, int seed);

// Allocates the record that receives a matched slot.  src: reasoned name
extern "C" uint32_t* FUN_141ba05a0(void* context);

// Looks the argument's name up among the object's entries, from the object's
// starting slot to the end of its range, and records the relative slot in a
// freshly allocated record.  src: reasoned name
void FUN_141b9cd80(NameTable* self, uint32_t index, void* argument, void* context)
{
    const void* name = FUN_141b41fe0(argument);
    uint32_t hash;
    FUN_141b10470(&hash, name, 1, 0);

    if (index == self->defaultSlot)
        index = 0;

    uint32_t slot = 0xFFFFFFFF;
    if (index < self->rangeCount)
        slot = self->index ? self->index->slots[index] : index;

    uint32_t first = slot + 1;
    uint32_t end = self->ranges[slot].count + first;

    for (uint32_t i = first; i < end; ++i)
    {
        if (self->index->entries[i].hash == hash)
        {
            uint32_t* found = FUN_141ba05a0(context);
            if (found)
                *found = i - first;
        }
    }
}
}   // namespace f4m_141b9cd80

// @f4 0x141b9ce60
namespace f4m_141b9ce60 {
struct Name {
  const char *value;
};
struct SegmentNames {};
const char *FUN_141b9a770(SegmentNames *, unsigned);
void FUN_141b41d40(Name *, const char *);
void FUN_141b41e60(Name *);
extern const char *DAT_145c08ef8;
struct SegmentMapping {
  char geometry[0x18];
  unsigned *indices;
  void *segmentState;
  SegmentNames names;
};
struct Segment {
  unsigned first, start, flags, count, bone;
};
struct Segments {
  char header[0x10];
  SegmentMapping *mapping;
  Segment *segments;
  char meshState[0xc];
  unsigned count;
  char indexState[8];
  unsigned root;
};
struct ScrapHeap;
void *FUN_141b13f70(ScrapHeap *, size_t, size_t);
struct Block {
  unsigned values[32];
  Block *next;
};
struct IndexIter {
  unsigned *position;
  Block *block;
  IndexIter(unsigned *p, Block *b) : position(p), block(b) {}
  IndexIter(const IndexIter &rhs) : position(rhs.position), block(rhs.block) {}
  void next() {
    ++position;
    if (position >= block->values + 32) {
      block = block->next;
      if (block)
        position = block->values;
    }
  }
};
struct IndexList {
  ScrapHeap *heap;
  Block *head, **tailLink, *tail, *freeList;
  unsigned *write, *read;
  unsigned count;
  IndexIter end() const {
    unsigned *p = write;
    if (tail && p >= tail->values + 32 && tail->next)
      p = tail->next->values;
    return IndexIter(p, 0);
  }
  IndexIter begin() const {
    return read == write ? end() : IndexIter(head ? read : 0, head);
  }
};
// src: REASONED, segment-name lookup and unique index collection.
void CollectMatchingSubsegments(Segments *geometry, unsigned segment,
                                const Name &name, IndexList *out,
                                bool allowDefault) {
  unsigned index = segment == geometry->root ? 0 : segment;
  unsigned mapped = ~0u;
  if (index < geometry->count)
    mapped = geometry->mapping ? geometry->mapping->indices[index] : index;
  unsigned count = geometry->segments[mapped].count;
  for (unsigned i = 0; i < count; ++i) {
    Name bone;
    FUN_141b41d40(&bone,
                  FUN_141b9a770(&geometry->mapping->names,
                                ((segment & 255) << 16) | ((i & 255) << 8)));
    if (bone.value == name.value ||
        (allowDefault && bone.value == DAT_145c08ef8)) {
      IndexIter it = out->begin();
      IndexIter end = out->end();
      bool found = false;
      for (; it.position != end.position; it.next())
        if (*it.position == i) {
          found = true;
          break;
        }
      if (!found) {
        if (!out->tail || out->write == out->tail->values + 32) {
          Block *block = out->freeList;
          if (block)
            out->freeList = block->next;
          else
            block = static_cast<Block *>(
                FUN_141b13f70(out->heap, sizeof(Block), 16));
          if (block) {
            block->next = 0;
            *out->tailLink = block;
            out->tailLink = &block->next;
          } else
            block = 0;
          out->tail = block;
          out->write = reinterpret_cast<unsigned *>(block);
          if (!out->read)
            out->read = out->write;
        }
        ++out->count;
        new (out->write++) unsigned(i);
      }
    }
    FUN_141b41e60(&bone);
  }
}
}   // namespace f4m_141b9ce60
