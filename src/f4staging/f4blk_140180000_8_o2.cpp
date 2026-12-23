// src/f4staging/f4blk_140180000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x140188010
namespace f4m_140188010 {
struct NiPointerBGSDecalNode;  // NiPointer<BGSDecalNode>

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBGSDecalNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BGSDecalNode>) */);
}
}   // namespace f4m_140188010

// @f4 0x140188040
namespace f4m_140188040 {
struct NiPointerBSTempEffect;  // NiPointer<BSTempEffect>

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTempEffectArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSTempEffect>) */);
}
}   // namespace f4m_140188040

// @f4 0x140188070
namespace f4m_140188070 {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing140188070 {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_140188070(LockFreePointerRing140188070* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_140188070

// @f4 0x140188120
namespace f4m_140188120 {
extern "C" bool FUN_140189280(void* self, void* message);
// src: PC_PDB_2019 0x140188120
bool FUN_140188120(void* self, void* message) { return FUN_140189280(self, message); }
}   // namespace f4m_140188120

// @f4 0x140188130
namespace f4m_140188130 {
struct Object;

struct Object
{
    uint8_t pad0[0xc00];
    unsigned char m8; // +0x8
};

void FUN_140186f80(void*);

void FUN_140188130(Object* apArg1)
{
    FUN_140186f80(&apArg1->m8);
}
}   // namespace f4m_140188130

// @f4 0x140188140
namespace f4m_140188140 {
class PendingSkinnedDecalQueue;
extern void FUN_140189330(PendingSkinnedDecalQueue* queue);

void FUN_140188140(PendingSkinnedDecalQueue* queue)
{
    FUN_140189330(queue);
}
}   // namespace f4m_140188140

// @f4 0x140188150
namespace f4m_140188150 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188150 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_140188150(Owner_140188150* p) { return p->value; }
}   // namespace f4m_140188150

// @f4 0x140188160
namespace f4m_140188160 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* FUN_140188160(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_140188160

// @f4 0x140188170
namespace f4m_140188170 {
struct Obj { char m_pad[1]; };
Obj* FUN_140188170(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace f4m_140188170

// @f4 0x140188180
namespace f4m_140188180 {
struct Obj {
    char m_pad_0x0[0xb8];
    float m_value;
};

float FUN_140188180(Obj* self) { return self->m_value; }
}   // namespace f4m_140188180

// @f4 0x140188190
namespace f4m_140188190 {
struct Flags
{
	char pad00[0xb5];
	unsigned char ucLow : 3;
	unsigned char ucField : 1;
};

bool FUN_140188190(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140188190

// @f4 0x1401881a0
namespace f4m_1401881a0 {
struct Obj {
    char m_pad_0x0[0xb4];
    float m_value;
};

float FUN_1401881a0(Obj* self) { return self->m_value; }
}   // namespace f4m_1401881a0

// @f4 0x1401881b0
namespace f4m_1401881b0 {
struct UnkObject {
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
    void* unk60;
};

void* FUN_1401881b0(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_1401881b0

// @f4 0x1401881c0
namespace f4m_1401881c0 {
struct Obj {
    char m_pad_0x0[0xb0];
    float m_value;
};

float FUN_1401881c0(Obj* self) { return self->m_value; }
}   // namespace f4m_1401881c0

// @f4 0x1401881d0
namespace f4m_1401881d0 {
struct TargetStruct
{
    uint8_t unk00[0x38];
    void* unk38;
};

struct SubStruct
{
    uint8_t unk00[0xc4];
    uint16_t unk1c4;
};

extern "C" uint8_t FUN_1401881d0(TargetStruct* self)
{
    if (self->unk38 != nullptr)
    {
        if (static_cast<SubStruct*>(self->unk38)->unk1c4 > 0)
        {
            return 1;
        }
    }

    return 0;
}
}   // namespace f4m_1401881d0

// @f4 0x1401881f0
namespace f4m_1401881f0 {
void *FUN_1401881f0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  void *nested = *reinterpret_cast<void *const *>(bytes + 0x38);
  return *reinterpret_cast<void *const *>(static_cast<char *>(nested) + 0x60);
}
}   // namespace f4m_1401881f0

// @f4 0x140188200
namespace f4m_140188200 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188200 {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int FUN_140188200(Owner_140188200* p) { return p->value; }
}   // namespace f4m_140188200

// @f4 0x140188210
namespace f4m_140188210 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188210 {
    uint8_t unknown0[4];
    int value;
};

// Reads the value through argument 1.
int FUN_140188210(Owner_140188210* p) { return p->value; }
}   // namespace f4m_140188210

// @f4 0x140188220
namespace f4m_140188220 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* FUN_140188220(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_140188220

// @f4 0x140188230
namespace f4m_140188230 {
extern void* DAT_1458d4660;

bool FUN_140188230()
{
    return DAT_1458d4660 != 0;
}
}   // namespace f4m_140188230

// @f4 0x140188240
namespace f4m_140188240 {
extern void* DAT_1458d4660;

void* FUN_140188240()
{
    return DAT_1458d4660;
}
}   // namespace f4m_140188240

// @f4 0x140188250
namespace f4m_140188250 {
extern void* DAT_1458d4660;

void* FUN_140188250()
{
    return DAT_1458d4660;
}
}   // namespace f4m_140188250

// @f4 0x140188260
namespace f4m_140188260 {
// src: reasoned name

extern unsigned char DAT_1458d4660[];

void* FUN_140188260()
{
    return DAT_1458d4660;
}
}   // namespace f4m_140188260

// @f4 0x140188270
namespace f4m_140188270 {
struct Flags
{
	char pad00[0x42];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool FUN_140188270(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace f4m_140188270

// @f4 0x140188280
namespace f4m_140188280 {
struct Object {
    uint8_t unknown000[0x30];
    __m128 unknown030;
};

extern __m128 DAT_142c4a520;

__m128 FUN_140188280(const Object* object)
{
    __m128 source = object->unknown030;
    __m128 squared = _mm_mul_ps(source, source);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    __m128 limit = DAT_142c4a520;
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0x00));
    __m128 difference = _mm_cmpneq_ps(limit, length);
    return _mm_and_ps(difference, length);
}
}   // namespace f4m_140188280

// @f4 0x1401882b0
namespace f4m_1401882b0 {
// Stand-in for the object this reads; the flags byte is split into named bit fields.
struct FlagByteObject {
    uint8_t field_0[0x1d];
    uint8_t lowNibble : 4;
    uint8_t flagBit4 : 1;
    uint8_t highBits : 3;
};

// Returns bit 4 of the flags byte.
uint8_t FUN_1401882b0(FlagByteObject* object) {
    return object->flagBit4;
}
}   // namespace f4m_1401882b0

// @f4 0x1401882c0
namespace f4m_1401882c0 {
struct Obj { char m_pad[1]; };
Obj* FUN_1401882c0(Obj* self) { return (Obj*)((char*)self + 0xa0); }
}   // namespace f4m_1401882c0

// @f4 0x1401882d0
namespace f4m_1401882d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1401882d0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1401882d0

// @f4 0x1401882e0
namespace f4m_1401882e0 {
struct UnkObject {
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
    uint8_t unk70;
};

void* FUN_1401882e0(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_1401882e0

// @f4 0x1401882f0
namespace f4m_1401882f0 {
struct Obj {
    char m_pad_0x0[0x140];
    void* m_value;
};

void* FUN_1401882f0(Obj* self) { return self->m_value; }
}   // namespace f4m_1401882f0

// @f4 0x140188300
namespace f4m_140188300 {
// src: reasoned name

extern unsigned char DAT_1458d4e78[];

void* FUN_140188300()
{
    return DAT_1458d4e78;
}
}   // namespace f4m_140188300

// @f4 0x140188310
namespace f4m_140188310 {
// src: REASONED reads an unsigned field at a fixed offset.
uint16_t ReadWordAtE2(const uint16_t* fields) {
    return fields[113];
}
}   // namespace f4m_140188310

// @f4 0x140188320
namespace f4m_140188320 {
struct Object;
struct Type1_38;

struct Object
{
	char pad00[0x38];
	Type1_38* p38;
};

struct Type1_38
{
	char pad00[0xc4];
	unsigned short uc4;
};



unsigned int FUN_140188320(Object* apThis)
{

	return apThis->p38->uc4;
}
}   // namespace f4m_140188320

// @f4 0x140188330
namespace f4m_140188330 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140188330 {
    uint8_t unknown0[52];
    int value;
};

// Reads the value through argument 1.
int FUN_140188330(Owner_140188330* p) { return p->value; }
}   // namespace f4m_140188330

// @f4 0x140188340
namespace f4m_140188340 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    unsigned int unk160;
};

unsigned int FUN_140188340(C* self)
{
    return self->unk160;
}
}   // namespace f4m_140188340

// @f4 0x140188350
namespace f4m_140188350 {
extern "C" long _InterlockedDecrement(long* addend);

class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

void FUN_140188350(void* context, RefCounted* object)
{
    if (object != NULL)
    {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
}
}   // namespace f4m_140188350

// @f4 0x140188370
namespace f4m_140188370 {
// FUN_140188370: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140188370 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140188370 {
    uint64_t unk00;  // 00

    void FUN_140188370(Inner_140188370* a_object);
};

void Object_140188370::FUN_140188370(Inner_140188370* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140188370

// @f4 0x140188390
namespace f4m_140188390 {
// FUN_140188390: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_140188390 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_140188390 {
    uint64_t unk00;  // 00

    void FUN_140188390(Inner_140188390* a_object);
};

void Object_140188390::FUN_140188390(Inner_140188390* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_140188390

// @f4 0x1401883b0
namespace f4m_1401883b0 {
// FUN_1401883b0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401883b0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401883b0 {
    uint64_t unk00;  // 00

    void FUN_1401883b0(Inner_1401883b0* a_object);
};

void Object_1401883b0::FUN_1401883b0(Inner_1401883b0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401883b0

// @f4 0x1401883d0
namespace f4m_1401883d0 {
// FUN_1401883d0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401883d0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401883d0 {
    uint64_t unk00;  // 00

    void FUN_1401883d0(Inner_1401883d0* a_object);
};

void Object_1401883d0::FUN_1401883d0(Inner_1401883d0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401883d0

// @f4 0x1401883f0
namespace f4m_1401883f0 {
// FUN_1401883f0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_1401883f0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_1401883f0 {
    uint64_t unk00;  // 00

    void FUN_1401883f0(Inner_1401883f0* a_object);
};

void Object_1401883f0::FUN_1401883f0(Inner_1401883f0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_1401883f0

// @f4 0x140188410
namespace f4m_140188410 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140188410 {
public:
    void* data;             // +0x00
    uint32_t unk08;         // Q4 debt
    uint32_t unk0c;         // Q4 debt
    BSTArrayBase f10;       // +0x10 (size at +0x10)

    void FUN_140188410(uint32_t p2, uint32_t p3);
};

void Cls140188410::FUN_140188410(uint32_t p2, uint32_t p3)
{
    if (p3 == f10.size) {
        if (data != 0) {
            f10.size = 0;
        }
    } else {
        f10.MoveItems(data, p2, p2 + p3, f10.size - p2 - p3, 8);
        f10.size -= p3;
    }
}
}   // namespace f4m_140188410

// @f4 0x140188470
namespace f4m_140188470 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BGSDecalNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
struct NiPointerBGSDecalNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188470
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBGSDecalNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BGSDecalNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BGSDecalNode>* items = (NiPointer<BGSDecalNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BGSDecalNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BGSDecalNode>));
        size -= count;
    }
}
}   // namespace f4m_140188470

// @f4 0x140188550
namespace f4m_140188550 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTempEffect : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
struct NiPointerBSTempEffectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140188550
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTempEffectArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTempEffect>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTempEffect>* items = (NiPointer<BSTempEffect>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSTempEffect>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSTempEffect>));
        size -= count;
    }
}
}   // namespace f4m_140188550

// @f4 0x140188630
namespace f4m_140188630 {
// A reference-counted entry in the teardown list.  src: reasoned name
struct RefObject {
    void** m_vptr;          // 0x00
    volatile long m_iRefs;  // 0x08
};

// The host whose entry list is torn down: the pointer block at +0x21b8 and the
// entry count at +0x21c8.  src: reasoned name
struct Host {
    uint8_t m_pad00[0x21b8];  // 0x0000
    RefObject** m_ppEntries;  // 0x21b8
    uint8_t m_pad20[0x08];    // 0x21c0
    uint32_t m_uiCount;       // 0x21c8
};

// Releases every entry and clears the list.  src: reasoned name
void Host_ClearEntries(Host* self)
{
    RefObject** entries = self->m_ppEntries;
    if (!entries)
        return;

    uint32_t count = self->m_uiCount;
    if (count) {
        size_t remaining = count;
        do {
            RefObject* entry = *entries;
            if (entry) {
                long refs = _InterlockedDecrement(&entry->m_iRefs);
                if (refs == 0)
                    ((void (*)(RefObject*))entry->m_vptr[1])(entry);
            }
            ++entries;
        } while (--remaining);
    }
    self->m_uiCount = 0;
}
}   // namespace f4m_140188630

// @f4 0x1401886a0
namespace f4m_1401886a0 {
struct BGSDecalManager;
struct Object2;
struct Object3;
struct Object4;

struct BGSDecalManager
{
    uint8_t pad0[0x21d8];
    unsigned char m21d8; // +0x21d8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


void FUN_141b111f0(Object2*);

void FUN_1401886a0(BGSDecalManager* apThis)
{
    Object2* sub = (Object2*)&apThis->m21d8;
    Object3* value10 = (Object3*)sub->m0;
    if (sub->m0 != 0)
    {
        Object3* value8 = (Object3*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = sub->m0;
            int value3 = sub->m10;
            Object3* cur = (Object3*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m0 != 0)
                {
                    Object4* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        FUN_141b111f0(sub);
        sub->m10 = 0;
        value10 = value8;
    }
}
}   // namespace f4m_1401886a0

// @f4 0x140188710
namespace f4m_140188710 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_140188710(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_140188710(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140188710

// @f4 0x1401887b0
namespace f4m_1401887b0 {
class BGSDecalNode;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1401887b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BGSDecalNode> > BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BGSDecalNode> >);
}   // namespace f4m_1401887b0

// @f4 0x140188820
namespace f4m_140188820 {
class BSTempEffect;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140188820
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<BSTempEffect> > BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<BSTempEffect> >);
}   // namespace f4m_140188820

// @f4 0x140188890
namespace f4m_140188890 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_140188890(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_140188890(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140188890

// @f4 0x140188920
namespace f4m_140188920 {
struct BGSDecalEmitter;  // BGSDecalEmitter

// BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>
struct BGSDecalEmitterPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140188920(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSDecalEmitterPtrArray::FUN_140188920(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSDecalEmitter*));
    size -= count;
}
}   // namespace f4m_140188920

// @f4 0x140188980
namespace f4m_140188980 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr {
    ~SmartPtr()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr* ptr;
};

struct SmartPtrArray {
    Iterator EraseUnordered(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr* Data() { return static_cast<SmartPtr*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::EraseUnordered(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140188980

// @f4 0x140188a40
namespace f4m_140188a40 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BGSDecalNode : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188a40
void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BGSDecalNode> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140188a40

// @f4 0x140188ae0
namespace f4m_140188ae0 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_140188ae0 {
    ~SmartPtr_140188ae0()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_140188ae0* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_140188ae0* ptr;
};

struct SmartPtrArray {
    Iterator FUN_140188ae0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_140188ae0* Data() { return static_cast<SmartPtr_140188ae0*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::FUN_140188ae0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_140188ae0();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_140188ae0));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_140188ae0

// @f4 0x140188ba0
namespace f4m_140188ba0 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class BSTempEffect : public NiRefObject {};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140188ba0
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef NiPointer<BSTempEffect> Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace f4m_140188ba0

// @f4 0x140188c40
namespace f4m_140188c40 {
class BGSSaveGameBuffer;
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned int auiMinSize);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, class TESForm const *apForm, unsigned int aiUnusuedMetaDataArg);
extern unsigned int FUN_141ba5580();
extern bool FUN_141d0f800(void *self, class NiTexture *apTexture);
extern void FUN_140d09f30(BGSSaveGameBuffer *self, class NiMatrix3 const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void FUN_140d09fd0(BGSSaveGameBuffer *self, class NiPoint3A const *apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
extern void FUN_140ce86b0(class BGSSaveGameBuffer *apSaveGameBuffer, class NiAVObject const *apObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal, unsigned int aiUnusuedMetaDataArg);
extern char DAT_1461e0900[];

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *data;
  unsigned capacity, position;
  void SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize, unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = position + sizeof(T);
      if (end > capacity)
        FUN_140d0a110(this, end);
      *reinterpret_cast<T *>(data + position) = value;
      position = end;
    } else {
      SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BSTempEffect {
public:
  virtual ~BSTempEffect();
  char pad08[0x10];
  class TESForm *form;
};
extern void FUN_14072e650(BSTempEffect *self, BGSSaveGameBuffer *apSaveGameBuffer);

class NiTexture {
public:
  char pad[0x42];
  unsigned char flags;
};

struct DecalTexture {
  unsigned width, height, depth;
  char pad0c[0x14];
  NiTexture *texture;
};

struct DecalInfo {
  char pad00[0x10];
  DecalTexture *textures[10];
  class NiAVObject *object;
  char pad68[8];
  char matrix[0x30];
  char point[0x10];
  float f0, f1, f2;
  float fbc, fc0;
  unsigned short wc4;
  unsigned char bc6, bc7, bc8, bc9, bca, bcb, bcc;
};

class TESForm {
public:
  char pad[0x44];
  unsigned char formType;
};

namespace {
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
  char pad20[0x10];
  bool flag;
  char pad31[7];
  DecalInfo *info;
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
};
}

// src: PC_PDB_2019 0x140188c40
void BSTempEffectScreenSpaceDecal::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
  FUN_14072e650(this, apSaveGameBuffer);
  FUN_140d09aa0(apSaveGameBuffer, form, 0);
  apSaveGameBuffer->SaveData(&flag, 1);
  for (unsigned i = 0; i < 10; ++i) {
    bool isValidDecal = info->textures[i] && info->textures[i]->texture;
    apSaveGameBuffer->SaveData(&isValidDecal, 1);
    if (isValidDecal) {
      DecalTexture *decal = info->textures[i];
      unsigned w0 = decal->width, h0 = decal->height, d0 = decal->depth;
      unsigned depth = d0, width = w0, height = h0;
      apSaveGameBuffer->SaveData(&depth, 4);
      apSaveGameBuffer->SaveData(&width, 4);
      apSaveGameBuffer->SaveData(&height, 4);
      NiTexture *validTexture = info->textures[i]->texture;
      unsigned loadLevel = FUN_141ba5580();
      apSaveGameBuffer->SaveData(&loadLevel, 4);
      bool isSRGB = (validTexture->flags >> 1) & 1;
      apSaveGameBuffer->SaveData(&isSRGB, 1);
      bool isCubeMap = FUN_141d0f800(DAT_1461e0900, validTexture);
      apSaveGameBuffer->SaveData(&isCubeMap, 1);
    }
  }
  bool isValidInfo = info && form && form->formType == 8;
  apSaveGameBuffer->SaveData(&isValidInfo, 1);
  if (isValidInfo) {
    FUN_140d09f30(apSaveGameBuffer, (NiMatrix3 *)info->matrix, 0x30, 0);
    FUN_140d09fd0(apSaveGameBuffer, (NiPoint3A *)info->point, 0x10, 0);
    FUN_140ce86b0(apSaveGameBuffer, info->object, true, true, 0);
    float f0 = info->f0;
    float f1 = info->f1;
    float f2 = info->f2;
    apSaveGameBuffer->SaveData(&f0, 4);
    apSaveGameBuffer->SaveData(&f1, 4);
    apSaveGameBuffer->SaveData(&f2, 4);
    apSaveGameBuffer->SaveData(&info->bc6, 1);
    apSaveGameBuffer->SaveData(&info->wc4, 2);
    apSaveGameBuffer->SaveData(&info->fc0, 4);
    apSaveGameBuffer->SaveData(&info->bc8, 1);
    apSaveGameBuffer->SaveData(&info->bc9, 1);
    apSaveGameBuffer->SaveData(&info->bca, 1);
    apSaveGameBuffer->SaveData(&info->bcb, 1);
    apSaveGameBuffer->SaveData(&info->bcc, 1);
    apSaveGameBuffer->SaveData(&info->fbc, 4);
    apSaveGameBuffer->SaveData(&info->bc7, 1);
  }
}
}   // namespace f4m_140188c40
