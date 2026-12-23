// src/f4staging/f4blk_141d70000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141d73040
namespace f4m_141d73040 {
extern "C" __m128 DAT_142db9e90;

struct Source
{
    uint8_t unknown000[0x20];
    float numerator;
};

struct Object
{
    uint8_t unknown000[0x30];
    __m128 denominator;
};

__m128 FUN_141d73040(Object* object, Source* source)
{
    float numerator = source->numerator;
    __m128 denominator = object->denominator;
    __m128 numeratorVector = _mm_load_ss(&numerator);
    __m128 zero = _mm_setzero_ps();
    denominator = _mm_shuffle_ps(denominator, denominator, 0xff);
    numeratorVector = _mm_shuffle_ps(numeratorVector, numeratorVector, 0);
    __m128 denominatorForMask = denominator;
    __m128 reciprocal = _mm_rcp_ps(denominator);
    __m128 isZero = _mm_cmpeq_ps(denominatorForMask, zero);
    __m128 product = _mm_mul_ps(reciprocal, denominator);
    __m128 refined = _mm_sub_ps(DAT_142db9e90, product);
    refined = _mm_mul_ps(refined, reciprocal);
    refined = _mm_mul_ps(refined, numeratorVector);
    return _mm_andnot_ps(isZero, refined);
}
}   // namespace f4m_141d73040

// @f4 0x141d73090
namespace f4m_141d73090 {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpMaterial
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char m_triggerType;
    unsigned char unk11;
    unsigned short unk12;
    unsigned int unk14;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
};

struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

class hknpWorld
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpMaterialPalette* getMaterialPalette() const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    Block64 blk00;
    unsigned int unk40;
    struct hknpMaterialId { unsigned short v; bool isValid() const { return v != 0xffff; } } m_materialId;
    unsigned short unk46;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
};

class bhkPickData
{
public:
    bool IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const;

    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    const hknpBSWorld* spCastWorld;
};

// src: PC_PDB_2019 0x141d73090
bool bhkPickData::IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const
{
    bool bResult = false;
    if (spCastWorld)
    {
        hknpRayCastQueryResult::hknpMaterialId matId = arResult.m_materialId;
        if (matId.isValid())
        {
            bResult = spCastWorld->getMaterialPalette()->m_entries[matId.v].m_triggerType != 0;
        }
    }
    return bResult;
}
}   // namespace f4m_141d73090

// @f4 0x141d73120
namespace f4m_141d73120 {
struct hknpRayCastQueryResult {
    char pad00[0x40];
    int32_t index;
};

struct hknpThreadSafetyCheck {
    char pad00[0x690];
};

struct hknpMotion {
    char pad00[0x40];
    uint32_t flags;
};

struct hknpBSWorld {
    char pad00[0x20];
    hknpMotion* motions;
    char pad28[0x668];
    hknpThreadSafetyCheck threadSafetyCheck;
};

class bhkPickData {
public:
    char pad00[0xc0];
    hknpBSWorld* spCastWorld;
    bool IsMotionDynamic(hknpRayCastQueryResult const& arResult) const;
};

void FUN_1414b2500(void* check);
void FUN_1414b2640(void* check);

// src: PC_PDB_2019 0x141d73120
bool bhkPickData::IsMotionDynamic(hknpRayCastQueryResult const& arResult) const
{
    hknpBSWorld* world = spCastWorld;
    bool result = false;
    if (world) {
        int64_t motionIndex = arResult.index;
        void* check = (uint8_t*)world + 0x690;
        FUN_1414b2500(check);
        int64_t offset = motionIndex + motionIndex * 8;
        offset <<= 4;
        hknpMotion* motion = (hknpMotion*)((uint8_t*)world->motions + offset);
        FUN_1414b2640(check);
        result = (uint8_t)(motion->flags >> 1) & 1;
    }
    return result;
}
}   // namespace f4m_141d73120

// @f4 0x141d73190
namespace f4m_141d73190 {
// The record the query runs against.  src: reasoned name
struct QueryRecord
{
    char pad0[0x58];
    int m_iField58;  // +0x58
};

// Runs the query for the record.  src: reasoned name
void FUN_1416e3e80(QueryRecord* aRecord, int* aOut, unsigned int aFlags, int aLimit);

// Starts the query for the record with the raised limit.  src: reasoned name
void FUN_141d73190(void* aUnused, QueryRecord* aRecord)
{
    int out;
    FUN_1416e3e80(aRecord, &out, 0, aRecord->m_iField58 + 0x1000);
}
}   // namespace f4m_141d73190

// @f4 0x141d731c0
namespace f4m_141d731c0 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
};

struct Local10
{
	char pad00[0x8];
};

void FUN_14175ef40(Arg1*, void*, unsigned int, unsigned int);

void FUN_141d731c0(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	FUN_14175ef40(apArg1, &kLocal10, 0, apArg1->u24 + 0x1000);
}
}   // namespace f4m_141d731c0

// @f4 0x141d731f0
namespace f4m_141d731f0 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
};

struct Local10
{
	char pad00[0x8];
};

void FUN_1417618b0(Arg1*, void*, unsigned int, unsigned int);

void FUN_141d731f0(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	FUN_1417618b0(apArg1, &kLocal10, 0, apArg1->u20 + 0x1000);
}
}   // namespace f4m_141d731f0

// @f4 0x141d73220
namespace f4m_141d73220 {
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant> ConstraintHandle;
class hknpWorld { public: void disableConstraint(ConstraintHandle); };
struct ConstraintEntry { unsigned char unknown[8]; ConstraintHandle id; };

void FUN_141d73220(hknpWorld** world, const ConstraintEntry* entry)
{
    (*world)->disableConstraint(entry->id);
}
}   // namespace f4m_141d73220

// @f4 0x141d73240
namespace f4m_141d73240 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141d7be20();

void FUN_141d73240(void)
{
    FUN_141d7be20();
    return;
}
}   // namespace f4m_141d73240

// @f4 0x141d73250
namespace f4m_141d73250 {
// src: PC_PDB_2019 0x141d73250
// void BSClothJobs::KillSDM()
// Original source file: BSHavok/bhkWorld.cpp

// The cloth system object: a vtable pointer at [0], the kill routine at slot 4.
class BSClothSystem
{
public:
	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Kill(void* pJobData, unsigned int uiCount);
};

extern char         DAT_14382a4d0;
extern void*        DAT_143851fa0;
extern int          DAT_143851fa8;
extern int          DAT_143851fac;

namespace BSClothJobs
{
	struct JobFlags
	{
		unsigned int uiCount : 30;
		unsigned int uiKill  : 2;
	};

	void KillSDM();
}

void BSClothJobs::KillSDM()
{
	int iFlags = DAT_143851fac;
	DAT_143851fa8 = 0;
	if (iFlags >= 0) {
		((BSClothSystem*)&DAT_14382a4d0)->Kill(DAT_143851fa0, (iFlags & 0x3fffffff) * 64);
	}
	DAT_143851fa0 = 0;
	DAT_143851fac = (int)0x80000000;
}
}   // namespace f4m_141d73250

// @f4 0x141d739d0
namespace f4m_141d739d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void bhkSystemFree(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141d739d0

// @f4 0x141d73f30
namespace f4m_141d73f30 {
struct RefCounted_141d73f30 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
    void* owner;
};

struct Object_141d73f30 {
    uint8_t unk00[0x100];
    RefCounted_141d73f30* ptr;
};

typedef void (*FUN_VTABLE_DTOR_141d73f30)(void*);
typedef void (*FUN_VTABLE_DETACH_141d73f30)(void*, void*);

extern "C" int32_t FUN_141d73f30(Object_141d73f30* self, Object_141d73f30* param)
{
    RefCounted_141d73f30* obj = param->ptr;
    if (obj != nullptr) {
        param->ptr = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR_141d73f30 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_141d73f30>(obj->vtable[1]);
            dtor(obj);
        }
    }
    RefCounted_141d73f30* obj2 = param->ptr;
    if (obj2 != nullptr && obj2->owner != param) {
        FUN_VTABLE_DETACH_141d73f30 detach =
            reinterpret_cast<FUN_VTABLE_DETACH_141d73f30>(
                reinterpret_cast<void**>(obj2->vtable)[0x140 / 8]);
        detach(obj2, param);
    }
    return 0;
}
}   // namespace f4m_141d73f30

// @f4 0x141d73f90
namespace f4m_141d73f90 {
struct Cls_141d73f90;

struct RefCounted_141d73f90 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140(Cls_141d73f90* obj);

    volatile long refCount;
    uint32_t unk0c;
    Cls_141d73f90* owner;
};

struct Cls_141d73f90 {
    uint8_t unk00[0x100];
    RefCounted_141d73f90* ptr100;
};

extern "C" uint32_t FUN_141d73f90(Cls_141d73f90* self)
{
    RefCounted_141d73f90* p = self->ptr100;
    if (p != nullptr) {
        self->ptr100 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->Unk08();
        }
    }
    RefCounted_141d73f90* q = self->ptr100;
    if (q != nullptr && q->owner != self) {
        q->Unk140(self);
    }
    return 0;
}
}   // namespace f4m_141d73f90
