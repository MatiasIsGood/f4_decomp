// src/f4staging/f4blk_140340000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140348000
namespace f4m_140348000 {
extern uint64_t DAT_1458d4ee8;
extern uint64_t DAT_1458d4f00;
extern uint64_t DAT_1458e3e20[12];

bool FUN_140348000(uint64_t* p) {
    uint64_t v = *p;
    bool found = v == DAT_1458d4ee8 || v == DAT_1458d4f00;
    for (uint32_t i = 0; i < 12 && !found; ++i)
        found = v == DAT_1458e3e20[i];
    return found;
}
}   // namespace f4m_140348000

// @f4 0x140348080
namespace f4m_140348080 {
struct StandInConstructedState {
    void* field_0x00;
    int32_t field_0x08;
    float field_0x0c;
    float field_0x10;
    float field_0x14;
    int32_t field_0x18;
    int32_t field_0x1c;
    float field_0x20;
    int32_t field_0x24;
    int32_t field_0x28;
    bool field_0x2c;
};

StandInConstructedState* FUN_140348080(StandInConstructedState* object) {
    object->field_0x0c = 0.5f;
    object->field_0x10 = 1.0f;
    object->field_0x00 = nullptr;
    object->field_0x08 = 0;
    object->field_0x14 = 0.33f;
    object->field_0x18 = 0;
    object->field_0x1c = 0;
    object->field_0x20 = 0.25f;
    object->field_0x24 = 0;
    object->field_0x28 = 0;
    object->field_0x2c = true;
    return object;
}
}   // namespace f4m_140348080

// @f4 0x1403480c0
namespace f4m_1403480c0 {
struct RecordReader {
  const unsigned char *begin;
  unsigned length;
  const unsigned char *cursor;
  unsigned short version;

  template <class T>
  void read(T &value) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      bytes[i] = *cursor;
      ++cursor;
    }
  }
};

struct VersionedRecord {
  unsigned __int64 reference;
  unsigned values[9];
  unsigned char flags;
};

void FUN_1403480c0(VersionedRecord &record, RecordReader &reader) {
  unsigned reference = 0;
  reader.read(record.values[0]);
  reader.read(record.values[1]);
  reader.read(record.values[2]);
  reader.read(record.values[3]);
  reader.read(record.values[4]);
  if (reader.version >= 85)
    reader.read(record.values[5]);
  if (reader.version >= 102)
    reader.read(record.values[6]);
  reader.read(record.flags);
  if (reader.version >= 80)
    reader.read(reference);
  record.reference = reference;
  if (reader.version >= 126)
    reader.read(record.values[8]);
  if (reader.version >= 126)
    reader.read(record.values[7]);
}
}   // namespace f4m_1403480c0

// @f4 0x1403483f0
namespace f4m_1403483f0 {
// src: PC_PDB_2019 0x1403483f0

class TBO_InstanceData
{
public:
    TBO_InstanceData() { m_uiUnk08 = 0; }

    unsigned int m_uiUnk08;      // 0x08
    unsigned int m_uiUnk0c;      // 0x0c
};

class TESObjectWEAP
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData();

        virtual void Unk() {}

        void* pAttackSound;             // 0x10
        void* pAttackSound2D;           // 0x18
        void* pAttackLoop;              // 0x20
        void* pAttackFailSound;         // 0x28
        void* pIdleSound;               // 0x30
        void* pEquipSound;              // 0x38
        void* pUnEquipSound;            // 0x40
        void* pFastEquipSound;          // 0x48
        void* pBlockBashData;           // 0x50
        void* pImpactDataSet;           // 0x58
        void* pNPCAddAmmoList;          // 0x60
        void* pAmmo;                    // 0x68
        void* pEquipSlot;               // 0x70
        void* pEffect;                  // 0x78
        void* pKeywords;                // 0x80
        void* pAimModel;                // 0x88
        void* pZoomData;                // 0x90
        void* pRangedData;              // 0x98
        void* pEnchantments;            // 0xa0
        void* pMaterialSwapA;           // 0xa8
        void* pDamageTypesA;            // 0xb0
        void* pActorValuesA;            // 0xb8
        float fAttackSeconds;           // 0xc0
        float fReloadSpeed;             // 0xc4
        float fSpeed;                   // 0xc8
        float fReach;                   // 0xcc
        float fMinRange;                // 0xd0
        float fMaxRange;                // 0xd4
        float fAttackDelaySec;          // 0xd8
        float fDamageToWeaponMult;      // 0xdc
        float fOutOfRangeDamageMult;    // 0xe0
        float fSecondaryDamage;         // 0xe4
        float fCriticalChargeBonus;     // 0xe8
        float fWeight;                  // 0xec
        float fSoundLevelMult;          // 0xf0
        float fAttackActionPointCost;   // 0xf4
        float fFullPowerSeconds;        // 0xf8
        float fMinPowerPerShot;         // 0xfc
        float fColorRemappingIndex;     // 0x100
        float fCriticalDamageMult;      // 0x104
        unsigned int eStaggerValue;     // 0x108
        unsigned int uiValue;           // 0x10c
        unsigned int uiFlags;           // 0x110
        unsigned int eSoundLevel;       // 0x114
        unsigned int eHitBehavior;      // 0x118
        void* pSkill;                   // 0x120
        void* pResistance;              // 0x128
        unsigned short usAmmoCapacity;  // 0x130
        unsigned short usAttackDamage;  // 0x132
        unsigned short usRank;          // 0x134
        unsigned char  cAccuracyBonus;  // 0x136
        char           eType;           // 0x137
    };
};

TESObjectWEAP::InstanceData::InstanceData()
{
    pAttackSound = 0;
    pAttackSound2D = 0;
    pAttackLoop = 0;
    pAttackFailSound = 0;
    pIdleSound = 0;
    pEquipSound = 0;
    pUnEquipSound = 0;
    pFastEquipSound = 0;
    pBlockBashData = 0;
    pImpactDataSet = 0;
    pNPCAddAmmoList = 0;
    pAmmo = 0;
    pEquipSlot = 0;
    pEffect = 0;
    pKeywords = 0;
    pAimModel = 0;
    pZoomData = 0;
    pRangedData = 0;
    pEnchantments = 0;
    pMaterialSwapA = 0;
    pDamageTypesA = 0;
    pActorValuesA = 0;
    fAttackSeconds = 0.3f;
    fReloadSpeed = 0.0f;
    fSpeed = 0.0f;
    fReach = 0.0f;
    fMinRange = 500.0f;
    fMaxRange = 2000.0f;
    fAttackDelaySec = 0.0f;
    fDamageToWeaponMult = 1.0f;
    fOutOfRangeDamageMult = 0.5f;
    fSecondaryDamage = 0.0f;
    fCriticalChargeBonus = 0.0f;
    fWeight = 0.0f;
    fSoundLevelMult = 1.0f;
    fAttackActionPointCost = 20.0f;
    fFullPowerSeconds = 0.0f;
    fMinPowerPerShot = 0.0f;
    fColorRemappingIndex = 3.402823466e+38f;
    fCriticalDamageMult = 2.0f;
    eStaggerValue = 2;
    uiValue = 0;
    uiFlags = 0x100;
    eSoundLevel = 1;
    eHitBehavior = 0;
    pSkill = 0;
    pResistance = 0;
    usAmmoCapacity = 0;
    usAttackDamage = 0;
    usRank = 0;
    cAccuracyBonus = 0;
    eType = 0;
}
}   // namespace f4m_1403483f0

// @f4 0x140348520
namespace f4m_140348520 {
extern void* DAT_142c7f318[];
void FUN_140349070(void* apThis);
void FUN_140324160(void* apThis);

void FUN_140348520(void** apThis)
{
	*apThis = DAT_142c7f318;
	FUN_140349070(apThis);
	FUN_140324160(apThis);
}
}   // namespace f4m_140348520

// @f4 0x140348550
namespace f4m_140348550 {
// Assignment of a form's instance data: copies the plain fields, then makes
// the owned sub-objects match the source (copy into, create, or free).

extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* heap, int* initState);

static inline void* HeapAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

static inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void CopyFromTemplate(TESForm* source);

    void SetTemporary();
    bool IsTemporary() const { return (bool)((flags >> 14) & 1); }

    void*    sourceFiles;        // +0x08
    uint32_t flags;              // +0x10
};

class OwnedData50
{
public:
    virtual ~OwnedData50();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyFrom(OwnedData50* source);
};

class OwnedData80
{
public:
    virtual ~OwnedData80();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyFrom(OwnedData80* source);

    uint64_t unk08;
    uint64_t unk10;
    int      count;              // +0x18
};

struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ItemArray;
struct Array98;

OwnedData50* FUN_140138df0(void* memory);
OwnedData80* FUN_140140f00(void* memory);
TESForm*     FUN_1402e4940(void* memory);
TESForm*     FUN_140309ab0(void* memory);
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_140333fe0(HeapArray* source, HeapArray* target);
void FUN_140333e50(HeapArray* source, HeapArray* target);
void CopyItemArray(ItemArray** target, ItemArray* source);
void FUN_140155450(ItemArray** target);

struct InstanceData
{
    uint64_t     unk00;
    uint64_t     unk08;
    void*        unk10;
    void*        unk18;
    void*        unk20;
    void*        unk28;
    void*        unk30;
    void*        unk38;
    void*        unk40;
    void*        unk48;
    OwnedData50* unk50;
    void*        unk58;
    void*        unk60;
    void*        unk68;
    void*        unk70;
    void*        unk78;
    OwnedData80* unk80;
    TESForm*     unk88;
    TESForm*     unk90;
    Array98*     unk98;
    HeapArray*   unka0;
    HeapArray*   unka8;
    ItemArray*   unkb0;
    ItemArray*   unkb8;
    uint32_t     unkc0;
    uint32_t     unkc4;
    uint32_t     unkc8;
    uint32_t     unkcc;
    uint32_t     unkd0;
    uint32_t     unkd4;
    uint32_t     unkd8;
    uint32_t     unkdc;
    uint32_t     unke0;
    uint32_t     unke4;
    uint32_t     unke8;
    uint32_t     unkec;
    uint32_t     unkf0;
    uint32_t     unkf4;
    uint32_t     unkf8;
    uint32_t     unkfc;
    uint32_t     unk100;
    uint32_t     unk104;
    uint32_t     unk108;
    uint32_t     unk10c;
    uint32_t     unk110;
    uint32_t     unk114;
    uint32_t     unk118;
    uint64_t     unk120;
    uint64_t     unk128;
    uint16_t     unk130;
    uint16_t     unk132;
    uint16_t     unk134;
    uint8_t      unk136;
    uint8_t      unk137;

    void FUN_140349150(Array98* source);
    InstanceData& FUN_140348550(const InstanceData& src);
};

InstanceData& InstanceData::FUN_140348550(const InstanceData& src)
{
    unkc8 = src.unkc8;
    unkc4 = src.unkc4;
    unkcc = src.unkcc;
    unkd0 = src.unkd0;
    unkd4 = src.unkd4;
    unkc0 = src.unkc0;
    unkd8 = src.unkd8;
    unkdc = src.unkdc;
    unke0 = src.unke0;
    unk110 = src.unk110;
    unk118 = src.unk118;
    unk120 = src.unk120;
    unk128 = src.unk128;
    unk130 = src.unk130;
    unke4 = src.unke4;
    unke8 = src.unke8;
    unk104 = src.unk104;
    unk137 = src.unk137;
    unkec = src.unkec;
    unk10c = src.unk10c;
    unk132 = src.unk132;
    unk134 = src.unk134;
    unk58 = src.unk58;
    unk68 = src.unk68;
    unk60 = src.unk60;
    unk70 = src.unk70;
    unk78 = src.unk78;
    unk10 = src.unk10;
    unk18 = src.unk18;
    unk20 = src.unk20;
    unk28 = src.unk28;
    unk30 = src.unk30;
    unk38 = src.unk38;
    unk40 = src.unk40;
    unk48 = src.unk48;
    unk114 = src.unk114;
    unkf0 = src.unkf0;
    unk136 = src.unk136;
    unkf4 = src.unkf4;
    unkf8 = src.unkf8;
    unkfc = src.unkfc;
    unk100 = src.unk100;
    unk108 = src.unk108;

    if (src.unk98) {
        FUN_140349150(src.unk98);
    } else {
        HeapFree(unk98);
        unk98 = 0;
    }

    if (src.unk80 && src.unk80->count != 0) {
        if (!unk80) {
            void* memory = HeapAllocate(0x20);
            unk80 = memory ? FUN_140140f00(memory) : 0;
        }
        unk80->CopyFrom(src.unk80);
    } else {
        delete unk80;
        unk80 = 0;
    }

    if (src.unka0 && src.unka0->size > 0) {
        if (!unka0) {
            HeapArray* a = (HeapArray*)HeapAllocate(0x18);
            if (a) {
                FUN_141b10fd0(a);
                FUN_141b10d00(a);
            } else {
                a = 0;
            }
            unka0 = a;
        }
        FUN_140333fe0(src.unka0, unka0);
    } else {
        HeapArray* a = unka0;
        if (a) {
            if (a->data) {
                a->Deallocate();
                a->size = 0;
            }
            FUN_141b10fc0(a);
            FUN_141b11250(a);
            HeapFree(a);
        }
        unka0 = 0;
    }

    if (src.unka8 && src.unka8->size > 0) {
        if (!unka8) {
            HeapArray* a = (HeapArray*)HeapAllocate(0x18);
            if (a) {
                FUN_141b10fd0(a);
                FUN_141b10d00(a);
            } else {
                a = 0;
            }
            unka8 = a;
        }
        FUN_140333e50(src.unka8, unka8);
    } else {
        HeapArray* a = unka8;
        if (a) {
            if (a->data) {
                a->Deallocate();
                a->size = 0;
            }
            FUN_141b10fc0(a);
            FUN_141b11250(a);
            HeapFree(a);
        }
        unka8 = 0;
    }

    if (src.unk50) {
        if (!unk50) {
            void* memory = HeapAllocate(0x18);
            unk50 = memory ? FUN_140138df0(memory) : 0;
        }
        unk50->CopyFrom(src.unk50);
    } else {
        delete unk50;
        unk50 = 0;
    }

    if (src.unk88) {
        if (src.unk88->IsTemporary()) {
            if (!unk88 || !unk88->IsTemporary()) {
                void* memory = HeapAllocate(0x60);
                unk88 = memory ? FUN_1402e4940(memory) : 0;
                unk88->SetTemporary();
            }
            unk88->CopyFromTemplate(src.unk88);
        } else {
            if (unk88 && unk88->IsTemporary())
                delete unk88;
            unk88 = src.unk88;
        }
    } else {
        if (unk88 && unk88->IsTemporary())
            delete unk88;
        unk88 = 0;
    }

    if (src.unk90) {
        if (src.unk90->IsTemporary()) {
            if (!unk90 || !unk90->IsTemporary()) {
                void* memory = HeapAllocate(0x40);
                unk90 = memory ? FUN_140309ab0(memory) : 0;
                unk90->SetTemporary();
            }
            unk90->CopyFromTemplate(src.unk90);
        } else {
            if (unk90 && unk90->IsTemporary())
                delete unk90;
            unk90 = src.unk90;
        }
    } else {
        if (unk90 && unk90->IsTemporary())
            delete unk90;
        unk90 = 0;
    }

    if (src.unkb0)
        CopyItemArray(&unkb0, src.unkb0);
    else
        FUN_140155450(&unkb0);

    if (src.unkb8)
        CopyItemArray(&unkb8, src.unkb8);
    else
        FUN_140155450(&unkb8);

    return *this;
}
}   // namespace f4m_140348550
