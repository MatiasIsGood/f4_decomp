// src/f4staging/f4blk_140710000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1407190d0
namespace f4m_1407190d0 {
struct Object;
class Type1_38;
class Type2_48;
class Type3_30;

struct Member60_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Type3_30* p30;
	Type1_38* p38;
	unsigned __int64 u40;
	Type2_48* p48;
	char pad50[0x10];
	Member60_Object k60;
};

class Type1_38
{

public:
	virtual void V0(unsigned int);
};

class Type2_48
{

public:
	virtual void V0(unsigned int);
};

class Type3_30
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_1407293e0(unsigned __int64);
void FUN_141b0f450(void*, void*);
void FUN_14072aec0(void*);
void FUN_140152220(Object*);

void FUN_1407190d0(Object* apThis)
{
	Type1_38* v0 = apThis->p38;
	if (v0)
	{
	v0->V0(1);
	}
	unsigned __int64 v1 = apThis->u40;
	if (v1)
	{
	FUN_1407293e0(v1);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v1, false);
	}
	Type2_48* v2 = apThis->p48;
	if (v2)
	{
	v2->V0(1);
	}
	Type3_30* v3 = apThis->p30;
	if (v3)
	{
	v3->V0(1);
	}
	FUN_14072aec0(&apThis->k60);
	FUN_140152220(apThis);
}
}   // namespace f4m_1407190d0

// @f4 0x140719c30
namespace f4m_140719c30 {
class TESFile;

// src: symbol map (operator new)
void* FUN_1400030d0(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFormByNumericID)
    static TESForm* FUN_140152c90(uint32_t formID);
    // src: symbol map (TESForm::GetFile)
    TESFile* FUN_140153690(int32_t index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void FUN_1401549f0(uint32_t& formID, TESFile* file);
    // src: symbol map (TESForm::SetInitialized)
    void FUN_140153d70(bool initialized);

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;       // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

class TESQuest : public TESForm
{
};

class TESCombatStyle : public TESForm
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation
{
public:
    virtual ~PackageLocation();

    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* FUN_1407264f0();
    // src: symbol map (PackageLocation::SetLocType)
    void FUN_140726620(uint32_t type);
    // src: symbol map (PackageLocation::InitItem)
    void FUN_140726d10(TESForm* owner);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    // src: symbol map (PackageTarget::PackageTarget); out of line
    PackageTarget* FUN_140729200();
    // src: symbol map (PackageTarget::SetTargType)
    void FUN_140729620(uint32_t type);
    // src: symbol map (PackageTarget::InitItem)
    void FUN_140729a00(TESForm* owner);

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (BGSIdleCollection)
class BGSIdleCollection
{
public:
    virtual ~BGSIdleCollection();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    // src: reasoned name (slot 4, resolves the idle form IDs for the owner)
    virtual void InitItem(TESForm* owner);
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
    virtual void vf01();
    virtual void vf02();
    // src: reasoned name (slot 3, resolves the data's form IDs for the owner)
    virtual void InitItem(TESForm* owner);
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    // src: symbol map (TESCondition::InitItem)
    void FUN_14072aae0(TESForm* owner);

    void* pHead;
};

// src: PC_PDB_2019 (PackageEventAction)
struct PackageEventAction
{
    // src: symbol map (PackageEventAction::InitItem)
    void FUN_140725270(TESForm* owner);

    void* pIdle;            // 00
    uint32_t eType;         // 08
    uint8_t pad0c[0x18 - 0x0c];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];

    // src: reasoned name (tests one bit of the type-specific package flags)
    bool GetPackageSpecificFlag(uint32_t bit) const { return (wPackageSpecificFlags >> bit) & 1; }
};

class TESPackage : public TESForm
{
public:
    virtual void InitItemImpl();

    // src: symbol map (TESPackage::GetPackageSecondLocation)
    PackageLocation* FUN_140717ee0();
    // src: symbol map (TESPackage::SetPackageLocation)
    void FUN_1407186e0(const PackageLocation* location);
    // src: symbol map (TESPackage::SetPackageTarget)
    void FUN_140718a60(PackageTarget* target);
    // src: symbol map (TESPackage::CalculateProcedureType)
    void FUN_14071c830(TESObjectREFR* ref);

    // src: reasoned name
    TESCondition* GetConditions() { return &packConditions; }

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    BGSIdleCollection* pIdleCollection; // 48
    uint8_t packSched[0x10];            // 50
    TESCondition packConditions;        // 60
    TESCombatStyle* pCombatStyle;       // 68
    TESQuest* pOwnerQuest;              // 70
    PackageEventAction OnBegin;         // 78
    PackageEventAction OnEnd;           // 90
    PackageEventAction OnChange;        // a8
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x140719c30
void TESPackage::InitItemImpl()
{
    if (IsInitialized())
        return;
    uint32_t uitempInt = (uint32_t)(uintptr_t)pOwnerQuest;
    if (uitempInt) {
        FUN_1401549f0(uitempInt, FUN_140153690(-1));
        TESForm* form = FUN_140152c90(uitempInt);
        if (form && form->m_formType == 0x50)
            pOwnerQuest = static_cast<TESQuest*>(form);
        else
            pOwnerQuest = 0;
    }
    if (pPackLoc)
        pPackLoc->FUN_140726d10(this);
    if (FUN_140717ee0())
        FUN_140717ee0()->FUN_140726d10(this);
    if (pPackTarg)
        pPackTarg->FUN_140729a00(this);
    if (GetConditions())
        GetConditions()->FUN_14072aae0(this);
    if (pIdleCollection)
        pIdleCollection->InitItem(this);
    if (pPackData)
        pPackData->InitItem(this);
    uitempInt = (uint32_t)(uintptr_t)pCombatStyle;
    if (uitempInt) {
        FUN_1401549f0(uitempInt, FUN_140153690(-1));
        pCombatStyle = dynamic_cast<TESCombatStyle*>(FUN_140152c90(uitempInt));
    }
    OnBegin.eType = 0;
    OnEnd.eType = 1;
    OnChange.eType = 2;
    OnBegin.FUN_140725270(this);
    OnEnd.FUN_140725270(this);
    OnChange.FUN_140725270(this);
    switch (PackData.cPackType) {
    case 9:
        if (PackData.GetPackageSpecificFlag(1))
            pPackLoc->FUN_140726620(6);
        break;
    case 12:
        if (PackData.GetPackageSpecificFlag(6))
            pPackLoc->FUN_140726620(6);
        break;
    case 13:
        if (!pPackLoc) {
            void* memory = FUN_1400030d0(sizeof(PackageLocation));
            PackageLocation* location = memory ? static_cast<PackageLocation*>(memory)->FUN_1407264f0() : 0;
            location->FUN_140726620(6);
            FUN_1407186e0(location);
            delete location;
        }
        break;
    case 14:
        if (PackData.GetPackageSpecificFlag(1)) {
            if (!pPackTarg) {
                void* memory = FUN_1400030d0(sizeof(PackageTarget));
                FUN_140718a60(memory ? static_cast<PackageTarget*>(memory)->FUN_140729200() : 0);
            }
            pPackTarg->FUN_140729620(3);
        }
        break;
    }
    FUN_140153d70(true);
    FUN_14071c830(0);
}
}   // namespace f4m_140719c30

// @f4 0x140719e90
namespace f4m_140719e90 {
struct ConditionForm;
struct Reference;
int32_t FUN_140726610(ConditionForm* form);
Reference* FUN_140481000(Reference* reference, bool resolve);

struct Condition
{
    void* dispatch;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    int8_t type;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;
    uint8_t unk28;
    uint8_t unk29;
    uint16_t flags;
    uint32_t unk2C;
    void* unk30;
    ConditionForm* form;

    // Bit 6 of the flags word: the condition always needs the reference.
    bool UsesReference() const { return (flags >> 6) & 1; }
};

// Returns false only when the condition needs a reference (its form kind is 6,
// or the flag forces it) and the reference does not resolve.
bool FUN_140719e90(Condition* condition, Reference* reference)
{
    switch (condition->type)
    {
    case 6:
    case 13:
        return FUN_140726610(condition->form) != 6 || FUN_140481000(reference, false) != 0;
    case 12:
        return (!condition->UsesReference() && (!condition->form || FUN_140726610(condition->form) != 6)) ||
               FUN_140481000(reference, false) != 0;
    default:
        return true;
    }
}
}   // namespace f4m_140719e90

// @f4 0x140719f30
namespace f4m_140719f30 {
// src: symbol map (MemoryManager::UpdateInitState); creates the singleton
void FUN_141b0f450(MemoryManager* instance, uint32_t* state);
// src: reasoned name (the memory manager singleton)
extern MemoryManager DAT_1438cc980;
// src: reasoned name (its initialization state, 2 = ready)
extern uint32_t DAT_1438cce00;

// src: reasoned name (MemoryManager::GetSingleton, inlined)
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// src: symbol map (AllocateDefaultAlignedBytes)
void* AllocateDefaultAlignedBytes(size_t size);

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (PACKAGE_DATA)
struct PACKAGE_DATA
{
    uint32_t iPackFlags;            // 00
    char cPackType;                 // 04
    char cInterruptOverrideType;    // 05
    char cMaxSpeed;                 // 06
    uint8_t pad07;
    uint16_t wFOBehaviorFlags;      // 08
    uint16_t wPackageSpecificFlags; // 0a
    uint8_t pad0c[0x10 - 0x0c];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESUseWeaponPackageData)
class TESUseWeaponPackageData : public TESPackageData
{
public:
    // src: symbol map (TESUseWeaponPackageData::TESUseWeaponPackageData); out of line
    TESUseWeaponPackageData* FUN_140724070();

    uint8_t pad08[0x38 - 0x08];
};

class TESPackage : public TESForm
{
public:
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140719f30
TESUseWeaponPackageData* TESPackage::GetOrCreateUseWeaponPackageData()
{
    TESUseWeaponPackageData* data = static_cast<TESUseWeaponPackageData*>(pPackData);
    if (!data) {
        void* memory = GetMemoryManager().Allocate(sizeof(TESUseWeaponPackageData), 0, false);
        data = memory ? static_cast<TESUseWeaponPackageData*>(memory)->FUN_140724070() : 0;
        pPackData = data;
    }
    return data;
}
}   // namespace f4m_140719f30

// @f4 0x140719fa0
namespace f4m_140719fa0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int*) throw();

// src: RTTI (class name)
class TESPatrolPackageData
{
public:
    TESPatrolPackageData() throw();
    virtual ~TESPatrolPackageData();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }

    uint64_t data08;
};

class Owner_140719fa0
{
public:
    TESPatrolPackageData* FUN_140719fa0();

    char pad00[0x30];
    TESPatrolPackageData* patrolData;
};

TESPatrolPackageData* Owner_140719fa0::FUN_140719fa0()
{
    TESPatrolPackageData* data = patrolData;
    if (!data)
    {
        data = new TESPatrolPackageData();
        patrolData = data;
    }
    return data;
}
}   // namespace f4m_140719fa0
