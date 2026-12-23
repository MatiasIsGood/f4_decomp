// src/f4staging/f4blk_141bb0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141bb0040
namespace f4m_141bb0040 {
class NiColorA;
class NiPoint2;

// src: PC_PDB_2019 0x141bb0040
class NiGeometryData
{
public:
    // src: PC_PDB_2019 0x141baf750
    int VertexCompare(unsigned short first, unsigned short second, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;

protected:
    int ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
        const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const;
};

// src: PC_PDB_2019 0x141bb0040
int NiGeometryData::ChoosePivot(unsigned short* pusIndex, int l, int r, const NiPoint3* apVertices,
    const NiPoint3* apNormals, const NiColorA* apColors, const NiPoint2* apTextures) const
{
    const size_t middlePosition = (l + r) >> 1;
    const unsigned short middle = pusIndex[middlePosition];
    const unsigned short left = pusIndex[l];

    if (VertexCompare(left, middle, apVertices, apNormals, apColors, apTextures) < 0)
    {
        const unsigned short right = pusIndex[r];
        if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
            return middle;
        if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
            return right;
        return left;
    }

    const unsigned short right = pusIndex[r];
    if (VertexCompare(left, right, apVertices, apNormals, apColors, apTextures) < 0)
        return left;
    if (VertexCompare(middle, right, apVertices, apNormals, apColors, apTextures) < 0)
        return right;
    return middle;
}
}   // namespace f4m_141bb0040

// @f4 0x141bb02e0
namespace f4m_141bb02e0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141bb02e0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141bb02e0

// @f4 0x141bb0430
namespace f4m_141bb0430 {
__int64 FUN_141bb0430(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0430

// @f4 0x141bb0440
namespace f4m_141bb0440 {
__int64 FUN_141bb0440(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0440

// @f4 0x141bb0450
namespace f4m_141bb0450 {
__int64 FUN_141bb0450(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0450

// @f4 0x141bb0460
namespace f4m_141bb0460 {
__int64 FUN_141bb0460(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb0460

// @f4 0x141bb0470
namespace f4m_141bb0470 {
class NiObject {
public:
    bool FUN_141bb0470();

    void* vtable;
};

bool NiObject::FUN_141bb0470()
{
    return vtable != 0;
}
}   // namespace f4m_141bb0470

// @f4 0x141bb0480
namespace f4m_141bb0480 {
class NiObject {
public:
    bool FUN_141bb0480();

    void* vtable;
};

bool NiObject::FUN_141bb0480()
{
    return vtable != 0;
}
}   // namespace f4m_141bb0480

// @f4 0x141bb0490
namespace f4m_141bb0490 {
class NiObject {
public:
    bool FUN_141bb0490();

    void* vtable;
};

bool NiObject::FUN_141bb0490()
{
    return vtable != 0;
}
}   // namespace f4m_141bb0490

// @f4 0x141bb04a0
namespace f4m_141bb04a0 {
__int64 FUN_141bb04a0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141bb04a0

// @f4 0x141bb04b0
namespace f4m_141bb04b0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiGeometryData;

void FUN_141baec60(NiGeometryData* object);  // NiGeometryData's destructor

// src: RTTI (slot 0 of NiGeometryData's vtable, .?AVNiGeometryData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiGeometryData* object, unsigned int flags)
{
    FUN_141baec60(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141bb04b0

// @f4 0x141bb0520
namespace f4m_141bb0520 {
void FUN_141baf9a0(void*, int, int, unsigned char);

void* FUN_141bb0520(void* apArg1, void* apArg2, int apArg3)
{
    FUN_141baf9a0(apArg2, apArg3, 4, 1);
    return apArg2;
}
}   // namespace f4m_141bb0520

// @f4 0x141bb0550
namespace f4m_141bb0550 {
class HeapManager;

void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f450(HeapManager* heap, int* state);

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

struct Element
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

class ElementBuffer
{
public:
    ElementBuffer(Element* elements) : data(elements) {}

    Element* data;
};

struct ElementAllocator
{
    ElementBuffer FUN_141bb0550(uint32_t count);
};

// Allocates a 4-byte-aligned block from the game heap for the given number of 12-byte elements.
ElementBuffer ElementAllocator::FUN_141bb0550(uint32_t count)
{
    uint32_t size = count * sizeof(Element);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return ElementBuffer(static_cast<Element*>(FUN_141b0efd0(&DAT_1438cc980, size, 4, true)));
}
}   // namespace f4m_141bb0550

// @f4 0x141bb05b0
namespace f4m_141bb05b0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void* FUN_141bb05b0(void* self, void** out, uint32_t count)
{
    uint32_t size = count * 8;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, size, 4, true);
    *out = mem;
    return out;
}
}   // namespace f4m_141bb05b0

// @f4 0x141bb0610
namespace f4m_141bb0610 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t alignment, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" void* FUN_141bb0610(void* self, void** out, uint32_t count)
{
    uint32_t size = count * 3 * 4;
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(&DAT_1438cc980, size, 0x10, true);
    *out = mem;
    return out;
}
}   // namespace f4m_141bb0610

// @f4 0x141bb0670
namespace f4m_141bb0670 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int FUN_141bb0670(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141bb0670

// @f4 0x141bb0680
namespace f4m_141bb0680 {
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

void* FUN_141bb0680(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_141bb0680

// @f4 0x141bb0690
namespace f4m_141bb0690 {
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
    uint8_t unk68;
    uint8_t unk69;
};

unsigned int FUN_141bb0690(UnkObject* self) {
    return self->unk69;
}
}   // namespace f4m_141bb0690

// @f4 0x141bb06a0
namespace f4m_141bb06a0 {
// Fixed result: always reports four.
int FUN_141bb06a0()
{
    return 4;
}
}   // namespace f4m_141bb06a0

// @f4 0x141bb06b0
namespace f4m_141bb06b0 {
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
    uint8_t unk68;
};

unsigned int FUN_141bb06b0(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_141bb06b0

// @f4 0x141bb06c0
namespace f4m_141bb06c0 {
struct Object;

struct Object
{
	char pad00[0x16];
	unsigned short u16;
};



unsigned int FUN_141bb06c0(Object* apThis)
{

	return apThis->u16 & 0xf000;
}
}   // namespace f4m_141bb06c0

// @f4 0x141bb06d0
namespace f4m_141bb06d0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0a0d8;

class NiGeometryData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiGeometryData::GetRTTI() const
{
    return &DAT_145c0a0d8;
}
}   // namespace f4m_141bb06d0

// @f4 0x141bb06e0
namespace f4m_141bb06e0 {
// src: unknown (stand-in type; address 0x141bb06e0)

struct UnkClass_141bb06e0 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    uint16_t unk14;
    uint16_t unk16;
    int FUN_141bb06e0();
};

int UnkClass_141bb06e0::FUN_141bb06e0() {
    return unk16 & 1;
}
}   // namespace f4m_141bb06e0

// @f4 0x141bb06f0
namespace f4m_141bb06f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint8_t unk16;
    uint8_t unk17;
};

unsigned int FUN_141bb06f0(UnkObject* self) {
    return self->unk17;
}
}   // namespace f4m_141bb06f0

// @f4 0x141bb0700
namespace f4m_141bb0700 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
};

unsigned int FUN_141bb0700(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141bb0700

// @f4 0x141bb0710
namespace f4m_141bb0710 {
// FUN_141bb0710: whether the pointer at +0x40 is set.
// src: reasoned (name unknown)
struct Object_141bb0710 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    void*    value;  // 40

    bool FUN_141bb0710();
};

bool Object_141bb0710::FUN_141bb0710()
{
    return value != 0;
}
}   // namespace f4m_141bb0710

// @f4 0x141bb0720
namespace f4m_141bb0720 {
// FUN_141bb0720: whether the pointer at +0x38 is set.
// src: reasoned (name unknown)
struct Object_141bb0720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    void*    value;  // 38

    bool FUN_141bb0720();
};

bool Object_141bb0720::FUN_141bb0720()
{
    return value != 0;
}
}   // namespace f4m_141bb0720

// @f4 0x141bb0730
namespace f4m_141bb0730 {
// FUN_141bb0730: whether the pointer at +0x48 is set.
// src: reasoned (name unknown)
struct Object_141bb0730 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    void*    value;  // 48

    bool FUN_141bb0730();
};

bool Object_141bb0730::FUN_141bb0730()
{
    return value != 0;
}
}   // namespace f4m_141bb0730

// @f4 0x141bb0740
namespace f4m_141bb0740 {
// FUN_141bb0740: whether the pointer at +0x30 is set.
// src: reasoned (name unknown)
struct Object_141bb0740 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    void*    value;  // 30

    bool FUN_141bb0740();
};

bool Object_141bb0740::FUN_141bb0740()
{
    return value != 0;
}
}   // namespace f4m_141bb0740

// @f4 0x141bb0750
namespace f4m_141bb0750 {
class NiGeometryData;

int FUN_141bb0750(const NiGeometryData*)
{
    return 0;
}
}   // namespace f4m_141bb0750

// @f4 0x141bb0760
namespace f4m_141bb0760 {
class NiGeometryData;

int FUN_141bb0760(const NiGeometryData*)
{
    return 0;
}
}   // namespace f4m_141bb0760

// @f4 0x141bb0770
namespace f4m_141bb0770 {
// A separately allocated target owned by the holder; its first virtual slot is
// an allocation-style call that returns the number of bytes it consumed.
struct TaskTarget
{
    void**   m_pVtable;     // +0x00
    uint64_t m_uiOffset;    // +0x08
};

// An engine object that owns the target at +0x398.
struct Holder
{
    uint8_t     m_auGap000[0x398];
    TaskTarget* m_pTarget;  // +0x398
};

// Enqueues a run of count double-word records.  src: reasoned name
void FUN_141bb0770(Holder* self, uint32_t uiFlags, uint32_t uiCount)
{
    TaskTarget* pTarget = self->m_pTarget;
    uint64_t uiBytes = (uint64_t)(uiCount * 2) * sizeof(uint32_t);
    uint64_t uiWritten =
        ((uint64_t (__fastcall*)(TaskTarget*, uint32_t, uint64_t))pTarget->m_pVtable[5])(
            pTarget, uiFlags, uiBytes);
    pTarget->m_uiOffset += uiWritten;
}
}   // namespace f4m_141bb0770

// @f4 0x141bb07a0
namespace f4m_141bb07a0 {
struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual uint64_t unknown028(uint64_t context, uint64_t byteCount);

    uint64_t totalSize;
};

struct Object
{
    uint8_t unknown000[0x398];
    SubObject* unknown398;
};

void FUN_141bb07a0(Object* object, uint64_t context, uint32_t count)
{
    SubObject* child = object->unknown398;
    child->totalSize += child->unknown028(context, (uint64_t)(count * 3) * 4);
}
}   // namespace f4m_141bb07a0

// @f4 0x141bb07f0
namespace f4m_141bb07f0 {
class NiBinaryStream {
public:
    virtual void fn0() = 0;
    virtual void fn1() = 0;
    virtual void fn2() = 0;
    virtual void fn3() = 0;
    virtual void fn4() = 0;
    virtual void fn5() = 0;
    virtual uint64_t Write(uint64_t, uint64_t) = 0;
    uint64_t bytesWritten;
};

void FUN_141bb07f0(int64_t argument1, uint64_t argument2, uint32_t argument3)
{
    NiBinaryStream* stream = *(NiBinaryStream**)(argument1 + 0x3a0);
    uint64_t written = stream->Write(argument2, (uint64_t)(argument3 * 8));
    stream->bytesWritten = stream->bytesWritten + written;
}
}   // namespace f4m_141bb07f0

// @f4 0x141bb0820
namespace f4m_141bb0820 {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

void FUN_141bb0820(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  int64_t *value1;
  uint64_t value2;

  value1 = *(int64_t **)(argument1 + 0x3a0);
  value2 = ((Callback3R)(*(uint64_t *)(*value1 + 0x30)))((uint64_t)(value1), (uint64_t)(argument2), (uint64_t)(argument3 * 0xc));
  value1[1] = value1[1] + value2;
  return;
}
}   // namespace f4m_141bb0820

// @f4 0x141bb0850
namespace f4m_141bb0850 {
class NiGeometryData;

void FUN_141bb0850(NiGeometryData*)
{
}
}   // namespace f4m_141bb0850

// @f4 0x141bb0860
namespace f4m_141bb0860 {
struct Object;

struct Object
{
	char pad00[0x16];
	unsigned short u16;
};



void FUN_141bb0860(Object* apThis, unsigned short auiArg1)
{
	apThis->u16 = apThis->u16 & 0xfff;
	apThis->u16 = apThis->u16 | (unsigned short)auiArg1;
}
}   // namespace f4m_141bb0860

// @f4 0x141bb0870
namespace f4m_141bb0870 {
// Reasoned: sets bit 0 of the 16-bit flags at 0x16 from the argument's bit 0.
struct FUN_141bb0870_Object
{
    void FUN_141bb0870(uint16_t value);

    uint8_t  unk00[0x16];
    uint16_t flags; // 0x16
};

void FUN_141bb0870_Object::FUN_141bb0870(uint16_t value)
{
    flags = (flags & 0xFFFE) | (value & 1);
}
}   // namespace f4m_141bb0870

// @f4 0x141bb0890
namespace f4m_141bb0890 {
// src: PC_PDB_2019 0x141bb0890 (declaration types; members are read and written at byte offsets)

uint8_t* FUN_141b94c30(uint8_t*, uint8_t*);
void FUN_141ba3730(uint8_t*, uint8_t*, uint8_t*);

void FUN_141bb0890(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t* v0;
    uint64_t t0;
    uint8_t* r1;
    uint64_t t2;
    int32_t r3;
    uint64_t t4;
    uint64_t t5;
    uint8_t* r6;
    float t7;
    FUN_141ba3730(self, a1, a2);
    *(uint64_t*)(a1 + 0x150) = *(uint64_t*)(self + 0x150);
    t0 = *(uint64_t*)(self + 0x138);
    if ((t0 != (uint64_t)0)) {
        r1 = FUN_141b94c30((uint8_t*)t0, a2);
        t2 = *(uint64_t*)(a1 + 0x138);
        if ((t2 != (uint64_t)r1)) {
            if (((uint64_t)r1 != (uint64_t)0)) {
                _InterlockedIncrement((long*)(r1 + 0x8));
                v0 = r1;
            } else {
                v0 = 0;
            }
            *(uint64_t*)(a1 + 0x138) = (uint64_t)v0;
            if ((t2 != (uint64_t)0)) {
                r3 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t2 + 0x8));
                if ((r3 == 0)) {
                    ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2) + 0x8))();
                }
            }
        }
    }
    t4 = *(uint64_t*)(self + 0x130);
    if ((t4 != (uint64_t)0)) {
        t5 = *(uint64_t*)(a1);
        r6 = FUN_141b94c30((uint8_t*)t4, a2);
        ((void (*)(uint8_t*, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x150))(a1, r6);
    }
    t7 = *(float*)(self + 0x12c);
    *(uint32_t*)(a1 + 0x120) = *(uint32_t*)(self + 0x120);
    *(uint32_t*)(a1 + 0x124) = *(uint32_t*)(self + 0x124);
    *(uint32_t*)(a1 + 0x128) = *(uint32_t*)(self + 0x128);
    ((float*)(a1 + 0x12c))[0] = t7;
}
}   // namespace f4m_141bb0890

// @f4 0x141bb0980
namespace f4m_141bb0980 {
uint64_t FUN_141ba3860();
uint64_t FUN_141bb2520(uint64_t, uint64_t);
uint64_t FUN_141bb9fe0(uint64_t);
class DispatchInterface141bb0980_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141bb0980(uint64_t arg1, uint64_t arg2)
{
    FUN_141ba3860();
    FUN_141bb2520(arg1 + 0x120, arg2);
    FUN_141bb9fe0(arg2);
    FUN_141bb9fe0(arg2);
    FUN_141bb9fe0(arg2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141bb0980_56*>(value6)->Invoke(arg1 + 0x150, 8);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult6);
    return callResult6;
}
}   // namespace f4m_141bb0980

// @f4 0x141bb09f0
namespace f4m_141bb09f0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSGeometry;

class NiObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void AttachTo(BSGeometry* apGeometry);
    volatile long m_uiRefCount;     // 0x08
};

namespace BSSkin { class Instance : public NiObject {}; }

class NiStream
{
public:
    NiObject* GetObjectFromLinkID();
    virtual void Slot0();
    unsigned int uiStreamVersion;   // 0x08
};

class NiAVObject
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void LinkObject(NiStream& kStream);
    char pad08[0x138 - 0x08];
};

class BSGeometry : public NiAVObject
{
public:
    NiObject* spProperty;           // 0x138
    void SetSkinInstance(BSSkin::Instance* apInstance);
    virtual void LinkObject(NiStream& kStream);
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void SetProperty(NiObject* apProperty);
};

// src: PC_PDB_2019 0x141bb09f0
void BSGeometry::LinkObject(NiStream& kStream)
{
    NiAVObject::LinkObject(kStream);
    NiObject* skin = kStream.GetObjectFromLinkID();
    if (kStream.uiStreamVersion >= 0x70)
        SetSkinInstance(static_cast<BSSkin::Instance*>(skin));
    NiObject* spNew = kStream.GetObjectFromLinkID();
    if (spNew)
    {
        spNew->AttachTo(this);
        NiObject* old = spProperty;
        if (old != spNew)
        {
            _InterlockedIncrement(&spNew->m_uiRefCount);
            spProperty = spNew;
            if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
    }
    SetProperty(kStream.GetObjectFromLinkID());
}
}   // namespace f4m_141bb09f0

// @f4 0x141bb0aa0
namespace f4m_141bb0aa0 {
// Registers the geometry with the stream: its base class's objects, then its skin instance, shader property and
// effect state when present.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

class NiAVObject : public NiObject
{
public:
    bool FUN_141ba39d0(NiStream& stream);   // NiAVObject::RegisterStreamables, the base class's own
};

// src: RTTI (BSGeometry); fields after F4SE BSGeometry.h.
class BSGeometry : public NiAVObject
{
public:
    bool FUN_141bb0aa0(NiStream& stream);

    unsigned char unknown010[0x120];
    NiObject* effectState;
    NiObject* shaderProperty;
    NiObject* skinInstance;
};

bool BSGeometry::FUN_141bb0aa0(NiStream& stream)
{
    if (!NiAVObject::FUN_141ba39d0(stream))
        return false;
    if (skinInstance)
        skinInstance->RegisterStreamables(stream);
    if (shaderProperty)
        shaderProperty->RegisterStreamables(stream);
    if (effectState)
        effectState->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141bb0aa0

// @f4 0x141bb0b20
namespace f4m_141bb0b20 {
uint64_t FUN_141ba3a20();
uint64_t FUN_141bb2570(uint64_t, uint64_t);
class DispatchInterface141bb0b20_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface141bb0b20_6e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141bb0b20(uint64_t arg1, uint64_t arg2)
{
    FUN_141ba3a20();
    FUN_141bb2570(arg1 + 0x120, arg2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x140);
    reinterpret_cast<DispatchInterface141bb0b20_31*>(arg2)->Invoke(value4);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x138);
    reinterpret_cast<DispatchInterface141bb0b20_41*>(arg2)->Invoke(value7);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x130);
    reinterpret_cast<DispatchInterface141bb0b20_51*>(arg2)->Invoke(value10);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(arg2 + 0x3a0);
    const uint64_t callResult6 = reinterpret_cast<DispatchInterface141bb0b20_6e*>(value12)->Invoke(arg1 + 0x150, 8);
    *reinterpret_cast<uint64_t*>(value12 + 0x8) = (*reinterpret_cast<const uint64_t*>(value12 + 0x8) + callResult6);
    return callResult6;
}
}   // namespace f4m_141bb0b20

// @f4 0x141bb0bb0
namespace f4m_141bb0bb0 {
class BSGeometry;

bool FUN_141bb0bb0(const BSGeometry*)
{
    return false;
}
}   // namespace f4m_141bb0bb0

// @f4 0x141bb0bc0
namespace f4m_141bb0bc0 {
// src: PC_PDB_2019 0x141bb0bc0

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	long DecRefCount() { long c = _InterlockedDecrement(&m_uiRefCount); if (c == 0) DeleteThis(); return c; }
	volatile long m_uiRefCount;  // 08
};

class NiAVObject
{
public:
	virtual void vf000();
	unsigned long long unk8;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long unk20;
	unsigned long long unk28;
	unsigned long long unk30;
	unsigned long long unk38;
	unsigned long long unk40;
	unsigned long long unk48;
	unsigned long long unk50;
	unsigned long long unk58;
	unsigned long long unk60;
	unsigned long long unk68;
	unsigned long long unk70;
	unsigned long long unk78;
	unsigned long long unk80;
	unsigned long long unk88;
	unsigned long long unk90;
	unsigned long long unk98;
	unsigned long long unka0;
	unsigned long long unka8;
	unsigned long long unkb0;
	unsigned long long unkb8;
	unsigned long long unkc0;
	unsigned long long unkc8;
	unsigned long long unkd0;
	unsigned long long unkd8;
	unsigned long long unke0;
	unsigned long long unke8;
	unsigned long long unkf0;
	unsigned long long unkf8;
	unsigned long long unk100;
	unsigned long long unk108;
	unsigned long long unk110;
	unsigned long long unk118;

protected:
	NiAVObject();
};

struct NiBound
{
	float center0;
	float center1;
	float center2;
	float radius;
};

template <class T> class NiPointer
{
public:
	T* m_pObject;
};

class BSGeometry : public NiAVObject
{
public:
	BSGeometry();

	NiBound kModelBound;  // 120
	NiPointer<NiRefObject> spProperties[2];  // 130
	NiPointer<NiRefObject> spSkinInstance;  // 140
	void* pRendererData;  // 148
	unsigned long long uiVertexDesc;  // 150
	unsigned char ucType;  // 158
	bool bRegistered;  // 159
};

BSGeometry::BSGeometry()
{
	kModelBound.center0 = DAT_145c08da0;
	kModelBound.center1 = DAT_145c08da4;
	kModelBound.center2 = DAT_145c08da8;
	float& radius = kModelBound.radius;
	radius = 0;
	spProperties[0].m_pObject = 0;
	NiRefObject*& second = spProperties[1].m_pObject;
	second = 0;
	spSkinInstance.m_pObject = 0;
	pRendererData = 0;
	uiVertexDesc = 0;
	ucType = 0;
	bRegistered = false;
	NiRefObject* p1 = spProperties[1].m_pObject;
	if (p1) {
		spProperties[1].m_pObject = 0;
		p1->DecRefCount();
	}
	NiRefObject* p0 = spProperties[0].m_pObject;
	if (p0) {
		spProperties[0].m_pObject = 0;
		p0->DecRefCount();
	}
}
}   // namespace f4m_141bb0bc0

// @f4 0x141bb0d20
namespace f4m_141bb0d20 {
// Stand-in for BSGeometry.
struct Geometry141bb0d20 {
    char pad000[0x108];
    uint64_t flags;      // 108
    char pad110[0x30];
    void* skinInstance;  // 140

    void FUN_141bb0d20(bool* first, bool* second, bool* third);
};
// NiAVObject's implementation of this slot.
void FUN_141ba3dc0(Geometry141bb0d20* object, bool* first, bool* second, bool* third);

// src: RTTI - BSGeometry, virtual function slot 47: the base behaviour, then for skinned geometry set flag bits
// 4 and 2, *first = true and *third = false.
void Geometry141bb0d20::FUN_141bb0d20(bool* first, bool* second, bool* third)
{
    FUN_141ba3dc0(this, first, second, third);
    if (skinInstance != NULL)
    {
        flags |= 4;
        *first = true;
        flags |= 2;
        *third = false;
    }
}
}   // namespace f4m_141bb0d20

// @f4 0x141bb0d80
namespace f4m_141bb0d80 {
struct ParticleTraversal {
    char base[0x10];
    uint32_t flags;
    uint32_t count;
};

struct ParticleProperty {
    char base[0x30];
    uint64_t flags;
};

class ParticleObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Traverse(ParticleTraversal* traversal);

    char base[0x130];
    ParticleProperty* property;
};

extern void FUN_141ba3ea0(ParticleObject*, ParticleTraversal*);

void FUN_141bb0d80(ParticleObject* object, ParticleTraversal* traversal)
{
    ++traversal->count;
    FUN_141ba3ea0(object, traversal);

    if (traversal->flags & 1)
        object->Traverse(traversal);

    ParticleProperty* property = object->property;
    if (property && (property->flags & (UINT64_C(1) << 62)) > 0)
        traversal->flags |= 0x200000;
}
}   // namespace f4m_141bb0d80

// @f4 0x141bb0df0
namespace f4m_141bb0df0 {
// src: PC_PDB_2019 0x141bb0df0
// Partial layouts; virtual declarations preserve the inherited slot order.
class NiCamera;
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T mask) const { return (Flags & mask) != 0; }
    T Flags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
    unsigned char nameControllersAndExtraData[0x18];
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    unsigned char parentThroughCollisionObject[0xe0];
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    unsigned char userDataThroughLODLevels[0x10];
};

class NiProperty : public NiObjectNET {};
class NiShadeProperty : public NiProperty {};
class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { BSSP_FLAG_EFFECT_LIGHTING = 62 };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateSelectedDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    unsigned char modelBound[0x10];
    NiPointer<NiProperty> spProperties[2];
};

void BSGeometry::UpdateSelectedDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    ++UpdateData.RenderObjects;
    NiAVObject::UpdateSelectedDownwardPass(UpdateData, uFlags);
    if (m_uFlags.GetBit(8))
        UpdatePropertyControllers(UpdateData);

    BSShaderProperty* shader = static_cast<BSShaderProperty*>(spProperties[1].m_pObject);
    if (shader && (shader->ulFlags & (uint64_t(1) << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace f4m_141bb0df0

// @f4 0x141bb0e60
namespace f4m_141bb0e60 {
// src: PC_PDB_2019 0x141bb0e60
// Partial layouts; virtual declarations preserve the inherited slot order.
class NiCamera;
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class PerformOpFunc;
class NiAlphaProperty;
class BSFixedString;
class NiCullingProcess;

class NiUpdateData {
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

template <class T, class Owner>
class NiTFlags {
public:
    bool GetBit(T mask) const { return (Flags & mask) != 0; }
    T Flags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI();
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
    uint64_t field10,field18,field20;
};

class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70; uint64_t field78; uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fielda0; uint64_t fielda8; uint64_t fieldb0; uint64_t fieldb8; uint64_t fieldc0; uint64_t fieldc8; uint64_t fieldd0; uint64_t fieldd8; uint64_t fielde0; uint64_t fielde8; uint64_t fieldf0; uint64_t fieldf8; uint64_t field100;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t field110,field118;
};

class NiProperty : public NiObjectNET {};
class NiShadeProperty : public NiProperty {};
class BSShaderProperty : public NiShadeProperty {
public:
    enum EShaderPropertyFlag { BSSP_FLAG_EFFECT_LIGHTING = 62 };
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
};

class BSGeometry : public NiAVObject {
public:
    virtual void UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    struct Bound {float x,y,z,radius;} modelBound;
    NiPointer<NiProperty> spProperties[2];
};

void BSGeometry::UpdateRigidDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags)
{
    ++UpdateData.RenderObjects;
    NiAVObject::UpdateSelectedDownwardPass(UpdateData, uFlags);
    if (m_uFlags.GetBit(8))
        UpdatePropertyControllers(UpdateData);

    BSShaderProperty* shader = static_cast<BSShaderProperty*>(spProperties[1].m_pObject);
    if (shader && (shader->ulFlags & (uint64_t(1) << BSShaderProperty::BSSP_FLAG_EFFECT_LIGHTING)) > 0)
        UpdateData.Flags |= 0x200000;
}
}   // namespace f4m_141bb0e60

// @f4 0x141bb0ed0
namespace f4m_141bb0ed0 {
struct Object;
class Type1_138;
class Type2_130;

struct Object
{
	char pad00[0x108];
	unsigned __int64 u108;
	char pad110[0x20];
	Type2_130* p130;
	Type1_138* p138;
};

class Type1_138
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	char pad08[0x10];
	unsigned __int64 u18;
};

class Type2_130
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41(unsigned __int64);
	char pad08[0x10];
	unsigned __int64 u18;
};



void FUN_141bb0ed0(Object* apThis, unsigned __int64 auiArg1)
{
	if (((unsigned char)(apThis->u108 >> 0x2e) & 1))
	{
	Type1_138* v0 = apThis->p138;
	if (v0)
	{
	if (v0->u18)
	{
	v0->V41();
	}
	}
	Type2_130* v1 = apThis->p130;
	if (v1)
	{
	if (v1->u18)
	{
	v1->V41(auiArg1);
	}
	}
	}
}
}   // namespace f4m_141bb0ed0
