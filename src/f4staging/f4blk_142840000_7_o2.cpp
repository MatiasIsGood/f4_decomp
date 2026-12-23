// src/f4staging/f4blk_142840000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stddef.h>
#include <new>

// @f4 0x1428473d0
namespace f4m_1428473d0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_1428431d0();

void FUN_1428473d0(void)
{
    FUN_1428431d0();
    return;
}
}   // namespace f4m_1428473d0

// @f4 0x1428473f0
namespace f4m_1428473f0 {
struct NiBinaryStream {
  virtual ~NiBinaryStream();
  virtual bool good() const;
  virtual void seek(int);
  virtual size_t tell() const;
  virtual void info(void *);
  virtual size_t readBytes(void *, size_t);
  virtual size_t writeBytes(const void *, size_t);
  template <class T> void writeArray(const T *data, unsigned count) {
    write(data, static_cast<unsigned>(count * sizeof(T)));
  }
  size_t position;
  void write(const void *data, unsigned bytes) {
    position += writeBytes(data, bytes);
  }
};
struct NiStream {
  char streamState[0x3a0];
  NiBinaryStream *output;
};
struct GeometryWriter {
  NiStream *stream;
  template <class T> void write(const T &v) {
    stream->output->write(&v, sizeof(T));
  }
};
struct MeshTransform {
  float matrix[12], position[3], scale;
  void FUN_141b900c0(NiStream *);
};
struct MeshBound {
  float center[3], radius;
  void FUN_141bb2570(NiStream *);
};
struct __declspec(align(16)) MeshPart {
  MeshTransform transform;
  MeshBound bound;
  unsigned id;
};
struct MeshParts : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  MeshPart *begin() const {
    return empty() ? 0 : static_cast<MeshPart *>(data);
  }
  MeshPart *end() const {
    return empty() ? 0 : static_cast<MeshPart *>(data) + size;
  }
};
struct MeshLevels {
  MeshParts *parts;
  unsigned triangles[3], offsets[3], vertexCount;
};
struct GeometryData {
  unsigned __int64 desc;
  unsigned stride() const { return unsigned((desc << 2) & 0x3c); }
};
struct MeshView {
  void *buffer;
  char resourceState[24];
  unsigned indexOffset;
  char *vertices;
  const unsigned short *indices;
  const unsigned short *indexData() const {
    return buffer ? reinterpret_cast<const unsigned short *>(vertices +
                                                             indexOffset)
                  : indices;
  }
};
struct GeometryBufferAccess {
  MeshView *FUN_141d0dd30(GeometryData *, bool);
  void FUN_141d0dec0(MeshView *);
};
extern GeometryBufferAccess DAT_1461e0900;
unsigned FUN_1428473f0(GeometryWriter *writer, GeometryData *geometry,
                       const MeshLevels *levels) {
  unsigned total = 0;
  writer->write(levels->vertexCount);
  unsigned levelCount = 3;
  writer->write(levelCount);
  for (unsigned i = 0; i < 3; ++i) {
    writer->write(levels->triangles[i]);
    total += levels->triangles[i];
    writer->write(levels->offsets[i]);
  }
  unsigned parts = levels->parts->size;
  writer->write(parts);
  for (MeshPart &part : *levels->parts) {
    writer->write(part.id);
    part.transform.FUN_141b900c0(writer->stream);
    part.bound.FUN_141bb2570(writer->stream);
  }
  writer->write(geometry->desc);
  unsigned vertexBytes = geometry->stride() * levels->vertexCount;
  unsigned indexBytes = total * 3 * sizeof(unsigned short);
  MeshView *view = DAT_1461e0900.FUN_141d0dd30(geometry, true);
  writer->stream->output->write(view->vertices, vertexBytes);
  writer->stream->output->writeArray(
      view->indexData(),
      static_cast<unsigned>(indexBytes / sizeof(unsigned short)));
  DAT_1461e0900.FUN_141d0dec0(view);
  return 1;
}
}   // namespace f4m_1428473f0

// @f4 0x142847650
namespace f4m_142847650 {
struct Inner {
    uint8_t unknown000[0xb0];
    void** unknown0b0;
};

struct Object {
    void* unknown000;
    uint8_t* unknown008;
    Inner* unknown010;
    uint32_t* unknown018;
};

struct Request {
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint32_t unknown00c;
    uint32_t unknown010;
    uint8_t unknown014[0xc];
    uint32_t unknown020;
};

bool FUN_141c83410(void* object, void* context, uint32_t value, uint32_t count, void** element);

bool FUN_142847650(Object* object, void* context, const Request* request)
{
    uint32_t total = request->unknown010 + request->unknown00c + request->unknown008;
    *object->unknown008 = FUN_141c83410(object->unknown000, context, request->unknown020,
        total * 3, &object->unknown010->unknown0b0[*object->unknown018]);
    ++*object->unknown018;
    return *object->unknown008 != 0;
}
}   // namespace f4m_142847650

// @f4 0x1428476c0
namespace f4m_1428476c0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_142846380();

void FUN_1428476c0(void)
{
    FUN_142846380();
    return;
}
}   // namespace f4m_1428476c0

// @f4 0x1428476f0
namespace f4m_1428476f0 {
struct OutputStream {
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual uint64_t Write(const void* source, uint64_t size);

    uint64_t bytesWritten;
};

struct SaveContext {
    uint64_t field_00;
    char field_08[0x398];
    OutputStream* stream;

    void Write(const void* source, uint64_t size) {
        OutputStream* output = stream;
        output->bytesWritten += output->Write(source, size);
    }
};

struct Owner {
    uint64_t field_00;
    SaveContext* context;
};

struct ElementTail {
    uint64_t field_00;
    uint64_t field_08;
};

struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    ElementTail tail;
    uint32_t value;
    uint32_t field_54;
    uint64_t field_58;
};

struct ElementArray {
    Element* data;
    uint32_t capacity;
    uint32_t field_0c;
    uint32_t size;

    bool empty() { return size == 0; }
    Element* begin() { return empty() ? 0 : data; }
    Element* end() { return empty() ? 0 : data + size; }
};

struct Record {
    ElementArray* elements;
    float first[3];
    float second[3];
    uint32_t field_20;
};

void FUN_141b900c0(Element* element, SaveContext* context);
void FUN_141bb2570(ElementTail* tail, SaveContext* context);

// src: reasoned name (the PDB's <lambda_77732676595522dbe41a97ff2e1c5df2>::operator() in BSShader/BSPackedCombinedGeomDataExtra.cpp, which saves one combined-geometry record: level count, bounds axes, elements) 0x1428476f0
int SaveCombinedGeomRecord(Owner* owner, uint64_t* apData, Record* arData) {
    Record* r = arData;
    owner->context->Write(&r->field_20, 4);
    uint32_t uilevels = 3;
    owner->context->Write(&uilevels, 4);
    for (int i = 0; i != 3; ++i) {
        owner->context->Write(&r->first[i], 4);
        owner->context->Write(&r->second[i], 4);
    }
    uint32_t count = r->elements->size;
    owner->context->Write(&count, 4);
    ElementArray* elements = r->elements;
    Element* end = 0;
    Element* begin = end;
    uint64_t size = elements->size;
    if ((uint32_t)size != 0) {
        begin = elements->data;
        end = begin + size;
    }
    for (Element* element = begin; element != end; ++element) {
        owner->context->Write(&element->value, 4);
        FUN_141b900c0(element, owner->context);
        FUN_141bb2570(&element->tail, owner->context);
    }
    uint64_t* h = apData;
    owner->context->Write(h, 8);
    return 1;
}
}   // namespace f4m_1428476f0

// @f4 0x1428478a0
namespace f4m_1428478a0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1428478a0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1428478a0

// @f4 0x142847920
namespace f4m_142847920 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_142847920(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_142847920

// @f4 0x1428479b0
namespace f4m_1428479b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1428479b0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1428479b0

// @f4 0x1428479d0
namespace f4m_1428479d0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1428479d0(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1428479d0

// @f4 0x142847a20
namespace f4m_142847a20 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_142847a20(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_142847a20

// @f4 0x142847a40
namespace f4m_142847a40 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* apManager, void* apArg);

bool FUN_142847a40(void* apArg)
{
	FUN_1400ee6d0(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_142847a40

// @f4 0x142847b80
namespace f4m_142847b80 {
typedef uint64_t code_t(...);

uint8_t FUN_141c83410(int64_t a1, int64_t* a2, int a3, int a4, uint64_t a5);

bool FUN_142847b80(int64_t* a1, uint64_t a2, int64_t a3)
{
    int64_t shapeData;
    uint8_t accepted;
    uint64_t* context;
    uint32_t shapeSum;
    uint64_t extra;

    shapeData = *(int64_t *)(*a1 + 0x78) + (0xffffffff & a3) * 0x28;
    context = (uint64_t *)a1[1];
    shapeSum = *(int *)(shapeData + 0x10) + *(int *)(shapeData + 0xcu) + *(int32_t *)(8 + shapeData);
    extra = *(uint64_t *)(*(uint64_t *)((uint8_t*)context + 0x10) + 0xb0) + (int64_t)*(unsigned int *)context[3u] * 8;
    accepted = FUN_141c83410(*context, (int64_t *)(a2), *(uint32_t *)(shapeData + 0x20), shapeSum * 3, extra);
    *(uint8_t *)context[1] = accepted;
    *(int *)context[3] = *(int32_t *)context[3] + 1;
    return *(char *)context[1] != '\0';
}
}   // namespace f4m_142847b80

// @f4 0x142847c40
namespace f4m_142847c40 {
void FUN_142847c60(void* apThis);

void* FUN_142847c40(void* apThis)
{
	FUN_142847c60(apThis);
	return apThis;
}
}   // namespace f4m_142847c40

// @f4 0x142847c60
namespace f4m_142847c60 {
struct Object;
struct Localm18;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	Member18_Object k18;
};

struct Localm18
{
	void** pVtable;
	Object* p8;
};

extern void* DAT_142c49db8[];
void FUN_141b10d00(void*);
unsigned char FUN_141b10d50(void*, void*, unsigned int, unsigned int);
void FUN_142849250(Object*, void*, unsigned int);

Object* FUN_142847c60(Object* apThis, unsigned int auiArg1, unsigned int auiArg2, unsigned char auiArg3)
{
	Localm18 kLocalm18;
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	FUN_141b10d00(&apThis->k18);
	kLocalm18.p8 = apThis;
	kLocalm18.pVtable = DAT_142c49db8;
	unsigned char r1 = FUN_141b10d50(&apThis->k18, &kLocalm18, (unsigned int)auiArg1, 1);
	if ((unsigned char)r1)
	{
	FUN_142849250(apThis, &auiArg3, (unsigned int)auiArg2);
	}
	return apThis;
}
}   // namespace f4m_142847c60

// @f4 0x142847cf0
namespace f4m_142847cf0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_142847cf0: hash a 64-bit value with the supplied seed.
uint32_t FUN_142847cf0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_142847cf0

// @f4 0x142847d10
namespace f4m_142847d10 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_142847d10(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_142847d10

// @f4 0x142847d30
namespace f4m_142847d30 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_142847d30: hash a 64-bit value with the supplied seed.
uint32_t FUN_142847d30(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_142847d30

// @f4 0x142847d50
namespace f4m_142847d50 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_142847d50(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_142847d50

// @f4 0x142847e40
namespace f4m_142847e40 {
class NiPoint3 {
    float x, y, z;
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
class NiBound {
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
public:
    NiBound(const NiBound& rhs) : m_kCenter(rhs.m_kCenter), m_fRadius(rhs.m_fRadius) {
        m_iRadiusAsInt = rhs.m_iRadiusAsInt;
    }
};

template<unsigned Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    protected:
        void* data;
        unsigned capacity;
    };
};
template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

typedef BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::Allocator> BoundArray;

template<> template<>
// src: PC_PDB_2019 0x142847e40
void BoundArray::ConstructItems<const NiBound&>(unsigned aiStartIndex, unsigned aiCount, const NiBound& aP0) {
    NiBound* next = static_cast<NiBound*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiBound(aP0);
}
}   // namespace f4m_142847e40

// @f4 0x142847fd0
namespace f4m_142847fd0 {
struct HashEntry_142847fd0 {
    uint64_t key;
    uint32_t value;
    uint32_t pad0C;
    HashEntry_142847fd0* next;
};

struct HashIterator_142847fd0 {
    typedef HashEntry_142847fd0 Entry;

    HashIterator_142847fd0(Entry* entries, uint32_t capacity) : current(0), end(0)
    {
        if (entries) {
            current = entries;
            end = entries + capacity;
            while (OnFreeSlot()) {
                ++current;
            }
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }

    HashIterator_142847fd0& operator++()
    {
        do {
            ++current;
        } while (current < end && !current->next);
        return *this;
    }

    bool operator!=(const Entry* other) const { return current != other; }

    Entry* current;
    Entry* end;
};

struct HashTable_142847fd0 {
    typedef HashEntry_142847fd0 Entry;
    typedef HashIterator_142847fd0 Iterator;

    Iterator begin() const { return Iterator(entries, capacity); }
    Entry* end() const
    {
        if (entries) {
            return entries + capacity;
        }
        return 0;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk18;
    Entry* entries;
};

struct Record_142847fd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct RecordOwner_142847fd0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    Record_142847fd0* records;
};

struct VisitContext_142847fd0 {
    RecordOwner_142847fd0* owner;
    void* target;
};

int FUN_1428476f0(void* target, uint64_t key, Record_142847fd0* record);

// Hands every occupied entry's record to the target until it stops returning 1.
void FUN_142847fd0(HashTable_142847fd0* table, VisitContext_142847fd0* context)
{
    HashTable_142847fd0::Iterator it = table->begin();
    HashEntry_142847fd0* last = table->end();
    int result = 1;
    for (; it != last && result == 1; ++it) {
        uint64_t key = it.current->key;
        Record_142847fd0* records = context->owner->records;
        result = FUN_1428476f0(context->target, key, &records[it.current->value]);
    }
}
}   // namespace f4m_142847fd0
