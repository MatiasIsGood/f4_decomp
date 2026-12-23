// src/f4staging/f4blk_140210000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14021a8d0
namespace f4m_14021a8d0 {
extern "C" void FUN_1400674e0(void* arg1, void* arg2, void* arg3);

int FUN_14021a8d0(void* self, void* arg) {
    FUN_1400674e0(*(void**)self, &arg, &arg);
    return 1;
}
}   // namespace f4m_14021a8d0

// @f4 0x14021a910
namespace f4m_14021a910 {
extern "C" void FUN_14022b440(void* self, void* ptr);

extern "C" int FUN_14021a910(void* self, void* obj)
{
    if (obj != nullptr) {
        void* v = *reinterpret_cast<void**>(self);
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void* (*Fn)(void*);
        void* r = reinterpret_cast<Fn>(vtbl[0x8C])(obj);
        FUN_14022b440(r, &v);
    }
    return 1;
}
}   // namespace f4m_14021a910

// @f4 0x14021a970
namespace f4m_14021a970 {
// src: PC_PDB_2019 0x14021a970

extern void* DAT_1458df790;
extern char DAT_1458dfe80;

void FUN_14020efd0(void*, void*, float);
void FUN_140225dd0(void*, void*, void*);
void FUN_1401fc6f0(void*);
void FUN_141b13830(void*);
void FUN_141d8ce50(void*, void*);
void FUN_14021f2b0(void*, void*);
void FUN_140239600(void*);

struct LambdaState {
    void* position;
    float* magnitude;
};

struct Visitor {
    LambdaState* state;
    int* flag;
};

struct VTableStub {
    char pad[0x460];
    void* (*getCollision)(void*);
};

struct RefrStub {
    VTableStub* vtbl;
    char pad[0xf8];
    void* extraData;
};

struct ArrayPart {
    void* data;
    ArrayPart* selfRef;
    void* spare;
    int zeroInt[4];
    void* spare2;
    uint32_t count;
};

struct Arena {
    void* allocBase;
    ArrayPart array;
};

int FUN_14021a970(LambdaState* self, RefrStub* apRefr)
{
    if (!apRefr)
        return 1;

    FUN_14020efd0(apRefr, self->position, *self->magnitude);

    LambdaState copy = *self;
    int flag = 0;
    if (void* keyword = DAT_1458df790) {
        Visitor visitor = { &copy, &flag };
        FUN_140225dd0(apRefr->extraData, &visitor, keyword);
    }

    FUN_1401fc6f0(apRefr->vtbl->getCollision(apRefr));

    Arena arena;
    FUN_141b13830(&arena);
    arena.array.selfRef = &arena.array;
    arena.array.data = nullptr;
    arena.array.zeroInt[0]=0;
    arena.array.zeroInt[1]=0;
    arena.array.zeroInt[2]=0;
    arena.array.zeroInt[3]=0;
    arena.array.spare = nullptr;
    arena.array.spare2 = nullptr;
    arena.array.count = 0;

    FUN_141d8ce50(apRefr->vtbl->getCollision(apRefr), &arena);
    FUN_14021f2b0(&arena, &DAT_1458dfe80);
    FUN_140239600(&arena);
    return 1;
}
}   // namespace f4m_14021a970

// @f4 0x14021aaa0
namespace f4m_14021aaa0 {
struct Vec4Pair_14021aaa0
{
    __m128 min;
    __m128 max;
};

struct Vec4PairArray_14021aaa0
{
    Vec4Pair_14021aaa0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t DAT_14382a4d0;
extern const __m128 DAT_142c66ac0;

bool FUN_141d810c0(void* source, Vec4Pair_14021aaa0* out);

void FUN_1414d7200(void* lock, void* owner, int size);

int FUN_14021aaa0(Vec4PairArray_14021aaa0** arrayPtr, void* source)
{
    Vec4Pair_14021aaa0 bounds;
    if (!FUN_141d810c0(source, &bounds))
        return 0;

    bounds.max = _mm_add_ps(bounds.max, DAT_142c66ac0);
    bounds.min = _mm_sub_ps(bounds.min, DAT_142c66ac0);

    Vec4PairArray_14021aaa0* array = *arrayPtr;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x20);

    Vec4Pair_14021aaa0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->min = bounds.min;
        slot->max = bounds.max;
    }

    array->size++;
    return 0;
}
}   // namespace f4m_14021aaa0

// @f4 0x14021ab60
namespace f4m_14021ab60 {
struct Holder
{
    void* first;
    float* second;
};

void FUN_14020f8a0(void* object, void* source, float value);

int FUN_14021ab60(Holder* object, void* source)
{
    float* value = object->second;
    FUN_14020f8a0(source, object->first, *value);
    return 1;
}
}   // namespace f4m_14021ab60

// @f4 0x14021af60
namespace f4m_14021af60 {
extern uint8_t DAT_1436dba81;

bool FUN_14021af60() { return DAT_1436dba81 == 0; }
}   // namespace f4m_14021af60

// @f4 0x14021af80
namespace f4m_14021af80 {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char DAT_1436dba81;
extern unsigned char DAT_1458df5e5;
extern unsigned int DAT_1458df96c;
Result0* FUN_140411410(unsigned __int64, void*);

unsigned char FUN_14021af80(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	if (!DAT_1436dba81)
	{
	if (DAT_1458df5e5)
	{
	Result0* r0 = FUN_140411410(auiArg0, &kLocal10);
	if (r0->u0 == DAT_1458df96c)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace f4m_14021af80

// @f4 0x14021afc0
namespace f4m_14021afc0 {
struct Reference;
struct ReferenceHandle
{
    uint32_t value;

    ReferenceHandle() : value(0) {}
};

struct Reference
{
    ReferenceHandle FUN_140411410() const;
};

extern bool DAT_1458df5e5;
extern uint32_t DAT_1458df96c;
extern bool DAT_1436dba81;
extern bool DAT_1458df5f0;

bool FUN_14021afc0(const Reference* reference)
{
    if (DAT_1458df5e5 && reference->FUN_140411410().value == DAT_1458df96c)
    {
        if (!DAT_1436dba81 || DAT_1458df5f0)
            return true;
    }
    return false;
}
}   // namespace f4m_14021afc0
