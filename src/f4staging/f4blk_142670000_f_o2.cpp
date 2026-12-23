// src/f4staging/f4blk_142670000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <thr/xtimec.h>
#include <random>
#include <stdint.h>
#include <stdexcept>
#include <new>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>

// @f4 0x14267f160
namespace f4m_14267f160 {
// Global timing settings; only the fields read here are named.
struct TimingSettings
{
    uint8_t headerData[0x1a7f8];
    bool enabled;              // 0x1a7f8
    uint8_t pad[7];
    double firstThreshold;     // 0x1a800
    double secondThreshold;    // 0x1a808
};

// Object whose timing state is refreshed.
struct TimedObject
{
    uint8_t headerData[0x215c8];
    bool firstReached;   // 0x215c8
    bool secondReached;  // 0x215c9
    uint8_t pad[6];
    long long deadline;  // 0x215d0
};

extern TimingSettings* DAT_1466a3978;

bool FUN_14267f1e0(double threshold);
long long FUN_14267f4e0();

// Re-evaluates both thresholds; when only the second is reached, schedules the next deadline.
void FUN_14267f160(TimedObject* object)
{
    if (DAT_1466a3978->enabled)
    {
        object->firstReached = FUN_14267f1e0(DAT_1466a3978->firstThreshold);
        if (!object->firstReached)
        {
            object->secondReached = FUN_14267f1e0(DAT_1466a3978->secondThreshold);
            if (object->secondReached)
                object->deadline = FUN_14267f4e0() * 10000 + _Xtime_get_ticks();
        }
    }
}
}   // namespace f4m_14267f160

// @f4 0x14267f1e0
namespace f4m_14267f1e0 {
// FUN_14267f1e0  // src: reasoned

extern "C" double DAT_142d20df0;
extern "C" double DAT_142c5ac18;
extern "C" double DAT_1438bb3f8;
extern "C" double DAT_1438bb400;

bool FUN_14267f1e0(double x)
{
    unsigned int r = std::_Random_device();
    double denom = DAT_142d20df0 - 0.0 + DAT_142c5ac18;
    double value = (double)r / denom * (DAT_1438bb400 - DAT_1438bb3f8) + DAT_1438bb3f8;
    return x >= value;
}
}   // namespace f4m_14267f1e0

// @f4 0x14267f480
namespace f4m_14267f480 {
// bnet::BaseHttpRequest virtual slot 5: returns an empty C string.
const char* FUN_14267f480()
{
    return "";
}
}   // namespace f4m_14267f480

// @f4 0x14267f490
namespace f4m_14267f490 {
// Returns its argument unchanged.
void* FUN_14267f490(void* object)
{
    return object;
}
}   // namespace f4m_14267f490

// @f4 0x14267f4a0
namespace f4m_14267f4a0 {
// Returns its argument unchanged.
void* FUN_14267f4a0(void* object)
{
    return object;
}
}   // namespace f4m_14267f4a0

// @f4 0x14267f4b0
namespace f4m_14267f4b0 {
// Returns its argument unchanged.
void* FUN_14267f4b0(void* object)
{
    return object;
}
}   // namespace f4m_14267f4b0

// @f4 0x14267f4c0
namespace f4m_14267f4c0 {
// Returns its argument unchanged.
void* FUN_14267f4c0(void* object)
{
    return object;
}
}   // namespace f4m_14267f4c0

// @f4 0x14267f4d0
namespace f4m_14267f4d0 {
struct Obj { char m_pad[1]; };
Obj* FUN_14267f4d0(Obj* self) { return (Obj*)((char*)self + 0x1a810); }
}   // namespace f4m_14267f4d0

// @f4 0x14267f4e0
namespace f4m_14267f4e0 {
namespace std {
    __declspec(dllimport) unsigned int _Random_device();
}

extern double DAT_142d20df0;
extern double DAT_142d20220;
extern double DAT_142c5ac18;

struct RandomState_14267f4e0 {
    uint8_t unk00[0x1a810];   
    double lowerBound;        
    double upperBound;        
};

extern RandomState_14267f4e0* DAT_1466a3978;

uint64_t FUN_14267f4e0()
{
    RandomState_14267f4e0* state = DAT_1466a3978;
    double low = state->lowerBound;
    double high = state->upperBound;
    unsigned int randomBits = std::_Random_device();
    double fraction = (double)randomBits;
    double divisor = DAT_142d20df0 - 0.0 + DAT_142c5ac18;
    double value = fraction / divisor * (high - low) + low;
    return (uint64_t)value;
}
}   // namespace f4m_14267f4e0

// @f4 0x14267f590
namespace f4m_14267f590 {
// FUN_14267f590: returns all-ones (-1) â€” an invalid/index sentinel.
// src: reasoned â€” `or rax,-1; ret` is the canonical 64-bit return of -1.
long long FUN_14267f590(void* self) {
    return -1;
}
}   // namespace f4m_14267f590

// @f4 0x14267f740
namespace f4m_14267f740 {
namespace FUN_142643c60
{
    struct BNetFixedString;
}

uint64_t FUN_14259b740(const char* apStr);
void FUN_142645630(FUN_142643c60::BNetFixedString* apStr, const char* apSrc, uint64_t auiLen);

namespace FUN_142643c60
{
    struct BNetHeapBuffer
    {
        char* pFirst;
        char* pLast;
        char* pEnd;

        BNetHeapBuffer()
            : pFirst(0)
            , pLast(0)
            , pEnd(0)
        {
        }
    };

    // The empty string, complete before the text is copied in.
    struct BNetStorage
    {
        BNetHeapBuffer m_heap;
        void* pAlloc;
        uint16_t usInline;

        BNetStorage()
            : pAlloc(0)
            , usInline(0)
        {
            m_heap.pLast = m_heap.pFirst;
        }
        ~BNetStorage();
    };

    struct BNetFixedString : BNetStorage
    {

        BNetFixedString()
        {
        }

        BNetFixedString(const char* apStr)
        {
            uint64_t uiLen = FUN_14259b740(apStr);
            FUN_142645630(this, apStr, uiLen + 1);
        }

        BNetFixedString(const BNetFixedString& arOther);
    };
}

class StringProvider
{
public:
    virtual ~StringProvider();
    virtual void VFunc1();
    virtual const FUN_142643c60::BNetFixedString& GetString(uint32_t auiId) const;
};

struct OptionValue
{
    uint8_t pad00[0x08];
    uint32_t uiId;
    bool bHasId;
    uint8_t pad0D[0x03];
    const char* pStrBegin;
    uint8_t pad18[0x08];
    const char* pStrEnd;
    uint8_t pad28[0x08];
    char szInline[0x80];
    bool bHasInline;
    uint8_t padB1[0xB7];
    StringProvider* pProvider;

    FUN_142643c60::BNetFixedString FUN_14267f740() const;
};

FUN_142643c60::BNetFixedString OptionValue::FUN_14267f740() const
{
    if (bHasInline)
    {
        const char* pStr = (pStrEnd - pStrBegin != 0) ? pStrBegin : szInline;
        return FUN_142643c60::BNetFixedString(pStr);
    }
    if (pProvider && bHasId)
    {
        return FUN_142643c60::BNetFixedString(pProvider->GetString(uiId));
    }
    return FUN_142643c60::BNetFixedString();
}
}   // namespace f4m_14267f740

// @f4 0x14267f810
namespace f4m_14267f810 {
struct Object;

struct Object
{
	char pad00[0x215c0];
	unsigned __int64 u215c0;
};

void FUN_14264bcb0(unsigned __int64);

void FUN_14267f810(Object* apThis)
{
	FUN_14264bcb0(apThis->u215c0);
}
}   // namespace f4m_14267f810

// @f4 0x14267f820
namespace f4m_14267f820 {
// FUN_14267f820: whether the 64-bit count at +0x448 is above zero.
// src: reasoned (name unknown)
struct Object_14267f820 {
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
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t count;  // 448

    bool FUN_14267f820();
};

bool Object_14267f820::FUN_14267f820()
{
    return count > 0;
}
}   // namespace f4m_14267f820

// @f4 0x14267f830
namespace f4m_14267f830 {
struct Obj {
    char m_pad_0x0[0x1f0];
    void* m_value;
};

bool FUN_14267f830(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14267f830

// @f4 0x14267f840
namespace f4m_14267f840 {
struct Obj {
    char m_pad_0x0[0x1b8];
    void* m_value;
};

bool FUN_14267f840(Obj* self) { return self->m_value != 0; }
}   // namespace f4m_14267f840

// @f4 0x14267f850
namespace f4m_14267f850 {
bool FUN_14267f850(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x470) != 0x6u;
}
}   // namespace f4m_14267f850

// @f4 0x14267f860
namespace f4m_14267f860 {
uint32_t FUN_14267f860(const void* self)
{
    return *reinterpret_cast<const uint8_t*>(static_cast<const unsigned char*>(self) + 0x1a7f8);
}
}   // namespace f4m_14267f860

// @f4 0x14267f870
namespace f4m_14267f870 {
// Does nothing (an empty override or callback).
void FUN_14267f870()
{
}
}   // namespace f4m_14267f870

// @f4 0x14267f880
namespace f4m_14267f880 {
extern "C" void FUN_1425ee650(int level, const char* message);
extern "C" void FUN_14267d240(void* self);
extern "C" uint64_t FUN_14267f5a0(void* self, int a);
extern "C" void* DAT_1465a22c8;
extern "C" int DAT_1438b09d4;
extern "C" int DAT_1438b09d8;

struct Cls_14267f880 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d[0xa3];
    uint8_t unk_b0;
    uint8_t unk_b1[0xb7];
    void* unk_168;
    uint8_t unk_170[8];
    uint8_t unk_178[0x18];
    uint64_t unk_190;
};

extern "C" uint64_t FUN_14267f880(Cls_14267f880* self, int a)
{
    void* provider = self->unk_168;
    if (provider != nullptr && self->unk0c != 0) {
        void** vtbl = *reinterpret_cast<void***>(provider);
        uint32_t r8d = self->unk08;
        return reinterpret_cast<uint64_t(*)(void*, int, uint32_t)>(vtbl[4])(provider, a, r8d);
    }
    if (self->unk_b0 == 0) {
        if (DAT_1465a22c8 != nullptr && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0) {
            FUN_1425ee650(5, "No connection provider or Url provided");
        }
        return 0x1000000000003ULL;
    }
    FUN_14267d240(self->unk_178);
    self->unk_190 = 0;
    FUN_14267f5a0(self, a);
    return self->unk_190;
}
}   // namespace f4m_14267f880

// @f4 0x14267fa60
namespace f4m_14267fa60 {
// A vector of pointers whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook_14267fa60)(unsigned long long a_size);
extern AllocateHook_14267fa60 DAT_1465a34b8;

struct PointerVector_14267fa60
{
	void** m_first;
	void** m_last;
	void** m_end;

	bool FUN_14267fa60(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity pointers (the vector starts empty); false when the capacity is zero.
bool PointerVector_14267fa60::FUN_14267fa60(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x1fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<void**>(DAT_1465a34b8(a_capacity * sizeof(void*)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace f4m_14267fa60

// @f4 0x14267fb40
namespace f4m_14267fb40 {
uint64_t FUN_1426cd230(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_14267fb40(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_1426cd230(arg1, 0, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_14267fb40

// @f4 0x14267fbd0
namespace f4m_14267fbd0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

typedef char Elem_14267fbd0;

struct DynArray_14267fbd0;
extern void FUN_14261e710(DynArray_14267fbd0* self, size_t count);
extern void FUN_14261e7a0(DynArray_14267fbd0* self, size_t count);

static inline void Construct_14267fbd0(Elem_14267fbd0* dst, const Elem_14267fbd0& src) { if (dst) *dst = src; }

struct DynArray_14267fbd0 {
    Elem_14267fbd0* m_first;
    Elem_14267fbd0* m_last;
    Elem_14267fbd0* m_end;
    size_t m_inlineSize;
    Elem_14267fbd0 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_14267fbd0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xffffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14261e710(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_14267fbd0& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_14267fbd0(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_14261e7a0(this, 1);
            }
            Construct_14267fbd0(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_14267fbd0

// @f4 0x14267fcb0
namespace f4m_14267fcb0 {
extern "C" void *FUN_1426cd230(void *a1, void *p, void *a2, unsigned int *out);
extern "C" void FUN_142680020(void *a3, void *r);

// src: reasoned name - resolves a position via the helper, then reports whether the second lookup found a slot.
bool LookupFoundSlot(void *a1, void *a2, void *a3)
{
    unsigned int local58 = 0;
    void *r = FUN_1426cd230(a1, 0, a2, &local58);
    FUN_142680020(a3, r);

    void *p = *(void **)a3;
    unsigned int local50 = 0;
    if (p == *(void **)((char *)a3 + 8))
        p = (char *)a3 + 0x20;

    FUN_1426cd230(a1, p, a2, &local50);
    return local50 != 0;
}
}   // namespace f4m_14267fcb0

// @f4 0x14267fd20
namespace f4m_14267fd20 {
extern "C" void FUN_14267ff70(void* obj, size_t count);
extern "C" bool FUN_1426cd6e0(void* obj, void* data, size_t size, size_t flags);

struct BufferBlock
{
    void* data;
    void* pad08;
    void* end;
    void* pad18;
    void* inlineData;
};

bool FUN_14267fd20(void* obj, size_t size, BufferBlock* block)
{
    size_t value = size;
    size_t quotient = value / 3;
    size_t remainder = value - quotient * 3;
    size_t adjust = remainder == 0 ? 0 : 3 - remainder;
    size_t padded = value + adjust;
    FUN_14267ff70(block, padded / 3 * 4);
    void* data = block->data;
    void* target = block->end == data ? (void*)((uint8_t*)block + 0x20) : data;
    FUN_1426cd6e0(obj, target, size, 0);
    return true;
}
}   // namespace f4m_14267fd20

// @f4 0x14267feb0
namespace f4m_14267feb0 {
extern void (*DAT_142c18020)(void);

void FUN_14267feb0(void)
{
    DAT_142c18020();
    return;
}
}   // namespace f4m_14267feb0

// @f4 0x14267fec0
namespace f4m_14267fec0 {
// src: reasoned tail-call wrapper for _wtoi
int __cdecl WtoiThunk(const wchar_t* str)
{
    return _wtoi(str);
}
}   // namespace f4m_14267fec0

// @f4 0x14267fed0
namespace f4m_14267fed0 {
extern const char DAT_143067674[];

uint64_t FUN_14267fed0(const char* source)
{
    uint64_t value;
    sscanf_s(source, DAT_143067674, &value);
    return value;
}
}   // namespace f4m_14267fed0

// @f4 0x14267fef0
namespace f4m_14267fef0 {
extern const wchar_t DAT_143067678[];

// Reasoned: parses a 64-bit value from the text.
uint64_t FUN_14267fef0(const wchar_t* text)
{
    uint64_t value;
    swscanf_s(text, DAT_143067678, &value);
    return value;
}
}   // namespace f4m_14267fef0

// @f4 0x14267ff70
namespace f4m_14267ff70 {
// Heap storage used once the text outgrows the inline buffer.
struct ByteVector
{
    char* first;
    char* last;
    char* end;

    size_t Capacity() const { return end - first; }
    void FUN_14259b0e0(size_t count);
};

// Text buffer with 1500 inline bytes and a heap fallback.
struct InlineTextBuffer
{
    ByteVector heap;
    size_t length;
    char local[1500];

    void FUN_14267ff70(size_t newLength);
};

// Sets the text length, zero-filling new bytes and moving to the heap when the inline buffer is too small.
void InlineTextBuffer::FUN_14267ff70(size_t newLength)
{
    if (heap.Capacity() != 0)
    {
        heap.FUN_14259b0e0(newLength + 1);
        length = newLength;
    }
    else if (newLength > sizeof(local) - 1)
    {
        heap.FUN_14259b0e0(newLength + 1);
        memcpy(heap.first, local, length + 1);
        length = newLength;
    }
    else if (newLength > length)
    {
        memset(local + length, 0, newLength - length + 1);
        length = newLength;
    }
    else
    {
        local[newLength] = 0;
        length = newLength;
    }
}
}   // namespace f4m_14267ff70
