// src/f4staging/f4blk_141050000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "NiPointer.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include <stddef.h>

// @f4 0x141054010
namespace f4m_141054010 {
struct Weapon;
struct ContextGate;

struct HandleReference {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceState;
};

struct ObjectReference {
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    void* baseObject;
    HandleReference handleReference;
};

struct TargetSource {
    uint8_t sourceState[0x68];
    uint32_t targetHandle;
    uint8_t targetingState[0x10c];
    ObjectReference* target;
};

struct DamageScale {
    void* dispatch;
    float multiplier;
};

struct DamageSettings {
    void* dispatch;
    void* owner;
    DamageScale* scale;
};

struct AttackInfo {
    void* attacker;
    void* combatState;
    Weapon* weapon;
    TargetSource* targetSource;
    void* animation;
    void* attackData;
    ContextGate* activeAttack;
    void* effect;
    DamageSettings* settings;

    float FUN_141054010();
};

extern uint32_t DAT_1438cce04;
extern bool FUN_140023870(const uint32_t* handle, ObjectReference** target);
extern void* FUN_140c73650(Weapon* weapon, int32_t slot);
extern float FUN_140078da0(Weapon* weapon, ObjectReference* target);
extern bool FUN_140c737e0(Weapon* weapon, int32_t slot);

struct AttackTarget {
    ObjectReference* retained;
    ObjectReference* selected;
    ObjectReference* direct;
    uint32_t handle;

    void Resolve(const TargetSource& source) {
        uint32_t sourceHandle = source.targetHandle;
        ObjectReference* directTarget = source.target;
        const uint32_t& lookupHandle = directTarget ? DAT_1438cce04 : sourceHandle;
        direct = directTarget;
        handle = lookupHandle;
        retained = 0;
        if (handle) {
            FUN_140023870(&handle, &retained);
            selected = retained;
        } else {
            selected = direct;
        }
    }

    static void Release(ObjectReference* object) {
        if (object) {
            HandleReference* reference = &object->handleReference;
            const long remaining = _InterlockedExchangeAdd(&reference->referenceState, -1) - 1;
            if ((remaining & 0x3ff) == 0)
                reference->DeleteThis();
        }
    }
};

float AttackInfo::FUN_141054010() {
    void* projectile = FUN_140c73650(weapon, 0);
    if (!activeAttack || !projectile)
        return 0.0f;

    AttackTarget target;
    target.Resolve(*targetSource);
    ObjectReference* retained = target.retained;
    float damage = FUN_140078da0(weapon, target.selected);
    if (FUN_140c737e0(weapon, 0))
        damage *= settings->scale->multiplier;
    target.Release(retained);
    return damage;
}
}   // namespace f4m_141054010

// @f4 0x141054140
namespace f4m_141054140 {
struct EffectItemData
{
    unsigned char pad00[0x10];
};

struct TESCondition
{
    unsigned char pad00[8];
};

struct MagicItem
{
    unsigned char pad00[0x70];
    unsigned int flags;
    unsigned char pad74[0x2c];
    float fA0;
    unsigned char padA4[0x24];
    float fC8;
};

struct EffectItem
{
    EffectItemData data;
    MagicItem* pEffectSetting;
    float fRawCost;
    unsigned int pad1C;
    TESCondition Conditions;
};

class CombatMagicItemData;

struct CombatMagicEffectData
{
    unsigned int eArchetype;
    unsigned int ActorValueID;
    bool bSelf;
    bool bHostile;
    unsigned char pad0A[2];
    float fScoreMult;
    void* pMinimumCastTime;
    void* CreateItem;
    float (*GetEffectMagnitude)();
    float (*GetEffectScore)(CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);
};

class CombatMagicItemData
{
 public:
    unsigned char pad00[0x10];
    const MagicItem* pMagic;
    void* pCombatController;
    void* spAttacker;
    void* spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf;
    bool bConcentration;

    void AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight);
};

extern "C" float DAT_143721db8;
extern "C" const float DAT_142c48d60;
extern "C" const float DAT_142c4b1a0;
extern "C" int FUN_14006d290(EffectItem* apEffect);

// src: PC_PDB_2019 0x141054140
void CombatMagicItemData::AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight)
{
    float score = apEffectData->GetEffectMagnitude() * afWeight;

    float weight;
    if (bConcentration)
    {
        weight = DAT_143721db8;
    }
    else
    {
        weight = (float)FUN_14006d290(apEffect);
        weight = (weight > DAT_142c48d60) ? weight : DAT_142c48d60;
    }

    MagicItem* setting = apEffect->pEffectSetting;
    if ((setting->flags & 0x600) == 0)
    {
        float fC8 = setting->fC8;
        if (fC8 > 0.0f)
        {
            MagicItem* settingAgain = apEffect->pEffectSetting;
            float fA0 = 0.0f;
            if ((settingAgain->flags & 0x600) == 0)
                fA0 = settingAgain->fA0;
            weight += fA0 * fC8 * DAT_142c4b1a0;
        }
    }
    weight *= score;

    float effectScore = apEffectData->GetEffectScore(this, apEffect, apEffectData, weight);
    effectScore *= apEffectData->fScoreMult;

    bool better = effectScore > fBestEffectScore;
    fTotalScore += effectScore;
    if (better && apEffectData->CreateItem != nullptr)
    {
        fBestEffectScore = effectScore;
        pBestEffect = apEffect;
        pBestEffectData = apEffectData;
    }
}
}   // namespace f4m_141054140

// @f4 0x141054240
namespace f4m_141054240 {
// src: PC_PDB_2019 0x141054240 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names, and the layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class CombatMagicEffectDataManager;
struct CombatMagicEffectData;

// The static-buffer singleton instance pointer (pinstanceS, src: PDB 1.10.155; no shared-map name).
extern CombatMagicEffectDataManager* DAT_145ad8330;

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class TManager>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits)
template <class TManager, class TSingletonOp>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase;

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase specialization over BSTSDMTraits)
template <class TManager, class TSingletonOp>
struct BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp> > : public BSTSDMTraits<TManager, TSingletonOp>, public TSingletonOp
{
};

// src: PDB 1.10.155 (class template BSTSingletonSDM; private copy of flag-only BSTSingletonSDM.h so the base constructor
// records the instance pointer where the game emits the store)
template <class TManager, template <class> class TSingletonOp>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp<TManager> > >
{
public:
    BSTSingletonSDM()
    {
        DAT_145ad8330 = static_cast<TManager*>(this);
    }
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (CRC size-dispatch helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arData), auiInitialValue);
        return uiCRC;
    }

    // src: PDB 1.10.155 (CRC helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue)
    {
        return CRC(arData, auiInitialValue, BSIntToType<sizeof(TCrcData)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key and Value)
template <class TScatterKey, class TScatterValue>
struct BSTScatterTableDefaultKVStorage
{
    TScatterKey Key;
    TScatterValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TScatterKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TScatterKey& arKey) const
    {
        return BSCRC32::CRC(arKey, 0);
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: protected storage base and pNext)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TScatterKey, TScatterValue>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// The terminator entry every scatter table points at before it has a table (src: PDB 1.10.155; no shared-map name).
extern BSTScatterTableEntry<unsigned __int64, CombatMagicEffectData*, BSTScatterTableDefaultKVStorage> DAT_1437b9b70;

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, NoOpPreviousValueFunctor, SetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PC_PDB_2019 0x14105d010 (the instance for CombatMagicEffectData*)
    template <class TPreviousFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, const ValueType& arValue, TPreviousFunctor& arPreviousFunctor);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_1437b9b70)
    {
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable, SetAtImpl, Rehash)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase()
        : pTable(0)
    {
    }

protected:
    template <class TPreviousFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TPreviousFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        bool bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        while (!bSuccess)
        {
            Rehash();
            bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        }
        return bSuccess;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor previousFunctor;
        return SetAtImpl(aKey, aValue, previousFunctor);
    }

public:
    EntryType* pTable;

private:
    // src: PC_PDB_2019 0x141083740 (the instance for CombatMagicEffectData*)
    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TScatterKey, TScatterValue, TStorage, THashPolicy<TScatterKey>, TAllocator<BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TScatterKey, class TScatterValue>
struct BSTDefaultScatterTable : public BSTScatterTable<TScatterKey, TScatterValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, class TTable>
struct BSTHashMapTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue)
    {
        return TTraits::TableType::SetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap)
template <class TScatterKey, class TScatterValue, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TScatterKey, TScatterValue, TTable<TScatterKey, TScatterValue> > >
{
};

// src: PDB 1.10.155 (class CombatInventoryItem and nested enum TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
    };
};

struct CombatInventoryItemMagic;
class TESForm;
class EffectItem;
class MagicItem;
class CombatController;
class Actor;
template <class TSettingData> struct SettingT;
class GameSettingCollection;

// src: PDB 1.10.155 (class MagicItemTraversalFunctor; size 0x10)
class MagicItemTraversalFunctor
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (namespace EffectArchetypes, enum ArchetypeID and the enumerators used here)
namespace EffectArchetypes
{
    enum ArchetypeID : int
    {
        VALUE_MODIFIER = 0,
        ABSORB = 4,
        DUAL_VALUE_MODIFIER = 5,
        ACCUMULATING_MAGNITUDE = 32,
        PEAK_VALUE_MODIFIER = 34
    };
}

// src: PDB 1.10.155 (struct CombatMagicEffectData, all members; size 0x30)
struct CombatMagicEffectData
{
    EffectArchetypes::ArchetypeID eArchetype;     // 0x00
    unsigned int ActorValueID;                    // 0x04
    bool bSelf;                                   // 0x08
    bool bHostile;                                // 0x09
    float fScoreMult;                             // 0x0c
    SettingT<GameSettingCollection>* pMinimumCastTime;  // 0x10
    CombatInventoryItemMagic* (*CreateItem)(CombatInventoryItem::TYPE, TESForm*, float);  // 0x18
    float (*GetEffectMagnitude)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*);  // 0x20
    float (*GetEffectScore)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);  // 0x28
};

// src: PDB 1.10.155 (class template NiPointer: m_pObject)
// src: PDB 1.10.155 (class CombatMagicItemData, base, all members, CalculateEffectKey; size 0x50)
class CombatMagicItemData : public MagicItemTraversalFunctor
{
public:
    static unsigned __int64 CalculateEffectKey(EffectArchetypes::ArchetypeID aeArchetype, unsigned int aActorValueID, bool abHostile, bool abSelf)
    {
        return (static_cast<unsigned __int64>(aActorValueID) << 32) |
               (static_cast<unsigned __int64>(aeArchetype & 0xffff) << 16) |  // the key's archetype field is sixteen bits wide
               (static_cast<unsigned __int64>(abHostile) << 1) |
               static_cast<unsigned __int64>(abSelf);
    }

    const MagicItem* pMagic;                        // 0x10
    CombatController* pCombatController;            // 0x18
    NiPointer<Actor> spAttacker;                    // 0x20
    NiPointer<Actor> spTarget;                      // 0x28
    EffectItem* pBestEffect;                        // 0x30
    float fBestEffectScore;                         // 0x38
    CombatMagicEffectData* pBestEffectData;         // 0x40
    float fTotalScore;                              // 0x48
    bool bSelf;                                     // 0x4c
    bool bConcentration;                            // 0x4d
};

// CombatMagicEffectDataArray (src: PDB 1.10.155; no shared-map name): the registered effect data table.
extern CombatMagicEffectData DAT_145ad7b80[];
// File-static entry count of CombatMagicEffectDataArray (27 entries; no shared-map name): internal linkage lets the
// compiler prove the map-constructor stores cannot alias the count and schedule the loop-entry compare ahead of them.
static unsigned int DAT_1437b9b00 = 27;

// src: PDB 1.10.155 (class CombatMagicEffectDataManager, base, EffectDataMap, AddEffectData; size 0x38)
class CombatMagicEffectDataManager : public BSTSingletonSDM<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    CombatMagicEffectDataManager();
    // src: PC_PDB_2019 0x141076160 (defined in the class, as the original header defines it: the compiler inlines it at
    // the first call in the constructor and keeps the other four calls out of line)
    void AddEffectData(unsigned __int64 auiKey, CombatMagicEffectData* apEffectData)
    {
        EffectDataMap.SetAt(auiKey, apEffectData);
    }

    BSTHashMap<unsigned __int64, CombatMagicEffectData*> EffectDataMap;  // 0x08
};

// src: PC_PDB_2019 0x141054240
CombatMagicEffectDataManager::CombatMagicEffectDataManager()
{
    for (unsigned int uiIndex = 0; uiIndex < DAT_1437b9b00; ++uiIndex)  // index of the registered entry being recorded
    {
        CombatMagicEffectData* pEffectData = &DAT_145ad7b80[uiIndex];  // the entry being recorded, used at every registration below
        AddEffectData(CombatMagicItemData::CalculateEffectKey(pEffectData->eArchetype, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        if (pEffectData->eArchetype == EffectArchetypes::VALUE_MODIFIER)
        {
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::DUAL_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ACCUMULATING_MAGNITUDE, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ABSORB, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::PEAK_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        }
    }
}
}   // namespace f4m_141054240

// @f4 0x141054430
namespace f4m_141054430 {
struct Actor;
struct MagicItem;

class SkillChecker {
public:
    SkillChecker(Actor* a) { memset(&unk08, 0, 8); actor = a; }
    virtual ~SkillChecker();

    void*  unk08; // 0x08
    Actor* actor; // 0x10
};

class CombatMagicItemSkillChecker : public SkillChecker {
public:
    CombatMagicItemSkillChecker(Actor* a, MagicItem* i);
    virtual ~CombatMagicItemSkillChecker();

    MagicItem* item;    // 0x18
    bool       enabled; // 0x20
};

CombatMagicItemSkillChecker::CombatMagicItemSkillChecker(Actor* a, MagicItem* i)
    : SkillChecker(a), item(i), enabled(true)
{
}
}   // namespace f4m_141054430

// @f4 0x141054460
namespace f4m_141054460 {
// src: PC_PDB_2019 0x141054460

struct BSContainer {
    enum ForEachResult { kContinue = 0, kStop = 1 };
};

struct EffectSetting {
    char pad0[0x80];
    void* pField80;
    char pad1[0xb8 - 0x88];
    int skillLevel;  // 0xb8
};

struct EffectItem {
    char pad0[16];
    EffectSetting* pEffectSetting;  // 0x10
};

struct SkillValueSource {
    virtual void Slot0() {}
    virtual float GetValue(void* p) { return 0.0f; }
};

struct Actor {
    char pad0[0x58];
    SkillValueSource source;  // 0x58
};

struct MagicItemTraversalFunctor {
    virtual void Slot0();
    char pad0[8];
};

struct CombatMagicItemSkillChecker : MagicItemTraversalFunctor {
    Actor* pCaster;       // 0x10
    const void* pMagic;   // 0x18
    bool bValid;          // 0x20

    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);
};

BSContainer::ForEachResult CombatMagicItemSkillChecker::operator()(EffectItem* apEffect) {
    EffectSetting* setting = apEffect->pEffectSetting;
    void* f80 = setting->pField80;
    if (f80 != 0) {
        int level = setting->skillLevel;
        float value = pCaster->source.GetValue(f80);
        bValid = value >= (float)level;
    }
    return static_cast<BSContainer::ForEachResult>(bValid != false);
}
}   // namespace f4m_141054460

// @f4 0x1410544c0
namespace f4m_1410544c0 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned char u20;
};

void FUN_1400793b0(unsigned __int64, Object*);

unsigned int FUN_1410544c0(Object* apThis)
{
	FUN_1400793b0(apThis->u18, apThis);
	return apThis->u20;
}
}   // namespace f4m_1410544c0

// @f4 0x1410544f0
namespace f4m_1410544f0 {
extern long DAT_145c08e70;
extern const void* const DAT_142c4cc38[];
extern const void* const DAT_142d5cfb8[];

struct RefObject
{
    const void* const* dispatch;
    long referenceCount;

    RefObject() : dispatch(DAT_142c4cc38), referenceCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
    }
};

struct MagicItem : RefObject
{
    const void* GetEffect()
    {
        typedef const void* (*GetEffectFunction)(MagicItem*);
        return reinterpret_cast<GetEffectFunction>(dispatch[22])(this);
    }
};

struct MagicItemPointer
{
    MagicItem* item;

    explicit MagicItemPointer(MagicItem* value) : item(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

struct CombatMagicCaster : RefObject
{
    MagicItemPointer magicItem;
    const void* effect;

    CombatMagicCaster* FUN_1410544f0(MagicItem* item);
};
 
CombatMagicCaster* CombatMagicCaster::FUN_1410544f0(MagicItem* item)
{
    this->RefObject::RefObject();
    dispatch = DAT_142d5cfb8;
    magicItem.MagicItemPointer::MagicItemPointer(item);
    effect = magicItem.item->GetEffect();
    return this;
}
}   // namespace f4m_1410544f0

// @f4 0x141054550
namespace f4m_141054550 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void FUN_14108a530(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_141054550(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    FUN_14108a530(caster);
}
}   // namespace f4m_141054550

// @f4 0x141054590
namespace f4m_141054590 {
void FUN_141054cc0();

void FUN_141054590(void)
{
    FUN_141054cc0();
    return;
}
}   // namespace f4m_141054590

// @f4 0x1410545a0
namespace f4m_1410545a0 {
class CombatMagicCaster;

bool FUN_1410545a0(const CombatMagicCaster*)
{
    return false;
}
}   // namespace f4m_1410545a0

// @f4 0x1410545b0
namespace f4m_1410545b0 {
extern "C" float DAT_142c48d60;

// src: reasoned — getter for a global float
float FUN_1410545b0()
{
    return DAT_142c48d60;
}
}   // namespace f4m_1410545b0

// @f4 0x1410545c0
namespace f4m_1410545c0 {
extern "C" float DAT_142c4b198;

// src: reasoned — getter for a global float
float FUN_1410545c0()
{
    return DAT_142c4b198;
}
}   // namespace f4m_1410545c0

// @f4 0x1410545d0
namespace f4m_1410545d0 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_141054a30(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 FUN_1410545d0(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	FUN_141054a30(auiArg1, auiArg2, apThis->u18);
	return auiArg1;
}
}   // namespace f4m_1410545d0

// @f4 0x141054600
namespace f4m_141054600 {
class CombatMagicCaster;

// src: RTTI (slot 11 of CombatMagicCaster's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141054600(CombatMagicCaster* object)
{
}
}   // namespace f4m_141054600

// @f4 0x141054610
namespace f4m_141054610 {
class CombatMagicCaster;

// src: RTTI (slot 12 of CombatMagicCaster's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141054610(CombatMagicCaster* object)
{
}
}   // namespace f4m_141054610

// @f4 0x141054620
namespace f4m_141054620 {
class CombatMagicCaster;

// src: RTTI (slot 13 of CombatMagicCaster's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_141054620(CombatMagicCaster* object)
{
}
}   // namespace f4m_141054620

// @f4 0x141054630
namespace f4m_141054630 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void FUN_14108be40();
void FUN_14108bad0(unsigned __int64, unsigned __int64);

void FUN_141054630(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14108be40();
	FUN_14108bad0(auiArg1, apThis->u10);
}
}   // namespace f4m_141054630

// @f4 0x141054670
namespace f4m_141054670 {
uint64_t FUN_14108b4b0();
uint64_t FUN_14108b010(uint64_t);
class DispatchInterface141054670_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke() = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141054670_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141054670(uint64_t arg1, uint64_t arg2)
{
    FUN_14108b4b0();
    const uint64_t callResult241 = FUN_14108b010(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<DispatchInterface141054670_41*>(value291)->Invoke();
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult751 = reinterpret_cast<DispatchInterface141054670_4b*>(value681)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult751;
    return callResult751;
}
}   // namespace f4m_141054670

// @f4 0x141054980
namespace f4m_141054980 {
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void vfn01() = 0; virtual void vfn02() = 0; virtual void vfn03() = 0; virtual void vfn04() = 0;
    virtual void vfn05() = 0; virtual void vfn06() = 0; virtual void vfn07() = 0; virtual void vfn08() = 0;
    virtual void vfn09() = 0; virtual void vfn0a() = 0; virtual void vfn0b() = 0; virtual void vfn0c() = 0;
    virtual void vfn0d() = 0; virtual void vfn0e() = 0; virtual void vfn0f() = 0; virtual void vfn10() = 0;
    virtual void vfn11() = 0; virtual void vfn12() = 0; virtual void vfn13() = 0; virtual void vfn14() = 0;
    virtual void vfn15() = 0; virtual void vfn16() = 0; virtual void vfn17() = 0; virtual void vfn18() = 0;
    virtual void vfn19() = 0; virtual void vfn1a() = 0; virtual void vfn1b() = 0; virtual void vfn1c() = 0;
    virtual void vfn1d() = 0; virtual void vfn1e() = 0; virtual void vfn1f() = 0; virtual void vfn20() = 0;
    virtual void vfn21() = 0; virtual void vfn22() = 0; virtual void vfn23() = 0; virtual void vfn24() = 0;
    virtual void vfn25() = 0; virtual void vfn26() = 0; virtual void vfn27() = 0; virtual void vfn28() = 0;
    virtual void vfn29() = 0; virtual void vfn2a() = 0; virtual void vfn2b() = 0; virtual void vfn2c() = 0;
    virtual void vfn2d() = 0; virtual void vfn2e() = 0; virtual void vfn2f() = 0; virtual void vfn30() = 0;
    virtual void vfn31() = 0; virtual void vfn32() = 0; virtual void vfn33() = 0; virtual void vfn34() = 0;
    virtual void vfn35() = 0; virtual void vfn36() = 0; virtual void vfn37() = 0; virtual void vfn38() = 0;
    virtual void vfn39() = 0; virtual void vfn3a() = 0; virtual void vfn3b() = 0; virtual void vfn3c() = 0;
    virtual void vfn3d() = 0; virtual void vfn3e() = 0; virtual void vfn3f() = 0; virtual void vfn40() = 0;
    virtual void vfn41() = 0; virtual void vfn42() = 0; virtual void vfn43() = 0; virtual void vfn44() = 0;
    virtual void vfn45() = 0; virtual void vfn46() = 0; virtual void vfn47() = 0; virtual void vfn48() = 0;
    virtual void vfn49() = 0; virtual void vfn4a() = 0; virtual void vfn4b() = 0; virtual void vfn4c() = 0;
    virtual void vfn4d() = 0; virtual void vfn4e() = 0; virtual void vfn4f() = 0; virtual void vfn50() = 0;
    virtual void vfn51() = 0; virtual void vfn52() = 0; virtual void vfn53() = 0; virtual void vfn54() = 0;
    virtual void vfn55() = 0; virtual void vfn56() = 0; virtual void vfn57() = 0; virtual void vfn58() = 0;
    virtual void vfn59() = 0; virtual void vfn5a() = 0; virtual void vfn5b() = 0; virtual void vfn5c() = 0;
    virtual void vfn5d() = 0; virtual void vfn5e() = 0; virtual void vfn5f() = 0; virtual void vfn60() = 0;
    virtual void vfn61() = 0; virtual void vfn62() = 0; virtual void vfn63() = 0; virtual void vfn64() = 0;
    virtual void vfn65() = 0; virtual void vfn66() = 0; virtual void vfn67() = 0; virtual void vfn68() = 0;
    virtual int GetCastingType() const = 0;
};

struct ActiveEffect
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    const MagicItem* pSpell;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct It { T* p; It(T* a) : p(a) {} bool operator!=(const It& o) const { return p != o.p; } void operator++() { ++p; } T& operator*() const { return *p; } };
    It begin() { return !size ? 0 : static_cast<T*>(data); }
    It end() { return !size ? 0 : static_cast<T*>(data) + size; }
};

struct ActiveEffectList
{
    BSTArray<ActiveEffect*> effects;
    uint8_t cIterating;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
    virtual void vfn06() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class CombatMagicCaster
{
protected:
    static bool CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic);
};

// src: PC_PDB_2019 0x141054980
bool CombatMagicCaster::CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic)
{
    bool bResult = false;
    if (apTarget && apMagic->GetCastingType() != 2)
    {
        ActiveEffectList* pList = apTarget->GetActiveEffectList();
        if (pList)
        {
            ++pList->cIterating;
            for (ActiveEffect* pEffect : pList->effects)
            {
                if (pEffect && pEffect->pSpell == apMagic)
                {
                    bResult = true;
                    break;
                }
                bResult = false;
            }
            --pList->cIterating;
        }
    }
    return bResult;
}
}   // namespace f4m_141054980

// @f4 0x141054a30
namespace f4m_141054a30 {
extern unsigned int DAT_1438cce04;

struct Actor;
struct CombatGroup;
struct CombatState;
struct CombatInventory;
struct CombatBlackboard;
struct CombatBehaviorController;
struct TESCombatStyle;
struct CombatAimController;
struct CombatViewController;
struct CombatArea;
struct CombatTargetSelector;
struct CombatObject;

template <class T>
struct CombatHandlePtrProxy {
  T* pObject;
  unsigned int hObject;

  CombatHandlePtrProxy() : pObject(0), hObject(0) {}

  CombatHandlePtrProxy(const CombatHandlePtrProxy& other)
      : pObject(other.pObject), hObject(other.hObject) {}

  CombatHandlePtrProxy(T* object, unsigned int handle)
      : pObject(object), hObject(0) {
    const unsigned int& chosen = object ? DAT_1438cce04 : handle;
    hObject = chosen;
  }
};

class MagicItem {
 public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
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
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot60();
  virtual void Slot61();
  virtual void Slot62();
  virtual void Slot63();
  virtual void Slot64();
  virtual void Slot65();
  virtual void Slot66();
  virtual void Slot67();
  virtual void Slot68();
  virtual void Slot69();
  virtual void Slot70();
  virtual void Slot71();
  virtual void Slot72();
  virtual void Slot73();
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual int GetMagicTargetType();  // reasoned name; slot at 0x358
};

struct CombatArray {
  void* pEntries;
  unsigned long long uiCapacity;
  unsigned long long uiSize;
};

struct CombatController {
  char eventSource[64];
  CombatGroup* pCombatGroup;
  CombatState* pCombatState;
  CombatInventory* pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController* pBehaviorController;
  unsigned int hAttacker;
  unsigned int hTarget;
  unsigned int hLastTarget;
  int eCurrentStance;
  int eDesiredStance;
  TESCombatStyle* pCurrentCombatStyle;
  char timer[8];
  float fLowMovementDelta;
  unsigned int pad98;
  CombatArray AimControllerArray;
  CombatAimController* pActiveAimController;
  CombatAimController* pCurrentAimController;
  CombatArray ViewControllerArray;
  CombatViewController* pActiveViewController;
  CombatArray CombatAreaArray;
  CombatArea* pActiveCombatArea;
  CombatArray TargetSelectorArray;
  CombatTargetSelector* spDefaultTargetSelector;
  CombatTargetSelector* pActiveTargetSelector;
  CombatArray CombatObjectArray;
  char behaviorTreeMap[48];
  unsigned int uiCacheCount;
  Actor* spCachedAttacker;
  Actor* spCachedTarget;
};

class CombatMagicCaster {
 public:
  static CombatHandlePtrProxy<Actor> GetMagicTarget(
      const CombatController* apCombatController, const MagicItem* apMagic);
};

// src: PC_PDB_2019 0x141054a30
CombatHandlePtrProxy<Actor> CombatMagicCaster::GetMagicTarget(
    const CombatController* apCombatController, const MagicItem* apMagic) {
  return const_cast<MagicItem*>(apMagic)->GetMagicTargetType() == 0
             ? CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker,
                                           apCombatController->hAttacker)
             : CombatHandlePtrProxy<Actor>(apCombatController->spCachedTarget,
                                           apCombatController->hTarget);
}
}   // namespace f4m_141054a30

// @f4 0x141054de0
namespace f4m_141054de0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object2* vf10(void*, void*);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* FUN_140023870(Object3*, void*);
unsigned char FUN_141054800(void*, void*, void*);

int FUN_141054de0(Object* apArg1, void* apArg2)
{
    unsigned char tmp[16];
    StackObj20 tmp2;
    Object2* result = (Object2*)(apArg1->vf10(tmp, apArg2));
    tmp2.m0 = 0;
    Object3* sub = (Object3*)&result->m8;
    Object4* value5;
    void* value6;
    if (sub->m0 != 0)
    {
        FUN_140023870(sub, &tmp2);
        value5 = (Object4*)tmp2.m0;
        value6 = tmp2.m0;
    }
    else
    {
        value5 = 0;
        value6 = result->m0;
    }
    void* value7 = apArg1->m10;
    tmp2.m8 = value6;
    unsigned char result3 = FUN_141054800(apArg2, value6, value7);
    if (value5 != 0)
    {
        Object5* sub2 = (Object5*)&value5->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
    }
    return result3;
}
}   // namespace f4m_141054de0

// @f4 0x141054e80
namespace f4m_141054e80 {
struct ObjectRefPointer
{
    TESObjectREFR* object;
};

void FUN_140023870(const uint32_t& handle, ObjectRefPointer& out);

struct CombatTargetRef
{
    TESObjectREFR* ref;
    uint32_t handle;
};

class Actor;

bool FUN_141054980(TESObjectREFR* target, Actor* actor);

struct ResolvedTarget
{
    ObjectRefPointer holder;
    TESObjectREFR* ref;

    ResolvedTarget(const CombatTargetRef& target)
    {
        holder.object = 0;
        if (target.handle) {
            FUN_140023870(target.handle, holder);
            ref = holder.object;
        } else {
            ref = target.ref;
        }
    }
};

class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual CombatTargetRef GetTarget(void* context);

    uint32_t refCount;
    void* unk10;
    Actor* actor;

    bool FUN_141054e80(void* context);
};

// Resolves the current target (by handle when one is set) and tests it against the caster's actor.
bool CombatMagicCaster::FUN_141054e80(void* context)
{
    ResolvedTarget resolved(GetTarget(context));
    TESObjectREFR* held = resolved.holder.object;
    bool result = FUN_141054980(resolved.ref, actor);
    if (held)
        held->DecRefCount();
    return result;
}
}   // namespace f4m_141054e80

// @f4 0x141054f10
namespace f4m_141054f10 {
class CombatMagicCasterOffensive;

int FUN_141054f10(const CombatMagicCasterOffensive*)
{
    return 0;
}
}   // namespace f4m_141054f10

// @f4 0x141054f20
namespace f4m_141054f20 {
// Whether the caster should start casting: the time since the start at +0x28 has reached the wait at +0x2C, and the cost check passes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_145ac7a08;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool FUN_141054f20(CombatController* controller);
    bool FUN_141054cc0(CombatController* controller);   // checks the cost

    unsigned char unknown008[0x20];
    float unknown028;   // 028
    float unknown02C;   // 02C
};

bool CombatMagicCasterOffensive::FUN_141054f20(CombatController* controller)
{
    return DAT_145ac7a08 - unknown028 >= unknown02C && FUN_141054cc0(controller);
}
}   // namespace f4m_141054f20

// @f4 0x141054f60
namespace f4m_141054f60 {
// Whether the caster should stop casting: the time since the start at +0x20 has reached the duration at +0x24.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_145ac7a08;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool FUN_141054f60(CombatController*);

    unsigned char unknown008[0x18];
    float unknown020;   // 020
    float unknown024;   // 024
};

bool CombatMagicCasterOffensive::FUN_141054f60(CombatController*)
{
    return DAT_145ac7a08 - unknown020 >= unknown024;
}
}   // namespace f4m_141054f60
