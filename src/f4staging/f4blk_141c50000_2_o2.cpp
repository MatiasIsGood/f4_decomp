// src/f4staging/f4blk_141c50000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x141c520f0
namespace f4m_141c520f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2de90();

void FUN_141c520f0(void)
{
    FUN_141c2de90();
    return;
}
}   // namespace f4m_141c520f0

// @f4 0x141c52100
namespace f4m_141c52100 {
// FUN_141c52100: resets a keyed value: time -1 and all four components zero. Returns it.

struct Float4Value
{
    void FUN_141ba8a70(float a_x, float a_y, float a_z, float a_w);

    float x;
    float y;
    float z;
    float w;
};

struct TimedFloat4
{
    TimedFloat4* FUN_141c52100();

    float time;
    Float4Value value;
};

TimedFloat4* TimedFloat4::FUN_141c52100()
{
    time = -1.0f;
    value.FUN_141ba8a70(0.0f, 0.0f, 0.0f, 0.0f);
    return this;
}
}   // namespace f4m_141c52100

// @f4 0x141c52130
namespace f4m_141c52130 {
extern int DAT_145c0bcb4;
int FUN_141c51a50(void*);

void* FUN_141c52130(void* apArg1)
{
    DAT_145c0bcb4 = FUN_141c51a50(apArg1);
    return apArg1;
}
}   // namespace f4m_141c52130

// @f4 0x141c52160
namespace f4m_141c52160 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c52160(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c52160

// @f4 0x141c521f0
namespace f4m_141c521f0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c2de10();

void FUN_141c521f0(void)
{
    FUN_141c2de10();
    return;
}
}   // namespace f4m_141c521f0

// @f4 0x141c52200
namespace f4m_141c52200 {
// Forward declarations for callee functions // src: PDB 1.10.155
__int64 FUN_141c52340(void); // NiTCBFloatKey::CreateFromStream
__int64 FUN_141c52520(void); // NiTCBFloatKey::SaveToStream
__int64 FUN_141c52670(void); // NiTCBFloatKey::Copy
__int64 FUN_141c526a0(void); // NiTCBFloatKey::CreateArray
__int64 FUN_141c52740(void); // NiTCBFloatKey::DeleteArray
__int64 FUN_141c52970(void); // NiTCBFloatKey::Interpolate
__int64 FUN_141c529b0(void); // NiTCBFloatKey::Equal
__int64 FUN_141c52a30(void); // NiTCBFloatKey::FillDerivedVals
__int64 FUN_141c527a0(void); // NiTCBFloatKey::Insert

// Globals from DECLS.txt
extern unsigned __int64 DAT_145c0aa78;
extern unsigned __int64 DAT_145c0ab98;
extern unsigned __int64 DAT_145c0acb8;
extern unsigned __int64 DAT_145c0add8;
extern unsigned __int64 DAT_145c0aef8;
extern unsigned __int64 DAT_145c0b018;
extern unsigned __int64 DAT_145c0b138;
extern unsigned __int64 DAT_145c0b258;
extern unsigned __int64 DAT_145c0b378;
extern unsigned __int64 DAT_145c0b498;
extern unsigned __int64 DAT_145c0b5b8;
extern unsigned __int64 DAT_145c0b6d8;
extern unsigned char DAT_145c0b7e3;
extern unsigned char DAT_145c0bcc9;

// NiTCBFloatKey::RegisterLoader // src: PDB 1.10.155
__int64 FUN_141c52200(void)
{
    if (DAT_145c0bcc9)
        return 0;
    DAT_145c0bcc9 = 1;
    DAT_145c0aa78 = (__int64)FUN_141c52340;
    DAT_145c0b7e3 = 28;
    DAT_145c0b5b8 = (__int64)FUN_141c52520;
    DAT_145c0ab98 = 0;
    DAT_145c0b138 = (__int64)FUN_141c52670;
    DAT_145c0add8 = 0;
    DAT_145c0b258 = (__int64)FUN_141c526a0;
    DAT_145c0aef8 = 0;
    DAT_145c0b378 = (__int64)FUN_141c52740;
    DAT_145c0acb8 = (__int64)FUN_141c52970;
    DAT_145c0b018 = (__int64)FUN_141c529b0;
    DAT_145c0b6d8 = (__int64)FUN_141c52a30;
    DAT_145c0b498 = (__int64)FUN_141c527a0;
    return 1;
}
}   // namespace f4m_141c52200

// @f4 0x141c522c0
namespace f4m_141c522c0 {
// Callback tables filled in for every (row, slot) pair.  src: reasoned name
extern "C" uint64_t DAT_145c0ab80[];
extern "C" uint64_t DAT_145c0aca0[];
extern "C" uint64_t DAT_145c0adc0[];
extern "C" uint64_t DAT_145c0aee0[];
extern "C" uint64_t DAT_145c0b000[];
extern "C" uint64_t DAT_145c0b480[];
extern "C" uint64_t DAT_145c0b6c0[];

extern "C" void FUN_141c527a0();
extern "C" void FUN_141c52970();
extern "C" void FUN_141c529b0();
extern "C" void FUN_141c52a30();

// Installs the four callbacks and clears the matching state slots for one entry.
// src: reasoned name
extern "C" void FUN_141c522c0(int row, int slot)
{
    int64_t index = (int64_t)row * 6 + (int64_t)slot;

    DAT_145c0aca0[index] = (uint64_t)&FUN_141c52970;
    DAT_145c0ab80[index] = 0;
    DAT_145c0b000[index] = (uint64_t)&FUN_141c529b0;
    DAT_145c0adc0[index] = 0;
    DAT_145c0b6c0[index] = (uint64_t)&FUN_141c52a30;
    DAT_145c0aee0[index] = 0;
    DAT_145c0b480[index] = (uint64_t)&FUN_141c527a0;
}
}   // namespace f4m_141c522c0

// @f4 0x141c52490
namespace f4m_141c52490 {
// LoadBinary-style loader: base class data, then three 4-byte values.

struct NiBinaryStream
{
	virtual void v00();
	virtual void v01();
	virtual void v02();
	virtual void v03();
	virtual void v04();
	virtual size_t DoRead(void* buffer, size_t bytes);
	size_t absolutePos;
};

struct NiStream
{
	char pad000[0x200];
	uint32_t fileVersion;  // +0x200
	char pad204[0x398 - 0x204];
	NiBinaryStream* istr;  // +0x398
};

inline void StreamRead(NiStream* stream, void* value, size_t bytes)
{
	NiBinaryStream* s = stream->istr;
	s->absolutePos += s->DoRead(value, bytes);
}

void FUN_141bb9fe0(NiStream* stream);
void FUN_141b8f960(NiPoint3* point, NiStream* stream);
struct Emitter_141c52490
{
	char pad00[0x8];
	float width;   // +0x8
	float height;  // +0xC
	float depth;   // +0x10
};

void FUN_141c2d0b0(Emitter_141c52490* self, NiStream* stream);

void FUN_141c52490(Emitter_141c52490* self, NiStream* stream)
{
	FUN_141c2d0b0(self, stream);
	StreamRead(stream, &self->width, 4);
	StreamRead(stream, &self->height, 4);
	StreamRead(stream, &self->depth, 4);
}
}   // namespace f4m_141c52490

// @f4 0x141c52520
namespace f4m_141c52520 {
// Helper that serializes the first two words of one record.
void FUN_141c2d110(void* owner, void* record);

struct Record {
    uint32_t word00;
    uint32_t word04;
    uint32_t word08;
    uint32_t word0C;
    uint32_t word10;
    uint32_t word14;
    uint32_t word18;
};

// A sink with a fixed vtable; slot 6 appends a block of bytes.
struct Stream {
    virtual void unused0() {}
    virtual void unused1() {}
    virtual void unused2() {}
    virtual void unused3() {}
    virtual void unused4() {}
    virtual void unused5() {}
    virtual uint64_t append(const void* data, uint64_t size) { return size; }
    uint64_t written;
};

struct Owner {
    uint8_t precedingFields[0x3a0];
    Stream* stream;
};

void FUN_141c52520(Owner* owner, Record* records, uint32_t count)
{
    if (count == 0)
        return;

    uint64_t remaining = count;
    Record* record = records;
    do {
        FUN_141c2d110(owner, record);

        Stream* stream = owner->stream;
        stream->written += stream->append(&record->word08, 4);

        stream = owner->stream;
        stream->written += stream->append(&record->word0C, 4);

        stream = owner->stream;
        stream->written += stream->append(&record->word10, 4);

        ++record;
        --remaining;
    } while (remaining != 0);
}
}   // namespace f4m_141c52520

// @f4 0x141c525e0
namespace f4m_141c525e0 {
uint64_t FUN_141c2d110();
class DispatchInterface141c525e0_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c525e0_4f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface141c525e0_6d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t FUN_141c525e0(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2d110();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c525e0_31*>(value2)->Invoke(arg2 + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value2 + 0x8) = (*reinterpret_cast<const uint64_t*>(value2 + 0x8) + callResult2);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface141c525e0_4f*>(value6)->Invoke(arg2 + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value6 + 0x8) = (*reinterpret_cast<const uint64_t*>(value6 + 0x8) + callResult3);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface141c525e0_6d*>(value10)->Invoke(arg2 + 0x10, 4);
    *reinterpret_cast<uint64_t*>(value10 + 0x8) = (*reinterpret_cast<const uint64_t*>(value10 + 0x8) + callResult4);
    return callResult4;
}
}   // namespace f4m_141c525e0

// @f4 0x141c52670
namespace f4m_141c52670 {
// Same code as 0x142433c40 (matched). Original name unknown.

struct DataBlock7
{
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0c;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
};

extern "C" void FUN_141c52670(DataBlock7* dest, DataBlock7* src)
{
    dest->field00 = src->field00;
    dest->field04 = src->field04;
    dest->field08 = src->field08;
    dest->field0c = src->field0c;
    dest->field10 = src->field10;
    dest->field14 = src->field14;
    dest->field18 = src->field18;
}
}   // namespace f4m_141c52670

// @f4 0x141c52740
namespace f4m_141c52740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141c52740(void* apArg1)
{
    if (apArg1 != 0)
    {
        void* rbx = reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) - 4);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, rbx, 0);
    }
}
}   // namespace f4m_141c52740

// @f4 0x141c52970
namespace f4m_141c52970 {
struct BlendInputA {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    float f18;
};

struct BlendInputB {
    int unk00;
    float f04;
    int unk08;
    int unk0c;
    int unk10;
    float f14;
};

float FUN_141c56d30(float a, float b, float c, float d, float e);

// Packs fields of two inputs with a pass-through scalar and stores the result.
void FUN_141c52970(float value, const BlendInputA* a, const BlendInputB* b, float* out) {
    const float b14 = b->f14;
    const float b4 = b->f04;
    const float a4 = a->f04;
    const float a18 = a->f18;
    *out = FUN_141c56d30(value, a4, a18, b4, b14);
}
}   // namespace f4m_141c52970

// @f4 0x141c52a30
namespace f4m_141c52a30 {
class NiAnimationKey {
protected:
    float time;
};

class NiFloatKey : public NiAnimationKey {
protected:
    float value;
};

class NiTCBFloatKey : public NiFloatKey {
protected:
    static void FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char keySize);
    static void CalculateDVals(NiTCBFloatKey& key, float previousValue, float nextValue, float previousInterval,
                               float nextInterval);

private:
    float tension;
    float continuity;
    float bias;
    float incomingTangent;
    float outgoingTangent;
};

// src: PC_PDB_2019 0x141c52a30
void NiTCBFloatKey::FillDerivedVals(NiAnimationKey* animationKeys, unsigned int keyCount, unsigned char)
{
    if (keyCount < 2)
        return;

    NiTCBFloatKey* keys = static_cast<NiTCBFloatKey*>(animationKeys);
    CalculateDVals(keys[0], 2.0f * keys[0].value - keys[1].value, keys[1].value, 1.0f, 1.0f);

    const unsigned int last = keyCount - 1;
    for (unsigned int index = 1; index < last; ++index) {
        CalculateDVals(keys[index], keys[index - 1].value, keys[index + 1].value,
                       keys[index].time - keys[index - 1].time, keys[index + 1].time - keys[index].time);
    }

    const unsigned int previous = keyCount - 2;
    CalculateDVals(keys[last], keys[previous].value, keys[last].value * 2.0f - keys[previous].value, 1.0f, 1.0f);
}
}   // namespace f4m_141c52a30

// @f4 0x141c52b40
namespace f4m_141c52b40 {
// src: PC_PDB_2019 0x141c52b40 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (member)
class NiAnimationKey
{
public:
    float m_fTime;
};

// src: PDB 1.10.155 (base, member, GetValue)
class NiFloatKey : public NiAnimationKey
{
public:
    float GetValue() const { return m_fValue; }

    float m_fValue;
};

// src: PDB 1.10.155 (base, members, accessors, CalculateDVals and its parameters)
class NiTCBFloatKey : public NiFloatKey
{
public:
    float GetTension() const { return m_fTension; }
    float GetContinuity() const { return m_fContinuity; }
    float GetBias() const { return m_fBias; }

    float m_fTension;
    float m_fContinuity;
    float m_fBias;
    float m_fDS;
    float m_fDD;

protected:
    static void CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen, float fNextLen);
};

// The key's outgoing and incoming tangents from the values of its neighbours: the differences to the previous and the
// next value, weighted by tension, continuity and bias, then scaled by the lengths of the time spans on either side
// relative to their mean.
void NiTCBFloatKey::CalculateDVals(NiTCBFloatKey& result, float fValSub1, float fValPlus1, float fPreLen,
                                   float fNextLen)
{
    float fromPrevious = result.GetValue() - fValSub1;
    float toNext = fValPlus1 - result.GetValue();

    float continuityMore = 1.0f + result.GetContinuity();
    float continuityLess = 1.0f - result.GetContinuity();
    float biasMore = 1.0f + result.GetBias();
    float biasLess = 1.0f - result.GetBias();
    float halfTension = 0.5f * (1.0f - result.GetTension());
    float tensionMore = halfTension * continuityMore;
    float tensionLess = halfTension * continuityLess;

    result.m_fDS = (tensionLess * biasMore) * fromPrevious + (tensionMore * biasLess) * toNext;
    result.m_fDD = (tensionMore * biasMore) * fromPrevious + (tensionLess * biasLess) * toNext;

    // scaled for the time spans on either side
    float scale = 2.0f / (fPreLen + fNextLen);
    result.m_fDS *= fPreLen * scale;
    result.m_fDD *= fNextLen * scale;
}
}   // namespace f4m_141c52b40

// @f4 0x141c52c60
namespace f4m_141c52c60 {
// FUN_141c52c60: refreshes the cached global value from the given object and returns it.

extern unsigned int DAT_145c0bcc4;

struct CachedSource
{
    CachedSource* FUN_141c52c60();
    unsigned int FUN_141c52200();
};

CachedSource* CachedSource::FUN_141c52c60()
{
    DAT_145c0bcc4 = FUN_141c52200();
    return this;
}
}   // namespace f4m_141c52c60

// @f4 0x141c52c90
namespace f4m_141c52c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141c52c90(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 2) != 0)
    {
        if ((apArg2 & 1) != 0)
        {
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, (void*)((uintptr_t)apArg1 - 4), 0);
        }
        return (void*)((uintptr_t)apArg1 - 4);
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c52c90

// @f4 0x141c52d50
namespace f4m_141c52d50 {
typedef void (*Handler)();

extern char DAT_145c0bcd1;
extern char DAT_145c0b7e9;
extern Handler DAT_145c0aaa8;
extern Handler DAT_145c0b5e8;
extern Handler DAT_145c0b168;
extern Handler DAT_145c0b288;
extern Handler DAT_145c0b3a8;
extern Handler DAT_145c0abc8;
extern Handler DAT_145c0ace8;
extern Handler DAT_145c0ae08;
extern Handler DAT_145c0af28;
extern Handler DAT_145c0b048;
extern Handler DAT_145c0b708;
extern Handler DAT_145c0b4c8;

void FUN_141c52eb0();
void FUN_141c53090();
void DAT_141c531e0();
void FUN_141c53260();
void FUN_141c53300();
void FUN_141c53550();
void DAT_141c53780();
void FUN_141c53800();
void FUN_141c538a0();
void FUN_141c53920();
void FUN_141c53a20();
void FUN_141c53360();

int FUN_141c52d50()
{
    if (DAT_145c0bcd1) {
        return 0;
    }
    DAT_145c0bcd1 = 1;
    DAT_145c0b7e9 = 0x4c;
    DAT_145c0aaa8 = FUN_141c52eb0;
    DAT_145c0b5e8 = FUN_141c53090;
    DAT_145c0b168 = DAT_141c531e0;
    DAT_145c0b288 = FUN_141c53260;
    DAT_145c0b3a8 = FUN_141c53300;
    DAT_145c0abc8 = FUN_141c53550;
    DAT_145c0ace8 = DAT_141c53780;
    DAT_145c0ae08 = FUN_141c53800;
    DAT_145c0af28 = FUN_141c538a0;
    DAT_145c0b048 = FUN_141c53920;
    DAT_145c0b708 = FUN_141c53a20;
    DAT_145c0b4c8 = FUN_141c53360;
    return 1;
}
}   // namespace f4m_141c52d50

// @f4 0x141c52e20
namespace f4m_141c52e20 {
extern void* DAT_145c0ab80[];
extern void* DAT_145c0aca0[];
extern char DAT_141c53780[];
extern void* DAT_145c0adc0[];
extern void* DAT_145c0aee0[];
extern void* DAT_145c0b000[];
extern void* DAT_145c0b6c0[];
extern void* DAT_145c0b480[];
void FUN_141c53550();
void FUN_141c53800();
void FUN_141c538a0();
void FUN_141c53920();
void FUN_141c53a20();
void FUN_141c53360();

void FUN_141c52e20(unsigned int auiArg0, unsigned int auiArg1)
{
	DAT_145c0ab80[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c53550;
	DAT_145c0aca0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = DAT_141c53780;
	DAT_145c0adc0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c53800;
	DAT_145c0aee0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c538a0;
	DAT_145c0b000[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c53920;
	DAT_145c0b6c0[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c53a20;
	DAT_145c0b480[(int)((unsigned int)auiArg1) + (((int)((unsigned int)auiArg0) * 3) * 2)] = (void*)FUN_141c53360;
}
}   // namespace f4m_141c52e20
