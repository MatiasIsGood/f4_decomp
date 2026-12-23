// src/f4staging/f4blk_140ff0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <DirectXMath.h>

// @f4 0x140ff9030
namespace f4m_140ff9030 {
extern const char DAT_142d59230[];  // "CombatAimController"
extern unsigned DAT_145ad7270;      // cached class type
extern unsigned DAT_145ad7274;      // one-time initialization guard

unsigned FUN_14108a550(const char* className);  // CombatObjectBase::GenerateClassType

// CombatAimController::GetClassType // src: PDB 1.10.155
// Computes and caches the class type on first use.
unsigned FUN_140ff9030()
{
    unsigned guard = DAT_145ad7274;
    if ((guard & 1) == 0)
    {
        DAT_145ad7274 = guard | 1;
        DAT_145ad7270 = FUN_14108a550(DAT_142d59230);
        return DAT_145ad7270;
    }
    return DAT_145ad7270;
}
}   // namespace f4m_140ff9030

// @f4 0x140ff9070
namespace f4m_140ff9070 {
extern uint32_t DAT_145ad7294;
extern const char DAT_142d594f0[];
extern uint32_t DAT_145ad7290;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff9070()
{
    if ((DAT_145ad7294 & 1) == 0) {
        DAT_145ad7294 |= 1;
        DAT_145ad7290 = FUN_14108a550(DAT_142d594f0);
    }
    return DAT_145ad7290;
}
}   // namespace f4m_140ff9070

// @f4 0x140ff90b0
namespace f4m_140ff90b0 {
extern uint32_t DAT_145ad729c;
extern const char DAT_142d595a0[];
extern uint32_t DAT_145ad7298;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff90b0()
{
    if ((DAT_145ad729c & 1) == 0) {
        DAT_145ad729c |= 1;
        DAT_145ad7298 = FUN_14108a550(DAT_142d595a0);
    }
    return DAT_145ad7298;
}
}   // namespace f4m_140ff90b0

// @f4 0x140ff90f0
namespace f4m_140ff90f0 {
extern uint32_t DAT_145ad7284;
extern const char DAT_142d59390[];
extern uint32_t DAT_145ad7280;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff90f0()
{
    if ((DAT_145ad7284 & 1) == 0) {
        DAT_145ad7284 |= 1;
        DAT_145ad7280 = FUN_14108a550(DAT_142d59390);
    }
    return DAT_145ad7280;
}
}   // namespace f4m_140ff90f0

// @f4 0x140ff9130
namespace f4m_140ff9130 {
extern uint32_t DAT_145ad728c;
extern const char DAT_142d59440[];
extern uint32_t DAT_145ad7288;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff9130()
{
    if ((DAT_145ad728c & 1) == 0) {
        DAT_145ad728c |= 1;
        DAT_145ad7288 = FUN_14108a550(DAT_142d59440);
    }
    return DAT_145ad7288;
}
}   // namespace f4m_140ff9130

// @f4 0x140ff9170
namespace f4m_140ff9170 {
extern uint32_t DAT_145ad72a4;
extern const char DAT_142d595f0[];
extern uint32_t DAT_145ad72a0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff9170()
{
    if ((DAT_145ad72a4 & 1) == 0) {
        DAT_145ad72a4 |= 1;
        DAT_145ad72a0 = FUN_14108a550(DAT_142d595f0);
    }
    return DAT_145ad72a0;
}
}   // namespace f4m_140ff9170

// @f4 0x140ff91b0
namespace f4m_140ff91b0 {
extern uint32_t DAT_145ad727c;
extern const char DAT_142d592e0[];
extern uint32_t DAT_145ad7278;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff91b0()
{
    if ((DAT_145ad727c & 1) == 0) {
        DAT_145ad727c |= 1;
        DAT_145ad7278 = FUN_14108a550(DAT_142d592e0);
    }
    return DAT_145ad7278;
}
}   // namespace f4m_140ff91b0

// @f4 0x140ff91f0
namespace f4m_140ff91f0 {
extern uint32_t DAT_145ad72a4;
extern const char DAT_142d595f0[];
extern uint32_t DAT_145ad72a0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff91f0()
{
    if ((DAT_145ad72a4 & 1) == 0) {
        DAT_145ad72a4 |= 1;
        DAT_145ad72a0 = FUN_14108a550(DAT_142d595f0);
    }
    return DAT_145ad72a0;
}
}   // namespace f4m_140ff91f0

// @f4 0x140ff9230
namespace f4m_140ff9230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_140ff9230(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140ff9230

// @f4 0x140ff9240
namespace f4m_140ff9240 {
// FUN_140ff9240: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
struct Self140ff9240 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    void* f40; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
};
void* FUN_140ff9240(Self140ff9240* self) { return &self->value80; }
}   // namespace f4m_140ff9240

// @f4 0x140ff9250
namespace f4m_140ff9250 {
void FUN_140d06e20(void*, void*, void*, int);

void FUN_140ff9250(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140d06e20(apArg1, apArg2, apArg3, 4);
}
}   // namespace f4m_140ff9250

// @f4 0x140ff9260
namespace f4m_140ff9260 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_140ff9260(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140ff9260

// @f4 0x140ff9270
namespace f4m_140ff9270 {
struct Self140ff9270 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; int f1b8;
    float value;
};

// src: reasoned - field accessor at offset 0x1bc
float FUN_140ff9270(Self140ff9270* self)
{
    return self->value;
}
}   // namespace f4m_140ff9270

// @f4 0x140ff9280
namespace f4m_140ff9280 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x30];
	unsigned char u30;
};

struct Arg1
{
	unsigned int u0;
};



Arg1* FUN_140ff9280(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u30;
	return apArg1;
}
}   // namespace f4m_140ff9280

// @f4 0x140ff9290
namespace f4m_140ff9290 {
struct FlagHolder
{
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t flags;

    bool FUN_140ff9290(uint32_t mask) const;
};

bool FlagHolder::FUN_140ff9290(uint32_t mask) const
{
    return (flags & mask) == mask;
}
}   // namespace f4m_140ff9290

// @f4 0x140ff92a0
namespace f4m_140ff92a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
};

unsigned int FUN_140ff92a0(UnkObject* self) {
    return self->unk24;
}
}   // namespace f4m_140ff92a0

// @f4 0x140ff92b0
namespace f4m_140ff92b0 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int FUN_140ff92b0(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace f4m_140ff92b0

// @f4 0x140ff92c0
namespace f4m_140ff92c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_140ff92c0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_140ff92c0

// @f4 0x140ff92d0
namespace f4m_140ff92d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint8_t unk3C;
};

void* FUN_140ff92d0(UnkObject* self) {
    return &self->unk3C;
}
}   // namespace f4m_140ff92d0

// @f4 0x140ff92e0
namespace f4m_140ff92e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint8_t unk22;
    uint8_t unk23;
};

unsigned int FUN_140ff92e0(UnkObject* self) {
    return self->unk23;
}
}   // namespace f4m_140ff92e0

// @f4 0x140ff92f0
namespace f4m_140ff92f0 {
class NiPoint2
{
public:
    float x;
    float y;
};

// src: PC_PDB_2019 0x140ff92f0
class BGSSaveGameBuffer
{
public:
    void SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);

    void* vtable;                     // 0x00
    char* pBuffer;                    // 0x08
    unsigned int uiBufferSize;        // 0x10
    unsigned int uiBufferPosition;    // 0x14
};

void FUN_140d0a110(BGSSaveGameBuffer* buffer, unsigned int newSize);  // ExpandBuffer
void FUN_140d09eb0(BGSSaveGameBuffer* buffer, const void* data, unsigned int size, unsigned int elementSize, unsigned int metaData);  // SaveDataEndian

// Writes the point directly when the caller passes its exact size, otherwise saves it element by element.
void BGSSaveGameBuffer::SaveData(const NiPoint2* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
{
    if (auiSize == sizeof(NiPoint2))
    {
        NiPoint2 point = *apData;
        unsigned int newPosition = uiBufferPosition + auiSize;
        if (newPosition > uiBufferSize)
            FUN_140d0a110(this, newPosition);
        *(NiPoint2*)(pBuffer + uiBufferPosition) = point;
        uiBufferPosition = newPosition;
    }
    else
    {
        FUN_140d09eb0(this, apData, auiSize, 4, aiUnusuedMetaDataArg);
    }
}
}   // namespace f4m_140ff92f0

// @f4 0x140ff9380
namespace f4m_140ff9380 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140ff9380 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140ff9380(PointerArray_140ff9380* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_140ff9380

// @f4 0x140ff9410
namespace f4m_140ff9410 {
struct BSTTupleNiPoint3NiPoint3;  // BSTTuple<NiPoint3,NiPoint3>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<NiPoint3,NiPoint3>, BSTArrayHeapAllocator>
struct BSTTupleNiPoint3NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleNiPoint3NiPoint3Array::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b10ff0(this, newSize, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        } else {
            result = FUN_141b11070(this, newSize, size, 0, 0, 24  /* sizeof(BSTTuple<NiPoint3,NiPoint3>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140ff9410

// @f4 0x140ff9560
namespace f4m_140ff9560 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ff9560(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ff9560

// @f4 0x140ff95b0
namespace f4m_140ff95b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ff95b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ff95b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ff95b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140ff95b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140ff95b0(void* context, Entry140ff95b0** item)
{
    EntryManager140ff95b0* manager = DAT_1458cd0a0;
    Entry140ff95b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ff95b0

// @f4 0x140ff98b0
namespace f4m_140ff98b0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0x50];
	unsigned int u58;
};



void FUN_140ff98b0(Object* apThis)
{
	apThis->u58 = 1;
	apThis->V5();
}
}   // namespace f4m_140ff98b0

// @f4 0x140ff98d0
namespace f4m_140ff98d0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_140ff98d0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_140ff98d0

// @f4 0x140ff98e0
namespace f4m_140ff98e0 {
class Object;
class Type1_8;
struct Localm18;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual unsigned char V5();
	Type1_8* p8;
	char pad10[0x38];
	unsigned __int64 u48;
};

class Type1_8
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
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual float V199();
};

struct Localm18
{
	unsigned __int64 u0;
	float f8;
	char pad0c[0x4];
};

unsigned char FUN_140db8a90(Type1_8*, unsigned __int64, unsigned __int64, void*);
void FUN_140db8da0(Type1_8*);

unsigned char FUN_140ff98e0(Object* apThis, unsigned __int64 auiArg1)
{
	Localm18 kLocalm18;
	float r0 = apThis->p8->V199();
	unsigned __int64 v0 = apThis->u48;
	Type1_8* v1 = apThis->p8;
	kLocalm18.f8 = r0;
	kLocalm18.u0 = 0;
	unsigned char r1 = FUN_140db8a90(v1, v0, auiArg1, &kLocalm18);
	if ((unsigned char)r1)
	{
	unsigned char r2 = apThis->V5();
	unsigned int v2 = (unsigned char)r2;
	if (!(unsigned char)r2)
	{
	FUN_140db8da0(apThis->p8);
	}
	return (unsigned char)(unsigned char)v2;
	}
	return 0;
}
}   // namespace f4m_140ff98e0

// @f4 0x140ff9b20
namespace f4m_140ff9b20 {
struct Object;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern unsigned __int64 DAT_1458d0aa0;
void FUN_1405ab380(unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_140ff9b20(Object* apThis)
{
	FUN_1405ab380(DAT_1458d0aa0, apThis->u8, apThis->u18);
}
}   // namespace f4m_140ff9b20

// @f4 0x140ff9b40
namespace f4m_140ff9b40 {
struct EventSource
{
    uint8_t header[0x60];
    uint8_t table[0x8];  // 0x60

    bool FUN_140ffa6b0();
    bool FUN_140ff9b40(void* key, void* value);
};

bool FUN_140800120(void* table, void* key, void* value, int flags);

// Adds the entry to the table at 0x60 when the source is ready for it.
bool EventSource::FUN_140ff9b40(void* key, void* value)
{
    if (FUN_140ffa6b0())
        return FUN_140800120(table, key, value, 0);
    return false;
}
}   // namespace f4m_140ff9b40

// @f4 0x140ff9ba0
namespace f4m_140ff9ba0 {
// src: PC_PDB_2019 0x140ff9ba0
// CombatAnimation::GetEventData (Game/AI/Combat/CombatAnimation.cpp): time of an animation event in the clip data and
// the clip's translation up to it, scaled by the actor's scale.

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    NiPoint3& operator*=(float s)
    {
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    float GetScale() const;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData;
}

// src: PC_PDB_2019 (BSScrapArray<T>, reduced)
template <class T>
class BSScrapArray
{
public:
    T* pData;
};

namespace AnimationSystemUtils
{
    bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData>& arClipData, const BSFixedString& arEvent,
                                  float& arfTime, bool abLast);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float afTime, NiPoint3& arTranslation);
}

// src: PC_PDB_2019 (TESActionData, reduced)
struct TESActionData
{
    void* vtable;                   // 00
    TESObjectREFR* pSource;         // 08
    char unk10[0x60 - 0x10];
};

// src: PC_PDB_2019 (CombatAnimation, reduced)
class CombatAnimation
{
public:
    bool GetEventData(const BSFixedString& arEvent, float& arfTime, NiPoint3& arTranslation);

protected:
    bool LoadClipData();

public:
    TESActionData ActionData;                                       // 00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;     // 60
};

bool CombatAnimation::GetEventData(const BSFixedString& arEvent, float& arfTime, NiPoint3& arTranslation)
{
    bool bResult = false;
    if (LoadClipData()) {
        if (AnimationSystemUtils::GetEventTimeFromClipData(ClipData, arEvent, arfTime, false)) {
            AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arTranslation);
            arTranslation *= ActionData.pSource->GetScale();
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140ff9ba0

// @f4 0x140ff9c50
namespace f4m_140ff9c50 {
struct Vector3_140ff9c50
{
    float x, y, z;
};

struct Owner_140ff9c50;

struct Sub_140ff9c50
{
    char pad[0x20];
};

struct Object_140ff9c50
{
    char pad000[8];
    Owner_140ff9c50* owner;     // 0x08
    char pad010[0x60 - 0x10];
    Sub_140ff9c50 sub;          // 0x60
};

bool FUN_140ffa6b0(Object_140ff9c50* self);
bool FUN_140800520(Sub_140ff9c50* sub, Vector3_140ff9c50* v);
float FUN_1403f8540(Owner_140ff9c50* owner);

bool FUN_140ff9c50(Object_140ff9c50* self, Vector3_140ff9c50* v)
{
    if (FUN_140ffa6b0(self) && FUN_140800520(&self->sub, v))
    {
        float scale = FUN_1403f8540(self->owner);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
        return true;
    }
    return false;
}
}   // namespace f4m_140ff9c50

// @f4 0x140ff9cd0
namespace f4m_140ff9cd0 {
namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        uint8_t data[16];
    };

    class BSScrapArray
    {
    public:
        UtilsClipData* data;
        uint32_t count;
    };

    bool GetAnimationTimeForDistance(const BSScrapArray& clipData, float distance, float& time);
    void GetTranslationFromClipData(const BSScrapArray& clipData, float time, NiPoint3& translation);
}

class TESObjectREFR
{
public:
    float GetScale() const;
};

class CombatAnimation
{
public:
    bool GetTranslationForDistance(float afDistance, float& arfTime, NiPoint3& arTranslation);

private:
    uint8_t pad00[8];
    TESObjectREFR* reference;
    uint8_t pad10[0x50];
    AnimationSystemUtils::BSScrapArray clipData;
    uint8_t pad80[8];

    bool LoadClipData();
};

bool FUN_140ffa6b0(CombatAnimation* animation);
bool FUN_140801450(const AnimationSystemUtils::BSScrapArray& clipData, float distance, float& time);
void FUN_140800dc0(const AnimationSystemUtils::BSScrapArray& clipData, float time, NiPoint3& translation);
float FUN_1403f8540(const TESObjectREFR* reference);

// src: PC_PDB_2019 0x140ff9cd0
bool CombatAnimation::GetTranslationForDistance(float afDistance, float& arfTime, NiPoint3& arTranslation)
{
    bool result = false;

    if (FUN_140ffa6b0(this)) {
        if (FUN_140801450(clipData, afDistance, arfTime)) {
            FUN_140800dc0(clipData, arfTime, arTranslation);

            float scale = FUN_1403f8540(reference);
            arTranslation.x *= scale;
            arTranslation.y *= scale;
            arTranslation.z *= scale;

            result = true;
        }
    }

    return result;
}
}   // namespace f4m_140ff9cd0

// @f4 0x140ff9d80
namespace f4m_140ff9d80 {
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
    explicit NiPoint3A(DirectX::FXMVECTOR v) { _mm_store_ps(&x, v); }
    operator DirectX::XMVECTOR() const { return _mm_load_ps(&x); }
};

class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    __declspec(align(16)) NiPoint4 m_pEntry[3];
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                   // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;             // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;  // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;// +38
    unsigned char cNotifying;                           // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    NiMatrix3& GetOrientation(NiMatrix3& arOrientation) const;
    float GetScale() const;

    TESObjectCELL* pParentCell;   // +B8
    OBJ_REFR data;                // +C0
};

class BGSActionData
{
public:
    virtual ~BGSActionData();

    TESObjectREFR* pSource;       // +08 guess
    uint64_t uiUnknown10;           // meaning unknown
    uint64_t uiUnknown18;           // meaning unknown
    uint64_t uiUnknown20;           // meaning unknown
    uint64_t uiUnknown28;           // meaning unknown
    uint64_t uiUnknown30;           // meaning unknown
    uint64_t uiUnknown38;           // meaning unknown
    uint64_t uiUnknown40;           // meaning unknown
    uint64_t uiUnknown48;           // meaning unknown
    uint64_t uiUnknown50;           // meaning unknown
    uint64_t uiUnknown58;           // meaning unknown
};

class TESActionData : public BGSActionData
{
};

class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;             // name guessed
    void* data;
    uint32_t capacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

namespace AnimationSystemUtils
{
    struct UtilsClipData;

    bool GetAnimationTimeForDistance(const BSScrapArray<UtilsClipData>& arClipData, float afDistance, float& arfTime);
    void GetTranslationFromClipData(const BSScrapArray<UtilsClipData>& arClipData, float afTime, NiPoint3& arTranslation);
}

class CombatAnimation
{
public:
    enum STATE
    {
    };

    bool GetLocationForDistance(float afDistance, float& arfTime, NiPoint3& arLocation);

protected:
    bool LoadClipData();

    TESActionData ActionData;                                     // +00
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;   // +60
    STATE eState;                                                 // +80
};

// src: PC_PDB_2019 0x140ff9d80
bool CombatAnimation::GetLocationForDistance(float afDistance, float& arfTime, NiPoint3& arLocation)
{
    bool bFound = false;
    if (LoadClipData() && AnimationSystemUtils::GetAnimationTimeForDistance(ClipData, afDistance, arfTime)) {
        AnimationSystemUtils::GetTranslationFromClipData(ClipData, arfTime, arLocation);

        TESObjectREFR* pSource = ActionData.pSource;
        NiMatrix3 orientation;
        const NiMatrix3& rotation = pSource->GetOrientation(orientation);
        const NiPoint3A offset(
            arLocation.x * rotation.m_pEntry[0].x + arLocation.y * rotation.m_pEntry[1].x + arLocation.z * rotation.m_pEntry[2].x,
            arLocation.x * rotation.m_pEntry[0].y + arLocation.y * rotation.m_pEntry[1].y + arLocation.z * rotation.m_pEntry[2].y,
            arLocation.x * rotation.m_pEntry[0].z + arLocation.y * rotation.m_pEntry[1].z + arLocation.z * rotation.m_pEntry[2].z);
        const NiPoint3A scaled(DirectX::XMVectorScale(offset, pSource->GetScale()));
        const NiPoint3A location(DirectX::XMVectorAdd(ActionData.pSource->data.Location, scaled));
        arLocation.x = location.x;
        arLocation.y = location.y;
        arLocation.z = location.z;
        bFound = true;
    }
    return bFound;
}
}   // namespace f4m_140ff9d80

// @f4 0x140ff9ed0
namespace f4m_140ff9ed0 {
struct BSFixedString;
struct CombatAnimation;

bool FUN_140ffa6b0(CombatAnimation* apCombatAnimation);
bool FUN_140800120(const void* apClipData, const BSFixedString& arEvent, float& aftime, bool aCheck);

struct CombatAnimation
{
    uint64_t ActionData[12];
    uint64_t ClipData[4];
    uint8_t eState;

    float FUN_140ff9ed0(const BSFixedString& arEvent);
};

float CombatAnimation::FUN_140ff9ed0(const BSFixedString& arEvent)
{
    float ftime = 0.0f;
    if (FUN_140ffa6b0(this))
    {
        FUN_140800120(ClipData, arEvent, ftime, false);
    }
    return ftime;
}
}   // namespace f4m_140ff9ed0

// @f4 0x140ff9f20
namespace f4m_140ff9f20 {
// The object that owns the queried sub-object.
struct Self
{
    unsigned char pad60[0x60];
    float field60;            // 0x60
};

extern "C" bool FUN_140ffa6b0(void* self);
extern "C" float FUN_140800140(float* value);

// Returns the sub-object's value when the owner is ready, otherwise zero.
extern "C" float FUN_140ff9f20(Self* self)
{
    if (FUN_140ffa6b0(self))
        return FUN_140800140(&self->field60);
    return 0.0f;
}
}   // namespace f4m_140ff9f20
