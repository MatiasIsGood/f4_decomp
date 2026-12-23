// src/f4staging/f4blk_142840000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"

// @f4 0x142846200
namespace f4m_142846200 {
class NiStream;

class BSPackedCombinedSharedGeomDataExtra {
public:
    virtual void LinkObject(NiStream& stream);
};

// src: RTTI identifies the owner. The modding community documents this NiObject slot.
void BSPackedCombinedSharedGeomDataExtra::LinkObject(NiStream& stream)
{
}
}   // namespace f4m_142846200

// @f4 0x142846210
namespace f4m_142846210 {
void FUN_141b96450();

void FUN_142846210(void)
{
    FUN_141b96450();
    return;
}
}   // namespace f4m_142846210

// @f4 0x142846220
namespace f4m_142846220 {
typedef uint64_t (*vt_t)(int64_t, void*, uint64_t);

void FUN_141b964a0();
void FUN_142847fd0(void*, void*);

void FUN_142846220(int64_t a1, int64_t a2)
{
    struct Inner { void* a; void* b; };
    struct Outer { void* a; Inner* p; };
    int64_t* pl1;
    int64_t l2;
    int count;
    Inner inner;
    Outer outer;

    FUN_141b964a0();
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x90), 8));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(0x3a0 + a2);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x98), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0x9c), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0xa0), 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, (void*)(a1 + 0xa4), 4));
    pl1[1] = pl1[1] + l2;
    count = *(int32_t*)(a1 + 0x88);
    pl1 = *(int64_t**)(a2 + 0x3a0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, &count, 4));
    pl1[1] = pl1[1] + l2;
    pl1 = *(int64_t**)(a2 + 0x3a0);
    uint32_t n = *(uint32_t*)(a1 + 0x88);
    void* buf = *(void**)(a1 + 0xb0);
    l2 = (int64_t)((*(vt_t*)(*(int64_t*)pl1 + 0x30))((int64_t)pl1, buf, n * 8));
    pl1[1] = pl1[1] + l2;
    inner.a = (void*)a1;
    inner.b = (void*)a2;
    outer.a = (void*)a1;
    outer.p = &inner;
    FUN_142847fd0((void*)(a1 + 0x50), &outer);
}
}   // namespace f4m_142846220

// @f4 0x142846370
namespace f4m_142846370 {
class BSPackedCombinedSharedGeomDataExtra;

bool FUN_142846370(const BSPackedCombinedSharedGeomDataExtra*)
{
    return false;
}
}   // namespace f4m_142846370

// @f4 0x142846440
namespace f4m_142846440 {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 uiValue;
};
extern void* DAT_143097de8[];
void FUN_14283ff40(Object* apThis);

Object* FUN_142846440(Object* apThis)
{
	FUN_14283ff40(apThis);
	apThis->pVtable = DAT_143097de8;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_142846440

// @f4 0x142846480
namespace f4m_142846480 {
extern "C" void* DAT_143097de8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_142843260(void* self);

struct BSPackedCombinedSharedGeomDataExtra_142846480 {
    void* vtable;
    uint8_t unk08[0xa8];
    void* ptr0b0;
};

extern "C" void FUN_142846480(BSPackedCombinedSharedGeomDataExtra_142846480* self)
{
    void* p = self->ptr0b0;
    self->vtable = &DAT_143097de8;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, p, false);
    FUN_142843260(self);
}
}   // namespace f4m_142846480

// @f4 0x142846500
namespace f4m_142846500 {
extern "C" void FUN_141c81570(void* self);
extern "C" void FUN_141b11720(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141b11790(void* self);
extern "C" void FUN_141b0f450(void* self, void* other);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_142846500 {
    uint8_t unk00[0x78];
    void** unk78;
};

struct Entry_142846500 {
    void* unk00;
    uint8_t unk08[8];
    uint32_t unk10;
};

extern "C" int FUN_142846500(Cls_142846500* self, void* a2, uint32_t index)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(vtbl) + 0xa8) != 0) {
        FUN_141c81570(a2);
    }
    void** vtbl2 = *reinterpret_cast<void***>(self);
    uint64_t idx = static_cast<uint64_t>(index) * 5;
    void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(vtbl2) + 0x78);
    Entry_142846500* entry = reinterpret_cast<Entry_142846500*>(table[idx]);
    if (entry != nullptr) {
        if (entry->unk00 != nullptr) {
            FUN_141b11720(entry);
            entry->unk10 = 0;
        }
        FUN_141b10fc0(&entry->unk10);
        FUN_141b11790(entry);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
    }
    return 1;
}
}   // namespace f4m_142846500

// @f4 0x1428465c0
namespace f4m_1428465c0 {
class Service_1428465c0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Notify();  // slot 7
};
extern Service_1428465c0* DAT_145c08f08;
struct Object_1428465c0 {
    char pad00[0xa8];
    bool active;  // A8
};

// Calls slot 7 of the service at 0x145c08f08 when the object is active; answers 1.
uint32_t FUN_1428465c0(Object_1428465c0** holder)
{
    if ((*holder)->active) {
        DAT_145c08f08->Notify();
    }
    return 1;
}
}   // namespace f4m_1428465c0

// @f4 0x142846660
namespace f4m_142846660 {
struct Data_142846660 {
    char pad00[0x30];
    int32_t state;   // 30
    char pad34[0x84];
    float weight;    // B8
};
class Object_142846660 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual int Kind();  // slot 54
    char pad08[0x50];
    Data_142846660* data;  // 58
};
void FUN_1427bc560(Object_142846660* object, Data_142846660* data, bool flag);

// For kind 8: runs FUN_1427bc560 when the data's state is 0, then sets its weight to 1.
void FUN_142846660(Object_142846660* object)
{
    if (object->Kind() == 8) {
        if (object->data->state == 0) {
            FUN_1427bc560(object, object->data, true);
        }
        object->data->weight = 1.0f;
    }
}
}   // namespace f4m_142846660

// @f4 0x142846710
namespace f4m_142846710 {
struct MeshStreams {
  const unsigned char *vertices;
  const unsigned short *indices;
};
struct MeshKey {
  const MeshStreams *source;
  unsigned short offset;
};
struct MeshIndexNode {
  MeshKey keys[4];
  MeshIndexNode *children[5];
  int used;
};
struct MeshInsertResult {
  MeshKey key;
  MeshIndexNode *right;
};
struct MeshInsertCount {
  unsigned short *base;
  int count;
};
struct MeshIndex;
extern MeshIndexNode *FUN_141b138a0(MeshIndex *, unsigned);
extern bool FUN_14283eed0(MeshIndex *, MeshIndexNode *, int &,
                          MeshInsertResult &, const MeshStreams *const &,
                          const unsigned short *, MeshInsertCount &, bool);
struct MeshIndex {
  void *allocator;
  int size, capacity;
  MeshIndexNode *root;
  MeshIndexNode *freeList;
  MeshIndexNode *allocate() {
    MeshIndexNode *node = freeList;
    if (node)
      freeList = node->children[0];
    else {
      node = FUN_141b138a0(this, 128);
      capacity += 4;
    }
    return node;
  }
};
struct MeshInstances {
  char metadata[0x10];
  unsigned count;
};
struct MeshPart {
  MeshInstances *instances;
  unsigned triangleCount[3], startIndex[3], vertexCount;
};
struct MeshOutput {
  const unsigned *level;
  MeshIndex *index;
  unsigned short *vertexBase;
  unsigned *sourceStride, *destStride;
  bool *interleaved;
  unsigned char **vertexOutput;
  unsigned *attributeOffset;
  unsigned *indexCount;
  unsigned short **indexOutput;
};
unsigned FUN_142846710(const MeshOutput &out, const MeshStreams *source,
                       const MeshPart &part) {
  if (part.triangleCount[*out.level] > 0) {
    unsigned short base = 0;
    const unsigned char *vertices = source->vertices;
    const unsigned short *indices = source->indices;
    bool added;
    {
      const MeshStreams *key = source;
      const unsigned short *value = out.vertexBase;
      MeshIndex &index = *out.index;
      if (!index.root) {
        MeshIndexNode *node = index.allocate();
        node->used = 0;
        index.root = node;
        node->children[0] = 0;
      }
      MeshIndexNode *old = index.root;
      int split;
      MeshInsertResult result;
      MeshInsertCount count;
      result.key.source = 0;
      result.key.offset = 0;
      result.right = 0;
      split = 0;
      count.base = &base;
      count.count = 1;
      added =
          FUN_14283eed0(&index, old, split, result, key, value, count, true);
      if (split) {
        MeshIndexNode *node = index.allocate();
        node->used = 1;
        node->children[0] = old;
        node->keys[0].source = result.key.source;
        node->keys[0].offset = result.key.offset;
        node->children[1] = result.right;
        index.root = node;
      }
      index.size += count.count;
    }
    bool reused = !added;
    if (!reused)
      base = *out.vertexBase;
    for (unsigned remaining = part.instances->count; remaining; --remaining) {
      unsigned n = part.vertexCount;
      if (!reused) {
        unsigned srcBytes = n * *out.sourceStride,
                 dstBytes = n * *out.destStride;
        if (*out.interleaved) {
          for (unsigned i = 0; i < n; ++i) {
            memcpy_s(*out.vertexOutput + (i * *out.destStride) +
                         *out.attributeOffset,
                     *out.sourceStride, vertices + i * *out.sourceStride,
                     *out.sourceStride);
          }
        } else {
          memcpy_s(*out.vertexOutput, srcBytes, vertices, srcBytes);
        }
        *out.vertexOutput += dstBytes;
        *out.vertexBase += static_cast<unsigned short>(n);
      }
      unsigned count = part.triangleCount[*out.level] * 3;
      *out.indexCount += count;
      unsigned first = part.startIndex[*out.level];
      for (unsigned i = 0; i < count; ++i)
        (*out.indexOutput)[i] =
            static_cast<unsigned short>(indices[first + i] + base);
      *out.indexOutput += count;
      base += static_cast<unsigned short>(n);
    }
  }
  return 1;
}
}   // namespace f4m_142846710

// @f4 0x142846a60
namespace f4m_142846a60 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiMatrix3 {
  float entry[3][4];
  NiPoint3 Rotate(const NiPoint3 &v) const {
    NiPoint3 r;
    r.x = v.x * entry[0][0] + v.y * entry[1][0] + v.z * entry[2][0];
    r.y = v.x * entry[0][1] + v.y * entry[1][1] + v.z * entry[2][1];
    r.z = v.x * entry[0][2] + v.y * entry[1][2] + v.z * entry[2][2];
    return r;
  }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
struct NiBound {
  NiPoint3 center;
  float radius;
  NiBound &operator=(const NiBound &b) {
    float r = b.radius;
    center = b.center;
    radius = r;
    return *this;
  }
};
struct CombinedElement {
  NiTransform transform;
  NiBound bound;
  float scale;
  char pad[12];
};
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
  CombinedElement *begin() const { return size == 0 ? 0 : (CombinedElement *)data; }
  CombinedElement *end() const {
    return size == 0 ? 0 : (CombinedElement *)data + size;
  }
};
struct Entry {
  ElementArray *elements;
  unsigned counts[6];
  unsigned vertexCount;
  unsigned pad;
};
struct Combined {
  char pad0[0x78];
  Entry *entries;
  char pad1[0x98 - 0x80];
  unsigned vertexTotal;
};
struct Container {
  char pad[0x180];
  char bounds[16];
};

extern void FUN_141bc67a0(NiBound *self, const NiBound *pBound);
extern unsigned int FUN_1428491c0(void *self, const NiBound &aValue);
extern void FUN_141b8f880(const NiPoint3 *self, const NiTransform &aTran,
                          NiPoint3 &aTransformedPoint);

struct FlagArray {
  void *pad;
  char *data;
};
struct Vec4 {
  float x, y, z, w;
};

struct lambda_53e3c4f4cda987fbc02499e096156eee {
  Combined *self;
  unsigned &base;
  FlagArray &done;
  bool &haveBound;
  NiBound &bound;
  Container *&container;
  NiPoint3 *&positions;
  unsigned &offset;
  NiPoint3 *&normals;
  bool &scaleAttr;
  Vec4 *&attr;
  unsigned operator()(void *__formal, unsigned aIndex) const;
};
// src: PC_PDB_2019 0x142846a60
unsigned lambda_53e3c4f4cda987fbc02499e096156eee::operator()(
    void *__formal, unsigned aIndex) const {
  Entry &entry = self->entries[aIndex];
  if (entry.counts[base] > 0 && !done.data[aIndex]) {
    unsigned count = entry.vertexCount;
    for (CombinedElement &element : *entry.elements) {
      CombinedElement *e = &element;
      if (haveBound) {
        FUN_141bc67a0(&bound, &e->bound);
      } else {
        bound = e->bound;
        haveBound = true;
      }
      if (container)
        FUN_1428491c0(container->bounds, e->bound);
      float scale = e->scale;
      for (unsigned i = 0; i < count; ++i) {
        NiPoint3 p;
        FUN_141b8f880(&positions[offset + i], e->transform, p);
        positions[offset + i] = p;
        normals[offset + i] = e->transform.rotate.Rotate(normals[offset + i]);
        normals[self->vertexTotal + offset + i] =
            e->transform.rotate.Rotate(normals[self->vertexTotal + offset + i]);
        normals[offset + 2 * self->vertexTotal + i] =
            e->transform.rotate.Rotate(normals[offset + 2 * self->vertexTotal + i]);
        if (scaleAttr) {
          attr[offset + i].x *= scale;
          attr[offset + i].y *= scale;
          attr[offset + i].z *= scale;
        }
      }
      offset += count;
    }
    done.data[aIndex] = 1;
  }
  return 1;
}
}   // namespace f4m_142846a60
