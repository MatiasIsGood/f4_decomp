// src/f4staging/f4blk_142050000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>

// @f4 0x14205a1e0
namespace f4m_14205a1e0 {
// 32-byte script value element.
struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Copy-constructs count values from items into raw storage at destination.
void FUN_1420868a0(Value* destination, size_t count, const Value* items);

// Array storage: data, size and capacity.
struct ArrayPolicy {
    size_t capacity;
    ArrayPolicy() : capacity(0) {}
};

struct ValueArrayData {
    Value* data;
    size_t size;
    ArrayPolicy policy;
    ValueArrayData() : data(0), size(0) {}
    void FUN_1420cbf50(void* heap, size_t newSize);
};

// Array storage that remembers the heap it allocates from.
struct ValueArrayDH : ValueArrayData {
    void* heap;
    void Append(const Value* items, size_t count) {
        if (count) {
            size_t oldSize = size;
            FUN_1420cbf50(heap, size + count);
            FUN_1420868a0(data + oldSize, count, items);
        }
    }
    ValueArrayDH(const ValueArrayDH& other);
};

// Copy constructor: empty storage on the other array's heap, then append its values.
ValueArrayDH::ValueArrayDH(const ValueArrayDH& other) : heap(other.heap) {
    Append(other.data, other.size);
}
}   // namespace f4m_14205a1e0

// @f4 0x14205a560
namespace f4m_14205a560 {
// A 32-byte Scaleform value (a type word, then its payload); opaque here.
struct Value_142059aa0
{
	unsigned int m_flags;  // 00
	void* m_unk08;         // 08
	void* m_unk10;         // 10
	void* m_unk18;         // 18
};

// Allocator::ConstructArray: copy-constructs a_count values at a_items from a_source.
void FUN_1420868a0(Value_142059aa0* a_items, unsigned __int64 a_count, const Value_142059aa0* a_source);

// A Scaleform array of such values: data, size, capacity (the size policy).
struct ValueArray_142059aa0
{
	Value_142059aa0* m_data;       // 00
	unsigned __int64 m_size;       // 08
	unsigned __int64 m_capacity;   // 10

	// ArrayDataBase::ResizeNoConstruct: the heap is found from the address given.
	void FUN_1420cc130(const void* a_heapAddress, unsigned __int64 a_newSize);

	void Append(const Value_142059aa0* a_values, unsigned __int64 a_count)
	{
		if (a_count) {
			unsigned __int64 oldSize = m_size;
			FUN_1420cc130(this, m_size + a_count);
			FUN_1420868a0(m_data + oldSize, a_count, a_values);
		}
	}

	ValueArray_142059aa0* FUN_142059aa0(const ValueArray_142059aa0& a_other);
};

// The same array type as used by another owner here (a separately named stand-in, no extra members).
struct ValueArray_14205a560 : ValueArray_142059aa0
{
	ValueArray_14205a560* FUN_14205a560(const ValueArray_14205a560& a_other);
};

// Copy constructor: cleared to empty, then appends copies of every value of a_other.
ValueArray_14205a560* ValueArray_14205a560::FUN_14205a560(const ValueArray_14205a560& a_other)
{
	memset(this, 0, sizeof(*this));
	Append(a_other.m_data, a_other.m_size);
	return this;
}
}   // namespace f4m_14205a560

// @f4 0x14205a6d0
namespace f4m_14205a6d0 {
extern "C" {
    void FUN_142080360(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_14205a6d0(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    FUN_142080360(self, rdx, r8);

    return self;
}
}   // namespace f4m_14205a6d0

// @f4 0x14205a720
namespace f4m_14205a720 {
extern "C" {
    void FUN_142080460(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_14205a720(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    FUN_142080460(self, rdx, r8);

    return self;
}
}   // namespace f4m_14205a720

// @f4 0x14205a7b0
namespace f4m_14205a7b0 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	Member28_Object k28;
};

void FUN_14205f360(void*);

Object* FUN_14205a7b0(Object* apThis)
{
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	FUN_14205f360(&apThis->k28);
	return apThis;
}
}   // namespace f4m_14205a7b0

// @f4 0x14205a8a0
namespace f4m_14205a8a0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void FUN_142061b30(ConstructedObject* object);

extern const char DAT_142eafed0;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* FUN_14205a8a0(ConstructedObject* object)
{
    FUN_142061b30(object);
    object->vtable = &DAT_142eafed0;
    return object;
}
}   // namespace f4m_14205a8a0

// @f4 0x14205a8d0
namespace f4m_14205a8d0 {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const DAT_142eafed0[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* FUN_14205a8d0();
};
// Base class constructor.
void FUN_142061c50(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::FUN_14205a8d0()
{
    FUN_142061c50(this);
    vftable = DAT_142eafed0;
    return this;
}
}   // namespace f4m_14205a8d0

// @f4 0x14205a900
namespace f4m_14205a900 {
union Value16_FUN_14205a900 { int i; void* p[2]; };
struct Holder_FUN_14205a900 { unsigned int flags; unsigned int pad4; void* p8; Value16_FUN_14205a900 value; };

struct Setter_FUN_14205a900 {
    Setter_FUN_14205a900* FUN_14205a900(Holder_FUN_14205a900* h, const int* v);
};

Setter_FUN_14205a900* Setter_FUN_14205a900::FUN_14205a900(Holder_FUN_14205a900* h, const int* v)
{
    int x = *v;
    h->flags = (h->flags & 0xffffffe2) | 2;
    Value16_FUN_14205a900 t;
    t.i = x;
    h->value = t;
    return this;
}
}   // namespace f4m_14205a900

// @f4 0x14205a930
namespace f4m_14205a930 {
struct Value
{
    uint32_t Flags;             // 0x00
    uint8_t pad[12];
    uint64_t volatile p10;      // 0x10
    uint64_t volatile p18;      // 0x18
};
struct SrcObj
{
    uint8_t pad[8];
    uint64_t f8;                // 0x08
};
union VU { uint64_t volatile q[2]; uint32_t d[4]; };

// src: PC_PDB_2019 0x14205a930
void* FUN_14205a930(void* ret, Value* to, SrcObj** from)
{
    SrcObj* o = *from;
    VU vu;
    if ((uint64_t)o == o->f8 + 0x68)
    {
        uint64_t v = vu.q[1];
        to->Flags &= 0xffffffec;
        to->Flags |= 0xc;
        to->p10 = 0;
        to->p18 = v;
    }
    else
    {
        to->Flags &= 0xffffffea;
        to->Flags |= 0xa;
        to->p10 = (uint64_t)(*from);
        to->p18 = vu.q[1];
        ++*(uint32_t*)(to->p10 + 0x18);
    }
    return ret;
}
}   // namespace f4m_14205a930

// @f4 0x14205a990
namespace f4m_14205a990 {
// src: PC_PDB_2019 0x14205a990
extern "C" void FUN_142936d44(void* dst, const void* src, uint64_t n);
struct AllocVtbl {
    uint64_t pad0[10];
    void* (*init)(void* self, uint64_t size, void* ext);
    uint64_t pad58[4];
    void* (*alloc)(void* self, void* data);
};
struct AllocObject { AllocVtbl* vtbl; };
extern AllocObject* DAT_146577eb0;
struct ExtFlags {
    uint32_t value;
    ExtFlags() : value(0x155) {} 
};
struct FixedBitSetBase {
    unsigned char* pData;
    uint32_t BitsCount;
    FixedBitSetBase(const FixedBitSetBase& other);
};
FixedBitSetBase::FixedBitSetBase(const FixedBitSetBase& other)
{
    this->BitsCount = other.BitsCount;
    uint32_t nbytes = (this->BitsCount + 7) >> 3;
    void* p = DAT_146577eb0->vtbl->alloc(DAT_146577eb0, other.pData);
    AllocVtbl* vt = ((AllocObject*)p)->vtbl;
    ExtFlags ext;
    unsigned char* result = (unsigned char*)vt->init(p, nbytes, &ext);
    this->pData = result;
    FUN_142936d44(result, other.pData, nbytes);
}
}   // namespace f4m_14205a990

// @f4 0x14205aa00
namespace f4m_14205aa00 {
// What an allocation is for.
struct AllocInfo {
    AllocInfo(uint32_t id) : statId(id) {}

    uint32_t statId;
};

// A memory heap; only the allocating function is used here.
class MemoryHeap {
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
    virtual void* Alloc(size_t size, const AllocInfo& info);
};

// A set of bits kept in a block from a heap.
struct BitSet {
    BitSet(MemoryHeap* heap, uint32_t count);

    uint8_t* bits;
    uint32_t bitCount;
};

// Allocates room for the given number of bits and clears them all.
BitSet::BitSet(MemoryHeap* heap, uint32_t count) : bitCount(count)
{
    uint32_t byteCount = (count + 7) >> 3;
    bits = static_cast<uint8_t*>(heap->Alloc(byteCount, AllocInfo(0x155)));
    memset(bits, 0, byteCount);
}
}   // namespace f4m_14205aa00

// @f4 0x14205aa60
namespace f4m_14205aa60 {
class BufferAllocator {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void* Allocate(void* owner, size_t size, int32_t* flags);
};

extern BufferAllocator* DAT_146577eb0;

struct BitArray {
    BitArray* FUN_14205aa60(void* owner, uint32_t count);

    uint8_t* bits;
    uint32_t count;
};

// Allocates and clears storage for count bits.
BitArray* BitArray::FUN_14205aa60(void* owner, uint32_t count) {
    this->count = count;
    uint32_t bytes = (count + 7) >> 3;
    int32_t flags = 0x143;
    bits = static_cast<uint8_t*>(DAT_146577eb0->Allocate(owner, bytes, &flags));
    memset(bits, 0, bytes);
    return this;
}
}   // namespace f4m_14205aa60

// @f4 0x14205aac0
namespace f4m_14205aac0 {
void FUN_14205a990(void* apThis);

void* FUN_14205aac0(void* apThis)
{
	FUN_14205a990(apThis);
	return apThis;
}
}   // namespace f4m_14205aac0

// @f4 0x14205aae0
namespace f4m_14205aae0 {
struct ScaleformAllocator {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void* Allocate(size_t size, const uint32_t* hint) = 0;
};

struct FixedBitSetData {
    void* data;
    uint32_t bitCount;
};

// src: PDB 1.10.155
FixedBitSetData* FUN_14205aae0(FixedBitSetData* self, ScaleformAllocator* alloc, uint32_t bitCount)
{
    uint32_t byteCount = (bitCount + 7) >> 3;
    self->bitCount = bitCount;
    uint32_t hint = 341;
    void* data = alloc->Allocate(byteCount, &hint);
    self->data = data;
    memset(data, 0, byteCount);
    return self;
}
}   // namespace f4m_14205aae0

// @f4 0x14205ab40
namespace f4m_14205ab40 {
// src: Scaleform SDK, Src/Kernel/SF_BitSet.h (FixedBitSetBase / FixedBitSetLH)
struct FixedBitSetLH_323
{
    unsigned char* pData;    // 0x00
    unsigned int BitsCount;  // 0x08
};

// src: Scaleform SDK, Src/Kernel/SF_AllocInfo.h
struct AllocInfo
{
    unsigned int StatId;
};

struct MemoryHeap
{
    void** vtable;
};

typedef void* (*AllocAutoHeapFn)(MemoryHeap* heap, const void* heapAddr,
                                  size_t size, const AllocInfo* info);

extern "C" MemoryHeap* DAT_146577eb0;
extern "C" void FUN_142936d38(void* dst, int value, size_t count);

// Allocates and clears a bit set of bitsCount bits from the Scaleform global heap.
FixedBitSetLH_323* FUN_14205ab40(FixedBitSetLH_323* self, unsigned int bitsCount)
{
    self->BitsCount = bitsCount;
    unsigned int dataLen = (self->BitsCount + 7) / 8;
    AllocInfo info;
    info.StatId = 0x143;
    self->pData = (unsigned char*)((AllocAutoHeapFn)DAT_146577eb0->vtable[14])(
        DAT_146577eb0, self, dataLen, &info);
    FUN_142936d38(self->pData, 0, dataLen);
    return self;
}
}   // namespace f4m_14205ab40

// @f4 0x14205ae70
namespace f4m_14205ae70 {
extern "C" void FUN_1421281b0(void* self);

struct Src_14205ae70 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Src_14205ae70* FUN_14205ae70(Src_14205ae70* self, Src_14205ae70* src)
{
    self->unk00 = src->unk00;
    void* p = src->unk08;
    if (p != nullptr) {
        FUN_1421281b0(p);
    }
    self->unk08 = src->unk08;
    self->unk10 = src->unk10;
    return self;
}
}   // namespace f4m_14205ae70

// @f4 0x14205aeb0
namespace f4m_14205aeb0 {
extern "C" void FUN_1421281b0(void* ptr);

struct Src_14205aeb0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Dst_14205aeb0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" Dst_14205aeb0* FUN_14205aeb0(Dst_14205aeb0* self, Src_14205aeb0* src)
{
    void* v = *reinterpret_cast<void**>(src->unk00);
    self->unk00 = v;
    void* p = src->unk08;
    void* q = *reinterpret_cast<void**>(p);
    if (q != nullptr) {
        FUN_1421281b0(q);
    }
    self->unk08 = *reinterpret_cast<void**>(p);
    self->unk10 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 8);
    return self;
}
}   // namespace f4m_14205aeb0

// @f4 0x14205af00
namespace f4m_14205af00 {
struct ObservedLayout2 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

struct ObservedLayout1 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

uint64_t FUN_14205af00(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint32_t value1 = typed2->field0;
    typed1->field0 = value1;
    const uint64_t value71 = typed2->field8;
    typed1->field8 = value71;
    *reinterpret_cast<uint32_t*>(value71 + 0x18) = (*reinterpret_cast<const uint32_t*>(value71 + 0x18) + 1);
    const uint32_t value181 = typed2->field10;
    typed1->field10 = value181;
    const uint64_t value241 = typed2->field18;
    typed1->field18 = value241;
    const uint64_t value321 = typed2->field20;
    typed1->field20 = value321;
    const uint64_t value401 = typed2->field28;
    typed1->field28 = value401;
    const uint32_t value481 = typed2->field10;
    if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value481 >> 9)) & 1) == 0)) {
            const uint64_t value691 = typed2->field18;
            *reinterpret_cast<uint32_t*>(value691) = (*reinterpret_cast<const uint32_t*>(value691) + 1);
        } else {
            if (!((value481 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value481 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value481 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value961 = typed2->field28;
                            if (!(value961 == 0)) {
                                const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value961 + 0x20);
                                *reinterpret_cast<uint32_t*>(value961 + 0x20) = ((value1111 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1021 = typed2->field20;
                        if (!(value1021 == 0)) {
                            const uint32_t value1111 = *reinterpret_cast<const uint32_t*>(value1021 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1021 + 0x20) = ((value1111 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1281 = typed2->field20;
                *reinterpret_cast<uint32_t*>(value1281 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1281 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_14205af00

// @f4 0x14205af90
namespace f4m_14205af90 {
struct ObservedLayout2 {
    uint64_t field0;
    uint64_t field8;
};

struct ObservedLayout1 {
    uint32_t field0;
    uint8_t unknown4[4];
    uint64_t field8;
    uint32_t field10;
    uint8_t unknown14[4];
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
};

uint64_t FUN_14205af90(ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    const uint64_t value1 = typed2->field0;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(value1);
    typed1->field0 = value61;
    const uint64_t value111 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    typed1->field8 = value111;
    *reinterpret_cast<uint32_t*>(value111 + 0x18) = (*reinterpret_cast<const uint32_t*>(value111 + 0x18) + 1);
    const uint64_t value221 = typed2->field8;
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(value221);
    typed1->field10 = value261;
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value221 + 0x8);
    typed1->field18 = value321;
    const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value221 + 0x10);
    typed1->field20 = value401;
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value221 + 0x18);
    typed1->field28 = value481;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(value221);
    if (!(static_cast<int32_t>((value561 & 0x1f)) <= static_cast<int32_t>(9))) {
        if (!((static_cast<uint8_t>((value561 >> 9)) & 1) == 0)) {
            const uint64_t value771 = *reinterpret_cast<const uint64_t*>(value221 + 0x8);
            *reinterpret_cast<uint32_t*>(value771) = (*reinterpret_cast<const uint32_t*>(value771) + 1);
        } else {
            if (!((value561 & 0x1f) == 10)) {
                if (!(static_cast<int32_t>((value561 & 0x1f)) <= static_cast<int32_t>(10))) {
                    if (!(static_cast<int32_t>((value561 & 0x1f)) <= static_cast<int32_t>(15))) {
                        if (!(static_cast<int32_t>((value561 & 0x1f)) > static_cast<int32_t>(0x11))) {
                            const uint64_t value1041 = *reinterpret_cast<const uint64_t*>(value221 + 0x18);
                            if (!(value1041 == 0)) {
                                const uint32_t value1191 = *reinterpret_cast<const uint32_t*>(value1041 + 0x20);
                                *reinterpret_cast<uint32_t*>(value1041 + 0x20) = ((value1191 + 1) & 0x8fbfffffu);
                            }
                        }
                    } else {
                        const uint64_t value1101 = *reinterpret_cast<const uint64_t*>(value221 + 0x10);
                        if (!(value1101 == 0)) {
                            const uint32_t value1191 = *reinterpret_cast<const uint32_t*>(value1101 + 0x20);
                            *reinterpret_cast<uint32_t*>(value1101 + 0x20) = ((value1191 + 1) & 0x8fbfffffu);
                        }
                    }
                }
            } else {
                const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(value221 + 0x10);
                *reinterpret_cast<uint32_t*>(value1361 + 0x18) = (*reinterpret_cast<const uint32_t*>(value1361 + 0x18) + 1);
            }
        }
    }
    return reinterpret_cast<uintptr_t>(typed1);
}
}   // namespace f4m_14205af90
