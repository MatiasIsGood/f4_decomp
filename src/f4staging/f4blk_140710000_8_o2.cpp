// src/f4staging/f4blk_140710000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x140718000
namespace f4m_140718000 {
// The dialogue package data's pointer at +0x10, for package types 0xF and 0x1C only; null otherwise or without data.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESDialoguePackageData; TESPackageData first); fields are named by their offset
class TESDialoguePackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    void* unknown010;      // 10
    unsigned char unknown018[0x9];
    uint8_t unknown021;    // 21
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    void* FUN_140718000() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

void* TESPackage::FUN_140718000() const
{
    void* result = NULL;
    if (data.packType == 0xF || data.packType == 0x1C)
    {
        const TESDialoguePackageData* dialogue = static_cast<const TESDialoguePackageData*>(packData);
        if (dialogue)
            result = dialogue->unknown010;
    }
    return result;
}
}   // namespace f4m_140718000

// @f4 0x140718030
namespace f4m_140718030 {
struct PACKAGE_DATA { uint32_t iPackFlags; uint8_t cPackType; uint8_t pad[11]; };
struct TESPackageData { uint8_t pad[0x20]; bool bNoHeadtrack; };
class TESPackage { public: uint8_t pad0[0x20]; PACKAGE_DATA PackData; TESPackageData* pPackData; bool GetDialogueNoHeadtrack(); };
// src: PC_PDB_2019 0x140718030
bool TESPackage::GetDialogueNoHeadtrack() {
bool ret = false; if ((PackData.cPackType == 15 || PackData.cPackType == 28) && pPackData) ret = pPackData->bNoHeadtrack; return ret;
}
}   // namespace f4m_140718030

// @f4 0x140718060
namespace f4m_140718060 {
extern float DAT_142c48d60;

float FUN_140718060(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x24);
    const float value2 = DAT_142c48d60;
    if (static_cast<uint8_t>(static_cast<uint32_t>(value1)) == 15) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (value3 == 0) {
            return value2;
        }
        const float value4 = *reinterpret_cast<const float*>(value3 + 0x8);
        return value4;
    }
    if (static_cast<uint8_t>(static_cast<uint32_t>(value1)) != 0x1c) {
        return value2;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value3 == 0) {
        return value2;
    }
    const float value4 = *reinterpret_cast<const float*>(value3 + 0x8);
    return value4;
}
}   // namespace f4m_140718060

// @f4 0x140718090
namespace f4m_140718090 {
// The dialogue package data's byte at +0x21, for package types 0xF and 0x1C only; zero otherwise or without data.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 TESPackages.h
struct PACKAGE_DATA
{
    uint32_t packFlags;               // 0
    int8_t packType;                  // 4
    int8_t interruptOverrideType;     // 5
    int8_t maxSpeed;                  // 6
    uint16_t foBehaviorFlags;         // 8
    uint16_t packageSpecificFlags;    // A
};

// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unknown008[0x18];
};

// src: RTTI (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: RTTI (TESDialoguePackageData; TESPackageData first); fields are named by their offset
class TESDialoguePackageData : public TESPackageData
{
public:
    unsigned char unknown008[0x8];
    void* unknown010;      // 10
    unsigned char unknown018[0x9];
    uint8_t unknown021;    // 21
};

// src: RTTI (TESPackage), members after CommonLibF4 TESPackages.h
class TESPackage : public TESForm
{
public:
    uint8_t FUN_140718090() const;

    PACKAGE_DATA data;            // 20
    unsigned char unknown02C[0x4];
    TESPackageData* packData;     // 30
};

uint8_t TESPackage::FUN_140718090() const
{
    uint8_t result = 0;
    if (data.packType == 0xF || data.packType == 0x1C)
    {
        const TESDialoguePackageData* dialogue = static_cast<const TESDialoguePackageData*>(packData);
        if (dialogue)
            result = dialogue->unknown021;
    }
    return result;
}
}   // namespace f4m_140718090

// @f4 0x1407180c0
namespace f4m_1407180c0 {
struct PACKAGE_DATA
{
    uint32_t iPackFlags;
    uint8_t cPackType;
    uint8_t pad[11];
};

struct TESPackageData
{
    uint8_t pad[0x22];
    bool bSpeakerWalkTalk;
};

class TESPackage
{
public:
    uint8_t pad0[0x20];
    PACKAGE_DATA PackData;
    TESPackageData* pPackData;

    bool GetDialogueSpeakerWalkTalk();
};

// src: PC_PDB_2019 0x1407180c0
bool TESPackage::GetDialogueSpeakerWalkTalk()
{
    bool ret = false;
    if ((PackData.cPackType == 15 || PackData.cPackType == 28) && pPackData)
    {
        ret = pPackData->bSpeakerWalkTalk;
    }
    return ret;
}
}   // namespace f4m_1407180c0

// @f4 0x1407180f0
namespace f4m_1407180f0 {
// name: form types 0xf/0x1c

struct TESFormRef {
    uint32_t pad0[9];
    uint8_t typeCode;
    uint8_t pad1[0xb];
    void* form;
};

// src: reasoned name (returns the referenced form's value at +0x24, or 0 for other type codes)
float GetReferencedFormFloat_1407180f0(TESFormRef* ref)
{
    uint8_t typeCode = ref->typeCode;
    if (typeCode == 0xf || typeCode == 0x1c) {
        void* form = ref->form;
        if (form) {
            return *(float*)((char*)form + 0x24);
        }
    }
    return 0.0f;
}
}   // namespace f4m_1407180f0

// @f4 0x140718120
namespace f4m_140718120 {
struct TypedValueSource_140718120 {
    char unk00[0x24];
    uint8_t kind;
};

uint32_t FUN_14071a940(TypedValueSource_140718120* source);

bool FUN_140718120(TypedValueSource_140718120* source, int unused, float* result)
{
    *result = 0.0f;
    if (source->kind == 0xc) {
        uint32_t value = FUN_14071a940(source);
        *result = (float)value;
        return true;
    }
    return false;
}
}   // namespace f4m_140718120

// @f4 0x140718190
namespace f4m_140718190 {
struct PackageData { virtual ~PackageData(); };
struct PackageLocation { virtual ~PackageLocation(); };
struct PackageTarget;
struct Package {
    char form[0x20];
    unsigned flags;
    signed char type;
    char scheduling[5];
    unsigned short procedureFlags;
    PackageData* data;
    PackageLocation* location;
    PackageTarget* target;
};
extern void* AllocateDefaultAlignedBytes(size_t);
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void*, int*);
extern void FUN_141b0f2e0(void*, void*, bool);
extern PackageLocation* FUN_140717ee0(Package*);
extern void FUN_140718790(Package*, PackageLocation*);
extern PackageLocation* FUN_1407264f0(void*);
extern PackageTarget* FUN_140729200(void*);
extern void FUN_1407293e0(PackageTarget*);
extern int FUN_140729520(PackageTarget*);
extern void FUN_140729620(PackageTarget*, int);
extern PackageData* FUN_14071fa20(void*);
extern PackageData* FUN_14071ff90(void*);
extern PackageData* FUN_140722760(void*);
extern PackageData* FUN_140722df0(void*);
extern PackageData* FUN_140723130(void*);
extern PackageData* FUN_140723500(void*);
extern PackageData* FUN_1407238d0(void*);
extern PackageData* FUN_140723c20(void*);
extern PackageData* FUN_140724070(void*);

// Package data constructor names come from RTTI.
enum PackageKind {
    Find = 0, Follow = 1, Escort = 2, Eat = 3, Sleep = 4, Wander = 5, Travel = 6, Accompany = 7, UseItem = 8, Ambush = 9, Sandbox = 12, Patrol = 13, Guard = 14, Dialogue = 15, UseWeapon = 16, FindAlternate = 17, Custom = 18, CustomAlternate = 19, DialogueAlternate = 28
};
template<class T, size_t Size, T* (*Construct)(void*)>
static T* Create() {
    void* storage = AllocateDefaultAlignedBytes(Size);
    return storage ? Construct(storage) : 0;
}

void FUN_140718190(Package* package, int kind) {
    if (kind == FindAlternate) kind = Find;
    if (kind == package->type) return;
    if ((kind == Custom && package->type == CustomAlternate) ||
        (kind == CustomAlternate && package->type == Custom)) {
        package->type = static_cast<signed char>(kind);
        return;
    }
    delete package->data;
    package->data = 0;
    switch (kind) {
    case Sleep: case Wander: case Travel: case Patrol:
        {
            PackageTarget* target = package->target;
            if (target) {
                FUN_1407293e0(target);
                if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, target, false);
            }
            package->target = 0;
        }
        break;
    case Sandbox:
        {
            PackageTarget* target = package->target;
            if (target) {
                FUN_1407293e0(target);
                if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, target, false);
            }
            package->target = 0;
        }
        FUN_140718790(package, 0);
        break;
    case Find: case Follow: case Escort: case UseItem: case Ambush: case 10: case 11:
    case Guard: case UseWeapon:
        FUN_140718790(package, 0);
        break;
    case Accompany:
        delete package->location;
        package->location = 0;
        break;
    }
    switch (kind) {
    case Ambush:
        if (!package->location) package->location = Create<PackageLocation, 32, FUN_1407264f0>();
        package->data = Create<PackageData, 16, FUN_14071fa20>();
        break;
    case Escort:
        if (!package->target) package->target = Create<PackageTarget, 24, FUN_140729200>();
        if (!package->location) package->location = Create<PackageLocation, 32, FUN_1407264f0>();
        package->data = Create<PackageData, 24, FUN_140723130>();
        break;
    case Dialogue: case DialogueAlternate:
        if (!package->target) package->target = Create<PackageTarget, 24, FUN_140729200>();
        package->data = Create<PackageData, 48, FUN_140722760>();
        break;
    case Follow:
        package->data = Create<PackageData, 24, FUN_140723500>();
        if (!package->target) package->target = Create<PackageTarget, 24, FUN_140729200>();
        break;
    case Find: case Accompany: case Guard: case FindAlternate:
        if (!package->target) package->target = Create<PackageTarget, 24, FUN_140729200>();
        break;
    case UseItem:
        package->data = Create<PackageData, 16, FUN_140723c20>();
        if (!package->location) package->location = Create<PackageLocation, 32, FUN_1407264f0>();
        if (!package->target) package->target = Create<PackageTarget, 24, FUN_140729200>();
        break;
    case UseWeapon:
        package->flags |= 0x800000;
        if (!package->target) package->target = Create<PackageTarget, 24, FUN_140729200>();
        package->data = Create<PackageData, 56, FUN_140724070>();
        break;
    case Patrol:
        package->data = Create<PackageData, 16, FUN_1407238d0>();
        if (!package->location) package->location = Create<PackageLocation, 32, FUN_1407264f0>();
        break;
    case Sleep: case Wander: case Travel: case Sandbox:
        if (!package->location) package->location = Create<PackageLocation, 32, FUN_1407264f0>();
        break;
    case Eat:
        if (!package->target) package->target = Create<PackageTarget, 24, FUN_140729200>();
        if (!FUN_140729520(package->target)) FUN_140729620(package->target, 2);
        package->data = Create<PackageData, 16, FUN_140722df0>();
        if (!package->location) package->location = Create<PackageLocation, 32, FUN_1407264f0>();
        break;
    case Custom: case CustomAlternate:
        package->data = Create<PackageData, 64, FUN_14071ff90>();
        break;
    }
    package->procedureFlags = 0;
    if (kind == Sandbox) package->procedureFlags = 0;
    package->type = static_cast<signed char>(kind);
    if (kind == Ambush && !FUN_140717ee0(package)) {
        PackageLocation* location = Create<PackageLocation, 32, FUN_1407264f0>();
        FUN_140718790(package, location);
        delete location;
    }
}
}   // namespace f4m_140718190

// @f4 0x1407186e0
namespace f4m_1407186e0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

struct DeletingMember_1407186e0
{
    virtual void unk00(int flags);
    virtual void unk08();
};

struct Owner_1407186e0
{
    uint64_t field00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    DeletingMember_1407186e0* unk38;   
};

DeletingMember_1407186e0* FUN_1407264f0(void* memory);
void FUN_140726960(DeletingMember_1407186e0* member, void* arg, int mode);

void FUN_1407186e0(Owner_1407186e0* owner, void* arg)
{
    if (arg != 0)
    {
        if (owner->unk38 == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            owner->unk38 = memory ? FUN_1407264f0(memory) : 0;
        }
        FUN_140726960(owner->unk38, arg, 0);
    }
    else
    {
        DeletingMember_1407186e0* member = owner->unk38;
        if (member != 0)
            member->unk00(1);
        owner->unk38 = 0;
    }
}
}   // namespace f4m_1407186e0

// @f4 0x140718790
namespace f4m_140718790 {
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

// src: PC_PDB_2019 (IAIWorldLocationHandle)
class IAIWorldLocationHandle
{
public:
    virtual ~IAIWorldLocationHandle();
};

// src: PC_PDB_2019 (PackageLocation)
class PackageLocation : public IAIWorldLocationHandle
{
public:
    // src: symbol map (PackageLocation::PackageLocation); out of line
    PackageLocation* FUN_1407264f0();
    // src: symbol map (PackageLocation::Copy)
    void Copy(const PackageLocation* apLoc, bool abCopyAll);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESEatPackageData)
class TESEatPackageData : public TESPackageData
{
public:
    // src: symbol map (TESEatPackageData::TESEatPackageData); out of line
    TESEatPackageData* FUN_140722df0();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData
{
public:
    // src: symbol map (TESEscortPackageData::TESEscortPackageData); out of line
    TESEscortPackageData* FUN_140723130();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (TESAmbushPackageData)
class TESAmbushPackageData : public TESPackageData
{
public:
    // src: symbol map (TESAmbushPackageData::TESAmbushPackageData); out of line
    TESAmbushPackageData* FUN_14071fa20();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESFollowPackageData)
class TESFollowPackageData : public TESPackageData
{
public:
    // src: symbol map (TESFollowPackageData::TESFollowPackageData); out of line
    TESFollowPackageData* FUN_140723500();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
    uint8_t pad10[0x18 - 0x10];
};

// src: symbol map (TESUseItemPackageData)
class TESUseItemPackageData : public TESPackageData
{
public:
    // src: symbol map (TESUseItemPackageData::TESUseItemPackageData); out of line
    TESUseItemPackageData* FUN_140723c20();

    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 08
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* FUN_140722760();

    uint8_t pad08[0x18 - 0x08];
    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 18
    uint8_t pad20[0x30 - 0x20];
};

// src: symbol map (TESUseWeaponPackageData)
class TESUseWeaponPackageData : public TESPackageData
{
public:
    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the second location of the package)
    PackageLocation* pSecondLocation;   // 10
};

class TESPackage : public TESForm
{
public:
    void SetPackageSecondLocation(PackageLocation* apPackLoc);

    // src: symbol map (TESPackage::GetOrCreateUseWeaponPackageData)
    TESUseWeaponPackageData* GetOrCreateUseWeaponPackageData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: reasoned name (stores a copy of the location in the data's second-location slot, or clears it)
template <class T>
__forceinline void SetSecondLocation(T* data, const PackageLocation* apPackLoc)
{
    if (!apPackLoc) {
        delete data->pSecondLocation;
        data->pSecondLocation = 0;
    } else {
        if (!data->pSecondLocation) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(PackageLocation));
            data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->FUN_1407264f0() : 0;
        }
        data->pSecondLocation->Copy(apPackLoc, false);
    }
}

// src: PC_PDB_2019 0x140718790
void TESPackage::SetPackageSecondLocation(PackageLocation* apPackLoc)
{
    const char type = PackData.cPackType;
    if (type == 0xf || type == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->FUN_140722760() : 0;
            pPackData = data;
        }
        if (!apPackLoc) {
            delete data->pSecondLocation;
            data->pSecondLocation = 0;
        } else {
            if (!data->pSecondLocation) {
                void* memory = GetMemoryManager().Allocate(sizeof(PackageLocation), 0, false);
                data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->FUN_1407264f0() : 0;
            }
            data->pSecondLocation->Copy(apPackLoc, false);
        }
    } else if (type == 3) {
        TESEatPackageData* data = static_cast<TESEatPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESEatPackageData));
            data = memory ? static_cast<TESEatPackageData*>(memory)->FUN_140722df0() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 2) {
        TESEscortPackageData* data = static_cast<TESEscortPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESEscortPackageData));
            data = memory ? static_cast<TESEscortPackageData*>(memory)->FUN_140723130() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 9) {
        TESAmbushPackageData* data = static_cast<TESAmbushPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESAmbushPackageData));
            data = memory ? static_cast<TESAmbushPackageData*>(memory)->FUN_14071fa20() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 1) {
        TESFollowPackageData* data = static_cast<TESFollowPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESFollowPackageData));
            data = memory ? static_cast<TESFollowPackageData*>(memory)->FUN_140723500() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 8) {
        TESUseItemPackageData* data = static_cast<TESUseItemPackageData*>(pPackData);
        if (!data) {
            void* memory = AllocateDefaultAlignedBytes(sizeof(TESUseItemPackageData));
            data = memory ? static_cast<TESUseItemPackageData*>(memory)->FUN_140723c20() : 0;
            pPackData = data;
        }
        SetSecondLocation(data, apPackLoc);
    } else if (type == 0x10) {
        TESUseWeaponPackageData* data = GetOrCreateUseWeaponPackageData();
        if (apPackLoc) {
            if (!data->pSecondLocation) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(PackageLocation));
                data->pSecondLocation = memory ? static_cast<PackageLocation*>(memory)->FUN_1407264f0() : 0;
            }
            data->pSecondLocation->Copy(apPackLoc, false);
        } else {
            delete data->pSecondLocation;
            data->pSecondLocation = 0;
        }
    }
}
}   // namespace f4m_140718790

// @f4 0x140718b30
namespace f4m_140718b30 {
// Initializes the value.  src: reasoned name
extern "C" void FUN_140728e90(void* aOut);

// Copies the value.  src: reasoned name
extern "C" void FUN_140728f30(void* aOut, const void* aIn);

// Releases the value.  src: reasoned name
extern "C" void FUN_140728ef0(void* aValue);

// The 12-byte value.  src: reasoned name
struct Local
{
    unsigned int m_u0;     // 0x00
    unsigned char m_u4;    // 0x04
    char pad005[3];
    unsigned int m_u8;     // 0x08
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x50];
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void FUN_140718b30(Self* self, const Local* a2)
{
    if (a2 != NULL)
    {
        FUN_140728f30((char*)self + 0x50, a2);
    }
    else
    {
        Local local;
        FUN_140728e90(&local);
        FUN_140728f30((char*)self + 0x50, &local);
        FUN_140728ef0(&local);
    }
}
}   // namespace f4m_140718b30

// @f4 0x140718b80
namespace f4m_140718b80 {
// Initializes the value.  src: reasoned name
extern "C" void FUN_14072aa00(void* aOut);

// Copies the value.  src: reasoned name
extern "C" void FUN_14072aa20(void* aValue);

// Assigns the value.  src: reasoned name
extern "C" void FUN_14072ac20(void* aOut, const void* aIn, int aFlags);

// The value.  src: reasoned name
struct Local
{
    void* m_p0;   // 0x00
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x60];
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void FUN_140718b80(Self* self, const Local* a2)
{
    if (a2 != NULL)
    {
        FUN_14072ac20((char*)self + 0x60, a2, 0);
    }
    else
    {
        Local local;
        FUN_14072aa00(&local);
        FUN_14072ac20((char*)self + 0x60, &local, 0);
        FUN_14072aa20(&local);
    }
}
}   // namespace f4m_140718b80

// @f4 0x140718bd0
namespace f4m_140718bd0 {
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

struct DeletingObject_140718bd0
{
    virtual void unk00(int flags);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* value);
};

struct Owner_140718bd0
{
    uint64_t field00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t field30;
    uint64_t unk38;
    uint64_t unk40;
    DeletingObject_140718bd0* unk48;
};

DeletingObject_140718bd0* FUN_14013fe50(void* memory);

void FUN_140718bd0(Owner_140718bd0* owner, void* value)
{
    if (value != 0)
    {
        if (owner->unk48 == 0)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x20, 0, false);
            owner->unk48 = memory ? FUN_14013fe50(memory) : 0;
        }
        owner->unk48->unk30(value);
    }
    else
    {
        DeletingObject_140718bd0* old = owner->unk48;
        if (old)
            old->unk00(1);
        owner->unk48 = 0;
    }
}
}   // namespace f4m_140718bd0

// @f4 0x140718c80
namespace f4m_140718c80 {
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

class TESTopic;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* FUN_140722760();

    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x30 - 0x18];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueTopic(TESTopic* apTopic);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718c80
void TESPackage::SetDialogueTopic(TESTopic* apTopic)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->FUN_140722760() : 0;
            pPackData = data;
        }
        data->pTopic = apTopic;
    }
}
}   // namespace f4m_140718c80

// @f4 0x140718d10
namespace f4m_140718d10 {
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

class TESTopic;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* FUN_140722760();

    uint8_t pad08[0x10 - 0x08];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x20 - 0x18];
    // src: reasoned name (whether the speaker skips head tracking)
    bool bNoHeadTrack;                  // 20
    uint8_t pad21[0x30 - 0x21];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueNoHeadTrack(bool abHead);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718d10
void TESPackage::SetDialogueNoHeadTrack(bool abHead)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->FUN_140722760() : 0;
            pPackData = data;
        }
        data->bNoHeadTrack = abHead;
    }
}
}   // namespace f4m_140718d10

// @f4 0x140718da0
namespace f4m_140718da0 {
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

class TESTopic;

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESDialoguePackageData)
class TESDialoguePackageData : public TESPackageData
{
public:
    // src: symbol map (TESDialoguePackageData::TESDialoguePackageData); out of line
    TESDialoguePackageData* FUN_140722760();

    // src: reasoned name (the field of view the speaker uses)
    float fFOV;                         // 08
    uint8_t pad0c[0x10 - 0x0c];
    // src: reasoned name (the topic the package says)
    TESTopic* pTopic;                   // 10
    uint8_t pad18[0x20 - 0x18];
    // src: reasoned name (whether the speaker skips head tracking)
    bool bNoHeadTrack;                  // 20
    uint8_t pad21[0x30 - 0x21];
};

class TESPackage : public TESForm
{
public:
    void SetDialogueFOV(float afFov);

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
};

// src: PC_PDB_2019 0x140718da0
void TESPackage::SetDialogueFOV(float afFov)
{
    if (PackData.cPackType == 0xf || PackData.cPackType == 0x1c) {
        TESDialoguePackageData* data = static_cast<TESDialoguePackageData*>(pPackData);
        if (!data) {
            void* memory = GetMemoryManager().Allocate(sizeof(TESDialoguePackageData), 0, false);
            data = memory ? static_cast<TESDialoguePackageData*>(memory)->FUN_140722760() : 0;
            pPackData = data;
        }
        data->fFOV = afFov;
    }
}
}   // namespace f4m_140718da0

// @f4 0x140718e20
namespace f4m_140718e20 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct Extra
{
    uint8_t pad[0x21];
    uint8_t value;      // 0x21
};

struct Node
{
    uint8_t pad[0x24];
    uint8_t type;       // 0x24
    uint8_t pad2[0xb];
    Extra* extra;       // 0x30
};

Extra* FUN_140722760(void* memory) throw();

void FUN_140718e20(Node* node, uint8_t value)
{
    if (node->type == 0xf || node->type == 0x1c)
    {
        Extra* e = node->extra;
        if (!e)
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x30, 0, false);
            e = memory ? FUN_140722760(memory) : 0;
            node->extra = e;
        }
        e->value = value;
    }
}
}   // namespace f4m_140718e20

// @f4 0x140718eb0
namespace f4m_140718eb0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline void* HeapAllocate(size_t size) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980.Allocate(size, 0, false);
}

struct Extra {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    uint8_t enabled;
};

struct Node {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    uint32_t field20;
    uint8_t type;
    uint8_t field25;
    uint16_t field26;
    uint32_t field28;
    uint32_t field2c;
    Extra* extra;
};

Extra* FUN_140722760(void* memory);

void FUN_140718eb0(Node* self, uint8_t enabled)
{
    if (self->type == 0xf || self->type == 0x1c) {
        Extra* extra = self->extra;
        if (!extra) {
            void* memory = HeapAllocate(0x30);
            if (memory)
                extra = FUN_140722760(memory);
            else
                extra = 0;
            self->extra = extra;
        }
        extra->enabled = enabled;
    }
}
}   // namespace f4m_140718eb0

// @f4 0x140718f40
namespace f4m_140718f40 {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void FUN_140725180(void*);

void FUN_140718f40(Object* apArg1)
{
    FUN_140725180(&apArg1->m78);
}
}   // namespace f4m_140718f40

// @f4 0x140718f50
namespace f4m_140718f50 {
struct Object;

struct Object
{
    uint8_t pad0[0x90];
    unsigned char m90; // +0x90
};

void FUN_140725180(void*);

void FUN_140718f50(Object* apArg1)
{
    FUN_140725180(&apArg1->m90);
}
}   // namespace f4m_140718f50

// @f4 0x140718f70
namespace f4m_140718f70 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    unsigned char m8; // +0x8
};

void FUN_140725180(void*);

void FUN_140718f70(Object* apArg1)
{
    FUN_140725180(&apArg1->m8);
}
}   // namespace f4m_140718f70

// @f4 0x140718f90
namespace f4m_140718f90 {
struct UnkObject {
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
    void* unk70;
};

void FUN_140718f90(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace f4m_140718f90

// @f4 0x140718fa0
namespace f4m_140718fa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    int8_t unk25;
};

int FUN_140718fa0(UnkObject* self) {
    return self->unk25;
}
}   // namespace f4m_140718fa0

// @f4 0x140718fb0
namespace f4m_140718fb0 {
// Stand-in for the object whose byte field at 0x25 is written.
struct UnkObject_140718fb0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
};

void FUN_140718fb0(UnkObject_140718fb0* self, char value) {
    self->unk25 = value;
}
}   // namespace f4m_140718fb0

// @f4 0x140718fc0
namespace f4m_140718fc0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint16_t unk24;
    uint8_t unk26;
};

unsigned int FUN_140718fc0(UnkObject* self) {
    return self->unk26;
}
}   // namespace f4m_140718fc0

// @f4 0x140718fd0
namespace f4m_140718fd0 {
// Stores a byte at offset 0x26 of the object.
// src: reasoned name from the stored field offset
void FUN_140718fd0(char* object, char value)
{
    object[0x26] = value;
}
}   // namespace f4m_140718fd0

// @f4 0x140718fe0
namespace f4m_140718fe0 {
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

// src: reasoned name (thread flag read by InitializeData)
extern __declspec(thread) bool DAT_146a8c6f9;

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: symbol map (TESDataHandler)
class TESDataHandler
{
public:
    bool IsFormIDCreated(uint32_t aiFormID);
};
// src: reasoned name (the data handler singleton)
extern TESDataHandler* DAT_1458cf080;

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

// src: PC_PDB_2019 (PackageSchedule)
class PackageSchedule
{
public:
    // src: symbol map (PackageSchedule::PackageSchedule); out of line
    PackageSchedule* FUN_140728e90();
    // src: symbol map (PackageSchedule::~PackageSchedule); out of line
    void FUN_140728ef0();
    // src: symbol map (PackageSchedule::Copy)
    void Copy(PackageSchedule* apSched);

    uint8_t pad00[0x10];
};

// src: PC_PDB_2019 (TESPackageData)
class TESPackageData
{
public:
    virtual ~TESPackageData();
};

// src: symbol map (TESCustomPackageData)
class TESCustomPackageData : public TESPackageData
{
public:
    // src: symbol map (TESCustomPackageData::TESCustomPackageData); out of line
    TESCustomPackageData* FUN_14071ff90();

    uint8_t pad08[0x40 - 0x08];
};

class PackageLocation;
class PackageTarget;
class BGSIdleCollection;
class TESCombatStyle;
class TESQuest;

class TESPackage : public TESForm
{
public:
    virtual void InitializeData();

    PACKAGE_DATA PackData;              // 20
    TESPackageData* pPackData;          // 30
    PackageLocation* pPackLoc;          // 38
    PackageTarget* pPackTarg;           // 40
    BGSIdleCollection* pIdleCollection; // 48
    PackageSchedule packSched;          // 50
    void* packConditions;               // 60
    TESCombatStyle* pCombatStyle;       // 68
    TESQuest* pOwnerQuest;              // 70
    uint8_t pad78[0xc0 - 0x78];
    uint32_t ePROCEDURE_TYPE;           // c0
    uint32_t uiRefCount;                // c4
};

// src: PC_PDB_2019 0x140718fe0
void TESPackage::InitializeData()
{
    PackData.wFOBehaviorFlags = 0xffff;
    PackData.wPackageSpecificFlags = 0;
    PackData.iPackFlags = 0;
    pPackLoc = 0;
    pPackTarg = 0;
    pIdleCollection = 0;
    pCombatStyle = 0;
    pOwnerQuest = 0;
    pPackData = 0;
    PackData.cInterruptOverrideType = 0;
    PackData.cMaxSpeed = 2;
    PackageSchedule schedule;
    schedule.FUN_140728e90();
    packSched.Copy(&schedule);
    schedule.FUN_140728ef0();
    ePROCEDURE_TYPE = (uint32_t)-1;
    PackData.cPackType = -1;
    if (!DAT_146a8c6f9) {
        delete pPackData;
        pPackData = 0;
        void* memory = AllocateDefaultAlignedBytes(sizeof(TESCustomPackageData));
        pPackData = memory ? static_cast<TESCustomPackageData*>(memory)->FUN_14071ff90() : 0;
        PackData.wPackageSpecificFlags = 0;
        PackData.cPackType = 0x12;
    }
    if (DAT_1458cf080->IsFormIDCreated(iFormID))
        PackData.iPackFlags &= ~0x800;
}
}   // namespace f4m_140718fe0
