// src/f4staging/f4blk_142510000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x142510020
namespace f4m_142510020 {
struct Visitor_142510020 {
    virtual void Unused0();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's second virtual function).
void FUN_142510020(void* object, Visitor_142510020* visitor)
{
    visitor->Visit(object);
}
}   // namespace f4m_142510020

// @f4 0x142510040
namespace f4m_142510040 {
struct BSNavmeshTriangleEdgePortal
{
    uint32_t meshID;
    uint16_t triangleIndex;
    uint8_t edgeIndex;

    bool IsValid() const;
};

// src: PC_PDB_2019 0x142510040
bool BSNavmeshTriangleEdgePortal::IsValid() const
{
    bool valid = true;
    if (meshID == 0)
        valid = false;
    else if (triangleIndex == UINT16_MAX)
        valid = false;
    else if (edgeIndex >= 3)
        valid = false;
    return valid;
}
}   // namespace f4m_142510040

// @f4 0x142510070
namespace f4m_142510070 {
struct Cls_142510070 {
    void* unk00;
    uint16_t unk08;
};

struct Vtbl_142510070 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
};

extern "C" void FUN_142510070(Cls_142510070* self, Vtbl_142510070** obj)
{
    Vtbl_142510070* v = *obj;
    reinterpret_cast<void(*)(void*, uint16_t)>(v->unk30)(obj, self->unk08);
    void* p = self->unk00;
    if (p != nullptr) {
        void** pv = *reinterpret_cast<void***>(p);
        int r = reinterpret_cast<int(*)(void*)>(pv[1])(p);
        Vtbl_142510070* v2 = *obj;
        reinterpret_cast<void(*)(void*, int)>(v2->unk20)(obj, r);
        void* p2 = self->unk00;
        void** pv2 = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, void*)>(pv2[3])(p2, obj);
        return;
    }
    Vtbl_142510070* v3 = *obj;
    reinterpret_cast<void(*)(void*, int)>(v3->unk20)(obj, 0);
}
}   // namespace f4m_142510070

// @f4 0x1425100e0
namespace f4m_1425100e0 {
struct Stream_1425100e0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Write(void* value);
};

void FUN_14250f7f0(Stream_1425100e0* stream, void* object);

// Writes the object's member at +0x8 to the stream (its seventh virtual function), then the rest with FUN_14250f7f0.
void FUN_1425100e0(char* object, Stream_1425100e0* stream)
{
    stream->Write(object + 8);
    FUN_14250f7f0(stream, object);
}
}   // namespace f4m_1425100e0

// @f4 0x142510120
namespace f4m_142510120 {
struct Target_142510120
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Call(); // slot 5
};

struct Object_142510120
{
    void FUN_142510120();

    Target_142510120* target; // 0x00
};

// Forwards to the target.
void Object_142510120::FUN_142510120()
{
    target->Call();
}
}   // namespace f4m_142510120

// @f4 0x142510130
namespace f4m_142510130 {
struct Object
{
    uint64_t unknown000;
    uint16_t unknown008;
};

bool FUN_142510130(Object* object)
{
    bool result = true;
    if (object->unknown000 == 0)
        return false;
    if (object->unknown008 == 0xffff)
        result = false;
    return result;
}
}   // namespace f4m_142510130

// @f4 0x142510150
namespace f4m_142510150 {
// A 3-component float vector.
struct BoundsCorner {
    BoundsCorner(float value) : x(value), y(value), z(value) {}

    float x, y, z;
};

// An axis-aligned box that starts empty (max below min) so the first point sets both corners.
struct EmptyBoundsBox {
    EmptyBoundsBox();

    BoundsCorner max;
    BoundsCorner min;
    void* first;
    void* last;
    uint32_t count;
};

// src: reasoned name (starts the box inverted at -FLT_MAX/+FLT_MAX and clears the rest)
EmptyBoundsBox::EmptyBoundsBox() : max(-3.402823466e+38f), min(3.402823466e+38f), first(0), last(0), count(0)
{
}
}   // namespace f4m_142510150

// @f4 0x142510190
namespace f4m_142510190 {
extern "C" void FUN_141b0f450(void* self, void* arg);
extern "C" void* FUN_141b0e470(void* self);
extern "C" void FUN_141b14580(void* heap, void* ptr);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_142510190 {
    uint8_t unk00[0x18];
    void* unk18;
    void* unk20;
};

extern "C" void FUN_142510190(Cls_142510190* self)
{
    if (self->unk18 != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, self->unk18);
    }
    if (self->unk20 != nullptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* heap = FUN_141b0e470(&DAT_1438cc980);
        FUN_141b14580(heap, self->unk20);
    }
}
}   // namespace f4m_142510190

// @f4 0x142510220
namespace f4m_142510220 {
class ScrapHeap {
public:
  void *Allocate(size_t, size_t);
  void Deallocate(void *);
};
class MemoryManager {
public:
  ScrapHeap *GetThreadScrapHeap();
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
inline MemoryManager &GetManager() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
  return DAT_1438cc980;
}

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadFloat(float &) = 0;
  virtual void ReadDouble(double &) = 0;
  virtual void ReadSigned(int &) = 0;
  virtual void ReadUnsigned(unsigned &) = 0;
  virtual void ReadShort(short &) = 0;
  virtual void ReadUnsignedShort(unsigned short &) = 0;
};
class NiPoint3 {
public:
  float x, y, z;
  void Read(BSPathingStreamRead &stream) {
    stream.ReadFloat(x);
    stream.ReadFloat(y);
    stream.ReadFloat(z);
  }
};
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
    void Read(BSPathingStreamRead &stream) {
      stream.ReadUnsignedShort(indices[0]);
      stream.ReadUnsignedShort(indices[1]);
      stream.ReadUnsignedShort(indices[2]);
    }
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  void Read(BSPathingStreamRead &);
};

// src: PC_PDB_2019 0x142510220
void BSNavmeshBounds::Read(BSPathingStreamRead &arStream) {
  BoundingBoxMin.Read(arStream);
  BoundingBoxMax.Read(arStream);
  if (pTriangles) {
    GetManager().GetThreadScrapHeap()->Deallocate(pTriangles);
    pTriangles = 0;
  }
  if (pVertices) {
    GetManager().GetThreadScrapHeap()->Deallocate(pVertices);
    pVertices = 0;
  }
  unsigned uisize = 0;
  arStream.ReadUnsigned(uisize);
  uiNumTriangles = static_cast<unsigned short>(uisize);
  if (uiNumTriangles) {
    unsigned bytes = uiNumTriangles * unsigned(sizeof(*pTriangles));
    pTriangles = static_cast<NavMeshBoundsTriangle *>(
        GetManager().GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned short i = 0; i < uiNumTriangles; ++i)
      pTriangles[i].Read(arStream);
  }
  arStream.ReadUnsigned(uisize);
  uiNumVertices = static_cast<unsigned short>(uisize);
  if (uiNumVertices) {
    unsigned bytes = uiNumVertices * unsigned(sizeof(*pVertices));
    pVertices = static_cast<NiPoint3 *>(
        GetManager().GetThreadScrapHeap()->Allocate(bytes, 8));
    for (unsigned short i = 0; i < uiNumVertices; ++i)
      pVertices[i].Read(arStream);
  }
}
}   // namespace f4m_142510220

// @f4 0x142510490
namespace f4m_142510490 {
struct UInt16Triple_142510490 {
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
};

struct FloatTriple_142510490 {
    float unk00;
    float unk04;
    float unk08;
};

struct Source_142510490 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    UInt16Triple_142510490* entries16;
    FloatTriple_142510490* entriesFloat;
    uint16_t count16;
    uint16_t countFloat;
};

template <class T> struct Ref_142510490 { T* p; };

struct Writer_142510490 {
    virtual void unk00();
    virtual void WriteFloat(float value);
    virtual void unk10();
    virtual void unk18();
    virtual void WriteCount(uint16_t count);
    virtual void unk28();
    virtual void WriteUInt16(uint16_t value);
};

void FUN_142510490(const Source_142510490* source, Writer_142510490* writer)
{
    writer->WriteFloat(source->unk00);
    writer->WriteFloat(source->unk04);
    writer->WriteFloat(source->unk08);
    writer->WriteFloat(source->unk0c);
    writer->WriteFloat(source->unk10);
    writer->WriteFloat(source->unk14);

    writer->WriteCount(source->count16);
    for (uint16_t index = 0; index < source->count16; ++index) {
        Ref_142510490<const UInt16Triple_142510490> triples = { source->entries16 };
        writer->WriteUInt16(triples.p[index].unk00);
        writer->WriteUInt16(triples.p[index].unk02);
        writer->WriteUInt16(triples.p[index].unk04);
    }

    writer->WriteCount(source->countFloat);
    for (uint16_t index = 0; index < source->countFloat; ++index) {
        Ref_142510490<const FloatTriple_142510490> triples = { source->entriesFloat };
        writer->WriteFloat(triples.p[index].unk00);
        writer->WriteFloat(triples.p[index].unk04);
        writer->WriteFloat(triples.p[index].unk08);
    }
}
}   // namespace f4m_142510490

// @f4 0x1425105e0
namespace f4m_1425105e0 {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    unsigned int m4; // +0x4
    unsigned int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    void* m18; // +0x18
    void* m20; // +0x20
    unsigned short m28; // +0x28
    unsigned short m2a; // +0x2a
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);
void FUN_141b14580(void*, void*);

void FUN_1425105e0(Object* apArg1)
{
    apArg1->m0 = 0xff7fffff;
    apArg1->m4 = 0xff7fffff;
    (&apArg1->m8)[0] = 0xff7fffff;
    apArg1->mc = 0x7f7fffff;
    apArg1->m10 = 0x7f7fffff;
    (&apArg1->m14)[0] = 0x7f7fffff;
    if (apArg1->m18 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result2 = FUN_141b0e470(DAT_1438cc980);
        FUN_141b14580(result2, apArg1->m18);
        apArg1->m18 = 0;
    }
    apArg1->m28 = 0;
    if (apArg1->m20 != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* result5 = FUN_141b0e470(DAT_1438cc980);
        FUN_141b14580(result5, apArg1->m20);
        apArg1->m20 = 0;
    }
    apArg1->m2a = 0;
}
}   // namespace f4m_1425105e0

// @f4 0x142510bf0
namespace f4m_142510bf0 {
class ScrapHeap;

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* initState);
void* FUN_141b13f70(ScrapHeap* heap, uint64_t size, uint32_t alignment);
void FUN_141b14580(ScrapHeap* heap, void* block);

struct ScrapBuffers_142510bf0
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* firstData;
    void* secondData;
    uint16_t count;
    uint16_t secondCount;
};

static inline ScrapHeap* GetScrapHeap()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.GetThreadScrapHeap();
}

void FUN_142510bf0(const ScrapBuffers_142510bf0* source, ScrapBuffers_142510bf0* dest)
{
    dest->unk00 = source->unk00;
    dest->unk04 = source->unk04;
    dest->unk08 = source->unk08;
    dest->unk0C = source->unk0C;
    dest->unk10 = source->unk10;
    dest->unk14 = source->unk14;

    if (dest->secondData) {
        FUN_141b14580(GetScrapHeap(), dest->secondData);
        dest->secondData = 0;
    }
    if (dest->firstData) {
        FUN_141b14580(GetScrapHeap(), dest->firstData);
        dest->firstData = 0;
    }

    dest->count = source->count;
    if (source->count) {
        uint32_t size = source->count * 6;
        dest->firstData = FUN_141b13f70(GetScrapHeap(), size, 8);
        memcpy_s(dest->firstData, size, source->firstData, size);
    }

    dest->secondCount = source->secondCount;
    if (source->secondCount) {
        uint32_t size = source->count * 12;
        dest->secondData = FUN_141b13f70(GetScrapHeap(), size, 8);
        memcpy_s(dest->secondData, size, source->secondData, size);
    }
}
}   // namespace f4m_142510bf0

// @f4 0x142510d90
namespace f4m_142510d90 {
struct Stream_142510d90 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Transfer(void* value);
};

// Passes the record's three 16-bit values through the stream's seventh virtual function, one after the other.
void FUN_142510d90(uint16_t* values, Stream_142510d90* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
}   // namespace f4m_142510d90

// @f4 0x142510de0
namespace f4m_142510de0 {
struct VTable_142510de0 {
    uint64_t unk_field_1[6];
    void (*func30)(void* self, uint16_t value);
};

struct Object_142510de0 {
    VTable_142510de0* vtable;
};

struct Source_142510de0 {
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
};

extern "C" void FUN_142510de0(Source_142510de0* src, Object_142510de0* obj)
{
    VTable_142510de0* vt = obj->vtable;
    vt->func30(obj, src->unk00);
    vt = obj->vtable;
    vt->func30(obj, src->unk02);
    vt = obj->vtable;
    vt->func30(obj, src->unk04);
}
}   // namespace f4m_142510de0

// @f4 0x142510e30
namespace f4m_142510e30 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vec3_142510e30
{
    float x, y, z;

    void Reset()
    {
        x = DAT_145c08da0;
        y = DAT_145c08da4;
        z = DAT_145c08da8;
    }
};

struct Bounds_142510e30
{
    Vec3_142510e30 min;     // 0x00
    Vec3_142510e30 max;     // 0x0c
    uint64_t a;             // 0x18
    uint64_t b;             // 0x20
    uint16_t flags;         // 0x28

    Bounds_142510e30* Init()
    {
        min.Reset();
        max.Reset();
        a = 0;
        b = 0;
        flags = 0;
        return this;
    }
};

Bounds_142510e30* FUN_142510e30(Bounds_142510e30* self)
{
    return self->Init();
}
}   // namespace f4m_142510e30

// @f4 0x142510ea0
namespace f4m_142510ea0 {
extern "C" void FUN_141b0f450(void* owner, void* lock);
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

// src: reasoned name
struct Self
{
    uint8_t m_auGap00[0x18];
    void* m_pField18;  // 0x18
    void* m_pField20;  // 0x20
};

// src: reasoned name — frees the two owned blocks.
void FUN_142510ea0(Self* self)
{
    MemoryManager* manager = (MemoryManager*)DAT_1438cc980;

    void* block = self->m_pField18;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    manager->Deallocate(block, false);

    void* second = self->m_pField20;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    manager->Deallocate(second, false);
}
}   // namespace f4m_142510ea0
