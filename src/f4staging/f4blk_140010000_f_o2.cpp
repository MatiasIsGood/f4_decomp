// src/f4staging/f4blk_140010000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x14001f070
namespace f4m_14001f070 {
// src: RTTI ??_7?$SettingT@VGameSettingCollection@@@@6B@
extern char DAT_142c4a930[];
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* DAT_145edb528;
extern "C" void FUN_140024120();
struct S { char pad[0x10]; };

S* FUN_14001f070(S* self, void* arg, float val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(float*)((char*)self + 8) = val;
    void* vt = DAT_142c4a930;
    *(void**)self = vt;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    Global* g = DAT_145edb528;
    g->vtable->fn(g, self);
    DAT_146a8c9c0 = saved;
    return self;
}
}   // namespace f4m_14001f070

// @f4 0x14001f0f0
namespace f4m_14001f0f0 {
// src: RTTI ??_7?$SettingT@VINISettingCollection@@@@6B@
extern char DAT_142c4a930[];
extern __declspec(thread) uint32_t DAT_146a8c9c0;
struct VT { void* pad; void (*fn)(void*, void*); };
struct Global { VT* vtable; };
extern Global* DAT_145edb528;
extern "C" void FUN_140024120();
struct S { char pad[0x10]; };

S* FUN_14001f0f0(S* self, void* arg, uint8_t val)
{
    *(void**)((char*)self + 0x10) = arg;
    *(uint32_t*)((char*)self + 8) = 0;
    *(uint8_t*)((char*)self + 8) = val;
    void* vt = DAT_142c4a930;
    *(void**)self = vt;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    Global* g = DAT_145edb528;
    g->vtable->fn(g, self);
    DAT_146a8c9c0 = saved;
    return self;
}
}   // namespace f4m_14001f0f0

// @f4 0x14001f380
namespace f4m_14001f380 {
void FUN_141b13830(void*);

void* FUN_14001f380(void* first)
{
    FUN_141b13830(first);
    return first;
}
}   // namespace f4m_14001f380

// @f4 0x14001f3a0
namespace f4m_14001f3a0 {
// Hands the object pointer straight back.
void* FUN_14001f3a0(void* object)
{
    return object;
}
}   // namespace f4m_14001f3a0

// @f4 0x14001f3b0
namespace f4m_14001f3b0 {
// FUN_14001f3b0: set dword field to value, return self (fluent setter).
// src: reasoned â€” store then return-this shape.
int* FUN_14001f3b0(int* self, int v) { *self = v; return self; }
}   // namespace f4m_14001f3b0

// @f4 0x14001f3c0
namespace f4m_14001f3c0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14001f3c0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14001f3c0

// @f4 0x14001f3d0
namespace f4m_14001f3d0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_14001f3d0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_14001f3d0

// @f4 0x14001f3e0
namespace f4m_14001f3e0 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

struct Source
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
};

void FUN_141b41d70(Object* object, Source* source);

Object* FUN_14001f3e0(Object* object, Source* source)
{
    FUN_141b41d70(object, source);
    object->unknown008 = source->unknown008;
    return object;
}
}   // namespace f4m_14001f3e0

// @f4 0x14001f410
namespace f4m_14001f410 {
extern "C" void FUN_141b41ca0(void*);
struct S { char pad[8]; void* f8; };
S* FUN_14001f410(S* self)
{
    FUN_141b41ca0(self);
    self->f8 = nullptr;
    return self;
}
}   // namespace f4m_14001f410

// @f4 0x14001f430
namespace f4m_14001f430 {
extern "C" void FUN_141b41ca0(void*);
struct S { char pad[8]; void* f8; void* f10; };
S* FUN_14001f430(S* self)
{
    FUN_141b41ca0(self);
    self->f8 = nullptr;
    self->f10 = nullptr;
    return self;
}
}   // namespace f4m_14001f430

// @f4 0x14001f480
namespace f4m_14001f480 {
extern "C" {
uint8_t* FUN_141b13790(void* allocator, uint32_t size);
extern uint8_t DAT_142c4a858;
extern uint8_t DAT_142c4a8b8;
}

uint8_t* FUN_14001f480(uint8_t* self)
{
    const uint64_t zero = 0;
    uint8_t* allocator = self + 0x120;

    *reinterpret_cast<uint64_t*>(self + 0x110) = zero;
    self[8] = static_cast<uint8_t>(zero);
    *reinterpret_cast<const void**>(self) = &DAT_142c4a858;

    *reinterpret_cast<uint32_t*>(allocator) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint32_t*>(allocator + 4) = 4;
    *reinterpret_cast<uint64_t*>(allocator + 8) = zero;
    *reinterpret_cast<uint64_t*>(allocator + 0x10) = zero;

    uint8_t* block = FUN_141b13790(allocator, 0x80);
    *reinterpret_cast<uint32_t*>(block + 0x68) = static_cast<uint32_t>(zero);
    *reinterpret_cast<uint64_t*>(block + 0x40) = zero;
    *reinterpret_cast<uint8_t**>(allocator + 8) = block;

    *reinterpret_cast<const void**>(self) = &DAT_142c4a8b8;
    return self;
}
}   // namespace f4m_14001f480

// @f4 0x14001f680
namespace f4m_14001f680 {
struct ArrayHeap;
struct ArrayCount;
void FUN_141b10fd0(ArrayHeap* heap) throw();
void FUN_141b10d00(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { FUN_141b10fd0(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { FUN_141b10d00(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A best value (starts at the lowest float) and an array.  src: reasoned name
struct Tracker {
    float best;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : best(-3.402823466e+38f)
{
}
}   // namespace f4m_14001f680

// @f4 0x14001f760
namespace f4m_14001f760 {
struct bhkPickData;

struct bhkPickData
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x2];
    int mc; // +0xc
    void* m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x37];
    int m50; // +0x50
    uint8_t pad54[0xc];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    int m80; // +0x80
    uint8_t pad84[0x4];
    int m88; // +0x88
    unsigned short m8c; // +0x8c
    uint8_t pad8e[0x2];
    unsigned int m90; // +0x90
    int m94; // +0x94
    void* m98; // +0x98
    int ma0; // +0xa0
    unsigned short ma4; // +0xa4
    uint8_t pada6[0x2];
    unsigned int ma8; // +0xa8
    int mac; // +0xac
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* CustomCollideLayers; // +0xc8
    void* pnpCollector; // +0xd0
    int md8; // +0xd8
    uint8_t mdc;
    uint8_t mdc_hi; // +0xdc
    unsigned char mde; // +0xde
    bhkPickData();
};



bhkPickData::bhkPickData()
{
    this->m8 = 0xffff;
    this->mc = 0;
    this->m10 = 0;
    this->m0 = 0;
    this->m18 = 0;
    this->m50 = 0;
    (&this->m60)[0] = _mm_setzero_ps();
    this->m70 = _mm_setzero_ps();
    this->mb8 = 0;
    this->m80 = 0x7f7fffee;
    this->m88 = 0x7fffffff;
    this->m90 = 0xffffffff;
    (&this->m8c)[0] = 0xffff;
    this->m94 = 0;
    this->m98 = 0;
    this->ma0 = 0x7fffffff;
    this->ma8 = 0xffffffff;
    (&this->ma4)[0] = 0xffff;
    this->mac = 0;
    this->mb0 = 0;
    (&this->mc0)[0] = 0;
    this->CustomCollideLayers = 0;
    this->pnpCollector = 0;
    this->md8 = 3;
    this->mdc = 0x1; this->mdc_hi = 0x1;
    this->mde = 0;
}
}   // namespace f4m_14001f760

// @f4 0x14001f820
namespace f4m_14001f820 {
struct hkBaseObject
{
    virtual void unknown000();
};

hkBaseObject FUN_14001f820()
{
    return hkBaseObject();
}
}   // namespace f4m_14001f820

// @f4 0x14001f830
namespace f4m_14001f830 {
// Hands the object pointer straight back.
void* FUN_14001f830(void* object)
{
    return object;
}
}   // namespace f4m_14001f830

// @f4 0x14001f840
namespace f4m_14001f840 {
// Hands the object pointer straight back.
void* FUN_14001f840(void* object)
{
    return object;
}
}   // namespace f4m_14001f840

// @f4 0x14001f850
namespace f4m_14001f850 {
// Copy assignment of a 16-byte aligned four-float vector.

struct Vector4_14001f850
{
	Vector4_14001f850& operator=(const Vector4_14001f850& a_rhs);

	__m128 quad;  // 00
};

// src: reasoned name (copy assignment of one aligned vector register)
Vector4_14001f850& Vector4_14001f850::operator=(const Vector4_14001f850& a_rhs)
{
	quad = a_rhs.quad;
	return *this;
}
}   // namespace f4m_14001f850

// @f4 0x14001f860
namespace f4m_14001f860 {
// Hands the object pointer straight back.
void* FUN_14001f860(void* object)
{
    return object;
}
}   // namespace f4m_14001f860

// @f4 0x14001f870
namespace f4m_14001f870 {
// Hands the object pointer straight back.
void* FUN_14001f870(void* object)
{
    return object;
}
}   // namespace f4m_14001f870

// @f4 0x14001f880
namespace f4m_14001f880 {
// A 32-bit value wrapper.
struct Value14001f880 {
    uint32_t value;

    Value14001f880& FUN_14001f880(const Value14001f880& other);
};

// Copies the value from another wrapper and returns this one.
Value14001f880& Value14001f880::FUN_14001f880(const Value14001f880& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_14001f880

// @f4 0x14001f890
namespace f4m_14001f890 {
// Hands the object pointer straight back.
void* FUN_14001f890(void* object)
{
    return object;
}
}   // namespace f4m_14001f890

// @f4 0x14001f8a0
namespace f4m_14001f8a0 {
struct hknpClosestHitCollector;

struct hknpClosestHitCollector
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    unsigned int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    void* m78; // +0x78
    volatile unsigned char m80; // +0x80
    hknpClosestHitCollector();
};


extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];

hknpClosestHitCollector::hknpClosestHitCollector()
{
    this->m0 = DAT_142c4a7d8;
    this->m8 = 0;
    this->m10 = DAT_143828670;
    this->m0 = DAT_142c4a818;
    this->m78 = 0;
    (&this->m40)[0] = 0x7f7fffee;
    this->m20 = _mm_setzero_ps();
    this->m30 = _mm_setzero_ps();
    this->m48 = 0x7fffffff;
    this->m50 = 0xffffffff;
    (&this->m4c)[0] = 0xffff;
    this->m54 = 0;
    this->m60 = 0x7fffffff;
    this->m58 = 0;
    this->m60 = 0x7fffffff;
    (&this->m68)[0] = 0xffffffff;
    this->m64 = 0xffff;
    this->m6c = 0;
    this->m70 = 0;
    this->m10 = DAT_143828670;
    (&this->m78)[0] = 0;
    this->m20 = _mm_setzero_ps();
    (&this->m40)[0] = 0x7f7fffee;
    (&this->m30)[0] = _mm_setzero_ps();
    this->m48 = 0x7fffffff;
    this->m50 = 0xffffffff;
    (&this->m4c)[0] = 0xffff;
    this->m54 = 0;
    this->m58 = 0;
    (&this->m60)[0] = 0x7fffffff;
    (&this->m68)[0] = 0xffffffff;
    this->m64 = 0xffff;
    this->m6c = 0;
    this->m70 = 0;
    this->m80 = 0;
}
}   // namespace f4m_14001f8a0

// @f4 0x14001f970
namespace f4m_14001f970 {
struct MidHeader {
    uint64_t f0;
    uint16_t f8;
    uint32_t fc;
    uint64_t f10;
    uint8_t f18;
};

MidHeader* FUN_14001f970(MidHeader* self)
{
    self->f8 = 0xffff;
    self->fc = 0;
    self->f10 = 0;
    self->f0 = 0;
    self->f18 = 0;
    return self;
}
}   // namespace f4m_14001f970

// @f4 0x14001f990
namespace f4m_14001f990 {
extern char DAT_142c4a7d8;
extern __m128 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector();

    void* vtable;
    uint32_t field_08;
    uint32_t field_0c;
    __m128 field_10;
};

// src: RTTI (class and vtable ??_7hknpCollisionQueryCollector@@6B@)
hknpCollisionQueryCollector::hknpCollisionQueryCollector()
{
    field_08 = 0;
    vtable = &DAT_142c4a7d8;
    field_10 = DAT_143828670;
}
}   // namespace f4m_14001f990

// @f4 0x14001f9b0
namespace f4m_14001f9b0 {
struct State_14001f9b0
{
    __m128 unk00;                     
    __m128 unk10;                     
    uint32_t unk20;                   
    uint32_t unk24;                   
    uint32_t unk28;                   
    uint16_t unk2c;                   
    uint32_t unk30;                   
    uint32_t unk34;                   
    uint64_t unk38;                   
    uint32_t unk40;                   
    uint16_t unk44;                   
    uint32_t unk48;                   
    uint32_t unk4c;                   
    uint64_t unk50;                   
    uint64_t unk58;                   
};

State_14001f9b0* FUN_14001f9b0(State_14001f9b0* state)
{
    state->unk20 = 0x7f7fffee;
    uint16_t flag = 0xffff;
    (&state->unk58)[0] = 0;
    __m128 zero = _mm_setzero_ps();
    state->unk00 = zero;
    (&state->unk10)[0] = zero;
    state->unk28 = 0x7fffffff;
    (&state->unk30)[0] = 0xffffffff;
    state->unk2c = flag;
    state->unk34 = 0;
    state->unk38 = 0;
    state->unk40 = 0x7fffffff;
    (&state->unk48)[0] = 0xffffffff;
    state->unk44 = flag;
    state->unk4c = 0;
    state->unk50 = 0;
    return state;
}
}   // namespace f4m_14001f9b0

// @f4 0x14001fa10
namespace f4m_14001fa10 {
// src: reasoned - copies a 16-bit value and returns the destination address.
unsigned short* CopyWordValue(unsigned short* destination, const unsigned short* source)
{
    *destination = *source;
    return destination;
}
}   // namespace f4m_14001fa10

// @f4 0x14001fa20
namespace f4m_14001fa20 {
// Hands the object pointer straight back.
void* FUN_14001fa20(void* object)
{
    return object;
}
}   // namespace f4m_14001fa20

// @f4 0x14001fa30
namespace f4m_14001fa30 {
struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};


Object* FUN_14001fa30(Object* apThis)
{
	apThis->u0 = 0xffff;
	apThis->u4 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_14001fa30

// @f4 0x14001fa50
namespace f4m_14001fa50 {
// src: reasoned
struct Entry_14001fa50
{
    Entry_14001fa50();

    void*    unk00;  // 0x00
    uint16_t index;  // 0x08, 0xFFFF when unset
    uint16_t unk0A;
    uint32_t unk0C;  // 0x0C
    void*    unk10;  // 0x10
    bool     unk18;  // 0x18
    uint8_t  unk19[0x37];
    uint32_t unk50;  // 0x50
};

// Constructor: an empty entry.
Entry_14001fa50::Entry_14001fa50()
{
    index = 0xFFFF;
    unk0C = 0;
    unk10 = NULL;
    unk00 = NULL;
    unk18 = false;
    unk50 = 0;
}
}   // namespace f4m_14001fa50

// @f4 0x14001fa70
namespace f4m_14001fa70 {
struct BoundsState_14001fa70
{
    __m128 unk00;                 
    __m128 unk10;                 
    uint32_t unk20;               
    uint32_t unk24;               
    uint32_t unk28;               
    uint16_t unk2c;               
    uint16_t unk2e;               
    uint32_t unk30;               
    uint32_t unk34;               
    uint64_t unk38;               
    uint32_t unk40;               
    uint16_t unk44;               
    uint16_t unk46;               
    uint32_t unk48;               
    uint32_t unk4c;               
    uint64_t unk50;               
    uint64_t unk58;               
};

BoundsState_14001fa70* FUN_14001fa70(BoundsState_14001fa70* state)
{
    state->unk20 = 0x7f7fffee;
    (&state->unk58)[0] = 0;
    state->unk00 = _mm_setzero_ps();
    (&state->unk10)[0] = _mm_setzero_ps();
    state->unk28 = 0x7fffffff;
    (&state->unk30)[0] = 0xffffffff;
    state->unk2c = 0xffff;
    state->unk34 = 0;
    state->unk38 = 0;
    state->unk40 = 0x7fffffff;
    (&state->unk48)[0] = 0xffffffff;
    state->unk44 = 0xffff;
    state->unk4c = 0;
    state->unk50 = 0;
    return state;
}
}   // namespace f4m_14001fa70

// @f4 0x14001fad0
namespace f4m_14001fad0 {
// Does nothing (an empty override or callback).
void FUN_14001fad0()
{
}
}   // namespace f4m_14001fad0

// @f4 0x14001fae0
namespace f4m_14001fae0 {
// Does nothing (an empty override or callback).
void FUN_14001fae0()
{
}
}   // namespace f4m_14001fae0

// @f4 0x14001faf0
namespace f4m_14001faf0 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_14001faf0(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_14001faf0

// @f4 0x14001fb00
namespace f4m_14001fb00 {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const DAT_142c49d38[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure_14001fb00(IBSTCreator_IProcedure* object)
{
    object->vtable = DAT_142c49d38;
}
}   // namespace f4m_14001fb00

// @f4 0x14001fb10
namespace f4m_14001fb10 {
// Object whose vtable is installed here (src: RTTI IPackageDataTypeCheck).
struct IPackageDataTypeCheck {
    const void* const* vtable;
};

// vtable of IPackageDataTypeCheck (src: RTTI .?AVIPackageDataTypeCheck@@)
extern const void* const DAT_142c49858[];

// src: RTTI (constructor of IPackageDataTypeCheck with nothing to do but install its vtable)
void ConstructIPackageDataTypeCheck(IPackageDataTypeCheck* object)
{
    object->vtable = DAT_142c49858;
}
}   // namespace f4m_14001fb10

// @f4 0x14001fb20
namespace f4m_14001fb20 {
extern "C" void FUN_140010cf0(void* self);
// src: PC_PDB_2019 0x14001fb20
void FUN_14001fb20(void* self) { FUN_140010cf0(self); }
}   // namespace f4m_14001fb20

// @f4 0x14001fb30
namespace f4m_14001fb30 {
// Object whose vtable is installed here (src: RTTI IProcedureTreeExecState).
struct IProcedureTreeExecState {
    const void* const* vtable;
};

// vtable of IProcedureTreeExecState (src: RTTI .?AVIProcedureTreeExecState@@)
extern const void* const DAT_142c49808[];

// src: RTTI (constructor of IProcedureTreeExecState with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIProcedureTreeExecState_14001fb30(IProcedureTreeExecState* object)
{
    object->vtable = DAT_142c49808;
}
}   // namespace f4m_14001fb30

// @f4 0x14001fb40
namespace f4m_14001fb40 {
void FUN_141b10bf0(void* apObject);

void FUN_14001fb40(void** apThis)
{
	if (*apThis)
		FUN_141b10bf0(*apThis);
}
}   // namespace f4m_14001fb40

// @f4 0x14001fb50
namespace f4m_14001fb50 {
// src: Fallout 4 1.10.163 x64 disassembly
void ReleaseSpinLockIfPresent(BSSpinLock* const* lockSlot)
{
    BSSpinLock* lock = *lockSlot;
    if (lock)
    {
        const uint32_t count = lock->lockCount;
        const uint32_t remaining = count - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(
                (long*)&lock->lockCount,
                static_cast<long>(remaining),
                static_cast<long>(count));
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_14001fb50

// @f4 0x14001fb80
namespace f4m_14001fb80 {
// Does nothing (an empty override or callback).
void FUN_14001fb80()
{
}
}   // namespace f4m_14001fb80

// @f4 0x14001fb90
namespace f4m_14001fb90 {
// Does nothing (an empty override or callback).
void FUN_14001fb90()
{
}
}   // namespace f4m_14001fb90

// @f4 0x14001fba0
namespace f4m_14001fba0 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    Object* object;
};

void FUN_14001fba0(RefPtr* reference)
{
    Object* object = reference->object;
    if (object != NULL)
    {
        Counted* counted = &object->counted;
        long newCount = _InterlockedDecrement(&counted->refCount);
        if ((newCount & 0x3ff) == 0)
            counted->unknown008();
    }
}
}   // namespace f4m_14001fba0

// @f4 0x14001fbd0
namespace f4m_14001fbd0 {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void FUN_14001fbd0(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            FUN_14001fbd0(node);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace f4m_14001fbd0

// @f4 0x14001fc70
namespace f4m_14001fc70 {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14001fc70();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureRangeExecState_WaypointRecordArray::FUN_14001fc70()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14001fc70

// @f4 0x14001fcb0
namespace f4m_14001fcb0 {
struct BSPointerHandleActorBSUntypedPointerHandle215;  // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>
struct BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14001fcb0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPointerHandleActorBSUntypedPointerHandle215Array::FUN_14001fcb0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14001fcb0

// @f4 0x14001fcf0
namespace f4m_14001fcf0 {
// Object whose vtable is installed here (src: RTTI BSTArrayBase::IAllocatorFunctor).
struct BSTArrayBase_IAllocatorFunctor {
    const void* const* vtable;
};

// vtable of BSTArrayBase::IAllocatorFunctor (src: RTTI .?AUIAllocatorFunctor@BSTArrayBase@@)
extern const void* const DAT_142c496c8[];

// src: RTTI (constructor of BSTArrayBase::IAllocatorFunctor with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBSTArrayBase_IAllocatorFunctor_14001fcf0(BSTArrayBase_IAllocatorFunctor* object)
{
    object->vtable = DAT_142c496c8;
}
}   // namespace f4m_14001fcf0

// @f4 0x14001fd00
namespace f4m_14001fd00 {
// Does nothing (an empty override or callback).
void FUN_14001fd00()
{
}
}   // namespace f4m_14001fd00

// @f4 0x14001fd10
namespace f4m_14001fd10 {
// Does nothing (an empty override or callback).
void FUN_14001fd10()
{
}
}   // namespace f4m_14001fd10

// @f4 0x14001fd20
namespace f4m_14001fd20 {
// Does nothing (an empty override or callback).
void FUN_14001fd20()
{
}
}   // namespace f4m_14001fd20

// @f4 0x14001fd30
namespace f4m_14001fd30 {
// Does nothing (an empty override or callback).
void FUN_14001fd30()
{
}
}   // namespace f4m_14001fd30

// @f4 0x14001fd40
namespace f4m_14001fd40 {
// Does nothing (an empty override or callback).
void FUN_14001fd40()
{
}
}   // namespace f4m_14001fd40

// @f4 0x14001fd50
namespace f4m_14001fd50 {
// Does nothing (an empty override or callback).
void FUN_14001fd50()
{
}
}   // namespace f4m_14001fd50

// @f4 0x14001fd60
namespace f4m_14001fd60 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14001fd70(void*);

void FUN_14001fd60(Object* apArg1)
{
    FUN_14001fd70(&apArg1->m8);
}
}   // namespace f4m_14001fd60

// @f4 0x14001fd70
namespace f4m_14001fd70 {
// src: reasoned name (recursive B-tree style arena block, deduced from the release walk).
struct BTreeBlock {
    struct Value {
        uint64_t key;
        uint64_t payload;
    };

    Value values[4];          // +0x00
    BTreeBlock* children[5];  // +0x40
    uint32_t count;           // +0x68
};

// src: reasoned name (owner of the tree and its free list).
struct BTreeOwner {
    uint32_t nodeCount;       // +0x00
    uint32_t statCounter;     // +0x04
    BTreeBlock* root;         // +0x08
    BTreeBlock* freeList;     // +0x10
};

void FUN_14001c7c0(BTreeOwner* owner, BTreeBlock** link, void* context, bool release);
void FUN_141b41e60(void* value);
void FUN_141b137e0(BTreeOwner* owner, void* block);

// Releases every node owned by the tree and empties its free list.
void FUN_14001fd70(BTreeOwner* owner)  // src: reasoned name (tree teardown)
{
    void* context;
    BTreeBlock* block = owner->root;
    if (block) {
        uint32_t count = block->count;
        if (count) {
            BTreeBlock::Value* value = block->values;
            BTreeBlock** child = block->children;
            do {
                FUN_14001c7c0(owner, child, &context, true);
                FUN_141b41e60(value);
                value = value + 1;
                ++child;
            } while (--count);
            FUN_14001c7c0(owner, child, &context, true);
        }
        FUN_141b137e0(owner, block);
        owner->statCounter -= 4;
    }
    BTreeBlock*& freeListRef = owner->freeList;
    owner->root = nullptr;
    BTreeBlock* freeBlock = freeListRef;
    while (freeBlock) {
        BTreeBlock* dead = freeBlock;
        freeBlock = dead->children[0];
        FUN_141b137e0(owner, dead);
    }
    owner->nodeCount = 0;
}
}   // namespace f4m_14001fd70

// @f4 0x14001fe60
namespace f4m_14001fe60 {
class RefCountedItem
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;  // 08

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            Destroy(1);
        }
    }
};

class ItemQueue;

// A block holds 32 item slots followed by the link to the next block.
void FUN_141b138c0(ItemQueue* queue, void** block);
void FUN_141b13890(ItemQueue* queue);

class ItemQueue
{
public:
    enum { kBlockItems = 32 };

    uint64_t unk00;     // 00
    void** head;        // 08
    void*** tailLink;   // 10
    void** tail;        // 18
    void** freeBlocks;  // 20
    uint64_t unk28;     // 28
    void** front;       // 30
    uint32_t count;     // 38

    void PopBlock()
    {
        void** next = static_cast<void**>(head[kBlockItems]);
        if (head == tail) {
            unk28 = 0;
            front = 0;
            tailLink = &head;
            tail = 0;
        } else {
            front = next;
        }
        FUN_141b138c0(this, head);
        head = next;
    }

    void FUN_14001fe60();
};

void ItemQueue::FUN_14001fe60()
{
    while (count != 0) {
        RefCountedItem* item = static_cast<RefCountedItem*>(*front);
        if (item) {
            item->DecRef();
        }
        ++front;
        if (front >= head + kBlockItems) {
            PopBlock();
        }
        --count;
    }
    while (head) {
        PopBlock();
    }
    tail = 0;
    unk28 = 0;
    front = 0;
    tailLink = &head;
    while (freeBlocks) {
        void** next = static_cast<void**>(freeBlocks[kBlockItems]);
        FUN_141b138c0(this, freeBlocks);
        freeBlocks = next;
    }
    FUN_141b13890(this);
}
}   // namespace f4m_14001fe60
