// src/f4staging/f4blk_141530000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x14153d010
namespace f4m_14153d010 {
// FUN_14153d010: calls virtual function 6 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_14153d010 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object_14153d010 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_14153d010* inner;  // 48

    void FUN_14153d010();
};

void Object_14153d010::FUN_14153d010()
{
    inner->Unk06();
}
}   // namespace f4m_14153d010

// @f4 0x14153d020
namespace f4m_14153d020 {
struct Unk14153D020 {
    int unk00;
};

unsigned short FUN_14153d020(Unk14153D020* table, __int64 key)
{
    __int64 d = (int)key - table->unk00;
    return (unsigned short)(d >> 5);
}
}   // namespace f4m_14153d020

// @f4 0x14153d030
namespace f4m_14153d030 {
// src: reasoned; a 128-byte entry
struct Entry_14153d030 {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table_14153d030 {
    char unk00[0x60];
    Entry_14153d030* entries;  // 60
};

struct Handle_14153d030 {
    Table_14153d030* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table. Name unknown.
Entry_14153d030* FUN_14153d030(const Handle_14153d030* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace f4m_14153d030

// @f4 0x14153d040
namespace f4m_14153d040 {
int FUN_14153d040() { return 0; }
}   // namespace f4m_14153d040

// @f4 0x14153d050
namespace f4m_14153d050 {
// src: reasoned layout: a pointer array at +0x10
struct List_14153d050 {
    void* unk00;    // 00
    void* unk08;    // 08
    void** items;   // 10
};

// src: reasoned; item i. Name unknown.
void* FUN_14153d050(const List_14153d050* list, int i)
{
    return list->items[i];
}
}   // namespace f4m_14153d050

// @f4 0x14153d060
namespace f4m_14153d060 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt3CByC0FFFFFF(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[15]) & 0xc0ffffff;
}
}   // namespace f4m_14153d060

// @f4 0x14153d070
namespace f4m_14153d070 {
// One 0x20-byte slot of the table below (its contents are not known here).
struct TableSlot_14153d070
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// A table whose slots start at the pointer at +0x0, indexed by a 16-bit slot number.
struct SlotTable_14153d070
{
	TableSlot_14153d070* m_slots;  // 00

	TableSlot_14153d070* FUN_14153d070(unsigned short a_index);
	const TableSlot_14153d070* FUN_14153d080(unsigned short a_index) const;
};

// Address of slot a_index.
TableSlot_14153d070* SlotTable_14153d070::FUN_14153d070(unsigned short a_index)
{
	return &m_slots[a_index];
}
}   // namespace f4m_14153d070

// @f4 0x14153d080
namespace f4m_14153d080 {
// One 0x20-byte slot of the table below (its contents are not known here).
struct TableSlot_14153d070
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
};

// A table whose slots start at the pointer at +0x0, indexed by a 16-bit slot number.
struct SlotTable_14153d070
{
	TableSlot_14153d070* m_slots;  // 00

	TableSlot_14153d070* FUN_14153d070(unsigned short a_index);
	const TableSlot_14153d070* FUN_14153d080(unsigned short a_index) const;
};


// Address of slot a_index (read-only).
const TableSlot_14153d070* SlotTable_14153d070::FUN_14153d080(unsigned short a_index) const
{
	return &m_slots[a_index];
}
}   // namespace f4m_14153d080

// @f4 0x14153d090
namespace f4m_14153d090 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_14153d090(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d090

// @f4 0x14153d0a0
namespace f4m_14153d0a0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_14153d0a0(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d0a0

// @f4 0x14153d0b0
namespace f4m_14153d0b0 {
__int64 FUN_14153d0b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14153d0b0

// @f4 0x14153d0c0
namespace f4m_14153d0c0 {
__int64 FUN_14153d0c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14153d0c0

// @f4 0x14153d0d0
namespace f4m_14153d0d0 {
// FUN_14153d0d0: calls virtual function 5 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_14153d0d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object_14153d0d0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_14153d0d0* inner;  // 48

    void FUN_14153d0d0();
};

void Object_14153d0d0::FUN_14153d0d0()
{
    inner->Unk05();
}
}   // namespace f4m_14153d0d0

// @f4 0x14153d0e0
namespace f4m_14153d0e0 {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int FUN_14153d0e0(UnkObject* self) {
    return self->unk0C;
}
}   // namespace f4m_14153d0e0

// @f4 0x14153d0f0
namespace f4m_14153d0f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

unsigned int FUN_14153d0f0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_14153d0f0

// @f4 0x14153d100
namespace f4m_14153d100 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_14153d100(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d100

// @f4 0x14153d110
namespace f4m_14153d110 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_14153d110(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d110

// @f4 0x14153d120
namespace f4m_14153d120 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_14153d120(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d120

// @f4 0x14153d130
namespace f4m_14153d130 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_14153d130(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_14153d130

// @f4 0x14153d140
namespace f4m_14153d140 {
// FUN_14153d140: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_14153d140 {
    uint64_t unk00;  // 00
};

struct Inner_14153d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_14153d140 part;  // 10
};

struct Object_14153d140 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_14153d140* inner;  // C0

    Part_14153d140* FUN_14153d140();
};

Part_14153d140* Object_14153d140::FUN_14153d140()
{
    return &inner->part;
}
}   // namespace f4m_14153d140

// @f4 0x14153d150
namespace f4m_14153d150 {
// FUN_14153d150: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part_14153d150 {
    uint64_t unk00;  // 00
};

struct Inner_14153d150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part_14153d150 part;  // 10
};

struct Object_14153d150 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner_14153d150* inner;  // C0

    Part_14153d150* FUN_14153d150();
};

Part_14153d150* Object_14153d150::FUN_14153d150()
{
    return &inner->part;
}
}   // namespace f4m_14153d150

// @f4 0x14153d160
namespace f4m_14153d160 {
// src: REASONED reads a 32-bit element at a signed index.
uint32_t ReadSignedIndexDword(const uint32_t* values, int32_t index) {
    return values[index];
}
}   // namespace f4m_14153d160

// @f4 0x14153d170
namespace f4m_14153d170 {
// FUN_14153d170: calls virtual function 4 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner_14153d170 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object_14153d170 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner_14153d170* inner;  // 48

    void FUN_14153d170();
};

void Object_14153d170::FUN_14153d170()
{
    inner->Unk04();
}
}   // namespace f4m_14153d170

// @f4 0x14153d180
namespace f4m_14153d180 {
struct hkVector4f {
    __m128 m_quad;

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setXYZ_0(const hkVector4f& v) {
        m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v.m_quad), 4), 4));
    }

    void setXYZ(const hkVector4f& v) {
        __m128 hi = _mm_unpackhi_ps(v.m_quad, m_quad);
        m_quad = _mm_shuffle_ps(v.m_quad, hi, _MM_SHUFFLE(3, 0, 1, 0));
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree {

struct Codec32 {
    hkAabb m_aabb;

    void setAabb(const hkAabb& aabb) {
        m_aabb.m_min.setXYZ(aabb.m_min);
        m_aabb.m_max.setXYZ(aabb.m_max);
    }

    void include(const hkAabb& x);
};

// src: PC_PDB_2019 0x14153d180
void Codec32::include(const hkAabb& x) {
    hkAabb aabb;
    aabb.m_min.setMin(x.m_min, m_aabb.m_min);
    hkVector4f maxClean;
    maxClean.setXYZ_0(m_aabb.m_max);
    aabb.m_max.setMax(x.m_max, maxClean);
    setAabb(aabb);
}

} // namespace hkcdDynamicTree
}   // namespace f4m_14153d180

// @f4 0x14153d1c0
namespace f4m_14153d1c0 {
struct Record_14153d1c0
{
    unsigned __int64 field00, field08;
    unsigned short first;
    unsigned short field12;
    unsigned int second;
};

// src: reasoned - assigns the record's 16-bit and 32-bit values.
void SetRecordValuePair(Record_14153d1c0* record, unsigned short first, unsigned int second)
{
    record->first = first;
    record->second = second;
}
}   // namespace f4m_14153d1c0

// @f4 0x14153d1d0
namespace f4m_14153d1d0 {
uint32_t FUN_14153d1d0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg3));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg4));
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value3);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg5 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    return value7;
}
}   // namespace f4m_14153d1d0

// @f4 0x14153d200
namespace f4m_14153d200 {
void FUN_14153d200(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  uint64_t argument5,int64_t argument6,uint64_t argument7,uint64_t argument8)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument6 + 0x28);

  *argument1 = argument5;

  argument1[0xb] = argument7;

  argument1[1] = value1;

  argument1[8] = argument2;

  argument1[9] = argument3;

  argument1[10] = argument4;

  argument1[0xc] = argument6;

  argument1[0xd] = *(uint64_t *)(argument2 + 8);

  argument1[2] = argument8;

  return;

}
}   // namespace f4m_14153d200

// @f4 0x14153d240
namespace f4m_14153d240 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void FUN_14153d240(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::FUN_14153d240(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace f4m_14153d240

// @f4 0x14153d280
namespace f4m_14153d280 {
struct Object_14153d280
{
    void FUN_14153d280(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object_14153d280::FUN_14153d280(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace f4m_14153d280

// @f4 0x14153d310
namespace f4m_14153d310 {
void FUN_14153d310(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)



{

  uint64_t value1;

  

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace f4m_14153d310

// @f4 0x14153d350
namespace f4m_14153d350 {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void FUN_14153d350(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace f4m_14153d350

// @f4 0x14153d3b0
namespace f4m_14153d3b0 {
struct __declspec(align(16)) Entry_14153d3b0
{
    __m128 first;       // 0x00
    __m128 second;      // 0x10
};

struct Cursor_14153d3b0
{
    __m128 first;               // 0x00
    __m128 second;              // 0x10
    Entry_14153d3b0* entry;     // 0x20
    uint16_t index;             // 0x28
};

struct Array_14153d3b0
{
    Entry_14153d3b0* entries;   // 0x00
    char pad[0x18];
    uint16_t current;           // 0x20

    void FUN_14153d3b0(Cursor_14153d3b0* out) const;
};

void Array_14153d3b0::FUN_14153d3b0(Cursor_14153d3b0* out) const
{
    out->index = current;
    Entry_14153d3b0* entry = out->entry = &entries[current];
    out->second = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(entry->second), 4), 4));
    out->first = entry->first;
}
}   // namespace f4m_14153d3b0

// @f4 0x14153d3f0
namespace f4m_14153d3f0 {
struct Entry_14153d3f0
{
    char pad[0x1e];
    uint16_t value;     // 0x1e
};

struct Table_14153d3f0
{
    Entry_14153d3f0* entries;   // 0x00

    int FUN_14153d3f0(uint16_t index, uint16_t expected);
};

int Table_14153d3f0::FUN_14153d3f0(uint16_t index, uint16_t expected)
{
    return entries[index].value == expected;
}
}   // namespace f4m_14153d3f0

// @f4 0x14153d700
namespace f4m_14153d700 {
namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_min = m_aabb.m_min; aabb.m_max = m_aabb.m_max; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.m_min.setMin(a.m_min, b.m_min); m_aabb.m_max.setMax(a.m_max, b.m_max); }
		__forceinline hkBool32 isInternal() const { return hkBool32(m_children[0]); }
		__forceinline T getParent() const { return m_parent; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setParent(const T& i) { m_parent = i; }
		__forceinline void setChild(int i, const T& c) { m_children[i] = c; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : public CodecRaw<hkUint32>
	{
	};

	struct CodecRawUlong : public CodecRaw<hkUlong>
	{
	};


	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline void getAabb(hkAabb& aabb) const { aabb.m_max.setXYZ_0(m_aabb.m_max); aabb.m_min = m_aabb.m_min; }
		__forceinline void include(const hkAabb& aabb)
		{
			hkVector4 mi; mi.setMin(aabb.m_min, m_aabb.m_min);
			hkVector4 ma; ma.setXYZ_0(m_aabb.m_max);
			ma.setMax(aabb.m_max, ma);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkVector4 mi; mi.setMin(a.m_min, b.m_min);
			hkVector4 ma; ma.setMax(a.m_max, b.m_max);
			m_aabb.m_min.setXYZ(mi);
			m_aabb.m_max.setXYZ(ma);
		}
		__forceinline hkBool32 isInternal() const { return getChild(0); }
		__forceinline Index getParent() const { return Index(m_aabb.m_min.getInt16W()); }
		__forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setParent(const Index& i) { m_aabb.m_min.setInt24W(i); }
		__forceinline void setChild(int i, const Index& c) { reinterpret_cast<Index*>(&m_aabb.m_max)[6 + i] = c; }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(MetricData& metricData, const hkAabb& aabb) const
		{
			aabb.getCenter2(metricData.m_center);
			aabb.getExtents(metricData.m_extent);
		}

		template <typename NODE>
		inline int metricSelect(const MetricData& metricData, const NODE* __restrict x, const NODE* __restrict y) const
		{
			hkAabb ax; x->getAabb(ax);
			hkAabb ay; y->getAabb(ay);
			hkVector4 cx; ax.getCenter2(cx); cx.sub(metricData.m_center);
			hkVector4 cy; ay.getCenter2(cy); cy.sub(metricData.m_center);
			hkVector4 ex; ax.getExtents(ex); ex.add(metricData.m_extent);
			hkVector4 ey; ay.getExtents(ey); ey.add(metricData.m_extent);
			return (cx.lengthSquared<3>() * ex.horizontalAdd<3>()).isGreater(cy.lengthSquared<3>() * ey.horizontalAdd<3>()) ? 1 : 0;
		}
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int numNodes);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node* n) const { return Index(n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			const Index newNode = m_firstFree;
			m_firstFree = *reinterpret_cast<const Index*>(&m_nodes[m_firstFree]);
			return newNode;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

		__forceinline void replaceChild(Index parent, Index child, Index newChild)
		{
			this->getNode(parent).setChild(this->getNode(parent).getChild(1) == child, newChild);
		}
	protected:
		void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d700
	template <>
	void Tree<DynamicStorage16>::internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Node* newParent = &this->getNode(this->allocateNode());
			Node* sibling = &this->getNode(insertionPoint);
			if (sibling->isInternal())
			{
				AnisotropicMetric::MetricData metric; this->metricInitialize(metric, leafAabb);
				do
				{
					Node* children[2] = { &this->getNode(sibling->getChild(0)), &this->getNode(sibling->getChild(1)) };
					sibling->include(leafAabb);
					sibling = children[this->metricSelect(metric, children[0], children[1])];
				} while (sibling->isInternal());
			}
			const Index newParentIndex = this->getIndex(newParent);
			if (sibling->getParent())
			{
				replaceChild(sibling->getParent(), this->getIndex(sibling), newParentIndex);
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent->setParent(sibling->getParent());
			newParent->setChild(0, this->getIndex(sibling));
			newParent->setChild(1, leafIndex);
			sibling->setParent(newParentIndex);
			this->getNode(leafIndex).setParent(newParentIndex);
			hkAabb aabb; sibling->getAabb(aabb);
			newParent->merge(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			this->getNode(leafIndex).setParent(0);
		}
	}
}
}   // namespace f4m_14153d700

// @f4 0x14153d9d0
namespace f4m_14153d9d0 {
// Layouts: PC_PDB_2019 class records for hkcdDynamicTree (Tree, DynamicStorage, Codec32); hkAabb from the shared header
namespace hkcdDynamicTree
{
	struct Codec32
	{
		typedef hkUint16 Index;

		__forceinline Index getParent() const { return (Index)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(Index i) { m_aabb.m_min.setInt24W(i); }
		__forceinline Index getChild(int i) const { return (reinterpret_cast<const Index*>(&m_aabb.m_max))[6 + i]; }
		__forceinline void setChild(int i, Index c) { (reinterpret_cast<Index*>(&m_aabb.m_max))[6 + i] = c; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }
		__forceinline void setNext(Index i) { *reinterpret_cast<Index*>(this) = i; }
		__forceinline void getAabb(hkAabb& aabbOut) const { aabbOut.m_max.setXYZ_0(m_aabb.m_max); aabbOut.m_min = m_aabb.m_min; }
		__forceinline void setAabb(const hkAabb& aabb) { m_aabb.m_min.setXYZ(aabb.m_min); m_aabb.m_max.setXYZ(aabb.m_max); }

		hkAabb m_aabb;
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		__forceinline Node& getNode(Index i) { return m_nodes[i]; }
		__forceinline const Node& getNode(Index i) const { return m_nodes[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline void releaseNode(Index i) { getNode(i).setNext(m_firstFree); m_firstFree = i; }

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		hkUint16 m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStorage16 : public DefaultDynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		Index internalRemove(Index leafIndex);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x14153d9d0
	template <>
	hkUint16 Tree<DynamicStorage16>::internalRemove(hkUint16 leafIndex)
	{
		hkAabb aabb; getNode(leafIndex).getAabb(aabb);
		if (leafIndex != m_root)
		{
			Node& leaf = getNode(leafIndex);
			Node& parent = getNode(leaf.getParent());
			Node& sibling = getNode(parent.getChild(1 - (parent.getChild(1) == leafIndex)));
			if (parent.getParent())
			{
				sibling.setParent(parent.getParent());
				Index grand = parent.getParent();
				getNode(grand).setChild(getNode(grand).getChild(1) == leaf.getParent(), getIndex(sibling));
				releaseNode(leaf.getParent());
				Node* node = &getNode(sibling.getParent());
				do
				{
					Index next = node->getParent();
					Index idx = getIndex(*node);
					hkAabb a, b, merged;
					getNode(getNode(idx).getChild(0)).getAabb(a);
					getNode(getNode(idx).getChild(1)).getAabb(b);
					merged.setUnion(a, b);
					hkVector4Comparison minComp = merged.m_min.lessEqual(aabb.m_min);
					getNode(idx).setAabb(merged);
					hkVector4Comparison maxComp = aabb.m_max.lessEqual(merged.m_max);
					hkVector4Comparison both; both.setAnd(minComp, maxComp);
					if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
					{
						return idx;
					}
					node = next ? &getNode(next) : 0;
				} while (node);
			}
			else
			{
				releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling.setParent(0);
			}
		}
		else
		{
			m_root = 0;
		}
		return m_root;
	}
}
}   // namespace f4m_14153d9d0
