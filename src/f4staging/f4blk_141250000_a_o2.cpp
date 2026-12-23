// src/f4staging/f4blk_141250000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x14125a0b0
namespace f4m_14125a0b0 {
void FUN_142114350(void* element);

struct Element24_14125a0b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ElementTable_14125a0b0
{
    Element24_14125a0b0* items;
};

void FUN_14125a0b0(ElementTable_14125a0b0* table, uint32_t index, uint32_t count)
{
    Element24_14125a0b0* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_142114350(item);
        ++item;
    }
}
}   // namespace f4m_14125a0b0

// @f4 0x14125a100
namespace f4m_14125a100 {
inline NiPoint3 operator-(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x - b.x, a.y - b.y, a.z - b.z };
    return result;
}

inline NiPoint3 operator*(const NiPoint3& value, float factor)
{
    NiPoint3 result = { value.x * factor, value.y * factor, value.z * factor };
    return result;
}

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b)
{
    NiPoint3 result = { a.x + b.x, a.y + b.y, a.z + b.z };
    return result;
}

extern "C" float FUN_14125a1c0();

namespace
{
class LocationRotationInterpolator
{
public:
    void GetLocation(NiPoint3& arLocation);

    NiPoint3 start;
    NiPoint3 end;
};

// src: PC_PDB_2019 0x14125a100
void LocationRotationInterpolator::GetLocation(NiPoint3& arLocation)
{
    const NiPoint3 delta = end - start;
    const float factor = FUN_14125a1c0();
    arLocation = start + delta * factor;
}
}
}   // namespace f4m_14125a100

// @f4 0x14125a190
namespace f4m_14125a190 {
// A value that moves between two ends as a progress goes from 0 to 1 (its ends at +0x38 and +0x3C).
struct Interpolator_14125a190
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	float m_start;
	float m_end;

	float FUN_14125a1c0();
	float FUN_14125a190();
};

// The value at the present progress: start + (end - start) * progress.
float Interpolator_14125a190::FUN_14125a190()
{
	float progress = FUN_14125a1c0();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace f4m_14125a190

// @f4 0x14125a2b0
namespace f4m_14125a2b0 {
struct RotationQuat_14125a2b0
{
    float w;
    float x;
    float y;
    float z;
};

struct Interp_14125a2b0
{
    uint8_t unk00[0x18];
    RotationQuat_14125a2b0 rotations[2];
};

float FUN_14125a1c0(Interp_14125a2b0* interpolator);
void FUN_141ba8c10(RotationQuat_14125a2b0* result, float percent, RotationQuat_14125a2b0* from, RotationQuat_14125a2b0* to);

// Interpolates the rotation between the two stored quaternions, at the fraction FUN_14125a1c0 returns.
void FUN_14125a2b0(Interp_14125a2b0* self, RotationQuat_14125a2b0* out)
{
    FUN_141ba8c10(out, FUN_14125a1c0(self), &self->rotations[0], &self->rotations[1]);
}
}   // namespace f4m_14125a2b0

// @f4 0x14125a2f0
namespace f4m_14125a2f0 {
// A value that moves between two ends as a progress goes from 0 to 1.
struct Interpolator
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	float m_start;
	float m_end;

	float FUN_14125a1c0();
	float FUN_14125a2f0();
};

// The value at the present progress: start + (end - start) * progress.
float Interpolator::FUN_14125a2f0()
{
	float progress = FUN_14125a1c0();
	return (m_end - m_start) * progress + m_start;
}
}   // namespace f4m_14125a2f0

// @f4 0x14125a350
namespace f4m_14125a350 {
struct LS { volatile long v; };
extern LS DAT_145adb2ec;
extern "C" {
    extern int DAT_145adb3f0;
    extern char DAT_145adb2f0;
    extern char DAT_142bf08f0;
    void FUN_141b6ef50(void*);
    void FUN_142936bcc(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* FUN_14125a350();
};

void* Factory::FUN_14125a350()
{
    long state = DAT_145adb2ec.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&DAT_145adb2ec.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = DAT_145adb2ec.v;
                if (state != 1) break;
            }
        }
    }
    int flags = DAT_145adb3f0;
    void* obj = &DAT_145adb2f0;
    if (!(flags & 1)) {
        flags |= 1;
        DAT_145adb3f0 = flags;
        FUN_141b6ef50(obj);
        FUN_142936bcc(&DAT_142bf08f0);
    }
    if (state == 0) {
        _mm_mfence();
        DAT_145adb2ec.v = 2;
    }
    return obj;
}
}   // namespace f4m_14125a350

// @f4 0x14125a410
namespace f4m_14125a410 {
extern int DAT_145adb2d8;
extern unsigned char DAT_145adb2d0[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf04d0();

void* FUN_14125a410()
{
    if ((DAT_145adb2d8 & 1) == 0)
    {
        DAT_145adb2d8 = DAT_145adb2d8 | 1;
        FUN_141b41d40(DAT_145adb2d0, "NextPage");
        FUN_142936bcc(FUN_142bf04d0);
    }
    return DAT_145adb2d0;
}
}   // namespace f4m_14125a410

// @f4 0x14125a470
namespace f4m_14125a470 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_145adb2e8;
extern Obj DAT_145adb2e0;
extern void* DAT_142bf04e0;
void FUN_141b41d40(Obj* obj, const char* name);
void FUN_142936bcc(void* reg);
// Returns the singleton, constructing it on first use.
Obj* FUN_14125a470()
{
    if (!(DAT_145adb2e8 & 1)) {
        DAT_145adb2e8 |= 1;
        FUN_141b41d40(&DAT_145adb2e0, "PrevPage");
        FUN_142936bcc(&DAT_142bf04e0);
    }
    return &DAT_145adb2e0;
}
}   // namespace f4m_14125a470

// @f4 0x14125a4e0
namespace f4m_14125a4e0 {
struct Int3_14125a4e0 {
    uint32_t x;      
    uint32_t y;      
    uint32_t z;      
};

union FloatBits_14125a4e0 {
    float value;     
    uint32_t bits;   
};

struct Vector4_14125a4e0 {
    FloatBits_14125a4e0 x;   
    FloatBits_14125a4e0 y;   
    FloatBits_14125a4e0 z;   
    FloatBits_14125a4e0 w;   
    float Dot(const Vector4_14125a4e0& q) const { return x.value * q.x.value + y.value * q.y.value + z.value * q.z.value + w.value * q.w.value; }
};

struct State_14125a4e0 {
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
    uint32_t unk14;              
    Vector4_14125a4e0 direction; 
    Vector4_14125a4e0 opposite;  
    float unk38;                 
    float unk3c;                 
    float unk40;                 
    float unk44;                 
    uint32_t unk48;              
    float unk4c;                 
    float unk50;                 
    bool unk54;                  
};

extern uint64_t DAT_145b5b6d8;

void FUN_141ba94c0(Vector4_14125a4e0* out, const Int3_14125a4e0* in);
Vector4_14125a4e0* FUN_141ba8bc0(Vector4_14125a4e0* value, Vector4_14125a4e0* scratch);

void FUN_14125a4e0(State_14125a4e0* state,
                               const Int3_14125a4e0* sourceA,
                               const Int3_14125a4e0* sourceB,
                               const Int3_14125a4e0* sourceC,
                               const Int3_14125a4e0* sourceD,
                               float value1, float value2,
                               float value3, float value4,
                               uint32_t value5, float value6)
{
    state->unk00 = sourceA->x;
    state->unk04 = sourceA->y;
    state->unk08 = sourceA->z;
    FUN_141ba94c0(&state->direction, sourceB);

    state->unk0c = sourceC->x;
    state->unk10 = sourceC->y;
    state->unk14 = sourceC->z;
    FUN_141ba94c0(&state->opposite, sourceD);

    float dot = state->opposite.Dot(state->direction);
    if (!(dot >= 0.0f)) {
        Vector4_14125a4e0 scratch;
        Vector4_14125a4e0* result = FUN_141ba8bc0(&state->opposite, &scratch);
        state->opposite.x.bits = result->x.bits;
        state->opposite.y.bits = result->y.bits;
        state->opposite.z.bits = result->z.bits;
        state->opposite.w.bits = result->w.bits;
    }

    state->unk38 = value1;
    state->unk3c = value2;
    state->unk40 = value3;
    state->unk48 = value5;
    state->unk54 = false;
    state->unk4c = value6;
    state->unk44 = value4;
    state->unk50 = (float)DAT_145b5b6d8;
}
}   // namespace f4m_14125a4e0

// @f4 0x14125a680
namespace f4m_14125a680 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14125a680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14125a680

// @f4 0x14125a6d0
namespace f4m_14125a6d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14125a6d0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14125a6d0
