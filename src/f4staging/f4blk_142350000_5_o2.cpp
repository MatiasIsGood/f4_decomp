// src/f4staging/f4blk_142350000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142355780
namespace f4m_142355780 {
uint64_t FUN_142122990();
uint64_t FUN_142355930(uint64_t, uint32_t);

uint64_t FUN_142355780(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x587c4;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 7;
    const uint64_t callResult1 = FUN_142122990();
    FUN_142355930(arg1, static_cast<uint32_t>(callResult1));
    return arg1;
}
}   // namespace f4m_142355780

// @f4 0x1423557b0
namespace f4m_1423557b0 {
namespace Scaleform { namespace Alg { namespace Random {

class Generator
{
public:
    uint32_t Q[8];
    uint32_t C;
    uint32_t I;

    uint32_t NextRandom()
    {
        uint64_t t, a = 716514398U;
        uint32_t x, r = 0xfffffffe;
        I = (I + 1) & 7;
        t = a * Q[I] + C;
        C = uint32_t(t >> 32);
        x = uint32_t(t + C);
        if (x < C)
        {
            x++;
            C++;
        }
        return (Q[I] = r - x);
    }

    float GetUnitFloat();
};

// src: PC_PDB_2019 0x1423557b0
float Generator::GetUnitFloat()
{
    return (NextRandom() >> 8) / 16777215.0f;
}

}}}
}   // namespace f4m_1423557b0

// @f4 0x142355810
namespace f4m_142355810 {
// State for the small PRNG that backs this helper.
extern "C" {
extern uint32_t DAT_1438a047c;      // ring index
extern uint32_t DAT_1438a0458[8];   // ring of saved generator values
extern uint32_t DAT_1438a0478;      // multiplier/seed accumulator
extern float DAT_142e3acc8;         // normalization divisor
}

// FUN_142355810: 108 bytes.
float FUN_142355810(void)
{
    uint32_t index = (DAT_1438a047c + 1u) & 7u;
    DAT_1438a047c = index;

    uint64_t value = DAT_1438a0458[index];
    uint64_t product = value * 0x2ab5245eULL + DAT_1438a0478;
    uint32_t high = (uint32_t)(product >> 32);
    DAT_1438a0478 = high;

    uint32_t mixed = (uint32_t)(product >> 32) + (uint32_t)product;
    if (mixed < high) {
        ++mixed;
        ++high;
        DAT_1438a0478 = high;
    }

    uint32_t next = (uint32_t)-2 - mixed;
    DAT_1438a0458[index] = next;
    return (float)(next >> 8) / DAT_142e3acc8;
}
}   // namespace f4m_142355810

// @f4 0x142355880
namespace f4m_142355880 {
struct RandomGenerator {
    uint32_t FUN_142355880();

    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

// Returns the next value of the multiply-with-carry sequence.
uint32_t RandomGenerator::FUN_142355880() {
    index = (index + 1) & 7;
    uint32_t* slot = &state[index];
    uint64_t product = static_cast<uint64_t>(*slot) * 0x2ab5245e + carry;
    carry = static_cast<uint32_t>(product >> 32);
    uint32_t value = static_cast<uint32_t>(product) + carry;
    if (value < carry) {
        ++value;
        ++carry;
    }
    return *slot = 0xfffffffe - value;
}
}   // namespace f4m_142355880

// @f4 0x1423558d0
namespace f4m_1423558d0 {
extern unsigned int DAT_1438a0458[8];
extern unsigned int DAT_1438a0478;
extern unsigned int DAT_1438a047c;
namespace Scaleform { namespace Alg {
class Random
{
public:
    static unsigned long FUN_1423558d0();
};
// src: PC_PDB_2019 0x1423558d0
unsigned long Random::FUN_1423558d0()
{
    DAT_1438a047c = (DAT_1438a047c + 1) & 7;
    unsigned int* pSeed = &DAT_1438a0458[DAT_1438a047c];
    unsigned long long t = (unsigned long long)0x2ab5245e * *pSeed + DAT_1438a0478;
    DAT_1438a0478 = (unsigned int)(t >> 32);
    unsigned int x = (unsigned int)t + DAT_1438a0478;
    if (x < DAT_1438a0478)
    {
        x++;
        DAT_1438a0478++;
    }
    return *pSeed = 0xfffffffe - x;
}
}}
}   // namespace f4m_1423558d0

// @f4 0x142355930
namespace f4m_142355930 {
// src: reasoned name (complement-multiply-with-carry generator, lag 8: Marsaglia's start carry 362436)
class CMWCRandom {
public:
    void Seed(uint32_t seed);

    uint32_t state[8];
    uint32_t carry;
    uint32_t index;
};

// fills the lag table from an xorshift sequence started at seed, then resets the carry and the index
void CMWCRandom::Seed(uint32_t seed)
{
    uint32_t x = seed;
    for (int i = 0; i < 8; i++) {
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        state[i] = x;
    }
    carry = 362436;
    index = 7;
}
}   // namespace f4m_142355930

// @f4 0x142355a40
namespace f4m_142355a40 {
extern unsigned char DAT_1438a0458[];
void FUN_142355930(void*, int);

void FUN_142355a40(int apArg1)
{
    FUN_142355930(DAT_1438a0458, apArg1);
}
}   // namespace f4m_142355a40

// @f4 0x142355a50
namespace f4m_142355a50 {
extern "C" __int64 __cdecl _time64(__int64* timeValue);

// src: reasoned tail-call wrapper for _time64
__int64 __cdecl Time64Thunk(__int64* timeValue)
{
    return _time64(timeValue);
}
}   // namespace f4m_142355a50

// @f4 0x142355a60
namespace f4m_142355a60 {
extern "C" int64_t _time64(int64_t* timer);
extern "C" void srand(uint32_t seed);
extern "C" int rand();

int FUN_142355a60()
{
    int64_t now = _time64(nullptr);
    uint32_t divisor = 0xffffffffu;
    uint32_t seed = (uint32_t)(now % (int64_t)divisor);
    srand(seed);
    return rand();
}
}   // namespace f4m_142355a60

// @f4 0x142355ad0
namespace f4m_142355ad0 {
// Frees each element of an XML parser node list through the owner's callbacks.
// Nodes are 0x28 bytes: next pointer at +0x08, payload pointer at +0x20.
// The owner holds the release callback at +0x28.
// src: PDB 1.10.155 (sub_142355AD0), name reasoned from caller XML_ParserFree

void FreeXmlNodeList(__int64* a1, __int64* a2)  // src: reasoned
{
    __int64* owner = a2;
    __int64* link = a1;
    __int64* node = a1;
    if (a1 == nullptr)
        return;

    do
    {
        link = (__int64*)link[1];                                  // next node
        ((__int64(__fastcall*)(__int64))owner[5])(node[4]);        // release payload
        ((__int64(__fastcall*)(__int64))owner[5])((__int64)node);  // release node
        node = link;
    } while (link != nullptr);
}
}   // namespace f4m_142355ad0

// @f4 0x142355b70
namespace f4m_142355b70 {
struct TargetStruct
{
    void* unk00;
    void* unk08;
};

extern "C" void FUN_142355b70(TargetStruct* self, void* val)
{
    void* old_val = self->unk00;
    self->unk00 = val;

    if (self->unk08 == old_val)
    {
        self->unk08 = val;
    }
}
}   // namespace f4m_142355b70

// @f4 0x142355b90
namespace f4m_142355b90 {
struct Obj {
    char m_pad_0x0[0x2b0];
    void* m_value;
};

void* FUN_142355b90(Obj* self) { return self->m_value; }
}   // namespace f4m_142355b90

// @f4 0x142355ba0
namespace f4m_142355ba0 {
struct Obj {
    char m_pad[0x2dc];
    int m_value;
};

int FUN_142355ba0(Obj* self) { return self->m_value; }
}   // namespace f4m_142355ba0

// @f4 0x142355bb0
namespace f4m_142355bb0 {
struct Obj {
    char m_pad[0x2e0];
    int m_value;
};

int FUN_142355bb0(Obj* self) { return self->m_value; }
}   // namespace f4m_142355bb0

// @f4 0x142355bc0
namespace f4m_142355bc0 {
struct Record_142355bc0
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    void* first;
    void* second;
};

// src: reasoned - assigns the record's pair of object pointers.
void SetRecordObjectPair(Record_142355bc0* record, void* first, void* second)
{
    record->first = first;
    record->second = second;
}
}   // namespace f4m_142355bc0

// @f4 0x142355bd0
namespace f4m_142355bd0 {
// Object holding a pointer-sized handle at 0x68.
struct HandleHolder {
    uint64_t unk00;  // 0x00
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    void*    handle; // 0x68
};

void FUN_142355bd0(HandleHolder* object, void* handle)
{
    object->handle = handle;
}
}   // namespace f4m_142355bd0

// @f4 0x142355be0
namespace f4m_142355be0 {
struct Setter142355be0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* value70;
};

void FUN_142355be0(Setter142355be0* self, void* value) {
    self->value70 = value;
}
}   // namespace f4m_142355be0

// @f4 0x142355bf0
namespace f4m_142355bf0 {
struct Setter142355bf0 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
    void* value78;
};

void FUN_142355bf0(Setter142355bf0* self, void* value) {
    self->value78 = value;
}
}   // namespace f4m_142355bf0

// @f4 0x142355c00
namespace f4m_142355c00 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void FUN_142355c00(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c00

// @f4 0x142355c10
namespace f4m_142355c10 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void FUN_142355c10(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c10

// @f4 0x142355c20
namespace f4m_142355c20 {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
};



void FUN_142355c20(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->u90 = auiArg1;
	apThis->u98 = auiArg2;
}
}   // namespace f4m_142355c20

// @f4 0x142355c30
namespace f4m_142355c30 {
// mov qword ptr [rcx + 0x90], rdx. // src: reasoned name

void FUN_142355c30(void* self, void* a2, void* a3, void* a4)
{
    *(void**)((char*)self + 0x90) = a2;
}
}   // namespace f4m_142355c30

// @f4 0x142355c40
namespace f4m_142355c40 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void FUN_142355c40(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c40

// @f4 0x142355c50
namespace f4m_142355c50 {
struct Object
{
	char pad00[0xa0];
	void* pValue;
	char pada8[0x1a8];
	unsigned char uiValue;
};

void FUN_142355c50(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 0;
}
}   // namespace f4m_142355c50

// @f4 0x142355c60
namespace f4m_142355c60 {
struct Object
{
	char pad00[0xa0];
	void* pValue;
	char pada8[0x1a8];
	unsigned char uiValue;
};

void FUN_142355c60(Object* apThis, void* apValue)
{
	apThis->pValue = apValue;
	apThis->uiValue = 1;
}
}   // namespace f4m_142355c60

// @f4 0x142355c70
namespace f4m_142355c70 {
struct Object;

struct Object
{
	char pad00[0xa8];
	unsigned __int64 ua8;
	unsigned __int64 ub0;
};



void FUN_142355c70(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->ua8 = auiArg1;
	apThis->ub0 = auiArg2;
}
}   // namespace f4m_142355c70

// @f4 0x142355c80
namespace f4m_142355c80 {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void FUN_142355c80(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c80

// @f4 0x142355c90
namespace f4m_142355c90 {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void FUN_142355c90(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355c90

// @f4 0x142355ca0
namespace f4m_142355ca0 {
struct Obj {
    char m_pad_0x0[0xb8];
    void* m_value;
};

void FUN_142355ca0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355ca0

// @f4 0x142355cb0
namespace f4m_142355cb0 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void FUN_142355cb0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355cb0

// @f4 0x142355cc0
namespace f4m_142355cc0 {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};



void FUN_142355cc0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->uc8 = auiArg1;
	apThis->ud0 = auiArg2;
}
}   // namespace f4m_142355cc0

// @f4 0x142355cd0
namespace f4m_142355cd0 {
struct Obj {
    char m_pad_0x0[0xc8];
    void* m_value;
};

void FUN_142355cd0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355cd0

// @f4 0x142355ce0
namespace f4m_142355ce0 {
struct Obj {
    char m_pad_0x0[0xd0];
    void* m_value;
};

void FUN_142355ce0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355ce0

// @f4 0x142355cf0
namespace f4m_142355cf0 {
struct Obj {
    char m_pad_0x0[0xd8];
    void* m_value;
};

void FUN_142355cf0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355cf0

// @f4 0x142355d00
namespace f4m_142355d00 {
struct Obj {
    char m_pad_0x0[0xe0];
    void* m_value;
};

void FUN_142355d00(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d00

// @f4 0x142355d10
namespace f4m_142355d10 {
// Reasoned: sets the owner at 0xe8 (itself when none is given).
struct FUN_142355d10_Object
{
    void FUN_142355d10(FUN_142355d10_Object* owner);

    uint8_t               unk00[0xe8];
    FUN_142355d10_Object* owner; // 0xe8
};

void FUN_142355d10_Object::FUN_142355d10(FUN_142355d10_Object* o)
{
    owner = o ? o : this;
}
}   // namespace f4m_142355d10

// @f4 0x142355d30
namespace f4m_142355d30 {
struct Obj {
    char m_pad_0x0[0xf0];
    void* m_value;
};

void FUN_142355d30(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d30

// @f4 0x142355d40
namespace f4m_142355d40 {
struct Object;

struct Object
{
	char pad00[0xf8];
	unsigned __int64 uf8;
	char pad100[0xe8];
	unsigned __int64 u1e8;
};



void FUN_142355d40(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	apThis->uf8 = auiArg1;
	apThis->u1e8 = auiArg2;
}
}   // namespace f4m_142355d40

// @f4 0x142355d50
namespace f4m_142355d50 {
struct Obj {
    char m_pad_0x0[0x100];
    void* m_value;
};

void FUN_142355d50(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d50

// @f4 0x142355d60
namespace f4m_142355d60 {
struct Owner {
    void FUN_142355d60(void* value);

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    void* unk108;
};

// Stores the pointer at 0x108.
void Owner::FUN_142355d60(void* value)
{
    unk108 = value;
}
}   // namespace f4m_142355d60

// @f4 0x142355d70
namespace f4m_142355d70 {
struct Owner
{
    uint8_t unk000[0x110];
    void* target;  // 0x110

    void FUN_142355d70(void* newTarget);
};

// Sets the target pointer.
void Owner::FUN_142355d70(void* newTarget)
{
    target = newTarget;
}
}   // namespace f4m_142355d70

// @f4 0x142355d80
namespace f4m_142355d80 {
struct Obj {
    char m_pad_0x0[0x118];
    void* m_value;
};

void FUN_142355d80(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142355d80

// @f4 0x142355d90
namespace f4m_142355d90 {
uint32_t FUN_142355d90(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x380);
    if (!(value1 == 1)) {
        if (!(value1 == 3)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x38c) = static_cast<uint32_t>(arg2);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142355d90

// @f4 0x142355db0
namespace f4m_142355db0 {
uint32_t FUN_142355db0(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x380);
    if (!(value1 == 1)) {
        if (!(value1 == 3)) {
            *reinterpret_cast<uint32_t*>(arg1 + 0x390) = static_cast<uint32_t>(arg2);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_142355db0

// @f4 0x142355f70
namespace f4m_142355f70 {
struct Actor
{
    uint8_t unknown000[0x220];
    uint32_t state220;
    uint8_t unknown224[0x15c];
    uint32_t state380;
    uint8_t unknown384[4];
    uint8_t flag388;
};

int FUN_142355f70(Actor* actor, bool enable)
{
    switch (actor->state380)
    {
    case 2:
        actor->state220 = 0x24;
        return 0;
    case 3:
        if (enable)
        {
            actor->state220 = 0x21;
            return 0;
        }
        actor->state380 = 2;
        return 1;
    default:
        if (enable)
        {
            if (actor->flag388 != 0)
            {
                actor->state220 = 0x25;
                return 0;
            }
            actor->state380 = 3;
            return 1;
        }
        actor->state380 = 2;
        return 1;
    }
}
}   // namespace f4m_142355f70

// @f4 0x142355fe0
namespace f4m_142355fe0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x380];
	unsigned __int64 u380;
};

struct Arg1
{
	unsigned __int64 u0;
};



void FUN_142355fe0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u380;
	apArg1->u0 = v0;
}
}   // namespace f4m_142355fe0

// @f4 0x142355ff0
namespace f4m_142355ff0 {
struct Obj {
    char m_pad[0x220];
    int m_value;
};

int FUN_142355ff0(Obj* self) { return self->m_value; }
}   // namespace f4m_142355ff0
