// src/f4staging/f4blk_1401a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1401a30d0
namespace f4m_1401a30d0 {
namespace hknpShapeType
{
enum Enum
{
    CONVEX_SHAPE = 0
};
}

class hknpShape
{
public:
    virtual ~hknpShape() {}
};

class hknpConvexShape : public hknpShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

// src: PC_PDB_2019 0x1401a30d0
hknpShapeType::Enum hknpConvexShape::getType() const
{
    return hknpShapeType::CONVEX_SHAPE;
}
}   // namespace f4m_1401a30d0

// @f4 0x1401a30e0
namespace f4m_1401a30e0 {
struct Obj_1401a30e0
{
    int FUN_1401a30e0();
};

int Obj_1401a30e0::FUN_1401a30e0()
{
    return 2;
}
}   // namespace f4m_1401a30e0

// @f4 0x1401a30f0
namespace f4m_1401a30f0 {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_1401a30f0
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_1401a30f0
{
    hkVector4Comparison_1401a30f0 FUN_1401a30f0(const hkVector4_1401a30f0& other) const; // greater
    __m128 quad;
};

hkVector4Comparison_1401a30f0 hkVector4_1401a30f0::FUN_1401a30f0(const hkVector4_1401a30f0& other) const
{
    hkVector4Comparison_1401a30f0 result;
    result.mask = _mm_cmplt_ps(other.quad, quad);
    return result;
}
}   // namespace f4m_1401a30f0

// @f4 0x1401a3100
namespace f4m_1401a3100 {
uint32_t FUN_1401a3100(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x10) | 1);
    *reinterpret_cast<float*>(arg1 + 0x14) = arg3;
    *reinterpret_cast<uint16_t*>(arg1 + 0x30) = static_cast<uint16_t>(arg2);
    *reinterpret_cast<uint16_t*>(arg1 + 0x32) = (((static_cast<uint16_t>(arg4) + 15) & static_cast<uint16_t>(0xfff0)) - 0x30);
    return 0xfff0;
}
}   // namespace f4m_1401a3100

// @f4 0x1401a3130
namespace f4m_1401a3130 {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt13And20And12And18And14And10(uint8_t* fields, uint8_t value) {
    fields[19] = value;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    fields[18] = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 20) = 0;
    *reinterpret_cast<uint16_t*>(fields + 16) = 0;
}
}   // namespace f4m_1401a3130

// @f4 0x1401a3150
namespace f4m_1401a3150 {
void FUN_1401a3150(void* rcx, void* rdx)
{
    uint16_t* wordPtr = (uint16_t*)((uint8_t*)rcx + 0x10);
    *wordPtr = 0x111;

    uint8_t* basePtr = (uint8_t*)rcx + 0x30;
    __m128 xmm0 = *(__m128*)rdx;
    uint16_t offset = *((uint16_t*)(basePtr + 2));
    uint8_t* __restrict destPtr = basePtr + offset;

    *(__m128*)(destPtr) = xmm0;
    *(__m128*)(destPtr + 0x10) = xmm0;
    *(__m128*)(destPtr + 0x20) = xmm0;
    *(__m128*)(destPtr + 0x30) = xmm0;

    uint32_t* floatPtr = (uint32_t*)(destPtr + 0xc);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x1c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x2c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x3c);
    *floatPtr = 0x3f000000;
}
}   // namespace f4m_1401a3150

// @f4 0x1401a31a0
namespace f4m_1401a31a0 {
// Four lane masks: the first is a float mask, the others are stored as integer masks.  src: reasoned name
struct LaneMasks {
    __m128 x;   // 0x00
    __m128i y;  // 0x10
    __m128i z;  // 0x20
    __m128i w;  // 0x30
};

// Produces the per-lane "first less than second" masks of the two four-float blocks.  src: reasoned name
void FUN_1401a31a0(const LaneMasks* a, const LaneMasks* b, LaneMasks* result)
{
    __m128 ax = a->x;
    __m128 ay = _mm_castsi128_ps(a->y);
    __m128 aw = _mm_castsi128_ps(a->w);
    __m128 az = _mm_castsi128_ps(a->z);

    result->x = _mm_cmplt_ps(ax, b->x);
    result->y = _mm_castps_si128(_mm_cmplt_ps(ay, _mm_castsi128_ps(b->y)));
    result->z = _mm_castps_si128(_mm_cmplt_ps(az, _mm_castsi128_ps(b->z)));
    result->w = _mm_castps_si128(_mm_cmplt_ps(aw, _mm_castsi128_ps(b->w)));
}
}   // namespace f4m_1401a31a0

// @f4 0x1401a31e0
namespace f4m_1401a31e0 {
// addr: 0x1401a31e0
// src: reasoned name

struct __declspec(align(16)) Source_1401a31e0 {
    uint64_t data[8];
};

void FUN_1401a31e0(Source_1401a31e0* __restrict a, Source_1401a31e0* __restrict b)
{
    *a = *b;
}
}   // namespace f4m_1401a31e0

// @f4 0x1401a3200
namespace f4m_1401a3200 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1401a3200 {
    uint16_t value;
};

// Updates the object's field in place.
void FUN_1401a3200(Owner_1401a3200* p, uint16_t value) { p->value |= value; }
}   // namespace f4m_1401a3200

// @f4 0x1401a3210
namespace f4m_1401a3210 {
struct Matrix { __m128 a,b,c,d; void FUN_1401a3210(const Matrix& other); };
void Matrix::FUN_1401a3210(const Matrix& other) { a=other.a;b=other.b;c=other.c;d=other.d; }
}   // namespace f4m_1401a3210

// @f4 0x1401a3230
namespace f4m_1401a3230 {
extern "C" __m128 DAT_143828620;
extern "C" __m128 DAT_143828630;
extern "C" __m128 DAT_143828640;

extern "C" void FUN_1401a3230(void* self)
{
    __m128 a = DAT_143828620;
    __m128 b = DAT_143828630;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<__m128*>(self) = a;
    a = DAT_143828640;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x10) = b;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x20) = a;
}
}   // namespace f4m_1401a3230

// @f4 0x1401a3260
namespace f4m_1401a3260 {
struct PackedFlags1401a3260 {
    uint8_t unk00[8];
    long bits;
};

// Atomically replaces the upper 16 bits of the packed word, keeping the lower 16.
void FUN_1401a3260(PackedFlags1401a3260* flags, uint32_t high)
{
    high <<= 16;
    for (;;) {
        long old = flags->bits;
        long updated = (old & 0xffff) | high;
        if (_InterlockedCompareExchange(&flags->bits, updated, old) == old)
            break;
    }
}
}   // namespace f4m_1401a3260

// @f4 0x1401a3290
namespace f4m_1401a3290 {
struct FUN_1401a3290_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void FUN_1401a3290(FUN_1401a3290_Struct* self, const FUN_1401a3290_Struct* a2, const FUN_1401a3290_Struct* a3, const FUN_1401a3290_Struct* a4)
{
    __m128 v0 = a2->unk00;
    __m128 v1 = _mm_and_ps(a3->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, a4->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = a2->unk10;
    __m128 v4 = _mm_and_ps(a3->unk10, v3);
    v3 = _mm_andnot_ps(v3, a4->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = a2->unk20;
    __m128 v6 = _mm_and_ps(a3->unk20, v5);
    v5 = _mm_andnot_ps(v5, a4->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = a2->unk30;
    __m128 v8 = _mm_and_ps(a3->unk30, v7);
    v7 = _mm_andnot_ps(v7, a4->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace f4m_1401a3290

// @f4 0x1401a32f0
namespace f4m_1401a32f0 {
struct FUN_1401a3290_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void FUN_1401a32f0(FUN_1401a3290_Struct* self, const FUN_1401a3290_Struct* a2, const FUN_1401a3290_Struct* a3, const FUN_1401a3290_Struct* a4)
{
    __m128 v0 = a2->unk00;
    __m128 v1 = _mm_and_ps(a3->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, a4->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = a2->unk10;
    __m128 v4 = _mm_and_ps(a3->unk10, v3);
    v3 = _mm_andnot_ps(v3, a4->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = a2->unk20;
    __m128 v6 = _mm_and_ps(a3->unk20, v5);
    v5 = _mm_andnot_ps(v5, a4->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = a2->unk30;
    __m128 v8 = _mm_and_ps(a3->unk30, v7);
    v7 = _mm_andnot_ps(v7, a4->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace f4m_1401a32f0

// @f4 0x1401a3350
namespace f4m_1401a3350 {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_1401a3350
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_1401a3350
{
    void FUN_1401a3350(const hkVector4Comparison_1401a3350& comp, const hkVector4_1401a3350& a, const hkVector4_1401a3350& b); // setSelect
    __m128 quad;
};

void hkVector4_1401a3350::FUN_1401a3350(const hkVector4Comparison_1401a3350& comp, const hkVector4_1401a3350& a, const hkVector4_1401a3350& b)
{
    quad = _mm_or_ps(_mm_and_ps(comp.mask, a.quad), _mm_andnot_ps(comp.mask, b.quad));
}
}   // namespace f4m_1401a3350

// @f4 0x1401a3370
namespace f4m_1401a3370 {
void FUN_1401a3370(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace f4m_1401a3370

// @f4 0x1401a3380
namespace f4m_1401a3380 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401a3380(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401a3380

// @f4 0x1401a33a0
namespace f4m_1401a33a0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401a33a0(void **item);
};

bool HolderStub::FUN_1401a33a0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401a33a0

// @f4 0x1401a3480
namespace f4m_1401a3480 {
uint64_t FUN_1401a4170(uint64_t, uint64_t);

extern uint64_t DAT_1458d4980;

uint64_t FUN_1401a3480(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1) = value1;
    if (value1 == 0xffffffffu) {
        return arg1;
    }
    const uint64_t value3 = DAT_1458d4980;
    FUN_1401a4170(value3, arg1);
    return arg1;
}
}   // namespace f4m_1401a3480

// @f4 0x1401a34b0
namespace f4m_1401a34b0 {
struct Handle_1401a34b0;
extern void* DAT_1458d4980;
void FUN_1401a4170(void* table, Handle_1401a34b0* h);

struct Handle_1401a34b0 {
    uint32_t id;
};

Handle_1401a34b0* FUN_1401a34b0(Handle_1401a34b0* self, const Handle_1401a34b0* other)
{
    self->id = other->id;
    if (self->id != 0xffffffff)
        FUN_1401a4170(DAT_1458d4980, self);
    return self;
}
}   // namespace f4m_1401a34b0

// @f4 0x1401a34e0
namespace f4m_1401a34e0 {
extern "C" void* DAT_1458d4980;
extern "C" void FUN_1401a41f0(void* self, void* handle);
extern "C" void FUN_1401a4170(void* self, void* handle);

extern "C" void* FUN_1401a34e0(void* self, int* src)
{
    if (*reinterpret_cast<int*>(self) != -1) {
        FUN_1401a41f0(DAT_1458d4980, self);
    }
    int value = *src;
    *reinterpret_cast<int*>(self) = value;
    if (value != -1) {
        FUN_1401a4170(DAT_1458d4980, self);
    }
    return self;
}
}   // namespace f4m_1401a34e0

// @f4 0x1401a3530
namespace f4m_1401a3530 {
// The entry the id is looked up in.  src: reasoned name
extern "C" struct EntryTable* DAT_1458d4980;

// Looks the id up in the table.  src: reasoned name
extern "C" void FUN_1401a41f0(struct EntryTable* table, uint32_t* id);

// The object holding a table id; its first field is the id.
// src: reasoned name
struct TableId {
    uint32_t id;  // 0x00
};

// Looks the id up in the global table unless it is the invalid id.
// src: reasoned name
void TableId_Lookup(TableId* self)
{
    if (DAT_1458d4980 != NULL && self->id != 0xFFFFFFFF)
        FUN_1401a41f0(DAT_1458d4980, &self->id);
}
}   // namespace f4m_1401a3530

// @f4 0x1401a3730
namespace f4m_1401a3730 {
bool FUN_1401a3730(const int* value)
{
    return *value != -1;
}
}   // namespace f4m_1401a3730

// @f4 0x1401a3740
namespace f4m_1401a3740 {
extern "C" void* FUN_1401a3650();

extern "C" void* FUN_1401a3740()
{
    void* ptr = FUN_1401a3650();

    if (ptr != nullptr)
    {
        return *(void**)ptr;
    }

    return nullptr;
}
}   // namespace f4m_1401a3740

// @f4 0x1401a3770
namespace f4m_1401a3770 {
extern "C" {
    void* FUN_1401a3650(void* param1, void* param2, uint32_t param3);
    void FUN_1401a61f0(void* param1, uint32_t param2);
}

void FUN_1401a3770(void* param1, void* param2, uint32_t param3) {
    uint32_t arg_ebx = param3;
    void* arg_rax = FUN_1401a3650(param1, param2, arg_ebx);

    if (arg_rax != nullptr) {
        FUN_1401a61f0(arg_rax, arg_ebx);
    }
}
}   // namespace f4m_1401a3770

// @f4 0x1401a37a0
namespace f4m_1401a37a0 {
extern "C" {
    void* FUN_1401a3650(void* param1, void* param2, uint32_t param3);
    void FUN_1401a6510(void* param1, uint32_t param2);
}

void FUN_1401a37a0(void* param1, void* param2, uint32_t param3) {
    uint32_t arg_ebx = param3;
    void* arg_rax = FUN_1401a3650(param1, param2, arg_ebx);

    if (arg_rax != nullptr) {
        FUN_1401a6510(arg_rax, arg_ebx);
    }
}
}   // namespace f4m_1401a37a0

// @f4 0x1401a37d0
namespace f4m_1401a37d0 {
void* FUN_1401a3650(void);
void FUN_1401a61d0(void*);

void FUN_1401a37d0(void)
{
    void* result = FUN_1401a3650();
    if (result != 0)
    {
        FUN_1401a61d0(result);
    }
}
}   // namespace f4m_1401a37d0

// @f4 0x1401a3800
namespace f4m_1401a3800 {
extern "C" void* FUN_1401a3650(void* self);
extern "C" bool FUN_1401a6dc0(void* self, uint32_t arg1, uint32_t arg2);

extern "C" bool FUN_1401a3800(void* self, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
    void* result = FUN_1401a3650(self);
    if (result != nullptr) {
        if (FUN_1401a6dc0(result, arg3, arg4)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401a3800

// @f4 0x1401a3850
namespace f4m_1401a3850 {
uint64_t FUN_1401a3650();

uint64_t FUN_1401a3850()
{
    const uint64_t callResult1 = FUN_1401a3650();
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
        return value3;
    }
    return callResult1;
}
}   // namespace f4m_1401a3850

// @f4 0x1401a3880
namespace f4m_1401a3880 {
extern "C" void* FUN_1401a3650(void* self);
extern "C" bool FUN_1401a6390(void* self, uint32_t value);

extern "C" bool FUN_1401a3880(void* self, uint32_t a2, uint32_t a3)
{
    void* result = FUN_1401a3650(self);
    if (result != nullptr && FUN_1401a6390(result, a3)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1401a3880

// @f4 0x1401a38c0
namespace f4m_1401a38c0 {
void* FUN_1401a3650(void);
void FUN_1401a75c0(void*);

void FUN_1401a38c0(void)
{
    void* result = FUN_1401a3650();
    if (result != 0)
    {
        FUN_1401a75c0(result);
    }
}
}   // namespace f4m_1401a38c0

// @f4 0x1401a38f0
namespace f4m_1401a38f0 {
struct Inventory;
struct InventoryEntry;
struct InventoryHandle;
struct InventoryItem;

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t type;

    InventoryItem* AsItem()
    {
        return type == 0x41 ? reinterpret_cast<InventoryItem*>(this) : 0;
    }
};

InventoryEntry* FUN_1401a3650(Inventory* inventory, const InventoryHandle& handle);
InventoryItem* FUN_14047ed20(Form* form);
int32_t FUN_1401a7600(InventoryEntry* entry, InventoryItem* item, uint32_t stackIndex,
                     uint32_t quantity, bool includeBase);

int32_t FUN_1401a38f0(Inventory* inventory, const InventoryHandle& handle, uint32_t stackIndex,
                     Form* form, uint32_t quantity, bool includeBase)
{
    int32_t result = 0;
    if (form)
    {
        InventoryEntry* entry = FUN_1401a3650(inventory, handle);
        if (entry)
        {
            InventoryItem* item = form->AsItem() ? reinterpret_cast<InventoryItem*>(form) : FUN_14047ed20(form);
            result = FUN_1401a7600(entry, item, stackIndex, quantity, includeBase);
        }
    }
    return result;
}
}   // namespace f4m_1401a38f0

// @f4 0x1401a3990
namespace f4m_1401a3990 {
unsigned __int64 FUN_1401a3650();
unsigned char FUN_1401a7190(unsigned __int64, unsigned int);

unsigned char FUN_1401a3990(void*, void*, unsigned int auiArg2)
{
	unsigned __int64 r0 = FUN_1401a3650();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	return FUN_1401a7190(v0, (unsigned int)auiArg2);

	}
	return 0xfe;
}
}   // namespace f4m_1401a3990

// @f4 0x1401a39c0
namespace f4m_1401a39c0 {
extern "C" void* FUN_1401a3650(void* self);
extern "C" uint8_t FUN_1401a7190(void* self, uint32_t index);

extern "C" bool FUN_1401a39c0(void* self, uint32_t a2, uint32_t a3)
{
    void* p = FUN_1401a3650(self);
    if (p != nullptr) {
        if (FUN_1401a7190(p, a3) != 0xFE) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1401a39c0

// @f4 0x1401a3a00
namespace f4m_1401a3a00 {
// src: reasoned name unknown; kept as the placeholder.
// Looks an entry up, resolves its first field and, when both exist, lets FUN_1401a4990 fill in an index
// (-1 when nothing is found).

struct Entry1401a3a00
{
    void* key;
};

Entry1401a3a00* FUN_1401a3650(void* id, void* context);
void* FUN_1401414d0(void* key);

// The references FUN_1401a4990 works with.
struct Query1401a3a00
{
    void** target;
    int32_t* index;
    uint32_t* count;
};

void FUN_1401a4990(Entry1401a3a00* entry, Query1401a3a00* query);

int32_t FUN_1401a3a00(void* id, void* context)
{
    int32_t index = -1;
    Entry1401a3a00* entry = FUN_1401a3650(id, context);
    if (entry)
    {
        uint32_t count = 0;
        void* target = FUN_1401414d0(entry->key);
        if (target)
        {
            Query1401a3a00 query = { &target, &index, &count };
            FUN_1401a4990(entry, &query);
        }
    }
    return index;
}
}   // namespace f4m_1401a3a00

// @f4 0x1401a3a70
namespace f4m_1401a3a70 {
// src: RTTI (BGSInventoryItem::CheckStackIDFunctor, SetPlayerHasTakenStackFunctor) and a reasoned name: finds the
// inventory item for the object and marks its stack with the given id as taken by the player.

// src: RTTI (ObjectRefHandle; copied, so passed by address)
struct ObjectRefHandle
{
    ObjectRefHandle(const ObjectRefHandle& rhs) : handle(rhs.handle) {}
    uint32_t handle;
};

extern const ObjectRefHandle DAT_1438cce04;   // the empty handle

class BGSInventoryItem
{
public:
    // src: RTTI (BGSInventoryItem::StackDataCompareFunctor)
    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(const void* stack) const = 0;
    };

    // src: RTTI (BGSInventoryItem::StackDataWriteFunctor)
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(false), transferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(void* object, void* stack) const = 0;

        bool shouldSplitStacks;              // 08
        bool transferEquippedToSplitStack;   // 09
    };

    // src: RTTI (BGSInventoryItem::CheckStackIDFunctor)
    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(uint32_t id) : stackID(id) {}
        virtual bool CompareData(const void* stack) const;

        uint32_t stackID;   // 08
    };

    bool FUN_1401a84b0(StackDataCompareFunctor& compare, StackDataWriteFunctor& write, bool manualMerge,
                       ObjectRefHandle mergeTarget);
};

// src: RTTI (SetPlayerHasTakenStackFunctor)
class SetPlayerHasTakenStackFunctor : public BGSInventoryItem::StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(void* object, void* stack) const;
};

class TESBoundObject;

struct BGSInventoryList
{
    BGSInventoryItem* FUN_1401a3650(TESBoundObject* object);
    void SetPlayerHasTakenStack(TESBoundObject* object, uint32_t stackID);
};

void BGSInventoryList::SetPlayerHasTakenStack(TESBoundObject* object, uint32_t stackID)
{
    BGSInventoryItem* item = FUN_1401a3650(object);
    if (item) {
        SetPlayerHasTakenStackFunctor write;
        BGSInventoryItem::CheckStackIDFunctor compare(stackID);
        item->FUN_1401a84b0(compare, write, false, DAT_1438cce04);
    }
}
}   // namespace f4m_1401a3a70

// @f4 0x1401a3ae0
namespace f4m_1401a3ae0 {
// addr: 0x1401a3ae0
// src: public symbol name 0x1401a3ae0
extern "C" const void* FUN_1401a3650(const void*, const unsigned int*);
extern "C" bool FUN_140098530(void*, unsigned int);
unsigned int FUN_1401a3ae0(const void* self, const unsigned int* id, unsigned int* out) {
    int found = -1;
    const void* item = FUN_1401a3650(self, id);
    if (item) {
        void* node = *(void**)((const char*)item + 8);
        int count = 0;
        int state;
        do {
            if (!node) break;
            if (!FUN_140098530(*(void**)((char*)node + 0x18), 0x20)) {
                *out = *(unsigned int*)((char*)node + 0x20);
                found = count;
                state = 0;
            } else {
                ++count;
                state = 1;
            }
            node = *(void**)((char*)node + 0x10);
        } while (state == 1);
    }
    return (unsigned int)found;
}
}   // namespace f4m_1401a3ae0

// @f4 0x1401a3b70
namespace f4m_1401a3b70 {
struct RefObject_1401a3b70
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

// A temporary holding a counted reference; releases it on destruction.
struct Handle_1401a3b70
{
    ~Handle_1401a3b70() throw()
    {
        RefObject_1401a3b70* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }

    void* pad00;
    RefObject_1401a3b70* object;    // 0x08
};

struct Entry_1401a3b70
{
    void* pad00[3];
    void* field18;                  // 0x18
    uint32_t value;                 // 0x20
    union
    {
        struct
        {
            uint16_t low : 3;
        } word;
        struct
        {
            uint8_t pad : 3;
            uint8_t flagA : 1;
            uint8_t flagB : 1;
        } byte;
    };                              // 0x24
};

struct Owner_1401a3b70
{
    void* source;                   // 0x00
};

struct Result_1401a3b70
{
    char pad00[0x10];
    uint32_t value;                 // 0x10
    uint32_t low;                   // 0x14
    uint8_t flagA;                  // 0x18
    uint8_t flagB;                  // 0x19
};

Owner_1401a3b70* FUN_1401a3650(void* a, void* b) throw();
Entry_1401a3b70* FUN_1401a7c70(Owner_1401a3b70* owner, uint32_t id) throw();
void* FUN_14008a430(void* field) throw();
Handle_1401a3b70 FUN_1402f7b50(void* source, void* extra) throw();
void FUN_1402f7c20(Result_1401a3b70* out, const Handle_1401a3b70& handle) throw();

void FUN_1401a3b70(void* a, void* b, uint32_t id, Result_1401a3b70* out)
{
    Owner_1401a3b70* owner = FUN_1401a3650(a, b);
    if (owner)
    {
        Entry_1401a3b70* entry = FUN_1401a7c70(owner, id);
        void* extra = entry ? FUN_14008a430(entry->field18) : 0;
        FUN_1402f7c20(out, FUN_1402f7b50(owner->source, extra));
        if (entry)
        {
            out->value = entry->value;
            out->low = entry->word.low;
            out->flagA = entry->byte.flagA;
            out->flagB = entry->byte.flagB;
        }
    }
}
}   // namespace f4m_1401a3b70

// @f4 0x1401a3c30
namespace f4m_1401a3c30 {
extern void *FUN_1401a3650(void *owner, const void *key);
extern void FUN_1401a6fd0(void *item, bool enabled, void *context, void *extra,
                          uint32_t value, bool reserved, bool alternate);
// src: reasoned — resolves an item and forwards the requested state and
// context.
void UpdateResolvedItemState(void *owner, const void *key, uint32_t value,
                             void *context, bool enabled, void *extra,
                             bool alternate) {
  void *item = FUN_1401a3650(owner, key);
  if (item)
    FUN_1401a6fd0(item, enabled, context, extra, value, false, alternate);
}
}   // namespace f4m_1401a3c30

// @f4 0x1401a3c90
namespace f4m_1401a3c90 {
struct StackObj40
{
    void* m0; // +0x0
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int DAT_1438cce04;
extern unsigned char DAT_142c5c940[];
extern unsigned char DAT_142c5c988[];
void* FUN_1401a3650(void*, void*, int, void*);
void FUN_1401a84b0(void*, void*, void*, int, void*);

void FUN_1401a3c90(void* apThis, void* arHandleID, int aeExtraType, void* apExtra)
{
    StackObj30 tmp;
    StackObj40 tmp2;
    int tmp3;
    tmp.m8 = apExtra;
    tmp2.m8 = 0x1; tmp2.m8_hi = 0x0;
    tmp.m0 = DAT_142c5c940;
    tmp2.m10 = aeExtraType;
    tmp2.m0 = DAT_142c5c988;
    void* result = FUN_1401a3650(apThis, arHandleID, aeExtraType, apExtra);
    if (result != 0)
    {
        tmp3 = DAT_1438cce04;
        FUN_1401a84b0(result, &tmp, &tmp2, 0, &tmp3);
    }
}
}   // namespace f4m_1401a3c90

// @f4 0x1401a3d10
namespace f4m_1401a3d10 {
struct InventoryList;
struct InventoryItem;
struct InventoryListeners;
struct FormID
{
    uint32_t value;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct CheckStackID
{
    const void* vtable;
    uint32_t stackID;
};

struct RemoveExtra
{
    struct WritePolicy
    {
        const void* vtable;
        bool splitStacks;
        bool transferEquipped;
    } policy;

    uint32_t extraType;
};

extern const void* const DAT_142c5c928[];
extern const void* const DAT_142c5c988[];
extern uint32_t DAT_1438cce04;

InventoryItem* FUN_1401a3650(InventoryList* inventory, const FormID& itemID);
void FUN_1401a84b0(InventoryItem* item, const CheckStackID& check, RemoveExtra& remove,
                   bool splitStack, const ReferenceHandle& owner);
void FUN_1401a4fd0(InventoryListeners* listeners, InventoryItem* const& item);

void FUN_1401a3d10(InventoryList* inventory, const FormID& itemID, uint32_t extraType, uint32_t stackID)
{
    const CheckStackID check = {DAT_142c5c928, stackID};
    RemoveExtra remove = {{DAT_142c5c988, true, false}, extraType};
    InventoryItem* item = FUN_1401a3650(inventory, itemID);
    if (item)
    {
        const ReferenceHandle owner = {DAT_1438cce04};
        FUN_1401a84b0(item, check, remove, false, owner);
    }

    const uint32_t uniqueIDExtra = 0x49;
    if (extraType == uniqueIDExtra)
    {
        const size_t listenersOffset = 0x60;
        unsigned char* storage = reinterpret_cast<unsigned char*>(inventory);
        FUN_1401a4fd0(reinterpret_cast<InventoryListeners*>(storage + listenersOffset),
                       FUN_1401a3650(inventory, itemID));
    }
}
}   // namespace f4m_1401a3d10

// @f4 0x1401a3dd0
namespace f4m_1401a3dd0 {
struct InventoryList;
struct InventoryItem;
struct FormID
{
    uint32_t value;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct CheckStackID
{
    const void* vtable;
    uint32_t stackID;
};

struct ModifyStackCount
{
    struct WritePolicy
    {
        const void* vtable;
        bool splitStacks;
        bool transferEquipped;
    } policy;
    int32_t countDelta;
};

extern const void* const DAT_142c5c928[];
extern const void* const DAT_142c5c968[];
extern uint32_t DAT_1438cce04;

InventoryItem* FUN_1401a3650(InventoryList* inventory, const FormID& itemID);
void FUN_1401a84b0(InventoryItem* item, const CheckStackID& check, ModifyStackCount& modify,
                   bool splitStack, const ReferenceHandle& owner);

void FUN_1401a3dd0(InventoryList* inventory, const FormID& itemID, int32_t countDelta, uint32_t stackID)
{
    const CheckStackID check = {DAT_142c5c928, stackID};
    ModifyStackCount modify = {{DAT_142c5c968, false, false}, countDelta};
    InventoryItem* item = FUN_1401a3650(inventory, itemID);
    if (item)
    {
        const ReferenceHandle owner = {DAT_1438cce04};
        FUN_1401a84b0(item, check, modify, false, owner);
    }
}
}   // namespace f4m_1401a3dd0

// @f4 0x1401a3e50
namespace f4m_1401a3e50 {
extern "C" void* FUN_1401a3650(void* self);
extern "C" void FUN_1401a7210(void* self, uint32_t a, uint8_t b);
extern "C" void FUN_1401a4fd0(void* self, void** item);

struct Cls_1401a3e50 {
    uint8_t unk00[0x60];
    uint8_t unk60[0x10];
};

extern "C" void FUN_1401a3e50(Cls_1401a3e50* self, uint32_t a, uint32_t b, uint8_t c)
{
    void* rbx = FUN_1401a3650(self);
    if (rbx != nullptr) {
        FUN_1401a7210(rbx, b, c);
        void* tmp = rbx;
        FUN_1401a4fd0(&self->unk60, &tmp);
    }
}
}   // namespace f4m_1401a3e50

// @f4 0x1401a3ec0
namespace f4m_1401a3ec0 {
struct Obj { uint8_t unknown0[0x60]; void* f60; };
void* FUN_1401a3650(Obj* a);
void FUN_1401a7370(void* p, int c);
void FUN_1401a4fd0(void* slot, void** value);

// Resolves a child, configures it, and links it into the object's slot.
void FUN_1401a3ec0(Obj* a, void* b, int c)
{
    void* p = FUN_1401a3650(a);
    if (p) {
        FUN_1401a7370(p, c);
        void* slot = p;
        FUN_1401a4fd0(&a->f60, &slot);
    }
}
}   // namespace f4m_1401a3ec0

// @f4 0x1401a3f20
namespace f4m_1401a3f20 {
struct Inventory;
struct InventoryEntry;
struct InventoryHandle;

InventoryEntry* FUN_1401a3650(Inventory* inventory, const InventoryHandle& handle);
uint32_t FUN_1401a7c40(const InventoryEntry* entry);
void FUN_1401a7ca0(InventoryEntry* entry);

bool FUN_1401a3f20(Inventory* inventory, const InventoryHandle& handle)
{
    InventoryEntry* entry = FUN_1401a3650(inventory, handle);
    if (entry)
    {
        const uint32_t previousCount = FUN_1401a7c40(entry);
        FUN_1401a7ca0(entry);
        return FUN_1401a7c40(entry) != previousCount;
    }
    return false;
}
}   // namespace f4m_1401a3f20

// @f4 0x1401a3f70
namespace f4m_1401a3f70 {
// addr: 0x1401a3f70
// src: public symbol PC_PDB_2019 0x1401a3f70

// BGSInventoryInterface::RemoveAllAgents

extern "C" __declspec(dllimport) void EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(void* section);

extern unsigned char DAT_1458d4958[];



class BSPointerHandle_1401a3f70
{
public:
    BSPointerHandle_1401a3f70() : handle(0) {}
    BSPointerHandle_1401a3f70(const BSPointerHandle_1401a3f70& other) : handle(other.handle) {}
    unsigned int handle;
};

// An entry in the agent array. src: PC_PDB_2019 0x1401a3f70
struct Agent_1401a3f70
{
    unsigned int unk0;     // 0x00
    unsigned int handle;   // 0x04
    unsigned int unk8;     // 0x08
};

// BSTArray<Agent_1401a3f70, BSTArrayHeapAllocator>. src: PC_PDB_2019 0x1401a3f70
struct AgentArrayType_1401a3f70 : BSTArrayHeapAllocator, BSTArrayBase
{
    void RemoveAt(unsigned int index) { unsigned int iSize = size; if (iSize == 1) { if (data != nullptr) size = 0; } else { MoveItems(data, index, index + 1, iSize - index - 1, 12); --size; } }
};

// src: PC_PDB_2019 0x1401a3f70
class BGSInventoryInterface_1401a3f70
{
public:
    void FUN_1401a3f70(BSPointerHandle_1401a3f70 ahListOwner);
    char pad[0xb8];
    AgentArrayType_1401a3f70 AgentArray;  // 0xb8

};

void BGSInventoryInterface_1401a3f70::FUN_1401a3f70(BSPointerHandle_1401a3f70 ahListOwner)
{
    EnterCriticalSection(DAT_1458d4958);

    for (int index = static_cast<int>(this->AgentArray.size) - 1; index >= 0; --index)
    {
        if (static_cast<Agent_1401a3f70*>(this->AgentArray.data)[index].handle == ahListOwner.handle)
            this->AgentArray.RemoveAt(index);
    }

    LeaveCriticalSection(DAT_1458d4958);
}
}   // namespace f4m_1401a3f70
