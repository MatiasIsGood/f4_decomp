// src/f4staging/f4blk_1428a0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1428a4040
namespace f4m_1428a4040 {
int32_t FUN_1428e28f0(int32_t value);

// Words needed for the value: FUN_1428e28f0's count / 4 plus the bit words for value*2 bits.
int32_t FUN_1428a4040(int32_t value)
{
    return (FUN_1428e28f0(value) >> 2) + ((value * 2 + 31) >> 5);
}
}   // namespace f4m_1428a4040

// @f4 0x1428a40a0
namespace f4m_1428a40a0 {
namespace Umbra {

// Tome: one block of precomputed visibility data (only the fields this function reads).
class Tome {
public:
    int getGateCount() const;  // src: modding community (Buffout 4 PDB)

private:
    uint8_t header[0x68];
    int gateCount;  // 0x68
};

// The number of gates (doors and other openings whose state can change) in this tome.
int Tome::getGateCount() const
{
    return gateCount;
}

}  // namespace Umbra
}   // namespace f4m_1428a40a0

// @f4 0x1428a40b0
namespace f4m_1428a40b0 {
struct FUN_1428a40b0_Data
{
    uint8_t  unk00[0x68];
    uint32_t value; // 0x68
};

struct FUN_1428a40b0_Block
{
    uint8_t        unk00[0x40];
    FUN_1428a40b0_Data*   data; // 0x40
};

// Reasoned: the value of the data of the block kept in 8-byte aligned storage, 0 without data.
uint32_t FUN_1428a40b0(void* storage)
{
    FUN_1428a40b0_Block* block = storage == NULL ? NULL : (FUN_1428a40b0_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
    FUN_1428a40b0_Data* data = block->data;
    if (!data)
        return 0;
    return data->value;
}
}   // namespace f4m_1428a40b0

// @f4 0x1428a40e0
namespace f4m_1428a40e0 {
struct Object_1428a40e0 {
    char pad00[0x6c];
    uint32_t offset;  // 6C
};

// Returns the address at the self-relative offset at +0x6c, or null when it is 0.
char* FUN_1428a40e0(Object_1428a40e0* object)
{
    uint32_t offset = object->offset;
    if (!offset) {
        return 0;
    }
    return reinterpret_cast<char*>(object) + offset;
}
}   // namespace f4m_1428a40e0

// @f4 0x1428a40f0
namespace f4m_1428a40f0 {
struct PackedBitField
{
    int32_t bitCount;
    uint32_t wordsOffset;
};

struct PackedBitFieldOwner
{
    size_t FUN_1428a40f0() const;
};

size_t PackedBitFieldOwner::FUN_1428a40f0() const
{
    const size_t bitFieldOffset = 0x68;
    const uint8_t* header = reinterpret_cast<const uint8_t*>(this);
    const PackedBitField& field = *reinterpret_cast<const PackedBitField*>(header + bitFieldOffset);
    const int32_t wordCount = (field.bitCount + 31) >> 5;
    return static_cast<size_t>(wordCount) * sizeof(uint32_t);
}
}   // namespace f4m_1428a40f0

// @f4 0x1428a4100
namespace f4m_1428a4100 {
struct Data_1428a4100 {
    char pad00[0x68];
    int32_t bits;  // 68
};
struct Object_1428a4100 {
    char pad00[0x40];
    Data_1428a4100* data;  // 40
};

// The data's bit count rounded up to whole 32-bit words, in bytes (0 without data).
size_t FUN_1428a4100(char* buffer)
{
    Object_1428a4100* object;
    if (!buffer) {
        object = 0;
    } else {
        object = reinterpret_cast<Object_1428a4100*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Data_1428a4100* data = object->data;
    if (!data) {
        return 0;
    }
    return static_cast<size_t>((data->bits + 0x1F) >> 5) << 2;
}
}   // namespace f4m_1428a4100

// @f4 0x1428a4130
namespace f4m_1428a4130 {
// Reasoned: a table stored at a self-relative offset (0x6c; 0 = none); entry i.
struct FUN_1428a4130_Object
{
    int32_t FUN_1428a4130(int32_t index) const;

    uint8_t  unk00[0x6c];
    uint32_t tableOffset; // 0x6c
};

int32_t FUN_1428a4130_Object::FUN_1428a4130(int32_t index) const
{
    const int32_t* table = tableOffset == 0 ? NULL : (const int32_t*)((const char*)this + tableOffset);
    return table[index];
}
}   // namespace f4m_1428a4130

// @f4 0x1428a4150
namespace f4m_1428a4150 {
struct Data_1428a4150 {
    char pad00[0x6c];
    uint32_t tableOffset;  // 6C
};
struct Object_1428a4150 {
    char pad00[0x40];
    Data_1428a4150* data;  // 40
};

// Entry index of the data's table (offset at +0x6c); 0 without data.
int32_t FUN_1428a4150(char* buffer, int index)
{
    Object_1428a4150* object;
    if (!buffer) {
        object = 0;
    } else {
        object = reinterpret_cast<Object_1428a4150*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Data_1428a4150* data = object->data;
    if (!data) {
        return 0;
    }
    uint32_t offset = data->tableOffset;
    int32_t* table = offset ? reinterpret_cast<int32_t*>(reinterpret_cast<char*>(data) + offset) : 0;
    return table[index];
}
}   // namespace f4m_1428a4150

// @f4 0x1428a4190
namespace f4m_1428a4190 {
struct Array { unsigned int* data; int count; int capacity; int FUN_1428a4190(unsigned int value) const; };
int Array::FUN_1428a4190(unsigned int value) const { for(int i=0;i<count;++i) if(data[i]==value) return i; return -1; }
}   // namespace f4m_1428a4190

// @f4 0x1428a41c0
namespace f4m_1428a41c0 {
struct S1428a41c0 { int v00; int v04; };
int FUN_1428a41c0(S1428a41c0* self) { return self->v04 + self->v00; }
}   // namespace f4m_1428a41c0

// @f4 0x1428a41d0
namespace f4m_1428a41d0 {
struct S1428a41d0 { int v00; };
int FUN_1428a41d0(S1428a41d0* self) { return self->v00 & 0x1f; }
}   // namespace f4m_1428a41d0

// @f4 0x1428a41e0
namespace f4m_1428a41e0 {
struct S1428a41e0 { int v00; };
int FUN_1428a41e0(S1428a41e0* self) { return self->v00 & 7; }
}   // namespace f4m_1428a41e0

// @f4 0x1428a41f0
namespace f4m_1428a41f0 {
struct S1428a41f0 { int v00; };
int FUN_1428a41f0(S1428a41f0* self) { return self->v00 >> 3; }
}   // namespace f4m_1428a41f0

// @f4 0x1428a4200
namespace f4m_1428a4200 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8c];
	unsigned int u8c;
	char pad90[0x14];
	unsigned int ua4;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};



Arg1* FUN_1428a4200(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->ua4;
	apArg1->p0 = apThis;
	apArg1->uc = 0x10;
	apArg1->u8 = v0;
	apArg1->u10 = apThis->u8c;
	return apArg1;
}
}   // namespace f4m_1428a4200

// @f4 0x1428a4220
namespace f4m_1428a4220 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0xa8];
	unsigned int ua8;
	unsigned int uac;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};



Arg1* FUN_1428a4220(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->ua8;
	apArg1->p0 = apThis;
	apArg1->uc = 0x14;
	apArg1->u8 = v0;
	apArg1->u10 = apThis->uac;
	return apArg1;
}
}   // namespace f4m_1428a4220

// @f4 0x1428a4240
namespace f4m_1428a4240 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void* FUN_1428a4240(UnkObject* self) {
    return &self->unk0C;
}
}   // namespace f4m_1428a4240

// @f4 0x1428a4250
namespace f4m_1428a4250 {
void* FUN_1428a4250(void* self) {
    return self;
}
}   // namespace f4m_1428a4250

// @f4 0x1428a4260
namespace f4m_1428a4260 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int FUN_1428a4260(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_1428a4260

// @f4 0x1428a4270
namespace f4m_1428a4270 {
struct UnkObject {
    uint16_t unk00;
};

unsigned int FUN_1428a4270(UnkObject* self) {
    return self->unk00;
}
}   // namespace f4m_1428a4270

// @f4 0x1428a4280
namespace f4m_1428a4280 {
// The object this accessor reads from; the 16-bit value it returns sits at 0x06.
struct Rec1428a4280 {
    uint32_t unk00;   // 0x00
    uint16_t unk04;   // 0x04
    uint16_t unk06;   // 0x06
};

uint16_t FUN_1428a4280(Rec1428a4280* self)
{
    return self->unk06;
}
}   // namespace f4m_1428a4280

// @f4 0x1428a4290
namespace f4m_1428a4290 {
// The object this accessor reads from; the 16-bit value it returns sits at 0x04.
struct Rec1428a4290 {
    uint32_t unk00;   // 0x00
    uint16_t unk04;   // 0x04
};

uint16_t FUN_1428a4290(Rec1428a4290* self)
{
    return self->unk04;
}
}   // namespace f4m_1428a4290

// @f4 0x1428a42a0
namespace f4m_1428a42a0 {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0A;
};

unsigned int FUN_1428a42a0(UnkObject* self) {
    return self->unk0A;
}
}   // namespace f4m_1428a42a0

// @f4 0x1428a42b0
namespace f4m_1428a42b0 {
// The object this accessor reads from; the 16-bit value it returns sits at 0x08.
struct Rec1428a42b0 {
    uint64_t unk00;   // 0x00
    uint16_t unk08;   // 0x08
};

uint16_t FUN_1428a42b0(Rec1428a42b0* self)
{
    return self->unk08;
}
}   // namespace f4m_1428a42b0

// @f4 0x1428a42c0
namespace f4m_1428a42c0 {
// Number of 32-bit words needed for value*2 bits, rounded up.
int32_t FUN_1428a42c0(int32_t value)
{
    return (value * 2 + 31) >> 5;
}
}   // namespace f4m_1428a42c0

// @f4 0x1428a42d0
namespace f4m_1428a42d0 {
struct S1428a42d0 { unsigned int v00; };
int FUN_1428a42d0(S1428a42d0* self) { return self->v00 >> 5; }
}   // namespace f4m_1428a42d0

// @f4 0x1428a42e0
namespace f4m_1428a42e0 {
// FUN_1428a42e0: word getter at offset 0x34.
// src: reasoned â€” movzx of a 16-bit field.
struct Self1428a42e0 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28;
    unsigned short p30, p32;
    unsigned short value34;
};

unsigned short FUN_1428a42e0(Self1428a42e0* self) {
    return self->value34;
}
}   // namespace f4m_1428a42e0

// @f4 0x1428a42f0
namespace f4m_1428a42f0 {
struct OffsetTable_1428a42f0 {
    uint64_t unk00[17];
    uint32_t tableOffset;
    uint32_t unk8c;
    int32_t index;
};

struct TableOffset_1428a42f0 {
    uint32_t value;
};

int FUN_1428a42f0(OffsetTable_1428a42f0* t)
{
    TableOffset_1428a42f0 offset = { t->tableOffset };
    return offset.value == 0 ? offset.value : ((int*)((char*)t + offset.value))[t->index];
}
}   // namespace f4m_1428a42f0

// @f4 0x1428a4310
namespace f4m_1428a4310 {
// Returns the end of the data described by a self-relative table block: an explicit end from the offsets list when
// present, otherwise the last 20-byte segment's start + size. Real names unknown.

struct Segment1428a4310
{
    uint32_t start;   // 00
    uint32_t size;    // 04
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Block1428a4310
{
    uint32_t GetEnd() const;

    char unk00[0x7c];
    int32_t segmentCount;       // 7c
    uint32_t segmentsOffset;    // 80 (from the block start)
    char unk84[0xb0 - 0x84];
    int32_t endIndex;           // b0
    uint32_t hasEnds;           // b4
    uint32_t endsOffset;        // b8 (from the block start)
};

uint32_t Block1428a4310::GetEnd() const
{
    if (hasEnds)
        return ((const uint32_t*)((const char*)this + endsOffset))[endIndex];
    const Segment1428a4310* segments = (const Segment1428a4310*)((const char*)this + segmentsOffset);
    Segment1428a4310 last = segments[segmentCount - 1];
    return last.start + last.size;
}
}   // namespace f4m_1428a4310

// @f4 0x1428a43f0
namespace f4m_1428a43f0 {
struct Object_1428a43f0 {
    char pad00[0x30];
    uint8_t busy;     // 30
    char pad31[0xf];
    void* data;       // 40
    char pad48[8];
    uint32_t error;   // 50
};

// The error of the object stored (8-aligned) in the buffer; else 1 when it has data and is not busy, else 0.
uint32_t FUN_1428a43f0(char* buffer)
{
    if (buffer) {
        Object_1428a43f0* object = reinterpret_cast<Object_1428a43f0*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
        if (object) {
            uint32_t error = object->error;
            if (error) {
                return error;
            }
            if (object->data && object->busy == 0) {
                return 1;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1428a43f0

// @f4 0x1428a4420
namespace f4m_1428a4420 {
// src: reasoned (a view over a block of 24-byte records)
struct RecordView_1428a4420
{
    RecordView_1428a4420(void* o, uint32_t n, uint32_t s, uint32_t f) : owner(o), count(n), stride(s), first(f) {}

    void*    owner;  // 0x00
    uint32_t count;  // 0x08
    uint32_t stride; // 0x0C
    uint32_t first;  // 0x10
};

// src: reasoned
struct RecordBlock_1428a4420
{
    RecordView_1428a4420 FUN_1428a4420();

    uint8_t  unk00[0x40];
    uint32_t first; // 0x40
    uint32_t count; // 0x44
};

// A view of the block's records.
RecordView_1428a4420 RecordBlock_1428a4420::FUN_1428a4420()
{
    return RecordView_1428a4420(this, count, 0x18, first);
}
}   // namespace f4m_1428a4420

// @f4 0x1428a4440
namespace f4m_1428a4440 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float x;
    float y;
    float z;
};

class AABB
{
 public:
    Vector3 getMin() const
    {
        return Vector3(m_min[0], m_min[1], m_min[2]);
    }

    Vector3 getMax() const
    {
        return Vector3(m_max[0], m_max[1], m_max[2]);
    }

 private:
    float m_min[3];
    float m_max[3];
};

class DataPtr
{
 public:
    template <class T> const T* getAddr(const void* base) const
    {
        return (const T*)((const char*)base + m_offset);
    }

    unsigned int m_offset;
};

class ImpTome
{
 public:
    AABB getObjectBounds(int index) const
    {
        const AABB* bounds = m_objectBounds.getAddr<AABB>(this);
        return bounds[index];
    }

 private:
    unsigned char m_header[0x44];
    DataPtr m_objectBounds;
};

class Tome
{
 public:
    void getObjectBounds(int index, Vector3& mn, Vector3& mx) const;
};

// src: PDB 1.10.155 0x1428a4440 (Umbra::Tome::getObjectBounds)
void Tome::getObjectBounds(int index, Vector3& mn, Vector3& mx) const
{
    AABB bounds = ((const ImpTome*)this)->getObjectBounds(index);
    mn = bounds.getMin();
    mx = bounds.getMax();
}
}
}   // namespace f4m_1428a4440

// @f4 0x1428a44a0
namespace f4m_1428a44a0 {
namespace Umbra
{
class Vector3
{
 public:
    Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az)
    {
    }

    float x;
    float y;
    float z;
};

class AABB
{
 public:
    Vector3 getMin() const
    {
        return Vector3(m_min[0], m_min[1], m_min[2]);
    }

    Vector3 getMax() const
    {
        return Vector3(m_max[0], m_max[1], m_max[2]);
    }

 private:
    float m_min[3];
    float m_max[3];
};

class DataPtr
{
 public:
    template <class T> const T* getAddr(const void* base) const
    {
        return (const T*)((const char*)base + m_offset);
    }

    unsigned int m_offset;
};

class ImpTome
{
 public:
    AABB getObjectBounds(int index) const
    {
        const AABB* bounds = m_objectBounds.getAddr<AABB>(this);
        return bounds[index];
    }

 private:
    unsigned char m_header[0x44];
    DataPtr m_objectBounds;
};

class ImpTomeCollection
{
 public:
    const ImpTome* getTome() const
    {
        return m_tome;
    }

 private:
    unsigned char m_header[0x40];
    const ImpTome* m_tome;
};

class TomeCollection
{
 public:
    void getObjectBounds(int index, Vector3& mn, Vector3& mx) const;

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a44a0 (Umbra::TomeCollection::getObjectBounds)
void TomeCollection::getObjectBounds(int index, Vector3& mn, Vector3& mx) const
{
    const ImpTomeCollection* imp = !this ? 0 : (const ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    if (imp->getTome())
    {
        AABB bounds = imp->getTome()->getObjectBounds(index);
        mn = bounds.getMin();
        mx = bounds.getMax();
    }
}
}
}   // namespace f4m_1428a44a0

// @f4 0x1428a4510
namespace f4m_1428a4510 {
namespace Umbra {

// Tome: one block of precomputed visibility data (only the fields this function reads).
class Tome {
public:
    int getObjectCount() const;  // src: modding community (Buffout 4 PDB)

private:
    uint8_t header[0x40];
    int objectCount;  // 0x40
};

// The number of objects (meshes the culling can hide) in this tome.
int Tome::getObjectCount() const
{
    return objectCount;
}

}  // namespace Umbra
}   // namespace f4m_1428a4510

// @f4 0x1428a4520
namespace f4m_1428a4520 {
struct FUN_1428a4520_Data
{
    uint8_t  unk00[0x40];
    uint32_t value; // 0x40
};

struct FUN_1428a4520_Block
{
    uint8_t        unk00[0x40];
    FUN_1428a4520_Data*   data; // 0x40
};

// Reasoned: the value of the data of the block kept in 8-byte aligned storage, 0 without data.
uint32_t FUN_1428a4520(void* storage)
{
    FUN_1428a4520_Block* block = storage == NULL ? NULL : (FUN_1428a4520_Block*)(((uintptr_t)storage + 7) & ~(uintptr_t)7);
    FUN_1428a4520_Data* data = block->data;
    if (!data)
        return 0;
    return data->value;
}
}   // namespace f4m_1428a4520

// @f4 0x1428a4550
namespace f4m_1428a4550 {
// Object that caches the two endpoints of a range.  src: reasoned from field usage.
struct RangeSource {
    char reserved0[0x40];       // +0x00 .. +0x3f
    uint32_t end;               // +0x40
    uint32_t reserved1;         // +0x44
    uint32_t start;             // +0x48
};

// Descriptor filled in for the range.  src: reasoned from field usage.
struct RangeView {
    RangeSource* owner;         // +0x00
    uint32_t start;             // +0x08
    uint32_t stride;            // +0x0c
    uint32_t end;               // +0x10
};

// Builds a range descriptor for the given source object.
RangeView* FUN_1428a4550(RangeSource* source, RangeView* out)
{
    uint32_t start = source->start;
    out->owner = source;
    out->stride = 0x20;
    out->start = start;
    out->end = source->end;
    return out;
}
}   // namespace f4m_1428a4550

// @f4 0x1428a4570
namespace f4m_1428a4570 {
// An object with packed flags at +0x54.  src: reasoned name
struct Flags {
    char unknown000[0x54];
    uint32_t bits;

    uint32_t FUN_1428a4570() const;
};

// The 5-bit field at bit 5.
uint32_t Flags::FUN_1428a4570() const
{
    return (bits >> 5) & 31;
}
}   // namespace f4m_1428a4570

// @f4 0x1428a4580
namespace f4m_1428a4580 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt54By1F(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[21]) & 0x1f;
}
}   // namespace f4m_1428a4580

// @f4 0x1428a4590
namespace f4m_1428a4590 {
struct Object_1428a4590 {
    char pad00[0x54];
    uint32_t packed;  // 54
};

// Sum of the two 5-bit fields at the bottom of the value at +0x54.
uint32_t FUN_1428a4590(Object_1428a4590* object)
{
    uint32_t packed = object->packed;
    return ((packed >> 5) & 0x1F) + (packed & 0x1F);
}
}   // namespace f4m_1428a4590

// @f4 0x1428a45b0
namespace f4m_1428a45b0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x54];
	unsigned int u54;
	unsigned int u58;
	unsigned int u5c;
};

struct Arg1
{
	Object* p0;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
};



Arg1* FUN_1428a45b0(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u58;
	apArg1->p0 = apThis;
	apArg1->uc = 4;
	apArg1->u8 = v0;
	apArg1->u10 = (int)(((((apThis->u54 >> 5) & 0x1f) + (apThis->u54 & 0x1f)) * apThis->u5c) + 0x1f) >> 5;
	return apArg1;
}
}   // namespace f4m_1428a45b0

// @f4 0x1428a45f0
namespace f4m_1428a45f0 {
namespace Umbra
{
class ImpTome
{
 public:
    template <class T> const T* at(unsigned int offset) const
    {
        return !offset ? 0 : (const T*)((const char*)this + offset);
    }

    unsigned char m_header[0x4c];
    unsigned int m_objectRemap;
    unsigned int m_objectUserIDs;
};

class Tome
{
 public:
    unsigned int getObjectUserID(int index) const;
};

// src: PDB 1.10.155 0x1428a45f0 (Umbra::Tome::getObjectUserID); layout from the CK twin 0x142bbb700
unsigned int Tome::getObjectUserID(int index) const
{
    const ImpTome* imp = (const ImpTome*)this;
    if (imp->at<unsigned int>(imp->m_objectRemap))
        return (unsigned int)-1;
    return imp->at<unsigned int>(imp->m_objectUserIDs)[index];
}
}
}   // namespace f4m_1428a45f0

// @f4 0x1428a4620
namespace f4m_1428a4620 {
extern "C" int32_t FUN_1428a4620(void* self, int32_t index)
{
    uint64_t base = 0;
    if (self == nullptr) {
        base = 0;
    } else {
        base = (reinterpret_cast<uint64_t>(self) + 7) & 0xFFFFFFFFFFFFFFF8ULL;
    }
    uint8_t* ptr = *reinterpret_cast<uint8_t**>(base + 0x40);
    if (ptr == nullptr) {
        return 0;
    }
    uint32_t offset = *reinterpret_cast<uint32_t*>(ptr + 0x4C);
    if (offset != 0 && ptr + offset != nullptr) {
        return -1;
    }
    uint8_t* table = nullptr;
    uint32_t offset2 = *reinterpret_cast<uint32_t*>(ptr + 0x50);
    if (offset2 != 0) {
        table = ptr + offset2;
    }
    return *reinterpret_cast<int32_t*>(table + static_cast<int64_t>(index) * 4);
}
}   // namespace f4m_1428a4620

// @f4 0x1428a4670
namespace f4m_1428a4670 {
struct Container_1428a4670
{
    uint64_t unk00;        
    uint64_t unk08;        
    uint64_t unk10;        
    uint64_t unk18;        
    uint64_t unk20;        
    uint64_t unk28;        
    uint64_t unk30;        
    uint64_t unk38;        
    int32_t count;         
    int32_t unk44;         
    int32_t unk48;         
    uint32_t offset4c;     
    uint32_t offset50;     
};

extern int32_t* FUN_1428a4e10(Container_1428a4670* container, int index);

static inline const int32_t& min_1428a4670(const int32_t& first, const int32_t& second)
{
    return first <= second ? first : second;
}

int32_t FUN_1428a4670(Container_1428a4670* container, int index, int32_t* out, int maxCount)
{
    uint32_t offset = container->offset4c;
    if (offset && (char*)container + offset) {
        int32_t* ranges = (int32_t*)((char*)container + offset);
        int32_t length = ranges[index + 1] - ranges[index];
        if (out) {
            int64_t count = min_1428a4670(length, maxCount);
            for (int64_t i = 0; i < count; ++i)
                out[i] = FUN_1428a4e10(container, index)[i];
        }
        return length;
    }
    if (index < 0 || index >= container->count)
        return 0;
    int32_t value;
    if (offset && (char*)container + offset) {
        value = -1;
    } else {
        uint32_t off2 = container->offset50;
        int32_t* arr = off2 == 0 ? 0 : (int32_t*)((char*)container + off2);
        value = arr[index];
    }
    if (out && maxCount >= 1)
        *out = value;
    return 1;
}
}   // namespace f4m_1428a4670

// @f4 0x1428a47f0
namespace f4m_1428a47f0 {
namespace Umbra {

// Tome: one block of precomputed visibility data (only the fields this function reads).
class Tome {
public:
    uint32_t getSize() const;  // src: modding community (Buffout 4 PDB)

private:
    uint32_t magic;  // 0xBAADC0DE once the tome is no longer valid
    uint32_t unknown04;
    uint32_t size;   // in bytes
};

// The size of the tome in bytes, or 0 for a tome marked as invalid.
uint32_t Tome::getSize() const
{
    if (magic == 0xBAADC0DE) {
        return 0;
    }
    return size;
}

}  // namespace Umbra
}   // namespace f4m_1428a47f0

// @f4 0x1428a4800
namespace f4m_1428a4800 {
struct Data_1428a4800 {
    uint32_t magic;  // 00
    char pad04[4];
    uint32_t value;  // 08
};
struct Object_1428a4800 {
    char pad00[0x30];
    bool ready;            // 30
    char pad31[0xf];
    Data_1428a4800* data;  // 40
};

// The data's value when the object is ready and the data is live (not 0xbaadc0de); else 0.
uint32_t FUN_1428a4800(char* buffer)
{
    Object_1428a4800* object;
    if (!buffer) {
        object = 0;
    } else {
        object = reinterpret_cast<Object_1428a4800*>((reinterpret_cast<uintptr_t>(buffer) + 7) & ~static_cast<uintptr_t>(7));
    }
    Data_1428a4800* data = object->data;
    if (data && object->ready) {
        uint32_t value = 0;
        if (data->magic != 0xBAADC0DE) {
            value = data->value;
        }
        return value;
    }
    return 0;
}
}   // namespace f4m_1428a4800

// @f4 0x1428a4840
namespace f4m_1428a4840 {
struct ObjectB
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

uint32_t FUN_1428a4840(ObjectB* self)
{
    return self->unk08;
}
}   // namespace f4m_1428a4840

// @f4 0x1428a4850
namespace f4m_1428a4850 {
// A grid: a flag that it holds anything, then its width and height.
struct Grid_1428a4850
{
	void* m_00;               // 00
	unsigned int m_used;      // 08
	unsigned int m_height;    // 0C
	unsigned int m_width;     // 10

	unsigned int FUN_1428a4850() const;
};

// The number of cells: width times height, or 0 while unused.
unsigned int Grid_1428a4850::FUN_1428a4850() const
{
	return m_used ? m_width * m_height : 0;
}
}   // namespace f4m_1428a4850

// @f4 0x1428a4870
namespace f4m_1428a4870 {
// Stand-in types reconstructed from the Umbra 3 SDK sources for the layouts
// and inline helpers this function uses. Member offsets follow the game's
// Tome/Tile data layout (ImpTome 0xac, ImpTile 0x34).
typedef unsigned int UINT32;
typedef unsigned char UINT8;

namespace Umbra
{
    class ImpTile;
    class ImpTome;
}

int FUN_1428a4310(const Umbra::ImpTome* imp); // src: PDB 1.10.155 ?getNumClusterPortals@ImpTome@Umbra@@QEBAHXZ
unsigned int FUN_1428e3c10(const Umbra::ImpTile* tile); // src: PDB 1.10.155 ?getAccurateFindDataSize@ImpTile@Umbra@@SAIPEBV12@@Z

namespace Umbra
{
    enum PrivateStatistic
    {
        PRIVSTAT_PORTAL_GEOMETRY_DATA_SIZE,
        PRIVSTAT_BSP_NODE_DATA_SIZE,
        PRIVSTAT_BSP_PLANE_DATA_SIZE,
        PRIVSTAT_BASE_TILE_COUNT,
        PRIVSTAT_HIERARCHY_TILE_COUNT,
        PRIVSTAT_REGULAR_PORTAL_COUNT,
        PRIVSTAT_GATE_PORTAL_COUNT,
        PRIVSTAT_HIERARCHY_PORTAL_COUNT
    };

    struct Vector3
    {
        float x;
        float y;
        float z;
    };

    struct PackedAABB
    {
        int minX;
        int minY;
        int minZ;
    };

    class Portal
    {
    public:
        UINT32 link;
        UINT32 idx_z;
        UINT32 xmn_xmx;
        UINT32 ymn_ymx;
    };

    class ClusterNode
    {
    public:
        UINT32 portalIdx;
        UINT32 portalCount;
        PackedAABB bounds;
    };

    struct ObjectBounds
    {
        Vector3 mn;
        Vector3 mx;
    };

    struct ObjectDistance
    {
        Vector3 boundMin;
        float nearLimit;
        Vector3 boundMax;
        float farLimit;
    };

    class DataPtr
    {
    public:
        DataPtr(void) : m_offset(0) {}
        DataPtr(UINT32 ofs) : m_offset(ofs) {}
        DataPtr(void* base, void* alloc)
        {
            m_offset = alloc ? (UINT32)((size_t)alloc - (size_t)base) : 0;
        }

        bool operator!(void) const { return m_offset == 0; }
        UINT32 getOffset(void) const { return m_offset; }
        void* getAddr(void* base) const { return !m_offset ? 0 : (UINT8*)base + m_offset; }
        const void* getAddr(const void* base) const { return !m_offset ? 0 : (const UINT8*)base + m_offset; }
        const void* getAddrNoCheck(const void* base) const { return (const UINT8*)base + m_offset; }
    private:
        UINT32 m_offset;
    };

    class MemoryAccess
    {
    public:
        template <typename T> static void readElem(T& dst, const T* src)
        {
            dst = *src;
        }
    };

    class DataArray
    {
    public:
        DataArray(void) : m_base(0), m_ofs(), m_elemSize(0), m_count(0) {}
        DataArray(const void* base, DataPtr ofs, int elemSize, int count)
            : m_base(base), m_ofs(ofs), m_elemSize(elemSize), m_count(count) {}

        bool operator!(void) const { return !m_ofs; }

        template <class T> void getElem(T& elem, int idx) const
        {
            const void* addr = m_ofs.getAddrNoCheck(m_base);
            MemoryAccess::readElem(elem, (const T*)addr + idx);
        }

        int getSizeInBytes() const
        {
            return (!!*this) ? m_count * m_elemSize : 0;
        }

        int getCount(void) const { return m_count; }

        const void* m_base;
        DataPtr m_ofs;
        int m_elemSize;
        int m_count;
    };

    struct SerializedTreeData
    {
        UINT32 m_nodeCount_mapWidth;
        DataPtr m_treeData;
        DataPtr m_map;
        UINT32 m_numSplitValues;
        DataPtr m_splitValues;

        int getNodeCount(void) const { return m_nodeCount_mapWidth >> 5; }
        int getMapWidth(void) const { return m_nodeCount_mapWidth & 0x1F; }
    };

    struct LeafTileMatchData
    {
        int m_matchTreeOfsAndCount;
        DataPtr m_cellLodMapping;
        int m_cellLodBitWidth;
        int m_cellLodElemWidth;

        int getMatchTreeOfs(void) const { return m_matchTreeOfsAndCount >> 3; }
        int getMatchTreeCount(void) const { return m_matchTreeOfsAndCount & 0x7; }
    };

    inline int bitVectorDwords(int x) { return (x + 31) >> 5; }
    inline int bitVectorSize(int x) { return bitVectorDwords(x) * (int)sizeof(UINT32); }

    class KDTree
    {
    public:
        static int getLUTSize(int numNodes);

        static UINT32 getNodeArraySize(int numNodes)
        {
            return (UINT32)bitVectorDwords(numNodes * 2);
        }

        static int getDataDwords(int numNodes)
        {
            return (int)getNodeArraySize(numNodes) + (getLUTSize(numNodes) >> 2);
        }
    };

    class Tome
    {
    public:
        enum Statistic
        {
            STAT_TOTAL_DATA_SIZE,
            STAT_PORTAL_DATA_SIZE,
            STAT_VIEWTREE_SIZE,
            STAT_ACCURATE_LOCATION_SIZE,
            STAT_PORTAL_GEOMETRY_SIZE,
            STAT_OBJECT_DATA_SIZE,
            STAT_TILE_COMMON_DATA_SIZE,
            STAT_CLUSTER_GRAPH_DATA_SIZE,
            STAT_MATCHING_DATA_SIZE
        };

        int getStatistic(Statistic statistic) const;
    };

    class ImpTome
    {
    public:
        UINT32 getSize(void) const { return m_size; }
        const SerializedTreeData& getTileTree(void) const { return m_tileTree; }
        int getTreeNodeCount(void) const { return m_tileTree.getNodeCount(); }
        int getNumObjects(void) const { return m_numObjects; }
        DataArray getObjectBounds(void) const { return DataArray(getBase(), m_objBounds, sizeof(ObjectBounds), m_numObjects); }
        DataArray getObjectDistances(void) const { return DataArray(getBase(), m_objDistances, sizeof(ObjectDistance), m_numObjects); }
        int getNumClusters(void) const { return m_numClusters; }
        int getNumClusterPortals(void) const;
        DataArray getClusterNodes(void) const { return DataArray(getBase(), m_clusters, sizeof(ClusterNode), getNumClusters()); }
        DataArray getClusterPortals(void) const { return DataArray(getBase(), m_clusterPortals, sizeof(Portal), getNumClusterPortals()); }
        int getObjectListElemWidth(void) const { return (int)(m_listWidths & ((1 << 5) - 1)); }
        int getObjectListCountWidth(void) const { return (int)((m_listWidths >> 5) & ((1 << 5) - 1)); }
        int getObjectListTotalWidth(void) const { return getObjectListElemWidth() + getObjectListCountWidth(); }
        int getClusterListElemWidth(void) const { return (int)((m_listWidths >> 10) & ((1 << 5) - 1)); }
        int getClusterListCountWidth(void) const { return (int)((m_listWidths >> 15) & ((1 << 5) - 1)); }
        int getClusterListTotalWidth(void) const { return getClusterListElemWidth() + getClusterListCountWidth(); }
        DataArray getObjectLists(void) const { return DataArray(getBase(), m_objectLists, sizeof(UINT32), bitVectorDwords(m_objectListSize * getObjectListTotalWidth())); }
        DataArray getClusterLists(void) const { return DataArray(getBase(), m_clusterLists, sizeof(UINT32), bitVectorDwords(m_clusterListSize * getClusterListTotalWidth())); }
        int getNumLeafTiles(void) const { return m_numLeafTiles; }
        int getNumMatchingTrees(void) const { return m_numMatchingTrees; }
        DataArray getTileOffsets(bool tilesArePointers) const { return DataArray(getBase(), m_tiles, tilesArePointers ? (int)sizeof(void*) : (int)sizeof(DataPtr), m_numTiles); }
        void* getTileBase(void) const { return getBase(); }
        const ImpTile* getTile(int idx, bool tilesArePointers) const
        {
            DataPtr ptr;
            getTileOffsets(tilesArePointers).getElem(ptr, idx);
            return (const ImpTile*)ptr.getAddr(getTileBase());
        }
        DataArray getMatchingData(void) const { return DataArray(getBase(), m_tileMatchingData, sizeof(LeafTileMatchData), getNumLeafTiles()); }
        DataArray getMatchingTrees(void) const { return DataArray(getBase(), m_matchingTrees, sizeof(SerializedTreeData), getNumMatchingTrees()); }

        static UINT32 getPrivateStatistic(const ImpTome* t, PrivateStatistic s);

        void* getBase(void) const { return (void*)this; }

        UINT32 m_versionMagic;
        UINT32 m_crc32;
        UINT32 m_size;
        float m_lodBaseDistance;
        UINT32 m_flags;
        Vector3 m_treeMin;
        Vector3 m_treeMax;
        SerializedTreeData m_tileTree;
        int m_numObjects;
        DataPtr m_objBounds;
        DataPtr m_objDistances;
        DataPtr m_userIDStarts;
        DataPtr m_userIDs;
        UINT32 m_listWidths;
        DataPtr m_objectLists;
        int m_objectListSize;
        DataPtr m_clusterLists;
        int m_clusterListSize;
        int m_numGates;
        DataPtr m_gateIndexMap;
        DataPtr m_gateVertices;
        int m_numGateVertices;
        DataPtr m_gateIndices;
        int m_numClusters;
        DataPtr m_clusters;
        DataPtr m_clusterPortals;
        DataPtr m_cellStarts;
        int m_numLeafTiles;
        int m_numTiles;
        int m_bitsPerSlotPath;
        DataPtr m_slotPaths;
        DataPtr m_tileLodLevels;
        DataPtr m_tiles;
        DataPtr m_tileMatchingData;
        DataPtr m_matchingTrees;
        int m_numMatchingTrees;
    };

    int ImpTome::getNumClusterPortals(void) const
    {
        return FUN_1428a4310(this);
    }

    class ImpTile
    {
    public:
        enum Flags
        {
            TILEFLAG_ISLEAF = (1 << 0),
            TILEFLAG_ISEMPTY = (1 << 1)
        };

        UINT32 getSize(void) const { return ((UINT32)m_sizeAndFlags) >> 8; }
        UINT32 getFlags(void) const { return ((UINT32)m_sizeAndFlags) & 0xFF; }
        bool isLeaf(void) const { return (getFlags() & TILEFLAG_ISLEAF) != 0; }
        int getTreeNodeCount(void) const { return m_viewTree.getNodeCount(); }
        int getNumCells(void) const { return ((UINT32)m_numCellsAndClusters) & 0xFFFF; }

        static UINT32 getViewTreeDataSize(const ImpTile* t);
        static UINT32 getAccurateFindDataSize(const ImpTile* t) { return FUN_1428e3c10(t); }
        static UINT32 getPortalDataSize(const ImpTile* t);

        Vector3 m_treeMin;
        Vector3 m_treeMax;
        SerializedTreeData m_viewTree;
        int m_sizeAndFlags;
        float m_portalExpand;
        int m_numCellsAndClusters;
        DataPtr m_cells;
        DataPtr m_portals;
        DataPtr m_bsp;
        int m_numBspNodes;
        DataPtr m_planes;
        int m_numPlanes;
    };
}

int Umbra::Tome::getStatistic(Statistic type) const
{
    switch (type)
    {
    case STAT_TOTAL_DATA_SIZE:
        return ((const ImpTome*)this)->getSize();
    case STAT_PORTAL_DATA_SIZE:
    case STAT_TILE_COMMON_DATA_SIZE:
    case STAT_VIEWTREE_SIZE:
    case STAT_ACCURATE_LOCATION_SIZE:
        {
            int s = 0;
            int numTiles = ((const ImpTome*)this)->getTreeNodeCount();
            for (int i = 0; i < numTiles; i++)
            {
                const ImpTile* t = ((const ImpTome*)this)->getTile(i, false);
                if (!t)
                    continue;
                if (type == STAT_PORTAL_DATA_SIZE)
                    s += ImpTile::getPortalDataSize(t);
                else if (type == STAT_VIEWTREE_SIZE)
                    s += ImpTile::getViewTreeDataSize(t);
                else if (type == STAT_ACCURATE_LOCATION_SIZE)
                    s += ImpTile::getAccurateFindDataSize(t);
                else
                {
                    s += t->getSize();
                    s -= ImpTile::getPortalDataSize(t);
                    s -= ImpTile::getViewTreeDataSize(t);
                    s -= ImpTile::getAccurateFindDataSize(t);
                }
            }
            if (type == STAT_PORTAL_DATA_SIZE)
            {
                s += ((const ImpTome*)this)->getObjectLists().getSizeInBytes();
                s += ((const ImpTome*)this)->getClusterLists().getSizeInBytes();
            }
            return s;
        }

    case STAT_CLUSTER_GRAPH_DATA_SIZE:
        return ((const ImpTome*)this)->getClusterNodes().getSizeInBytes() +
               ((const ImpTome*)this)->getClusterPortals().getSizeInBytes();

    case STAT_OBJECT_DATA_SIZE:
        return ((const ImpTome*)this)->getObjectBounds().getSizeInBytes() +
               ((const ImpTome*)this)->getObjectDistances().getSizeInBytes() +
               ((const ImpTome*)this)->getNumObjects() * sizeof(UINT32);

    case STAT_PORTAL_GEOMETRY_SIZE:
        return ImpTome::getPrivateStatistic((const ImpTome*)this, PRIVSTAT_PORTAL_GEOMETRY_DATA_SIZE);

    case STAT_MATCHING_DATA_SIZE:
        {
            DataArray matchData = ((const ImpTome*)this)->getMatchingData();
            DataArray matchTrees = ((const ImpTome*)this)->getMatchingTrees();
            if (!matchData)
                return 0;
            int s = matchData.getSizeInBytes() + matchTrees.getSizeInBytes();
            int numTiles = ((const ImpTome*)this)->getTreeNodeCount();
            int leafIdx = 0;
            for (int i = 0; i < numTiles; i++)
            {
                const ImpTile* t = ((const ImpTome*)this)->getTile(i, false);
                if (!t || !t->isLeaf())
                    continue;

                LeafTileMatchData data;
                matchData.getElem(data, leafIdx++);

                s += bitVectorSize(data.m_cellLodBitWidth * data.m_cellLodElemWidth * t->getNumCells());

                for (int j = 0; j < data.getMatchTreeCount(); j++)
                {
                    SerializedTreeData tree;
                    matchTrees.getElem(tree, data.getMatchTreeOfs() + j);
                    s += KDTree::getDataDwords(tree.getNodeCount()) * (int)sizeof(UINT32) +
                        bitVectorSize(((tree.getNodeCount() + 1) / 2) * tree.getMapWidth());
                }
            }
            return s;
        }

    default:
        return 0;
    }
}
}   // namespace f4m_1428a4870

// @f4 0x1428a4c60
namespace f4m_1428a4c60 {
// Umbra occlusion types.  // src: PDB 1.10.155
namespace Umbra {

// Umbra::Tome::Status  // src: PDB 1.10.155
enum Status {
    STATUS_OK = 0x0,
    STATUS_UNINITIALIZED = 0x1,
    STATUS_CORRUPT = 0x2,
    STATUS_OLDER_VERSION = 0x3,
    STATUS_NEWER_VERSION = 0x4,
    STATUS_BAD_ENDIAN = 0x5,
    STATUS_BAD_ALIGN = 0x6,
    STATUS_OUT_OF_MEMORY = 0x7,
};

struct Tome {
    unsigned int m_header;

    // Umbra::Tome::getStatus  // src: PDB 1.10.155
    Status FUN_1428a4c60();
};

Status Tome::FUN_1428a4c60()
{
    if (this == nullptr)
        return STATUS_UNINITIALIZED;

    unsigned int header = m_header;
    if ((header & 0xFFFF0000u) != 0xD6000000u)
        return ((((header >> 8) & 0xFFu) | ((header & 0xFFu) << 8)) == 0xD600u) ? STATUS_BAD_ENDIAN : STATUS_CORRUPT;

    unsigned int version = header & 0xFFFFu;
    if (version > 0x12u)
        return STATUS_NEWER_VERSION;
    if (version < 0x12u)
        return STATUS_OLDER_VERSION;
    return ((unsigned char)(size_t)this & 0xFu) != 0 ? STATUS_BAD_ALIGN : STATUS_OK;
}

} // namespace Umbra
}   // namespace f4m_1428a4c60

// @f4 0x1428a4cc0
namespace f4m_1428a4cc0 {
struct ObjectWithTable
{
    char pad[0xa0];
    uint32_t tableOffset;
};

void* FUN_1428a4cc0(void* self, int32_t index, bool wide)
{
    int64_t idx = (wide & 1) ? static_cast<int64_t>(index) : static_cast<int64_t>(index);
    if (wide)
    {
        uint64_t* table = reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self) + reinterpret_cast<ObjectWithTable*>(self)->tableOffset);
        return reinterpret_cast<void*>(table[idx]);
    }
    uint32_t* table = reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(self) + reinterpret_cast<ObjectWithTable*>(self)->tableOffset);
    uint32_t value = table[idx];
    if (!value)
        return nullptr;
    return reinterpret_cast<void*>(reinterpret_cast<char*>(self) + value);
}
}   // namespace f4m_1428a4cc0

// @f4 0x1428a4cf0
namespace f4m_1428a4cf0 {
struct Obj {
    char m_pad_0x0[0x90];
    int m_value;
};

int FUN_1428a4cf0(Obj* self) { return self->m_value; }
}   // namespace f4m_1428a4cf0

// @f4 0x1428a4d00
namespace f4m_1428a4d00 {
struct Source1428a4d00 {
    char pad0[0x90];
    unsigned int valueB;
    char pad1[0xc];
    unsigned int valueA;
};

struct Output1428a4d00 {
    void* object;
    unsigned int valueA;
    unsigned int elemSize;
    unsigned int valueB;
};

Output1428a4d00* FUN_1428a4d00(Source1428a4d00* source, Output1428a4d00* out, bool flag) {
    out->valueA = source->valueA;
    out->object = source;
    out->elemSize = flag ? 8u : 4u;
    out->valueB = source->valueB;
    return out;
}
}   // namespace f4m_1428a4d00

// @f4 0x1428a4d30
namespace f4m_1428a4d30 {
struct BlockHeader {
    uint8_t unk00[0x30];
    uint8_t unk30;
    uint8_t unk31[0xF];
    uint8_t* data;
    uint32_t unk48;
    uint32_t entryOffset;
    uint32_t entryCount;
};

// Returns the pointer stored for entry index of the 8-byte aligned header behind handle.
void* FUN_1428a4d30(void* handle, uint32_t index)
{
    BlockHeader* header = handle == 0 ? 0 : reinterpret_cast<BlockHeader*>((reinterpret_cast<uintptr_t>(handle) + 7) & ~static_cast<uintptr_t>(7));
    if (header->entryCount != 0)
        return *reinterpret_cast<void**>(header->data + (header->entryOffset + (index << 5)));
    if (index == 0 && header->data && header->unk30 == 0)
        return header->data;
    return 0;
}
}   // namespace f4m_1428a4d30

// @f4 0x1428a4d80
namespace f4m_1428a4d80 {
struct Object_1428a4d80 {
    char pad00[0x40];
    char* base;       // 40
    char pad48[4];
    uint32_t offset;  // 4C
};

// Address of 32-byte row index past the object's offset.
char* FUN_1428a4d80(Object_1428a4d80* object, uint32_t index)
{
    return object->base + (object->offset + (index << 5));
}
}   // namespace f4m_1428a4d80

// @f4 0x1428a4d90
namespace f4m_1428a4d90 {
struct Obj {
    char m_pad_0x0[0xb0];
    int m_value;
};

int FUN_1428a4d90(Obj* self) { return self->m_value; }
}   // namespace f4m_1428a4d90

// @f4 0x1428a4da0
namespace f4m_1428a4da0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_1428a4da0(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_1428a4da0

// @f4 0x1428a4db0
namespace f4m_1428a4db0 {
// FUN_1428a4db0: returns the address of the sub-object at offset 0x14.
// src: reasoned name from the field-address-return shape.
struct Self1428a4db0 {
    void* f00; void* f08;
    int   f10;
    char  value14;
};

void* FUN_1428a4db0(Self1428a4db0* self) {
    return &self->value14;
}
}   // namespace f4m_1428a4db0

// @f4 0x1428a4dc0
namespace f4m_1428a4dc0 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t ShiftRightDwordAt2CBy5(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[11]) >> 0x5;
}
}   // namespace f4m_1428a4dc0

// @f4 0x1428a4dd0
namespace f4m_1428a4dd0 {
// src: PDB 1.10.155  ?getUserIDCount@ImpTome@Umbra@@QEBAHH@Z

namespace Umbra {

struct ImpTome {
    int getUserIDCount(int index) const;
};

int ImpTome::getUserIDCount(int index) const
{
    uint32_t off1 = *(const uint32_t*)((const char*)this + 0x4c);
    uint32_t off2 = *(const uint32_t*)((const char*)this + 0x4c);
    const int* first = 0;
    const int* second = 0;
    if (off1 != 0) {
        second = reinterpret_cast<const int*>((const char*)this + off1);
        first = reinterpret_cast<const int*>((const char*)this + off2);
    }
    return second[index + 1] - first[index];
}

} // namespace Umbra
}   // namespace f4m_1428a4dd0

// @f4 0x1428a4e00
namespace f4m_1428a4e00 {
struct Object_1428a4e00 {
    char pad00[0x4c];
    uint32_t offset;  // 4C
};

// Returns the address at the self-relative offset at +0x4c, or null when it is 0.
char* FUN_1428a4e00(Object_1428a4e00* object)
{
    uint32_t offset = object->offset;
    if (!offset) {
        return 0;
    }
    return reinterpret_cast<char*>(object) + offset;
}
}   // namespace f4m_1428a4e00

// @f4 0x1428a4e10
namespace f4m_1428a4e10 {
struct Object_1428a4e10 {
    char pad00[0x4c];
    uint32_t indexOffset;  // 4C
    uint32_t dataOffset;   // 50
};

// The element of the data block (+0x50 offset) at the position stored in slot index of the index block (+0x4c offset).
int32_t* FUN_1428a4e10(Object_1428a4e10* object, int index)
{
    int32_t* indices = 0;
    int32_t* data = 0;
    if (object->dataOffset) {
        data = reinterpret_cast<int32_t*>(reinterpret_cast<char*>(object) + object->dataOffset);
    }
    if (object->indexOffset) {
        indices = reinterpret_cast<int32_t*>(reinterpret_cast<char*>(object) + object->indexOffset);
    }
    return data + indices[index];
}
}   // namespace f4m_1428a4e10

// @f4 0x1428a4e40
namespace f4m_1428a4e40 {
struct Object_1428a4e40 {
    char pad00[0x50];
    uint32_t offset;  // 50
};

// Returns the address at the self-relative offset at +0x50, or null when it is 0.
char* FUN_1428a4e40(Object_1428a4e40* object)
{
    uint32_t offset = object->offset;
    if (!offset) {
        return 0;
    }
    return reinterpret_cast<char*>(object) + offset;
}
}   // namespace f4m_1428a4e40

// @f4 0x1428a4e50
namespace f4m_1428a4e50 {
struct Object_1428a4e50 {
    uint32_t* values;
};

// Returns entry index of the array the object points to.
uint32_t FUN_1428a4e50(Object_1428a4e50* object, int32_t index)
{
    return object->values[index];
}
}   // namespace f4m_1428a4e50

// @f4 0x1428a4e60
namespace f4m_1428a4e60 {
// 1 for the 0xbaadc0de marker, otherwise the low 16 bits.
uint32_t FUN_1428a4e60(const uint32_t* value)
{
    uint32_t v = *value;
    if (v == 0xBAADC0DE) {
        return 1;
    }
    return static_cast<uint16_t>(v);
}
}   // namespace f4m_1428a4e60

// @f4 0x1428a4e80
namespace f4m_1428a4e80 {
int FUN_1428a4e80(int* self)
{
    return *self;
}
}   // namespace f4m_1428a4e80

// @f4 0x1428a4e90
namespace f4m_1428a4e90 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt10By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[4]) & 0x1;
}
}   // namespace f4m_1428a4e90

// @f4 0x1428a4ea0
namespace f4m_1428a4ea0 {
namespace {
    // Size of the data the header describes (third word); none for the placeholder magic.
    unsigned int GetRecordedSize(const unsigned int* pHeader)
    {
        return pHeader[0] == 0xBAADC0DE ? 0 : pHeader[2];
    }

    enum HeaderError { kOK, kNull, kBadMagic, kOldVersion, kNewVersion, kSwapped, kMisaligned, kTooSmall };

    // Error code for the header alone: magic, version and alignment.
    HeaderError CheckHeader(const unsigned int* pHeader)
    {
        HeaderError eError;
        if (!pHeader) {
            eError = kNull;
        } else {
            unsigned int uiMagic = pHeader[0];
            if ((uiMagic & 0xFFFF0000) != 0xD6000000) {
                eError = ((((uiMagic >> 8) & 0xFF) | ((uiMagic & 0xFF) << 8)) == 0xD600) ? kSwapped : kBadMagic;
            } else {
                unsigned int uiVersion = uiMagic & 0xFFFF;
                if (uiVersion > 0x12)
                    eError = kNewVersion;
                else if (uiVersion < 0x12)
                    eError = kOldVersion;
                else
                    eError = ((unsigned char)(unsigned __int64)pHeader & 0xF) ? kMisaligned : kOK;
            }
        }
        return eError;
    }
}

// Checks a data header in place. Returns 0 and stores the header pointer when it is usable; otherwise
// an error code: 1 null, 2 unknown magic, 3 older version, 4 newer version, 5 byte-swapped (other
// endianness), 6 not 16-byte aligned, 7 buffer smaller than the size the header records.
int FUN_1428a4ea0(const unsigned int** ppHeader, const unsigned int* pHeader, unsigned __int64 uiBufferSize)
{
    HeaderError eError = CheckHeader(pHeader);
    if (eError == kOK) {
        if (uiBufferSize < GetRecordedSize(pHeader))
            eError = kTooSmall;
        else if (ppHeader)
            *ppHeader = pHeader;
    }
    return eError;
}
}   // namespace f4m_1428a4ea0

// @f4 0x1428a4f50
namespace f4m_1428a4f50 {
extern const void* const DAT_14309b3c0[];
extern const void* const DAT_14309b3e8[];
extern const void* const DAT_14309b400[];

namespace Umbra
{
class Allocator;
Allocator* FUN_1428e39d0();

class AllocatorBase
{
 public:
    AllocatorBase(const void* const* vtable) : m_vtable(vtable)
    {
    }

    ~AllocatorBase()
    {
        m_vtable = DAT_14309b3c0;
    }

    const void* const* m_vtable;
};

class ForwardingAllocator : public AllocatorBase
{
 public:
    ForwardingAllocator(Allocator* parent) : AllocatorBase(DAT_14309b3e8), m_parent(parent)
    {
    }

    Allocator* m_parent;
};

class FixedBufferAllocator : public AllocatorBase
{
 public:
    FixedBufferAllocator(void* buffer, size_t size) : AllocatorBase(DAT_14309b400), m_buffer(buffer), m_size(size)
    {
    }

    void* m_buffer;
    size_t m_size;
};

class RuntimeTomeGenerator
{
 public:
    class Result
    {
    public:
        Result();
        ~Result()
        {
            FUN_1428e7690(this, false);
        }

        static void FUN_1428e7690(Result* result, bool keepTome);

        void* m_data[4];
    };
};

class ImpTomeCollection
{
 public:
    ImpTomeCollection(Allocator* allocator)
        : m_allocator(allocator), m_bufferAllocator(0, 0), m_initialized(false), m_ownsResult(false)
    {
    }

    ImpTomeCollection(void* buffer, size_t size)
        : m_allocator(0), m_bufferAllocator(buffer, size), m_initialized(false), m_ownsResult(false)
    {
    }

    ~ImpTomeCollection()
    {
        RuntimeTomeGenerator::Result::FUN_1428e7690(&m_result, m_ownsResult);
        m_ownsResult = false;
    }

 private:
    ForwardingAllocator m_allocator;
    FixedBufferAllocator m_bufferAllocator;
    bool m_initialized;
    unsigned char m_pad29[7];
    bool m_ownsResult;
    RuntimeTomeGenerator::Result m_result;
};

class TomeCollection
{
 public:
    void init(Allocator* allocator);

 private:
    unsigned char m_mem[0x70];
};

// src: PDB 1.10.155 0x1428a4f50 (Umbra::TomeCollection::init(Allocator*))
void TomeCollection::init(Allocator* allocator)
{
    ImpTomeCollection* imp = !this ? 0 : (ImpTomeCollection*)(((uintptr_t)this + 7) & ~(uintptr_t)7);
    if (!allocator)
        allocator = FUN_1428e39d0();
    imp->~ImpTomeCollection();
    new (m_mem) ImpTomeCollection(allocator);
}
}
}   // namespace f4m_1428a4f50
