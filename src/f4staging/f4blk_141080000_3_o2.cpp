// src/f4staging/f4blk_141080000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141083010
namespace f4m_141083010 {
extern uint32_t DAT_145ad80d4, DAT_145ad80d0;
extern const char DAT_142d5d308[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterStagger; caches the registered type ID.
uint32_t FUN_141083010() {
    if (!(DAT_145ad80d4 & 1)) {
        DAT_145ad80d4 |= 1;
        return DAT_145ad80d0 = FUN_14108a550(DAT_142d5d308);
    }
    return DAT_145ad80d0;
}
}   // namespace f4m_141083010

// @f4 0x141083050
namespace f4m_141083050 {
extern uint32_t DAT_145ad80cc, DAT_145ad80c8;
extern const char DAT_142d5d278[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterSummon; caches the registered type ID.
uint32_t FUN_141083050() {
    if (!(DAT_145ad80cc & 1)) {
        DAT_145ad80cc |= 1;
        return DAT_145ad80c8 = FUN_14108a550(DAT_142d5d278);
    }
    return DAT_145ad80c8;
}
}   // namespace f4m_141083050

// @f4 0x141083090
namespace f4m_141083090 {
extern uint32_t DAT_145ad8114, DAT_145ad8110;
extern const char DAT_142d5d7c8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterTargetEffect; caches the registered type ID.
uint32_t FUN_141083090() {
    if (!(DAT_145ad8114 & 1)) {
        DAT_145ad8114 |= 1;
        return DAT_145ad8110 = FUN_14108a550(DAT_142d5d7c8);
    }
    return DAT_145ad8110;
}
}   // namespace f4m_141083090

// @f4 0x1410830d0
namespace f4m_1410830d0 {
extern uint32_t DAT_145ad80b8;
extern uint32_t DAT_145ad80bc;
uint32_t FUN_14108a550(const char* name);

uint32_t FUN_1410830d0()
{
    if (!(DAT_145ad80bc & 1))
    {
        DAT_145ad80bc |= 1;
        uint32_t casterType = FUN_14108a550("CombatMagicCasterWard");
        DAT_145ad80b8 = casterType;
        return casterType;
    }

    return DAT_145ad80b8;
}
}   // namespace f4m_1410830d0

// @f4 0x141083110
namespace f4m_141083110 {
struct Member141083110 {
    uint64_t value;
};
struct Owner141083110 {
    uint8_t pad00[0x10];
    Member141083110 member;   // 0x10
};
void FUN_14107f370(Member141083110* member, void* const* item);

void FUN_141083110(Owner141083110* owner, void* item)
{
    FUN_14107f370(&owner->member, &item);
}
}   // namespace f4m_141083110

// @f4 0x141083130
namespace f4m_141083130 {
// BSTScatterTableEntry<unsigned___int64, CombatMagicEffectData*>: one slot of the hash table.
struct UInt64CombatMagicEffectDataEntry {
    uint64_t key;
    void* value;
    UInt64CombatMagicEffectDataEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values CombatMagicEffectData*: the counts of a hash table.
struct UInt64CombatMagicEffectDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64CombatMagicEffectDataEntry* GetNewEntry(UInt64CombatMagicEffectDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64CombatMagicEffectDataEntry* UInt64CombatMagicEffectDataEntryKernel::GetNewEntry(UInt64CombatMagicEffectDataEntry* entries)
{
    UInt64CombatMagicEffectDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141083130

// @f4 0x141083190
namespace f4m_141083190 {
void FUN_14107fc10();

void FUN_141083190(void)
{
    FUN_14107fc10();
    return;
}
}   // namespace f4m_141083190

// @f4 0x1410831a0
namespace f4m_1410831a0 {
void FUN_14107fcd0();

void FUN_1410831a0(void)
{
    FUN_14107fcd0();
    return;
}
}   // namespace f4m_1410831a0

// @f4 0x1410831b0
namespace f4m_1410831b0 {
void FUN_14107fd90();

void FUN_1410831b0(void)
{
    FUN_14107fd90();
    return;
}
}   // namespace f4m_1410831b0

// @f4 0x1410831c0
namespace f4m_1410831c0 {
void FUN_14107fe50();

void FUN_1410831c0(void)
{
    FUN_14107fe50();
    return;
}
}   // namespace f4m_1410831c0

// @f4 0x1410831d0
namespace f4m_1410831d0 {
void FUN_14107ff10();

void FUN_1410831d0(void)
{
    FUN_14107ff10();
    return;
}
}   // namespace f4m_1410831d0

// @f4 0x1410831e0
namespace f4m_1410831e0 {
void FUN_14107ffd0();

void FUN_1410831e0(void)
{
    FUN_14107ffd0();
    return;
}
}   // namespace f4m_1410831e0

// @f4 0x1410831f0
namespace f4m_1410831f0 {
void FUN_141080090();

void FUN_1410831f0(void)
{
    FUN_141080090();
    return;
}
}   // namespace f4m_1410831f0

// @f4 0x141083200
namespace f4m_141083200 {
void FUN_141080150();

void FUN_141083200(void)
{
    FUN_141080150();
    return;
}
}   // namespace f4m_141083200

// @f4 0x141083210
namespace f4m_141083210 {
void FUN_141080210();

void FUN_141083210(void)
{
    FUN_141080210();
    return;
}
}   // namespace f4m_141083210

// @f4 0x141083220
namespace f4m_141083220 {
void FUN_1410802d0();

void FUN_141083220(void)
{
    FUN_1410802d0();
    return;
}
}   // namespace f4m_141083220

// @f4 0x141083230
namespace f4m_141083230 {
void FUN_141080390();

void FUN_141083230(void)
{
    FUN_141080390();
    return;
}
}   // namespace f4m_141083230

// @f4 0x141083240
namespace f4m_141083240 {
void FUN_141080450();

void FUN_141083240(void)
{
    FUN_141080450();
    return;
}
}   // namespace f4m_141083240

// @f4 0x141083250
namespace f4m_141083250 {
void FUN_141080510();

void FUN_141083250(void)
{
    FUN_141080510();
    return;
}
}   // namespace f4m_141083250

// @f4 0x141083260
namespace f4m_141083260 {
void FUN_1410805d0();

void FUN_141083260(void)
{
    FUN_1410805d0();
    return;
}
}   // namespace f4m_141083260

// @f4 0x141083270
namespace f4m_141083270 {
void FUN_141080690();

void FUN_141083270(void)
{
    FUN_141080690();
    return;
}
}   // namespace f4m_141083270

// @f4 0x141083280
namespace f4m_141083280 {
void FUN_141080750();

void FUN_141083280(void)
{
    FUN_141080750();
    return;
}
}   // namespace f4m_141083280

// @f4 0x141083290
namespace f4m_141083290 {
void FUN_141080810();

void FUN_141083290(void)
{
    FUN_141080810();
    return;
}
}   // namespace f4m_141083290

// @f4 0x1410832a0
namespace f4m_1410832a0 {
void FUN_1410808d0();

void FUN_1410832a0(void)
{
    FUN_1410808d0();
    return;
}
}   // namespace f4m_1410832a0

// @f4 0x1410832b0
namespace f4m_1410832b0 {
void FUN_141080990();

void FUN_1410832b0(void)
{
    FUN_141080990();
    return;
}
}   // namespace f4m_1410832b0

// @f4 0x1410832c0
namespace f4m_1410832c0 {
void FUN_141080a50();

void FUN_1410832c0(void)
{
    FUN_141080a50();
    return;
}
}   // namespace f4m_1410832c0

// @f4 0x1410832d0
namespace f4m_1410832d0 {
// src: PC_PDB_2019 0x1410832d0
class CombatInventoryItemPotion;
class CombatMagicCasterLight;
class CombatMagicCasterDisarm;

template <class Item, class Caster>
class CombatInventoryItemMagicT
{
public:
    static unsigned int GetClassType();
    virtual unsigned int GetObjectType() const;
};

// src: PC_PDB_2019 0x1410832d0
template <>
unsigned int CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>::GetObjectType() const
{
    return CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>::GetClassType();
}
}   // namespace f4m_1410832d0

// @f4 0x1410832e0
namespace f4m_1410832e0 {
void FUN_141080bd0();

void FUN_1410832e0(void)
{
    FUN_141080bd0();
    return;
}
}   // namespace f4m_1410832e0

// @f4 0x1410832f0
namespace f4m_1410832f0 {
void FUN_141080c90();

void FUN_1410832f0(void)
{
    FUN_141080c90();
    return;
}
}   // namespace f4m_1410832f0

// @f4 0x141083300
namespace f4m_141083300 {
void FUN_141080d50();

void FUN_141083300(void)
{
    FUN_141080d50();
    return;
}
}   // namespace f4m_141083300

// @f4 0x141083310
namespace f4m_141083310 {
void FUN_141080e10();

void FUN_141083310(void)
{
    FUN_141080e10();
    return;
}
}   // namespace f4m_141083310

// @f4 0x141083320
namespace f4m_141083320 {
void FUN_141080ed0();

void FUN_141083320(void)
{
    FUN_141080ed0();
    return;
}
}   // namespace f4m_141083320

// @f4 0x141083330
namespace f4m_141083330 {
void FUN_141080f90();

void FUN_141083330(void)
{
    FUN_141080f90();
    return;
}
}   // namespace f4m_141083330

// @f4 0x141083340
namespace f4m_141083340 {
void FUN_141081050();

void FUN_141083340(void)
{
    FUN_141081050();
    return;
}
}   // namespace f4m_141083340

// @f4 0x141083350
namespace f4m_141083350 {
void FUN_141081110();

void FUN_141083350(void)
{
    FUN_141081110();
    return;
}
}   // namespace f4m_141083350

// @f4 0x141083360
namespace f4m_141083360 {
void FUN_1410811d0();

void FUN_141083360(void)
{
    FUN_1410811d0();
    return;
}
}   // namespace f4m_141083360

// @f4 0x141083370
namespace f4m_141083370 {
void FUN_141081290();

void FUN_141083370(void)
{
    FUN_141081290();
    return;
}
}   // namespace f4m_141083370

// @f4 0x141083380
namespace f4m_141083380 {
// src: PC_PDB_2019 0x141083380
class CombatInventoryItemPotion;
class CombatMagicCasterWard;

template <class Item, class Caster>
class CombatInventoryItemMagicT
{
public:
    static unsigned int GetClassType();
    virtual unsigned int GetObjectType() const;
};

template <>
unsigned int CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>::GetObjectType() const
{
    return GetClassType();
}
}   // namespace f4m_141083380

// @f4 0x141083390
namespace f4m_141083390 {
void FUN_141081410();

void FUN_141083390(void)
{
    FUN_141081410();
    return;
}
}   // namespace f4m_141083390

// @f4 0x1410833a0
namespace f4m_1410833a0 {
void FUN_1410814d0();

void FUN_1410833a0(void)
{
    FUN_1410814d0();
    return;
}
}   // namespace f4m_1410833a0

// @f4 0x1410833b0
namespace f4m_1410833b0 {
void FUN_141081590();

void FUN_1410833b0(void)
{
    FUN_141081590();
    return;
}
}   // namespace f4m_1410833b0

// @f4 0x1410833c0
namespace f4m_1410833c0 {
void FUN_141081650();

void FUN_1410833c0(void)
{
    FUN_141081650();
    return;
}
}   // namespace f4m_1410833c0

// @f4 0x1410833d0
namespace f4m_1410833d0 {
void FUN_141081710();

void FUN_1410833d0(void)
{
    FUN_141081710();
    return;
}
}   // namespace f4m_1410833d0

// @f4 0x1410833e0
namespace f4m_1410833e0 {
void FUN_1410817d0();

void FUN_1410833e0(void)
{
    FUN_1410817d0();
    return;
}
}   // namespace f4m_1410833e0

// @f4 0x1410833f0
namespace f4m_1410833f0 {
void FUN_141081890();

void FUN_1410833f0(void)
{
    FUN_141081890();
    return;
}
}   // namespace f4m_1410833f0

// @f4 0x141083400
namespace f4m_141083400 {
void FUN_141081950();

void FUN_141083400(void)
{
    FUN_141081950();
    return;
}
}   // namespace f4m_141083400

// @f4 0x141083410
namespace f4m_141083410 {
void FUN_141081a10();

void FUN_141083410(void)
{
    FUN_141081a10();
    return;
}
}   // namespace f4m_141083410

// @f4 0x141083420
namespace f4m_141083420 {
void FUN_141081ad0();

void FUN_141083420(void)
{
    FUN_141081ad0();
    return;
}
}   // namespace f4m_141083420

// @f4 0x141083430
namespace f4m_141083430 {
void FUN_141081b90();

void FUN_141083430(void)
{
    FUN_141081b90();
    return;
}
}   // namespace f4m_141083430

// @f4 0x141083440
namespace f4m_141083440 {
void FUN_141081c50();

void FUN_141083440(void)
{
    FUN_141081c50();
    return;
}
}   // namespace f4m_141083440

// @f4 0x141083450
namespace f4m_141083450 {
void FUN_141081d10();

void FUN_141083450(void)
{
    FUN_141081d10();
    return;
}
}   // namespace f4m_141083450

// @f4 0x141083460
namespace f4m_141083460 {
void FUN_141081dd0();

void FUN_141083460(void)
{
    FUN_141081dd0();
    return;
}
}   // namespace f4m_141083460

// @f4 0x141083470
namespace f4m_141083470 {
extern "C" unsigned int FUN_141081e90();
// src: PC_PDB_2019 0x141083470
unsigned int FUN_141083470() { return FUN_141081e90(); }
}   // namespace f4m_141083470

// @f4 0x141083480
namespace f4m_141083480 {
void FUN_141081f50();

void FUN_141083480(void)
{
    FUN_141081f50();
    return;
}
}   // namespace f4m_141083480

// @f4 0x141083490
namespace f4m_141083490 {
void FUN_141082010();

void FUN_141083490(void)
{
    FUN_141082010();
    return;
}
}   // namespace f4m_141083490

// @f4 0x1410834a0
namespace f4m_1410834a0 {
void FUN_1410820d0();

void FUN_1410834a0(void)
{
    FUN_1410820d0();
    return;
}
}   // namespace f4m_1410834a0

// @f4 0x1410834b0
namespace f4m_1410834b0 {
void FUN_141082190();

void FUN_1410834b0(void)
{
    FUN_141082190();
    return;
}
}   // namespace f4m_1410834b0

// @f4 0x1410834c0
namespace f4m_1410834c0 {
void FUN_141082250();

void FUN_1410834c0(void)
{
    FUN_141082250();
    return;
}
}   // namespace f4m_1410834c0

// @f4 0x1410834d0
namespace f4m_1410834d0 {
void FUN_141082310();

void FUN_1410834d0(void)
{
    FUN_141082310();
    return;
}
}   // namespace f4m_1410834d0

// @f4 0x1410834e0
namespace f4m_1410834e0 {
void FUN_1410823d0();

void FUN_1410834e0(void)
{
    FUN_1410823d0();
    return;
}
}   // namespace f4m_1410834e0

// @f4 0x1410834f0
namespace f4m_1410834f0 {
void FUN_141082490();

void FUN_1410834f0(void)
{
    FUN_141082490();
    return;
}
}   // namespace f4m_1410834f0

// @f4 0x141083500
namespace f4m_141083500 {
void FUN_141082550();

void FUN_141083500(void)
{
    FUN_141082550();
    return;
}
}   // namespace f4m_141083500

// @f4 0x141083510
namespace f4m_141083510 {
void FUN_141082610();

void FUN_141083510(void)
{
    FUN_141082610();
    return;
}
}   // namespace f4m_141083510

// @f4 0x141083520
namespace f4m_141083520 {
void FUN_1410826d0();

void FUN_141083520(void)
{
    FUN_1410826d0();
    return;
}
}   // namespace f4m_141083520

// @f4 0x141083530
namespace f4m_141083530 {
void FUN_141082790();

void FUN_141083530(void)
{
    FUN_141082790();
    return;
}
}   // namespace f4m_141083530

// @f4 0x141083540
namespace f4m_141083540 {
void FUN_141082850();

void FUN_141083540(void)
{
    FUN_141082850();
    return;
}
}   // namespace f4m_141083540

// @f4 0x141083550
namespace f4m_141083550 {
void FUN_141082910();

void FUN_141083550(void)
{
    FUN_141082910();
    return;
}
}   // namespace f4m_141083550

// @f4 0x141083560
namespace f4m_141083560 {
void FUN_1410829d0();

void FUN_141083560(void)
{
    FUN_1410829d0();
    return;
}
}   // namespace f4m_141083560

// @f4 0x141083570
namespace f4m_141083570 {
void FUN_141082a90();

void FUN_141083570(void)
{
    FUN_141082a90();
    return;
}
}   // namespace f4m_141083570

// @f4 0x141083580
namespace f4m_141083580 {
void FUN_141082b50();

void FUN_141083580(void)
{
    FUN_141082b50();
    return;
}
}   // namespace f4m_141083580

// @f4 0x141083590
namespace f4m_141083590 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_141083590(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_141083590

// @f4 0x1410835b0
namespace f4m_1410835b0 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_1410835b0(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace f4m_1410835b0

// @f4 0x1410835d0
namespace f4m_1410835d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1410835d0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1410835d0

// @f4 0x1410835e0
namespace f4m_1410835e0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_1410835e0(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1410835e0

// @f4 0x141083600
namespace f4m_141083600 {
// Does nothing (an empty override or callback).
void FUN_141083600()
{
}
}   // namespace f4m_141083600

// @f4 0x141083610
namespace f4m_141083610 {
// FUN_141083610: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
struct Self141083610 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    void* f40; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
};
void* FUN_141083610(Self141083610* self) { return &self->value80; }
}   // namespace f4m_141083610

// @f4 0x141083620
namespace f4m_141083620 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_141083620(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141083620

// @f4 0x141083630
namespace f4m_141083630 {
struct Self141083630 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float FUN_141083630(Self141083630* self)
{
    return self->value;
}
}   // namespace f4m_141083630

// @f4 0x141083640
namespace f4m_141083640 {
struct Obj {
    char m_pad[0x40];
    float m_value;
};

float FUN_141083640(Obj* self) { return self->m_value; }
}   // namespace f4m_141083640

// @f4 0x141083650
namespace f4m_141083650 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_141083650(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_141083650

// @f4 0x141083660
namespace f4m_141083660 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

unsigned int FUN_141083660(UnkObject* self) {
    return self->unk05;
}
}   // namespace f4m_141083660

// @f4 0x141083670
namespace f4m_141083670 {
extern void* DAT_145ad8330;

void* FUN_141083670()
{
    return DAT_145ad8330;
}
}   // namespace f4m_141083670

// @f4 0x141083680
namespace f4m_141083680 {
extern void* DAT_145ad8330;

void* FUN_141083680()
{
    return DAT_145ad8330;
}
}   // namespace f4m_141083680

// @f4 0x141083690
namespace f4m_141083690 {
extern char DAT_145ad8330;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141083690() const;
};

const void* BGSProcedureRangeExecState::FUN_141083690() const
{
    return &DAT_145ad8330;
}
}   // namespace f4m_141083690

// @f4 0x1410836a0
namespace f4m_1410836a0 {
void* FUN_1410836a0(void* value)
{
    return value;
}
}   // namespace f4m_1410836a0

// @f4 0x1410836b0
namespace f4m_1410836b0 {
void* FUN_1410836b0(void* value)
{
    return value;
}
}   // namespace f4m_1410836b0

// @f4 0x1410836c0
namespace f4m_1410836c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_1410836c0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1410836c0

// @f4 0x1410836d0
namespace f4m_1410836d0 {
struct Obj {
    char m_pad[0x44];
    float m_value;
};

float FUN_1410836d0(Obj* self) { return self->m_value; }
}   // namespace f4m_1410836d0

// @f4 0x1410836e0
namespace f4m_1410836e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_1410836e0(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1410836e0

// @f4 0x1410836f0
namespace f4m_1410836f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

unsigned int FUN_1410836f0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1410836f0

// @f4 0x141083700
namespace f4m_141083700 {
extern char DAT_1437b9b70;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141083700() const;
};

const void* BGSProcedureRangeExecState::FUN_141083700() const
{
    return &DAT_1437b9b70;
}
}   // namespace f4m_141083700

// @f4 0x141083710
namespace f4m_141083710 {
struct Self141083710 {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned - copies the field at 0x14 through an out pointer
int* FUN_141083710(Self141083710* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace f4m_141083710

// @f4 0x141083720
namespace f4m_141083720 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141083720(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141083720

// @f4 0x141083730
namespace f4m_141083730 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141083730(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141083730

// @f4 0x141083740
namespace f4m_141083740 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141083880(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141083740(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141083880(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141083740

// @f4 0x141083880
namespace f4m_141083880 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_141083130(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_141083880(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_141083130(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_141083880

// @f4 0x1410839d0
namespace f4m_1410839d0 {
struct HashMap_1410839d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14105d010(HashMap_1410839d0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141083740(HashMap_1410839d0* map);

void FUN_1410839d0(HashMap_1410839d0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14105d010(map, map->entries, keyHash, key, value, &result))
        FUN_141083740(map);
}
}   // namespace f4m_1410839d0

// @f4 0x141083ac0
namespace f4m_141083ac0 {
class CombatInventoryItemMagic;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ac0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterArmor>* object)
{
}
}   // namespace f4m_141083ac0

// @f4 0x141083ad0
namespace f4m_141083ad0 {
class CombatInventoryItemMagic;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ad0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace f4m_141083ad0

// @f4 0x141083ae0
namespace f4m_141083ae0 {
class CombatInventoryItemMagic;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ae0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterChameleon>* object)
{
}
}   // namespace f4m_141083ae0

// @f4 0x141083af0
namespace f4m_141083af0 {
class CombatInventoryItemMagic;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083af0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterCloak>* object)
{
}
}   // namespace f4m_141083af0

// @f4 0x141083b00
namespace f4m_141083b00 {
class CombatInventoryItemMagic;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083b00(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterDisarm>* object)
{
}
}   // namespace f4m_141083b00

// @f4 0x141083b10
namespace f4m_141083b10 {
class CombatInventoryItemMagic;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083b10(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace f4m_141083b10

// @f4 0x141083b20
namespace f4m_141083b20 {
class CombatInventoryItemMagic;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083b20(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterLight>* object)
{
}
}   // namespace f4m_141083b20

// @f4 0x141083b30
namespace f4m_141083b30 {
class CombatInventoryItemMagic;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083b30(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>* object)
{
}
}   // namespace f4m_141083b30

// @f4 0x141083b40
namespace f4m_141083b40 {
class CombatInventoryItemMagic;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083b40(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterParalyze>* object)
{
}
}   // namespace f4m_141083b40

// @f4 0x141083b50
namespace f4m_141083b50 {
class CombatInventoryItemMagic;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083b50(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>* object)
{
}
}   // namespace f4m_141083b50

// @f4 0x141083b60
namespace f4m_141083b60 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float FUN_14123db00(void* source);                                                // the computed value
void FUN_1409bb070(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float DAT_145ac7a08;   // the fixed first value
extern uint8_t DAT_145ad7af0;   // the key

// src: the function's name is not known. Passes {DAT_145ac7a08, FUN_14123db00(the owner's source)} under the key DAT_145ad7af0 to
// the event's target.
void FUN_141083b60(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = FUN_14123db00(owner->middle->inner->source);
    ComputedFloatPair pair = { DAT_145ac7a08, value };
    FUN_1409bb070(event->target, &DAT_145ad7af0, &pair);
}
}   // namespace f4m_141083b60

// @f4 0x141083bb0
namespace f4m_141083bb0 {
class CombatInventoryItemMagic;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083bb0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterScript>* object)
{
}
}   // namespace f4m_141083bb0

// @f4 0x141083bc0
namespace f4m_141083bc0 {
class CombatInventoryItemMagic;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083bc0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterStagger>* object)
{
}
}   // namespace f4m_141083bc0

// @f4 0x141083bd0
namespace f4m_141083bd0 {
class CombatInventoryItemMagic;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083bd0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterSummon>* object)
{
}
}   // namespace f4m_141083bd0

// @f4 0x141083be0
namespace f4m_141083be0 {
class CombatInventoryItemMagic;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083be0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace f4m_141083be0

// @f4 0x141083bf0
namespace f4m_141083bf0 {
class CombatInventoryItemMagic;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083bf0(CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterWard>* object)
{
}
}   // namespace f4m_141083bf0

// @f4 0x141083c00
namespace f4m_141083c00 {
class CombatInventoryItemPotion;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c00(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterArmor>* object)
{
}
}   // namespace f4m_141083c00

// @f4 0x141083c10
namespace f4m_141083c10 {
class CombatInventoryItemPotion;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c10(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace f4m_141083c10

// @f4 0x141083c20
namespace f4m_141083c20 {
class CombatInventoryItemPotion;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c20(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterChameleon>* object)
{
}
}   // namespace f4m_141083c20

// @f4 0x141083c30
namespace f4m_141083c30 {
class CombatInventoryItemPotion;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c30(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterCloak>* object)
{
}
}   // namespace f4m_141083c30

// @f4 0x141083c40
namespace f4m_141083c40 {
class CombatInventoryItemPotion;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c40(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterDisarm>* object)
{
}
}   // namespace f4m_141083c40

// @f4 0x141083c50
namespace f4m_141083c50 {
class CombatInventoryItemPotion;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c50(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace f4m_141083c50

// @f4 0x141083c60
namespace f4m_141083c60 {
class CombatInventoryItemPotion;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c60(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterLight>* object)
{
}
}   // namespace f4m_141083c60

// @f4 0x141083c70
namespace f4m_141083c70 {
class CombatInventoryItemPotion;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c70(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterOffensive>* object)
{
}
}   // namespace f4m_141083c70

// @f4 0x141083c80
namespace f4m_141083c80 {
class CombatInventoryItemPotion;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c80(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterParalyze>* object)
{
}
}   // namespace f4m_141083c80

// @f4 0x141083c90
namespace f4m_141083c90 {
class CombatInventoryItemPotion;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083c90(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>* object)
{
}
}   // namespace f4m_141083c90

// @f4 0x141083ca0
namespace f4m_141083ca0 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float FUN_14123db00(void* source);                                                // the computed value
void FUN_1409bb070(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float DAT_145ac7a08;   // the fixed first value
extern uint8_t DAT_145ad7af0;   // the key

// src: the function's name is not known. Passes {DAT_145ac7a08, FUN_14123db00(the owner's source)} under the key DAT_145ad7af0 to
// the event's target.
void FUN_141083ca0(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = FUN_14123db00(owner->middle->inner->source);
    ComputedFloatPair pair = { DAT_145ac7a08, value };
    FUN_1409bb070(event->target, &DAT_145ad7af0, &pair);
}
}   // namespace f4m_141083ca0

// @f4 0x141083cf0
namespace f4m_141083cf0 {
class CombatInventoryItemPotion;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083cf0(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterScript>* object)
{
}
}   // namespace f4m_141083cf0

// @f4 0x141083d00
namespace f4m_141083d00 {
class CombatInventoryItemPotion;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d00(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterStagger>* object)
{
}
}   // namespace f4m_141083d00

// @f4 0x141083d10
namespace f4m_141083d10 {
class CombatInventoryItemPotion;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d10(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterSummon>* object)
{
}
}   // namespace f4m_141083d10

// @f4 0x141083d20
namespace f4m_141083d20 {
class CombatInventoryItemPotion;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d20(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace f4m_141083d20

// @f4 0x141083d30
namespace f4m_141083d30 {
class CombatInventoryItemPotion;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d30(CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterWard>* object)
{
}
}   // namespace f4m_141083d30

// @f4 0x141083d40
namespace f4m_141083d40 {
class CombatInventoryItemScroll;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d40(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterArmor>* object)
{
}
}   // namespace f4m_141083d40

// @f4 0x141083d50
namespace f4m_141083d50 {
class CombatInventoryItemScroll;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d50(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace f4m_141083d50

// @f4 0x141083d60
namespace f4m_141083d60 {
class CombatInventoryItemScroll;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d60(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterChameleon>* object)
{
}
}   // namespace f4m_141083d60

// @f4 0x141083d70
namespace f4m_141083d70 {
class CombatInventoryItemScroll;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d70(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterCloak>* object)
{
}
}   // namespace f4m_141083d70

// @f4 0x141083d80
namespace f4m_141083d80 {
class CombatInventoryItemScroll;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d80(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterDisarm>* object)
{
}
}   // namespace f4m_141083d80

// @f4 0x141083d90
namespace f4m_141083d90 {
class CombatInventoryItemScroll;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083d90(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace f4m_141083d90

// @f4 0x141083da0
namespace f4m_141083da0 {
class CombatInventoryItemScroll;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083da0(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterLight>* object)
{
}
}   // namespace f4m_141083da0

// @f4 0x141083db0
namespace f4m_141083db0 {
class CombatInventoryItemScroll;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083db0(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterOffensive>* object)
{
}
}   // namespace f4m_141083db0

// @f4 0x141083dc0
namespace f4m_141083dc0 {
class CombatInventoryItemScroll;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083dc0(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>* object)
{
}
}   // namespace f4m_141083dc0

// @f4 0x141083dd0
namespace f4m_141083dd0 {
class CombatInventoryItemScroll;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083dd0(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>* object)
{
}
}   // namespace f4m_141083dd0

// @f4 0x141083de0
namespace f4m_141083de0 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float FUN_14123db00(void* source);                                                // the computed value
void FUN_1409bb070(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float DAT_145ac7a08;   // the fixed first value
extern uint8_t DAT_145ad7af0;   // the key

// src: the function's name is not known. Passes {DAT_145ac7a08, FUN_14123db00(the owner's source)} under the key DAT_145ad7af0 to
// the event's target.
void FUN_141083de0(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = FUN_14123db00(owner->middle->inner->source);
    ComputedFloatPair pair = { DAT_145ac7a08, value };
    FUN_1409bb070(event->target, &DAT_145ad7af0, &pair);
}
}   // namespace f4m_141083de0

// @f4 0x141083e30
namespace f4m_141083e30 {
class CombatInventoryItemScroll;

class CombatMagicCasterScript;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083e30(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterScript>* object)
{
}
}   // namespace f4m_141083e30

// @f4 0x141083e40
namespace f4m_141083e40 {
class CombatInventoryItemScroll;

class CombatMagicCasterStagger;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083e40(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterStagger>* object)
{
}
}   // namespace f4m_141083e40

// @f4 0x141083e50
namespace f4m_141083e50 {
class CombatInventoryItemScroll;

class CombatMagicCasterSummon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083e50(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterSummon>* object)
{
}
}   // namespace f4m_141083e50

// @f4 0x141083e60
namespace f4m_141083e60 {
class CombatInventoryItemScroll;

class CombatMagicCasterTargetEffect;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083e60(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterTargetEffect>* object)
{
}
}   // namespace f4m_141083e60

// @f4 0x141083e70
namespace f4m_141083e70 {
class CombatInventoryItemScroll;

class CombatMagicCasterWard;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083e70(CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterWard>* object)
{
}
}   // namespace f4m_141083e70

// @f4 0x141083e80
namespace f4m_141083e80 {
class CombatInventoryItemStaff;

class CombatMagicCasterArmor;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083e80(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor>* object)
{
}
}   // namespace f4m_141083e80

// @f4 0x141083e90
namespace f4m_141083e90 {
class CombatInventoryItemStaff;

class CombatMagicCasterBoundItem;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083e90(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterBoundItem>* object)
{
}
}   // namespace f4m_141083e90

// @f4 0x141083ea0
namespace f4m_141083ea0 {
class CombatInventoryItemStaff;

class CombatMagicCasterChameleon;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ea0(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterChameleon>* object)
{
}
}   // namespace f4m_141083ea0

// @f4 0x141083eb0
namespace f4m_141083eb0 {
class CombatInventoryItemStaff;

class CombatMagicCasterCloak;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083eb0(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterCloak>* object)
{
}
}   // namespace f4m_141083eb0

// @f4 0x141083ec0
namespace f4m_141083ec0 {
class CombatInventoryItemStaff;

class CombatMagicCasterDisarm;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ec0(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterDisarm>* object)
{
}
}   // namespace f4m_141083ec0

// @f4 0x141083ed0
namespace f4m_141083ed0 {
class CombatInventoryItemStaff;

class CombatMagicCasterInvisibility;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ed0(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterInvisibility>* object)
{
}
}   // namespace f4m_141083ed0

// @f4 0x141083ee0
namespace f4m_141083ee0 {
class CombatInventoryItemStaff;

class CombatMagicCasterLight;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ee0(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterLight>* object)
{
}
}   // namespace f4m_141083ee0

// @f4 0x141083ef0
namespace f4m_141083ef0 {
class CombatInventoryItemStaff;

class CombatMagicCasterOffensive;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083ef0(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterOffensive>* object)
{
}
}   // namespace f4m_141083ef0

// @f4 0x141083f00
namespace f4m_141083f00 {
class CombatInventoryItemStaff;

class CombatMagicCasterParalyze;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083f00(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterParalyze>* object)
{
}
}   // namespace f4m_141083f00

// @f4 0x141083f10
namespace f4m_141083f10 {
class CombatInventoryItemStaff;

class CombatMagicCasterReanimate;

template <class T0, class T1> class CombatInventoryItemMagicT;

// src: RTTI (slot 15 of CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141083f10(CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>* object)
{
}
}   // namespace f4m_141083f10

// @f4 0x141083f20
namespace f4m_141083f20 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float FUN_14123db00(void* source);                                                // the computed value
void FUN_1409bb070(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float DAT_145ac7a08;   // the fixed first value
extern uint8_t DAT_145ad7af0;   // the key

// src: the function's name is not known. Passes {DAT_145ac7a08, FUN_14123db00(the owner's source)} under the key DAT_145ad7af0 to
// the event's target.
void FUN_141083f20(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = FUN_14123db00(owner->middle->inner->source);
    ComputedFloatPair pair = { DAT_145ac7a08, value };
    FUN_1409bb070(event->target, &DAT_145ad7af0, &pair);
}
}   // namespace f4m_141083f20

// @f4 0x141083f70
namespace f4m_141083f70 {
// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterScript>,
// virtual function slot 15. Default no-op behavior.
void FUN_141083f70()
{
}
}   // namespace f4m_141083f70

// @f4 0x141083f80
namespace f4m_141083f80 {
// Does nothing (an empty override or callback).
void FUN_141083f80()
{
}
}   // namespace f4m_141083f80

// @f4 0x141083f90
namespace f4m_141083f90 {
// Does nothing (an empty override or callback).
void FUN_141083f90()
{
}
}   // namespace f4m_141083f90

// @f4 0x141083fa0
namespace f4m_141083fa0 {
// Does nothing (an empty override or callback).
void FUN_141083fa0()
{
}
}   // namespace f4m_141083fa0

// @f4 0x141083fb0
namespace f4m_141083fb0 {
// Does nothing (an empty override or callback).
void FUN_141083fb0()
{
}
}   // namespace f4m_141083fb0

// @f4 0x141083fc0
namespace f4m_141083fc0 {
// Does nothing (an empty override or callback).
void FUN_141083fc0()
{
}
}   // namespace f4m_141083fc0

// @f4 0x141083fd0
namespace f4m_141083fd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_141083fd0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_141083fd0

// @f4 0x141083ff0
namespace f4m_141083ff0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_141083ff0(void **item);
};

bool HolderStub::FUN_141083ff0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_141083ff0
