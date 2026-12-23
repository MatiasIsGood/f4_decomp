// src/f4staging/f4blk_1407d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1407db0e0
namespace f4m_1407db0e0 {
// addr: 0x1407db0e0
// src: reasoned, PC_PDB_2019 0x1407db0e0 RefInWater::UpdateCurrents

struct BSHandleRefObject_1407db0e0
{
    virtual void V00() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct TESObjectREFR_1407db0e0
{
    char pad00[0x20];
    BSHandleRefObject_1407db0e0 handleRefObject;

    void DecRefCount() throw()
    {
        BSHandleRefObject_1407db0e0* o = &handleRefObject;
        if ((_InterlockedDecrement(&o->m_uiRefCount) & 0x3ff) == 0)
            o->DeleteThis();
    }
};

struct hknpBodyId_1407db0e0
{
    uint32_t value;
};

struct ActionArray_1407db0e0
{
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiEffectiveSize;
    uint32_t uiCount;
};

struct BSTSmallArray_1407db0e0
{
    uint32_t uiAllocSize;
    union
    {
        hknpBodyId_1407db0e0* pData;
        hknpBodyId_1407db0e0 Local[1];
    };
    uint32_t uiSize;

    hknpBodyId_1407db0e0* GetData() throw()
    {
        return (uiAllocSize & 0x80000000) ? Local : pData;
    }
};

struct RefInWater_1407db0e0
{
    void FUN_1407db0e0(float afDeltaTime, const ActionArray_1407db0e0* apCurrents);

    BSTSmallArray_1407db0e0 BodyIdA;
    uint32_t hRef;
    hknpBodyId_1407db0e0 CameraBodyId;
};

bool FUN_14000ac90(const uint32_t* handle, TESObjectREFR_1407db0e0** out) throw();
void FUN_1407d9070(float afDeltaTime, TESObjectREFR_1407db0e0* apRef, hknpBodyId_1407db0e0 aBodyId, const ActionArray_1407db0e0& apCurrents) throw();

struct RefHolder_1407db0e0
{
    TESObjectREFR_1407db0e0* m_pObject;
    RefHolder_1407db0e0(TESObjectREFR_1407db0e0* p) throw() : m_pObject(p) {}
    ~RefHolder_1407db0e0() throw() { m_pObject->DecRefCount(); }
};

void RefInWater_1407db0e0::FUN_1407db0e0(float afDeltaTime, const ActionArray_1407db0e0* apCurrents)
{
    if (apCurrents)
    {
        TESObjectREFR_1407db0e0* spref = 0;
        FUN_14000ac90(&hRef, &spref);
        if (spref)
        {
            RefHolder_1407db0e0 ref(spref);
            for (uint32_t i = 0; i < BodyIdA.uiSize; ++i)
                FUN_1407d9070(afDeltaTime, ref.m_pObject, BodyIdA.GetData()[i], *apCurrents);
        }
    }
}
}   // namespace f4m_1407db0e0

// @f4 0x1407db1a0
namespace f4m_1407db1a0 {
// The first sub-object reset.  src: traced callee
extern "C" void FUN_1414b2700(void* sub);

// The second sub-object reset.  src: traced callee
extern "C" void FUN_1414b2500(void* sub);

// The third sub-object reset.  src: traced callee
extern "C" void FUN_1414b2640(void* sub);

// The fourth sub-object reset.  src: traced callee
extern "C" void FUN_1414b28c0(void* sub);

// The sub-object reset four times in turn.  src: reasoned name
struct Sub
{
    uint8_t m_pad000[0x30];
};

// The owner.  src: reasoned name
struct Self
{
    uint8_t m_pad000[0x5d0];
    void* m_pField5d0;   // +0x5d0
    uint8_t m_pad5d8[0xb8];
    Sub m_sub690;        // +0x690
};

// A handle to the sub-object; the struct wrapper pins the register colouring.
// src: reasoned name
struct SubHandle
{
    Sub* m_pSub;
};

// Resets the four sub-systems and returns the saved field.  src: reasoned name
void* FUN_1407db1a0(Self* self)
{
    SubHandle handle;
    handle.m_pSub = &self->m_sub690;

    FUN_1414b2700(handle.m_pSub);
    FUN_1414b2500(handle.m_pSub);
    FUN_1414b2640(handle.m_pSub);

    void* r = self->m_pField5d0;

    FUN_1414b28c0(handle.m_pSub);
    return r;
}
}   // namespace f4m_1407db1a0

// @f4 0x1407db210
namespace f4m_1407db210 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void FUN_1407db210(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace f4m_1407db210

// @f4 0x1407db220
namespace f4m_1407db220 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void FUN_1407db220(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace f4m_1407db220

// @f4 0x1407db230
namespace f4m_1407db230 {
struct Obj {
    char m_pad_0[0x10];
    unsigned __int64 m_q;
    void (*m_fn)(unsigned __int64);
    int m_off;
};

void FUN_1407db230(Obj* self) { self->m_fn(self->m_off + self->m_q); }
}   // namespace f4m_1407db230

// @f4 0x1407db240
namespace f4m_1407db240 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1407db240(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1407db240

// @f4 0x1407db270
namespace f4m_1407db270 {
struct FUN_1407db270_Entry
{
    uint8_t data[0x40];
};

// Reasoned: the entry at a 16-bit index (entries at 0x28).
struct FUN_1407db270_Table
{
    FUN_1407db270_Entry* FUN_1407db270(uint16_t index);

    uint8_t              unk00[0x28];
    FUN_1407db270_Entry* entries; // 0x28
};

FUN_1407db270_Entry* FUN_1407db270_Table::FUN_1407db270(uint16_t index)
{
    return &entries[index];
}
}   // namespace f4m_1407db270

// @f4 0x1407db280
namespace f4m_1407db280 {
extern "C" void FUN_1414b2500(void* self);
extern "C" void FUN_1414b2640(void* self);

extern "C" void* FUN_1407db280(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1414b2500(p + 0x690);
    FUN_1414b2640(p + 0x690);
    return p + 0x5B0;
}
}   // namespace f4m_1407db280

// @f4 0x1407db2c0
namespace f4m_1407db2c0 {
struct Lock_1407db2c0
{
    void FUN_1414b2500() throw();     // Lock
    void FUN_1414b2640() throw();     // Unlock
};

struct AutoLock_1407db2c0
{
    explicit AutoLock_1407db2c0(Lock_1407db2c0* l) throw() : lock(l) { lock->FUN_1414b2500(); }
    ~AutoLock_1407db2c0() throw() { lock->FUN_1414b2640(); }

    Lock_1407db2c0* lock;
};

struct Owner_1407db2c0
{
    char pad00[0x5d0];
    void* value;                      // 0x5d0
    char pad5d8[0x690 - 0x5d8];
    Lock_1407db2c0 lock;              // 0x690

    void* FUN_1407db2c0();
};

void* Owner_1407db2c0::FUN_1407db2c0()
{
    AutoLock_1407db2c0 guard(&lock);
    return value;
}
}   // namespace f4m_1407db2c0

// @f4 0x1407db330
namespace f4m_1407db330 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1407db330(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407db330

// @f4 0x1407db370
namespace f4m_1407db370 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1407db370(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407db370

// @f4 0x1407db3b0
namespace f4m_1407db3b0 {
struct FUN_1403df2a0_Arg2 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct FUN_1403df2a0_Self {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

extern "C" int FUN_1407db3b0(FUN_1403df2a0_Self* self, FUN_1403df2a0_Arg2* arg, uint32_t type)
{
    uint8_t typeMatch = (type == 0x10);
    uint64_t value = arg->unk00;
    uint8_t match;
    if (value == self->unk18 && (value == 0 || arg->unk08 == self->unk20)) {
        match = 1;
    } else {
        match = 0;
    }
    if (typeMatch && match) {
        return 1;
    }
    return 0;
}
}   // namespace f4m_1407db3b0

// @f4 0x1407db3f0
namespace f4m_1407db3f0 {
// A four-component float vector stored as one SSE register.
struct Vec4f
{
    __m128 m;
    void FUN_1407db3f0(const Vec4f* factor);
};

// Component-wise multiply of this vector by another, in place.
void Vec4f::FUN_1407db3f0(const Vec4f* factor)
{
    m = _mm_mul_ps(factor->m, m);
}
}   // namespace f4m_1407db3f0

// @f4 0x1407db400
namespace f4m_1407db400 {
// src: Havok hkVector4
struct hkVector4_1407db400
{
    void FUN_1407db400(const hkVector4_1407db400& a, const hkVector4_1407db400& b); // setSub
    __m128 quad;
};

void hkVector4_1407db400::FUN_1407db400(const hkVector4_1407db400& a, const hkVector4_1407db400& b)
{
    quad = _mm_sub_ps(a.quad, b.quad);
}
}   // namespace f4m_1407db400

// @f4 0x1407db410
namespace f4m_1407db410 {
// FUN_1407db410: recombine the four-float vector at [rcx], taking the high
// pair of the unpack of [rcx] with [rdx] and the low pair of [rcx] itself.
// src: reasoned name (SSE shuffle/unpack sequence on a four-float vector)
void FUN_1407db410(float* dst, const float* src)
{
    __m128 a = _mm_load_ps(dst);
    __m128 hi = _mm_unpackhi_ps(a, _mm_load_ps(src));
    __m128 result = _mm_shuffle_ps(a, hi, 0xC4);
    _mm_store_ps(dst, result);
}
}   // namespace f4m_1407db410

// @f4 0x1407db430
namespace f4m_1407db430 {
// Holds the pointer this accessor returns.
struct Holder_1407db430
{
    void* value; // 00
};

// Returns the held pointer.
void* FUN_1407db430(Holder_1407db430* self)
{
    return self->value;
}
}   // namespace f4m_1407db430

// @f4 0x1407db440
namespace f4m_1407db440 {
// Holds the word this accessor returns.
struct Holder_1407db440
{
    uint16_t value; // 00
};

// Returns the held word.
uint16_t FUN_1407db440(Holder_1407db440* self)
{
    return self->value;
}
}   // namespace f4m_1407db440

// @f4 0x1407db450
namespace f4m_1407db450 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1407db450(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1407db450

// @f4 0x1407db470
namespace f4m_1407db470 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1407db470(void **item);
};

bool HolderStub::FUN_1407db470(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1407db470

// @f4 0x1407db4b0
namespace f4m_1407db4b0 {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 FUN_1407db4b0(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace f4m_1407db4b0

// @f4 0x1407db4d0
namespace f4m_1407db4d0 {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 FUN_1407db4d0(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace f4m_1407db4d0

// @f4 0x1407db500
namespace f4m_1407db500 {
// Reasoned: the absolute value of four floats (clears the sign bits).
__m128i FUN_1407db500(const __m128i& value)
{
    return _mm_srli_epi32(_mm_slli_epi32(value, 1), 1);
}
}   // namespace f4m_1407db500

// @f4 0x1407db520
namespace f4m_1407db520 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1407db520(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407db520

// @f4 0x1407db530
namespace f4m_1407db530 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1407db530(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407db530

// @f4 0x1407db580
namespace f4m_1407db580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1407db580(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407db580

// @f4 0x1407db5d0
namespace f4m_1407db5d0 {
extern uint32_t DAT_145c08e70;
void FUN_141baac60(void*) throw();
void FUN_141b10fd0(void*) throw();
void FUN_141b10d00(void*) throw();

class NiRefObject {
public:
    NiRefObject() throw() : m_uiRefCount(0) {
        _InterlockedIncrement((long*)&DAT_145c08e70);
    }
    virtual ~NiRefObject() throw() {}
    virtual void DeleteThis() throw() {}

    uint32_t m_uiRefCount;
};

struct Member10 {
    Member10() throw() {
        FUN_141baac60(this);
    }
    uint64_t a;
    uint64_t b;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : ptr(0) {}
    NiPointer& operator=(T* p) throw() {
        T* old = ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement((long*)&p->m_uiRefCount);
            }
            ptr = p;
            if (old) {
                long fc_t1 = _InterlockedDecrement ( ( long * ) & old -> m_uiRefCount ) ;
                if ( fc_t1 == 0 ) {
                    old->DeleteThis();
                }
            }
        }
        return *this;
    }
    T* ptr;
};

class ObjArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ObjArray() throw() {
        FUN_141b10fd0(this);
        FUN_141b10d00((uint8_t*)this + 0x10);
    }
};

class TESWaterObject : public NiRefObject {
public:
    TESWaterObject(NiRefObject* param) throw();

    Member10 m10;
    NiPointer<NiRefObject> m20;
    NiPointer<NiRefObject> m28;
    uint64_t m30;
    NiPointer<NiRefObject> m38;
    NiPointer<NiRefObject> m40;
    NiPointer<NiRefObject> m48;
    ObjArray m50;
    uint8_t m68;
};

TESWaterObject::TESWaterObject(NiRefObject* param) throw()
{
    m20 = param;
    m68 = 0;
    m30 = 0;
}
}   // namespace f4m_1407db5d0

// @f4 0x1407db690
namespace f4m_1407db690 {
// addr: 0x1407db690
// src: PC_PDB_2019 0x1407db690 (TESWaterObject::~TESWaterObject)
// src: reasoned from the member layout and the destructor order

// TESWaterObject vftable
extern void* DAT_142d02a88[];
// NiRefObject vftable
extern void* DAT_142c4cc38[];
// NiRefObject::ms_uiObjects
extern long DAT_145c08e70;

struct NiRefObject1407db690
{
    virtual ~NiRefObject1407db690();
    virtual void DeleteThis();

    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long m_uiRefCount;
};

struct NiPointer1407db690
{
    void Release()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiRefObject1407db690* m_pObject;
};

struct ShaderMaterial1407db690
{
    void* vtable;
    int iType;
};

struct BSWaterShaderMaterial1407db690;

struct TESWaterForm1407db690
{
    // TESWaterForm::SetWaterMaterial
    void FUN_14048b080(BSWaterShaderMaterial1407db690* apMaterial);

    uint8_t unk000[0x1f8];
    ShaderMaterial1407db690* pMaterial;
};

struct BSTArray1407db690
{
    // BSTArray<NiPointer<BSMultiBoundAABB>>::~BSTArray
    void FUN_1407d2360();

    void* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct TESWaterObject1407db690
{
    void FUN_1407db690();

    void* vtable;
    long m_uiRefCount;
    float kWaterPlane[4];
    NiPointer1407db690 spWaterObject;
    NiPointer1407db690 spWaterRipples;
    TESWaterForm1407db690* pWaterType;
    NiPointer1407db690 spWaterReflections;
    NiPointer1407db690 spWaterNormals;
    NiPointer1407db690 spWaterDisplacement;
    BSTArray1407db690 kMultiBounds;
};

// Destructor: drops the water material, then releases the members in reverse order.
void TESWaterObject1407db690::FUN_1407db690()
{
    vtable = DAT_142d02a88;
    if (pWaterType && pWaterType->pMaterial && pWaterType->pMaterial->iType == 2)
        pWaterType->FUN_14048b080(0);

    kMultiBounds.FUN_1407d2360();

    spWaterDisplacement.Release();
    spWaterNormals.Release();
    spWaterReflections.Release();
    spWaterRipples.Release();
    spWaterObject.Release();

    vtable = DAT_142c4cc38;
    _InterlockedDecrement(&DAT_145c08e70);
}
}   // namespace f4m_1407db690

// @f4 0x1407db760
namespace f4m_1407db760 {
uint64_t FUN_1407dc2e0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_1407db760(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value101;
    const uint64_t value221 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value221 == 0)) {
        FUN_1407dc2e0(value221, arg2, arg3, arg4);
    }
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value361 == 0)) {
        const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(value361 + 0x20) = value451;
    }
}
}   // namespace f4m_1407db760

// @f4 0x1407db9b0
namespace f4m_1407db9b0 {
// src: PC_PDB_2019 0x1407db9b0 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c4cc38[];
extern uint8_t DAT_142d02aa0[];
extern uint8_t DAT_145c08e70[];

uint64_t FUN_1407db9b0(uint8_t* a0)
{
    uint64_t t0;
    int32_t r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    int32_t r5;
    *(uint64_t*)(a0) = (uint64_t)DAT_142d02aa0;
    if ((*(uint64_t*)(a0 + 0x38) != (uint64_t)0)) {
        ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0 + 0x38)) + 0xc0))(*(uint64_t*)(a0 + 0x38), 1);
        *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    }
    t0 = *(uint64_t*)(a0 + 0x40);
    if ((t0 != (uint64_t)0)) {
        r1 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t0 + 0x8));
        if ((r1 == 0)) {
            ((void (*)(uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0)))(t0, 1);
        }
    }
    t2 = *(uint64_t*)(a0 + 0x30);
    if ((t2 != (uint64_t)0)) {
        r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
        if ((r3 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))(t2);
        }
    }
    t4 = *(uint64_t*)(a0 + 0x28);
    if ((t4 != (uint64_t)0)) {
        r5 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t4 + 0x8));
        if ((r5 == 0)) {
            ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t4) + 0x8))(t4);
        }
    }
    *(uint64_t*)(a0) = (uint64_t)DAT_142c4cc38;
    _InterlockedDecrement((long*)DAT_145c08e70);
    return (uint64_t)DAT_142c4cc38;
}
}   // namespace f4m_1407db9b0
