// src/f4staging/f4blk_140060000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14006c280
namespace f4m_14006c280 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class __declspec(novtable) TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class TESBoundObject;
extern void FUN_140324310(TESBoundObject*);
class __declspec(novtable) TESBoundObject : public TESForm {
    unsigned char boundComponents[0x48];
public:
    TESBoundObject() { FUN_140324310(this); }
};

class BGSProjectile;
class BGSExplosion;
class TESEffectShader;
class BGSArtObject;
class BGSImpactDataSet;

struct BGSDualCastDataDEF {
    BGSProjectile* projectile;
    BGSExplosion* explosion;
    TESEffectShader* effectShader;
    BGSArtObject* hitEffectArt;
    BGSImpactDataSet* impactDataSet;
    unsigned flags;
    BGSDualCastDataDEF() : projectile(0), explosion(0), effectShader(0), hitEffectArt(0), impactDataSet(0), flags(0) {}
};

class BGSDualCastData : public TESBoundObject {
    BGSDualCastDataDEF Data;
public:
    virtual ~BGSDualCastData();
    BGSDualCastData() { formType = 133; }
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<>
// src: PC_PDB_2019 0x14006c280
TESForm* ConcreteFormFactory<BGSDualCastData, 133>::Create() {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSDualCastData), 0, false);
    return new (storage) BGSDualCastData;
}
}   // namespace f4m_14006c280

// @f4 0x14006cea0
namespace f4m_14006cea0 {
// src: PC_PDB_2019 0x14006cea0

class TESForm;

class TESCondition
{
public:
    TESCondition();
    ~TESCondition();
    void Copy(const TESCondition* apCopy, TESForm* apForm);

    unsigned long long unk00;
};

struct EffectSettingFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int noDuration : 1;
    unsigned int noMagnitude : 1;
    unsigned int noArea : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

class EffectSetting
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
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
    EffectSettingFlags flags;
};

struct EffectItemData
{
    float fMagnitude;
    int iArea;
    int iDuration;
};

class EffectItem
{
public:
    void Copy(const EffectItem* apCopy);

    EffectItemData data;
    EffectSetting* pEffectSetting;
    float fRawCost;
    TESCondition Conditions;

private:
    void RecalculateRawCost();
};

void EffectItem::Copy(const EffectItem* apCopy)
{
    pEffectSetting = apCopy->pEffectSetting;
    RecalculateRawCost();

    bool noMagnitude = apCopy->pEffectSetting->flags.noMagnitude;
    float magnitude = noMagnitude ? 0.0f : apCopy->data.fMagnitude;
    bool thisNoMagnitude = pEffectSetting->flags.noMagnitude;
    if (!thisNoMagnitude && magnitude >= 0.0f)
    {
        data.fMagnitude = magnitude;
        RecalculateRawCost();
    }

    bool noArea = apCopy->pEffectSetting->flags.noArea;
    int area = noArea ? 0 : apCopy->data.iArea;
    bool thisNoArea = pEffectSetting->flags.noArea;
    if (!thisNoArea && area >= 0)
    {
        data.iArea = area;
        RecalculateRawCost();
    }

    bool noDuration = apCopy->pEffectSetting->flags.noDuration;
    int duration = noDuration ? 0 : apCopy->data.iDuration;
    bool thisNoDuration = pEffectSetting->flags.noDuration;
    if (!thisNoDuration && duration >= 0)
    {
        data.iDuration = duration;
        RecalculateRawCost();
    }

    if (&apCopy->Conditions)
        Conditions.Copy(&apCopy->Conditions, 0);
    else
    {
        TESCondition condition;
        Conditions.Copy(&condition, 0);
    }
    RecalculateRawCost();
}
}   // namespace f4m_14006cea0
